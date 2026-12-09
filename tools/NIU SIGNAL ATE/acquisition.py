"""FTDI ownership and bounded communication between the worker and GUI."""

from collections import deque
from concurrent.futures import Future
from dataclasses import dataclass, replace
from datetime import datetime
from threading import Condition, Event, Lock, Thread
import sys
import time

from packet_decoder import BENCH_PAYLOAD_WORDS, HEADER, Packet, PacketError, decode_frame, frame_size
from read_niu_spi import DEFAULT_CLOCK_KHZ, D2xx, read_frame
from tx_encoder import encode_control_frame
from gpio_expander import DeviceStatus, GpioError, Mcp23s17
from shared_spi import BusRecoveryError, SharedSpi


TRANSFER_HZ = 5


@dataclass(frozen=True)
class Settings:
    location: int
    cs: int
    payload_words: int
    allow_recovery: bool
    clock_khz: int = DEFAULT_CLOCK_KHZ


@dataclass(frozen=True)
class Snapshot:
    session: int = 0
    state: str = "Disconnected"
    received: int = 0
    rejected: int = 0
    accepted: int = 0
    transmitted: int = 0
    tx_errors: int = 0
    last_tx_payload: bytes | None = None
    latest: Packet | None = None
    latest_time: datetime | None = None
    latest_exchange: int = 0
    started_exchange: int = 0
    last_rejection: str = ""
    error: str = ""


class Acquisition:
    """Keep the latest accepted packet and a bounded queue for the raw console."""

    def __init__(self):
        self._lock = Lock()
        self._changed = Condition(self._lock)
        self._stop = Event()
        self._thread = None
        self._snapshot = Snapshot()
        self._console = deque(maxlen=128)
        self._console_enabled = True
        self._settings = None
        self._cycle = None
        self._tx_sequence = 0
        self._tx_revision = 0
        self._completed_revision = 0
        self._revision_exchange = 0
        self._gpio_jobs = deque()
        self._gpio_states = {}

    def start(self, settings, *, tx_payload=None):
        if self.running:
            raise RuntimeError("Wait for the current capture to stop")
        if sys.platform != "win32":
            raise OSError("FTDI capture requires Windows and the D2XX driver")
        if tx_payload is not None:
            self._validate_payload(settings, tx_payload)
        self._stop.clear()
        with self._lock:
            self._snapshot = Snapshot(session=self._snapshot.session + 1, state="Connecting")
            self._console.clear()
            self._settings = settings
            self._cycle = tx_payload
            self._tx_revision = self._completed_revision = self._revision_exchange = 0
            self._gpio_states.clear()
            self._changed.notify_all()
        self._thread = Thread(target=self._run, args=(settings,), name="NIU SPI")
        self._thread.start()

    @property
    def running(self):
        return self._thread is not None and self._thread.is_alive()

    def stop(self):
        self._stop.set()
        with self._lock:
            self._cycle = None
            if self._snapshot.state in {"Connecting", "Acquiring"}:
                self._snapshot = replace(self._snapshot, state="Stopping")
            self._changed.notify_all()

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
                self._cycle = payload
                self._tx_revision += 1

    def snapshot(self):
        with self._lock:
            return self._snapshot

    def submit_gpio(self, request, session=None):
        future = Future()
        with self._lock:
            self._require_session(self._snapshot.session if session is None else session)
            if request.device.cs == self._settings.cs:
                raise GpioError(f"CS{request.device.cs} is reserved for the NIU")
            if len(self._gpio_jobs) >= 16:
                raise GpioError("GPIO request queue is full")
            self._gpio_jobs.append((request, future))
        return future

    def gpio_state(self, device):
        with self._lock:
            return self._gpio_states.get(device, DeviceStatus())

    def _service_gpio(self, bus, driver):
        with self._lock:
            if not self._gpio_jobs or self._stop.is_set():
                return
            request, future = self._gpio_jobs.popleft()
        if not future.set_running_or_notify_cancel():
            return
        try:
            readback = bus.gpio(lambda transfer: driver.execute(transfer, request))
        except (OSError, GpioError) as error:
            driver.invalidate(request.device)
            with self._lock:
                self._gpio_states[request.device] = DeviceStatus(error=str(error))
            future.set_exception(error)
            if isinstance(error, BusRecoveryError):
                raise
        else:
            with self._lock:
                self._gpio_states[request.device] = DeviceStatus(readback)
            future.set_result(readback)

    def patch_tx(self, session, offset, data):
        with self._lock:
            self._require_session(session)
            if self._cycle is None:
                raise ValueError("SET requires the 119-word control profile")
            self._cycle = self._cycle[:offset] + data + self._cycle[offset + len(data):]
            self._tx_revision += 1
            return self._tx_revision

    def _require_session(self, session):
        if self._snapshot.session != session or self._snapshot.state != "Acquiring":
            raise OSError(self._snapshot.error or "SPI acquisition is not running")

    def wait_for_exchange(self, session, cancel, timeout, *, revision=None, after=None):
        deadline = time.monotonic() + timeout
        with self._changed:
            while True:
                if cancel.is_set():
                    raise InterruptedError("Test execution stopped")
                self._require_session(session)
                if revision is not None and self._completed_revision >= revision:
                    return self._revision_exchange
                if revision is None and self._snapshot.latest is not None:
                    if after is None or self._snapshot.latest_exchange > after:
                        return self._snapshot.latest
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise TimeoutError("Timed out waiting for a control transfer" if revision is not None
                                       else "Timed out waiting for a fresh valid sensor frame")
                self._changed.wait(min(remaining, 0.1))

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

    def _publish(self, when, raw, tx, sent_control, packet, rejection, revision):
        with self._lock:
            snapshot = self._snapshot
            exchange = snapshot.received + 1
            if sent_control and revision > self._completed_revision:
                self._completed_revision = revision
                self._revision_exchange = exchange
            if self._console_enabled:
                self._console.append((when, raw, tx, sent_control))

            self._snapshot = replace(
                snapshot,
                received=exchange,
                transmitted=snapshot.transmitted + int(sent_control),
                last_tx_payload=tx[HEADER.size:-2] if sent_control else snapshot.last_tx_payload,
                rejected=snapshot.rejected + int(packet is None),
                accepted=snapshot.accepted + int(packet is not None),
                latest=snapshot.latest if packet is None else packet,
                latest_time=snapshot.latest_time if packet is None else when,
                latest_exchange=snapshot.latest_exchange if packet is None else exchange,
                last_rejection=rejection or snapshot.last_rejection,
            )
            self._changed.notify_all()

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
                self._cycle = None
                jobs = tuple(self._gpio_jobs)
                self._gpio_jobs.clear()
                self._snapshot = replace(
                    self._snapshot, state="Error" if error else "Disconnected", error=error
                )
                self._changed.notify_all()
            for _, future in jobs:
                if future.set_running_or_notify_cancel():
                    future.set_exception(OSError(error or "SPI acquisition stopped"))

    def _capture(self, ftdi, settings):
        size = frame_size(settings.payload_words)
        idle = bytes(size)
        bus = SharedSpi(ftdi, settings.clock_khz, transfer=read_frame)
        gpio = Mcp23s17()
        while not self._stop.is_set():
            started = time.monotonic()
            with self._lock:
                payload = self._cycle
                revision = self._tx_revision
                self._snapshot = replace(self._snapshot, started_exchange=self._snapshot.received + 1)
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
                        self._snapshot, tx_errors=self._snapshot.tx_errors + int(control)
                    )
                raise
            when = datetime.now().astimezone()
            try:
                packet = decode_frame(raw, settings.payload_words, settings.allow_recovery)
            except PacketError as exc:
                packet, rejection = None, str(exc)
            else:
                rejection = ""
            self._publish(when, raw, tx, control, packet, rejection, revision)
            self._service_gpio(bus, gpio)
            self._stop.wait(max(0, 1 / TRANSFER_HZ - (time.monotonic() - started)))
