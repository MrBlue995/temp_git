"""One dialog for selecting the CFG and its related XML files."""

from configparser import Error as ConfigError
from pathlib import Path
import tkinter as tk
from tkinter import filedialog, ttk

from project_files import FILE_LABELS, PROJECT, ProjectFiles


class ProjectDialog(tk.Toplevel):
    def __init__(self, parent, project, apply):
        super().__init__(parent)
        self.title("Load Project Files")
        self.transient(parent)
        self.grab_set()
        self.result = apply
        self.project = project
        self.path_vars = {key: tk.StringVar(self) for key in FILE_LABELS}
        self.config_var = tk.StringVar(self)
        self.message = tk.StringVar(self)
        body = ttk.Frame(self, padding=16)
        body.pack(fill="both", expand=True)
        body.columnconfigure(1, weight=1)
        fields = {"cfg": ("Configuration", self.config_var)}
        fields.update((key, (label, self.path_vars[key])) for key, label in FILE_LABELS.items())
        for row, (key, (label, value)) in enumerate(fields.items()):
            ttk.Label(body, text=label).grid(row=row, column=0, sticky="w", padx=(0, 10), pady=4)
            ttk.Entry(body, textvariable=value, width=58,
                      state="readonly" if key == "cfg" else "normal").grid(row=row, column=1, sticky="ew", pady=4)
            ttk.Button(body, text="Browse", command=lambda name=key: self.browse(name)).grid(
                row=row, column=2, padx=(8, 0), pady=4)
        ttk.Label(body, textvariable=self.message, wraplength=600, foreground="#ad3337").grid(
            row=len(fields), columnspan=3, sticky="w")
        buttons = ttk.Frame(body)
        buttons.grid(row=len(fields) + 1, columnspan=3, sticky="e", pady=(8, 0))
        ttk.Button(buttons, text="Cancel", command=self.destroy).pack(side="left", padx=(0, 7))
        ttk.Button(buttons, text="Load", style="Primary.TButton", command=self.accept).pack(side="left")
        self.populate(project)
        self.bind("<Escape>", lambda _event: self.destroy())

    def populate(self, project):
        if project is None:
            return
        self.config_var.set(str(project.config.path or ""))
        for key, path in project.paths.items():
            self.path_vars[key].set(str(path or ""))

    def browse(self, key):
        current = self.config_var if key == "cfg" else self.path_vars[key]
        path = Path(current.get()) if current.get() else None
        folder = path.parent if path and path.parent.is_dir() else PROJECT
        kind = ("Configuration", "*.cfg") if key == "cfg" else ("XML", "*.xml")
        selected = filedialog.askopenfilename(parent=self, initialdir=folder, filetypes=(kind, ("All files", "*.*")))
        if not selected:
            return
        if key == "cfg":
            try:
                self.populate(ProjectFiles.load(selected))
            except (OSError, ValueError, ConfigError) as error:
                self.message.set(str(error))
                return
        else:
            current.set(selected)
        self.message.set("")

    def accept(self):
        try:
            if not self.config_var.get():
                raise ValueError("Choose a configuration file.")
            config_path = Path(self.config_var.get())
            paths = {}
            for key, variable in self.path_vars.items():
                value = variable.get().strip().strip('"')
                path = config_path.parent / value if value else None
                if path and not path.is_file():
                    raise ValueError(f"{FILE_LABELS[key]} file is missing. Browse to its XML file.")
                paths[key] = path
            self.result(ProjectFiles.load(config_path, paths))
        except (OSError, ValueError, KeyError, ConfigError, OverflowError) as error:
            self.message.set(str(error))
            return
        self.destroy()
