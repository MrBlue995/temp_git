#ifndef MNG_TESTPROC_H
#define MNG_TESTPROC_H
	
#include "glob_def.h"
#include "drv_SharedMemory.h"
#include "drv_Oscilloscope.h"

// type definitions
typedef enum
{
	//--- EXCALIBUR 1553  -------------------
	EXCALIBUR_SET_PWR_OFF,
	EXCALIBUR_SET_PWR_ON,
	//--- SHARED MEMORY ---------------------
	CC_SHMEM_SET                       		,
	CC_SHMEM_ASK_CMD                   		,
	CC_SHMEM_GET                       		,
	CC_SHMEM_CHECK                     		,
	CC_SHMEM_ASK_RSP                   		,
	CC_SHMEM_SET_ALL_DIO               		,
	//--- PSU -------------------------------
	CC_PSU_PRIMARY_OUTPUT              		,
	CC_PSU_PRIMARY_VOLTAGE             		,
	CC_PSU_SECONDARY_OUTPUT            		,
	CC_PSU_SECONDARY_VOLTAGE           		,
	CC_PSU_PRIMARY_GET_CURRENT				,
	CC_PSU_PRIMARY_CHECK_CURRENT			,
	CC_PSU_SECONDARY_GET_CURRENT			,
	CC_PSU_SECONDARY_CHECK_CURRENT			,	
	//--- OSCILLOSCOPE ----------------------
    CC_OSC_CONFIG_TIMEBASE             		,
    CC_OSC_CONFIG_CH                   		,
    CC_OSC_CONFIG_TRIGGER              		,
    CC_OSC_INIT_ACQUISITION            		,
    CC_OSC_STOP_ACQUISITION            		,
    CC_OSC_READ_ACQUISITION            		,
    CC_OSC_GET_AMPLITUDE_V             		,
    CC_OSC_GET_FREQ_HZ                 		,
    CC_OSC_GET_RISE_TIME_S             		,
    CC_OSC_GET_FALL_TIME_S             		,
    CC_OSC_GET_VOLTAGE_MAX_V           		,
    CC_OSC_GET_VOLTAGE_MIN_V           		,
    CC_OSC_GET_VOLTAGE_AVG_V           		,
    CC_OSC_GET_VOLTAGE_RMS_V           		,
    CC_OSC_GET_VOLTAGE_VPP_V           		,
    CC_OSC_GET_POS_OVERSHOOT_PC        		,
    CC_OSC_GET_NEG_OVERSHOOT_PC        		,
    CC_OSC_CHECK_AMPLITUDE_V           		,
    CC_OSC_CHECK_FREQ_HZ               		,
    CC_OSC_CHECK_RISE_TIME_S           		,
    CC_OSC_CHECK_FALL_TIME_S           		,
    CC_OSC_CHECK_VOLTAGE_MAX_V         		,
    CC_OSC_CHECK_VOLTAGE_MIN_V         		,
    CC_OSC_CHECK_VOLTAGE_AVG_V         		,
    CC_OSC_CHECK_VOLTAGE_RMS_V         		,
    CC_OSC_CHECK_VOLTAGE_VPP_V         		,
    CC_OSC_CHECK_POS_OVERSHOOT_PC      		,
    CC_OSC_CHECK_NEG_OVERSHOOT_PC      		,
	CC_OSC_CONFIG_RECALL               		,
	//--- GUI -------------------------------
	CC_GUI_POPUP_ACTION                		,
	CC_GUI_POPUP_MEASURE               		,
	CC_GUI_WAIT                        		,
	//--- COMMANDS FOR SPECIFIC TEST --------
	//CC_STC_HOTAS_IO_START              	,			//_AM_ not used in MPMC
	//CC_STC_HOTAS_IO_STOP               	,			//_AM_ not used in MPMC
	//--- SWI -------------------------------
	CC_SWI_CONNECT                     		,
	CC_SWI_DISCONNECT                  		,
	//--- DMM -------------------------------
	CC_DMM_CONFIG_AC_CURR			   		,   
	CC_DMM_CONFIG_AC_VOLT			   		,   	
	CC_DMM_CONFIG_DC_CURR			   		,   	
	CC_DMM_CONFIG_DC_VOLT			   		,   	
	CC_DMM_CONFIG_OHM			       		,       	
	CC_DMM_GET_MEASUREMENT			   		,  	
	CC_DMM_CHECK_MEASUREMENT		   		,	
	//--- SIG -------------------------------
	CC_SIG_RESET							,
	CC_SIG_CONFIG_GENERATOR		   	   		,
	CC_SIG_GENERATOR_START			   		,
	CC_SIG_GENERATOR_STOP			   		,
	CC_SIG_CONFIG_ANALYZER			   		,
	CC_SIG_CONFIG_MEASUREMENT_FREQ	   		,
	CC_SIG_CONFIG_MEASUREMENT_ACVOLT   		,
	CC_SIG_CONFIG_MEASUREMENT_THDN_RATIO	,
	CC_SIG_CONFIG_MEASUREMENT_SNR			,
	CC_SIG_CONFIG_FILTER					,
	CC_SIG_GET_MEASUREMENT_FREQ	       		,
	CC_SIG_GET_MEASUREMENT_ACVOLT	   		,
	CC_SIG_GET_MEASUREMENT_THDN_RATIO  		,
	CC_SIG_GET_MEASUREMENT_SNR				,
	CC_SIG_CHECK_MEASUREMENT_FREQ	   		,
	CC_SIG_CHECK_MEASUREMENT_ACVOLT    		,		
	CC_SIG_CHECK_MEASUREMENT_THDN_RATIO		,
	CC_SIG_CHECK_MEASUREMENT_SNR			,
	CC_SIG_CHECK_RIPPLE						,
	CC_SIG_CHECK_OUT_OF_BAND				,
	CC_SIG_RECORD_MEASUREMENT_AS_REF		,
	CC_SIG_CHECK_ATTENUATION				,
	CC_SIG_CHECK_RIPPLE_COMPRES				,
	//--- REP -------------------------------
	CC_REP_NOTE								,
	//--- MATRIX E PICKERING-----------------
	CC_MAT_SWITCH_ON						,
	CC_MAT_SWITCH_OFF						,
	CC_REL_SWITCH_ON						,
	CC_REL_SWITCH_OFF						,
	// SERIAL TO SPI
	CC_SERIAL_TO_SPI_SET_GPIO,
	//----------------------------------
	CC_MAX_NUM_COMMANDS
} tCmdCodes;


// --- TEST SEQUENCES ---

typedef struct
{
	// --- XML data ---
	char            port     [MAX_SIZE_NAME];		// "IO"
	char            cmd      [MAX_SIZE_NAME];		// "SEND", "GET", "PRIMARY_VOLTAGE", ...
	char            sig_name [MAX_SIZE_NAME];		// "PRIMARY_IO1_OPEN_GND_IN1"
	char			flagName [MAX_SIZE_NAME];
	char            data     [MAX_SIZE_DATA];		// "1", "FF F5 01 02 03"
	char			maxData  [MAX_SIZE_DATA];
	char			tolerance[MAX_SIZE_DATA];
	double			ramp;
	double			rampMaxValue;
	unsigned int	period;
	unsigned int    delay_ms;						// 2000
	unsigned int    report;							// 1
	unsigned int	waitForMs;

	// --- operative data ---

	// step result (EXECUTED_SUCCESS / EXECUTED_FAULT / NOT_EXECUTED)
	int             Result;

} tTestStep;


typedef struct
{
	// --- XML data ---
	char            id  [MAX_SIZE_NAME];
	char            name[MAX_SIZE_NAME];
	unsigned int    num_iterations;
	unsigned int    is_fatal;

	unsigned int    NumSteps;
	tTestStep*      STEP;

	
	// --- operative data ---

	// handles of GUI elements related to the test
	int             hChk;		// checkbox
	int             hLed; 		// square led
	int             hTxt;		// text (test id + title)

	// overall result (EXECUTED_SUCCESS/FAULT)
	int             Result;
	
} tSingleTest;


typedef struct
{
	// --- XML data ---
	char            Scope       [MAX_SIZE_DESCR];
	char            PartNumber  [MAX_SIZE_NAME];
	char            SerialNumber[MAX_SIZE_NAME];
	char            OperatorName[MAX_SIZE_NAME];
	char            Title[MAX_SIZE_NAME];
	
	unsigned int    NumTest;
	tSingleTest*    TEST;

	// --- operative data ---
	//...
	
} tTestScript;

typedef struct{
	
	tSingleTest	*test;
	int			step_i;
	
}	rampStruct;

tTestScript TestSc;

#define MAX_CTRLS_PER_GROUP   64
#define MAX_GROUPS           32
#define MAX_NAME_LEN         64

#define MAX_TEXT_MAP_ENTRIES  16   // up to 16 mappings for 4-bit values
#define MAX_TEXT_LEN          64   // max length per text string

typedef struct {
    int value;                    // numeric value
    char text[MAX_TEXT_LEN];      // mapped text
} TextMapEntry;

typedef enum {
    CTRL_TYPE_LED,
    CTRL_TYPE_NUMERIC,
	CTRL_TYPE_TEXT,
    CTRL_TYPE_NUMERIC_S08,
	CTRL_TYPE_CONVERTED_FIXEDPOINT16,
	CTRL_TYPE_NULL,
} ControlType;

typedef struct {
    char  name[MAX_NAME_LEN];   // Label text
	char  signalName[MAX_NAME_LEN];
    int   ctrlId;               // Handle to control
    int   labelTextId;          // Handle to label text
    ControlType type;           // Control type
	int targetPanelHandle;

    int hasNaValue;
    int naValue;
	
	// For Led Controls
	char  onColor[MAX_NAME_LEN];// Led color on
	
    // For Text controls
    TextMapEntry textMap[MAX_TEXT_MAP_ENTRIES];  // Mapping table
    int textMapCount;                            // Number of entries
} ControlConfig;

typedef struct {
    int titleCtrlId; 			// To store the title control ID
    int decorCtrlId; 			// To store the decoration control ID
    char name[MAX_NAME_LEN];    // Group name
    int x, y;                   // Group position (optional)
    char tabpanelName[MAX_NAME_LEN];   // optional
	int targetPanelHandle;
    int controlCount;
    ControlConfig controls[MAX_CTRLS_PER_GROUP];
} ControlGroupConfig;

typedef struct {
    int groupCount;
    ControlGroupConfig groups[MAX_GROUPS];
} ControlPanelConfig;



ControlPanelConfig PanelConfig;



//----------------------------------------------------------------
// --- SWITCH SIGNALS ---

typedef struct
{
	// --- XML data ---
	char                name[MAX_SIZE_NAME];			// RACU_1_MICROPHONE AUDIO AUX IN
	char 				description[MAX_SIZE_DESCR];	// RACU_1_J2/12_13_MICROPHONE AUDIO AUX IN (H-L)
	unsigned char       type;							// INPUT / OUTPUT
	unsigned char       board;							// 0 ... 3
	unsigned char       ch_h;							// Channel Hight  0 ...  63
	unsigned char       ch_l;							// Channel Low   64 ... 127 - 255 Not Used - Unbalaced
	unsigned char       com_h;							// COM Hight 0 ... 7
	unsigned char       com_l;							// COM Low   0 ... 7  - 255 Not Used - Unbalaced	
	unsigned int		racu_id;						// RACU_ID   1 ... 6
	// --- operative data ---
	//...	

} tSingleSignal;


#define NUM_PXI_BOARDS		4
typedef struct
{
	// --- XML data ---
	unsigned int      NumSignals;
	unsigned int      NumBoars;
	tSingleSignal*    SIGNAL;
	char     		  PxiBoard[NUM_PXI_BOARDS][MAX_SIZE_NAME];

	// --- operative data ---
	//...
	
} tSwiSignals;

tSwiSignals SwiSignals;

//----------------------------------------------

// prototypes
int  TestScript_ExecuteSingleTest ( int test_idx );
void ExecuteSelectedTests         ( void );
int  TestScript_Load              ( char* inputXmlFile );
void TestScript_Deallocate        ( void );
void generateFile				  ( tTestScript *TestSc, char *testScriptFile );

//--------------------------
// command codes management
//--------------------------
// - shared memory
void CmdShMem_SET             ( tSingleTest* test , int step_i );
void CmdShMem_ASK_CMD         ( tSingleTest* test , int step_i );
void CmdShMem_GET             ( tSingleTest* test , int step_i );
void CmdShMem_CHECK           ( tSingleTest* test , int step_i );
void CmdShMem_ASK_RSP         ( tSingleTest* test , int step_i );
void CmdShMem_SET_ALL_DIO     ( tSingleTest* test , int step_i );
// - PSU
int	 PSU_Init( void );
void PSU_Close( void );
void CmdPsu_MPMC_OUTPUT       ( tSingleTest* test , int step_i , int psu_num );
void CmdPsu_MPMC_VOLTAGE      ( tSingleTest* test , int step_i , int psu_num );
void CmdPsu_GET_CURRENT 	  ( tSingleTest* test , int step_i , int psu_num );
void CmdPsu_CHECK_CURRENT 	  ( tSingleTest* test , int step_i , int psu_num );
// - OSC
void CmdOsc_CONFIG_TIMEBASE   ( tSingleTest* test , int step_i );
void CmdOsc_CONFIG_CH         ( tSingleTest* test , int step_i );
void CmdOsc_CONFIG_TRIGGER    ( tSingleTest* test , int step_i );
void CmdOsc_INIT_ACQUISITION  ( tSingleTest* test , int step_i );
void CmdOsc_STOP_ACQUISITION  ( tSingleTest* test , int step_i );
void CmdOsc_READ_ACQUISITION  ( tSingleTest* test , int step_i );
void CmdOsc_GET_MEASUREMENT   ( tSingleTest* test , int step_i , int cmd_code );
void CmdOsc_CHECK_MEASUREMENT ( tSingleTest* test , int step_i , int cmd_code );
void CmdOsc_CONFIG_RECALL     ( tSingleTest* test , int step_i );							
// - specific test
//void CmdStc_HOTAS_IO_START    ( tSingleTest* test , int step_i );		//_AM_
//void CmdStc_HOTAS_IO_STOP     ( tSingleTest* test , int step_i );		//_AM_

// - SWI
void CmdSwi_CONNECT    ( tSingleTest* test , int step_i );
void CmdSwi_DISCONNECT ( tSingleTest* test , int step_i );

// - Switch signal data
int  SwiConfigData_Load ( void );
void SwiConfigData_Deallocate ( void );

// - oscilloscope preset data
int  OscPresetData_Load       ( void );
void OscPresetData_Deallocate ( void );

//--- DMM --------------------------
//_AM_ TODO - questi sono solo i prototipi delle funzioni. Il codice dovr� essere realizzato nel nuovo modulo mng_TestProc_DMM.c / .h
void CmdDmm_CONFIG_AC		( tSingleTest* test , int step_i , int cmd_code); 	//niDMM_ConfigureMeasurementDigits  - Configures the common properties of the measurement (Param: ViReal64 MinFreqHz, ViReal64 MaxFreqHz, ViReal64 Range, ViReal64 Resolution_Digit)
                                                                        		//niDMM_ConfigureACBandwidth        - Configures the Min Frequency and Max Frequency properties that the DMM uses for AC measurements.

void CmdDmm_CONFIG_DC		( tSingleTest* test , int step_i , int cmd_code);	//niDMM_ConfigureMeasurementDigits  - Configures the common properties of the measurement (Param: ViReal64 Powerline_Freq, ViReal64 Range, ViReal64 Resolution_Digit)
																				//niDMM_ConfigurePowerLineFrequency - Specifies the powerline frequency. 

void CmdDmm_CONFIG_OHM  		( tSingleTest* test , int step_i ); 			//niDMM_ConfigureMeasurementDigits  - Configures the common properties of the measurement (Param: ViReal64 Powerline_Freq, ViReal64 Range, ViReal64 Resolution_Digit
																				//niDMM_ConfigurePowerLineFrequency - Specifies the powerline frequency. 

void CmdDmm_GET_MEASUREMENT 	( tSingleTest* test , int step_i );				//niDMM_Read - Acquires a single measurement and returns the measured value. (Param: ViInt32 Maximum Time, ViReal64* Measurement)
void CmdDmm_CHECK_MEASUREMENT	( tSingleTest* test , int step_i );				//niDMM_Read - Acquires a single measurement and returns the measured value. (Param: ViInt32 Maximum Time, ViReal64 Min, ViReal64 Max)

//--- SIG --------------------------
void CmdSig_RESET							( tSingleTest* test , int step_i );
void CmdSig_CONFIG_GENERATOR	     		( tSingleTest* test , int step_i );
void CmdSig_GENERATOR_START  	     		( tSingleTest* test , int step_i );
void CmdSig_GENERATOR_STOP	         		( tSingleTest* test , int step_i );
void CmdSig_CONFIG_ANALYZER	         		( tSingleTest* test , int step_i );
void CmdSig_CONFIG_MEASUREMENT_FREQ  		( tSingleTest* test , int step_i );
void CmdSig_CONFIG_MEASUREMENT_ACVOLT		( tSingleTest* test , int step_i );
void CmdSig_CONFIG_MEASUREMENT_THDN_RATIO 	( tSingleTest* test , int step_i );
void CmdSig_CONFIG_MEASUREMENT_SNR 			( tSingleTest* test , int step_i );
void CmdSig_CONFIG_FILTER					( tSingleTest* test , int step_i );
void CmdSig_GET_MEASUREMENT_FREQ     		( tSingleTest* test , int step_i );
void CmdSig_GET_MEASUREMENT_ACVOLT   		( tSingleTest* test , int step_i );
void CmdSig_GET_MEASUREMENT_THDN_RATIO		( tSingleTest* test , int step_i );
void CmdSig_GET_MEASUREMENT_SNR				( tSingleTest* test , int step_i );
void CmdSig_CHECK_MEASUREMENT_FREQ   		( tSingleTest* test , int step_i );
void CmdSig_CHECK_MEASUREMENT_ACVOLT 		( tSingleTest* test , int step_i );
void CmdSig_CHECK_MEASUREMENT_THDN_RATIO	( tSingleTest* test , int step_i );
void CmdSig_CHECK_MEASUREMENT_SNR			( tSingleTest* test , int step_i );
void CmdSig_CHECK_RIPPLE					( tSingleTest* test , int step_i );
void CmdSig_CHECK_OUT_OF_BAND				( tSingleTest* test , int step_i );
void CmdSig_RECORD_MEASUREMENT_AS_REF		( tSingleTest* test , int step_i );
void CmdSig_CHECK_ATTENUATION				( tSingleTest* test , int step_i );
void CmdSig_CHECK_RIPPLE_COMPRES			( tSingleTest* test , int step_i );

//--- MATRIX E PICKERING-----------------
void CmdMat_SET_ON	( tSingleTest* test , int step_i );
void CmdMat_SET_OFF	( tSingleTest* test , int step_i );
void CmdRel_SET_ON	( tSingleTest* test , int step_i );
void CmdRel_SET_OFF	( tSingleTest* test , int step_i );
void closeCards( );
int  openCards( );

#endif	//MNG_TESTPROC_H
