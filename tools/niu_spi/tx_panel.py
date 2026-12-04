"""Editable Processing-to-Signal fields and wire preview."""

import math
import tkinter as tk
from tkinter import ttk

from acquisition import Acquisition
from packet_decoder import BENCH_PAYLOAD_WORDS
from tx_encoder import TX_FIELDS, encode_control_frame, encode_payload


class TxPanel(ttk.Frame):
    def __init__(self, parent, acquisition: Acquisition, words):
        super().__init__(parent, padding=8)
        self.acquisition = acquisition
        self.words = words
        self.entries = {field.name: tk.StringVar(value="0") for field in TX_FIELDS}
        self.rate = tk.StringVar(value="5")
        self.status = tk.StringVar(value=(
            "Start communication to begin cyclic TX at 5 Hz."
            if words == BENCH_PAYLOAD_WORDS else "100-word profile: offline packet preview only."
        ))
        self.hex_label = tk.StringVar(value="Encoded MOSI packet")
        self.last_packet = None
        self.edit_job = None
        for entry in self.entries.values():
            entry.trace_add("write", self.queue_edit)

        groups = ttk.Notebook(self)
        groups.pack(fill="x")
        pages = {}
        for field in TX_FIELDS:
            if field.group not in pages:
                page = ttk.Frame(groups, padding=8)
                groups.add(page, text=field.group)
                pages[field.group] = (page, 0)
            page, index = pages[field.group]
            row, col = divmod(index, 3)
            column = col * 2
            ttk.Label(page, text=f"{field.name}  ·  {field.type_name}").grid(
                row=row, column=column, sticky="w", padx=(0, 5), pady=2)
            ttk.Entry(page, width=11, textvariable=self.entries[field.name]).grid(
                row=row, column=column + 1, sticky="w", padx=(0, 12))
            pages[field.group] = page, index + 1

        buttons = ttk.Frame(self)
        buttons.pack(fill="x", pady=6)
        ttk.Button(buttons, text="Restore zeros", command=self.reset).pack(side="left")
        ttk.Button(buttons, text="Preview", command=lambda: self.submit("preview")).pack(side="left")
        self.send = ttk.Button(buttons, text="Send once", command=lambda: self.submit("once"))
        self.send.pack(side="left")
        self.cycle = ttk.Button(buttons, text="Start cyclic", command=lambda: self.submit("cycle"))
        self.cycle.pack(side="left")
        ttk.Entry(buttons, width=6, textvariable=self.rate).pack(side="left", padx=(6, 2))
        ttk.Label(buttons, text="Hz").pack(side="left", padx=(0, 6))
        ttk.Button(buttons, text="Stop TX", command=self.stop).pack(side="left")
        ttk.Label(self, textvariable=self.status, style="Muted.TLabel").pack(fill="x")
        ttk.Label(self, textvariable=self.hex_label, style="Section.TLabel").pack(anchor="w", pady=(5, 0))
        self.hex = tk.Text(self, height=3, wrap="word", bg="#000000", fg="#b7e6ff",
                           font="TkFixedFont", state="disabled")
        self.hex.pack(fill="both", expand=True)
        self.refresh(None, False)

    def reset(self):
        for value in self.entries.values():
            value.set("0")
        if not self.acquisition.cyclic:
            self.status.set("Editor reset to zero.")

    def payload(self):
        return encode_payload({name: entry.get() for name, entry in self.entries.items()}, self.words)

    def cyclic_settings(self):
        hz = float(self.rate.get())
        if not math.isfinite(hz) or not 0.1 <= hz <= 100:
            raise ValueError("Enter a cyclic rate from 0.1 to 100 Hz")
        return self.payload(), 1 / hz

    def queue_edit(self, *_):
        if self.edit_job is None and self.acquisition.cyclic:
            self.edit_job = self.after_idle(self.apply_edit)

    def apply_edit(self):
        self.edit_job = None
        if not self.acquisition.cyclic:
            return
        try:
            self.acquisition.update_cyclic_payload(self.payload())
        except ValueError as exc:
            self.status.set(f"{exc}. Sending the last valid values.")
        else:
            self.status.set("Cyclic TX active · editor values updated")

    def submit(self, mode):
        try:
            payload = self.payload()
            if mode == "preview":
                self.show_hex(encode_control_frame(payload, 0), "Preview · sequence 0")
                return
            period = None
            if mode == "cycle":
                payload, period = self.cyclic_settings()
            self.acquisition.submit_tx(payload, period=period)
        except ValueError as exc:
            self.status.set(str(exc))
        else:
            self.status.set("Control frame queued" if period is None else "Cyclic TX active · edits apply live")

    def stop(self):
        self.acquisition.stop_tx()
        self.status.set("TX stopped. Sensor polling continues.")

    def show_hex(self, packet, label):
        self.hex_label.set(f"{label}  /  {len(packet)} B")
        self.hex.configure(state="normal")
        self.hex.delete("1.0", "end")
        self.hex.insert("1.0", packet.hex(" ").upper())
        self.hex.configure(state="disabled")

    def refresh(self, packet, acquiring):
        enabled = acquiring and self.words == BENCH_PAYLOAD_WORDS and not self.acquisition.cyclic
        for button in (self.send, self.cycle):
            button.configure(state="normal" if enabled else "disabled")
        if packet is not None and packet != self.last_packet:
            self.show_hex(packet, "Last sent · FTDI exchange complete")
        self.last_packet = packet
