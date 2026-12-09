"""Own the native driver and synchronize bus buffers with the ATP signal store."""

from threading import Event, Lock, Thread
from time import monotonic

from mil1553 import decode_fields, encode_fields, field_address
from mil1553_drivers import AimDriver, ExcaliburDriver
from shared_memory import SignalMemory


DRIVERS = {"AIM": AimDriver, "Excalibur": ExcaliburDriver}


class LiveMemory(SignalMemory):
    def __init__(self, path, icd):
        super().__init__(path, None, None)
        self.rx_expiry = {}
        self.rx_bytes = {}
        self.flags = set()
        self.flag_versions = {}
        self.is_online = False
        for channel in icd.channels:
            expiry = max(0.5, 2.5 * channel.major_us / 1e6)
            for transfer in channel.transfers.values():
                if transfer.flag is not None and transfer.direction == "BC_TO_RT":
                    self.flags.add(transfer.flag)
                if transfer.direction == "RT_TO_BC":
                    for field in transfer.fields:
                        address = field_address(field, self)
                        for offset in range(field.size):
                            self.rx_expiry[address + offset] = expiry
            self.flags.update(frame.flag for frame in channel.acyclic)
        for flag in self.flags:
            self.write_raw(flag, b"\0")

    def current(self, signal, *, missing_ok=False):
        with self.lock:
            if not self.is_online:
                if missing_ok:
                    return None
                raise OSError("1553 shared memory is disconnected")
            now = monotonic()
            for address in range(signal.offset, signal.offset + signal.size):
                if address in self.rx_expiry and now - self.rx_bytes.get(address, -float("inf")) > self.rx_expiry[address]:
                    if missing_ok:
                        return None
                    raise OSError(f"{signal.name}: no current 1553 value")
            return self.read(signal)

    def validate_write(self, signal):
        if not self.is_online:
            raise OSError("1553 shared memory is disconnected")
        if any(address in self.rx_expiry for address in range(signal.offset, signal.offset + signal.size)):
            raise ValueError(f"{signal.name} is owned by a 1553 receive transfer")

    def write(self, signal, data):
        with self.lock:
            super().write(signal, data)
            if signal.offset in self.flags:
                self.flag_versions[signal.offset] = self.flag_versions.get(signal.offset, 0) + 1

    def pending(self, address):
        if address is not None and self.read_raw(address, 1) == b"\1":
            return self.flag_versions.get(address, 0)
        return None

    def acknowledge(self, address, version):
        with self.lock:
            if self.flag_versions.get(address, 0) == version:
                self.write_raw(address, b"\0")

    def receive(self, transfer, words):
        values = decode_fields(transfer, words, self)
        now = monotonic()
        with self.lock:
            for address, raw in values.items():
                self.write_raw(address, raw)
                self.rx_bytes.update((address + offset, now) for offset in range(len(raw)))
            if transfer.flag is not None and transfer.flag not in self.flags:
                self.write_raw(transfer.flag, b"\1")


class BusService:
    def __init__(self, icd, memory, config, adapter, *, driver=None):
        self.icd, self.memory, self.config, self.adapter = icd, memory, config, adapter
        self.open_driver = DRIVERS[adapter] if driver is None else driver
        self.cancel = Event()
        self.state_lock = Lock()
        self._state = "Connecting"
        self.thread = Thread(target=self.run, name="1553 controller")
        self.sent = {}
        self.last_rx = None

    @property
    def state(self):
        with self.state_lock:
            return self._state

    def set_state(self, state):
        with self.state_lock:
            self._state = state

    def start(self):
        self.thread.start()

    def stop(self):
        self.cancel.set()
        with self.memory.lock:
            self.memory.is_online = False

    def initial_words(self):
        return {(channel.stream, transfer.name): encode_fields(transfer, self.memory)
                for channel in self.icd.channels for transfer in channel.transfers.values()
                if transfer.direction == "BC_TO_RT"}

    def cycle(self, driver):
        for channel in self.icd.channels:
            for transfer in channel.transfers.values():
                if self.cancel.is_set():
                    return
                if transfer.direction == "BC_TO_RT":
                    with self.memory.lock:
                        version = self.memory.pending(transfer.flag)
                        words = encode_fields(transfer, self.memory) if version is not None else ()
                    if version is not None:
                        self.upload(driver, channel, transfer, words)
                        self.memory.acknowledge(transfer.flag, version)
            for frame in sorted(channel.acyclic, key=lambda item: not item.high_priority):
                if self.cancel.is_set():
                    return
                with self.memory.lock:
                    version = self.memory.pending(frame.flag)
                    staged = [(transfer, encode_fields(transfer, self.memory)) for name in frame.transfers
                              if (transfer := channel.transfers[name]).direction == "BC_TO_RT"] if version is not None else []
                if version is None:
                    continue
                for transfer, words in staged:
                    self.upload(driver, channel, transfer, words)
                driver.send(channel, frame)
                self.memory.acknowledge(frame.flag, version)
                # Send at most one acyclic frame per channel per cycle.
                break
            for transfer in channel.transfers.values():
                if self.cancel.is_set():
                    return
                if transfer.direction == "RT_TO_BC":
                    words = driver.read(channel, transfer)
                    if words is not None:
                        self.memory.receive(transfer, words)
                        self.last_rx = monotonic()

    def upload(self, driver, channel, transfer, words):
        key = channel.stream, transfer.name
        if self.sent.get(key) != words:
            driver.write(channel, transfer, words)
            self.sent[key] = words

    def run(self):
        driver = None
        outcome = "Disconnected"
        try:
            self.sent = self.initial_words()
            driver = self.open_driver(self.icd, self.config, self.sent)
            with self.memory.lock:
                self.memory.is_online = not self.cancel.is_set()
            max_age = max(0.5, max(channel.major_us for channel in self.icd.channels) * 2.5e-6)
            while not self.cancel.is_set():
                self.cycle(driver)
                fresh = self.last_rx is not None and monotonic() - self.last_rx <= max_age
                self.set_state("Receiving" if fresh else "Connected · waiting for 1553 replies")
                self.cancel.wait(0.02)
        except Exception as error:
            outcome = f"{self.adapter}: {error}"
        finally:
            with self.memory.lock:
                self.memory.is_online = False
            if driver is not None:
                try:
                    driver.close()
                except Exception as error:
                    outcome = f"{outcome} · close: {error}"
            self.set_state(outcome)
