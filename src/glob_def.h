#ifndef GLOB_DEF_H
#define GLOB_DEF_H

#include <stdint.h>
#include <stdio.h>


//=============================================================================
// CONFIGURATION & FILE PATHS
//=============================================================================
#define CFG_FILE_NAME                 	".\\EQUIPMENT_ATP_MANAGER.cfg"
#define GUI_PATH                      	".\\src\\"

// Report generation (comment to disable)
#define ENABLE_REPORT

//=============================================================================
// INTERFACE CONSTANTS
//=============================================================================
#define ID_IF_DISCRETE_IO             0
#define ID_IF_RS_COM                  1
#define ID_IF_ETHERNET                2
#define ID_IF_ARINC_429               3
#define ID_IF_MIL_STD_1553            4
#define ID_IF_NUM                     5

// Shared memory labels
#define LBL_INTIDADDR                 "INTERFACEIDADDRESS"
#define LBL_OUTADDRSTART              "OUTRANGEADDRSTART"
#define LBL_OUTADDRSIZE               "OUTRANGEADDRSIZE"

// Interface LED states
#define IF_LED_OFF                    0
#define IF_LED_ON_OK                  1
#define IF_LED_ON_FAIL                2
#define IF_LED_ON_WARNING			  3

// Buffer sizes
#define IF_LOG_BUFFER_SIZE            2000
#define IF_MAX_SIZE_NAME              50
#define IF_MAX_SIZE_DESCR             500
#define IF_MAX_SIZE_FIELD             35
#define IF_MAX_SIZE_DATA              901
#define LOG_BUFFER_SIZE               2000
#define MAX_SIZE_NAME                 101
#define MAX_SIZE_DESCR                501
#define MAX_SIZE_FIELD                201
#define MAX_SIZE_DATA                 901
#define RESPONSE_SIZE                 2000



#define   SAMU_DTS_LOG_BUFFER_SIZE                 3000
#define   SAMU_DTS_MAX_SIZE_NAME                     31
#define   SAMU_DTS_MAX_SIZE_DESCR                   501
#define   SAMU_DTS_MAX_SIZE_FIELD                   201
#define   SAMU_DTS_MAX_SIZE_DATA                    901

// Boolean values
#define C_FALSE                       0
#define C_TRUE                        1

//=============================================================================
// INSTRUMENTS & POWER SUPPLY
//=============================================================================
// Comment to disable all instruments quickly
#define ENABLE_INSTR_ALL

#define PS_PRIMARY                    0
#define PS_SECONDARY                  1
#define ALLPSU                        3

//=============================================================================
// EXECUTION RESULTS
//=============================================================================
#define EXECUTED_SUCCESS              0
#define NOT_EXECUTED                 -1
#define EXECUTED_FAULT               -2

//=============================================================================
// SERIAL PORT CONFIG
//=============================================================================
#define RATE_9600                     9600
#define RATE_115200                  115200
#define DATA_BITS                        8
#define STOP_BITS                        1
#define PARITY                           0
#define INPUT_BUFFER                    16
#define OUTPUT_BUFFER                   16

//=============================================================================
// GENERAL CONSTANTS
//=============================================================================
#define DISCONNECT                 65535

// Indices for request info
#define P_N                            0
#define S_N                            1
#define OPERATOR                       2

// RPC settings
#define RPC_FILES_PATH          ".\\RPC_Files\\"
#define RPC_SERVER_IP           0
#define RPC_SERVER_PORT         0

//=============================================================================
// LIMITS (string-based for validation)
//=============================================================================
#define MCHAR_MIN      "-128"
#define MCHAR_MAX      "127"
#define MUCHAR_MAX     "255"
#define MSHRT_MIN      "-32768"
#define MSHRT_MAX      "32767"
#define MUSHRT_MAX     "65535"
#define MINT_MIN       "-2147483648"
#define MINT_MAX       "2147483647"
#define MUINT_MAX      "4294967295"
#define MLLONG_MIN     "-9223372036854775808"
#define MLLONG_MAX     "9223372036854775807"
#define MULLONG_MAX    "18446744073709551615"
#define MFLOAT_MAX     3.402823466e+38F
#define MFLOAT_MIN     1.175494351e-38F

//=============================================================================
// GLOBAL EXTERNS
//=============================================================================
extern int   OUTOFRANGENADDR;
extern int   OUTOFRANGEFLAG;
extern FILE* ptW;
extern FILE* ptWNiuSA3;

extern int (*IfStartFun[ID_IF_NUM])(void);
extern int (*IfStopFun[ID_IF_NUM])(void);


extern int dummy_start(void);
extern int dummy_stop(void);
extern int firstPanelCloseFlag;



// Define your equipment enum
typedef enum {
    AIM,   // index 0 in the ring
	EXCALIBUR
} EquipmentType;



extern EquipmentType selected_equipment;


extern int   interfaceIdAddress;
extern int   outRangeOffset;

extern unsigned long long log_timestart;
extern char log_buffer[LOG_BUFFER_SIZE];
extern char IF_log_buffer[IF_LOG_BUFFER_SIZE];
extern char a429_log_buffer[IF_LOG_BUFFER_SIZE];
extern char Ethernet_log_buffer[IF_LOG_BUFFER_SIZE];
extern char m3910_log_buffer[IF_LOG_BUFFER_SIZE];
extern char RsCom_log_buffer[IF_LOG_BUFFER_SIZE];
extern char log1553_buffer[SAMU_DTS_LOG_BUFFER_SIZE];



//=============================================================================
// TYPEDEFS
//=============================================================================
typedef char char8_t;

//=============================================================================
// GLOBAL VARIABLES
//=============================================================================
// Panel handles
int mainHandle, menuHandle, equipmentHandle;

// Options
int  EnableVerboseLog;
int  IfMngAutoLaunch;
char IfMngPath[300];
char PartNumberOption[RESPONSE_SIZE+1];
char OperatorNameOption[RESPONSE_SIZE+1];

// IF Manager options
int  SubAddressContinuous;
int  ViewBM;
int  AutoStart[ID_IF_NUM];
char DefaultXmlIcdFile[300];

// Thread lock handle
int lockHandle;

// Instruments
int PSUEnable, OSCEnable, SIGEnable, SWIEnable, DMMEnable;

// Last loaded XML files
char Last_ShMemFile[300];
char Last_TestScriptFile[300];

// Info Test
char PartNumber[RESPONSE_SIZE+1];
char SerialNumber[RESPONSE_SIZE+1];
char OperatorName[RESPONSE_SIZE+1];

//=============================================================================
// FUNCTION DECLARATIONS
//=============================================================================
// Logging
void LogWrite(char* input_string);
void IfLogWrite(char* input_string);
void IfLogWrite_TEMP(char* input_string);
void IfLogWrite_NiuSubaddress3(char* input_string);


void LogClose(void);
void LogHexBuffer(unsigned char* buf, unsigned int buf_len);

#ifdef ENABLE_REPORT
void ReportWrite(char* input_string);
void ReportClose(void);
#endif


void Log1553Write     ( char* input_string );
void Log1553Close     ( void );
int  GetLog1553Status ( void );
void Log1553Enable    ( void );
void Log1553Disable   ( void );
int  GetLogTempStatus ( void );
void LogTempEnable    ( void );
void LogTempDisable   ( void );

// GUI utilities
void SetLedStatus_POWER(int psu_num, int input_status);
void SetLedStatus_PSU(int input_status);
void SetLedStatus_OSC(int input_status);
void SetLedStatus_SIG(int input_status);
void SetLedStatus_SWI(int input_status);
void SetLedStatus_DMM(int input_status);
void SetIfLedStatus(int if_id, int status);

// General utilities
char*   join(const char* s1, const char* s2);
void    freeMat(char **mat);
int     nameCmp(char *s1, char *s2);
int     checkNum(char *num, int type);
int     count_decimal_places(double num);
void    swapBuffer(unsigned char *buffer, int start, int end);
uint8_t getHexValue(char byte1, char byte2, char *base);

#endif // GLOB_DEF_H
