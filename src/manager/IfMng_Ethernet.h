#ifndef IFMNG_ETHERNET_H
#define IFMNG_ETHERNET_H


#include "glob_def.h"
#include "IfDrv_Ethernet.h"
#include <winsock.h>


#define   ETH_STATUS_OK          0
#define   ETH_STATUS_FAULT      -1

#define   C_UDP                  0
#define   C_TCP                  1


/*typedef struct
{

	// --- XML data ---

	unsigned int               is_enabled;			           	// C_TRUE, C_FALSE
	unsigned int               num_bytes;						// 3
	unsigned char*             data;			 				// 0xFF 0x11 0xFF
	unsigned int               rx_timeout_ms;					// 10500


	// --- operative data ---
	//	...

} tIfEth_AckMsg;*/


typedef struct
{
	// --- XML data ---
	// common
	char                       description[IF_MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               type;							// C_HEX, C_ASCII, C_SMVALUE

	// only for C_HEX, C_ASCII, C_CHECKSUM
	unsigned int               num_bytes;						// 3:             , 4:

	// only for C_HEX, C_ASCII
	unsigned char*             data;			 				// 0xFF 0xF5 0x01 , 'S' 'E' 'T' 'X'

	// only for C_SMVALUE
	unsigned int               shmem_address;					// 0x12345678
	unsigned int               shmem_size;						// 4 (bytes)
	double					   scalingFactor;
	double					   minRangeValue;
	double					   maxRangeValue;
	double					   offset;
	unsigned int			   data_type;

	// only for C_CHECKSUM
	unsigned int               chk_algo;						// C_CHK_ALGO_01, C_CHK_ALGO_02, ...


	// --- operative data ---
	//	...

} tIfEth_TxMsgField;


typedef struct
{
	// --- XML data ---
	char                       description[IF_MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               tx_period;					    // C_ASYNC, 20
	unsigned int               shmem_flag_addr;				    // 0x3002 (used for forcing transmission of ASYNC messages)

	unsigned int               num_fields;
	tIfEth_TxMsgField*         FIELD;


	// --- operative data ---
	unsigned int               msg_len;

	unsigned char*             base_buffer;
	unsigned char*             curr_buffer;

	double                     last_tx_time;                    // time of last transmission

} tIfEth_TxMsg;


typedef struct
{
	// --- XML data ---
	// common
	char                       description[IF_MAX_SIZE_DESCR];     // "Used for... "
	unsigned int               type;						    // C_HEX, C_ASCII, C_SMVALUE
	//unsigned int               offset;							// 3 (zero based)

	// only for C_HEX, C_ASCII, C_CHECKSUM
	unsigned int               num_bytes;						// 3:             , 4:

	// only for C_HEX, C_ASCII
	unsigned char*             data;			 				// 0xFF 0xF5 0x01 , 'S' 'E' 'T' 'X'

	// only for C_SMVALUE
	unsigned int               shmem_address;					// 0x12345678
	unsigned int               shmem_size;						// 4 (bytes)
	unsigned char  			   shmem_wtype;						// 0, 1 o 2 for write, send or N/A respectively
	double					   scalingFactor;
	double					   minRangeValue;
	double					   maxRangeValue;
	double					   offset;
	unsigned int			   data_type;

	// only for C_CHECKSUM
	unsigned int               chk_algo;						// C_CHK_ALGO_01, C_CHK_ALGO_02, ...


	// --- operative data ---
	//	...

} tIfEth_RxMsgField;


typedef struct
{
	// --- XML data ---
	char                       description[IF_MAX_SIZE_DESCR];    	// "Used for... "
	unsigned int               shmem_flag_addr;					// 0x3002 (used for notifying that this message has been received)

	unsigned int			   ackAddress;
	unsigned int			   nackAddress;

	unsigned int               num_fields;
	tIfEth_RxMsgField*         FIELD;


	// --- operative data ---
	unsigned int               msg_len;

} tIfEth_RxMsg;


typedef struct
{
	// --- XML data ---
	char                       name       [IF_MAX_SIZE_NAME];		// "COM1"
	char                       description[IF_MAX_SIZE_DESCR];     // "Used for... "
	//unsigned int               is_enabled;			           	// C_TRUE, C_FALSE
	unsigned int               protocol;                        // "UDP" ---> 0 , "TCP" ---> 1
	char                       local_ip   [IF_MAX_SIZE_FIELD];		// "127.0.0.1"
	unsigned int               local_port;						// 6500
	char                       remote_ip  [IF_MAX_SIZE_FIELD];	    // "192.168.10.2"
	unsigned int               remote_port;						// 6600

	unsigned int               num_tx_messages;
	tIfEth_TxMsg*              TX_MSG;

	unsigned int               num_rx_messages;
	tIfEth_RxMsg*              RX_MSG;


	// --- operative data ---
	tIfEth_OpDrvData           OpDrvData;

	unsigned int               status;							// UDP, TCP


} tIfEth_Socket;


typedef struct
{
	// --- XML data ---
	unsigned int               NumSockets;

	tIfEth_Socket*             SCK;


	// --- operative data ---
	//	...

} tIfEthernet;

extern enum sel_data_type;

// struct variable with IF_ETHERNET configuration
tIfEthernet   IfEthernet;





// prototypes
void IfEthManager_InitGUI ( void );
int  IfEthManager_Start   ( void );
int  IfEthManager_Stop    ( void );


#endif	//IFMNG_ETHERNET_H
