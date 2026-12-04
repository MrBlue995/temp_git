"""MibSPI2 v1 frame validation and PrivateNIU sensor decoding."""

from dataclasses import dataclass
import struct

from sensor_layout import FIELDS


SOURCE_PAYLOAD_WORDS = 100
BENCH_PAYLOAD_WORDS = 119
HEADER = struct.Struct(">7H")
VALUE_FORMATS = {"i16": struct.Struct(">h"), "u16": struct.Struct(">H"),
                 "u32": struct.Struct(">I")}


def frame_size(payload_words):
    return HEADER.size + payload_words * 2 + 2


class PacketError(ValueError):
    """The captured bytes do not form the configured sensor frame."""


@dataclass(frozen=True)
class Packet:
    sequence: int
    recovered: bool
    values: tuple[int, ...]


def crc16(data):
    """Reflected 0xA001, seed 0xFFFF, high byte of every SPI word first."""
    crc = 0xFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ (0xA001 if crc & 1 else 0)
    return crc


def _read_values(payload):
    values = []
    for field in FIELDS:
        value = VALUE_FORMATS[field.kind].unpack_from(payload, field.offset)[0]
        if field.bit is not None:
            value = (value >> field.bit) & 1
        values.append(value)
    return tuple(values)


def decode_frame(raw, payload_words=SOURCE_PAYLOAD_WORDS, allow_recovery=False):
    if payload_words not in (SOURCE_PAYLOAD_WORDS, BENCH_PAYLOAD_WORDS):
        raise PacketError(f"Unsupported sensor payload size: {payload_words} words")
    expected_size = frame_size(payload_words)
    if len(raw) != expected_size:
        raise PacketError(f"Transfer length {len(raw)} B, expected {expected_size} B")

    frame = raw
    recovered = raw.startswith((b"\x2d\x2d", b"\xad\x2d"))
    if recovered:
        # Drop the extra leading sample (0 or 1). The final bit was not captured.
        shifted = int.from_bytes(raw, "big") << 1
        frame = shifted.to_bytes(len(raw) + 1, "big")[1:]

    magic, version, kind, direction, words, seq_high, seq_low = HEADER.unpack_from(frame)
    if magic != 0x5A5A:
        raise PacketError(f"Header 0x{magic:04X}, expected 0x5A5A")
    if (version, kind, direction) != (1, 1, 1):
        raise PacketError(f"Unexpected version/type/direction {version}/{kind}/{direction}")
    if words != payload_words:
        hint = " after a one-bit shift" if recovered else ""
        raise PacketError(
            f"Header advertises {words} words{hint}, profile expects {payload_words}"
        )
    if recovered and not allow_recovery:
        raise PacketError("Possible 1-bit shift. Enable recovery to check the remaining 15 CRC bits.")

    wire_crc = int.from_bytes(frame[-2:], "big")
    expected_crc = crc16(frame[:-2])
    mask = 0xFFFE if recovered else 0xFFFF
    if (wire_crc & mask) != (expected_crc & mask):
        prefix = "15-bit CRC after shift" if recovered else "CRC"
        raise PacketError(f"{prefix} mismatch (received 0x{wire_crc & mask:04X}, "
                          f"expected 0x{expected_crc & mask:04X})")

    # Both profiles start with the inputSensor_t overlay. Extra words are covered
    # by the CRC, and only the named fields in the reference schema are decoded.
    values = _read_values(frame[HEADER.size:-2])
    return Packet(seq_high << 16 | seq_low, recovered, values)
