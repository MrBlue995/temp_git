/* File Pilpxi.h */
/* Public header for PIL PXI Driver */
/* (c) Pickering Interfaces Ltd. 2012 */
/* D.C.H  28/05/12 */


#ifdef _CVI_
typedef char CHAR;
#include <cvidef.h>
#endif

#ifdef PILPXI_WINE
// Wine uses all-lowercase headers
#include <windef.h>
#elif !(defined(WIN32) || defined(_WIN64))
#include <WinDefs.h>
#endif

#ifndef __PILPXI_H__
#define __PILPXI_H__

#ifdef LINUX
	#define MYATTR __attribute__((visibility("default")))
#else
	#define MYATTR
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Function return error code definitions */
enum
{
	NO_ERR					= 0,	/* No error */
	ER_NO_CARD				= 1,	/* No card present with specified number */
	ER_NO_INFO				= 2,	/* Card information unobtainable - hardware problem */
	ER_CARD_DISABLED		= 3,	/* Card disabled - hardware problem */
	ER_BAD_SUB				= 4,	/* Card has no sub-unit with specified number */
	ER_BAD_BIT				= 5,	/* Sub-unit has no bit with specified number */
	ER_NO_CAL_DATA			= 6,	/* Sub-unit has no calibration data to write/read */
	ER_BAD_ARRAY			= 7,	/* Array type, size or shape is incorrect */
	ER_MUX_ILLEGAL			= 8,	/* Non-zero write data is illegal for MUX sub-unit */
	ER_EXCESS_CLOSURE		= 9,	/* Sub-unit closure limit exceeded */
	ER_ILLEGAL_MASK			= 10,	/* One or more of the specified channels cannot be masked */
	ER_OUTPUT_MASKED		= 11,	/* Cannot activate an output that is masked */
	ER_BAD_LOCATION			= 12,	/* Cannot open a Pickering card at the specified location */
	ER_READ_FAIL			= 13,	/* Failed read from hardware */
	ER_WRITE_FAIL			= 14,	/* Failed write to hardware */
	ER_DRIVER_OP			= 15,	/* Hardware driver failure */
	ER_DRIVER_VERSION		= 16,	/* Incompatible hardware driver version */
	ER_SUB_TYPE				= 17,	/* Function call incompatible with sub-unit type or capabilities */
	ER_BAD_ROW				= 18,	/* Matrix row value out of range */
	ER_BAD_COLUMN			= 19,	/* Matrix column value out of range */
	ER_BAD_ATTEN			= 20,	/* Attenuation value out of range */
	ER_BAD_VOLTAGE			= 21,	/* Voltage value out of range */
	ER_BAD_CAL_INDEX		= 22,	/* Calibration reference out of range */
	ER_BAD_SEGMENT			= 23,	/* Segment number out of range */
	ER_BAD_FUNC_CODE		= 24,	/* Function code value out of range */
	ER_BAD_SUBSWITCH		= 25,	/* Subswitch value out of range */
	ER_BAD_ACTION			= 26,	/* Action code out of range */
	ER_STATE_CORRUPT		= 27,	/* Cannot execute due to corrupt sub-unit state */
	ER_BAD_ATTR_CODE		= 28,	/* Unrecognised attribute code */
	ER_EEPROM_WRITE_TMO		= 29,	/* Timeout writing to EEPROM */
	ER_ILLEGAL_OP			= 30,	/* Operation is illegal in the sub-unit's current state */
	ER_BAD_POT				= 31,	/* Unrecognised pot number requested */
	ER_MATRIXR_ILLEGAL		= 32,	/* Invalid write pattern for MATRIXR/MATRIXS sub-unit */
	ER_MISSING_CHANNEL		= 33,	/* Attempted operation on non-existent channel */
	ER_CARD_INACCESSIBLE	= 34,	/* Card cannot be accessed (failed/removed/unpowered) */
	ER_BAD_FP_FORMAT		= 35,	/* Unsupported internal floating-point format (internal error) */
	ER_UNCALIBRATED			= 36,	/* Sub-unit is not calibrated */
	ER_BAD_RESISTANCE		= 37,	/* Unobtainable resistance value */
	ER_BAD_STORE			= 38,	/* Invalid calibration store number */
	ER_BAD_MODE				= 39,	/* Invalid mode value */
	ER_SETTINGS_CONFLICT	= 40,	/* Conflicting device settings */
	ER_CARD_TYPE			= 41,	/* Function call incompatible with card type or capabilities */
	ER_BAD_POLE				= 42,	/* Switch pole value out of range */
	ER_MISSING_CAPABILITY	= 43,	/* Attempted to activate a non-existent capability */
	ER_MISSING_HARDWARE		= 44,	/* Action requires hardware that is not present */
	ER_HARDWARE_FAULT		= 45,	/* Faulty hardware */
	ER_EXECUTION_FAIL		= 46,	/* Failed to execute (e.g. blocked by a hardware condition) */
	ER_BAD_CURRENT			= 47,	/* Current value out of range */
	ER_BAD_RANGE			= 48,	/* Invalid range value */
	ER_ATTR_UNSUPPORTED		= 49,	/* Attribute not supported */
	ER_BAD_REGISTER			= 50,	/* Register number out of range */
	ER_MATRIXP_ILLEGAL		= 51,	/* Invalid channel closure or write pattern for MATRIXP sub-unit */
	ER_BUFFER_UNDERSIZE		= 52,	/* Data buffer too small */
	ER_ACCESS_MODE			= 53,	/* Inconsistent shared access mode */
	ER_POOR_RESISTANCE		= 54,	/* Resistance outside limits */
	ER_BAD_ATTR_VALUE		= 55,	/* Bad attribute value */
	ER_INVALID_POINTER		= 56,	/* Invalid pointer */
	ER_ATTR_READ_ONLY		= 57,	/* Attribute is read only */
	ER_ATTR_DISABLED		= 58,	/* Attribute is disabled */
	ER_PSU_MAIN_OUTPUT_DISABLED	= 59,	/* Main output is disabled, cannot enable the channel */
	ER_OUT_OF_MEMORY_HEAP	= 60,	/* Unable to allocate memory on Heap*/
	ER_INVALID_PROCESSID	= 61,	/* Invalid ProcessID */
	ER_SHARED_MEMORY		= 62,	/* Shared memory error */
	ER_CARD_OPENED_OTHER_PROCESS	= 63, 	/* Card is opened by a process in exclusive mode */
	ER_DIO_PORT_DISABLED	= 64, 	/* DIO card PORT is disabled due to Over-Current Scenario */
	ER_DIO_INVALID_FILE		= 65,	/* DIO Pattern File is invalid */
	ER_DIO_DYNAMIC_ACTIVE	= 66,	/* DIO Dynamic operation is active, action not permissible */
	ER_DIO_FILE_ENTRY_ERR	= 67,	/* DIO File Entry has error, check the file entries.*/
	ER_HW_INT_NOT_SUPPORTED	= 69,	/* Hardware Interlock feature not supported for the card */
	ER_HW_INT_ERROR			= 70,	/* Hardware Interlock is not detected on the card, cannot use the function */
	ER_SMS_CH_ENABLE_ERR	= 71,	/* Channel is disabled, so Set-Measure-Set cannot be used */
	ER_MEAS_CURRENT			= 72,	/* Measured Current out of range */
	ER_BAD_TEMPERATURE		= 73,	/* Temperature value out of range */
	ER_CMP_ENGINE_ON		= 74,	/* Capture Engine running - operation unobtainable */
	ER_WRITEPATTERN_ILLEGAL		= 75	/* Invalid write pattern */
};

/* Card status bits for PIL_Status() and PIL_SubStatus() results */
enum
{
	STAT_NO_CARD			= 0x80000000UL,	/* No card with specified number */
	STAT_WRONG_DRIVER		= 0x40000000UL,	/* Card requires later driver version */
	STAT_EEPROM_ERR			= 0x20000000UL,	/* Error interpreting card EEPROM data */
	STAT_DISABLED			= 0x10000000UL,	/* Card is disabled */
	STAT_NO_SUB				= 0x08000000UL,	/* Card has no sub-unit with specified number */
	STAT_BUSY				= 0x04000000UL,	/* Busy (card or sub-unit) */
	STAT_HW_FAULT			= 0x02000000UL,	/* Hardware fault (eg. defective serial loop) */
	STAT_PARITY_ERROR		= 0x01000000UL,	/* 9050 Parity Error */
	STAT_PSU_INHIBITED		= 0x00800000UL,	/* PSU sub-unit - supply is disabled (by software) */
	STAT_PSU_SHUTDOWN		= 0x00400000UL,	/* PSU sub-unit - supply is shutdown (due to overload) */
	STAT_PSU_CURRENT_LIMIT	= 0x00200000UL,	/* PSU sub-unit - supply is operating in current-limited mode */
	STAT_CORRUPTED			= 0x00100000UL,	/* Sub-unit logical state is corrupted */
	STAT_CARD_INACCESSIBLE	= 0x00080000UL,	/* Card cannot be accessed (failed/removed/unpowered) */
	STAT_UNCALIBRATED		= 0x00040000UL,	/* Calibration data is faulty (card or sub-unit) */
	STAT_CALIBRATION_DUE	= 0x00020000UL,	/* Calibration is due (card or sub-unit) */
	STAT_BIRST_ENABLED		= 0x00010000UL,	/* BIRST is active (card or sub-unit) */
	STAT_OK					= 0x00000000UL
};

/* Driver operating mode control bits for PIL_SetMode() */
enum
{
	MODE_DEFAULT		= 0x00000000UL,	/* Default, no special modes set */
	MODE_NO_WAIT		= 0x00000001UL,	/* Function calls exclude output settling delay */
	MODE_UNLIMITED		= 0x00000002UL,	/* Disable maximium closure limits */
	MODE_REOPEN			= 0x00000004UL,	/* Allow re-open without clearing cards */
	MODE_IGNORE_TEST	= 0x00000008UL,	/* Enable card operation even if selftest fails */
	MODE_SHARED_ACCESS	= 0x00000010UL,	/* Enable shared access to cards */
	MODE_SYNC_ABORT		= 0x00000020UL,  /* Enables sync/abort mode of operation, cards do not operate switches until either a sync signal is received */
	MODE_SIM_CARD		= 0x00000040UL
};

/* OUTPUT sub-unit type specifier codes (as returned by PIL_SubInfo())*/
enum
{
	TYPE_SW		= 1,	/* Uncommitted switches */
	TYPE_MUX	= 2,	/* Relay multiplexer (single-channel only) */
	TYPE_MUXM	= 3,	/* Relay multiplexer (multi-channel capable) */
	TYPE_MAT	= 4,	/* Standard matrix */
	TYPE_MATR	= 5,	/* RF matrix */
	TYPE_DIG	= 6,	/* Digital outputs */
	TYPE_RES	= 7,	/* Programmable Resistor */
	TYPE_ATTEN	= 8,	/* Programmable Attenuator */
	TYPE_PSUDC	= 9,	/* Power supply - DC */
	TYPE_BATT	= 10,	/* Battery simulator */
	TYPE_VSOURCE	= 11,	/* Programmable voltage source */
	TYPE_MATP	= 12,	/* Matrix with restricted operating modes */
	TYPE_MUXMS	= 13,	/* Relay multiplexer (MUXM hardware emulated as MUX) */
	TYPE_FI		= 14,	/* Sub-unit with restricted operation based on other Sub-unit operation */
	TYPE_DM 	= 15,	/* Displacement Module simulator */
	TYPE_PSOURCE	= 16,	/* Power Source module */
	TYPE_DIO	= 17,	/* DIO Subunit */
	TYPE_MATS	= 18,	/* Matrix with self aligning capability */
	TYPE_DAC	= 19,	/* DAC Subunit */
	TYPE_COMP	= 20	/* Comparator / Event Detector */
};

/* INPUT sub-unit type specifier codes (as returned by PIL_SubInfo())*/
enum
{
	TYPE_IN_DEFAULT	= 1,	/* INPUT SUBUNIT DEFAULT*/
	TYPE_IN_COMP	= 2		/* Comparator / Event Detector */
};
/* Maximum lengths of string results */
enum
{
	MAX_DIAG_LENGTH		= 1024,	/* PIL_Diagnostic() */
	MAX_ID_STR			= /*52*/73,	/* PIL_CardId() */
	MAX_SUB_TYPE_STR	= 80,	/* PIL_SubType() */
	MAX_PSU_TYPE_STR	= 80,	/* PIL_PsuType() */
	MAX_ATTEN_TYPE_STR	= 80,	/* PIL_AttenType() */
	MAX_ERR_STR			= 256,	/* PIL_ErrorMessage() */
	MAX_TS_DATA_DUMP_STR = 400  /* PIL_GetAttribute( , ATTR_TS_DATA_DUMP, ) */
};

/* Fault Insertion restrictions, to be used with Set Attribute function */
enum
{
	UNRESTRICTED = 0,
	RESTRICTED = 1
};

/* AttrCode values for PIL_GetAttribute() */
enum
{
	ATTR_TYPE				= 0x400,	/* Gets/Sets DWORD attribute value of Type of the Sub-unit (values: TYPE_MUXM, TYPE_MUXMS) */
	ATTR_MODE				= 0x401,	/* Gets/Sets DWORD attribute value of Mode of the Card */

        /* Current monitoring attributes */
	ATTR_CNFGREG_VAL			= 0x402,	/* Gets/Sets WORD value of config register */
	ATTR_SHVLREG_VAL			= 0x403,	/* Gets WORD value of shuntvoltage register */
	ATTR_CURRENT_A				= 0x404,	/* Gets double current value in Amps */
											/* Was ATTR_CURRENT_VAL earlier, renamed to specify that current value returned in Amps */

	/* Read-only Power Supply attributes */
	ATTR_INTERLOCK_STATUS			= 0x405,	/* Gets BOOL value of interlock status (Card Level Attibute) */
	ATTR_OVERCURRENT_STATUS_MAIN	= 0x406,	/* Gets BOOL value of main overcurrent status */
	ATTR_OVERCURRENT_STATUS_CH		= 0x407,	/* Gets BOOL value of overcurrent status on specific channel */

	/* Read/Write Power Supply attributes */
	ATTR_OUTPUT_ENABLE_MAIN			= 0x408,	/* Gets/Sets BOOL value. Enables/Disables main */
	ATTR_OUTPUT_ENABLE_CH			= 0x409,	/* Gets/Sets BOOL value. Enables/Disables specific channel */

	/* Read/Write Thermocouple Simulator functions */
	ATTR_TS_SET_RANGE				= 0x40A,		/* Gets/Sets Auto range which toggles between based on the value */
	/*Read-only function*/
	ATTR_TS_LOW_RANGE_MIN			= 0x40B,        /* Gets DOUBLE value for minimum of the low range on Themocouple*/
	ATTR_TS_LOW_RANGE_MED			= 0x40C,        /* Gets DOUBLE value for median of the low range on Themocouple*/
	ATTR_TS_LOW_RANGE_MAX			= 0x40D,        /* Gets DOUBLE value for maxmium of the low range on Themocouple*/
	ATTR_TS_LOW_RANGE_MAX_DEV		= 0x40E,        /* Gets DOUBLE value for maximum deviation on the low range on Themocouple*/
	ATTR_TS_LOW_RANGE_PREC_PC		= 0x40F,        /* Gets DOUBLE value for precision percentage on the low range on Themocouple*/
	ATTR_TS_LOW_RANGE_PREC_DELTA	= 0x410,        /* Gets DOUBLE value for precision delta on the low range on Themocouple*/
	ATTR_TS_MED_RANGE_MIN			= 0x411,        /* Gets DOUBLE value for minimum of the mid range on Themocouple*/
	ATTR_TS_MED_RANGE_MED			= 0x412,        /* Gets DOUBLE value for median of the mid range on Themocouple*/
	ATTR_TS_MED_RANGE_MAX			= 0x413,        /* Gets DOUBLE value for maximum of the mid range on Themocouple*/
	ATTR_TS_MED_RANGE_MAX_DEV		= 0x414,        /* Gets DOUBLE value for maximum deviation on the mid range on Themocouple*/
	ATTR_TS_MED_RANGE_PREC_PC		= 0x415,        /* Gets DOUBLE value for precision percentage on the mid range on Themocouple*/
	ATTR_TS_MED_RANGE_PREC_DELTA	= 0x416,        /* Gets DOUBLE value for precision delta on the mid range on Themocouple*/
	ATTR_TS_HIGH_RANGE_MIN			= 0x417,        /* Gets DOUBLE value for minimum of the high range on Themocouple*/
	ATTR_TS_HIGH_RANGE_MED			= 0x418,        /* Gets DOUBLE value for median of the high range on Themocouple*/
	ATTR_TS_HIGH_RANGE_MAX			= 0x419,        /* Gets DOUBLE value for maximum of the high range on Themocouple*/
	ATTR_TS_HIGH_RANGE_MAX_DEV		= 0x41A,        /* Gets DOUBLE value for maximum deviation on the high range on Themocouple*/
	ATTR_TS_HIGH_RANGE_PREC_PC		= 0x41B,        /* Gets DOUBLE value for precision percentage on the high range on Themocouple*/
	ATTR_TS_HIGH_RANGE_PREC_DELTA	= 0x41C,        /* Gets DOUBLE value for precision delta on the high range on Themocouple*/
	ATTR_TS_POT_VAL					= 0x41D,        /* Gets UCHAR value for the pot settings on Thermocouple*/
	/*Write-only function*/
	ATTR_TS_SET_POT					= 0x41E,        /* Sets UCHAR value for the pot settings on Thermocouple*/ 
	ATTR_TS_SAVE_POT				= 0x41F,        /* Sets UCHAR value for the pot settings on Thermocouple*/
	ATTR_TS_DATA_DUMP				= 0x420,
	ATTR_MUXM_MBB					= 0x421,

	ATTR_VOLTAGE_RANGE				= 0x422,		/* Gets/Sets DWORD attribute to set Voltage Range of the Card */
	ATTR_CURRENT_RANGE				= 0x423,		/* Gets/Sets DWORD attribute to set Current Range of the Card */
	ATTR_CHANNEL_ENABLE				= 0x424,		/* Gets/Sets DWORD attribute to enable or disable the channel */


    //Thermocouple Complentation function
    ATTR_TS_TEMPERATURES_C = 0x42E, // Read 4 sensors (DOUBLE array) on 1192r0 41-760 I2C Compensation Block in degrees Celsius
    ATTR_TS_TEMPERATURES_F = 0x42F, // Read 4 sensors (DOUBLE array) on 1192r0 41-760 I2C Compensation Block in degrees Fahrenheit

    ATTR_TS_EEPROM = 0x430, // Read/write 34LC02 eeprom
    ATTR_TS_EEPROM_OFFSET = 0x431,  // Supply offset to eeprom

	ATTR_CARD_PCB_NUM				= 0x43D,	// Gets DWORD value for Card PCB Number (read-only).
	ATTR_CARD_PCB_REV_NUM				= 0x43E,	// Gets DWORD value for  Card PCB Revision Number (read-only).
	ATTR_CARD_FW_REV_NUM				= 0x43F,	// Gets DWORD value for Card FPGA Firmware Revision Number (read-only).

    ATTR_CURRENT_MA = 0x440,  /* Sets/Gets DOUBLE value of Current in mA */
    ATTR_VOLTAGE_V = 0x441,   /* Sets/Gets DOUBLE value of Voltage in V (Current loop) */
							  /* Gets DOUBLE value of Voltage in V (LVDT/RVDT/Resolver) */
	ATTR_SLEW_RATE = 0x442,   /* Sets/Gets BYTE value Upper nibble <StepSize> Lower nibble <Clock-Rate>  */
	ATTR_IS_SLEW = 0x443,	  /* Gets BOOL value stating if Slew is ON or OFF  */

	/* Current monitoring attributes */
	ATTR_VOLTAGE_VAL = 0x444,   /* Gets DOUBLE value of Voltage in Volts */
	ATTR_VOLTAGE_SHORT_CIRCUIT_LIMIT			= 0x445,	/* Set/Get DWORD of Voltage output short circuit limit settings in Current Loop Simulator */

	// VDT attributes   
	ATTR_VDT_AUTO_INPUT_ATTEN					= 0x450,	// Sets/Gets DWORD (0-100) for input gain (Default = 100)
    ATTR_VDT_ABS_POSITION                       = 0x451,	/* Sets/Gets DWORD (0-32767) for Both Outputs on LVDT_5_6 WIRE & OutputA on LVDT_4_WIRE */ 
    ATTR_VDT_ABS_POSITION_B                     = 0x452,	/* Sets/Gets DWORD (0-32767)  for OutputB on LVDT_4_WIRE */ 
    ATTR_VDT_PERCENT_POSITION                   = 0x453,	/* Sets/Gets DOUBLE (-100.00% to 100.00%) for Both Out on LVDT_5_6 WIRE & OutA on LVDT_4_WIRE */
    ATTR_VDT_PERCENT_POSITION_B                 = 0x454,	/* Sets/Gets DOUBLE (-100.00% to 100.00%) for OutB on LVDT_4_WIRE */
    ATTR_VDT_VOLTAGE_SUM                        = 0x455,   /* Sets/Gets DOUBLE in Volts  for VSUM value */ 
    ATTR_VDT_VOLTAGE_DIFF                       = 0x456,	/* Sets/Gets DOUBLE in Volts  for VDIFF value (the limit is +/- VSUM) */ 
    ATTR_VDT_OUT_GAIN                           = 0x457,	/* Sets/Gets DWORD (1 or 2) for 1x or 2x output multiplier */ //CALIBRATION ONLY
    ATTR_VDT_MANUAL_INPUT_ATTEN                 = 0x458,	/* Sets/Gets DWORD (0-255) Pot Value on LVDT */ 
    ATTR_VDT_MODE                               = 0x459,	/* Sets/Gets DWORD to set mode 1 = LVDT_5_6_WIRE, mode 2=  LVDT_4_WIRE.*/
    ATTR_VDT_DELAY_A                            = 0x45A,	/* Sets/Gets DWORD (0-6499) delay for OutputA  */ 
    ATTR_VDT_DELAY_B                            = 0x45B,	/* Sets/Gets DWORD (0-6499) delay for OutputB  */ 
    ATTR_VDT_INPUT_LEVEL                        = 0x45C,	/* Sets/Gets DWORD (0-65520) for Input Value */ 
    ATTR_VDT_INPUT_FREQ                         = 0x45D,	/* Sets/Gets DWORD (300-20000 Hz) for Input Frequency  */ 
    ATTR_VDT_OUT_LEVEL                          = 0x45E,	/* Sets/Gets DWORD (0-4096)  output level */ 
							

    // LVDT Mk2 Get only
    ATTR_VDT_DSPIC_VERSION                      = 0x45F,	/* Gets DWORD value of for dsPIC firmware version 104 = v0.01.04 */

    // LVDT Mk2 Set/Get
    ATTR_VDT_INVERT_A        					= 0x460,	/* Sets/Gets DWORD (0 or 1)  for OutA */
    ATTR_VDT_INVERT_B                           = 0x461,    /* Sets/Gets DWORD (0 or 1)  for OutB  */
    ATTR_VDT_PHASE_TRACKING					    = 0x462,	// 'TP' Phase tracking mode on or off  -CALIBRATION ONLY
	ATTR_VDT_SAMPLE_LOAD						= 0x463,	// Sets DWORD comprises of Top 16 bits is GAIN (0-100) and lower 16 frequency (300-20000 Hz)
    ATTR_VDT_INPUT_FREQ_HI_RES                  = 0x464,	/* Gets DOUBLE value of frequency in Hz*/ 
    ATTR_VDT_LOS_THRESHOLD                      = 0x465,	/* Sets/Gets DWORD (0 to 32768) for LOS Threshold (Default = 32768) */
	ATTR_VDT_SMPL_BUFFER_SIZE                   = 0x466,	/* Sets/Gets DWORD (1 to 500) for Sample buffer size (Default = 500) */
	ATTR_VDT_NULL_OFFSET                        = 0x467,	/* Sets/Gets WORD (0 to 100) for null offset (Default = 0)*/
    //LVDT Get Only
    ATTR_VDT_STATUS                             = 0x468,    /* Gets BYTE value (0x00 or 0x01) checking LOS status */
    ATTR_VDT_MAX_OUT_VOLTAGE                    = 0x469,    /*Gets DOUBLE value for maximum output voltage */
    ATTR_VDT_MIN_OUT_VOLTAGE                    = 0x46A,    /*Gets DOUBLE value for minimum output voltage */
    ATTR_VDT_MAX_IN_VOLTAGE                     = 0x46B,    /*Gets DOUBLE value for maximum input voltage */
    ATTR_VDT_MIN_IN_VOLTAGE                     = 0x46C,    /*Gets DOUBLE value for minimum input voltage */
	
	ATTR_VDT_PHASE_DELAY_A						= 0x46D,	/*Set/Gets DOUBLE in degrees for OutA*/
	ATTR_VDT_PHASE_DELAY_B						= 0x46E,	/*Set/Gets DOUBLE in degrees for OutB*/
	ATTR_RESOLVER_START_STOP_ROTATE				= 0x470,	/*Sets/Gets BOOL TRUE for Start, FALSE of Stop */
	ATTR_RESOLVER_NUM_OF_TURNS					= 0x471,	/* Sets/ Gets WORD Number of turns (1-65535)*/
	ATTR_RESOLVER_ROTATE_SPEED					= 0x472,	/*Sets/Gets DOUBLE rotating speed */
	ATTR_RESOLVER_POSITION						= 0x473,	/*Sets/Gets DOUBLE rotation between -180.00 to 180.00 Degrees */
	ATTR_RESOLVER_POSITION_0_360				= 0x474,	/*Sets/Gets DOUBLE rotation between 0.00 to 360.00 Degrees */
	ATTR_VDT_NO_WAIT							= 0x475,	/*Applicable to 4 wire mode, Sets OutA and OutB instantaneously*/
	ATTR_RAMP_RESPONSE						    = 0x476,	/*Sets/Gets DOUBLE response delay in seconds upto 1677 seconds */
	ATTR_AUTO_INPUT_NO_WAIT						= 0x477,	/*Sets/Gets input attentuation based on number of averages in amplitude buffer*/
	ATTR_AMP_BUFFER_SIZE						= 0x478,	/*Sets/Gets DWORD Buffer size for Amplitude, appliable with Auto gain no wait*/
	ATTR_SETTLE_DELAY_ZERO						= 0x480,	/*Sets/Gets BOOL, settling time set to zero for the ouput subunits */
															// Use this attribute carefully. Settling delay wont be applied. 
															// Handle the settling time needed for the relays appropriately, in the application.
	ATTR_MEASURE_CONFIG							= 0x481,	/* Set configuration for measurement device (DWORD) */
	ATTR_LOAD									= 0x482,	/* Set/Get DWORD load 0-300 (0-300mA)*/
	
	ATTR_PROG_THRESHOLD							= 0x483,	/* Sets/Gets DOUBLE value for programmable threshold voltage */
	ATTR_SUB_CAPABILITIES						= 0x484,	/* Sets/Gets DWORD value for subunit capabilities */
	ATTR_PROG_THRESHOLD_ARRAY					= 0x485,	/* Sets/Gets Array of DOUBLE value for programmable threshold voltages (DOUBLE) */
	ATTR_PROG_THRESHOLD_ARRAY_COUNT				= 0x486,	/* Gets number of elements in array is expected for programmable threshold voltages array attribute (DWORD) */

	// DIO card.
	ATTR_DIO_PATTERN_MODE						= 0x490,	/* Sets/Gets Pattern Mode (BOOL) */
	ATTR_DIO_EXT_CLOCK_MODE						= 0x491,	/* Sets/Gets External Clock Mode (DWORD) */
	ATTR_DIO_PATTERN							= 0x492,	/* Sets/Gets each pattern for individual ports (BYTE) */
	ATTR_DIO_PATTERN_OFFSET						= 0x493,	/* Sets/Gets offset of the pattern to be read from individual ports (DWORD) */
	ATTR_DIO_PATTERN_TOTAL_COUNT				= 0x494,	/* Gets pattern count for individual ports (DWORD) */
	ATTR_DIO_EXT_CLK_IO_STATE					= 0x495,	/* Sets/Gets port clk pin state when IO Mode is set (BOOL) */
	ATTR_DIO_EXT_CLK_IO_DIR						= 0x496,	/* Sets/Gets port clk pin direction when IO Mode is set (BOOL) */

	// Voltage Amplifier (41-650-XXX)
	ATTR_VAMP_OFFSET_VAL                       	= 0x4A0,    /* Sets/Gets offset value for specific channel of voltage amplifier card (DWORD) */

	ATTR_THERMO_SET_TEMPERATURE					= 0x4B0,	// Set DOUBLE for temperture value
	ATTR_THERMO_TYPE							= 0x4B1,	// Get/Set BYTE for thermocouple type
	ATTR_THERMO_TEMPERATURE_SCALE				= 0x4B2,	// Get/Set BYTE for temperature scale
	ATTR_THERMO_GET_VOLTAGE						= 0x4B3,	// Get DOUBLE for voltage value
	ATTR_THERMO_CALC_VOLTAGE					= 0x4B4,	// Set DOUBLE for temperature value
	ATTR_THERMO_CALC_TEMP						= 0x4B5,	// Get DOUBLE for temperature value

	ATTR_PRT_SET_TEMPERATURE					= 0x4B6,	// Set DOUBLE for temperture value
	ATTR_PRT_TYPE								= 0x4B7,	// Get/Set BYTE for RTD standard
	ATTR_PRT_TEMPERATURE_SCALE					= 0x4B8,	// Get/Set BYTE for temperature scale
	ATTR_PRT_RES_R0								= 0x4B9,	// Get/Set DOUBLE for R0 value
	ATTR_PRT_GET_OHMS							= 0x4BA,	// Get DOUBLE for resistance value
	ATTR_RTD_TEMPCO								= 0x4BB,	// Get/Set DOUBLE for temperture coefficient value
	ATTR_PRT_CALC_RESISTANCE					= 0x4BC,	// Set DOUBLE for temperature value
	ATTR_PRT_CALC_TEMP							= 0x4BD,	// Get DOUBLE for temperature value
	ATTR_PRT_COEFF_USR_A						= 0x4BE,	// Get/Set DOUBLE for the temperature coefficient A
	ATTR_PRT_COEFF_USR_B						= 0x4BF,	// Get/Set DOUBLE for the temperature coefficient B
	ATTR_PRT_COEFF_USR_C						= 0x4C0,	// Get/Set DOUBLE for the temperature coefficient C

	// A.N 01.06.23 - Added a new attribute for performing Reverse Resolver Operation 									
	ATTR_RESOLVER_REV_START_STOP_ROTATE			= 0x4C1,	// Sets/Gets BOOL TRUE for Reverse_Start, FALSE of Reverse_Stop 

	ATTR_HW_INT_MULTI_CONFIG					= 0x4D0,	// Get the configuration status for MULTI type cards with I2C HW Interlock
	ATTR_HW_INT_MULTI_CONFIG_CARD_POPULATION	= 0x4D1,	// Get the card population status for MULTI type cards with I2C HW Interlock

	//	**************** Card level Attributes ****************
	//	ATTR_C_ attributes are for card level operations.
	//	Attributes range should be handled in the SetAttribute/GetAttribute Functions.
	//	Range 0x1000 to 0x1999 is reserved for card level attributes.
	//	Subunit Parameter for SetAttribute() and GetAttribute() will be insignificant for these Attributes.
	
	//	Some Attributes are repurposed as card-level attributes
	//		ATTR_INTERLOCK_STATUS

	// DIO card.
	ATTR_C_DIO_INT_CLOCK_ENABLE					= 0x1000,	/* Sets/Gets Internal Clock Enable/Disable (BOOL) */
	ATTR_C_DIO_INT_CLOCK_FREQ					= 0x1001,	/* Sets/Gets Internal Clock Frequency (DOUBLE) */
	ATTR_C_DIO_START_POSITION					= 0x1002,	/* Sets/Gets Start postion of pattern capture engine (DWORD) */
	ATTR_C_DIO_END_POSITION						= 0x1003,	/* Sets/Gets End postion of pattern capture engine (DWORD) */
	ATTR_C_DIO_DYNAMIC_CONTINUOUS				= 0x1004,	/* Sets/Gets continuous run status of pattern capture engine (BOOL) */
	ATTR_C_DIO_DYNAMIC_ONELOOP					= 0x1005,	/* Sets/Gets one loop execution status of pattern generation/acquisition engine (BOOL) */
	ATTR_C_DIO_LOAD_PATTERN_FILE				= 0x1007,	/* Loads pattern file data to DIO card memory (CHAR*) */
	ATTR_C_DIO_SOFTWARE_TRIGGER					= 0x1008,	/* Send Software trigger for pattern mode operation (BOOL) */
	ATTR_C_DIO_DYNAMIC_BUSY						= 0x1009,	/* Check the status of the capture engine (BOOL) */
	ATTR_C_DIO_ALL_PORT_DATA					= 0x100A,	/* Load/Retreive patterns for all ports for an address offset (DWORD*) */
															/* Make sure an array of DWORD with number of elements as number of ports 
																of the card is passed as parameter for this attribute */
	ATTR_C_DIO_ALL_PORT_DATA_OFFSET				= 0x100B,	/* Used to get/set the offset to/from which data should be loaded/retrieved (DWORD) */
	ATTR_C_DIO_FIFO_POS							= 0x100C,	/* Gets FIFO postion or number of dynamic operations for the card (DWORD) */
	ATTR_C_DIO_ABORT							= 0x100D,	/* Aborts the DIO Dynamic Operation (BOOL) */
	ATTR_C_DIO_PATTERN_FILE_ERR					= 0x100E,	/* Get the errors found in the Pattern File (CHAR*) */
	ATTR_C_DIO_SAVE_PATTERN_FILE				= 0x100F,	/* Saves to pattern file from DIO card memory (CHAR*) */
	ATTR_C_DIO_VERIFY_PATTERN_FILE				= 0x1010,	/* Verify the pattern file to be loaded to DIO card memory (CHAR*) */
	ATTR_C_DIO_GO_TO_START						= 0x1011,	/* Clears any pending transactions and prepares the card to start DIO operation. (BOOL) */
	ATTR_C_DIO_CLOCK_DELAY						= 0x1012,	/* Sets/Gets the output clock delay in microseconds (min = 0.08 us, max = 163 us) (DOUBLE) */

    // Card Level Attributes (these are not specific to any one type of card)
	ATTR_C_CAPABILITIES							= 0x1100,	/* Retrieve capabilities of the card (DWORD) */
	ATTR_C_SET_MEASURE_SET						= 0x1101,	/* Set voltage/current, measure, set again (BOOL) */
	ATTR_C_TEMP_SENSOR_COUNT					= 0x1102,	/* Get the number of Temperature sensors on-board (DWORD) */
	ATTR_C_GA_SLOT_ADDRESS						= 0x1103,	/* Retrieve Global address slot address of a PXIe card (DWORD) */

	ATTR_C_FLUSH_RC_DATA_SYNC_OPTION            = 0x1104,	/* FLAG = 1 -> Generates db file for a card if on board memory is present (DWORD)
															   FLAG = 2 -> Updates the db file as well as memory with current relay count values (DWORD)*/

    // Comparator Card (4X-450)
	ATTR_CMP_POLARITY							= 0x1200,	/* Set/Get DWORD as Polarity*/
	ATTR_CMP_PHY_TRIG_MODE						= 0x1201,	/* Set/Get DWORD as Physical Triger Mode*/
	ATTR_CMP_VIR_TRIG_MODE						= 0x1202,	/* Set/Get DWORD as Virtual Triger Mode*/
	ATTR_CMP_VIR_OR_AND							= 0x1203,	/* Set/Get DWORD as Logical operation of the Virtual Channel*/
	ATTR_CMP_RANGE								= 0x1204,	/* Set/Get DWORD as Operation Range*/
	ATTR_CMP_THRESHOLD							= 0x1205,	/* Set/Get Double as Voltage Threshold*/

	ATTR_CMP_DEBOUNCE_TIME						= 0x1206,	/* Set/Get Double as Debounce Time*/
	ATTR_CMP_PHY_MASK							= 0x1207,	/* Set/Get DWORD as Physical Mask of the Virtual Channel*/
	ATTR_CMP_VIR_MASK							= 0x1208,	/* Set/Get DWORD as Virtual Mask of the Virtual Channel*/
	
	ATTR_CMP_CAPTURE_ENABLE						= 0x1209,	/* Set DWORD as the Signal to Enable the Capture Engine*/
	ATTR_CMP_CAPTURE_APPEND						= 0x120A,	/* Set DWORD as the Signal to Enable Appending Events*/
	ATTR_CMP_CAPTURE_INDEX						= 0x120B,	/* Get DWORD as the index of the most recently recorded event*/
	ATTR_CMP_READ_OFFSET						= 0x120C,	/* Set/Get DWORD as the index in the DDR3 memory to read data from*/
	ATTR_CMP_READ_DDR3							= 0x120D,	/* Get 4 DWORDs as Event Data from DDR3 Memory*/

	ATTR_CMP_PHY_STATE							= 0x120E,	/* Get DWORD as Raw Physical State Data*/
	ATTR_CMP_VIR_STATE							= 0x120F,	/* Get DWORD as Raw Virtual State Data*/
	ATTR_CMP_PHY_FPT_MASK						= 0x1210,	/* Set/Get DWORD as mask of physical channels generating Front Panel Interrupts*/
	ATTR_CMP_VIR_FPT_MASK						= 0x1211,	/* Set/Get DWORD as mask of virtual channels generating Front Panel Interrupts*/
	ATTR_CMP_FPT_RESET							= 0x1212,	/* Set - Reset Front Panel Interrupt Pins - Data Type Irrelevant (Not Used)*/
	ATTR_CMP_DDR3_RESET							= 0x1213,	/* Set - Reset DDR3 Memory - Data Type Irrelevant (Not Used)*/
	ATTR_CMP_TIME_STAMP							= 0x1214,	/* Get 2 DWORDs as Time Stamp*/
	ATTR_CMP_TIME_STAMP_REF						= 0x1215,	/* Get 2 DWORDs as Time Stamp Reference*/

};

/* Relay closure count update modes */
enum
{
	RC_DISABLED		= 0x0,	/* All relay counting disabled */
	RC_EVERY_OP		= 0x1,	/* Write count after every operation */
	RC_CLOSE_OP		= 0x2,	/* Bulk write on card close */
	RC_BULK_OP		= 0x4,	/* Bulk write on sync command */
	RC_COMMANDED		= 0x5	/* Disable write operation but still do counting for this session */
};

/* Current Loop modes*/

enum
{
    CL_MODE_4_20_MA = 1, /* 4-20mA Mode (Set by Default)*/
    CL_MODE_0_24_MA = 2, /* 0-20mA Mode */
    CL_MODE_MINUS24_24_MA = 3, /* +/-24mA Mode */
    CL_MODE_0_5_V = 4, /* 0-5V Mode*/
    CL_MODE_MINUS12_12_V = 5, /* +/-12V Mode*/
    CL_MODE_MINUS5_5_V = 6  /* +/-5V */
};
/* Precision level settings for current monitor feature
 * CM_PRECISION_<X>_<Y> means specific precision settings where X is number of samples and Y equals time duration of measurement of a sample in microseconds
 * The result measurement duration equals number of samples multiplied with one measurement duration (X * Y us)
 */
enum currentMonitoringPrecision
{
	CM_PRECISION_16_1100     = 0x4425,             // Default settings
	CM_PRECISION_1_140       = 0x4005,
	CM_PRECISION_1_8244      = 0x403D,
	CM_PRECISION_16_8244     = 0x443D
};


/* inputs ATTR_TS_SET_RANGE Thermocouple Simulator*/
enum 
{
	TS_AUTO_RANGE	= 0,
	TS_LOW_RANGE	= 1,
	TS_MED_RANGE	= 2,
	TS_HIGH_RANGE	= 3
};

/* input modes for LVDT */
enum
{
    LVDT_5_6_WIRE = 1,
    LVDT_4_WIRE = 2,
	RESOLVER = 3
};

/* CLK Modes for DIO (40-419)*/
enum 
{
	DIO_CLK_IO_MODE = 0x0,
	DIO_CLK_FAST_IN_CHG = 0x1,  // 100ns pulse on port A,B,C,D input change
	DIO_CLK_SLOW_IN_CHG = 0x2,  // 1us pulse on port A,B,C,D input change
	DIO_CLK_FAST_OUT_CHG = 0x3,  // 100ns pulse on port A,B,C,D output change
	DIO_CLK_SLOW_OUT_CHG = 0x4,  // 1us pulse on port A,B,C,D output change
	DIO_CLK_CLOCK_IN_RISE = 0x5,  // Clock in, rising edge
	DIO_CLK_CLOCK_IN_FALL = 0x6,  // Clock in, falling edge
	DIO_CLK_CLOCK_IN_MODE = 0x7   // Clock in, any state change
};

/* Card extended capabilities */
enum
{
	NO_CAPABILITIES			= 0x00000000,	//	Card, doesn't have any added capabilities
	CAP_C_HW_INTERLOCK		= 0x00000001,	//	Card supports hardware interlock
	CAP_C_MEASUREMENT		= 0x00000002,	//	Card supports measurement capabilities
	CAP_C_RELAY_COUNT		= 0x00000004	//	Card supports Relay counting capabilities
};

// A.J. 07-Sept-2023
/* Output Subunit capabilities */
enum
{
	NO_OS_CAPABILITIES = 0x00000000,				//	Subunit, doesn't have any added capabilities
	CAP_OS_DIG_IN_PROG_THRESHOLD = 0x00000001	//	Digital input subunit has programmable threshold in decimal values (added for 40-414) 
};

#ifndef THERMO_ENUMS
#define THERMO_ENUMS

enum {
	TC_B ,
	TC_E ,
	TC_J ,
	TC_K ,
	TC_N ,
	TC_R ,
	TC_S ,
	TC_T 
};

enum {
	DEG_C ,
	DEG_F ,
	DEG_K 
};

enum {
	PRT_IEC,
	PRT_USR,
	PRT_RTD
};

#endif // THERMO_ENUMS

// 41-770-XXX - DAC card - Modes
enum {
	DAC_MODE_VOLTAGE = 0x0,		// Voltage Mode
	DAC_MODE_CURRENT = 0x1		// Current Mode
};

// 41-770-XXX - DAC card - Voltage Range
enum {
	DAC_VOLT_RANGE_AUTO = 0x0,	// Auto range
	DAC_VOLT_RANGE_1V = 0x1,	// -1V to 1V
	DAC_VOLT_RANGE_2V = 0x2,	// -2V to 2V
	DAC_VOLT_RANGE_5V = 0x3,	// -5V to 5V
	DAC_VOLT_RANGE_10V = 0x4,	// -10V to 10V
	DAC_VOLT_RANGE_20V = 0x5,	// -20V to 20V
	DAC_VOLT_RANGE_OVto40V = 0x6	// 0V to 40V
};

// 41-770-XXX - DAC card - Current Range
enum {
	DAC_CURR_RANGE_AUTO	= 0x0,	// Auto range
	DAC_CURR_RANGE_LOW = 0x1,	// -5 mA to 5 mA
	DAC_CURR_RANGE_MED = 0x2,	// -10 mA to 10 mA
	DAC_CURR_RANGE_HIGH	= 0x3	// -20 mA to 20 mA
};

#define DIO_PAT_FILE_ERR_LEN_MAX	14000

// 41-450-XXX - Comparator - Polarity
enum {
	CMP_POL_BI	= 0x0,	// Bipolar Mode
	CMP_POL_UNI = 0x1	// Unipolar Mode
};

// 41-450-XXX - Comparator - Range
enum {
	CMP_RANGE_DISC	= 0x0,	// Input Signal Disconnected
	CMP_RANGE_100V	= 0x1,	// bipolar +/-100V, unipolar 0 - 100V;
	CMP_RANGE_50V	= 0x2,	// bipolar +/-50V, unipolar 0 - 50V;
	CMP_RANGE_40V	= 0x3,	// bipolar +/-40V, unipolar 0 - 40V;
	CMP_RANGE_33V	= 0x4,	// bipolar +/-33V, unipolar 0 - 33V;
	CMP_RANGE_28V	= 0x5,	// bipolar +/-28V, unipolar 0 - 28V;
	CMP_RANGE_22V	= 0x6,	// bipolar +/-22V, unipolar 0 - 22V;
	CMP_RANGE_18V	= 0x7	// bipolar +/-18V, unipolar 0 - 18V;
};

// 41-450-XXX - Comparator - Detection Modes
enum {
	CMP_EDGE_DISABLED	= 0x0,	// edge detection disabled,
	CMP_EDGE_RISING		= 0x1,	// rising edge detection,
	CMP_EDGE_FALLING	= 0x2,	// falling edge detection,
	CMP_EDGE_EITHER		= 0x3	// either edge detection.
};

// 41-450-XXX - Comparator - Virtual Channel Operation
enum {
	CMP_VIR_OR	= 0x0,	// logical OR,
	CMP_VIR_AND	= 0x1,	// logical AND.
};

//void ListMemory();

DWORD _stdcall PIL_Eeprom_Burn(DWORD CardNum, char *filename) MYATTR;

void _stdcall PIL_ClearSharedMemory() MYATTR;

void _stdcall PIL_Sleep(DWORD us) MYATTR;
DWORD _stdcall PIL_WaitForChange(DWORD CardNum, DWORD SubUnit) MYATTR;
DWORD _stdcall PIL_GetSize(DWORD CardNum, DWORD SubUnit, DWORD *bits, DWORD *dwords) MYATTR;


/* =============================================================================
 * Function:	get Pickering card identification string
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				Str     = pointer to character string to receive result
 * Returns:		0 = success; non-zero = error code
 * The result string contains <type code>,<serial number>,<revision number>.
 */
DWORD _stdcall PIL_CardId(DWORD CardNum, CHAR *Str) MYATTR;

/* =============================================================================
 * Function:	get Pickering card location information
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				Bus     = pointer to DWORD to receive Bus result value
 *				Slot    = pointer to DWORD to receive Slot result value
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_CardLoc(DWORD CardNum, DWORD *Bus, DWORD *Slot) MYATTR;

/* =============================================================================
 * Function:	obtain count of card operations
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				Count   = pointer to variable to receive the result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_CardOpsCount(DWORD CardNum, DWORD *Count) MYATTR;

/* =============================================================================
 * Function:	obtain count of current card closures
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *                              mode    = 0 for current closures, 1 for projected closures
 *				Count   = pointer to variable to receive the result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_CardClosureCount(DWORD CardNum, DWORD mode, DWORD *Count) MYATTR;

/* =============================================================================
 * Function:	clear all output sub-units of all open Pickering cards
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ClearAll(void) MYATTR;

/* =============================================================================
 * Function:	clear all output sub-units on a card
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ClearCard(DWORD CardNum) MYATTR;

/* =============================================================================
 * Function:	clear the switch mask for an output sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ClearMask(DWORD CardNum, DWORD OutSub) MYATTR;

/* =============================================================================
 * Function:	clear all outputs of a sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ClearSub(DWORD CardNum, DWORD OutSub) MYATTR;

/* =============================================================================
 * Function:	Close all open Pickering cards
 */
void _stdcall PIL_CloseCards(void) MYATTR;

/* =============================================================================
 * Function:	close a card, specified by Pickering card reference
 * Argument:	CardNum = Pickering card reference of target (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_CloseSpecifiedCard(DWORD CardNum) MYATTR;

/* =============================================================================
 * Function:	get a sub-unit's closure limit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Limit   = pointer to DWORD variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ClosureLimit(DWORD CardNum, DWORD OutSub, DWORD *Limit) MYATTR;


/* =============================================================================
 * Function:	get diagnostic information
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				Str     = pointer to character string to receive result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_Diagnostic(DWORD CardNum, CHAR *Str) MYATTR;

/* =============================================================================
 * Function:	get Pickering card input and output sub-unit counts
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				InSubs  = pointer to variable to receive input sub-unit count
 *				OutSubs = pointer to variable to receive output sub-unit count
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_EnumerateSubs(DWORD CardNum, DWORD *InSubs, DWORD *OutSubs) MYATTR;

/* =============================================================================
 * Function:	get a string description of an error code
 * Arguments:	ErrorCode = the error code to be described
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ErrorMessage(DWORD ErrorCode, CHAR *Str) MYATTR;

/* =============================================================================
 * Function:	set or clear a single mask bit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				BitNum  = output bit number (unity-based)
 *				Action  = TRUE (for MASKED) or FALSE (for UNMASKED)
 * Returns: 0 = success; non-zero = error code
 */
DWORD _stdcall PIL_MaskBit(DWORD CardNum, DWORD OutSub, DWORD BitNum, BOOL Action) MYATTR;

/* =============================================================================
 * Function:	set or clear a matrix crosspoint's mask
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Row     = crosspoint row (Y) location (unity-based)
 *				Column  = crosspoint column (X) location (unity-based)
 *				Action  = TRUE (for MASKED) or FALSE (for UNMASKED)
 * Returns: 0 = success; non-zero = error code
 */
DWORD _stdcall PIL_MaskCrosspoint(DWORD CardNum, DWORD OutSub, DWORD Row, DWORD Column, BOOL Action) MYATTR;

/* =============================================================================
 * Function:	operate a single output bit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				BitNum  = output bit number (unity-based)
 *				Action  = TRUE (for ON) or FALSE (for OFF)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_OpBit(DWORD CardNum, DWORD OutSub, DWORD BitNum, BOOL Action) MYATTR;

/* =============================================================================
 * Function:	set the state of a matrix crosspoint
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Row     = crosspoint row (Y) location (unity-based)
 *				Column  = crosspoint column (X) location (unity-based)
 *				Action  = TRUE (for ON) or FALSE (for OFF)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_OpCrosspoint(DWORD CardNum, DWORD OutSub, DWORD Row, DWORD Column, BOOL Action) MYATTR;

/* =============================================================================
 * Function:	Locate and open all installed Pickering cards.
 * Returns:		the number of Pickering cards located and opened.
 */
DWORD _stdcall PIL_OpenCards(void) MYATTR;

/* =============================================================================
 * Function:	open a card, specified by logical bus and slot location
 * Arguments:	Bus = logical bus location of card to open
 *				Slot = logical slot location of card to open
 *				CardNum = pointer to variable to receive the Pickering card
 *							reference of target (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_OpenSpecifiedCard(DWORD Bus, DWORD Slot, DWORD *CardNum) MYATTR;

/* =============================================================================
 * Function:	open a card, specified by chassis slot location
 * Arguments:	ChassisSlot = Slot location of card in the chassis, to open
 *				CardNum = pointer to variable to receive the Pickering card
 *							reference of target (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_OpenCardBySlot(DWORD ChassisSlot, DWORD* CardNum) MYATTR;

/* =============================================================================
 * Function:	read the state of an individual input
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				InSub   = sub-unit of target to read (unity-based)
 *				BitNum  = input bit number (unity-based)
 *				State   = pointer to BOOL variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ReadBit(DWORD CardNum, DWORD InSub, DWORD BitNum, BOOL *State) MYATTR;

/* =====================================================================
 * Function:	read a calibration value from EEPROM
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Idx     = calibration value index number (unity-based)
 *				Data =  pointer to variable to receive result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ReadCal(DWORD CardNum, DWORD OutSub, DWORD Idx, DWORD *Data) MYATTR;

/* =============================================================================
 * Function:	read data from input sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				InSub   = sub-unit of target to read (unity-based)
 *				Data    = pointer to DWORD array to accept result
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ReadSub(DWORD CardNum, DWORD InSub, DWORD *Data) MYATTR;






/* =============================================================================
 * Function:	Applies switch patterns to all cards
 * Returns:		0 = success; non-zero = error_code
 */
DWORD _stdcall PIL_SyncAll( void) MYATTR;

/* =============================================================================
 * Function:	Aborts switch pattern and restores them to the previous state
 * Returns:		0 = success; non-zero = error_code
 */
DWORD _stdcall PIL_AbortAll( void) MYATTR;

/* =============================================================================
 * Function:	Applies switch pattern to a specified card
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 * Returns:		0 = success; non-zero = error_code
 */
DWORD _stdcall PIL_SyncCard(DWORD CardNum) MYATTR;

/* =============================================================================
 * Function:	Aborts switch pattern on a specified card and restores it to its previous state
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 * Returns:		0 = success; non-zero = error_code
 */
DWORD _stdcall PIL_AbortCard(DWORD CardNum) MYATTR;







/* =============================================================================
 * Function:	get a sub-unit's settling time in microseconds
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Time   = pointer to DWORD variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SettleTime(DWORD CardNum, DWORD OutSub, DWORD *Time) MYATTR;

/* =============================================================================
 * Function:	get status information for a Pickering card
 * Argument:	CardNum = Pickering card reference of target (unity-based)
 * Returns:		bit-flags indicating the status of the specified card
 */
DWORD _stdcall PIL_Status(DWORD CardNum) MYATTR;

/* =============================================================================
 * Function:	get Pickering card sub-unit information (numeric format)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Out     = TRUE for output sub-unit, FALSE for input sub-unit
 *				TypeNum = pointer to variable to receive type code result
 *				Rows    = pointer to variable to receive row dimension result
 *				Cols    = pointer to variable to receive column dimension result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SubInfo(DWORD CardNum, DWORD SubNum, BOOL Out, DWORD *TypeNum, DWORD *Rows, DWORD *Cols) MYATTR;

/* =============================================================================
 * Function:	get status information for a sub-unit of a Pickering card
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 * Returns:		bit-flags indicating the status of the specified sub-unit
 */
DWORD _stdcall PIL_SubStatus(DWORD CardNum, DWORD SubNum) MYATTR;

/* =============================================================================
 * Function:	get Pickering card sub-unit information (in string format)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Out     = TRUE for output sub-unit, FALSE for input sub-unit
 *				Str     = pointer to character string to receive result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SubType(DWORD CardNum, DWORD SubNum, BOOL Out, CHAR *Str) MYATTR;

/* =============================================================================
 * Function:	get PIL driver version
 * Returns:		version number of PIL software driver, for example
 *				return value = 100 indicates version 1.00
 */
DWORD _stdcall PIL_Version(void) MYATTR;

/* =============================================================================
 * Function:	get the state of an individual output bit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				BitNum  = output bit number (unity-based)
 *				State   = pointer to BOOL variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ViewBit(DWORD CardNum, DWORD OutSub, DWORD BitNum, BOOL *State) MYATTR;

/* =============================================================================
 * Function:	get the state of a matrix crosspoint
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Row     = crosspoint row (Y) location (unity-based)
 *				Column  = crosspoint column (X) location (unity-based)
 *				State   = pointer to BOOL variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ViewCrosspoint(DWORD CardNum, DWORD OutSub, DWORD Row, DWORD Column, BOOL *State) MYATTR;

/* =============================================================================
 * Function:	get the switch mask of an output sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = pointer to DWORD array to accept result
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ViewMask(DWORD CardNum, DWORD OutSub, DWORD *Data) MYATTR;

/* =============================================================================
 * Function:	get the state of an individual switch mask bit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				BitNum  = output bit number (unity-based)
 *				State   = pointer to BOOL variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ViewMaskBit(DWORD CardNum, DWORD OutSub, DWORD BitNum, BOOL *State) MYATTR;

/* =============================================================================
 * Function:	get the state of a matrix crosspoint's mask
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Row     = crosspoint row (Y) location (unity-based)
 *				Column  = crosspoint column (X) location (unity-based)
 *				State   = pointer to BOOL variable to accept result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ViewMaskCrosspoint(DWORD CardNum, DWORD OutSub, DWORD Row, DWORD Column, BOOL *State) MYATTR;

/* =============================================================================
 * Function:	get the state of an output sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = pointer to DWORD array to accept result
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ViewSub(DWORD CardNum, DWORD OutSub, DWORD *Data) MYATTR;

/* =====================================================================
 * Function:	write a calibration value to EEPROM
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Idx     = calibration value index number (unity-based)
 *				Data =  calibration value to write
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_WriteCal(DWORD CardNum, DWORD OutSub, DWORD Idx, DWORD Data) MYATTR;

/* =============================================================================
 * Function:	set the switch mask for an output sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 *				Data    = pointer to array of DWORD values to be used as the mask
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The appropriate number of least significant bits in
 * the data array are written into the mask. Writing a '1' bit into the mask
 * disables the corresponding switch for PIL_OpBit(), PIL_OpCrosspoint(),
 * PIL_WriteSub(), PIL_WriteSub_s() and PIL_WriteSubArray() operations.
 */
DWORD _stdcall PIL_WriteMask(DWORD CardNum, DWORD OutSub, DWORD *Data) MYATTR;

/* =============================================================================
 * Function:	write data to an output sub-unit
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 *				Data    = pointer to array of DWORD values to be written
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The appropriate number of least significant bits in
 * the data array are written.
 */
DWORD _stdcall PIL_WriteSub(DWORD CardNum, DWORD OutSub, DWORD *Data) MYATTR;



/* =============================================================================
 * Function:    Get card current operating temperature
 * Arguments:   CardNum = Pickering card reference of target (unity-based)
 *              corf    = 0 for celcius, 1 for farenheit
 *              result  = pointer to a variable to receive the result
 * Returns:     0 = success; non-zero = error code or sensor not fitted
 */
DWORD _stdcall PIL_GetCardTemperature(DWORD CardNum, DWORD corf, double *result) MYATTR;



/* ********************************************************************************
 * The following functions are SAFEARRAY-based equivalents for PIL_ViewMask(),
 * PIL_ViewSub(), PIL_WriteMask() and PIL_WriteSub(). Although present mainly to
 * provide secure array handling in Visual Basic, they are also usable in Visual C++.
 * They are not supported in environments other than WIN32 or in LabWindows/CVI.
 * ********************************************************************************
 */


#if (defined(WIN32) || defined(_WIN64))
#ifndef _CVI_

/* =============================================================================
 * Function:	get the switch mask of an output sub-unit (in a SAFEARRAY)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = Pointer to Pointer to SafeArray (of longwords) to accept result
 * Returns:		0 = success; non-zero = error code
 * The linear data array (vector) must be of sufficient size to hold the number
 * of bits representing the specified sub-unit. The result occupies the appropriate
 * number of least significant bits in the array.
 */
DWORD _stdcall PIL_ViewMaskArray(DWORD CardNum, DWORD OutSub, LPSAFEARRAY FAR* Data) MYATTR;

/* =============================================================================
 * Function:	get the state of an output sub-unit (in a SAFEARRAY)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = Pointer to Pointer to SAFEARRAY (of longwords) to
 *							accept result
 * Returns:		0 = success; non-zero = error code
 * The linear data array (vector) must be of sufficient size to hold the number
 * of bits representing the specified sub-unit. The result occupies the appropriate
 * number of least significant bits in the array.
 */
DWORD _stdcall PIL_ViewSubArray(DWORD CardNum, DWORD OutSub, LPSAFEARRAY FAR* Data) MYATTR;

/* =============================================================================
 * Function:	set the switch mask for an output sub-unit (using a SAFEARRAY)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target (unity-based)
 *				Data    = Pointer to Pointer to SAFEARRAY (of longwords) containing mask data
 * Returns:		0 = success; non-zero = error code
 * The linear data array (vector) must be of sufficient size to hold the number
 * of bits representing the specified sub-unit. The appropriate number of least
 * significant bits in the array are written to the mask.
 */
DWORD _stdcall PIL_WriteMaskArray(DWORD CardNum, DWORD OutSub, LPSAFEARRAY FAR* Data) MYATTR;

/* =============================================================================
 * Function:	write data to an output sub-unit (using a SAFEARRAY)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 *				Data    = Pointer to Pointer to SAFEARRAY (of longwords) containing
 *							data to be written
 * Returns:		0 = success; non-zero = error code
 * The linear data array (vector) must be of sufficient size to hold the number
 * of bits representing the specified sub-unit. The appropriate number of least
 * significant bits in the array are written.
 */
DWORD _stdcall PIL_WriteSubArray(DWORD CardNum, DWORD OutSub, LPSAFEARRAY FAR* Data) MYATTR;

#endif
#endif

/* ********************************************************************************
 * Attenuator specific functions.
 * ********************************************************************************
 */

/* =============================================================================
 * Function:	get attenuator sub-unit information (in string format)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Str     = pointer to character string to receive result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenType(DWORD CardNum, DWORD SubNum, char *Str) MYATTR;

/* =============================================================================
 * Function:	get attenuator sub-unit information (numeric format)
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				TypeNum  = pointer to variable to receive type code result
 *				NumSteps = pointer to variable to receive step count result
 *				StepSize = pointer to variable to receive step size result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenInfo(DWORD CardNum, DWORD SubNum, DWORD *TypeNum, DWORD *NumSteps, float *StepSize) MYATTR;

/* =============================================================================
 * Function:	set attenuation value
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				Atten    = the attenuation value to set
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenSetAttenuation(DWORD CardNum, DWORD SubNum, float Atten) MYATTR;

/* =============================================================================
 * Function:	get attenuation value
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				Atten    = pointer to variable to receive the attenuation value
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenGetAttenuation(DWORD CardNum, DWORD SubNum, float *Atten) MYATTR;

/* =============================================================================
 * Function:	get the attenuation value associated with a numbered pad
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				PadNum   = the pad number (unity-based)
 *				Atten    = pointer to variable to receive the attenuation value
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenPadValue(DWORD CardNum, DWORD SubNum, DWORD PadNum, float *Atten) MYATTR;

/* ********************************************************************************
 * Power supply specific functions.
 * ********************************************************************************
 */

/* PSU capability flag bits for PIL_PsuInfo() */
enum
{
	PSU_CAP_OUTPUT_CONTROL		= 0x00000001,	/* Has output on/off control */
	PSU_CAP_OUTPUT_SENSE		= 0x00000002,	/* Has logic-level sensing of output active state */
	PSU_CAP_PROG_VOLTAGE		= 0x00000004,	/* Output voltage is programmable */
	PSU_CAP_PROG_CURRENT		= 0x00000008,	/* Output current is programmable */
	PSU_CAP_CURRENT_MODE_SENSE	= 0x00000010	/* Can sense if operating in current-limited mode */
};

/* =============================================================================
 * Function:	get power supply sub-unit information (in string format)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Str     = pointer to character string to receive result
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_PsuType(DWORD CardNum, DWORD SubNum, CHAR *Str) MYATTR;

/* =============================================================================
 * Function:	get power supply sub-unit information (numeric format)
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				TypeNum  = pointer to variable to receive the type code
 *				Voltage  = pointer to variable to receive rated output voltage
 *				Current  = pointer to variable to receive rated output current
 *				Precis   = pointer to variable to receive converter precision (for programmable models - bits)
 *				Capabilities = pointer to variable to receive capability flags
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_PsuInfo(DWORD CardNum, DWORD SubNum, DWORD *TypeNum, double *Voltage, double *Current, DWORD *Precis, DWORD *Capabilities) MYATTR;

/* =============================================================================
 * Function:	set power supply output voltage
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				Voltage  = the voltage to set
 * Returns:		0 = success; non-zero = error code
 * Note:		The output voltage will be set to the nearest available DAC
 *				step value.
 */
DWORD _stdcall PIL_PsuSetVoltage(DWORD CardNum, DWORD SubNum, double Voltage) MYATTR;

/* =============================================================================
 * Function:	get power supply output voltage
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				Voltage  = pointer to variable to receive the voltage value
 * Returns:		0 = success; non-zero = error code
 * Note:		Obtains the nominal voltage to which the output voltage has
 *				been set by PIL_PsuSetVoltage().
 */
DWORD _stdcall PIL_PsuGetVoltage(DWORD CardNum, DWORD SubNum, double *Voltage) MYATTR;

/* =============================================================================
 * Function:	enable/disable the output of a power supply
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum   = sub-unit of target to access (unity-based)
 *				State    = 1 to enable, 0 to disable output
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_PsuEnable(DWORD CardNum, DWORD SubNum, BOOL State) MYATTR;


/* =============================================================================
 * Function:	get an LVDT cards dsPIC status bytes
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				dsPIC0   = controller to interogate (zero-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_LVDTGetStatus(DWORD CardNum, DWORD dsPIC0, char *data);

/* =============================================================================
 * NOTE: PSU status information can be obtained using the general-purpose
 * function PIL_SubStatus
 */

/* ********************************************************************************
 * Functions supporting arbitrary switch access in sub-units with auto-isolation
 * and/or auto-loopthru
 * ********************************************************************************
 */

/* AttrCode values for PIL_SubAttribute() */
enum
{
	SUB_ATTR_CHANNEL_SUBSWITCHES	= 1,		/* Gets number of subswitches per logical channel */
	SUB_ATTR_X_ISO_SUBSWITCHES		= 2,		/* Gets number of subswitches per logical X-isolator */
	SUB_ATTR_Y_ISO_SUBSWITCHES		= 3,		/* Gets number of subswitches per logical Y-isolator */
	SUB_ATTR_X_LOOPTHRU_SUBSWITCHES	= 4,		/* Gets number of subswitches per logical X-loopthru */
	SUB_ATTR_Y_LOOPTHRU_SUBSWITCHES	= 5,		/* Gets number of subswitches per logical Y-loopthru */
	SUB_ATTR_MATRIXP_TOPOLOGY		= 6,		/* Gets a code representing MATRIXP topology */

	SUB_ATTR_NUM_X_SEGMENTS			= 0x100,	/* Gets number of X-axis segments */
	SUB_ATTR_X_SEGMENT01_SIZE		= 0x101,	/* Gets size of X-axis segment 1 */
	SUB_ATTR_X_SEGMENT02_SIZE		= 0x102,	/* Gets size of X-axis segment 2 */
	SUB_ATTR_X_SEGMENT03_SIZE		= 0x103,	/* Gets size of X-axis segment 3 */
	SUB_ATTR_X_SEGMENT04_SIZE		= 0x104,	/* Gets size of X-axis segment 4 */
	SUB_ATTR_X_SEGMENT05_SIZE		= 0x105,	/* Gets size of X-axis segment 5 */
	SUB_ATTR_X_SEGMENT06_SIZE		= 0x106,	/* Gets size of X-axis segment 6 */
	SUB_ATTR_X_SEGMENT07_SIZE		= 0x107,	/* Gets size of X-axis segment 7 */
	SUB_ATTR_X_SEGMENT08_SIZE		= 0x108,	/* Gets size of X-axis segment 8 */
	SUB_ATTR_X_SEGMENT09_SIZE		= 0x109,	/* Gets size of X-axis segment 9 */
	SUB_ATTR_X_SEGMENT10_SIZE		= 0x10A,	/* Gets size of X-axis segment 10 */
	SUB_ATTR_X_SEGMENT11_SIZE		= 0x10B,	/* Gets size of X-axis segment 11 */
	SUB_ATTR_X_SEGMENT12_SIZE		= 0x10C,	/* Gets size of X-axis segment 12 */
	SUB_ATTR_X_SEGMENT13_SIZE		= 0x10D,	/* Gets size of X-axis segment 13 */
	SUB_ATTR_X_SEGMENT14_SIZE		= 0x10E,	/* Gets size of X-axis segment 14 */
	SUB_ATTR_X_SEGMENT15_SIZE		= 0x10F,	/* Gets size of X-axis segment 15 */
	SUB_ATTR_X_SEGMENT16_SIZE		= 0x110,	/* Gets size of X-axis segment 16 */
	SUB_ATTR_X_SEGMENT17_SIZE		= 0x111,	/* Gets size of X-axis segment 17 */
	SUB_ATTR_X_SEGMENT18_SIZE		= 0x112,	/* Gets size of X-axis segment 18 */
	SUB_ATTR_X_SEGMENT19_SIZE		= 0x113,	/* Gets size of X-axis segment 19 */
	SUB_ATTR_X_SEGMENT20_SIZE		= 0x114,	/* Gets size of X-axis segment 20 */
	SUB_ATTR_X_SEGMENT21_SIZE		= 0x115,	/* Gets size of X-axis segment 21 */
	SUB_ATTR_X_SEGMENT22_SIZE		= 0x116,	/* Gets size of X-axis segment 22 */
	SUB_ATTR_X_SEGMENT23_SIZE		= 0x117,	/* Gets size of X-axis segment 23 */
	SUB_ATTR_X_SEGMENT24_SIZE		= 0x118,	/* Gets size of X-axis segment 24 */

	SUB_ATTR_NUM_Y_SEGMENTS			= 0x200,	/* Gets number of Y-axis segments */
	SUB_ATTR_Y_SEGMENT01_SIZE		= 0x201,	/* Gets size of Y-axis segment 1 */
	SUB_ATTR_Y_SEGMENT02_SIZE		= 0x202         /* Gets size of Y-axis segment 2 */
};


/* SwitchFunc codes for PIL_OpSwitch() */
enum
{
	SW_FUNC_CHANNEL			= 0,	/* A channel (crosspoint) switch */
	SW_FUNC_X_ISO			= 1,	/* An X-isolation switch */
	SW_FUNC_Y_ISO			= 2,	/* A Y-isolation switch */
	SW_FUNC_X_LOOPTHRU		= 3,	/* An X-loopthru switch */
	SW_FUNC_Y_LOOPTHRU		= 4,	/* A Y-loopthru switch */
	SW_FUNC_X_BIFURCATION	= 5,	/* An X-bifurcation switch */
	SW_FUNC_Y_BIFURCATION	= 6		/* A Y-bifurcation switch */
};

/* SwitchAction codes for PIL_OpSwitch() */
enum
{
	SW_ACT_NONE		= 0,	/* No switch change - just set State result */
	SW_ACT_OPEN		= 1,	/* Open switch */
	SW_ACT_CLOSE	= 2		/* Close switch */
};

/* Codes returned for SUB_ATTR_MATRIXP_TOPOLOGY attribute */
enum
{
	MATRIXP_NOT_APPLICABLE	= 0,	/* Sub-unit is not MATRIXP type */
	MATRIXP_RESTRICTIVE_X	= 1,	/* MATRIXP allowing only one column (X) connection on any row (Y) */
	MATRIXP_RESTRICTIVE_Y	= 2		/* MATRIXP allowing only one row (Y) connection on any column (X) */
};

/* =============================================================================
 * Function:	obtain the value of a sub-unit attribute
 * Arguments:	CardNum       = Pickering card reference of target (unity-based)
 *				SubNum        = sub-unit of target to access (unity-based)
 *				Out           = TRUE for output sub-unit, FALSE for input sub-unit
 *				AttrCode      = code indicating the attribute to be obtained
 *				AttrValue     = pointer to variable to receive the value of the attribute
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SubAttribute(DWORD CardNum, DWORD SubNum, BOOL Out, DWORD AttrCode, DWORD *AttrValue) MYATTR;

/* =============================================================================
 * Function:	operate a specific switch, and/or discover its state
 * Arguments:	CardNum       = Pickering card reference of target (unity-based)
 *				OutSub        = sub-unit of target to access (unity-based)
 *				SwitchFunc    = code indicating the functional group of the switch
 *              SegNum        = the segment location of the switch (unity-based)
 *				SwitchNum     = the number of the switch in its functional group (unity-based)
 *              SubSwitch     = the number of the subswitch to operate (unity-based)
 *				SwitchAction  = code indicating the action to be performed
 *				State         = pointer to variable to receive the state of the switch
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_OpSwitch(DWORD CardNum,
							DWORD OutSub,
							DWORD SwitchFunc,
							DWORD SegNum,
							DWORD SwitchNum,
							DWORD SubSwitch,
							DWORD SwitchAction,
							BOOL *State) MYATTR;

/* =============================================================================
 * Function:	obtain a count of unopened Pickering cards (without opening them)
 * Arguments:   NumCards = pointer to variable to receive the number of cards found
 * Returns:		0 = success; non-zero = error code */
DWORD _stdcall PIL_CountFreeCards(DWORD *NumCards) MYATTR;

/* =============================================================================
 * Function:	obtain a count of potential Pickering cards without testing hardware or checking for errors
 * Arguments:   NumCards = pointer to variable to receive the number of cards found
 * Returns:		0 */
DWORD _stdcall PIL_CountPotentialCards(DWORD *NumCards) MYATTR;

/* =============================================================================
 * Function:	find the locations of unopened Pickering cards (without opening them)
 * Arguments:   NumCards = the number of cards (maximum) for which information is to be obtained
 *              BusList = pointer to array to receive cards' bus locations
 *              SlotList = pointer to array to receive cards' slot locations
 * Returns:		0 = success; non-zero = error code */
DWORD _stdcall PIL_FindFreeCards(DWORD NumCards, DWORD *BusList, DWORD *SlotList) MYATTR;


/* ********************************************************************************
 * Floating-point calibration data functions.
 * ********************************************************************************
 */

/* Values for selecting User or Factory calibration stores */
#define CAL_STORE_USER		0
#define CAL_STORE_FACTORY	1

#define CM_N_CAL_DATA		3

/* =============================================================================
 * Function:	store floating-point calibration value(s) in EEPROM
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Store  = value indicating which store to access (user = 0, factory = 1)
 *				Offset  = offset in the sub-unit's calibration table at which to start (zero-based)
 *				NumValues  = the number of calibration values to write
 *				Data   = pointer to array of calibration values
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_WriteCalFP(DWORD CardNum, DWORD OutSub, DWORD Store, DWORD Offset, DWORD NumValues, double *Data) MYATTR;

/* =============================================================================
 * Function:	read floating-point calibration value(s) from EEPROM
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Store  = value indicating which store to access (user = 0, factory = 1)
 *				Offset  = offset in the sub-unit's calibration table at which to start (zero-based)
 *				NumValues  = the number of calibration values to read
 *				Data   = pointer to array to receive calibration values
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ReadCalFP(DWORD CardNum, DWORD OutSub, DWORD Store, DWORD Offset, DWORD NumValues, double *Data) MYATTR;

/* =============================================================================
 * Function:	write calibration date information to EEPROM
 *              Date information is obtained from the current system date.
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Store  = value indicating which store to access (user = 0, factory = 1)
 *				Interval   = the desired calibration interval (in days)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_WriteCalDate(DWORD CardNum, DWORD OutSub, DWORD Store, DWORD Interval) MYATTR;

/* =============================================================================
 * Function:	read calibration date information from EEPROM
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Store  = value indicating which store to access (user = 0, factory = 1)
 *				Year  = pointer to variable to receive year of calibration
 *				Day   = pointer to variable to receive day in year of calibration
 *				Interval   = pointer to variable to receive calibration interval (in days)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ReadCalDate(DWORD CardNum, DWORD OutSub, DWORD Store, DWORD *Year, DWORD *Day, DWORD *Interval) MYATTR;

/* =============================================================================
 * Function:	set a calibration point
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Idx  = index number of calibration point
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SetCalPoint(DWORD CardNum, DWORD OutSub, DWORD Idx) MYATTR;

/* ********************************************************************************
 * Programmable resistor specific functions.
 * ********************************************************************************
 */

/* Mode codes for PIL_ResSetResistance() */
enum
{
	RES_MODE_SET							= 0,	// Legacy/Default mode to support existing break before make with settling delay
	RES_MODE_MBB							= 1,	// New mode to suport make before break with settling delay
	RES_MODE_APPLY_PATTERN_IMMEDIATE		= 2,	// Apply new pattern immediately and wait till settling delay
	RES_MODE_NO_SETTLING_DELAY				= 4,	// Disable settling delay
													// This mode is same as DriverMode NO_WAIT, but at sub-unit level
	RES_MODE_DONT_SET	= 999,	// Do the calculations but don't set the card
	RES_MODE_END		= 9999
};

/* =============================================================================
 * Function:	set resistance as close as possible to the given value
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Mode  = a value indicating how the given resistance value is to be applied
 *				Resistance   = the resistance value
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ResSetResistance(DWORD CardNum, DWORD OutSub, DWORD Mode, double Resistance) MYATTR;

/* =============================================================================
 * Function:	obtain the set resistance value
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				Resistance   = pointer to variable to receive the resistance value
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ResGetResistance(DWORD CardNum, DWORD OutSub, double *Resistance) MYATTR;

/* Capabilites flag bits for PIL_ResInfo */
enum
{
	RES_CAP_NONE	= 0x00000000UL,	/* No special capabilities */
	RES_CAP_PREC	= 0x00000001UL,	/* Supports precision setting (40-260 etc.) */
	RES_CAP_ZERO	= 0x00000002UL,	/* Supports "zero ohms" setting */
	RES_CAP_INF		= 0x00000004UL,	/* Supports infinity setting */
	RES_CAP_REF		= 0x00000008UL	/* Supports reference calibration value (e.g. 40-265) */
};

/* =============================================================================
 * Function:	obtain resistor characteristics
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to access (unity-based)
 *				MinRes  = pointer to variable to receive the minimum resistance setting
 *				MaxRes  = pointer to variable to receive the maximum resistance setting
 *				RefRes  = pointer to variable to receive the reference resistance value
 *				PrecPC  = pointer to variable to receive percentage precision (+/- percent)
 *				PrecDelta   = pointer to variable to receive delta precision (+/- ohms)
 *				Int1 = pointer to variable to receive (currently unused) value
 *				IntDelta = pointer to variable to receive internal precision (+/- ohms)
 *				Capabilities   = pointer to variable to receive capabilities flags
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ResInfo(DWORD CardNum, DWORD OutSub, double *MinRes, double *MaxRes, double *RefRes, double *PrecPC, double *PrecDelta, double *Int1, double *IntDelta, DWORD *Capabilities) MYATTR;

/* ********************************************************************************
 * Battery Simulator (BATT type) specific functions.
 * ********************************************************************************
 */

enum
{
	BATT_ALL_BATT_SUB_UNITS	= 0UL		/* Sub-unit number to make operation affect all BATT sub-units */
};

/* =============================================================================
 * Function:	set Battery Simulator (BATT type) channel output voltage
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Voltage = the voltage to set (in Volts)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattSetVoltage(DWORD CardNum, DWORD SubNum, double Voltage) MYATTR;

/* =============================================================================
 * Function:	get Battery Simulator (BATT type) channel output voltage
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Voltage = pointer to variable to receive the voltage currently set (in Volts)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattGetVoltage(DWORD CardNum, DWORD SubNum, double *Voltage) MYATTR;

/* =============================================================================
 * Function:	set Battery Simulator (BATT type) channel sink current
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Current = the current to set (in Amps)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattSetCurrent(DWORD CardNum, DWORD SubNum, double Current) MYATTR;

/* =============================================================================
 * Function:	get Battery Simulator (BATT type) channel sink current
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based)
 *				Current = pointer to variable to receive the current currently set (in Amps)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattGetCurrent(DWORD CardNum, DWORD SubNum, double *Current) MYATTR;

/* =============================================================================
 * Function:	set Battery Simulator (BATT type) channel output enable states
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based, or BATT_ALL_BATT_SUB_UNITS)
 *				Pattern = the enable state to set for a given channel; or a pattern of
 *				channel outputs to enable ('1' bits enable corresponding channel)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattSetEnable(DWORD CardNum, DWORD SubNum, DWORD Pattern) MYATTR;

/* =============================================================================
 * Function:	get Battery Simulator (BATT type) channel output enable states
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based, or BATT_ALL_BATT_SUB_UNITS)
 *				Pattern = pointer to variable to receive a given channel's enable state;
 *				or a pattern of channel outputs currently enabled ('1' bits indicate
 *				the corresponding channel is enabled)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattGetEnable(DWORD CardNum, DWORD SubNum, DWORD *Pattern) MYATTR;

/* =============================================================================
 * Function:	get Battery Simulator (BATT type) interlock state
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Interlock = pointer to variable to receive the interlock state ('1' = interlock intact)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_BattReadInterlockState(DWORD CardNum, DWORD SubNum, BOOL *Interlock) MYATTR;


/* ********************************************************************************
 * Voltage Source (VSOURCE type) specific functions.
 * ********************************************************************************
 */

enum
{
	VSOURCE_ALL_VSOURCE_SUB_UNITS	= 0UL		/* Sub-unit number to make operation affect all VSOURCE sub-units */
};

/* =============================================================================
 * Function:	set Voltage Source (VSOURCE type) range
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Range     = the range to set
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceSetRange(DWORD CardNum, DWORD SubNum, double Range) MYATTR;

/* =============================================================================
 * Function:	get Voltage Source (VSOURCE type) range
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Range     = pointer to variable to receive the present range setting
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceGetRange(DWORD CardNum, DWORD SubNum, double *Range) MYATTR;

/* =============================================================================
 * Function:	set Voltage Source (VSOURCE type) output voltage
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Voltage   = the voltage to set
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceSetVoltage(DWORD CardNum, DWORD SubNum, double Voltage) MYATTR;

/* =============================================================================
 * Function:	get Voltage Source (VSOURCE type) output voltage
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Voltage   = pointer to variable to receive the present voltage setting
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceGetVoltage(DWORD CardNum, DWORD SubNum, double *Voltage) MYATTR;

/* =============================================================================
 * Function:	set Voltage Source (VSOURCE type) channel output enable states
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based, or VSOURCE_ALL_VSOURCE_SUB_UNITS)
 *				Pattern = the enable state to set for a given channel; or a pattern of
 *				channel outputs to enable ('1' bits enable corresponding channel)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceSetEnable(DWORD CardNum, DWORD SubNum, DWORD Pattern) MYATTR;

/* =============================================================================
 * Function:	get Voltage Source (VSOURCE type) channel output enable states
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				SubNum  = sub-unit of target to access (unity-based, or VSOURCE_ALL_VSOURCE_SUB_UNITS)
 *				Pattern = pointer to variable to receive a given channel's enable state;
 *				or a pattern of channel outputs currently enabled ('1' bits indicate
 *				the corresponding channel is enabled)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_VsourceGetEnable(DWORD CardNum, DWORD SubNum, DWORD *Pattern) MYATTR;


/* ********************************************************************************
 * Secure versions of functions accessing character strings or DWORD arrays.
 * ********************************************************************************
 */

/* =============================================================================
 * Function:	get Pickering card identification string (secure version)
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 * The result string contains <type code>,<serial number>,<revision number>.
 */
DWORD _stdcall PIL_CardId_s(DWORD CardNum, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	get diagnostic information (secure version)
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_Diagnostic_s(DWORD CardNum, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	get a string description of an error code (secure version)
 * Arguments:	ErrorCode = the error code to be described
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_ErrorMessage_s(DWORD ErrorCode, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	get Pickering card sub-unit information, in string format (secure version)
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Out       = TRUE for output sub-unit, FALSE for input sub-unit
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_SubType_s(DWORD CardNum, DWORD SubNum, BOOL Out, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	get attenuator sub-unit information, in string format (secure version)
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_AttenType_s(DWORD CardNum, DWORD SubNum, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	get power supply sub-unit information, in string format (secure version)
 * Arguments:	CardNum   = Pickering card reference of target (unity-based)
 *				SubNum    = sub-unit of target to access (unity-based)
 *				Str       = pointer to character string to receive result
 *				StrLen    = length of the string buffer
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_PsuType_s(DWORD CardNum, DWORD SubNum, CHAR *Str, DWORD StrLen) MYATTR;

/* =============================================================================
 * Function:	read data from input sub-unit (secure version)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				InSub   = sub-unit of target to read (unity-based)
 *				Data    = pointer to DWORD array to accept result
 *				DataLen = number of DWORD elements in the Data array
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ReadSub_s(DWORD CardNum, DWORD InSub, DWORD *Data, DWORD DataLen) MYATTR;

/* =============================================================================
 * Function:	get the switch mask of an output sub-unit (secure version)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = pointer to DWORD array to accept result
 *				DataLen = number of DWORD elements in the Data array
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ViewMask_s(DWORD CardNum, DWORD OutSub, DWORD *Data, DWORD DataLen) MYATTR;

/* =============================================================================
 * Function:	get the state of an output sub-unit (secure version)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to view (unity-based)
 *				Data    = pointer to DWORD array to accept result
 *				DataLen = number of DWORD elements in the Data array
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The result occupies the appropriate number of least
 * significant bits in the data array.
 */
DWORD _stdcall PIL_ViewSub_s(DWORD CardNum, DWORD OutSub, DWORD *Data, DWORD DataLen) MYATTR;

/* =============================================================================
 * Function:	set the switch mask for an output sub-unit (secure version)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 *				Data    = pointer to array of DWORD values to be used as the mask
 *				DataLen = number of DWORD elements in the Data array
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The appropriate number of least significant bits in
 * the data array are written into the mask. Writing a '1' bit into the mask
 * disables the corresponding switch for PIL_OpBit(), PIL_OpCrosspoint(),
 * PIL_WriteSub(), PIL_WriteSub_s() and PIL_WriteSubArray() operations.
 */
DWORD _stdcall PIL_WriteMask_s(DWORD CardNum, DWORD OutSub, DWORD *Data, DWORD DataLen) MYATTR;

/* =============================================================================
 * Function:	write data to an output sub-unit (secure version)
 * Arguments:	CardNum = Pickering card reference of target (unity-based)
 *				OutSub  = sub-unit of target to write (unity-based)
 *				Data    = pointer to array of DWORD values to be written
 *				DataLen = number of DWORD elements in the Data array
 * Returns:		0 = success; non-zero = error code
 * The data array must be dimensioned to hold the number of bits representing
 * the specified sub-unit. The appropriate number of least significant bits in
 * the data array are written.
 */
DWORD _stdcall PIL_WriteSub_s(DWORD CardNum, DWORD OutSub, DWORD *Data, DWORD DataLen) MYATTR;

/* =============================================================================
* Function:	Sets the process mode for the driver
* Arguments:	ModeFlags = Bit field of various operating modes
* Returns:		0 = success; non-zero	= error code
*/
DWORD _stdcall PIL_SetMode(DWORD ModeFlags) MYATTR;


/* =============================================================================
 * Function:	obtain the value of a specific attribute
 * Arguments:	CardNum       = Pickering card reference of target (unity-based)
 *				SubNum        = sub-unit of target to access (unity-based)
 *				Out           = TRUE for output sub-unit, FALSE for input sub-unit
 *				AttrCode      = code indicating the attribute to be obtained (see enum with attribute codes for PIL_GetAttribute function, example: ATTR_CURRENT_VAL )
 *                              Parameters    = additional input parameters (not obligatory in some cases)
 *				AttrValue     = pointer to variable to receive the value of the attribute
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_GetAttribute(DWORD CardNum, DWORD SubNum, BOOL Out, DWORD AttrCode, void * pAttrValue) MYATTR;

/* =============================================================================
* Function:	Set the attribute of sub-unit
* Arguments:	CardNum       = Pickering card reference of target (unity-based)
*				SubNum        = sub-unit of target to access (unity-based)
*				Out           = TRUE for output sub-unit, FALSE for input sub-unit
*				AttrCode      = code indicating the attribute to be obtained (see enum with attribute codes for PIL_GetAttribute function, example: ATTR_CURRENT_VAL )
*				pAttrValue    = Pointer to value of the attribute
* Returns:		0 = success; non-zero = error code
*/
DWORD _stdcall PIL_SetAttribute(DWORD CardNum, DWORD SubNum, BOOL Out, DWORD AttrCode, const void * pAttrValue) MYATTR;

/* =============================================================================
* Function:	Initialize function using Alisases

* Arguments:	Alias         = Alias defined in a resource management file	 
*				Storage       = Path to the stored resource management file
*				Access        = Unused
*				CardNum       = Pickering card reference of target (unity-based)
* Returns:		0 = success; non-zero = error code
*/
DWORD _stdcall PIL_Init(CHAR *Alias, CHAR *Storage, DWORD Access, DWORD* CardNum) MYATTR;

/* =============================================================================
 * Function:	Set the direction of a Port.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based)
 *				portDirection =  Direction of the channels in the Port.
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOSetPortDirection(DWORD CardNum, DWORD SubNum, DWORD portDirection) MYATTR;

/* =============================================================================
 * Function:	Get the direction of a Port.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based)
 *				portDirection =  Direction of the channels in the Port (unity-based)
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOGetPortDirection(DWORD CardNum, DWORD SubNum, DWORD* portDirection) MYATTR;

/* =============================================================================
 * Function:	Set the direction of a Channel.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based)
 *				Channel = Channel in the Port to be accessed.
 *				channelDirection =  Direction of the channel.
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOSetChannelDirection(DWORD CardNum, DWORD SubNum, DWORD Channel, BOOL channelDirection) MYATTR;

/* =============================================================================
 * Function:	Get the direction of a Channel.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based).
 *				Channel = Channel in the Port to be accessed (unity-based)
 *				channelDirection =  Direction of the channels in the Port.
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOGetChannelDirection(DWORD CardNum, DWORD SubNum, DWORD Channel, BOOL* channelDirection) MYATTR;

/* =============================================================================
 * Function:	Check whether a PORT on the DIO card is disabled due to overcurrent scenario.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based).
 *				portDisabled =  PORT is Disabled or not.
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOCheckPortDisabled(DWORD CardNum, DWORD SubNum, BOOL* portDisabled) MYATTR;

/* =============================================================================
 * Function:	Re-enable a PORT on the DIO card, which was disabled due to overcurrent scenario.
 * Arguments:	CardNum  = Pickering card reference of target (unity-based)
 *				SubNum = Port (SubUnit) of the DIO Card to be accessed (unity-based).
 * Returns:		0 = success; non-zero = error code
 */
DWORD _stdcall PIL_DIOPortReenable(DWORD CardNum, DWORD SubNum) MYATTR;

#ifdef __cplusplus
}
#endif

#endif // __PILPXI_H__
