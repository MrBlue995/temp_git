"""MIL-STD-1553 bus-controller ICD and shared-memory codec."""

from dataclasses import dataclass
from pathlib import Path
import struct

from files import read_xml


def text(node, tag, default=None):
    value = node.findtext(tag, default)
    if value is None or not value.strip():
        raise ValueError(f"{node.tag} requires {tag}")
    return value.strip()


def number(node, tag, default=None, base=10):
    return int(text(node, tag, default), base)


@dataclass(frozen=True)
class Field:
    word: int
    start: int
    bits: int
    address: int
    size: int
    coding: int
    datatype: int
    scale: float
    offset: float
    byte_offset: int

    @property
    def mask(self):
        return (1 << self.bits) - 1

    def raw(self, word):
        return (word >> self.start) & self.mask


@dataclass(frozen=True)
class Transfer:
    name: str
    direction: str
    bus: str
    rt: int
    subaddress: int
    words: int
    flag: int | None
    fields: tuple[Field, ...]


@dataclass(frozen=True)
class Frame:
    name: str
    transfers: tuple[str, ...]
    gap: int = 0
    flag: int | None = None
    high_priority: bool = False


@dataclass(frozen=True)
class Channel:
    stream: int
    transfers: dict[str, Transfer]
    minor: tuple[Frame, ...]
    acyclic: tuple[Frame, ...]
    major_us: int
    executions: int


@dataclass(frozen=True)
class Icd:
    address: str
    module: int
    channels: tuple[Channel, ...]


def get_flag(node):
    value = node.findtext("SHMEM_FLAG_ADDRESS")
    return int(value, 16) if value and value.strip() else None


def load_icd(path):
    root = read_xml(Path(path))
    interface = root if root.tag == "IF_MIL_STD_1553" else root.find("IF_MIL_STD_1553")
    if interface is None:
        raise ValueError("The ICD has no IF_MIL_STD_1553 section")
    channels = tuple(load_channel(node) for node in interface.findall("M1553_CHANNELS/M1553_CHANNEL"))
    if not channels or len({channel.stream for channel in channels}) != len(channels):
        raise ValueError("The ICD must define unique 1553 channels")
    module = number(interface, "MODULE", "1")
    if module < 1:
        raise ValueError("ICD MODULE must be one-based")
    return Icd(interface.findtext("IP_ADDRESS", "").strip(), module, channels)


def get_index(items):
    result = {item.name: item for item in items}
    if not result or len(result) != len(items):
        raise ValueError("Expected unique named ICD entries")
    return result


def load_channel(node):
    stream = number(node, "CH_ID")
    if not 1 <= stream <= 8:
        raise ValueError("1553 CH_ID must be 1–8")
    bc = node.find("BUS_CONTROLLER")
    if bc is None or node.find("REMOTE_TERMINAL") is not None:
        raise ValueError("Only low-speed 1553 bus-controller channels are implemented")
    transfers = get_index(tuple(load_transfer(t) for t in bc.findall("TRANSFERS/TRANSFER")))
    minor = get_index(tuple(load_frame(f, "MINOR", transfers) for f in bc.findall("MINOR_FRAMES/MINOR_FRAME")))
    acyclic = tuple(load_frame(f, "ACYCLIC", transfers) for f in bc.findall("ACYCLIC_FRAMES/ACYCLIC_FRAME"))
    if acyclic:
        get_index(acyclic)
    major = bc.find("MAJOR_FRAME")
    if major is None:
        raise ValueError("Expected MAJOR_FRAME")
    sequence = tuple(text(major_node, ".") for major_node in
                     major.findall("MAJOR_FRAME_MINOR_FRAMES/MAJOR_FRAME_MINOR_FRAME_NAME"))
    if not sequence or any(name not in minor for name in sequence):
        raise ValueError("Major frame refers to a missing minor frame")
    period = number(major, "MAJOR_FRAME_TIME_USEC")
    executions = number(major, "NUMBER_OF_EXECUTIONS", "0")
    if period <= 0 or not 0 <= executions <= 0x7fffffff:
        raise ValueError("Invalid major frame period or execution count")
    return Channel(stream, transfers, tuple(minor[name] for name in sequence), acyclic, period, executions)


def load_frame(node, kind, transfers):
    name = text(node, f"{kind}_FRAME_NAME")
    names = tuple(text(entry, ".") for entry in
                  node.findall(f"{kind}_FRAME_TRANSFERS/{kind}_FRAME_TRANSFER_NAME"))
    if not names or any(item not in transfers for item in names):
        raise ValueError(f"{name}: frame refers to a missing transfer")
    if kind == "MINOR":
        gap = number(node, "MINOR_FRAME_TIME_USEC")
        if gap < 0:
            raise ValueError(f"{name}: invalid minor frame time")
        return Frame(name, names, gap=gap)
    flag = get_flag(node)
    if flag is None:
        raise ValueError(f"{name}: acyclic frame needs a shared-memory flag")
    priority = node.findtext("FRAME_PRIORITY", "LOW").strip()
    if priority not in {"LOW", "HIGH"}:
        raise ValueError(f"{name}: expected LOW or HIGH priority")
    return Frame(name, names, flag=flag, high_priority=priority == "HIGH")


def load_transfer(node):
    name = text(node, "TRANSFER_NAME")
    direction = text(node, "TRANSFER_TYPE")
    bus = text(node, "BUS_TYPE")
    if direction not in {"RT_TO_BC", "BC_TO_RT"} or bus not in {"PRIMARY_ONLY", "SECONDARY_ONLY", "BOTH"}:
        raise ValueError(f"{name}: unsupported direction or bus type")
    side = "TX" if direction == "RT_TO_BC" else "RX"
    rt = number(node, f"{side}_RT_ADDRESS")
    subaddress = number(node, f"{side}_RT_SUBADDRESS_MODECODE")
    count = number(node, "WORDCOUNT_MODECODE") or 32
    if not 0 <= rt <= 30 or not 1 <= subaddress <= 30 or not 1 <= count <= 32:
        raise ValueError(f"{name}: expected a data-word transfer for a unicast RT and data subaddress")
    fields = []
    for field in node.findall("MSG_FIELDS/FIELD"):
        entry = Field(number(field, "DATA_WORD"), number(field, "BIT_START"),
                      number(field, "BIT_LEN"), number(field, "SHMEM_ADDRESS", base=16),
                      number(field, "SHMEM_SIZE"), number(field, "SELMILSTD1553CODING", "0"),
                      number(field, "DATA_TYPE", "0"), float(field.findtext("SCALING_FACTOR", "0")),
                      float(field.findtext("OFFSET", "0")), number(field, "SHMEM_OFFSET", "0"))
        if not (0 <= entry.word < count and 0 <= entry.start < 16 and
                1 <= entry.bits <= 16 - entry.start and entry.address >= 0):
            raise ValueError(f"{name}: invalid field {field.findtext('DESCRIPTION', '')}")
        if entry.coding not in (0, 1) or entry.size not in ((1, 2) if entry.coding == 0 else (1, 2, 4, 8)):
            raise ValueError(f"{name}: unsupported field coding or size")
        if entry.coding and not 0 <= entry.byte_offset * 8 + entry.bits <= entry.size * 8 and entry.datatype != 13:
            raise ValueError(f"{name}: field is outside its shared-memory value")
        if entry.datatype == 13 and entry.coding and (entry.size != 4 or entry.scale <= 0 or entry.bits != 16):
            raise ValueError(f"{name}: invalid fixed-point mapping")
        fields.append(entry)
    return Transfer(name, direction, bus, rt, subaddress, count, get_flag(node), tuple(fields))


FLOAT_TYPES = {9: "<f", 10: "<d"}
SIGNED_TYPES = {2, 3, 4, 11}


def field_address(field, memory):
    return memory.payload_address(field.address, field.size) if field.coding else field.address


def decode_fields(transfer, words, memory):
    """Expand a complete reply into byte updates, combining split BNR fields."""
    if len(words) != transfer.words:
        raise ValueError(f"{transfer.name}: received {len(words)} of {transfer.words} words")
    raw_fields = {}
    updates = {}
    for field in transfer.fields:
        raw = field.raw(words[field.word])
        address = field_address(field, memory)
        if not field.coding:
            updates[address] = int(raw / (field.scale or 1)).to_bytes(field.size, "little")
        elif field.datatype == 13:
            signed = raw - 65536 if raw & 0x8000 else raw
            updates[address] = struct.pack("<f", signed * field.scale / 16384)
        else:
            previous, width, _ = raw_fields.get(address, (0, 0, field))
            shift = 8 * field.byte_offset
            raw_fields[address] = previous | (raw << shift), max(width, shift + field.bits), field
    for address, (raw, width, field) in raw_fields.items():
        fmt = FLOAT_TYPES.get(field.datatype)
        if fmt:
            value = struct.unpack(fmt, raw.to_bytes(field.size, "little"))[0]
            updates[address] = struct.pack(fmt, (value / (field.scale or 1)) - field.offset)
        else:
            signed = field.datatype in SIGNED_TYPES
            if signed and raw & (1 << (width - 1)):
                raw -= 1 << width
            value = raw if not field.scale and not field.offset else int(raw / (field.scale or 1) - field.offset)
            updates[address] = value.to_bytes(field.size, "little", signed=signed)
    return updates


def encode_fields(transfer, memory):
    words = [0] * transfer.words
    for field in transfer.fields:
        raw = memory.read_raw(field_address(field, memory), field.size)
        value = int.from_bytes(raw, "little", signed=bool(field.coding and field.datatype in SIGNED_TYPES))
        if field.coding:
            if field.datatype == 13:
                value = round(struct.unpack("<f", raw)[0] * 16384 / field.scale)
                if not -32768 <= value <= 32767:
                    raise ValueError(f"{transfer.name}: fixed-point value is out of range")
            else:
                fmt = FLOAT_TYPES.get(field.datatype)
                if fmt:
                    scaled = (struct.unpack(fmt, raw)[0] + field.offset) * (field.scale or 1)
                    value = int.from_bytes(struct.pack(fmt, scaled), "little")
                elif field.scale or field.offset:
                    value = int((value + field.offset) * (field.scale or 1))
                value >>= 8 * field.byte_offset
        mask = field.mask << field.start
        words[field.word] = (words[field.word] & ~mask) | ((value << field.start) & mask)
    return tuple(words)
