"""EQUIPMENT ATP MANAGER desktop workbench."""

import argparse
import configparser
from datetime import datetime
from pathlib import Path
from queue import Empty, Queue
import re
from threading import Event, Thread
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
from uuid import uuid4

from execution import RunLog, run
from files import Configuration, load_session, read_xml
from hardware import support
from live_dashboard import Dashboard, load_dashboard
from mil1553 import load_icd
from mil1553_service import BusService, LiveMemory
from workbench import REPO, use_reference

use_reference()
from workbench_theme import BG, GREEN, MUTED, RED, STRIPE, configure_theme


APP = "Equipment ATP Manager"
DEMO = Path(__file__).resolve().parent / "examples" / "operator_demo.xml"
DEFAULT_OUTPUT = Path(__file__).resolve().parent / "output"
RESOURCES = ("TestFile", "ShMemFile", "IcdFile", "LEDFile")
FILE_TYPES = (("XML files", "*.xml"), ("All files", "*.*"))


def table(parent, columns, widths, *, selectable="browse"):
    container = ttk.Frame(parent)
    container.pack(fill="both", expand=True)
    view = ttk.Treeview(container, columns=columns, show="headings", selectmode=selectable)
    vertical = ttk.Scrollbar(container, orient="vertical", command=view.yview)
    horizontal = ttk.Scrollbar(container, orient="horizontal", command=view.xview)
    view.configure(yscrollcommand=vertical.set, xscrollcommand=horizontal.set)
    vertical.pack(side="right", fill="y")
    horizontal.pack(side="bottom", fill="x")
    view.pack(fill="both", expand=True)
    for name, width in zip(columns, widths):
        view.heading(name, text=name)
        view.column(name, width=width, minwidth=40)
    view.tag_configure("stripe", background=STRIPE)
    view.tag_configure("pass", foreground=GREEN)
    view.tag_configure("fail", foreground=RED)
    return view


def clear(tree):
    tree.delete(*tree.get_children())


def caption(parent, text):
    return ttk.Label(parent, text=text, style="Caption.TLabel")


class App:
    def __init__(self, root, config_path=None, session_path=None, output=DEFAULT_OUTPUT, simulate_shmem=False, resources=None):
        self.root = root
        self.output = Path(output).resolve()
        self.simulate_shmem = simulate_shmem
        self.bus = None
        self.driver = tk.StringVar(value="AIM")
        self.bus_state = tk.StringVar(value="Disconnected")
        self.gui_state = tk.StringVar(value="Select an LEDFile in Configuration.")
        self.config = Configuration()
        self.overrides = {}
        self.session = None
        self.checked = set()
        self.events = Queue()
        self.cancel = Event()
        self.busy = False
        self.closing = False
        self.prompt_window = None
        self.status = tk.StringVar(value="Load an ATP test definition")
        self.mode = tk.StringVar(value="●  SHMEM simulation" if simulate_shmem else "●  Offline")
        self.config_name = tk.StringVar(value="No configuration loaded")
        self.session_name = tk.StringVar(value="No test definition loaded")
        self.details = tk.StringVar(value="Select a step to review its attributes.")
        self.progress_label = tk.StringVar(value="0 / 0 iterations")
        self.paths = tk.StringVar(value=str(self.output))
        self.live = tk.BooleanVar()
        self.metadata = {key: tk.StringVar() for key in ("PN", "SN", "Operator")}
        self.lock_during_run = []
        root.title(APP)
        root.geometry("1140x760")
        root.minsize(910, 630)
        root.configure(background=BG)
        root.protocol("WM_DELETE_WINDOW", self.close)
        configure_theme(root)
        self.build()
        if config_path:
            self.load_config(config_path, load_tests=not session_path)
        if session_path:
            self.load_test(session_path)
        if resources:
            self.overrides.update(resources)
            self.refresh_config()
            self.refresh_dashboard()
        self.poll()

    def button(self, parent, label, action, *, side="left", style="TButton", lock=True):
        button = ttk.Button(parent, text=label, command=action, style=style)
        button.pack(side=side, padx=(0, 7))
        if lock:
            self.lock_during_run.append(button)
        return button

    def build(self):
        header = ttk.Frame(self.root, style="Header.TFrame", padding=(20, 12))
        header.pack(fill="x")
        ttk.Label(header, text=APP, style="Title.TLabel").pack(side="left")
        self.stop_button = self.button(header, "Stop", self.stop, side="right",
                                       style="Header.TButton", lock=False)
        self.stop_button.state(["disabled"])
        self.button(header, "Run Selected", self.start, side="right", style="Primary.TButton")
        ttk.Label(header, textvariable=self.mode, style="Header.TLabel").pack(side="right", padx=12)

        body = ttk.Frame(self.root, style="Workspace.TFrame", padding=(14, 11))
        body.pack(fill="both", expand=True)
        setup = ttk.Frame(body, style="Card.TFrame", padding=(12, 8))
        setup.pack(fill="x", pady=(0, 9))
        buttons = ttk.Frame(setup)
        buttons.pack(fill="x")
        self.button(buttons, "Load Configuration", self.choose_config)
        self.button(buttons, "Load Test XML", self.choose_test)
        self.button(buttons, "Open Offline Demo", lambda: self.load_test(DEMO))
        live = ttk.Checkbutton(buttons, text="Enable live hardware", variable=self.live,
                               command=self.update_mode)
        live.pack(side="right")
        if self.simulate_shmem:
            live.state(["disabled"])
        else:
            self.lock_during_run.append(live)
        filenames = ttk.Frame(setup)
        filenames.pack(fill="x", pady=(7, 4))
        ttk.Label(filenames, textvariable=self.config_name, style="Muted.TLabel").pack(side="left")
        ttk.Label(filenames, textvariable=self.session_name, style="Muted.TLabel").pack(side="right")
        identity = ttk.Frame(setup)
        identity.pack(fill="x", pady=(4, 0))
        for key, label in (("PN", "Part number"), ("SN", "Serial number"), ("Operator", "Operator")):
            group = ttk.Frame(identity)
            group.pack(side="left", padx=(0, 11))
            caption(group, label).pack(side="left", padx=(0, 6))
            entry = ttk.Entry(group, textvariable=self.metadata[key], width=19)
            entry.pack(side="left")
            self.lock_during_run.append(entry)

        self.tabs = ttk.Notebook(body)
        self.tabs.pack(fill="both", expand=True)
        self.build_tests()
        self.build_interfaces()
        self.build_1553()
        self.build_results()
        footer = ttk.Frame(body, style="Card.TFrame", padding=(10, 7))
        footer.pack(fill="x", pady=(8, 0))
        ttk.Label(footer, textvariable=self.status, style="Muted.TLabel").pack(side="left")
        ttk.Label(footer, textvariable=self.progress_label, style="Muted.TLabel").pack(side="right")
        self.progress = ttk.Progressbar(footer, length=160)
        self.progress.pack(side="right", padx=10)

    def panel(self, name):
        pane = ttk.Frame(self.tabs, style="Card.TFrame", padding=12)
        self.tabs.add(pane, text=name)
        return pane

    def build_tests(self):
        pane = self.panel("Test Plan")
        split = ttk.Panedwindow(pane, orient="horizontal")
        split.pack(fill="both", expand=True)
        left = ttk.Frame(split, padding=(0, 0, 8, 0))
        right = ttk.Frame(split, padding=(8, 0, 0, 0))
        split.add(left, weight=2)
        split.add(right, weight=3)
        caption(left, "TESTS").pack(anchor="w", pady=(0, 6))
        actions = ttk.Frame(left)
        actions.pack(fill="x", pady=(0, 6))
        self.button(actions, "Select All", lambda: self.select_all(True))
        self.button(actions, "Clear", lambda: self.select_all(False))
        self.tests = table(left, ("Run", "ID", "Name", "Runs", "Result"), (46, 58, 158, 47, 82))
        self.tests.bind("<Button-1>", self.click_test)
        self.tests.bind("<space>", self.space_test)
        self.tests.bind("<<TreeviewSelect>>", self.show_steps)
        caption(right, "STEPS").pack(anchor="w", pady=(0, 6))
        ttk.Label(right, textvariable=self.details, wraplength=450,
                  style="Muted.TLabel", justify="left").pack(side="bottom", fill="x", pady=(8, 0))
        self.steps = table(right, ("Step", "Port", "Command", "Signal", "Data"), (45, 80, 120, 115, 135))
        self.steps.bind("<<TreeviewSelect>>", self.show_attributes)

    def build_interfaces(self):
        pane = self.panel("Configuration")
        bar = ttk.Frame(pane)
        bar.pack(fill="x", pady=(0, 8))
        caption(bar, "FILES AND INTERFACES").pack(side="left")
        self.button(bar, "Browse for File", self.choose_resource, side="right")
        self.button(bar, "Review XML", self.review_resource, side="right", lock=False)
        self.config_table = table(pane, ("Item", "Value", "Status"), (220, 500, 140))
        self.refresh_config()

    def build_1553(self):
        pane = self.panel("MIL-STD-1553")
        bar = ttk.Frame(pane)
        bar.pack(fill="x", pady=(0, 8))
        caption(bar, "BUS CONTROLLER").pack(side="left", padx=(0, 8))
        self.driver_box = ttk.Combobox(bar, textvariable=self.driver, state="readonly",
                                        values=("AIM", "Excalibur"), width=13)
        self.driver_box.pack(side="left", padx=(0, 8))
        self.bus_start = self.button(bar, "Connect", self.connect_bus, style="Primary.TButton")
        self.bus_stop = self.button(bar, "Disconnect", self.disconnect_bus, lock=False)
        ttk.Label(bar, textvariable=self.bus_state, style="Muted.TLabel").pack(side="left", padx=(6, 0))
        bottom = ttk.Frame(pane)
        bottom.pack(side="bottom", fill="x", pady=(8, 0))
        ttk.Label(bottom, textvariable=self.gui_state, style="Muted.TLabel").pack(side="left")
        self.button(bottom, "Reload GUI XML", self.refresh_dashboard, side="right", lock=False)
        display = ttk.Frame(pane)
        display.pack(fill="both", expand=True)
        self.dashboard = Dashboard(display)

    def refresh_dashboard(self):
        path = self.resource("LEDFile")
        try:
            groups = load_dashboard(path) if path and path.is_file() else ()
        except (ValueError, KeyError) as error:
            self.gui_state.set(str(error))
            return
        self.dashboard.set_groups(groups)
        self.gui_state.set(path.name if groups else "Select an LEDFile in Configuration.")

    def connect_bus(self):
        if self.bus and self.bus.thread.is_alive():
            return
        if not self.live.get():
            self.bus_state.set("Enable live hardware before connecting")
            return
        paths = {key: self.resource(key) for key in ("IcdFile", "ShMemFile")}
        missing = [key for key, path in paths.items() if not path or not path.is_file()]
        if missing:
            self.bus_state.set("Choose " + " and ".join(missing) + " in Configuration")
            return
        try:
            icd = load_icd(paths["IcdFile"])
            memory = LiveMemory(paths["ShMemFile"], icd)
            self.bus = BusService(icd, memory, self.config, self.driver.get())
            self.bus.start()
        except (ValueError, OSError, OverflowError) as error:
            self.bus_state.set(str(error))
            return
        self.bus_state.set("Connecting")

    def disconnect_bus(self):
        if self.bus and self.bus.thread.is_alive():
            self.bus.stop()
            self.bus_state.set("Disconnecting")

    def refresh_bus(self):
        active = self.bus is not None and self.bus.thread.is_alive()
        self.bus_start.state(["disabled"] if active or self.busy or self.simulate_shmem else ["!disabled"])
        self.bus_stop.state(["!disabled"] if active else ["disabled"])
        self.driver_box.state(["disabled"] if active or self.busy or self.simulate_shmem else ["!disabled"])
        if self.bus:
            self.bus_state.set("Disconnecting" if active and self.bus.cancel.is_set() else self.bus.state)
        self.dashboard.refresh(self.bus.memory if active else None)

    def build_results(self):
        self.results_panel = self.panel("Results")
        bar = ttk.Frame(self.results_panel)
        bar.pack(fill="x", pady=(0, 6))
        caption(bar, "RUN OUTPUT").pack(side="left")
        self.button(bar, "Output Folder", self.choose_output, side="right")
        ttk.Label(self.results_panel, textvariable=self.paths, wraplength=920,
                  style="Muted.TLabel").pack(anchor="w", pady=(0, 8))
        self.result_table = table(self.results_panel, ("Test", "Run", "Step", "Command", "Result", "Details"),
                                  (62, 45, 45, 170, 114, 480))

    def update_mode(self):
        text = ("SHMEM simulation" if self.simulate_shmem else
                "Live hardware enabled" if self.live.get() else "Offline")
        if not self.live.get():
            self.disconnect_bus()
        self.mode.set("●  " + text)

    def choose_config(self):
        path = filedialog.askopenfilename(parent=self.root, initialdir=REPO,
                                          filetypes=(("ATP configuration", "*.cfg"), ("All files", "*.*")))
        if path:
            self.load_config(path)

    def load_config(self, path, *, load_tests=True):
        try:
            config = Configuration(path)
        except (OSError, ValueError, configparser.Error) as error:
            messagebox.showerror("Configuration", str(error), parent=self.root)
            return
        if self.bus and self.bus.thread.is_alive():
            self.status.set("Disconnect 1553 before loading another configuration")
            return
        self.bus = None
        self.bus_state.set("Disconnected")
        self.config = config
        self.overrides.clear()
        configured = config.get("MIL_STD_1553", "Driver", "AIM").casefold()
        self.driver.set("Excalibur" if configured == "excalibur" else "AIM")
        self.refresh_dashboard()
        self.live.set(False)
        self.update_mode()
        self.config_name.set(config.path.name)
        self.update_identity()
        self.refresh_config()
        test = config.resource("TestFile")
        if load_tests and test and test.is_file():
            self.load_test(test)
        elif load_tests:
            self.status.set("Configured TestFile is missing. Load its XML to continue." if test
                            else "Configuration loaded. Choose a test definition.")

    def update_identity(self):
        values = self.session.attributes if self.session else {}
        for key, option in (("PN", "PartNumber"), ("SN", "SerialNumber"), ("Operator", "OperatorName")):
            self.metadata[key].set(values.get(key) or self.config.get("OPTIONS", option))

    def choose_test(self):
        path = filedialog.askopenfilename(parent=self.root, initialdir=REPO, filetypes=FILE_TYPES)
        if path:
            self.load_test(path)

    def load_test(self, path):
        try:
            session = load_session(path)
        except ValueError as error:
            messagebox.showerror("Test definition", str(error), parent=self.root)
            return
        self.session = session
        self.overrides["TestFile"] = session.path
        self.update_identity()
        self.session_name.set(f"{session.path.name}  ·  {len(session.tests)} tests")
        self.checked.clear()
        clear(self.tests)
        clear(self.steps)
        clear(self.result_table)
        self.details.set("Select a step to review its attributes.")
        for i, test in enumerate(session.tests):
            self.tests.insert("", "end", iid=str(i), values=("☐", test.id, test.name, test.iterations, "—"),
                              tags=("stripe",) if i % 2 else ())
        self.tests.selection_set("0")
        self.refresh_config()
        self.tabs.select(0)
        self.status.set("Test definition loaded")

    def resource(self, key):
        return self.overrides.get(key) or self.config.resource(key)

    def refresh_config(self):
        clear(self.config_table)
        for key in RESOURCES:
            path = self.resource(key)
            status = "Available" if path and path.is_file() else "Missing" if path else "Unspecified"
            self.config_table.insert("", "end", iid=key, values=(key, str(path) if path else "—", status))
        for section in self.config.values.sections():
            if section.casefold() == "files":
                continue
            for key, value in self.config.values.items(section):
                self.config_table.insert("", "end", values=(f"{section} / {key}", value, "Configured"))

    def choose_resource(self):
        selection = self.config_table.selection()
        if not selection or selection[0] not in RESOURCES:
            self.status.set("Select a file row in Configuration")
            return
        key = selection[0]
        if key in {"ShMemFile", "IcdFile"} and self.bus and self.bus.thread.is_alive():
            self.status.set("Disconnect 1553 before changing its XML definitions")
            return
        name = filedialog.askopenfilename(parent=self.root, initialdir=REPO, filetypes=FILE_TYPES)
        if not name:
            return
        if key == "TestFile":
            self.load_test(name)
        else:
            self.overrides[key] = Path(name)
            self.refresh_config()
            if key == "LEDFile":
                self.refresh_dashboard()

    def review_resource(self):
        selection = self.config_table.selection()
        if not selection or selection[0] not in RESOURCES:
            self.status.set("Select a file row in Configuration")
            return
        path = self.resource(selection[0])
        if not path or not path.is_file():
            self.status.set("The selected XML is unavailable")
            return
        try:
            document = read_xml(path)
        except ValueError as error:
            messagebox.showerror("Review XML", str(error), parent=self.root)
            return
        window = tk.Toplevel(self.root)
        window.title(path.name)
        window.geometry("760x480")
        view = ttk.Treeview(window, columns=("attributes", "text"))
        view.heading("#0", text="Element")
        view.heading("attributes", text="Attributes")
        view.heading("text", text="Text")
        vertical = ttk.Scrollbar(window, orient="vertical", command=view.yview)
        horizontal = ttk.Scrollbar(window, orient="horizontal", command=view.xview)
        view.configure(yscrollcommand=vertical.set, xscrollcommand=horizontal.set)
        vertical.pack(side="right", fill="y")
        horizontal.pack(side="bottom", fill="x")
        view.pack(fill="both", expand=True)
        def add_nodes(parent, node):
            item = view.insert(parent, "end", text=node.tag, open=not parent,
                               values=(self.attribute_text(node.attrib), (node.text or "").strip()))
            for child in node:
                add_nodes(item, child)
        add_nodes("", document)

    @staticmethod
    def attribute_text(attributes):
        return "  ·  ".join(f"{key}={value}" for key, value in attributes.items())

    def click_test(self, event):
        row = self.tests.identify_row(event.y)
        if row and self.tests.identify_column(event.x) == "#1":
            self.toggle_test(row)

    def space_test(self, _event):
        selection = self.tests.selection()
        if selection:
            self.toggle_test(selection[0])
        return "break"

    def toggle_test(self, row):
        if self.busy:
            return
        index = int(row)
        if index in self.checked:
            self.checked.remove(index)
        else:
            self.checked.add(index)
        self.tests.set(row, "Run", "☑" if index in self.checked else "☐")

    def select_all(self, checked):
        for row in self.tests.get_children():
            if (int(row) in self.checked) != checked:
                self.toggle_test(row)

    def show_steps(self, _event=None):
        clear(self.steps)
        self.details.set("Select a step to review its attributes.")
        selection = self.tests.selection()
        if self.session and selection:
            test = self.session.tests[int(selection[0])]
            for index, step in enumerate(test.steps):
                self.steps.insert("", "end", iid=str(index),
                                  values=(index + 1, step.port, step.command, step.signal, step.data))

    def show_attributes(self, _event=None):
        test = self.tests.selection()
        step = self.steps.selection()
        if self.session and test and step:
            value = self.session.tests[int(test[0])].steps[int(step[0])]
            try:
                reason = support(value, simulated=self.simulate_shmem or bool(self.bus and self.bus.memory.is_online))
            except ValueError as error:
                reason = str(error)
            description = self.attribute_text(value.attributes)
            self.details.set(f"{description}\n{reason}" if reason else description)

    def choose_output(self):
        path = filedialog.askdirectory(parent=self.root, initialdir=self.output.parent)
        if path:
            self.output = Path(path)
            self.paths.set(str(self.output))

    def start(self):
        if self.busy:
            return
        if not self.session or not any(self.session.tests[i].iterations for i in self.checked):
            self.status.set("Select at least one test with one iteration")
            return
        session, indices, config = self.session, set(self.checked), self.config
        metadata = {key: value.get() for key, value in self.metadata.items()}
        live = self.live.get()
        simulation = self.resource("ShMemFile") if self.simulate_shmem else None
        if self.simulate_shmem and (simulation is None or not simulation.is_file()):
            self.status.set("Choose a shared-memory XML in Configuration to run in simulation mode")
            return
        live_memory = self.bus.memory if live and self.bus and self.bus.memory.is_online else None
        controller = self.bus.adapter if live_memory else None
        self.busy = True
        self.cancel.clear()
        clear(self.result_table)
        for row in self.tests.get_children():
            self.tests.set(row, "Result", "—")
            self.tests.item(row, tags=("stripe",) if int(row) % 2 else ())
        for widget in self.lock_during_run:
            widget.state(["disabled"])
        self.stop_button.state(["!disabled"])
        self.progress.configure(value=0)
        self.progress_label.set(f"0 / {sum(session.tests[i].iterations for i in indices)} iterations")
        self.status.set("Starting selected tests")
        Thread(target=self.worker, args=(session, indices, config, metadata, live, self.output, simulation, live_memory, controller),
               name="ATP runner").start()

    def worker(self, session, indices, config, metadata, live, output, simulation, live_memory, controller):
        emit = lambda *event: self.events.put(event)
        try:
            stamp = datetime.now().strftime("%Y%m%d %H%M%S-%f") + "-" + uuid4().hex[:8]
            def safe(key):
                return re.sub(r"[^A-Za-z0-9._-]", "_", metadata[key])[:40]
            report = output / "Report" / f"{stamp} PN-{safe('PN')} SN-{safe('SN')} Report.txt"
            diag = output / "log" / f"{stamp} EQUIPMENT_ATP_log.txt"
            report.parent.mkdir(parents=True, exist_ok=True)
            diag.parent.mkdir(parents=True, exist_ok=True)
            with report.open("x", encoding="utf-8") as out, diag.open("x", encoding="utf-8") as debug:
                log = RunLog(out, debug)
                log.start(session, metadata, live, simulation)
                if controller:
                    log.write(f"MIL-STD-1553 controller: {controller}")
                emit("paths", str(report), str(diag))
                try:
                    outcome = run(session, indices, config, self.cancel, self.prompt, emit, log,
                                  live=live, simulation=simulation, live_memory=live_memory)
                except Exception as error:
                    log.write(f"RUN ERROR: {error}")
                    raise
            emit("done", outcome)
        except Exception as error:
            emit("done", f"Run error: {error}")

    def prompt(self, text, measurement):
        reply = Queue(maxsize=1)
        self.events.put(("prompt", text, measurement, reply))
        while not self.cancel.is_set():
            try:
                return reply.get(timeout=0.1)
            except Empty:
                pass
        return None, ""

    def show_prompt(self, text, measurement, reply):
        if self.cancel.is_set():
            return
        window = tk.Toplevel(self.root)
        self.prompt_window = window
        window.title("Manual step")
        window.transient(self.root)
        panel = ttk.Frame(window, padding=16)
        panel.pack(fill="both", expand=True)
        ttk.Label(panel, text=text, wraplength=460).pack(anchor="w", pady=(0, 12))
        value = tk.StringVar(master=window)
        if measurement:
            entry = ttk.Entry(panel, textvariable=value, width=36)
            entry.pack(anchor="w", pady=(0, 12))
            entry.focus_set()

        def respond(outcome):
            reply.put_nowait((outcome, value.get()))
            window.destroy()
            self.prompt_window = None

        buttons = ttk.Frame(panel)
        buttons.pack(fill="x")
        self.button(buttons, "Pass", lambda: respond(True), style="Primary.TButton", lock=False)
        self.button(buttons, "Fail", lambda: respond(False), lock=False)
        window.protocol("WM_DELETE_WINDOW", lambda: respond(None))

    def stop(self):
        self.cancel.set()
        if self.prompt_window:
            self.prompt_window.destroy()
            self.prompt_window = None
        self.status.set("Stopping…")

    def close(self):
        self.closing = True
        if self.busy:
            self.stop()
        self.disconnect_bus()
        if not self.busy and not (self.bus and self.bus.thread.is_alive()):
            self.root.after_cancel(self.poll_id)
            self.root.destroy()

    def poll(self):
        for _ in range(200):
            try:
                kind, *data = self.events.get_nowait()
            except Empty:
                break
            if kind == "status":
                self.status.set(data[0])
            elif kind == "test":
                index, state = data
                self.tests.set(str(index), "Result", state)
                style = "pass" if state == "PASS" else "fail" if state in {"FAIL", "STOPPED"} else ""
                self.tests.item(str(index), tags=tuple(tag for tag in
                                ("stripe" if index % 2 else "", style) if tag))
            elif kind == "step":
                test_id, iteration, number, step, result = data
                tags = ("pass",) if result.status == "PASS" else ("fail",)
                detail = "  ·  ".join(part for part in (result.actual, result.detail) if part)
                self.result_table.insert("", "end", tags=tags, values=(
                    test_id, iteration, number, f"{step.port}/{step.command}", result.status, detail))
            elif kind == "progress":
                current, total = data
                self.progress.configure(value=current, maximum=total)
                self.progress_label.set(f"{current} / {total} iterations")
            elif kind == "prompt":
                self.show_prompt(*data)
            elif kind == "paths":
                self.paths.set("\n".join(data))
            elif kind == "done":
                self.busy = False
                for widget in self.lock_during_run:
                    widget.state(["!disabled"])
                self.stop_button.state(["disabled"])
                self.status.set(data[0])
                self.tabs.select(self.results_panel)
        self.refresh_bus()
        if self.closing and not self.busy and not (self.bus and self.bus.thread.is_alive()):
            self.root.destroy()
            return
        self.poll_id = self.root.after(100, self.poll)


def main():
    parser = argparse.ArgumentParser(description=APP)
    parser.add_argument("--config", type=Path)
    parser.add_argument("--test", type=Path)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--simulate-shmem", action="store_true")
    parser.add_argument("--icd", type=Path, help="Override the MIL-STD-1553 ICD XML")
    parser.add_argument("--shmem", type=Path, help="Override the shared-memory definitions XML")
    parser.add_argument("--led", type=Path, help="Override the LedPanel dashboard XML")
    args = parser.parse_args()
    root = tk.Tk()
    resources = {name: path.resolve() for name, path in
                 (("IcdFile", args.icd), ("ShMemFile", args.shmem), ("LEDFile", args.led)) if path}
    App(root, args.config, args.test, args.output, args.simulate_shmem, resources)
    root.mainloop()


if __name__ == "__main__":
    main()
