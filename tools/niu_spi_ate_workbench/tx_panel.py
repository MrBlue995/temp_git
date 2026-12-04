"""Editable Processing-to-Signal fields."""

import struct
import tkinter as tk
from tkinter import ttk

from acquisition import Acquisition
from tx_encoder import TX_FIELDS, encode_field, encode_payload
from workbench_theme import GREEN, MUTED, AMBER, STRIPE, SignalGroups


class TxPanel(ttk.Frame):
    def __init__(self, parent, acquisition: Acquisition, words):
        super().__init__(parent, padding=8)
        self.acquisition = acquisition
        self.words = words
        self.entries = {field.name: tk.StringVar(value="0") for field in TX_FIELDS}
        self.status = tk.StringVar()
        self.edit_job = None
        self.locked = False
        self.inputs = []
        for entry in self.entries.values():
            entry.trace_add("write", self.queue_edit)

        self.query = tk.StringVar()
        self.rows = {}
        self.last_tx = None
        self.acquiring = False
        groups = SignalGroups(self, "TX SIGNAL GROUPS")
        pages = {}
        for field in TX_FIELDS:
            if field.group not in pages:
                page = groups.add(field.group)
                heading = ttk.Frame(page)
                heading.pack(fill="x", pady=(0, 7))
                title = ttk.Frame(heading)
                title.pack(side="left")
                ttk.Label(title, text=field.group, style="Section.TLabel").pack(anchor="w")
                ttk.Label(title, text="Edit values transmitted to the Signal Board.",
                          style="Muted.TLabel").pack(anchor="w")
                ttk.Entry(heading, textvariable=self.query, width=18).pack(side="right")
                ttk.Label(heading, text="Search", style="Muted.TLabel").pack(side="right", padx=5)
                table = ttk.Frame(page)
                table.pack(fill="x")
                for col, label in enumerate(("SIGNAL NAME", "DATA TYPE", "EDIT VALUE", "ACTIVE VALUE", "STATUS")):
                    table.columnconfigure(col, weight=(2, 1, 2, 2, 1)[col], uniform="tx")
                    ttk.Label(table, text=label, style="Caption.TLabel", background=STRIPE, padding=6).grid(
                        row=0, column=col, sticky="ew")
                ttk.Label(page, text="Valid edits are sent on the next cyclic transfer.",
                          style="Muted.TLabel").pack(anchor="w", pady=(10, 0))
                pages[field.group] = (table, 1)
            table, row = pages[field.group]
            name = ttk.Label(table, text=field.name, padding=(6, 3))
            kind = ttk.Label(table, text=field.type_name, style="Muted.TLabel")
            entry = ttk.Entry(table, width=13, textvariable=self.entries[field.name])
            active = ttk.Label(table, text="—", padding=(6, 3))
            status = ttk.Label(table, text="Ready", style="Muted.TLabel")
            widgets = name, kind, entry, active, status
            for col, widget in enumerate(widgets):
                widget.grid(row=row, column=col, sticky="ew", padx=(0, 7), pady=2)
            self.rows[field.name] = widgets
            self.inputs.append(entry)
            pages[field.group] = (table, row + 1)

        ttk.Separator(groups.rail).pack(fill="x", pady=13)
        ttk.Label(groups.rail, text="TRANSMISSION MODE", style="Caption.TLabel").pack(anchor="w")
        self.mode = ttk.Label(groups.rail, text="Waiting for acquisition", style="Muted.TLabel")
        self.mode.pack(anchor="w", pady=(5, 0))
        ttk.Label(groups.rail, textvariable=self.status, style="Muted.TLabel", wraplength=184).pack(
            anchor="w", pady=(8, 0))
        self.query.trace_add("write", self.filter_rows)

    def filter_rows(self, *_):
        query = self.query.get().strip().casefold()
        for name, widgets in self.rows.items():
            for widget in widgets:
                if query in name.casefold():
                    widget.grid()
                else:
                    widget.grid_remove()

    def refresh(self, active_payload, acquiring):
        if self.last_tx == active_payload and self.acquiring == acquiring:
            return
        self.last_tx, self.acquiring = active_payload, acquiring
        self.mode.configure(text="●  5 Hz cyclic transmission" if acquiring else "Waiting for acquisition",
                            foreground=GREEN if acquiring else MUTED)
        self.refresh_values()

    def refresh_values(self):
        for field in TX_FIELDS:
            _, _, _, active, status = self.rows[field.name]
            data = self.last_tx
            if data is None:
                active.configure(text="—")
                status.configure(text="Ready", foreground=MUTED)
                continue
            fmt = struct.Struct(">" + field.code)
            value = fmt.unpack_from(data, field.offset)[0]
            active.configure(text=f"{value:.8g}" if field.code == "f" else str(value))
            try:
                applied = data[field.offset:field.offset + fmt.size] == encode_field(
                    field, self.entries[field.name].get())
            except ValueError:
                applied = False
            status.configure(text="✓ Applied" if applied else "Pending", foreground=GREEN if applied else AMBER)

    def payload(self):
        return encode_payload({name: entry.get() for name, entry in self.entries.items()}, self.words)

    def queue_edit(self, *_):
        if not self.locked and self.edit_job is None and self.acquisition.cyclic:
            self.edit_job = self.after_idle(self.apply_edit_and_refresh)

    def apply_edit(self):
        self.edit_job = None
        if not self.acquisition.cyclic:
            return
        try:
            self.acquisition.update_cyclic_payload(self.payload())
        except ValueError as exc:
            self.status.set(f"{exc}. Sending the last valid values.")
        else:
            self.status.set("")

    def apply_edit_and_refresh(self):
        self.apply_edit()
        self.refresh_values()

    def lock_for_test(self):
        if self.acquisition.cyclic:
            data = self.payload()
            if self.edit_job is not None:
                self.after_cancel(self.edit_job)
                self.edit_job = None
                self.acquisition.update_cyclic_payload(data)
        self.locked = True
        for entry in self.inputs:
            entry.configure(state="readonly")

    def unlock_after_test(self):
        self.locked = False
        for entry in self.inputs:
            entry.configure(state="normal")

    def show_test_value(self, name, value):
        self.entries[name].set(value)
        self.refresh_values()
