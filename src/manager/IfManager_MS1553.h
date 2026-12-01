//==============================================================================
//
// Title:		IfMng_Stanag3910.h
// Purpose:		A short description of the interface.
//
// Created on:	28/07/2023 at 09:05:43 by .
// Copyright:	. All Rights Reserved.
//
//==============================================================================

#ifndef __IfManager_MS1553_TEST_H__
#define __IfManager_MS1553_TEST_H__

#ifdef __cplusplus
    extern "C" {
#endif

//==============================================================================
// Include files
#define _AIM_WINDOWS
#define AI_DEPRECATED(func) func

#include "cvidef.h"
#include "AiOs.h"
#include "Api3910.h"
#include "glob_def.h"


//#define   MS1553_STATUS_OK               0		//_AM_
//#define   MS1553_STATUS_FAULT           -1		//_AM_

#define   C_COUPLING_ISOLATED            0      // "ISOLATED"
#define   C_COUPLING_TRANSFORMER         1      // "TRANSFORMER"
#define   C_COUPLING_DIRECT				 2      // "DIRECT"
#define   C_COUPLING_EXTERNAL			 3      // "EXTERNAL"
#define   C_COUPLING_WRAP                4      // "WRAP"
#define   C_COUPLING_TRANSFORMER         0      // "TRANSFORMER"
#define   C_COUPLING_DIRECT				 1      // "DIRECT"
		
#define   C_TERMINATION_NONE			 0
#define   C_TERMINATION_HALF			 1
#define   C_TERMINATION_FULL			 3

#define   C_BITRATE_1MHZ                 0      // "1MHZ"
#define   C_BITRATE_500KHZ               1      // "500KHZ"

#define   C_ASYNCFR_NOMODE				 0
#define   C_ASYNCFR_LOW                  1      // LOW
#define   C_ASYNCFR_HIGH                 2      // HIGH

#define   C_TRANSFERTYPE_BC_TO_RT        0      // "BC_TO_RT"
#define   C_TRANSFERTYPE_RT_TO_BC        1      // "RT_TO_BC"
#define   C_TRANSFERTYPE_RT_TO_RT        2      // "RT_TO_RT"

#define   C_BUSTYPE_BOTH                 0      // "BOTH"
#define   C_BUSTYPE_PRIMARY              1      // "PRIMARY_ONLY"
#define   C_BUSTYPE_SECONDARY            2      // "SECONDARY_ONLY"

//#define   C_CONTINUOUSLY                 0      // "CONTINUOUSLY"    		//_AM_

#define	  MS1553_MAX_NUM_BITS           20      // xml_max_numberOfBits


		

//------------------------- before into m1553_cdef.h ---------------------------------

 /**
  * @brief Single precision floating point type
  */
 typedef float           M1553Float;
 
 typedef unsigned __INT16_TYPE__ uint16_t;

 /**
  * @brief Function handle value
  */
 typedef struct
 {
     /**
      * @brief The handle value.
      */
     void *value;
 } M3910Handle;

//-----------------------------------------------------------------------------------


//------------------------- before into m1553_bc.h ---------------------------------

/**
 * @brief The maximum number of Acyclic frames.
 */
#define MAX_BC_ACYCLIC_TRANSFERS 64
/**
 * @brief The maximum number BC minor frames.
 */
#define MAX_BC_MINOR_FRAMES 64
/**
 * @brief The maximum number of transfers allowed within a frame.
 */
#define MAX_BC_FRAME_TRANSFERS 128

/**
 * @brief Bus controller start modes
 */
typedef enum
{
    /**
     * @brief Start BC operation immediately 
     */
    M3910_BC_START_IMMEDIATELY = 0, 
    /**
     * @brief Start BC operation when the BC input strobe is asserted.
     */
    M3910_BC_START_ON_STROBE = 1,
    /**
     * @brief Use RT modecode dynamic bus control. Start the BC operation
     *  using the dynamic bus control modecode.
     */
    M3910_BC_START_ON_MODECODE = 2,
    /**
     * @brief Start BC operation and drive minor frames on the occurrence 
     *  of BC input digital IO signal strobe.
     */
    M3910_BC_START_MINOR_FRAME_ON_STROBE = 3,
    /**
     * @brief Configure the BC for fast mode. Configure the BC, but do not
     *  start it, so that when the BC is started (using M1553_BC_START_FAST)
     *  the delay from the call to start and when the BC actually starts
     *  is very short. The normal start mode (M1553_BC_START_IMMEDIATELY)
     *  is generally fast enough.
     */
    M3910_BC_START_SETUP = 4,  
    /**
     * @brief Start BC operation without configuring. Do not configure the
     *  BC, and start immediately. This can only be used if no changes
     *  have been made to the BC schedule after configuring the hardware
     *  with M1553_BC_START_SETUP.
     */
    M3910_BC_START_FAST = 5,
    /**
     * @brief Start the BC operation at a specific instruction offset. The 
     *  bus controller will execute instructions programmed into the high
     *  priority instruction table. This is an advanced mode of operation
     *  used for creating custom scheduling.
     */
    M3910_BC_START_INSTRUCTION = 6, 
} M3910BCTransferStartModeType;


enum {
	MIL3910_BC_MODE,
	MIL3910_RT_MODE
};


/**
 * @brief Input structure for m1553BCStart() 
 */
typedef struct
{
    /**
     * @brief Transfer start mode. Controls the method for timing the start 
     *  of the bus controller.
     */
    M3910BCTransferStartModeType mStartMode;
    /**
     * @brief Number of times the major frame is executed.
     *  An mCount of zero will execute the major frame continuously.
     */
    unsigned int mCount;
    /**
     * @brief Minor frame time.
     * Valid for M1553_BC_START_IMMEDIATELY, M1553_BC_START_ON_STROBE, 
     *  M1553_BC_START_ON_MODECODE start modes.\n
     * Range: 0.001 to 1000 milliseconds
     */
    M1553Float mFrameTime;
    /**
     * @brief If the mStartMode is M1553_BC_START_INSTRUCTION, then this
     *  parameter is the address of the instruction to start.
     */
    unsigned int mStartAddress;
} M3910BCStartIn;


//-----------------------------------------------------------------------------------




typedef struct
{
	
	// --- XML data ---
	
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
	unsigned int           data_word;                      // 0 ... 31
	unsigned int           bit_start;                      // 0 ... 15
	unsigned int           bit_len;                        // 1 ... 16
	unsigned int           shmem_address;                  // 0x12345678
	unsigned int           shmem_size;                     // 4 (bytes)
	unsigned int           shmem_offset;
	//unsigned short   	   defaultdataword;					//for cyclic frame only
	unsigned short         DefaultDataWord;			// for cyclic frame
	
	// --- BNR coding---
	int                    selMilStd1553Coding; 
	int                    data_type;
	double                 scaling_factor;
	double                 maxRangeValue;
	double                 minRangeValue;
	double				   offset;
	
	// --- operative data ---
	double 	  			   op_weightingVector[MS1553_MAX_NUM_BITS];
	double 	  			   op_weightingTable [MS1553_MAX_NUM_BITS];    // for MS1553 BNR coding
} tIfMS3910Field;


typedef struct
{
	
	// --- XML data ---
	
	char                   name       [MAX_SIZE_NAME];     // "TRN01"
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
    unsigned int           transfer_type;			       // C_TRANSFERTYPE_BC_TO_RT, C_TRANSFERTYPE_RT_TO_BC, C_TRANSFERTYPE_RT_TO_RT
	unsigned int           bus_type;                       // C_BUSTYPE_BOTH, C_BUSTYPE_PRIMARY, C_BUSTYPE_SECONDARY
	
	unsigned int           tx_rt_address;                  // RT transmitting address:    valid for M1553_RT_TO_BC and M1553_RT_TO_RT; range: 0 ... 31 (31=broadcast)
	unsigned int           tx_rt_sa_mc;                    // RT transmitting subaddress; valid for M1553_RT_TO_BC and M1553_RT_TO_RT; range: 0 ... 31 (0,31=mode code)

	unsigned int           rx_rt_address;                  // RT receiving    address:    valid for M1553_BC_TO_RT and M1553_RT_TO_RT; range: 0 ... 31 (31=broadcast)
	unsigned int           rx_rt_sa_mc;                    // RT receiving    subaddress; valid for M1553_BC_TO_RT and M1553_RT_TO_RT; range: 0 ... 31 (0,31=mode code)
	
	unsigned int           rt_subaddress;                  // only for Remote Terminal
	
	unsigned int           wc_mc;                          // 0 ... 31 (0=32 data words)
	
	unsigned int     	   shmem_flag_addr;				   // 0xxxxx (used for start transmission of Transfer)	
	
	unsigned int		   shmem_flag_cont;				  // 0 / 1 for special subaddress continuosly with increment
	
	unsigned int		   headerId;						//header id of the transfer

	unsigned int           num_fields;
	
	tIfMS3910Field*        FIELD;

	
	// --- operative data ---

	unsigned int           transfer_id_A;
	unsigned int           transfer_id_B;
	short				   dataBlockTrId;
    
    unsigned short         LastDataWord[2048];               // contains last transmitted data word       uint16_t
    
} tIfMS3910Transfer;


typedef struct
{
	
	// --- XML data ---
	
	char             name[MAX_SIZE_NAME];                            // "ACYCF_01"
	unsigned int     shmem_flag_addr;				                 // 0x3002 (used for forcing transmission of ASYNC frame)

	unsigned int     num_frame_transfers;                            // 3
	unsigned int	 msgPriority;									 // HP o LP
	char             frame_transfer_name[MAX_BC_ACYCLIC_TRANSFERS]
	                                    [MAX_SIZE_NAME];             // [ "TRN01", "TRN02", "TRN03" ]

	
	// --- operative data ---

	unsigned int     frame_id;                                       // 1
    
} tIfMS3910AcyclicFrame;


typedef struct
{
	
	// --- XML data ---
	
	char             name[MAX_SIZE_NAME];                            // "MINORF_01"
	unsigned int     minor_frame_time_usec;                          // 1 ... 1000000

	unsigned int     num_frame_transfers;                            // 3
	char             frame_transfer_name[MAX_BC_FRAME_TRANSFERS]
	                                    [MAX_SIZE_NAME];             // [ "TRN01", "TRN02", "TRN03" ]

	
	// --- operative data ---

	unsigned int     frame_id;                                       // 1
    
} tIfMS3910MinorFrame;


typedef struct
{
	
	// --- XML data ---
	
	unsigned int     num_executions;                                 // 0=CONTINUOUS
	unsigned int     major_frame_time_usec;                          // 1 ... 1000000

	unsigned int     num_minor_frames;                               // 3
	char             frame_transfer_name[MAX_BC_MINOR_FRAMES]
										[MAX_SIZE_NAME];             // [ "MINORF_01", "MINORF_02", "MINORF_03" ]
	
	// --- operative data ---

	unsigned int     frame_id;                                       // 1
    
} tIfMS3910MajorFrame;


typedef struct
{
	
	// --- XML data ---
	
	unsigned int                     num_transfers;                  // 2  
	tIfMS3910Transfer*               TRANSFER;

    unsigned int                     num_acyclic_frames;             // 1
    tIfMS3910AcyclicFrame*           ACYCLIC_FRAME;

    unsigned int                     num_minor_frames;               // 1
    tIfMS3910MinorFrame*             Minor_Frame;

    tIfMS3910MajorFrame              MAJOR_FRAME;					 // only one major frame

	
	// --- operative data ---

	M3910BCStartIn                   bcStart;                        // BC start
	
	M3910Handle						channelHandle					//_AM_
	

} tIfMS3910BusController;


typedef struct
{
	//Remote terminal address
	AiInt16							 rt_address;
	
	//Transfer to be saved in shared memory
	unsigned int                     num_transfers;
	tIfMS3910Transfer*               TRANSFER;
	
} tIfMS3910RemoteTerminal;


typedef struct
{
	
	// --- XML data ---
	
	char                             name       [MAX_SIZE_NAME];     // channel name ("CH0")
	char                             description[MAX_SIZE_DESCR];    // channel description "Used for... "
  //unsigned int                     is_enabled;                     // C_TRUE, C_FALSE
	unsigned int                     ch_id;                          // 0, 1
	unsigned int                     ch_resp_timeout_usec;           // 14 (range: 0 - 63.75 microseconds in steps of 0.25 microseconds)
	unsigned int                     ch_bus_coupling;                // C_COUPLING_ISOLATED, C_COUPLING_TRANSFORMER, ...
	unsigned int                     ch_bit_rate;                    // C_BITRATE_1MHZ, C_BITRATE_500KHZ
	unsigned int					 ch_is_rt;

  //unsigned int                     NumBCs;                         // only 1 BC for each channel
	tIfMS3910BusController           BC;
	
	tIfMS3910RemoteTerminal			 RT;							 // only 1 RT for each channel

	
	// --- operative data ---
	
	M3910Handle                      channelHandle;                  // BC channel handle
	int                              status;                         // 0=channel init ok, -1=channel init error


} tIfMS3910Channel;


typedef struct
{
	
	// --- XML data ---
	
	unsigned int                     Num1553Channels;                // max 2 channels for this board
	char							 ipAddress[20];
	int								 Module;
	
	tIfMS3910Channel*                CH;

	
	// --- operative data ---

	M3910Handle                      boardHandle;                    // board handle


} tIfMS3910;


// struct variable with IF_MIL_STD_1553 configuration
tIfMS3910   IfMS3910;

extern int CARDNUM;

	
// prototypes
void MS1553Manager_InitGUI       ( void );
int  MS1553Manager_BuildTxDataWordArray ( tIfMS3910Transfer* trn , uint16_t out_wa[32] );
int  MS1553Manager_Start         ( void );
int  MS1553Manager_Stop          ( void );
int  MS1553Manager_PerformRtComm ( int is_front );






// This structure hold the specific driver functions

typedef struct {
    int (*init_ms3910)(tIfMS3910* cfg);
    int (*init_ms1553)(int rt_addr);
    // ...
} MS1553_DriverAPI;




#ifdef __cplusplus
    }
#endif

#endif  /* ndef __IfMng_Stanag3910_H__ */