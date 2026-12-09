"""Read legacy ATP configuration and XML files without opening devices."""

import configparser
from dataclasses import dataclass
from pathlib import Path, PureWindowsPath
import re
from xml.etree import ElementTree as ET


@dataclass(frozen=True)
class Step:
    attributes: dict[str, str]

    @property
    def port(self):
        return self.attributes.get("Port", "")

    @property
    def command(self):
        return self.attributes.get("Cmd", "")

    @property
    def signal(self):
        return self.attributes.get("SignalName", "")

    @property
    def data(self):
        return self.attributes.get("Data", "")

    @property
    def post_delay(self):
        return nonnegative(self.attributes.get("PostDelayMs", "0"))


@dataclass(frozen=True)
class TestCase:
    id: str
    name: str
    iterations: int
    fatal: bool
    steps: tuple[Step, ...]


@dataclass(frozen=True)
class Session:
    path: Path
    attributes: dict[str, str]
    tests: tuple[TestCase, ...]


def integer(value):
    value = value.strip()
    return int(value, 16 if value.lower().lstrip("+-").startswith("0x") else 10)


def nonnegative(value):
    result = int(value)
    if result < 0:
        raise ValueError(f"Expected a nonnegative integer, got {value!r}")
    return result


def read_xml(path):
    try:
        # Legacy ATP documents have no DTD. Check the byte form for UTF-8/16/32.
        with path.open("rb") as stream:
            raw = stream.read(32 * 1024 * 1024 + 1)
        if len(raw) > 32 * 1024 * 1024:
            raise ValueError("XML exceeds 32 MiB")
        if re.search(rb"<!DOCTYPE", raw.replace(b"\0", b""), re.IGNORECASE):
            raise ValueError("XML document types are unsupported")
        return ET.fromstring(raw)
    except (OSError, ET.ParseError, ValueError) as error:
        raise ValueError(f"{path}: {error}") from error


def load_session(path):
    path = Path(path).resolve()
    root = read_xml(path)
    if root.tag != "TestSession" and not all(
        "Port" in node.attrib or "Id" in node.attrib or "NumIterations" in node.attrib
        for node in root
    ):
        raise ValueError(f"{path.name}: expected an ATP test session")
    tests = []
    flat = bool(len(root)) and all(child.tag == "Step" for child in root)
    for position, node in enumerate([root] if flat else root, 1):
        try:
            test_id = node.get("Id") or str(position)
            name = node.get("Name") or node.get("Title") or test_id
            steps = tuple(Step(child.attrib.copy()) for child in node)
            if not steps:
                raise ValueError("Test has no steps")
            for number, step in enumerate(steps, 1):
                if not step.port or not step.command:
                    raise ValueError(f"Step {number} requires Port and Cmd")
                step.post_delay
                nonnegative(step.attributes.get("WaitForMs", "0"))
                nonnegative(step.attributes.get("Period", "0"))
            iterations = nonnegative(node.get("NumIterations", "1"))
            fatal = bool(int(node.get("FatalError", "0")))
            tests.append(TestCase(test_id, name, iterations, fatal, steps))
        except ValueError as error:
            raise ValueError(f"{path.name}, test {position}: {error}") from error
    if not tests:
        raise ValueError(f"{path.name}: no tests found")
    return Session(path, root.attrib.copy(), tuple(tests))


class Configuration:
    def __init__(self, path=None):
        self.path = Path(path).resolve() if path else None
        self.values = configparser.ConfigParser(interpolation=None, strict=False)
        if self.path:
            raw = self.path.read_bytes()
            try:
                content = raw.decode("utf-16" if raw.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig")
            except UnicodeDecodeError:
                content = raw.decode("cp1252")
            self.values.read_string(content, source=str(self.path))

    def get(self, section, option, default=""):
        section = next((name for name in self.values.sections() if name.casefold() == section.casefold()), section)
        return self.values.get(section, option, fallback=default).strip().strip('"')

    def resource(self, option):
        value = self.get("FILES", option)
        if not value:
            return None
        if Path(value).is_absolute():
            return Path(value).resolve()
        path = PureWindowsPath(value)
        if path.drive or path.root:
            return Path(value)
        return self.path.parent.joinpath(*path.parts).resolve()
