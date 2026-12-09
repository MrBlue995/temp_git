"""Manual signal generator controls using a dedicated instrument worker."""

from concurrent.futures import ThreadPoolExecutor
import tkinter as tk
from tkinter import ttk

from siglent import Siglent, Sine, TcpConnection, UsbConnection, ethernet_endpoint, usb_instruments
from workbench_theme import MUTED, RED


class ChannelControls(ttk.Frame):
    def __init__(self, parent, channel, apply, output):
        super().__init__(parent, style="Card.TFrame", padding=(15, 11))
        ttk.Label(self, text=f"CH{channel}", style="Section.TLabel").grid(row=0, column=0, sticky="w")
        self.waveform = tk.StringVar(value="—")
        ttk.Label(self, textvariable=self.waveform, style="Muted.TLabel").grid(row=0, column=1, sticky="e")
        self.values = []
        self.entries = []
        for row, name in enumerate(("Frequency (Hz)", "Amplitude (Vpp)", "Phase (°)"), start=1):
            ttk.Label(self, text=name, style="Muted.TLabel").grid(row=row, column=0, sticky="w", pady=5)
            variable = tk.StringVar()
            self.values.append(variable)
            entry = ttk.Entry(self, textvariable=variable)
            entry.grid(row=row, column=1, sticky="ew", padx=(12, 0), pady=5)
            self.entries.append(entry)
        self.output_state = tk.StringVar(value="—")
        ttk.Label(self, text="Output", style="Muted.TLabel").grid(row=4, column=0, sticky="w")
        self.output_menu = ttk.Combobox(self, textvariable=self.output_state, values=("On", "Off"), width=8)
        self.output_menu.grid(row=4, column=1, sticky="e", pady=5)
        self.output_menu.bind("<<ComboboxSelected>>", lambda _: output(channel, self.output_state.get() == "On"))
        self.apply = ttk.Button(self, text="Apply", style="Primary.TButton", command=lambda: apply(channel))
        self.apply.grid(row=5, column=1, sticky="e", pady=(8, 0))
        self.columnconfigure(1, weight=1)
        self.enabled(False)

    def enabled(self, enabled):
        for widget in (*self.entries, self.apply):
            widget.configure(state="normal" if enabled else "disabled")
        self.output_menu.configure(state="readonly" if enabled else "disabled")

    def show(self, state):
        self.waveform.set(state.waveform if state else "—")
        sine = state.sine if state else None
        values = (sine.frequency, sine.amplitude, sine.phase) if sine else (None, None, None)
        for variable, value in zip(self.values, values):
            variable.set("" if value is None else format(value, ".12g"))
        self.show_output(state.output if state else None)

    def show_output(self, status):
        self.output_state.set("—" if status is None else "On" if status else "Off")


class GeneratorPanel(ttk.Frame):
    def __init__(self, parent):
        super().__init__(parent, style="Workspace.TFrame")
        self.worker = ThreadPoolExecutor(max_workers=1, thread_name_prefix="signal-generator")
        self.pending = None
        self.session = None
        self.closing = False
        self.closed = False
        self.transport = tk.StringVar(value="Ethernet")
        self.address = tk.StringVar()
        self.port = tk.StringVar(value="5025")
        self.resource = tk.StringVar()
        self.status = tk.StringVar(value="Disconnected")
        self.identity = tk.StringVar()
        self.message = tk.StringVar()

        connection = ttk.Frame(self, style="Card.TFrame", padding=(15, 11))
        connection.pack(fill="x", pady=(0, 9))
        ttk.Label(connection, text="CONNECTION", style="Caption.TLabel").pack(anchor="w", pady=(0, 6))
        toolbar = ttk.Frame(connection)
        toolbar.pack(fill="x")
        self.mode = ttk.Combobox(toolbar, textvariable=self.transport, values=("Ethernet", "USB"),
                                 width=10, state="readonly")
        self.mode.pack(side="left", padx=(0, 10))
        self.mode.bind("<<ComboboxSelected>>", self.show_transport)
        self.ethernet = ttk.Frame(toolbar)
        self.ip_entry = self._endpoint_field(self.ethernet, "Instrument IP", self.address, 23)
        self.port_entry = self._endpoint_field(self.ethernet, "Port", self.port, 6)
        self.usb = ttk.Frame(toolbar)
        self.usb_menu = ttk.Combobox(self.usb, textvariable=self.resource, width=38, state="readonly")
        self.usb_menu.pack(side="left", padx=(0, 6))
        self.scan_button = ttk.Button(self.usb, text="Scan USB", command=self.scan)
        self.scan_button.pack(side="left", padx=(0, 6))
        self.connect_button = ttk.Button(toolbar, text="Connect", style="Primary.TButton", command=self.connect)
        self.connect_button.pack(side="right")
        self.refresh_button = ttk.Button(toolbar, text="Read back", command=self.refresh)
        self.refresh_button.pack(side="right", padx=(0, 6))
        ttk.Label(connection, textvariable=self.identity, style="Muted.TLabel").pack(anchor="w", pady=(5, 0))
        self.show_transport()

        channels = ttk.Frame(self, style="Workspace.TFrame")
        channels.pack(fill="x")
        self.channels = {}
        for channel in (1, 2):
            box = ChannelControls(channels, channel, self.apply, self.set_output)
            box.grid(row=0, column=channel - 1, sticky="ew", padx=(0, 4) if channel == 1 else (4, 0))
            channels.columnconfigure(channel - 1, weight=1, uniform="channel")
            self.channels[channel] = box
        self.message_label = ttk.Label(self, textvariable=self.message, style="Muted.TLabel", wraplength=800)
        self.message_label.pack(fill="x", pady=(8, 0))
        self.message_label.bind("<Configure>", lambda event: self.message_label.configure(wraplength=event.width))
        self.update_controls()

    @staticmethod
    def _endpoint_field(parent, label, variable, width):
        ttk.Label(parent, text=label, style="Muted.TLabel").pack(side="left", padx=(0, 4))
        entry = ttk.Entry(parent, textvariable=variable, width=width)
        entry.pack(side="left", padx=(0, 9))
        return entry

    def show_transport(self, _event=None):
        self.ethernet.pack_forget()
        self.usb.pack_forget()
        frame = self.ethernet if self.transport.get() == "Ethernet" else self.usb
        frame.pack(side="left", before=self.refresh_button)

    def update_controls(self):
        idle = self.pending is None and not self.closing
        connected = self.session is not None
        editable = idle and not connected
        for widget in (self.ip_entry, self.port_entry, self.scan_button):
            widget.configure(state="normal" if editable else "disabled")
        for widget in (self.mode, self.usb_menu):
            widget.configure(state="readonly" if editable else "disabled")
        self.connect_button.configure(text="Disconnect" if connected else "Connect",
                                      state="normal" if idle else "disabled")
        self.refresh_button.configure(state="normal" if idle and connected else "disabled")
        for box in self.channels.values():
            box.enabled(idle and connected)

    def notice(self, message="", *, error=False):
        self.message.set(message)
        self.message_label.configure(foreground=RED if error else MUTED)

    def submit(self, status, action, callback):
        self.notice()
        self.status.set(status)
        self.pending = self.worker.submit(action), callback
        self.update_controls()

    def scan(self):
        self.submit("Scanning USB…", usb_instruments, self.show_resources)

    def show_resources(self, resources):
        self.usb_menu.configure(values=resources)
        if self.resource.get() not in resources:
            self.resource.set(resources[0] if resources else "")
        self.notice(f"Found {len(resources)} USBTMC instrument(s)." if resources else "No USBTMC instruments found.")

    def connect(self):
        if self.session is not None:
            self.disconnect()
            return
        try:
            if self.transport.get() == "Ethernet":
                endpoint = ethernet_endpoint(self.address.get(), self.port.get())
                connection, args = TcpConnection, endpoint
            else:
                resource = self.resource.get()
                if not resource:
                    raise ValueError("Scan for and select a USBTMC instrument first.")
                connection, args = UsbConnection, (resource,)
        except ValueError as exc:
            self.notice(str(exc), error=True)
            return

        def open_instrument():
            session = Siglent(connection(*args))
            try:
                identity = session.identify()
                states = self.read_both(session)
                return session, identity, states
            except Exception:
                session.close()
                raise

        self.submit("Connecting…", open_instrument, self.on_connect)

    @staticmethod
    def read_both(session):
        return {channel: session.read_channel(channel) for channel in (1, 2)}

    def on_connect(self, result):
        self.session, identity, states = result
        self.identity.set(identity)
        self.show_states(states)

    def show_states(self, states):
        for channel, state in states.items():
            self.channels[channel].show(state)

    def refresh(self):
        session = self.session
        self.submit("Reading back…", lambda: self.read_both(session), self.show_states)

    def disconnect(self):
        session, self.session = self.session, None
        self.identity.set("")
        self.show_states(dict.fromkeys(self.channels))
        self.submit("Disconnecting…", session.close, lambda _: None)

    def apply(self, channel):
        box = self.channels[channel]
        try:
            sine = Sine.from_inputs(*(variable.get() for variable in box.values))
        except ValueError as exc:
            self.notice(str(exc), error=True)
            return
        session = self.session

        def show(result):
            state, message = result
            if state is not None:
                box.show(state)
            self.notice(message or f"CH{channel} sine settings confirmed.", error=bool(message))

        self.submit(f"Applying CH{channel}…", lambda: session.apply(channel, sine), show)

    def set_output(self, channel, enabled):
        session = self.session
        self.channels[channel].show_output(None)

        def show(result):
            state, message = result
            self.channels[channel].show_output(state)
            self.notice(message, error=bool(message))

        self.submit(f"Setting CH{channel} output…", lambda: session.set_output(channel, enabled), show)

    def poll(self):
        if self.pending is not None:
            future, callback = self.pending
            if not future.done():
                return
            self.pending = None
            try:
                callback(future.result())
            except Exception as exc:
                if self.session is not None:
                    # Reopen after a failed query so a late reply cannot be mistaken for a new one.
                    self.disconnect()
                    self.notice(f"{exc} Connection closed. Reconnect to read the instrument state.", error=True)
                    return
                self.notice(str(exc), error=True)
            self.status.set("Connected" if self.session is not None else "Disconnected")
            self.update_controls()

        if self.closing and not self.closed:
            if self.session is not None:
                self.disconnect()
            else:
                self.worker.shutdown(wait=False)
                self.closed = True

    def close(self):
        self.closing = True
        self.update_controls()
