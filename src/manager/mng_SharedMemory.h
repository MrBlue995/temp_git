
#ifndef MNG_SHAREDMEMORY_H
#define MNG_SHAREDMEMORY_H


#include <string.h>
#include "glob_def.h"
#include "mng_TestProc.h"


#define   VAL_SHMEM_TYPE_BIT                "BIT"
#define   VAL_SHMEM_TYPE_FLG                "FLG"
#define   VAL_SHMEM_TYPE_S08                "S08"
#define   VAL_SHMEM_TYPE_S16                "S16"
#define   VAL_SHMEM_TYPE_S32                "S32"
#define   VAL_SHMEM_TYPE_S64                "S64"
#define   VAL_SHMEM_TYPE_U08                "U08"
#define   VAL_SHMEM_TYPE_U16                "U16"
#define   VAL_SHMEM_TYPE_U24                "U24"
#define   VAL_SHMEM_TYPE_U32                "U32"
#define   VAL_SHMEM_TYPE_U64                "U64"
#define   VAL_SHMEM_TYPE_FLT                "FLT"
#define   VAL_SHMEM_TYPE_DBL                "DBL"
#define   VAL_SHMEM_TYPE_STR                "STR"
#define   VAL_SHMEM_TYPE_BUF                "BUF"

#define     C_SHMEM_TYPE_BIT                0        // bit (for discrete I/O)
#define     C_SHMEM_TYPE_FLG                1        // flag (byte 0/1)
#define     C_SHMEM_TYPE_S08                2        // signed char
#define     C_SHMEM_TYPE_S16                3        // signed short int
#define     C_SHMEM_TYPE_S32                4        // signed int
#define     C_SHMEM_TYPE_U08                5        // unsigned char (byte)
#define     C_SHMEM_TYPE_U16                6        // unsigned short int
#define     C_SHMEM_TYPE_U24                7        // unsigned int (3 bytes)
#define     C_SHMEM_TYPE_U32                8        // unsigned int
#define     C_SHMEM_TYPE_FLT                9        // float (32 bit)
#define     C_SHMEM_TYPE_DBL               10        // double (64 bit)
#define     C_SHMEM_TYPE_S64               11        // signed int
#define     C_SHMEM_TYPE_U64               12        // unsigned int
#define     C_SHMEM_TYPE_STR               13        // ASCII string
#define     C_SHMEM_TYPE_BUF               14        // hex buffer
//-----------------------------------------------------------------------------
#define     C_NUM_SHMEM_TYPES              15        // number of managed types



// type definitions
typedef struct
{
	// --- XML data ---
	char 	      name[MAX_SIZE_NAME];		// "INPUT_410_32_4"
	char		  defaultValue[MAX_SIZE_NAME];
	unsigned int  type;						// C_BIT , ... , C_BUF
	unsigned int  address;             		// "1020"
	unsigned int  mask;                      // "01", "02" ... "40", "80" (only for C_BIT)		//_AM_
	//unsigned char mask;                     // "01", "02" ... "40", "80" (only for C_BIT)		//_AM_
	unsigned int  num_bytes;				// 5 (only for C_STR and C_BUF)

	// --- operative data ---

	//...

} tShMemSignal;


typedef struct
{
	// --- XML data ---
	unsigned int  NumSignals;
	tShMemSignal* SIGNAL;

	// --- operative data ---
	
	//...

} tSharedMemory;


tSharedMemory ShMem;

int Get_Signal_Index 		( char* signal_name );

// prototypes			    
int  ShMem_SignalSet        ( char* input_signame , char* input_data    );
int  ShMem_SignalGet        ( char* input_signame , char* expected_data , char* output_data , char* tolerance, unsigned int waitForMs );

int  ShMem_LoadSignals      ( char* inputXmlFile );
void ShMem_Deallocate       ( void );
int  ShMem_SetAllDiscreteIO ( char* value );

const char* GetSignalNameByAddress(const tSharedMemory* shmem, unsigned int searchAddress);


// conversion utilities
void ConvertAsciiToBytes    ( char* input_string , unsigned char** out_data , unsigned int* out_data_len );
void ConvertBytesToAscii    ( unsigned char* input_data , unsigned int input_data_len , char* output_string );
int  CompareAsciiBuffers    ( char* data1 , char* data2 , char* tolerance );
	
#endif	//MNG_SHAREDMEMORY_H
