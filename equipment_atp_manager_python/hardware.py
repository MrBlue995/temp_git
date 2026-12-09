"""Run-scoped access to bench devices. Nothing is opened on application startup."""

import ctypes
import os
from ctypes import wintypes
from queue import Queue
from contextlib import ExitStack
import sys
import time

from commands import LEGACY, WORKBENCH
from files import integer
from instruments import Oscilloscope, PowerSupply
from workbench import REPO, use_reference


class Unavailable(OSError):
    pass


UNAVAILABLE = {
    "SHMEM": "Live shared-memory and ICD bus adapters have not been ported",
    "SWI": "Legacy switch command is declared without a handler in the C dispatcher",
    "DMM": "Legacy DMM command is declared without a handler in the C dispatcher",
    "SIG": "Legacy signal generator/analyzer command is declared without a handler in the C dispatcher",
}


def support(step, *, simulated=False):
    if step.command not in LEGACY.get(step.port, ()) and step.command not in WORKBENCH.get(step.port, ()):
        return "Unknown port or command"
    if step.port in UNAVAILABLE and not (simulated and step.port == "SHMEM"):
        return UNAVAILABLE[step.port]
    if float(step.attributes.get("Ramp", "0") or "0") or int(step.attributes.get("Period", "0")):
        return "Legacy background ramp and square-wave steps have not been ported"
    return ""


class Pickering:
    def __init__(self, cleanup):
        if sys.platform != "win32":
            raise Unavailable("Pickering PXI requires Windows and the vendor driver")
        if ctypes.sizeof(ctypes.c_void_p) != 4:
            raise Unavailable("The supplied Pickering DLL requires 32-bit Python")
        path = REPO / "Pilpxi.dll"
        self.dll = ctypes.WinDLL(str(path))
        self.cleanup = cleanup
        self.cards = {}

    def call(self, operation, *args):
        method = getattr(self.dll, f"PIL_{operation}")
        dword = wintypes.DWORD
        signatures = {
            "OpenSpecifiedCard": [dword, dword, ctypes.POINTER(dword)],
            "CloseSpecifiedCard": [dword],
            "OpBit": [dword, dword, dword, wintypes.BOOL],
            "OpCrosspoint": [dword, dword, dword, dword, wintypes.BOOL],
        }
        method.argtypes = signatures[operation]
        method.restype = dword
        result = method(*args)
        if result:
            raise OSError(f"Pickering {operation} failed (status {result})")

    def execute(self, step):
        def parts(value, count):
            numbers = tuple(int(part) for part in value.split("/"))
            if len(numbers) != count or any(not 0 <= part <= 0xffffffff for part in numbers):
                raise ValueError(f"Expected {count} unsigned slash-separated integers")
            return numbers

        bus, slot = parts(step.signal, 2)
        matrix = step.port == "MATRIX"
        *position, subunit = parts(step.data, 3 if matrix else 2)
        key = bus, slot
        if key not in self.cards:
            card = wintypes.DWORD()
            self.call("OpenSpecifiedCard", bus, slot, ctypes.byref(card))
            self.cards[key] = card.value
            self.cleanup.callback(self.call, "CloseSpecifiedCard", card.value)
        self.call("OpCrosspoint" if matrix else "OpBit", self.cards[key], subunit, *position,
                  step.command == "SWITCH_ON")
        return "", ""


class Excalibur:
    """Discrete output used by the legacy Excalibur power commands."""

    def __init__(self, cleanup):
        if sys.platform != "win32":
            raise Unavailable("Excalibur discrete power requires Windows and the vendor driver")
        if ctypes.sizeof(ctypes.c_void_p) != 4:
            raise Unavailable("The supplied Excalibur DLL requires 32-bit Python")
        cleanup.enter_context(os.add_dll_directory(str(REPO)))
        self.dll = ctypes.CDLL(str(REPO / "ExcDiscrMs.dll"))
        self.channel = 6
        self.handle = self.call("Init_Module", 0, 2)
        cleanup.callback(self.call, "Release_Module", self.handle)
        self.call("Configure_Output_Discrete", self.handle, self.channel)
        self.call("Start_Discrete", self.handle)
        cleanup.callback(self.call, "Stop_Discrete", self.handle)

    def call(self, operation, *args):
        method = getattr(self.dll, f"{operation}_DISCR")
        method.argtypes = [ctypes.c_int] * len(args)
        method.restype = ctypes.c_int
        result = method(*args)
        if result < 0:
            raise OSError(f"Excalibur {operation} failed (status {result})")
        return result

    def execute(self, step):
        state = int(step.command == "POWER_ON")
        self.call("Write_Single_Discrete", self.handle, self.channel, state)
        return "", ""


class Bench:
    def __init__(self, config, cancel, *, use_hardware=False):
        self.config = config
        self.cancel = cancel
        self.use_hardware = use_hardware
        self.resources = ExitStack()
        self.psu = PowerSupply(config)
        self.scope = Oscilloscope(config, cancel)
        self.pickering = None
        self.excalibur = None
        self.gpio = None
        self.gpio_resources = self.resources.enter_context(ExitStack())
        self.spi_port = None
        self.spi_writes = False

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        return self.resources.__exit__(*exc)

    def prepare(self, tests):
        commands = {step.command for test in tests for step in test.steps if step.port == "FT2232"}
        self.spi_writes = "SET" in commands

    def execute(self, step):
        if not self.use_hardware:
            raise Unavailable(f"{step.port} requires bench hardware. Enable Live hardware to connect.")
        if self.cancel.is_set():
            raise InterruptedError("Stopped by operator")
        if step.port == "PSU":
            return self.psu.execute(step)
        if step.port == "OSC":
            return self.scope.execute(step)
        if step.port in {"RELAY", "MATRIX"}:
            if self.pickering is None:
                self.pickering = Pickering(self.resources)
            return self.pickering.execute(step)
        if step.port == "EXCALIBUR":
            if self.excalibur is None:
                self.excalibur = Excalibur(self.resources)
            return self.excalibur.execute(step)
        if step.port in {"FT2232", "SERIAL_TO_SPI", "GPIO_EXPANDER"}:
            return self.ftdi(step)
        raise Unavailable(UNAVAILABLE.get(step.port, f"No adapter for {step.port}"))

    def ftdi(self, step):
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
