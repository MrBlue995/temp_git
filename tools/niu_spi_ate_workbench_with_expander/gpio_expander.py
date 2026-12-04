"""MCP23S17 BANK=0 register access and per-device readback state."""

from dataclasses import dataclass
import re

IODIR = 0x00
IOCON = 0x0A
GPIO = 0x12
OLAT = 0x14
HAEN = 0x08
PIN_NAME = re.compile(r"ADD([0-7])CS([0-4])GPIO([AB])([0-7])")


class GpioError(ValueError):
    def __init__(self, message, actual=None):
        super().__init__(message)
        self.actual = actual


@dataclass(frozen=True)
class Device:
    address: int
    cs: int

    def __post_init__(self):
        if not (0 <= self.address <= 7 and 0 <= self.cs <= 4):
            raise GpioError("Select ADD0–ADD7 and CS0–CS4")

    def __str__(self):
        return f"ADD{self.address}CS{self.cs}"


@dataclass(frozen=True)
class Request:
    device: Device
    action: str
    port: int = 0
    pin: int = 0
    level: int = 0
    input_enabled: bool = True


@dataclass(frozen=True)
class Readback:
    inputs: tuple[int, int]
    levels: tuple[int, int]


@dataclass(frozen=True)
class DeviceStatus:
    readback: Readback | None = None
    error: str = ""


def parse_set(signal, data):
    match = PIN_NAME.fullmatch(signal)
    if match is None or data not in {"0", "1"}:
        raise GpioError("Expected ADD0CS2GPIOA7 format with Data 0 or 1")
    address, cs, port, pin = match.groups()
    return Request(Device(int(address), int(cs)), "set", int(port == "B"), int(pin), int(data))


class Mcp23s17:
    """Lives on the SPI worker; no device handles or GPIO operations at startup."""

    def __init__(self):
        self.initialized_cs = set()
        self.verified = set()

    def invalidate(self, device):
        self.initialized_cs.discard(device.cs)
        self.verified = {item for item in self.verified if item.cs != device.cs}

    def execute(self, transfer, request):
        device = request.device

        def register(reg, value=None, *, address=device.address):
            opcode = 0x40 | (address << 1) | int(value is None)
            received = transfer(device.cs, bytes((opcode, reg, 0 if value is None else value)))
            return received[2]

        if request.action == "initialize":
            self.invalidate(device)
        if device not in self.verified:
            if device.cs not in self.initialized_cs:
                # A reset part can ignore address bits. The two opcodes also cover Rev. A A2-high parts.
                iocon = register(IOCON)
                if iocon & (0x81 | HAEN) != HAEN or register(IOCON + 1) != iocon:
                    for address in {0, 4, device.address}:
                        bank1 = register(0x05, address=address)
                        if bank1 & 0x81 == 0x80 and register(0x15, address=address) == bank1:
                            raise GpioError(f"{device}: possible BANK=1 configuration; reset the expander")
                    register(IOCON, HAEN, address=0)
                    register(IOCON, HAEN, address=4)
                self.initialized_cs.add(device.cs)
            self._probe(register, device)
            self.verified.add(device)
        mask = 1 << request.pin
        expected_level = None
        if request.action == "set":
            expected_level = request.level
            self._change_bit(register, OLAT + request.port, mask, expected_level, device)
            self._change_bit(register, IODIR + request.port, mask, False, device)
        elif request.action == "direction":
            if not request.input_enabled:
                # Sample the input and preload its latch before enabling the output.
                expected_level = int(bool(register(GPIO + request.port) & mask))
                self._change_bit(register, OLAT + request.port, mask, expected_level, device)
            self._change_bit(register, IODIR + request.port, mask, request.input_enabled, device)
        readback = Readback((register(IODIR), register(IODIR + 1)),
                            (register(GPIO), register(GPIO + 1)))
        if request.action in {"set", "direction"}:
            is_input = bool(readback.inputs[request.port] & mask)
            if is_input != (request.action == "direction" and request.input_enabled):
                raise GpioError(f"{device}: pin direction readback did not match")
        if expected_level is not None:
            actual = int(bool(readback.levels[request.port] & mask))
            if actual != expected_level:
                raise GpioError(f"{device}: expected {expected_level}, read {actual}", actual)
        return readback

    @staticmethod
    def _probe(register, device):
        config = register(IOCON)
        if config & (0x81 | HAEN) != HAEN or register(IOCON + 1) != config:
            raise GpioError(f"{device}: MCP23S17 probe failed (expected HAEN and BANK=0)")
        challenge = config ^ 0x20
        try:
            register(IOCON, challenge)
            echo = register(IOCON + 1)
        finally:
            register(IOCON, config)
        if echo != challenge or register(IOCON) != config:
            raise GpioError(f"{device}: IOCON challenge or restore failed")

    @staticmethod
    def _change_bit(register, reg, mask, high, device):
        before = register(reg)
        wanted = (before | mask) if high else (before & ~mask)
        if wanted != before:
            register(reg, wanted)
        if register(reg) != wanted:
            raise GpioError(f"{device}: register 0x{reg:02X} verification failed")
