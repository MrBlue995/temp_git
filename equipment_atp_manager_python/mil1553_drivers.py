"""32-bit Windows bindings for the two legacy 1553 bus-controller DLLs."""

from contextlib import ExitStack
import ctypes as C
import os
import sys
from time import monotonic

from workbench import REPO


U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
I16, I32 = C.c_int16, C.c_int32
P = C.c_void_p
BUS_NAMES = {"PRIMARY_ONLY": (0,), "SECONDARY_ONLY": (1,), "BOTH": (0, 1)}


class Library:
    def __init__(self, filename, resources):
        if sys.platform != "win32" or C.sizeof(P) != 4:
            raise OSError("The supplied 1553 DLL requires 32-bit Python on Windows")
        resources.enter_context(os.add_dll_directory(str(REPO)))
        self.dll = C.CDLL(str(REPO / filename))

    def call(self, name, types, *args, result=False):
        function = getattr(self.dll, name)
        function.argtypes = types
        function.restype = I32
        status = function(*args)
        if status < 0 or (not result and status):
            raise OSError(f"{name} returned {status} (0x{status & 0xffffffff:08X})")
        return status


class ExcaliburFrame(C.Structure):
    _fields_ = [("id", I16), ("gaptime", I32)]


class ExcaliburDriver:
    def __init__(self, icd, config, initial):
        self.resources = ExitStack()
        self.ids = {}
        self.acyclic = {}
        if len(icd.channels) != 1:
            raise ValueError("The Excalibur profile accepts one BC channel per device/module")
        channel = icd.channels[0]
        self.periodic = {name for frame in channel.minor for name in frame.transfers}
        self.scheduled_reads = {}
        self.major_us = channel.major_us
        self.periodic_until = float("inf")
        self.device = int(config.get("MIL_STD_1553", "ExcaliburDevice", "0"))
        self.module = int(config.get("MIL_STD_1553", "ExcaliburModule", str(icd.module)))
        # Hand over resources only after all initialization stages succeed.
        with self.resources as pending:
            self.dll = Library("Exc1553PxMs.dll", pending)
            self.handle = self.dll.call("Init_Module_Px", (I32, I32), self.device, self.module, result=True)
            pending.callback(self.call, "Release_Module")
            self.call("Set_Mode", 4)  # BC_RT_MODE
            for transfer in channel.transfers.values():
                self.make_transfer(transfer, initial.get((channel.stream, transfer.name), ()))
            periodic = [(name, frame.gap) for frame in channel.minor for name in frame.transfers]
            for frame in channel.acyclic:
                self.acyclic[frame.name] = self.make_frame([(name, 50) for name in frame.transfers])
            active = self.make_frame(periodic)
            self.call("Start_Frame", active, 0)
            self.call("Set_Frame_Time", channel.major_us)
            pending.callback(self.call, "Stop")
            self.call("Run_BC", channel.executions)
            if channel.executions:
                self.periodic_until = monotonic() + (channel.executions + 1) * channel.major_us / 1e6
            self.resources = pending.pop_all()

    def call(self, name, *arguments, types=None, result=False):
        return self.dll.call(name + "_Px", (I32,) + (types or (I32,) * len(arguments)),
                             self.handle, *arguments, result=result)

    def make_transfer(self, transfer, data):
        read = transfer.direction == "RT_TO_BC"
        command = (transfer.rt << 11) | (int(read) << 10) | (transfer.subaddress << 5) | (transfer.words % 32)
        words = (U16 * 36)(command, *data)
        ids = []
        for bus in BUS_NAMES[transfer.bus]:
            message_id = I16()
            self.call("Create_1553_Message", 0 if read else 1, words, C.byref(message_id),
                      types=(U16, P, P))
            if message_id.value <= 0:
                raise OSError(f"Invalid Excalibur message ID for {transfer.name}")
            self.call("Set_Bus", message_id.value, 0x80 if bus == 0 else 0)
            ids.append(message_id.value)
        self.ids[transfer.name] = tuple(ids)

    def make_frame(self, items):
        entries = [ExcaliburFrame(message_id, gap) for name, gap in items for message_id in self.ids[name]]
        table = (ExcaliburFrame * (len(entries) + 1))(*entries)
        return self.call("Create_Frame", table, types=(P,), result=True)

    def read(self, channel, transfer):
        now = monotonic()
        periodic = transfer.name in self.periodic and now <= self.periodic_until
        if not periodic:
            window = self.scheduled_reads.get(transfer.name)
            if window is None or now < window[0]:
                return None
            if now > window[1]:
                self.scheduled_reads.pop(transfer.name, None)
                return None
        for message_id in self.ids[transfer.name]:
            status = self.call("Get_Msg_Status", message_id, result=True)
            if status == 0x7fff or not status & 0x8000 or status & 0x27fd:
                continue
            data = (U16 * 36)()
            self.call("Read_Message", message_id, data, types=(I32, P), result=True)
            if data[1] >> 11 == transfer.rt and not data[1] & 0x408:
                self.scheduled_reads.pop(transfer.name, None)
                return tuple(data[2:2 + transfer.words])
        return None

    def write(self, channel, transfer, words):
        data = (U16 * 32)(*words)
        for message_id in self.ids[transfer.name]:
            self.call("Alter_Message", message_id, data, types=(I32, P))

    def send(self, channel, frame):
        self.call("Select_Async_Frame", self.acyclic[frame.name], 0)
        self.call("Send_Async_Frame")
        now = monotonic()
        for name in frame.transfers:
            if channel.transfers[name].direction == "RT_TO_BC":
                self.scheduled_reads[name] = now + 0.02, now + max(0.5, self.major_us / 1e6)

    def close(self):
        self.resources.close()


class AimOpen(C.Structure):
    _fields_ = [("module", U32), ("stream", U32), ("server", C.c_char * 28)]


class AimTransferError(C.Structure):
    _fields_ = [("type", U8), ("sync", U8), ("contig", U8), ("padding", U8), ("spec", U32)]


class AimTransfer(C.Structure):
    _fields_ = [("xid", U16), ("hid", U16)] + [(name, U8) for name in
                ("type", "chn", "xmt_rt", "rcv_rt", "xmt_sa", "rcv_sa", "wcnt", "tic", "hlt",
                 "rte", "res", "sxh", "rsp", "gap_mode")] + [
                ("swxm", U16), ("err", AimTransferError), ("gap", U16)]


class AimBufferHeader(C.Structure):
    _fields_ = [(name, U16) for name in ("bid", "sid", "eid", "nbufs")] + [
                (name, U32) for name in ("hid_addr", "bq_addr", "sq_addr", "eq_addr")]


class AimFrame(C.Structure):
    _fields_ = [("id", U8), ("cnt", U8), ("instr", U16 * 128), ("xid", U16 * 128)]


class AimMajor(C.Structure):
    _fields_ = [("cnt", U16), ("padding", U16), ("fid", U8 * 512)]


class AimAcyclic(C.Structure):
    _fields_ = [("cnt", U8), ("padding", U8), ("instr", U16 * 127), ("xid", U16 * 127)]


class AimStatus(C.Structure):
    _fields_ = [(name, U16) for name in ("cw1", "st1", "cw2", "st2", "bid", "brw")] + [
                (name, U32) for name in ("bufp", "ttag", "msg_cnt", "err_cnt", "lvw", "srvreq_cnt")]


class AimDriver:
    def __init__(self, icd, config, initial):
        self.resources = ExitStack()
        self.handles = {}
        self.ids = {}
        self.acyclic = {}
        self.status = {}
        self.trace_rx = os.environ.get("ATP_AIM_RX_TRACE") == "1"
        address = config.get("MIL_STD_1553", "AimServer", icd.address).encode("ascii")
        if not address or len(address) > 27:
            raise ValueError("AIM requires a server name or IP of 1–27 bytes")
        with self.resources as pending:
            self.dll = Library("api_mil.24.dll", pending)
            self.dll.call("ApiInit", ())
            pending.callback(self.dll.call, "ApiExit", ())
            self.dll.call("ApiConnectToServer", (C.c_char_p, P), address, C.byref(I16()))
            pending.callback(self.dll.call, "ApiDisconnectFromServer", (C.c_char_p,), address)
            for channel in icd.channels:
                self.open_channel(icd.module, channel, address, initial, pending)
            self.resources = pending.pop_all()

    def call(self, channel, name, types, *args):
        return self.dll.call(name, (U32, U8) + types, self.handles[channel.stream], 0, *args)

    def open_channel(self, module, channel, address, initial, pending):
        opened, handle = AimOpen(module - 1, channel.stream, address), U32()
        self.dll.call("ApiOpenEx", (P, P), C.byref(opened), C.byref(handle))
        self.handles[channel.stream] = handle.value
        pending.callback(self.dll.call, "ApiClose", (U32,), handle.value)
        self.call(channel, "ApiCmdBCIni", (U8,) * 4, 0, 0, 0, 0)
        self.call(channel, "ApiCmdCalCplCon", (U8, U8), 1, 3)
        self.call(channel, "ApiCmdCalCplCon", (U8, U8), 2, 3)
        next_id = 1
        for transfer in channel.transfers.values():
            ids = []
            for bus in BUS_NAMES[transfer.bus]:
                self.make_transfer(channel, transfer, bus, next_id)
                ids.append(next_id)
                next_id += 1
            key = channel.stream, transfer.name
            self.ids[key] = tuple(ids)
            if key in initial:
                self.write(channel, transfer, initial[key])

        major = AimMajor()
        minor_ids = {}
        for index, frame in enumerate(channel.minor):
            if frame.name not in minor_ids:
                frame_id = len(minor_ids) + 1
                if frame_id > 255 or index >= 512:
                    raise ValueError("AIM minor or major frame limit exceeded")
                desc = AimFrame(id=frame_id)
                self.copy_frame(channel, frame, desc)
                self.call(channel, "ApiCmdBCFrameDef", (P,), C.byref(desc))
                minor_ids[frame.name] = frame_id
            if index >= 512:
                raise ValueError("AIM major frame limit exceeded")
            major.fid[index] = minor_ids[frame.name]
            major.cnt += 1
        self.call(channel, "ApiCmdBCMFrameDefEx", (P,), C.byref(major))
        for frame in channel.acyclic:
            desc = AimAcyclic()
            self.copy_frame(channel, frame, desc)
            self.acyclic[channel.stream, frame.name] = desc
        pending.callback(self.call, channel, "ApiCmdBCHalt", ())
        self.call(channel, "ApiCmdBCStart", (U8, U32, C.c_float, U32, P, P),
                  1, channel.executions, channel.major_us / 1000, 0,
                  C.byref(U32()), (U32 * 512)())

    def make_transfer(self, channel, transfer, bus, xid):
        read = transfer.direction == "RT_TO_BC"
        desc = AimTransfer(xid=xid, hid=xid, type=int(read), chn=bus, wcnt=transfer.words % 32)
        if read:
            desc.xmt_rt, desc.xmt_sa = transfer.rt, transfer.subaddress
        else:
            desc.rcv_rt, desc.rcv_sa = transfer.rt, transfer.subaddress
        self.call(channel, "ApiCmdBCXferDef", (P, P), C.byref(desc), C.byref(U32()))
        self.call(channel, "ApiCmdBCBHDef", (U16,) * 4 + (U8,) * 6 + (P,),
                  xid, xid, 0, 0, 0, 0, 0, 2, 0, 0, C.byref(AimBufferHeader()))

    def copy_frame(self, channel, frame, desc):
        ids = [xid for name in frame.transfers for xid in self.ids[channel.stream, name]]
        if len(ids) > len(desc.xid):
            raise ValueError(f"{frame.name}: AIM frame transfer count exceeded")
        desc.cnt = len(ids)
        for index, xid in enumerate(ids):
            desc.instr[index], desc.xid[index] = 1, xid

    def read(self, channel, transfer):
        words = None
        for xid in self.ids[channel.stream, transfer.name]:
            status = AimStatus()
            self.call(channel, "ApiCmdBCXferRead", (U16, U16, P), xid, 0, C.byref(status))
            current = status.msg_cnt, status.err_cnt, status.ttag
            key = channel.stream, xid
            old = self.status.get(key)
            self.status[key] = current
            if current == old:
                continue
            if status.err_cnt != (old[1] if old else 0):
                reason = "AIM error counter changed"
            elif not status.msg_cnt:
                reason = "no completed transfer"
            elif status.st1 >> 11 != transfer.rt:
                reason = "RT address mismatch"
            elif status.st1 & 0x0400:
                reason = "RT Message Error"
            elif status.st1 & 0x0008:
                reason = "RT Busy"
            else:
                data = (U16 * 32)()
                try:
                    self.call(channel, "ApiCmdBufRead", (U8, U16, U16, U8, P, P, P),
                              1, xid, 1, transfer.words, data, C.byref(U16()), C.byref(U32()))
                except OSError as error:
                    self.trace_transfer(channel, transfer, xid, status, f"buffer read failed: {error}")
                    raise
                words = tuple(data[:transfer.words])
                reason = "accepted"
            self.trace_transfer(channel, transfer, xid, status, reason)
        return words

    def trace_transfer(self, channel, transfer, xid, status, reason):
        if self.trace_rx:
            print(f"AIM RX CH{channel.stream} XID{xid} {transfer.name} · RT {transfer.rt} "
                  f"SA {transfer.subaddress} WC {transfer.words} · count={status.msg_cnt} "
                  f"errors={status.err_cnt} CW=0x{status.cw1:04X} SW=0x{status.st1:04X} "
                  f"BRW=0x{status.brw:04X} LVW=0x{status.lvw:08X} · {reason}", flush=True)

    def write(self, channel, transfer, words):
        data = (U16 * 32)(*words)
        for xid in self.ids[channel.stream, transfer.name]:
            self.call(channel, "ApiCmdBufDef", (U8, U16, U16, U8, P, P, P),
                      1, xid, 1, transfer.words, data, C.byref(U16()), C.byref(U32()))

    def send(self, channel, frame):
        self.call(channel, "ApiCmdBCAcycPrep", (P,), C.byref(self.acyclic[channel.stream, frame.name]))
        self.call(channel, "ApiCmdBCAcycSend", (U8, U32, U32), 0, 0, 0)

    def close(self):
        self.resources.close()
