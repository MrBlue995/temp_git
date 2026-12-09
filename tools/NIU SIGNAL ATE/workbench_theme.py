"""Light slate palette and shared workbench widgets."""
from tkinter import font, ttk

BG = "#eef2f4"
PANEL = "#ffffff"
EDGE = "#d6e0e6"
FG = "#253b4c"
MUTED = "#546b7b"
NAVY = "#1d3140"
ACCENT = "#245c79"
SELECTED = "#e3edf3"
STRIPE = "#f4f7f8"
GREEN = "#197652"
AMBER = "#8b5715"
RED = "#ad3337"


def configure_theme(root):
    base = font.nametofont("TkDefaultFont")
    family = "Segoe UI" if "Segoe UI" in font.families(root) else base["family"]
    base.configure(family=family, size=10)
    style = ttk.Style(root)
    style.theme_use("clam")
    style.configure(".", background=PANEL, foreground=FG, bordercolor=EDGE, font=base)
    style.configure("Workspace.TFrame", background=BG)
    style.configure("Header.TFrame", background=NAVY)
    style.configure("Card.TFrame", background=PANEL, relief="solid", borderwidth=1)
    style.configure("Title.TLabel", background=NAVY, foreground=PANEL, font=(family, 17, "bold"))
    style.configure("Header.TLabel", background=NAVY, foreground="#cfdee7")
    style.configure("Muted.TLabel", foreground=MUTED, font=(family, 9))
    style.configure("Caption.TLabel", foreground=MUTED, font=(family, 9, "bold"))
    style.configure("Section.TLabel", font=(family, 12, "bold"))
    style.configure("Metric.TLabel", font=(family, 15, "bold"))
    style.configure("Result.TLabel", anchor="center", padding=10, font=(family, 15, "bold"))
    style.configure("TButton", background=STRIPE, padding=(9, 5), relief="flat")
    style.map("TButton", background=[("active", SELECTED)], foreground=[("disabled", "#748592")])
    style.configure("Primary.TButton", background=ACCENT, foreground=PANEL)
    style.map("Primary.TButton", background=[("disabled", "#e7edf1"), ("active", "#194763")],
              foreground=[("disabled", MUTED)])
    style.configure("Header.TButton", background="#3b5567", foreground=PANEL)
    style.map("Header.TButton", background=[("disabled", "#2c4252"), ("active", "#4d6678")],
              foreground=[("disabled", "#bdccd6")])
    style.configure("Rail.TButton", anchor="w", background=PANEL)
    style.map("Rail.TButton", background=[("selected", SELECTED), ("active", STRIPE)],
              foreground=[("selected", ACCENT)])
    style.configure("TEntry", fieldbackground=STRIPE, padding=4)
    style.configure("TCombobox", fieldbackground=STRIPE, selectbackground=STRIPE,
                    selectforeground=FG, background=STRIPE, arrowcolor=FG, padding=4)
    style.map("TCombobox", fieldbackground=[("readonly", STRIPE)], foreground=[("readonly", FG)])
    style.configure("TNotebook", background=BG, borderwidth=0, tabmargins=(0, 0, 0, 6))
    style.configure("TNotebook.Tab", padding=(15, 8), background=PANEL, foreground=MUTED)
    style.map("TNotebook.Tab", background=[("selected", SELECTED)], foreground=[("selected", ACCENT)])
    style.configure("TPanedwindow", background=BG, sashthickness=6)
    style.configure("Treeview", background=PANEL, fieldbackground=PANEL, rowheight=27, borderwidth=0)
    style.configure("Treeview.Heading", foreground=MUTED, background="#e9eff3", relief="flat", padding=6)
    style.map("Treeview", background=[("selected", SELECTED)], foreground=[("selected", ACCENT)])
    style.configure("Horizontal.TProgressbar", background=GREEN, troughcolor="#e8eef2")
    for axis in ("Vertical", "Horizontal"):
        style.configure(f"{axis}.TScrollbar", background=EDGE, troughcolor=STRIPE, arrowcolor=MUTED)


class SignalGroups:
    def __init__(self, parent, caption):
        self.rail = ttk.Frame(parent, style="Card.TFrame", width=216, padding=12)
        self.rail.pack(side="left", fill="y", padx=(0, 10))
        self.rail.pack_propagate(False)
        self.body = ttk.Frame(parent, style="Card.TFrame", padding=14)
        self.body.pack(side="left", fill="both", expand=True)
        ttk.Label(self.rail, text=caption, style="Caption.TLabel").pack(anchor="w", pady=(1, 8))
        self.buttons = {}
        self.pages = {}
        self.current = None

    @staticmethod
    def heading(page, title, query):
        heading = ttk.Frame(page)
        heading.pack(fill="x", pady=(0, 9))
        ttk.Label(heading, text=title, style="Section.TLabel").pack(side="left")
        filters = ttk.Frame(heading)
        filters.pack(side="right")
        ttk.Label(filters, text="Search", style="Muted.TLabel").pack(side="left", padx=(0, 6))
        ttk.Entry(filters, textvariable=query, width=18).pack(side="left", padx=(0, 6))
        return filters

    def add(self, name):
        button = ttk.Button(self.rail, text=name, style="Rail.TButton", command=lambda: self.show(name))
        button.pack(fill="x", pady=2)
        self.buttons[name] = button
        self.pages[name] = ttk.Frame(self.body)
        if self.current is None:
            self.show(name)
        return self.pages[name]

    def show(self, name):
        if self.current is not None:
            self.pages[self.current].pack_forget()
            self.buttons[self.current].state(["!selected"])
        self.pages[name].pack(fill="both", expand=True)
        self.buttons[name].state(["selected"])
        self.current = name
