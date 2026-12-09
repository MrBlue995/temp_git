"""Parse the legacy LedPanel XML and render its groups from live SHMEM."""

from dataclasses import dataclass
from pathlib import Path
import struct
import tkinter as tk
from tkinter import ttk

from files import read_xml
from workbench import use_reference

use_reference()
from workbench_theme import AMBER, BG, EDGE, GREEN, MUTED, RED


@dataclass(frozen=True)
class Control:
    label: str
    signal: str
    kind: str
    color: str
    na_value: int | None
    choices: dict[int, str]
    off_color: str = ""

    def render(self, raw):
        if raw is None:
            return ("" if self.kind == "Led" else "—"), "unavailable"
        if self.kind == "FixedPoint_16":
            if len(raw) != 4:
                return "Invalid size", "unavailable"
            value = struct.unpack("<f", raw)[0]
        elif self.kind == "Numeric_S08":
            value = int.from_bytes(raw[:1], "little", signed=True)
        else:
            value = int.from_bytes(raw, "little")
        if value == self.na_value:
            return ("" if self.kind == "Led" else "N/A"), "unavailable"
        if self.kind == "Led":
            return "", self.color if value else (self.off_color or ("green" if self.color == "red" else "red"))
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
                                    element.get("oncolor", "GREEN").strip().lower(),
                                    int(unavailable) if unavailable else None, choices,
                                    element.get("offcolor", "").strip().lower()))
        groups.append((section, name, tuple(controls)))
    if not groups:
        raise ValueError("The LedPanel has no groups")
    return tuple(groups)


class Dashboard:
    """Display XML groups as workbench cards, with an indicator for each LED."""

    def __init__(self, parent):
        self.canvas = tk.Canvas(parent, background=BG, highlightthickness=0)
        bar = ttk.Scrollbar(parent, orient="vertical", command=self.canvas.yview)
        self.canvas.configure(yscrollcommand=bar.set)
        bar.pack(side="right", fill="y")
        self.canvas.pack(side="left", fill="both", expand=True)
        self.content = ttk.Frame(self.canvas, style="Workspace.TFrame", padding=(0, 0, 6, 0))
        self.window = self.canvas.create_window((0, 0), window=self.content, anchor="nw")
        self.canvas.bind("<Configure>", self.resize)
        self.content.bind("<Configure>", lambda _event: self.canvas.configure(scrollregion=self.canvas.bbox("all")))
        self.cards = []
        self.rows = []
        self.columns = 0
        self.images = {}
        for name, color in {"red": RED, "green": GREEN, "yellow": AMBER, "unavailable": EDGE}.items():
            image = tk.PhotoImage(master=parent, width=12, height=12)
            image.put(color, to=(0, 0, 12, 12))
            self.images[name] = image
        self.bind_scroll(self.canvas)
        self.bind_scroll(self.content)

    def bind_scroll(self, widget):
        for sequence in ("<MouseWheel>", "<Button-4>", "<Button-5>"):
            widget.bind(sequence, self.scroll)

    def scroll(self, event):
        direction = -1 if event.num == 4 or event.delta > 0 else 1
        self.canvas.yview_scroll(direction * 3, "units")
        return "break"

    def resize(self, event):
        self.canvas.itemconfigure(self.window, width=event.width)
        columns = max(1, min(3, event.width // 305))
        if self.columns != columns:
            self.place_cards(columns)

    def place_cards(self, columns):
        self.columns = columns
        for column in range(3):
            self.content.columnconfigure(column, weight=int(column < columns), uniform="cards" if column < columns else "")
        for index, card in enumerate(self.cards):
            row, column = divmod(index, columns)
            card.grid(row=row, column=column, sticky="new", padx=(0, 8), pady=(0, 8))

    def set_groups(self, groups):
        for child in self.content.winfo_children():
            child.destroy()
        self.rows.clear()
        self.cards.clear()
        for section, heading, controls in groups:
            card = ttk.Frame(self.content, style="Card.TFrame", padding=(12, 9))
            card.columnconfigure(0, weight=1)
            title = ttk.Label(card, text=f"{section} / {heading}" if section else heading,
                              style="Section.TLabel", wraplength=250)
            title.grid(row=0, columnspan=2, sticky="w", pady=(0, 5))
            self.cards.append(card)
            self.bind_scroll(card)
            self.bind_scroll(title)
            for index, control in enumerate(controls, 1):
                name = ttk.Label(card, text=control.label, wraplength=170)
                name.grid(row=index, column=0, sticky="w", pady=1)
                value = ttk.Label(card, anchor="e", wraplength=90)
                value.grid(row=index, column=1, sticky="e", padx=(8, 0), pady=1)
                self.bind_scroll(name)
                self.bind_scroll(value)
                self.rows.append((control, value))
        self.place_cards(max(1, self.columns))
        self.canvas.yview_moveto(0)
        self.refresh(None)

    def refresh(self, memory):
        for control, widget in self.rows:
            signal = memory.signals.get(control.signal) if memory else None
            raw = memory.current(signal, missing_ok=True) if signal else None
            text, color = control.render(raw)
            if control.kind == "Led":
                image = self.images.get(color, self.images["unavailable"])
                if image != getattr(widget, "indicator", None):
                    widget.configure(image=image)
                    widget.indicator = image
            elif widget.cget("text") != text:
                widget.configure(text=text, foreground=MUTED if color == "unavailable" else "")
