Imports System
Imports System.Runtime.InteropServices

Module BTI1553VB

	'/**
	'*
	'*  BTI1553 WIN32 DRIVER  Version 1.10.1  (03/02/2010)
	'*  Copyright (c) 2001-2010
	'*  Ballard Technology, Inc.
	'*  www.ballardtech.com
	'*  support@ballardtech.com
	'*  ALL RIGHTS RESERVED
	'*
    '*  NAME:   BTI1553NET.VB -- 32-bit VB.NET
	'*                       BTI1553 Driver Include Header File.
	'*
	'**/

	'/**
	'*
	'*  Structs used by the BTI1553 Driver.
	'*
	'**/

    <StructLayout(LayoutKind.Sequential)> Public Structure XMITFIELDS1553
        Public ctrlflags As UInt32  '//User writes message configuration optionvals
        Public flag1 As UInt16  '//Card writes message flag 1
        Public flag2 As UInt16  '//Card writes message flag 2
        Public errflags As UInt16   '//Card writes errorval flags
        Public actflags As UInt16   '//Card writes activity flags
        Public resptime1 As UInt16  '//Card writes response time 1
        Public resptime2 As UInt16  '//Card writes response time 2
        Public datacount As UInt16  '//Card writes data count
        Public extflag As UInt16    '//Driver writes external flags
        Public timetag As UInt32    '//Card writes time tag
        Public elapsetime As UInt32 '//Card writes elapsed time
        Public preaddr As UInt32    '//Driver writes pre-proc address
        Public postaddr As UInt32   '//Driver writes post-proc address
        Public timetagh As UInt32   '//Card writes extended timetag
        Public resv18 As UInt16 '//Reserved field
        Public resv19 As UInt16 '//Reserved field
        Public cwd1 As UInt16   '//User writes command word 1
        Public cwd2 As UInt16   '//User writes command word 2
        Public swd1 As UInt16   '//Card writes status word 1
        Public swd2 As UInt16   '//Card writes status word 2
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=32)> Public data() As UInt16    '//User writes data words 
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=8)> Public extra() As UInt16    '//User writes extra words 
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure MSGFIELDS1553
        Public msgflag As UInt16    '//Driver writes message flags
        Public msgopt As UInt16 '//Driver writes message optionvals
        Public msgerr As UInt16 '//Card writes message errorvals
        Public msgact As UInt16 '//Card writes message activity
        Public resptime1 As UInt16  '//Card writes response time 1
        Public resptime2 As UInt16  '//Card writes response time 2
        Public datacount As UInt16  '//Card writes data count
        Public extflag As UInt16    '//Driver writes external flags
        Public timetag_hitcount As UInt32   '//Card writes time tag - '//Card writes hit count
        Public elapsetime_mintime_maxtime As UInt32 '//Card writes elapsed time - '//Card writes min time - '//Card writes max time
        Public preaddr As UInt32    '//Driver writes pre-proc address
        Public postaddr As UInt32   '//Driver writes post-proc address
        Public timetagh As UInt32   '//Card writes extended timetag
        Public resv18 As UInt16 '//Reserved field
        Public resv19 As UInt16 '//Reserved field
        Public cwd1 As UInt16   '//Card/User writes command word 1 (R/T)
        Public cwd2 As UInt16   '//Card/User writes command word 2 (R/T)
        Public swd1 As UInt16   '//Card writes status word 1
        Public swd2 As UInt16   '//Card writes status word 2
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=32)> Public data() As UInt16    '//User/Card writes data words (R/T) 
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=8)> Public extra() As UInt16    '//User/Card writes extra words (R/T) 
    End Structure


	'/**
	'*
	'*  BTI1553 Driver functions.
	'*
	'**/

	Public Declare Function BTI1553_BCConfig Lib "BTI1553.DLL" Alias "_BTI1553_BCConfig@12" (ByVal configval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_BCConfigEx@16" (ByVal configval As UInt32,ByVal count As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCConfigMsg Lib "BTI1553.DLL" Alias "_BTI1553_BCConfigMsg@12" (ByVal configval As UInt32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_BCCreateList Lib "BTI1553.DLL" Alias "_BTI1553_BCCreateList@28" (ByVal listconfigval As UInt32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal cwd1 As UInt16,ByVal cwd2 As UInt16,ByRef data As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_BCCreateMsg Lib "BTI1553.DLL" Alias "_BTI1553_BCCreateMsg@20" (ByVal configval As UInt32,ByVal cwd1 As UInt16,ByVal cwd2 As UInt16,ByRef data As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_BCPause Lib "BTI1553.DLL" Alias "_BTI1553_BCPause@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_BCPauseCheck Lib "BTI1553.DLL" Alias "_BTI1553_BCPauseCheck@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_BCResume Lib "BTI1553.DLL" Alias "_BTI1553_BCResume@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_BCSchedAgain Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedAgain@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedBranch Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedBranch@16" (ByVal condition As UInt32,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedBranchUpdate Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedBranchUpdate@16" (ByVal destindex As Int32,ByVal opcodeindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedBuild Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedBuild@20" (ByVal nummsgs As UInt16,ByRef msgaddr As UInt32,ByRef freq As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedCall Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedCall@16" (ByVal condition As UInt32,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedCallUpdate Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedCallUpdate@16" (ByVal destindex As Int32,ByVal opcodeindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedEntry Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedEntry@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedFrame Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedFrame@12" (ByVal timeval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedFrameEnd Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedFrameEnd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedFrameStart Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedFrameStart@12" (ByVal timeval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedGap Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedGap@12" (ByVal gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedHalt Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedHalt@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedLog Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedLog@16" (ByVal condition As UInt32,ByVal tagval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedMsg Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedMsg@12" (ByVal msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedPause Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedPause@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedPulse Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedPulse@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedPulse0 Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedPulse0@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedPulse1 Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedPulse1@12" (ByVal dionum As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedRestart Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedRestart@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedRetry Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedRetry@16" (ByVal condition As UInt32,ByVal retries As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedReturn Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedReturn@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSetDefaultGap Lib "BTI1553.DLL" Alias "_BTI1553_BCSetDefaultGap@12" (ByVal gapval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSetTimeout Lib "BTI1553.DLL" Alias "_BTI1553_BCSetTimeout@12" (ByVal timeoutval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSyncDefine Lib "BTI1553.DLL" Alias "_BTI1553_BCSyncDefine@20" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTransmitMsg Lib "BTI1553.DLL" Alias "_BTI1553_BCTransmitMsg@12" (ByRef xmitfields As XMITFIELDS1553,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTriggerDefine Lib "BTI1553.DLL" Alias "_BTI1553_BCTriggerDefine@24" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal trigval As UInt16,ByVal pinpolarity As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_ChGetCount Lib "BTI1553.DLL" Alias "_BTI1553_ChGetCount@20" (ByRef a_count As Int32,ByRef b4_count As Int32,ByRef b32_count As Int32,ByRef c_count As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_ChGetInfo Lib "BTI1553.DLL" Alias "_BTI1553_ChGetInfo@12" (ByVal infotype As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ChIs1553 Lib "BTI1553.DLL" Alias "_BTI1553_ChIs1553@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsA Lib "BTI1553.DLL" Alias "_BTI1553_ChIsA@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsB32 Lib "BTI1553.DLL" Alias "_BTI1553_ChIsB32@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
    Public Declare Function BTI1553_ChIsB4 Lib "BTI1553.DLL" Alias "_BTI1553_ChIsB4@8" (ByVal channum As Int32, ByVal handleval As UInt32) As Int32
    Public Declare Function BTI1553_ChIsBM Lib "BTI1553.DLL" Alias "_BTI1553_ChIsBM@8" (ByVal channum As Int32, ByVal handleval As UInt32) As Int32
    Public Declare Function BTI1553_ChIsC Lib "BTI1553.DLL" Alias "_BTI1553_ChIsC@8" (ByVal channum As Int32, ByVal handleval As UInt32) As Int32
	Public Declare Function BTI1553_ChIsD Lib "BTI1553.DLL" Alias "_BTI1553_ChIsD@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsM Lib "BTI1553.DLL" Alias "_BTI1553_ChIsM@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsS Lib "BTI1553.DLL" Alias "_BTI1553_ChIsS@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsX Lib "BTI1553.DLL" Alias "_BTI1553_ChIsX@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChStart Lib "BTI1553.DLL" Alias "_BTI1553_ChStart@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChStop Lib "BTI1553.DLL" Alias "_BTI1553_ChStop@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdMaxLoopRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdMaxLoopRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_CmdMaxLoopWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdMaxLoopWr@12" (ByVal countval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdShotRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdShotRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdShotWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdShotWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdSkipRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdSkipRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdSkipWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdSkipWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdStepRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdStepRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdStepWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdStepWr@16" (ByVal value As Int32,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorCtrl Lib "BTI1553.DLL" Alias "_BTI1553_ErrorCtrl@12" (ByVal ctrlval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorDefine Lib "BTI1553.DLL" Alias "_BTI1553_ErrorDefine@28" (ByVal defineval As UInt32,ByVal errvalue As UInt16,ByVal countval As Int32,ByVal wordpos As UInt16,ByVal bitpos As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorSent Lib "BTI1553.DLL" Alias "_BTI1553_ErrorSent@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorTagBC Lib "BTI1553.DLL" Alias "_BTI1553_ErrorTagBC@16" (ByVal tagval As Int32,ByVal msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorTagRT Lib "BTI1553.DLL" Alias "_BTI1553_ErrorTagRT@28" (ByVal tagval As Int32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorTriggerDefine Lib "BTI1553.DLL" Alias "_BTI1553_ErrorTriggerDefine@24" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal trigval As UInt16,ByVal pinpolarity As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListBlockRd Lib "BTI1553.DLL" Alias "_BTI1553_ListBlockRd@12" (ByRef buf As UInt16,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListBlockWr Lib "BTI1553.DLL" Alias "_BTI1553_ListBlockWr@12" (ByRef buf As UInt16,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListDataRd Lib "BTI1553.DLL" Alias "_BTI1553_ListDataRd@16" (ByRef buf As UInt16,ByVal count As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListDataWr Lib "BTI1553.DLL" Alias "_BTI1553_ListDataWr@16" (ByRef buf As UInt16,ByVal count As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListMultiBlockRd Lib "BTI1553.DLL" Alias "_BTI1553_ListMultiBlockRd@16" (ByRef buf As UInt16,ByRef blkcountptr As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListMultiBlockWr Lib "BTI1553.DLL" Alias "_BTI1553_ListMultiBlockWr@16" (ByRef buf As UInt16,ByVal blkcount As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MonConfig Lib "BTI1553.DLL" Alias "_BTI1553_MonConfig@12" (ByVal configval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MonFilterSA Lib "BTI1553.DLL" Alias "_BTI1553_MonFilterSA@28" (ByVal taval As Int32,ByVal rcvsamask As UInt32,ByVal xmtsamask As UInt32,ByVal rcvmcmask As UInt32,ByVal xmtmcmask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MonFilterTA Lib "BTI1553.DLL" Alias "_BTI1553_MonFilterTA@12" (ByVal tamask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MsgBlockRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgBlockRd@12" (ByRef buf As MSGFIELDS1553,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgBlockWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgBlockWr@12" (ByRef buf As MSGFIELDS1553,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_MsgDataRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgDataRd@16" (ByRef buf As UInt16,ByVal count As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_MsgDataWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgDataWr@16" (ByRef buf As UInt16,ByVal count As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgFieldRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgFieldRd@12" (ByVal fieldtype As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgFieldWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgFieldWr@16" (ByVal fieldval As UInt32,ByVal fieldtype As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_MsgGroupDataRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgGroupDataRd@16" (ByVal nummsgs As Int32,ByVal databufs(,) As UInt16,ByRef msgaddrptr As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_MsgGroupDataWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgGroupDataWr@16" (ByVal nummsgs As Int32,ByVal databufs(,) As UInt16,ByRef msgaddrptr As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_MsgGroupRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgGroupRd@16" (ByVal nummsgs As Int32,ByRef msgflds As MSGFIELDS1553,ByRef msgaddrptr As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_MsgGroupWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgGroupWr@16" (ByVal nummsgs As Int32,ByRef msgflds As MSGFIELDS1553,ByRef msgaddrptr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgSkipRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgSkipRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_MsgSkipWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgSkipWr@12" (ByVal skip As Int32,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgSyncDefine Lib "BTI1553.DLL" Alias "_BTI1553_MsgSyncDefine@20" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MsgTriggerDefine Lib "BTI1553.DLL" Alias "_BTI1553_MsgTriggerDefine@24" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal trigval As UInt16,ByVal pinpolarity As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ParamAmplitudeConfig Lib "BTI1553.DLL" Alias "_BTI1553_ParamAmplitudeConfig@16" (ByVal configval As UInt32,ByVal dacval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ParamAmplitudeGet Lib "BTI1553.DLL" Alias "_BTI1553_ParamAmplitudeGet@12" (ByRef dacval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayConfig Lib "BTI1553.DLL" Alias "_BTI1553_PlayConfig@16" (ByVal configval As UInt32,ByVal tamask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayStatus Lib "BTI1553.DLL" Alias "_BTI1553_PlayStatus@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayWr Lib "BTI1553.DLL" Alias "_BTI1553_PlayWr@16" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_RTConfig Lib "BTI1553.DLL" Alias "_BTI1553_RTConfig@16" (ByVal configval As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTCreateList Lib "BTI1553.DLL" Alias "_BTI1553_RTCreateList@36" (ByVal listconfigval As UInt32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_RTCreateMsg Lib "BTI1553.DLL" Alias "_BTI1553_RTCreateMsg@28" (ByVal configval As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_RTGetMsg Lib "BTI1553.DLL" Alias "_BTI1553_RTGetMsg@24" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_RTReset Lib "BTI1553.DLL" Alias "_BTI1553_RTReset@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTResponseTimeSet Lib "BTI1553.DLL" Alias "_BTI1553_RTResponseTimeSet@16" (ByVal resptime As Int32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTSetMode Lib "BTI1553.DLL" Alias "_BTI1553_RTSetMode@16" (ByVal configval As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTSWDRd Lib "BTI1553.DLL" Alias "_BTI1553_RTSWDRd@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_RTSWDWr Lib "BTI1553.DLL" Alias "_BTI1553_RTSWDWr@16" (ByVal swdval As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTSyncDefine Lib "BTI1553.DLL" Alias "_BTI1553_RTSyncDefine@40" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal taval As Int32,ByVal rcvsamask As UInt32,ByVal xmtsamask As UInt32,ByVal rcvmcmask As UInt32,ByVal xmtmcmask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ValPackCWD Lib "BTI1553.DLL" Alias "_BTI1553_ValPackCWD@16" (ByVal TAval As Int32,ByVal TRflag As Int32,ByVal SAval As Int32,ByVal WCval As Int32) As UInt16	
	Public Declare Sub BTI1553_ValUnpackCWD Lib "BTI1553.DLL" Alias "_BTI1553_ValUnpackCWD@20" (ByVal CWDval As UInt16,ByRef TAval As Int32,ByRef TRflag As Int32,ByRef SAval As Int32,ByRef WCval As Int32)	

	'/**
	'*
	'*  Internal functions used by the BTI1553 Driver.
	'*
	'**/

	Public Declare Function BTI1553_BCCreateListEx Lib "BTI1553.DLL" Alias "_BTI1553_BCCreateListEx@32" (ByVal listconfigval As UInt32,ByVal skipval As Int32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal cwd1 As UInt16,ByVal cwd2 As UInt16,ByRef data As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_BCCreateListExx Lib "BTI1553.DLL" Alias "_BTI1553_BCCreateListExx@32" (ByVal listconfigval As UInt32,ByVal skipval As Int32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal cwd1 As UInt16,ByVal cwd2 As UInt16,ByRef data As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_BCGetMsg Lib "BTI1553.DLL" Alias "_BTI1553_BCGetMsg@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_BCIMGapRd Lib "BTI1553.DLL" Alias "_BTI1553_BCIMGapRd@12" (ByRef gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCIMGapWr Lib "BTI1553.DLL" Alias "_BTI1553_BCIMGapWr@12" (ByVal gapval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedBranchEx Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedBranchEx@28" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal condition3 As UInt16,ByVal opcode As UInt16,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedCallEx Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedCallEx@28" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal condition3 As UInt16,ByVal opcode As UInt16,ByVal destindex As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedLogEx Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedLogEx@28" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal condition3 As UInt16,ByVal opcode As UInt16,ByVal tagval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedNop Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedNop@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedRetryEx Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedRetryEx@28" (ByVal condition1 As UInt16,ByVal condition2 As UInt16,ByVal condition3 As UInt16,ByVal retryflag As UInt16,ByVal retries As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSchedUser Lib "BTI1553.DLL" Alias "_BTI1553_BCSchedUser@12" (ByVal useraddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCSetEntry Lib "BTI1553.DLL" Alias "_BTI1553_BCSetEntry@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTransmitMsgBlkEx Lib "BTI1553.DLL" Alias "_BTI1553_BCTransmitMsgBlkEx@20" (ByVal writeflag As Int32,ByVal count As Int32,ByRef xmitfields As XMITFIELDS1553,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTransmitMsgBlkInit Lib "BTI1553.DLL" Alias "_BTI1553_BCTransmitMsgBlkInit@12" (ByVal maxcount As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTransmitMsgBlkRd Lib "BTI1553.DLL" Alias "_BTI1553_BCTransmitMsgBlkRd@16" (ByVal count As Int32,ByRef xmitfields As XMITFIELDS1553,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BCTransmitMsgBlkWr Lib "BTI1553.DLL" Alias "_BTI1553_BCTransmitMsgBlkWr@16" (ByVal count As Int32,ByRef xmitfields As XMITFIELDS1553,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkAddr Lib "BTI1553.DLL" Alias "_BTI1553_BlkAddr@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_BlkOptRd Lib "BTI1553.DLL" Alias "_BTI1553_BlkOptRd@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_BlkOptWr Lib "BTI1553.DLL" Alias "_BTI1553_BlkOptWr@16" (ByVal rtopt As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkPtrRd Lib "BTI1553.DLL" Alias "_BTI1553_BlkPtrRd@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_BlkPtrWr Lib "BTI1553.DLL" Alias "_BTI1553_BlkPtrWr@16" (ByVal descaddr As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_BlkRd Lib "BTI1553.DLL" Alias "_BTI1553_BlkRd@16" (ByRef block As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkReset Lib "BTI1553.DLL" Alias "_BTI1553_BlkReset@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkSWDRd Lib "BTI1553.DLL" Alias "_BTI1553_BlkSWDRd@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_BlkSWDWr Lib "BTI1553.DLL" Alias "_BTI1553_BlkSWDWr@16" (ByVal swdval As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkWipe Lib "BTI1553.DLL" Alias "_BTI1553_BlkWipe@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_BlkWr Lib "BTI1553.DLL" Alias "_BTI1553_BlkWr@16" (ByRef block As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChConfig Lib "BTI1553.DLL" Alias "_BTI1553_ChConfig@20" (ByVal enableflag As Int32,ByVal typeval As Int32,ByVal taval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ChIsRunning Lib "BTI1553.DLL" Alias "_BTI1553_ChIsRunning@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdAddr Lib "BTI1553.DLL" Alias "_BTI1553_CmdAddr@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_CmdAlloc Lib "BTI1553.DLL" Alias "_BTI1553_CmdAlloc@8" (ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_CmdAllocEx Lib "BTI1553.DLL" Alias "_BTI1553_CmdAllocEx@12" (ByVal configval As UInt32,ByVal count As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_CmdBaseRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdBaseRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_CmdBaseWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdBaseWr@12" (ByVal addrval As UInt32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdClear Lib "BTI1553.DLL" Alias "_BTI1553_CmdClear@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdCountRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdCountRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_CmdCountWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdCountWr@12" (ByVal countval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdCtrlRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdCtrlRd@12" (ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_CmdCtrlWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdCtrlWr@16" (ByVal ctrlval As UInt16,ByVal index As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdCurrRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdCurrRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_CmdCurrWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdCurrWr@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_CmdInit Lib "BTI1553.DLL" Alias "_BTI1553_CmdInit@8" (ByVal opcode As UInt16,ByRef block As UInt16)	
	Public Declare Function BTI1553_CmdInsert Lib "BTI1553.DLL" Alias "_BTI1553_CmdInsert@12" (ByRef block As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_CmdRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdRd@12" (ByRef block As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_CmdRestart Lib "BTI1553.DLL" Alias "_BTI1553_CmdRestart@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_CmdStackClr Lib "BTI1553.DLL" Alias "_BTI1553_CmdStackClr@8" (ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdStartRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdStartRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_CmdStartWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdStartWr@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdTotalRd Lib "BTI1553.DLL" Alias "_BTI1553_CmdTotalRd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_CmdTotalWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdTotalWr@12" (ByVal countval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_CmdWr Lib "BTI1553.DLL" Alias "_BTI1553_CmdWr@12" (ByRef block As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_DescAddr Lib "BTI1553.DLL" Alias "_BTI1553_DescAddr@24" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DescAlloc Lib "BTI1553.DLL" Alias "_BTI1553_DescAlloc@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DescConfig Lib "BTI1553.DLL" Alias "_BTI1553_DescConfig@28" (ByVal configval As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_DescConfigAll Lib "BTI1553.DLL" Alias "_BTI1553_DescConfigAll@16" (ByVal configval As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_DescOptRd Lib "BTI1553.DLL" Alias "_BTI1553_DescOptRd@24" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_DescOptWr Lib "BTI1553.DLL" Alias "_BTI1553_DescOptWr@28" (ByVal descopt As UInt16,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_DescPtrRd Lib "BTI1553.DLL" Alias "_BTI1553_DescPtrRd@24" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DescPtrWr Lib "BTI1553.DLL" Alias "_BTI1553_DescPtrWr@28" (ByVal msgaddr As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DescRd Lib "BTI1553.DLL" Alias "_BTI1553_DescRd@28" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByRef desc As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DescWr Lib "BTI1553.DLL" Alias "_BTI1553_DescWr@28" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByRef desc As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_DllUsageCount Lib "BTI1553.DLL" Alias "_BTI1553_DllUsageCount@0" () As Int32	
	Public Declare Function BTI1553_ErrorIsTaggedBC Lib "BTI1553.DLL" Alias "_BTI1553_ErrorIsTaggedBC@12" (ByVal msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorIsTaggedRT Lib "BTI1553.DLL" Alias "_BTI1553_ErrorIsTaggedRT@24" (ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ErrorResponse Lib "BTI1553.DLL" Alias "_BTI1553_ErrorResponse@12" (ByVal responseval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_ErrorSync Lib "BTI1553.DLL" Alias "_BTI1553_ErrorSync@12" (ByVal value As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_ErrorTimeout Lib "BTI1553.DLL" Alias "_BTI1553_ErrorTimeout@12" (ByVal timeoutval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_HostComm Lib "BTI1553.DLL" Alias "_BTI1553_HostComm@8" (ByRef lpParam As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_IsChan Lib "BTI1553.DLL" Alias "_BTI1553_IsChan@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListAddr Lib "BTI1553.DLL" Alias "_BTI1553_ListAddr@12" (ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListAddrEx Lib "BTI1553.DLL" Alias "_BTI1553_ListAddrEx@16" (ByVal index As Int32,ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListBlockRdEx Lib "BTI1553.DLL" Alias "_BTI1553_ListBlockRdEx@16" (ByRef buf As UInt16,ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListBlockWrEx Lib "BTI1553.DLL" Alias "_BTI1553_ListBlockWrEx@16" (ByRef buf As UInt16,ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListClear Lib "BTI1553.DLL" Alias "_BTI1553_ListClear@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListConfig Lib "BTI1553.DLL" Alias "_BTI1553_ListConfig@16" (ByVal configval As UInt32,ByVal count As Int32,ByVal skipval As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_ListConfigEx@16" (ByVal configval As UInt32,ByVal count As Int32,ByVal skipval As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListDataRdEx Lib "BTI1553.DLL" Alias "_BTI1553_ListDataRdEx@20" (ByRef buf As UInt16,ByVal count As Int32,ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListDataWrEx Lib "BTI1553.DLL" Alias "_BTI1553_ListDataWrEx@20" (ByRef buf As UInt16,ByVal count As Int32,ByVal index As Int32,ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListInit Lib "BTI1553.DLL" Alias "_BTI1553_ListInit@12" (ByVal listaddr As UInt32,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ListNextRd Lib "BTI1553.DLL" Alias "_BTI1553_ListNextRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_ListNextWr Lib "BTI1553.DLL" Alias "_BTI1553_ListNextWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTI1553_ListPostRd Lib "BTI1553.DLL" Alias "_BTI1553_ListPostRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_ListPostWr Lib "BTI1553.DLL" Alias "_BTI1553_ListPostWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_ListPreRd Lib "BTI1553.DLL" Alias "_BTI1553_ListPreRd@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTI1553_ListPreWr Lib "BTI1553.DLL" Alias "_BTI1553_ListPreWr@12" (ByVal listaddr As UInt32,ByRef header As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_ListStatus Lib "BTI1553.DLL" Alias "_BTI1553_ListStatus@8" (ByVal listaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ModeIsBC Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsBC@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsMon Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsMon@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsNotBC Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsNotBC@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsNotMon Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsNotMon@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsNotPlay Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsNotPlay@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsNotRT Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsNotRT@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsNotSerial Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsNotSerial@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsPlay Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsPlay@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsRT Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsRT@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_ModeIsSerial Lib "BTI1553.DLL" Alias "_BTI1553_ModeIsSerial@4" (ByVal chanflag As UInt16) As Int32	
	Public Declare Function BTI1553_MonConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_MonConfigEx@20" (ByVal configval As UInt32,ByVal moncount As UInt32,ByVal cardnum As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MonFilterSAEx Lib "BTI1553.DLL" Alias "_BTI1553_MonFilterSAEx@28" (ByVal taval As Int32,ByVal rcvsamask As UInt32,ByVal xmtsamask As UInt32,ByVal rcvmcmask As UInt32,ByVal xmtmcmask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MsgCheck Lib "BTI1553.DLL" Alias "_BTI1553_MsgCheck@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_MsgCommRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgCommRd@12" (ByRef buf As MSGFIELDS1553,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgCommWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgCommWr@12" (ByRef buf As MSGFIELDS1553,ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgConfig Lib "BTI1553.DLL" Alias "_BTI1553_MsgConfig@8" (ByVal configval As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_MsgConfigEx@12" (ByVal configval As UInt32,ByVal cwd As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgCWD1Rd Lib "BTI1553.DLL" Alias "_BTI1553_MsgCWD1Rd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_MsgCWD1Wr Lib "BTI1553.DLL" Alias "_BTI1553_MsgCWD1Wr@12" (ByVal cwd1 As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgCWD2Rd Lib "BTI1553.DLL" Alias "_BTI1553_MsgCWD2Rd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_MsgCWD2Wr Lib "BTI1553.DLL" Alias "_BTI1553_MsgCWD2Wr@12" (ByVal cwd2 As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgErrorRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgErrorRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_MsgErrorWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgErrorWr@12" (ByVal value As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgFlagRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgFlagRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_MsgFlagWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgFlagWr@12" (ByVal msgflag As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgIsAccessed Lib "BTI1553.DLL" Alias "_BTI1553_MsgIsAccessed@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_MsgOptRd Lib "BTI1553.DLL" Alias "_BTI1553_MsgOptRd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTI1553_MsgOptWr Lib "BTI1553.DLL" Alias "_BTI1553_MsgOptWr@12" (ByVal msgopt As UInt16,ByVal msgaddr As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTI1553_MsgReset Lib "BTI1553.DLL" Alias "_BTI1553_MsgReset@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgResetEx Lib "BTI1553.DLL" Alias "_BTI1553_MsgResetEx@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_MsgSWD1Rd Lib "BTI1553.DLL" Alias "_BTI1553_MsgSWD1Rd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_MsgSWD2Rd Lib "BTI1553.DLL" Alias "_BTI1553_MsgSWD2Rd@8" (ByVal msgaddr As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_PlayClear Lib "BTI1553.DLL" Alias "_BTI1553_PlayClear@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_PlayConfigEx@20" (ByVal configval As UInt32,ByVal playcount As UInt32,ByVal tamask As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayCounterWr Lib "BTI1553.DLL" Alias "_BTI1553_PlayCounterWr@12" (ByVal totalcount As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_PlayStatusEx Lib "BTI1553.DLL" Alias "_BTI1553_PlayStatusEx@12" (ByRef totalcount As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_PlayWrEx Lib "BTI1553.DLL" Alias "_BTI1553_PlayWrEx@16" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_RTConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_RTConfigEx@16" (ByVal configval As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTConfigExx Lib "BTI1553.DLL" Alias "_BTI1553_RTConfigExx@16" (ByVal configval As UInt32,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTCreateListEx Lib "BTI1553.DLL" Alias "_BTI1553_RTCreateListEx@40" (ByVal listconfigval As UInt32,ByVal skipval As Int32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_RTCreateListExx Lib "BTI1553.DLL" Alias "_BTI1553_RTCreateListExx@40" (ByVal listconfigval As UInt32,ByVal skipval As Int32,ByVal count As Int32,ByVal msgconfigval As UInt32,ByVal mcflag As Int32,ByVal taval As Int32,ByVal trflag As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_RTResponseTimeRd Lib "BTI1553.DLL" Alias "_BTI1553_RTResponseTimeRd@16" (ByRef timeval As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTResponseTimeWr Lib "BTI1553.DLL" Alias "_BTI1553_RTResponseTimeWr@16" (ByVal timeval As UInt16,ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_RTStatus Lib "BTI1553.DLL" Alias "_BTI1553_RTStatus@12" (ByVal taval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTI1553_SABlkWr Lib "BTI1553.DLL" Alias "_BTI1553_SABlkWr@16" (ByVal taval As Int32,ByVal saval As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SABlkWrEx Lib "BTI1553.DLL" Alias "_BTI1553_SABlkWrEx@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedBuild Lib "BTI1553.DLL" Alias "_BTI1553_SchedBuild@20" (ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef freq As Int32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedBuildEx Lib "BTI1553.DLL" Alias "_BTI1553_SchedBuildEx@32" (ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef freq As Int32,ByRef period As Int32,ByRef buf As UInt32,ByVal bufsize As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedBuildExx Lib "BTI1553.DLL" Alias "_BTI1553_SchedBuildExx@32" (ByVal frametime As UInt32,ByVal nummsgs As Int32,ByRef msgaddr As UInt32,ByRef period As Int32,ByRef buf As UInt32,ByVal bufsize As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedCalc Lib "BTI1553.DLL" Alias "_BTI1553_SchedCalc@12" (ByRef msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTI1553_SchedDisplay Lib "BTI1553.DLL" Alias "_BTI1553_SchedDisplay@8" (ByVal nummsgs As UInt32,ByRef count As UInt32)	
	Public Declare Sub BTI1553_SchedHook Lib "BTI1553.DLL" Alias "_BTI1553_SchedHook@8" (ByVal index As Int32,ByRef ptr As UInt32)	
	Public Declare Function BTI1553_SchedInsEnd Lib "BTI1553.DLL" Alias "_BTI1553_SchedInsEnd@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedInsMsg Lib "BTI1553.DLL" Alias "_BTI1553_SchedInsMsg@16" (ByVal index As UInt32,ByRef msgaddr As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedInsStart Lib "BTI1553.DLL" Alias "_BTI1553_SchedInsStart@16" (ByVal frametime As UInt32,ByVal count As UInt32,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SchedMaxval Lib "BTI1553.DLL" Alias "_BTI1553_SchedMaxval@8" (ByRef arrayval As UInt32,ByVal arrayvalcount As UInt32) As UInt32	
	Public Declare Function BTI1553_SchedMinval Lib "BTI1553.DLL" Alias "_BTI1553_SchedMinval@8" (ByRef arrayval As UInt32,ByVal arrayvalcount As UInt32) As UInt32	
	Public Declare Sub BTI1553_SchedPrint Lib "BTI1553.DLL" Alias "" (ParamArray list() As string)	
	Public Declare Function BTI1553_SerialClear Lib "BTI1553.DLL" Alias "_BTI1553_SerialClear@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SerialConfig Lib "BTI1553.DLL" Alias "_BTI1553_SerialConfig@16" (ByVal configval As UInt32,ByVal count As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SerialConfigEx Lib "BTI1553.DLL" Alias "_BTI1553_SerialConfigEx@16" (ByVal configval As UInt32,ByVal count As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SerialStatus Lib "BTI1553.DLL" Alias "_BTI1553_SerialStatus@8" (ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_SerialWr Lib "BTI1553.DLL" Alias "_BTI1553_SerialWr@12" (ByRef buf As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTI1553_TestProtocol Lib "BTI1553.DLL" Alias "_BTI1553_TestProtocol@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTI1553_ValPackRTCWD Lib "BTI1553.DLL" Alias "_BTI1553_ValPackRTCWD@20" (ByVal MCflag As Int32,ByVal TAval As Int32,ByVal TRflag As Int32,ByVal SAval As Int32,ByVal count As Int32) As UInt16	
	Public Declare Sub BTI1553_ValUnpackRTCWD Lib "BTI1553.DLL" Alias "_BTI1553_ValUnpackRTCWD@28" (ByVal cwd As UInt16,ByRef BCASTflag As Int32,ByRef MCflag As Int32,ByRef TAval As Int32,ByRef TRflag As Int32,ByRef SAval As Int32,ByRef count As Int32)	

	'/**
	'*
	'*  Channel number constants
	'*
	'**/

	Public Const CH0 As UInt16 = &H0000           '//Channel 0
	Public Const CH1 As UInt16 = &H0001           '//Channel 1
	Public Const CH2 As UInt16 = &H0002           '//Channel 2
	Public Const CH3 As UInt16 = &H0003           '//Channel 3
	Public Const CH4 As UInt16 = &H0004           '//Channel 4
	Public Const CH5 As UInt16 = &H0005           '//Channel 5
	Public Const CH6 As UInt16 = &H0006           '//Channel 6
	Public Const CH7 As UInt16 = &H0007           '//Channel 7

	'/**
	'*
	'*  Bus controller configuration options
	'*
	'**/

	Public Const BCCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const BCCFG1553_ENABLE As UInt32 = &H00000000	'//Enable bus controller (default)
	Public Const BCCFG1553_DISABLE As UInt32 = &H00000001	'//Disable bus controller
	Public Const BCCFG1553_TRIGNONE As UInt32 = &H00000000	'//No trigger (default)
	Public Const BCCFG1553_TRIGEXT As UInt32 = &H00000010	'//Trigger external
	Public Const BCCFG1553_TRIGSTART As UInt32 = &H00000020	'//Trigger external start
	Public Const BCCFG1553_NOLOGHALT As UInt32 = &H00000000	'//Do not generate event log on halt (default)
	Public Const BCCFG1553_LOGHALT As UInt32 = &H00000100	'//Generate event log on halt
	Public Const BCCFG1553_NOLOGPAUSE As UInt32 = &H00000000	'//Do not generate event log on pause (default)
	Public Const BCCFG1553_LOGPAUSE As UInt32 = &H00000200	'//Generate event log on pause
	Public Const BCCFG1553_NOLOOPMAX As UInt32 = &H00000000	'//Disable maximum loop count (default)
	Public Const BCCFG1553_LOOPMAX As UInt32 = &H00001000	'//Enable maximum loop count
	Public Const BCCFG1553_NOSTEP As UInt32 = &H00000000	'//Disable single stepping (default)
	Public Const BCCFG1553_STEP As UInt32 = &H00002000	'//Enable single stepping
	Public Const BCCFG1553_MC01 As UInt32 = &H00000000	'//Select SA=00000 or SA=11111 for mode codes (default)
	Public Const BCCFG1553_MC1 As UInt32 = &H01000000	'//Select SA=11111 for mode codes
	Public Const BCCFG1553_MC0 As UInt32 = &H02000000	'//Select SA=00000 for mode codes
	Public Const BCCFG1553_MCNONE As UInt32 = &H03000000	'//Disable mode codes
	Public Const BCCFG1553_TERMOFF As UInt32 = &H00000000	'//Direct coupled termination resistance off (Bus A & B) (default)
	Public Const BCCFG1553_TERMONA As UInt32 = &H04000000	'//Direct coupled termination resistance on  (Bus A)
	Public Const BCCFG1553_TERMONB As UInt32 = &H08000000	'//Direct coupled termination resistance on  (Bus B)
	Public Const BCCFG1553_TERMONAB As UInt32 = &H0C000000	'//Direct coupled termination resistance on  (Bus A & B)
	Public Const BCCFG1553_SYNCSEL As UInt32 = &H00000000	'//Selective sync (default)
	Public Const BCCFG1553_SYNCALL As UInt32 = &H40000000	'//Sync on all messages
	Public Const BCCFG1553_PAUSE As UInt32 = &H00000400	'//Mark channel as paused
	Public Const BCCFG1553_UNPAUSE As UInt32 = &H00000000	'//Mark channel as unpaused (default)
	Public Const BCCFG1553_SELFTEST As UInt32 = &H00800000	'//This channel will transmit/receive on the internal self-test bus
	Public Const BCCFG1553_SELFTESTOFF As UInt32 = &H00000000	'//This channel will transmit/receive on the operational bus (default)

	'/**
	'*
	'*  Monitor configuration options
	'*
	'**/

	Public Const MONCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const MONCFG1553_ENABLE As UInt32 = &H00000000	'//Enable monitor
	Public Const MONCFG1553_DISABLE As UInt32 = &H00000001	'//Disable monitor
	Public Const MONCFG1553_NOBCAST As UInt32 = &H00000000	'//Disable broadcast (default)
	Public Const MONCFG1553_BCAST As UInt32 = &H00000100	'//Enable broadcast
	Public Const MONCFG1553_COMPLETE As UInt32 = &H00000000	'//Enable receiving complete words (default)
	Public Const MONCFG1553_INCOMPLETE As UInt32 = &H00010000	'//Enable receiving incomplete words
	Public Const MONCFG1553_MC01 As UInt32 = &H00000000	'//Select SA=00000 or SA=11111 for mode codes (default)
	Public Const MONCFG1553_MC1 As UInt32 = &H00100000	'//Select SA=11111 for mode codes
	Public Const MONCFG1553_MC0 As UInt32 = &H00200000	'//Select SA=00000 for mode codes
	Public Const MONCFG1553_MCNONE As UInt32 = &H00300000	'//Disable mode codes
	Public Const MONCFG1553_TERMOFF As UInt32 = &H00000000	'//Direct coupled termination resistance off (Bus A & B) (default)
	Public Const MONCFG1553_TERMONA As UInt32 = &H04000000	'//Direct coupled termination resistance on  (Bus A)
	Public Const MONCFG1553_TERMONB As UInt32 = &H08000000	'//Direct coupled termination resistance on  (Bus B)
	Public Const MONCFG1553_TERMONAB As UInt32 = &H0C000000	'//Direct coupled termination resistance on  (Bus A & B)
	Public Const MONCFG1553_SELFTEST As UInt32 = &H00800000	'//This channel will transmit/receive on the internal self-test bus
	Public Const MONCFG1553_SELFTESTOFF As UInt32 = &H00000000	'//This channel will transmit/receive on the operational bus (default)

	'/**
	'*
	'*  Remote terminal configuration options
	'*
	'**/

	Public Const RTCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const RTCFG1553_SIMULATE As UInt32 = &H00000000	'//Enable RT simulation (default)
	Public Const RTCFG1553_DISABLE As UInt32 = &H00000001	'//Disable RT
	Public Const RTCFG1553_MONITOR As UInt32 = &H00000002	'//Enable RT monitor
	Public Const RTCFG1553_NOBCAST As UInt32 = &H00000000	'//Disable broadcast (default)
	Public Const RTCFG1553_BCAST As UInt32 = &H00000100	'//Enable broadcast
	Public Const RTCFG1553_NOAUTOBUSY As UInt32 = &H00000000	'//Disable auto busy (default)
	Public Const RTCFG1553_AUTOBUSY As UInt32 = &H00000200	'//Enable auto busy
	Public Const RTCFG1553_BUILD As UInt32 = &H00000000	'//Enable auto building (default)
	Public Const RTCFG1553_NOBUILD As UInt32 = &H00000400	'//Disable auto building
	Public Const RTCFG1553_STDB As UInt32 = &H00000000	'//Use MIL-STD-1553B standard (default)
	Public Const RTCFG1553_STDA As UInt32 = &H00400000	'//Use MIL-STD-1553A standard
	Public Const RTCFG1553_NODYNBC As UInt32 = &H00000000	'//Do not respond to dynamic BC mode code (default)
	Public Const RTCFG1553_DYNBC As UInt32 = &H00001000	'//Respond to dynamic BC mode code
	Public Const RTCFG1553_NOIMMCLR As UInt32 = &H00000000	'//Do not clear status word bits (default)
	Public Const RTCFG1553_IMMCLR As UInt32 = &H00002000	'//Status word bits are cleared immediately
	Public Const RTCFG1553_NOBCASTADDR As UInt32 = &H00000000	'//Disable broadcast handling for address (default)
	Public Const RTCFG1553_BCASTADDR As UInt32 = &H00004000	'//Enable broadcast handling for address
	Public Const RTCFG1553_CHANAB As UInt32 = &H00000000	'//Respond to both channels (default)
	Public Const RTCFG1553_CHANA As UInt32 = &H00020000	'//Respond to channel A
	Public Const RTCFG1553_CHANB As UInt32 = &H00010000	'//Respond to channel B
	Public Const RTCFG1553_CHANNONE As UInt32 = &H00030000	'//Respond to neither channel A nor B
	Public Const RTCFG1553_MC01 As UInt32 = &H00000000	'//Select SA=00000 or SA=11111 for mode codes (default)
	Public Const RTCFG1553_MC1 As UInt32 = &H01000000	'//Select SA=11111 for mode codes
	Public Const RTCFG1553_MC0 As UInt32 = &H02000000	'//Select SA=00000 for mode codes
	Public Const RTCFG1553_MCNONE As UInt32 = &H03000000	'//Disable mode codes
	Public Const RTCFG1553_TERMOFF As UInt32 = &H00000000	'//Direct coupled termination resistance off (Bus A & B) (default)
	Public Const RTCFG1553_TERMONA As UInt32 = &H04000000	'//Direct coupled termination resistance on  (Bus A)
	Public Const RTCFG1553_TERMONB As UInt32 = &H08000000	'//Direct coupled termination resistance on  (Bus B)
	Public Const RTCFG1553_TERMONAB As UInt32 = &H0C000000	'//Direct coupled termination resistance on  (Bus A & B)
	Public Const RTCFG1553_SYNCSEL As UInt32 = &H00000000	'//Selective sync (default)
	Public Const RTCFG1553_SYNCALL As UInt32 = &H40000000	'//Sync on all messages
	Public Const RTCFG1553_WIPE As UInt32 = &H00000000	'//Enables message clear (default)
	Public Const RTCFG1553_NOWIPE As UInt32 = 2147483648	'//Disables message clear
	Public Const RTCFG1553_WIPE0 As UInt32 = &H00000000	'//Initialize data with zeros (default)
	Public Const RTCFG1553_WIPE123 As UInt32 = &H10000000	'//Initialize data with incrementing values
	Public Const RTCFG1553_WIPECWD As UInt32 = &H20000000	'//Initialize data with command word
	Public Const RTCFG1553_RESPONSEB As UInt32 = &H00000000	'//RT responds using MIL-STD-1553B response time
	Public Const RTCFG1553_RESPONSEA As UInt32 = &H00400000	'//RT responds using MIL-STD-1553A response time
	Public Const RTCFG1553_SELFTEST As UInt32 = &H00800000	'//This channel will transmit/receive on the internal self-test bus
	Public Const RTCFG1553_SELFTESTOFF As UInt32 = &H00000000	'//This channel will transmit/receive on the operational bus (default)

	'/**
	'*
	'*  Playback configuration options
	'*
	'**/

	Public Const PLAYCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const PLAYCFG1553_ENABLE As UInt32 = &H00000000	'//Enable Playback mode
	Public Const PLAYCFG1553_DISABLE As UInt32 = &H00000001	'//Disable Playback mode
	Public Const PLAYCFG1553_16K As UInt32 = &H00000000	'//Allocate a 16K playback buffer (default)
	Public Const PLAYCFG1553_ALLAVAIL As UInt32 = &H00000010	'//Allocate all available memory to playback buffer
	Public Const PLAYCFG1553_32K As UInt32 = &H00000020	'//Allocate a 32K playback buffer
	Public Const PLAYCFG1553_64K As UInt32 = &H00000040	'//Allocate a 64K playback buffer
	Public Const PLAYCFG1553_128K As UInt32 = &H00000080	'//Allocate a 128K playback buffer
	Public Const PLAYCFG1553_MC01 As UInt32 = &H00000000	'//Select SA=00000 or SA=11111 for mode codes (default)
	Public Const PLAYCFG1553_MC1 As UInt32 = &H01000000	'//Select SA=11111 for mode codes
	Public Const PLAYCFG1553_MC0 As UInt32 = &H02000000	'//Select SA=00000 for mode codes
	Public Const PLAYCFG1553_MCNONE As UInt32 = &H03000000	'//Disable mode codes
	Public Const PLAYCFG1553_TERMOFF As UInt32 = &H00000000	'//Direct coupled termination resistance off (Bus A & B) (default)
	Public Const PLAYCFG1553_TERMONA As UInt32 = &H04000000	'//Direct coupled termination resistance on  (Bus A)
	Public Const PLAYCFG1553_TERMONB As UInt32 = &H08000000	'//Direct coupled termination resistance on  (Bus B)
	Public Const PLAYCFG1553_TERMONAB As UInt32 = &H0C000000	'//Direct coupled termination resistance on  (Bus A & B)

	'/**
	'*
	'*  Serial configuration options
	'*
	'**/

	Public Const SERCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const SERCFG1553_CONTINUOUS As UInt32 = &H00000000	'//Enable continuous mode (default)
	Public Const SERCFG1553_DISABLE As UInt32 = &H00000001	'//Disable free mode
	Public Const SERCFG1553_FREE As UInt32 = &H00000002	'//Enable free mode
	Public Const SERCFG1553_NOLOGEMPTY As UInt32 = &H00000000	'//Do not generate event log when empty (default)
	Public Const SERCFG1553_LOGEMPTY As UInt32 = &H00000010	'//Generate event log when empty

	'/**
	'*
	'*  Error configuration options
	'*
	'**/

	Public Const ERRDEF1553_NONE As UInt32 = &H00000000	'//Disable error generation (default)
    Public Const ERRDEF1553_GAP As UInt32 = &H10000  '//Generate preceding gap error
	Public Const ERRDEF1553_CNTWRDABS As UInt32 = &H00020000	'//Generate an absolute word count error
	Public Const ERRDEF1553_CNTWRDREL As UInt32 = &H00040000	'//Generate a relative count error
	Public Const ERRDEF1553_CNTBIT As UInt32 = &H00080000	'//Generate a bit count error
	Public Const ERRDEF1553_MAN1 As UInt32 = &H00100000	'//Generate manchester error on first half of bit
	Public Const ERRDEF1553_MAN2 As UInt32 = &H00200000	'//Generate manchester error on second half of bit
	Public Const ERRDEF1553_SYNC As UInt32 = &H00400000	'//Generate a sync error
	Public Const ERRDEF1553_PAR As UInt32 = &H00800000	'//Generate a parity error
	Public Const ERRDEF1553_ZEROX1 As UInt32 = &H01000000	'//Generate zero crossing error on leading zero crossing (if exists)
	Public Const ERRDEF1553_ZEROX2 As UInt32 = &H02000000	'//Generate zero crossing error on mid-bit zero crossing
	Public Const ERRDEF1553_DWD00 As UInt32 = &H0000	'//Error will be generated in a data word  0
	Public Const ERRDEF1553_DWD01 As UInt32 = &H0001	'//Error will be generated in a data word  1
	Public Const ERRDEF1553_DWD02 As UInt32 = &H0002	'//Error will be generated in a data word  2
	Public Const ERRDEF1553_DWD03 As UInt32 = &H0003	'//Error will be generated in a data word  3
	Public Const ERRDEF1553_DWD04 As UInt32 = &H0004	'//Error will be generated in a data word  4
	Public Const ERRDEF1553_DWD05 As UInt32 = &H0005	'//Error will be generated in a data word  5
	Public Const ERRDEF1553_DWD06 As UInt32 = &H0006	'//Error will be generated in a data word  6
	Public Const ERRDEF1553_DWD07 As UInt32 = &H0007	'//Error will be generated in a data word  7
	Public Const ERRDEF1553_DWD08 As UInt32 = &H0008	'//Error will be generated in a data word  8
	Public Const ERRDEF1553_DWD09 As UInt32 = &H0009	'//Error will be generated in a data word  9
	Public Const ERRDEF1553_DWD10 As UInt32 = &H000A	'//Error will be generated in a data word 10
	Public Const ERRDEF1553_DWD11 As UInt32 = &H000B	'//Error will be generated in a data word 11
	Public Const ERRDEF1553_DWD12 As UInt32 = &H000C	'//Error will be generated in a data word 12
	Public Const ERRDEF1553_DWD13 As UInt32 = &H000D	'//Error will be generated in a data word 13
	Public Const ERRDEF1553_DWD14 As UInt32 = &H000E	'//Error will be generated in a data word 14
	Public Const ERRDEF1553_DWD15 As UInt32 = &H000F	'//Error will be generated in a data word 15
	Public Const ERRDEF1553_DWD16 As UInt32 = &H0010	'//Error will be generated in a data word 16
	Public Const ERRDEF1553_DWD17 As UInt32 = &H0011	'//Error will be generated in a data word 17
	Public Const ERRDEF1553_DWD18 As UInt32 = &H0012	'//Error will be generated in a data word 18
	Public Const ERRDEF1553_DWD19 As UInt32 = &H0013	'//Error will be generated in a data word 19
	Public Const ERRDEF1553_DWD20 As UInt32 = &H0014	'//Error will be generated in a data word 20
	Public Const ERRDEF1553_DWD21 As UInt32 = &H0015	'//Error will be generated in a data word 21
	Public Const ERRDEF1553_DWD22 As UInt32 = &H0016	'//Error will be generated in a data word 22
	Public Const ERRDEF1553_DWD23 As UInt32 = &H0017	'//Error will be generated in a data word 23
	Public Const ERRDEF1553_DWD24 As UInt32 = &H0018	'//Error will be generated in a data word 24
	Public Const ERRDEF1553_DWD25 As UInt32 = &H0019	'//Error will be generated in a data word 25
	Public Const ERRDEF1553_DWD26 As UInt32 = &H001A	'//Error will be generated in a data word 26
	Public Const ERRDEF1553_DWD27 As UInt32 = &H001B	'//Error will be generated in a data word 27
	Public Const ERRDEF1553_DWD28 As UInt32 = &H001C	'//Error will be generated in a data word 28
	Public Const ERRDEF1553_DWD29 As UInt32 = &H001D	'//Error will be generated in a data word 29
	Public Const ERRDEF1553_DWD30 As UInt32 = &H001E	'//Error will be generated in a data word 30
	Public Const ERRDEF1553_DWD31 As UInt32 = &H001F	'//Error will be generated in a data word 31
	Public Const ERRDEF1553_CWD1 As UInt32 = &H0100	'//Error will be generated in CWD1
	Public Const ERRDEF1553_CWD2 As UInt32 = &H0101	'//Error will be generated in CWD2
	Public Const ERRDEF1553_SWD As UInt32 = &H0102	'//Error will be generated in SWD1
	Public Const ERRDEF1553_SWD1 As UInt32 = &H0102	'//Error will be generated in SWD1
	Public Const ERRDEF1553_SWD2 As UInt32 = &H0102	'//Error will be generated in SWD2

	'/**
	'*
	'*  Error control options
	'*
	'**/

	Public Const ERRCTRL1553_OFF As UInt32 = &H00000000	'//Disable error generation
	Public Const ERRCTRL1553_ON As UInt32 = &H00000001	'//Enable error generation
	Public Const ERRCTRL1553_ONCE As UInt32 = &H00000002	'//Enable error generation once
	Public Const ERRCTRL1553_EXTERNAL As UInt32 = &H00000003	'//Enable externally triggered error generation
	Public Const ERRCTRL1553_TAGMSG As UInt32 = &H00000000	'//Generate errors on tagged messages
	Public Const ERRCTRL1553_ANYMSG As UInt32 = 2147483648	'//Generate errors on any message

	'/**
	'*
	'*  Message configuration options
	'*
	'**/

	Public Const MSGCRT1553_DEFAULT As UInt32 = &H00000000	'//Default settings
	Public Const MSGCRT1553_ENABLE As UInt32 = &H00000000	'//Enable subaddress (RT) (default)
	Public Const MSGCRT1553_DISABLE As UInt32 = &H00001000	'//Disable subaddress (RT)
	Public Const MSGCRT1553_RESP As UInt32 = &H00000000	'//Enable response (RT) (default)
	Public Const MSGCRT1553_NORESP As UInt32 = &H00002000	'//Disable response (RT)
	Public Const MSGCRT1553_NOWRAP As UInt32 = &H00000000	'//Disable data wrap (RT) (default)
	Public Const MSGCRT1553_WRAP As UInt32 = &H00004000	'//Enable data wrap (RT)
	Public Const MSGCRT1553_NOLOG As UInt32 = &H00000000	'//Message will not generate event log (default)
	Public Const MSGCRT1553_LOG As UInt32 = &H00000001	'//Message will generate event log
	Public Const MSGCRT1553_NOERR As UInt32 = &H00000000	'//No message error will be generated for message (default)
	Public Const MSGCRT1553_ERR As UInt32 = &H00000002	'//A message error will be generated for message
	Public Const MSGCRT1553_BUSA As UInt32 = &H00000000	'//Message will be transmitted on bus A (BC) (default)
	Public Const MSGCRT1553_BUSB As UInt32 = &H00000004	'//Message will be transmitted on bus B (BC)
	Public Const MSGCRT1553_BCRT As UInt32 = &H00000000	'//Message is a BC-RT transfer (BC) (default)
	Public Const MSGCRT1553_RTRT As UInt32 = &H00000008	'//Message is an RT-RT transfer (BC)
	Public Const MSGCRT1553_NOMON As UInt32 = &H00000000	'//Message will not be monitored (default)
	Public Const MSGCRT1553_MON As UInt32 = &H00000010	'//Message will be monitored
	Public Const MSGCRT1553_NOTIMETAG As UInt32 = &H00000000	'//Message will not record time-tag (default)
	Public Const MSGCRT1553_TIMETAG As UInt32 = &H00000040	'//Message will record time-tag
	Public Const MSGCRT1553_NOELAPSE As UInt32 = &H00000000	'//Message will not record elapse time (default)
	Public Const MSGCRT1553_ELAPSE As UInt32 = &H00000080	'//Message will record elapse time
	Public Const MSGCRT1553_NOMIN As UInt32 = &H00000000	'//Message will not record min time (default)
	Public Const MSGCRT1553_MIN As UInt32 = &H00000100	'//Message will record min time
	Public Const MSGCRT1553_NOMAX As UInt32 = &H00000000	'//Message will not record max time (default)
	Public Const MSGCRT1553_MAX As UInt32 = &H00000200	'//Message will record max time
	Public Const MSGCRT1553_NOHIT As UInt32 = &H00000000	'//Message will not record hit count (default)
	Public Const MSGCRT1553_HIT As UInt32 = &H00000400	'//Message will record hit count
	Public Const MSGCRT1553_NOSYNC As UInt32 = &H00000000	'//No sync will be generated for message (default)
	Public Const MSGCRT1553_SYNC As UInt32 = &H40000000	'//Sync will be generated for message
	Public Const MSGCRT1553_WIPE As UInt32 = &H00000000	'//Enables message clear (default)
	Public Const MSGCRT1553_NOWIPE As UInt32 = 2147483648	'//Disables message clear
	Public Const MSGCRT1553_WIPE0 As UInt32 = &H00000000	'//Initialize data with zeros (default)
	Public Const MSGCRT1553_WIPE123 As UInt32 = &H01000000	'//Initialize data with incrementing values
	Public Const MSGCRT1553_WIPECWD As UInt32 = &H02000000	'//Initialize data with command word

	'/**
	'*
	'*  List buffer options
	'*
	'**/

	Public Const LISTCRT1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const LISTCRT1553_PINGPONG As UInt32 = &H00000000	'//Enable ping-pong mode (default)
	Public Const LISTCRT1553_FIFO As UInt32 = &H00000001	'//Enable FIFO mode
	Public Const LISTCRT1553_CIRCULAR As UInt32 = &H00000002	'//Enable circular mode
	Public Const LISTCRT1553_TRBIT As UInt32 = &H00000000	'//User will read or write depending upon T/R bit
	Public Const LISTCRT1553_READ As UInt32 = &H00000010	'//User will read from list buffer
	Public Const LISTCRT1553_WRITE As UInt32 = &H00000020	'//User will write to list buffer
	Public Const LISTCRT1553_NOTSKIP As UInt32 = &H00000000	'//Will not skip messages
	Public Const LISTCRT1553_SKIP As UInt32 = &H00000040	'//Enable message skipping
	Public Const LISTCRT1553_ASYNC As UInt32 = &H00000080	'//Asynchronous mode
	Public Const LISTCRT1553_NOLOG As UInt32 = &H00000000	'//Do not generate event log when list buffer empty/full (default)
	Public Const LISTCRT1553_LOG As UInt32 = &H00000100	'//Generate event log when list buffer empty/full
	Public Const LISTCRT1553_NOHIT As UInt32 = &H00000000	'//Do not generate event log when list is hit (default)
	Public Const LISTCRT1553_HIT As UInt32 = &H00000200	'//Generate event log when list is hit
	Public Const LISTCRT1553_NOLOGHALF As UInt32 = &H00000000	'//Do not generate event log on middle and last entries (default)
	Public Const LISTCRT1553_LOGHALF As UInt32 = &H00000400	'//Generate event log on middle and last entries

	'/**
	'*
	'*  Condition flags.
	'*
	'**/

	Public Const COND1553_ALWAYS As UInt32 = &H00000000	'//Unconditional
	Public Const COND1553_FAIL As UInt32 = &H00000001	'//Condition when all retries have failed
	Public Const COND1553_SRQ As UInt32 = &H00000002	'//Condition on Service Request bit set in status word
	Public Const COND1553_INS As UInt32 = &H00000004	'//Condition on Instrumentation bit set in status word
	Public Const COND1553_SSF As UInt32 = &H00000008	'//Condition on Subsystem Fail bit set in status word
	Public Const COND1553_TF As UInt32 = &H00000010	'//Condition on Terminal Flag bit set in status word
	Public Const COND1553_BUSY As UInt32 = &H00000020	'//Condition on Busy bit set in status word
	Public Const COND1553_ME As UInt32 = &H00000040	'//Condition on Message Error bit set in status word
	Public Const COND1553_RESPERR As UInt32 = &H00000080	'//Condition on response error
	Public Const COND1553_NORESP As UInt32 = &H00000100	'//Condition on no response error
	Public Const COND1553_ALTBUS As UInt32 = &H00000200	'//Retries are performed on alternate bus
	Public Const COND1553_DIO1ACT As UInt32 = &H00001000	'//Condition on digital I/O #1 active
	Public Const COND1553_DIO1NACT As UInt32 = &H00002000	'//Condition on digital I/O #1 not active
	Public Const COND1553_DIO2ACT As UInt32 = &H00004000	'//Condition on digital I/O #2 active
	Public Const COND1553_DIO2NACT As UInt32 = &H00008000	'//Condition on digital I/O #2 active
	Public Const COND1553_DIO3ACT As UInt32 = &H00010000	'//Condition on digital I/O #3 active
	Public Const COND1553_DIO3NACT As UInt32 = &H00020000	'//Condition on digital I/O #3 active
	Public Const COND1553_DIO4ACT As UInt32 = &H00040000	'//Condition on digital I/O #4 active
	Public Const COND1553_DIO4NACT As UInt32 = &H00080000	'//Condition on digital I/O #4 active

	'/**
	'*
	'*  Bit fields of the message error flag
	'*
	'**/

	Public Const MSGERR1553_NORESP As UInt32 = &H8000	'//Set when we timeout waiting for response
	Public Const MSGERR1553_ANYERR As UInt32 = &H4000	'//Set when any error bit is set
	Public Const MSGERR1553_PROTOCOL As UInt32 = &H2000	'//General protocol error
	Public Const MSGERR1553_SYNC As UInt32 = &H1000	'//Set when we have the wrong sync
	Public Const MSGERR1553_DATACOUNT As UInt32 = &H0800	'//Set when improper number of data words
	Public Const MSGERR1553_MANCH As UInt32 = &H0020	'//Set when manchester error detected
	Public Const MSGERR1553_PARITY As UInt32 = &H0010	'//Set when parity error detected
	Public Const MSGERR1553_WORD As UInt32 = &H0008	'//Set when word error detected
	Public Const MSGERR1553_RETRY As UInt32 = &H0004	'//All retries failed
	Public Const MSGERR1553_SYSTEM As UInt32 = &H0002	'//An internal system error occurred
	Public Const MSGERR1553_HIT As UInt32 = &H0001	'//Always set

	'/**
	'*
	'*  Bit fields of the message activity flag.
	'*
	'**/

	Public Const MSGACT1553_CHMASK As UInt32 = &HF000	'//Channel number mask value
	Public Const MSGACT1553_CHSHIFT As UInt32 = &H000C	'//Channel number shift value
	Public Const MSGACT1553_XMTCWD1 As UInt32 = &H0800	'//Transmitted CWD1
	Public Const MSGACT1553_XMTCWD2 As UInt32 = &H0400	'//Transmitted CWD2
	Public Const MSGACT1553_XMTSWD1 As UInt32 = &H0200	'//Transmitted SWD1
	Public Const MSGACT1553_XMTSWD2 As UInt32 = &H0100	'//Transmitted SWD2
	Public Const MSGACT1553_RCVCWD1 As UInt32 = &H0080	'//Received CWD1
	Public Const MSGACT1553_RCVCWD2 As UInt32 = &H0040	'//Received CWD2
	Public Const MSGACT1553_RCVSWD1 As UInt32 = &H0020	'//Received SWD1
	Public Const MSGACT1553_RCVSWD2 As UInt32 = &H0010	'//Received SWD2
	Public Const MSGACT1553_XMTDWD As UInt32 = &H0008	'//Transmitted DWD
	Public Const MSGACT1553_RCVDWD As UInt32 = &H0004	'//Received DWD
	Public Const MSGACT1553_BUS As UInt32 = &H0001	'//Bus A/B bit

	'/**
	'*
	'*  Field types.
	'*
	'**/

	Public Const FIELD1553_CWD1 As UInt32 = &H0000	'//CWD1 field
	Public Const FIELD1553_CWD2 As UInt32 = &H0001	'//CWD2 field
	Public Const FIELD1553_SWD1 As UInt32 = &H0002	'//SWD1 field
	Public Const FIELD1553_SWD2 As UInt32 = &H0003	'//SWD2 field
	Public Const FIELD1553_TTAG As UInt32 = &H0004	'//Time tag field
	Public Const FIELD1553_ELAPSE As UInt32 = &H0005	'//Elapse time field
	Public Const FIELD1553_ERROR As UInt32 = &H0006	'//Error field
	Public Const FIELD1553_ACT As UInt32 = &H0007	'//Activity field
	Public Const FIELD1553_RESP1 As UInt32 = &H0008	'//Response time 1 field
	Public Const FIELD1553_RESP2 As UInt32 = &H0009	'//Response time 2 field
	Public Const FIELD1553_COUNT As UInt32 = &H000A	'//Data count field
	Public Const FIELD1553_FLAG1 As UInt32 = &H000B	'//Flag 1 field
	Public Const FIELD1553_FLAG2 As UInt32 = &H000C	'//Flag 2 field
	Public Const FIELD1553_EXTFLAG As UInt32 = &H000D	'//External flag field
	Public Const FIELD1553_TTAGH As UInt32 = &H000E	'//Extended time tag field

	'/**
	'*
	'*  Channel info fields.
	'*
	'**/

	Public Const INFO1553_MODEL As UInt32 = &H0001	'//Channel model type
	Public Const INFO1553_MAXCOUNT As UInt32 = &H0002	'//Channel terminal count
	Public Const INFO1553_MULTIMODE As UInt32 = &H0003	'//Channel supports multi-mode
	Public Const INFO1553_ERRORGEN As UInt32 = &H0004	'//Channel supports error generation
    Public Const INFO1553_CONCURMON As UInt32 = &H5  '//Channel supports concurrent monitor
	Public Const INFO1553_MONFILTER As UInt32 = &H0006	'//Channel supports filtering of monitor
	Public Const INFO1553_PARAM As UInt32 = &H0007	'//Channel supports parametric control
	Public Const INFO1553_RTRESPTIME As UInt32 = &H0008	'//Channel supports programmable RT response time
	Public Const INFO1553_PLAYBACK As UInt32 = &H0009	'//Channel supports hardware playback mode
	Public Const INFO1553_VER2CHOBJ As UInt32 = &H000A	'//Channel supports version 2 channel object
	Public Const INFO1553_BCDFLTGAP As UInt32 = &H000B	'//Channel supports programmable default gap time

	'/**
	'*
	'*  Parametric configuration options
	'*
	'**/

	Public Const PARAMCFG1553_DEFAULT As UInt32 = &H00000000	'//Select all default settings (default)
	Public Const PARAMCFG1553_AMPLON As UInt32 = &H00000000	'//Enables parametric amplitude control (default)
	Public Const PARAMCFG1553_AMPLOFF As UInt32 = &H00000001	'//Disables parametric amplitude control

	'/**
	'*
	'*  Other flags.
	'*
	'**/

	Public Const SUBADDRESS As UInt32 = &H0000	'//Selects Subaddress messages
	Public Const MODECODE As UInt32 = &H0001	'//Selects Modecode messages

End Module
