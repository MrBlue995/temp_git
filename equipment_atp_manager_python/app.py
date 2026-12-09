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
from files import load_session
from hardware import support
from mil1553_panel import Mil1553Panel
from project_dialog import ProjectDialog
from project_files import FILE_LABELS, PROJECT, ProjectFiles, startup_config
from workbench import use_reference

use_reference()
from workbench_theme import BG, GREEN, MUTED, RED, STRIPE, configure_theme


APP = "Equipment ATP Manager"
DEFAULT_OUTPUT = PROJECT / "output"
INTERFACE_PANELS = (Mil1553Panel,)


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
    def __init__(self, root, config_path=None, session_path=None, output=DEFAULT_OUTPUT, resources=None):
        self.root = root
        self.output = Path(output).resolve()
        self.project = None
        self.test_issues = {}
        self.session = None
        self.checked = set()
        self.events = Queue()
        self.cancel = Event()
        self.busy = False
        self.closing = False
        self.prompt_window = None
        self.status = tk.StringVar(value="Load an ATP test definition")
        self.session_name = tk.StringVar(value="No test definition loaded")
        self.details = tk.StringVar(value="Select a step to review its attributes.")
        self.progress_label = tk.StringVar(value="0 / 0 iterations")
        self.paths = tk.StringVar(value=str(self.output))
        self.metadata = {key: tk.StringVar() for key in ("PN", "SN", "Operator")}
        self.lock_during_run = []
        root.title(APP)
        root.geometry("1140x760")
        root.minsize(910, 630)
        root.configure(background=BG)
        root.protocol("WM_DELETE_WINDOW", self.close)
        configure_theme(root)
        self.build()
        config_path = config_path or startup_config()
        overrides = dict(resources or {})
        if session_path:
            overrides["TestFile"] = session_path
        if config_path or overrides:
            try:
                self.load_project(ProjectFiles.load(config_path, overrides), strict=False)
            except (OSError, ValueError, KeyError, configparser.Error, OverflowError) as error:
                self.status.set(str(error))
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

        body = ttk.Frame(self.root, style="Workspace.TFrame", padding=(14, 11))
        body.pack(fill="both", expand=True)
        setup = ttk.Frame(body, style="Card.TFrame", padding=(12, 8))
        setup.pack(fill="x", pady=(0, 9))
        self.button(setup, "Load Project Files", self.choose_project)
        ttk.Label(setup, textvariable=self.session_name, style="Muted.TLabel").pack(side="left", padx=(4, 12))
        identity = ttk.Frame(setup)
        identity.pack(side="right")
        for key, label in (("PN", "P/N"), ("SN", "S/N"), ("Operator", "Operator")):
            group = ttk.Frame(identity)
            group.pack(side="left", padx=(0, 9))
            caption(group, label).pack(side="left", padx=(0, 5))
            entry = ttk.Entry(group, textvariable=self.metadata[key], width=12)
            entry.pack(side="left")
            self.lock_during_run.append(entry)

        self.tabs = ttk.Notebook(body)
        self.tabs.pack(fill="both", expand=True)
        self.build_tests()
        self.interfaces = tuple(panel_type(self.panel(panel_type.title)) for panel_type in INTERFACE_PANELS)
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

    def choose_project(self):
        if any(interface.active for interface in self.interfaces):
            self.status.set("Disconnect active interfaces before changing project files")
            return
        ProjectDialog(self.root, self.project, self.load_project)

    def load_project(self, project, *, strict=True):
        if self.busy or any(interface.active for interface in self.interfaces):
            raise ValueError("Stop the test run and disconnect active interfaces first")
        test_path = project.paths["TestFile"]
        session, warning = None, ""
        if test_path and test_path.is_file():
            try:
                session = load_session(test_path)
            except ValueError as error:
                if strict:
                    raise
                warning = str(error)
        prepared = [interface.prepare_project(project, strict=strict) for interface in self.interfaces]
        self.project = project
        for interface, settings in zip(self.interfaces, prepared):
            interface.apply_project(project, settings)
        self.set_session(session)
        missing = [label for key, label in FILE_LABELS.items()
                   if not project.paths[key] or not project.paths[key].is_file()]
        if warning:
            self.status.set(warning)
        elif missing:
            self.status.set("Choose project files for " + ", ".join(missing))
        elif self.test_issues:
            self.status.set(f"{len(self.test_issues)} test(s) reference undefined shared-memory signals")
        else:
            self.status.set("Project files loaded")

    def set_session(self, session):
        self.session = session
        self.test_issues.clear()
        attributes = session.attributes if session else {}
        for key, option in (("PN", "PartNumber"), ("SN", "SerialNumber"), ("Operator", "OperatorName")):
            self.metadata[key].set(attributes.get(key) or self.project.config.get("OPTIONS", option))
        self.checked.clear()
        clear(self.tests)
        clear(self.steps)
        clear(self.result_table)
        self.details.set("Select a step to review its attributes.")
        self.session_name.set(session.path.name if session else "No test sequence")
        if session:
            for i, test in enumerate(session.tests):
                issues = [issue for interface in self.interfaces if (issue := interface.validate_test(test))]
                if issues:
                    self.test_issues[i] = " · ".join(issues)
                self.tests.insert("", "end", iid=str(i), values=("☐", test.id, test.name, test.iterations,
                                  "Check setup" if issues else "—"), tags=("stripe",) if i % 2 else ())
            self.tests.selection_set("0")
        self.tabs.select(0)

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
            selected = int(selection[0])
            test = self.session.tests[selected]
            if selected in self.test_issues:
                self.details.set(self.test_issues[selected])
            for index, step in enumerate(test.steps):
                self.steps.insert("", "end", iid=str(index),
                                  values=(index + 1, step.port, step.command, step.signal, step.data))

    def show_attributes(self, _event=None):
        test = self.tests.selection()
        step = self.steps.selection()
        if self.session and test and step:
            value = self.session.tests[int(test[0])].steps[int(step[0])]
            try:
                reason = support(value, self.interface_ports())
            except ValueError as error:
                reason = str(error)
            description = self.attribute_text(value.attributes)
            issue = self.test_issues.get(int(test[0]))
            self.details.set("\n".join(item for item in (description, issue or reason) if item))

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
        session, indices, config = self.session, set(self.checked), self.project.config
        invalid = next((index for index in sorted(indices) if index in self.test_issues), None)
        if invalid is not None:
            self.status.set(f"{session.tests[invalid].id} references undefined shared-memory signals")
            self.tests.selection_set(str(invalid))
            self.tests.see(str(invalid))
            return
        metadata = {key: value.get() for key, value in self.metadata.items()}
        interface_ports = self.interface_ports()
        interface_info = tuple(info for interface in self.interfaces if (info := interface.report_info()))
        self.busy = True
        self.cancel.clear()
        clear(self.result_table)
        for row in self.tests.get_children():
            self.tests.set(row, "Result", "Check setup" if int(row) in self.test_issues else "—")
            self.tests.item(row, tags=("stripe",) if int(row) % 2 else ())
        for widget in self.lock_during_run:
            widget.state(["disabled"])
        self.stop_button.state(["!disabled"])
        self.progress.configure(value=0)
        self.progress_label.set(f"0 / {sum(session.tests[i].iterations for i in indices)} iterations")
        self.status.set("Starting selected tests")
        Thread(target=self.worker, args=(session, indices, config, metadata, self.output, interface_ports, interface_info),
               name="ATP runner").start()

    def interface_ports(self):
        return {name: handler for interface in self.interfaces
                for name, handler in interface.test_ports(self.cancel, self.prompt).items()}

    def worker(self, session, indices, config, metadata, output, interface_ports, interface_info):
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
                log.start(session, metadata)
                for info in interface_info:
                    log.write(info)
                emit("paths", str(report), str(diag))
                try:
                    outcome = run(session, indices, config, self.cancel, self.prompt, emit, log,
                                  interface_ports=interface_ports)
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
        for interface in self.interfaces:
            interface.stop()
        if not self.busy and not any(interface.active for interface in self.interfaces):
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
        for interface in self.interfaces:
            interface.poll(self.busy)
        if self.closing and not self.busy and not any(interface.active for interface in self.interfaces):
            self.root.destroy()
            return
        self.poll_id = self.root.after(100, self.poll)


def main():
    parser = argparse.ArgumentParser(description=APP)
    parser.add_argument("--config", type=Path)
    parser.add_argument("--test", type=Path)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--icd", type=Path, help="Override the MIL-STD-1553 ICD XML")
    parser.add_argument("--shmem", type=Path, help="Override the shared-memory definitions XML")
    parser.add_argument("--led", type=Path, help="Override the LedPanel dashboard XML")
    args = parser.parse_args()
    root = tk.Tk()
    resources = {name: path.resolve() for name, path in
                 (("IcdFile", args.icd), ("ShMemFile", args.shmem), ("LEDFile", args.led)) if path}
    App(root, args.config, args.test, args.output, resources)
    root.mainloop()


if __name__ == "__main__":
    main()
