"""Launch the direct FT2232 GPIO controller with python app.py."""
import tkinter as tk
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tkinter import filedialog, messagebox, ttk
from xml.etree.ElementTree import ParseError

from expander import Expander, SimulatedSpi
from reference import load_reference, number
from transport import D2xx, FtdiSpi

DEFAULT_XML = Path(__file__).with_name("gpio_reference.xml")


class App:
    def __init__(self, root):
        self.root = root
        root.title("GPIO Workbench")
        root.minsize(720, 550)
        self.pool = ThreadPoolExecutor(max_workers=1)
        self.chip = self.future = self.delay = self.run = None
        self.closing = False
        self.mode = tk.StringVar(value="Simulation")
        self.location = tk.StringVar()
        self.address = tk.StringVar()
        self.status = tk.StringVar(value="Disconnected")
        self.source = tk.StringVar()
        self.pins = {}
        self.actions = []
        self.tests = []

        panel = ttk.Frame(root, padding=16)
        panel.pack(fill="both", expand=True)
        ttk.Label(panel, text="GPIO Workbench", font=("TkDefaultFont", 20, "bold")).pack(anchor="w")
        ttk.Label(panel, text="MCP23S17    /    FT2232 SPI    /    100 kHz").pack(anchor="w", pady=(1, 12))
        bar = ttk.Frame(panel)
        bar.pack(fill="x")
        self.mode_box = ttk.Combobox(bar, textvariable=self.mode, values=("Simulation", "Hardware"),
                                     width=11, state="readonly")
        self.loc_box = ttk.Combobox(bar, textvariable=self.location, width=12)
        self.addr_box = ttk.Combobox(bar, textvariable=self.address, values=list(range(8)),
                                     width=4, state="readonly")
        for col, (label, widget) in enumerate((("Connection", self.mode_box),
                                               ("Location ID", self.loc_box), ("A2:A0", self.addr_box))):
            ttk.Label(bar, text=label).grid(row=0, column=col, sticky="w")
            widget.grid(row=1, column=col, padx=(0, 10), sticky="w")
        self.scan = ttk.Button(bar, text="Find adapters", command=self.discover)
        self.scan.grid(row=1, column=3, padx=(0, 10))
        self.connect = ttk.Button(bar, text="Connect", command=self.toggle)
        self.connect.grid(row=1, column=4)
        self.mode_box.bind("<<ComboboxSelected>>", lambda _: self.controls())

        book = ttk.Notebook(panel)
        book.pack(fill="both", expand=True, pady=14)
        manual, xml = ttk.Frame(book, padding=12), ttk.Frame(book, padding=12)
        book.add(manual, text="Pin control")
        book.add(xml, text="XML sequence")
        for col, bank in enumerate("AB"):
            manual.columnconfigure(col, weight=1)
            group = ttk.LabelFrame(manual, text=f"Port {bank}", padding=8)
            group.grid(row=0, column=col, sticky="new", padx=4)
            for i in range(8):
                pin = f"GPIO{bank}{i}"
                ttk.Label(group, text=pin).grid(row=i, column=0, sticky="w", pady=3)
                state = self.pins[pin] = tk.StringVar(value="—")
                ttk.Label(group, textvariable=state, width=9).grid(row=i, column=1)
                for k, (title, value) in enumerate((("Low", 0), ("High", 1), ("Input", None)), 2):
                    btn = ttk.Button(group, text=title, width=5,
                                     command=lambda p=pin, v=value: self.manual(p, v))
                    btn.grid(row=i, column=k, padx=1)
                    self.actions.append(btn)
        refresh = ttk.Button(manual, text="Refresh readings", command=self.refresh)
        refresh.grid(row=1, column=0, pady=10, sticky="w")
        self.actions.append(refresh)

        filebar = ttk.Frame(xml)
        filebar.pack(fill="x")
        ttk.Label(filebar, textvariable=self.source).pack(side="left")
        self.open_btn = ttk.Button(filebar, text="Open XML…", command=self.choose_file)
        self.open_btn.pack(side="right")
        self.test_box = ttk.Combobox(xml, state="readonly")
        self.test_box.pack(fill="x", pady=8)
        self.test_box.bind("<<ComboboxSelected>>", lambda _: self.show_test())
        table = ttk.Frame(xml)
        table.pack(fill="both", expand=True)
        self.tree = ttk.Treeview(table, columns=("step", "pin", "value", "delay"),
                                 show="headings", selectmode="browse", height=6)
        for key, title in zip(self.tree["columns"], ("Step", "Signal", "Output", "Post-delay (ms)")):
            self.tree.heading(key, text=title)
            self.tree.column(key, width=92, anchor="center")
        scroll = ttk.Scrollbar(table, orient="vertical", command=self.tree.yview)
        self.tree.configure(yscrollcommand=scroll.set)
        scroll.pack(side="right", fill="y")
        self.tree.pack(fill="both", expand=True)
        runbar = ttk.Frame(xml)
        runbar.pack(fill="x", pady=(10, 0))
        self.step_btn = ttk.Button(runbar, text="Run selected step", command=lambda: self.start(True))
        self.test_btn = ttk.Button(runbar, text="Run test", command=lambda: self.start(False))
        self.stop_btn = ttk.Button(runbar, text="Stop", command=self.stop)
        for btn in (self.step_btn, self.test_btn, self.stop_btn):
            btn.pack(side="left", padx=(0, 6))
        ttk.Label(panel, textvariable=self.status, wraplength=680).pack(anchor="w")
        self.load(DEFAULT_XML)
        self.controls()
        root.protocol("WM_DELETE_WINDOW", self.quit)

    def controls(self):
        idle = self.future is None and self.run is None and not self.closing
        connected = self.chip is not None
        hardware = self.mode.get() == "Hardware"
        setup = idle and not connected
        def enable(widget, flag, state="normal"):
            widget.configure(state=state if flag else "disabled")
        enable(self.mode_box, setup, "readonly")
        enable(self.loc_box, setup and hardware)
        enable(self.addr_box, setup, "readonly")
        enable(self.scan, setup and hardware)
        enable(self.open_btn, setup)
        enable(self.connect, idle)
        self.connect.configure(text="Disconnect" if connected else "Connect")
        for btn in self.actions:
            enable(btn, idle and connected)
        enable(self.test_box, idle and self.tests, "readonly")
        for btn in (self.step_btn, self.test_btn):
            enable(btn, idle and connected and self.tests)
        enable(self.stop_btn, self.run is not None and not self.closing)

    def choose_file(self):
        path = filedialog.askopenfilename(filetypes=[("XML reference", "*.xml"), ("All files", "*")])
        if path:
            self.load(Path(path))

    def load(self, path):
        try:
            location, address, tests = load_reference(path)
        except (OSError, ValueError, ParseError) as exc:
            messagebox.showerror("XML reference", str(exc))
            return
        self.tests = tests
        self.location.set(hex(location))
        self.address.set(str(address))
        self.source.set(path.name)
        self.test_box.configure(values=[f"{i}. {t.name}   ({t.iterations}×)" for i, t in enumerate(tests, 1)])
        self.test_box.current(0)
        self.show_test()
        self.controls()

    def show_test(self):
        self.tree.delete(*self.tree.get_children())
        for i, step in enumerate(self.tests[self.test_box.current()].steps):
            self.tree.insert("", "end", iid=str(i), values=(i+1, step.pin, step.level, step.delay_ms))
        self.tree.selection_set("0")

    def submit(self, operation, done):
        self.future = self.pool.submit(operation)
        self.controls()
        def poll():
            if not self.future.done():
                self.root.after(20, poll)
                return
            future, self.future = self.future, None
            try:
                result = future.result()
            except Exception as exc:
                self.stop()
                try:
                    self.disconnect()
                except OSError as cleanup:
                    self.status.set(f"{exc} (close failed: {cleanup})")
                else:
                    self.status.set(f"Disconnected · {exc}")
            else:
                done(result)
            if self.closing:
                self.quit()
            else:
                self.controls()
        self.root.after(20, poll)

    def discover(self):
        def found(devices):
            locations = [hex(loc) for loc in devices]
            self.loc_box.configure(values=locations)
            if len(locations) == 1:
                self.location.set(locations[0])
            self.status.set("  ·  ".join(f"{loc:#x} {desc}" for loc, (_, desc) in devices.items())
                            or "No FT2232 interfaces found. Check USB and the D2XX driver.")
        self.submit(lambda: D2xx().interfaces(), found)

    def toggle(self):
        if self.chip:
            self.submit(self.chip.spi.close, lambda _: self.clear())
            return
        try:
            addr = number(self.address.get(), "Address", 0, 7)
            loc = number(self.location.get(), "Location ID", 1, 0xffffffff, 0)
        except ValueError as exc:
            self.status.set(str(exc))
            return
        simulation = self.mode.get() == "Simulation"
        def open_chip():
            spi = SimulatedSpi(addr) if simulation else FtdiSpi(loc)
            try:
                chip = Expander(spi, addr)
                chip.probe()
                return chip, chip.snapshot()
            except Exception:
                spi.close()
                raise
        def opened(result):
            self.chip, readings = result
            self.display(readings, f"Connected to address {addr}")
        self.status.set("Connecting…")
        self.submit(open_chip, opened)

    def clear(self):
        self.chip = None
        self.status.set("Disconnected")
        for state in self.pins.values():
            state.set("—")

    def disconnect(self):
        try:
            if self.chip:
                self.chip.spi.close()
        finally:
            self.clear()

    def display(self, readings, text):
        for bank, (direction, value) in zip("AB", readings):
            for bit in range(8):
                prefix = "IN" if direction & (1 << bit) else "OUT"
                self.pins[f"GPIO{bank}{bit}"].set(f"{prefix}  {(value >> bit) & 1}")
        self.status.set(f"{self.mode.get()} · {text}")

    def refresh(self):
        self.submit(self.chip.snapshot, lambda data: self.display(data, "Readings refreshed"))

    def drive(self, pin, level, done):
        def work():
            self.chip.set_pin(pin, level)
            return self.chip.snapshot()
        self.submit(work, done)

    def manual(self, pin, level):
        label = "input" if level is None else f"output {level}"
        self.drive(pin, level, lambda data: self.display(data, f"{pin} set to {label}"))

    def start(self, single):
        test = self.tests[self.test_box.current()]
        selected = self.tree.selection()
        if single and not selected:
            self.status.set("Select a step to run.")
            return
        indices = [int(selected[0])] if single else range(len(test.steps))
        repeats = 1 if single else test.iterations
        self.run = ((n, i) for n in range(1, repeats + 1) for i in indices)
        self.next_step()

    def next_step(self):
        self.delay = None
        item = next(self.run, None)
        if item is None:
            self.run = None
            self.status.set(f"{self.mode.get()} · Sequence complete")
            self.controls()
            return
        n, i = item
        step = self.tests[self.test_box.current()].steps[i]
        self.tree.selection_set(str(i))
        self.tree.see(str(i))
        def verified(data):
            if self.run is None:
                self.display(data, "Stopped after the current write")
                return
            self.display(data, f"Iteration {n}, step {i+1} · {step.pin} = {step.level} verified")
            self.delay = self.root.after(step.delay_ms, self.next_step)
        self.drive(step.pin, step.level, verified)

    def stop(self):
        if self.delay is not None:
            self.root.after_cancel(self.delay)
            self.delay = None
        self.run = None
        self.status.set(f"{self.mode.get()} · Sequence stopped")
        self.controls()

    def quit(self):
        self.closing = True
        self.stop()
        if self.future is None:
            try:
                self.disconnect()
            finally:
                self.pool.shutdown()
                self.root.destroy()


if __name__ == "__main__":
    window = tk.Tk()
    App(window)
    window.mainloop()
