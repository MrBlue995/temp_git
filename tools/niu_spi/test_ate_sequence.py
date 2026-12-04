import tempfile
from pathlib import Path
from queue import Empty, Queue
from threading import Event, Thread
import unittest

from acquisition import Acquisition, Settings, Snapshot
from ate_sequence import SpiPort, Step, TestCase as Sequence, TestRunner, load_test, rx_field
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
        self.assertEqual(len(load_test("examples/SignalBoardDemo.xml").steps), 2)
        case = load_test("examples/RawDiscreteCheck.xml")
        self.assertEqual(case.steps[0].mode, "raw")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "bad.xml"
            path.write_text("<TestSession><Step /></TestSession>", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "step 1"):
                load_test(path)
        with self.assertRaisesRegex(ValueError, "Ambiguous"):
            rx_field("phase_angle")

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
            self.assertIn(("case", case.path, "Failed"), events)
