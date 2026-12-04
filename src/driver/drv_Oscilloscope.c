//==============================================================================
//
// Title:		drv_OSC_PXI-5110.c
// Purpose:		Driver for Scope PXI-5110.
//
// Created on:	15/03/2021 at 14:54:39 by A. Muti.
// Copyright:	Interconsulting. All Rights Reserved.
//
//==============================================================================

//==============================================================================
// Include files
#include <windows.h>
#include <ansi_c.h>
#include "mng_TestProc.h"
#include "drv_Oscilloscope.h"

#ifdef ENABLE_INSTR_ALL

	#define   ENABLE_OSCILLOSCOPE                1		

#endif

//==============================================================================
// Constants

//==============================================================================
// Types

//==============================================================================
// Static global variables

//==============================================================================
// Static functions

//==============================================================================
// Global variables
char            OscNameString[20] 				= "";
char			DefaultOscDeviceNameString[50]	= "";
char            GlobTriggerSource[10]       	= "";   // last configured trigger source (ex.: "CH1")
tOscMeasureData GlobOscData[OSC_NUM_CHANNELS];      // last acquired measurement data for each available channel

SOCKET		listenSocket;
SOCKADDR_IN	Client_addr;

char OscChName[OSC_NUM_CHANNELS][4] = {									
    OSC_VAL_CH_1    // "CH1"
  , OSC_VAL_CH_2    // "CH2"
  , OSC_VAL_CH_3    // "CH3"
  , OSC_VAL_CH_4    // "CH4"
//  , OSC_VAL_REF_1   // "REF1"
//  , OSC_VAL_REF_2   // "REF2"
//  , OSC_VAL_REF_3   // "REF3"
//  , OSC_VAL_REF_4   // "REF4"
};

int getOscResponse( unsigned char *rxBuffer ){

	int				res = 0, numbytes=0;
	
	memset(rxBuffer, 0, 1024);
	while( 1 ){
		numbytes = recv(listenSocket, &rxBuffer[res], sizeof(rxBuffer), 0);
		if(numbytes <= 0){
			sprintf  ( log_buffer , "OSCILLOSCOPE ERROR: Cannot receive oscilloscope response\n" );
			LogWrite(LOG_EVENT, log_buffer );
			
			return EXECUTED_FAULT;
		}
		res += numbytes;
		if (rxBuffer[res-2] == '>' && rxBuffer[res-1] == ' ')	break;
	}
	return EXECUTED_SUCCESS;
}

/*****************************************************************************************/
/* OSC_Init: perform oscilloscope initialization and self test; return -1 Fail 0 Success */
/*****************************************************************************************/
int OSC_Init ( void )
{
	int				wsastartup, UDPbind, port, res;
	char			ip[20] = "", sport[10] = "";
	
	GetPrivateProfileString ( "OSCILLOSCOPE_SETTINGS" , "OscilloscopeIPAddress" , "192.168.1.6" , ip , sizeof(ip) , CFG_FILE_NAME ); 
	GetPrivateProfileString ( "OSCILLOSCOPE_SETTINGS" , "OscilloscopePort"      , "4000" , sport , sizeof(sport) , CFG_FILE_NAME );
	port = atoi(sport);
	
    /* Inizializzazione della libreria Socket */
    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    wsastartup = WSAStartup(wVersionRequested, &wsaData);
    if (wsastartup != NO_ERROR){
        LogWrite(LOG_EVENT,"OSCILLOSCOPE ERROR: Cannot initialize communication with Oscilloscope\n");
		return 1;
	}
    /* Creazione della Socket che si porrà in ascolto di richieste del Client*/
    listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSocket < 0){
        LogWrite(LOG_EVENT,"OSCILLOSCOPE ERROR: cannot create Socket.\n");
        WSACleanup();
		return 1;
	}
	
    Client_addr.sin_family = AF_INET;
    Client_addr.sin_addr.s_addr = inet_addr(ip);
    Client_addr.sin_port = htons((unsigned short)port);

	UDPbind = connect(listenSocket, (struct sockaddr *)&Client_addr, sizeof(Client_addr));
    if (UDPbind < 0){
        LogWrite(LOG_EVENT,"OSCILLOSCOPE ERROR: Cannot connect to Oscilloscope.\n");
    	closesocket(listenSocket);
        WSACleanup();
		return 1;
	}
	
	int timeout = 1000; // Timeout in millisecondi (5000 ms = 5 secondi)
    int iResult = setsockopt(listenSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    if (iResult == SOCKET_ERROR) {
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }
	
	unsigned char	rxBuffer[1024] = {0};
	while( recv(listenSocket, rxBuffer, sizeof(rxBuffer), 0) > 0 );
	
	return 0;
}

/*****************************************************************************************/
/* OSC_Close: close oscilloscope descriptor; return -1 Fail 0 Success                    */
/*****************************************************************************************/
void OSC_Close ( void )
{
	closesocket(listenSocket);
}

/*****************************************************************************************/
/* OSC_Config_Timebase: configure the oscilloscope timebase (record length time)         */
/*****************************************************************************************/
int OSC_Config_Timebase ( char *input_time_sec )
{
	int				res = 0;
	unsigned char	Buffer[1024] = {0};
	
	sprintf(Buffer, "horizontal:mode:scale %s\n", input_time_sec);
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Config_Timebase, cannot configurate timebase\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	unsigned char	rxBuffer[1024] = {0};
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Config_Timebase, cannot configurate timebase\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	
	return EXECUTED_SUCCESS;
}

/*****************************************************************************************/
/* OSC_Config_Channel: configure the input oscilloscope channel (CH1 ... CH4)            */
/*****************************************************************************************/
int OSC_Config_Channel ( tOscChannelConfig *CfgChannel )
{
	int		res = EXECUTED_SUCCESS;
    char	InpChStr[10] = {0};
    char	IsEnabled    = 0;
    double	DefProbeAtt  = 1.0;    
	
	unsigned char	Buffer[1024] = {0};
	
	// check input channel (CH1 ... CH4)
	if (    ( CfgChannel->Channel >= OSC_CH_FIRST )
         && ( CfgChannel->Channel <= OSC_CH_LAST  ) )
    {
    	strcpy ( InpChStr , OscChName[CfgChannel->Channel-1] );						
	}
	else
	{
		sprintf  ( log_buffer , "ERROR OSC_Config_Channel: unexpected Channel value (%d)" , CfgChannel->Channel );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
    }

    // check input enabled status
    switch ( CfgChannel->IsEnabled )
    {
    case 0:   IsEnabled = '0';   break;
	case 1:   IsEnabled = '1';    break;
	default:
		sprintf  ( log_buffer , "ERROR OSC_Config_Channel: unexpected IsEnabled value (%d)" , CfgChannel->IsEnabled );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	break;
    }	
	
	sprintf( Buffer, "display:waveview1:ch%s:state %c;:display:waveview1:ch%s:vertical:scale %s;:display:waveview1:ch%s:vertical:position %s\n", 
			 InpChStr, IsEnabled, InpChStr, CfgChannel->VerticalRangeV, InpChStr, CfgChannel->VerticalOffsetV );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Config_Channel, cannot configurate channel %s\n", InpChStr );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	unsigned char	rxBuffer[1024] = {0};
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Config_Timebase, cannot configurate timebase\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	

	return EXECUTED_SUCCESS;	
}

/*****************************************************************************************/
/* OSC_Config_Trigger: configure the oscilloscope trigger according to the input data    */
/*****************************************************************************************/
int OSC_Config_Trigger ( tOscTriggerConfig *CfgTrigger )
{
	
	int res = EXECUTED_SUCCESS;     // return value
	
	unsigned char	mode[16] = {0};
	unsigned char	slope[16] = {0};
	unsigned char	Buffer[1024] = {0};
	
	if (CfgTrigger->Slope == 'R' || CfgTrigger->Slope == 'r') strcpy(slope, "rise");
	else if (CfgTrigger->Slope == 'F' || CfgTrigger->Slope == 'f') strcpy(slope, "fall");
	else if (CfgTrigger->Slope == 'E' || CfgTrigger->Slope == 'e') strcpy(slope, "either");
	
	if (CfgTrigger->Mode == 'A' || CfgTrigger->Mode == 'a') strcpy(mode, "auto");
	else if (CfgTrigger->Mode == 'N' || CfgTrigger->Mode == 'n') strcpy(mode, "normal");
	
	sprintf( Buffer, "trigger:A:edge:source ch%u;:trigger:A:level:ch%d %lf;:trigger:A:mode %s;:trigger:A:edge:slope %s\n",
			 CfgTrigger->Source, CfgTrigger->Source, CfgTrigger->LevelV, mode, slope);
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Config_Trigger, cannot configurate trigger at channel %d\n", CfgTrigger->Source );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	unsigned char	rxBuffer[1024] = {0};
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Config_Trigger, cannot read response\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	

	return EXECUTED_SUCCESS;	
}

/*****************************************************************************************/
/* OSC_Init_Acquisition: starts acqusition (free run) on oscilloscope                    */
/*****************************************************************************************/
int OSC_Init_Acquisition ( int chId )
{
    char			InpChStr[10] = {0};
	int				res = 0;
	unsigned char	Buffer[1024] = {0};	
	
	// check input channel (CH1 ... CH4)
	if (    ( chId >= OSC_CH_FIRST )
         && ( chId <= OSC_CH_LAST  ) )
    {
    	strcpy ( InpChStr , OscChName[chId-1] );						
	}
	else
	{
		sprintf  ( log_buffer , "ERROR OSC_Config_Channel: unexpected Channel value (%d)" , chId );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
    }
	
	sprintf( Buffer, "display:select:source ch%s;:measurement:delete \"meas1\";:measurement:delete \"meas2\";:measurement:delete \"meas3\";:measurement:delete \"meas4\";:measurement:delete \"meas5\";\
					:measurement:delete \"meas6\";:measurement:delete \"meas7\";:measurement:delete \"meas8\";:measurement:delete \"meas9\";:measurement:delete \"meas10\";:measurement:delete \"meas11\"\n",  InpChStr);
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Stop_Acquisition, cannot stop acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	unsigned char	rxBuffer[1024] = {0};
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Stop_Acquisition, cannot stop acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	
	
	memset(Buffer, 0, sizeof(Buffer));
	sprintf( Buffer, "display:select:source ch%s;:acquire:state RUN;:measurement:addmeas AMPLITUDE;:measurement:addmeas FREQUENCY;:measurement:addmeas RISETIME;:measurement:addmeas FALLTIME;:measurement:addmeas MAXIMUM;\
						:measurement:addmeas MINIMUM;:measurement:addmeas PK2PK;:measurement:addmeas MEAN;:measurement:addmeas RMS;:measurement:addmeas POVERSHOOT;:measurement:addmeas NOVERSHOOT\n" , InpChStr);
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Init_Acquisition, cannot initialize acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Init_Acquisition, cannot initialize acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	

	return EXECUTED_SUCCESS;	
}

/*****************************************************************************************/
/* OSC_Stop_Acquisition: starts acqusition (free run) on oscilloscope                    */
/*****************************************************************************************/
int OSC_Stop_Acquisition ( int chId )
{
    char			InpChStr[10] = {0};
	int				res = 0;
	unsigned char	Buffer[1024] = {0};	
	
	// check input channel (CH1 ... CH4)
	if (    ( chId >= OSC_CH_FIRST )
         && ( chId <= OSC_CH_LAST  ) )
    {
    	strcpy ( InpChStr , OscChName[chId-1] );						
	}
	else
	{
		sprintf  ( log_buffer , "ERROR OSC_Config_Channel: unexpected Channel value (%d)" , chId );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
    }
	
	sprintf( Buffer, "display:select:source ch%s;:measurement:delete \"meas1\";:measurement:delete \"meas2\";:measurement:delete \"meas3\";:measurement:delete \"meas4\";:measurement:delete \"meas5\";\
					:measurement:delete \"meas6\";:measurement:delete \"meas7\";:measurement:delete \"meas8\";:measurement:delete \"meas9\";:measurement:delete \"meas10\";:measurement:delete \"meas11\"\n",  InpChStr);
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Stop_Acquisition, cannot stop acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	unsigned char	rxBuffer[1024] = {0};
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Stop_Acquisition, cannot stop acquisition\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	
	

	return EXECUTED_SUCCESS;	
}

/*****************************************************************************************/
/* OSC_Read_Acquisition: loads all measurements on data acquired by the oscilloscope     */
/*****************************************************************************************/
int OSC_Read_Acquisition ( unsigned int input_ch )
{
	int				res = EXECUTED_SUCCESS;
	unsigned char	Buffer[1024] = {0};
	unsigned char	rxBuffer[1024] = {0};
	
	// reset global struct
	memset ( &(GlobOscData[input_ch]) , 0x00 , sizeof(tOscMeasureData) );	
	
	// check Acquisition Status before Read Waveform Measurement
	sprintf( Buffer, "MEASUrement:MEAS1:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read amplitude\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer1 %s|\n", rxBuffer);
	GlobOscData[input_ch].amplitude = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS2:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read frequency\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer2 %s|\n", rxBuffer);
	GlobOscData[input_ch].freq = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS3:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read rise time\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer3 %s|\n", rxBuffer);
	GlobOscData[input_ch].rise_time = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS4:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read fall time\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer4 %s|\n", rxBuffer);
	GlobOscData[input_ch].fall_time = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS5:RESUlts:CURRentacq:MAXimum?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read maximum voltage\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer5 %s|\n", rxBuffer);
	GlobOscData[input_ch].max_voltage = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS6:RESUlts:CURRentacq:MINimum?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read minimum voltage\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer6 %s|\n", rxBuffer);
	GlobOscData[input_ch].min_voltage = strtod(rxBuffer, NULL);
	
	sprintf( Buffer, "MEASUrement:MEAS7:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read peak to peak\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer7 %s|\n", rxBuffer);
	GlobOscData[input_ch].voltage_vpp = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS8:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read avarage voltage\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer8 %s|\n", rxBuffer);
	GlobOscData[input_ch].voltage_average = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS9:RESUlts:CURRentacq:MEAN?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read voltage rms\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer9 %s|\n", rxBuffer);
	GlobOscData[input_ch].voltage_rms = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS10:RESUlts:CURRentacq:MAXimum?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read Positive overshoot\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer10 %s|\n", rxBuffer);
	GlobOscData[input_ch].positive_overshoot = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	
	sprintf( Buffer, "MEASUrement:MEAS11:RESUlts:CURRentacq:MINimum?\n" );
	res = send(listenSocket, Buffer, strlen(Buffer), 0);
	if(res < 0){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot send request\n" );
		LogWrite(LOG_EVENT, log_buffer );
		
		return EXECUTED_FAULT;
	}
	if(getOscResponse(rxBuffer) == EXECUTED_FAULT){
		sprintf  ( log_buffer , "ERROR OSC_Read_Acquisition, cannot read Negative overshoot\n" );
		LogWrite(LOG_EVENT,  log_buffer );
		
		return EXECUTED_FAULT;
	}
	printf("|Buffer11 %s|\n", rxBuffer);
	GlobOscData[input_ch].negative_overshoot = strtod(rxBuffer, NULL);
	memset(Buffer, 0, sizeof(Buffer));
	

	return EXECUTED_SUCCESS;			
}

/*****************************************************************************************/
/* OSC_Get_Measurement: return the requested data measured by oscilloscope               */
/*****************************************************************************************/
int OSC_Get_Measurement ( int MeasId , unsigned int InputCh , double *MeasValue )
{
	int res     			= EXECUTED_SUCCESS;     // return value
	
    // check input channel (CH1 ... CH4, MATH, REF1...REF4)
    if ( InputCh >= OSC_NUM_CHANNELS )
    {
		sprintf  ( log_buffer , "ERROR OSC_Get_Measurement: unexpected input channel (%d)" , InputCh );
		LogWrite(LOG_EVENT, log_buffer );
		
		res = EXECUTED_FAULT;
    }
	else
	{
		switch ( MeasId )
		{
		case OSC_MEAS_AMPLITUDE_V     :   *MeasValue = GlobOscData[InputCh].amplitude;            break;
		case OSC_MEAS_FREQ_HZ         :   *MeasValue = GlobOscData[InputCh].freq;                 break;
		case OSC_MEAS_RISE_TIME_S     :   *MeasValue = GlobOscData[InputCh].rise_time;            break;
		case OSC_MEAS_FALL_TIME_S     :   *MeasValue = GlobOscData[InputCh].fall_time;            break;
		case OSC_MEAS_VOLTAGE_MAX_V   :   *MeasValue = GlobOscData[InputCh].max_voltage;          break;
		case OSC_MEAS_VOLTAGE_MIN_V   :   *MeasValue = GlobOscData[InputCh].min_voltage;          break;
		case OSC_MEAS_VOLTAGE_AVG_V   :   *MeasValue = GlobOscData[InputCh].voltage_average;      break;
		case OSC_MEAS_VOLTAGE_RMS_V   :   *MeasValue = GlobOscData[InputCh].voltage_rms;          break;
		case OSC_MEAS_VOLTAGE_VPP_V   :   *MeasValue = GlobOscData[InputCh].voltage_vpp;          break;
		case OSC_MEAS_POS_OVERSHOOT_PC:   *MeasValue = GlobOscData[InputCh].positive_overshoot;   break;
		case OSC_MEAS_NEG_OVERSHOOT_PC:   *MeasValue = GlobOscData[InputCh].negative_overshoot;   break;
		default:
			sprintf  ( log_buffer , "ERROR OSC_Get_Measurement: unexpected measurement type (%d)" , MeasId );
			LogWrite(LOG_EVENT, log_buffer );
			
			res = EXECUTED_FAULT;
		break;
		}		
	}

	return res;			
}

