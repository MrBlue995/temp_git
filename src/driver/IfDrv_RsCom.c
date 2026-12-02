#include <ansi_c.h>
#include <rs232.h>
#include "IfDrv_RsCom.h"
#include "IfMng_RsCom.h"

#define ENABLE_IF_RSCOM					1

#ifndef ENABLE_IF_RSCOM

#include "drv_SharedMemory.h"

#endif

#define    RSCOM_NUM_VALID_RATES          18


const int  RsComValidRate[RSCOM_NUM_VALID_RATES] = {
	   110 ,
	   150 ,
	   300 ,
	   600 ,
	  1200 ,
	  2400 ,
	  4800 ,
	  9600 ,
	 14400 ,
	 19200 ,
	 28800 ,
	 38400 ,
	 56000 ,
	 57600 ,
	115200 ,
	128000 ,
	256000 ,
	230400	};


/*********************************************************************************/
/* RsCom_Init: open and configure input COM port                                 */
/*********************************************************************************/
int	RsCom_Init ( unsigned int inputComNum        ,
                 unsigned int inputRate          ,
                 unsigned int inputParity        ,
                 unsigned int inputDataBits      ,
                 unsigned int inputStopBits      ,
                 unsigned int inputHandshake     ,
                 unsigned int inputRxTimeoutMsec )
{
	
#ifdef ENABLE_IF_RSCOM
	int i                = 0;
	int IsValid          = 0;
	int IsValid2         = 0;

	int ComNum           = 0;
	int ComRate          = 0;
	int ComParity        = 0;
	int ComDataBits      = 0;
	int ComStopBits      = 0;
	
	
	// check COM number
	ComNum = inputComNum;
	
	
	// check input rate
	IsValid = 0;
	for ( i=0 ; i<RSCOM_NUM_VALID_RATES ; i++ )
	{
		if ( inputRate == RsComValidRate[i] )
		{
			IsValid = 1;
			ComRate = inputRate;
		}
	}
	
	if ( IsValid != 1 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: invalid rate (%d)" , inputRate );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}
	
	
	// check parity
	switch ( inputParity )
	{
	case C_PARITY_NONE :   ComParity = 0;   break;
	case C_PARITY_EVEN :   ComParity = 2;   break;
	case C_PARITY_ODD  :   ComParity = 1;   break;
	case C_PARITY_MARK :   ComParity = 3;   break;
	case C_PARITY_SPACE:   ComParity = 4;   break;
	default:
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: invalid parity (%d)" , inputParity );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	break;
	}


	// check data bits
	switch ( inputDataBits )
	{
	case C_DATA_BITS_5:   ComDataBits = 5;   break;
	case C_DATA_BITS_6:   ComDataBits = 6;   break;
	case C_DATA_BITS_7:   ComDataBits = 7;   break;
	case C_DATA_BITS_8:   ComDataBits = 8;   break;
	default:
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: invalid data bits (%d)" , inputDataBits );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	break;
	}


	// check stop bits
	switch ( inputStopBits )
	{
	case C_STOP_BITS_1:   ComStopBits = 1;   break;
	case C_STOP_BITS_2:   ComStopBits = 2;   break;
	default:
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: invalid stop bits (%d)" , inputStopBits );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	break;
	}


    // open and configure input COM port
    IsValid = OpenComConfig ( ComNum , "" , ComRate , ComParity , ComDataBits , ComStopBits ,
                                            RSCOM_INPUT_QUEUE_SIZE, RSCOM_OUTPUT_QUEUE_SIZE );

	if ( IsValid < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: OpenComConfig returned %d" , IsValid );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}


	// check handshake
	switch ( inputHandshake )
	{
	case C_HSHK_OFF     :
		IsValid  = SetXMode   ( ComNum , 0 );
		IsValid2 = SetCTSMode ( ComNum , 0 );
	break;
	
	case C_HSHK_RTS_CTS :
		IsValid  = SetXMode   ( ComNum , 0 );
		IsValid2 = SetCTSMode ( ComNum , 2 );
	break;
	
	case C_HSHK_XON_XOFF:
		IsValid  = SetXMode   ( ComNum , 1 );
		IsValid2 = SetCTSMode ( ComNum , 0 );
	break;
	
	default:
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: invalid handshake (%d)" , inputHandshake );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	break;
	}
	
	if ( IsValid  < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: SetXMode returned %d" , IsValid );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}

	if ( IsValid2 < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: SetCTSMode returned %d" , IsValid2 );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}


	// check rx timeout (milliseconds)
	IsValid = SetComTime ( ComNum , ((double)inputRxTimeoutMsec)/1000.0 );

	if ( IsValid  < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Init: SetComTime returned %d" , IsValid );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}


    // flush buffers
    FlushInQ  ( ComNum );
    FlushOutQ ( ComNum );
#endif  

	return RSCOM_DRV_OK;

}


/*********************************************************************************/
/* RsCom_Close: close input COM port                                             */
/*********************************************************************************/
int RsCom_Close ( unsigned int inputComNum )
{
    
#ifdef ENABLE_IF_RSCOM
	int IsValid=0;
	
	
	IsValid = CloseCom ( (int)inputComNum );

	if ( IsValid  < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_Close: CloseCom returned %d" , IsValid );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}
#endif

	return RSCOM_DRV_OK;

}


/*********************************************************************************/
/* RsCom_ReadData: reads data from input COM port                                */
/*********************************************************************************/
int RsCom_ReadData ( unsigned int   inputComNum  ,
                     unsigned char* DataBuffer   ,
                     int*           NumReadBytes )
{
	
#ifdef ENABLE_IF_RSCOM

	// read full input queue
	*NumReadBytes = ComRd ( (int)inputComNum , (char*)DataBuffer , RSCOM_INPUT_QUEUE_SIZE );

	if ( *NumReadBytes  < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_ReadData: ComRd returned %d" , NumReadBytes );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}

#else

	const unsigned int  RxMsg1Len = 20;
	const unsigned char RxMsg1[50] = { 0xFF, 0xF5, 0x13, 'G', 'E', 'T', 'V', 'E', 'L', 'Y',
	                                   0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x0D, 0x0A };

	const unsigned int  RxMsg2Len = 28;
	const unsigned char RxMsg2[50] = { 0xFF, 0xF5,
	                                   'G', 'E', 'T', 'P', 'I', 'T', 'C', 'H', 0x39, 0x38, 0x37, 0x36, 
	                                   ',', 'G', 'E', 'T', 'R', 'O', 'L', 'L', 0x35, 0x34, 0x33, 0x32, 0x0D, 0x0A };

	const unsigned int  RxMsg3Len = 11;
	const unsigned char RxMsg3[50] = { 'C', 'O', 'M', 'M', 'S', 'T', 'A', 'R', 'T', 'E', 'D' };
	
	unsigned int  ErrMsgLen = 0;
	unsigned char ErrMsg[500];
	
	unsigned char test=0;
	
	IfShMem_Read ( &test , 0x9999 , 1 );

	switch(test)
	{
	case 50:
	{
		const unsigned int  RSP_Len = 13;
		const unsigned char RSP[50] = { 0xAA, 0xAA, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00,
		                                0x00, 0x11,
		                                0x6C, 0x01 };
		//printf("\n");
		memcpy ( DataBuffer , RSP , RSP_Len );
		*NumReadBytes = RSP_Len;
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	}
	break;
	
	case 51:
	{
		const unsigned int  RSP_Len = 13;
		const unsigned char RSP[50] = { 0xAA, 0xAA, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00,
		                                0x00, 0x11,
		                                0x6D, 0x01 };
		//printf("\n");
		memcpy ( DataBuffer , RSP , RSP_Len );
		*NumReadBytes = RSP_Len;
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	}
	break;

	
	
	
	
	
	case 1:
		printf("\n");
		memcpy ( DataBuffer , RxMsg1 , RxMsg1Len );
		*NumReadBytes = RxMsg1Len;
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	case 2:
		printf("\n");
		memcpy ( DataBuffer , RxMsg2 , RxMsg2Len );
		*NumReadBytes = RxMsg2Len;
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	case 3:
		printf("\n");
		memcpy ( DataBuffer , RxMsg3 , RxMsg3Len );
		*NumReadBytes = RxMsg3Len;
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	
	// error on message 1
	case 11:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg1);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 12:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,"12s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 13:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,"125rd s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;

	// error on message 2
	case 21:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg2);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 22:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg2);
		strcat(ErrMsg,"12s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 23:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg2);
		strcat(ErrMsg,"125rd s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;

	// error on message 3
	case 31:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg3);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 32:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg3);
		strcat(ErrMsg,"12s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 33:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"-qwhb3");
		strcat(ErrMsg,RxMsg3);
		strcat(ErrMsg,"125rd s");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	// concatenate valid messages
	case 41:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,RxMsg2);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 42:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,RxMsg3);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 43:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg2);
		strcat(ErrMsg,RxMsg3);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 44:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,RxMsg2);
		strcat(ErrMsg,RxMsg3);

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;
	
	case 45:
		printf("\n");
		ErrMsg[0] = '\0';
		strcat(ErrMsg,"x");
		strcat(ErrMsg,RxMsg1);
		strcat(ErrMsg,"yz");
		strcat(ErrMsg,RxMsg2);
		strcat(ErrMsg,"abc");
		strcat(ErrMsg,RxMsg3);
		strcat(ErrMsg,"defg");

		memcpy ( DataBuffer , ErrMsg , strlen(ErrMsg) );
		*NumReadBytes = strlen(ErrMsg);
		test=0;    IfShMem_Write ( &test , 0x9999 , 1 , SM_SEND );
	break;

	default:
		memset ( DataBuffer , 0x00 , 50 );
		*NumReadBytes = 0;
	break;
	}


#endif

	return RSCOM_DRV_OK;

}


/*********************************************************************************/
/* RsCom_WriteData: writes data on input COM port                                */
/*********************************************************************************/
int RsCom_WriteData ( unsigned int   inputComNum     ,
                      unsigned char* DataBuffer      ,
                      int            NumBytesToWrite )
{
	
#ifdef ENABLE_IF_RSCOM
	
	int NumBytesWritten = 0;
	
	
	// write data buffer
	NumBytesWritten = ComWrt ( (int)inputComNum , (char*)DataBuffer , NumBytesToWrite );
	

	if ( NumBytesWritten  < 0 )
	{
		sprintf  ( RsCom_log_buffer , "ERROR RsCom_WriteData: ComWrt returned %d" , NumBytesWritten );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_ERROR;
	}
	else
	if ( NumBytesWritten < NumBytesToWrite )
	{
		// timeout occurred
		sprintf  ( RsCom_log_buffer , "TIMEOUT RsCom_WriteData: written %d bytes instead of %d" , NumBytesWritten , NumBytesToWrite );
		LogWrite(LOG_EVENT,  RsCom_log_buffer );
		
		return RSCOM_DRV_TIMEOUT;
	
	}

#else

	//int i;
	//printf ( "DEBUG   RsCom_WriteData [COM:%d][NumBytes:%d]\n" , (int)inputComNum , NumBytesToWrite );
	//for ( i=0 ; i<NumBytesToWrite ; i++ )
	//{
	//	printf ( "[0x%02x][%c]\n" , DataBuffer[i] , DataBuffer[i] );
	//}
	

#endif  

	return RSCOM_DRV_OK;

}
