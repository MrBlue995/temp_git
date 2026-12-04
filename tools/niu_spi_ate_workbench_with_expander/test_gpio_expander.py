from concurrent.futures import Future
from dataclasses import replace
from pathlib import Path
from unittest.mock import Mock, call, patch
import unittest

from acquisition import Acquisition, Settings, Snapshot
from ate_sequence import Step, TestCase as Sequence, TestRunner
from gpio_expander import Device, GpioError, Mcp23s17, Readback, Request, parse_set
from shared_spi import SharedSpi
from test_niu_spi import build_frame


class Registers:
    def __init__(self):
        self.data = {0: 0xFF, 1: 0xFF, 0x0A: 0, 0x14: 0x02, 0x15: 0}
        self.writes = []
        self.force_low = False
        self.external_levels = (0, 0)

    def transfer(self, cs, data):
        assert cs == 2
        opcode, reg, value = data
        assert opcode in (0x40, 0x41, 0x48, 0x49)
        if opcode in (0x48, 0x49):
            return bytes(3)
        if reg == 0x0B:
            reg = 0x0A
        if not opcode & 1:
            self.data[reg] = value
            self.writes.append((reg, value))
        if reg in (0x12, 0x13):
            port = reg - 0x12
            direction = self.data[port]
            value = (self.data[reg + 2] & ~direction) | (self.external_levels[port] & direction)
            if self.force_low:
                value = 0
        else:
            value = self.data.get(reg, 0)
        return bytes((0, 0, value))


class GpioTests(unittest.TestCase):
    def test_direction_release_preserves_latch_and_output_preloads_input_level(self):
        registers = Registers()
        driver = Mcp23s17()
        device = Device(0, 2)
        driver.execute(registers.transfer, parse_set("ADD0CS2GPIOA7", "0"))
        registers.writes.clear()
        readback = driver.execute(
            registers.transfer, Request(device, "direction", pin=7, input_enabled=True)
        )
        self.assertEqual(registers.writes, [(0, 0xFF)])
        self.assertEqual(readback.inputs[0], 0xFF)
        registers.external_levels = (0x80, 0)
        registers.writes.clear()
        readback = driver.execute(
            registers.transfer, Request(device, "direction", pin=7, input_enabled=False)
        )
        self.assertEqual(registers.writes, [(0x14, 0x82), (0, 0x7F)])
        self.assertEqual((readback.inputs[0], readback.levels[0]), (0x7F, 0x80))

    def test_initialization_and_set_preserve_neighbors(self):
        registers = Registers()
        driver = Mcp23s17()
        readback = driver.execute(registers.transfer, Request(Device(0, 2), "initialize"))
        self.assertEqual(readback.inputs, (255, 255))
        self.assertTrue(all(reg == 0x0A for reg, _ in registers.writes))
        self.assertEqual(registers.data[0x0A], 0x08)
        registers.writes.clear()
        readback = driver.execute(registers.transfer, parse_set("ADD0CS2GPIOA7", "1"))
        self.assertEqual(registers.writes, [(0x14, 0x82), (0, 0x7F)])
        self.assertEqual(readback.levels[0], 0x80)
        registers.force_low = True
        with self.assertRaises(GpioError) as raised:
            driver.execute(registers.transfer, parse_set("ADD0CS2GPIOA7", "1"))
        self.assertEqual(raised.exception.actual, 0)

    def test_error_restores_niu_clock_and_releases_cs(self):
        ftdi = Mock()
        ftdi.read.return_value = b"\xfa\xaa"
        transfer = Mock(side_effect=OSError("short read"))
        bus = SharedSpi(ftdi, 1000, transfer)
        with self.assertRaisesRegex(OSError, "short read"):
            bus.gpio(lambda spi: spi(2, b"\x41\x12\x00"))
        transfer.assert_called_once_with(ftdi, 2, 3, tx=b"\x41\x12\x00")
        self.assertEqual(ftdi.write.call_args_list, [
            call(b"\x80\xf8\xfb\x86\x2b\x01"), call(b"\x80\xf8\xfb\xaa\x87"),
            call(b"\x80\xf8\xfb\x86\x1d\x00"),
        ])

    def test_gpio_uses_same_worker_during_niu_polling(self):
        acquisition = Acquisition()
        settings = Settings(0x131, 0, 119, True, 1000)
        acquisition._settings = settings
        acquisition._snapshot = Snapshot(session=1, state="Acquiring")
        with self.assertRaisesRegex(GpioError, "reserved"):
            acquisition.submit_gpio(parse_set("ADD0CS0GPIOA7", "1"))
        future = acquisition.submit_gpio(parse_set("ADD0CS2GPIOA7", "1"))
        registers = Registers()
        operations = []
        ftdi = Mock()

        def transfer(adapter, cs, size, tx=None):
            self.assertIs(adapter, ftdi)
            operations.append(cs)
            if cs == 0:
                if operations.count(0) == 2:
                    acquisition.stop()
                return build_frame(119)
            return registers.transfer(cs, tx)

        with patch("acquisition.read_frame", side_effect=transfer):
            acquisition._capture(ftdi, settings)
        self.assertEqual(operations[0], 0)
        self.assertEqual(operations[-1], 0)
        self.assertTrue(all(cs == 2 for cs in operations[1:-1]))
        self.assertEqual(future.result().levels[0], 0x80)
        self.assertEqual(acquisition.snapshot().accepted, 2)
        self.assertEqual(acquisition.gpio_state(Device(0, 2)).readback, future.result())

    def test_xml_gpio_readback_and_check_after_settling(self):
        future = Future()
        future.set_result(Readback((0x7F, 0xFF), (0x80, 0)))
        acq = Mock()
        acq.snapshot.side_effect = [
            Snapshot(state="Acquiring", session=1, received=3),
            Snapshot(state="Acquiring", session=1, received=3),
            Snapshot(state="Acquiring", session=1, received=6, started_exchange=7),
        ]
        acq.submit_gpio.return_value = future
        from packet_decoder import decode_frame
        acq.wait_for_exchange.return_value = decode_frame(build_frame(119), 119)
        case = Sequence(Path("gpio.xml"), (
            Step("GPIO_EXPANDER", "SET_GPIO", "ADD0CS2GPIOA7", "1", 1, "raw"),
            Step("FT2232", "CHECK", "Spark_Rate_A", "0", 0, "engineering"),
        ))
        runner = TestRunner(acq)
        runner.start([case], False)
        runner.thread.join(1)
        self.assertFalse(runner.thread.is_alive())
        acq.wait_for_exchange.assert_called_once_with(1, runner.cancel, 3, after=7)
        results = [event[2] for event in runner.events.queue if event[0] == "step"]
        self.assertEqual([(result.status, result.actual) for result in results], [("PASS", "1"), ("PASS", "0 Hz")])


if __name__ == "__main__":
    unittest.main()
