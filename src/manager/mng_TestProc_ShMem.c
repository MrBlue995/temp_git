#include <Windows.h>
#include <utility.h>
#include <ansi_c.h>
#include <userint.h>
#include "mng_TestProc.h"
#include "mng_SharedMemory.h"
#include <ctype.h>

char CmdShMem_output_data[RESPONSE_SIZE+1] = "";

		//---------------------------------
		//   COMMAND CODES MANAGEMENT
		//---------------------------------


/*****************************************************************************/
/* CmdShMem_SET: perform CC_SHMEM_SET command code                           */
/*****************************************************************************/
void CmdShMem_SET ( tSingleTest* test , int step_i )
{
	test->STEP[step_i].Result = ShMem_SignalSet ( test->STEP[step_i].sig_name , test->STEP[step_i].data);

	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: set signal [%s] to [%s]" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , test->STEP[step_i].data );
		LogWrite(LOG_EVENT, log_buffer );
	}
}		


/*******************************************************************************/
/* CmdShMem_ASK_CMD: perform CC_SHMEM_ASK_CMD command code (ask CMD parameter) */
/*******************************************************************************/
void CmdShMem_ASK_CMD ( tSingleTest* test , int step_i )
{
	// message popup with "OK" buttons in order to let the operator insert a value
	GenericMessagePopup ( "Manual step", test->STEP[step_i].sig_name ,
		"OK" , 0 , 0 , CmdShMem_output_data , RESPONSE_SIZE , 0 ,
		VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
							
			
	test->STEP[step_i].Result = ShMem_SignalSet ( test->STEP[step_i].sig_name , CmdShMem_output_data );
	
	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: asked signal [%s]\n"
	      	 	                 "data inserted by operator: [%s]\n" ,
	    	                    (step_i+1) , test->STEP[step_i].sig_name , CmdShMem_output_data );
		LogWrite(LOG_EVENT, log_buffer );
	}
}		


/*****************************************************************************/
/* CmdShMem_GET: perform CC_SHMEM_GET command code                           */
/*****************************************************************************/
void CmdShMem_GET ( tSingleTest* test , int step_i )
{
	memset ( CmdShMem_output_data , 0x00 , (RESPONSE_SIZE+1) );
	
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period && test->STEP[step_i].waitForMs > 0){
		sprintf  ( log_buffer , "Step %02d: checking signal [%s] data\n"
		                        "  Waiting for %u Milliseconds" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , test->STEP[step_i].waitForMs );
		LogWrite(LOG_EVENT, log_buffer );
	}

	// pass empty expected data ---> only get, no check
	test->STEP[step_i].Result = ShMem_SignalGet ( test->STEP[step_i].sig_name , NULL , CmdShMem_output_data , test->STEP[step_i].tolerance , test->STEP[step_i].waitForMs);

	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: get signal [%s] data\n"
		                        "  Acquired: [%s]" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , CmdShMem_output_data );
		LogWrite(LOG_EVENT, log_buffer );
	}
}		


/*****************************************************************************/
/* CmdShMem_CHECK: perform CC_SHMEM_CHECK command code                       */
/*****************************************************************************/
void CmdShMem_CHECK ( tSingleTest* test , int step_i )
{
	char rep_buffer[LOG_BUFFER_SIZE];
	
	memset ( CmdShMem_output_data , 0x00 , (RESPONSE_SIZE+1) );
	
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period && test->STEP[step_i].waitForMs > 0){
		sprintf  ( log_buffer , "Step %02d: checking signal [%s] data\n"
		                        "  Expected (from user): [%s]\n"
		                        "  Waiting for %u Milliseconds" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , test->STEP[step_i].data , test->STEP[step_i].waitForMs );
		LogWrite(LOG_EVENT, log_buffer );
	}

	// pass expected data ---> get and check
	test->STEP[step_i].Result = ShMem_SignalGet ( test->STEP[step_i].sig_name , test->STEP[step_i].data , CmdShMem_output_data , test->STEP[step_i].tolerance , test->STEP[step_i].waitForMs );


	// --- FORCE OUTPUT TO UPPERCASE ---
	for (char *p = CmdShMem_output_data; *p; ++p)
	{
	    *p = (char)toupper((unsigned char)*p);
	}
	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: check signal [%s] data\n"
		                        "  Expected: [%s]\n"
		                        "  Acquired: [%s]\n" 
								"  Tolerance [%s]",
		                        (step_i+1) , test->STEP[step_i].sig_name , test->STEP[step_i].data , CmdShMem_output_data , test->STEP[step_i].tolerance );
		LogWrite(LOG_EVENT, log_buffer );
	}
	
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
	
	sprintf  ( rep_buffer , "CHECK - SignalName %s  Expected: [%s]  Acquired: [%s] Result: %s" ,
	            	                test->STEP[step_i].sig_name , test->STEP[step_i].data , CmdShMem_output_data, tmpTxt );
	ReportWrite ( rep_buffer );
#endif	
	
}		


/************************************************************************************/
/* CmdShMem_ASK_RSP: perform CC_SHMEM_ASK_RSP command code (ask RSP value to check) */
/************************************************************************************/
void CmdShMem_ASK_RSP ( tSingleTest* test , int step_i )
{
	char user_data[RESPONSE_SIZE+1] = "";

	memset ( CmdShMem_output_data , 0x00 , (RESPONSE_SIZE+1) );

	// message popup with "OK" buttons in order to let the operator insert a value
	GenericMessagePopup ( "Manual step", test->STEP[step_i].sig_name ,
		"OK" , 0 , 0 , user_data , RESPONSE_SIZE , 0 ,
		VAL_GENERIC_POPUP_BTN1 , VAL_GENERIC_POPUP_NO_CTRL , VAL_GENERIC_POPUP_NO_CTRL );
	
	if ( !test->STEP[step_i].ramp && !test->STEP[step_i].period && test->STEP[step_i].waitForMs > 0 ){
		sprintf  ( log_buffer , "Step %02d: checking signal [%s] data\n"
		                        "  Expected (from user): [%s]\n"
		                        "  Waiting for %u Milliseconds\n" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , user_data , test->STEP[step_i].waitForMs );
		LogWrite(LOG_EVENT, log_buffer );
	}

	// pass expected data ---> get and check
	test->STEP[step_i].Result = ShMem_SignalGet ( test->STEP[step_i].sig_name , user_data , CmdShMem_output_data , test->STEP[step_i].tolerance , test->STEP[step_i].waitForMs );

	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: check signal [%s] data\n"
		                        "  Expected (from user): [%s]\n"
		                        "  Acquired            : [%s]\n" ,
		                        (step_i+1) , test->STEP[step_i].sig_name , user_data , CmdShMem_output_data );
		LogWrite(LOG_EVENT, log_buffer );
	}
}		


/*****************************************************************************/
/* CmdShMem_SET_ALL_DIO: perform CC_SHMEM_SET_ALL_DIO command code           */
/*****************************************************************************/
void CmdShMem_SET_ALL_DIO ( tSingleTest* test , int step_i )
{
	test->STEP[step_i].Result = ShMem_SetAllDiscreteIO ( test->STEP[step_i].data );

	// log step description
	if (!test->STEP[step_i].ramp && !test->STEP[step_i].period){
		sprintf  ( log_buffer , "Step %02d: set all Digital I/O signals to [%s]\n" ,
		                        (step_i+1) , test->STEP[step_i].data );
		LogWrite(LOG_EVENT, log_buffer );
	}
}
