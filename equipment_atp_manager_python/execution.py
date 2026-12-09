"""Sequential ATP execution, cooperative stop, and operator interaction."""

from dataclasses import dataclass
from datetime import datetime
import time

from files import nonnegative
from hardware import Bench, Unavailable, support
from shared_memory import SimulatedMemory


@dataclass(frozen=True)
class Result:
    status: str
    detail: str = ""
    actual: str = ""


def execute_step(step, bench, prompt, cancel, memory=None):
    try:
        started = time.monotonic()
        reason = support(step, simulated=memory is not None)
        if reason:
            return Result("NOT EXECUTED", reason)
        if cancel.is_set():
            raise InterruptedError
        if step.port == "REP":
            result = Result("PASS", step.data)
        elif step.port == "GUI":
            if step.command == "WAIT_MSEC":
                if cancel.wait(nonnegative(step.data) / 1000):
                    raise InterruptedError
                result = Result("PASS", f"Waited {step.data} ms")
            else:
                passed, value = prompt(step.data, step.command == "POPUP_MEASURE")
                if passed is None:
                    raise InterruptedError
                result = Result("PASS" if passed else "FAIL", actual=value)
        else:
            actual, error = (memory.execute(step, cancel=cancel, prompt=prompt) if step.port == "SHMEM" and memory is not None
                             else bench.execute(step))
            result = Result("FAIL" if error else "PASS", error, actual)
        remaining = max(0, step.post_delay / 1000 - (time.monotonic() - started))
        if cancel.wait(remaining):
            raise InterruptedError
        return result
    except InterruptedError:
        cancel.set()
        return Result("STOPPED", "Stopped by operator")
    except Unavailable as error:
        return Result("NOT EXECUTED", str(error))
    except (OSError, ValueError, RuntimeError, OverflowError, AttributeError) as error:
        return Result("FAIL", str(error))


def run(session, indices, config, cancel, prompt, emit, log, *, live=False, simulation=None, live_memory=None):
    selected = [(index, test) for index, test in enumerate(session.tests)
                if index in indices and test.iterations]
    if not selected:
        raise ValueError("Select at least one test with one iteration")
    if simulation and live:
        raise ValueError("Shared-memory simulation requires offline mode")
    if live_memory is not None and not live:
        raise ValueError("Live shared memory requires live hardware mode")
    memory = SimulatedMemory(simulation, cancel, prompt) if simulation else live_memory
    if live:
        for _, test in selected:
            for step in test.steps:
                reason = support(step, simulated=live_memory is not None)
                if reason:
                    message = f"ABORTED · {test.id} {step.port}/{step.command}: {reason}"
                    log.finish(message, 0, sum(item.iterations for _, item in selected))
                    return message
    total = sum(test.iterations for _, test in selected)
    completed = 0
    failed = False
    fatal = False
    with Bench(config, cancel, use_hardware=live) as bench:
        bench.prepare(test for _, test in selected)
        for index, test in selected:
            aggregate = "PASS"
            for iteration in range(1, test.iterations + 1):
                if cancel.is_set():
                    break
                emit("test", index, "Running")
                log.iteration(test, iteration)
                iteration_status = "PASS"
                for number, step in enumerate(test.steps, 1):
                    if cancel.is_set():
                        iteration_status = "STOPPED"
                        break
                    emit("status", f"{test.id}  ·  iteration {iteration}/{test.iterations}  ·  step {number}/{len(test.steps)}")
                    result = execute_step(step, bench, prompt, cancel, memory)
                    log.step(number, step, result)
                    emit("step", test.id, iteration, number, step, result)
                    if result.status == "STOPPED":
                        iteration_status = "STOPPED"
                        break
                    if result.status != "PASS":
                        iteration_status = "FAIL"
                    if result.status == "NOT EXECUTED" or (
                        result.status == "FAIL" and step.port not in {"REP", "GUI"}
                        and not result.actual
                    ):
                        # Following steps can depend on successful device setup.
                        break
                if iteration_status != "STOPPED":
                    completed += 1
                emit("progress", completed, total)
                log.result(iteration_status)
                if iteration_status != "PASS":
                    aggregate = iteration_status
                    failed = True
                emit("test", index, aggregate)
                if test.fatal and iteration_status == "FAIL":
                    fatal = True
                    break
            if cancel.is_set() or fatal:
                break
    outcome = ("STOPPED" if cancel.is_set() else "ABORTED · fatal test failure" if fatal
               else "FAIL" if failed else "PASS")
    log.finish(outcome, completed, total)
    return outcome


class RunLog:
    """Separate operator report and timestamped diagnostic log."""

    def __init__(self, report, diagnostics):
        self.report = report
        self.diagnostics = diagnostics

    def write(self, text, *, report=True):
        self.diagnostics.write(f"(Date Time: {datetime.now():%Y-%m-%d %H:%M:%S}) {text}\n")
        self.diagnostics.flush()
        if report:
            self.report.write(text + "\n")
            self.report.flush()

    def start(self, session, metadata, live, simulation=None):
        self.write(f"LoadTestScript: {session.path}")
        self.write(f"Scope [{session.attributes.get('Scope', '')}]    Title [{session.attributes.get('Title', '')}]")
        self.write(f"P/N [{metadata['PN']}]     S/N [{metadata['SN']}]     Operator [{metadata['Operator']}]")
        self.write("Mode: Live hardware" if live else "Mode: Offline (hardware disabled)")
        if simulation:
            self.write(f"SHMEM values are simulated using {simulation}")

    def iteration(self, test, iteration):
        self.write(f"\nTEST [{test.id}] {test.name}, ITERATION {iteration}")

    def step(self, number, step, result):
        text = f"Step {number:02}: {step.port}/{step.command}"
        if step.signal:
            text += f"  SignalName [{step.signal}]"
        if step.data:
            text += f"  Data [{step.data}]"
        if result.actual:
            text += f"  Acquired [{result.actual}]"
        text += f"  Result: {result.status}"
        if result.detail:
            text += f"  {result.detail}"
        force_report = step.command.startswith("CHECK") or step.command in {"NOTE", "POPUP_MEASURE"}
        self.write(text, report=force_report or result.status != "PASS"
                   or step.attributes.get("Report", "0") != "0")

    def result(self, status):
        self.write(f"OVERALL TEST ITERATION RESULT: {status}")

    def finish(self, outcome, completed, total):
        self.write(f"\nRUN RESULT: {outcome} ({completed}/{total} iterations completed)")
