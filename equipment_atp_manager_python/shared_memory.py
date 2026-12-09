"""Offline representation of legacy SHMEM signal definitions."""

from dataclasses import dataclass
import struct
import time

from files import integer, nonnegative, read_xml
from instruments import finite


SIZES = {
    "BIT": 1, "FLG": 1, "S08": 1, "U08": 1, "S16": 2, "U16": 2, "U24": 3,
    "S32": 4, "U32": 4, "S64": 8, "U64": 8, "FLT": 4, "DBL": 8,
}
FLOATS = {"FLT": "<f", "DBL": "<d"}


@dataclass(frozen=True)
class Signal:
    name: str
    kind: str
    offset: int
    size: int

    def encode(self, value):
        if self.kind == "BUF":
            data = bytes.fromhex(value)
        elif self.kind == "STR":
            data = value.encode("ascii")
        elif self.kind in FLOATS:
            data = struct.pack(FLOATS[self.kind], finite(value))
        else:
            number = integer(value)
            if self.kind == "BIT" and number not in (0, 1):
                raise ValueError(f"{self.name}: expected a bit value of 0 or 1")
            data = number.to_bytes(self.size, "little", signed=self.kind.startswith("S"))
        if len(data) > self.size:
            raise ValueError(f"{self.name}: value exceeds {self.size} bytes")
        return data.ljust(self.size, b"\0")

    def decode(self, raw):
        if self.kind == "BUF":
            return raw.hex(" ").upper()
        if self.kind == "STR":
            return raw.split(b"\0", 1)[0].decode("ascii")
        if self.kind in FLOATS:
            return struct.unpack(FLOATS[self.kind], raw)[0]
        return int.from_bytes(raw, "little", signed=self.kind.startswith("S") and self.kind != "STR")

    def compare(self, raw, expected, tolerance):
        actual = self.decode(raw)
        if self.kind == "STR":
            return actual == expected
        if self.kind == "BIT":
            return actual == integer(expected)
        if self.kind in FLOATS:
            reference = self.decode(self.encode(expected))
            return abs(actual - reference) <= max(0, finite(tolerance))
        if self.kind == "BUF":
            values = expected.upper().split()
            tolerances = [0] * len(raw) if tolerance in {"", "0"} else list(bytes.fromhex(tolerance))
            if len(values) != len(raw) or len(tolerances) != len(raw):
                raise ValueError(f"{self.name}: CHECK expects {len(raw)} buffer bytes and matching tolerance")
            return all("X" in part or abs(actual - int(part, 16)) <= allowed
                       for actual, part, allowed in zip(raw, values, tolerances))
        return abs(actual - integer(expected)) <= nonnegative(tolerance)


class SimulatedMemory:
    """Sparse byte-addressed memory initialized from an original ShMemFile."""

    def __init__(self, path, cancel, prompt):
        self.signals = {}
        self.memory = {}
        self.cancel = cancel
        self.prompt = prompt
        for node in read_xml(path):
            name, kind = node.get("Name"), node.get("Type")
            if name == "outOfRangeAddress":
                continue
            if not name or name in self.signals:
                raise ValueError("Shared-memory signals need unique names")
            size = SIZES.get(kind)
            if kind in {"STR", "BUF"}:
                size = nonnegative(node.get("NumBytes", "0"))
            if not size or size > 65536:
                raise ValueError(f"{name}: invalid shared-memory type or size")
            offset = int(node.get("Address", ""), 16)
            if offset < 0:
                raise ValueError(f"{name}: shared-memory address must be nonnegative")
            if kind not in {"BIT", "FLG", "STR", "BUF"}:
                offset += 1
            signal = Signal(name, kind, offset, size)
            self.signals[name] = signal
            default = node.get("Default")
            if default:
                self.write(signal, default)
        if not self.signals:
            raise ValueError("Shared-memory definition contains no signals")

    def read(self, signal):
        return bytes(self.memory.get(signal.offset + offset, 0) for offset in range(signal.size))

    def write(self, signal, data):
        for offset, byte in enumerate(signal.encode(data)):
            self.memory[signal.offset + offset] = byte

    def execute(self, step):
        if step.command == "SET_ALL_DIO":
            if step.data not in {"0", "1"}:
                raise ValueError("SET_ALL_DIO expects 0 or 1")
            for signal in self.signals.values():
                if signal.kind == "BIT":
                    self.write(signal, step.data)
            return "", ""

        signal = self.signals.get(step.signal)
        if signal is None:
            raise ValueError(f"Unknown shared-memory signal {step.signal!r}")
        data = step.data
        if step.command in {"ASK_C", "ASK_R"}:
            accepted, data = self.prompt(f"Enter a value for {step.signal}", True)
            if accepted is None:
                raise InterruptedError
            if not accepted:
                return data, "Operator declined to provide a value"
        if step.command in {"SET", "ASK_C"}:
            self.write(signal, data)
            return str(signal.decode(self.read(signal))), ""
        if step.command == "GET":
            return str(signal.decode(self.read(signal))), ""

        timeout = nonnegative(step.attributes.get("WaitForMs", "0")) / 1000
        deadline = time.monotonic() + timeout
        tolerance = step.attributes.get("Tolerance") or "0"
        while True:
            raw = self.read(signal)
            actual = str(signal.decode(raw))
            if signal.compare(raw, data, tolerance):
                return actual, ""
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                return actual, f"Expected [{data}] with tolerance [{tolerance}]"
            if self.cancel.wait(min(remaining, 0.02)):
                raise InterruptedError
