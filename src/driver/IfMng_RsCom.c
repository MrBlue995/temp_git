#include "GUI.h"
#include "mng_Xml.h"
#include "IfMng_RsCom.h"
#include "IfDrv_RsCom.h"
#include "drv_SharedMemory.h"
#include "Data_Manager.h"

#include <userint.h>
#include <utility.h>

#define     TABLE_RSCOM_NUM_ROWS              32
#define     TABLE_RSCOM_NUM_COLUMNS            3

int IfRsComManager_Thread_Id      = 0;
int IfRsComManager_Thread_Running = 0;
int IfRsComManager_Thread_Exit    = 0;


extern const char cRsParityStr  [5][MAX_SIZE_FIELD];
extern const char cRsDataBitsStr[4][MAX_SIZE_FIELD];
extern const char cRsStopBitsStr[2][MAX_SIZE_FIELD];						


	//------------------
	//   INIT / CLOSE
	//------------------

/*********************************************************************************/
/* TableRscomCallback: manage the TeraTerm emulator opening for selected COM     */
/*********************************************************************************/
int CVICALLBACK TableRscomCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_LEFT_DOUBLE_CLICK:
		{
			// open terminal emulator only if RSCOM interface are NOT started
			if ( IfRsComManager_Thread_Running == 0 )
			{
				int   i;
				Point cell;

				GetActiveTableCell ( panel , control , &cell );

				for ( i=0 ; i<IfRsCom.NumComPorts ; i++ )
				{
					if ( IfRsCom.COM[i].table_row == cell.y  )
					{
						if ( strcmp("",IfRsCom.COM[i].term_file) )
						{
							int  appHandle=0;
							char cmd_string[200]="";

							sprintf ( cmd_string , ".\\teraterm\\ttermpro.exe /F=%s" , IfRsCom.COM[i].term_file );

							// open configured (XML) TeraTerm .ini file
							LaunchExecutableEx ( cmd_string , LE_SHOWNORMAL , &appHandle );

							// display first row
							SetCtrlAttribute ( panel , control , ATTR_CTRL_MODE , VAL_INDICATOR );
							SetCtrlAttribute ( panel , control , ATTR_CTRL_MODE , VAL_HOT       );
						}
						else
						{
							MessagePopup ( "RSCOM Table" ,
										   "The terminal emulator is not configured for this COM port" );
						}
					}
				}
			}
			else
			{
				MessagePopup ( "RSCOM Table" ,
							   "Deselect the RSCOM checkbox in order to launch the terminal emulator" );
			}
		}
		break;
	}

	return 0;
}


/*********************************************************************************/
/* IfRsComManager_InitGUI: initialize GUI sections related to RSCOM interface    */
/*********************************************************************************/
void IfRsComManager_InitGUI ( void )
{
	/*
	int  i, p=mainHandle, tbl=PNL_MAIN_TABLE_RSCOM;
	char com_string[500]="";
	
	// reset table
	FillTableCellRange         ( p , tbl , MakeRect (1,1,TABLE_RSCOM_NUM_ROWS,TABLE_RSCOM_NUM_COLUMNS) , "---" );
    SetTableCellRangeAttribute ( p , tbl , MakeRect (1,1,TABLE_RSCOM_NUM_ROWS,TABLE_RSCOM_NUM_COLUMNS) , ATTR_CELL_JUSTIFY , VAL_CENTER_LEFT_JUSTIFIED );

	// fill only rows related to configured COM ports
	for ( i=0 ; i<IfRsCom.NumComPorts ; i++ )
	{
		// reset string
		memset ( com_string , 0x00 , sizeof(com_string) );
		
		sprintf ( com_string , "[%d,%s,%s,%s]   %s" ,                IfRsCom.COM[i].rate        ,
                                                        cRsParityStr[IfRsCom.COM[i].parity   ]  ,
                                                      cRsDataBitsStr[IfRsCom.COM[i].data_bits]  ,
                                                      cRsStopBitsStr[IfRsCom.COM[i].stop_bits]  ,
                                                                     IfRsCom.COM[i].description );

		SetTableCellVal ( p , tbl , MakePoint(1,(i+1)) , IfRsCom.COM[i].name );	
		SetTableCellVal ( p , tbl , MakePoint(2,(i+1)) , com_string          );
		
		// store the table row associated to the COM port
		IfRsCom.COM[i].table_row = i+1;
	}
	
	// display first row
	SetActiveTableCell  ( p , tbl , MakePoint(1,1) );
	*/
}


/*********************************************************************************/
/* IfRsComManager_Init: open all configured COM ports                            */
/*********************************************************************************/
int IfRsComManager_Init ( void )
{	
	int i=0, j=0, init_res, glob_res, p=mainHandle;
 	// tbl=PNL_MAIN_TABLE_RSCOM;	
	
	glob_res = RSCOM_STATUS_OK;	
	
	for ( i=0 ; i<IfRsCom.NumComPorts ; i++ )
	{		
		init_res = RsCom_Init ( IfRsCom.COM[i].number        ,		// "COM1" ---> 1
								IfRsCom.COM[i].rate          ,		// 9600
								IfRsCom.COM[i].parity        , 		// C_PARITY_NONE
								IfRsCom.COM[i].data_bits     ,  	// C_DATA_BITS_8 
								IfRsCom.COM[i].stop_bits     ,		// C_STOP_BITS_1 
								IfRsCom.COM[i].handshake     ,		// C_HSHK_OFF
								IfRsCom.COM[i].rx_timeout_ms );		// 10500		
		
		if ( init_res != RSCOM_DRV_OK )
		{
			// RSCOM_DRV_ERROR
			
			IfRsCom.COM[i].status = RSCOM_STATUS_FAULT;
			
			// SetTableCellAttribute ( p , tbl , MakePoint(3,(i+1)) , ATTR_TEXT_COLOR , VAL_RED   );	
			// SetTableCellVal       ( p , tbl , MakePoint(3,(i+1)) , "FAIL" );	

			sprintf  ( RsCom_log_buffer , "IfRsComManager_Init: RsCom %02d FAULT" , IfRsCom.COM[i].number );
				LogWrite(LOG_EVENT, RsCom_log_buffer );
			
			glob_res = RSCOM_STATUS_FAULT;
		}
		else
		{
			// RSCOM_DRV_OK			
			IfRsCom.COM[i].status = RSCOM_STATUS_OK;

			// SetTableCellAttribute ( p , tbl , MakePoint(3,(i+1)) , ATTR_TEXT_COLOR , VAL_GREEN );
			// SetTableCellVal ( p , tbl , MakePoint(3,(i+1)) , "OK" );	

			sprintf  ( RsCom_log_buffer , "IfRsComManager_Init: RsCom %02d OK"    , IfRsCom.COM[i].number );
				LogWrite(LOG_EVENT, RsCom_log_buffer );
		}
	}	
	
	// shared memory: reset all flag bytes for async TX messages and for RX messages
	for ( i=0 ; i<IfRsCom.NumComPorts ; i++ )
	{
		// flags for TX messages
		for ( j=0 ; j<IfRsCom.COM[i].num_tx_messages ; j++ )
		{
			IfShMem_Write ( &BYTE_ZERO , IfRsCom.COM[i].TX_MSG[j].shmem_flag_addr , 1 , SM_SEND );
		}

		// flags for RX messages
		for ( j=0 ; j<IfRsCom.COM[i].num_rx_messages ; j++ )
		{
			IfShMem_Write ( &BYTE_ZERO , IfRsCom.COM[i].RX_MSG[j].shmem_flag_addr , 1 , SM_SEND );
		}
	}	
	
	return glob_res;	
}


/*********************************************************************************/
/* IfRsComManager_Close: close all configured COM ports                          */
/*********************************************************************************/
int IfRsComManager_Close ( void )
{	
	int i=0;
	
	for ( i=0 ; i<IfRsCom.NumComPorts ; i++ )
	{
		RsCom_Close ( IfRsCom.COM[i].number );
	}	
	
	return 0;	
}


	//----------------
	//   MESSAGE TX
	//----------------


/*************************************************************************************/
/* IfRsComManager_CheckTxCriteria: returns 1 if input message shall be transmitted,  */
/*                                         0 otherwise                               */
/*************************************************************************************/
int IfRsComManager_CheckTxCriteria ( tIfRsCom_TxMsg* tx_msg , double currTimeSec )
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

unsigned char	*IfRsComManager_convertValue(unsigned char *value, unsigned int converted, unsigned int toConvert, unsigned int shmem_size){
	unsigned char		*ret;
	char				iValue8  = 0;
	short int			iValue16 = 0;
	int					iValue32 = 0;
	unsigned char		uValue8  = 0;
	unsigned short int	uValue16 = 0;
	unsigned int		uValue32 = 0;
	float				fValue = 0.0;
	double				dValue = 0.0;
	
	
	ret = calloc(shmem_size, 1);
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
			else if (toConvert == type_uint8)
				uValue16 = (unsigned short int) (*((unsigned char*) value));
			else if (toConvert == type_uint16)
				uValue16 = (unsigned short int) (*((unsigned short int*) value));
			else if (toConvert == type_uint32)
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

int	ifRsComManager_TxValidityCheck(unsigned int shMemType, tIfRsCom_TxMsgField FIELD){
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

void	IfRsComManager_CheckRxSmValue(tIfRsCom_RxMsgField FIELD, unsigned char *curr_buffer){
	unsigned char	*value;
	unsigned char	iValue8 = 0;
	unsigned int	uValue = 0;
	int				iValue32 = 0;
	short int		iValue16 = 0;
	float			fValue = 0.0;
	double			dValue = 0.0;
	unsigned int	shMemType = 0;
	
	if( FIELD.data_type > 0 )
		IfShMem_Read((unsigned char*)&shMemType, FIELD.shmem_address, 1);
		
	value = calloc(FIELD.shmem_size, 1);
	memcpy(value, curr_buffer, FIELD.shmem_size);
	if (shMemType >= 2 && shMemType <= 10)
		value = IfRsComManager_convertValue(value, shMemType, FIELD.data_type, FIELD.shmem_size);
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

void	IfRsComManager_CheckTxSmValue(tIfRsCom_TxMsgField FIELD, unsigned char *curr_buffer){
	unsigned char	*value;
	unsigned char	iValue8 = 0;
	unsigned int	uValue = 0;
	int				iValue32 = 0;
	short int		iValue16 = 0;
	float			fValue = 0.0;
	double			dValue = 0.0;
	unsigned int	shMemType = 0;
	
	if( FIELD.data_type > 0 )
		IfShMem_Read((unsigned char*)&shMemType, FIELD.shmem_address, 1);
	
	if (ifRsComManager_TxValidityCheck(shMemType, FIELD)){
		sprintf(RsCom_log_buffer, "\n****ERROR: signal at address 0x%X size does not match with its type****\n", FIELD.shmem_address);
			LogWrite(LOG_EVENT,RsCom_log_buffer);
		IfRsComManager_Thread_Exit = 1;
		return ;
	}
	value = calloc(FIELD.shmem_size, 1);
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
			if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
					(FIELD.minRangeValue != FIELD.maxRangeValue) && 
					(fValue < FIELD.minRangeValue || fValue > FIELD.maxRangeValue)){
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
			return ;
	}
	value = IfRsComManager_convertValue(value, FIELD.data_type, shMemType, FIELD.shmem_size);
	memcpy(curr_buffer, value, FIELD.shmem_size);
	free(value);
}

/*************************************************************************************/
/* IfRsComManager_UpdateTxMsgBuffer: update current message buffer with values read  */
/*             from the shared memory (SMVALUE fields) or computed (CHECKSUM fields) */
/*************************************************************************************/
void IfRsComManager_UpdateTxMsgBuffer ( tIfRsCom_TxMsg* tx_msg )
{	
	int i=0, index=0;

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
				if ( !tx_msg->FIELD[i].data_type )
					IfShMem_Read(&tx_msg->curr_buffer[index], tx_msg->FIELD[i].shmem_address, tx_msg->FIELD[i].shmem_size);
				else{
					IfShMem_Read(&tx_msg->curr_buffer[index], tx_msg->FIELD[i].shmem_address + 1, tx_msg->FIELD[i].shmem_size);
					IfRsComManager_CheckTxSmValue(tx_msg->FIELD[i], &tx_msg->curr_buffer[index]);
				}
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
			break;
		}
	}
}


	//----------------
	//   MESSAGE RX
	//----------------


/*************************************************************************************/
/* IfRsComManager_AnalyzeRxBuffer: search any configured RX message in input buffer; */
/*         if found returns msg index, -1 otherwise; if a checksum field is present, */
/*         isChecksumOk is assigned to 0/1 if the checksum is wrong/correct			 */
/*************************************************************************************/
int IfRsComManager_AnalyzeRxBuffer ( tIfRsCom_Port* com , unsigned char* inBuf , unsigned int inBufLen , int* isChecksumOk )
{
	int msg_i=0, field_j=0, index=0, res=0;
	unsigned int value;

	// for each configured RX message of the COM port
	for ( msg_i=0 ; msg_i<com->num_rx_messages ; msg_i++ )
	{

		// default: msg_i is the one, checksum is ok
		res           = 1;
		*isChecksumOk = 1;

		// if inBuf is long enough to contain this message
		if ( com->RX_MSG[msg_i].msg_len <= inBufLen )
		{
			index = 0;

			// analyze all message fields
			for ( field_j=0 ; field_j<com->RX_MSG[msg_i].num_fields ; field_j++ )
			{
				switch ( com->RX_MSG[msg_i].FIELD[field_j].type )
				{
					case C_HEX:
					case C_ASCII:
						// check contents
						if ( memcmp ( &(inBuf[index])                             ,
									  com->RX_MSG[msg_i].FIELD[field_j].data      ,
									  com->RX_MSG[msg_i].FIELD[field_j].num_bytes ) != 0 )
						{
							// different: msg_i is not the message
							res = 0;

							// force exit (stop analyzing this message)
							field_j = com->RX_MSG[msg_i].num_fields;
						}
						else
						{
							index = index + com->RX_MSG[msg_i].FIELD[field_j].num_bytes;
						}
					break;

					case C_SMVALUE:
						// only increment index: bytes for SMVALUE fields are not used for check
						index = index + com->RX_MSG[msg_i].FIELD[field_j].shmem_size;
					break;

					case C_CHECKSUM:
						// check the checksum according to the specified algorithm
						switch ( com->RX_MSG[msg_i].FIELD[field_j].num_bytes )
						{
							case 4:
							{
								unsigned int computed_CHK , buffer_CHK, buffer_CHK_conv;

								computed_CHK = (unsigned int)checkSumAlgTable[com->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								memcpy ( &buffer_CHK , &(inBuf[index]) , 4 );
								
								buffer_CHK_conv = ((buffer_CHK >> 24) & 0x000000FF) | ((buffer_CHK >> 8) & 0x0000FF00) | ((buffer_CHK << 8) & 0x00FF0000) | ((buffer_CHK << 24) & 0xFF000000);

								if ( computed_CHK == buffer_CHK_conv )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (RsCom_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK_conv, computed_CHK);
										LogWrite(LOG_EVENT,RsCom_log_buffer);
								}
								
								index = index + 4;
							}
							break;
							
							case 2:
							{
								unsigned short computed_CHK , buffer_CHK, buffer_CHK_conv;

								computed_CHK = (unsigned short)checkSumAlgTable[com->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								memcpy ( &buffer_CHK , &(inBuf[index]) , 2 );
								
								buffer_CHK_conv = ((buffer_CHK>>8) & 0x00FF) | ((buffer_CHK<<8) & 0xFF00);

								if ( computed_CHK == buffer_CHK_conv )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (RsCom_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK_conv, computed_CHK);
										LogWrite(LOG_EVENT,RsCom_log_buffer);
								}
								
								index = index + 2;
							}
							break;

							case 1:
							{
								unsigned char computed_CHK , buffer_CHK;

								computed_CHK = (unsigned char)checkSumAlgTable[com->RX_MSG[msg_i].FIELD[field_j].chk_algo]( inBuf , index );
								buffer_CHK   = inBuf[index];

								if ( computed_CHK == buffer_CHK )
								{
									*isChecksumOk = 1;
								}
								else
								{
									*isChecksumOk = 0;
									sprintf (RsCom_log_buffer,"Wrong checksum; received: 0x%x computed: 0x%x", buffer_CHK, computed_CHK);
										LogWrite(LOG_EVENT,RsCom_log_buffer);
								}
								
								index = index + 1;
							}
							break;
					
							default:
								res = 0;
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
/* IfRsComManager_UpdateMsgDataOnShMem: update shared memory with values read from   */
/*                                      the received message (SMVALUE fields)        */
/*************************************************************************************/
void IfRsComManager_UpdateMsgDataOnShMem ( tIfRsCom_RxMsg* rx_msg , unsigned char* rxdatabuf )
{	
	int i=0, index=0;

	for ( i=0 ; i<rx_msg->num_fields ; i++ )
	{
		switch ( rx_msg->FIELD[i].type )
		{
			case C_HEX:
			case C_ASCII:
			case C_CHECKSUM:
				// do nothing: constant and CHECKSUM fields are not copied to the shared memory
				index = index + rx_msg->FIELD[i].num_bytes;
			break;

			case C_SMVALUE:
				// write field value on shared memoryif ( !tx_msg->FIELD[i].data_type )
				if ( !rx_msg->FIELD[i].data_type )
					IfShMem_Write ( &(rxdatabuf[index]) , rx_msg->FIELD[i].shmem_address , rx_msg->FIELD[i].shmem_size , rx_msg->FIELD[i].shmem_wtype );
				else{
					IfRsComManager_CheckRxSmValue(rx_msg->FIELD[i], &(rxdatabuf[index]));
					IfShMem_Write ( &(rxdatabuf[index]) , rx_msg->FIELD[i].shmem_address + 1 , rx_msg->FIELD[i].shmem_size , rx_msg->FIELD[i].shmem_wtype );
				}
				index = index + rx_msg->FIELD[i].shmem_size;\
			break;
		}
	}
}


	//-------------------
	//   IF MANAGEMENT
	//-------------------


/*********************************************************************************/
/* IfRsComManager_Thread: IF_RSCOM manager thread                                */
/*********************************************************************************/
static int CVICALLBACK IfRsComManager_Thread (void *functionData)
{	
	int i, com_i=0, msg_j=0, send_this_message=0, res=0, msg_idx, buf_idx, is_chk_ok;
	
	//invio messaggi configurazione alla prima ricezione ACK del polling
	BOOL bFirstTime = FALSE;					//TRUE;    //_AM_            TODO
	
	BOOL bContinue = FALSE;
	
	// timing management
	double  RsCom_StartTime=0.0;
	double  RsCom_CurrTime =0.0;
	
	int     init_res;
	int     RsCom_PerformedSomeOperations;

	// COM read/write management
	int           NumReadBytes=0;
	unsigned char DataBuffer[RSCOM_INPUT_QUEUE_SIZE] = {0};	
		                                                                          
	IfRsComManager_Thread_Running = 1;
  	
  		LogWrite(LOG_EVENT, "IF_RSCOM manager thread started" );
  	
	// COM init operations
	init_res = IfRsComManager_Init();	
	
	if ( init_res < 0 )
	{
		SetIfLedStatus ( ID_IF_RS_COM , IF_LED_ON_FAIL );
	}
	else
	{
		SetIfLedStatus ( ID_IF_RS_COM , IF_LED_ON_OK   );
	}
		
	// get time reference
	RsCom_StartTime = Timer();

  	while ( IfRsComManager_Thread_Exit == 0 )
  	{	
  		// default: no operation performed during this cycle
  		RsCom_PerformedSomeOperations = 0;
	
  		//----------------------------
  		// RSCOM INPUT MANAGEMENT (RX)
  		//----------------------------
	
  		// for each COM port...
		for ( com_i=0 ; com_i<IfRsCom.NumComPorts ; com_i++ )
		{
  			//...correctly initialized...
  			if ( IfRsCom.COM[com_i].status == RSCOM_STATUS_OK )
  			{	  			
	  			// read com data
	  			res = RsCom_ReadData ( IfRsCom.COM[com_i].number , DataBuffer , &NumReadBytes );
		
	  			// DataBuffer shall be parsed in order to extract any configured RX message			
	  			msg_idx   = -1;
	  			buf_idx   =  0;
	  			is_chk_ok =  0;
		
	  			// until rx buffer is not empty
	  			while ( buf_idx < NumReadBytes )
				{		
					//------------------------------------------------------------------2022-05-11--------
					//Gestione MultiDID ---> gestione futura
					//analisi Header + CRC
					//ciclo estrapolando i dati dei singoli DID 
					//IfRsComManager_AnalyzeRxBuffer deve essere modificato per gestire i singoli msg DID.
					//nella definizione dei messaggi eliminare header e CRC
					//-----------------------------------------------------------------------------------
					
					
					// search any configured RX message in DataBuffer
					msg_idx = IfRsComManager_AnalyzeRxBuffer ( &(IfRsCom.COM[com_i])    ,
					                                           &(DataBuffer[buf_idx])   ,
					                                           (NumReadBytes - buf_idx) ,
					                                           &is_chk_ok               );

					if ( msg_idx < 0 )
					{
						//--------------------------------------------------------------------------------------------------------
						if (buf_idx == 0)
						{
							sprintf (RsCom_log_buffer,"COM%02d - Message not found (NumReadBytes: %d)", IfRsCom.COM[com_i].number, NumReadBytes);
								LogWrite(LOG_EVENT,RsCom_log_buffer);
						}
						//sprintf (RsCom_log_buffer,"COM%02d - Message not found (buf_idx: %d)", IfRsCom.COM[com_i].number, buf_idx);
						//LogWrite(RsCom_log_buffer);
						//LogHexBuffer(&(DataBuffer[buf_idx]),1);
						if ( DataBuffer[buf_idx] >= 0x20 )
						{
							sprintf (RsCom_log_buffer,"%03d:[%02x][%c] ", buf_idx, DataBuffer[buf_idx] , DataBuffer[buf_idx] );
						}
						else
						{
							sprintf (RsCom_log_buffer,"%03d:[%02x] "    , buf_idx, DataBuffer[buf_idx] );
						}
							LogWrite(LOG_EVENT,RsCom_log_buffer);
						//--------------------------------------------------------------------------------------------------------

						// message not found: discard first byte and restart search from next byte
						buf_idx = buf_idx + 1;
					}
					else
					{
						// message found
  			
						// analyze checksum (if any)
						if ( is_chk_ok == 0 )
						{
							//--------------------------------------------------------------------------------------------------------
							sprintf (RsCom_log_buffer,"COM%02d - RX Message %s with WRONG CHECKSUM (buf_idx: %d)(RX msg_idx: %d)\n",
																		IfRsCom.COM[com_i].number, IfRsCom.COM[com_i].RX_MSG[msg_idx].description, buf_idx, msg_idx);
								LogWrite(LOG_EVENT,RsCom_log_buffer);
							LogHexBuffer(&(DataBuffer[buf_idx]),IfRsCom.COM[com_i].RX_MSG[msg_idx].msg_len);
							if ( IfRsCom.COM[com_i].RX_MSG[msg_idx].nackAddress != 0 )
							{
								IfShMem_Write ( &BYTE_ONE , IfRsCom.COM[com_i].RX_MSG[msg_idx].nackAddress , 1 , SM_SEND );	     // NACK						
							}
						}
						else
						{
							sprintf (RsCom_log_buffer,"COM%02d - RX Message %s (buf_idx: %d)(RX msg_idx: %d)",
																		IfRsCom.COM[com_i].number, IfRsCom.COM[com_i].RX_MSG[msg_idx].description, buf_idx, msg_idx);
								LogWrite(LOG_EVENT,RsCom_log_buffer);
							LogHexBuffer(&(DataBuffer[buf_idx]),IfRsCom.COM[com_i].RX_MSG[msg_idx].msg_len);
							//--------------------------------------------------------------------------------------------------------
						
				  			// update shared memory with any SMVALUE (variable) field contents
				  			IfRsComManager_UpdateMsgDataOnShMem ( &(IfRsCom.COM[com_i].RX_MSG[msg_idx]) , &(DataBuffer[buf_idx]) );
		
							// raise flag for received message
							IfShMem_Write ( &BYTE_ONE , IfRsCom.COM[com_i].RX_MSG[msg_idx].shmem_flag_addr , 1 , SM_SEND );   //_AM_
							
							if ( IfRsCom.COM[com_i].RX_MSG[msg_idx].ackAddress != 0 )
							{
								IfShMem_Write ( &BYTE_ONE , IfRsCom.COM[com_i].RX_MSG[msg_idx].ackAddress , 1 , SM_SEND );	     // ACK						
							}		
						}
						
	  					// discard bytes of the received message from DataBuffer
						buf_idx = buf_idx + IfRsCom.COM[com_i].RX_MSG[msg_idx].msg_len;
					}
				
					// a read operation has been performed during this cycle
					RsCom_PerformedSomeOperations = 1;
				}
			}
		}  			

  		//-----------------------------
  		// RSCOM OUTPUT MANAGEMENT (TX)
  		//-----------------------------
		
  		// for each configured COM port...
		for ( com_i=0 ; com_i<IfRsCom.NumComPorts ; com_i++ )
		{
  			//...correctly initialized...
  			if ( IfRsCom.COM[com_i].status == RSCOM_STATUS_OK )
  			{
		  		// get current time
				RsCom_CurrTime = Timer();
	
	  			// for each configured TX message of the COM port
				for ( msg_j=0 ; msg_j<IfRsCom.COM[com_i].num_tx_messages ; msg_j++ )
				{	
	  				// check if this message shall be transmitted
	  				send_this_message = IfRsComManager_CheckTxCriteria ( &(IfRsCom.COM[com_i].TX_MSG[msg_j]) , RsCom_CurrTime );
					
	  				if ( send_this_message )
	  				{
			  			// curr_buffer: update any SMVALUE and CHECKSUM (variable) field with shared memory contents
			  			IfRsComManager_UpdateTxMsgBuffer ( &(IfRsCom.COM[com_i].TX_MSG[msg_j]) );
		
			  			// COM write
			  			res = RsCom_WriteData ( IfRsCom.COM[com_i].number                    ,
			  			                        IfRsCom.COM[com_i].TX_MSG[msg_j].curr_buffer ,
			  			                        IfRsCom.COM[com_i].TX_MSG[msg_j].msg_len     );

			  			// message has been transmitted ---> update last_tx_time
			  			IfRsCom.COM[com_i].TX_MSG[msg_j].last_tx_time = RsCom_CurrTime;
	  			
						// reset TX flag
			  			IfShMem_Write ( &BYTE_ZERO , IfRsCom.COM[com_i].TX_MSG[msg_j].shmem_flag_addr , 1 , SM_SEND );
				
						// a write operation has been performed during this cycle
						RsCom_PerformedSomeOperations = 1;
					
						//----------------------------------------------------------------------------------------
						sprintf(RsCom_log_buffer,"COM%02d - TX Message %s len %d", IfRsCom.COM[com_i].number                   ,
                                                       						   IfRsCom.COM[com_i].TX_MSG[msg_j].description,
                                                       						   IfRsCom.COM[com_i].TX_MSG[msg_j].msg_len    );
							LogWrite(LOG_EVENT,RsCom_log_buffer);
						LogHexBuffer(IfRsCom.COM[com_i].TX_MSG[msg_j].curr_buffer,
             																   IfRsCom.COM[com_i].TX_MSG[msg_j].msg_len    );
						//----------------------------------------------------------------------------------------						
						
						if ( bContinue != TRUE)
						{
							/* ATTENTION !!! for convension the TX PERIODIC messaggeis always the last of array */		//_AM_
							// never send periodic messagges (polling) if send other messagge before                  	//_AM_
							msg_j = IfRsCom.COM[com_i].num_tx_messages;    		//_AM_ exit from for scanning messagge for this com
						}
						else
						{
							if (msg_j == (IfRsCom.COM[com_i].num_tx_messages - 2))
							{
								msg_j = IfRsCom.COM[com_i].num_tx_messages;		//_AM_ exit from for scanning messagge for this com
								bContinue = FALSE;								// Reset flag finish send messagge configuration
							}
							else
							{
								Delay(0.1);	
							}
						}
						send_this_message = 0;
					}  			
				}
			}
  		}
		
		// perform a sleep only if during the cycle no read/write operation has been performed
		if ( RsCom_PerformedSomeOperations == 0 )
		{
			Delay(0.02);						//ex 0.5 _AM_
		}
  	}
  	
	// COM close operations
	IfRsComManager_Close();  	
  	
  	IfRsComManager_Thread_Running = 0;

  		LogWrite(LOG_EVENT, "IF_RSCOM manager thread terminated" );
	
  	SetIfLedStatus ( ID_IF_RS_COM , IF_LED_OFF );
	
	return 0;	
}


/*********************************************************************************/
/* IfRsComManager_Start: start management of IF_RSCOM interface                  */
/*********************************************************************************/
int IfRsComManager_Start ( void )
{	
	// only if not already started...
	if ( IfRsComManager_Thread_Running == 0 )
	{		
		// ...reset thread variables...
		IfRsComManager_Thread_Id   = 0;
		IfRsComManager_Thread_Exit = 0;
		
		// ...and start IF_DISCRETE_IO manager thread
		CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
		                                   IfRsComManager_Thread               ,
		                               	   NULL , THREAD_PRIORITY_IDLE         ,
		                               	   NULL , EVENT_TP_THREAD_FUNCTION_END ,
		                               	   NULL , CmtGetCurrentThreadID()      ,
		                                   &IfRsComManager_Thread_Id           );
	}	
	
	return 0;	
}


/*********************************************************************************/
/* IfRsComManager_Stop: stop management of IF_RSCOM interface                    */
/*********************************************************************************/
int IfRsComManager_Stop ( void )
{  	
  	IfRsComManager_Thread_Exit = 1;  	
  	
  	// wait until task is terminated
  	while ( IfRsComManager_Thread_Running != 0 )
  	{
  		Delay(0.5);
  	}
	
	return 0;	
}
