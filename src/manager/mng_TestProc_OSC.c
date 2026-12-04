#include "mng_TestProc.h"
#include "drv_Oscilloscope.h"
#include "mng_Xml.h"
#include <windows.h>
#include <utility.h>
#include <ansi_c.h>
#include <userint.h>


		//---------------------------------
		//   COMMAND CODES MANAGEMENT
		//---------------------------------


/*****************************************************************************/
/* CmdOsc_CONFIG_TIMEBASE: perform CC_OSC_CONFIG_TIMEBASE command code       */
/*****************************************************************************/
void CmdOsc_CONFIG_TIMEBASE ( tSingleTest* test , int step_i )
{
	// log step description
	sprintf  ( log_buffer , "Step %02d: config OSC timebase: [%s]\n" , (step_i+1) , test->STEP[step_i].data );
	LogWrite(LOG_EVENT, log_buffer );

	test->STEP[step_i].Result = OSC_Config_Timebase ( test->STEP[step_i].data );
}
		
		
/*****************************************************************************/
/* CmdOsc_CONFIG_CH: perform CC_OSC_CONFIG_CH command code                   */
/*****************************************************************************/
void CmdOsc_CONFIG_CH ( tSingleTest* test , int step_i )
{
	// Config Channel: [Channel=1/2][Vert Range (V)][Vert Offset (V)][Enable=1/Disable=0]
	tOscChannelConfig ChCfg;
	
	memset ( &ChCfg , 0x00 , sizeof(tOscChannelConfig) );
	
	sscanf ( test->STEP[step_i].data , "[%d][%16[^]]][%16[^]]][%d]" , &(ChCfg.Channel         ) ,
                                                                        (ChCfg.VerticalRangeV  ) ,
	                                                                    (ChCfg.VerticalOffsetV ) ,
	                                                                   &(ChCfg.IsEnabled)      );

	
	// log step description
	sprintf  ( log_buffer , "Step %02d: config OSC channel [%d]\n"
	                        "           vertical range:    [%s] Volts\n"
	                        "           vertical offset:   [%s] Volts\n"
	                        "           enabled:           [%d]\n", (step_i+1) ,
	                                                   ChCfg.Channel         ,
	                                                   ChCfg.VerticalRangeV  ,
	                                                   ChCfg.VerticalOffsetV ,
	                                                   ChCfg.IsEnabled       );
	LogWrite(LOG_EVENT, log_buffer );
	
	test->STEP[step_i].Result = OSC_Config_Channel ( &ChCfg );
}


/*****************************************************************************/
/* CmdOsc_CONFIG_TRIGGER: perform CC_OSC_CONFIG_TRIGGER command code       */
/*****************************************************************************/
void CmdOsc_CONFIG_TRIGGER ( tSingleTest* test , int step_i )
{
	// Config Trigger: [Source: Ch1=1, Ch2=2][Level (V)] 
	tOscTriggerConfig TriggerCfg; 
	float vLevel=0.0;
	
	memset ( &TriggerCfg , 0x00 , sizeof(tOscTriggerConfig) );
	
	sscanf ( test->STEP[step_i].data , "[%d][%f][%c][%c]" , &(TriggerCfg.Source) , &(vLevel) , &(TriggerCfg.Slope) , &(TriggerCfg.Mode) );
	
	TriggerCfg.LevelV = (double)(vLevel);

	// log step description
	sprintf  ( log_buffer , "Step %02d: config OSC trigger:\n"
	                        "           source channel:  [%d][%u]\n"
	                        "           level:           [%f] Volts\n"
	                        "           slope (pos,neg): [%c]\n" , (step_i+1) ,
	                                                               TriggerCfg.Source , TriggerCfg.Source ,
	                                                               TriggerCfg.LevelV ,
	                                                               TriggerCfg.Slope  );
	LogWrite(LOG_EVENT, log_buffer );

	test->STEP[step_i].Result = OSC_Config_Trigger ( &TriggerCfg );
}


	    
/*****************************************************************************/
/* CmdOsc_INIT_ACQUISITION: perform CC_OSC_INIT_ACQUISITION command code     */
/*****************************************************************************/
void CmdOsc_INIT_ACQUISITION ( tSingleTest* test , int step_i )
{
	int InputChannel = atoi(test->STEP[step_i].data);
	
	// log step description
	sprintf  ( log_buffer , "Step %02d: init OSC acquisition\n" , (step_i+1) );
	LogWrite(LOG_EVENT, log_buffer );

	test->STEP[step_i].Result = OSC_Init_Acquisition(InputChannel);
}	  

/*****************************************************************************/
/* CmdOsc_STOP_ACQUISITION: perform CC_OSC_INIT_ACQUISITION command code     */
/*****************************************************************************/
void CmdOsc_STOP_ACQUISITION ( tSingleTest* test , int step_i )
{
	int InputChannel = atoi(test->STEP[step_i].data);
	
	// log step description
	sprintf  ( log_buffer , "Step %02d: stop OSC acquisition\n" , (step_i+1) );
	LogWrite(LOG_EVENT, log_buffer );

	test->STEP[step_i].Result = OSC_Stop_Acquisition(InputChannel);
}


/*****************************************************************************/
/* CmdOsc_READ_ACQUISITION: perform CC_OSC_READ_ACQUISITION command code     */
/*****************************************************************************/
void CmdOsc_READ_ACQUISITION ( tSingleTest* test , int step_i )
{
	int InputChannel = atoi(test->STEP[step_i].data);

	// log step description
	sprintf  ( log_buffer , "Step %02d: read OSC acquisition on channel [%d]\n" ,
						        (step_i+1) , InputChannel);
	LogWrite(LOG_EVENT, log_buffer );

	test->STEP[step_i].Result = OSC_Read_Acquisition(InputChannel-1);
}


/*****************************************************************************/
/* CmdOsc_GET_MEASUREMENT: perform CC_OSC_GET_<xxx> command code             */
/*****************************************************************************/
void CmdOsc_GET_MEASUREMENT ( tSingleTest* test , int step_i , int cmd_code )
{
	int    mId       = -1;
	int    mChannel  = -1;
	char   mName[50] ="";
	char   mUnit[10] ="";
	double outValue  = 0.0;
	
	sscanf ( test->STEP[step_i].data , "[%d]" , &mChannel );

	switch ( cmd_code )
	{
	    case CC_OSC_GET_AMPLITUDE_V     :   mId=OSC_MEAS_AMPLITUDE_V;        strcpy(mName,"Amplitude"         );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_FREQ_HZ         :   mId=OSC_MEAS_FREQ_HZ;            strcpy(mName,"Frequency"         );   strcpy(mUnit,"Hz");   break;
	    case CC_OSC_GET_RISE_TIME_S     :   mId=OSC_MEAS_RISE_TIME_S;        strcpy(mName,"Rise Time"         );   strcpy(mUnit,"s" );   break;
	    case CC_OSC_GET_FALL_TIME_S     :   mId=OSC_MEAS_FALL_TIME_S;        strcpy(mName,"Fall Time"         );   strcpy(mUnit,"s" );   break;
	    case CC_OSC_GET_VOLTAGE_MAX_V   :   mId=OSC_MEAS_VOLTAGE_MAX_V;      strcpy(mName,"Max Voltage"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_VOLTAGE_MIN_V   :   mId=OSC_MEAS_VOLTAGE_MIN_V;      strcpy(mName,"Min Voltage"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_VOLTAGE_AVG_V   :   mId=OSC_MEAS_VOLTAGE_AVG_V;      strcpy(mName,"Average Voltage"   );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_VOLTAGE_RMS_V   :   mId=OSC_MEAS_VOLTAGE_RMS_V;      strcpy(mName,"Voltage RMS"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_VOLTAGE_VPP_V   :   mId=OSC_MEAS_VOLTAGE_VPP_V;      strcpy(mName,"Vpp"               );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_GET_POS_OVERSHOOT_PC:   mId=OSC_MEAS_POS_OVERSHOOT_PC;   strcpy(mName,"Positive Overshoot");   strcpy(mUnit,"%" );   break;
	    case CC_OSC_GET_NEG_OVERSHOOT_PC:   mId=OSC_MEAS_NEG_OVERSHOOT_PC;   strcpy(mName,"Negative Overshoot");   strcpy(mUnit,"%" );   break;
	}
	
	test->STEP[step_i].Result = OSC_Get_Measurement ( mId , mChannel-1 , &outValue );

	// log step description
	sprintf  ( log_buffer , "Step %02d: OSC Ch[%d] Get %s: [%f] %s\n" ,
	                        (step_i+1) , mChannel , mName , outValue , mUnit );
	LogWrite(LOG_EVENT, log_buffer );
}


/*****************************************************************************/
/* CmdOsc_CHECK_MEASUREMENT: perform CC_OSC_CHECK_<xxx> command code         */
/*****************************************************************************/
void CmdOsc_CHECK_MEASUREMENT ( tSingleTest* test , int step_i , int cmd_code )
{
	int    mId       = -1;
	int    mChannel  = -1;
	char   mName[50] = "";
	char   mUnit[10] = "";
	double outValue  = 0.0;
	float  TmpMin=0.0, TmpMax=0.0; 
	float  RngMin=0.0, RngMax=0.0;	
	
	sscanf ( test->STEP[step_i].data , "[%c][%f][%f]" , &mChannel , &TmpMin , &TmpMax );
	RngMin = (double)(TmpMin);
	RngMax = (double)(TmpMax);
	
	switch ( cmd_code )
	{
	    case CC_OSC_CHECK_AMPLITUDE_V     :   mId=OSC_MEAS_AMPLITUDE_V;        strcpy(mName,"Amplitude"         );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_FREQ_HZ         :   mId=OSC_MEAS_FREQ_HZ;            strcpy(mName,"Frequency"         );   strcpy(mUnit,"Hz");   break;
	    case CC_OSC_CHECK_RISE_TIME_S     :   mId=OSC_MEAS_RISE_TIME_S;        strcpy(mName,"Rise Time"         );   strcpy(mUnit,"s" );   break;
	    case CC_OSC_CHECK_FALL_TIME_S     :   mId=OSC_MEAS_FALL_TIME_S;        strcpy(mName,"Fall Time"         );   strcpy(mUnit,"s" );   break;
	    case CC_OSC_CHECK_VOLTAGE_MAX_V   :   mId=OSC_MEAS_VOLTAGE_MAX_V;      strcpy(mName,"Max Voltage"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_VOLTAGE_MIN_V   :   mId=OSC_MEAS_VOLTAGE_MIN_V;      strcpy(mName,"Min Voltage"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_VOLTAGE_AVG_V   :   mId=OSC_MEAS_VOLTAGE_AVG_V;      strcpy(mName,"Average Voltage"   );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_VOLTAGE_RMS_V   :   mId=OSC_MEAS_VOLTAGE_RMS_V;      strcpy(mName,"Voltage RMS"       );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_VOLTAGE_VPP_V   :   mId=OSC_MEAS_VOLTAGE_VPP_V;      strcpy(mName,"Vpp"               );   strcpy(mUnit,"V" );   break;
	    case CC_OSC_CHECK_POS_OVERSHOOT_PC:   mId=OSC_MEAS_POS_OVERSHOOT_PC;   strcpy(mName,"Positive Overshoot");   strcpy(mUnit,"%" );   break;
	    case CC_OSC_CHECK_NEG_OVERSHOOT_PC:   mId=OSC_MEAS_NEG_OVERSHOOT_PC;   strcpy(mName,"Negative Overshoot");   strcpy(mUnit,"%" );   break;
	}
	
	test->STEP[step_i].Result = OSC_Get_Measurement ( mId , mChannel-1 , &outValue );
	
	if ( test->STEP[step_i].Result == EXECUTED_SUCCESS )
	{
		if ( ( outValue < RngMin ) || ( outValue > RngMax ) ) 
		{
			// log step description
			sprintf  ( log_buffer , "Step %02d: OSC Ch[%d] Check %s: [%f] %s\n"
	        	                    "           out of range [%f , %f]\n" ,
	            	                (step_i+1) , mChannel , mName , outValue , mUnit , RngMax , RngMin );			
			test->STEP[step_i].Result == EXECUTED_FAULT;
		}
		else
		{
			// log step description
			sprintf  ( log_buffer , "Step %02d: OSC Ch[%d] Check %s: [%f] %s\n"
	        	                    "           in range [%f , %f]\n" ,
	            	                (step_i+1) , mChannel , mName , outValue , mUnit , RngMax , RngMin );			
		}
	}
	else
	{
		sprintf  ( log_buffer , "Step %02d: OSC Ch[%d] Check %s: [%f] %s\n"
				   	            "           get measurement error [%f , %f]\n" ,
	            	                (step_i+1) , mChannel , mName , outValue , mUnit , RngMax , RngMin );	
		test->STEP[step_i].Result == EXECUTED_FAULT;
	}
	
	LogWrite(LOG_EVENT, log_buffer );
}

