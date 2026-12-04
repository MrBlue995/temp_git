"""XML test definitions, signal resolution, and sequential execution."""
from dataclasses import dataclass
from concurrent.futures import TimeoutError as FutureTimeout
from datetime import datetime
from decimal import Decimal, InvalidOperation
from pathlib import Path
from queue import Queue
from threading import Event, Thread, TIMEOUT_MAX
from time import monotonic
from xml.etree import ElementTree

from sensor_layout import FIELDS
from gpio_expander import GpioError, parse_set
from tx_encoder import TX_FIELDS, encode_field


RX_FIELDS = {f"{field.group}.{field.name}": (index, field) for index, field in enumerate(FIELDS)}
TX_BY_NAME = {field.name: field for field in TX_FIELDS}


@dataclass(frozen=True)
class Step:
    port: str
    command: str
    signal: str
    data: str
    delay_ms: int
    mode: str


@dataclass(frozen=True)
class TestCase:
    path: Path
    steps: tuple[Step, ...]
    index: int = 0
    title: str = ""
    test_id: str = ""
    iterations: int = 1
    fatal_error: bool = False

    @property
    def name(self):
        return self.title or self.test_id or self.path.stem

    @property
    def key(self):
        return self.path, self.index


@dataclass(frozen=True)
class StepResult:
    number: int
    port: str
    command: str
    signal: str
    requested: str
    actual: str
    timestamp: str
    status: str
    error: str


def load_tests(path):
    path = Path(path).resolve()
    try:
        with path.open("rb") as source:
            data = source.read(1024 * 1024 + 1)
        if len(data) > 1024 * 1024:
            raise ValueError("XML exceeds 1 MiB")
        document = data.decode("utf-8-sig")
        if "<!DOCTYPE" in document:
            raise ValueError("XML document types are unsupported")
        root = ElementTree.fromstring(document)
    except (OSError, UnicodeError, ElementTree.ParseError, ValueError) as error:
        raise ValueError(f"{path.name}: {error}") from error
    if root.tag != "TestSession" or not len(root):
        raise ValueError(f"{path.name}: expected TestSession containing Step or Test elements")
    if all(child.tag == "Step" for child in root):
        return (TestCase(path, parse_steps(root, path.name)),)
    if any(child.tag != "Test" for child in root):
        raise ValueError(f"{path.name}: put all steps directly under TestSession or inside Test elements")
    cases = []
    for index, group in enumerate(root, 1):
        title = group.get("Name", "").strip()
        test_id = group.get("Id", "").strip()
        name = f"{path.name}: test {index} ({title or test_id or 'unnamed'})"
        try:
            iterations = int(group.get("NumIterations", "1"))
            if iterations < 1:
                raise ValueError
        except ValueError as error:
            raise ValueError(f"{name}: NumIterations must be a positive integer") from error
        fatal = group.get("FatalError", "0")
        if fatal not in {"0", "1"}:
            raise ValueError(f"{name}: FatalError must be 0 or 1")
        steps = parse_steps(group, name)
        cases.append(TestCase(path, steps, index, title or test_id or f"Test {index}",
                              test_id, iterations, fatal == "1"))
    return tuple(cases)


def parse_steps(container, name):
    if not len(container):
        raise ValueError(f"{name}: expected at least one Step")
    steps = []
    required = {"Port", "Cmd", "SignalName", "Data", "PostDelayMs"}
    for index, child in enumerate(container, 1):
        try:
            if child.tag != "Step" or len(child) or (child.text or "").strip():
                raise ValueError("expected an empty Step element")
            missing = required - child.attrib.keys()
            extra = child.attrib.keys() - required - {"ValueMode"}
            if missing or extra:
                raise ValueError(f"invalid attributes (missing {', '.join(sorted(missing)) or 'none'}, "
                                 f"unknown {', '.join(sorted(extra)) or 'none'})")
            attrs = child.attrib
            delay = int(attrs["PostDelayMs"])
            if not 0 <= delay <= int(TIMEOUT_MAX) * 1000:
                raise ValueError("PostDelayMs is outside the supported timer range")
            if not all(attrs[key].strip() for key in required):
                raise ValueError("required attributes cannot be empty")
            mode = attrs.get("ValueMode", "engineering")
            if mode not in {"raw", "engineering"}:
                raise ValueError("ValueMode must be raw or engineering")
            steps.append(Step(attrs["Port"], attrs["Cmd"], attrs["SignalName"], attrs["Data"], delay, mode))
        except ValueError as error:
            raise ValueError(f"{name}: step {index}: {error}") from error
    return tuple(steps)


def rx_field(name):
    if name in RX_FIELDS:
        return RX_FIELDS[name]
    matches = [item for item in RX_FIELDS.values() if item[1].name == name]
    if len(matches) == 1:
        return matches[0]
    if matches:
        raise ValueError(f"Ambiguous RX signal {name!r}. Use its full group-qualified name")
    raise ValueError(f"Unknown RX signal {name!r}")


class SpiPort:
    """Acquire one communication session and enforce the TX-to-RX exchange barrier."""

    def __init__(self, acquisition, cancel, events):
        self.acquisition = acquisition
        self.session = acquisition.snapshot().session
        self.cancel = cancel
        self.events = events
        self.after = None

    def set(self, step):
        field = TX_BY_NAME.get(step.signal)
        if field is None:
            raise ValueError(f"Unknown TX signal {step.signal!r}")
        data = encode_field(field, step.data)
        revision = self.acquisition.patch_tx(self.session, field.offset, data)
        self.events.put(("tx", field.name, step.data))
        self.after = self.acquisition.wait_for_exchange(self.session, self.cancel, 3, revision=revision)
        return "", ""

    def check(self, step):
        index, field = rx_field(step.signal)
        try:
            expected = Decimal(step.data)
            if not expected.is_finite():
                raise InvalidOperation
        except InvalidOperation as error:
            raise ValueError("CHECK expects a finite decimal value") from error
        packet = self.acquisition.wait_for_exchange(self.session, self.cancel, 3, after=self.after)
        actual = Decimal(packet.values[index])
        unit = ""
        if step.mode == "engineering" and field.msb is not None:
            actual = actual * field.msb / 16384
            unit = f" {field.unit}" if field.unit else ""
        display = f"{actual:f}{unit}"
        return display, "" if actual == expected else f"Expected {expected}{unit} ({step.mode})"

    def set_gpio(self, step):
        request = parse_set(step.signal, step.data)
        future = self.acquisition.submit_gpio(request, self.session)
        deadline = monotonic() + 5
        while True:
            if self.cancel.is_set():
                future.cancel()
                raise InterruptedError("Test execution stopped")
            remaining = deadline - monotonic()
            if remaining <= 0:
                future.cancel()
                raise TimeoutError("Timed out waiting for GPIO readback")
            try:
                result = future.result(timeout=min(remaining, 0.1))
                return str((result.levels[request.port] >> request.pin) & 1), ""
            except FutureTimeout:
                if future.done():
                    # The error came from the I/O worker, rather than from waiting.
                    future.result()
            except GpioError as error:
                return "" if error.actual is None else str(error.actual), str(error)


class TestRunner:
    """Publish immutable results over a queue; no Tk calls from the worker."""

    def __init__(self, acquisition):
        self.acquisition = acquisition
        self.events = Queue()
        self.cancel = Event()
        self.thread = None

    @property
    def running(self):
        return self.thread is not None and self.thread.is_alive()

    def start(self, cases, stop_on_failure):
        if self.running:
            raise ValueError("A test run is already active")
        if self.acquisition.snapshot().state != "Acquiring":
            raise ValueError("Start SPI communication before running tests")
        self.cancel.clear()
        spi = SpiPort(self.acquisition, self.cancel, self.events)
        ports = {"FT2232": {"SET": spi.set, "CHECK": spi.check},
                 "GPIO_EXPANDER": {"SET_GPIO": spi.set_gpio}}
        self.thread = Thread(target=self._run, args=(tuple(cases), stop_on_failure, ports, spi),
                             name="NIU automated tests", daemon=True)
        self.thread.start()

    def stop(self):
        self.cancel.set()

    def _run(self, cases, stop_on_failure, ports, spi):
        try:
            for case in cases:
                if self.cancel.is_set():
                    break
                self.events.put(("case", case.key, "Running"))
                failed = False
                abort_on_failure = stop_on_failure or case.fatal_error
                steps = (step for _ in range(case.iterations) for step in case.steps)
                for index, step in enumerate(steps, 1):
                    if self.cancel.is_set():
                        break
                    actual, error = "", ""
                    try:
                        port = ports.get(step.port)
                        if port is None:
                            raise ValueError(f"Unsupported port {step.port!r}")
                        handler = port.get(step.command)
                        if handler is None:
                            raise ValueError(f"Unsupported command {step.command!r}")
                        actual, error = handler(step)
                        status = "FAIL" if error else "PASS"
                    except InterruptedError as exc:
                        status, error = "ABORTED", str(exc)
                    except (ValueError, OSError) as exc:
                        status, error = "FAIL", str(exc)
                    failed |= status == "FAIL"
                    result = StepResult(index, step.port, step.command, step.signal, step.data, actual,
                                        datetime.now().astimezone().isoformat(timespec="milliseconds"),
                                        status, error)
                    self.events.put(("step", case.key, result))
                    if self.cancel.wait(step.delay_ms / 1000):
                        break
                    if step.port == "GPIO_EXPANDER" and step.command == "SET_GPIO":
                        # Exclude an exchange already in flight at the end of settling.
                        snapshot = self.acquisition.snapshot()
                        spi.after = max(snapshot.received, snapshot.started_exchange)
                    if failed and abort_on_failure:
                        break
                status = "Aborted" if self.cancel.is_set() else "Failed" if failed else "Passed"
                self.events.put(("case", case.key, status))
                if failed and abort_on_failure:
                    break
        finally:
            self.events.put(("done",))
