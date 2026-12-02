Imports System
Imports System.Runtime.InteropServices

Module BTIDIOVB

	'/**
	'*
	'*  BTIDIO WIN32 DRIVER  Version 1.1.2  (03/02/2010)
	'*  Copyright (c) 2005-2010
	'*  Ballard Technology, Inc.
	'*  www.ballardtech.com
	'*  support@ballardtech.com
	'*  ALL RIGHTS RESERVED
	'*
    '*  NAME:   BTIDIONET.VB -- 32-bit VB.NET
    '*                          BTIDIO Driver Include Header File.
	'*
	'**/

	'/**
	'*
	'*  BTIDIO Driver functions.
	'*
	'**/

    Public Declare Function BTIDIO_BankConfig Lib "BTIDIO.DLL" Alias "_BTIDIO_BankConfig@20" (ByVal configval As UInt32, ByVal threshold As UInt16, ByVal samplerate As UInt16, ByVal banknum As Int32, ByVal handleval As UInt32) As Int32
	Public Declare Sub BTIDIO_BankFaultClr Lib "BTIDIO.DLL" Alias "_BTIDIO_BankFaultClr@12" (ByVal mask As byte,ByVal banknum As Int32,ByVal handleval As UInt32)	
	Public Declare Function BTIDIO_BankFaultRd Lib "BTIDIO.DLL" Alias "_BTIDIO_BankFaultRd@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As byte	
	Public Declare Function BTIDIO_BankIsDIO Lib "BTIDIO.DLL" Alias "_BTIDIO_BankIsDIO@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_BankRd Lib "BTIDIO.DLL" Alias "_BTIDIO_BankRd@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As byte	
	Public Declare Function BTIDIO_BankStart Lib "BTIDIO.DLL" Alias "_BTIDIO_BankStart@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_BankStop Lib "BTIDIO.DLL" Alias "_BTIDIO_BankStop@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_BankWr Lib "BTIDIO.DLL" Alias "_BTIDIO_BankWr@12" (ByVal value As byte,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_BankWrMask Lib "BTIDIO.DLL" Alias "_BTIDIO_BankWrMask@16" (ByVal value As byte,ByVal mask As byte,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_DiscreteConfig Lib "BTIDIO.DLL" Alias "_BTIDIO_DiscreteConfig@16" (ByVal configval As UInt32,ByVal ionum As Int32,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_DiscreteRd Lib "BTIDIO.DLL" Alias "_BTIDIO_DiscreteRd@12" (ByVal ionum As Int32,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_DiscreteWr Lib "BTIDIO.DLL" Alias "_BTIDIO_DiscreteWr@16" (ByVal value As Int32,ByVal ionum As Int32,ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	

	'/**
	'*
	'*  Internal functions used by the BTIDIO Driver.
	'*
	'**/

    Public Declare Function BTIDIO_BankClear Lib "BTIDIO.DLL" Alias "_BTIDIO_BankClear@8" (ByVal banknum As Int32, ByVal handleval As UInt32) As Int32
	Public Declare Function BTIDIO_BankGetCount Lib "BTIDIO.DLL" Alias "_BTIDIO_BankGetCount@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_BankGetInfo Lib "BTIDIO.DLL" Alias "_BTIDIO_BankGetInfo@12" (ByVal infotype As UInt16,ByVal banknum As Int32,ByVal handleval As UInt32) As UInt32	
	Public Declare Function BTIDIO_BankGetSampleRate Lib "BTIDIO.DLL" Alias "_BTIDIO_BankGetSampleRate@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTIDIO_BankGetThreshold Lib "BTIDIO.DLL" Alias "_BTIDIO_BankGetThreshold@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTIDIO_BankSetSampleRate Lib "BTIDIO.DLL" Alias "_BTIDIO_BankSetSampleRate@12" (ByVal samplerate As UInt16,ByVal banknum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTIDIO_BankSetThreshold Lib "BTIDIO.DLL" Alias "_BTIDIO_BankSetThreshold@12" (ByVal threshold As UInt16,ByVal banknum As Int32,ByVal handleval As UInt32) As UInt16	
	Public Declare Function BTIDIO_DiscreteGetCount Lib "BTIDIO.DLL" Alias "_BTIDIO_DiscreteGetCount@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_DllUsageCount Lib "BTIDIO.DLL" Alias "_BTIDIO_DllUsageCount@0" () As Int32	
	Public Declare Function BTIDIO_GetBankCount Lib "BTIDIO.DLL" Alias "_BTIDIO_GetBankCount@4" (ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_IsBank Lib "BTIDIO.DLL" Alias "_BTIDIO_IsBank@8" (ByVal banknum As Int32,ByVal handleval As UInt32) As Int32	
	Public Declare Function BTIDIO_TestProtocol Lib "BTIDIO.DLL" Alias "_BTIDIO_TestProtocol@4" (ByVal handleval As UInt32) As Int32	

	'/**
	'*
	'*  Bank number constants
	'*
	'**/

	Public Const BANKA As UInt16 =  &H0000           '//Bank A
	Public Const BANKB As UInt16 =  &H0001           '//Bank B
	Public Const BANKC As UInt16 =  &H0002           '//Bank C
	Public Const BANKD As UInt16 =  &H0003           '//Bank D

	'/**
	'*
	'*  Bank configuration options
	'*
	'**/

    Public Const BANKCFGDIO_DEFAULT As UInt32 = &H0  '//Select all default settings (in & out) (default)
	Public Const BANKCFGDIO_INPUT As UInt32 = &H00000000	'//Select input mode (in) (default)
	Public Const BANKCFGDIO_OUTPUT As UInt32 = &H00000001	'//Select output mode (out)
	Public Const BANKCFGDIO_INOUT As UInt32 = &H00000002	'//Select concurrent input and output mode (in & out)
	Public Const BANKCFGDIO_SERIES As UInt32 = &H00000000	'//Select series mode (in) (default)
	Public Const BANKCFGDIO_SHUNT As UInt32 = &H00000004	'//Select shunt mode (in)
	Public Const BANKCFGDIO_POLIN_INVOFF As UInt32 = &H00000000	'//Disable polarity inversion for bank input (in) (default)
	Public Const BANKCFGDIO_POLIN_INV As UInt32 = &H00000100	'//Enable polarity inversion for bank input (in)
	Public Const BANKCFGDIO_POLOUT_INVOFF As UInt32 = &H00000000	'//Disable polarity inversion for bank output (out) (default)
	Public Const BANKCFGDIO_POLOUT_INV As UInt32 = &H00000200	'//Enable polarity inversion for bank output (out)
	Public Const BANKCFGDIO_ACTIVE As UInt32 = &H00000000	'//Enable bank activity (in & out) (default)
	Public Const BANKCFGDIO_INACTIVE As UInt32 = &H00000010	'//Disables bank activity (in & out)
	Public Const BANKCFGDIO_SEQSEL As UInt32 = &H00000000	'//Sequential monitoring of selected transitions (in & out) (default)
	Public Const BANKCFGDIO_SEQALL As UInt32 = &H00000020	'//Every transition will be recorded in the Sequential Record (in & out)
	Public Const BANKCFGDIO_NOLOGFAULT As UInt32 = &H00000000	'//No entry will be made in the Event Log List when an output detects a fault (out) (default)
	Public Const BANKCFGDIO_LOGFAULT As UInt32 = &H00000040	'//An entry will be made in the Event Log List when an output detects a fault (out)
	Public Const BANKCFGDIO_NOLOGEDGE As UInt32 = &H00000000	'//No entry will be made in the Event Log List when an input detects an edge (in) (default)
	Public Const BANKCFGDIO_LOGEDGE As UInt32 = &H00000080	'//An entry will be made in the Event Log List when an input detects an edge (in)
	Public Const BANKCFGDIO_LOGALL As UInt32 = &H000000C0	'//An entry will be made in the Event Log List when an input detects an edge and when an output detects a fault (in & out)

	Public Const THRESHOLDDIO_TTL As UInt32 = &H00F0	'//Corresponds to a 1.4V switching threshold (TTL)
	Public Const THRESHOLDDIO_CMOS As UInt32 = &H01B0	'//Corresponds to a 2.5V switching threshold (CMOS)
	Public Const THRESHOLDDIO_1_4V As UInt32 = &H00F0	'//Corresponds to a 1.4V switching threshold
	Public Const THRESHOLDDIO_2_5V As UInt32 = &H01B0	'//Corresponds to a 2.5V switching threshold
	Public Const THRESHOLDDIO_5V As UInt32 = &H0370	'//Corresponds to a 5V switching threshold
	Public Const THRESHOLDDIO_7V As UInt32 = &H04D0	'//Corresponds to a 7V switching threshold
	Public Const THRESHOLDDIO_12V As UInt32 = &H0850	'//Corresponds to a 12V switching threshold
	Public Const THRESHOLDDIO_16V As UInt32 = &H0B10	'//Corresponds to a 16V switching threshold
	Public Const THRESHOLDDIO_10KOHM As UInt32 = &H00F0	'//Corresponds to approx. 10kOhm switching threshold (Shunt)
	Public Const THRESHOLDDIO_25KOHM As UInt32 = &H01B0	'//Corresponds to approx. 25kOhm switching threshold (Shunt)
	Public Const THRESHOLDDIO_100KOHM As UInt32 = &H0300	'//Corresponds to approx. 100kOhm switching threshold (Shunt)

	Public Const SAMPLERATEDIO_US As UInt32 = &H0000	'//Corresponds to a 1us base sample clock
	Public Const SAMPLERATEDIO_MS As UInt32 = &H8000	'//Corresponds to a 1ms base sample clock

	'/**
	'*
	'*  Discrete configuration options
	'*
	'**/

    Public Const DISCCFGDIO_DEFAULT As UInt32 = &H0  '//Select all default settings (in & out) (default)
	Public Const DISCCFGDIO_INPUT As UInt32 = &H00000000	'//Select input mode (in) (default)
	Public Const DISCCFGDIO_OUTPUT As UInt32 = &H00000001	'//Select output mode (out)
	Public Const DISCCFGDIO_INOUT As UInt32 = &H00000002	'//Select concurrent input and output mode (in & out)
	Public Const DISCCFGDIO_POLIN_INVOFF As UInt32 = &H00000000	'//Disable polarity inversion for input (in) (default)
	Public Const DISCCFGDIO_POLIN_INV As UInt32 = &H00000004	'//Enable polarity inversion for input (in)
	Public Const DISCCFGDIO_POLOUT_INVOFF As UInt32 = &H00000000	'//Disable polarity inversion for output (out) (default)
	Public Const DISCCFGDIO_POLOUT_INV As UInt32 = &H00000008	'//Enable polarity inversion for output (out)
	Public Const DISCCFGDIO_SEQNONE As UInt32 = &H00000000	'//No transitions for this input will be recorded in the Sequential Record (in & out) (default)
	Public Const DISCCFGDIO_SEQPOSEDGE As UInt32 = &H00000010	'//Positive transitions for this input will be recorded in the Sequential Record (in & out)
	Public Const DISCCFGDIO_SEQNEGEDGE As UInt32 = &H00000020	'//Negative transitions for this input will be recorded in the Sequential Record (in & out)
	Public Const DISCCFGDIO_SEQANYEDGE As UInt32 = &H00000030	'//Every transition for this input will be recorded in the Sequential Record (in & out)
	Public Const DISCCFGDIO_NOLOGEDGE As UInt32 = &H00000000	'//No transitions for this input will create an entry in the Event Log List (in & out) (default)
	Public Const DISCCFGDIO_LOGPOSEDGE As UInt32 = &H00000040	'//Positive transitions for this input will create an entry in the Event Log List (in & out)
	Public Const DISCCFGDIO_LOGNEGEDGE As UInt32 = &H00000080	'//Negative transitions for this input will create an entry in the Event Log List (in & out)
	Public Const DISCCFGDIO_LOGANYEDGE As UInt32 = &H000000C0	'//Every transition for this input will create an entry in the Event Log List (in & out)
	Public Const DISCCFGDIO_NOLOGFAULT As UInt32 = &H00000000	'//No faults for this output will create an entry in the Event Log List (out) (default)
	Public Const DISCCFGDIO_LOGFAULT As UInt32 = &H00000100	'//Every fault for this output will create an entry in the Event Log List (out)
	Public Const DISCCFGDIO_LOGALL As UInt32 = &H000001C0	'//Every transition for this input and every fault for this output will create an entry in the Event Log Lit (in/out)

	'/**
	'*
	'*  Bank info fields.
	'*
	'**/

	Public Const INFODIO_INPUT As UInt32 = &H0001	'//Bank is input capable
	Public Const INFODIO_OUTPUT As UInt32 = &H0002	'//Bank is output capable
	Public Const INFODIO_SERIES As UInt32 = &H0004	'//Bank is series capable
	Public Const INFODIO_SHUNT As UInt32 = &H0008	'//Bank is shunt capable

End Module
