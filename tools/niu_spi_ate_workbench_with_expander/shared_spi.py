"""MPSSE access for GPIO work, called only by the NIU acquisition worker."""

from read_niu_spi import CS_IDLE, OUTPUT_MASK, clock_divisor, read_frame


class BusRecoveryError(OSError):
    """The worker could not restore a clean NIU bus state."""


class SharedSpi:
    def __init__(self, adapter, niu_clock_khz, transfer=read_frame):
        self.adapter = adapter
        self.niu_clock_khz = niu_clock_khz
        self.transfer = transfer

    def _clock(self, khz):
        # Both devices use mode 0, MSB first. Change rate with all CS lines high.
        divisor = clock_divisor(khz)
        self.adapter.write(bytes((0x80, CS_IDLE, OUTPUT_MASK, 0x86)) + divisor.to_bytes(2, "little"))

    def gpio(self, operation):
        changed = self.niu_clock_khz != 100
        try:
            if changed:
                self._clock(100)
            return operation(lambda cs, data: self.transfer(self.adapter, cs, len(data), tx=data))
        except OSError:
            try:
                self.adapter.call("Purge", self.adapter.handle, 3)
                self.adapter.write(bytes((0x80, CS_IDLE, OUTPUT_MASK, 0xAA, 0x87)))
                if self.adapter.read(2) != b"\xfa\xaa":
                    raise OSError("MPSSE sync reply was incorrect")
            except OSError as recovery:
                raise BusRecoveryError(f"Could not recover shared SPI bus: {recovery}") from recovery
            raise
        finally:
            if changed:
                try:
                    self._clock(self.niu_clock_khz)
                except OSError as error:
                    raise BusRecoveryError(f"Could not restore NIU SPI clock: {error}") from error
