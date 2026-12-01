Imports System
Imports System.Runtime.InteropServices

Module BTI429VB

	'/**
	'*
	'*  BTI429 WIN32 DRIVER  Version 1.9.1  (03/02/2010)
	'*  Copyright (c) 2001-2010
	'*  Ballard Technology, Inc.
	'*  www.ballardtech.com
	'*  support@ballardtech.com
	'*  ALL RIGHTS RESERVED
	'*
    '*  NAME:   BTI429NET.VB -- 32-bit VB.NET
    '*                          BTI429 Driver Include Header File.
	'*
	'**/

	'/**
	'*
	'*  Structs used by the BTI429 Driver.
	'*
	'**/

    <StructLayout(LayoutKind.Sequential)> Public Structure MSGSTRUCT429
        Public addr As UInt32
        Public data As UInt32
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure MSGFIELDS429
        Public msgopt As UInt16 '//Driver writes message optionvals
        Public msgact As UInt16 '//Card writes message activity
        Public msgdata_listptr As UInt32    '//Card/User writes message data (Rcv/Xmt) - '//Driver writes list buffer pointer
        Public timetag_hitcount As UInt32   '//Card writes timetag - '//Card writes hit count
        Public maxtime_elapsetime As UInt32 '//Card writes max time - '//Card writes elapsed time
        Public mintime As UInt32    '//Card writes min time
        Public userptr As UInt32    '//Driver writes user code pointer
        Public timetagh As UInt32   '//Card writes extended timetag
        Public decgap As UInt16 '//Card writes measured decoder gap time (rsvd for xmt msg)
        Public rsvd As UInt16   '//Reserved
    End Structure


	'/**
	'*
	'*  BTI429 Driver functions.
	'*
	'**/

	Public Declare Function BTI429_BCDGetData Lib "BTI429.DLL" Alias "_BTI429_BCDGetData@12" (ByVal msg As UInt32,ByVal msb As UInt16,ByVal lsb As UInt16) As UInt32	
	Public Declare Function BTI429_BCDGetMant Lib "BTI429.DLL" Alias "_BTI429_BCDGetMant@8" (ByVal msg As UInt32,ByVal sigdig As UInt16) As UInt32	
	Public Declare Function BTI429_BCDGetSign Lib "BTI429.DLL" Alias "_BTI429_BCDGetSign@4" (ByVal msg As UInt32) As UInt16	
	Public Declare Function BTI429_BCDGetSSM Lib "BTI429.DLL" Alias "_BTI429_BCDGetSSM@4" (ByVal msg As UInt32) As UInt16	
	Public Declare Sub BTI429_BCDGetVal Lib "BTI429.DLL" Alias "_BTI429_BCDGetVal@16" (ByRef buf As string,ByVal msg As UInt32,ByVal sigdig As UInt16,ByRef resolstr As string)	
	Public Declare Function BTI429_BCDPutData Lib "BTI429.DLL" Alias "_BTI429_BCDPutData@16" (ByVal msg As UInt32,ByVal value As UInt32,ByVal msb As UInt16,ByVal lsb As UInt16) As UInt32	
	Public Declare Function BTI429_BCDPutMant Lib "BTI429.DLL" Alias "_BTI429_BCDPutMant@16" (ByVal msg As UInt32,ByVal value As UInt32,ByVal sigdig As UInt16,ByVal sign As UInt16) As UInt32	
	Public Declare Function BTI429_BCDPutSign Lib "BTI429.DLL" Alias "_BTI429_BCDPutSign@8" (ByVal msg As UInt32,ByVal sign As UInt16) As UInt32	
	Public Declare Function BTI429_BCDPutSSM Lib "BTI429.DLL" Alias "_BTI429_BCDPutSSM@8" (ByVal msg As UInt32,ByVal value As UInt16) As UInt32	
	Public Declare Function BTI429_BCDPutVal Lib "BTI429.DLL" Alias "_BTI429_BCDPutVal@16" (ByRef buf As string,ByVal msg As UInt32,ByVal sigdig As UInt16,ByRef resolstr As string) As UInt32	
	Public Declare Function BTI429_BNRGetData Lib "BTI429.DLL" Alias "_BTI429_BNRGetData@12" (ByVal msg As UInt32,ByVal msb As UInt16,ByVal lsb As UInt16) As UInt32	
	Public Declare Function BTI429_BNRGetMant Lib "BTI429.DLL" Alias "_BTI429_BNRGetMant@8" (ByVal msg As UInt32,ByVal sigbit As UInt16) As UInt32	
	Public Declare Function BTI429_BNRGetSign Lib "BTI429.DLL" Alias "_BTI429_BNRGetSign@4" (ByVal msg As UInt32) As UInt16	
	Public Declare Function BTI429_BNRGetSSM Lib "BTI429.DLL" Alias "_BTI429_BNRGetSSM@4" (ByVal msg As UInt32) As UInt16	
	Public Declare Sub BTI429_BNRGetVal Lib "BTI429.DLL" Alias "_BTI429_BNRGetVal@16" (ByRef buf As string,ByVal msg As UInt32,ByVal sigbit As UInt16,ByRef resolstr As string)	
	Public Declare Function BTI429_BNRPutData Lib "BTI429.DLL" Alias "_BTI429_BNRPutData@16" (ByVal msg As UInt32,ByVal value As UInt32,ByVal msb As UInt16,ByVal lsb As UInt16) As UInt32	
	Public Declare Function BTI429_BNRPutMant Lib "BTI429.DLL" Alias "_BTI429_BNRPutMant@16" (ByVal msg As UInt32,ByVal value As UInt32,ByVal sigbit As UInt16,ByVal twos As UInt16) As UInt32	
	Public Declare Function BTI429_BNRPutSign Lib "BTI429.DLL" Alias "_BTI429_BNRPutSign@8" (ByVal msg As UInt32,ByVal twos As UInt16) As UInt32	
	Public Declare Function BTI429_BNRPutSSM Lib "BTI429.DLL" Alias "_BTI429_BNRPutSSM@8" (ByVal msg As UInt32,ByVal value As UInt16) As UInt32	
	Public Declare Function BTI429_BNRPutVal Lib "BTI429.DLL" Alias "_BTI429_BNRPutVal@16" (ByRef buf As string,ByVal msg As UInt32,ByVal sigbit As UInt16,ByRef resolstr As string) As UInt32	
	Public Declare Function BTI429_ChClear Lib "BTI429.DLL" Alias "_BTI429_ChClear@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChConfig Lib "BTI429.DLL" Alias "_BTI429_ChConfig@12" (ByVal configval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_ChGetCount Lib "BTI429.DLL" Alias "_BTI429_ChGetCount@12" (ByRef rcvcount As Int32,ByRef xmtcount As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_ChGetInfo Lib "BTI429.DLL" Alias "_BTI429_ChGetInfo@12" (ByVal infotype As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ChIs429 Lib "BTI429.DLL" Alias "_BTI429_ChIs429@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChIsRcv Lib "BTI429.DLL" Alias "_BTI429_ChIsRcv@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChIsXmt Lib "BTI429.DLL" Alias "_BTI429_ChIsXmt@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_ChPause Lib "BTI429.DLL" Alias "_BTI429_ChPause@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_ChPauseCheck Lib "BTI429.DLL" Alias "_BTI429_ChPauseCheck@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_ChResume Lib "BTI429.DLL" Alias "_BTI429_ChResume@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_ChStart Lib "BTI429.DLL" Alias "_BTI429_ChStart@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChStop Lib "BTI429.DLL" Alias "_BTI429_ChStop@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChSyncDefine Lib "BTI429.DLL" Alias "_BTI429_ChSyncDefine@20" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ChTriggerDefine Lib "BTI429.DLL" Alias "_BTI429_ChTriggerDefine@24" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal trigval As UInt16,ByVal pinpolarity As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_FilterClear Lib "BTI429.DLL" Alias "_BTI429_FilterClear@8" (ByVal basevaladdr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_FilterDefault Lib "BTI429.DLL" Alias "_BTI429_FilterDefault@12" (ByVal configval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_FilterRd Lib "BTI429.DLL" Alias "_BTI429_FilterRd@16" (ByVal labelval As Int32,ByVal sdival As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_FilterSet Lib "BTI429.DLL" Alias "_BTI429_FilterSet@20" (ByVal configval As UInt32,ByVal labelval As Int32,ByVal sdimask As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_FilterWr Lib "BTI429.DLL" Alias "_BTI429_FilterWr@20" (ByVal msgaddr As UInt32,ByVal labelval As Int32,ByVal sdival As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_FldGetData Lib "BTI429.DLL" Alias "_BTI429_FldGetData@4" (ByVal msgval As UInt32) As UInt32	
	Public Declare Function BTI429_FldGetLabel Lib "BTI429.DLL" Alias "_BTI429_FldGetLabel@4" (ByVal msgval As UInt32) As UInt16	
	Public Declare Function BTI429_FldGetParity Lib "BTI429.DLL" Alias "_BTI429_FldGetParity@4" (ByVal msgval As UInt32) As UInt16	
	Public Declare Function BTI429_FldGetSDI Lib "BTI429.DLL" Alias "_BTI429_FldGetSDI@4" (ByVal msgval As UInt32) As UInt16	
	Public Declare Function BTI429_FldGetValue Lib "BTI429.DLL" Alias "_BTI429_FldGetValue@12" (ByVal msgval As UInt32,ByVal startbit As UInt16,ByVal endbit As UInt16) As UInt32	
	Public Declare Function BTI429_FldPutData Lib "BTI429.DLL" Alias "_BTI429_FldPutData@8" (ByVal msgval As UInt32,ByVal data As UInt32) As UInt32	
	Public Declare Function BTI429_FldPutLabel Lib "BTI429.DLL" Alias "_BTI429_FldPutLabel@8" (ByVal msgval As UInt32,ByVal label As UInt16) As UInt32	
	Public Declare Function BTI429_FldPutSDI Lib "BTI429.DLL" Alias "_BTI429_FldPutSDI@8" (ByVal msgval As UInt32,ByVal sdi As UInt16) As UInt32	
	Public Declare Function BTI429_FldPutValue Lib "BTI429.DLL" Alias "_BTI429_FldPutValue@16" (ByVal msgval As UInt32,ByVal dataval As UInt32,ByVal startbit As UInt16,ByVal endbit As UInt16) As UInt32	
	Public Declare Function BTI429_ListAsyncCreate Lib "BTI429.DLL" Alias "_BTI429_ListAsyncCreate@16" (ByVal listconfigval As UInt32,ByVal count As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListDataRd Lib "BTI429.DLL" Alias "_BTI429_ListDataRd@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListDataWr Lib "BTI429.DLL" Alias "_BTI429_ListDataWr@12" (ByVal value As UInt32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListRcvCreate Lib "BTI429.DLL" Alias "_BTI429_ListRcvCreate@16" (ByVal listconfigval As UInt32,ByVal count As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListStatus Lib "BTI429.DLL" Alias "_BTI429_ListStatus@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListXmtCreate Lib "BTI429.DLL" Alias "_BTI429_ListXmtCreate@16" (ByVal listconfigval As UInt32,ByVal count As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgBlockRd Lib "BTI429.DLL" Alias "_BTI429_MsgBlockRd@12" (ByRef msgfields As MSGFIELDS429,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgBlockWr Lib "BTI429.DLL" Alias "_BTI429_MsgBlockWr@12" (ByRef msgfields As MSGFIELDS429,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgCreate Lib "BTI429.DLL" Alias "_BTI429_MsgCreate@8" (ByVal configval As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgDataRd Lib "BTI429.DLL" Alias "_BTI429_MsgDataRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI429_MsgDataWr Lib "BTI429.DLL" Alias "_BTI429_MsgDataWr@12" (ByVal value As UInt32,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_MsgGroupBlockRd Lib "BTI429.DLL" Alias "_BTI429_MsgGroupBlockRd@16" (ByRef msgfields As MSGFIELDS429,ByRef msgaddrptr As UInt32,ByVal nummsgs As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_MsgGroupBlockWr Lib "BTI429.DLL" Alias "_BTI429_MsgGroupBlockWr@16" (ByRef msgfields As MSGFIELDS429,ByRef msgaddrptr As UInt32,ByVal nummsgs As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_MsgGroupRd Lib "BTI429.DLL" Alias "_BTI429_MsgGroupRd@16" (ByRef msgdataptr As UInt32,ByRef msgaddrptr As UInt32,ByVal nummsgs As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_MsgGroupWr Lib "BTI429.DLL" Alias "_BTI429_MsgGroupWr@16" (ByRef msgdataptr As UInt32,ByRef msgaddrptr As UInt32,ByVal nummsgs As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_MsgIsAccessed Lib "BTI429.DLL" Alias "_BTI429_MsgIsAccessed@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_MsgSkipRd Lib "BTI429.DLL" Alias "_BTI429_MsgSkipRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_MsgSkipWr Lib "BTI429.DLL" Alias "_BTI429_MsgSkipWr@12" (ByVal skip As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_MsgSyncDefine Lib "BTI429.DLL" Alias "_BTI429_MsgSyncDefine@20" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_MsgTriggerDefine Lib "BTI429.DLL" Alias "_BTI429_MsgTriggerDefine@24" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal trigval As UInt16,ByVal pinpolarity As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ParamAmplitudeConfig Lib "BTI429.DLL" Alias "_BTI429_ParamAmplitudeConfig@16" (ByVal configval As UInt32,ByVal dacval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ParamAmplitudeGet Lib "BTI429.DLL" Alias "_BTI429_ParamAmplitudeGet@12" (ByRef dacval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ParamBitRateConfig Lib "BTI429.DLL" Alias "_BTI429_ParamBitRateConfig@16" (ByVal configval As UInt32,ByVal divval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ParamBitRateGet Lib "BTI429.DLL" Alias "_BTI429_ParamBitRateGet@12" (ByRef divval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBranch Lib "BTI429.DLL" Alias "_BTI429_SchedBranch@16" (ByVal condition As UInt32,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBranchUpdate Lib "BTI429.DLL" Alias "_BTI429_SchedBranchUpdate@16" (ByVal destindex As Int32,ByVal opcodeindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBuild Lib "BTI429.DLL" Alias "_BTI429_SchedBuild@24" (ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef minperiod As Int32,ByRef maxperiod As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedCall Lib "BTI429.DLL" Alias "_BTI429_SchedCall@16" (ByVal condition As UInt32,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedCallUpdate Lib "BTI429.DLL" Alias "_BTI429_SchedCallUpdate@16" (ByVal destindex As Int32,ByVal opcodeindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedEntry Lib "BTI429.DLL" Alias "_BTI429_SchedEntry@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedGap Lib "BTI429.DLL" Alias "_BTI429_SchedGap@12" (ByVal gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedGapFixed Lib "BTI429.DLL" Alias "_BTI429_SchedGapFixed@12" (ByVal gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedGapList Lib "BTI429.DLL" Alias "_BTI429_SchedGapList@16" (ByVal gapval As UInt16,ByVal listaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedHalt Lib "BTI429.DLL" Alias "_BTI429_SchedHalt@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedLog Lib "BTI429.DLL" Alias "_BTI429_SchedLog@16" (ByVal condition As UInt32,ByVal tagval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedMsg Lib "BTI429.DLL" Alias "_BTI429_SchedMsg@12" (ByVal msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedMsgEx Lib "BTI429.DLL" Alias "_BTI429_SchedMsgEx@16" (ByVal msgaddr As UInt32,ByVal gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedPause Lib "BTI429.DLL" Alias "_BTI429_SchedPause@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedPulse Lib "BTI429.DLL" Alias "_BTI429_SchedPulse@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedRestart Lib "BTI429.DLL" Alias "_BTI429_SchedRestart@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedReturn Lib "BTI429.DLL" Alias "_BTI429_SchedReturn@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	

	'/**
	'*
	'*  Internal functions used by the BTI429 Driver.
	'*
	'**/

	Public Declare Function BTI429_ChConfigEx Lib "BTI429.DLL" Alias "_BTI429_ChConfigEx@16" (ByVal configval As UInt32,ByVal count As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdAddr Lib "BTI429.DLL" Alias "_BTI429_CmdAddr@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_CmdAlloc Lib "BTI429.DLL" Alias "_BTI429_CmdAlloc@8" (ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_CmdAllocEx Lib "BTI429.DLL" Alias "_BTI429_CmdAllocEx@12" (ByVal configval As UInt32,ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_CmdBaseRd Lib "BTI429.DLL" Alias "_BTI429_CmdBaseRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI429_CmdBaseWr Lib "BTI429.DLL" Alias "_BTI429_CmdBaseWr@12" (ByVal addrval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdClear Lib "BTI429.DLL" Alias "_BTI429_CmdClear@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdCountRd Lib "BTI429.DLL" Alias "_BTI429_CmdCountRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_CmdCountWr Lib "BTI429.DLL" Alias "_BTI429_CmdCountWr@12" (ByVal countval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdCtrlRd Lib "BTI429.DLL" Alias "_BTI429_CmdCtrlRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_CmdCtrlWr Lib "BTI429.DLL" Alias "_BTI429_CmdCtrlWr@16" (ByVal ctrlval As UInt16,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdCurrRd Lib "BTI429.DLL" Alias "_BTI429_CmdCurrRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_CmdCurrWr Lib "BTI429.DLL" Alias "_BTI429_CmdCurrWr@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_CmdInit Lib "BTI429.DLL" Alias "_BTI429_CmdInit@8" (ByVal opcode As UInt16,ByRef block As UInt16)	
	Public Declare Function BTI429_CmdInsert Lib "BTI429.DLL" Alias "_BTI429_CmdInsert@12" (ByRef block As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdMaxLoopRd Lib "BTI429.DLL" Alias "_BTI429_CmdMaxLoopRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_CmdMaxLoopWr Lib "BTI429.DLL" Alias "_BTI429_CmdMaxLoopWr@12" (ByVal countval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdRd Lib "BTI429.DLL" Alias "_BTI429_CmdRd@12" (ByRef block As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_CmdRestart Lib "BTI429.DLL" Alias "_BTI429_CmdRestart@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdShotRd Lib "BTI429.DLL" Alias "_BTI429_CmdShotRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdShotWr Lib "BTI429.DLL" Alias "_BTI429_CmdShotWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdSkipRd Lib "BTI429.DLL" Alias "_BTI429_CmdSkipRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdSkipWr Lib "BTI429.DLL" Alias "_BTI429_CmdSkipWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_CmdStackClr Lib "BTI429.DLL" Alias "_BTI429_CmdStackClr@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdStartRd Lib "BTI429.DLL" Alias "_BTI429_CmdStartRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_CmdStartWr Lib "BTI429.DLL" Alias "_BTI429_CmdStartWr@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdStepRd Lib "BTI429.DLL" Alias "_BTI429_CmdStepRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdStepWr Lib "BTI429.DLL" Alias "_BTI429_CmdStepWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_CmdTotalRd Lib "BTI429.DLL" Alias "_BTI429_CmdTotalRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_CmdTotalWr Lib "BTI429.DLL" Alias "_BTI429_CmdTotalWr@12" (ByVal countval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_CmdWr Lib "BTI429.DLL" Alias "_BTI429_CmdWr@12" (ByRef block As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ConvFromArinc Lib "BTI429.DLL" Alias "_BTI429_ConvFromArinc@4" (ByVal msgval As UInt32) As UInt32	
	Public Declare Function BTI429_ConvToArinc Lib "BTI429.DLL" Alias "_BTI429_ConvToArinc@4" (ByVal msgval As UInt32) As UInt32	
	Public Declare Function BTI429_DllUsageCount Lib "BTI429.DLL" Alias "_BTI429_DllUsageCount@0" () As Int32	
	Public Declare Function BTI429_FilterAddr Lib "BTI429.DLL" Alias "_BTI429_FilterAddr@16" (ByVal labelval As Int32,ByVal sdival As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_FilterCreate Lib "BTI429.DLL" Alias "_BTI429_FilterCreate@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_FilterFill Lib "BTI429.DLL" Alias "_BTI429_FilterFill@12" (ByVal msgaddr As UInt32,ByVal basevaladdr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_FldGetParBit Lib "BTI429.DLL" Alias "_BTI429_FldGetParBit@4" (ByVal msgval As UInt32) As UInt16	
	Public Declare Function BTI429_FldPutParBit Lib "BTI429.DLL" Alias "_BTI429_FldPutParBit@4" (ByVal msgval As UInt32) As UInt32	
	Public Declare Sub BTI429_GetChanCount Lib "BTI429.DLL" Alias "_BTI429_GetChanCount@12" (ByRef rcvcount As Int32,ByRef xmtcount As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_IsChan Lib "BTI429.DLL" Alias "_BTI429_IsChan@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_IsRcvChan Lib "BTI429.DLL" Alias "_BTI429_IsRcvChan@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_IsXmtChan Lib "BTI429.DLL" Alias "_BTI429_IsXmtChan@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_LabelReverse Lib "BTI429.DLL" Alias "_BTI429_LabelReverse@4" (ByVal msgval As UInt32) As UInt32	
	Public Declare Function BTI429_ListAddr Lib "BTI429.DLL" Alias "_BTI429_ListAddr@12" (ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListAddrEx Lib "BTI429.DLL" Alias "_BTI429_ListAddrEx@16" (ByVal index As Int32,ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListAdvance Lib "BTI429.DLL" Alias "_BTI429_ListAdvance@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListClear Lib "BTI429.DLL" Alias "_BTI429_ListClear@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListConfig Lib "BTI429.DLL" Alias "_BTI429_ListConfig@12" (ByVal configval As UInt32,ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListConfigEx Lib "BTI429.DLL" Alias "_BTI429_ListConfigEx@12" (ByVal configval As UInt32,ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListDataBlkRd Lib "BTI429.DLL" Alias "_BTI429_ListDataBlkRd@16" (ByRef dataptr As UInt32,ByRef datacountptr As UInt16,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListDataBlkWr Lib "BTI429.DLL" Alias "_BTI429_ListDataBlkWr@16" (ByRef dataptr As UInt32,ByVal datacount As UInt16,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListDataRdEx Lib "BTI429.DLL" Alias "_BTI429_ListDataRdEx@12" (ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI429_ListDataWrEx Lib "BTI429.DLL" Alias "_BTI429_ListDataWrEx@16" (ByVal value As UInt32,ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_ListInit Lib "BTI429.DLL" Alias "_BTI429_ListInit@12" (ByVal listaddr As UInt32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_ListNextRd Lib "BTI429.DLL" Alias "_BTI429_ListNextRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_ListNextWr Lib "BTI429.DLL" Alias "_BTI429_ListNextWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI429_ListPostRd Lib "BTI429.DLL" Alias "_BTI429_ListPostRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_ListPostWr Lib "BTI429.DLL" Alias "_BTI429_ListPostWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_ListPreRd Lib "BTI429.DLL" Alias "_BTI429_ListPreRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI429_ListPreWr Lib "BTI429.DLL" Alias "_BTI429_ListPreWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTI429_MsgActivityRd Lib "BTI429.DLL" Alias "_BTI429_MsgActivityRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_MsgActivityWr Lib "BTI429.DLL" Alias "_BTI429_MsgActivityWr@12" (ByVal value As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_MsgCheck Lib "BTI429.DLL" Alias "_BTI429_MsgCheck@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI429_MsgCommRd Lib "BTI429.DLL" Alias "_BTI429_MsgCommRd@12" (ByRef msgfields As MSGFIELDS429,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgCommWr Lib "BTI429.DLL" Alias "_BTI429_MsgCommWr@12" (ByRef msgfields As MSGFIELDS429,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_MsgConfig Lib "BTI429.DLL" Alias "_BTI429_MsgConfig@12" (ByVal configval As UInt32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_MsgOptRd Lib "BTI429.DLL" Alias "_BTI429_MsgOptRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI429_MsgOptWr Lib "BTI429.DLL" Alias "_BTI429_MsgOptWr@12" (ByVal msgopt As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI429_MsgReset Lib "BTI429.DLL" Alias "_BTI429_MsgReset@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI429_SchedAdvance Lib "BTI429.DLL" Alias "_BTI429_SchedAdvance@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_SchedAgain Lib "BTI429.DLL" Alias "_BTI429_SchedAgain@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBranchEx Lib "BTI429.DLL" Alias "_BTI429_SchedBranchEx@20" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBuildEx Lib "BTI429.DLL" Alias "_BTI429_SchedBuildEx@28" (ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef minperiod As Int32,ByRef maxperiod As Int32,ByVal speed As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBuildExx Lib "BTI429.DLL" Alias "_BTI429_SchedBuildExx@40" (ByVal basevalmsgnum As Int32,ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef minperiod As Int32,ByRef maxperiod As Int32,ByVal speed As Int32,ByRef buf As UInt32,ByVal bufsize As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedBuildExxx Lib "BTI429.DLL" Alias "_BTI429_SchedBuildExxx@44" (ByVal basevalmsgnum As Int32,ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef minperiod As Int32,ByRef maxperiod As Int32,ByVal speed As Int32,ByRef buf As UInt32,ByVal bufsize As UInt32,ByVal channum As Int32,ByVal debugval As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedCalc Lib "BTI429.DLL" Alias "_BTI429_SchedCalc@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_SchedCallEx Lib "BTI429.DLL" Alias "_BTI429_SchedCallEx@20" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedCheck Lib "BTI429.DLL" Alias "_BTI429_SchedCheck@12" (ByRef minperiod As Int32,ByRef maxperiod As Int32,ByRef infoptr As UInt32) As Int32	
	Public Declare Sub BTI429_SchedCheckEnd Lib "BTI429.DLL" Alias "_BTI429_SchedCheckEnd@0" ()	
	Public Declare Sub BTI429_SchedCheckMiddle Lib "BTI429.DLL" Alias "_BTI429_SchedCheckMiddle@16" (ByVal msgnum As UInt32,ByVal minlen As UInt32,ByVal midlen As UInt32,ByVal maxlen As UInt32)	
	Public Declare Sub BTI429_SchedCheckReal Lib "BTI429.DLL" Alias "_BTI429_SchedCheckReal@16" (ByVal msgnum As UInt32,ByVal minlen As UInt32,ByVal midlen As UInt32,ByVal maxlen As UInt32)	
	Public Declare Sub BTI429_SchedCheckStart Lib "BTI429.DLL" Alias "_BTI429_SchedCheckStart@0" ()	
	Public Declare Function BTI429_SchedConflicts Lib "BTI429.DLL" Alias "_BTI429_SchedConflicts@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_SchedDivide Lib "BTI429.DLL" Alias "_BTI429_SchedDivide@4" (ByRef infoptr As UInt32) As Int32	
	Public Declare Function BTI429_SchedFix Lib "BTI429.DLL" Alias "_BTI429_SchedFix@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Sub BTI429_SchedFixEnd Lib "BTI429.DLL" Alias "_BTI429_SchedFixEnd@0" ()	
	Public Declare Sub BTI429_SchedFixMiddle Lib "BTI429.DLL" Alias "_BTI429_SchedFixMiddle@4" (ByVal conflicts As UInt32)	
	Public Declare Sub BTI429_SchedFixStart Lib "BTI429.DLL" Alias "_BTI429_SchedFixStart@0" ()	
	Public Declare Sub BTI429_SchedHook Lib "BTI429.DLL" Alias "_BTI429_SchedHook@8" (ByVal index As Int32,ByRef ptr As UInt32)	
	Public Declare Function BTI429_SchedInsert Lib "BTI429.DLL" Alias "_BTI429_SchedInsert@28" (ByVal eventvals As UInt32,ByVal index As UInt32,ByVal msgnum As UInt32,ByRef msgaddr As UInt32,ByVal gapval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedInsertEnd Lib "BTI429.DLL" Alias "_BTI429_SchedInsertEnd@12" (ByVal eventvals As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedInsertStart Lib "BTI429.DLL" Alias "_BTI429_SchedInsertStart@12" (ByVal eventvals As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_SchedLayout Lib "BTI429.DLL" Alias "_BTI429_SchedLayout@4" (ByRef infoptr As UInt32)	
	Public Declare Function BTI429_SchedLogEx Lib "BTI429.DLL" Alias "_BTI429_SchedLogEx@20" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal tagval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedMaxval Lib "BTI429.DLL" Alias "_BTI429_SchedMaxval@8" (ByRef arrayval As UInt32,ByVal arrayvalcount As UInt32) As UInt32	
	Public Declare Function BTI429_SchedMinval Lib "BTI429.DLL" Alias "_BTI429_SchedMinval@8" (ByRef arrayval As UInt32,ByVal arrayvalcount As UInt32) As UInt32	
	Public Declare Function BTI429_SchedNop Lib "BTI429.DLL" Alias "_BTI429_SchedNop@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedParse Lib "BTI429.DLL" Alias "_BTI429_SchedParse@20" (ByVal basevalmsgnum As Int32,ByRef msgaddr As UInt32,ByVal channum As Int32,ByRef infoptr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI429_SchedPrint Lib "BTI429.DLL" Alias "" (ParamArray list() As string)	
	Public Declare Function BTI429_SchedPulse0 Lib "BTI429.DLL" Alias "_BTI429_SchedPulse0@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedPulse1 Lib "BTI429.DLL" Alias "_BTI429_SchedPulse1@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedReset Lib "BTI429.DLL" Alias "_BTI429_SchedReset@4" (ByRef infoptr As UInt32) As Int32	
	Public Declare Function BTI429_SchedRotate Lib "BTI429.DLL" Alias "_BTI429_SchedRotate@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_SchedShift Lib "BTI429.DLL" Alias "_BTI429_SchedShift@12" (ByVal msgnum As Int32,ByVal value As Int32,ByRef infoptr As UInt32) As Int32	
	Public Declare Function BTI429_SchedSlide Lib "BTI429.DLL" Alias "_BTI429_SchedSlide@4" (ByRef infoptr As UInt32) As Int32	
	Public Declare Sub BTI429_SchedSlideEnd Lib "BTI429.DLL" Alias "_BTI429_SchedSlideEnd@0" ()	
	Public Declare Sub BTI429_SchedSlideMiddle Lib "BTI429.DLL" Alias "_BTI429_SchedSlideMiddle@12" (ByVal index As UInt32,ByVal count As UInt32,ByVal conflicts As UInt32)	
	Public Declare Sub BTI429_SchedSlideStart Lib "BTI429.DLL" Alias "_BTI429_SchedSlideStart@4" (ByVal factor As UInt32)	
	Public Declare Sub BTI429_SchedSort Lib "BTI429.DLL" Alias "_BTI429_SchedSort@4" (ByRef infoptr As UInt32)	
	Public Declare Function BTI429_SchedToBit Lib "BTI429.DLL" Alias "_BTI429_SchedToBit@8" (ByVal value As UInt32,ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_SchedToMsec Lib "BTI429.DLL" Alias "_BTI429_SchedToMsec@8" (ByVal value As UInt32,ByRef infoptr As UInt32) As UInt32	
	Public Declare Sub BTI429_SchedUnsort Lib "BTI429.DLL" Alias "_BTI429_SchedUnsort@4" (ByRef infoptr As UInt32)	
	Public Declare Function BTI429_SchedUser Lib "BTI429.DLL" Alias "_BTI429_SchedUser@12" (ByVal useraddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_SchedWalk Lib "BTI429.DLL" Alias "_BTI429_SchedWalk@4" (ByRef infoptr As UInt32) As UInt32	
	Public Declare Function BTI429_TestProtocol Lib "BTI429.DLL" Alias "_BTI429_TestProtocol@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI429_Transpose12 Lib "BTI429.DLL" Alias "_BTI429_Transpose12@4" (ByVal val As UInt16) As UInt16	

	'/**
	'*
	'*  Channel number constants
	'*
	'**/

	Public Const CH0 As UInt16 =  &H0000           '//Channel 0
	Public Const CH1 As UInt16 =  &H0001           '//Channel 1
	Public Const CH2 As UInt16 =  &H0002           '//Channel 2
	Public Const CH3 As UInt16 =  &H0003           '//Channel 3
	Public Const CH4 As UInt16 =  &H0004           '//Channel 4
	Public Const CH5 As UInt16 =  &H0005           '//Channel 5
	Public Const CH6 As UInt16 =  &H0006           '//Channel 6
	Public Const CH7 As UInt16 =  &H0007           '//Channel 7
	Public Const CH8 As UInt16 =  &H0008           '//Channel 8
	Public Const CH9 As UInt16 =  &H0009           '//Channel 9
	Public Const CH10 As UInt16 = &H000A           '//Channel 10
	Public Const CH11 As UInt16 = &H000B           '//Channel 11
	Public Const CH12 As UInt16 = &H000C           '//Channel 12
	Public Const CH13 As UInt16 = &H000D           '//Channel 13
	Public Const CH14 As UInt16 = &H000E           '//Channel 14
	Public Const CH15 As UInt16 = &H000F           '//Channel 15
	Public Const CH16 As UInt16 = &H0010           '//Channel 16
	Public Const CH17 As UInt16 = &H0011           '//Channel 17
	Public Const CH18 As UInt16 = &H0012           '//Channel 18
	Public Const CH19 As UInt16 = &H0013           '//Channel 19
	Public Const CH20 As UInt16 = &H0014           '//Channel 20
	Public Const CH21 As UInt16 = &H0015           '//Channel 21
	Public Const CH22 As UInt16 = &H0016           '//Channel 22
	Public Const CH23 As UInt16 = &H0017           '//Channel 23
	Public Const CH24 As UInt16 = &H0018           '//Channel 24
	Public Const CH25 As UInt16 = &H0019           '//Channel 25
	Public Const CH26 As UInt16 = &H001A           '//Channel 26
	Public Const CH27 As UInt16 = &H001B           '//Channel 27
	Public Const CH28 As UInt16 = &H001C           '//Channel 28
	Public Const CH29 As UInt16 = &H001D           '//Channel 29
	Public Const CH30 As UInt16 = &H001E           '//Channel 30
	Public Const CH31 As UInt16 = &H001F           '//Channel 31

	'/**
	'*
	'*  SDI selection constants
	'*
	'**/

	Public Const SDI00 As UInt32 = &H0001	'//Enable SDI00
	Public Const SDI01 As UInt32 = &H0002	'//Enable SDI01
	Public Const SDI10 As UInt32 = &H0004	'//Enable SDI10
	Public Const SDI11 As UInt32 = &H0008	'//Enable SDI11
	Public Const SDIALL As UInt32 = &H000F	'//Enable all SDIs

	'/**
	'*
	'*  Channel configuration options
	'*
	'**/

	Public Const CHCFG429_DEFAULT As UInt32 = &H00000000	'//Select all default settings (XMT & RCV) (default)
	Public Const CHCFG429_HIGHSPEED As UInt32 = &H00000001	'//Select high speed (XMT & RCV)
	Public Const CHCFG429_AUTOSPEED As UInt32 = &H00000002	'//Select auto speed detection (RCV)
	Public Const CHCFG429_LOWSPEED As UInt32 = &H00000000	'//Select low speed (XMT & RCV) (default)
	Public Const CHCFG429_SELFTEST As UInt32 = &H00000004	'//Enable internal wraparound (XMT & RCV)
	Public Const CHCFG429_SELFTESTOFF As UInt32 = &H00000000	'//Disable internal wraparound (XMT & RCV) (default)
	Public Const CHCFG429_SYNC As UInt32 = &H00000008	'//Sync Enable (XMT & RCV)
	Public Const CHCFG429_SYNCOFF As UInt32 = &H00000000	'//Disable sync output (XMT & RCV) (default)
	Public Const CHCFG429_PARODD As UInt32 = &H00000000	'//Parity odd (XMT & RCV) (default)
	Public Const CHCFG429_PAREVEN As UInt32 = &H00000010	'//Parity even (XMT & RCV)
	Public Const CHCFG429_PARDATA As UInt32 = &H00000020	'//Parity bit as data (XMT & RCV)
	Public Const CHCFG429_ACTIVE As UInt32 = &H00000000	'//Enable ehannel activity (XMT & RCV) (default)
	Public Const CHCFG429_INACTIVE As UInt32 = &H00000040	'//Disable channel activity (XMT & RCV)
	Public Const CHCFG429_EXTTRIG As UInt32 = &H00000080	'//Enable external trigger for all messages (XMT)
	Public Const CHCFG429_EXTOFF As UInt32 = &H00000000	'//External trigger is enabled on message level (XMT) (default)
	Public Const CHCFG429_PARERR As UInt32 = &H00000100	'//Enable parity error for all messages (XMT)
	Public Const CHCFG429_NOERR As UInt32 = &H00000000	'//Errors are enabled on message level (XMT) (default)
	Public Const CHCFG429_HIT As UInt32 = &H00000200	'//Hit counter is enabled for all messages
	Public Const CHCFG429_NOHIT As UInt32 = &H00000000	'//Hit counter is enabled on message level (default)
	Public Const CHCFG429_TIMETAG As UInt32 = &H00000400	'//Enable time-tag for all message records
	Public Const CHCFG429_TIMETAGOFF As UInt32 = &H00000000	'//Time-tag is enabled on message level (default)
	Public Const CHCFG429_ELAPSE As UInt32 = &H00000800	'//Enable elapse time for all messages
	Public Const CHCFG429_ELAPSEOFF As UInt32 = &H00000000	'//Elapse time is enabled on message level (default)
	Public Const CHCFG429_MAX As UInt32 = &H00001000	'//Enable max repetition rate monitoring for all messages
	Public Const CHCFG429_MIN As UInt32 = &H00002000	'//Enable min repetition rate monitoring for all messages
	Public Const CHCFG429_MAXMIN As UInt32 = &H00003000	'//Enable max and min repetition rate monitoring for all messages
	Public Const CHCFG429_MAXMINOFF As UInt32 = &H00000000	'//Repetition rate monitoring is enabled on message level (default)
	Public Const CHCFG429_SEQALL As UInt32 = &H00080000	'//Record entire channel in sequential record
	Public Const CHCFG429_SEQSEL As UInt32 = &H00000000	'//Sequential record recording is enabled at message level (default)
	Public Const CHCFG429_LOOPMAX As UInt32 = &H00100000	'//Enable schedule maximum loop count
	Public Const CHCFG429_NOLOOPMAX As UInt32 = &H00000000	'//Disable schedule maximum loop count (default)
	Public Const CHCFG429_LOGHALT As UInt32 = &H00200000	'//Enable event log on schedule halt
	Public Const CHCFG429_NOLOGHALT As UInt32 = &H00000000	'//No event log on schedule halt (default)
	Public Const CHCFG429_LOGPAUSE As UInt32 = &H00400000	'//Enable event log on schedule pause
	Public Const CHCFG429_NOLOGPAUSE As UInt32 = &H00000000	'//No event log on schedule pause (default)
	Public Const CHCFG429_LOGERR As UInt32 = &H00800000	'//Enable event log on decoder errors.
	Public Const CHCFG429_NOLOGERR As UInt32 = &H00000000	'//No event log on decoder errors (default)
	Public Const CHCFG429_PAUSE As UInt32 = &H01000000	'//Mark channel as paused
	Public Const CHCFG429_UNPAUSE As UInt32 = &H00000000	'//Mark channel as unpaused (default)

	'/**
	'*
	'*  Message configuration options
	'*
	'**/

	Public Const MSGCRT429_DEFAULT As UInt32 = &H00000000	'//Default settings
	Public Const MSGCRT429_NOSEQ As UInt32 = &H00000000	'//Message will not be recorded in sequential record (default)
	Public Const MSGCRT429_SEQ As UInt32 = &H00000001	'//Message will be recorded in sequential record
	Public Const MSGCRT429_NOLOG As UInt32 = &H00000000	'//Message will not generate event log (default)
	Public Const MSGCRT429_LOG As UInt32 = &H00000002	'//Message will generate event log
	Public Const MSGCRT429_NOSKIP As UInt32 = &H00000000	'//Message will not be skipped (default)
	Public Const MSGCRT429_SKIP As UInt32 = &H00000008	'//Message will be skipped
	Public Const MSGCRT429_NOTIMETAG As UInt32 = &H00000000	'//Message will not record time-tag (default)
	Public Const MSGCRT429_TIMETAG As UInt32 = &H00000010	'//Message will record time-tag
	Public Const MSGCRT429_NOELAPSE As UInt32 = &H00000000	'//Message will not record elapse time (default)
	Public Const MSGCRT429_ELAPSE As UInt32 = &H00000020	'//Message will record elapse time
	Public Const MSGCRT429_NOMAXMIN As UInt32 = &H00000000	'//Message will not record min/max time (default)
	Public Const MSGCRT429_MAX As UInt32 = &H00000040	'//Message will record max time
	Public Const MSGCRT429_MIN As UInt32 = &H00000080	'//Message will record min time
	Public Const MSGCRT429_MAXMIN As UInt32 = &H000000C0	'//Message will record min/max time
	Public Const MSGCRT429_NOSYNC As UInt32 = &H00000000	'//No sync will be generated for message (default)
	Public Const MSGCRT429_SYNC As UInt32 = &H00000100	'//Sync will be generated for message
	Public Const MSGCRT429_NOERR As UInt32 = &H00000000	'//No error will be generated for message (default)
	Public Const MSGCRT429_PARERR As UInt32 = &H00000200	'//Parity error will be generated for message
	Public Const MSGCRT429_NOHIT As UInt32 = &H00000000	'//Message will not record hit count (default)
	Public Const MSGCRT429_HIT As UInt32 = &H00000400	'//Message will record hit count
	Public Const MSGCRT429_NOEXTRIG As UInt32 = &H00000000	'//Message will not be externally triggered (default)
	Public Const MSGCRT429_EXTRIG As UInt32 = &H00001000	'//Message will be externally triggered
	Public Const MSGCRT429_WIPE As UInt32 = &H00000000	'//Enables message clear (default)
	Public Const MSGCRT429_NOWIPE As UInt32 = 2147483648	'//Disables message clear
	Public Const MSGCRT429_WIPE0 As UInt32 = &H00000000	'//Initialize data with zeros (default)
	Public Const MSGCRT429_WIPE1 As UInt32 = &H40000000	'//Initialize data with ones

	'/**
	'*
	'*  List buffer options
	'*
	'**/

	Public Const LISTCRT429_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const LISTCRT429_FIFO As UInt32 = &H00000000	'//Enable FIFO mode (default)
	Public Const LISTCRT429_PINGPONG As UInt32 = &H00000001	'//Enable ping-pong mode
	Public Const LISTCRT429_CIRCULAR As UInt32 = &H00000002	'//Enable circular mode
	Public Const LISTCRT429_RCV As UInt32 = &H00000010	'//User will read from list buffer
	Public Const LISTCRT429_XMT As UInt32 = &H00000020	'//User will write to list buffer
	Public Const LISTCRT429_ASYNC As UInt32 = &H00000040	'//Asynchronous mode
	Public Const LISTCRT429_NOLOG As UInt32 = &H00000000	'//Do not generate event log when list buffer empty/full (default)
	Public Const LISTCRT429_LOG As UInt32 = &H00000100	'//Generate event log when list buffer empty/full

	'/**
	'*
	'*  Parametric configuration options
	'*
	'**/

	Public Const PARAMCFG429_DEFAULT As UInt32 = &H00000000	'//Select all default settings (default)
	Public Const PARAMCFG429_AMPLON As UInt32 = &H00000000	'//Enables parametric amplitude control (default)
	Public Const PARAMCFG429_AMPLOFF As UInt32 = &H00000001	'//Disables parametric amplitude control
	Public Const PARAMCFG429_BITRATEON As UInt32 = &H00000000	'//Enables parametric bit rate contorl (default)
	Public Const PARAMCFG429_BITRATEOFF As UInt32 = &H00000002	'//Disables parametric bit rate contorl

	'/**
	'*
	'*  Scheduling conditions.
	'*
	'**/

	Public Const COND429_ALWAYS As UInt32 = &H00000000	'//Unconditional
	Public Const COND429_DIO1ACT As UInt32 = &H00000001	'//Condition on digital I/O #1 active
	Public Const COND429_DIO1NACT As UInt32 = &H00000002	'//Condition on digital I/O #1 not active
	Public Const COND429_DIO2ACT As UInt32 = &H00000004	'//Condition on digital I/O #2 active
	Public Const COND429_DIO2NACT As UInt32 = &H00000008	'//Condition on digital I/O #2 not active
	Public Const COND429_DIO3ACT As UInt32 = &H00000010	'//Condition on digital I/O #3 active
	Public Const COND429_DIO3NACT As UInt32 = &H00000020	'//Condition on digital I/O #3 not active
	Public Const COND429_DIO4ACT As UInt32 = &H00000040	'//Condition on digital I/O #4 active
	Public Const COND429_DIO4NACT As UInt32 = &H00000080	'//Condition on digital I/O #4 not active
	Public Const COND429_DIO5ACT As UInt32 = &H00000100	'//Condition on digital I/O #5 active
	Public Const COND429_DIO5NACT As UInt32 = &H00000200	'//Condition on digital I/O #5 not active
	Public Const COND429_DIO6ACT As UInt32 = &H00000400	'//Condition on digital I/O #6 active
	Public Const COND429_DIO6NACT As UInt32 = &H00000800	'//Condition on digital I/O #6 not active
	Public Const COND429_DIO7ACT As UInt32 = &H00001000	'//Condition on digital I/O #7 active
	Public Const COND429_DIO7NACT As UInt32 = &H00002000	'//Condition on digital I/O #7 not active
	Public Const COND429_DIO8ACT As UInt32 = &H00004000	'//Condition on digital I/O #8 active
	Public Const COND429_DIO8NACT As UInt32 = &H00008000	'//Condition on digital I/O #8 not active

	'/**
	'*
	'*  Bit fields of the message activity flag.
	'*
	'**/

	Public Const MSGACT429_CHMASK As UInt32 = &HFF00	'//Channel number mask value
	Public Const MSGACT429_CHSHIFT As UInt32 = &H0008	'//Channel number shift value
	Public Const MSGACT429_SPD As UInt32 = &H0080	'//Bus speed
	Public Const MSGACT429_ERR As UInt32 = &H0040	'//Error bit
	Public Const MSGACT429_GAP As UInt32 = &H0020	'//Gap error bit
	Public Const MSGACT429_PAR As UInt32 = &H0010	'//Parity error bit
	Public Const MSGACT429_LONG As UInt32 = &H0008	'//Long word error bit
	Public Const MSGACT429_BIT As UInt32 = &H0004	'//Bit time error bit
	Public Const MSGACT429_TO As UInt32 = &H0002	'//Time out error bit
	Public Const MSGACT429_HIT As UInt32 = &H0001	'//Always set

	'/**
	'*
	'*  Channel info fields.
	'*
	'**/

	Public Const INFO429_PARAM As UInt32 = &H0001	'//Channel supports parametric control

End Module
