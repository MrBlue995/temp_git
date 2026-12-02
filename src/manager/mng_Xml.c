#include "cvixml.h"
#include <ansi_c.h>
#include <formatio.h>
#include "glob_def.h"
#include "GUI.h"
#include "mng_Xml.h"
#include <userint.h>


#include "IfMng_RsCom.h"
#include "IfMng_Arinc429.h"
#include "IfMng_Ethernet.h"
#include "IfMng_Stanag3910.h"

static int panelMode = 0;


		//-------------------
		//   XML UTILITIES
		//-------------------

int	OUTOFRANGEFLAG;
int	OUTOFRANGENADDR;

// IF MANAGER INTEGRATION


int	interfaceIdAddress = 0;
const char         cIsEnabledStr[2][IF_MAX_SIZE_FIELD] = { VAL_DISABLED , VAL_ENABLED };
const unsigned int cIsEnabledVal[2]                 = { C_FALSE      , C_TRUE      };

extern const char         cChecksumAlgoStr[C_ALG_NUM][IF_MAX_SIZE_FIELD];
extern const unsigned int cChecksumAlgoVal[C_ALG_NUM];


extern int  Xml_LoadIfRsCom         ( CVIXMLElement parent , tIfRsCom*   out );
extern int  Xml_LoadIfEthernet         ( CVIXMLElement parent , tIfEthernet*   out );
extern int  Xml_LoadIfArinc429         ( CVIXMLElement parent , tIfArinc429*   out );
extern int  Xml_LoadIfStanag3910       ( CVIXMLElement parent , tIfMS3910*	   out );

extern void Xml_DeallocateIfRsCom   ( tIfEthernet*   );
extern void Xml_DeallocateIfEthernet   ( tIfEthernet*   );
extern void Xml_DeallocateIfArinc429   ( tIfArinc429*   );
extern void Xml_DeallocateIfStanag3910 ( tIfMS3910*     );

static int tabPanel;
static int tabCtrl = 0;


/******************************************************************************************/
/* Xml_GetAttributeValueByTag: given a parent element, searches for the attribute by name */
/*                             and provides the associated string value                   */
/******************************************************************************************/
int Xml_GetAttributeValueByTag ( CVIXMLElement parent , char* input_tag , char* output_value )
{
	int res = 0;
	CVIXMLAttribute loc_attr=0;	
	
	res = CVIXMLGetAttributeByName ( parent   , input_tag  , &loc_attr );
	if (!loc_attr){
		memset(output_value, 0, 50);
		res = 1;
		return res;
	}
	
	res = CVIXMLGetAttributeValue  ( loc_attr , output_value );
	CVIXMLDiscardAttribute(loc_attr);
	return res;
}


/**************************************************************************************/
/* Xml_ConvertStringToUint: searches input_string in stringx array; if found, returns */
/*                          the corresponding unsigned int value in valx array,       */
/*                          otherwise prints an error string                          */
/**************************************************************************************/
unsigned int Xml_ConvertStringToUint ( char*               input_string              ,
									   int                 num_possible_values       ,
                                       const char          stringx[][MAX_SIZE_FIELD] ,
                                       const unsigned int* valx                      )
{
	int i;
	
	for ( i=0 ; i<num_possible_values ; i++ )
	{
		if ( !strcmp ( (const char*)(input_string) , stringx[i] ) )
		{
			return valx[i];
		}
	}
	
	// error: not found matching string
	sprintf  ( log_buffer , "ERROR Xml_ConvertStringToUint: invalid value [%s][%d][%s]" ,
	                                    input_string , num_possible_values , stringx[0] );
	LogWrite(LOG_EVENT, log_buffer );	
	
	return -1;
}

unsigned int IF_Xml_ConvertStringToUint ( char*               input_string              ,
									   int                 num_possible_values       ,
                                       const char          stringx[][IF_MAX_SIZE_FIELD] ,
                                       const unsigned int* valx                      )
{
	int i;
	
	for ( i=0 ; i<num_possible_values ; i++ )
	{
		if ( !strcmp ( (const char*)(input_string) , stringx[i] ) )
		{
			return valx[i];
		}
	}
	
	// error: not found matching string
	sprintf  ( log_buffer , "ERROR Xml_ConvertStringToUint: invalid value [%s][%d][%s]" ,
	                                    input_string , num_possible_values , stringx[0] );
	LogWrite(LOG_EVENT, log_buffer );
	
	return -1;
}


		
/*************************************************************************************/
/* Xml_CreateHexString: creates ASCII string from buffer of hex value                */
/*                      ex.: 0x12 0x13 0x14 ---> "[0x12][0x13][0x14]"                */
/*************************************************************************************/
void Xml_CreateHexString ( unsigned char* input_string , unsigned int num_bytes , char* output_string )
{
	int  i , val;
	char temp[10]="";
	
	output_string[0] = '\0';

	for ( i=0 ; i<num_bytes ; i++ )
	{
		val = (int)input_string[i];
		
		sprintf  ( temp , "[0x%02x]" , val );

		strcat ( output_string , temp );
	}
}

		
		//---------------------------
		//   SHARED MEMORY SIGNALS
		//---------------------------


#define   TAG_SIGNAL_NAME                   "Name"
#define   TAG_SIGNAL_TYPE                   "Type"
#define   TAG_SIGNAL_ADDRESS                "Address"
#define   TAG_SIGNAL_DEFAULT                "Default"
#define   TAG_SIGNAL_MASK                   "Mask"
#define   TAG_SIGNAL_NUM_BYTES              "NumBytes"


const char         cSigTypeStr[C_NUM_SHMEM_TYPES][MAX_SIZE_FIELD] = { VAL_SHMEM_TYPE_BIT, VAL_SHMEM_TYPE_FLG, VAL_SHMEM_TYPE_S08, VAL_SHMEM_TYPE_S16, VAL_SHMEM_TYPE_S32, VAL_SHMEM_TYPE_S64, VAL_SHMEM_TYPE_U08, VAL_SHMEM_TYPE_U16, VAL_SHMEM_TYPE_U24, VAL_SHMEM_TYPE_U32, VAL_SHMEM_TYPE_U64, VAL_SHMEM_TYPE_FLT, VAL_SHMEM_TYPE_DBL, VAL_SHMEM_TYPE_STR, VAL_SHMEM_TYPE_BUF };
const unsigned int cSigTypeVal[C_NUM_SHMEM_TYPES]                 = {   C_SHMEM_TYPE_BIT,   C_SHMEM_TYPE_FLG,   C_SHMEM_TYPE_S08,   C_SHMEM_TYPE_S16,   C_SHMEM_TYPE_S32,   C_SHMEM_TYPE_S64,   C_SHMEM_TYPE_U08,   C_SHMEM_TYPE_U16,   C_SHMEM_TYPE_U24,   C_SHMEM_TYPE_U32,   C_SHMEM_TYPE_U64,   C_SHMEM_TYPE_FLT,   C_SHMEM_TYPE_DBL,   C_SHMEM_TYPE_STR,   C_SHMEM_TYPE_BUF };


/*************************************************************************************/
/* Xml_LogShMemSignals: log shared memory signals struct                             */
/*************************************************************************************/
void Xml_LogShMemSignals ( tSharedMemory* out )
{
	int i;
	
	sprintf  ( log_buffer , "Number of Shared Memory signals: %d" , out->NumSignals );
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<out->NumSignals ; i++ )
	{
		sprintf ( log_buffer , "-   SIGNAL: %d:\n"
                               "-     Name               [%s]\n" 
                               "-     Type               [%d][%s]\n"
                               "-     Address            [0x%08x]\n"
                               "-     Mask               [0x%02x]\n"
                               "-     Num Bytes          [%d]"       ,
									        i                        ,
									        out->SIGNAL[i].name      ,
									        out->SIGNAL[i].type      , cSigTypeStr[out->SIGNAL[i].type] ,
									        out->SIGNAL[i].address   ,
									        out->SIGNAL[i].mask      ,
									        out->SIGNAL[i].num_bytes );
		LogWrite(LOG_EVENT, log_buffer );
	}
}		


/*****************************************************************************/
/* Xml_LoadShMemSignals: read XML file and fill input shmem signals struct   */
/*****************************************************************************/
int Xml_LoadShMemSignals ( char* inputXmlFile , tSharedMemory* out )
{
	int            res = EXECUTED_SUCCESS;
	int            sig_i;
	char           temp_buf[MAX_SIZE_FIELD];
	char			message[100] = {0};
	CVIXMLDocument hDoc;
	CVIXMLElement  hRoot = 0, hSig = 0;
	
  	memset ( out , 0x00 , sizeof(tSharedMemory) );
  	
	OUTOFRANGEFLAG = -1;
	OUTOFRANGENADDR = 0;

	// load test file
	CVIXMLLoadDocument   ( inputXmlFile , &hDoc  );
	CVIXMLGetRootElement ( hDoc         , &hRoot );	
	
	if ( hRoot )
	{		
		CVIXMLGetNumChildElements ( hRoot , &(out->NumSignals) );
		
		if ( out->NumSignals > 0 )
		{		
			// init progress bar
			SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MIN_VALUE , 0               );
			SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MAX_VALUE , out->NumSignals );
			SetCtrlVal       ( mainHandle, PNL_MAIN_PROGRESS_BAR , 0 );
			
			// notify start of read operation
			SetCtrlVal       ( mainHandle, PNL_MAIN_STRINGSTATUS , "Loading ShMem Signals..." );
			
			out->SIGNAL = (tShMemSignal*)malloc ( out->NumSignals * sizeof(tShMemSignal) );
			memset ( out->SIGNAL , 0x00 , (out->NumSignals * sizeof(tShMemSignal)) );

			for ( sig_i=0 ; sig_i<out->NumSignals ; sig_i++ )
			{		
				CVIXMLGetChildElementByIndex ( hRoot , sig_i , &hSig );

				if ( hSig )
				{
					Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_NAME    , temp_buf );
					strcpy ( out->SIGNAL[sig_i].name , temp_buf );
					//Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_NAME    , out->SIGNAL[sig_i].name );

					Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_DEFAULT    , temp_buf );
					strcpy ( out->SIGNAL[sig_i].defaultValue , temp_buf );
					
					Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_TYPE    , temp_buf );
					out->SIGNAL[sig_i].type = Xml_ConvertStringToUint ( temp_buf , C_NUM_SHMEM_TYPES , cSigTypeStr , cSigTypeVal ); 

					Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_ADDRESS , temp_buf );
					Fmt ( &(out->SIGNAL[sig_i].address) , "%x<%s" , temp_buf );
					
					if (OUTOFRANGEFLAG != -1 && out->SIGNAL[sig_i].address >= OUTOFRANGEFLAG && out->SIGNAL[sig_i].address <= OUTOFRANGEFLAG + 4 * OUTOFRANGENADDR){
						sprintf(message, "ERROR: addresses from 0x%x to 0x%x are used for out of range values\n", OUTOFRANGEFLAG, OUTOFRANGEFLAG + 4 * OUTOFRANGENADDR);
						LogWrite(LOG_EVENT,message);
						return (EXECUTED_FAULT);
					}
					//sscanf ( temp_buf , "%x" , &(out->SIGNAL[sig_i].address) );
					
					if (!strcmp(out->SIGNAL[sig_i].name, "outOfRangeAddress")){
						if(!Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_ADDRESS , temp_buf ))
							OUTOFRANGEFLAG = out->SIGNAL[sig_i].address + 2;
						else
							OUTOFRANGEFLAG = -1;
					}
					
					uint8_t	type = (uint8_t)out->SIGNAL[sig_i].type;
					if (type == C_SHMEM_TYPE_U24)
						type++;
					if (type >= C_SHMEM_TYPE_S08 && type <= C_SHMEM_TYPE_DBL)
						IfShMem_Write((unsigned char*)&type, out->SIGNAL[sig_i].address, 1, SM_SEND);

					switch ( out->SIGNAL[sig_i].type )
					{
						case C_SHMEM_TYPE_BIT:
							out->SIGNAL[sig_i].num_bytes = 1;
							// The mask is not currently used
							Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_MASK      , temp_buf );
							Fmt ( &(out->SIGNAL[sig_i].mask      ) , "%x<%s" , temp_buf);
							//sscanf ( temp_buf , "%x" , &(out->SIGNAL[sig_i].mask) );
						break;

					    case C_SHMEM_TYPE_STR:
						case C_SHMEM_TYPE_BUF:
							Xml_GetAttributeValueByTag ( hSig , TAG_SIGNAL_NUM_BYTES , temp_buf );
							Fmt ( &(out->SIGNAL[sig_i].num_bytes ) , "%d<%s" , temp_buf );
							if (!strcmp(out->SIGNAL[sig_i].name, "outOfRangeAddress")){
								OUTOFRANGENADDR = out->SIGNAL[sig_i].num_bytes / 4;
								IfShMem_Write((unsigned char *)&OUTOFRANGENADDR, OUTOFRANGEFLAG - 2, 2 , SM_SEND);
								if (!OUTOFRANGENADDR)
									LogWrite(LOG_EVENT,"WARNING: out of range buffer has no allocated bytes, out of range check will be disabled during execution");
							}
							//sscanf ( temp_buf , "%d" , &(out->SIGNAL[sig_i].num_bytes) );
						break;
		
					    case C_SHMEM_TYPE_FLG:
					    case C_SHMEM_TYPE_S08:
					    case C_SHMEM_TYPE_U08:
							out->SIGNAL[sig_i].num_bytes = 1;
						break;

					    case C_SHMEM_TYPE_S16:
					    case C_SHMEM_TYPE_U16:
							out->SIGNAL[sig_i].num_bytes = 2;
						break;
		
					    case C_SHMEM_TYPE_U24:
							out->SIGNAL[sig_i].num_bytes = 3;
						break;

					    case C_SHMEM_TYPE_S32:
					    case C_SHMEM_TYPE_U32:
					    case C_SHMEM_TYPE_FLT:
							out->SIGNAL[sig_i].num_bytes = 4;
						break;
		
						case C_SHMEM_TYPE_S64:
					    case C_SHMEM_TYPE_U64:
					    case C_SHMEM_TYPE_DBL:
							out->SIGNAL[sig_i].num_bytes = 8;
						break;
					}
				}
				
				if ( (sig_i%20) == 0 )
				{
					SetCtrlVal ( mainHandle, PNL_MAIN_PROGRESS_BAR , sig_i );
				}
				CVIXMLDiscardElement  ( hSig  );
			}
			
			SetCtrlVal ( mainHandle, PNL_MAIN_PROGRESS_BAR , out->NumSignals );

			// notify start of read operation
			SetCtrlVal ( mainHandle, PNL_MAIN_STRINGSTATUS , "ShMem signals loaded" );

			// log signals
			if ( EnableVerboseLog )
			{
				Xml_LogShMemSignals ( out );
			}
		}
		else
		{
			LogWrite(LOG_EVENT, "WARNING Xml_LoadShMemSignals: no signal found" );
		}
	}
	else
	{
		sprintf  ( log_buffer , "ERROR Xml_LoadShMemSignals: cannot access %s configuration file" , inputXmlFile );
		LogWrite(LOG_EVENT, log_buffer );
		
		res = EXECUTED_FAULT;
	}	
		 
	CVIXMLDiscardElement  ( hRoot );
	CVIXMLDiscardDocument ( hDoc  );
	
	return res;	
}


		//-----------------
		//   TEST SCRIPT
		//-----------------


#define   TAG_SCOPE	                        "Scope"  
#define   TAG_TITLE	                        "Title"  
#define   TAG_PART_NUMBER                   "PN"  
#define   TAG_SERIAL_NUMBER                 "SN"  
#define   TAG_OPERATOR_NAME                 "Operator"
#define   TAG_TEST_ID		                "Id"
#define   TAG_TEST_NAME	                    "Name"
#define   TAG_TEST_NUM_ITER                 "NumIterations"
#define   TAG_TEST_IS_FATAL                 "FatalError"
#define   TAG_STEP_PORT                     "Port"
#define   TAG_STEP_COMMAND                  "Cmd"
#define   TAG_STEP_SIG_NAME                 "SignalName"
#define   TAG_STEP_DATA                     "Data"
#define   TAG_STEP_FLAGNAME                 "FlagName"
#define   TAG_STEP_POST_DELAY				"PostDelayMs"
#define	  TAG_STEP_WAITFORMS				"WaitForMs"
#define   TAG_STEP_TOLERANCE				"Tolerance"
#define   TAG_STEP_MAXDATA					"maxData"
#define   TAG_STEP_PERIOD					"Period"
#define   TAG_STEP_RAMP						"Ramp"
#define   TAG_STEP_RMAXVALUE				"MaxValue"
#define   TAG_STEP_POPUP_TEXT               "PopupText"
#define   TAG_STEP_REPORT					"Report"

				
/*************************************************************************************/
/* Xml_LogTestScript: log test script struct                                         */
/*************************************************************************************/
void Xml_LogTestScript ( tTestScript* out )
{
	int i , j;
	
	sprintf  ( log_buffer , "TEST SCRIPT:\n"
	                        "- Scope           [%s]\n"
	                        "- Part Number     [%s]\n"
	                        "- Serial Number   [%s]\n\n"
							"- Number of Tests: %d"    ,
							         out->Scope        ,
							         out->PartNumber   ,
							         out->SerialNumber ,
							         out->NumTest      );
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<out->NumTest ; i++ )
	{
		sprintf ( log_buffer , "-   TEST: %d:\n"
                               "-     Id                 [%s]\n" 
                               "-     Name               [%s]\n" 
                               "-     Num Iterations     [%d]\n"
                               "-     Fatal Error        [%d]\n"
							   "-     Number of Steps:   %d"     ,
									 i                           ,
									 out->TEST[i].id             ,
									 out->TEST[i].name           ,
									 out->TEST[i].num_iterations ,
									 out->TEST[i].is_fatal       ,
									 out->TEST[i].NumSteps       );
		LogWrite(LOG_EVENT, log_buffer );

		for ( j=0 ; j<out->TEST[i].NumSteps ; j++ )
		{
			sprintf ( log_buffer , "-     STEP: %d:\n"
	                               "-       Port               [%s]\n" 
	                               "-       Command            [%s]\n" 
	                               "-       Signal Name        [%s]\n" 
	                               "-       Data               [%s]\n" 
	                               "-       Post Delay Msec    [%d]"   ,
										 j                             ,
										 out->TEST[i].STEP[j].port	   ,
										 out->TEST[i].STEP[j].cmd      ,
										 out->TEST[i].STEP[j].sig_name ,
										 out->TEST[i].STEP[j].data     ,
										 out->TEST[i].STEP[j].delay_ms );
			LogWrite(LOG_EVENT, log_buffer );
		}
	}
}		


/*****************************************************************************/
/* Xml_LoadTestScript: read XML file and fill input test script struct       */
/*****************************************************************************/
int Xml_LoadTestSteps ( CVIXMLElement parent , tSingleTest* test )
{
	int           step_j, res = EXECUTED_SUCCESS;
	char          temp_buf[200]="";
	CVIXMLElement hStep;

	
	//------------------------------
	// test general data management
	//------------------------------
	
	Xml_GetAttributeValueByTag ( parent , TAG_TEST_ID       , test->id   );
	
	Xml_GetAttributeValueByTag ( parent , TAG_TEST_NAME     , test->name );

	Xml_GetAttributeValueByTag ( parent , TAG_TEST_NUM_ITER , temp_buf   );
	sscanf ( temp_buf , "%d" , &(test->num_iterations) );

	Xml_GetAttributeValueByTag ( parent , TAG_TEST_IS_FATAL , temp_buf   );
	sscanf ( temp_buf , "%d" , &(test->is_fatal      ) );
	
	
	//------------
	// test steps
	//------------
	
	// get number of test steps
	CVIXMLGetNumChildElements ( parent , &(test->NumSteps) );

	if ( test->NumSteps > 0 )
	{
		test->STEP = (tTestStep*)malloc ( test->NumSteps * sizeof(tTestStep) );
		memset ( test->STEP , 0x00 , (test->NumSteps * sizeof(tTestStep)) );

		for ( step_j=0 ; step_j<test->NumSteps ; step_j++ )
		{
			CVIXMLGetChildElementByIndex ( parent , step_j , &hStep );

			if ( hStep )
			{
				// load step data
				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_PORT       , test->STEP[step_j].port     );
				
				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_COMMAND    , test->STEP[step_j].cmd      );
																	   
				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_SIG_NAME   , test->STEP[step_j].sig_name );

				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_DATA       , test->STEP[step_j].data     );

				if(Xml_GetAttributeValueByTag ( hStep , TAG_STEP_TOLERANCE  , test->STEP[step_j].tolerance) != 0){
					test->STEP[step_j].tolerance[0] = '0';
					test->STEP[step_j].tolerance[1] = 0;
				}

				if(!Xml_GetAttributeValueByTag ( hStep , TAG_STEP_WAITFORMS , temp_buf ))
					sscanf ( temp_buf , "%u" , &(test->STEP[step_j].waitForMs) );
				else
					test->STEP[step_j].waitForMs = 0;
				
				if (test->STEP[step_j].tolerance[0] == '-')
					return EXECUTED_FAULT;

				if(!Xml_GetAttributeValueByTag ( hStep , TAG_STEP_RAMP , temp_buf ))
					sscanf ( temp_buf , "%lf" , &(test->STEP[step_j].ramp) );
				else
					test->STEP[step_j].ramp = 0;

				if(Xml_GetAttributeValueByTag ( hStep , TAG_STEP_MAXDATA , test->STEP[step_j].maxData ) != 0)
					memset(test->STEP[step_j].maxData, 0, MAX_SIZE_DATA);

				if(Xml_GetAttributeValueByTag ( hStep , TAG_STEP_FLAGNAME , test->STEP[step_j].flagName ) != 0)
					memset(test->STEP[step_j].flagName, 0, MAX_SIZE_NAME);

				if(!Xml_GetAttributeValueByTag ( hStep , TAG_STEP_PERIOD , temp_buf ))
					sscanf ( temp_buf , "%u" , &(test->STEP[step_j].period) );
				else
					test->STEP[step_j].period = 0;
								
				if(!Xml_GetAttributeValueByTag ( hStep , TAG_STEP_RMAXVALUE , temp_buf ))
					sscanf ( temp_buf , "%lf" , &(test->STEP[step_j].rampMaxValue) );
				else
					test->STEP[step_j].rampMaxValue = 0;
				
				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_POST_DELAY , temp_buf );
				sscanf ( temp_buf , "%d" , &(test->STEP[step_j].delay_ms) );
				
#ifdef ENABLE_REPORT	
				temp_buf[0] = 0;
				Xml_GetAttributeValueByTag ( hStep , TAG_STEP_REPORT , temp_buf );
				sscanf ( temp_buf , "%d" , &(test->STEP[step_j].report) );
#endif
			}
			CVIXMLDiscardElement( hStep );
		}
	}
	else
	{
		sprintf  ( log_buffer , "WARNING Xml_LoadTestSteps: no steps found for test id %s" , test->id );
		LogWrite(LOG_EVENT, log_buffer );
	}	
	
	return res;	
}


/*****************************************************************************/
/* Xml_LoadTestScript: read XML file and fill input test script struct       */
/*****************************************************************************/
int Xml_LoadTestScript ( char* inputXmlFile , tTestScript* out )
{
	int            test_i, step_j, res = EXECUTED_SUCCESS;
	char           temp_buf[200]="";
	CVIXMLDocument hDoc;
	CVIXMLElement  hRoot = 0, hTest = 0;


  	memset ( out , 0x00 , sizeof(tTestScript) );  	
  	
	CVIXMLLoadDocument   ( inputXmlFile , &hDoc  );
	CVIXMLGetRootElement ( hDoc         , &hRoot );		

	if ( hRoot )
	{
		// general test session data
		Xml_GetAttributeValueByTag ( hRoot , TAG_SCOPE         , out->Scope        );
		Xml_GetAttributeValueByTag ( hRoot , TAG_TITLE         , out->Title        );
		Xml_GetAttributeValueByTag ( hRoot , TAG_PART_NUMBER   , out->PartNumber   );
		Xml_GetAttributeValueByTag ( hRoot , TAG_SERIAL_NUMBER , out->SerialNumber );
		Xml_GetAttributeValueByTag ( hRoot , TAG_OPERATOR_NAME , out->OperatorName );		
		
		
		
			
		// get number of tests
		CVIXMLGetNumChildElements ( hRoot , &(out->NumTest) );
			
		if ( out->NumTest > 0 )
		{
			// init progress bar
			SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MIN_VALUE , 0            );
			SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MAX_VALUE , out->NumTest );
			SetCtrlVal       ( mainHandle, PNL_MAIN_PROGRESS_BAR , 0 );
			
			// notify start of read operation
			SetCtrlVal       ( mainHandle, PNL_MAIN_STRINGSTATUS , "Loading Test Procedures Data..." );
			
			out->TEST = (tSingleTest*)malloc ( out->NumTest * sizeof(tSingleTest) );
			memset ( out->TEST , 0x00 , (out->NumTest * sizeof(tSingleTest)) );

			for ( test_i=0 ; test_i<out->NumTest ; test_i++ )
			{
				CVIXMLGetChildElementByIndex ( hRoot , test_i , &hTest );

				if ( hTest )
				{
					if ( Xml_LoadTestSteps ( hTest , &(out->TEST[test_i]) ) < 0 )
					{
						res = EXECUTED_FAULT;
					}
				}
				else
				{
					sprintf  ( log_buffer , "ERROR Xml_LoadTestScript: CVIXML error for test %d\n" , test_i );
					LogWrite(LOG_EVENT, log_buffer );
		
					res = EXECUTED_FAULT;
				}
				
				if ( (test_i%10) == 0 )
				{
					SetCtrlVal ( mainHandle, PNL_MAIN_PROGRESS_BAR , test_i );
				}
				CVIXMLDiscardElement  ( hTest );
			}

			// log test script
			if ( EnableVerboseLog )
			{
				Xml_LogTestScript ( out );
			}		
		}
		else
		{
			LogWrite(LOG_EVENT, "WARNING Xml_LoadTestScript: no test found\n" );
		}
	}
	else
	{
		sprintf  ( log_buffer , "ERROR Xml_LoadTestScript: cannot access %s test script file\n" , inputXmlFile );
		LogWrite(LOG_EVENT, log_buffer );
		
		res = EXECUTED_FAULT;
	}			
	
	CVIXMLDiscardElement  ( hRoot );
	CVIXMLDiscardDocument ( hDoc  );	
	
	return res;
}


		//--------------------------
		//   OSCILLOSCOPE PRESETS
		//--------------------------


#define   TAG_OSC_PRESETS                   "OSC_PRESETS"
#define   TAG_OSC_PRESET                    "OSC_PRESET"
#define   TAG_OSC_NAME                      "Name"
#define   TAG_OSC_TIMEBASE_SEC              "TIMEBASE_SEC"
#define   TAG_OSC_CH_1                      "CH1"
#define   TAG_OSC_CH_2                      "CH2"
//#define   TAG_OSC_CH_3                      "CH3"
//#define   TAG_OSC_CH_4                      "CH4"
#define   TAG_OSC_IS_ENABLED                "IsEnabled"
#define   TAG_OSC_VERT_RANGE_VOLT           "Vert_Range_Volt"
#define   TAG_OSC_VERT_OFFSET_VOLT          "Vert_Offset_Volt"
#define   TAG_OSC_TRIGGER                   "TRIGGER"
#define   TAG_OSC_SOURCE                    "Source"
#define   TAG_OSC_LEVEL_VOLT                "Level_Volt"
#define   TAG_OSC_SLOPE_P_N                 "Slope"
#define   TAG_OSC_CH_MATH                   "MATH"
#define   TAG_OSC_MATH_SOURCE_1             "Source1"
#define   TAG_OSC_MATH_SOURCE_2             "Source2"
#define   TAG_OSC_MATH_FUN                  "MathFun"
#define   TAG_OSC_CH_REF_1                  "REF1"
#define   TAG_OSC_CH_REF_2                  "REF2"
#define   TAG_OSC_CH_REF_3                  "REF3"
#define   TAG_OSC_CH_REF_4                  "REF4"

#define   VAL_MATHFUN_ADD                   "ADD"
#define   VAL_MATHFUN_SUB                   "SUB"
#define   VAL_MATHFUN_MUL                   "MUL"
#define   VAL_MATHFUN_DIV                   "DIV"
#define     C_MATHFUN_ADD                   1
#define     C_MATHFUN_SUB                   2
#define     C_MATHFUN_MUL                   3
#define     C_MATHFUN_DIV                   4
#define     C_MATHFUN_NUM					4



/*************************************************************************************/
/* Xml_GetChildElemValueByTag: given a parent element, searches for the child by tag */
/*                             and provides the associated string value              */
/*************************************************************************************/
void Xml_GetChildElemValueByTag ( CVIXMLElement parent , char* input_tag , char* output_value )
{
	CVIXMLElement loc_child=0;
	
	CVIXMLGetChildElementByTag ( parent , input_tag , &loc_child );
	
	CVIXMLGetElementValue      ( loc_child , output_value );
	
	CVIXMLDiscardElement( loc_child );
}

int IF_Xml_GetChildElemValueByTag ( CVIXMLElement parent , char* input_tag , char* output_value )
{
	int res = 0;
	
	CVIXMLElement loc_child=0;
	
	res = CVIXMLGetChildElementByTag ( parent , input_tag , &loc_child );
	
	res = CVIXMLGetElementValue      ( loc_child , output_value );
	
	CVIXMLDiscardElement( loc_child );
	
	return (res);
}




		//--------------------------
		//   SWITCH SIGNALS
		//--------------------------

#define   LBL_PXI_BOARDS                 "PXI_BOARDS"
#define   LBL_BOARD0_NAME                "BOARD_0_NAME"
#define   LBL_BOARD1_NAME                "BOARD_1_NAME"
#define   LBL_BOARD2_NAME                "BOARD_2_NAME"
#define   LBL_BOARD3_NAME                "BOARD_3_NAME"
#define   LBL_SIGNALS                    "SIGNALS"
#define   LBL_SIGNAL                     "SIGNAL"
#define   LBL_NAME                       "NAME"
#define   LBL_DESCRIPTION                "DESCRIPTION"
#define   LBL_TYPE                       "TYPE"
#define   LBL_BOARD						 "BOARD"
#define   LBL_CH_H						 "CH_H"
#define   LBL_CH_L						 "CH_L"
#define   LBL_COM_H                      "COM_H"
#define   LBL_COM_L                      "COM_L"
#define	  LBL_RACU_ID					 "RACU_ID"



#define   VAL_INPUT                      "INPUT"
#define   VAL_OUTPUT                     "OUTPUT"
#define   C_INPUT                       0
#define   C_OUTPUT                      1

#define   VAL_BOARD0                     "0"
#define   VAL_BOARD1                     "1"
#define   VAL_BOARD2                     "2"
#define   VAL_BOARD3                     "3"
#define   VAL_BOARD4                     "4"
#define   C_BOARD0                      0
#define   C_BOARD1                      1
#define   C_BOARD2                      2
#define   C_BOARD3                      3


const char         cTypeStr   [2][MAX_SIZE_FIELD] = { VAL_INPUT   , VAL_OUTPUT   };
const unsigned int cTypeVal   [2]                 = { C_INPUT     , C_OUTPUT     };

const char         cBoardStr  [4][MAX_SIZE_FIELD] = { VAL_BOARD0 , VAL_BOARD1 , VAL_BOARD2 , VAL_BOARD3 }; 
const unsigned int cBoardVal  [4]                 = {   C_BOARD0 ,   C_BOARD1 ,   C_BOARD2 ,   C_BOARD3 };  


/*************************************************************************************/
/* Xml_LogSwiSignal: log switch signal struct                                        */
/*************************************************************************************/
void Xml_LogSwiSignal ( tSwiSignals* out )
{
	int i , j;
	
	sprintf  ( log_buffer , "SWITCH SIGNAL DATA:");
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<out->NumSignals ; i++ )
	{
		sprintf ( log_buffer , "- SIGNAL                    [%d]:\n"
                               "-     Name                  [%s]\n" 
                               "-     Description           [%s]\n"   
							   "-     Type  (0=In/1=Out)    [%d]\n"   
							   "-     Board                 [%d]\n"
							   "-     CH_H                  [%d]\n"
							   "-     CH_L  (255=Not Used)  [%d]\n"
							   "-     COM_H                 [%d]\n"
							   "-     COM_L (255=Not Used)  [%d]\n",
							   i                           ,
							   out->SIGNAL[i].name         ,
							   out->SIGNAL[i].description  ,
							   out->SIGNAL[i].type         ,
							   out->SIGNAL[i].board        ,
							   out->SIGNAL[i].ch_h         ,
							   out->SIGNAL[i].ch_l         ,
							   out->SIGNAL[i].com_h        ,
							   out->SIGNAL[i].com_l			);
		LogWrite(LOG_EVENT, log_buffer );
	}
}	



/*************************************************************************************/
/* Xml_Deallocate: deallocates all structures allocated during XML file read         */
/*************************************************************************************/
void Xml_Deallocate ( void )
{
	
	// IF_DISCRETE_IO
	//Xml_DeallocateIfDiscreteIo ( &IfDiscreteIo );
	
	
	// IF_RSCOM
	Xml_DeallocateIfRsCom      ( &IfRsCom      );
	
	
	// IF_ETHERNET
	Xml_DeallocateIfEthernet   ( &IfEthernet   );
	
	
	// IF_ARINC_429
	Xml_DeallocateIfArinc429   ( &IfArinc429   );
	
	
	// IF_MIL_STD_1553
	//Xml_DeallocateIfStanag3910 ( &IfMS3910     );
	
	
}	


		//----------------
		//   XML LOADER
		//----------------

/*********************************************************************************/
/* Xml_Check: if status!=0 get and print the error string, otherwise do nothing  */
/*********************************************************************************/
int Xml_Check ( CVIXMLStatus status )
{
    int res=0;
    
    if ( status != 0 )
    {
    	char ErrBuffer[ERR_BUFFER_SIZE]="";
    	int  ErrBufferLen=ERR_BUFFER_SIZE;
    	
    	CVIXMLGetErrorString ( status , ErrBuffer , ErrBufferLen );
    	
    	sprintf  ( log_buffer , "ERROR Xml_Check: [%s]" , ErrBuffer );
		LogWrite(LOG_EVENT, log_buffer );
    	
    	res = -1;
    }
    
    return res;
}


/*************************************************************************************/
/* Xml_FileLoad: reads input XML file contents and fills all IF structures           */
/*************************************************************************************/
int Xml_FileLoad ( char* XmlIcdFile )
{
	
	int            res=0;
	CVIXMLDocument currXmlDoc =0;
	CVIXMLElement  XmlRootElem=0;
    char	temp[100] = {0};

	OUTOFRANGENADDR = 0;
    
	sprintf  ( log_buffer , "\nLoading XML file [%s]...\n" , XmlIcdFile );
	LogWrite(LOG_EVENT, log_buffer );

    res += Xml_Check ( CVIXMLLoadDocument   ( XmlIcdFile , &currXmlDoc  ) );

    res += Xml_Check ( CVIXMLGetRootElement ( currXmlDoc , &XmlRootElem ) );
    
    
	if ( res < 0 )
	{
		LogWrite(LOG_EVENT, "ERROR Xml_FileLoad: could not load XML file contents" );
	}
	else
	{
		
		// Deallocate all IF structures
		Xml_Deallocate();
	
	
		// IF_ETHERNET
		Xml_LoadIfRsCom   ( XmlRootElem , &IfRsCom   );
	
	
		// IF_ETHERNET
		Xml_LoadIfEthernet   ( XmlRootElem , &IfEthernet   );
	
	
		// IF_ARINC_429
		//Xml_LoadIfArinc429   ( XmlRootElem , &IfArinc429   );
	

		// IF_MIL_STD_1553
		Xml_LoadIfStanag3910 ( XmlRootElem , &IfMS3910     );

		//out of range address e interface toggles
		if(!IF_Xml_GetChildElemValueByTag ( XmlRootElem , LBL_INTIDADDR , temp ))
			sscanf ( temp , "%x" , &interfaceIdAddress );
		else{
			//LogWrite("\n--------------------\nWARNING: INTERFACEIDADDRESS not found, application won't be able to toggles interfaces with signals\n--------------------\n");
			interfaceIdAddress = -1;
		}
		
		if(!IF_Xml_GetChildElemValueByTag ( XmlRootElem , LBL_OUTADDRSTART , temp )){
			sscanf ( temp , "%x" , &OUTOFRANGEFLAG );
			IfShMem_Read((unsigned char *)&OUTOFRANGENADDR, OUTOFRANGEFLAG, 2);
			if (OUTOFRANGENADDR <= 0)
				//LogWrite("\n--------------------\nWARNING: no bytes allocated for out of range buffer, application won't be able to send out of range signals\n--------------------\n");
			OUTOFRANGEFLAG += 2;
		}
		else{
			//LogWrite("\n--------------------\nWARNING: OUTRANGEADDRSTART not found, application won't be able to send out of range signals\n--------------------\n");
			OUTOFRANGEFLAG = -1;
			OUTOFRANGENADDR = -1;
		}
		
	}
	

	CVIXMLDiscardElement (XmlRootElem);
	CVIXMLDiscardDocument(currXmlDoc );
	XmlRootElem=0;
    currXmlDoc =0;
    
    
    return res;
    
}

	
/*************************************************************************************/
/* Xml_ConvertAsciiToBytes: converts ASCII hex (ex.: "FF1122", len=3) to byte values */
/*                 (ex.: 0xFF 0x11 0x22); out_data is allocated inside this function */
/*************************************************************************************/
int Xml_ConvertAsciiToBytes ( char*           input_string ,
                              unsigned int    num_bytes    ,
                              unsigned char** out_data     )
{
	int  i, temp_val=0;
	char single_byte[3] = { 0x00 , 0x00 , 0x00 };

	if ( num_bytes > 0 )
	{
		// allocate and fill data buffer
		*out_data = (unsigned char*)malloc ( num_bytes * sizeof(unsigned char) );
		memset ( *out_data , 0x00 , (num_bytes * sizeof(unsigned char)) );
	
		for ( i=0 ; i<((strlen(input_string)+1)/3) ; i++ )
		{
			// copy each byte
			memcpy ( single_byte , &(input_string[i*3]) , 2 );
			
			// "FF " ---> 0xFF
			sscanf ( single_byte , "%x" , &temp_val );
			(*out_data)[i] = (unsigned char)temp_val;
		}
	}
	
	return 0;
}

/********************************************************************************/
/* Xml_GetParentN: goes "parent up" numLevels times and returns the element		*/
/********************************************************************************/
CVIXMLElement Xml_GetParentN ( CVIXMLElement  currElem  ,
                               int            numLevels )
{
	int           i=0;
	CVIXMLElement currChild=0, currParent=0;
	
    currChild = currElem;
    for ( i=0 ; i<numLevels ; i++ )
    {
    	CVIXMLGetParentElement ( currChild , &currParent );
    	currChild = currParent;
    }
    
    return currParent;
}


/*********************************************************************************/
/* Xml_AddChild: appends a child to input parent and sets label and string value */
/*********************************************************************************/
void Xml_AddChild ( CVIXMLElement  parent      ,
                    char*          child_label ,
                    char*          child_value ,
                    CVIXMLElement* child       )
{
    CVIXMLNewElement      (  parent , -1 , child_label , child );
	CVIXMLSetElementValue ( *child  , child_value );
}


/*********************************************************************************/
/* Xml_AddComment: appends a comment node after input element                    */
/*********************************************************************************/
void Xml_AddComment ( CVIXMLDocument inputXmlDoc  ,
                      CVIXMLElement  inputXmlElem ,
                      char*          input_text   )
{
	MSXMLObj_IXMLDOMDocument actX_docHandle =0;
	MSXMLObj_IXMLDOMElement  actX_elemHandle=0;
	MSXMLObj_IXMLDOMComment  actX_commHandle=0;
	MSXMLObj_IXMLDOMNode     actX_nodeHandle=0;

	CVIXMLGetDocumentActiveXHandle ( inputXmlDoc  , &actX_docHandle );
	CVIXMLGetElementActiveXHandle  ( inputXmlElem , &actX_elemHandle );

	MSXML_IXMLDOMDocumentcreateComment ( actX_docHandle , NULL, input_text     , &actX_commHandle );
    MSXML_IXMLDOMElementappendChild    ( actX_elemHandle, NULL, actX_commHandle, &actX_nodeHandle );
    
    CA_DiscardObjHandle ( actX_docHandle  );
    CA_DiscardObjHandle ( actX_elemHandle );
    CA_DiscardObjHandle ( actX_commHandle );
    CA_DiscardObjHandle ( actX_nodeHandle );
}


int Xml_LoadLedConfig(const char* inputXmlFile, ControlPanelConfig* out)
{
    int res = 0;
    CVIXMLDocument hDoc;
    CVIXMLElement hRoot = 0, hGroup = 0, hCtrl = 0, hMap = 0;
    int groupCount, ctrlCount, mapCount;;

    memset(out, 0x00, sizeof(ControlPanelConfig));

    CVIXMLLoadDocument(inputXmlFile, &hDoc);
    CVIXMLGetRootElement(hDoc, &hRoot);

    if (!hRoot)
    {
        LogWrite(LOG_EVENT,"ERROR Xml_LoadLedConfig: cannot access XML file\n");
        return -1;
    }

    // Get number of groups
    CVIXMLGetNumChildElements(hRoot, &groupCount);

    for (int g = 0; g < groupCount && g < MAX_GROUPS; g++)
    {
        CVIXMLGetChildElementByIndex(hRoot, g, &hGroup);
        if (!hGroup) continue;

        ControlGroupConfig* grp = &out->groups[out->groupCount++];

        // --- get group attributes ---

		char buf[50] = {0};

		/* name */
		memset(buf, 0, sizeof(buf));
		Xml_GetAttributeValueByTag(hGroup, "name", buf);
		strncpy(grp->name, buf, sizeof(grp->name) - 1);

		/* tabpanel */
		memset(buf, 0, sizeof(buf));
		Xml_GetAttributeValueByTag(hGroup, "tabpanel", buf);
		strncpy(grp->tabpanelName, buf, sizeof(grp->tabpanelName) - 1);
		grp->tabpanelName[sizeof(grp->tabpanelName) - 1] = '\0';

		/* x */
		memset(buf, 0, sizeof(buf));
		Xml_GetAttributeValueByTag(hGroup, "x", buf);
		grp->x = atoi(buf);

		/* y */
		memset(buf, 0, sizeof(buf));
		Xml_GetAttributeValueByTag(hGroup, "y", buf);
		grp->y = atoi(buf);
		

        // Get controls inside the group
        CVIXMLGetNumChildElements(hGroup, &ctrlCount);
        for (int l = 0; l < ctrlCount && l < MAX_CTRLS_PER_GROUP; l++)
        {
            CVIXMLGetChildElementByIndex(hGroup, l, &hCtrl);
            if (!hCtrl) continue;

            ControlConfig* control = &grp->controls[grp->controlCount++];

            // --- name ---
            Xml_GetAttributeValueByTag(hCtrl, "name", control->name);
			
			
            // --- name ---
            Xml_GetAttributeValueByTag(hCtrl, "signalName", control->signalName);

            // --- type ---
            char typeBuf[32] = {0};
            Xml_GetAttributeValueByTag(hCtrl, "type", typeBuf);
			
            char onColorBuf[32] = {0};
            Xml_GetAttributeValueByTag(hCtrl, "oncolor", control->onColor);
			
            char naValueBuf[50] = {0};
			Xml_GetAttributeValueByTag(hCtrl, "naValue", naValueBuf);

			if (naValueBuf[0] != '\0')
			{
			    control->hasNaValue = 1;
			    control->naValue = atoi(naValueBuf);
			}
			else
			{
			    control->hasNaValue = 0;
			    control->naValue = 0;
			}
            if (strcmp(typeBuf, "Numeric") == 0)
                control->type = CTRL_TYPE_NUMERIC;
            else if (strcmp(typeBuf, "Numeric_S08") == 0)
                control->type = CTRL_TYPE_NUMERIC_S08;
            else if (strcmp(typeBuf, "FixedPoint_16") == 0)
                control->type = CTRL_TYPE_CONVERTED_FIXEDPOINT16;
			else if(strcmp(typeBuf, "Text") == 0)
				control->type = CTRL_TYPE_TEXT;
            else
                control->type = CTRL_TYPE_LED; // default/fallback

			// --- Parse <Map> tags if this is a Text control ---
            if (control->type == CTRL_TYPE_TEXT)
            {
                CVIXMLGetNumChildElements(hCtrl, &mapCount);
                for (int m = 0; m < mapCount && m < MAX_TEXT_MAP_ENTRIES; m++)
                {
                    CVIXMLGetChildElementByIndex(hCtrl, m, &hMap);
                    if (!hMap) continue;

                    char valStr[32] = {0};
                    char textStr[MAX_TEXT_LEN] = {0};

                    Xml_GetAttributeValueByTag(hMap, "value", valStr);
                    Xml_GetAttributeValueByTag(hMap, "text", textStr);

                    control->textMap[m].value = (int)strtol(valStr, NULL, 2); // interpret as binary
                    strncpy(control->textMap[m].text, textStr, MAX_TEXT_LEN-1);
                    control->textMapCount++;

                    CVIXMLDiscardElement(hMap);
                }
            }
			
			
            CVIXMLDiscardElement(hCtrl);
        }

        CVIXMLDiscardElement(hGroup);
    }

    CVIXMLDiscardElement(hRoot);
    CVIXMLDiscardDocument(hDoc);

    return res;
}

void GenerateLedGui(int panelHandle, ControlPanelConfig* cfg)
{
    int yOffset = 10;       // vertical spacing
    int xOffset = 0;        // horizontal spacing
    int padding = 3;        // spacing between control and label
    int textPadding = 0;    // spacing between text label and value

    const int COLUMN_SPACING = 90;
    const int MIN_ROW_SPACING = 18;
    const int MAX_ROW_SPACING = 22;
    const int BOTTOM_MARGIN = 10;

    int panelHeight = 0;
    int panelWidth = 0;
    int availableHeight = 0;
    int maxControlsInGroup = 0;
    int MAX_ROWS_PER_COLUMN = 1;
    int spacing = MAX_ROW_SPACING;
	
	// Check if at least one group defines panelName
    panelMode = 0;

	for (int g = 0; g < cfg->groupCount; g++)
	{
	    if (cfg->groups[g].tabpanelName[0] != '\0')
	    {
	        panelMode = 1;
	        break;
	    }
	}

    GetPanelAttribute(panelHandle, ATTR_HEIGHT, &panelHeight);
    GetPanelAttribute(panelHandle, ATTR_WIDTH, &panelWidth);
    // Find the maximum number of controls defined in one group.  This is used to compute the row/column layout dynamically.
    for (g = 0; g < cfg->groupCount; g++)
    {
        if (cfg->groups[g].controlCount > maxControlsInGroup)
        {
            maxControlsInGroup = cfg->groups[g].controlCount;
        }
    }

    if (maxControlsInGroup <= 0) return;

    // Controls start at 35% of panel height
	const float START_Y_PERCENT = 0.425f;

	int baseYStart = yOffset + (int)(panelHeight * START_Y_PERCENT);

    availableHeight = panelHeight - baseYStart - BOTTOM_MARGIN;

    if (availableHeight < MIN_ROW_SPACING)
    {
        availableHeight = MIN_ROW_SPACING;
    }

    // Compute how many rows can fit in one column. The minimum spacing guarantees that controls do not overlap.
    MAX_ROWS_PER_COLUMN = availableHeight / MIN_ROW_SPACING;

    if (MAX_ROWS_PER_COLUMN < 1)
    {
        MAX_ROWS_PER_COLUMN = 1;
    }

    if (MAX_ROWS_PER_COLUMN > maxControlsInGroup)
    {
        MAX_ROWS_PER_COLUMN = maxControlsInGroup;
    }

    /*
        Compute the actual spacing.
        It is limited between MIN_ROW_SPACING and MAX_ROW_SPACING.
    */
    if (MAX_ROWS_PER_COLUMN > 1)
    {
        spacing = availableHeight / (MAX_ROWS_PER_COLUMN - 1);

        if (spacing > MAX_ROW_SPACING)
        {
            spacing = MAX_ROW_SPACING;
        }

        if (spacing < MIN_ROW_SPACING)
        {
            spacing = MIN_ROW_SPACING;
        }
    }
    else
    {
        spacing = MAX_ROW_SPACING;
    }

    int currentX = xOffset + 20;
	
	// TAB TESTING NIU
	if (panelMode == 1)
	{
			
		tabCtrl = NewCtrl(mainHandle, CTRL_TABS, "TestTab", 20,20);

		SetCtrlAttribute(mainHandle, tabCtrl, ATTR_LEFT, 10);
		SetCtrlAttribute(mainHandle, tabCtrl, ATTR_TOP, baseYStart - 25);
		SetCtrlAttribute(mainHandle, tabCtrl, ATTR_WIDTH, (int) (1403 * (panelWidth / 1426.0)));
		SetCtrlAttribute(mainHandle, tabCtrl, ATTR_HEIGHT, (int) (455 * (panelHeight / 814.0)));
	}
	
	char tabName[64];
	int targetPanel = 0;
		
	char createdTabNames[MAX_GROUPS][64] = {0};
	int  createdTabPanels[MAX_GROUPS] = {0};
	int  tabCount = 0;

    for (g = 0; g < cfg->groupCount; g++)
    {
								  
        ControlGroupConfig* grp = &cfg->groups[g];
		

        int baseX = currentX;
        int baseY = 0;
		
		if (grp->tabpanelName[0] != '\0')
		{
		    int foundTab = -1;

		    for (int t = 0; t < tabCount; t++)
		    {
		        if (strcmp(createdTabNames[t], grp->tabpanelName) == 0)
		        {
		            foundTab = t;
		            break;
		        }
		    }

		    if (foundTab >= 0)
		    {
		        targetPanel = createdTabPanels[foundTab];
		    }
		    else
		    {
		        snprintf(tabName, sizeof(tabName), "%s", grp->tabpanelName);

		        InsertTabPage(mainHandle, tabCtrl, tabCount, tabName);
		        GetPanelHandleFromTabPage(mainHandle, tabCtrl, tabCount, &tabPanel);

		        strncpy(createdTabNames[tabCount], grp->tabpanelName, sizeof(createdTabNames[tabCount]) - 1);
		        createdTabPanels[tabCount] = tabPanel;

		        targetPanel = tabPanel;
				currentX = xOffset + 20;
				baseX = currentX;
		        tabCount++;
		    }

		    grp->targetPanelHandle = targetPanel;
		    baseY = grp->y + 35;
		}
		else
		{
		    targetPanel = panelHandle;
		    grp->targetPanelHandle = targetPanel;
		    baseY = baseYStart + grp->y;
		}

		grp->targetPanelHandle = targetPanel;
		
		
        // --- Add group title ---
        //int titleCtrl = NewCtrl(panelHandle, CTRL_TEXT_MSG, grp->name, baseY - 25, baseX);
		int titleCtrl = NewCtrl(targetPanel, CTRL_TEXT_MSG, grp->name, baseY - 25, baseX);
        SetCtrlAttribute(targetPanel, titleCtrl, ATTR_TEXT_COLOR, VAL_WHITE);
        SetCtrlAttribute(targetPanel, titleCtrl, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

        grp->titleCtrlId = titleCtrl;

        SetCtrlAttribute(targetPanel, titleCtrl, ATTR_TEXT_POINT_SIZE, 12);
        SetCtrlAttribute(targetPanel, titleCtrl, ATTR_TEXT_BOLD, 1);

        for (int l = 0; l < grp->controlCount; l++)
        {
            ControlConfig* control = &grp->controls[l];

            int row = l % MAX_ROWS_PER_COLUMN;
            int column = l / MAX_ROWS_PER_COLUMN;

            int top = baseY + (row * spacing);
            int left = baseX + (column * COLUMN_SPACING);

			control->targetPanelHandle = targetPanel;
            switch (control->type)
            {
                case CTRL_TYPE_TEXT:
                {
                    int labelCtrl = NewCtrl(targetPanel, CTRL_TEXT_MSG, control->name, top, left);
                    control->labelTextId = labelCtrl;

                    SetCtrlAttribute(targetPanel, labelCtrl, ATTR_TEXT_COLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, labelCtrl, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

                    int labelWidth = 0;
                    GetCtrlAttribute(targetPanel, labelCtrl, ATTR_WIDTH, &labelWidth);

                    int textLeft = left + labelWidth + textPadding;

                    control->ctrlId = NewCtrl(targetPanel, CTRL_TEXT_MSG, "...", top, textLeft);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_COLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

                    break;
                }

                case CTRL_TYPE_LED:
                {
                    control->ctrlId = NewCtrl(targetPanel, CTRL_ROUND_LED, "", top, left);

                    if (strcmp(control->onColor, "RED") == 0)
                    {
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_OFF_COLOR, VAL_GREEN);
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_ON_COLOR, VAL_RED);
                    } else if (strcmp(control->onColor, "GREEN") == 0)
					{
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_OFF_COLOR, VAL_RED);
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_ON_COLOR, VAL_GREEN);
					} else if (strcmp(control->onColor, "YELLOW") == 0)
					{
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_OFF_COLOR, VAL_GREEN);
                        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_ON_COLOR, VAL_YELLOW);
                    }

                    int ledWidth = 0;
                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &ledWidth);

                    int labelLeft = left + ledWidth + padding;
                    int labelTop = top;

                    int labelCtrl = NewCtrl(targetPanel, CTRL_TEXT_MSG, control->name, labelTop, labelLeft);
                    control->labelTextId = labelCtrl;

                    SetCtrlAttribute(targetPanel, labelCtrl, ATTR_TEXT_COLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, labelCtrl, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

                    break;
                }

                case CTRL_TYPE_NUMERIC:
                {
                    control->ctrlId = NewCtrl(targetPanel, CTRL_NUMERIC, "", top, left);

                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_CTRL_MODE, VAL_INDICATOR);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_PRECISION, 0);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_JUSTIFY, VAL_RIGHT_JUSTIFIED);

                    int height = 0;
                    int width = 0;

                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_HEIGHT, &height);
                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &width);

                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, width - 20);

                    int numWidth = 0;
                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &numWidth);

                    int labelLeft = left + numWidth + padding;
                    int labelTop = top;

                    control->labelTextId = NewCtrl(targetPanel, CTRL_TEXT_MSG, control->name, labelTop, labelLeft);

                    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_COLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

                    break;
                }

                case CTRL_TYPE_NUMERIC_S08:
                {
                    control->ctrlId = NewCtrl(targetPanel, CTRL_STRING, "", top, left);

                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_CTRL_MODE, VAL_INDICATOR);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_COLOR, VAL_BLACK);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_BGCOLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_JUSTIFY, VAL_RIGHT_JUSTIFIED);

                    int height = 0;
                    int width = 0;

                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_HEIGHT, &height);
                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &width);

                    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, width - 20);

                    int ctrlWidth = 0;
                    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &ctrlWidth);

                    int labelLeft = left + ctrlWidth + padding;
                    int labelTop = top;

                    control->labelTextId = NewCtrl(targetPanel, CTRL_TEXT_MSG, control->name, labelTop, labelLeft);

                    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_COLOR, VAL_WHITE);
                    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

                    break;
                }
				case CTRL_TYPE_CONVERTED_FIXEDPOINT16:
				{
				    control->ctrlId = NewCtrl(targetPanel, CTRL_NUMERIC, "", top, left);

				    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_CTRL_MODE, VAL_INDICATOR);

				    if (control->type == CTRL_TYPE_CONVERTED_FIXEDPOINT16)
				    {
				        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_PRECISION, 4);
				    }
				    else
				    {
				        SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_PRECISION, 0);
				    }

				    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_TEXT_JUSTIFY, VAL_RIGHT_JUSTIFIED);

				    int width = 0;

				    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &width);

				    SetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, width - 20);

				    int numWidth = 0;

				    GetCtrlAttribute(targetPanel, control->ctrlId, ATTR_WIDTH, &numWidth);

				    int labelLeft = left + numWidth + padding;
				    int labelTop = top;

				    control->labelTextId = NewCtrl(targetPanel, CTRL_TEXT_MSG, control->name, labelTop, labelLeft);

				    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_COLOR, VAL_WHITE);

				    SetCtrlAttribute(targetPanel, control->labelTextId, ATTR_TEXT_BGCOLOR, VAL_TRANSPARENT);

				    break;
				}

                default:
                    break;
            }
        }
		
		

        int N_columns = (grp->controlCount + MAX_ROWS_PER_COLUMN - 1) / MAX_ROWS_PER_COLUMN;



        currentX = currentX + (int) ((N_columns * COLUMN_SPACING + grp->x) * panelWidth / 1426);
		
		if (grp->x == 0)
		{
        	currentX = currentX - (int) ((N_columns * COLUMN_SPACING) * panelWidth / 1426);
		}
	
    }
}

void ClearLedGui(int panelHandle, ControlPanelConfig* cfg)
{
    for (int g = 0; g < cfg->groupCount; g++)
    {
        ControlGroupConfig* grp = &cfg->groups[g];

        int targetPanel = grp->targetPanelHandle;

        if (targetPanel <= 0)
        {
            targetPanel = panelHandle;
        }

        if (grp->titleCtrlId > 0)
        {
            DiscardCtrl(targetPanel, grp->titleCtrlId);
            grp->titleCtrlId = 0;
        }

        for (int l = 0; l < grp->controlCount; l++)
        {
            ControlConfig* control = &grp->controls[l];

            if (control->ctrlId > 0)
            {
                DiscardCtrl(targetPanel, control->ctrlId);
                control->ctrlId = 0;
            }

            if (control->labelTextId > 0)
            {
                DiscardCtrl(targetPanel, control->labelTextId);
                control->labelTextId = 0;
            }
        }

        grp->targetPanelHandle = 0;
    }

    if (tabCtrl > 0)
    {
        DiscardCtrl(panelHandle, tabCtrl);
        tabCtrl = 0;
    }

    panelMode = 0;
}