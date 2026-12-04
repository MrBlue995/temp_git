"""FTDI ownership and bounded communication between the worker and GUI."""

from collections import deque
from dataclasses import dataclass, replace
from datetime import datetime
from threading import Event, Lock, Thread
import sys
import time

from packet_decoder import BENCH_PAYLOAD_WORDS, Packet, PacketError, decode_frame, frame_size
from read_niu_spi import DEFAULT_CLOCK_KHZ, D2xx, read_frame
from tx_encoder import encode_control_frame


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
    transmitted: int = 0
    tx_errors: int = 0
    rx_errors: int = 0
    last_tx: bytes | None = None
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
        self._settings = None
        self._pending = None
        self._cycle = None
        self._tx_sequence = 0

    def start(self, settings, *, cycle=None):
        if self.running:
            raise RuntimeError("Wait for the current capture to stop")
        if sys.platform != "win32":
            raise OSError("FTDI capture requires Windows and the D2XX driver")
        if cycle is not None:
            self._validate_payload(settings, cycle[0])
        self._stop.clear()
        with self._lock:
            self._snapshot = Snapshot(state="Connecting")
            self._console.clear()
            self._settings = settings
            self._pending = None
            self._cycle = cycle
        self._thread = Thread(target=self._run, args=(settings,), name="NIU SPI")
        self._thread.start()

    @property
    def running(self):
        return self._thread is not None and self._thread.is_alive()

    def stop(self):
        self._stop.set()
        self.stop_tx()
        with self._lock:
            if self._snapshot.state in {"Connecting", "Acquiring"}:
                self._snapshot = replace(self._snapshot, state="Stopping")

    def submit_tx(self, payload, *, period=None):
        with self._lock:
            if self._snapshot.state != "Acquiring" or self._stop.is_set():
                raise ValueError("Start communication before sending")
            self._validate_payload(self._settings, payload)
            if self._pending is not None or self._cycle is not None:
                raise ValueError("A frame is already queued or cyclic TX is active")
            if period is None:
                self._pending = payload
            else:
                self._cycle = (payload, period)

    @staticmethod
    def _validate_payload(settings, payload):
        if settings.payload_words != BENCH_PAYLOAD_WORDS:
            raise ValueError("Live TX is available with the 119-word bench profile")
        if len(payload) != settings.payload_words * 2:
            raise ValueError("TX payload length doesn't match the active profile")

    @property
    def cyclic(self):
        with self._lock:
            return self._cycle is not None

    def update_cyclic_payload(self, payload):
        with self._lock:
            if self._cycle is not None and not self._stop.is_set():
                self._validate_payload(self._settings, payload)
                self._cycle = (payload, self._cycle[1])

    def stop_tx(self):
        with self._lock:
            self._pending = self._cycle = None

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

    def _publish(self, when, raw, tx, sent_control, packet, rejection):
        with self._lock:
            snapshot = self._snapshot
            dropped = 0
            if self._console_enabled:
                dropped = int(len(self._console) == self._console.maxlen)
                self._console.append((when, raw, tx, sent_control))

            self._snapshot = replace(
                snapshot,
                received=snapshot.received + 1,
                transmitted=snapshot.transmitted + int(sent_control),
                last_tx=tx if sent_control else snapshot.last_tx,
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
                self._pending = self._cycle = None
                self._snapshot = replace(
                    self._snapshot, state="Error" if error else "Disconnected", error=error
                )

    def _capture(self, ftdi, settings):
        size = frame_size(settings.payload_words)
        idle = bytes(size)
        while not self._stop.is_set():
            started = time.monotonic()
            with self._lock:
                payload, period = self._cycle or (self._pending, settings.interval_s)
                self._pending = None
            control = payload is not None
            try:
                if control:
                    tx = encode_control_frame(payload, self._tx_sequence)
                    raw = read_frame(ftdi, settings.cs, size, tx=tx)
                    self._tx_sequence = (self._tx_sequence + 1) & 0xFFFFFFFF
                else:
                    tx = idle
                    raw = read_frame(ftdi, settings.cs, size)
            except Exception:
                with self._lock:
                    self._snapshot = replace(
                        self._snapshot, tx_errors=self._snapshot.tx_errors + int(control),
                        rx_errors=self._snapshot.rx_errors + 1
                    )
                raise
            when = datetime.now().astimezone()
            try:
                packet = decode_frame(raw, settings.payload_words, settings.allow_recovery)
            except PacketError as exc:
                packet, rejection = None, str(exc)
            else:
                rejection = ""
            self._publish(when, raw, tx, control, packet, rejection)
            self._stop.wait(max(0, period - (time.monotonic() - started)) if control else period)
