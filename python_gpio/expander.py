"""MCP23S17, BANK=0, one chip on active-low CS."""
import re

IODIR, IOCON, GPIO, OLAT = 0x00, 0x0A, 0x12, 0x14
HAEN = 0x08
PIN = re.compile(r"GPIO([AB])([0-7])")


class Expander:
    def __init__(self, spi, address):
        if not 0 <= address <= 7:
            raise ValueError("Expander address must be in 0..7.")
        self.spi, self.address = spi, address

    def register(self, address, reg, value=None):
        reading = value is None
        opcode = 0x40 | (address << 1) | int(reading)
        return self.spi.exchange(bytes((opcode, reg, 0 if reading else value)))[2]

    def probe(self):
        # Match the C driver's HAEN startup, including A2-high reset revisions.
        config = self.register(self.address, IOCON)
        if config & 0x89 != HAEN:
            for initial in ([0, 4] if self.address & 4 else [0]):
                config = self.register(initial, IOCON)
                if config & 0x89:
                    continue
                config |= HAEN
                self.register(initial, IOCON, config)
                if self.register(self.address, IOCON) == config:
                    break
            else:
                raise OSError("MCP23S17 probe failed. Check A2:A0, CS, power and RESET.")
        challenge = config ^ 0x20
        try:
            self.register(self.address, IOCON, challenge)
            echo = self.register(self.address, IOCON + 1)
        finally:
            self.register(self.address, IOCON, config)
        if echo != challenge or self.register(self.address, IOCON) != config:
            raise OSError("MCP23S17 IOCON verification failed. Check wiring and BANK=0.")

    def change_bit(self, reg, mask, set_bit):
        before = self.register(self.address, reg)
        wanted = before | mask if set_bit else before & ~mask
        if before != wanted:
            self.register(self.address, reg, wanted)
        if self.register(self.address, reg) != wanted:
            raise OSError(f"Register {reg:#04x} failed readback verification.")

    def set_pin(self, pin, level):
        match = PIN.fullmatch(pin)
        if not match or level not in (0, 1, None):
            raise ValueError("Use GPIOA0..GPIOB7 and level 0, 1 or input.")
        bank, index = match.groups()
        port, mask = int(bank == "B"), 1 << int(index)
        if level is None:
            self.change_bit(IODIR + port, mask, True)
            return
        self.change_bit(OLAT + port, mask, level)
        self.change_bit(IODIR + port, mask, False)
        actual = int(bool(self.register(self.address, GPIO + port) & mask))
        if actual != level:
            raise OSError(f"{pin} requested {level}, measured {actual}. Check the pin load.")

    def snapshot(self):
        return [(self.register(self.address, IODIR + port),
                 self.register(self.address, GPIO + port)) for port in (0, 1)]


class SimulatedSpi:
    """Reset-state register model. Undriven simulated inputs read low."""
    def __init__(self, address):
        self.address = address
        self.regs = bytearray(0x16)
        self.regs[0:2] = b"\xff\xff"

    def exchange(self, frame):
        opcode, reg, value = frame
        active = self.address if self.regs[IOCON] & HAEN else 0
        if opcode >> 1 != 0x20 | active:
            return bytes(3)
        if reg == IOCON + 1:
            reg = IOCON
        if not opcode & 1:
            self.regs[reg] = value
        if reg in (GPIO, GPIO + 1):
            port = reg - GPIO
            value = self.regs[OLAT + port] & ~self.regs[IODIR + port]
        else:
            value = self.regs[reg]
        return bytes((0, 0, value))

    def close(self):
        pass
