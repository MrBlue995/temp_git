	#ifndef IFMNG_RSCOM_H
	#define IFMNG_RSCOM_H


#include "glob_def.h"


#define   RSCOM_STATUS_OK      0
#define   RSCOM_STATUS_FAULT  -1

#define   C_PARITY_NONE        0
#define   C_PARITY_EVEN        1
#define   C_PARITY_ODD         2
#define   C_PARITY_MARK        3
#define   C_PARITY_SPACE       4

#define   C_DATA_BITS_5        0
#define   C_DATA_BITS_6        1
#define   C_DATA_BITS_7        2
#define   C_DATA_BITS_8        3

#define   C_STOP_BITS_1        0
#define   C_STOP_BITS_2        1

#define   C_HSHK_OFF           0
#define   C_HSHK_RTS_CTS       1
#define   C_HSHK_XON_XOFF      2


/*typedef struct
{

	// --- XML data ---

	unsigned int               is_enabled;			           	// C_TRUE, C_FALSE
	unsigned int               num_bytes;						// 3
    unsigned char*             data;			 				// 0xFF 0x11 0xFF
	unsigned int               rx_timeout_ms;					// 10500	

	
	// --- operative data ---
	//	...

} tIfRsCom_AckMsg;*/


typedef struct
{

	// --- XML data ---

	// common
	char                       description[MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               type;							// C_HEX, C_ASCII, C_SMVALUE
	
	// only for C_HEX, C_ASCII, C_CHECKSUM
	unsigned int               num_bytes;						// 3:             , 4:

	// only for C_HEX, C_ASCII
    unsigned char*             data;			 				// 0xFF 0xF5 0x01 , 'S' 'E' 'T' 'X'
	
	// only for C_SMVALUE
	unsigned int               shmem_address;					// 0x12345678
	unsigned int               shmem_size;						// 4 (bytes)
	double					   scalingFactor;
	double					   maxRangeValue;
	double					   minRangeValue;
	double					   offset;
	unsigned int               data_type;	

	// only for C_CHECKSUM
	unsigned int               chk_algo;						// C_CHK_ALGO_01, C_CHK_ALGO_02, ...

	
	// --- operative data ---
	//	...

} tIfRsCom_TxMsgField;


typedef struct
{

	// --- XML data ---

	char                       description[MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               tx_period;					    // C_ASYNC, 20 
	unsigned int               shmem_flag_addr;				    // 0x3002 (used for forcing transmission of ASYNC messages)

  //tIfRsCom_AckMsg            ack;
  //tIfRsCom_AckMsg            nack;
	
	unsigned int               num_fields;
	tIfRsCom_TxMsgField*       FIELD;
	

	// --- operative data ---

	unsigned int               msg_len;
	
	unsigned char*             base_buffer;
	unsigned char*             curr_buffer;
	
	double                     last_tx_time;                    // time of last transmission

} tIfRsCom_TxMsg;


typedef struct
{

	// --- XML data ---

	// common
	char                       description[MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               type;						    // C_HEX, C_ASCII, C_SMVALUE
  //unsigned int               offset;							// 3 (zero based)
	
	// only for C_HEX, C_ASCII, C_CHECKSUM
	unsigned int               num_bytes;						// 3:             , 4:
	
	// only for C_HEX, C_ASCII
    unsigned char*             data;			 				// 0xFF 0xF5 0x01 , 'S' 'E' 'T' 'X'
	
	// only for C_SMVALUE
	unsigned int               shmem_address;					// 0x12345678
	unsigned int               shmem_size;						// 4 (bytes)
	unsigned char	   		   shmem_wtype;						// 0, 1 o 2 for write, send or N/A respectively 
	double					   scalingFactor;
	double					   maxRangeValue;
	double					   minRangeValue;
	double					   offset;
	unsigned int               data_type;

	// only for C_CHECKSUM
	unsigned int               chk_algo;						// C_CHK_ALGO_01, C_CHK_ALGO_02, ...

	
	// --- operative data ---
	//	...

} tIfRsCom_RxMsgField;


typedef struct
{

	// --- XML data ---

	char                       description[MAX_SIZE_DESCR];    	// "Used for... "
	unsigned int               shmem_flag_addr;					// 0x3002 (used for notifying that this message has been received)
	unsigned int			   ackAddress;
	unsigned int			   nackAddress;
	
	unsigned int               num_fields;
	tIfRsCom_RxMsgField*       FIELD;

	
	// --- operative data ---

	unsigned int               msg_len;

} tIfRsCom_RxMsg;


typedef struct
{

	// --- XML data ---
	
	char                       name       [MAX_SIZE_NAME];		// "COM1"
	char                       description[MAX_SIZE_DESCR];    // "Used for... "
  //unsigned int               is_enabled;			           	// C_TRUE, C_FALSE
	
	unsigned int               number;                         // "COM1" ---> 1
	unsigned int               rate;							// 9600
	unsigned int               parity;							// C_PARITY_NONE
	unsigned int               data_bits;						// C_DATA_BITS_8 
	unsigned int               stop_bits;						// C_STOP_BITS_1 
	unsigned int               handshake;						// C_HSHK_OFF
	unsigned int               rx_timeout_ms;					// 10500
	
	char                       term_file[MAX_SIZE_NAME];		// "CYSCO.ini"
	
	unsigned int               num_tx_messages;
	tIfRsCom_TxMsg*            TX_MSG;

	unsigned int               num_rx_messages;
	tIfRsCom_RxMsg*            RX_MSG;

	
	// --- operative data ---
	unsigned int               status;
	unsigned int               table_row;

} tIfRsCom_Port;


typedef struct
{

	// --- XML data ---
	
	unsigned int               NumComPorts;
	
	tIfRsCom_Port*             COM;

	
	// --- operative data ---
	//	...

} tIfRsCom;

// struct variable with IF_RSCOM configuration
tIfRsCom   IfRsCom;




	
// prototypes
void IfRsComManager_InitGUI ( void );
int  IfRsComManager_Start   ( void );
int  IfRsComManager_Stop    ( void );

	
	#endif	//IFMNG_RSCOM_H
