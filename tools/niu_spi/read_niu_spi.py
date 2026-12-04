"""Print raw MibSPI2 sensor frames from PrivateNIU via FTDI D2XX.

Use on a bench with the FTDI as the sole SPI master. The NIU sees zeros
on MOSI during capture and rejects them as an invalid control frame.
"""

import argparse
import ctypes
import math
import sys
import time
from ctypes import wintypes


FRAME_BYTES = 216  # 108 16-bit words: header, sensor payload and CRC.
CS_IDLE = 0xF8
OUTPUT_MASK = 0xFB  # D0=SCLK, D1=MOSI, D2=MISO, D3..D7=CS0..CS4.


class D2xx:
    def __init__(self):
        dll = ctypes.WinDLL("ftd2xx.dll", winmode=0x800)
        handle, word, byte = wintypes.HANDLE, wintypes.DWORD, ctypes.c_ubyte
        ptr = ctypes.c_void_p
        self.handle = handle()
        self.api = {}
        signatures = {
            "OpenEx": (ptr, word, ctypes.POINTER(handle)),
            "SetTimeouts": (handle, word, word),
            "SetLatencyTimer": (handle, byte),
            "SetUSBParameters": (handle, word, word),
            "SetBitMode": (handle, byte, byte),
            "Purge": (handle, word),
            "Write": (handle, ptr, word, ctypes.POINTER(word)),
            "Read": (handle, ptr, word, ctypes.POINTER(word)),
            "Close": (handle,),
        }
        for name, signature in signatures.items():
            function = getattr(dll, "FT_" + name)
            function.argtypes = signature
            function.restype = wintypes.ULONG
            self.api[name] = function

    def call(self, operation, *args):
        status = self.api[operation](*args)
        if status:
            raise OSError(f"FT_{operation} failed (D2XX status {status})")

    def write(self, data):
        written = wintypes.DWORD()
        self.call("Write", self.handle, data, len(data), ctypes.byref(written))
        if written.value != len(data):
            raise OSError(f"FT_Write sent {written.value} of {len(data)} bytes")

    def read(self, size):
        buffer = ctypes.create_string_buffer(size)
        received = wintypes.DWORD()
        self.call("Read", self.handle, buffer, size, ctypes.byref(received))
        if received.value != size:
            raise OSError(f"FT_Read returned {received.value} of {size} bytes")
        return buffer.raw

    def open(self, location):
        self.call("OpenEx", ctypes.c_void_p(location), 4, ctypes.byref(self.handle))
        self.call("SetTimeouts", self.handle, 2000, 2000)
        self.call("SetLatencyTimer", self.handle, 2)
        self.call("SetUSBParameters", self.handle, 65536, 65536)
        self.call("SetBitMode", self.handle, 0, 0)
        time.sleep(0.05)
        self.call("Purge", self.handle, 3)
        self.call("SetBitMode", self.handle, 0, 2)
        time.sleep(0.1)
        self.call("Purge", self.handle, 3)
        self.write(b"\xaa\x87")
        if self.read(2) != b"\xfa\xaa":
            raise OSError("MPSSE synchronization failed")
        # Same SPI mode 0, MSB first, 100 kHz setup as drv_SerialToSpi.c.
        self.write(bytes((0x8A, 0x97, 0x8D, 0x86, 0x2B, 0x01,
                          0x80, CS_IDLE, OUTPUT_MASK, 0x85)))

    def close(self):
        if self.handle:
            try:
                self.call("SetBitMode", self.handle, 0, 0)
            finally:
                self.call("Close", self.handle)


def read_frame(ftdi, cs, frame_bytes=FRAME_BYTES):
    select = bytes((0x80, CS_IDLE & ~(1 << (3 + cs)), OUTPUT_MASK))
    # Flush a GPIO read to ensure nCS has settled before the first clock.
    ftdi.write(select + b"\x81\x87")
    ftdi.read(1)
    transfer = b"\x31" + (frame_bytes - 1).to_bytes(2, "little")
    deselect = bytes((0x80, CS_IDLE, OUTPUT_MASK, 0x87))
    ftdi.write(transfer + bytes(frame_bytes) + deselect)
    return ftdi.read(frame_bytes)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--location", required=True, type=lambda s: int(s, 0),
                        help="FTDI D2XX LocationId, in decimal or 0x-prefixed hex")
    parser.add_argument("--cs", required=True, type=int, choices=range(5),
                        help="FTDI chip select wired to NIU nCS (CS0=D3 through CS4=D7)")
    parser.add_argument("--continuous", action="store_true",
                        help="read frames until Ctrl+C")
    parser.add_argument("--interval", type=float, default=0.1,
                        help="seconds between continuous reads (default: 0.1)")
    args = parser.parse_args()
    if not math.isfinite(args.interval) or args.interval < 0:
        parser.error("--interval must be a finite, nonnegative number")
    if not 0 < args.location <= 0xFFFFFFFF:
        parser.error("--location must be a nonzero 32-bit LocationId")
    if sys.platform != "win32":
        parser.error("this reader requires Windows and the FTDI D2XX driver")

    try:
        ftdi = D2xx()
        try:
            ftdi.open(args.location)
            while True:
                frame = read_frame(ftdi, args.cs)
                print(frame.hex(" ").upper(), flush=True)
                if not args.continuous:
                    break
                time.sleep(args.interval)
        finally:
            ftdi.close()
    except KeyboardInterrupt:
        return 0
    except (OSError, AttributeError) as error:
        print(f"NIU SPI capture failed: {error}", file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
