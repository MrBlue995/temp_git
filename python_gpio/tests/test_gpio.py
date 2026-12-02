import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock

from expander import Expander, GPIO, HAEN, IOCON, IODIR, OLAT, SimulatedSpi
from reference import load_reference
from transport import FtdiSpi


class TracedSpi(SimulatedSpi):
    def __init__(self, address):
        super().__init__(address)
        self.writes = []

    def exchange(self, frame):
        opcode, reg, value = frame
        if not opcode & 1:
            self.writes.append((reg, value))
        return super().exchange(frame)


class GpioTests(unittest.TestCase):
    def test_probe_preserves_configuration(self):
        for addr in range(8):
            with self.subTest(addr=addr):
                spi = SimulatedSpi(addr)
                spi.regs[IOCON] = 0x44
                chip = Expander(spi, addr)
                chip.probe()
                self.assertEqual(spi.regs[IOCON], 0x44 | HAEN)
                self.assertEqual(chip.snapshot(), [(255, 0), (255, 0)])

    def test_absent_or_wrong_address_fails(self):
        for rx in [bytes(3), b'\xff'*3]:
            spi = Mock()
            spi.exchange.return_value = rx
            with self.assertRaises(OSError):
                Expander(spi, 0).probe()
        with self.assertRaises(OSError):
            Expander(SimulatedSpi(1), 2).probe()

    def test_neighbours_and_latch_order(self):
        spi = TracedSpi(3)
        chip = Expander(spi, 3)
        chip.probe()
        chip.set_pin("GPIOB0", 1)
        spi.writes.clear()
        chip.set_pin("GPIOB7", 1)
        self.assertEqual(spi.writes, [(OLAT+1, 0x81), (IODIR+1, 0x7e)])
        self.assertEqual(chip.snapshot(), [(0xff, 0), (0x7e, 0x81)])
        chip.set_pin("GPIOB7", 0)
        chip.set_pin("GPIOB7", None)
        self.assertEqual(chip.snapshot(), [(0xff, 0), (0xfe, 1)])

    def test_pin_mismatch(self):
        class StuckLow(SimulatedSpi):
            def exchange(self, frame):
                if frame[1] == GPIO:
                    return bytes(3)
                return super().exchange(frame)
        chip = Expander(StuckLow(0), 0)
        with self.assertRaisesRegex(OSError, "requested 1, measured 0"):
            chip.set_pin("GPIOA3", 1)

    def test_wire_frame(self):
        spi = FtdiSpi.__new__(FtdiSpi)
        spi.write = Mock()
        spi.read = Mock(return_value=b'\x00\x00\x80')
        chip = Expander(spi, 5)
        self.assertEqual(chip.register(5, GPIO+1), 128)
        spi.write.assert_called_once_with(bytes.fromhex("80 00 0b 31 02 00 4b 13 00 80 08 0b 87"))
        spi.read.assert_called_once_with(3)

    def test_xml_and_invalid_steps(self):
        path = Path(__file__).resolve().parents[1] / "gpio_reference.xml"
        loc, addr, tests = load_reference(path)
        self.assertEqual((loc, addr), (0x141, 0))
        self.assertEqual([(s.pin, s.level, s.delay_ms) for s in tests[0].steps],
                         [("GPIOA0", 1, 500), ("GPIOA0", 0, 0)])
        original = path.read_text()
        with tempfile.TemporaryDirectory() as tmp:
            changed = Path(tmp) / "changed.xml"
            for old, new in [('Data="0"', 'Data="2"'), ('GPIOB7', 'GPIOC7'),
                             ('Cmd="SET_GPIO"', 'Cmd="UNKNOWN"'), ('<Step ', '<Step Ramp="1" '),
                             ('Address="0"', 'Address="8"'), ('PostDelayMs="0"', 'PostDelayMs="-1"')]:
                changed.write_text(original.replace(old, new))
                with self.subTest(new=new), self.assertRaises(ValueError):
                    load_reference(changed)
