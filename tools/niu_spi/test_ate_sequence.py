import tempfile
from pathlib import Path
from queue import Empty, Queue
from threading import Event, Thread
import unittest

from acquisition import Acquisition, Settings, Snapshot
from ate_sequence import SpiPort, Step, TestCase as Sequence, TestRunner, load_tests as parse_xml_cases, rx_field
from test_niu_spi import build_frame
from tx_encoder import encode_control_frame
from packet_decoder import decode_frame


class AteTests(unittest.TestCase):
    def make_acquisition(self):
        acq = Acquisition()
        acq._settings = Settings(0x131, 0, 119, True)
        acq._snapshot = Snapshot(session=1, state="Acquiring")
        acq._cycle = bytes(238)
        return acq

    def test_examples_and_invalid_xml(self):
        self.assertEqual(len(parse_xml_cases("examples/SignalBoardDemo.xml")[0].steps), 2)
        case, = parse_xml_cases("examples/RawDiscreteCheck.xml")
        self.assertEqual(case.steps[0].mode, "raw")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "bad.xml"
            path.write_text("<TestSession><Step /></TestSession>", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "step 1"):
                parse_xml_cases(path)
        with self.assertRaisesRegex(ValueError, "Ambiguous"):
            rx_field("phase_angle")

    def test_grouped_file_preserves_order_and_repeated_ids(self):
        step = '<Step Port="FT2232" Cmd="CHECK" SignalName="Spark_Rate_A" Data="0" PostDelayMs="0"/>'
        xml = f"""<TestSession>
            <Test Id="T01" Name=" First " NumIterations="2" FatalError="0">{step}</Test>
            <Test Id="T01" Name="Second" NumIterations="1" FatalError="1">{step}</Test>
        </TestSession>"""
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "grouped.xml"
            path.write_text(xml, encoding="utf-8")
            cases = parse_xml_cases(path)
        self.assertEqual([case.name for case in cases], ["First", "Second"])
        self.assertEqual([case.test_id for case in cases], ["T01", "T01"])
        self.assertNotEqual(cases[0].key, cases[1].key)
        self.assertEqual([case.iterations for case in cases], [2, 1])
        self.assertTrue(cases[1].fatal_error)
        acq = self.make_acquisition()
        raw = build_frame(119)
        acq._publish(None, raw, bytes(254), False, decode_frame(raw, 119), "", 0)
        runner = TestRunner(acq)
        runner.start(cases, False)
        runner.thread.join(1)
        events = [event for event in runner.events.queue if event[0] == "step"]
        self.assertEqual([event[1] for event in events], [cases[0].key, cases[0].key, cases[1].key])

    def test_set_barrier_excludes_same_exchange_and_invalid_later_reply(self):
        acq = self.make_acquisition()
        stop = Event()
        raw = build_frame(119)
        packet = decode_frame(raw, 119)
        events = Queue()
        port = SpiPort(acq, stop, events)
        actual = Queue()

        def run():
            port.set(Step("FT2232", "SET", "ng", "10", 0, "engineering"))
            actual.put(port.check(Step("FT2232", "CHECK", "Compressor_Discharge_Pressure",
                                       "-1", 0, "engineering")))

        thread = Thread(target=run, daemon=True)
        thread.start()
        self.assertEqual(events.get(timeout=1), ("tx", "ng", "10"))
        self.assertEqual(acq._cycle[16:20], b"\x41\x20\x00\x00")
        tx = encode_control_frame(acq._cycle, 1)
        acq._publish(None, raw, tx, True, packet, "", 0)
        acq._publish(None, raw, tx, True, packet, "", 1)
        acq._publish(None, raw, tx, True, None, "Invalid", 1)
        with self.assertRaises(Empty):
            actual.get(timeout=0.1)
        acq._publish(None, raw, tx, True, packet, "", 1)
        self.assertEqual(actual.get(timeout=1), ("-1 psia", ""))
        thread.join(1)
        self.assertFalse(thread.is_alive())

    def test_failed_checks_continue_or_stop_according_to_option(self):
        acq = self.make_acquisition()
        raw = build_frame(119)
        acq._publish(None, raw, bytes(254), False, decode_frame(raw, 119), "", 0)
        case = Sequence(Path("case.xml"), (
            Step("FT2232", "CHECK", "Compressor_Discharge_Pressure", "99", 0, "engineering"),
            Step("FT2232", "CHECK", "Compressor_Discharge_Pressure", "-64", 0, "raw"),
        ))
        for stop_on_failure, expected in ((False, ["FAIL", "PASS"]), (True, ["FAIL"])):
            runner = TestRunner(acq)
            runner.start([case], stop_on_failure)
            runner.thread.join(1)
            events = list(runner.events.queue)
            self.assertEqual([event[2].status for event in events if event[0] == "step"], expected)
            self.assertIn(("case", case.key, "Failed"), events)
