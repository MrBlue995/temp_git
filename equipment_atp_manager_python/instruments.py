"""Network instrument adapters for the legacy PSU and oscilloscope dialects."""

from contextlib import contextmanager
import math
import re
import socket
import time


MEASUREMENTS = {
    "AMPLITUDE_V": ("AMPLITUDE", "MEAN"),
    "FREQ_HZ": ("FREQUENCY", "MEAN"),
    "RISE_TIME_S": ("RISETIME", "MEAN"),
    "FALL_TIME_S": ("FALLTIME", "MEAN"),
    "VOLTAGE_MAX_V": ("MAXIMUM", "MAXimum"),
    "VOLTAGE_MIN_V": ("MINIMUM", "MINimum"),
    "VOLTAGE_VPP_V": ("PK2PK", "MEAN"),
    "VOLTAGE_AVG_V": ("MEAN", "MEAN"),
    "VOLTAGE_RMS_V": ("RMS", "MEAN"),
    "POS_OVERSHOOT_PC": ("POVERSHOOT", "MAXimum"),
    "NEG_OVERSHOOT_PC": ("NOVERSHOOT", "MINimum"),
}


def finite(value):
    number = float(value)
    if not math.isfinite(number):
        raise ValueError(f"Expected a finite number, got {value!r}")
    return number


def fields(data, count):
    if not re.fullmatch(r"(?:\[[^\[\]]+\]){" + str(count) + "}", data.strip()):
        raise ValueError(f"Expected {count} bracketed values in Data")
    return re.findall(r"\[([^\[\]]+)\]", data)


def limits(low, high):
    result = finite(low), finite(high)
    if result[0] > result[1]:
        raise ValueError("Lower limit exceeds upper limit")
    return result


def checked(actual, bounds, unit=""):
    display = f"{actual:g}{unit}"
    return display, "" if bounds[0] <= actual <= bounds[1] else f"Expected [{bounds[0]:g}, {bounds[1]:g}]{unit}"


@contextmanager
def connection(host, port, device):
    if not host or not port:
        raise OSError(f"{device}: enter an address and port in the configuration")
    try:
        with socket.create_connection((host, int(port)), timeout=2) as stream:
            yield stream
    except InterruptedError:
        raise
    except OSError as error:
        raise OSError(f"{device} unavailable at {host}:{port}: {error}") from error


def request(stream, command, suffix):
    stream.sendall((command + "\n").encode("ascii"))
    reply = bytearray()
    deadline = time.monotonic() + 2
    while not reply.endswith(suffix):
        remaining = deadline - time.monotonic()
        if remaining <= 0:
            raise TimeoutError("Timed out waiting for the instrument reply")
        stream.settimeout(remaining)
        piece = stream.recv(4096)
        if not piece:
            raise OSError("Connection closed before the instrument reply")
        reply.extend(piece)
        if len(reply) > 65536:
            raise OSError("Instrument reply exceeds 64 KiB")
    return bytes(reply[:-len(suffix)]).decode("ascii").strip()


class PowerSupply:
    def __init__(self, config):
        self.config = config

    def execute(self, step):
        side = "Primary" if "PRIMARY_" in step.command else "Secondary"
        host = self.config.get("PSU_SETTINGS", f"{side}PsuIPAddress")
        port = self.config.get("PSU_SETTINGS", "PsuPort", "8003")
        if self.config.get("INSTRUMENTS", "PSUEnable", "0") != "1":
            raise OSError("PSU disabled in configuration (INSTRUMENTS / PSUEnable)")
        bounds = None
        command = None
        if step.command.endswith("_OUTPUT"):
            if step.data.strip() not in {"0", "1"}:
                raise ValueError("PSU output Data must be 0 or 1")
            command = f"OUTP:STAT {step.data.strip()}"
        elif step.command.endswith("_VOLTAGE"):
            command = f"VOLT {finite(step.data):.4f}"
        elif step.command.startswith("CHECK_"):
            bounds = limits(*fields(step.data, 2))

        with connection(host, port, f"{side} PSU") as stream:
            if command:
                stream.sendall((command + "\n").encode("ascii"))
                reply = request(stream, "SYSTEM:ERROR?", b"\n")
                if int(reply.split(",", 1)[0]) != 0:
                    raise OSError(f"{side} PSU rejected the command: {reply}")
                return "", ""
            current = finite(request(stream, "MEAS:CURR?", b"\n"))
        return checked(current, bounds, " A") if bounds else (f"{current:g} A", "")


class Oscilloscope:
    def __init__(self, config, cancel=None):
        self.cancel = cancel
        self.host = config.get("OSCILLOSCOPE_SETTINGS", "OscilloscopeIPAddress")
        self.port = config.get("OSCILLOSCOPE_SETTINGS", "OscilloscopePort", "4000")
        self.measurements = {}
        self.active_channel = None

    @contextmanager
    def open(self):
        with connection(self.host, self.port, "Oscilloscope") as stream:
            # The legacy socket service can send a welcome banner and prompt on connect.
            stream.settimeout(0.25)
            deadline = time.monotonic() + 1
            reply = bytearray()
            while time.monotonic() < deadline:
                try:
                    piece = stream.recv(4096)
                except TimeoutError:
                    break
                if not piece:
                    raise OSError("Oscilloscope closed the connection during setup")
                reply.extend(piece)
                if reply.endswith(b"> "):
                    break
                if len(reply) > 65536:
                    raise OSError("Oscilloscope banner exceeds 64 KiB")
            stream.settimeout(2)
            yield stream

    @staticmethod
    def channel(value):
        channel = int(value)
        if not 1 <= channel <= 4:
            raise ValueError("Oscilloscope channel must be 1–4")
        return channel

    @staticmethod
    def delete_measurements(channel):
        commands = ";".join(f':measurement:delete "meas{n}"' for n in range(1, 12))
        return f"display:select:source ch{channel};{commands}"

    def execute(self, step):
        command, data = step.command, step.data
        if command.startswith(("GET_", "CHECK_")):
            values = fields(data, 3 if command.startswith("CHECK_") else 1)
            channel = self.channel(values[0])
            metric = command.split("_", 1)[1]
            if channel not in self.measurements:
                raise ValueError(f"Run READ_ACQUISITION for oscilloscope channel {channel} first")
            actual = self.measurements[channel][metric]
            return checked(actual, limits(*values[1:])) if len(values) == 3 else (f"{actual:g}", "")

        if command == "CONFIG_TIMEBASE":
            wire = f"horizontal:mode:scale {finite(data):g}"
        elif command == "CONFIG_CH":
            channel, scale, offset, enabled = fields(data, 4)
            channel = self.channel(channel)
            if enabled not in {"0", "1"}:
                raise ValueError("Oscilloscope channel state must be 0 or 1")
            prefix = f"display:waveview1:ch{channel}"
            wire = (f"{prefix}:state {enabled};:{prefix}:vertical:scale {finite(scale):g};"
                    f":{prefix}:vertical:position {finite(offset):g}")
        elif command == "CONFIG_TRIGGER":
            channel, level, slope, mode = fields(data, 4)
            channel = self.channel(channel)
            slopes = {"R": "rise", "F": "fall", "E": "either"}
            modes = {"A": "auto", "N": "normal"}
            if slope.upper() not in slopes or mode.upper() not in modes:
                raise ValueError("Trigger slope must be R/F/E and mode A/N")
            wire = (f"trigger:A:edge:source ch{channel};:trigger:A:level:ch{channel} {finite(level):g};"
                    f":trigger:A:mode {modes[mode.upper()]};:trigger:A:edge:slope {slopes[slope.upper()]}")
        else:
            channel = self.channel(data)
            with self.open() as stream:
                return self.acquire(stream, command, channel)

        with self.open() as stream:
            request(stream, wire, b"> ")
        return "", ""

    def acquire(self, stream, command, channel):
        if command == "READ_ACQUISITION":
            if channel != self.active_channel:
                raise ValueError(f"Initialize acquisition on channel {channel} first")
            self.measurements.pop(channel, None)
            readings = {}
            for index, (metric, (_, statistic)) in enumerate(MEASUREMENTS.items(), 1):
                if self.cancel is not None and self.cancel.is_set():
                    raise InterruptedError("Stopped by operator")
                query = f"MEASUrement:MEAS{index}:RESUlts:CURRentacq:{statistic}?"
                reading = finite(request(stream, query, b"> ").split()[0])
                if abs(reading) >= 9.9e37:
                    raise ValueError(f"Oscilloscope reported an invalid {metric} reading")
                readings[metric] = reading
            self.measurements[channel] = readings
        else:
            request(stream, self.delete_measurements(channel), b"> ")
            self.active_channel = None
            self.measurements.pop(channel, None)
            if command == "INIT_ACQUISITION":
                add = ";".join(f":measurement:addmeas {key}" for key, _ in MEASUREMENTS.values())
                request(stream, f"display:select:source ch{channel};:acquire:state RUN;{add}", b"> ")
                self.active_channel = channel
        return "", ""
