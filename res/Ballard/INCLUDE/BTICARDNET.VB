Imports System
Imports System.Runtime.InteropServices

Module BTICARDVB

	'/**
	'*
	'*  BTICard WIN32 DRIVER  Version 2.5.1  (03/02/2010)
	'*  Copyright (c) 2001-2010
	'*  Ballard Technology, Inc.
	'*  www.ballardtech.com
	'*  support@ballardtech.com
	'*  ALL RIGHTS RESERVED
	'*
    '*  NAME:   BTICardNET.VB -- 32-bit VB.NET
    '*                           BTICard Driver Include Header File.
	'*
	'**/

	'/**
	'*
	'*  Structs used by the BTICard Driver.
	'*
	'**/

    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORD1553
        Public typeval As UInt16    '//Valid in all versions
        Public count As UInt16  '//Valid in all versions
        Public timestamp As UInt32  '//Valid in all versions
        Public activity As UInt16   '//Valid in all versions
        Public errorval As UInt16   '//Valid in all versions
        Public cwd1 As UInt16   '//Valid in all versions
        Public cwd2 As UInt16   '//Valid in all versions
        Public swd1 As UInt16   '//Valid in all versions
        Public swd2 As UInt16   '//Valid in all versions
        Public datacount As UInt16  '//Valid in all versions
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=40)> Public data() As UInt16    '//Variable length (don't exceed data[datacount-1]) 
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORDMORE1553
        Public timestamph As UInt32 '//Valid if version of baseval record (SEQRECORD1553) >= 1
        Public resptime1 As UInt16  '//Valid if version of baseval record (SEQRECORD1553) >= 1
        Public resptime2 As UInt16  '//Valid if version of baseval record (SEQRECORD1553) >= 1
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORD429
        Public typeval As UInt16    '//Valid in all versions
        Public count As UInt16  '//Valid in all versions
        Public timestamp As UInt32  '//Valid in all versions
        Public activity As UInt16   '//Valid in all versions
        Public decgap As UInt16 '//Valid if version >= 1
        Public data As UInt32   '//Valid in all versions
        Public timestamph As UInt32 '//Valid if version >= 1
    End Structure


<StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORD717
	Public typeval As UInt16	'//Valid in all versions
	Public count As UInt16	'//Valid in all versions
        Public timestamp As UInt32  '//Valid in all versions
        Public activity As UInt16   '//Valid in all versions
        Public wordnum As UInt16    '//Valid in all versions
        Public subframe As UInt16   '//Valid in all versions
        Public superframe As UInt16 '//Valid in all versions
        Public data As UInt16   '//Valid in all versions
        Public rsvd9 As UInt16  '//Valid if version >= 1
        Public timestamph As UInt32 '//Valid if version >= 1
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORD708
        Public typeval As UInt16    '//Valid in all versions
        Public count As UInt16  '//Valid in all versions
        Public timestamp As UInt32  '//Valid in all versions
        Public activity As UInt16   '//Valid in all versions
        Public datacount As UInt16  '//Valid in all versions
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=100)> Public data() As UInt16   '//Valid in all versions 
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=16)> Public extra() As UInt16   '//Valid if version >= 1 
        Public bitcount As UInt16   '//Valid if version >= 1
        Public rsvd123 As UInt16    '//Valid if version >= 1
        Public timestamph As UInt32 '//Valid if version >= 1
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORDCSDB
        Public typeval As UInt16    '//Valid in all versions
        Public count As UInt16  '//Valid in all versions
        Public timestamp As UInt32  '//Valid in all versions
        Public timestamph As UInt32 '//Valid in all versions
        Public activity As UInt16   '//Valid in all versions
        Public datacount As UInt16  '//Valid in all versions
        <MarshalAs(UnmanagedType.ByValArray, SizeConst:=32)> Public data() As UInt16    '//Valid in all versions 
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQRECORDDIO
        Public typeval As UInt16    '//Valid in all versions
        Public count As UInt16  '//Valid in all versions
        Public bank As UInt16   '//Valid in all versions
        Public state As UInt16  '//Valid in version 0
        Public timestamp As UInt32  '//Valid in all versions
        Public timestamph As UInt32 '//Valid in all versions
        Public change As UInt16 '//Valid in version 1
        Public value As UInt16  '//Valid in version 1
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure SEQFINDINFO
        Public pRecFirst As UInt32
        Public pRecNext As UInt32
        Public pRecLast As UInt32
    End Structure


    <StructLayout(LayoutKind.Sequential)> Public Structure BTIIRIGTIME
        Public days As UInt16
        Public hours As UInt16
        Public min As UInt16
        Public sec As UInt16
        Public msec As UInt16
        Public usec As UInt16
    End Structure


	'/**
	'*
	'*  BTICard Driver functions.
	'*
	'**/

	Public Declare Sub BTICard_Add64 Lib "BTICARD.DLL" Alias "_BTICard_Add64@24" (ByRef resulth As UInt32,ByRef resultl As UInt32,ByVal valah As UInt32,ByVal valal As UInt32,ByVal valbh As UInt32,ByVal valbl As UInt32)	
	Public Declare Function BTICard_AddrDSP Lib "BTICARD.DLL" Alias "_BTICard_AddrDSP@8" (ByVal addr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_AddrHost Lib "BTICARD.DLL" Alias "_BTICard_AddrHost@8" (ByVal addr As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_AsciiToMant Lib "BTICARD.DLL" Alias "_BTICard_AsciiToMant@12" (ByRef str As string,ByRef mant As UInt32,ByRef exp As Int32) As Int32	
	Public Declare Function BTICard_BCDToBin Lib "BTICARD.DLL" Alias "_BTICard_BCDToBin@12" (ByVal bcdval As UInt32,ByVal msb As Int32,ByVal lsb As Int32) As UInt32	
	Public Declare Function BTICard_BinToBCD Lib "BTICARD.DLL" Alias "_BTICard_BinToBCD@16" (ByVal oldbcdval As UInt32,ByVal binval As UInt32,ByVal msb As Int32,ByVal lsb As Int32) As UInt32	
	Public Declare Function BTICard_CardClose Lib "BTICARD.DLL" Alias "_BTICard_CardClose@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardCloseAll Lib "BTICARD.DLL" Alias "_BTICard_CardCloseAll@0" () As Int32	
	Public Declare Function BTICard_CardGetInfo Lib "BTICARD.DLL" Alias "_BTICard_CardGetInfo@12" (ByVal infotype As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_CardGetInfoEx Lib "BTICARD.DLL" Alias "_BTICard_CardGetInfoEx@20" (ByRef bufmodel As UInt16,ByVal bufmodelcount As UInt16,ByRef buffeature As UInt16,ByVal buffeaturecount As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardIsRunning Lib "BTICARD.DLL" Alias "_BTICard_CardIsRunning@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardNop Lib "BTICARD.DLL" Alias "_BTICard_CardNop@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardOpen Lib "BTICARD.DLL" Alias "_BTICard_CardOpen@8" (ByRef lpHandle As UInt32,ByVal cardnum As Int32) As Int32	
	Public Declare Function BTICard_CardOpenStr Lib "BTICARD.DLL" Alias "_BTICard_CardOpenStr@8" (ByRef lpHandle As UInt32,ByRef cardstr As string) As Int32	
	Public Declare Function BTICard_CardProductStr Lib "BTICARD.DLL" Alias "_BTICard_CardProductStr@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_CardReset Lib "BTICARD.DLL" Alias "_BTICard_CardReset@4" (ByVal handleval As UInt32)	
	Public Declare Sub BTICard_CardResetEx Lib "BTICARD.DLL" Alias "_BTICard_CardResetEx@4" (ByVal handleval As UInt32)	
	Public Declare Function BTICard_CardResume Lib "BTICARD.DLL" Alias "_BTICard_CardResume@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardShadow Lib "BTICARD.DLL" Alias "_BTICard_CardShadow@8" (ByVal shadowval As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardStart Lib "BTICARD.DLL" Alias "_BTICard_CardStart@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardStop Lib "BTICARD.DLL" Alias "_BTICard_CardStop@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_CardSyncEnable Lib "BTICARD.DLL" Alias "_BTICard_CardSyncEnable@16" (ByVal enableflag As Int32,ByVal syncmask As UInt16,ByVal pinpolarity As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CardSyncValid Lib "BTICARD.DLL" Alias "_BTICard_CardSyncValid@4" (ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_CardTest Lib "BTICARD.DLL" Alias "_BTICard_CardTest@8" (ByVal level As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardTest0 Lib "BTICARD.DLL" Alias "_BTICard_CardTest0@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardTest1 Lib "BTICARD.DLL" Alias "_BTICard_CardTest1@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardTest2 Lib "BTICARD.DLL" Alias "_BTICard_CardTest2@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CardTest3 Lib "BTICARD.DLL" Alias "_BTICard_CardTest3@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_CardTrigger Lib "BTICARD.DLL" Alias "_BTICard_CardTrigger@4" (ByVal handleval As UInt32)	
	Public Declare Sub BTICard_CardTriggerEnable Lib "BTICARD.DLL" Alias "_BTICard_CardTriggerEnable@8" (ByVal enableflag As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_CardTriggerEnableEx Lib "BTICARD.DLL" Alias "_BTICard_CardTriggerEnableEx@16" (ByVal enableflag As Int32,ByVal trigmask As UInt16,ByVal pinpolarity As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_CardTriggerEx Lib "BTICARD.DLL" Alias "_BTICard_CardTriggerEx@8" (ByVal trigmask As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CardTriggerValid Lib "BTICARD.DLL" Alias "_BTICard_CardTriggerValid@4" (ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_CardTypeStr Lib "BTICARD.DLL" Alias "_BTICard_CardTypeStr@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_ChDARClr Lib "BTICARD.DLL" Alias "_BTICard_ChDARClr@16" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ChDARGet Lib "BTICARD.DLL" Alias "_BTICard_ChDARGet@16" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_ChDARRdL Lib "BTICARD.DLL" Alias "_BTICard_ChDARRdL@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_ChDARRdsW Lib "BTICARD.DLL" Alias "_BTICard_ChDARRdsW@20" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ChDARRdW Lib "BTICARD.DLL" Alias "_BTICard_ChDARRdW@12" (ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_ChDARSet Lib "BTICARD.DLL" Alias "_BTICard_ChDARSet@16" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ChDARWrL Lib "BTICARD.DLL" Alias "_BTICard_ChDARWrL@16" (ByVal value As UInt32,ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ChDARWrsW Lib "BTICARD.DLL" Alias "_BTICard_ChDARWrsW@20" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ChDARWrW Lib "BTICARD.DLL" Alias "_BTICard_ChDARWrW@16" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal channum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CISRd Lib "BTICARD.DLL" Alias "_BTICard_CISRd@16" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal cistype As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CISWr Lib "BTICARD.DLL" Alias "_BTICard_CISWr@16" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal cistype As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommBufRd Lib "BTICARD.DLL" Alias "_BTICard_CommBufRd@8" (ByVal offset As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_CommBufWr Lib "BTICARD.DLL" Alias "_BTICard_CommBufWr@12" (ByVal value As UInt16,ByVal offset As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CommCall Lib "BTICARD.DLL" Alias "_BTICard_CommCall@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommChannelReconfig Lib "BTICARD.DLL" Alias "_BTICard_CommChannelReconfig@8" (ByVal chmask As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommCheck Lib "BTICARD.DLL" Alias "_BTICard_CommCheck@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommDisable Lib "BTICARD.DLL" Alias "_BTICard_CommDisable@8" (ByVal command As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommDisableEx Lib "BTICARD.DLL" Alias "_BTICard_CommDisableEx@8" (ByVal command As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommEnable Lib "BTICARD.DLL" Alias "_BTICard_CommEnable@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommExternSRQ Lib "BTICARD.DLL" Alias "_BTICard_CommExternSRQ@8" (ByVal chmask As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommFillW Lib "BTICARD.DLL" Alias "_BTICard_CommFillW@16" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal count As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommProtocolFunc Lib "BTICARD.DLL" Alias "_BTICard_CommProtocolFunc@16" (ByVal opcode As UInt16,ByVal argcount As UInt16,ByRef argbuf As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommRdL Lib "BTICARD.DLL" Alias "_BTICard_CommRdL@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_CommRdsW Lib "BTICARD.DLL" Alias "_BTICard_CommRdsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal count As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CommRdW Lib "BTICARD.DLL" Alias "_BTICard_CommRdW@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_CommRun Lib "BTICARD.DLL" Alias "_BTICard_CommRun@20" (ByRef dataptr As UInt16,ByVal datacount As UInt16,ByRef codeptr As UInt16,ByVal codecount As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_CommWrL Lib "BTICARD.DLL" Alias "_BTICard_CommWrL@12" (ByVal value As UInt32,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CommWrsW Lib "BTICARD.DLL" Alias "_BTICard_CommWrsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal count As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_CommWrW Lib "BTICARD.DLL" Alias "_BTICard_CommWrW@12" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_CoProcCheck Lib "BTICARD.DLL" Alias "_BTICard_CoProcCheck@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcGetInfo Lib "BTICARD.DLL" Alias "_BTICard_CoProcGetInfo@12" (ByRef valueptr As UInt32,ByVal infotype As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemRdL Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemRdL@12" (ByRef valueptr As UInt32,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemRdsL Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemRdsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt32,ByVal count As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemRdsW Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemRdsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal count As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemRdW Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemRdW@12" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemWrL Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemWrL@12" (ByVal value As UInt32,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemWrsL Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemWrsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt32,ByVal count As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemWrsW Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemWrsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal count As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoProcMemWrW Lib "BTICARD.DLL" Alias "_BTICard_CoProcMemWrW@12" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_CoreOpen Lib "BTICARD.DLL" Alias "_BTICard_CoreOpen@12" (ByRef lphCore As UInt32,ByVal corenum As Int32,ByVal hCard As UInt32) As Int32	
	Public Declare Sub BTICard_DARClr Lib "BTICARD.DLL" Alias "_BTICard_DARClr@12" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_DARGet Lib "BTICARD.DLL" Alias "_BTICard_DARGet@12" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DARRdL Lib "BTICARD.DLL" Alias "_BTICard_DARRdL@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_DARRdW Lib "BTICARD.DLL" Alias "_BTICard_DARRdW@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_DARSet Lib "BTICARD.DLL" Alias "_BTICard_DARSet@12" (ByVal maskval As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_DARWrL Lib "BTICARD.DLL" Alias "_BTICard_DARWrL@12" (ByVal value As UInt32,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_DARWrW Lib "BTICARD.DLL" Alias "_BTICard_DARWrW@12" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_Div Lib "BTICARD.DLL" Alias "_BTICard_Div@8" (ByVal diva As UInt32,ByVal divb As UInt32) As UInt32	
	Public Declare Sub BTICard_Div64 Lib "BTICARD.DLL" Alias "_BTICard_Div64@24" (ByRef resulth As UInt32,ByRef resultl As UInt32,ByVal valah As UInt32,ByVal valal As UInt32,ByVal valbh As UInt32,ByVal valbl As UInt32)	
	Public Declare Function BTICard_DllUsageCount Lib "BTICARD.DLL" Alias "_BTICard_DllUsageCount@0" () As Int32	
	Public Declare Function BTICard_DspBioClear Lib "BTICARD.DLL" Alias "_BTICard_DspBioClear@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspBioRd Lib "BTICARD.DLL" Alias "_BTICard_DspBioRd@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspBioSet Lib "BTICARD.DLL" Alias "_BTICard_DspBioSet@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspIntfClear Lib "BTICARD.DLL" Alias "_BTICard_DspIntfClear@8" (ByVal intmask As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspIntfRd Lib "BTICARD.DLL" Alias "_BTICard_DspIntfRd@8" (ByVal intmask As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspIntmClear Lib "BTICARD.DLL" Alias "_BTICard_DspIntmClear@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspIntmSet Lib "BTICARD.DLL" Alias "_BTICard_DspIntmSet@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspXfClear Lib "BTICARD.DLL" Alias "_BTICard_DspXfClear@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspXfRd Lib "BTICARD.DLL" Alias "_BTICard_DspXfRd@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_DspXfSet Lib "BTICARD.DLL" Alias "_BTICard_DspXfSet@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_ErrDesc Lib "BTICARD.DLL" Alias "_BTICard_ErrDesc@8" (ByVal errval As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_ErrDescStr Lib "BTICARD.DLL" Alias "_BTICard_ErrDescStr@8" (ByVal errval As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_ErrName Lib "BTICARD.DLL" Alias "_BTICard_ErrName@8" (ByVal errval As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_EventLogClear Lib "BTICARD.DLL" Alias "_BTICard_EventLogClear@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_EventLogConfig Lib "BTICARD.DLL" Alias "_BTICard_EventLogConfig@12" (ByVal configval As UInt16,ByVal count As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_EventLogRd Lib "BTICARD.DLL" Alias "_BTICard_EventLogRd@16" (ByRef typevalval As UInt16,ByRef infoval As UInt32,ByRef channel As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_EventLogStatus Lib "BTICARD.DLL" Alias "_BTICard_EventLogStatus@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_ExpandMant Lib "BTICARD.DLL" Alias "_BTICard_ExpandMant@8" (ByRef mant As UInt32,ByRef exp As Int32)	
	Public Declare Function BTICard_ExtDinRd Lib "BTICARD.DLL" Alias "_BTICard_ExtDinRd@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_ExtDinWr Lib "BTICARD.DLL" Alias "_BTICard_ExtDinWr@8" (ByVal dinval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ExtDIODirSet Lib "BTICARD.DLL" Alias "_BTICard_ExtDIODirSet@12" (ByVal dionum As Int32,ByVal dirval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ExtDIOMonConfig Lib "BTICARD.DLL" Alias "_BTICard_ExtDIOMonConfig@16" (ByVal rise_edge As UInt16,ByVal fall_edge As UInt16,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_ExtDIORd Lib "BTICARD.DLL" Alias "_BTICard_ExtDIORd@8" (ByVal dionum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_ExtDIOWr Lib "BTICARD.DLL" Alias "_BTICard_ExtDIOWr@12" (ByVal dionum As Int32,ByVal dioval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ExtLEDRd Lib "BTICARD.DLL" Alias "_BTICard_ExtLEDRd@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_ExtLEDWr Lib "BTICARD.DLL" Alias "_BTICard_ExtLEDWr@8" (ByVal ledval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ExtStatusLEDRd Lib "BTICARD.DLL" Alias "_BTICard_ExtStatusLEDRd@12" (ByRef ledon As Int32,ByRef ledcolor As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_ExtStatusLEDWr Lib "BTICARD.DLL" Alias "_BTICard_ExtStatusLEDWr@12" (ByVal ledon As Int32,ByVal ledcolor As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_FileClose Lib "BTICARD.DLL" Alias "_BTICard_FileClose@4" (ByRef handle As UInt32)	
	Public Declare Function BTICard_FileErr Lib "BTICARD.DLL" Alias "_BTICard_FileErr@0" () As Int32	
	Public Declare Sub BTICard_FileErrClr Lib "BTICARD.DLL" Alias "_BTICard_FileErrClr@0" ()	
	Public Declare Sub BTICard_FileErrSet Lib "BTICARD.DLL" Alias "_BTICard_FileErrSet@0" ()	
	Public Declare Function BTICard_FileOpenRead Lib "BTICARD.DLL" Alias "_BTICard_FileOpenRead@4" (ByRef filename As string) As UInt32	
	Public Declare Function BTICard_FileOpenWrite Lib "BTICARD.DLL" Alias "_BTICard_FileOpenWrite@4" (ByRef filename As string) As UInt32	
	Public Declare Function BTICard_FileRead Lib "BTICARD.DLL" Alias "_BTICard_FileRead@12" (ByRef handle As UInt32,ByRef buffer As UInt32,ByVal count As UInt16) As Int32	
	Public Declare Function BTICard_FileSeek Lib "BTICARD.DLL" Alias "_BTICard_FileSeek@8" (ByRef handle As UInt32,ByVal offset As UInt32) As Int32	
	Public Declare Function BTICard_FileTell Lib "BTICARD.DLL" Alias "_BTICard_FileTell@4" (ByRef handle As UInt32) As UInt32	
	Public Declare Function BTICard_FileWrite Lib "BTICARD.DLL" Alias "_BTICard_FileWrite@12" (ByRef handle As UInt32,ByRef buffer As UInt32,ByVal count As UInt16) As Int32	
	Public Declare Function BTICard_GetHigh Lib "BTICARD.DLL" Alias "_BTICard_GetHigh@4" (ByVal val As UInt32) As UInt16	
	Public Declare Function BTICard_GetLow Lib "BTICARD.DLL" Alias "_BTICard_GetLow@4" (ByVal val As UInt32) As UInt16	
	Public Declare Function BTICard_GlobalRdW Lib "BTICARD.DLL" Alias "_BTICard_GlobalRdW@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_GlobalWrW Lib "BTICARD.DLL" Alias "_BTICard_GlobalWrW@12" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_HandleInfoEx Lib "BTICARD.DLL" Alias "_BTICard_HandleInfoEx@12" (ByRef valueptr As UInt32,ByVal typeval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_HandleIsCard Lib "BTICARD.DLL" Alias "_BTICard_HandleIsCard@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_HandleIsCore Lib "BTICARD.DLL" Alias "_BTICard_HandleIsCore@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_HandleMakeCard Lib "BTICARD.DLL" Alias "_BTICard_HandleMakeCard@12" (ByRef lphCard As UInt32,ByRef lpcorenum As Int32,ByVal hCore As UInt32) As Int32	
	Public Declare Function BTICard_HandleMakeCore Lib "BTICARD.DLL" Alias "_BTICard_HandleMakeCore@12" (ByRef lphCore As UInt32,ByVal corenum As Int32,ByVal hCard As UInt32) As Int32	
	Public Declare Function BTICard_HandleMakeRPC Lib "BTICARD.DLL" Alias "_BTICard_HandleMakeRPC@12" (ByRef hCard_Remote As UInt32,ByRef lphRPC As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_HandleOkay Lib "BTICARD.DLL" Alias "_BTICard_HandleOkay@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_HeapAlloc Lib "BTICARD.DLL" Alias "_BTICard_HeapAlloc@12" (ByVal section As Int32,ByVal wordcount As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_HeapAllocAll Lib "BTICARD.DLL" Alias "_BTICard_HeapAllocAll@12" (ByVal section As Int32,ByRef wordcount As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_HeapAllocEx Lib "BTICARD.DLL" Alias "_BTICard_HeapAllocEx@16" (ByVal configval As UInt16,ByVal section As Int32,ByVal wordcount As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_HeapWipe Lib "BTICARD.DLL" Alias "_BTICard_HeapWipe@8" (ByVal section As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_HPIFill Lib "BTICARD.DLL" Alias "_BTICard_HPIFill@16" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_HPIRdL Lib "BTICARD.DLL" Alias "_BTICard_HPIRdL@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_HPIRdsL Lib "BTICARD.DLL" Alias "_BTICard_HPIRdsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_HPIRdsW Lib "BTICARD.DLL" Alias "_BTICard_HPIRdsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_HPIRdW Lib "BTICARD.DLL" Alias "_BTICard_HPIRdW@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_HPIWrL Lib "BTICARD.DLL" Alias "_BTICard_HPIWrL@12" (ByVal value As UInt32,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_HPIWrsL Lib "BTICARD.DLL" Alias "_BTICard_HPIWrsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_HPIWrsW Lib "BTICARD.DLL" Alias "_BTICard_HPIWrsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_HPIWrW Lib "BTICARD.DLL" Alias "_BTICard_HPIWrW@12" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Function BTICard_IDRegRd Lib "BTICARD.DLL" Alias "_BTICard_IDRegRd@8" (ByVal gate_array_num As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_IDRegWr Lib "BTICARD.DLL" Alias "_BTICard_IDRegWr@12" (ByVal value As UInt16,ByVal gate_array_num As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_IntClear Lib "BTICARD.DLL" Alias "_BTICard_IntClear@4" (ByVal handleval As UInt32)	
	Public Declare Function BTICard_IntDisable Lib "BTICARD.DLL" Alias "_BTICard_IntDisable@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IntEnable Lib "BTICARD.DLL" Alias "_BTICard_IntEnable@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IntEnableCond Lib "BTICARD.DLL" Alias "_BTICard_IntEnableCond@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IntGet Lib "BTICARD.DLL" Alias "_BTICard_IntGet@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_IntInstall Lib "BTICARD.DLL" Alias "_BTICard_IntInstall@8" (ByRef hEvent As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_IntReset Lib "BTICARD.DLL" Alias "_BTICard_IntReset@4" (ByVal handleval As UInt32)	
	Public Declare Function BTICard_IntUninstall Lib "BTICARD.DLL" Alias "_BTICard_IntUninstall@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IORdL Lib "BTICARD.DLL" Alias "_BTICard_IORdL@8" (ByVal addrval As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_IORdW Lib "BTICARD.DLL" Alias "_BTICard_IORdW@8" (ByVal addrval As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_IOWINRdW Lib "BTICARD.DLL" Alias "_BTICard_IOWINRdW@8" (ByVal addrval As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_IOWINWrW Lib "BTICARD.DLL" Alias "_BTICard_IOWINWrW@12" (ByVal value As UInt16,ByVal addrval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_IOWrL Lib "BTICARD.DLL" Alias "_BTICard_IOWrL@12" (ByVal value As UInt32,ByVal addrval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_IOWrW Lib "BTICARD.DLL" Alias "_BTICard_IOWrW@12" (ByVal value As UInt16,ByVal addrval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_IRIGConfig Lib "BTICARD.DLL" Alias "_BTICard_IRIGConfig@8" (ByVal configval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGFieldGetDays Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetDays@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Function BTICard_IRIGFieldGetHours Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetHours@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Function BTICard_IRIGFieldGetMicrosec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetMicrosec@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Function BTICard_IRIGFieldGetMillisec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetMillisec@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Function BTICard_IRIGFieldGetMin Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetMin@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Function BTICard_IRIGFieldGetSec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldGetSec@8" (ByVal irigvalh As UInt32,ByVal irigvall As UInt32) As UInt32	
	Public Declare Sub BTICard_IRIGFieldPutDays Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutDays@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGFieldPutHours Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutHours@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGFieldPutMicrosec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutMicrosec@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGFieldPutMillisec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutMillisec@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGFieldPutMin Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutMin@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGFieldPutSec Lib "BTICARD.DLL" Alias "_BTICard_IRIGFieldPutSec@12" (ByVal value As UInt32,ByRef irigvalh As UInt32,ByRef irigvall As UInt32)	
	Public Declare Function BTICard_IRIGInputThresholdGet Lib "BTICARD.DLL" Alias "_BTICard_IRIGInputThresholdGet@8" (ByRef dacval As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGInputThresholdSet Lib "BTICARD.DLL" Alias "_BTICard_IRIGInputThresholdSet@8" (ByVal dacval As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGRd Lib "BTICARD.DLL" Alias "_BTICard_IRIGRd@8" (ByRef irigtime As BTIIRIGTIME,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGRdEx Lib "BTICARD.DLL" Alias "_BTICard_IRIGRdEx@8" (ByRef timebuf As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGSyncStatus Lib "BTICARD.DLL" Alias "_BTICard_IRIGSyncStatus@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_IRIGTimeBCDToBin Lib "BTICARD.DLL" Alias "_BTICard_IRIGTimeBCDToBin@16" (ByRef timevalh As UInt32,ByRef timevall As UInt32,ByVal irigvalh As UInt32,ByVal irigvall As UInt32)	
	Public Declare Sub BTICard_IRIGTimeBinToBCD Lib "BTICARD.DLL" Alias "_BTICard_IRIGTimeBinToBCD@16" (ByRef irigvalh As UInt32,ByRef irigvall As UInt32,ByVal timevalh As UInt32,ByVal timevall As UInt32)	
	Public Declare Function BTICard_IRIGWr Lib "BTICARD.DLL" Alias "_BTICard_IRIGWr@8" (ByRef irigtime As BTIIRIGTIME,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_IRIGWrEx Lib "BTICARD.DLL" Alias "_BTICard_IRIGWrEx@8" (ByRef timebuf As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_KernIntStatus Lib "BTICARD.DLL" Alias "_BTICard_KernIntStatus@8" (ByRef valueptr As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_KernStatus Lib "BTICARD.DLL" Alias "_BTICard_KernStatus@12" (ByRef valueptr As UInt32,ByVal typeval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_KernStatusEx Lib "BTICARD.DLL" Alias "_BTICard_KernStatusEx@16" (ByRef valueptr As UInt32,ByVal typeval As UInt32,ByVal index As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_MakeLong Lib "BTICARD.DLL" Alias "_BTICard_MakeLong@8" (ByVal valh As UInt16,ByVal vall As UInt16) As UInt32	
	Public Declare Function BTICard_MakeWord Lib "BTICARD.DLL" Alias "_BTICard_MakeWord@8" (ByVal valh As byte,ByVal vall As byte) As UInt16	
	Public Declare Function BTICard_MantToAscii Lib "BTICARD.DLL" Alias "_BTICard_MantToAscii@12" (ByRef buf As string,ByVal mant As Int32,ByVal exp As Int32) As UInt32	
	Public Declare Function BTICard_Mask Lib "BTICARD.DLL" Alias "_BTICard_Mask@8" (ByVal dataval As UInt32,ByVal cntval As UInt16) As UInt32	
	Public Declare Sub BTICard_MaxMant Lib "BTICARD.DLL" Alias "_BTICard_MaxMant@8" (ByRef mant As UInt32,ByRef exp As Int32)	
	Public Declare Function BTICard_Mod Lib "BTICARD.DLL" Alias "_BTICard_Mod@8" (ByVal moda As UInt32,ByVal modb As UInt32) As UInt32	
	Public Declare Sub BTICard_Mod64 Lib "BTICARD.DLL" Alias "_BTICard_Mod64@24" (ByRef resulth As UInt32,ByRef resultl As UInt32,ByVal valah As UInt32,ByVal valal As UInt32,ByVal valbh As UInt32,ByVal valbl As UInt32)	
	Public Declare Function BTICard_Mul Lib "BTICARD.DLL" Alias "_BTICard_Mul@8" (ByVal mula As UInt32,ByVal mulb As UInt32) As UInt32	
	Public Declare Sub BTICard_Mul64 Lib "BTICARD.DLL" Alias "_BTICard_Mul64@24" (ByRef resulth As UInt32,ByRef resultl As UInt32,ByVal valah As UInt32,ByVal valal As UInt32,ByVal valbh As UInt32,ByVal valbl As UInt32)	
	Public Declare Sub BTICard_NormalMant Lib "BTICARD.DLL" Alias "_BTICard_NormalMant@8" (ByRef mant As UInt32,ByRef exp As Int32)	
	Public Declare Function BTICard_PortRd Lib "BTICARD.DLL" Alias "_BTICard_PortRd@8" (ByVal addrval As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_PortWr Lib "BTICARD.DLL" Alias "_BTICard_PortWr@12" (ByVal value As UInt16,ByVal addrval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ProgRdW Lib "BTICARD.DLL" Alias "_BTICard_ProgRdW@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_ProgWrW Lib "BTICARD.DLL" Alias "_BTICard_ProgWrW@12" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMFill Lib "BTICARD.DLL" Alias "_BTICard_RAMFill@16" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal countval As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_RAMRdB Lib "BTICARD.DLL" Alias "_BTICard_RAMRdB@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_RAMRdL Lib "BTICARD.DLL" Alias "_BTICard_RAMRdL@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_RAMRdmL Lib "BTICARD.DLL" Alias "_BTICard_RAMRdmL@16" (ByRef valueptr As UInt32,ByRef addrptr As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMRdmW Lib "BTICARD.DLL" Alias "_BTICard_RAMRdmW@16" (ByRef valueptr As UInt16,ByRef addrptr As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMRdsL Lib "BTICARD.DLL" Alias "_BTICard_RAMRdsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMRdsW Lib "BTICARD.DLL" Alias "_BTICard_RAMRdsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_RAMRdW Lib "BTICARD.DLL" Alias "_BTICard_RAMRdW@8" (ByVal addrval As UInt32,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_RAMWipe Lib "BTICARD.DLL" Alias "_BTICard_RAMWipe@4" (ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWipeEx Lib "BTICARD.DLL" Alias "_BTICard_RAMWipeEx@8" (ByVal value As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrB Lib "BTICARD.DLL" Alias "_BTICard_RAMWrB@12" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrL Lib "BTICARD.DLL" Alias "_BTICard_RAMWrL@12" (ByVal value As UInt32,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrmL Lib "BTICARD.DLL" Alias "_BTICard_RAMWrmL@16" (ByRef valueptr As UInt32,ByRef addrptr As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrmW Lib "BTICARD.DLL" Alias "_BTICard_RAMWrmW@16" (ByRef valueptr As UInt16,ByRef addrptr As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrsL Lib "BTICARD.DLL" Alias "_BTICard_RAMWrsL@16" (ByRef valueptr As UInt32,ByVal addrval As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrsW Lib "BTICARD.DLL" Alias "_BTICard_RAMWrsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt32,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_RAMWrW Lib "BTICARD.DLL" Alias "_BTICard_RAMWrW@12" (ByVal value As UInt16,ByVal addrval As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ReverseLong Lib "BTICARD.DLL" Alias "_BTICard_ReverseLong@4" (ByVal value As UInt32) As UInt32	
	Public Declare Function BTICard_ReverseWord Lib "BTICARD.DLL" Alias "_BTICard_ReverseWord@4" (ByVal value As UInt16) As UInt16	
	Public Declare Function BTICard_SeqBlkRd Lib "BTICARD.DLL" Alias "_BTICard_SeqBlkRd@16" (ByRef buf As UInt16,ByVal bufcount As UInt32,ByRef blkcnt As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_SeqBlkRdEx Lib "BTICARD.DLL" Alias "_BTICard_SeqBlkRdEx@20" (ByRef buf As UInt16,ByVal bufcount As UInt32,ByVal maxblkcnt As UInt32,ByRef blkcnt As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_SeqClear Lib "BTICARD.DLL" Alias "_BTICard_SeqClear@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqCommRd Lib "BTICARD.DLL" Alias "_BTICard_SeqCommRd@12" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_SeqConfig Lib "BTICARD.DLL" Alias "_BTICard_SeqConfig@8" (ByVal configval As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqConfigEx Lib "BTICARD.DLL" Alias "_BTICard_SeqConfigEx@16" (ByVal configval As UInt32,ByVal seqcount As UInt32,ByVal cardnum As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqConfigExx Lib "BTICARD.DLL" Alias "_BTICard_SeqConfigExx@20" (ByVal configval As UInt32,ByVal seqaddr As UInt32,ByVal seqcount As UInt32,ByVal cardnum As UInt16,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqDMARd Lib "BTICARD.DLL" Alias "_BTICard_SeqDMARd@12" (ByRef buf As UInt16,ByVal bufcount As UInt32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_SeqFindCheckVersion Lib "BTICARD.DLL" Alias "_BTICard_SeqFindCheckVersion@8" (ByRef pRecord As UInt16,ByVal version As UInt16) As Int32	
	Public Declare Function BTICard_SeqFindInit Lib "BTICARD.DLL" Alias "_BTICard_SeqFindInit@12" (ByRef seqbuf As UInt16,ByVal seqbufsize As UInt32,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindMore1553Ex Lib "BTICARD.DLL" Alias "_BTICard_SeqFindMore1553Ex@12" (ByRef pRecMore As SEQRECORDMORE1553,ByVal recordsize As UInt16,ByRef pRecBase As SEQRECORD1553) As Int32	
	Public Declare Function BTICard_SeqFindNext1553Ex Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNext1553Ex@12" (ByRef pRecord As SEQRECORD1553,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNext429Ex Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNext429Ex@12" (ByRef pRecord As SEQRECORD429,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNext708Ex Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNext708Ex@12" (ByRef pRecord As SEQRECORD708,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNext717Ex Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNext717Ex@12" (ByRef pRecord As SEQRECORD717,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNextCSDBEx Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNextCSDBEx@12" (ByRef pRecord As SEQRECORDCSDB,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNextDIOEx Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNextDIOEx@12" (ByRef pRecord As SEQRECORDDIO,ByVal recordsize As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqFindNextEx Lib "BTICARD.DLL" Alias "_BTICard_SeqFindNextEx@16" (ByRef pRecord As UInt16,ByVal recordcount As UInt16,ByRef seqtype As UInt16,ByRef sfinfo As SEQFINDINFO) As Int32	
	Public Declare Function BTICard_SeqInterval Lib "BTICARD.DLL" Alias "_BTICard_SeqInterval@12" (ByVal interval As Int32,ByVal mode As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqIntervalEx Lib "BTICARD.DLL" Alias "_BTICard_SeqIntervalEx@8" (ByVal shiftval As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_SeqIsRunning Lib "BTICARD.DLL" Alias "_BTICard_SeqIsRunning@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqLogFrequency Lib "BTICARD.DLL" Alias "_BTICard_SeqLogFrequency@8" (ByVal logfreq As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_SeqRd Lib "BTICARD.DLL" Alias "_BTICard_SeqRd@8" (ByRef buf As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_SeqRdEx Lib "BTICARD.DLL" Alias "_BTICard_SeqRdEx@12" (ByRef buf As UInt16,ByVal bufcount As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_SeqResume Lib "BTICARD.DLL" Alias "_BTICard_SeqResume@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqStart Lib "BTICARD.DLL" Alias "_BTICard_SeqStart@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqStatus Lib "BTICARD.DLL" Alias "_BTICard_SeqStatus@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_SeqStop Lib "BTICARD.DLL" Alias "_BTICard_SeqStop@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_Shl Lib "BTICARD.DLL" Alias "_BTICard_Shl@8" (ByVal dataval As UInt32,ByVal cntval As UInt16) As UInt32	
	Public Declare Function BTICard_Shr Lib "BTICARD.DLL" Alias "_BTICard_Shr@8" (ByVal dataval As UInt32,ByVal cntval As UInt16) As UInt32	
	Public Declare Function BTICard_SignMant Lib "BTICARD.DLL" Alias "_BTICard_SignMant@4" (ByRef str As string) As UInt16	
	Public Declare Sub BTICard_Sub64 Lib "BTICARD.DLL" Alias "_BTICard_Sub64@24" (ByRef resulth As UInt32,ByRef resultl As UInt32,ByVal valah As UInt32,ByVal valal As UInt32,ByVal valbh As UInt32,ByVal valbl As UInt32)	
	Public Declare Sub BTICard_SwapEndianL Lib "BTICARD.DLL" Alias "_BTICard_SwapEndianL@4" (ByRef value As UInt32)	
	Public Declare Sub BTICard_SwapEndianW Lib "BTICARD.DLL" Alias "_BTICard_SwapEndianW@8" (ByRef valuea As UInt16,ByRef valueb As UInt16)	
	Public Declare Sub BTICard_SwapIfBigEndianL Lib "BTICARD.DLL" Alias "_BTICard_SwapIfBigEndianL@4" (ByRef value As UInt32)	
	Public Declare Sub BTICard_SwapIfBigEndianW Lib "BTICARD.DLL" Alias "_BTICard_SwapIfBigEndianW@8" (ByRef valuea As UInt16,ByRef valueb As UInt16)	
	Public Declare Sub BTICard_SwapIfLittleEndianL Lib "BTICARD.DLL" Alias "_BTICard_SwapIfLittleEndianL@4" (ByRef value As UInt32)	
	Public Declare Sub BTICard_SwapIfLittleEndianW Lib "BTICARD.DLL" Alias "_BTICard_SwapIfLittleEndianW@8" (ByRef valuea As UInt16,ByRef valueb As UInt16)	
	Public Declare Function BTICard_TickTimerStart Lib "BTICARD.DLL" Alias "_BTICard_TickTimerStart@4" (ByVal milliseconds As Int32) As Int32	
	Public Declare Function BTICard_TickTimerValid Lib "BTICARD.DLL" Alias "_BTICard_TickTimerValid@4" (ByVal timer As Int32) As Int32	
	Public Declare Function BTICard_Timer64Rd Lib "BTICARD.DLL" Alias "_BTICard_Timer64Rd@12" (ByRef valueh As UInt32,ByRef valuel As UInt32,ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_Timer64Wr Lib "BTICARD.DLL" Alias "_BTICard_Timer64Wr@12" (ByVal valueh As UInt32,ByVal valuel As UInt32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_TimerClear Lib "BTICARD.DLL" Alias "_BTICard_TimerClear@4" (ByVal handleval As UInt32)	
	Public Declare Function BTICard_TimerRd Lib "BTICARD.DLL" Alias "_BTICard_TimerRd@4" (ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTICard_TimerResolution Lib "BTICARD.DLL" Alias "_BTICard_TimerResolution@8" (ByVal timerresol As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTICard_TimerResolutionEx Lib "BTICARD.DLL" Alias "_BTICard_TimerResolutionEx@8" (ByVal timershift As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTICard_TimerStatus Lib "BTICARD.DLL" Alias "_BTICard_TimerStatus@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Sub BTICard_TimerWr Lib "BTICARD.DLL" Alias "_BTICard_TimerWr@8" (ByVal value As UInt32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_ValAsciiCmpi Lib "BTICARD.DLL" Alias "_BTICard_ValAsciiCmpi@8" (ByRef str1 As string,ByRef str2 As string) As Int32	
	Public Declare Function BTICard_ValAsciiCpy Lib "BTICARD.DLL" Alias "_BTICard_ValAsciiCpy@12" (ByRef strdest As string,ByRef strsrc As string,ByVal count As Int32) As UInt32	
	Public Declare Sub BTICard_ValAsciiTrimLead Lib "BTICARD.DLL" Alias "_BTICard_ValAsciiTrimLead@4" (ByRef buf As string)	
	Public Declare Sub BTICard_ValAsciiTrimTrail Lib "BTICARD.DLL" Alias "_BTICard_ValAsciiTrimTrail@4" (ByRef buf As string)	
	Public Declare Function BTICard_ValFromAscii Lib "BTICARD.DLL" Alias "_BTICard_ValFromAscii@8" (ByRef asciistr As string,ByVal radixval As Int32) As UInt32	
	Public Declare Function BTICard_ValGetBits Lib "BTICARD.DLL" Alias "_BTICard_ValGetBits@12" (ByVal oldvalue As UInt32,ByVal startbit As Int32,ByVal endbit As Int32) As UInt32	
	Public Declare Function BTICard_ValIncAscii Lib "BTICARD.DLL" Alias "_BTICard_ValIncAscii@4" (ByRef asciistr As string) As UInt32	
	Public Declare Function BTICard_ValInccAscii Lib "BTICARD.DLL" Alias "_BTICard_ValInccAscii@4" (ByRef asciistr As string) As UInt32	
	Public Declare Function BTICard_ValIsLower Lib "BTICARD.DLL" Alias "_BTICard_ValIsLower@4" (ByVal value As Int32) As Int32	
	Public Declare Function BTICard_ValLenAscii Lib "BTICARD.DLL" Alias "_BTICard_ValLenAscii@8" (ByVal numbits As Int32,ByVal radixval As Int32) As Int32	
	Public Declare Function BTICard_ValPutBits Lib "BTICARD.DLL" Alias "_BTICard_ValPutBits@16" (ByVal oldvalue As UInt32,ByVal newfld As UInt32,ByVal startbit As Int32,ByVal endbit As Int32) As UInt32	
	Public Declare Function BTICard_ValToAscii Lib "BTICARD.DLL" Alias "_BTICard_ValToAscii@16" (ByVal value As UInt32,ByRef asciistr As string,ByVal numbits As Int32,ByVal radixval As Int32) As UInt32	
	Public Declare Function BTICard_ValToUpper Lib "BTICARD.DLL" Alias "_BTICard_ValToUpper@4" (ByVal value As Int32) As Int32	
	Public Declare Function BTICard_VARRdL Lib "BTICARD.DLL" Alias "_BTICard_VARRdL@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt32	
	Public Declare Sub BTICard_VARRdsW Lib "BTICARD.DLL" Alias "_BTICard_VARRdsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTICard_VARRdW Lib "BTICARD.DLL" Alias "_BTICard_VARRdW@8" (ByVal addrval As UInt16,ByVal handleval As UInt32) As UInt16	
	Public Declare Sub BTICard_VARWrL Lib "BTICARD.DLL" Alias "_BTICard_VARWrL@12" (ByVal value As UInt32,ByVal addrval As UInt16,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_VARWrsW Lib "BTICARD.DLL" Alias "_BTICard_VARWrsW@16" (ByRef valueptr As UInt16,ByVal addrval As UInt16,ByVal countval As Int32,ByVal handleval As UInt32)	
	Public Declare Sub BTICard_VARWrW Lib "BTICARD.DLL" Alias "_BTICard_VARWrW@12" (ByVal value As UInt16,ByVal addrval As UInt16,ByVal handleval As UInt32)	

	'/**
	'*
	'*  External definitions
	'*
	'*  Note: To operate the BUSBox in serial (RS-232) mode, set
	'*  the BUSBox_SerialMode = TRUE.  Optionally, you can set the
	'*  BUSBox_BaudRate = baudvalue, but this defaults to the 
	'*  suggested 115200 baud.
	'*
	'**/

	Public BUSBox_SerialMode As Int32	
	Public BUSBox_BaudRate As Int32	

	'/**
	'*
	'*  Core number constants
	'*
	'**/

	Public Const COREA As UInt32 = &H0000	'//Selects Core A
	Public Const COREB As UInt32 = &H0001	'//Selects Core B
	Public Const COREC As UInt32 = &H0002	'//Selects Core C
	Public Const CORED As UInt32 = &H0003	'//Selects Core D

	'/**
	'*
	'*  Sequential Record configuration options
	'*
	'**/

	Public Const SEQCFG_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const SEQCFG_FILLHALT As UInt32 = &H00000000	'//Enable sequential record in fill and halt mode (default)
	Public Const SEQCFG_DISABLE As UInt32 = &H00000001	'//Disable sequential record
	Public Const SEQCFG_CONTINUOUS As UInt32 = &H00000002	'//Enable sequential record in continuous mode
	Public Const SEQCFG_DMA As UInt32 = &H00000004	'//Enable monitor in dma mode
	Public Const SEQCFG_FREE As UInt32 = &H00000008	'//Enable sequential record in free mode
	Public Const SEQCFG_DELTA As UInt32 = &H00000010	'//Enable sequential record in delta mode
	Public Const SEQCFG_INTERVAL As UInt32 = &H00000020	'//Enable sequential record in interval mode
	Public Const SEQCFG_NOLOGFULL As UInt32 = &H00000000	'//Do not generate event log when sequential record is full (default)
	Public Const SEQCFG_LOGFULL As UInt32 = &H00001000	'//Generate event log when sequential record is full
	Public Const SEQCFG_NOLOGFREQ As UInt32 = &H00000000	'//Do not generate event logs at a user specified frequency (default)
	Public Const SEQCFG_LOGFREQ As UInt32 = &H00002000	'//Generate event logs at user specified frequency
	Public Const SEQCFG_16K As UInt32 = &H00000000	'//Allocate a 16K sequential record buffer (default)
	Public Const SEQCFG_ALLAVAIL As UInt32 = &H01000000	'//Allocate all available memory to a sequential record buffer
	Public Const SEQCFG_32K As UInt32 = &H02000000	'//Allocate a 32K sequential record buffer
	Public Const SEQCFG_64K As UInt32 = &H04000000	'//Allocate a 64K sequential record buffer
	Public Const SEQCFG_128K As UInt32 = &H08000000	'//Allocate a 128K sequential record buffer

	'/**
	'*
	'*  Sequential Record type fields
	'*
	'**/

	Public Const SEQTYPE_MASK As UInt32 = &H00FF	'//Sequential record type mask value
	Public Const SEQTYPE_429 As UInt32 = &H0001	'//Sequential record type is ARINC 429
	Public Const SEQTYPE_717 As UInt32 = &H0002	'//Sequential record type is ARINC 717
	Public Const SEQTYPE_1553 As UInt32 = &H0003	'//Sequential record type is MIL-STD-1553
	Public Const SEQTYPE_708 As UInt32 = &H0004	'//Sequential record type is ARINC 708
	Public Const SEQTYPE_USER As UInt32 = &H0005	'//Sequential record type is User Defined
	Public Const SEQTYPE_CSDB As UInt32 = &H0006	'//Sequential record type is CSDB
	Public Const SEQTYPE_DIO As UInt32 = &H0007	'//Sequential record type is DIO
	Public Const SEQTYPE_RESTART As UInt32 = &H00FF	'//Sequential record type is Restart

	'/**
	'*
	'*  Sequential Record version fields
	'*
	'**/

	Public Const SEQVER_MASK As UInt32 = &HFF00	'//Sequential record version mask value
	Public Const SEQVER_0 As UInt32 = &H0000	'//Sequential record version number is 0
	Public Const SEQVER_1 As UInt32 = &H0100	'//Sequential record version number is 1

	'/**
	'*
	'*  Event log list configuration options
	'*
	'**/

	Public Const LOGCFG_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const LOGCFG_ENABLE As UInt32 = &H00000000	'//Enable event log list (default)
	Public Const LOGCFG_DISABLE As UInt32 = &H00000001	'//Disable event log list

	'/**
	'*
	'*  IRIG timer configuration options
	'*
	'**/

	Public Const IRIGCFG_DEFAULT As UInt32 = &H00000000	'//Select all default settings
	Public Const IRIGCFG_ENABLE As UInt32 = &H00000000	'//Enable IRIG timer (default)
	Public Const IRIGCFG_DISABLE As UInt32 = &H00000001	'//Disable IRIG timer
	Public Const IRIGCFG_SPEEDB As UInt32 = &H00000000	'//Bit rate is IRIGB (default)
	Public Const IRIGCFG_SPEEDA As UInt32 = &H00000002	'//Bit rate is IRIGA
	Public Const IRIGCFG_INTERNAL As UInt32 = &H00000000	'//IRIG timer operates internally (default)
	Public Const IRIGCFG_EXTERNAL As UInt32 = &H00000004	'//IRIG timer operates externally
	Public Const IRIGCFG_SLAVE As UInt32 = &H00000000	'//IRIG timer is a slave  / receiver (default)
	Public Const IRIGCFG_MASTER As UInt32 = &H00000008	'//IRIG timer is a master / transmitter
	Public Const IRIGCFG_PPS As UInt32 = &H00000010	'//IRIG timer operates in PPS mode (rcv/xmt)
	Public Const IRIGCFG_PWM As UInt32 = &H00000000	'//IRIG timer uses pulse width modulated signaling (rcv/xmt) (default)
	Public Const IRIGCFG_AM As UInt32 = &H00000020	'//IRIG timer uses amplitude modulated signaling (rcv only hw dependant)

	'/**
	'*
	'*  IRIG timer field definitions
	'*
	'**/

	Public Const IRIGFIELD_USECLSB As UInt32 = &H0000	'//Microseconds LSB in timestamp field
	Public Const IRIGFIELD_USECMSB As UInt32 = &H000B	'//Microseconds MSB in timestamp field
	Public Const IRIGFIELD_MSECLSB As UInt32 = &H000C	'//Milliseconds LSB in timestamp field
	Public Const IRIGFIELD_MSECMSB As UInt32 = &H0017	'//Milliseconds MSB in timestamp field
	Public Const IRIGFIELD_SECLSB As UInt32 = &H0018	'//Seconds LSB in timestamp field
	Public Const IRIGFIELD_SECMSB As UInt32 = &H001F	'//Seconds MSB in timestamp field
	Public Const IRIGFIELD_MINLSB As UInt32 = &H0000	'//Minutes LSB in timestamph field
	Public Const IRIGFIELD_MINMSB As UInt32 = &H0007	'//Minutes MSB in timestamph field
	Public Const IRIGFIELD_HRSLSB As UInt32 = &H0008	'//Hours LSB in timestamph field
	Public Const IRIGFIELD_HRSMSB As UInt32 = &H000F	'//Hours MSB in timestamph field
	Public Const IRIGFIELD_DAYLSB As UInt32 = &H0010	'//Days LSB in timestamph field
	Public Const IRIGFIELD_DAYMSB As UInt32 = &H001B	'//Days MSB in timestamph field

	'/**
	'*
	'*  C54x Global Registers
	'*
	'**/

	Public Const C54_GREG_IMR As UInt32 = &H0000	'//Interrupt mask register
	Public Const C54_GREG_IFR As UInt32 = &H0001	'//Interrupt flag register
	Public Const C54_GREG_ST0 As UInt32 = &H0006	'//Status register 0
	Public Const C54_GREG_ST1 As UInt32 = &H0007	'//Status register 1
	Public Const C54_GREG_AL As UInt32 = &H0008	'//Accumulator A low word (bits 15-00)
	Public Const C54_GREG_AH As UInt32 = &H0009	'//Accumulator A high word (bits 31-16)
	Public Const C54_GREG_AG As UInt32 = &H000A	'//Accumulator A guars bits (bits 39-32)
	Public Const C54_GREG_BL As UInt32 = &H000B	'//Accumulator B low word (bits 15-00)
	Public Const C54_GREG_BH As UInt32 = &H000C	'//Accumulator B high word (bits 31-16)
	Public Const C54_GREG_BG As UInt32 = &H000D	'//Accumulator B guard bits (bits 39-32
	Public Const C54_GREG_T As UInt32 = &H000E	'//Temporary register
	Public Const C54_GREG_TRN As UInt32 = &H000F	'//Transition register
	Public Const C54_GREG_AR0 As UInt32 = &H0010	'//Auxilliary register 0
	Public Const C54_GREG_AR1 As UInt32 = &H0011	'//Auxilliary register 1
	Public Const C54_GREG_AR2 As UInt32 = &H0012	'//Auxilliary register 2
	Public Const C54_GREG_AR3 As UInt32 = &H0013	'//Auxilliary register 3
	Public Const C54_GREG_AR4 As UInt32 = &H0014	'//Auxilliary register 4
	Public Const C54_GREG_AR5 As UInt32 = &H0015	'//Auxilliary register 5
	Public Const C54_GREG_AR6 As UInt32 = &H0016	'//Auxilliary register 6
	Public Const C54_GREG_AR7 As UInt32 = &H0017	'//Auxilliary register 7
	Public Const C54_GREG_SP As UInt32 = &H0018	'//Stack pointer
	Public Const C54_GREG_BK As UInt32 = &H0019	'//Circular-buffer size register
	Public Const C54_GREG_BRC As UInt32 = &H001A	'//Block-repeat counter
	Public Const C54_GREG_RSA As UInt32 = &H001B	'//Block-repeat start address
	Public Const C54_GREG_REA As UInt32 = &H001C	'//Block-repeat end address
	Public Const C54_GREG_PMST As UInt32 = &H001D	'//Processor mode status register
	Public Const C54_GREG_XPC As UInt32 = &H001E	'//Program counter extension register
	Public Const C54_GREG_DRR20 As UInt32 = &H0020	'//McBSP0 data receive register high
	Public Const C54_GREG_DRR10 As UInt32 = &H0021	'//McBSP0 data receive register low
	Public Const C54_GREG_DXR20 As UInt32 = &H0022	'//McBSP0 data transmit register high
	Public Const C54_GREG_DXR10 As UInt32 = &H0023	'//McBSP0 data transmit register low
	Public Const C54_GREG_TIM As UInt32 = &H0024	'//Timer count register
	Public Const C54_GREG_PRD As UInt32 = &H0025	'//Timer period register
	Public Const C54_GREG_TCR As UInt32 = &H0026	'//Timer control register
	Public Const C54_GREG_SWWSR As UInt32 = &H0028	'//External interface software wait-state register
	Public Const C54_GREG_BSCR As UInt32 = &H0029	'//External interface bank-switching control register
	Public Const C54_GREG_SWCR As UInt32 = &H002B	'//Software wait-state control register
	Public Const C54_GREG_HPIC As UInt32 = &H002C	'//Host port interface control register
	Public Const C54_GREG_DRR22 As UInt32 = &H0030	'//McBSP2 data receive register high
	Public Const C54_GREG_DRR12 As UInt32 = &H0031	'//McBSP2 data receive register low
	Public Const C54_GREG_DXR22 As UInt32 = &H0032	'//McBSP2 data transmit register high
	Public Const C54_GREG_DXR12 As UInt32 = &H0033	'//McBSP2 data transmit register low
	Public Const C54_GREG_SPSA2 As UInt32 = &H0034	'//McBSP2 sub-address register
	Public Const C54_GREG_SPDR2 As UInt32 = &H0035	'//McBSP2 sub-address data register
	Public Const C54_GREG_SPSA0 As UInt32 = &H0038	'//McBSP0 sub-address register
	Public Const C54_GREG_SPDR0 As UInt32 = &H0039	'//McBSP0 sub-address data register
	Public Const C54_GREG_DRR21 As UInt32 = &H0040	'//McBSP1 data receive register high
	Public Const C54_GREG_DRR11 As UInt32 = &H0041	'//McBSP1 data receive register low
	Public Const C54_GREG_DXR21 As UInt32 = &H0042	'//McBSP1 data transmit register high
	Public Const C54_GREG_DXR11 As UInt32 = &H0043	'//McBSP1 data transmit register low
	Public Const C54_GREG_SPSA1 As UInt32 = &H0048	'//McBSP1 sub-address register
	Public Const C54_GREG_SPDR1 As UInt32 = &H0049	'//McBSP1 sub-address data register
	Public Const C54_GREG_DMPREC As UInt32 = &H0054	'//DMA channel priority and enable control
	Public Const C54_GREG_DMSBAR As UInt32 = &H0055	'//DMA channel sub-address register
	Public Const C54_GREG_DMADI As UInt32 = &H0056	'//DMA channel sub-address data with increment
	Public Const C54_GREG_DMADN As UInt32 = &H0057	'//DMA channel sub-address data without increment
	Public Const C54_GREG_CLKMD As UInt32 = &H0058	'//Clock-mode register

	'/**
	'*
	'*  Event types.
	'*
	'**/

	Public Const EVENTTYPE_1553MSG As UInt32 = &H0001	'//MIL-STD-1553 message
	Public Const EVENTTYPE_1553OPCODE As UInt32 = &H0002	'//MIL-STD-1553 event log opcode
	Public Const EVENTTYPE_1553HALT As UInt32 = &H0003	'//MIL-STD-1553 schedule halt
	Public Const EVENTTYPE_1553PAUSE As UInt32 = &H0004	'//MIL-STD-1553 schedule pause
	Public Const EVENTTYPE_1553LIST As UInt32 = &H0005	'//MIL-STD-1553 list buffer empty/full
	Public Const EVENTTYPE_1553SERIAL As UInt32 = &H0006	'//MIL-STD-1553 serial empty
	Public Const EVENTTYPE_429MSG As UInt32 = &H0011	'//ARINC 429 message
	Public Const EVENTTYPE_429OPCODE As UInt32 = &H0012	'//ARINC 429 event log opcode
	Public Const EVENTTYPE_429HALT As UInt32 = &H0013	'//ARINC 429 schedule halt
	Public Const EVENTTYPE_429PAUSE As UInt32 = &H0014	'//ARINC 429 schedule pause
	Public Const EVENTTYPE_429LIST As UInt32 = &H0015	'//ARINC 429 list buffer empty/full
	Public Const EVENTTYPE_429ERR As UInt32 = &H0016	'//ARINC 429 decoder error detected
	Public Const EVENTTYPE_717WORD As UInt32 = &H0021	'//ARINC 717 word received
	Public Const EVENTTYPE_717SUBFRM As UInt32 = &H0022	'//ARINC 717 sub frame completed
	Public Const EVENTTYPE_717SYNCERR As UInt32 = &H0023	'//ARINC 717 receive channel lost synchronization
	Public Const EVENTTYPE_708MSG As UInt32 = &H0031	'//ARINC 708 message
	Public Const EVENTTYPE_SEQFULL As UInt32 = &H0041	'//Sequential record full
	Public Const EVENTTYPE_SEQFREQ As UInt32 = &H0042	'//Sequential record frequency
	Public Const EVENTTYPE_422TXTHRESHOLD As UInt32 = &H0051	'//RS-422 TX under threshold
	Public Const EVENTTYPE_422TXFIFO As UInt32 = &H0052	'//RS-422 TX underflow
	Public Const EVENTTYPE_422RXTHRESHOLD As UInt32 = &H0053	'//RS-422 RX over threshold
	Public Const EVENTTYPE_422RXFIFO As UInt32 = &H0054	'//RS-422 RX overflow
	Public Const EVENTTYPE_422RXERROR As UInt32 = &H0055	'//RS-422 RX error
	Public Const EVENTTYPE_CSDBMSG As UInt32 = &H0058	'//CSDB message
	Public Const EVENTTYPE_CSDBOPCODE As UInt32 = &H0059	'//CSDB event log opcode
	Public Const EVENTTYPE_CSDBHALT As UInt32 = &H005A	'//CSDB schedule halt
	Public Const EVENTTYPE_CSDBPAUSE As UInt32 = &H005B	'//CSDB schedule pause
	Public Const EVENTTYPE_CSDBLIST As UInt32 = &H005C	'//CSDB list buffer empty/full
	Public Const EVENTTYPE_CSDBERR As UInt32 = &H005D	'//CSDB decoder error detected
	Public Const EVENTTYPE_CSDBSYNCERR As UInt32 = &H005E	'//CSDB receive channel lost synchronization
	Public Const EVENTTYPE_DIOEDGE As UInt32 = &H0060	'//DIO edge event
	Public Const EVENTTYPE_DIOFAULT As UInt32 = &H0061	'//DIO fault event

	'/**
	'*
	'*  Card Info types
	'*
	'**/

	Public Const INFOTYPE_PLAT As UInt32 = &H0001	'//Returns the platform type
	Public Const INFOTYPE_PROD As UInt32 = &H0002	'//Returns the product type
	Public Const INFOTYPE_GEN As UInt32 = &H0003	'//Returns the generation number
	Public Const INFOTYPE_1553COUNT As UInt32 = &H0004	'//Returns the 1553 channel count
	Public Const INFOTYPE_1553SIZE As UInt32 = &H0005	'//Returns the 1553 channel size
	Public Const INFOTYPE_429COUNT As UInt32 = &H0006	'//Returns the 429 channel count
	Public Const INFOTYPE_429SIZE As UInt32 = &H0007	'//Returns the 429 channel size
	Public Const INFOTYPE_717COUNT As UInt32 = &H0008	'//Returns the 717 channel count
	Public Const INFOTYPE_717SIZE As UInt32 = &H0009	'//Returns the 717 channel size
	Public Const INFOTYPE_708COUNT As UInt32 = &H000A	'//Returns the 708 channel count
	Public Const INFOTYPE_708SIZE As UInt32 = &H000B	'//Returns the 708 channel size
	Public Const INFOTYPE_VERSION As UInt32 = &H000C	'//Returns the version number
    Public Const INFOTYPE_DATE As UInt32 = &HD          '//Returns the version date
    Public Const INFOTYPE_CHINFO As UInt32 = &HE        '//Returns the channel info
	Public Const INFOTYPE_422COUNT As UInt32 = &H000F	'//Returns the 422 port count
	Public Const INFOTYPE_422SIZE As UInt32 = &H0010	'//Returns the 422 port size
	Public Const INFOTYPE_CSDBCOUNT As UInt32 = &H0011	'//Returns the CSDB channel count
	Public Const INFOTYPE_CSDBSIZE As UInt32 = &H0012	'//Returns the CSDB channel size
	Public Const INFOTYPE_DIOCOUNT As UInt32 = &H0013	'//Returns the DIO bank count
    Public Const INFOTYPE_DIOSIZE As UInt32 = &H14      '//Returns the DIO bank size
    Public Const INFOTYPE_HWGEN As UInt32 = &H15        '//Returns the Hardware Generation

	'/**
	'*
	'*  Co-Processor Info types
	'*
	'**/

	Public Const COPROCINFO_PLAT As UInt32 = &H0001	'//Returns the platform type
	Public Const COPROCINFO_PROD As UInt32 = &H0002	'//Returns the product type
	Public Const COPROCINFO_GEN As UInt32 = &H0003	'//Returns the generation number
	Public Const COPROCINFO_VERSION As UInt32 = &H0004	'//Returns the version number (major.minor)
	Public Const COPROCINFO_DATE As UInt32 = &H0005	'//Returns the version date
	Public Const COPROCINFO_CISADDR As UInt32 = &H0006	'//Returns the CIS address
	Public Const COPROCINFO_DMA As UInt32 = &H0007	'//Returns whether or not CoProc supports DMA mode
	Public Const COPROCINFO_VERSIONEX As UInt32 = &H0009	'//Returns the version number (major.minor.minorminor)

	'/**
	'*
	'*  CIS types
	'*
	'**/

	Public Const CISTYPE_CARD As UInt32 = &H0001	'//Select card CIS
	Public Const CISTYPE_IOMODULE As UInt32 = &H0002	'//Select I/O module CIS
	Public Const CISTYPE_PLX As UInt32 = &H0003	'//Select PLX EEPROM
	Public Const CISTYPE_INFO As UInt32 = &H0004	'//Select Info module CIS

	'/**
	'*
	'*  Handle Info types
	'*
	'**/

	Public Const HANDINFO_CORENUM As UInt32 = &H0001	'//Returns the Handle Core number

	'/**
	'*
	'*  Trigger flags
	'*
	'**/

	Public Const TRIGMASK_TRIGA As UInt32 = &H0001	'//Selects trigger line A
	Public Const TRIGMASK_TRIGB As UInt32 = &H0002	'//Selects trigger line B
	Public Const TRIGMASK_TRIGC As UInt32 = &H0004	'//Selects trigger line C
	Public Const TRIGVAL_TRIGAOFF As UInt32 = &H0000	'//Tests for trigger line A inactive
	Public Const TRIGVAL_TRIGAON As UInt32 = &H0001	'//Tests for trigger line A active
	Public Const TRIGVAL_TRIGBOFF As UInt32 = &H0000	'//Tests for trigger line B inactive
	Public Const TRIGVAL_TRIGBON As UInt32 = &H0002	'//Tests for trigger line B active
	Public Const TRIGVAL_TRIGCOFF As UInt32 = &H0000	'//Tests for trigger line C inactive
	Public Const TRIGVAL_TRIGCON As UInt32 = &H0004	'//Tests for trigger line C active
	Public Const TRIGPOL_TRIGAL As UInt32 = &H0000	'//Sets active low polarity for trigger line A
	Public Const TRIGPOL_TRIGAH As UInt32 = &H0001	'//Sets active high polarity for trigger line A
	Public Const TRIGPOL_TRIGBL As UInt32 = &H0000	'//Sets active low polarity for trigger line B
	Public Const TRIGPOL_TRIGBH As UInt32 = &H0002	'//Sets active high polarity for trigger line B
	Public Const TRIGPOL_TRIGCL As UInt32 = &H0000	'//Sets active low polarity for trigger line C
	Public Const TRIGPOL_TRIGCH As UInt32 = &H0004	'//Sets active high polarity for trigger line C

	'/**
	'*
	'*  Sync flags
	'*
	'**/

	Public Const SYNCMASK_SYNCA As UInt32 = &H0001	'//Selects sync line A
	Public Const SYNCMASK_SYNCB As UInt32 = &H0002	'//Selects sync line B
	Public Const SYNCMASK_SYNCC As UInt32 = &H0004	'//Selects sync line C
	Public Const SYNCPOL_SYNCAL As UInt32 = &H0000	'//Sets active low polarity for sync line A
	Public Const SYNCPOL_SYNCAH As UInt32 = &H0001	'//Sets active high polarity for sync line A
	Public Const SYNCPOL_SYNCBL As UInt32 = &H0000	'//Sets active low polarity for sync line B
	Public Const SYNCPOL_SYNCBH As UInt32 = &H0002	'//Sets active high polarity for sync line B
	Public Const SYNCPOL_SYNCCL As UInt32 = &H0000	'//Sets active low polarity for sync line C
	Public Const SYNCPOL_SYNCCH As UInt32 = &H0004	'//Sets active high polarity for sync line C

	'/**
	'*
	'*  Heap flags.
	'*
	'**/

	Public Const HEAPCFG_DEFAULT As UInt32 = &H0000	'//Block is allocated within page
	Public Const HEAPCFG_TEST As UInt32 = &H0001	'//Returns address but doesn't make it permanent
	Public Const HEAPCFG_NULL As UInt32 = &H0002	'//Returns address but doesn't mark it as in use
	Public Const HEAPCFG_SPAN As UInt32 = &H0004	'//Block can span pages
	Public Const HEAPCFG_QUICK As UInt32 = &H0008	'//Does a quick allocation
	Public Const HEAPCFG_NOALIGN As UInt32 = &H0010	'//Relaxes alignment rules to help fit
	Public Const HEAPSECT_SRAM As UInt32 = &H0000	'//Heap section for primary SRAM

	'/**
	'*
	'*  Timer resolutions.
	'*
	'**/

	Public Const TIMERRESOL_1US As Int32 = 1	'//1us timer resolution 1:11:34 range
	Public Const TIMERRESOL_16US As Int32 = 2	'//16us timer resolution 19:05:19 range
	Public Const TIMERRESOL_1024US As Int32 = 3	'//1024us timer resolution 50 day range

	'/**
	'*
	'*  Timer status.
	'*
	'**/

	Public Const TIMETAG_FORMAT_BIN As Int32 = 0	'//Timetag will be in binary format
	Public Const TIMETAG_FORMAT_BCD As Int32 = 1	'//Timetag will be in BCD format

	'/**
	'*
	'*  Interval calculation modes.
	'*
	'**/

	Public Const INTERVALMODE_CLOSEST As Int32 = 1	'//Finds interval closest to value specified
	Public Const INTERVALMODE_LESS As Int32 = 2	'//Finds closest interval less than value specified
	Public Const INTERVALMODE_GREATER As Int32 = 3	'//Finds closest interval more than value specified

	'/**
	'*
	'*  Test flags.
	'*
	'**/

	Public Const TEST_LEVEL_0 As Int32 = 0	'//Test I/O interface
	Public Const TEST_LEVEL_1 As Int32 = 1	'//Test memory interface
	Public Const TEST_LEVEL_2 As Int32 = 2	'//Test communication process
	Public Const TEST_LEVEL_3 As Int32 = 3	'//Test bus transceiver

	'/**
	'*
	'*  Status flags.
	'*
	'**/

	Public Const STAT_EMPTY As Int32 = 0	'//Buffer is empty
	Public Const STAT_PARTIAL As Int32 = 1	'//Buffer is partially filled
	Public Const STAT_FULL As Int32 = 2	'//Buffer is full
	Public Const STAT_OFF As Int32 = 3	'//Buffer is off

	'/**
	'*
	'*  Other flags.
	'*
	'**/

	Public Const RCV As Int32 = 0	
	Public Const XMT As Int32 = 1	

	'/**
	'*
	'*  Error types.
	'*
	'**/

	Public Const ERR_NONE As Int32 = 0	'//No error
	Public Const ERR_UNKNOWN As Int32 = -1	'//An unexpected error occurred
	Public Const ERR_BADVER As Int32 = -2	'//A bad version was encountered
	Public Const ERR_BADPTR As Int32 = -3	'//A bad pointer was passed
	Public Const ERR_NOCORE As Int32 = -4	'//The specified core number doesn't exist
	Public Const ERR_BADPARAMS As Int32 = -11	'//CardOpen() called with bad parameters
	Public Const ERR_NOHANDLES As Int32 = -12	'//CardOpen() already has allocated too many handles
	Public Const ERR_NOCARD As Int32 = -13	'//CardOpen() could not find a L43 card at the specified address
	Public Const ERR_NOIO As Int32 = -14	'//CardOpen() could not find the I/O ports
	Public Const ERR_NOMEM As Int32 = -15	'//CardOpen() could not find the memory
	Public Const ERR_BAD16BIT As Int32 = -16	'//Card is conflicting with another 16-bit card
	Public Const ERR_WRONGMODEL As Int32 = -17	'//Card does not support this feature
	Public Const ERR_NOSEL As Int32 = -18	'//CardOpen() could not allocate a memory selector
	Public Const ERR_LOCK As Int32 = -19	'//The communication process is locked up
	Public Const ERR_TOOMANY As Int32 = -20	'//Too many channels have been configured
	Public Const ERR_BADHANDLE As Int32 = -21	'//A bad handle was specified
	Public Const ERR_GOODHANDLE As Int32 = -22	'//The handle is still valid and should not be destroyed
	Public Const ERR_NOTCHAN As Int32 = -23	'//Not a valid channel
	Public Const ERR_NOTXMT As Int32 = -24	'//The Transmitter has not been configured
	Public Const ERR_NOTRCV As Int32 = -25	'//The Receiver has not been configured
	Public Const ERR_NOTSEQ As Int32 = -26	'//The Sequential Record has not been configured
	Public Const ERR_ALLOC As Int32 = -27	'//There is not enough memory to allocate
	Public Const ERR_VXD As Int32 = -28	'//An error occurred in the VXD
	Public Const ERR_BADLABEL As Int32 = -29	'//The specified label value is not valid
	Public Const ERR_BADSDI As Int32 = -30	'//The specified sdi value is not valid
	Public Const ERR_BADMSG As Int32 = -31	'//The specified command block is not a message block
	Public Const ERR_BADSCHNDX As Int32 = -32	'//Specified command index is out of range
	Public Const ERR_BUFSIZE As Int32 = -33	'//Insufficient space in user buffer
	Public Const ERR_NOCONFIG As Int32 = -34	'//The card has not been properly configured
	Public Const ERR_CONFLICTS As Int32 = -35	'//Unable to resolve conflicts
	Public Const ERR_RANGE As Int32 = -36	'//Schedule is out of range
	Public Const ERR_FACTOR As Int32 = -37	'//A bad factor value was specified
	Public Const ERR_NOIOBOOT As Int32 = -40	'//Could not talk to IO Boot port of DSP
	Public Const ERR_BOOTFULL As Int32 = -41	'//No space to add boot code
	Public Const ERR_BOOTNUM As Int32 = -42	'//There is no boot code with the specified number
	Public Const ERR_ACCESS As Int32 = -43	'//Unable to write to access register
	Public Const ERR_ROMVERIFY As Int32 = -44	'//Unable to verify the value written to the ROM
	Public Const ERR_COUNT As Int32 = -45	'//An invalid count was specified
	Public Const ERR_CRC As Int32 = -46	'//There was a bad checksum in the HEX file
	Public Const ERR_FNAME As Int32 = -47	'//Bad filenames were specified
	Public Const ERR_FRDWR As Int32 = -48	'//There was an error reading or writing the HEX file
	Public Const ERR_HEX As Int32 = -49	'//There was a bad hex character in the HEX file
	Public Const ERR_INDEX As Int32 = -51	'//The command block index was invalid or the schedule is full
	Public Const ERR_NOMSGS As Int32 = -52	'//No messages specified
	Public Const ERR_TYPE As Int32 = -54	'//There was a bad type value in the HEX file
	Public Const ERR_ZEROLEN As Int32 = -55	'//Zero length was specified
	Public Const ERR_BADADDRESS As Int32 = -56	'//A bad address was specified
	Public Const ERR_MSGNDX As Int32 = -57	'//A bad message index was specified
	Public Const ERR_BADTA As Int32 = -60	'//A bad terminal address was specified
	Public Const ERR_BADFRAME As Int32 = -61	'//A bad frame time was specified
	Public Const ERR_NOTBC As Int32 = -62	'//The BC has not been configured
	Public Const ERR_NOTRT As Int32 = -63	'//The RT has not been configured
	Public Const ERR_NOTMON As Int32 = -64	'//The monitor has not been configured
	Public Const ERR_SELFIOFAIL As Int32 = -71	'//I/O selftest failed
	Public Const ERR_SELFMEMFAIL As Int32 = -72	'//Memory selftest failed
	Public Const ERR_SELFCOMMFAIL As Int32 = -73	'//Communication selftest failed
	Public Const ERR_SELFXMTFAIL As Int32 = -74	'//Transmit selftest failed
	Public Const ERR_PLXBUG As Int32 = -75	'//PLX bug is causing problems
	Public Const ERR_NOTSUPPORTED As Int32 = -76	'//Base class does not support feature
	Public Const ERR_DLL As Int32 = -77	'//A required DLL is missing
	Public Const ERR_SEQTYPE As Int32 = -80	'//Invalid sequential record type value
	Public Const ERR_SEQNEXT As Int32 = -81	'//Next sequential record does not exist
	Public Const ERR_SEQFINDINFO As Int32 = -82	'//The SEQFINDINFO structure is not valid
	Public Const ERR_SEQBASEPTR As Int32 = -83	'//The base pointer passed is invalid
	Public Const ERR_SEQMORE As Int32 = -84	'//More (extended) record data does not exist
	Public Const ERR_TIMEOUT As Int32 = -90	'//Function timed out waiting for data
	Public Const ERR_SUBFRMNUM As Int32 = -101	'//Invalid SubFrame number was specified
	Public Const ERR_WORDNUM As Int32 = -102	'//Invalid Word number was specified
	Public Const ERR_NOTINSYNC As Int32 = -103	'//Not Synchronized to databus
	Public Const ERR_SUPERFRM As Int32 = -104	'//SuperFrame not configured
	Public Const ERR_SUPERFRMNUM As Int32 = -105	'//Invalid SuperFrame number was specified

End Module
