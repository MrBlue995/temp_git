#include "IfDrv_Ethernet.h"
#include "IfMng_Ethernet.h"
#include <utility.h>
#include <tcpsupp.h>
#include <ansi_c.h>

#define ENABLE_IF_ETHERNET 1
			
int         from_to_len = 0;
const int   temp = 1;
SOCKADDR_IN SenderAddr;


			//-------------------
			//    UDP PROTOCOL
			//-------------------


/*********************************************************************************/
/* Eth_SocketUDP_Open: open and configure an UDP socket                          */
/*********************************************************************************/
int	Eth_SocketUDP_Open ( tIfEth_OpDrvData* op_drv                      ,
                         char              local_ip   [IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						 unsigned int      local_port                  ,	// 6500
						 char              remote_ip  [IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						 unsigned int      remote_port                 )  	// 6500
                         //SOCKET*       sLocHandle                  ,
						 //SOCKADDR_IN*  addrRemoteUdp               )
{

#ifdef ENABLE_IF_ETHERNET
	int         res;
    WSADATA     wsaData;
    SOCKADDR_IN addr_local;
	
	
	from_to_len = sizeof(SOCKADDR_IN);
	
	
	// initialize Winsock
	res = WSAStartup ( MAKEWORD(2,2) , &wsaData );

    if ( res != 0 )
    {
        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketUDP_Open: WSAStartup() failed with error %d", res );
        LogWrite(LOG_EVENT,  Ethernet_log_buffer );
        
        WSACleanup();
        
        return ETH_DRV_ERROR;
    }

	
	// create socket
	op_drv->sLocHandle = socket ( AF_INET , SOCK_DGRAM , IPPROTO_UDP );

	if ( op_drv->sLocHandle == INVALID_SOCKET )
	{
        LogWrite(LOG_EVENT, "ERROR Eth_SocketUDP_Open: invalid socket" );

        return ETH_DRV_ERROR;
    }

	
	// bind socket
    memset ( &addr_local , 0x00 , sizeof(addr_local) );
	

    addr_local.sin_family      = AF_INET;
	addr_local.sin_port        = htons    ((u_short)local_port);
    addr_local.sin_addr.s_addr = inet_addr(local_ip  );

	
	// non blocking mode
	ioctlsocket ( op_drv->sLocHandle , FIONBIO , (u_long*)&temp );

	
	res = bind ( op_drv->sLocHandle , (struct sockaddr*)&addr_local , sizeof(struct sockaddr) );

    if ( res == SOCKET_ERROR )
	{
        int bindErr = WSAGetLastError();
        closesocket(op_drv->sLocHandle);
        WSACleanup();

        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketUDP_Open: bind() failed with error %d", bindErr );
        LogWrite(LOG_EVENT, Ethernet_log_buffer );

        return ETH_DRV_ERROR;	
    }
    

	// setup destination of TX messages
	op_drv->addrRemoteUdp.sin_family      = AF_INET;
	op_drv->addrRemoteUdp.sin_port        = htons    ((u_short)remote_port);
    op_drv->addrRemoteUdp.sin_addr.s_addr = inet_addr(remote_ip  );
#endif    
    
    return ETH_DRV_OK;

}


/*********************************************************************************/
/* Eth_SocketUDP_Close: close an UDP socket                                      */
/*********************************************************************************/
int	Eth_SocketUDP_Close ( tIfEth_OpDrvData* op_drv )
{
	
	int res = 0;


#ifdef ENABLE_IF_ETHERNET
    if ( op_drv->sLocHandle )
	{
        res = closesocket ( op_drv->sLocHandle );

        if ( res == SOCKET_ERROR )
        {
	        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketUDP_Close: closesocket(local) failed with error %d", WSAGetLastError() );
        	LogWrite(LOG_EVENT, Ethernet_log_buffer );

            res = res - 1;
        }
    }


	WSACleanup();
#endif

    
    return res;
    
}


/*********************************************************************************/
/* Eth_SocketUDP_Send: send data on an UDP socket                                */
/*********************************************************************************/
int Eth_SocketUDP_Send ( tIfEth_OpDrvData* op_drv       ,
//SOCKET         sLocHandle      ,
//SOCKADDR_IN*   addrRemoteUdp   ,
                         unsigned char* DataBuffer      ,
                         int            NumBytesToWrite )
{

#ifdef ENABLE_IF_ETHERNET
	int res;

    res = sendto ( op_drv->sLocHandle                 ,
                   (char*)DataBuffer                  ,
                   NumBytesToWrite                , 0 , 
	               (SOCKADDR*)&(op_drv->addrRemoteUdp),
	               from_to_len                        );

	if ( res == SOCKET_ERROR )
	{
        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketUDP_Send: send failed with error %d\n", WSAGetLastError() );
        LogWrite(LOG_EVENT, Ethernet_log_buffer );

        return ETH_DRV_ERROR;
    }
#endif


    return ETH_DRV_OK;

}


/*********************************************************************************/
/* Eth_SocketUDP_Receive: receive data on an UDP socket                          */
/*********************************************************************************/
int Eth_SocketUDP_Receive ( tIfEth_OpDrvData* op_drv , unsigned char* DataBuffer , int* NumReadBytes )
{

#ifdef ENABLE_IF_ETHERNET

    *NumReadBytes = recvfrom ( op_drv->sLocHandle            ,
                               (char*)DataBuffer             ,
                               ETH_BUFFER_SIZE,            0 , 
                               (struct sockaddr*)&SenderAddr ,
                               &from_to_len                  );

    return *NumReadBytes;

#else

	return 0;

#endif

}


			//-------------------
			//    TCP PROTOCOL
			//-------------------


/*********************************************************************************/
/* Eth_SocketTCP_Open: open and configure a TCP socket                           */
/*********************************************************************************/
int	Eth_SocketTCP_Open ( tIfEth_OpDrvData* op_drv                     ,
                         char              local_ip  [IF_MAX_SIZE_FIELD] ,    // "127.0.0.1"
						 unsigned int      local_port                 )    // 6500
                         //SOCKET*       sLocHandle                 ,
						 //SOCKET*       sRemHandle                 )
{

#ifdef ENABLE_IF_ETHERNET
	int         res;
    WSADATA     wsaData;
    SOCKADDR_IN addr_local;
	
	
	// initialize Winsock
	res = WSAStartup ( MAKEWORD(2,2) , &wsaData );

    if ( res != 0 )
    {
        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketTCP_Open: WSAStartup() failed with error %d", res );
        LogWrite(LOG_EVENT, Ethernet_log_buffer );
        
        WSACleanup();
        
        return ETH_DRV_ERROR;
    }

	
	// create socket
	op_drv->sLocHandle = socket ( AF_INET , SOCK_STREAM , IPPROTO_TCP );

	if ( op_drv->sLocHandle == INVALID_SOCKET )
	{
        LogWrite(LOG_EVENT, "ERROR Eth_SocketTCP_Open: invalid socket" );

        return ETH_DRV_ERROR;
    }

	
	// bind socket
    memset ( &addr_local , 0x00 , sizeof(addr_local) );

	addr_local.sin_family      = AF_INET;
	addr_local.sin_port        = htons    ((u_short)local_port);
	addr_local.sin_addr.s_addr = inet_addr(local_ip  );

    res = bind ( op_drv->sLocHandle , (struct sockaddr*)&addr_local , sizeof(struct sockaddr) ); 

    if ( res == SOCKET_ERROR )
	{
        int bindErr = WSAGetLastError();
        closesocket(op_drv->sLocHandle);
        WSACleanup();

        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketTCP_Open: bind() failed with error %d", bindErr );
        LogWrite(LOG_EVENT, Ethernet_log_buffer );

        return ETH_DRV_ERROR;	
    }
    
    
    // maximum number of client connections that server will queue for this listening socket
    listen ( op_drv->sLocHandle , 1 );
    

	// local (server): non blocking mode
	ioctlsocket ( op_drv->sLocHandle , FIONBIO , (u_long*)&temp );
    
    op_drv->sRemHandle = accept ( op_drv->sLocHandle , (struct sockaddr*)NULL , NULL );
    
	// remote (client): non blocking mode
	ioctlsocket ( op_drv->sRemHandle , FIONBIO , (u_long*)&temp );
#endif

    
    return ETH_DRV_OK;

}


/*********************************************************************************/
/* Eth_SocketTCP_Close: close a TCP socket                                       */
/*********************************************************************************/
int	Eth_SocketTCP_Close ( tIfEth_OpDrvData* op_drv )
{

	int res = 0;


#ifdef ENABLE_IF_ETHERNET
    if ( op_drv->sLocHandle )
	{
        res = closesocket ( op_drv->sLocHandle );

        if ( res == SOCKET_ERROR )
        {
	        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketTCP_Close: closesocket(local) failed with error %d", WSAGetLastError() );
        	LogWrite(LOG_EVENT, Ethernet_log_buffer );

            res = res - 1;
        }
    }

    if ( op_drv->sRemHandle )
	{
        res = closesocket ( op_drv->sRemHandle );

        if ( res == SOCKET_ERROR )
        {
	        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketTCP_Close: closesocket(remote) failed with error %d", WSAGetLastError() );
        	LogWrite(LOG_EVENT, Ethernet_log_buffer );

            res = res - 1;
        }
    }

	
	WSACleanup();
#endif

    
    return res;
    
}


/*********************************************************************************/
/* Eth_SocketTCP_Send: send data on a TCP socket                                 */
/*********************************************************************************/
int Eth_SocketTCP_Send ( tIfEth_OpDrvData* op_drv , unsigned char* DataBuffer , int NumBytesToWrite )
{
	
#ifdef ENABLE_IF_ETHERNET
	int res;
	
	
    if ( op_drv->sRemHandle == INVALID_SOCKET )
    {
	    // try again accept
	    op_drv->sRemHandle = accept ( op_drv->sLocHandle , (struct sockaddr*)NULL , NULL );
	    
	    if ( op_drv->sRemHandle == INVALID_SOCKET )
	    {
	    	// still not connected to client
	    	return ETH_DRV_NOT_CONNECTED;
	    }
	    else
	    {
			// remote (client) connected: set non blocking mode
			ioctlsocket ( op_drv->sRemHandle , FIONBIO , (u_long*)&temp );
		}
	}

	// send data
	res = send ( op_drv->sRemHandle  ,
	             (char*)DataBuffer   ,
	             NumBytesToWrite , 0 );

	if ( res == SOCKET_ERROR )
	{
        sprintf  ( Ethernet_log_buffer , "ERROR Eth_SocketTCP_Send: send failed with error %d\n", WSAGetLastError() );
        LogWrite(LOG_EVENT,Ethernet_log_buffer );

        return ETH_DRV_ERROR;
    }
#endif


    return ETH_DRV_OK;

}


/*********************************************************************************/
/* Eth_SocketTCP_Receive: receive data on a TCP socket                           */
/*********************************************************************************/
int Eth_SocketTCP_Receive ( tIfEth_OpDrvData* op_drv , unsigned char* DataBuffer , int* NumReadBytes )
{

#ifdef ENABLE_IF_ETHERNET
    if ( op_drv->sRemHandle == INVALID_SOCKET )
    {
	    // try again accept
	    op_drv->sRemHandle = accept ( op_drv->sLocHandle , (struct sockaddr*)NULL , NULL );
	    
	    if ( op_drv->sRemHandle == INVALID_SOCKET )
	    {
	    	// still not connected to client
	    	return ETH_DRV_NOT_CONNECTED;
	    }
	    else
	    {
			// remote (client) connected: set non blocking mode
			ioctlsocket ( op_drv->sRemHandle , FIONBIO , (u_long*)&temp );
		}
	}

	
	*NumReadBytes = recv ( op_drv->sRemHandle  ,
	                       (char*)DataBuffer   ,
	                       ETH_BUFFER_SIZE , 0 );

	return *NumReadBytes;

#else

	return 0;

#endif

}

