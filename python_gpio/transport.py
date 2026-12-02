"""FT2232 MPSSE transport for the project's three-byte MCP23S17 frames."""
import ctypes as ct
import sys
import time

BYTE = ct.c_ubyte
DWORD = ct.c_uint32
HANDLE = ct.c_void_p
FT2232C, FT2232H = 4, 6


class D2xx:
    def __init__(self):
        if sys.platform != "win32":
            raise OSError("Hardware mode requires Windows and the FTDI D2XX driver.")
        try:
            self.dll = ct.WinDLL("ftd2xx.dll", winmode=0x800)  # System32
        except OSError as exc:
            raise OSError("Install the FTDI D2XX driver matching your Python architecture.") from exc
        pointer = ct.POINTER
        for name, args in {
            "CreateDeviceInfoList": [pointer(DWORD)],
            "GetDeviceInfoDetail": [DWORD, pointer(DWORD), pointer(DWORD), pointer(DWORD),
                                    pointer(DWORD), ct.c_void_p, ct.c_void_p, pointer(HANDLE)],
            "OpenEx": [ct.c_void_p, DWORD, pointer(HANDLE)],
            "SetTimeouts": [HANDLE, DWORD, DWORD],
            "SetLatencyTimer": [HANDLE, BYTE],
            "SetUSBParameters": [HANDLE, DWORD, DWORD],
            "SetBitMode": [HANDLE, BYTE, BYTE],
            "Purge": [HANDLE, DWORD],
            "Write": [HANDLE, ct.c_void_p, DWORD, pointer(DWORD)],
            "Read": [HANDLE, ct.c_void_p, DWORD, pointer(DWORD)],
            "Close": [HANDLE],
        }.items():
            func = getattr(self.dll, "FT_" + name)
            func.argtypes = args
            func.restype = DWORD

    def call(self, name, *args):
        status = getattr(self.dll, "FT_" + name)(*args)
        if status:
            raise OSError(f"FT_{name} failed (D2XX status {status}).")

    def interfaces(self):
        count = DWORD()
        self.call("CreateDeviceInfoList", ct.byref(count))
        found = {}
        for index in range(count.value):
            flags, kind, device_id, location = (DWORD() for _ in range(4))
            serial, description = ct.create_string_buffer(16), ct.create_string_buffer(64)
            self.call("GetDeviceInfoDetail", index, ct.byref(flags), ct.byref(kind),
                      ct.byref(device_id), ct.byref(location), serial, description,
                      ct.byref(HANDLE()))
            if location.value and kind.value in (FT2232H, FT2232C):
                found[location.value] = (kind.value, description.value.decode(errors="replace"))
        return found


class FtdiSpi:
    def __init__(self, location):
        self.api = D2xx()
        devices = self.api.interfaces()
        if location not in devices:
            raise OSError(f"No available FT2232 at location {location:#x}. Use Find adapters.")
        kind, _ = devices[location]
        self.handle = HANDLE()
        self.api.call("OpenEx", ct.c_void_p(location), 4, ct.byref(self.handle))
        try:
            self.call("SetTimeouts", 2000, 2000)
            self.call("SetLatencyTimer", 2)
            self.call("SetUSBParameters", 65536, 65536)
            self.call("SetBitMode", 0, 0)
            time.sleep(0.05)
            self.call("SetBitMode", 0, 2)
            time.sleep(0.10)
            self.call("Purge", 3)
            self.write(b"\xaa\x87")
            if self.read(2) != b"\xfa\xaa":
                raise OSError("MPSSE synchronization failed. Check the selected FT2232 channel.")
            # Mode 0 at 100 kHz. H uses a 60 MHz base, C/D uses 12 MHz.
            clock = bytes.fromhex("8a 97 8d 86 2b 01" if kind == FT2232H else "86 3b 00")
            self.write(clock + bytes.fromhex("80 08 0b 85"))
        except Exception:
            self.close()
            raise

    def call(self, name, *args):
        self.api.call(name, self.handle, *args)

    def write(self, data):
        count = DWORD()
        self.call("Write", data, len(data), ct.byref(count))
        if count.value != len(data):
            raise OSError(f"Short USB write ({count.value}/{len(data)} bytes).")

    def read(self, size):
        data, count = ct.create_string_buffer(size), DWORD()
        self.call("Read", data, size, ct.byref(count))
        if count.value != size:
            raise OSError(f"Short USB read ({count.value}/{size} bytes).")
        return data.raw

    def exchange(self, frame):
        # D3 goes low, shift three bytes MSB first, raise D3, flush input.
        self.write(bytes.fromhex("80 00 0b 31 02 00") + frame + bytes.fromhex("80 08 0b 87"))
        return self.read(3)

    def close(self):
        if self.handle:
            try:
                self.call("SetBitMode", 0, 0)
            finally:
                try:
                    self.call("Close")
                finally:
                    self.handle = None
