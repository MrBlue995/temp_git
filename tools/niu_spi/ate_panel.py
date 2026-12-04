"""Automated test selection, step results, and execution log."""
from datetime import datetime
from pathlib import Path
from queue import Empty
import tkinter as tk
from tkinter import filedialog, ttk

from ate_sequence import TestRunner, load_tests


COLORS = {"Pending": "#a9bed1", "Running": "#67baff", "Passed": "#62ddab",
          "Failed": "#ff9292", "Aborted": "#ffca77"}
TESTS_DIRECTORY = Path(__file__).with_name("tests")


class AtePanel(ttk.Frame):
    def __init__(self, parent, acquisition, tx_panel):
        super().__init__(parent, padding=8)
        self.runner = TestRunner(acquisition)
        self.tx_panel = tx_panel
        self.cases = {}
        self.rows = {}
        self.paths = {}
        self.statuses = {}
        self.selected = set()
        self.run_paths = set()
        self.active = False
        self.stop_on_failure = tk.BooleanVar()
        self.summary = tk.StringVar()
        buttons = ttk.Frame(self)
        buttons.pack(fill="x")
        self.actions = []
        for label, action in (
            ("Load XML", self.load), ("Select All", lambda: self.select_all(True)),
            ("Deselect All", lambda: self.select_all(False)), ("Run Selected Tests", self.run),
            ("Reset Results", self.reset),
        ):
            button = ttk.Button(buttons, text=label, command=action)
            button.pack(side="left", padx=(0, 3))
            self.actions.append(button)
        self.stop_button = ttk.Button(buttons, text="Stop Execution", command=self.runner.stop, state="disabled")
        self.stop_button.pack(side="left")
        self.failure_toggle = ttk.Checkbutton(buttons, text="Stop on Failure", variable=self.stop_on_failure)
        self.failure_toggle.pack(side="left", padx=8)

        stats = ttk.Frame(self)
        stats.pack(fill="x", pady=6)
        ttk.Label(stats, textvariable=self.summary).pack(side="left")
        self.progress = ttk.Progressbar(stats, mode="determinate", length=180)
        self.progress.pack(side="right")

        panes = ttk.Panedwindow(self, orient="vertical")
        panes.pack(fill="both", expand=True)
        results = ttk.Frame(panes)
        log_area = ttk.Frame(panes)
        panes.add(results, weight=3)
        panes.add(log_area, weight=1)
        columns = (
            ("select", "Run", 50), ("status", "Status", 75), ("command", "Command", 75),
            ("signal", "Signal", 160), ("wanted", "Requested", 86), ("actual", "Actual", 90),
            ("time", "Timestamp", 180), ("error", "Error", 270),
        )
        self.tree = ttk.Treeview(results, columns=[key for key, _, _ in columns], selectmode="browse", height=5)
        self.tree.heading("#0", text="Test / Step")
        self.tree.column("#0", width=170)
        for key, label, width in columns:
            self.tree.heading(key, text=label)
            self.tree.column(key, width=width, stretch=False)
        for status, color in COLORS.items():
            self.tree.tag_configure(status, foreground=color)
        self.tree.grid(row=0, column=0, sticky="nsew")
        scrollbar = ttk.Scrollbar(results, orient="horizontal", command=self.tree.xview)
        vertical = ttk.Scrollbar(results, orient="vertical", command=self.tree.yview)
        scrollbar.grid(row=1, column=0, sticky="ew")
        vertical.grid(row=0, column=1, sticky="ns")
        results.columnconfigure(0, weight=1)
        results.rowconfigure(0, weight=1)
        self.tree.configure(xscrollcommand=scrollbar.set, yscrollcommand=vertical.set)
        self.tree.bind("<Button-1>", self.click)
        self.tree.bind("<space>", self.toggle_focused)

        ttk.Label(log_area, text="Execution log", style="Section.TLabel").pack(anchor="w")
        self.log = tk.Text(log_area, height=3, state="disabled", wrap="word",
                           background="#000000", foreground="#b7e6ff", font="TkFixedFont")
        bar = ttk.Scrollbar(log_area, orient="vertical", command=self.log.yview)
        bar.pack(side="right", fill="y")
        self.log.configure(yscrollcommand=bar.set)
        self.log.pack(side="left", fill="both", expand=True)
        self.update_summary()
        self.load_directory(TESTS_DIRECTORY)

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
        self.tree.item(self.rows[path], tags=(status,))
        self.tree.set(self.rows[path], "status", status)
        self.tree.set(self.rows[path], "select", "☑" if path in self.selected else "☐")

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
            f"Selected {len(self.selected)}  ·  Passed {counts['Passed']}  ·  Failed {counts['Failed']}"
            f"  ·  Pending {counts['Pending']}  ·  Aborted {counts['Aborted']}"
        )
        if self.run_paths:
            self.progress["value"] = sum(
                self.statuses[path] in {"Passed", "Failed", "Aborted"} for path in self.run_paths
            )

    def clear_case(self, path):
        children = self.tree.get_children(self.rows[path])
        if children:
            self.tree.delete(*children)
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
