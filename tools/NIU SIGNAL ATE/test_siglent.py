"""Offline command-flow checks for both SDG3000X transports."""

import unittest
from unittest.mock import Mock, patch

from siglent import Siglent, Sine, TcpConnection, UsbConnection, ethernet_endpoint, usb_instruments

ID = "Siglent Technologies,SDG3202X,TEST,1.1.1"
USB = "USB0::0xF4EC::0x1200::TEST::INSTR"


class Instrument:
    def __init__(self):
        self.channels = {
            1: dict(WVTP="SINE", FRQ="1E3", AMP="1", PHSE="0", OUTP="ON"),
            2: dict(WVTP="SINE", FRQ="2E3", AMP="2", PHSE="45", OUTP="OFF"),
        }
        self.coupling = "TRACE,OFF,FCOUP,OFF,PCOUP,OFF,ACOUP,OFF"
        self.writes = []
        self.ignore_amplitude = False

    def send(self, command):
        if command == "*IDN?":
            return ID
        if command == "G1:COUP?":
            return self.coupling
        name, _, data = command.partition(" ")
        channel = self.channels[int(name[1])]
        if name.endswith(":BSWV?"):
            return (f"{name[:-1]} WVTP,{channel['WVTP']},FRQ,{channel['FRQ']}HZ,"
                    f"AMP,{channel['AMP']}V,PHSE,{channel['PHSE']}")
        if name.endswith(":OUTP?"):
            return f"{name[:-1]} {channel['OUTP']},LOAD,HZ,PLRT,NOR"
        self.writes.append(command)
        if name.endswith(":BSWV"):
            field, value = data.split(",")
            if field != "AMP" or not self.ignore_amplitude:
                channel[field] = value
        elif name.endswith(":OUTP"):
            channel["OUTP"] = data
        else:
            raise AssertionError(command)

    def send_tcp(self, payload):
        if not payload.endswith(b"\n"):
            raise AssertionError("SCPI TCP command missing newline")
        reply = self.send(payload.decode("ascii").strip())
        if reply is not None:
            data = (reply + "\r\n").encode("ascii")
            self.socket.recv.side_effect = [data[:5], data[5:]]

    def tcp(self):
        self.socket = Mock()
        self.socket.sendall.side_effect = self.send_tcp
        with patch("siglent.socket.create_connection", return_value=self.socket) as connect:
            transport = TcpConnection("192.0.2.1", 5025)
            connect.assert_called_once_with(("192.0.2.1", 5025), timeout=2.0)
        return transport

    def usb(self):
        self.visa = Mock()
        handle = self.visa.open_resource.return_value
        handle.query.side_effect = self.send
        handle.write.side_effect = self.send
        with patch("siglent.visa_manager", return_value=self.visa):
            transport = UsbConnection(USB)
        self.visa.open_resource.assert_called_once_with(
            USB, open_timeout=2000, timeout=2000, read_termination="\n", write_termination="\n"
        )
        return transport


class SiglentTests(unittest.TestCase):
    def test_command_flow_on_both_transports(self):
        for kind in ("tcp", "usb"):
            with self.subTest(kind=kind):
                instrument = Instrument()
                transport = getattr(instrument, kind)()
                session = Siglent(transport)
                try:
                    self.assertEqual(session.identify(), ID)
                    channel_two = session.read_channel(2)
                    settings = Sine(12000, 0.75, 120)
                    state, message = session.apply(1, settings)
                    self.assertEqual(message, "")
                    self.assertEqual(state.sine, settings)
                    self.assertTrue(state.output)
                    self.assertEqual(session.read_channel(2), channel_two)
                    self.assertEqual(instrument.writes, [
                        "C1:BSWV WVTP,SINE", "C1:BSWV FRQ,12000",
                        "C1:BSWV AMP,0.75", "C1:BSWV PHSE,120",
                    ])
                    state, message = session.apply(2, Sine(14000, 0.5, 90))
                    self.assertEqual(message, "")
                    self.assertFalse(state.output)
                    self.assertEqual(session.set_output(2, True), (True, ""))
                    self.assertTrue(session.read_channel(1).output)
                    self.assertTrue(session.read_channel(2).output)
                    self.assertEqual(session.set_output(1, False), (False, ""))
                    self.assertTrue(session.read_channel(2).output)
                    self.assertEqual(session.read_channel(1).sine, settings)
                finally:
                    session.close()
                if kind == "tcp":
                    instrument.socket.close.assert_called_once()
                else:
                    instrument.visa.open_resource.return_value.close.assert_called_once()
                    instrument.visa.close.assert_called_once()

    def test_coupling_prevents_writes(self):
        instrument = Instrument()
        instrument.coupling = "G1:COUP TRACE,ON,FCOUP,OFF,PCOUP,OFF,ACOUP,OFF"
        session = Siglent(instrument.tcp())
        self.addCleanup(session.close)
        state, message = session.apply(1, Sine(1000, 1, 0))
        self.assertIsNone(state)
        self.assertIn("tracking", message)
        self.assertEqual(instrument.writes, [])

    def test_apply_restores_output_if_waveform_selection_changes_it(self):
        class OutputResetInstrument(Instrument):
            def send(self, command):
                reply = super().send(command)
                if command == "C1:BSWV WVTP,SINE":
                    self.channels[1]["OUTP"] = "OFF"
                return reply

        instrument = OutputResetInstrument()
        session = Siglent(instrument.tcp())
        self.addCleanup(session.close)
        state, message = session.apply(1, Sine(1000, 1, 0))
        self.assertEqual(message, "")
        self.assertTrue(state.output)
        self.assertEqual(instrument.writes[-1], "C1:OUTP ON")
        self.assertEqual(instrument.channels[2]["OUTP"], "OFF")

    def test_mismatch_reports_actual_readback(self):
        instrument = Instrument()
        instrument.ignore_amplitude = True
        session = Siglent(instrument.usb())
        self.addCleanup(session.close)
        state, message = session.apply(1, Sine(3000, 3, 10))
        self.assertEqual(state.sine, Sine(3000, 1, 10))
        self.assertIn("readback differs", message)

    def test_malformed_and_wrong_instrument_replies(self):
        connection = Mock()
        session = Siglent(connection)
        connection.query.return_value = "Different Manufacturer,SDG3202X,TEST,1.0"
        with self.assertRaisesRegex(ValueError, "Expected a Siglent"):
            session.identify()
        connection.query.return_value = "C1:BSWV WVTP,SINE,FRQ,missing"
        with self.assertRaisesRegex(ValueError, "Unexpected C1:BSWV"):
            session.read_channel(1)
        connection.query.side_effect = TimeoutError("timed out")
        with self.assertRaisesRegex(OSError, r"\*IDN\?: timed out"):
            session.identify()

    def test_usb_discovery_filters_to_usb_instruments(self):
        manager = Mock(spec_set=["list_resources", "close"])
        manager.list_resources.return_value = (USB,)
        with patch("siglent.visa_manager", return_value=manager):
            self.assertEqual(usb_instruments(), (USB,))
        manager.list_resources.assert_called_once_with("USB?*::INSTR")
        manager.close.assert_called_once_with()

    def test_usb_discovery_without_connected_instruments(self):
        manager = Mock(spec_set=["list_resources", "close"])
        manager.list_resources.return_value = ()
        with patch("siglent.visa_manager", return_value=manager):
            self.assertEqual(usb_instruments(), ())
        manager.close.assert_called_once_with()

    def test_usb_discovery_closes_manager_on_scan_failure(self):
        manager = Mock(spec_set=["list_resources", "close"])
        manager.list_resources.side_effect = OSError("VISA scan failed")
        with patch("siglent.visa_manager", return_value=manager):
            with self.assertRaisesRegex(OSError, "VISA scan failed"):
                usb_instruments()
        manager.close.assert_called_once_with()

    def test_input_validation(self):
        self.assertEqual(ethernet_endpoint(" 192.0.2.1 ", "5025"), ("192.0.2.1", 5025))
        for address, port in (("bad", "5025"), ("192.0.2.1", "0")):
            with self.assertRaises(ValueError):
                ethernet_endpoint(address, port)
        for values in (("nan", "1", "0"), ("1", "-1", "0"), ("1", "1", "361"), ("xyz", "1", "0")):
            with self.assertRaises(ValueError):
                Sine.from_inputs(*values)


if __name__ == "__main__":
    unittest.main()
