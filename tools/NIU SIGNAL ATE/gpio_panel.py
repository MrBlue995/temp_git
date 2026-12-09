"""Compact manual MCP23S17 controls backed by the acquisition worker."""

import tkinter as tk
from tkinter import ttk

from gpio_expander import Device, GpioError, Request
from workbench_theme import ACCENT, GREEN, MUTED, RED, SELECTED, STRIPE


class PinToggle(ttk.Frame):
    """Show the last verified readback; a click requests the opposite level."""

    def __init__(self, parent, pin_name, toggle, change_direction):
        super().__init__(parent, padding=(5, 10), style="GpioPin.TFrame")
        self.last = None
        self.toggle = toggle
        self.change_direction = change_direction
        ttk.Label(self, text=pin_name, style="GpioPin.TLabel").pack()
        self.switch = tk.Canvas(self, width=52, height=28, background=STRIPE, borderwidth=0,
                                highlightthickness=1, highlightbackground=STRIPE,
                                highlightcolor=ACCENT, takefocus=False)
        self.switch.pack(pady=(4, 5))
        self.switch.bind("<Button-1>", self.activate)
        self.switch.bind("<space>", self.activate)
        self.switch.bind("<Return>", self.activate)
        self.direction = ttk.Button(self, style="GpioDirection.TButton", width=4,
                                    command=self.activate_direction)
        self.direction.pack()
        self.update_readback(None, None, False)

    def activate(self, _event):
        high, _, enabled = self.last
        if enabled:
            self.switch.focus_set()
            self.toggle(1 - high)
        return "break"

    def activate_direction(self):
        _, is_input, enabled = self.last
        if enabled:
            self.change_direction(not is_input)

    def update_readback(self, high, is_input, enabled):
        current = (high, is_input, enabled)
        if current == self.last:
            return
        self.last = current
        self.switch.configure(takefocus=enabled, cursor="hand2" if enabled else "")
        self.switch.delete("all")
        if high is None or is_input:
            track = "#78a99a" if high else "#e2e8eb"
        else:
            track = "#39876d" if high else "#9aa9b4"
        self.switch.create_rectangle(13, 5, 39, 23, fill=track, outline="")
        self.switch.create_oval(4, 5, 22, 23, fill=track, outline="")
        self.switch.create_oval(30, 5, 48, 23, fill=track, outline="")
        center = 39 if high else 13
        self.switch.create_oval(center - 6, 8, center + 6, 20, fill="#ffffff", outline="")
        direction = "—" if high is None else "IN" if is_input else "OUT"
        self.direction.configure(text=direction, state="normal" if enabled else "disabled",
                                 cursor="hand2" if enabled else "")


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
        self.controls_enabled = None

        style = ttk.Style(self)
        style.configure("GpioPin.TFrame", background=STRIPE)
        style.configure("GpioPin.TLabel", background=STRIPE, anchor="center")
        style.configure("GpioDirection.TButton", background=STRIPE, foreground=MUTED, padding=(2, 1))
        style.map("GpioDirection.TButton", background=[("active", SELECTED)])

        body = ttk.Frame(self, style="Card.TFrame", padding=(15, 11))
        body.pack(fill="both", expand=True)
        toolbar = ttk.Frame(body)
        toolbar.pack(fill="x", pady=(0, 7))
        for label, variable, count in (("Address", self.address, 8), ("Chip select", self.cs, 5)):
            ttk.Label(toolbar, text=label, style="Muted.TLabel").pack(side="left", padx=(0, 5))
            menu = ttk.Combobox(toolbar, textvariable=variable, values=tuple(map(str, range(count))),
                                width=4, state="readonly")
            menu.pack(side="left", padx=(0, 12))
            menu.bind("<<ComboboxSelected>>", self.on_device_change)
            self.controls.append((menu, "readonly"))
        for label, action in (("Initialize", "initialize"), ("Refresh", "refresh")):
            button = ttk.Button(toolbar, text=label, command=lambda action=action: self.issue(action))
            button.pack(side="left", padx=(0, 6))
            self.controls.append((button, "normal"))

        for port in range(2):
            ttk.Label(body, text=f"Port {'AB'[port]}", style="Section.TLabel").pack(anchor="w", pady=(5, 6))
            bank = ttk.Frame(body)
            bank.pack(fill="x", pady=(0, 8))
            for pin in range(8):
                card = PinToggle(
                    bank, f"GP{'AB'[port]}{pin}",
                    lambda level, p=port, i=pin: self.issue("set", p, i, level),
                    lambda is_input, p=port, i=pin: self.issue("direction", p, i, input_enabled=is_input),
                )
                card.grid(row=0, column=pin, sticky="ew", padx=(0, 5 if pin < 7 else 0))
                bank.columnconfigure(pin, uniform="gpio", weight=1)
                self.rows.append(card)

        footer = ttk.Frame(body)
        footer.pack(fill="x", pady=(5, 0))
        self.status_label = ttk.Label(footer, textvariable=self.status, wraplength=480, style="Muted.TLabel")
        self.status_label.pack(side="left")
        ttk.Label(footer, text="● HIGH", foreground=GREEN, style="Muted.TLabel").pack(side="right", padx=(8, 0))
        ttk.Label(footer, text="● LOW", foreground="#627888", style="Muted.TLabel").pack(side="right")
        ttk.Label(body, text="Click IN or OUT to change direction. The level toggle drives the pin as an output.",
                  style="Muted.TLabel").pack(anchor="w")

    def on_device_change(self, _event=None):
        self.message = ""
        for card in self.rows:
            card.update_readback(None, None, False)

    def issue(self, action, port=0, pin=0, level=0, *, input_enabled=True):
        if self.frozen or self.automation_active() or self.pending is not None:
            return
        try:
            request = Request(self.device(), action, port, pin, level, input_enabled)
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
        if enabled != self.controls_enabled:
            for widget, normal in self.controls:
                widget.configure(state=normal if enabled else "disabled")
            self.controls_enabled = enabled
        status = self.acquisition.gpio_state(self.device())
        current = status.readback if state == "Acquiring" else None
        text = ("Start SPI communication" if state != "Acquiring" else
                self.message or status.error or
                ("GPIO readback verified" if current is not None else "Initialize or refresh to read the pins"))
        self.status.set(text)
        error = status.error or (self.message and self.pending is None)
        self.status_label.configure(foreground=RED if error else GREEN if current else MUTED)
        for index, card in enumerate(self.rows):
            if current is None:
                card.update_readback(None, None, False)
            else:
                port, pin = divmod(index, 8)
                high = (current.levels[port] >> pin) & 1
                is_input = bool((current.inputs[port] >> pin) & 1)
                card.update_readback(high, is_input, enabled)
