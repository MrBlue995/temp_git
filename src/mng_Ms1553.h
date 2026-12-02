  #ifndef IFMNG_MILSTD1553_H
  #define IFMNG_MILSTD1553_H


#include "glob_def.h"


#define   MS1553_STATUS_OK               0
#define   MS1553_STATUS_FAULT           -1


#define   C_COUPLING_ISOLATED            0      // "ISOLATED"
#define   C_COUPLING_TRANSFORMER         1      // "TRANSFORMER"
#define   C_COUPLING_DIRECT        2      // "DIRECT"
#define   C_COUPLING_EXTERNAL      3      // "EXTERNAL"
#define   C_COUPLING_WRAP                4      // "WRAP"

#define   C_BITRATE_1MHZ                 0      // "1MHZ"
#define   C_BITRATE_500KHZ               1      // "500KHZ"

#define   C_TRANSFERTYPE_BC_TO_RT        0      // "BC_TO_RT"
#define   C_TRANSFERTYPE_RT_TO_BC        1      // "RT_TO_BC"
#define   C_TRANSFERTYPE_RT_TO_RT        2      // "RT_TO_RT"

#define   C_BUSTYPE_BOTH                 0      // "BOTH"
#define   C_BUSTYPE_PRIMARY              1      // "PRIMARY_ONLY"
#define   C_BUSTYPE_SECONDARY            2      // "SECONDARY_ONLY"

#define   C_CONTINUOUSLY                 0      // "CONTINUOUSLY"


#define   NUM_FLAGS_FUN_KEYS            16    // mod CNRP
#define   NUM_FLAGS_MENU_KEYS           13    // mod CNRP
#define   NUM_FLAGS_BIT_STATUS           7
#define   NUM_FLAGS_PBIT_FAIL           11 
#define   NUM_FLAGS_CBIT_FAIL           10
#define   NUM_FLAGS_BIT_MODE_27         12
#define   NUM_FLAGS_BITFAIL1            15
#define   NUM_FLAGS_BITFAIL2             9
#define   NUM_FLAGS_SWD_DATA             4

#define   NUM_TEMP_TVAL                  4
#define   NUM_TEMP_TNTC          2

#define   TEMP_TYPE_TVAL               0
#define   TEMP_TYPE_TNTC         1

#define   DISP_MODE_THUNDERSTORM     0
#define   DISP_MODE_DAY          1
#define   DISP_MODE_NIGHT                2





typedef struct
{
  
  // --- XML data ---
  
  char                   description[SAMU_DTS_MAX_SIZE_DESCR];    // "Used for... "
  unsigned int           data_word;                      // 0 ... 31
  unsigned int           bit_start;                      // 0 ... 15
  unsigned int           bit_len;                        // 1 ... 16
  unsigned int           shmem_address;                  // 0x12345678
  unsigned int           shmem_size;                     // 4 (bytes)

  
  // --- operative data ---
  
  //  ...

} tIfMS1553Field;


typedef struct
{
  
  // --- XML data ---
  
  char                   name       [SAMU_DTS_MAX_SIZE_NAME];     // "TRN01"
  char                   description[SAMU_DTS_MAX_SIZE_DESCR];    // "Used for... "
    unsigned int           transfer_type;            // C_TRANSFERTYPE_BC_TO_RT, C_TRANSFERTYPE_RT_TO_BC, C_TRANSFERTYPE_RT_TO_RT
  unsigned int           bus_type;                       // C_BUSTYPE_BOTH, C_BUSTYPE_PRIMARY, C_BUSTYPE_SECONDARY
  
  unsigned int           tx_rt_address;                  // RT transmitting address:    valid for M1553_RT_TO_BC and M1553_RT_TO_RT; range: 0 ... 31 (31=broadcast)
  unsigned int           tx_rt_sa_mc;                    // RT transmitting subaddress; valid for M1553_RT_TO_BC and M1553_RT_TO_RT; range: 0 ... 31 (0,31=mode code)

  unsigned int           rx_rt_address;                  // RT receiving    address:    valid for M1553_BC_TO_RT and M1553_RT_TO_RT; range: 0 ... 31 (31=broadcast)
  unsigned int           rx_rt_sa_mc;                    // RT receiving    subaddress; valid for M1553_BC_TO_RT and M1553_RT_TO_RT; range: 0 ... 31 (0,31=mode code)
  
  unsigned int           wc_mc;                          // 0 ... 31 (0=32 data words)

  unsigned int           num_fields;
  tIfMS1553Field*        FIELD;

  
  // --- operative data ---

  unsigned int           transfer_id_A;
  unsigned int           transfer_id_B;
    
    unsigned short         LastDataWord[32];               // contains last transmitted data word
    
} tIfMS1553Transfer;
    #define MAX_BC_ACYCLIC_TRANSFERS 10
    #define MAX_BC_FRAME_TRANSFERS   10
    #define MAX_BC_MINOR_FRAMES      10

typedef struct
{
  
  // --- XML data ---
  
  char             name[SAMU_DTS_MAX_SIZE_NAME];                            // "ACYCF_01"
  unsigned int     shmem_flag_addr;                        // 0x3002 (used for forcing transmission of ASYNC frame)

  unsigned int     num_frame_transfers;                            // 3
  char             frame_transfer_name[MAX_BC_ACYCLIC_TRANSFERS]
                                      [SAMU_DTS_MAX_SIZE_NAME];             // [ "TRN01", "TRN02", "TRN03" ]

  
  // --- operative data ---

  unsigned int     frame_id;                                       // 1
    
} tIfMS1553AcyclicFrame;


typedef struct
{
  
  // --- XML data ---
  
  char             name[SAMU_DTS_MAX_SIZE_NAME];                            // "MINORF_01"

  unsigned int     num_frame_transfers;                            // 3
  char             frame_transfer_name[MAX_BC_FRAME_TRANSFERS]
                                      [SAMU_DTS_MAX_SIZE_NAME];             // [ "TRN01", "TRN02", "TRN03" ]

  
  // --- operative data ---

  unsigned int     frame_id;                                       // 1
    
} tIfMS1553MinorFrame;


typedef struct
{
  
  // --- XML data ---
  
  unsigned int     num_executions;                                 // 0=CONTINUOUS
  unsigned int     minor_frame_time_usec;                          // 1 ... 1000000

  unsigned int     num_minor_frames;                               // 3
  char             frame_transfer_name[MAX_BC_MINOR_FRAMES]
                    [SAMU_DTS_MAX_SIZE_NAME];             // [ "MINORF_01", "MINORF_02", "MINORF_03" ]
  
  // --- operative data ---

  unsigned int     frame_id;                                       // 1
    
} tIfMS1553MajorFrame;


typedef struct
{
  
  	// --- XML data ---
  
  	char                             name       [SAMU_DTS_MAX_SIZE_NAME];     // "BC_CH0"
  	char                             description[SAMU_DTS_MAX_SIZE_DESCR];    // "Used for... "
  	unsigned int                     ch_id;                          // 0, 1
  	unsigned int                     ch_resp_timeout_usec;           // 14 (range: 0 - 63.75 microseconds in steps of 0.25 microseconds)
  	unsigned int                     ch_bus_coupling;                // C_COUPLING_ISOLATED, C_COUPLING_TRANSFORMER, ...
  	unsigned int                     ch_bit_rate;                    // C_BITRATE_1MHZ, C_BITRATE_500KHZ

  	unsigned int                     num_transfers;                  // 2
  	tIfMS1553Transfer*               TRANSFER;

	unsigned int                     num_acyclic_frames;             // 3
    tIfMS1553AcyclicFrame*           ACYCLIC_FRAME;

    unsigned int                     num_minor_frames;               // 4
    tIfMS1553MinorFrame*             MINOR_FRAME;

    tIfMS1553MajorFrame              MAJOR_FRAME;          // only one major frame

  	int                              status;                         // 0=channel init ok, -1=channel init error


} tIfMS1553BcChannel;


typedef struct
{
  
  // --- XML data ---
  
  unsigned int            NumBcChannels;
  tIfMS1553BcChannel*     BC_CH;


} tIfMS1553;


// struct variable with IF_MIL_STD_1553 configuration
tIfMS1553   IfMS1553;



// prototypes
int  IfMS1553Manager_Start    ( void );
int  IfMS1553Manager_Stop     ( void );

void SetClearFault            ( int input_status );
void SetBrightness            ( int mode , int displ_brght , int bezel_brght );
void Set_Pbit_TimeSecGuiStart ( double input_time );

  
  #endif  //IFMNG_MILSTD1553_H


