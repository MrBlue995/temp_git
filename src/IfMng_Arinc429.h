#ifndef IFMNG_ARINC429_H
#define IFMNG_ARINC429_H


#include "arinc429IF.h"
#include "glob_def.h"

typedef unsigned char       UINT8;
typedef unsigned int        UINT32;
//typedef unsigned __int64    UINT64;

#define   A429_MAX_NUM_CHANNELS       32

#define   A429_STATUS_OK               0
#define   A429_STATUS_FAULT           -1

#define   C_429_SPEED_HI               0
#define   C_429_SPEED_LO               1

#define	  C_429_NOPARITY			   0
#define	  C_429_ODDPARITY			   1
#define	  C_429_EVENPARITY			   2

#define   C_DONT_USE_SDI_FOR_DATA      0
#define   C_USE_SDI_FOR_DATA           1

/*
#define   IO3_RX1                     30
#define   IO3_RX2                     31
#define   IO3_RX3                     17
#define   IO3_RX4                     18
#define   IO3_RX5                     19
#define   IO3_RX6                     20
#define   IO3_RX7                     21
#define   IO3_RX8                     22
#define   IO2_RX1_2                   26
#define   IO2_RX3_4                   27
#define   IO2_RX5_6                   28
#define   IO2_RX7_8                   32
#define   IO1_RX1_2                   23
#define   IO1_RX3_4                   24
#define   IO1_RX5_6                   29
#define   IO1_RX7_8                   25

#define   IO3_TX1                      1
#define   IO3_TX2                      2
#define   IO1_TX1                      3
#define   IO1_TX2                      4
#define   IO1_TX3                      5
#define   IO1_TX4                      6
#define   IO1_TX5                      7
#define   IO1_TX6                      8
#define   IO1_TX7                      9
#define   IO2_TX1                     10
#define   IO2_TX2                     11
#define   IO2_TX3                     12
#define   IO2_TX4                     13
#define   IO2_TX5                     14
#define   IO2_TX6                     15
#define   IO2_TX7                     16
*/

#define	  A429_MAX_NUM_BITS           20    // xml_max_numberOfBits


typedef struct
{	
	// --- XML data ---	
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
	unsigned int           bit_start;                      // 9/11 ... 29
	unsigned int           bit_len;                        // 1 ... 19/21
	unsigned int		   shmem_offset;
	unsigned int           shmem_address;                  // 0x12345678
	unsigned int           shmem_size;                     // 4 (bytes)
	
    // --- BNR coding ---
	int                    selArinc429Coding;
	unsigned int		   scaling_factor;
	double                 bnr_scale;
	double                 maxRangeValue;
	double                 minRangeValue;
	double				   offset;
	int                    data_type;
	
	// --- operative data ---
	double 	  			   op_weightingVector[A429_MAX_NUM_BITS];
	double 	  			   op_weightingTable [A429_MAX_NUM_BITS];    // for ARINC BNR coding

} tIfArinc429TxField;


typedef struct
{	
	// --- XML data ---	
	unsigned int           label_dec_num;                  // 371
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
  //unsigned int           is_enabled;			           // C_TRUE, C_FALSE
	unsigned int           transfer_period_msec;           // 40
	unsigned int           use_sdi_for_data;               // C_DONT_USE_SDI_FOR_DATA, C_USE_SDI_FOR_DATA
	unsigned int           shmem_sdi_address;              // 0x12345671 (shmem byte for SDI to be transmitted)
	unsigned int           shmem_ssm_address;              // 0x12345672 (shmem byte for SSM to be transmitted)
	unsigned int           shmem_flag_address;			   //0 o 1(indica se il valore è cambiato)
  /*gt*/
	unsigned int           shmem_sdi_value;              // 0,1,2,3 (shmem value for SDI to be transmitted)
	unsigned int           shmem_ssm_value;              // 0,1,2,3 (shmem ssm value for SSM to be transmitted)
 
  /*gt*/  
	unsigned int           num_fields;
	tIfArinc429TxField*    FIELD;
	
	// --- operative data ---
    //hOwl429TxScheduledLabelConfig schedConfig;           // handle for the transfer configuration  	//_AM_
    //UINT32                      transferHandle;          // handle for the label transfer				//_AM_
    
	UINT32						frameID;
    UINT32                      LastDataWord;            // contains last transmitted data word    
} tIfArinc429TxLabel;


typedef struct
{	
	// --- XML data ---	
	char                             name       [MAX_SIZE_NAME];     // "TX_CH1"
	char                             description[MAX_SIZE_DESCR];    // "Used for... "
  //unsigned int                     is_enabled;                     // C_TRUE, C_FALSE
	unsigned int                     ch_num;                         // 1, 2, ...
	unsigned int                     ch_speed;                       // C_429_SPEED_HI, C_429_SPEED_LO
	unsigned int				     ch_parity;						 //0 no parity, 1 odd, 2 even
	unsigned int					 frame_time;

	unsigned int                     num_labels;                     // 3
	tIfArinc429TxLabel*              LABEL;
	
	// --- operative data ---    
    int                              is_selected;                    // 0=not selected (stopped), 1=selected (started)
    int                              status;						 // A429_STATUS_OK, A429_STATUS_FAULT
    int      					     led_hnd;                        // handle of the associated GUI led
    int      					     chk_hnd;                        // handle of the associated GUI checkbox
    
    //hOwl429TxRateOrientedConfig      txConfig;                       // handle for the TX channel configuration
    //hOwl429ITxRateOrientedChannel    txChannel;                      // TX channel handle array (channels are 1-index based)
} tIfArinc429TxChannel;


typedef struct
{	
	// --- XML data ---
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
	unsigned int           bit_start;                      // 9/11 ... 29
	unsigned int           bit_len;                        // 1 ... 19/21
	unsigned int           shmem_address;                  // 0x12345678
	unsigned int		   shmem_offset;
	unsigned int           shmem_size;                     // 4 (bytes)
	unsigned char  		   shmem_wtype;					   // 0, 1 o 2 for write, send or N/A respectively

	// --- ARINC coding ---
	int			 		   selArinc429Coding; 
	unsigned int		   scaling_factor;
	double                 bnr_scale;
	double				   maxRangeValue;
	double				   minRangeValue;
	double				   offset;
	int					   data_type;	
	
	// --- operative data ---
	double 	  			   op_weightingVector[A429_MAX_NUM_BITS];
	double 	  			   op_weightingTable [A429_MAX_NUM_BITS];	   // for ARINC BNR decoding

} tIfArinc429RxField;


typedef struct
{	
	// --- XML data ---	
	unsigned int           label_dec_num;                  // 371
	char                   description[MAX_SIZE_DESCR];    // "Used for... "
  //unsigned int           is_enabled;                     // C_TRUE, C_FALSE
	unsigned int           transfer_period_msec;           // 40
	unsigned int           use_sdi_for_data;               // C_DONT_USE_SDI_FOR_DATA, C_USE_SDI_FOR_DATA
	unsigned int           shmem_sdi_address;              // 0x12345671 (shmem byte for received SDI)
	unsigned int           shmem_ssm_address;              // 0x12345672 (shmem byte for received SSM)

	unsigned int           num_fields;
	tIfArinc429RxField*    FIELD;
	
	// --- operative data ---	
	UINT32				frameID;
	UINT32              LastU23bitData;            		// contains last received data word
	
	// --- super sized word ---	
	unsigned int		   previousWord;								// contains word
	unsigned int		   isReceived;									// 0 not received, 1 received

} tIfArinc429RxLabel;


typedef struct
{	
	// --- XML data ---	
	char                         name       [MAX_SIZE_NAME];     // "RX_CH1"
	char                         description[MAX_SIZE_DESCR];    // "Used for... "
  //unsigned int                 is_enabled;                     // C_TRUE, C_FALSE
	unsigned int                 ch_num;                         // 1, 2, ...
	unsigned int                 ch_speed;                       // C_429_SPEED_HI, C_429_SPEED_LO
	unsigned int				 ch_parity;						 //0 no parity, 1 odd, 2 even
	unsigned int				 frame_time;
	
	unsigned int                 num_labels;                     // 3
	tIfArinc429RxLabel*          LABEL;
	
	// --- operative data ---
    int                          is_selected;                    // 0=not selected (stopped), 1=selected (started)
    int                          status;						 // A429_STATUS_OK, A429_STATUS_FAULT
    int      					 led_hnd;                        // handle of the associated GUI led
    int      					 chk_hnd;                        // handle of the associated GUI checkbox
    
    //hOwl429RxChronMonConfig      rxConfig;                       // handle for the RX channel configuration
    //hOwl429IRxChronMonChannel    rxChannel;                      // RX channel handle array (channels are 1-index based)

} tIfArinc429RxChannel;


typedef struct
{	
	// --- XML data ---	
	unsigned int            NumTxChannels;
	tIfArinc429TxChannel*   TX_CH;
	
	unsigned int            NumRxChannels;
	tIfArinc429RxChannel*   RX_CH;
	
	// --- operative data ---
	unsigned char		boardHandle;
	tChannelConfList	channelConfList;
	tFrameList			frameList;
	tSchedulerFrame		schedulerFrame;
	unsigned int		frameNum;
	
	unsigned int            SelectedTxCh;		// TX_CH[] index of the TX Channel selected for monitoring
	unsigned int            SelectedRxCh;		// RX_CH[] index of the RX Channel selected for monitoring

} tIfArinc429;


// struct variable with IF_ARINC_429 configuration
tIfArinc429   IfArinc429;

extern int	CARDNUM;

// prototypes
void IfA429Manager_InitGUI ( void );
int  IfA429Manager_Start   ( void );
int  IfA429Manager_Stop    ( void );

void RxDatawordCb(unsigned char channelId, unsigned int dataWord);

	
#endif	//IFMNG_ARINC429_H
