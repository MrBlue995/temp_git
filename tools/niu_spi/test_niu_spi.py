import struct
import unittest
from ctypes import wintypes
from types import SimpleNamespace
from unittest.mock import Mock, patch

from acquisition import Acquisition, Settings
from packet_decoder import PacketError, crc16, decode_frame, frame_size
from read_niu_spi import D2xx, clock_divisor, read_frame
from sensor_layout import FIELDS
from tx_encoder import TX_FIELDS, encode_control_frame, encode_payload


def build_frame(words=100, sequence=0x12345678):
    header = struct.pack(">7H", 0x5A5A, 1, 1, 1, words, sequence >> 16, sequence & 0xFFFF)
    payload = bytearray(words * 2)
    # Cross-checked with the C union using big-endian scalar storage order.
    struct.pack_into(">h", payload, 0, -64)
    struct.pack_into(">h", payload, 56, 512)
    struct.pack_into(">IIIH", payload, 96, 0x80000400, 0x80000000, 0x20000010, 0x0402)
    data = header + payload
    return data + struct.pack(">H", crc16(data))


class DecoderTests(unittest.TestCase):
    def test_reference_payload(self):
        self.assertEqual(crc16(b"123456789"), 0x4B37)
        raw = build_frame()
        self.assertEqual(len(raw), 216)
        packet = decode_frame(raw)
        self.assertEqual(packet.sequence, 0x12345678)
        self.assertFalse(packet.recovered)
        actual = {(field.group, field.name): value for field, value in zip(FIELDS, packet.values)}
        self.assertEqual(actual["inputAnalog", "Compressor_Discharge_Pressure"], -64)
        self.assertEqual(actual["inputAnalog.Trbn_Vibr_Sensor", "Ampl_BB_500_2_3000Hz"], 512)
        self.assertEqual(actual["inputDiscrete", "Starter_Valve_Position_Pressure_Switch"], 1)
        self.assertEqual(actual["inputDiscrete", "BBW_P_FLAG"], 1)
        self.assertEqual(actual["inputDiscrete", "Bit_NPH_2"], 0)
        self.assertEqual(actual["inputBit", "GPIO_Pbit"], 1)
        self.assertEqual(actual["inputBit", "OCA_1_Bit"], 1)
        self.assertEqual(actual["inputBit", "Supply_1V2_Current_Sense_Bit"], 1)
        self.assertEqual(actual["inputPeripheralFault", "faultWord"], 0x0402)
        self.assertEqual(actual["inputPeripheralFault", "INPUT_PERIPHERAL_FAULT_STRAIN_GAGE"], 1)

    def test_119_word_profile_decodes_the_same_fields_and_checks_extra_words(self):
        raw = bytearray(build_frame(119))
        self.assertEqual(len(raw), 254)
        expected = decode_frame(build_frame()).values
        self.assertEqual(decode_frame(raw, 119).values, expected)
        raw[250:252] = b"\x12\x34"
        with self.assertRaisesRegex(PacketError, "CRC mismatch"):
            decode_frame(raw, 119)
        raw[-2:] = struct.pack(">H", crc16(raw[:-2]))
        self.assertEqual(decode_frame(raw, 119).values, expected)
        with self.assertRaisesRegex(PacketError, "advertises 119 words"):
            decode_frame(raw[:216])

    def test_shift_is_opt_in_and_checked_against_available_crc(self):
        raw = build_frame()
        shifted = (int.from_bytes(raw, "big") >> 1).to_bytes(len(raw), "big")
        self.assertEqual(shifted[:2], b"\x2d\x2d")
        with self.assertRaisesRegex(PacketError, "1-bit shift"):
            decode_frame(shifted)
        recovered = decode_frame(shifted, allow_recovery=True)
        self.assertTrue(recovered.recovered)
        self.assertEqual(recovered.values, decode_frame(raw).values)
        broken = bytearray(shifted)
        broken[100] ^= 0x10
        with self.assertRaisesRegex(PacketError, "15-bit CRC"):
            decode_frame(broken, allow_recovery=True)

    def test_rejects_bad_size_and_crc(self):
        raw = build_frame()
        with self.assertRaisesRegex(PacketError, "Transfer length"):
            decode_frame(raw[:-1])
        broken = bytearray(raw)
        broken[-1] ^= 1
        with self.assertRaisesRegex(PacketError, "CRC mismatch"):
            decode_frame(broken)

    def test_119_word_recovery_accepts_either_leading_sample(self):
        raw = build_frame(119, sequence=223)
        shifted = bytearray((int.from_bytes(raw, "big") >> 1).to_bytes(len(raw), "big"))
        for leading_byte in (0x2D, 0xAD):
            with self.subTest(leading_byte=leading_byte):
                shifted[0] = leading_byte
                with self.assertRaisesRegex(PacketError, "1-bit shift"):
                    decode_frame(shifted, 119)
                packet = decode_frame(shifted, 119, allow_recovery=True)
                self.assertEqual(packet.sequence, 223)
                self.assertTrue(packet.recovered)
                self.assertEqual(packet.values, decode_frame(raw, 119).values)


class TransportTests(unittest.TestCase):
    def test_sclk_divisor_and_mpsse_command(self):
        adapter = object.__new__(D2xx)
        adapter.handle = wintypes.HANDLE()
        adapter.call = Mock()
        adapter.write = Mock()
        adapter.read = Mock(return_value=b"\xfa\xaa")
        for requested, divisor in ((100, 299), (500, 59), (1000, 29), (8000, 3)):
            with self.subTest(requested=requested), patch("read_niu_spi.time.sleep"):
                self.assertEqual(clock_divisor(requested), divisor)
                adapter.open(0x131, requested)
                self.assertEqual(adapter.write.call_args.args[0][:6],
                                 b"\x8a\x97\x8d\x86" + divisor.to_bytes(2, "little"))
        with self.assertRaises(ValueError):
            clock_divisor(30_001)

    def test_mpsse_command_keeps_existing_sequence_for_both_frame_sizes(self):
        for size in (frame_size(100), frame_size(119)):
            adapter = Mock()
            adapter.read.side_effect = [b"\x00", bytes(size)]
            self.assertEqual(read_frame(adapter, 0, size), bytes(size))
            first, second = [call.args[0] for call in adapter.write.call_args_list]
            self.assertEqual(first, b"\x80\xf0\xfb\x81\x87")
            self.assertEqual(second, b"\x31" + (size - 1).to_bytes(2, "little")
                             + bytes(size) + b"\x80\xf8\xfb\x87")

    def test_pause_keeps_decoding_and_transport_error_closes_handle(self):
        acquisition = Acquisition()
        acquisition.enable_console(False)
        adapter = Mock()
        frames = [build_frame(), bytes(216), OSError("test read error")]
        with patch("acquisition.D2xx", return_value=adapter), patch(
                "acquisition.read_frame", side_effect=frames):
            acquisition._run(Settings(0x131, 0, 0, 100, False, 500))
        snapshot, console = acquisition.poll()
        adapter.open.assert_called_once_with(0x131, 500)
        adapter.close.assert_called_once()
        self.assertEqual(console, ())
        self.assertEqual((snapshot.received, snapshot.accepted, snapshot.rejected), (2, 1, 1))
        self.assertEqual(snapshot.latest.sequence, 0x12345678)
        self.assertEqual((snapshot.state, snapshot.error), ("Error", "test read error"))


class ControlTests(unittest.TestCase):
    def test_running_cycle_picks_up_valid_edits_and_skips_incomplete_input(self):
        from tx_panel import TxPanel

        acq = Acquisition()
        settings = Settings(0x131, 0, 0, 119, True)
        acq._settings = settings
        acq._snapshot = type(acq._snapshot)(state="Acquiring")
        entries = {f.name: Mock(get=Mock(return_value="0")) for f in TX_FIELDS}
        panel = SimpleNamespace(acquisition=acq, entries=entries, words=119, status=Mock())
        panel.payload = lambda: TxPanel.payload(panel)
        acq.submit_tx(panel.payload(), period=0)
        written = []

        def transfer(ftdi, cs, size, *, tx=None):
            written.append(tx)
            if len(written) == 1:
                entries["np"].get.return_value = "-"
                TxPanel.apply_edit(panel)
            elif len(written) == 2:
                entries["np"].get.return_value = "10"
                TxPanel.apply_edit(panel)
            else:
                acq.stop()
            return build_frame(119)

        with patch("acquisition.read_frame", side_effect=transfer):
            acq._capture(Mock(), settings)
        self.assertEqual([struct.unpack_from(">f", frame, 26)[0] for frame in written], [0, 0, 10])
        self.assertEqual([struct.unpack_from(">I", frame, 10)[0] for frame in written], [0, 1, 2])

    def test_control_layout_and_crc(self):
        entries = dict.fromkeys((f.name for f in TX_FIELDS), "0")
        entries.update({"eti": "0x1234", "ibitCommand": "7", "np": "-1.5",
                        "ng": "2.5", "spare2[9]": "4294967295", "command5": "42"})
        payload = encode_payload(entries, 119)
        self.assertEqual(payload[:20].hex(), "123400000000000000070000bfc0000040200000")
        self.assertEqual(payload[56:60], b"\xff" * 4)
        self.assertEqual(payload[68:72], b"\x00\x2a\x00\x00")
        frame = encode_control_frame(payload, 0x12345678)
        self.assertEqual(frame[:14].hex(), "5a5a000100020002007712345678")
        self.assertEqual(len(frame), 254)
        self.assertEqual(int.from_bytes(frame[-2:], "big"), crc16(frame[:-2]))
        for field, value in (("engineMode", "65536"), ("np", "NaN"), ("ng", "1e100")):
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, field):
                encode_payload({**entries, field: value}, 119)

    def test_manual_and_cycle_preserve_full_duplex_rx(self):
        for period in (None, 0):
            with self.subTest(period=period):
                acq = Acquisition()
                settings = Settings(0x131, 0, 0, 119, True)
                acq._settings = settings
                acq._snapshot = type(acq._snapshot)(state="Acquiring")
                payload = bytes(238)
                acq.submit_tx(payload, period=period)
                written = []

                def transfer(ftdi, cs, size, *, tx=None):
                    written.append(tx)
                    if len(written) == 2:
                        acq.stop()
                    return build_frame(119)

                with patch("acquisition.read_frame", side_effect=transfer):
                    acq._capture(Mock(), settings)
                snapshot, console = acq.poll()
                self.assertEqual(snapshot.received, 2)
                self.assertEqual(written[0], encode_control_frame(payload, 0))
                self.assertEqual(written[1], None if period is None else encode_control_frame(payload, 1))
                self.assertEqual(snapshot.transmitted, 1 if period is None else 2)
                self.assertEqual(console[0][2], written[0])


if __name__ == "__main__":
    unittest.main()
