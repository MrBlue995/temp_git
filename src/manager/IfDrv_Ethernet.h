	#ifndef IFDRV_ETHERNET_H
	#define IFDRV_ETHERNET_H
	
	
#include "glob_def.h"
#include <winsock.h>

	
#ifdef ENABLE_IF_ALL

// comment this define to disable interface
#define   ENABLE_IF_ETHERNET               1

#endif


// driver operation results
#define   ETH_DRV_OK                       0
#define   ETH_DRV_ERROR                   -1
#define   ETH_DRV_TIMEOUT                 -2
#define   ETH_DRV_NOT_CONNECTED           -3


// ETHERNET size for input and output buffers
#define   ETH_BUFFER_SIZE                512





typedef struct
{

    unsigned int    sLocHandle;						// UDP, TCP
    unsigned int    sRemHandle;						// TCP only
    SOCKADDR_IN     addrRemoteUdp;					// UDP only

} tIfEth_OpDrvData;





// prototypes for UDP socket
int	Eth_SocketUDP_Open    ( tIfEth_OpDrvData* op_drv					,
                            char              local_ip [IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						    unsigned int      local_port                ,	 // 6500
						    char              remote_ip[IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						    unsigned int      remote_port               );   // 6500
int	Eth_SocketUDP_Close   ( tIfEth_OpDrvData* op_drv );
int Eth_SocketUDP_Send    ( tIfEth_OpDrvData* op_drv          ,
                            unsigned char*    DataBuffer      ,
                            int               NumBytesToWrite );
int Eth_SocketUDP_Receive ( tIfEth_OpDrvData* op_drv          ,
                            unsigned char*    DataBuffer      ,
                            int*              NumReadBytes    );


// prototypes for TCP socket
int	Eth_SocketTCP_Open    ( tIfEth_OpDrvData* op_drv				   ,
                            char              local_ip[IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						    unsigned int      local_port               );    // 6500
int	Eth_SocketTCP_Close   ( tIfEth_OpDrvData* op_drv );
int Eth_SocketTCP_Send    ( tIfEth_OpDrvData* op_drv , unsigned char* DataBuffer , int  NumBytesToWrite );
int Eth_SocketTCP_Receive ( tIfEth_OpDrvData* op_drv , unsigned char* DataBuffer , int* NumReadBytes    );


	#endif	//IFDRV_ETHERNET_H
