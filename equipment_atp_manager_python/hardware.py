"""Run-scoped access to bench devices. Nothing is opened on application startup."""

import ctypes
import os
from ctypes import wintypes
from contextlib import ExitStack
import sys

from commands import LEGACY, WORKBENCH, Unavailable
from instruments import Oscilloscope, PowerSupply
from spi_adapter import FtdiAdapter
from workbench import REPO


UNAVAILABLE = {
    "SHMEM": "Connect the MIL-STD-1553 interface to use live shared memory",
    "SWI": "Legacy switch command is declared without a handler in the C dispatcher",
    "DMM": "Legacy DMM command is declared without a handler in the C dispatcher",
    "SIG": "Legacy signal generator/analyzer command is declared without a handler in the C dispatcher",
}


def support(step, interface_ports=()):
    if step.command not in LEGACY.get(step.port, ()) and step.command not in WORKBENCH.get(step.port, ()):
        return "Unknown port or command"
    if step.port in UNAVAILABLE and step.port not in interface_ports:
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
    """Dispatch test ports and release run-scoped adapters on exit."""

    def __init__(self, config, cancel, tests, interface_ports=None):
        self.cancel = cancel
        self.resources = ExitStack()
        ftdi = FtdiAdapter(config, cancel, self.resources, tests)
        self.handlers = {
            "PSU": PowerSupply(config).execute,
            "OSC": Oscilloscope(config, cancel).execute,
            **dict.fromkeys(("FT2232", "SERIAL_TO_SPI", "GPIO_EXPANDER"), ftdi.execute),
            **(interface_ports or {}),
        }
        self.factories = {"RELAY": Pickering, "MATRIX": Pickering, "EXCALIBUR": Excalibur}
        self.devices = {}

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        return self.resources.__exit__(*exc)

    def execute(self, step):
        if self.cancel.is_set():
            raise InterruptedError("Stopped by operator")
        handler = self.handlers.get(step.port)
        if handler is None:
            factory = self.factories.get(step.port)
            if factory is None:
                raise Unavailable(UNAVAILABLE.get(step.port, f"No adapter for {step.port}"))
            if factory not in self.devices:
                self.devices[factory] = factory(self.resources)
            handler = self.devices[factory].execute
        return handler(step)
