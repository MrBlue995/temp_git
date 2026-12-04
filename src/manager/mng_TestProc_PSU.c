#include <WinSock2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ansi_c.h>
#include "mng_TestProc.h"

#pragma comment(lib, "Ws2_32.lib")

		//---------------------------------
		//   COMMAND CODES MANAGEMENT
		//---------------------------------

SOCKET		PrimarylistenSocket;
SOCKET		SecondarylistenSocket;
SOCKADDR_IN	Client_addr;

int	PSU_Init( void ){

    int		wsastartup, UDPbind, port;
	char	ip[20] = "", sport[10] = "";
	
	GetPrivateProfileString ( "PSU_SETTINGS" , "PrimaryPsuIPAddress"   , "192.168.1.4" , ip , sizeof(ip) , CFG_FILE_NAME ); 
	GetPrivateProfileString ( "PSU_SETTINGS" , "PsuPort"   , "8003" , sport , sizeof(sport) , CFG_FILE_NAME );
	port = atoi(sport);

    /* Inizializzazione della libreria Socket */
    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    wsastartup = WSAStartup(wVersionRequested, &wsaData);
    if (wsastartup != NO_ERROR){
        LogWrite(LOG_EVENT,"PSU ERROR: Cannot initialize communication with PSU\n");
		return 1;
	}
    /* Creazione della Socket che si porrà in ascolto di richieste del Client*/
    PrimarylistenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (PrimarylistenSocket < 0){
        LogWrite(LOG_EVENT,"PSU ERROR: cannot create Socket.\n");
        WSACleanup();
		return 1;
	}
	
    Client_addr.sin_family = AF_INET;
    Client_addr.sin_addr.s_addr = inet_addr(ip);
    Client_addr.sin_port = htons((unsigned short)port);

	UDPbind = connect(PrimarylistenSocket, (struct sockaddr *)&Client_addr, sizeof(Client_addr));
    if (UDPbind < 0){
        LogWrite(LOG_EVENT,"PSU ERROR: Cannot connect to PSU.\n");
    	closesocket(PrimarylistenSocket);
        WSACleanup();
		return 1;
	}
	
	int timeout = 1000; // Timeout in millisecondi (5000 ms = 5 secondi)
    int iResult = setsockopt(PrimarylistenSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    if (iResult == SOCKET_ERROR) {
        closesocket(PrimarylistenSocket);
        WSACleanup();
        return 1;
    }
	
	GetPrivateProfileString ( "PSU_SETTINGS" , "SecondaryPsuIPAddress"   , "192.168.1.4" , ip , sizeof(ip) , CFG_FILE_NAME ); 
	GetPrivateProfileString ( "PSU_SETTINGS" , "PsuPort"   , "8003" , sport , sizeof(sport) , CFG_FILE_NAME );
	port = atoi(sport);

    /* Creazione della Socket che si porrà in ascolto di richieste del Client*/
    SecondarylistenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (SecondarylistenSocket < 0){
        LogWrite(LOG_EVENT,"PSU ERROR: cannot create Socket.\n");
        WSACleanup();
		return 2;
	}
	
    Client_addr.sin_family = AF_INET;
    Client_addr.sin_addr.s_addr = inet_addr(ip);
    Client_addr.sin_port = htons((unsigned short)port);

	UDPbind = connect(SecondarylistenSocket, (struct sockaddr *)&Client_addr, sizeof(Client_addr));
    if (UDPbind < 0){
        LogWrite(LOG_EVENT,"PSU ERROR: Cannot connect to PSU.\n");
    	closesocket(SecondarylistenSocket);
        WSACleanup();
		return 2;
	}
	
    iResult = setsockopt(SecondarylistenSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    if (iResult == SOCKET_ERROR) {
        closesocket(SecondarylistenSocket);
        WSACleanup();
        return 2;
    }
	return 0;
}

void PSU_Close( void ){

	closesocket(PrimarylistenSocket);
	closesocket(SecondarylistenSocket);
	WSACleanup();
}

/*****************************************************************************/
/* CmdPsu_MPMC_OUTPUT: perform CC_PSU_Primary/Secondary_OUTPUT command code  */
/*****************************************************************************/
void CmdPsu_MPMC_OUTPUT ( tSingleTest* test , int step_i , int psu_num )
{
	int CmdRes       = 0;
	int input_status = 0;
	char	ip[20] = "", sport[10] = "";
	int		port = 0;

	if ( test->STEP[step_i].data[0] == '0' )   { input_status = 0; }    // '0' = disable
	else                                       { input_status = 1; }    // '1' = enable

	SOCKET listenSocket = PrimarylistenSocket;
	if( psu_num == PS_PRIMARY )			listenSocket = PrimarylistenSocket; 
	else if( psu_num == PS_SECONDARY )	listenSocket = SecondarylistenSocket; 
	
	while(CmdRes == 0)
	{
		char OutMessage[50] = "", InMessage[100] = "";
		sprintf(OutMessage, "OUTP:STAT %d\n", input_status);
		CmdRes = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (CmdRes < 0)	break;
		
		memset(OutMessage, 0, 50);
		sprintf(OutMessage, "SYSTEM:ERROR?\n");
		CmdRes = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (CmdRes < 0)	break;
		
		CmdRes = recv(listenSocket, OutMessage, sizeof(OutMessage), 0);
		if (CmdRes < 0)	break;
		if(OutMessage[0] != '0'){
		
			sprintf(log_buffer, "PSU ERROR %s", OutMessage);
			LogWrite(LOG_EVENT,log_buffer);
			CmdRes = -1;
			break;
		}
		
    	closesocket(listenSocket);
		test->STEP[step_i].Result = EXECUTED_SUCCESS;
		SetLedStatus_POWER ( psu_num , input_status );
	}
	
	if ( CmdRes == -1 )	test->STEP[step_i].Result = EXECUTED_FAULT;
	SetLedStatus_PSU ( test->STEP[step_i].Result );

	// log step description
	sprintf  ( log_buffer , "Step %02d: set PSU output [%d] for PSU%d\n" , (step_i+1) , input_status , psu_num );
	LogWrite(LOG_EVENT, log_buffer );
}		
		

/*****************************************************************************/
/* CmdPsu_MPMC_VOLTAGE: perform CC_PSU_Primary/Secondary_VOLTAGE command code*/
/*****************************************************************************/
void CmdPsu_MPMC_VOLTAGE ( tSingleTest* test , int step_i , int psu_num )
{
	int    CmdRes        = 0;
	float    flt_voltage = 0.0;
	double input_voltage = 0.0;
	char	ip[20] = "", sport[10] = "";
	int		port = 0;

	sscanf ( test->STEP[step_i].data , "%f" , &flt_voltage );

	input_voltage = (double)(flt_voltage);

	SOCKET listenSocket = PrimarylistenSocket;
	if( psu_num == PS_PRIMARY )			listenSocket = PrimarylistenSocket; 
	else if( psu_num == PS_SECONDARY )	listenSocket = SecondarylistenSocket; 
	
	while(CmdRes == 0)
	{
		char OutMessage[50] = "", InMessage[100] = "";
		sprintf(OutMessage, "VOLT %.4lf\n", flt_voltage);
		CmdRes = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (CmdRes < 0)	break;
		
		memset(OutMessage, 0, 50);
		sprintf(OutMessage, "SYSTEM:ERROR?\n");
		CmdRes = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (CmdRes < 0)	break;
		
		CmdRes = recv(listenSocket, OutMessage, sizeof(OutMessage), 0);
		if (CmdRes < 0)	break;
		if(OutMessage[0] != '0'){
		
			sprintf(log_buffer, "PSU ERROR %s", OutMessage);
			LogWrite(LOG_EVENT,log_buffer);
			CmdRes = -1;
			break;
		}
		
    	closesocket(listenSocket);
		test->STEP[step_i].Result = EXECUTED_SUCCESS;
	}
	
	if ( CmdRes == -1 )	test->STEP[step_i].Result = EXECUTED_FAULT;

	SetLedStatus_PSU ( test->STEP[step_i].Result );

	// log step description
	sprintf  ( log_buffer , "Step %02d: set PSU voltage [%f] for PSU%d\n" , (step_i+1) , input_voltage , psu_num );
	LogWrite(LOG_EVENT, log_buffer );
}

/**********************************************************************************/
/* CmdPsu_GET_CURRENT: perform CC_PSU_Primary/Secondary_GET_CURRENT command code  */
/**********************************************************************************/
void CmdPsu_GET_CURRENT ( tSingleTest* test , int step_i , int psu_num )
{
	int            res               = EXECUTED_SUCCESS;
	unsigned short status_psu1       = 0;
	unsigned short status_psu2       = 0;
	double         measurement_MPMC_PRIMARY   = 0.0;
	double         measurement_MPMC_SECONDARY = 0.0;
	char	ip[20] = "", sport[10] = "";
	int		port = 0;

	SOCKET listenSocket = PrimarylistenSocket;
	if( psu_num == PS_PRIMARY )			listenSocket = PrimarylistenSocket; 
	else if( psu_num == PS_SECONDARY )	listenSocket = SecondarylistenSocket; 
	
	while(res == 0)
	{
		char OutMessage[50] = "", InMessage[100] = "";
		sprintf(OutMessage, "MEAS:CURR?\n");
		res = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (res < 0)	break;
		
		res = recv(listenSocket, OutMessage, sizeof(OutMessage), 0);
		if (res < 0)	break;
		
		if( psu_num == PS_PRIMARY )			measurement_MPMC_PRIMARY   = strtod(OutMessage, NULL);
		else if( psu_num == PS_SECONDARY )	measurement_MPMC_SECONDARY = strtod(OutMessage, NULL);
		
		test->STEP[step_i].Result = EXECUTED_SUCCESS;
	}
	
    closesocket(listenSocket);
	if ( res == -1 )	test->STEP[step_i].Result = EXECUTED_FAULT;
	
	if (psu_num == PS_PRIMARY)
	{
		// log step description
		sprintf  ( log_buffer , "Step %02d: PRIMARY_GET_CURRENT data\n"
	                        "  Acquired: [%f]\n" ,
	                        (step_i+1) , measurement_MPMC_PRIMARY );
	}
	else
	{
		// log step description
		sprintf  ( log_buffer , "Step %02d: SECONDARY_GET_CURRENT data\n"
	                        "  Acquired: [%f]\n" ,
	                        (step_i+1) , measurement_MPMC_SECONDARY );		
	}
	LogWrite(LOG_EVENT, log_buffer );
	
	SetLedStatus_PSU ( test->STEP[step_i].Result );
}

/*************************************************************************************/
/* CmdPsu_CHECK_CURRENT: perform CC_PSU_Primary/Secondary_CHECK_CURRENT command code */
/*************************************************************************************/
void CmdPsu_CHECK_CURRENT ( tSingleTest* test , int step_i , int psu_num )
{
	int            	res               			= EXECUTED_SUCCESS;
	unsigned short 	status_psu1       			= 0;
	unsigned short 	status_psu2       			= 0;
	double         	measurement_MPMC_PRIMARY   	= 0.0;
	double         	measurement_MPMC_SECONDARY 	= 0.0;
	char 			rep_buffer[LOG_BUFFER_SIZE];
	double  		Min;
	double  		Max;	
	double  		value 						= 0.0;
	char	ip[20] = "", sport[10] = "";
	int		port = 0;
	
	sscanf ( test->STEP[step_i].data ,"[%lf][%lf]", 
			 &Min, &Max );

	SOCKET listenSocket = PrimarylistenSocket;
	if( psu_num == PS_PRIMARY )			listenSocket = PrimarylistenSocket; 
	else if( psu_num == PS_SECONDARY )	listenSocket = SecondarylistenSocket; 
	
	while(res == 0)
	{
		char OutMessage[50] = "", InMessage[100] = "";
		sprintf(OutMessage, "MEAS:CURR?\n");
		res = send(listenSocket, OutMessage, strlen(OutMessage), 0);
		if (res < 0)	break;
		
		res = recv(listenSocket, OutMessage, sizeof(OutMessage), 0);
		if (res < 0)	break;
		
		if( psu_num == PS_PRIMARY )			measurement_MPMC_PRIMARY   = strtod(OutMessage, NULL);
		else if( psu_num == PS_SECONDARY )	measurement_MPMC_SECONDARY = strtod(OutMessage, NULL);
	}
	
    closesocket(listenSocket);
	if (psu_num == PS_PRIMARY)
	{
		value = measurement_MPMC_PRIMARY;
	}
	else
	{
		value = measurement_MPMC_SECONDARY;
	}
	
	if (res == 0)		//Success
	{
		if ( ( value < Min ) || ( value > Max ) ) 
		{	
			test->STEP[step_i].Result = EXECUTED_FAULT;	
			
			if (psu_num == PS_PRIMARY)
			{
				// log step description
				sprintf  ( log_buffer , "Step %02d: PRIMARY_CHECK_CURRENT - Current check: [%f]A \n" 
						                "           out of range [%lf , %lf]\n" ,
	                			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
				sprintf  ( rep_buffer , "PRIMARY_CHECK_CURRENT - Current check[%lf]A out of range [%lf , %lf] Result: " ,
	            	                	value , Min , Max );
#endif				
			}
			else
			{
				// log step description
				sprintf  ( log_buffer , "Step %02d: SECONDARY_CHECK_CURRENT Current check: [%f]A \n" 
						                "           out of range [%lf , %lf]\n" ,
	                			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
				sprintf  ( rep_buffer , "SECONDARY_CHECK_CURRENT - Current check[%lf]A out of range [%lf , %lf] Result: " ,
	            	                	value , Min , Max );
#endif					
			}		
		}
		else
		{
			test->STEP[step_i].Result = EXECUTED_SUCCESS;
			if (psu_num == PS_PRIMARY)
			{
				// log step description
				sprintf  ( log_buffer , "Step %02d: PRIMARY_CHECK_CURRENT Current check: [%f]A \n" 
						                "           in range [%lf , %lf]\n" ,
	                			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
				sprintf  ( rep_buffer , "PRIMARY_CHECK_CURRENT - Current check[%lf]A in  range [%lf , %lf] Result: " ,
	            	                	value , Min , Max );
#endif				
			}
			else
			{
				// log step description
				sprintf  ( log_buffer , "Step %02d: SECONDARY_CHECK_CURRENT Current check: [%f]A \n" 
						                "           in range range [%lf , %lf]\n" ,
	                			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
				sprintf  ( rep_buffer , "SECONDARY_CHECK_CURRENT - Current check[%lf]A in range [%lf , %lf] Result: " ,
	            	                	value , Min , Max );
#endif					
			}				
		}
	}
	else
	{
		test->STEP[step_i].Result = EXECUTED_FAULT; 
		if (psu_num == PS_PRIMARY)
		{
			// log step description
			sprintf  ( log_buffer , "Step %02d: PRIMARY_CHECK_CURRENT data Acquired: [%f] \n" 
					                "           get measurement error [%lf , %lf]\n" ,
	               			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
			sprintf  ( rep_buffer , "PRIMARY_CHECK_CURRENT - Current check[%lf]A get measurement error [%lf , %lf] Result: " ,
	           	                	value , Min , Max );
#endif			
		}
		else
		{
			// log step description
			sprintf  ( log_buffer , "Step %02d: SECONDARY_CHECK_CURRENT data Acquired: [%f] \n" 
					                "           get measurement error [%lf , %lf]\n" ,
	               			        (step_i+1) , value, Min , Max );
#ifdef ENABLE_REPORT	
			sprintf  ( rep_buffer , "SECONDARY_CHECK_CURRENT - Current check[%lf]A get measurement error [%lf , %lf] Result: " ,
	           	                	value , Min , Max );
#endif					
		}		
	}	
	
	LogWrite(LOG_EVENT, log_buffer );	
#ifdef ENABLE_REPORT	
	char tmpTxt[10] = "";
	if ( test->STEP[step_i].Result == EXECUTED_SUCCESS )
	{
		strcpy( tmpTxt, " PASS" ); 
	}
	else
	{
		strcpy( tmpTxt, " FAIL" ); 
	}
	strcat(rep_buffer, tmpTxt);
	ReportWrite ( rep_buffer );
#endif			
	
}