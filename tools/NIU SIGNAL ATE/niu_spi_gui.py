"""Windows diagnostic UI for the NIU FTDI/MibSPI2 link."""

import argparse
import tkinter as tk
from tkinter import ttk

from acquisition import Acquisition, Settings, TRANSFER_HZ
from ate_panel import AtePanel
from gpio_panel import GpioPanel
from generator_panel import GeneratorPanel
from packet_decoder import BENCH_PAYLOAD_WORDS, SOURCE_PAYLOAD_WORDS
from read_niu_spi import MAX_CLOCK_KHZ, clock_divisor
from sensor_layout import FIELDS
from tx_panel import TxPanel

from workbench_theme import (ACCENT, BG, GREEN, MUTED, RED, SELECTED,
                             STRIPE, SignalGroups, configure_theme)


POLL_MS = 100
CONSOLE_LINES = 500
APP_NAME = "NIU Signal Board ATE"
BENCH_CLOCK_KHZ = 1000


def timestamp(when):
    return when.isoformat(sep=" ", timespec="milliseconds")


class Monitor:
    def __init__(self, root, location, cs, *, payload_words=BENCH_PAYLOAD_WORDS, allow_recovery=True):
        self.root = root
        self.acq = Acquisition()
        self.paused = False
        self.closing = False
        self.shown_packet = None
        self.shown_values = None
        self.console_lines = 0
        self.settings_error = ""
        self.rows = {}
        self.setting_widgets = []
        self.payload_words = payload_words
        self.allow_recovery = allow_recovery

        self.location = tk.StringVar(value=location)
        self.cs = tk.StringVar(value=str(cs))
        self.clock_khz = tk.StringVar(value=str(BENCH_CLOCK_KHZ))
        self.actual_clock = tk.StringVar(value=f"Actual SCLK {BENCH_CLOCK_KHZ} kHz")
        self.counts = {label: tk.StringVar(value="0") for label in
                       ("RX frames", "Valid", "Invalid", "TX frames", "Errors")}
        self.log_rx = tk.BooleanVar(value=True)
        self.log_tx = tk.BooleanVar(value=False)
        self.summary = tk.StringVar(value="Waiting for a valid frame")
        self.frame_detail = tk.StringVar()
        self.error = tk.StringVar(value="Diagnostics will appear here during capture.")

        root.title(APP_NAME)
        width = min(1220, max(910, root.winfo_screenwidth() - 48))
        height = min(820, max(630, root.winfo_screenheight() - 82))
        root.geometry(f"{width}x{height}")
        root.minsize(910, 630)
        root.configure(background=BG)
        root.protocol("WM_DELETE_WINDOW", self.close)
        configure_theme(root)
        self.build()
        self.poll()

    def build(self):
        header = ttk.Frame(self.root, style="Header.TFrame", padding=(20, 12))
        header.pack(fill="x")
        ttk.Label(header, text=APP_NAME, style="Title.TLabel").pack(side="left")
        self.stop_button = ttk.Button(header, text="Stop", command=self.acq.stop, style="Header.TButton")
        self.stop_button.pack(side="right")
        self.start_button = ttk.Button(header, text="Start", command=self.start, style="Primary.TButton")
        self.start_button.pack(side="right", padx=(0, 7))
        self.status = ttk.Label(header, text="●  Disconnected", style="Header.TLabel")
        self.status.pack(side="right", padx=14)

        content = ttk.Frame(self.root, padding=(14, 11), style="Workspace.TFrame")
        content.pack(fill="both", expand=True)
        self.setup = ttk.Frame(content, padding=(12, 8), style="Card.TFrame")
        top = ttk.Frame(self.setup)
        top.pack(fill="x", pady=(0, 4))
        ttk.Label(top, text="SPI COMMUNICATION", style="Caption.TLabel").pack(side="left")
        self.console_toggle = ttk.Button(top, text="▸ Raw SPI Console", command=self.toggle_console_view)
        self.console_toggle.pack(side="right")
        settings = ttk.Frame(self.setup)
        settings.pack(fill="x")
        controls = ttk.Frame(settings)
        controls.pack(side="left", padx=(0, 10))
        self.add_setting(controls, "FTDI Location ID", ttk.Entry(controls, textvariable=self.location, width=11))
        self.add_setting(controls, "Chip select", ttk.Combobox(
            controls, textvariable=self.cs, values=("0", "1", "2", "3", "4"), width=4, state="readonly"))
        self.add_setting(controls, "SCLK (kHz)", ttk.Entry(controls, textvariable=self.clock_khz, width=7))
        ttk.Separator(settings, orient="vertical").pack(side="left", fill="y", padx=(0, 10))
        for label, variable in self.counts.items():
            metric = ttk.Frame(settings)
            metric.pack(side="left", fill="x", expand=True)
            ttk.Label(metric, text=label.upper(), style="Caption.TLabel").pack(anchor="w")
            ttk.Label(metric, textvariable=variable, style="Metric.TLabel").pack(anchor="w")
        ttk.Label(top, textvariable=self.actual_clock, style="Muted.TLabel").pack(side="right", padx=10)
        recovery = "1-bit recovery enabled" if self.allow_recovery else "Strict CRC"
        ttk.Label(self.setup, text=f"{self.payload_words} words  ·  {TRANSFER_HZ} Hz  ·  {recovery}",
                  style="Muted.TLabel").pack(anchor="w", pady=(5, 0))
        self.settings_button = ttk.Button(header, text="SPI Setup", command=self.toggle_setup,
                                          style="Header.TButton")
        self.settings_button.pack(side="right", padx=(0, 8))

        self.split = ttk.Panedwindow(content, orient="vertical")
        self.split.pack(fill="both", expand=True)
        values = ttk.Frame(self.split, style="Workspace.TFrame")
        self.raw_pane = ttk.Frame(self.split, padding=(0, 7, 0, 0))
        self.split.add(values, weight=3)
        directions = ttk.Notebook(values)
        directions.pack(fill="both", expand=True)
        sensors = ttk.Frame(directions, style="Workspace.TFrame")
        self.tx_panel = TxPanel(directions, self.acq, self.payload_words)
        self.gpio = GpioPanel(directions, self.acq)
        self.ate = AtePanel(directions, self.acq, self.tx_panel, gpio_busy=lambda: self.gpio.busy)
        self.gpio.automation_active = lambda: self.ate.active
        directions.add(self.ate, text="Automated Testing")
        directions.add(sensors, text="Signal → Processing (RX)")
        directions.add(self.tx_panel, text="Processing → Signal (TX)")
        directions.add(self.gpio, text="GPIO Expander")
        self.generator = GeneratorPanel(directions)
        directions.add(self.generator, text="Signal Generator")
        self.build_signals(sensors)
        self.build_console(self.raw_pane)
        status_area = ttk.Frame(content, style="Workspace.TFrame")
        status_area.pack(fill="x", pady=(8, 0))
        generator_status = tk.StringVar()
        self.generator.status.trace_add(
            "write", lambda *_: generator_status.set(f"Generator · {self.generator.status.get()}")
        )
        generator_status.set(f"Generator · {self.generator.status.get()}")
        ttk.Label(status_area, textvariable=generator_status, style="Muted.TLabel").pack(side="right", padx=(12, 0))
        message = ttk.Label(status_area, textvariable=self.error, style="Muted.TLabel")
        message.pack(side="left", fill="x", expand=True)
        message.bind("<Configure>", lambda event: message.configure(wraplength=event.width))

    def add_setting(self, parent, label, widget):
        column = len(self.setting_widgets)
        ttk.Label(parent, text=label, style="Muted.TLabel").grid(row=0, column=column, sticky="w")
        widget.grid(row=1, column=column, padx=(0, 12), sticky="w")
        self.setting_widgets.append((widget, widget.cget("state")))

    def show_setup(self, show):
        if show:
            self.setup.pack(fill="x", pady=(0, 9), before=self.split)
        else:
            self.setup.pack_forget()

    def toggle_setup(self):
        self.show_setup(not self.setup.winfo_manager())

    def build_signals(self, parent):
        view = SignalGroups(parent, "RX SIGNAL GROUPS")
        self.rx_view = view
        names = {
            "inputAnalog": "Analog Inputs",
            "inputDiscrete": "Discrete Inputs",
            "inputBit": "Built-In Test",
            "inputPeripheralFault": "Peripheral Faults",
        }
        trees, groups = {}, {}
        self.rx_search = tk.StringVar()
        self.faults_only = tk.BooleanVar()
        for key, name in names.items():
            page = view.add(name)
            filters = SignalGroups.heading(page, name, self.rx_search)
            if key in {"inputBit", "inputPeripheralFault"}:
                ttk.Checkbutton(filters, text="Faults only", variable=self.faults_only).pack(side="right")
            trees[key] = self.make_tree(page)
        self.rx_groups = {}
        self.rx_parents = {}
        for index, field in enumerate(FIELDS):
            root_group = field.group.split(".")[0]
            tree = trees[root_group]
            if field.group not in groups:
                parent = groups.get(root_group, "")
                subgroup = field.group.rsplit(".", 1)[-1]
                group = tree.insert(parent, "end", text=subgroup, open=True, tags=("group",))
                groups[field.group] = group
                self.rx_groups[(tree, group)] = parent
            group = groups[field.group]
            offset = f"{field.offset}" if field.bit is None else f"{field.offset} / {field.bit}"
            stripe = "stripe" if index % 2 else "plain"
            row = tree.insert(group, "end", text=field.name,
                              values=("—", "—", offset, "—", field.note), tags=(stripe,))
            self.rows[index] = tree, row
            self.rx_parents[index] = group
        self.rx_order = {(tree, parent): tree.get_children(parent)
                         for tree, parent in (*self.rx_groups, *((tree, "") for tree in trees.values()))}

        ttk.Separator(view.rail).pack(fill="x", pady=13)
        ttk.Label(view.rail, text="LAST ACCEPTED FRAME", style="Caption.TLabel").pack(anchor="w")
        ttk.Label(view.rail, textvariable=self.summary, style="Section.TLabel", wraplength=184).pack(
            anchor="w", pady=(5, 2))
        ttk.Label(view.rail, textvariable=self.frame_detail, style="Muted.TLabel", wraplength=184).pack(anchor="w")
        self.rx_search.trace_add("write", self.filter_signals)
        self.faults_only.trace_add("write", self.filter_signals)

    def filter_signals(self, *_):
        query = self.rx_search.get().strip().casefold()
        for (tree, group), parent in self.rx_groups.items():
            tree.move(group, parent, "end")
        for index, field in enumerate(FIELDS):
            tree, row = self.rows[index]
            fault = field.group in {"inputBit", "inputPeripheralFault"} and field.bit is not None
            hide = query not in (field.group + "." + field.name).casefold()
            if self.faults_only.get() and field.group in {"inputBit", "inputPeripheralFault"}:
                hide |= not (fault and self.shown_values is not None and self.shown_values[index])
            if hide:
                tree.detach(row)
            else:
                tree.move(row, self.rx_parents[index], "end")
        for tree, group in reversed(tuple(self.rx_groups)):
            if not tree.get_children(group):
                tree.detach(group)
        for (tree, parent), order in self.rx_order.items():
            visible = set(tree.get_children(parent))
            for item in order:
                if item in visible:
                    tree.move(item, parent, "end")

    def make_tree(self, page):
        table = ttk.Frame(page)
        table.pack(fill="both", expand=True)
        tree = ttk.Treeview(table, columns=("raw", "scaled", "offset", "status", "notes"), selectmode="browse")
        tree.tag_configure("group", background=SELECTED, foreground=ACCENT)
        tree.tag_configure("stripe", background=STRIPE)
        tree.tag_configure("fault", background="#fbe8e9", foreground=RED)
        tree.tag_configure("ok", foreground=GREEN)
        tree.heading("#0", text="Firmware signal name", anchor="w")
        tree.column("#0", width=335, minwidth=205)
        columns = (
            ("raw", "Raw", 93), ("scaled", "Scaled", 100), ("offset", "Byte / bit", 83),
            ("status", "Status", 73), ("notes", "Source note", 200),
        )
        for key, label, width in columns:
            tree.heading(key, text=label, anchor="w")
            tree.column(key, width=width, minwidth=65, stretch=key == "notes")
        vbar = ttk.Scrollbar(table, orient="vertical", command=tree.yview)
        hbar = ttk.Scrollbar(table, orient="horizontal", command=tree.xview)
        tree.configure(yscrollcommand=vbar.set, xscrollcommand=hbar.set)
        tree.grid(row=0, column=0, sticky="nsew")
        vbar.grid(row=0, column=1, sticky="ns")
        hbar.grid(row=1, column=0, sticky="ew")
        table.columnconfigure(0, weight=1)
        table.rowconfigure(0, weight=1)
        return tree

    def build_console(self, parent):
        heading = ttk.Frame(parent)
        heading.pack(fill="x", pady=(0, 6))
        ttk.Label(heading, text="Raw SPI Console", style="Section.TLabel").pack(side="left")
        ttk.Button(heading, text="Clear", command=self.clear_console).pack(side="right")
        self.pause_button = ttk.Button(heading, text="Pause console", command=self.toggle_console)
        self.pause_button.pack(side="right", padx=(0, 6))
        ttk.Checkbutton(heading, text="RX", variable=self.log_rx).pack(side="left", padx=(12, 4))
        ttk.Checkbutton(heading, text="TX", variable=self.log_tx).pack(side="left")
        panel = ttk.Frame(parent)
        panel.pack(fill="both", expand=True)
        self.console = tk.Text(panel, background="#000000", foreground="#b7e6ff",
                               font="TkFixedFont", wrap="none", height=7, state="disabled",
                               padx=9, pady=6, bd=0, highlightthickness=1,
                               highlightbackground="#d6e0e6", exportselection=False)
        vbar = ttk.Scrollbar(panel, orient="vertical", command=self.console.yview)
        hbar = ttk.Scrollbar(panel, orient="horizontal", command=self.console.xview)
        self.console.configure(yscrollcommand=vbar.set, xscrollcommand=hbar.set)
        self.console.grid(row=0, column=0, sticky="nsew")
        vbar.grid(row=0, column=1, sticky="ns")
        hbar.grid(row=1, column=0, sticky="ew")
        panel.columnconfigure(0, weight=1)
        panel.rowconfigure(0, weight=1)

    def start(self):
        try:
            location = int(self.location.get(), 0)
            if not 1 <= location <= 0xFFFFFFFF:
                raise ValueError
        except ValueError:
            self.settings_error = "Enter a nonzero 32-bit Location ID."
            return
        try:
            clock_khz = int(self.clock_khz.get())
            actual_khz = MAX_CLOCK_KHZ / (clock_divisor(clock_khz) + 1)
        except ValueError:
            self.settings_error = f"Enter a whole-number SCLK from 1 to {MAX_CLOCK_KHZ} kHz."
            return
        try:
            payload = None
            if self.payload_words == BENCH_PAYLOAD_WORDS:
                payload = self.tx_panel.payload()
            self.acq.start(Settings(location, int(self.cs.get()), self.payload_words,
                                    self.allow_recovery, clock_khz), tx_payload=payload)
        except (OSError, RuntimeError, ValueError) as exc:
            self.settings_error = str(exc)
            return
        self.tx_panel.status.set("")
        self.settings_error = ""
        self.actual_clock.set(f"Actual SCLK {actual_khz:g} kHz")
        self.shown_packet = None
        self.shown_values = None
        self.summary.set("Waiting for a valid frame")
        self.frame_detail.set("")
        for index, (tree, row) in self.rows.items():
            tree.set(row, "status", "—")
            tree.set(row, "raw", "—")
            tree.set(row, "scaled", "—")
            tree.item(row, tags=("stripe",) if index % 2 else ())

    def toggle_console(self):
        self.paused = not self.paused
        self.acq.enable_console(not self.paused)
        self.pause_button.configure(text="Resume console" if self.paused else "Pause console")

    def toggle_console_view(self):
        if str(self.raw_pane) in self.split.panes():
            self.split.forget(self.raw_pane)
            self.console_toggle.configure(text="▸ Raw SPI Console")
        else:
            self.split.add(self.raw_pane, weight=2)
            self.console_toggle.configure(text="▾ Raw SPI Console")

    def clear_console(self):
        self.acq.clear_console()
        self.console.configure(state="normal")
        self.console.delete("1.0", "end")
        self.console.configure(state="disabled")
        self.console_lines = 0

    def append_console(self, frames):
        tailing = self.console.yview()[1] >= 0.999
        lines = []
        log_rx, log_tx = self.log_rx.get(), self.log_tx.get()
        for when, rx, tx, control in frames:
            stamp = timestamp(when)
            if log_tx:
                direction = "TX ctrl" if control else "TX poll"
                lines.append(f"{stamp}  |  {direction}  |  {len(tx):3} B  |  {tx.hex(' ').upper()}\n")
            if log_rx:
                lines.append(f"{stamp}  |  RX       |  {len(rx):3} B  |  {rx.hex(' ').upper()}\n")
        if not lines:
            return
        self.console.configure(state="normal")
        self.console.insert("end", "".join(lines))
        self.console_lines += len(lines)
        overflow = self.console_lines - CONSOLE_LINES
        if overflow > 0:
            self.console.delete("1.0", f"{overflow + 1}.0")
            self.console_lines = CONSOLE_LINES
        if tailing:
            self.console.see("end")
        self.console.configure(state="disabled")

    def show_packet(self, packet, when):
        self.shown_packet = packet
        crc = "Recovered · 15-bit CRC match" if packet.recovered else "CRC OK"
        self.summary.set(f"Seq. {packet.sequence}")
        self.frame_detail.set(f"{when:%H:%M:%S}.{when.microsecond // 1000:03d}\n{crc}")
        for index, (field, value) in enumerate(zip(FIELDS, packet.values)):
            if self.shown_values is not None and value == self.shown_values[index]:
                continue
            tree, row = self.rows[index]
            if field.kind == "i16" or field.bit is not None:
                raw = str(value)
            else:
                raw = f"0x{value:0{8 if field.kind == 'u32' else 4}X}"
            tree.set(row, "raw", raw)
            if field.msb is not None:
                tree.set(row, "scaled", f"{value * field.msb / 16384:.7g} {field.unit}".rstrip())
            fault = field.group in {"inputBit", "inputPeripheralFault"} and field.bit is not None
            tree.set(row, "status", ("● Fault" if value else "✓ OK") if fault else "—")
            tags = ("stripe",) if index % 2 else ()
            if fault:
                tags += ("fault" if value else "ok",)
            tree.item(row, tags=tags)
        self.shown_values = packet.values
        if self.faults_only.get():
            self.filter_signals()

    def poll(self):
        self.generator.poll()
        self.ate.poll()
        snapshot, raw = self.acq.poll()
        self.gpio.poll(snapshot.state, self.ate.active)
        running = self.acq.running
        self.tx_panel.refresh(snapshot.last_tx_payload, snapshot.state == "Acquiring" and self.acq.cyclic)
        colors = {"Connecting": "#ffd190", "Acquiring": "#66d9ad", "Stopping": "#ffd190", "Error": "#ffa3a7"}
        self.status.configure(text=f"●  {snapshot.state}", foreground=colors.get(snapshot.state, "#cfdee7"))
        self.start_button.configure(state="disabled" if running or self.closing else "normal")
        self.stop_button.configure(state="normal" if running and snapshot.state != "Stopping" else "disabled")
        for widget, enabled_state in self.setting_widgets:
            widget.configure(state="disabled" if running else enabled_state)
        for label, value in zip(self.counts, (snapshot.received, snapshot.accepted, snapshot.rejected,
                                               snapshot.transmitted, snapshot.tx_errors)):
            self.counts[label].set(f"{value:,}")
        if self.settings_error:
            self.error.set(self.settings_error)
        elif snapshot.error or snapshot.last_rejection:
            self.error.set(snapshot.error or f"Last rejected transfer — {snapshot.last_rejection}")
        elif running:
            self.error.set("Waiting for SPI data" if not snapshot.received else "No transfer errors reported")

        if raw and not self.paused:
            self.append_console(raw)
        if snapshot.latest is not None and snapshot.latest is not self.shown_packet:
            self.show_packet(snapshot.latest, snapshot.latest_time)

        if self.closing and not running and self.generator.closed:
            self.root.destroy()
        else:
            self.root.after(POLL_MS, self.poll)

    def close(self):
        self.closing = True
        self.generator.close()
        self.ate.runner.stop()
        self.acq.stop()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--location", default="", help="prefill the FTDI Location ID")
    parser.add_argument("--cs", type=int, choices=range(5), default=0, help="prefill chip select")
    parser.add_argument("--payload-words", type=int, choices=(SOURCE_PAYLOAD_WORDS, BENCH_PAYLOAD_WORDS),
                        default=BENCH_PAYLOAD_WORDS, help="sensor payload size (default: 119 words)")
    parser.add_argument("--no-bit-recovery", action="store_true",
                        help="require an unshifted frame and a full 16-bit CRC match")
    args = parser.parse_args()
    root = tk.Tk()
    Monitor(root, args.location, args.cs, payload_words=args.payload_words,
            allow_recovery=not args.no_bit_recovery)
    root.mainloop()


if __name__ == "__main__":
    main()
