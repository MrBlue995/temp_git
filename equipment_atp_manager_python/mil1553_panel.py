"""MIL-STD-1553 tab and its independent live interface lifecycle."""

from functools import partial
import tkinter as tk
from tkinter import messagebox, ttk

from live_dashboard import Dashboard, load_dashboard
from mil1553 import load_icd
from mil1553_service import BusService, DRIVERS, LiveMemory
from project_files import FILE_LABELS
from shared_memory import SignalMemory


class Mil1553Panel:
    title = "MIL-STD-1553"

    def __init__(self, parent):
        self.parent = parent
        self.project = None
        self.signals = None
        self.bus = None
        self.driver = tk.StringVar(parent, value="AIM")
        self.status = tk.StringVar(parent, value="Disconnected")
        bar = ttk.Frame(parent)
        bar.pack(fill="x", pady=(0, 10))
        self.driver_box = ttk.Combobox(bar, textvariable=self.driver, state="readonly",
                                        values=tuple(DRIVERS), width=12)
        self.driver_box.pack(side="left", padx=(0, 8))
        self.connect_button = ttk.Button(bar, text="Connect", command=self.connect, style="Primary.TButton")
        self.connect_button.pack(side="left", padx=(0, 10))
        ttk.Label(bar, textvariable=self.status, style="Muted.TLabel").pack(side="left")
        ttk.Button(bar, text="Reload Dashboard", command=self.reload_dashboard).pack(side="right")
        display = ttk.Frame(parent)
        display.pack(fill="both", expand=True)
        self.dashboard = Dashboard(display)

    @property
    def active(self):
        return self.bus is not None and self.bus.thread.is_alive()

    def prepare_project(self, project, *, strict):
        parsed = {}
        for key, parse in (("IcdFile", load_icd), ("LEDFile", load_dashboard), ("ShMemFile", SignalMemory)):
            path = project.paths[key]
            if path and path.is_file():
                try:
                    parsed[key] = parse(path)
                except (ValueError, KeyError, OverflowError) as error:
                    if strict:
                        raise ValueError(f"{FILE_LABELS[key]} · {error}") from error
                    parsed[key] = error
        return parsed

    def apply_project(self, project, parsed):
        self.project = project
        self.bus = None
        definitions = parsed.get("ShMemFile")
        self.signals = definitions.signals.keys() if isinstance(definitions, SignalMemory) else None
        configured = project.config.get("MIL_STD_1553", "Driver", "AIM").casefold()
        self.driver.set(next((name for name in DRIVERS if name.casefold() == configured), "AIM"))
        self.dashboard.set_groups(())
        error = next((value for value in parsed.values() if isinstance(value, Exception)), None)
        groups = parsed.get("LEDFile")
        if groups and not isinstance(groups, Exception):
            self.dashboard.set_groups(groups)
        self.status.set(str(error) if error else "Disconnected")

    def reload_dashboard(self):
        path = self.project.paths["LEDFile"] if self.project else None
        if not path or not path.is_file():
            messagebox.showerror("Dashboard", "Choose dashboard XML in Load Project Files.", parent=self.parent)
            return
        try:
            self.dashboard.set_groups(load_dashboard(path))
        except (ValueError, KeyError) as error:
            messagebox.showerror("Dashboard", str(error), parent=self.parent)

    def connect(self):
        if self.active:
            self.stop()
            return
        if self.project is None:
            self.status.set("Load project files first")
            return
        paths = self.project.paths
        missing = [FILE_LABELS[key] for key in ("IcdFile", "ShMemFile") if not paths[key] or not paths[key].is_file()]
        if missing:
            self.status.set("Choose " + " and ".join(missing) + " XML")
            return
        self.bus = None
        try:
            icd = load_icd(paths["IcdFile"])
            memory = LiveMemory(paths["ShMemFile"], icd)
            self.bus = BusService(icd, memory, self.project.config, self.driver.get())
            self.bus.start()
        except (OSError, ValueError, OverflowError) as error:
            self.status.set(str(error))
            return
        self.status.set("Connecting")

    def stop(self):
        if self.active:
            self.bus.stop()

    def poll(self, busy):
        active = self.active
        self.driver_box.state(["disabled"] if active or busy else ["!disabled"])
        disconnecting = active and self.bus.cancel.is_set()
        self.connect_button.configure(text="Disconnect" if active else "Connect")
        self.connect_button.state(["disabled"] if busy or disconnecting else ["!disabled"])
        if self.bus:
            state = "Disconnecting" if disconnecting else self.bus.state
            if self.status.get() != state:
                self.status.set(state)
        self.dashboard.refresh(self.bus.memory if active else None)

    def validate_test(self, test):
        if self.signals is None:
            return ""
        missing = dict.fromkeys(step.signal for step in test.steps
                                if step.port == "SHMEM" and step.command != "SET_ALL_DIO"
                                and step.signal not in self.signals)
        return ("Undefined signals: " + ", ".join(missing)) if missing else ""

    def test_ports(self, cancel, prompt):
        if self.active and self.bus.memory.is_online:
            return {"SHMEM": partial(self.bus.memory.execute, cancel=cancel, prompt=prompt)}
        return {}

    def report_info(self):
        if self.active and self.bus.memory.is_online:
            return f"MIL-STD-1553 controller: {self.bus.adapter}"
        return ""
