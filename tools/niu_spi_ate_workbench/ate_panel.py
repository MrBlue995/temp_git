"""Automated test selection, step results, and execution log."""
import csv
from datetime import datetime
from pathlib import Path
from queue import Empty
import tkinter as tk
from tkinter import filedialog, ttk

from ate_sequence import TestRunner, load_tests
from workbench_theme import ACCENT, AMBER, FG, GREEN, MUTED, RED, STRIPE


COLORS = {"Pending": MUTED, "Running": ACCENT, "Passed": GREEN,
          "Failed": RED, "Aborted": AMBER}
RESULT_BG = {"Pending": "#eef2f4", "Running": "#e4eff7", "Passed": "#e4f2eb",
             "Failed": "#fbe8e9", "Aborted": "#fbf0dd"}
TESTS_DIRECTORY = Path(__file__).with_name("tests")


class AtePanel(ttk.Frame):
    def __init__(self, parent, acquisition, tx_panel):
        super().__init__(parent, style="Workspace.TFrame")
        self.runner = TestRunner(acquisition)
        self.tx_panel = tx_panel
        self.cases = {}
        self.rows = {}
        self.paths = {}
        self.statuses = {}
        self.step_results = {}
        self.selected = set()
        self.run_paths = set()
        self.active = False
        self.stop_on_failure = tk.BooleanVar()
        self.summary = tk.StringVar()
        rail = ttk.Frame(self, style="Card.TFrame", width=216, padding=12)
        rail.pack(side="left", fill="y", padx=(0, 10))
        rail.pack_propagate(False)
        ttk.Label(rail, text="SESSION RESULT", style="Caption.TLabel").pack(anchor="w")
        self.result = ttk.Label(rail, text="READY", style="Result.TLabel", foreground=MUTED,
                                background=RESULT_BG["Pending"])
        self.result.pack(fill="x", pady=(8, 10))
        self.completed = tk.StringVar(value="0 / 0")
        ttk.Label(rail, textvariable=self.completed, style="Metric.TLabel").pack()
        ttk.Label(rail, text="Tests completed", style="Muted.TLabel").pack(pady=(0, 8))
        self.progress = ttk.Progressbar(rail, mode="determinate")
        self.progress.pack(fill="x")
        ttk.Label(rail, textvariable=self.summary, style="Muted.TLabel", justify="left").pack(
            anchor="w", pady=8)
        self.run_button = ttk.Button(rail, text="Run selected tests", command=self.run, style="Primary.TButton")
        self.run_button.pack(fill="x", pady=(0, 5))
        self.stop_button = ttk.Button(rail, text="Stop execution", command=self.runner.stop, state="disabled")
        self.stop_button.pack(fill="x", pady=(0, 5))
        self.export_button = ttk.Button(rail, text="Export test report", command=self.export, state="disabled")
        self.export_button.pack(fill="x")

        main = ttk.Frame(self, style="Card.TFrame", padding=12)
        main.pack(side="left", fill="both", expand=True)
        ttk.Label(main, text="Automated Testing", style="Section.TLabel").pack(anchor="w")
        buttons = ttk.Frame(main)
        buttons.pack(fill="x", pady=(7, 8))
        self.actions = [self.run_button]
        for label, action in (
            ("Load XML", self.load), ("Select All", lambda: self.select_all(True)),
            ("Deselect All", lambda: self.select_all(False)), ("Reset Results", self.reset),
        ):
            button = ttk.Button(buttons, text=label, command=action)
            button.pack(side="left", padx=(0, 3))
            self.actions.append(button)
        self.failure_toggle = ttk.Checkbutton(buttons, text="Stop on Failure", variable=self.stop_on_failure)
        self.failure_toggle.pack(side="right")

        self.panes = ttk.Panedwindow(main, orient="vertical")
        self.panes.pack(fill="both", expand=True)
        results = ttk.Frame(self.panes)
        self.log_area = ttk.Frame(self.panes)
        self.panes.add(results, weight=3)
        columns = (
            ("select", "Run", 50), ("status", "Status", 75), ("command", "Command", 75),
            ("signal", "Signal", 160), ("wanted", "Requested", 86), ("actual", "Actual", 90),
            ("time", "Timestamp", 180), ("error", "Error", 270),
        )
        self.tree = ttk.Treeview(results, columns=[key for key, _, _ in columns], selectmode="browse", height=5)
        self.tree.heading("#0", text="Test / Step", anchor="w")
        self.tree.column("#0", width=335, minwidth=200, anchor="w")
        for key, label, width in columns:
            self.tree.heading(key, text=label, anchor="w")
            self.tree.column(key, width=width, stretch=False)
        self.tree.configure(displaycolumns=("select", "status"))
        self.tree.tag_configure("stripe", background=STRIPE)
        for status, color in COLORS.items():
            self.tree.tag_configure(status, foreground=color)
        self.tree.tag_configure("Failed", background=RESULT_BG["Failed"])
        self.tree.grid(row=0, column=0, sticky="nsew")
        self.horizontal_scrollbar = ttk.Scrollbar(results, orient="horizontal", command=self.tree.xview)
        vertical = ttk.Scrollbar(results, orient="vertical", command=self.tree.yview)
        self.horizontal_scrollbar.grid(row=1, column=0, sticky="ew")
        self.horizontal_scrollbar.grid_remove()
        vertical.grid(row=0, column=1, sticky="ns")
        results.columnconfigure(0, weight=1)
        results.rowconfigure(0, weight=1)
        self.tree.configure(xscrollcommand=self.horizontal_scrollbar.set, yscrollcommand=vertical.set)
        self.tree.bind("<Button-1>", self.click)
        self.tree.bind("<space>", self.toggle_focused)

        self.log_toggle = ttk.Button(main, text="▸ Execution log and detailed results", command=self.toggle_log)
        self.log_toggle.pack(fill="x", pady=(6, 0))
        ttk.Label(self.log_area, text="Execution log", style="Section.TLabel").pack(anchor="w")
        self.log = tk.Text(self.log_area, height=5, state="disabled", wrap="word", borderwidth=0,
                           background=STRIPE, foreground=FG, font="TkFixedFont")
        bar = ttk.Scrollbar(self.log_area, orient="vertical", command=self.log.yview)
        bar.pack(side="right", fill="y")
        self.log.configure(yscrollcommand=bar.set)
        self.log.pack(side="left", fill="both", expand=True)
        self.update_summary()
        self.load_directory(TESTS_DIRECTORY)

    def toggle_log(self):
        if str(self.log_area) in self.panes.panes():
            self.panes.forget(self.log_area)
            self.tree.configure(displaycolumns=("select", "status"))
            self.horizontal_scrollbar.grid_remove()
            self.log_toggle.configure(text="▸ Execution log and detailed results")
        else:
            self.panes.add(self.log_area, weight=1)
            self.tree.configure(displaycolumns="#all")
            self.horizontal_scrollbar.grid()
            self.log_toggle.configure(text="▾ Execution log and detailed results")

    def export(self):
        path = filedialog.asksaveasfilename(parent=self, defaultextension=".csv",
                                            filetypes=[("CSV report", "*.csv")])
        if not path:
            return

        def cell(value):
            value = str(value)
            return "'" + value if value.lstrip().startswith(("=", "+", "-", "@")) else value

        try:
            with open(path, "w", encoding="utf-8-sig", newline="") as output:
                writer = csv.writer(output)
                writer.writerow(("File", "Test", "Test result", "Step", "Command", "Signal", "Requested",
                                 "Actual", "Timestamp", "Step result", "Error"))
                for key, case in self.cases.items():
                    prefix = (case.path.name, case.name, self.statuses[key])
                    steps = self.step_results.get(key) or [None]
                    for step in steps:
                        details = () if step is None else (
                            step.number, step.command, step.signal, step.requested, step.actual,
                            step.timestamp, step.status, step.error)
                        writer.writerow(map(cell, (*prefix, *details)))
        except OSError as exc:
            self.write_log(f"Could not export report: {exc}")
        else:
            self.write_log(f"Exported report to {Path(path).name}")

    def write_log(self, message):
        self.log.configure(state="normal")
        self.log.insert("end", f"{datetime.now():%H:%M:%S}  {message}\n")
        if int(self.log.index("end-1c").split(".")[0]) > 2000:
            self.log.delete("1.0", "501.0")
        self.log.see("end")
        self.log.configure(state="disabled")

    def load(self):
        self.load_files(filedialog.askopenfilenames(
            parent=self, filetypes=[("XML tests", "*.xml"), ("All files", "*.*")]
        ))

    def load_directory(self, directory):
        try:
            files = sorted(
                (path for path in directory.iterdir() if path.is_file() and path.suffix.lower() == ".xml"),
                key=lambda path: (path.name.casefold(), path.name),
            )
        except FileNotFoundError:
            return
        except OSError as exc:
            self.write_log(f"Cannot read startup tests folder: {exc}")
            return
        self.load_files(files)

    def load_files(self, names):
        for name in names:
            try:
                cases = load_tests(name)
            except ValueError as exc:
                self.write_log(str(exc))
                continue
            for case in cases:
                key = case.key
                if key in self.cases:
                    self.write_log(f"Already loaded: {case.name} ({case.path.name})")
                    continue
                self.cases[key] = case
                row = self.tree.insert("", "end", text=case.name)
                self.rows[key] = row
                self.paths[row] = key
                self.selected.add(key)
                self.set_status(key, "Pending")
                self.write_log(f"Loaded {case.name} · {len(case.steps)} steps × {case.iterations}")
        self.update_summary()

    def set_status(self, path, status):
        self.statuses[path] = status
        row = self.rows[path]
        tags = ("stripe", status) if self.tree.index(row) % 2 else (status,)
        self.tree.item(row, tags=tags)
        self.tree.set(self.rows[path], "status", status)
        self.tree.set(self.rows[path], "select", "[x]" if path in self.selected else "[ ]")

    def click(self, event):
        if self.tree.identify_column(event.x) == "#1":
            self.toggle(self.tree.identify_row(event.y))
            return "break"
        return None

    def toggle_focused(self, _event):
        self.toggle(self.tree.focus())
        return "break"

    def toggle(self, row):
        path = self.paths.get(row)
        if path is None or self.active:
            return
        if path in self.selected:
            self.selected.remove(path)
        else:
            self.selected.add(path)
        self.set_status(path, self.statuses[path])
        self.update_summary()

    def select_all(self, checked):
        self.selected = set(self.cases) if checked else set()
        for path, status in self.statuses.items():
            self.set_status(path, status)
        self.update_summary()

    def update_summary(self):
        counts = {status: list(self.statuses.values()).count(status) for status in COLORS}
        self.summary.set(
            f"Passed      {counts['Passed']}\nFailed        {counts['Failed']}\n"
            f"Pending     {counts['Pending']}\nAborted     {counts['Aborted']}\nSelected    {len(self.selected)}"
        )
        done = sum(self.statuses[key] in {"Passed", "Failed", "Aborted"} for key in self.run_paths)
        self.completed.set(f"{done} / {len(self.run_paths) or len(self.selected)}")
        self.progress["value"] = done
        statuses = {self.statuses[key] for key in self.run_paths}
        if self.active:
            result = "Running"
        elif "Failed" in statuses:
            result = "Failed"
        elif "Aborted" in statuses or (done and done < len(self.run_paths)):
            result = "Aborted"
        elif statuses == {"Passed"}:
            result = "Passed"
        else:
            result = "Pending"
        self.result.configure(text="READY" if result == "Pending" else result.upper(),
                              foreground=COLORS[result], background=RESULT_BG[result])
        self.export_button.configure(state="normal" if not self.active and self.step_results else "disabled")

    def clear_case(self, path):
        children = self.tree.get_children(self.rows[path])
        if children:
            self.tree.delete(*children)
        self.step_results.pop(path, None)
        self.set_status(path, "Pending")

    def reset(self):
        for path in self.cases:
            self.clear_case(path)
        self.run_paths.clear()
        self.progress["value"] = 0
        self.log.configure(state="normal")
        self.log.delete("1.0", "end")
        self.log.configure(state="disabled")
        self.update_summary()

    def run(self):
        cases = [case for path, case in self.cases.items() if path in self.selected]
        if not cases:
            self.write_log("Select at least one test")
            return
        try:
            self.tx_panel.lock_for_test()
            self.runner.start(cases, self.stop_on_failure.get())
        except (ValueError, RuntimeError) as exc:
            self.tx_panel.unlock_after_test()
            self.write_log(str(exc))
            return
        self.active = True
        self.run_paths = {case.key for case in cases}
        for path in self.run_paths:
            self.clear_case(path)
        self.progress.configure(maximum=len(cases), value=0)
        for button in (*self.actions, self.failure_toggle):
            button.configure(state="disabled")
        self.stop_button.configure(state="normal")
        self.write_log(f"Running {len(cases)} selected tests")
        self.update_summary()

    def poll(self):
        # Bound each GUI update so large sequences cannot monopolize Tk.
        for _ in range(100):
            try:
                event = self.runner.events.get_nowait()
            except Empty:
                break
            kind, *data = event
            if kind == "tx":
                self.tx_panel.show_test_value(*data)
            elif kind == "case":
                path, status = data
                self.set_status(path, status)
                self.write_log(f"{self.cases[path].name}: {status}")
                self.update_summary()
            elif kind == "step":
                path, step = data
                self.step_results.setdefault(path, []).append(step)
                category = {"PASS": "Passed", "FAIL": "Failed", "ABORTED": "Aborted"}[step.status]
                self.tree.insert(self.rows[path], "end", text=f"Step {step.number}", tags=(category,),
                                 values=("", step.status, step.command, step.signal, step.requested,
                                         step.actual, step.timestamp, step.error))
                self.write_log(f"{self.cases[path].name} / {step.number} {step.command} "
                               f"{step.signal}: {step.status} {step.error}")
            elif kind == "done":
                self.active = False
                self.tx_panel.unlock_after_test()
                for button in (*self.actions, self.failure_toggle):
                    button.configure(state="normal")
                self.stop_button.configure(state="disabled")
                self.write_log("Test run finished")
                self.update_summary()
