"""Parse the legacy LedPanel XML and render its groups from live SHMEM."""

from dataclasses import dataclass
from pathlib import Path
import struct
from tkinter import ttk

from files import read_xml


@dataclass(frozen=True)
class Control:
    label: str
    signal: str
    kind: str
    color: str
    na_value: int | None
    choices: dict[int, str]

    def render(self, raw):
        if raw is None:
            return "—", "unavailable"
        if self.kind == "FixedPoint_16":
            if len(raw) != 4:
                return "Invalid size", "unavailable"
            value = struct.unpack("<f", raw)[0]
        elif self.kind == "Numeric_S08":
            value = int.from_bytes(raw[:1], "little", signed=True)
        else:
            value = int.from_bytes(raw, "little")
        if value == self.na_value:
            return "N/A", "unavailable"
        if self.kind == "Led":
            return ("● On", self.color) if value else ("○ Off", "unavailable")
        if self.kind == "Text":
            return self.choices.get(value, f"Unmapped ({value})"), ""
        return f"{value:g}" if isinstance(value, float) else str(value), ""


def load_dashboard(path):
    root = read_xml(Path(path))
    if root.tag != "LedPanel":
        raise ValueError("Expected LedPanel GUI XML")
    groups = []
    for group in root.findall("Group"):
        name = group.get("name", "").strip()
        section = group.get("tabpanel", "").strip()
        if not name:
            raise ValueError("Each LedPanel Group needs a name")
        controls = []
        for element in group.findall("Ctrl"):
            signal = element.get("signalName", "").strip()
            if not signal:
                raise ValueError(f"{name}: control has no signalName")
            kind = element.get("type", "Led")
            if kind not in {"Led", "Numeric", "Numeric_S08", "FixedPoint_16", "Text"}:
                raise ValueError(f"{name}: unsupported control type {kind!r}")
            unavailable = element.get("naValue")
            choices = {int(mapping.attrib["value"], 2): mapping.attrib["text"] for mapping in element.findall("Map")}
            controls.append(Control(element.get("name", signal).strip(), signal, kind,
                                    element.get("oncolor", "GREEN").lower(),
                                    int(unavailable) if unavailable else None, choices))
        groups.append((section, name, tuple(controls)))
    if not groups:
        raise ValueError("The LedPanel has no groups")
    return tuple(groups)


class Dashboard:
    def __init__(self, parent):
        view = self.view = ttk.Treeview(parent, columns=("signal", "value"), show="tree headings")
        view.heading("#0", text="Control")
        view.heading("signal", text="Shared-memory signal")
        view.heading("value", text="Value")
        view.column("#0", width=290, minwidth=140)
        view.column("signal", width=220, minwidth=130)
        view.column("value", width=165, minwidth=95)
        bar = ttk.Scrollbar(parent, orient="vertical", command=view.yview)
        view.configure(yscrollcommand=bar.set)
        bar.pack(side="right", fill="y")
        view.pack(fill="both", expand=True)
        view.tag_configure("red", foreground="#ad3337")
        view.tag_configure("green", foreground="#197652")
        view.tag_configure("yellow", foreground="#8b5715")
        view.tag_configure("unavailable", foreground="#546b7b")
        self.rows = {}

    def set_groups(self, groups):
        self.view.delete(*self.view.get_children())
        self.rows.clear()
        sections = {}
        for section, heading, controls in groups:
            if section and section not in sections:
                sections[section] = self.view.insert("", "end", text=section, open=True)
            group = self.view.insert(sections.get(section, ""), "end", text=heading, open=True)
            for control in controls:
                item = self.view.insert(group, "end", text=control.label, values=(control.signal, "—"))
                self.rows[item] = control

    def refresh(self, memory):
        for item, control in self.rows.items():
            raw = None
            if memory:
                signal = memory.signals.get(control.signal)
                if signal:
                    raw = memory.current(signal, missing_ok=True)
                    value, color = control.render(raw)
                else:
                    value, color = "Signal not defined", "unavailable"
            else:
                value, color = control.render(raw)
            if value != self.view.set(item, "value") or tuple(self.view.item(item, "tags")) != (color,):
                self.view.item(item, values=(control.signal, value), tags=(color,))
