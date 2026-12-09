"""Run-scoped access to the shared FTDI adapter."""

from contextlib import ExitStack
from queue import Queue
import sys
import time

from commands import Unavailable
from files import integer
from workbench import use_reference


class FtdiAdapter:
    def __init__(self, config, cancel, resources, tests):
        self.config = config
        self.cancel = cancel
        self.resources = resources
        self.gpio = None
        self.gpio_resources = resources.enter_context(ExitStack())
        self.spi_port = None
        self.spi_writes = any(step.port == "FT2232" and step.command == "SET"
                              for test in tests for step in test.steps)

    def execute(self, step):
        if sys.platform != "win32":
            raise Unavailable("FTDI requires Windows and the D2XX driver")
        location_text = self.config.get("SERIAL_TO_SPI", "LocationId")
        if not location_text:
            raise Unavailable("Set SERIAL_TO_SPI / LocationId in the configuration")
        location = integer(location_text)
        if not 0 < location <= 0xffffffff:
            raise ValueError("Invalid FTDI LocationId")

        use_reference()
        from gpio_expander import Mcp23s17, parse_set
        if step.port == "FT2232" or self.spi_port is not None:
            if self.gpio is not None:
                self.gpio_resources.close()
                self.gpio = None
            return self.niu_spi(step, location)

        operation = parse_set(step.signal, step.data)
        if self.gpio is None:
            from read_niu_spi import D2xx, read_frame
            adapter = D2xx()
            with ExitStack() as pending:
                pending.callback(adapter.close)
                adapter.open(location, 100)
                self.gpio_resources.enter_context(pending.pop_all())
            self.gpio = Mcp23s17(), lambda cs, data: read_frame(adapter, cs, len(data), tx=data)
        driver, transfer = self.gpio
        try:
            result = driver.execute(transfer, operation)
        except (OSError, ValueError):
            driver.invalidate(operation.device)
            raise
        return str((result.levels[operation.port] >> operation.pin) & 1), ""

    def niu_spi(self, step, location):
        from acquisition import Acquisition, Settings
        from ate_sequence import SpiPort, Step as SpiStep
        from packet_decoder import BENCH_PAYLOAD_WORDS
        from read_niu_spi import clock_divisor

        if self.spi_port is None:
            cs = integer(self.config.get("SERIAL_TO_SPI", "NIUChipSelect", "0"))
            clock = integer(self.config.get("SERIAL_TO_SPI", "NIUClockKHz", "1000"))
            clock_divisor(clock)
            if not 0 <= cs <= 4:
                raise ValueError("NIU chip select must be 0–4")
            acquisition = Acquisition()
            self.resources.callback(self.stop_acquisition, acquisition)
            payload = bytes(BENCH_PAYLOAD_WORDS * 2) if self.spi_writes else None
            acquisition.start(Settings(location, cs, BENCH_PAYLOAD_WORDS, True, clock), tx_payload=payload)
            deadline = time.monotonic() + 5
            while acquisition.snapshot().state != "Acquiring":
                self.check_cancel(0.05)
                if not acquisition.running or time.monotonic() >= deadline:
                    raise Unavailable(acquisition.snapshot().error or "FTDI did not connect")
            self.spi_port = SpiPort(acquisition, self.cancel, Queue())
        mode = step.attributes.get("ValueMode", "engineering").lower()
        reference_step = SpiStep(step.port, step.command, step.signal, step.data, 0, mode)
        if step.command == "SET":
            return self.spi_port.set(reference_step)
        if step.command == "SET_GPIO":
            return self.spi_port.set_gpio(reference_step)
        if mode not in {"raw", "engineering"}:
            raise ValueError("FT2232 ValueMode must be raw or engineering")
        return self.spi_port.check(reference_step)

    def check_cancel(self, timeout):
        if self.cancel.wait(timeout):
            raise InterruptedError("Stopped by operator")

    @staticmethod
    def stop_acquisition(acquisition):
        acquisition.stop()
        while acquisition.running:
            time.sleep(0.05)
