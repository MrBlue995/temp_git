#include "GUI.h"
#include "mng_Xml.h"
#include "IfMng_Ethernet.h"
#include "IfDrv_Ethernet.h"
#include "mng_SharedMemory.h"
#include "Data_Manager.h"
#include <userint.h>
//#include <ansi_c.h>
#include <utility.h>


#define     TABLE_ETHERNET_NUM_ROWS              32
#define     TABLE_ETHERNET_NUM_COLUMNS            3


int IfEthManager_Thread_Id      = 0;
int IfEthManager_Thread_Running = 0;
int IfEthManager_Thread_Exit    = 0;

int	outRangeOffset = 0;


/*********************************************************************************/
/* Eth_Init: open and configure a TCP or UDP socket                              */
/*********************************************************************************/
int	Eth_Init ( tIfEth_Socket* sck )
{
	int res;

	switch ( sck->protocol )
	{
		case C_UDP:
			res = Eth_SocketUDP_Open ( &(sck->OpDrvData)  ,
									   sck->local_ip    ,
									   sck->local_port  ,
									   sck->remote_ip   ,
									   sck->remote_port );
			break;

		case C_TCP:
			res = Eth_SocketTCP_Open ( &(sck->OpDrvData) ,
									   sck->local_ip   ,
									   sck->local_port );
			break;

		default:
				LogWrite(LOG_EVENT, "ERROR Eth_Init: invalid socket type" );
			res = ETH_DRV_ERROR;
			break;
	}


	return res;

}


/*********************************************************************************/
/* Eth_Close: close a TCP or UDP socket                                          */
/*********************************************************************************/
int	Eth_Close ( tIfEth_Socket* sck )
{
	int res;

	switch ( sck->protocol )
	{
		case C_UDP:
			res = Eth_SocketUDP_Close ( &(sck->OpDrvData) );
			break;

		case C_TCP:
			res = Eth_SocketTCP_Close ( &(sck->OpDrvData) );
			break;

		default:
			LogWrite(LOG_EVENT, "ERROR Eth_Close: invalid socket type" );
			res = ETH_DRV_ERROR;
			break;
	}

	return res;
}


/*********************************************************************************/
/* Eth_ReadData: reads data from a TCP or UDP socket                             */
/*********************************************************************************/
int Eth_ReadData ( tIfEth_Socket* sck , unsigned char* DataBuffer , int* NumReadBytes )
{
	int res;

	switch ( sck->protocol )
	{
		case C_UDP:
			res = Eth_SocketUDP_Receive ( &(sck->OpDrvData) , DataBuffer , NumReadBytes );
			break;

		case C_TCP:
			res = Eth_SocketTCP_Receive ( &(sck->OpDrvData) , DataBuffer , NumReadBytes );
			break;

		default:
			LogWrite(LOG_EVENT, "ERROR Eth_ReadData: invalid socket type" );
			res = ETH_DRV_ERROR;
			break;
	}

	return res;
}


/*********************************************************************************/
/* Eth_WriteData: writes data on a TCP or UDP socket                             */
/*********************************************************************************/
int Eth_WriteData ( tIfEth_Socket* sck , unsigned char* DataBuffer , int NumBytesToWrite )
{
	int res;

	switch ( sck->protocol )
	{
		case C_UDP:
			res = Eth_SocketUDP_Send ( &(sck->OpDrvData) , DataBuffer , NumBytesToWrite );
			break;

		case C_TCP:
			res = Eth_SocketTCP_Send ( &(sck->OpDrvData) , DataBuffer , NumBytesToWrite );
			break;

		default:
			LogWrite(LOG_EVENT, "ERROR Eth_WriteData: invalid socket type" );
			res = ETH_DRV_ERROR;
			break;
	}

	return res;
}


//------------------
//   INIT / CLOSE
//------------------


/*********************************************************************************/
/* IfEthManager_InitGUI: initialize GUI sections related to ETHERNET interface   */
/*********************************************************************************/
void IfEthManager_InitGUI ( void )
{
	/*int i, p=mainHandle, tbl=PNL_MAIN_TABLE_ETHERNET;

	extern const char cEthProtocolStr[2][IF_MAX_SIZE_FIELD];

	// reset table
	FillTableCellRange         ( p , tbl , MakeRect (1,1,TABLE_ETHERNET_NUM_ROWS,TABLE_ETHERNET_NUM_COLUMNS) , "---" );
	SetTableCellRangeAttribute ( p , tbl , MakeRect (1,1,TABLE_ETHERNET_NUM_ROWS,TABLE_ETHERNET_NUM_COLUMNS) , ATTR_CELL_JUSTIFY , VAL_CENTER_LEFT_JUSTIFIED );

	// fill only rows related to configured sockets
	for ( i=0 ; i<IfEthernet.NumSockets ; i++ )
	{
		char sck_string[100]="";

		switch ( IfEthernet.SCK[i].protocol )
		{
			case C_UDP:
				sprintf ( sck_string , "[%s,L(%s,%d),R(%s,%d)]   %s" , cEthProtocolStr[IfEthernet.SCK[i].protocol]    ,
						  IfEthernet.SCK[i].local_ip     ,
						  IfEthernet.SCK[i].local_port   ,
						  IfEthernet.SCK[i].remote_ip    ,
						  IfEthernet.SCK[i].remote_port  ,
						  IfEthernet.SCK[i].description );
				break;

			case C_TCP:
				sprintf ( sck_string , "[%s,%s,%d]   %s" , cEthProtocolStr[IfEthernet.SCK[i].protocol]    ,
						  IfEthernet.SCK[i].local_ip     ,
						  IfEthernet.SCK[i].local_port   ,
						  IfEthernet.SCK[i].description );
				break;
		}

		SetTableCellVal ( p , tbl , MakePoint(1,(i+1)) , IfEthernet.SCK[i].name );
		SetTableCellVal ( p , tbl , MakePoint(2,(i+1)) , sck_string             );
	}

	// display first row
	SetActiveTableCell  ( p , tbl , MakePoint(1,1) );*/
}


/*********************************************************************************/
/* IfEthManager_Init: open all configured TCP and UDP sockets                    */
/*********************************************************************************/
int IfEthManager_Init ( void )
{
	int i=0, j=0, init_res, glob_res, p=mainHandle;
		// tbl=PNL_MAIN_TABLE_ETHERNET;

	glob_res = ETH_STATUS_OK;

	for ( i=0 ; i<IfEthernet.NumSockets ; i++ )
	{
		init_res = Eth_Init ( &(IfEthernet.SCK[i]) );

		if ( init_res != ETH_DRV_OK )
		{
			// ETH_DRV_ERROR

			IfEthernet.SCK[i].status = ETH_STATUS_FAULT;

			//SetTableCellAttribute ( p , tbl , MakePoint(3,(i+1)) , ATTR_TEXT_COLOR , VAL_RED   );
			//SetTableCellVal       ( p , tbl , MakePoint(3,(i+1)) , "FAIL" );

			sprintf  ( Ethernet_log_buffer , "IfEthManager_Init: Socket [%s] FAULT" , IfEthernet.SCK[i].name );
			LogWrite(LOG_EVENT, Ethernet_log_buffer );

			glob_res = ETH_STATUS_FAULT;
		}
		else
		{
			// ETH_DRV_OK

			IfEthernet.SCK[i].status = ETH_STATUS_OK;

			//SetTableCellAttribute ( p , tbl , MakePoint(3,(i+1)) , ATTR_TEXT_COLOR , VAL_GREEN );
			//SetTableCellVal       ( p , tbl , MakePoint(3,(i+1)) , "OK"   );

			sprintf  ( Ethernet_log_buffer , "IfEthManager_Init: Socket [%s] OK"    , IfEthernet.SCK[i].name );
			LogWrite(LOG_EVENT, Ethernet_log_buffer );
		}
	}

	// shared memory: reset all flag bytes for async TX messages and for RX messages
	for ( i=0 ; i<IfEthernet.NumSockets ; i++ )
	{
		// flags for TX messages
		for ( j=0 ; j<IfEthernet.SCK[i].num_tx_messages ; j++ )
		{
			IfShMem_Write ( &BYTE_ZERO , IfEthernet.SCK[i].TX_MSG[j].shmem_flag_addr , 1 , SM_SEND );
		}

		// flags for RX messages
		for ( j=0 ; j<IfEthernet.SCK[i].num_rx_messages ; j++ )
		{
			IfShMem_Write ( &BYTE_ZERO , IfEthernet.SCK[i].RX_MSG[j].shmem_flag_addr , 1 , SM_SEND );
		}
	}

	return glob_res;
}


/*********************************************************************************/
/* IfEthManager_Close: close all configured TCP and UDP sockets                  */
/*********************************************************************************/
int IfEthManager_Close ( void )
{
	int i=0;

	for ( i=0 ; i<IfEthernet.NumSockets ; i++ )
	{
		Eth_Close ( &(IfEthernet.SCK[i]) );
	}

	return 0;
}


//----------------
//   MESSAGE TX
//----------------


/*************************************************************************************/
/* IfEthManager_CheckTxCriteria: returns 1 if input message shall be transmitted,    */
/*                                       0 otherwise                                 */
/*************************************************************************************/
int IfEthManager_CheckTxCriteria ( tIfEth_TxMsg* tx_msg , double currTimeSec )
{
	int           res = 0;            // default: do not send
	unsigned char ShMemFlagByte=0;

	//------------------------------------------
	// async    message: send if TX flag is "1"
	// periodic message: same: it can be forced
	//------------------------------------------
	IfShMem_Read ( &ShMemFlagByte , tx_msg->shmem_flag_addr , 1 );

	if ( ShMemFlagByte == 1 )
	{
		res = 1;
	}

	//---------------------------------------------
	// periodic message: send if period is elapsed
	//---------------------------------------------

	if ( tx_msg->tx_period > 0 )
	{
		double ElapsedTimeMsec;

		// check current time with time of last message transmission
		ElapsedTimeMsec = (currTimeSec - tx_msg->last_tx_time)*(double)(1000);

		if ( ElapsedTimeMsec >= (double)(tx_msg->tx_period) )
		{
			res = 1;
		}
	}

	return res;
}

unsigned char	*IfEthManager_convertValue(unsigned char *value, unsigned int converted, unsigned int toConvert, unsigned int shmem_size){
	unsigned char	*ret;
	char				iValue8  = 0;
	short int			iValue16 = 0;
	int					iValue32 = 0;
	unsigned char		uValue8  = 0;
	unsigned short int	uValue16 = 0;
	unsigned int		uValue32 = 0;
	float				fValue = 0.0;
	double				dValue = 0.0;
	
	
	ret = calloc(1, shmem_size);
	switch(converted){
		case type_int8:
			if (toConvert == type_int8)
				iValue8 = (char) (*((char*) value));
			else if (toConvert == type_int16)
				iValue8 = (char) (*((short int*) value));
			else if (toConvert == type_int32)
				iValue8 = (char) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				iValue8 = (char) (*((unsigned int*) value));
			else if (toConvert == type_float)
				iValue8 = (char) (*((float*) value));
			else if (toConvert == type_double)
				iValue8 = (char) (*((double*) value));
			memcpy(ret, &iValue8, 1);
		break;
		
		case type_int16:
			if (toConvert == type_int8)
				iValue16 = (short int) (*((char*) value));
			else if (toConvert == type_int16)
				iValue16 = (short int) (*((short int*) value));
			else if (toConvert == type_int32)
				iValue16 = (short int) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				iValue16 = (short int) (*((unsigned int*) value));
			else if (toConvert == type_float)
				iValue16 = (short int) (*((float*) value));
			else if (toConvert == type_double)
				iValue16 = (short int) (*((double*) value));
			memcpy(ret, &iValue16, 2);
		break;
		
		case type_int32:
			if (toConvert == type_int8)
				iValue32 = (int) (*((char*) value));
			else if (toConvert == type_int16)
				iValue32 = (int) (*((short int*) value));
			else if (toConvert == type_int32)
				iValue32 = (int) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				iValue32 = (int) (*((unsigned int*) value));
			else if (toConvert == type_float)
				iValue32 = (int) (*((float*) value));
			else if (toConvert == type_double)
				iValue32 = (int) (*((double*) value));
			memcpy(ret, &iValue32, 4);
		break;
		
		case type_uint8:
			if (toConvert == type_int8)
				uValue8 = (unsigned char) (*((char*) value));
			else if (toConvert == type_int16)
				uValue8 = (unsigned char) (*((short int*) value));
			else if (toConvert == type_int32)
				uValue8 = (unsigned char) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				uValue8 = (unsigned char) (*((unsigned int*) value));
			else if (toConvert == type_float)
				uValue8 = (unsigned char) (*((float*) value));
			else if (toConvert == type_double)
				uValue8 = (unsigned char) (*((double*) value));
			memcpy(ret, &uValue8, 1);
		break;
		case type_uint16:
			if (toConvert == type_int8)
				uValue16 = (unsigned short int) (*((char*) value));
			else if (toConvert == type_int16)
				uValue16 = (unsigned short int) (*((short int*) value));
			else if (toConvert == type_int32)
				uValue16 = (unsigned short int) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				uValue16 = (unsigned short int) (*((unsigned int*) value));
			else if (toConvert == type_float)
				uValue16 = (unsigned short int) (*((float*) value));
			else if (toConvert == type_double)
				uValue16 = (unsigned short int) (*((double*) value));
			memcpy(ret, &uValue16, 2);
		break;
		case type_uint32:
			if (toConvert == type_int8)
				uValue32 = (unsigned int) (*((char*) value));
			else if (toConvert == type_int16)
				uValue32 = (unsigned int) (*((short int*) value));
			else if (toConvert == type_int32)
				uValue32 = (unsigned int) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				uValue32 = (unsigned int) (*((unsigned int*) value));
			else if (toConvert == type_float)
				uValue32 = (unsigned int) (*((float*) value));
			else if (toConvert == type_double)
				uValue32 = (unsigned int) (*((double*) value));
			memcpy(ret, &uValue32, 4);
		break;
		
		case type_float:
			if (toConvert == type_int8)
				fValue = (float) (*((char*) value));
			else if (toConvert == type_int16)
				fValue = (float) (*((short int*) value));
			else if (toConvert == type_int32)
				fValue = (float) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				fValue = (float) (*((unsigned int*) value));
			else if (toConvert == type_float)
				fValue = (float) (*((float*) value));
			else if (toConvert == type_double)
				fValue = (float) (*((double*) value));
			memcpy(ret, &fValue, 4);
		break;
		
		case type_double:
			if (toConvert == type_int8)
				dValue = (double) (*((char*) value));
			else if (toConvert == type_int16)
				dValue = (double) (*((short int*) value));
			else if (toConvert == type_int32)
				dValue = (double) (*((int*) value));
			else if (toConvert == type_uint8 || toConvert == type_uint16 || toConvert == type_uint32)
				dValue = (double) (*((unsigned int*) value));
			else if (toConvert == type_float)
				dValue = (double) (*((float*) value));
			else if (toConvert == type_double)
				dValue = (double) (*((double*) value));
			memcpy(ret, &dValue, 8);
		break;
	}
	free(value);
	return (ret);
}

int	IfEthManager_txValidityCheck(unsigned int shMemType, tIfEth_TxMsgField FIELD){
	switch(shMemType){
		case type_uint8:
		case type_uint16:
		case type_uint32:
		case type_int32:
		case type_float:
			if (FIELD.shmem_size > 4)
				return (1);
		break;
		
		case type_int8:
			if (FIELD.shmem_size > 1)
				return (1);
		break;
		
		case type_int16:
			if (FIELD.shmem_size > 2)
				return (1);
		break;
		
		case type_double:
			if (FIELD.shmem_size > 8)
				return (1);
		break;
	}
	return (0);
}

void	IfEthManager_CheckRxSmValue(tIfEth_RxMsgField FIELD, unsigned char *curr_buffer){
	unsigned char	*value;
	unsigned char	iValue8 = 0;
	unsigned int	uValue = 0;
	int				iValue32 = 0;
	short int		iValue16 = 0;
	float			fValue = 0.0;
	double			dValue = 0.0;
	unsigned int	shMemType = 0;
	
	IfShMem_Read((unsigned char*)&shMemType, FIELD.shmem_address, 1);
	value = calloc(1, FIELD.shmem_size);
	memcpy(value, curr_buffer, FIELD.shmem_size);
	if (shMemType >= 2 && shMemType <= 10)
		value = IfEthManager_convertValue(value, shMemType, FIELD.data_type, FIELD.shmem_size);
	switch(shMemType){
		case type_uint8:
		case type_uint16:
		case type_uint32:
			memcpy(&uValue, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				uValue /= FIELD.scalingFactor;
			uValue -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(uValue < FIELD.minRangeValue || uValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &uValue, FIELD.shmem_size);
			break;
		case type_int8:
			memcpy(&iValue8, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				iValue8 /= FIELD.scalingFactor;
			iValue8 -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue8 < FIELD.minRangeValue || iValue8 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &iValue8, FIELD.shmem_size);
			break;
		case type_int16:
			memcpy(&iValue16, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				iValue16 /= FIELD.scalingFactor;
			iValue16 -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue16 < FIELD.minRangeValue || iValue16 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &iValue16, FIELD.shmem_size);
			break;
		case type_int32:
			memcpy(&iValue32, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				iValue32 /= FIELD.scalingFactor;
			iValue32 -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue32 < FIELD.minRangeValue || iValue32 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &iValue32, FIELD.shmem_size);
			break;
		case type_double:
			memcpy(&dValue, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				dValue /= FIELD.scalingFactor;
			dValue -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(dValue < FIELD.minRangeValue || dValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &dValue, FIELD.shmem_size);
			break;
		case type_float:
			memcpy(&fValue, value, FIELD.shmem_size);
			if(FIELD.scalingFactor > 0)
				fValue /= FIELD.scalingFactor;
			fValue -= FIELD.offset;
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(fValue < FIELD.minRangeValue || fValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 2;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			memcpy(curr_buffer, &fValue, FIELD.shmem_size);
			break;
		default:
			break;
	}
	free(value);
}

void	IfEthManager_CheckTxSmValue(tIfEth_TxMsgField FIELD, unsigned char *curr_buffer){
	unsigned char	*value;
	unsigned char	iValue8 = 0;
	unsigned int	uValue = 0;
	int				iValue32 = 0;
	short int		iValue16 = 0;
	float			fValue = 0.0;
	double			dValue = 0.0;
	unsigned int	shMemType = 0;
	
	IfShMem_Read((unsigned char*)&shMemType, FIELD.shmem_address, 1);
	if (IfEthManager_txValidityCheck(shMemType, FIELD)){
		sprintf(Ethernet_log_buffer, "****ERROR: signal at address 0x%X size does not match with its type****", FIELD.shmem_address);
		LogWrite(LOG_EVENT, Ethernet_log_buffer);
		IfEthManager_Thread_Exit = 1;
		return ;
	}
	value = calloc(1, FIELD.shmem_size);
	switch(shMemType){
		case type_uint8:
		case type_uint16:
		case type_uint32:
			memcpy(&uValue, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(uValue < FIELD.minRangeValue || uValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			uValue += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				uValue *= FIELD.scalingFactor;
			memcpy(value, &uValue, FIELD.shmem_size);
			break;
		case type_int8:
			memcpy(&iValue8, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue8 < FIELD.minRangeValue || iValue8 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			iValue8 += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				iValue8 *= FIELD.scalingFactor;
			memcpy(value, &iValue8, FIELD.shmem_size);
			break;
		case type_int16:
			memcpy(&iValue16, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue16 < FIELD.minRangeValue || iValue16 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			iValue16 += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				iValue16 *= FIELD.scalingFactor;
			memcpy(value, &iValue16, FIELD.shmem_size);
			break;
		case type_int32:
			memcpy(&iValue32, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(iValue32 < FIELD.minRangeValue || iValue32 > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			iValue32 += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				iValue32 *= FIELD.scalingFactor;
			memcpy(value, &iValue32, FIELD.shmem_size);
			break;
		case type_double:
			memcpy(&dValue, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(dValue < FIELD.minRangeValue || dValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			dValue += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				dValue *= FIELD.scalingFactor;
			memcpy(value, &dValue, FIELD.shmem_size);
			break;	
		case type_float:
			memcpy(&fValue, curr_buffer, FIELD.shmem_size);
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) && (FIELD.minRangeValue != FIELD.maxRangeValue) && (fValue < FIELD.minRangeValue || fValue > FIELD.maxRangeValue)){
				unsigned char	outofrange[5] = {0};
				int				address = 0;
				address = FIELD.shmem_address * 10 + 1;
				memcpy(outofrange, &address, 4);
				IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
				outRangeOffset += 4;
				if (outRangeOffset == 4 * OUTOFRANGENADDR)
					outRangeOffset = 0;
			}
			fValue += FIELD.offset;
			if(FIELD.scalingFactor > 0)
				fValue *= FIELD.scalingFactor;
			memcpy(value, &fValue, FIELD.shmem_size);
			break;
		default:
			return;
	}
	value = IfEthManager_convertValue(value, FIELD.data_type, shMemType, FIELD.shmem_size);
	memcpy(curr_buffer, value, FIELD.shmem_size);
	free(value);
}

/*************************************************************************************/
/* IfEthManager_UpdateTxMsgBuffer: update current message buffer with values read    */
/*                                 from the shared memory (SMVALUE fields)           */
/*************************************************************************************/
/*************************************************************************************/
void IfEthManager_UpdateTxMsgBuffer ( tIfEth_TxMsg* tx_msg )
{
	int i=0, index=0;
	unsigned int value;

	for ( i=0 ; i<tx_msg->num_fields ; i++ )
	{
		switch ( tx_msg->FIELD[i].type )
		{
			case C_HEX:
			case C_ASCII:
				// do nothing: constant fields are already present in buffer
				index = index + tx_msg->FIELD[i].num_bytes;
				break;

			case C_SMVALUE:
				// read field value from shared memory
				if(!tx_msg->FIELD[i].data_type)
					IfShMem_Read(&tx_msg->curr_buffer[index], tx_msg->FIELD[i].shmem_address, tx_msg->FIELD[i].shmem_size);
				else
					IfShMem_Read(&tx_msg->curr_buffer[index], tx_msg->FIELD[i].shmem_address+1, tx_msg->FIELD[i].shmem_size);
				
				IfEthManager_CheckTxSmValue(tx_msg->FIELD[i], &tx_msg->curr_buffer[index]);
				index = index + tx_msg->FIELD[i].shmem_size;
				break;

			case C_CHECKSUM:
				// compute the checksum according to the specified algorithm
				switch ( tx_msg->FIELD[i].num_bytes )
				{
					case 4:
					{					
						unsigned int CHK_conv;
						unsigned int CHK = (unsigned int)checkSumAlgTable[tx_msg->FIELD[i].chk_algo]( tx_msg->curr_buffer , index );

						CHK_conv = ((CHK >> 24) & 0x000000FF) | ((CHK >> 8) & 0x0000FF00) | ((CHK << 8) & 0x00FF0000) | ((CHK << 24) & 0xFF000000);
						
						memcpy ( &(tx_msg->curr_buffer[index]) , &CHK_conv , 4 );
						index = index + 4;
					}
					break;
					
					case 2:
					{
						unsigned short CHK_conv;
						unsigned short CHK = (unsigned short)checkSumAlgTable[tx_msg->FIELD[i].chk_algo]( tx_msg->curr_buffer , index );

						CHK_conv = ((CHK>>8) & 0x00FF) | ((CHK<<8) & 0xFF00);

						memcpy ( &(tx_msg->curr_buffer[index]) , &CHK_conv , 2 );
						index = index + 2;
					}
					break;

					case 1:
					{
						tx_msg->curr_buffer[index] = (unsigned char)checkSumAlgTable[tx_msg->FIELD[i].chk_algo]( tx_msg->curr_buffer , index );
						index = index + 1;
					}
					break;
					
					default:
						break;
				}

				index = index + tx_msg->FIELD[i].num_bytes;
				break;
		}
	}
}


//----------------
//   MESSAGE RX
//----------------


/*************************************************************************************/
/* IfEthManager_AnalyzeRxBuffer: search any configured RX message in input buffer;   */
/*         if found returns msg index, -1 otherwise; if a checksum field is present, */
/*         isChecksumOk is assigned to 0/1 if the checksum is wrong/correct			 */
/*************************************************************************************/
int IfEthManager_AnalyzeRxBuffer ( tIfEth_Socket* sck , unsigned char* inBuf , unsigned int inBufLen , int* isChecksumOk )
{
	int msg_i=0, field_j=0, index=0, res=0;
	unsigned int value;

	// for each configured RX message of the socket
	for ( msg_i=0 ; msg_i<sck->num_rx_messages ; msg_i++ )
	{
		// default: msg_i is the one, checksum is ok
		res           = 1;
		*isChecksumOk = 1;									//= 0; _AM_

		// if inBuf is long enough to contain this message
		if ( sck->RX_MSG[msg_i].msg_len <= inBufLen )
		{
			index = 0;

			// analyze all message fields
			for ( field_j=0 ; field_j<sck->RX_MSG[msg_i].num_fields ; field_j++ )
			{
				switch ( sck->RX_MSG[msg_i].FIELD[field_j].type )
				{
					case C_HEX:
					case C_ASCII:
						// check contents
						if ( memcmp ( &(inBuf[index])                             ,
									  sck->RX_MSG[msg_i].FIELD[field_j].data      ,
									  sck->RX_MSG[msg_i].FIELD[field_j].num_bytes ) != 0 )
						{
							// different: msg_i is not the message
							res = 0;

							// force exit (stop analyzing this message)
							field_j = sck->RX_MSG[msg_i].num_fields;
						}
						else																	//_AM_
						{																		//_AM_
							index = index + sck->RX_MSG[msg_i].FIELD[field_j].num_bytes;    
						}																		//_AM_
						break;

					case C_SMVALUE:
						// only increment index: bytes for SMVALUE fields are not used for check
						index = index + sck->RX_MSG[msg_i].FIELD[field_j].shmem_size;
						break;

					case C_CHECKSUM:
						// check the checksum according to the specified algorithm
						switch ( sck->RX_MSG[msg_i].FIELD[field_j].num_bytes )
						{
							case 4:
							{
								unsigned int computed_CHK , buffer_CHK, buffer_CHK_conv;

								computed_CHK = (unsigned int)checkSumAlgTable[sck->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								memcpy ( &buffer_CHK , &(inBuf[index]) , 4 );
								
								buffer_CHK_conv = ((buffer_CHK >> 24) & 0x000000FF) | ((buffer_CHK >> 8) & 0x0000FF00) | ((buffer_CHK << 8) & 0x00FF0000) | ((buffer_CHK << 24) & 0xFF000000);

								if ( computed_CHK == buffer_CHK_conv )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (Ethernet_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK_conv, computed_CHK);
									LogWrite(LOG_EVENT,Ethernet_log_buffer);
								}
								
								index = index + 4;
							}
							break;
							
							case 2:
							{
								unsigned short computed_CHK , buffer_CHK, buffer_CHK_conv;

								computed_CHK = (unsigned short)checkSumAlgTable[sck->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								memcpy ( &buffer_CHK , &(inBuf[index]) , 2 );
								
								buffer_CHK_conv = ((buffer_CHK>>8) & 0x00FF) | ((buffer_CHK<<8) & 0xFF00);

								if ( computed_CHK == buffer_CHK_conv )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (Ethernet_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK_conv, computed_CHK);
									LogWrite(LOG_EVENT,Ethernet_log_buffer);
								}
								
								index = index + 2;
							}
							break;

							case 1:
							{
								unsigned char computed_CHK , buffer_CHK;

								computed_CHK = (unsigned char)checkSumAlgTable[sck->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								buffer_CHK   = inBuf[index];

								if ( computed_CHK == buffer_CHK )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (Ethernet_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK, computed_CHK);
									LogWrite(LOG_EVENT,Ethernet_log_buffer);
								}
								
								index = index + 1;
							}
							break;
					
							default:
								break;
						}
						break;
				}
			}
		}
		else
		{
			// msg_i is not the message (longer than the recevied buffer)
			res = 0;
		}

		if ( res == 1 )
		{
			// msg_i is the message
			return msg_i;
		}
	}

	// no message found starting from inBuf[0]
	return -1;
}


/*************************************************************************************/
/* IfEthManager_UpdateMsgDataOnShMem: update shared memory with values read from     */
/*                                    the received message (SMVALUE fields)          */
/*************************************************************************************/
void IfEthManager_UpdateMsgDataOnShMem ( tIfEth_RxMsg* rx_msg , unsigned char* rxdatabuf )
{
	int i=0, index=0;
	unsigned int value;

	for ( i=0 ; i<rx_msg->num_fields ; i++ )
	{
		switch ( rx_msg->FIELD[i].type )
		{
			case C_HEX:
			case C_ASCII:
			case C_CHECKSUM:
				// do nothing: constant fields are already present in buffer
				index = index + rx_msg->FIELD[i].num_bytes;
				break;

			case C_SMVALUE:
				// write field value on shared memory
				IfEthManager_CheckRxSmValue(rx_msg->FIELD[i], &(rxdatabuf[index]));
				if(!rx_msg->FIELD[i].data_type)
					IfShMem_Write ( &(rxdatabuf[index]) , rx_msg->FIELD[i].shmem_address     , rx_msg->FIELD[i].shmem_size , rx_msg->FIELD[i].shmem_wtype );    //SM_SEND
				else
					IfShMem_Write ( &(rxdatabuf[index]) , rx_msg->FIELD[i].shmem_address + 1 , rx_msg->FIELD[i].shmem_size , rx_msg->FIELD[i].shmem_wtype );    //SM_SEND

				index = index + rx_msg->FIELD[i].shmem_size;
				break;
		}
	}
}


//-------------------
//   IF MANAGEMENT
//-------------------


/*********************************************************************************/
/* IfEthManager_Thread: IF_ETHERNET manager thread                               */
/*********************************************************************************/
static int CVICALLBACK IfEthManager_Thread (void *functionData)
{
	int sck_i=0, msg_j=0, send_this_message=0, res=0, msg_idx, buf_idx, is_chk_ok;

	// timing management
	double  Eth_StartTime=0.0;
	double  Eth_CurrTime =0.0;

	int     init_res;
	int     Eth_PerformedSomeOperations;

	// socket read/write management
	int           NumReadBytes=0;
	unsigned char DataBuffer[ETH_BUFFER_SIZE];

	IfEthManager_Thread_Running = 1;

	LogWrite(LOG_EVENT, "IF_ETHERNET manager thread started" );

	// ethernet init operations
	init_res = IfEthManager_Init();

	if ( init_res < 0 )
	{
		SetIfLedStatus ( ID_IF_ETHERNET , IF_LED_ON_FAIL );
	}
	else
	{
		SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_ETHERNET, 1);
		SetIfLedStatus ( ID_IF_ETHERNET , IF_LED_ON_OK   );
	}

	// get time reference
	Eth_StartTime = Timer();

	while ( IfEthManager_Thread_Exit == 0 )
	{
		// default: no operation performed during this cycle
		Eth_PerformedSomeOperations = 0;

		//---------------------------
		// ETHERNET INPUT MANAGEMENT
		//---------------------------

		// for each socket
		for ( sck_i=0 ; sck_i<IfEthernet.NumSockets ; sck_i++ )
		{
			//...correctly initialized...
			if ( IfEthernet.SCK[sck_i].status == ETH_STATUS_OK )
			{
				// read socket data
				res = Eth_ReadData ( &(IfEthernet.SCK[sck_i]) , DataBuffer , &NumReadBytes );

				// DataBuffer shall be parsed in order to extract any configured RX message

				msg_idx   = -1;
				buf_idx   =  0;
				is_chk_ok =  0;

				// until rx buffer is not empty
				while ( buf_idx < NumReadBytes )
				{
					// search any configured RX message in DataBuffer
					msg_idx = IfEthManager_AnalyzeRxBuffer ( &(IfEthernet.SCK[sck_i]) ,
							  &(DataBuffer[buf_idx])   ,
							  (NumReadBytes - buf_idx) ,
							  &is_chk_ok               );

					if ( msg_idx < 0 )
					{
//sprintf (log_buffer,"SCK %s - Message not found (buf_idx: %d)\n", IfEthernet.SCK[sck_i].name, buf_idx);
//IfLogWrite(log_buffer);
//LogHexBuffer(&(DataBuffer[buf_idx]),1);
						if ( DataBuffer[buf_idx] >= 0x20 )
						{
							sprintf (Ethernet_log_buffer,"%03d:[%02x][%c] ", buf_idx, DataBuffer[buf_idx] , DataBuffer[buf_idx] );
						}
						else
						{
							sprintf (Ethernet_log_buffer,"%03d:[%02x] "    , buf_idx, DataBuffer[buf_idx] );
						}
						LogWrite(LOG_EVENT,Ethernet_log_buffer);

						// message not found: discard first byte and restart search from next byte
						buf_idx = buf_idx + 1;
					}
					else
					{
						// message found

						// analyze checksum (if any)
						if ( is_chk_ok == 0 )
						{
							sprintf (Ethernet_log_buffer,"SCK %s - RX Message %s with WRONG CHECKSUM (buf_idx: %d)(RX msg_idx: %d)\n",
									 IfEthernet.SCK[sck_i].name, IfEthernet.SCK[sck_i].RX_MSG[msg_idx].description, buf_idx, msg_idx);
							LogWrite(LOG_EVENT,Ethernet_log_buffer);
							LogHexBuffer(&(DataBuffer[buf_idx]),IfEthernet.SCK[sck_i].RX_MSG[msg_idx].msg_len);
							
							if ( IfEthernet.SCK[sck_i].RX_MSG[msg_idx].nackAddress != 0 )
							{
								IfShMem_Write ( &BYTE_ONE , IfEthernet.SCK[sck_i].RX_MSG[msg_idx].nackAddress , 1 , SM_SEND );	     // NACK						
							}
						}
						else
						{
							sprintf (Ethernet_log_buffer,"SCK %s - RX Message %s (buf_idx: %d)(RX msg_idx: %d)\n",
									 IfEthernet.SCK[sck_i].name, IfEthernet.SCK[sck_i].RX_MSG[msg_idx].description, buf_idx, msg_idx);
							LogWrite(LOG_EVENT,Ethernet_log_buffer);
							LogHexBuffer(&(DataBuffer[buf_idx]),IfEthernet.SCK[sck_i].RX_MSG[msg_idx].msg_len);

							// update shared memory with any SMVALUE (variable) field contents
							IfEthManager_UpdateMsgDataOnShMem ( &(IfEthernet.SCK[sck_i].RX_MSG[msg_idx]) , &DataBuffer[buf_idx] );

							// raise flag for received message
							IfShMem_Write ( &BYTE_ONE , IfEthernet.SCK[sck_i].RX_MSG[msg_idx].shmem_flag_addr , 1 , SM_SEND );
							
							if ( IfEthernet.SCK[sck_i].RX_MSG[msg_idx].ackAddress != 0 )
							{
								IfShMem_Write ( &BYTE_ONE , IfEthernet.SCK[sck_i].RX_MSG[msg_idx].ackAddress , 1 , SM_SEND );	     // ACK						
							}	
						}

						// discard bytes of the received message from DataBuffer
						buf_idx = buf_idx + IfEthernet.SCK[sck_i].RX_MSG[msg_idx].msg_len;
					}

					// a read operation has been performed during this cycle
					Eth_PerformedSomeOperations = 1;
				}
			}
		}


		//----------------------------
		// ETHERNET OUTPUT MANAGEMENT
		//----------------------------

		// for each configured socket...
		for ( sck_i=0 ; sck_i<IfEthernet.NumSockets ; sck_i++ )
		{
			//...correctly initialized...
			if ( IfEthernet.SCK[sck_i].status == ETH_STATUS_OK )
			{
				// getv current time
				Eth_CurrTime = Timer();

				// for each configured TX message of the socket
				for ( msg_j=0 ; msg_j<IfEthernet.SCK[sck_i].num_tx_messages ; msg_j++ )
				{

					// check if this message shall be transmitted
					send_this_message = IfEthManager_CheckTxCriteria ( &(IfEthernet.SCK[sck_i].TX_MSG[msg_j]) , Eth_CurrTime );

					if ( send_this_message )
					{
						// curr_buffer: update any SMVALUE (variable) field with shared memory contents
						IfEthManager_UpdateTxMsgBuffer ( &(IfEthernet.SCK[sck_i].TX_MSG[msg_j]) );

						// socket write
						res = Eth_WriteData ( &(IfEthernet.SCK[sck_i])                          ,
											  IfEthernet.SCK[sck_i].TX_MSG[msg_j].curr_buffer ,
											  IfEthernet.SCK[sck_i].TX_MSG[msg_j].msg_len     );

						// message has been transmitted ---> update last_tx_time
						IfEthernet.SCK[sck_i].TX_MSG[msg_j].last_tx_time = Eth_CurrTime;

						// reset TX flag
						IfShMem_Write ( &BYTE_ZERO , IfEthernet.SCK[sck_i].TX_MSG[msg_j].shmem_flag_addr , 1 , SM_SEND );

						// a write operation has been performed during this cycle
						Eth_PerformedSomeOperations = 1;

						sprintf(Ethernet_log_buffer,"SCK %s - TX Message %s len %d\n", IfEthernet.SCK[sck_i].name                     ,
								IfEthernet.SCK[sck_i].TX_MSG[msg_j].description,
								IfEthernet.SCK[sck_i].TX_MSG[msg_j].msg_len    );
						LogWrite(LOG_EVENT,Ethernet_log_buffer);
						LogHexBuffer(IfEthernet.SCK[sck_i].TX_MSG[msg_j].curr_buffer,
									 IfEthernet.SCK[sck_i].TX_MSG[msg_j].msg_len    );
					}
				}
			}
		}

		// perform a sleep only if during the cycle no read/write operation has been performed
		if ( Eth_PerformedSomeOperations == 0 )
		{
			Delay(0.02);
		}
	}

	// ethernet close operations
	IfEthManager_Close();

	IfEthManager_Thread_Running = 0;

	LogWrite(LOG_EVENT, "IF_ETHERNET manager thread terminated" );
	
	SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_ETHERNET, 0);

	SetIfLedStatus ( ID_IF_ETHERNET , IF_LED_OFF );

	return 0;
}


/*********************************************************************************/
/* IfEthManager_Start: start management of IF_ETHERNET interface                 */
/*********************************************************************************/
int IfEthManager_Start ( void )
{
	// only if not already started...
	if ( IfEthManager_Thread_Running == 0 )
	{
		// ...reset thread variables...
		IfEthManager_Thread_Id   = 0;
		IfEthManager_Thread_Exit = 0;

		// ...and start IF_ETHERNET manager thread
		CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          ,
										   IfEthManager_Thread                 ,
										   NULL , THREAD_PRIORITY_IDLE         ,
										   NULL , EVENT_TP_THREAD_FUNCTION_END ,
										   NULL , CmtGetCurrentThreadID()      ,
										   &IfEthManager_Thread_Id             );
	}

	return 0;
}


/*********************************************************************************/
/* IfEthManager_Stop: stop management of IF_ETHERNET interface                   */
/*********************************************************************************/
int IfEthManager_Stop ( void )
{
	IfEthManager_Thread_Exit = 1;

	// wait until task is terminated
	while ( IfEthManager_Thread_Running != 0 )
	{
		Delay(0.5);
	}

	return 0;
}
