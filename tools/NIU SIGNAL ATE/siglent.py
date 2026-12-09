"""SDG3000X SCPI commands shared by raw TCP and USBTMC."""

import ipaddress
import math
import re
import socket
from dataclasses import dataclass, replace

TIMEOUT = 2.0
USB_PATTERN = "USB?*::INSTR"


def ethernet_endpoint(address, port):
    try:
        address = str(ipaddress.ip_address(address.strip()))
        port = int(port)
        if not 1 <= port <= 65535:
            raise ValueError
    except ValueError as exc:
        raise ValueError("Enter an instrument IP address and a port from 1 to 65535.") from exc
    return address, port


class TcpConnection:
    def __init__(self, address, port):
        self.socket = socket.create_connection((address, port), timeout=TIMEOUT)
        self.buffer = b""

    def write(self, command):
        self.socket.sendall((command + "\n").encode("ascii"))

    def query(self, command):
        self.write(command)
        while b"\n" not in self.buffer:
            chunk = self.socket.recv(4096)
            if not chunk:
                raise OSError("Instrument closed the TCP connection.")
            self.buffer += chunk
            if len(self.buffer) > 65536:
                raise OSError("Instrument reply exceeded 64 KiB.")
        line, self.buffer = self.buffer.split(b"\n", 1)
        return line.decode("ascii").strip()

    def close(self):
        self.socket.close()


def visa_manager():
    try:
        import pyvisa
    except ImportError as exc:
        raise RuntimeError("USB requires PyVISA. Install it with py -m pip install pyvisa.") from exc
    try:
        return pyvisa.ResourceManager()
    except (OSError, ValueError) as exc:
        raise RuntimeError("VISA backend unavailable. Install NI-VISA or another VISA runtime.") from exc


def usb_instruments():
    manager = visa_manager()
    try:
        return manager.list_resources(USB_PATTERN)
    finally:
        manager.close()


class UsbConnection:
    def __init__(self, resource):
        self.manager = visa_manager()
        try:
            self.instrument = self.manager.open_resource(
                resource, open_timeout=int(TIMEOUT * 1000), timeout=int(TIMEOUT * 1000),
                read_termination="\n", write_termination="\n",
            )
        except Exception:
            self.manager.close()
            raise

    def write(self, command):
        self.instrument.write(command)

    def query(self, command):
        return self.instrument.query(command).strip()

    def close(self):
        try:
            self.instrument.close()
        finally:
            self.manager.close()


@dataclass(frozen=True)
class Sine:
    frequency: float
    amplitude: float
    phase: float

    @classmethod
    def from_inputs(cls, frequency, amplitude, phase):
        try:
            values = tuple(map(float, (frequency, amplitude, phase)))
        except ValueError as exc:
            raise ValueError("Frequency, amplitude and phase must be numbers.") from exc
        frequency, amplitude, phase = values
        if not all(map(math.isfinite, values)) or frequency <= 0 or amplitude <= 0 or not 0 <= phase <= 360:
            raise ValueError("Enter positive finite frequency and amplitude, and phase from 0 to 360°.")
        return cls(*values)

    def matches(self, other):
        return (other is not None
                and math.isclose(self.frequency, other.frequency, rel_tol=5e-6)
                and math.isclose(self.amplitude, other.amplitude, rel_tol=5e-6)
                and abs(math.remainder(self.phase - other.phase, 360)) <= 0.001)


@dataclass(frozen=True)
class ChannelState:
    waveform: str
    sine: Sine | None
    output: bool


def fields(reply):
    parts = [item.strip() for item in reply.split(",")]
    if len(parts) % 2:
        raise ValueError(f"Malformed SCPI fields: {reply!r}")
    return dict(zip(parts[::2], parts[1::2]))


def reading(value, unit):
    value = value.strip().upper()
    if unit and value.endswith(unit):
        value = value[:-len(unit)]
    result = float(value)
    if not math.isfinite(result):
        raise ValueError("Non-finite SCPI reading.")
    return result


class Siglent:
    def __init__(self, connection):
        self.connection = connection

    def close(self):
        self.connection.close()

    def _query(self, command):
        try:
            return self.connection.query(command).strip()
        except Exception as exc:
            raise OSError(f"{command}: {exc}") from exc

    def _write(self, command):
        try:
            self.connection.write(command)
        except Exception as exc:
            raise OSError(f"{command}: {exc}") from exc

    def identify(self):
        reply = self._query("*IDN?")
        parts = [part.strip().upper() for part in reply.split(",")]
        if (len(parts) < 4 or parts[0] not in {"SIGLENT TECHNOLOGIES", "SIGLENT", "*IDN"}
                or not any(re.fullmatch(r"SDG3\d{3}X(?:-E)?", part) for part in parts[1:3])
                or (parts[0] == "*IDN" and parts[1] != "SDG")):
            raise ValueError(f"Expected a Siglent SDG3000X, received {reply!r}.")
        return reply

    def _read_output(self, channel):
        command = f"C{channel}:OUTP"
        reply = self._query(command + "?")
        output = reply.removeprefix(command + " ").split(",", 1)[0].strip()
        if not reply.startswith(command + " ") or output not in {"ON", "OFF"}:
            raise ValueError(f"Unexpected {command}? response: {reply!r}")
        return output == "ON"

    def read_channel(self, channel):
        command = f"C{channel}:BSWV"
        reply = self._query(command + "?")
        try:
            if not reply.startswith(command + " "):
                raise ValueError
            params = fields(reply[len(command) + 1:])
            waveform = params["WVTP"]
            sine = None
            if waveform == "SINE":
                sine = Sine(reading(params["FRQ"], "HZ"), reading(params["AMP"], "V"),
                            reading(params["PHSE"], "°"))
        except (KeyError, ValueError) as exc:
            raise ValueError(f"Unexpected {command}? response: {reply!r}") from exc
        return ChannelState(waveform, sine, self._read_output(channel))

    def apply(self, channel, sine):
        reply = self._query("G1:COUP?")
        switches = fields(reply.removeprefix("G1:COUP "))
        if any(switches.get(key) != "OFF" for key in ("TRACE", "FCOUP", "PCOUP", "ACOUP")):
            return None, "Turn off channel tracking and frequency, phase and amplitude coupling on the generator before applying."
        output = self._read_output(channel)
        for key, value in (("WVTP", "SINE"), ("FRQ", format(sine.frequency, ".12g")),
                           ("AMP", format(sine.amplitude, ".12g")), ("PHSE", format(sine.phase, ".12g"))):
            self._write(f"C{channel}:BSWV {key},{value}")
        state = self.read_channel(channel)
        if state.output != output:
            restored = self._set_output(channel, output)
            state = replace(state, output=restored)
            if restored != output:
                return state, f"CH{channel} output changed during Apply and could not be restored."
        if not sine.matches(state.sine):
            return state, f"CH{channel} readback differs from the request. Check the instrument limits and settings."
        return state, ""

    def _set_output(self, channel, enabled):
        self._write(f"C{channel}:OUTP {'ON' if enabled else 'OFF'}")
        return self._read_output(channel)

    def set_output(self, channel, enabled):
        if enabled:
            state = self.read_channel(channel)
            if state.waveform != "SINE":
                return state.output, f"Apply a sine wave to CH{channel} before enabling its output."
        output = self._set_output(channel, enabled)
        message = "" if output == enabled else f"CH{channel} did not confirm the requested output state."
        return output, message
