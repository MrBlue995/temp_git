"""Editable Processing-to-Signal fields."""

import tkinter as tk
from tkinter import ttk

from acquisition import Acquisition
from tx_encoder import TX_FIELDS, encode_payload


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
            entry = ttk.Entry(page, width=11, textvariable=self.entries[field.name])
            entry.grid(row=row, column=column + 1, sticky="w", padx=(0, 12))
            self.inputs.append(entry)
            pages[field.group] = page, index + 1

        ttk.Label(self, textvariable=self.status, style="Muted.TLabel").pack(fill="x")

    def payload(self):
        return encode_payload({name: entry.get() for name, entry in self.entries.items()}, self.words)

    def queue_edit(self, *_):
        if not self.locked and self.edit_job is None and self.acquisition.cyclic:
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
            self.status.set("")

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
