#include "GUI.h"
#include "mng_TestProc.h"
#include "mng_Xml.h"
#include <windows.h>
#include <utility.h>
#include <ansi_c.h>
#include <userint.h>
#include <time.h>
#include <stdio.h>
#include "IfDrv_Excalibur1553.h"
#include "drv_SerialToSpi.h"

// port tags
#define	  TAG_PORT_EXCALIBUR                "EXCALIBUR"
#define	  TAG_PORT_SHMEM                    "SHMEM"
#define	  TAG_PORT_PSU                      "PSU"
#define	  TAG_PORT_OSC                      "OSC"
#define	  TAG_PORT_GUI                      "GUI"
#define	  TAG_PORT_MATRIX                   "MATRIX"
#define	  TAG_PORT_RELAY                    "RELAY"
//#define	  TAG_PORT_STC                      "STC"							//_AM_
#define   TAG_PORT_SWI                      "SWI"								//_AM_
#define   TAG_PORT_DMM                      "DMM"								//_AM_
#define   TAG_PORT_SIG                      "SIG"								//_AM_
#define   TAG_PORT_REP						"REP"								//_AM_ new

// command tags
#define	  TAG_CMD_PWR_ON                       	"POWER_ON"                       
#define	  TAG_CMD_PWR_OFF                  		"POWER_OFF"                     	
// SHMEM --------------------------------------------------------------------------------------------------------
#define	  TAG_CMD_SET                       	"SET"                       	// SHMEM
#define	  TAG_CMD_ASK_CMD                   	"ASK_C"                     	// SHMEM
#define	  TAG_CMD_GET                       	"GET"                       	// SHMEM
#define	  TAG_CMD_CHECK                     	"CHECK"                     	// SHMEM
#define	  TAG_CMD_ASK_RSP                   	"ASK_R"                     	// SHMEM
#define	  TAG_CMD_SET_ALL_DIO               	"SET_ALL_DIO"               	// SHMEM
// PSU --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_PRIMARY_OUTPUT            	"PRIMARY_OUTPUT"            	// PSU     
#define   TAG_CMD_PRIMARY_VOLTAGE           	"PRIMARY_VOLTAGE"           	// PSU		
#define   TAG_CMD_SECONDARY_OUTPUT          	"SECONDARY_OUTPUT"          	// PSU		
#define   TAG_CMD_SECONDARY_VOLTAGE         	"SECONDARY_VOLTAGE"         	// PSU		
#define	  TAG_CMD_PRIMARY_GET_CURRENT			"GET_PRIMARY_CURRENT"			// PSU		_AM_ new
#define   TAG_CMD_PRIMARY_CHECK_CURRENT 		"CHECK_PRIMARY_CURRENT"			// PSU		_AM_ new
#define	  TAG_CMD_SECONDARY_GET_CURRENT			"GET_SECONDARY_CURRENT"			// PSU		_AM_ new
#define   TAG_CMD_SECONDARY_CHECK_CURRENT 		"CHECK_SECONDARY_CURRENT"		// PSU		_AM_ new
// OSC --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_CONFIG_TIMEBASE           	"CONFIG_TIMEBASE"           	// OSC
#define   TAG_CMD_CONFIG_CH                 	"CONFIG_CH"                 	// OSC
#define   TAG_CMD_CONFIG_TRIGGER            	"CONFIG_TRIGGER"            	// OSC
#define   TAG_CMD_INIT_ACQUISITION          	"INIT_ACQUISITION"          	// OSC
#define   TAG_CMD_STOP_ACQUISITION          	"STOP_ACQUISITION"          	// OSC
#define   TAG_CMD_READ_ACQUISITION          	"READ_ACQUISITION"          	// OSC
#define   TAG_CMD_GET_AMPLITUDE_V           	"GET_AMPLITUDE_V"           	// OSC
#define   TAG_CMD_GET_FREQ_HZ               	"GET_FREQ_HZ"               	// OSC
#define   TAG_CMD_GET_RISE_TIME_S           	"GET_RISE_TIME_S"           	// OSC
#define   TAG_CMD_GET_FALL_TIME_S           	"GET_FALL_TIME_S"           	// OSC
#define   TAG_CMD_GET_VOLTAGE_MAX_V         	"GET_VOLTAGE_MAX_V"         	// OSC
#define   TAG_CMD_GET_VOLTAGE_MIN_V         	"GET_VOLTAGE_MIN_V"         	// OSC
#define   TAG_CMD_GET_VOLTAGE_AVG_V         	"GET_VOLTAGE_AVG_V"         	// OSC
#define   TAG_CMD_GET_VOLTAGE_RMS_V         	"GET_VOLTAGE_RMS_V"         	// OSC
#define   TAG_CMD_GET_VOLTAGE_VPP_V         	"GET_VOLTAGE_VPP_V"         	// OSC
#define   TAG_CMD_GET_POS_OVERSHOOT_PC      	"GET_POS_OVERSHOOT_PC"      	// OSC
#define   TAG_CMD_GET_NEG_OVERSHOOT_PC      	"GET_NEG_OVERSHOOT_PC"      	// OSC
#define   TAG_CMD_CHECK_AMPLITUDE_V         	"CHECK_AMPLITUDE_V"         	// OSC
#define   TAG_CMD_CHECK_FREQ_HZ             	"CHECK_FREQ_HZ"             	// OSC
#define   TAG_CMD_CHECK_RISE_TIME_S         	"CHECK_RISE_TIME_S"         	// OSC
#define   TAG_CMD_CHECK_FALL_TIME_S         	"CHECK_FALL_TIME_S"         	// OSC
#define   TAG_CMD_CHECK_VOLTAGE_MAX_V       	"CHECK_VOLTAGE_MAX_V"       	// OSC
#define   TAG_CMD_CHECK_VOLTAGE_MIN_V       	"CHECK_VOLTAGE_MIN_V"       	// OSC
#define   TAG_CMD_CHECK_VOLTAGE_AVG_V       	"CHECK_VOLTAGE_AVG_V"       	// OSC
#define   TAG_CMD_CHECK_VOLTAGE_RMS_V       	"CHECK_VOLTAGE_RMS_V"       	// OSC
#define   TAG_CMD_CHECK_VOLTAGE_VPP_V       	"CHECK_VOLTAGE_VPP_V"       	// OSC
#define   TAG_CMD_CHECK_POS_OVERSHOOT_PC    	"CHECK_POS_OVERSHOOT_PC"    	// OSC
#define   TAG_CMD_CHECK_NEG_OVERSHOOT_PC    	"CHECK_NEG_OVERSHOOT_PC"    	// OSC
// GUI --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_POPUP_ACTION              	"POPUP_ACTION"              	// GUI
#define   TAG_CMD_POPUP_MEASURE             	"POPUP_MEASURE"             	// GUI
#define   TAG_CMD_WAIT                      	"WAIT_MSEC"                 	// GUI
// STC --------------------------------------------------------------------------------------------------------
//#define   TAG_CMD_HOTAS_IO_START            	  "HOTAS_IO_START"          	  // STC			//_AM_		NOT USE
//#define   TAG_CMD_HOTAS_IO_STOP             	  "HOTAS_IO_STOP"           	  // STC			//_AM_		NOT USE
// SWI --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_CONNECT						"CONNECT"				    	// SWI
#define	  TAG_CMD_DISCONNECT					"DISCONNECT"			    	// SWI
// DMM --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_CONFIG_AC_CURR				"CONFIG_AC_CURR"		    	//DMM
#define   TAG_CMD_CONFIG_AC_VOLT				"CONFIG_AC_VOLT"		    	//DMM
#define   TAG_CMD_CONFIG_DC_CURR				"CONFIG_DC_CURR"		    	//DMM
#define   TAG_CMD_CONFIG_DC_VOLT				"CONFIG_DC_VOLT"		    	//DMM
#define	  TAG_CMD_CONFIG_OHM					"CONFIG_OHM"			    	//DMM
#define   TAG_CMD_GET_MEASUREMENT				"GET_MEASUREMENT"		    	//DMM
#define   TAG_CMD_CHECK_MEASUREMENT				"CHECK_MEASUREMENT"		    	//DMM
// SIG --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_RESET                         "RESET"                         // SIG
#define   TAG_CMD_CONFIG_GENERATOR				"CONFIG_GENERATOR"		 		// SIG
#define   TAG_CMD_GENERATOR_START				"GENERATOR_START"		 		// SIG
#define   TAG_CMD_GENERATOR_STOP				"GENERATOR_STOP"		 		// SIG
#define	  TAG_CMD_CONFIG_ANALYZER				"CONFIG_ANALYZER"		 		// SIG
#define   TAG_CMD_CONFIG_MEASUREMENT_FREQ		"CONFIG_MEASUREMENT_FREQ"		// SIG
#define   TAG_CMD_CONFIG_MEASUREMENT_ACVOLT		"CONFIG_MEASUREMENT_ACVOLT"		// SIG
#define   TAG_CMD_CONFIG_MEASUREMENT_THDN_RATIO "CONFIG_MEASUREMENT_THDN_RATIO"	// SIG
#define   TAG_CMD_CONFIG_MEASUREMENT_SNR 		"CONFIG_MEASUREMENT_SNR"		// SIG
#define   TAG_CMD_CONFIG_FILTER					"CONFIG_FILTER"					// SIG
#define   TAG_CMD_GET_MEASUREMENT_FREQ		    "GET_MEASUREMENT_FREQ"	 	    // SIG
#define   TAG_CMD_GET_MEASUREMENT_ACVOLT	    "GET_MEASUREMENT_ACVOLT" 	    // SIG
#define   TAG_CMD_GET_MEASUREMENT_THDN_RATIO	"GET_MEASUREMENT_THDN_RATIO"	// SIG      
#define   TAG_CMD_GET_MEASUREMENT_SNR 			"GET_MEASUREMENT_SNR"			// SIG
#define   TAG_CMD_CHECK_MEASUREMENT_FREQ	    "CHECK_MEASUREMENT_FREQ"	    // SIG
#define   TAG_CMD_CHECK_MEASUREMENT_ACVOLT	    "CHECK_MEASUREMENT_ACVOLT"      // SIG
#define   TAG_CMD_CHECK_MEASUREMENT_THDN_RATIO	"CHECK_MEASUREMENT_THDN_RATIO"	// SIG
#define   TAG_CMD_CHECK_MEASUREMENT_SNR			"CHECK_MEASUREMENT_SNR"			// SIG
#define   TAG_CMD_CHECK_RIPPLE                  "CHECK_RIPPLE"                  // SIG
#define   TAG_CMD_CHECK_OUT_OF_BAND				"CHECK_OUT_OF_BAND"				// SIG
#define   TAG_CMD_RECORD_MEASUREMENT_AS_REF     "RECORD_MEASUREMENT_AS_REF"		// SIG
#define	  TAG_CMD_CHECK_ATTENUATION				"CHECK_ATTENUATION"				// SIG	
#define   TAG_CMD_CHECK_RIPPLE_COMPRES          "CHECK_RIPPLE_COMPRES"          // SIG
// REP --------------------------------------------------------------------------------------------------------
#define   TAG_CMD_NOTE							"NOTE"							// REP
//MATRIX E PICKERING-------------------------------------------------------------------------------------------
#define	  TAG_CMD_SWITCH_ON				"SWITCH_ON"			// MAT E REL	
#define   TAG_CMD_SWITCH_OFF            "SWITCH_OFF"        // MAT E REL

typedef struct
{
	char  TagPort[MAX_SIZE_NAME];
	char  TagCmd [MAX_SIZE_NAME];
	int   CmdCode;
} tTagCode;

// global variables
const tTagCode TagCode[CC_MAX_NUM_COMMANDS] = {		// defines all possible port/command couples
	
	{ TAG_PORT_EXCALIBUR    , TAG_CMD_PWR_OFF                       , EXCALIBUR_SET_PWR_OFF                        	}
	,{ TAG_PORT_EXCALIBUR   , TAG_CMD_PWR_ON                        , EXCALIBUR_SET_PWR_ON                        	}
	
    , { TAG_PORT_SHMEM    , TAG_CMD_SET                       		, CC_SHMEM_SET                        	}    // set a signal on shared memory
    , { TAG_PORT_SHMEM    , TAG_CMD_ASK_CMD                   		, CC_SHMEM_ASK_CMD                    	}    // ask a value to be used to set a signal on shared memory
    , { TAG_PORT_SHMEM    , TAG_CMD_GET                       		, CC_SHMEM_GET                        	}    // get a signal from shared memory
    , { TAG_PORT_SHMEM    , TAG_CMD_CHECK                     		, CC_SHMEM_CHECK                      	}    // get and compare a signal from shared memory
    , { TAG_PORT_SHMEM    , TAG_CMD_ASK_RSP                   		, CC_SHMEM_ASK_RSP                    	}    // ask a value to be used to set a signal on shared memory
    , { TAG_PORT_SHMEM    , TAG_CMD_SET_ALL_DIO               		, CC_SHMEM_SET_ALL_DIO                	}    // set all Digital I/O signals on shared memory
                                                              		                                      	
    , { TAG_PORT_PSU      , TAG_CMD_PRIMARY_OUTPUT            		, CC_PSU_PRIMARY_OUTPUT               	}    // set PSU output status for PRIMARY
    , { TAG_PORT_PSU      , TAG_CMD_PRIMARY_VOLTAGE           		, CC_PSU_PRIMARY_VOLTAGE              	}    // set PSU voltage for PRIMARY
    , { TAG_PORT_PSU      , TAG_CMD_SECONDARY_OUTPUT          		, CC_PSU_SECONDARY_OUTPUT             	}    // set PSU output status for SECONDARY=auxiliary
    , { TAG_PORT_PSU      , TAG_CMD_SECONDARY_VOLTAGE         		, CC_PSU_SECONDARY_VOLTAGE            	}    // set PSU voltage for SECONDARY=auxiliary
	, { TAG_PORT_PSU      , TAG_CMD_PRIMARY_GET_CURRENT				, CC_PSU_PRIMARY_GET_CURRENT			}	 // get current Amp
	, { TAG_PORT_PSU      , TAG_CMD_PRIMARY_CHECK_CURRENT			, CC_PSU_PRIMARY_CHECK_CURRENT			}	 // check current Amp
	, { TAG_PORT_PSU      , TAG_CMD_SECONDARY_GET_CURRENT			, CC_PSU_SECONDARY_GET_CURRENT			}	 // get current Amp
	, { TAG_PORT_PSU      , TAG_CMD_SECONDARY_CHECK_CURRENT			, CC_PSU_SECONDARY_CHECK_CURRENT		}	 // check current Amp	
                                                                                                    
    , { TAG_PORT_OSC      , TAG_CMD_CONFIG_TIMEBASE           		, CC_OSC_CONFIG_TIMEBASE             	}    // osc timebase configuration
    , { TAG_PORT_OSC      , TAG_CMD_CONFIG_CH                 		, CC_OSC_CONFIG_CH                   	}    // osc channel configuration
    , { TAG_PORT_OSC      , TAG_CMD_CONFIG_TRIGGER            		, CC_OSC_CONFIG_TRIGGER              	}    // osc trigger configuration
    , { TAG_PORT_OSC      , TAG_CMD_INIT_ACQUISITION          		, CC_OSC_INIT_ACQUISITION            	}    // initiate osc acquisition
    , { TAG_PORT_OSC      , TAG_CMD_STOP_ACQUISITION          		, CC_OSC_STOP_ACQUISITION            	}    // initiate osc acquisition
    , { TAG_PORT_OSC      , TAG_CMD_READ_ACQUISITION          		, CC_OSC_READ_ACQUISITION            	}    // read/fetch osc measurements
    , { TAG_PORT_OSC      , TAG_CMD_GET_AMPLITUDE_V           		, CC_OSC_GET_AMPLITUDE_V             	}    // get amplitude (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_FREQ_HZ               		, CC_OSC_GET_FREQ_HZ                 	}    // get frequency (Hz)
    , { TAG_PORT_OSC      , TAG_CMD_GET_RISE_TIME_S           		, CC_OSC_GET_RISE_TIME_S             	}    // get rise time (sec)
    , { TAG_PORT_OSC      , TAG_CMD_GET_FALL_TIME_S           		, CC_OSC_GET_FALL_TIME_S             	}    // get fall time (sec)
    , { TAG_PORT_OSC      , TAG_CMD_GET_VOLTAGE_MAX_V         		, CC_OSC_GET_VOLTAGE_MAX_V           	}    // get max voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_VOLTAGE_MIN_V         		, CC_OSC_GET_VOLTAGE_MIN_V           	}    // get min voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_VOLTAGE_AVG_V         		, CC_OSC_GET_VOLTAGE_AVG_V           	}    // get average voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_VOLTAGE_RMS_V         		, CC_OSC_GET_VOLTAGE_RMS_V           	}    // get RMS voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_VOLTAGE_VPP_V         		, CC_OSC_GET_VOLTAGE_VPP_V           	}    // get VPP voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_GET_POS_OVERSHOOT_PC      		, CC_OSC_GET_POS_OVERSHOOT_PC        	}    // get positive overshoot (%)
    , { TAG_PORT_OSC      , TAG_CMD_GET_NEG_OVERSHOOT_PC      		, CC_OSC_GET_NEG_OVERSHOOT_PC        	}    // get negative overshoot (%)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_AMPLITUDE_V         		, CC_OSC_CHECK_AMPLITUDE_V           	}    // check (against min/max) amplitude (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_FREQ_HZ             		, CC_OSC_CHECK_FREQ_HZ               	}    // check (against min/max) frequency (Hz)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_RISE_TIME_S         		, CC_OSC_CHECK_RISE_TIME_S           	}    // check (against min/max) rise time (sec)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_FALL_TIME_S         		, CC_OSC_CHECK_FALL_TIME_S           	}    // check (against min/max) fall time (sec)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_VOLTAGE_MAX_V       		, CC_OSC_CHECK_VOLTAGE_MAX_V         	}    // check (against min/max) max voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_VOLTAGE_MIN_V       		, CC_OSC_CHECK_VOLTAGE_MIN_V         	}    // check (against min/max) min voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_VOLTAGE_AVG_V       		, CC_OSC_CHECK_VOLTAGE_AVG_V         	}    // check (against min/max) average voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_VOLTAGE_RMS_V       		, CC_OSC_CHECK_VOLTAGE_RMS_V         	}    // check (against min/max) RMS voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_VOLTAGE_VPP_V       		, CC_OSC_CHECK_VOLTAGE_VPP_V         	}    // check (against min/max) VPP voltage (V)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_POS_OVERSHOOT_PC    		, CC_OSC_CHECK_POS_OVERSHOOT_PC      	}    // check (against min/max) positive overshoot (%)
    , { TAG_PORT_OSC      , TAG_CMD_CHECK_NEG_OVERSHOOT_PC    		, CC_OSC_CHECK_NEG_OVERSHOOT_PC      	}    // check (against min/max) negative overshoot (%)
    
    , { TAG_PORT_GUI      , TAG_CMD_POPUP_ACTION              		, CC_GUI_POPUP_ACTION                	}    // display action popup
    , { TAG_PORT_GUI      , TAG_CMD_POPUP_MEASURE             		, CC_GUI_POPUP_MEASURE               	}    // display measure popup
    , { TAG_PORT_GUI      , TAG_CMD_WAIT                      		, CC_GUI_WAIT                        	}    // wait (msec)
    
 //   , { TAG_PORT_STC      , TAG_CMD_HOTAS_IO_START            	, CC_STC_HOTAS_IO_START               	}    // start HOTAS test for IO#1/2			//_AM_   NOT USE
 //   , { TAG_PORT_STC      , TAG_CMD_HOTAS_IO_STOP             	, CC_STC_HOTAS_IO_STOP                	}    // stop  HOTAS test for IO#1/2			//_AM_   NOT USE

// SWI --------------------------------------------------------------------------------------------------------
	, { TAG_PORT_SWI      , TAG_CMD_CONNECT				      		, CC_SWI_CONNECT                      	}	
	, { TAG_PORT_SWI      , TAG_CMD_DISCONNECT                		, CC_SWI_DISCONNECT                   	}
// DMM --------------------------------------------------------------------------------------------------------
	, { TAG_PORT_DMM	  , TAG_CMD_CONFIG_AC_CURR		      		, CC_DMM_CONFIG_AC_CURR               	}
	, { TAG_PORT_DMM	  , TAG_CMD_CONFIG_AC_VOLT		      		, CC_DMM_CONFIG_AC_VOLT               	}
	, { TAG_PORT_DMM	  , TAG_CMD_CONFIG_DC_CURR		      		, CC_DMM_CONFIG_DC_CURR               	}
	, { TAG_PORT_DMM	  , TAG_CMD_CONFIG_DC_VOLT		      		, CC_DMM_CONFIG_DC_VOLT               	}
	, { TAG_PORT_DMM	  , TAG_CMD_CONFIG_OHM			      		, CC_DMM_CONFIG_OHM                   	}
	, { TAG_PORT_DMM	  , TAG_CMD_GET_MEASUREMENT		      		, CC_DMM_GET_MEASUREMENT              	}
	, { TAG_PORT_DMM	  , TAG_CMD_CHECK_MEASUREMENT	      		, CC_DMM_CHECK_MEASUREMENT            	}	
// SIG --------------------------------------------------------------------------------------------------------	
	, { TAG_PORT_SIG	  , TAG_CMD_RESET 		  		            , CC_SIG_RESET           		        }	
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_GENERATOR		  		, CC_SIG_CONFIG_GENERATOR		        }
	, { TAG_PORT_SIG	  , TAG_CMD_GENERATOR_START		      		, CC_SIG_GENERATOR_START		        }
	, { TAG_PORT_SIG	  , TAG_CMD_GENERATOR_STOP			  		, CC_SIG_GENERATOR_STOP			    	}
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_ANALYZER			  		, CC_SIG_CONFIG_ANALYZER			    }
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_MEASUREMENT_FREQ	  		, CC_SIG_CONFIG_MEASUREMENT_FREQ	    }
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_MEASUREMENT_ACVOLT 		, CC_SIG_CONFIG_MEASUREMENT_ACVOLT		}
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_MEASUREMENT_THDN_RATIO 	, CC_SIG_CONFIG_MEASUREMENT_THDN_RATIO	}
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_MEASUREMENT_SNR 			, CC_SIG_CONFIG_MEASUREMENT_SNR			}
	, { TAG_PORT_SIG	  , TAG_CMD_CONFIG_FILTER 					, CC_SIG_CONFIG_FILTER					}
	, { TAG_PORT_SIG	  , TAG_CMD_GET_MEASUREMENT_FREQ	  		, CC_SIG_GET_MEASUREMENT_FREQ	        }
	, { TAG_PORT_SIG	  , TAG_CMD_GET_MEASUREMENT_ACVOLT	  		, CC_SIG_GET_MEASUREMENT_ACVOLT	    	}
	, { TAG_PORT_SIG	  , TAG_CMD_GET_MEASUREMENT_THDN_RATIO 		, CC_SIG_GET_MEASUREMENT_THDN_RATIO		}
	, { TAG_PORT_SIG	  , TAG_CMD_GET_MEASUREMENT_SNR 			, CC_SIG_GET_MEASUREMENT_SNR			}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_MEASUREMENT_FREQ	  		, CC_SIG_CHECK_MEASUREMENT_FREQ	    	}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_MEASUREMENT_ACVOLT  		, CC_SIG_CHECK_MEASUREMENT_ACVOLT     	}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_MEASUREMENT_THDN_RATIO 	, CC_SIG_CHECK_MEASUREMENT_THDN_RATIO	}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_MEASUREMENT_SNR 			, CC_SIG_CHECK_MEASUREMENT_SNR			}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_RIPPLE 					, CC_SIG_CHECK_RIPPLE					}	
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_OUT_OF_BAND				, CC_SIG_CHECK_OUT_OF_BAND				}
	, { TAG_PORT_SIG	  , TAG_CMD_RECORD_MEASUREMENT_AS_REF		, CC_SIG_RECORD_MEASUREMENT_AS_REF		}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_ATTENUATION				, CC_SIG_CHECK_ATTENUATION				}
	, { TAG_PORT_SIG	  , TAG_CMD_CHECK_RIPPLE_COMPRES			, CC_SIG_CHECK_RIPPLE_COMPRES			}
// REP --------------------------------------------------------------------------------------------------------	
	, { TAG_PORT_REP	  , TAG_CMD_NOTE							, CC_REP_NOTE							}
//MATRIX E PICKERING-------------------------------------------------------------------------------------------
	, { TAG_PORT_MATRIX	  , TAG_CMD_SWITCH_ON						, CC_MAT_SWITCH_ON						}
	, { TAG_PORT_MATRIX	  , TAG_CMD_SWITCH_OFF						, CC_MAT_SWITCH_OFF						}
	, { TAG_PORT_RELAY	  , TAG_CMD_SWITCH_ON						, CC_REL_SWITCH_ON						}
	, { TAG_PORT_RELAY	  , TAG_CMD_SWITCH_OFF						, CC_REL_SWITCH_OFF						}
// SERIAL TO SPI
	, { "SERIAL_TO_SPI", "SET_GPIO", CC_SERIAL_TO_SPI_SET_GPIO }

};

char ResultString[15] = "----";
char rep_buffer[LOG_BUFFER_SIZE];

extern int TestExe_Thread_Exit;	

int	outOfRangeThread = 0, rampThread = 0, sqWaveThread = 0;
int	outOfRangeThreadIsRunning = 0, outOfRangeFlg = 0, squWaveThreadIsRunning = 0;


/*****************************************************************************/
/* GetCommandCodeFromTags: get command code from input port and cmd tags;	 */
/*                         if not found, return -1                           */
/*****************************************************************************/
int GetCommandCodeFromTags ( char* tag_port , char* tag_cmd )
{
	int i;
	
	for ( i=0 ; i<CC_MAX_NUM_COMMANDS ; i++ )
	{
		if ( strcmp ( tag_port , TagCode[i].TagPort ) == 0 )
		{
			if ( strcmp ( tag_cmd , TagCode[i].TagCmd ) == 0 )
			{
				// match! return code
				return TagCode[i].CmdCode;
			}
		}
	}
	
	// not found: return error
	return -1;
}

/*****************************************************************************/
/* GetResultString: converts result code to result string                    */
/*****************************************************************************/
char* GetResultString ( int result )
{
	switch ( result )
	{
		case EXECUTED_SUCCESS:   strcpy ( ResultString , "PASS"         );   break;
		case EXECUTED_FAULT:     strcpy ( ResultString , "FAIL"         );   break;
		case NOT_EXECUTED:       strcpy ( ResultString , "NOT EXECUTED" );   break;
		default:                 strcpy ( ResultString , "----"         );   break;
	}
	
	return (char*)ResultString;
}

/*****************************************************************************/
/* ramp_Thread: this thread handles tests with ramp    						 */
/*****************************************************************************/
int CVICALLBACK sqWave_Thread (void *functionData){
	char			Message[100] = {0};
	rampStruct		*ramp = (rampStruct*)functionData;
	tSingleTest		*test = ramp->test;
	char			originalData[100] = {0};
	int				step_i = ramp->step_i, CmdCode, dataSwitch = 1, signalAddrOffset = -1;
	unsigned char	flagOn = 1, flagOff = 0;	
	double			dData = 0, elapsed_time = 0;
	clock_t			start = 0, end = 0, dataStart = 0, dataEnd = 0;
	
	dData = strtod(test->STEP[step_i].data, NULL);
	
	if (test->STEP[step_i].period == 0 || test->STEP[step_i].delay_ms == 0){
			LogWrite(LOG_EVENT,"ERROR: invalid square wave\n");
		return (1);	
	}
	
	sprintf  ( Message , "Step %02d: Starting %s square wave test with min value(%s), max value(%s), period(%u) for %u ms\n" ,
		                        (step_i+1) , test->STEP[step_i].cmd , test->STEP[step_i].data, test->STEP[step_i].maxData, test->STEP[step_i].delay_ms, test->STEP[step_i].period);
		LogWrite(LOG_EVENT, Message );
	
	strcpy(originalData, test->STEP[step_i].data);
	
	if(strlen(test->STEP[step_i].flagName) > 0)
		for (signalAddrOffset  = 0; signalAddrOffset < ShMem.NumSignals; signalAddrOffset++)
				if ( !strcmp(ShMem.SIGNAL[signalAddrOffset].name, test->STEP[step_i].flagName) )
					break;
	
	start = clock();
	
	while (!TestExe_Thread_Exit && elapsed_time < test->STEP[step_i].period){
		dataStart = clock();
		
		sprintf(test->STEP[step_i].data, "%lf", dData);

		// get command code from step tags
		CmdCode = GetCommandCodeFromTags ( test->STEP[step_i].port , test->STEP[step_i].cmd );		
		
		switch ( CmdCode )
		{		
			//-------------------
			//   SHARED MEMORY
			//-------------------
			
			case CC_SHMEM_SET:           CmdShMem_SET         ( test , step_i );   break;
			
			case CC_SHMEM_ASK_CMD:       CmdShMem_ASK_CMD     ( test , step_i );   break;
			
			case CC_SHMEM_GET:           CmdShMem_GET         ( test , step_i );   break;
			
			case CC_SHMEM_CHECK:         CmdShMem_CHECK       ( test , step_i );   break;
			
			case CC_SHMEM_ASK_RSP:       CmdShMem_ASK_RSP     ( test , step_i );   break;
			
			case CC_SHMEM_SET_ALL_DIO:   CmdShMem_SET_ALL_DIO ( test , step_i );   break;
			
			
			//---------
			//   PSU
			//---------
			
			case CC_PSU_PRIMARY_OUTPUT:    			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_OUTPUT:  			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_SECONDARY ); 	break;

			case CC_PSU_PRIMARY_VOLTAGE:   			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_VOLTAGE: 			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_SECONDARY ); 	break;			
			
			case CC_PSU_PRIMARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_PRIMARY );     	break;
			
			case CC_PSU_PRIMARY_CHECK_CURRENT: 		CmdPsu_CHECK_CURRENT ( test , step_i , PS_PRIMARY );	break;		
			
			case CC_PSU_SECONDARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_SECONDARY );    break;
			
			case CC_PSU_SECONDARY_CHECK_CURRENT: 	CmdPsu_CHECK_CURRENT ( test , step_i , PS_SECONDARY );	break;		

			
			//------------------
			//   OSCILLOSCOPE
			//------------------
			
			case CC_OSC_CONFIG_TIMEBASE:    CmdOsc_CONFIG_TIMEBASE  ( test , step_i );   break;
			
			case CC_OSC_CONFIG_CH:          CmdOsc_CONFIG_CH        ( test , step_i );   break;

		    case CC_OSC_CONFIG_TRIGGER:     CmdOsc_CONFIG_TRIGGER   ( test , step_i );   break;
		    
		    case CC_OSC_INIT_ACQUISITION:   CmdOsc_INIT_ACQUISITION ( test , step_i );   break;
		    
		    case CC_OSC_STOP_ACQUISITION:   CmdOsc_STOP_ACQUISITION ( test , step_i );   break;

		    case CC_OSC_READ_ACQUISITION:   CmdOsc_READ_ACQUISITION ( test , step_i );   break;

			//case CC_OSC_CONFIG_RECALL:      CmdOsc_CONFIG_RECALL    ( test , step_i );   break;			//_AM_

		    case CC_OSC_GET_AMPLITUDE_V:
		    case CC_OSC_GET_FREQ_HZ:
		    case CC_OSC_GET_RISE_TIME_S:
		    case CC_OSC_GET_FALL_TIME_S:
		    case CC_OSC_GET_VOLTAGE_MAX_V:
		    case CC_OSC_GET_VOLTAGE_MIN_V:
		    case CC_OSC_GET_VOLTAGE_AVG_V:
		    case CC_OSC_GET_VOLTAGE_RMS_V:
		    case CC_OSC_GET_VOLTAGE_VPP_V:
		    case CC_OSC_GET_POS_OVERSHOOT_PC:
		    case CC_OSC_GET_NEG_OVERSHOOT_PC:
		    	CmdOsc_GET_MEASUREMENT   ( test , step_i , CmdCode );
		    break;

		    case CC_OSC_CHECK_AMPLITUDE_V:
		    case CC_OSC_CHECK_FREQ_HZ:
		    case CC_OSC_CHECK_RISE_TIME_S:
		    case CC_OSC_CHECK_FALL_TIME_S:
		    case CC_OSC_CHECK_VOLTAGE_MAX_V:
		    case CC_OSC_CHECK_VOLTAGE_MIN_V:
		    case CC_OSC_CHECK_VOLTAGE_AVG_V:
		    case CC_OSC_CHECK_VOLTAGE_RMS_V:
		    case CC_OSC_CHECK_VOLTAGE_VPP_V:
		    case CC_OSC_CHECK_POS_OVERSHOOT_PC:
		    case CC_OSC_CHECK_NEG_OVERSHOOT_PC:
		    	CmdOsc_CHECK_MEASUREMENT ( test , step_i , CmdCode );
		    break;		

			
			//---------
			//   GUI
			//---------
			
			case CC_GUI_POPUP_ACTION:
			{
				int action_res;
				
				// message popup with "PASS"/"FAIL" buttons and without response
				action_res = GenericMessagePopup ( "Manual step" , test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , 0 , 0 , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: manual action\n"
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data );
					LogWrite(LOG_EVENT, log_buffer );
			}
			break;			
			
			case CC_GUI_POPUP_MEASURE:
			{
				int  action_res;
				char output_data[RESPONSE_SIZE+1] = "";
				
				// message popup with "PASS"/"FAIL" buttons and response
				action_res = GenericMessagePopup ("Manual step", test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , output_data , RESPONSE_SIZE , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data , output_data );
					LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				char tmpTxt[10] = "";
				if ( test->STEP[step_i].Result == EXECUTED_SUCCESS )
				{
					strcpy( tmpTxt, "PASS" ); 
				}
				else
				{
					strcpy( tmpTxt, "FAIL" ); 
				}
				sprintf  ( log_buffer , "Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s] Result: %s\n" , test->STEP[step_i].data , output_data, tmpTxt );				
				ReportWrite ( log_buffer );
#endif				
			}
			break;
			
			case CC_GUI_WAIT:
			{
				int   remaining_time = atoi(test->STEP[step_i].data);
				char* timeint        = TimeStr();
				
				// log step description
				sprintf  ( log_buffer , "Step %02d: wait %s msec (start: %s)\n", (step_i+1) , test->STEP[step_i].data , timeint );
					LogWrite(LOG_EVENT, log_buffer );
				
				// wait = sequence of 1 sec waits
				while (    ( (remaining_time - 1000) >  0 )
				        && ( TestExe_Thread_Exit     == 0 ) )    // no need to wait if panel 'X' has been pressed
				{
					Delay ( (double)(1.0) );
					
					remaining_time = remaining_time - 1000;

					sprintf ( log_buffer , "WAIT command: %d s" , (remaining_time/1000) );
					SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , log_buffer );
				}
				
				if ( TestExe_Thread_Exit == 0 )
				{
					Delay ( (double)(remaining_time) / (double)(1000.0) );
				}
				
				SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "" );
				
				test->STEP[step_i].Result = EXECUTED_SUCCESS;
			}
			break;
			
			
			//---------
			//   REP
			//---------
			
			case CC_REP_NOTE:
				// log step description
				sprintf  ( log_buffer , "Step %02d: NOTE - %s\n", (step_i+1) , test->STEP[step_i].data  );	
					LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				//sprintf  ( rep_buffer , "NOTE - %s", test->STEP[step_i].data );
				sprintf  ( rep_buffer , "\n\n"
				                        "DESCRIPTION: %s\n"
				                        "==============================================================================",
				                        test->STEP[step_i].data);	
				ReportWrite ( rep_buffer );
#endif		
				test->STEP[step_i].Result = EXECUTED_SUCCESS;						
			break;
			
			//---------
			//   MAT REL
			//---------
			case CC_MAT_SWITCH_ON: 		CmdMat_SET_ON  ( test , step_i );	break;
			case CC_MAT_SWITCH_OFF: 	CmdMat_SET_OFF ( test , step_i );	break;
			case CC_REL_SWITCH_ON: 		CmdRel_SET_ON  ( test , step_i );	break;
			case CC_REL_SWITCH_OFF: 	CmdRel_SET_OFF ( test , step_i );	break;
			
			//----------------------------

			default:
				// unexpected step: unexpected port and/or cmd tags
				test->STEP[step_i].Result = NOT_EXECUTED;
				
				sprintf  ( log_buffer , "Step %02d: unexpected\n"
				                        "           port     [%s]\n"
				                        "           cmd      [%s]\n"
				                        "           code     [%d]\n" ,
				                        (step_i+1) , test->STEP[step_i].port , test->STEP[step_i].cmd , CmdCode );
					LogWrite(LOG_EVENT, log_buffer );
			break;
		}
		
		if(strlen(test->STEP[step_i].flagName) > 0)
			IfShMem_Write(&flagOn, ShMem.SIGNAL[signalAddrOffset].address, 1, 1);
		
		dataEnd = clock();
		elapsed_time = (double)(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000 ;
		
		// post delay
		if ( elapsed_time < test->STEP[step_i].delay_ms
			 && ( test->STEP[step_i].delay_ms != 0 )
		     && ( TestExe_Thread_Exit         == 0 ) )    // no need to wait if panel 'X' has been pressed
		{
			Sleep ( test->STEP[step_i].delay_ms - elapsed_time );
		}		
			
		// log step result
		if ( test->STEP[step_i].Result != EXECUTED_SUCCESS )
		{
			sprintf  ( log_buffer , "Step %02d Result: %s\n" , (step_i+1) , GetResultString(test->STEP[step_i].Result) );
				LogWrite(LOG_EVENT, log_buffer );
		}		
		
		// update GUI
		ProcessSystemEvents();
		
		if (dataSwitch % 2 == 0)
			dData = strtod(originalData, NULL);
		else
			dData = strtod(test->STEP[step_i].maxData, NULL);
		
		dataSwitch++;
		
		if(strlen(test->STEP[step_i].flagName) > 0)
			IfShMem_Write(&flagOff, ShMem.SIGNAL[signalAddrOffset].address, 1, 1);
		
		end = clock();
		elapsed_time = (double)(end - start) / CLOCKS_PER_SEC * 1000 ;
	}
	
	strcpy(test->STEP[step_i].data, originalData);
	sqWaveThread--;
	return (0);
}

/*****************************************************************************/
/* ramp_Thread: this thread handles tests with ramp    						 */
/*****************************************************************************/
int CVICALLBACK ramp_Thread (void *functionData){
	char			Message[100] = {0};
	rampStruct		*ramp = (rampStruct*)functionData;
	tSingleTest		*test = ramp->test;
	char			originalData[100] = {0};
	int				step_i = ramp->step_i, CmdCode, signalAddrOffset = -1;
	unsigned char	flagOn = 1, flagOff = 0;	
	double			dData = 0, elapsed_time = 0;
	clock_t			dataStart = 0, dataEnd = 0;
	
	dData = strtod(test->STEP[step_i].data, NULL);
	
	if (dData > test->STEP[step_i].rampMaxValue && test->STEP[step_i].ramp > 0){
			LogWrite(LOG_EVENT,"ERROR: invalid ramp\n");
		return (1);	
	}
	else if (dData < test->STEP[step_i].rampMaxValue && test->STEP[step_i].ramp < 0){
			LogWrite(LOG_EVENT,"ERROR: invalid ramp\n");
		return (1);	
	}
	
	sprintf  ( Message , "Step %02d: Starting %s ramp test with start value(%s), increment(%lf), max value(%lf)\n" ,
		                        (step_i+1) , test->STEP[step_i].cmd , test->STEP[step_i].data, test->STEP[step_i].ramp, test->STEP[step_i].rampMaxValue);
	LogWrite(LOG_EVENT, Message );
	
	strcpy(originalData, test->STEP[step_i].data);
	
	if(strlen(test->STEP[step_i].flagName) > 0)
		for (signalAddrOffset  = 0; signalAddrOffset < ShMem.NumSignals; signalAddrOffset++)
				if ( !strcmp(ShMem.SIGNAL[signalAddrOffset].name, test->STEP[step_i].flagName) )
					break;
	
	while (!TestExe_Thread_Exit && ((test->STEP[step_i].ramp > 0 && dData <= test->STEP[step_i].rampMaxValue) || (test->STEP[step_i].ramp < 0 && dData >= test->STEP[step_i].rampMaxValue))){
		dataStart = clock();
		
		sprintf(test->STEP[step_i].data, "%lf\0", dData);

		// get command code from step tags
		CmdCode = GetCommandCodeFromTags ( test->STEP[step_i].port , test->STEP[step_i].cmd );		
		
		switch ( CmdCode )
		{		
			//-------------------
			//   SHARED MEMORY
			//-------------------
			
			case CC_SHMEM_SET:           CmdShMem_SET         ( test , step_i );   break;
			
			case CC_SHMEM_ASK_CMD:       CmdShMem_ASK_CMD     ( test , step_i );   break;
			
			case CC_SHMEM_GET:           CmdShMem_GET         ( test , step_i );   break;
			
			case CC_SHMEM_CHECK:         CmdShMem_CHECK       ( test , step_i );   break;
			
			case CC_SHMEM_ASK_RSP:       CmdShMem_ASK_RSP     ( test , step_i );   break;
			
			case CC_SHMEM_SET_ALL_DIO:   CmdShMem_SET_ALL_DIO ( test , step_i );   break;
			
			
			//---------
			//   PSU
			//---------
			
			case CC_PSU_PRIMARY_OUTPUT:    			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_OUTPUT:  			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_SECONDARY ); 	break;

			case CC_PSU_PRIMARY_VOLTAGE:   			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_VOLTAGE: 			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_SECONDARY ); 	break;			
			
			case CC_PSU_PRIMARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_PRIMARY );     	break;
			
			case CC_PSU_PRIMARY_CHECK_CURRENT: 		CmdPsu_CHECK_CURRENT ( test , step_i , PS_PRIMARY );	break;		
			
			case CC_PSU_SECONDARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_SECONDARY );    break;
			
			case CC_PSU_SECONDARY_CHECK_CURRENT: 	CmdPsu_CHECK_CURRENT ( test , step_i , PS_SECONDARY );	break;		

			
			//------------------
			//   OSCILLOSCOPE
			//------------------
			
			case CC_OSC_CONFIG_TIMEBASE:    CmdOsc_CONFIG_TIMEBASE  ( test , step_i );   break;
			
			case CC_OSC_CONFIG_CH:          CmdOsc_CONFIG_CH        ( test , step_i );   break;

		    case CC_OSC_CONFIG_TRIGGER:     CmdOsc_CONFIG_TRIGGER   ( test , step_i );   break;
		    
		    case CC_OSC_INIT_ACQUISITION:   CmdOsc_INIT_ACQUISITION ( test , step_i );   break;

		    case CC_OSC_READ_ACQUISITION:   CmdOsc_READ_ACQUISITION ( test , step_i );   break;
		    
		    case CC_OSC_STOP_ACQUISITION:   CmdOsc_STOP_ACQUISITION ( test , step_i );   break;

			//case CC_OSC_CONFIG_RECALL:      CmdOsc_CONFIG_RECALL    ( test , step_i );   break;			//_AM_

		    case CC_OSC_GET_AMPLITUDE_V:
		    case CC_OSC_GET_FREQ_HZ:
		    case CC_OSC_GET_RISE_TIME_S:
		    case CC_OSC_GET_FALL_TIME_S:
		    case CC_OSC_GET_VOLTAGE_MAX_V:
		    case CC_OSC_GET_VOLTAGE_MIN_V:
		    case CC_OSC_GET_VOLTAGE_AVG_V:
		    case CC_OSC_GET_VOLTAGE_RMS_V:
		    case CC_OSC_GET_VOLTAGE_VPP_V:
		    case CC_OSC_GET_POS_OVERSHOOT_PC:
		    case CC_OSC_GET_NEG_OVERSHOOT_PC:
		    	CmdOsc_GET_MEASUREMENT   ( test , step_i , CmdCode );
		    break;

		    case CC_OSC_CHECK_AMPLITUDE_V:
		    case CC_OSC_CHECK_FREQ_HZ:
		    case CC_OSC_CHECK_RISE_TIME_S:
		    case CC_OSC_CHECK_FALL_TIME_S:
		    case CC_OSC_CHECK_VOLTAGE_MAX_V:
		    case CC_OSC_CHECK_VOLTAGE_MIN_V:
		    case CC_OSC_CHECK_VOLTAGE_AVG_V:
		    case CC_OSC_CHECK_VOLTAGE_RMS_V:
		    case CC_OSC_CHECK_VOLTAGE_VPP_V:
		    case CC_OSC_CHECK_POS_OVERSHOOT_PC:
		    case CC_OSC_CHECK_NEG_OVERSHOOT_PC:
		    	CmdOsc_CHECK_MEASUREMENT ( test , step_i , CmdCode );
		    break;		

			
			//---------
			//   GUI
			//---------
			
			case CC_GUI_POPUP_ACTION:
			{
				int action_res;
				
				// message popup with "PASS"/"FAIL" buttons and without response
				action_res = GenericMessagePopup ( "Manual step" , test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , 0 , 0 , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: manual action\n"
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data );
				LogWrite(LOG_EVENT, log_buffer );
			}
			break;			
			
			case CC_GUI_POPUP_MEASURE:
			{
				int  action_res;
				char output_data[RESPONSE_SIZE+1] = "";
				
				// message popup with "PASS"/"FAIL" buttons and response
				action_res = GenericMessagePopup ("Manual step", test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , output_data , RESPONSE_SIZE , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data , output_data );
				LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				char tmpTxt[10] = "";
				if ( test->STEP[step_i].Result == EXECUTED_SUCCESS )
				{
					strcpy( tmpTxt, "PASS" ); 
				}
				else
				{
					strcpy( tmpTxt, "FAIL" ); 
				}
				sprintf  ( log_buffer , "Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s] Result: %s\n" , test->STEP[step_i].data , output_data, tmpTxt );				
				ReportWrite ( log_buffer );
#endif				
			}
			break;
			
			case CC_GUI_WAIT:
			{
				int   remaining_time = atoi(test->STEP[step_i].data);
				char* timeint        = TimeStr();
				
				// log step description
				sprintf  ( log_buffer , "Step %02d: wait %s msec (start: %s)\n", (step_i+1) , test->STEP[step_i].data , timeint );
				LogWrite(LOG_EVENT, log_buffer );
				
				// wait = sequence of 1 sec waits
				while (    ( (remaining_time - 1000) >  0 )
				        && ( TestExe_Thread_Exit     == 0 ) )    // no need to wait if panel 'X' has been pressed
				{
					Delay ( (double)(1.0) );
					
					remaining_time = remaining_time - 1000;

					sprintf ( log_buffer , "WAIT command: %d s" , (remaining_time/1000) );
					SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , log_buffer );
				}
				
				if ( TestExe_Thread_Exit == 0 )
				{
					Delay ( (double)(remaining_time) / (double)(1000.0) );
				}
				
				SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "" );
				
				test->STEP[step_i].Result = EXECUTED_SUCCESS;
			}
			break;
			
			//---------
			//   REP
			//---------
			
			case CC_REP_NOTE:
				// log step description
				sprintf  ( log_buffer , "Step %02d: NOTE - %s\n", (step_i+1) , test->STEP[step_i].data  );	
				LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				//sprintf  ( rep_buffer , "NOTE - %s", test->STEP[step_i].data );
				sprintf  ( rep_buffer , "\n\n"
				                        "DESCRIPTION: %s\n"
				                        "==============================================================================",
				                        test->STEP[step_i].data);	
				ReportWrite ( rep_buffer );
#endif		
				test->STEP[step_i].Result = EXECUTED_SUCCESS;						
			break;
			
			//---------
			//   MAT REL
			//---------
			case CC_MAT_SWITCH_ON: 		CmdMat_SET_ON  ( test , step_i );	break;
			case CC_MAT_SWITCH_OFF: 	CmdMat_SET_OFF ( test , step_i );	break;
			case CC_REL_SWITCH_ON: 		CmdRel_SET_ON  ( test , step_i );	break;
			case CC_REL_SWITCH_OFF: 	CmdRel_SET_OFF ( test , step_i );	break;
			
			//----------------------------

			default:
				// unexpected step: unexpected port and/or cmd tags
				test->STEP[step_i].Result = NOT_EXECUTED;
				
				sprintf  ( log_buffer , "Step %02d: unexpected\n"
				                        "           port     [%s]\n"
				                        "           cmd      [%s]\n"
				                        "           code     [%d]\n" ,
				                        (step_i+1) , test->STEP[step_i].port , test->STEP[step_i].cmd , CmdCode );
				LogWrite(LOG_EVENT, log_buffer );
			break;
		}
		
		if(strlen(test->STEP[step_i].flagName) > 0)
			IfShMem_Write(&flagOn, ShMem.SIGNAL[signalAddrOffset].address, 1, 1);
		
		dataEnd = clock();
		elapsed_time = (double)(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000 ;
		
		// post delay
		if ( elapsed_time < test->STEP[step_i].delay_ms
			 && ( test->STEP[step_i].delay_ms != 0 )
		     && ( TestExe_Thread_Exit         == 0 ) )    // no need to wait if panel 'X' has been pressed
		{
			Sleep ( test->STEP[step_i].delay_ms - elapsed_time );
		}		
			
		// log step result
		if ( test->STEP[step_i].Result != EXECUTED_SUCCESS )
		{
			sprintf  ( log_buffer , "Step %02d Result: %s\n" , (step_i+1) , GetResultString(test->STEP[step_i].Result) );
			LogWrite(LOG_EVENT, log_buffer );
		}		
		
		// update GUI
		ProcessSystemEvents();
		
		dData += test->STEP[step_i].ramp;
		
		if(strlen(test->STEP[step_i].flagName) > 0)
			IfShMem_Write(&flagOff, ShMem.SIGNAL[signalAddrOffset].address, 1, 1);
	}
	
	strcpy(test->STEP[step_i].data, originalData);
	rampThread--;
	return (0);
}

/*****************************************************************************/
/* outOfRange_Thread: this thread monitor Sh mem address 0x0 to look for     */
/*					   potential out of range values						 */
/*****************************************************************************/
int CVICALLBACK outOfRange_Thread (void *functionData){
	int 			i;
	unsigned int	address = 0, msgType = 0, offset = 0;
	char			message[100] = {0};
	
	outOfRangeThreadIsRunning = 1;
	
	while(outOfRangeThread){
		for (offset = 0; outOfRangeThread && !address; offset += 4){
			if(offset == 4 * OUTOFRANGENADDR)
				offset = 0;
			IfShMem_Read((unsigned char*)&address, OUTOFRANGEFLAG + offset, 4);
			if (address)
				break ;
		}
		memset(message, 0, 100);
		msgType = address % 10;
		address /= 10;
		for (i  = 0; i < ShMem.NumSignals; i++)
			if ( address == ShMem.SIGNAL[i].address )
				break;
		if(i != ShMem.NumSignals && msgType == 1){
			sprintf(message, "WARNING: Sent signal(%s) with value out of range\n", ShMem.SIGNAL[i].name);
			LogWrite(LOG_EVENT,message);
		}
		else if (i != ShMem.NumSignals && msgType == 2){
			sprintf(message, "ERROR: Received signal(%s) with value out of range\n", ShMem.SIGNAL[i].name);
			outOfRangeFlg = 1;
			LogWrite(LOG_EVENT,message);
		}
		address = 0;
		IfShMem_Write((unsigned char*)&address, OUTOFRANGEFLAG + offset, 4, 1);
	}
	outOfRangeThreadIsRunning = 0;
	return (0);
}

/*****************************************************************************/
/* ExecuteSingleTest: execution of a test; returns EXECUTED_SUCCESS/FAULT	 */
/*****************************************************************************/
int TestScript_ExecuteSingleTest ( int test_idx )
{
	int          step_i, CmdCode, CmdRes, TestRes, rampThreadId = 0, sqWaveThreadId = 0;  
	tSingleTest* test = &(TestSc.TEST[test_idx]);     // pointer to the current test
	rampStruct	ramp, sqWave;
	clock_t		dataStart = 0, dataEnd = 0;
	double		elapsed_time = 0;
	
	//----------------------
	// test steps execution
	//----------------------
	for ( step_i=0 ; step_i<test->NumSteps ; step_i++ )
	{		
    
	tTestStep *step = &test->STEP[step_i];
    int serial_to_spi = strcmp(step->port, "SERIAL_TO_SPI") == 0;

		if (!serial_to_spi && step->ramp != 0) {
			ramp.test = test;
			ramp.step_i = step_i;
			rampThread++;
			rampThreadId++;
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE   ,
									   ramp_Thread                   		,
									   &ramp            					,
									   THREAD_PRIORITY_IDLE                ,
									   NULL , EVENT_TP_THREAD_FUNCTION_END ,
									   NULL , CmtGetCurrentThreadID()      ,
									   &rampThreadId                       );
			Delay(0.04);
			continue ;
		}
		
		 else if (!serial_to_spi && step->period > 0) {
			sqWave.test = test;
			sqWave.step_i = step_i;
			sqWaveThread++;
			sqWaveThreadId++;
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE   ,
									   sqWave_Thread                   		,
									   &sqWave            					,
									   THREAD_PRIORITY_IDLE                ,
									   NULL , EVENT_TP_THREAD_FUNCTION_END ,
									   NULL , CmtGetCurrentThreadID()      ,
									   &sqWaveThreadId                       );
			Delay(0.04);
			continue ;
		}
		dataStart = clock();
		// get command code from step tags
		CmdCode = GetCommandCodeFromTags ( test->STEP[step_i].port , test->STEP[step_i].cmd );		
		
		switch ( CmdCode )
		{		
			//-------------------
			//   SHARED MEMORY
			//-------------------
			
			case CC_SHMEM_SET:           CmdShMem_SET         ( test , step_i );   break;
			
			case CC_SHMEM_ASK_CMD:       CmdShMem_ASK_CMD     ( test , step_i );   break;
			
			case CC_SHMEM_GET:           CmdShMem_GET         ( test , step_i );   break;
			
			case CC_SHMEM_CHECK:         CmdShMem_CHECK       ( test , step_i );   break;
			
			case CC_SHMEM_ASK_RSP:       CmdShMem_ASK_RSP     ( test , step_i );   break;
			
			case CC_SHMEM_SET_ALL_DIO:   CmdShMem_SET_ALL_DIO ( test , step_i );   break;
			
					
			//-------------------
			//   DISCRETE 1553
			//-------------------
			
			case EXCALIBUR_SET_PWR_OFF:  CmdExcalibur_SET_PWR_OFF ();   break;
			case EXCALIBUR_SET_PWR_ON:	 CmdExcalibur_SET_PWR_ON ();	break;	
			
			
			//---------
			//   PSU
			//---------
			
			case CC_PSU_PRIMARY_OUTPUT:    			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_OUTPUT:  			CmdPsu_MPMC_OUTPUT  ( test , step_i , PS_SECONDARY ); 	break;

			case CC_PSU_PRIMARY_VOLTAGE:   			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_PRIMARY );   	break;

			case CC_PSU_SECONDARY_VOLTAGE: 			CmdPsu_MPMC_VOLTAGE ( test , step_i , PS_SECONDARY ); 	break;			
			
			case CC_PSU_PRIMARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_PRIMARY );     	break;
			
			case CC_PSU_PRIMARY_CHECK_CURRENT: 		CmdPsu_CHECK_CURRENT ( test , step_i , PS_PRIMARY );	break;		
			
			case CC_PSU_SECONDARY_GET_CURRENT: 		CmdPsu_GET_CURRENT ( test , step_i , PS_SECONDARY );    break;
			
			case CC_PSU_SECONDARY_CHECK_CURRENT: 	CmdPsu_CHECK_CURRENT ( test , step_i , PS_SECONDARY );	break;		

			
			//------------------
			//   OSCILLOSCOPE
			//------------------
			
			case CC_OSC_CONFIG_TIMEBASE:    CmdOsc_CONFIG_TIMEBASE  ( test , step_i );   break;
			
			case CC_OSC_CONFIG_CH:          CmdOsc_CONFIG_CH        ( test , step_i );   break;

		    case CC_OSC_CONFIG_TRIGGER:     CmdOsc_CONFIG_TRIGGER   ( test , step_i );   break;
		    
		    case CC_OSC_INIT_ACQUISITION:   CmdOsc_INIT_ACQUISITION ( test , step_i );   break;
		    
		    case CC_OSC_STOP_ACQUISITION:   CmdOsc_STOP_ACQUISITION ( test , step_i );   break;

		    case CC_OSC_READ_ACQUISITION:   CmdOsc_READ_ACQUISITION ( test , step_i );   break;

			//case CC_OSC_CONFIG_RECALL:      CmdOsc_CONFIG_RECALL    ( test , step_i );   break;			//_AM_

		    case CC_OSC_GET_AMPLITUDE_V:
		    case CC_OSC_GET_FREQ_HZ:
		    case CC_OSC_GET_RISE_TIME_S:
		    case CC_OSC_GET_FALL_TIME_S:
		    case CC_OSC_GET_VOLTAGE_MAX_V:
		    case CC_OSC_GET_VOLTAGE_MIN_V:
		    case CC_OSC_GET_VOLTAGE_AVG_V:
		    case CC_OSC_GET_VOLTAGE_RMS_V:
		    case CC_OSC_GET_VOLTAGE_VPP_V:
		    case CC_OSC_GET_POS_OVERSHOOT_PC:
		    case CC_OSC_GET_NEG_OVERSHOOT_PC:
		    	CmdOsc_GET_MEASUREMENT   ( test , step_i , CmdCode );
		    break;

		    case CC_OSC_CHECK_AMPLITUDE_V:
		    case CC_OSC_CHECK_FREQ_HZ:
		    case CC_OSC_CHECK_RISE_TIME_S:
		    case CC_OSC_CHECK_FALL_TIME_S:
		    case CC_OSC_CHECK_VOLTAGE_MAX_V:
		    case CC_OSC_CHECK_VOLTAGE_MIN_V:
		    case CC_OSC_CHECK_VOLTAGE_AVG_V:
		    case CC_OSC_CHECK_VOLTAGE_RMS_V:
		    case CC_OSC_CHECK_VOLTAGE_VPP_V:
		    case CC_OSC_CHECK_POS_OVERSHOOT_PC:
		    case CC_OSC_CHECK_NEG_OVERSHOOT_PC:
		    	CmdOsc_CHECK_MEASUREMENT ( test , step_i , CmdCode );
		    break;		

			
			//---------
			//   GUI
			//---------
			
			case CC_GUI_POPUP_ACTION:
			{
				int action_res;
				
				// message popup with "PASS"/"FAIL" buttons and without response
				action_res = GenericMessagePopup ( "Manual step" , test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , 0 , 0 , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: manual action "
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data );
				LogWrite(LOG_EVENT, log_buffer );
			}
			break;			
			
			case CC_GUI_POPUP_MEASURE:
			{
				int  action_res;
				char output_data[RESPONSE_SIZE+1] = "";
				
				// message popup with "PASS"/"FAIL" buttons and response
				action_res = GenericMessagePopup ("Manual step", test->STEP[step_i].data ,
								"PASS" , "FAIL" , 0 , output_data , RESPONSE_SIZE , 0 ,
								VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
								
				switch ( action_res )
				{
					case VAL_GENERIC_POPUP_BTN1:   test->STEP[step_i].Result = EXECUTED_SUCCESS;   break;
					case VAL_GENERIC_POPUP_BTN2:   test->STEP[step_i].Result = EXECUTED_FAULT;     break;
					default:                       test->STEP[step_i].Result = NOT_EXECUTED;       break;
				}

				// log step description
				sprintf  ( log_buffer , "Step %02d: Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s]\n" , (step_i+1) , test->STEP[step_i].data , output_data );
				LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				char tmpTxt[10] = "";
				if ( test->STEP[step_i].Result == EXECUTED_SUCCESS )
				{
					strcpy( tmpTxt, "PASS" ); 
				}
				else
				{
					strcpy( tmpTxt, "FAIL" ); 
				}
				sprintf  ( log_buffer , "Manual action\n"
				                        "[%s]\n"
				                        "data inserted by operator:\n"
				                        "[%s] Result: %s\n" , test->STEP[step_i].data , output_data, tmpTxt );				
				ReportWrite ( log_buffer );
#endif				
			}
			break;
			
			case CC_GUI_WAIT:
			{
				int   remaining_time = atoi(test->STEP[step_i].data);
				char* timeint        = TimeStr();
				
				// log step description
				sprintf  ( log_buffer , "Step %02d: wait %s msec (start: %s)\n", (step_i+1) , test->STEP[step_i].data , timeint );
				LogWrite(LOG_EVENT, log_buffer );
				
				// wait = sequence of 1 sec waits
				while (    ( (remaining_time - 1000) >  0 )
				        && ( TestExe_Thread_Exit     == 0 ) )    // no need to wait if panel 'X' has been pressed
				{
					Delay ( (double)(1.0) );
					
					remaining_time = remaining_time - 1000;

					sprintf ( log_buffer , "WAIT command: %d s" , (remaining_time/1000) );
					SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , log_buffer );
				}
				
				if ( TestExe_Thread_Exit == 0 )
				{
					Delay ( (double)(remaining_time) / (double)(1000.0) );
				}
				
				SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "" );
				
				test->STEP[step_i].Result = EXECUTED_SUCCESS;
			}
			break;
			
			
			//---------
			//   REP
			//---------
			
			case CC_REP_NOTE:
				// log step description
				sprintf  ( log_buffer , "Step %02d: NOTE - %s\n", (step_i+1) , test->STEP[step_i].data  );	
				LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT	
				//sprintf  ( rep_buffer , "NOTE - %s", test->STEP[step_i].data );
				sprintf  ( rep_buffer , "\n\n"
				                        "DESCRIPTION: %s\n"
				                        "==============================================================================",
				                        test->STEP[step_i].data);	
				ReportWrite ( rep_buffer );
#endif		
				test->STEP[step_i].Result = EXECUTED_SUCCESS;						
			break;
			
			//---------
			//   MAT REL
			//---------
			case CC_MAT_SWITCH_ON: 		CmdMat_SET_ON  ( test , step_i );	break;
			case CC_MAT_SWITCH_OFF: 	CmdMat_SET_OFF ( test , step_i );	break;
			case CC_REL_SWITCH_ON: 		CmdRel_SET_ON  ( test , step_i );	break;
			case CC_REL_SWITCH_OFF: 	CmdRel_SET_OFF ( test , step_i );	break;
			
			//----------------------------
			
			//SERIAL TO SPI
			case CC_SERIAL_TO_SPI_SET_GPIO:
		        if (step->ramp != 0 || step->period != 0) {
		            LogWrite(LOG_EVENT,"ERROR SERIAL_TO_SPI SET_GPIO requires a one-shot step\n");
		            step->Result = EXECUTED_FAULT;
		        } else {
		            step->Result = SerialToSpi_SetGpio(CFG_FILE_NAME, step->sig_name,
		                                               step->data)
		                           ? EXECUTED_SUCCESS : EXECUTED_FAULT;
		        }
		        break;

			default:
				// unexpected step: unexpected port and/or cmd tags
				test->STEP[step_i].Result = NOT_EXECUTED;
				
				sprintf  ( log_buffer , "Step %02d: unexpected\n"
				                        "           port     [%s]\n"
				                        "           cmd      [%s]\n"
				                        "           code     [%d]\n" ,
				                        (step_i+1) , test->STEP[step_i].port , test->STEP[step_i].cmd , CmdCode );
				LogWrite(LOG_EVENT, log_buffer );
			break;
		}
		dataEnd = clock();
		elapsed_time = (double)(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000 ;
		
		// post delay
		if ( elapsed_time < test->STEP[step_i].delay_ms 
			 && ( test->STEP[step_i].delay_ms != 0 )
		     && ( TestExe_Thread_Exit         == 0 ) )    // no need to wait if panel 'X' has been pressed
		{
			Sleep ( test->STEP[step_i].delay_ms - elapsed_time );
		}		
			
		// log step result
		if ( test->STEP[step_i].Result != EXECUTED_SUCCESS )
		{
			sprintf  ( log_buffer , "Step %02d Result: %s\n" , (step_i+1) , GetResultString(test->STEP[step_i].Result) );
			LogWrite(LOG_EVENT, log_buffer );
		}
		
	}
	// update GUI
	ProcessSystemEvents();


	//-------------------------
	// test result computation
	//-------------------------
	TestRes = EXECUTED_SUCCESS;    // default: PASS
	
	// criteria: if at least one step result is not success, the test is considered failed
	for ( step_i=0 ; step_i<test->NumSteps ; step_i++ )
	{
		if ( test->STEP[step_i].Result != EXECUTED_SUCCESS || outOfRangeFlg == 1)
		{
			TestRes = EXECUTED_FAULT;
			outOfRangeFlg = 0;
		}
	}	

	while (rampThread || sqWaveThread)
		;
	
	return TestRes;
}


/*****************************************************************************/
/* ExecuteSelectedTests: execution of tests selected by operator			 */
/*****************************************************************************/
void ExecuteSelectedTests ( void )
{    
    int test_i, iter_j , num_iterations=0, performed_iterations=0, fatal_error_occurred=0, is_test_selected, test_result, outofrangeId = 1;
	
	outOfRangeThread = 1;
	if (!outOfRangeThreadIsRunning){
		if (OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR)
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE      ,
									   outOfRange_Thread                   ,
									   NULL					               ,
									   THREAD_PRIORITY_IDLE                ,
									   NULL , EVENT_TP_THREAD_FUNCTION_END ,
									   NULL , CmtGetCurrentThreadID()      ,
									   &outofrangeId                       );
		// else if (OUTOFRANGEFLAG == -1)
			//LogWrite("WARNING: no outOfRangeAddress found, out of range values check will be disabled for this execution\n");
	}
	
	// compute the total number of iterations to perform (for progress bar range)
	for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
	{
		GetCtrlVal ( mainHandle , TestSc.TEST[test_i].hChk , &is_test_selected );

		if ( is_test_selected )
		{
			num_iterations = num_iterations + TestSc.TEST[test_i].num_iterations;
		}
		
		// turn off led
		SetCtrlVal ( mainHandle , TestSc.TEST[test_i].hLed , 0 );
	}	
	
	// check that at least one test with one iteration has been selected
	if ( num_iterations == 0 )
	{
		MessagePopup ( "GUI Error" , "Select at least one test with one iteration" );
		
		return;
	}

	SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MIN_VALUE , 0              );
	SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MAX_VALUE , num_iterations );
	SetCtrlVal       ( mainHandle, PNL_MAIN_PROGRESS_BAR , 0 );
	
	// notify test execution start
	SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "Start execution of selected test cases" );		
	
	// for each test loaded from XML test script
	for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
	{
		TestSc.TEST[test_i].Result = NOT_EXECUTED;		
		
		GetCtrlVal ( mainHandle , TestSc.TEST[test_i].hChk , &is_test_selected );		
		
		// if the corresponding checkbox has been selected by operator
		if ( is_test_selected )
		{			
			// default: result is SUCCESS; in case of multiple iterations this variable will be
			// - SUCCESS only if all iterations pass,
			// - FAULT   if at least one iteration fails
			TestSc.TEST[test_i].Result = EXECUTED_SUCCESS;			
			
			// for each iteration
			for ( iter_j=0 ; iter_j<TestSc.TEST[test_i].num_iterations ; iter_j++ )
			{				
				// print header (test id, test name, current iteration)
				sprintf  ( log_buffer , "\n"
				                        "============================================================\n"
				                        "TEST [%s] %s, ITERATION %d\n"
				                        "============================================================\n" ,
				                        TestSc.TEST[test_i].id , TestSc.TEST[test_i].name , (iter_j+1) );
				LogWrite(LOG_EVENT, log_buffer );		
				
#ifdef ENABLE_REPORT				
				ReportWrite ( log_buffer );
#endif				
				
				// execute this iteration
				test_result = TestScript_ExecuteSingleTest ( test_i );				
				
				switch ( test_result )
				{
					case EXECUTED_SUCCESS:
						// green led on
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_ON_COLOR , VAL_GREEN  );
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_CTRL_VAL , 1          );
						
						sprintf  ( log_buffer , "OVERALL TEST ITERATION RESULT: PASS\n" );
						
						//LogWrite ( "OVERALL TEST ITERATION RESULT: PASS\n\n\n" );
						LogWrite(LOG_EVENT, log_buffer );
						
#ifdef ENABLE_REPORT							
						//ReportWrite ( "OVERALL TEST ITERATION RESULT: PASS\n\n\n" );
						ReportWrite ( log_buffer );
#endif						
					break;
					
					case EXECUTED_FAULT:
						// red led on
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_ON_COLOR , VAL_RED    );
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_CTRL_VAL , 1          );

						sprintf  ( log_buffer , "OVERALL TEST ITERATION RESULT: FAIL\n" );				
						
						//LogWrite ( "OVERALL TEST ITERATION RESULT: FAIL\n\n\n" );
						LogWrite(LOG_EVENT, log_buffer );
						
#ifdef ENABLE_REPORT							
						//ReportWrite ( "OVERALL TEST ITERATION RESULT: FAIL\n\n\n" );
						ReportWrite ( log_buffer );
#endif						
						// at least one iteration failed ---> Result is FAULT
						TestSc.TEST[test_i].Result = EXECUTED_FAULT;
					break;
					
					default:
						// red led on
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_ON_COLOR , VAL_YELLOW );
						SetCtrlAttribute ( mainHandle , TestSc.TEST[test_i].hLed , ATTR_CTRL_VAL , 1          );

						sprintf  ( log_buffer , "\n\n"
				                        "============================================================\n"
				                        "OVERALL TEST ITERATION RESULT: UNEXPECTED\n"
				                        "============================================================\n\n\n" 
								 );						
						
						//LogWrite ( "OVERALL TEST ITERATION RESULT: UNEXPECTED\n\n\n" );
						LogWrite(LOG_EVENT, log_buffer );
#ifdef ENABLE_REPORT							
						//ReportWrite ( "OVERALL TEST ITERATION RESULT: UNEXPECTED\n\n\n" );
						ReportWrite ( log_buffer );
#endif						
					break;
				}
				
				// store number of completed iterations (for progress bar)
				performed_iterations++;				
				
				// update progress bar
				SetCtrlVal ( mainHandle, PNL_MAIN_PROGRESS_BAR , performed_iterations );				
				
				// update GUI
				ProcessSystemEvents();		
		
				// if panel 'X' button has been pressed
				if ( TestExe_Thread_Exit )
				{
					// force exit from test execution thread
					iter_j = TestSc.TEST[test_i].num_iterations;
				}				
				
				// management of fatal errors
				if (    ( TestSc.TEST[test_i].Result   != EXECUTED_SUCCESS )
				     && ( TestSc.TEST[test_i].is_fatal != 0                ) )
				{
					// fatal error ---> force test sequence termination
					LogWrite(LOG_EVENT, "FATAL ERROR OCCURRED: TEST EXECUTION ABORTED\n\n\n" );
#ifdef ENABLE_REPORT							
					ReportWrite ( "FATAL ERROR OCCURRED: TEST EXECUTION ABORTED\n\n\n" );
#endif						
					
					MessagePopup ( "Test execution aborted" , "Fatal error occurred" );
					
					// force iteration for exit
					iter_j = TestSc.TEST[test_i].num_iterations;
					
					fatal_error_occurred = 1;
				}				
			}
		}
		
		if (    ( TestExe_Thread_Exit       )            // panel 'X' button has been pressed
		     || ( fatal_error_occurred == 1 ) )          // fatal error occurred
		{
			// force test for exit
			test_i = TestSc.NumTest;
		}
	}	
		
	// notify test execution termination
	SerialToSpi_Close();
	SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "Test execution completed!" );
#ifdef ENABLE_REPORT							
	ReportWrite ( "Test execution completed!\n\n\n" );
#endif		
		
	outOfRangeThread = 0;
	
	while (outOfRangeThreadIsRunning && TestExe_Thread_Exit == 0)
		;
	
}


/**************************************************************************************/
/* TestScript_Load: read XML file and fill test scripts struct;                       */
/*                  if inputXmlFile is empty load the file specified in CFG_FILE_NAME */       
/**************************************************************************************/
int TestScript_Load ( char* inputXmlFile )
{	
	int  res = EXECUTED_SUCCESS;
   	char TestScriptFile[MAX_PATHNAME_LEN] = "";	

	// free previously allocated resources
	TestScript_Deallocate();	
	
	if ( inputXmlFile[0] == '\0' )
	{
		// input file name not specified: load the file specified in CFG_FILE_NAME
		GetPrivateProfileString ( "FILES" , "TestFile" , "" , TestScriptFile , sizeof(TestScriptFile) , CFG_FILE_NAME );
	}
	else
	{
		strcpy ( TestScriptFile , inputXmlFile );
	}	
	
	LogWrite(LOG_EVENT, "\n****************************************************************" );
	sprintf  ( log_buffer , "LoadTestScript: %s ",TestScriptFile );
	LogWrite(LOG_EVENT, log_buffer );	
	LogWrite(LOG_EVENT,"****************************************************************\n");
	
#ifdef ENABLE_REPORT	
	sprintf ( log_buffer, "\n****************************************************************\n"
		                  "LoadTestScript: %s \n"
	                      "P/N [%s]     S/N [%s]     Operator [%s]\n"
						  "****************************************************************\n", 
			TestScriptFile, PartNumber , SerialNumber , OperatorName );
	ReportWrite ( log_buffer );
#endif		
	
	// load test script file
	res = Xml_LoadTestScript ( TestScriptFile , &TestSc );		
	
	// store last successfully loaded test script file
	if ( res == EXECUTED_SUCCESS )
	{
		strcpy ( Last_TestScriptFile , TestScriptFile );
	}
	else
		memset(Last_TestScriptFile, 0, sizeof(Last_TestScriptFile));
	
	return res;	
}


/*****************************************************************************/
/* TestScript_Deallocate: free test scripts struct allocated memory          */
/*****************************************************************************/
void TestScript_Deallocate ( void )
{
	int test_i;	
	
	if ( TestSc.TEST != NULL )
	{
		for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
		{
			if ( TestSc.TEST[test_i].STEP != NULL )
			{
				free ( TestSc.TEST[test_i].STEP );
			}
		}
		
		free ( TestSc.TEST );
	}	
	
	memset ( &TestSc , 0x00 , sizeof(tTestScript) );
}

