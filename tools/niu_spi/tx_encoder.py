"""Processing-to-Signal control frames and the reference outputSense_t overlay."""

from dataclasses import dataclass
import math
import struct

from packet_decoder import BENCH_PAYLOAD_WORDS, SOURCE_PAYLOAD_WORDS, HEADER, crc16


@dataclass(frozen=True)
class TxField:
    name: str
    offset: int
    code: str
    group: str

    @property
    def type_name(self):
        return {"H": "uint16", "I": "uint32", "f": "float32"}[self.code]


# TI ARM EABI aligns float32 and uint32 to four bytes. Bytes 10–11 pad ibitCommand.
TX_FIELDS = (
    TxField("eti", 0, "H", "Status and BIT"),
    TxField("engineMode", 2, "H", "Status and BIT"),
    TxField("ibitCommand", 8, "H", "Status and BIT"),
    TxField("np", 12, "f", "Processing data"),
    TxField("ng", 16, "f", "Processing data"),
    *(TxField(f"command{i + 1}", 60 + 2 * i, "H", "Model A") for i in range(5)),
    *(TxField(f"spare1[{i}]", 4 + 2 * i, "H", "Reserved") for i in range(2)),
    *(TxField(f"spare2[{i}]", 20 + 4 * i, "I", "Reserved") for i in range(10)),
)


def encode_field(field, text):
    try:
        text = text.strip()
        if field.code == "f":
            value = float(text)
            if not math.isfinite(value):
                raise ValueError
        else:
            value = int(text, 16 if text.lower().startswith("0x") else 10)
        return struct.pack(">" + field.code, value)
    except (ValueError, OverflowError, struct.error) as error:
        raise ValueError(f"{field.name}: enter a valid {field.type_name} value") from error


def encode_payload(entries, words):
    if words not in (SOURCE_PAYLOAD_WORDS, BENCH_PAYLOAD_WORDS):
        raise ValueError(f"Unsupported payload size: {words} words")
    payload = bytearray(words * 2)
    for field in TX_FIELDS:
        data = encode_field(field, entries[field.name])
        payload[field.offset:field.offset + len(data)] = data
    return bytes(payload)


def encode_control_frame(payload, sequence):
    if len(payload) not in (SOURCE_PAYLOAD_WORDS * 2, BENCH_PAYLOAD_WORDS * 2):
        raise ValueError("Invalid control payload size")
    header = HEADER.pack(0x5A5A, 1, 2, 2, len(payload) // 2, sequence >> 16, sequence & 0xFFFF)
    frame = header + payload
    return frame + struct.pack(">H", crc16(frame))
