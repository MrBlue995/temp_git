"""Manual MCP23S17 controls backed by the acquisition worker."""

import tkinter as tk
from tkinter import ttk

from gpio_expander import Device, GpioError, Request
from workbench_theme import GREEN, MUTED, RED, STRIPE


class GpioPanel(ttk.Frame):
    def __init__(self, parent, acquisition):
        super().__init__(parent, style="Workspace.TFrame")
        self.acquisition = acquisition
        self.address = tk.StringVar(value="0")
        self.cs = tk.StringVar(value="2")
        self.status = tk.StringVar()
        self.pending = None
        self.message = ""
        self.controls = []
        self.rows = []
        self.frozen = False
        self.automation_active = lambda: False

        left = ttk.Frame(self, style="Card.TFrame", padding=12, width=216)
        left.pack(side="left", fill="y", padx=(0, 10))
        left.pack_propagate(False)
        ttk.Label(left, text="MCP23S17 DEVICE", style="Caption.TLabel").pack(anchor="w", pady=(0, 8))
        for label, variable, count in (("Hardware address", self.address, 8), ("Chip select", self.cs, 5)):
            ttk.Label(left, text=label, style="Muted.TLabel").pack(anchor="w")
            menu = ttk.Combobox(left, textvariable=variable, values=tuple(map(str, range(count))),
                                width=8, state="readonly")
            menu.pack(anchor="w", pady=(3, 8))
            menu.bind("<<ComboboxSelected>>", self.on_device_change)
            self.controls.append((menu, "readonly"))
        for label, action in (("Initialize", "initialize"), ("Refresh readback", "refresh")):
            button = ttk.Button(left, text=label, command=lambda action=action: self.issue(action))
            button.pack(fill="x", pady=3)
            self.controls.append((button, "normal"))
        ttk.Separator(left).pack(fill="x", pady=10)
        self.status_label = ttk.Label(left, textvariable=self.status, wraplength=184, style="Muted.TLabel")
        self.status_label.pack(anchor="w")

        body = ttk.Frame(self, style="Card.TFrame", padding=14)
        body.pack(side="left", fill="both", expand=True)
        for port in range(2):
            ttk.Label(body, text=f"Port {'AB'[port]}", style="Section.TLabel").pack(anchor="w", pady=(2, 6))
            frame = ttk.Frame(body)
            frame.pack(fill="x", pady=(0, 12))
            for pin in range(8):
                card = ttk.Frame(frame, padding=(4, 6))
                card.grid(row=0, column=pin, sticky="ew")
                frame.columnconfigure(pin, uniform="gpio", weight=1)
                ttk.Label(card, text=f"GP{'AB'[port]}{pin}", style="Caption.TLabel",
                          background=STRIPE, anchor="center").pack(fill="x", pady=(0, 3))
                actual = ttk.Label(card, text="—", style="Muted.TLabel", anchor="center")
                actual.pack(fill="x", pady=(0, 4))
                self.rows.append(actual)
                for label, level in (("HIGH", 1), ("LOW", 0)):
                    button = ttk.Button(card, text=label, width=5, command=lambda p=port, i=pin, v=level:
                                        self.issue("set", p, i, v))
                    button.pack(fill="x", pady=1)
                    self.controls.append((button, "normal"))

    def on_device_change(self, _event=None):
        self.message = ""

    def issue(self, action, port=0, pin=0, level=0):
        if self.frozen or self.automation_active() or self.pending is not None:
            return
        try:
            request = Request(self.device(), action, port, pin, level)
            self.pending = self.acquisition.submit_gpio(request)
            self.message = "Waiting for GPIO readback"
        except (GpioError, OSError) as exc:
            self.message = str(exc)

    def device(self):
        return Device(int(self.address.get()), int(self.cs.get()))

    @property
    def busy(self):
        return self.pending is not None and not self.pending.done()

    def poll(self, state, automated):
        if self.pending is not None and self.pending.done():
            try:
                self.pending.result()
            except (OSError, GpioError) as exc:
                self.message = str(exc)
            else:
                self.message = ""
            self.pending = None
        self.frozen = automated or state != "Acquiring"
        enabled = not self.frozen and self.pending is None
        for widget, normal in self.controls:
            widget.configure(state=normal if enabled else "disabled")
        status = self.acquisition.gpio_state(self.device())
        current = status.readback if state == "Acquiring" else None
        text = ("Start SPI communication" if state != "Acquiring" else
                self.message or status.error or
                ("GPIO readback verified" if current is not None else "Initialize or set a GPIO"))
        self.status.set(text)
        error = status.error or (self.message and self.pending is None)
        self.status_label.configure(foreground=RED if error else GREEN if current else MUTED)
        for index, label in enumerate(self.rows):
            port, pin = divmod(index, 8)
            if current is None:
                label.configure(text="—", foreground=MUTED)
            else:
                high = (current.levels[port] >> pin) & 1
                direction = "IN" if (current.inputs[port] >> pin) & 1 else "OUT"
                label.configure(text=f"{'HIGH' if high else 'LOW'} · {direction}",
                                foreground=GREEN if high else MUTED)
