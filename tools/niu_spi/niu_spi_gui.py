"""Windows diagnostic UI for the NIU FTDI/MibSPI2 link."""

import argparse
import time
import tkinter as tk
from tkinter import font, ttk

from acquisition import Acquisition, Settings
from packet_decoder import BENCH_PAYLOAD_WORDS, SOURCE_PAYLOAD_WORDS
from read_niu_spi import DEFAULT_CLOCK_KHZ, MAX_CLOCK_KHZ, clock_divisor
from sensor_layout import FIELDS


BG = "#101824"
PANEL = "#182433"
EDGE = "#30445a"
FG = "#ecf4fc"
MUTED = "#a9bed1"
ACCENT = "#67baff"
GREEN = "#62ddab"
AMBER = "#ffca77"
RED = "#ff9292"
POLL_MS = 100
CONSOLE_LINES = 500
SOURCE_PROFILE = "100 words · PrivateNIU"
BENCH_PROFILE = "119 words · Framing only"


def timestamp(when):
    return when.isoformat(sep=" ", timespec="milliseconds")


def configure_theme(root):
    base = font.nametofont("TkDefaultFont")
    base.configure(family="Segoe UI" if "Segoe UI" in font.families() else base["family"], size=10)
    style = ttk.Style(root)
    style.theme_use("clam")
    style.configure(".", background=BG, foreground=FG, bordercolor=EDGE, font=base)
    style.configure("TLabel", background=BG, foreground=FG)
    style.configure("Muted.TLabel", foreground=MUTED)
    style.configure("Title.TLabel", font=(base["family"], 19, "bold"))
    style.configure("Section.TLabel", font=(base["family"], 11, "bold"))
    style.configure("TButton", background=PANEL, padding=(12, 5), relief="flat")
    style.configure("Start.TButton", background="#1c547e")
    style.map("TButton", background=[("active", EDGE)], foreground=[("disabled", "#74869a")])
    style.configure("TEntry", fieldbackground=PANEL, insertcolor=FG, padding=4)
    style.configure("TCombobox", fieldbackground=PANEL, selectbackground=PANEL, selectforeground=FG,
                    background=PANEL, arrowcolor=FG, padding=4)
    style.map("TCombobox", fieldbackground=[("readonly", PANEL)], foreground=[("readonly", FG)])
    style.configure("TCheckbutton", indicatorbackground=PANEL, indicatorforeground=FG)
    style.map("TCheckbutton", background=[("disabled", BG), ("active", BG)],
              foreground=[("disabled", MUTED)], indicatorbackground=[("disabled", PANEL)])
    style.configure("TNotebook", borderwidth=0, tabmargins=(0, 0, 0, 3))
    style.configure("TNotebook.Tab", padding=(13, 6), background=PANEL, foreground=MUTED)
    style.map("TNotebook.Tab", background=[("selected", EDGE)], foreground=[("selected", FG)])
    style.configure("TPanedwindow", background=EDGE, sashthickness=6)
    style.configure("Treeview", background=PANEL, fieldbackground=PANEL, rowheight=27, borderwidth=0)
    style.configure("Treeview.Heading", foreground=FG, background=EDGE, relief="flat", padding=5)
    style.map("Treeview", background=[("selected", "#24577e")], foreground=[("selected", FG)])
    for axis in ("Vertical", "Horizontal"):
        style.configure(f"{axis}.TScrollbar", background=EDGE, troughcolor=PANEL, arrowcolor=MUTED)


class Monitor:
    def __init__(self, root, location, cs):
        self.root = root
        self.acq = Acquisition()
        self.paused = False
        self.closing = False
        self.shown_packet = None
        self.shown_values = None
        self.shown_count = 0
        self.rate_mark = time.monotonic(), 0, 0
        self.console_lines = 0
        self.settings_error = ""
        self.rows = {}
        self.setting_widgets = []

        self.location = tk.StringVar(value=location)
        self.cs = tk.StringVar(value=str(cs))
        self.interval = tk.StringVar(value="100")
        self.clock_khz = tk.StringVar(value=str(DEFAULT_CLOCK_KHZ))
        self.sclk = tk.StringVar(value=f"SCLK {DEFAULT_CLOCK_KHZ} kHz")
        self.profile = tk.StringVar(value=SOURCE_PROFILE)
        self.allow_recovery = tk.BooleanVar(value=False)
        self.counter = tk.StringVar()
        self.frequency = tk.StringVar(value="SPI  — Hz     /     Signal refresh  — Hz")
        self.summary = tk.StringVar(value="Waiting for a validated sensor frame")
        self.error = tk.StringVar(value="Diagnostics will appear here during capture.")

        root.title("NIU SPI Monitor")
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
        content = ttk.Frame(self.root, padding=(18, 12, 18, 12))
        content.pack(fill="both", expand=True)
        header = ttk.Frame(content)
        header.pack(fill="x", pady=(0, 8))
        ttk.Label(header, text="NIU SPI Monitor", style="Title.TLabel").pack(side="left")
        self.stop_button = ttk.Button(header, text="Stop", command=self.acq.stop)
        self.stop_button.pack(side="right")
        self.start_button = ttk.Button(header, text="Start", command=self.start, style="Start.TButton")
        self.start_button.pack(side="right", padx=(0, 6))
        self.status = ttk.Label(header, text="●  Disconnected", foreground=MUTED)
        self.status.pack(side="right", padx=12)

        controls = ttk.Frame(content)
        controls.pack(fill="x", pady=(0, 7))
        self.add_setting(controls, "FTDI Location ID", ttk.Entry(controls, textvariable=self.location, width=12))
        self.add_setting(controls, "Chip select", ttk.Combobox(
            controls, textvariable=self.cs, values=("0", "1", "2", "3", "4"), width=5, state="readonly"))
        self.add_setting(controls, "Transfer gap (ms)", ttk.Entry(
            controls, textvariable=self.interval, width=8))
        self.add_setting(controls, "SCLK (kHz)", ttk.Entry(controls, textvariable=self.clock_khz, width=8))
        self.add_setting(controls, "Frame profile", ttk.Combobox(
            controls, textvariable=self.profile, values=(SOURCE_PROFILE, BENCH_PROFILE),
            width=24, state="readonly"))
        recover = ttk.Checkbutton(controls, text="Allow 1-bit recovery", variable=self.allow_recovery)
        recover.grid(row=1, column=len(self.setting_widgets), sticky="w", padx=(0, 12))
        self.setting_widgets.append((recover, "normal"))

        diagnostics = ttk.Frame(content)
        diagnostics.pack(fill="x", pady=(0, 8))
        ttk.Label(diagnostics, textvariable=self.counter).pack(side="left")
        ttk.Label(diagnostics, textvariable=self.frequency, style="Muted.TLabel").pack(side="right")
        ttk.Label(diagnostics, textvariable=self.sclk, style="Muted.TLabel").pack(side="right", padx=12)

        split = ttk.Panedwindow(content, orient="vertical")
        split.pack(fill="both", expand=True)
        values = ttk.Frame(split, padding=(0, 8, 0, 5))
        raw = ttk.Frame(split, padding=(0, 7, 0, 0))
        split.add(values, weight=3)
        split.add(raw, weight=2)
        self.build_signals(values)
        self.build_console(raw)
        message = ttk.Label(content, textvariable=self.error, style="Muted.TLabel")
        message.pack(fill="x", pady=(8, 0))
        message.bind("<Configure>", lambda event: message.configure(wraplength=event.width))

    def add_setting(self, parent, label, widget):
        column = len(self.setting_widgets)
        ttk.Label(parent, text=label, style="Muted.TLabel").grid(row=0, column=column, sticky="w")
        widget.grid(row=1, column=column, padx=(0, 12), sticky="w")
        self.setting_widgets.append((widget, widget.cget("state")))

    def build_signals(self, parent):
        title = ttk.Frame(parent)
        title.pack(fill="x", pady=(0, 7))
        ttk.Label(title, text="Decoded sensor data", style="Section.TLabel").pack(side="left")
        ttk.Label(title, textvariable=self.summary, style="Muted.TLabel").pack(side="right")
        notebook = ttk.Notebook(parent)
        notebook.pack(fill="both", expand=True)
        names = {
            "inputAnalog": "Analog Inputs",
            "inputDiscrete": "Discrete Inputs",
            "inputBit": "Built-In Test",
            "inputPeripheralFault": "Peripheral Faults",
        }
        tabs, groups = {}, {}
        for index, field in enumerate(FIELDS):
            root_group = field.group.split(".")[0]
            if root_group not in tabs:
                tabs[root_group] = self.make_tree(notebook, names[root_group])
            tree = tabs[root_group]
            if field.group not in groups:
                parent = groups.get(root_group, "")
                subgroup = field.group.rsplit(".", 1)[-1]
                groups[field.group] = tree.insert(parent, "end", text=subgroup, open=True, tags=("group",))
            offset = f"{field.offset}" if field.bit is None else f"{field.offset} / {field.bit}"
            row = tree.insert(groups[field.group], "end", text=field.name,
                              values=("—", "—", offset, field.note))
            self.rows[index] = tree, row

    def make_tree(self, notebook, name):
        page = ttk.Frame(notebook)
        notebook.add(page, text=name)
        tree = ttk.Treeview(page, columns=("raw", "scaled", "offset", "notes"), selectmode="browse")
        tree.tag_configure("group", background="#25394e", foreground=ACCENT)
        tree.tag_configure("fault", foreground=RED)
        tree.heading("#0", text="Firmware signal name", anchor="w")
        tree.column("#0", width=400, minwidth=260)
        columns = (
            ("raw", "Raw", 110), ("scaled", "Scaled", 110),
            ("offset", "Byte / bit", 100), ("notes", "Source note", 365),
        )
        for key, label, width in columns:
            tree.heading(key, text=label, anchor="w")
            tree.column(key, width=width, minwidth=70, stretch=key == "notes")
        vbar = ttk.Scrollbar(page, orient="vertical", command=tree.yview)
        hbar = ttk.Scrollbar(page, orient="horizontal", command=tree.xview)
        tree.configure(yscrollcommand=vbar.set, xscrollcommand=hbar.set)
        tree.grid(row=0, column=0, sticky="nsew")
        vbar.grid(row=0, column=1, sticky="ns")
        hbar.grid(row=1, column=0, sticky="ew")
        page.columnconfigure(0, weight=1)
        page.rowconfigure(0, weight=1)
        return tree

    def build_console(self, parent):
        heading = ttk.Frame(parent)
        heading.pack(fill="x", pady=(0, 6))
        ttk.Label(heading, text="Raw SPI Console", style="Section.TLabel").pack(side="left")
        ttk.Button(heading, text="Clear", command=self.clear_console).pack(side="right")
        self.pause_button = ttk.Button(heading, text="Pause console", command=self.toggle_console)
        self.pause_button.pack(side="right", padx=(0, 6))
        ttk.Label(heading, text="Timestamp  /  Bytes  /  Hex", style="Muted.TLabel").pack(
            side="left", padx=12)
        panel = ttk.Frame(parent)
        panel.pack(fill="both", expand=True)
        self.console = tk.Text(panel, background="#000000", foreground="#b7e6ff",
                               font="TkFixedFont", wrap="none", height=7, state="disabled",
                               padx=9, pady=6, bd=0, highlightthickness=1,
                               highlightbackground=EDGE, exportselection=False)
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
            interval = int(self.interval.get())
            if not (1 <= location <= 0xFFFFFFFF and 0 <= interval <= 60000):
                raise ValueError
        except ValueError:
            self.settings_error = "Enter a nonzero 32-bit Location ID and a pause from 0 to 60000 ms."
            return
        try:
            clock_khz = int(self.clock_khz.get())
            actual_khz = MAX_CLOCK_KHZ / (clock_divisor(clock_khz) + 1)
        except ValueError:
            self.settings_error = f"Enter a whole-number SCLK from 1 to {MAX_CLOCK_KHZ} kHz."
            return
        payload = BENCH_PAYLOAD_WORDS if self.profile.get() == BENCH_PROFILE else SOURCE_PAYLOAD_WORDS
        try:
            self.acq.start(Settings(location, int(self.cs.get()), interval / 1000, payload,
                                    self.allow_recovery.get(), clock_khz))
        except (OSError, RuntimeError) as exc:
            self.settings_error = str(exc)
            return
        self.settings_error = ""
        self.sclk.set(f"SCLK {actual_khz:g} kHz")
        self.shown_packet = None
        self.shown_values = None
        self.shown_count = 0
        self.rate_mark = time.monotonic(), 0, 0
        self.frequency.set("SPI  — Hz     /     Signal refresh  — Hz")
        self.summary.set("Waiting for a validated sensor frame")
        for tree, row in self.rows.values():
            tree.set(row, "raw", "—")
            tree.set(row, "scaled", "—")
            tree.item(row, tags=())

    def toggle_console(self):
        self.paused = not self.paused
        self.acq.enable_console(not self.paused)
        self.pause_button.configure(text="Resume console" if self.paused else "Pause console")

    def clear_console(self):
        self.acq.clear_console()
        self.console.configure(state="normal")
        self.console.delete("1.0", "end")
        self.console.configure(state="disabled")
        self.console_lines = 0

    def append_console(self, frames):
        tailing = self.console.yview()[1] >= 0.999
        text = "".join(f"{timestamp(when)}  |  {len(raw):3} B  |  {raw.hex(' ').upper()}\n"
                       for when, raw in frames)
        self.console.configure(state="normal")
        self.console.insert("end", text)
        self.console_lines += len(frames)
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
        detail = " · layout unverified" if packet.values is None else ""
        self.summary.set(f"Last accepted · Seq {packet.sequence}  /  {timestamp(when)}  /  {crc}{detail}")
        if packet.values is None:
            return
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
            tree.item(row, tags=("fault",) if fault and value else ())
        self.shown_values = packet.values
        self.shown_count += 1

    def poll(self):
        snapshot, raw = self.acq.poll()
        running = self.acq.running
        colors = {"Connecting": AMBER, "Acquiring": GREEN, "Stopping": AMBER, "Error": RED}
        self.status.configure(text=f"●  {snapshot.state}", foreground=colors.get(snapshot.state, MUTED))
        self.start_button.configure(state="disabled" if running or self.closing else "normal")
        self.stop_button.configure(state="normal" if running and snapshot.state != "Stopping" else "disabled")
        for widget, enabled_state in self.setting_widgets:
            widget.configure(state="disabled" if running else enabled_state)
        self.counter.set(
            f"Received {snapshot.received:,}     /     Invalid {snapshot.rejected:,}"
            f"     /     Recovered {snapshot.recovered:,}     /     Console drops {snapshot.console_dropped:,}"
        )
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

        now = time.monotonic()
        t0, received0, shown0 = self.rate_mark
        elapsed = now - t0
        if elapsed >= 1:
            spi_hz = (snapshot.received - received0) / elapsed
            refresh_hz = (self.shown_count - shown0) / elapsed
            self.frequency.set(f"SPI  {spi_hz:.1f} Hz     /     Signal refresh  {refresh_hz:.1f} Hz")
            self.rate_mark = now, snapshot.received, self.shown_count
        if self.closing and not running:
            self.root.destroy()
        else:
            self.root.after(POLL_MS, self.poll)

    def close(self):
        self.closing = True
        self.acq.stop()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--location", default="", help="prefill the FTDI Location ID")
    parser.add_argument("--cs", type=int, choices=range(5), default=0, help="prefill chip select")
    args = parser.parse_args()
    root = tk.Tk()
    Monitor(root, args.location, args.cs)
    root.mainloop()


if __name__ == "__main__":
    main()
