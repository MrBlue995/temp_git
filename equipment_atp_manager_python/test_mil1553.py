"""MIL-STD-1553 codec, live-memory, and native adapter contracts without a bench."""

from contextlib import redirect_stdout
import ctypes
from io import StringIO
from pathlib import Path
from tempfile import TemporaryDirectory
from threading import Event
import unittest
from unittest.mock import patch

from files import Configuration, Step
from live_dashboard import load_dashboard
from mil1553 import Channel, Field, Frame, Icd, Transfer, decode_fields, encode_fields
from mil1553_drivers import AimDriver, AimTransfer, ExcaliburDriver, ExcaliburFrame
from mil1553_service import BusService, LiveMemory


TX = Transfer("Set", "BC_TO_RT", "PRIMARY_ONLY", 3, 2, 1, 0x20, (
    Field(0, 2, 2, 0x21, 1, 0, 0, 0, 0, 0),
    Field(0, 4, 2, 0x22, 1, 0, 0, 0, 0, 0),
))
RX = Transfer("Status", "RT_TO_BC", "PRIMARY_ONLY", 3, 2, 1, 0x30, (
    Field(0, 2, 2, 0x31, 1, 0, 0, 0, 0, 0),
    Field(0, 4, 2, 0x32, 1, 0, 0, 0, 0, 0),
))
CHANNEL = Channel(1, {"Set": TX, "Status": RX}, (Frame("Minor", ("Status",), gap=100),),
                  (Frame("Send", ("Set",), flag=0x40),), 1000000, 0)
ICD = Icd("localhost", 1, (CHANNEL,))


class MemoryTests(unittest.TestCase):
    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.directory = Path(directory.name)
        file = self.directory / "memory.xml"
        file.write_text('''<Shared_Memory_Signals>
          <Signal Name="staged_1" Type="BUF" Address="21" NumBytes="1"/>
          <Signal Name="staged_2" Type="BUF" Address="22" NumBytes="1"/>
          <Signal Name="reply_1" Type="BUF" Address="31" NumBytes="1"/>
          <Signal Name="reply_2" Type="BUF" Address="32" NumBytes="1"/>
          <Signal Name="send" Type="FLG" Address="40"/>
        </Shared_Memory_Signals>''')
        self.memory = LiveMemory(file, ICD)
        self.memory.is_online = True

    def test_flag_routes_staged_words_before_sending(self):
        memory = self.memory
        memory.write(memory.signals["staged_1"], "2")
        memory.write(memory.signals["staged_2"], "3")
        memory.write(memory.signals["send"], "1")
        events = []

        class FakeDevice:
            def write(self, channel, transfer, words):
                events.append(("write", words))

            def send(self, channel, frame):
                events.append(("send", frame.name))

            def read(self, channel, transfer):
                return events[0][1]

        service = BusService(ICD, memory, Configuration(), "AIM")
        service.cycle(FakeDevice())
        self.assertEqual(events, [("write", (0x38,)), ("send", "Send")])
        self.assertEqual(memory.read_raw(0x40, 1), b"\x00")
        step = Step({"Port": "SHMEM", "Cmd": "CHECK", "SignalName": "reply_1", "Data": "2"})
        self.assertEqual(memory.execute(step, cancel=Event(), prompt=None), ("02", ""))
        self.assertEqual(memory.read_raw(0x30, 1), b"\x01")

    def test_no_received_data_cannot_pass_even_for_zero(self):
        memory = self.memory
        step = Step({"Port": "SHMEM", "Cmd": "CHECK", "SignalName": "reply_1", "Data": "0"})
        self.assertEqual(memory.execute(step, cancel=Event(), prompt=None), ("", "No current 1553 value"))
        memory.receive(RX, (0,))
        self.assertEqual(memory.execute(step, cancel=Event(), prompt=None), ("00", ""))
        with self.assertRaisesRegex(ValueError, "owned by"):
            memory.write(memory.signals["reply_1"], "1")

    def test_dashboard_formats_legacy_controls(self):
        panel = self.directory / "panel.xml"
        panel.write_text('''<LedPanel><Group name="Status" tabpanel="VSM">
          <Ctrl name="Output" type="Text" signalName="reply_1"><Map value="0010" text="I3"/></Ctrl>
          <Ctrl name="Temperature" type="Numeric_S08" signalName="temp" naValue="-128"/>
          <Ctrl name="LED" type="Led" signalName="bit" oncolor="RED"/>
        </Group></LedPanel>''')
        section, name, (output, temperature, led) = load_dashboard(panel)[0]
        self.assertEqual((section, name), ("VSM", "Status"))
        self.assertEqual(output.render(b"\x02"), ("I3", ""))
        self.assertEqual(temperature.render(b"\x80")[0], "N/A")
        self.assertEqual(temperature.render(b"\xff")[0], "-1")
        self.assertEqual(led.render(b"\x01"), ("", "red"))
        self.assertEqual(led.render(b"\x00"), ("", "green"))
        self.assertEqual(led.render(None), ("", "unavailable"))

    def test_split_bnr_words(self):
        fields = tuple(Field(word, 0, 16, 0x50, 4, 1, 8, 0, 0, word * 2) for word in (0, 1))
        transfer = Transfer("Split", "RT_TO_BC", "PRIMARY_ONLY", 3, 4, 2, None, fields)
        self.assertEqual(decode_fields(transfer, (0x1234, 0x5678), self.memory),
                         {0x50: b"\x34\x12\x78\x56"})
        self.memory.write_raw(0x50, b"\x34\x12\x78\x56")
        self.assertEqual(encode_fields(transfer, self.memory), (0x1234, 0x5678))


class NativeContractTests(unittest.TestCase):
    def test_aim_trace_reports_rejection_without_publishing_buffer(self):
        driver = AimDriver.__new__(AimDriver)
        driver.ids = {(CHANNEL.stream, RX.name): (1,)}
        driver.status = {}
        driver.trace_rx = True
        calls = []
        states = iter(((0, 0, 0), (1, 0, 0x1808), (2, 1, 0x1800),
                       (3, 1, 0x1800), (3, 1, 0x1800)))

        def call(_channel, operation, _signature, *args):
            calls.append(operation)
            if operation == "ApiCmdBCXferRead":
                status = args[-1]._obj
                status.msg_cnt, status.err_cnt, status.st1 = next(states)
            elif operation == "ApiCmdBufRead":
                args[4][0] = 0x1234

        driver.call = call
        output = StringIO()
        with redirect_stdout(output):
            self.assertEqual([driver.read(CHANNEL, RX) for _ in range(5)],
                             [None, None, None, (0x1234,), None])
        messages = output.getvalue().splitlines()
        self.assertEqual(len(messages), 4)
        self.assertIn("no completed transfer", messages[0])
        self.assertIn("RT Busy", messages[1])
        self.assertIn("AIM error counter changed", messages[2])
        self.assertTrue(messages[3].endswith("accepted"))
        self.assertEqual(calls.count("ApiCmdBufRead"), 1)

    def test_native_struct_layouts(self):
        self.assertEqual(ctypes.sizeof(AimTransfer), 32)
        self.assertEqual(AimTransfer.err.offset, 20)
        self.assertEqual(ctypes.sizeof(ExcaliburFrame), 8)
        self.assertEqual(ExcaliburFrame.gaptime.offset, 4)

    def test_both_adapters_open_send_stop_and_release(self):
        for driver, open_api, send_api, stop_api, close_api in (
            (AimDriver, "ApiOpenEx", "ApiCmdBCAcycSend", "ApiCmdBCHalt", "ApiClose"),
            (ExcaliburDriver, "Init_Module_Px", "Send_Async_Frame_Px", "Stop_Px", "Release_Module_Px"),
        ):
            with self.subTest(driver=driver.__name__):
                calls = []

                class FakeLibrary:
                    def __init__(self, filename, resources):
                        pass

                    def call(self, operation, signature, *args, result=False):
                        if len(signature) != len(args):
                            raise AssertionError(operation)
                        calls.append(operation)
                        if operation == "Create_1553_Message_Px":
                            args[-1]._obj.value = calls.count(operation)
                        return 1 if result else 0

                with patch("mil1553_drivers.Library", FakeLibrary):
                    adapter = driver(ICD, Configuration(), {(1, "Set"): (0,)})
                    adapter.send(CHANNEL, CHANNEL.acyclic[0])
                    adapter.close()
                self.assertLess(calls.index(open_api), calls.index(send_api))
                self.assertLess(calls.index(send_api), calls.index(stop_api))
                self.assertLess(calls.index(stop_api), calls.index(close_api))


if __name__ == "__main__":
    unittest.main()
