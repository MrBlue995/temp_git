"""Regression tests for the shipped inputs, execution, and instrument replies."""

from contextlib import contextmanager
from io import StringIO
from pathlib import Path
from tempfile import TemporaryDirectory
from threading import Event
import unittest
from unittest.mock import patch

from execution import RunLog, run
from files import Configuration, Step, load_session
from instruments import Oscilloscope, PowerSupply
from workbench import REFERENCE, REPO


class OfflineWorkflows(unittest.TestCase):
    def setUp(self):
        self.temp = TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.input_path = Path(self.temp.name) / "test.xml"
        self.report = StringIO()
        self.diagnostic = StringIO()
        self.cancel = Event()
        self.events = []

    def run_script(self, prompt=lambda *_: (True, "5.2")):
        return run(load_session(self.input_path), {0, 1}, Configuration(),
                   self.cancel, prompt, lambda *event: self.events.append(event),
                   RunLog(self.report, self.diagnostic))

    def test_existing_inputs(self):
        configs = sorted(REPO.glob("EQUIPMENT_ATP_MANAGER*.cfg"))
        self.assertEqual(len(configs), 4)
        for path in configs:
            with self.subTest(path=path):
                config = Configuration(path)
                self.assertEqual(config.get("options", "PartNumber"), "204579V01")
                self.assertEqual(config.resource("TestFile").suffix, ".xml")
        for path in sorted((REFERENCE / "tests").glob("*.xml")):
            with self.subTest(path=path):
                self.assertTrue(load_session(path).tests)

    def test_offline_operator_demo(self):
        self.input_path = Path(__file__).parent / "examples" / "operator_demo.xml"
        self.assertEqual(self.run_script(), "PASS")
        self.assertIn("Acquired [5.2]", self.report.getvalue())
        self.assertIn("ITERATION 2", self.report.getvalue())
        self.assertIn("Waited 100 ms", self.diagnostic.getvalue())
        self.assertIn(("progress", 3, 3), self.events)

    def test_fatal_failure_stops_following_tests(self):
        self.input_path = Path(__file__).parent / "examples" / "operator_demo.xml"
        self.assertIn("fatal test failure", self.run_script(lambda *_: (False, "")))
        self.assertFalse(any(event[:2] == ("test", 1) for event in self.events))

    def test_hardware_step_offline_cannot_pass(self):
        self.input_path.write_text('<TestSession><Step Port="PSU" Cmd="PRIMARY_OUTPUT" Data="1"/></TestSession>')
        self.assertEqual(self.run_script(), "FAIL")
        self.assertIn("NOT EXECUTED", self.report.getvalue())
        self.assertIn("requires bench hardware", self.report.getvalue())

    def test_stop_does_not_count_an_incomplete_iteration(self):
        self.input_path = Path(__file__).parent / "examples" / "operator_demo.xml"
        def stop(*_):
            self.cancel.set()
            return None, ""
        self.assertEqual(self.run_script(stop), "STOPPED")
        self.assertIn("0/3 iterations completed", self.report.getvalue())

    def test_shared_memory_simulation_is_explicit(self):
        definition = self.input_path.with_name("memory.xml")
        definition.write_text(
            '<ShMem><Signal Name="signal" Type="S16" Address="0x10" Default="-4"/></ShMem>'
        )
        self.input_path.write_text(
            '<TestSession><Step Port="SHMEM" Cmd="SET" SignalName="signal" Data="-5"/>'
            '<Step Port="SHMEM" Cmd="CHECK" SignalName="signal" Data="-6" Tolerance="1"/></TestSession>'
        )
        session = load_session(self.input_path)
        log = RunLog(self.report, self.diagnostic)
        result = run(session, {0}, Configuration(), self.cancel,
                     lambda *_: (True, ""), lambda *_: None, log, simulation=definition)
        self.assertEqual(result, "PASS")
        self.assertIn("Acquired [-5]", self.report.getvalue())
        with self.assertRaisesRegex(ValueError, "requires offline"):
            run(session, {0}, Configuration(), self.cancel,
                lambda *_: (True, ""), lambda *_: None, log, live=True, simulation=definition)

    def test_live_preflight_stops_before_touching_devices(self):
        self.input_path.write_text(
            '<TestSession><Step Port="PSU" Cmd="PRIMARY_OUTPUT" Data="1"/>'
            '<Step Port="SHMEM" Cmd="GET" SignalName="signal"/></TestSession>'
        )
        with patch("execution.Bench") as bench:
            result = run(load_session(self.input_path), {0}, Configuration(), self.cancel,
                         lambda *_: (True, ""), lambda *_: None, RunLog(self.report, self.diagnostic),
                         live=True)
        bench.assert_not_called()
        self.assertIn("ABORTED", result)
        self.assertIn("SHMEM/GET", self.report.getvalue())

    def test_invalid_steps_are_rejected(self):
        self.input_path.write_text('<TestSession><Step Port="GUI" Cmd="WAIT_MSEC" PostDelayMs="-1"/></TestSession>')
        with self.assertRaisesRegex(ValueError, "nonnegative"):
            load_session(self.input_path)


class Stream:
    def __init__(self, chunks):
        self.chunks = iter(chunks)
        self.commands = []

    def sendall(self, value):
        self.commands.append(value)

    def settimeout(self, timeout):
        pass

    def recv(self, size):
        return next(self.chunks, b"")


class InstrumentAdapters(unittest.TestCase):
    @staticmethod
    def step(port, command, data):
        return Step({"Port": port, "Cmd": command, "Data": data})

    def test_psu_uses_bracketed_limits_and_split_reply(self):
        config = Configuration()
        config.values.read_dict({"INSTRUMENTS": {"PSUEnable": "1"}})
        stream = Stream([b"0.", b"25\n"])

        @contextmanager
        def connection(*_):
            yield stream

        with patch("instruments.connection", connection):
            result = PowerSupply(config).execute(self.step("PSU", "CHECK_PRIMARY_CURRENT", "[0.3][0.5]"))
        self.assertEqual(stream.commands, [b"MEAS:CURR?\n"])
        self.assertEqual(result, ("0.25 A", "Expected [0.3, 0.5] A"))

    def test_scope_read_and_range_check(self):
        scope = Oscilloscope(Configuration())
        scope.active_channel = 1
        stream = Stream([b"2.5\r\n>", b" "] * 11)
        scope.acquire(stream, "READ_ACQUISITION", 1)
        self.assertIn(b"MEASUrement:MEAS2:RESUlts:CURRentacq:MEAN?\n", stream.commands)
        self.assertEqual(scope.execute(self.step("OSC", "CHECK_FREQ_HZ", "[1][2][3]")), ("2.5", ""))
        actual, detail = scope.execute(self.step("OSC", "CHECK_FREQ_HZ", "[1][0][2]"))
        self.assertEqual(actual, "2.5")
        self.assertTrue(detail)


if __name__ == "__main__":
    unittest.main()
