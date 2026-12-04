"""FTDI ownership and bounded communication between the worker and GUI."""

from collections import deque
from dataclasses import dataclass, replace
from datetime import datetime
from threading import Event, Lock, Thread
import sys

from packet_decoder import Packet, PacketError, decode_frame, frame_size
from read_niu_spi import DEFAULT_CLOCK_KHZ, D2xx, read_frame


@dataclass(frozen=True)
class Settings:
    location: int
    cs: int
    interval_s: float
    payload_words: int
    allow_recovery: bool
    clock_khz: int = DEFAULT_CLOCK_KHZ


@dataclass(frozen=True)
class Snapshot:
    state: str = "Disconnected"
    received: int = 0
    rejected: int = 0
    recovered: int = 0
    accepted: int = 0
    console_dropped: int = 0
    latest: Packet | None = None
    latest_time: datetime | None = None
    last_rejection: str = ""
    error: str = ""


class Acquisition:
    """Keep the latest accepted packet and a bounded queue for the raw console."""

    def __init__(self):
        self._lock = Lock()
        self._stop = Event()
        self._thread = None
        self._snapshot = Snapshot()
        self._console = deque(maxlen=128)
        self._console_enabled = True

    def start(self, settings):
        if self.running:
            raise RuntimeError("Wait for the current capture to stop")
        if sys.platform != "win32":
            raise OSError("FTDI capture requires Windows and the D2XX driver")
        self._stop.clear()
        with self._lock:
            self._snapshot = Snapshot(state="Connecting")
            self._console.clear()
        self._thread = Thread(target=self._run, args=(settings,), name="NIU SPI")
        self._thread.start()

    @property
    def running(self):
        return self._thread is not None and self._thread.is_alive()

    def stop(self):
        self._stop.set()
        with self._lock:
            if self._snapshot.state in {"Connecting", "Acquiring"}:
                self._snapshot = replace(self._snapshot, state="Stopping")

    def enable_console(self, enabled):
        with self._lock:
            self._console_enabled = enabled
            self._console.clear()

    def clear_console(self):
        with self._lock:
            self._console.clear()

    def poll(self):
        with self._lock:
            raw = tuple(self._console)
            self._console.clear()
            return self._snapshot, raw

    def _publish(self, when, raw, packet, rejection):
        with self._lock:
            snapshot = self._snapshot
            dropped = 0
            if self._console_enabled:
                dropped = int(len(self._console) == self._console.maxlen)
                self._console.append((when, raw))

            self._snapshot = replace(
                snapshot,
                received=snapshot.received + 1,
                rejected=snapshot.rejected + int(packet is None),
                recovered=snapshot.recovered + int(packet is not None and packet.recovered),
                accepted=snapshot.accepted + int(packet is not None),
                console_dropped=snapshot.console_dropped + dropped,
                latest=snapshot.latest if packet is None else packet,
                latest_time=snapshot.latest_time if packet is None else when,
                last_rejection=rejection or snapshot.last_rejection,
            )

    def _run(self, settings):
        error = ""
        try:
            ftdi = D2xx()
            try:
                ftdi.open(settings.location, settings.clock_khz)
                with self._lock:
                    if not self._stop.is_set():
                        self._snapshot = replace(self._snapshot, state="Acquiring")
                self._capture(ftdi, settings)
            except Exception as exc:
                error = str(exc) or type(exc).__name__
            finally:
                try:
                    ftdi.close()
                except Exception as exc:
                    error += ("; close: " if error else "Close: ") + str(exc)
        except Exception as exc:
            error = str(exc) or type(exc).__name__
        finally:
            with self._lock:
                self._snapshot = replace(
                    self._snapshot, state="Error" if error else "Disconnected", error=error
                )

    def _capture(self, ftdi, settings):
        size = frame_size(settings.payload_words)
        while not self._stop.is_set():
            raw = read_frame(ftdi, settings.cs, size)
            when = datetime.now().astimezone()
            try:
                packet = decode_frame(raw, settings.payload_words, settings.allow_recovery)
            except PacketError as exc:
                packet, rejection = None, str(exc)
            else:
                rejection = ""
            self._publish(when, raw, packet, rejection)
            self._stop.wait(settings.interval_s)
