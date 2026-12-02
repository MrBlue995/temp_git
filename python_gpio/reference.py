"""Read the GPIO-only subset of the ATP test XML and optional adapter settings."""
from dataclasses import dataclass
from xml.etree import ElementTree as ET

from expander import PIN


@dataclass(frozen=True)
class Step:
    pin: str
    level: int
    delay_ms: int


@dataclass(frozen=True)
class Test:
    name: str
    iterations: int
    steps: tuple[Step, ...]


def number(value, name, minimum, maximum, base=10):
    try:
        n = int(value, base)
        if minimum <= n <= maximum:
            return n
    except (ValueError, TypeError):
        pass
    raise ValueError(f"{name} must be an integer from {minimum} to {maximum}.")


def load_reference(path):
    root = ET.parse(path).getroot()
    location = number(root.get("LocationId", "0x141"), "LocationId", 1, 0xffffffff, 0)
    address = number(root.get("GpioExpanderAddress", "0"), "GpioExpanderAddress", 0, 7, 0)
    tests = []
    for i, group in enumerate(root, 1):
        name = group.get("Name") or group.get("Id") or f"Test {i}"
        iterations = number(group.get("NumIterations", "1"), "NumIterations", 1, 2**31 - 1)
        steps = []
        for j, elem in enumerate(group, 1):
            where = f"{name}, step {j}"
            if len(elem) or (elem.get("Port"), elem.get("Cmd")) != ("SERIAL_TO_SPI", "SET_GPIO"):
                raise ValueError(f"{where} requires Port=SERIAL_TO_SPI and Cmd=SET_GPIO.")
            pin, data = elem.get("SignalName", ""), elem.get("Data")
            if not PIN.fullmatch(pin) or data not in ("0", "1"):
                raise ValueError(f"{where} requires GPIOA0..GPIOB7 and Data 0 or 1.")
            if float(elem.get("Ramp", "0")) != 0 or int(elem.get("Period", "0")) != 0:
                raise ValueError(f"{where} must be one-shot (Ramp=0, Period=0).")
            delay = number(elem.get("PostDelayMs", "0"), f"{where} PostDelayMs", 0, 2**31 - 1)
            steps.append(Step(pin, int(data), delay))
        if not steps:
            raise ValueError(f"{name} contains no steps.")
        tests.append(Test(name, iterations, tuple(steps)))
    if not tests:
        raise ValueError("The reference must contain at least one test with GPIO steps.")
    return location, address, tests
