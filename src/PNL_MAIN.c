#include "glob_def.h"
#include "mng_TestProc.h"
#include "mng_SharedMemory.h"
#include "GUI.h"
#include <windows.h>
#include <ansi_c.h>
#include <userint.h>
#include <utility.h>
#include "mng_Xml.h"
#include "IfMng_Arinc429.h"
#include "IfMng_Ethernet.h"
#include "IfManager_MS1553.h"
#include "mng_Ms1553.h"
#include "IfDrv_Excalibur1553.h"
#include "IfDrv_Stanag3910.h"
#include "IfMng_RsCom.h"

#define   LAST_TEST_COLUMN_1		6
#define   LAST_TEST_COLUMN_2		12
#define   LAST_TEST_COLUMN_3        18


// global variables
int TestExe_Thread_Id      = 0;
int TestExe_Thread_Running = 0;
int TestExe_Thread_Exit    = 0;

selected_equipment 	= AIM;   // default value
rt_address			= 1;	 // default value

//prototypes
extern int ApplicationClose  ( void );




/*********************************************************************************/
/* TestExe_Thread: test procedures execution thread                              */
/*********************************************************************************/
static int CVICALLBACK TestExe_Thread (void *functionData)
{
	int test_i, panel=mainHandle;

	TestExe_Thread_Running = 1;
	
	// GUI elements ---> not active
	SetCtrlAttribute ( panel , PNL_MAIN_TEST_START		    , ATTR_DIMMED , 1 );
	SetCtrlAttribute ( panel , PNL_MAIN_LOADTESTFILE		, ATTR_DIMMED , 1 );
	//SetCtrlAttribute ( panel , PNL_MAIN_RELOADTESTFILE		, ATTR_DIMMED , 1 );
	SetCtrlAttribute ( panel , PNL_MAIN_CHECKBOX_ENABLE_ALL , ATTR_DIMMED , 1 );
	
	for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
	{
		if ( TestSc.TEST[test_i].hChk > 0 )
		{
			SetCtrlAttribute ( panel , TestSc.TEST[test_i].hChk , ATTR_DIMMED , 1 );
		}
	}
	
	ProcessSystemEvents();	
	
	// execute tests selected on GUI
	ExecuteSelectedTests();	
	
	// GUI elements ---> active
	SetCtrlAttribute ( panel , PNL_MAIN_TEST_START		    , ATTR_DIMMED , 0 );
	SetCtrlAttribute ( panel , PNL_MAIN_LOADTESTFILE		, ATTR_DIMMED , 0 );
	//SetCtrlAttribute ( panel , PNL_MAIN_RELOADTESTFILE		, ATTR_DIMMED , 0 );
	SetCtrlAttribute ( panel , PNL_MAIN_CHECKBOX_ENABLE_ALL , ATTR_DIMMED , 0 );
	
	for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
	{
		if ( TestSc.TEST[test_i].hChk > 0 )
		{
			SetCtrlAttribute ( panel , TestSc.TEST[test_i].hChk , ATTR_DIMMED , 0 );
		}
	}
	
	ProcessSystemEvents();  	
  	
  	TestExe_Thread_Running = 0;
  	
  	return 0;  	
}


/*********************************************************************************/
/* TestExe_Start: start management of test procedures execution                  */
/*********************************************************************************/
int TestExe_Start ( void )
{	
	// only if not already started...
	if ( TestExe_Thread_Running == 0 )
	{
		// ...reset thread variables...
		TestExe_Thread_Id   = 0;
		TestExe_Thread_Exit = 0;
	
		// ...and start test execution manager thread
		CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
		                                   TestExe_Thread                      ,
		                               	   NULL , THREAD_PRIORITY_IDLE         ,
		                               	   NULL , EVENT_TP_THREAD_FUNCTION_END ,
		                               	   NULL , CmtGetCurrentThreadID()      ,
		                                   &TestExe_Thread_Id                  );
	}	
	
	return 0;	
}


/*********************************************************************************/
/* TestExe_Stop: stop management of test procedures execution                    */
/*********************************************************************************/
int TestExe_Stop ( void )
{  	
  	TestExe_Thread_Exit = 1;  	
  	
  	// wait until task is terminated
  	while ( TestExe_Thread_Running != 0 )
  	{
  		Delay(0.5);
  	}
	
	return 0;	
}

		
/*********************************************************************************/
/* TestStartCallback: callback for START SELECTED TEST button                    */
/*********************************************************************************/
int CVICALLBACK TestStartCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			if (ptW != NULL)
			{
				fclose(ptW);
			}
			ptW = NULL;
			TestExe_Start();
		break;
	}
	
	return 0;
}

		
/*********************************************************************************/
/* TestLedCallback: callback for the generic test case LED                       */
/*********************************************************************************/
int CVICALLBACK TestLedCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{	switch (event)
	{
		case EVENT_LEFT_DOUBLE_CLICK:
		{
			int test_i;
			
			// force a sequence with only the selected test
			for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
			{
				if ( TestSc.TEST[test_i].hChk > 0 )
				{
					if ( control == TestSc.TEST[test_i].hLed )
					{
						SetCtrlVal ( panel , TestSc.TEST[test_i].hChk , 1 );
					}
					else
					{
						SetCtrlVal ( panel , TestSc.TEST[test_i].hChk , 0 );
					}
				}
			}
		
			ProcessSystemEvents();

			TestExe_Start();
		}
		break;
	}
	
	return 0;
}


		//-------------------------
		//   LOAD XML MANAGEMENT   
		//-------------------------


/****************************************************************************/
/* EnableAllCheckBox: enable/disable all checkbox on dynamic GUI		 	*/
/****************************************************************************/
int CVICALLBACK EnableAllCheckBox(int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	int value  = 0;
	int test_i = 0;
	
	switch ( event)
	{
		case EVENT_COMMIT:
		   	
		   	GetCtrlVal ( panel , PNL_MAIN_CHECKBOX_ENABLE_ALL , &value );
			
			for ( test_i=0 ; test_i<TestSc.NumTest ; test_i++ )
			{	    	  
				SetCtrlVal ( panel , TestSc.TEST[test_i].hChk , value ); 
			}
			
			ProcessSystemEvents();
			
		break;
	}			  
			  
	return 0;	  
}


/****************************************************************************/
/* GUI_ClearTest: clear dynamic GUI (discard all controls)					*/
/****************************************************************************/
void GUI_ClearTest ( tTestScript* tsc )
{
	int test_i;
	
	for ( test_i=0 ; test_i<tsc->NumTest ; test_i++ )
	{
		if ( tsc->TEST[test_i].hChk > 0 )
		{
			DiscardCtrl ( mainHandle , tsc->TEST[test_i].hChk );   tsc->TEST[test_i].hChk = 0;
			DiscardCtrl ( mainHandle , tsc->TEST[test_i].hLed );   tsc->TEST[test_i].hLed = 0;  
			DiscardCtrl ( mainHandle , tsc->TEST[test_i].hTxt );   tsc->TEST[test_i].hTxt = 0;			
			
			ProcessSystemEvents();
		}
	}
}

/*****************************************************************************/
/* GUI_LoadTest: update GUI with contents loaded in input test script struct */
/*****************************************************************************/
void GUI_LoadTest ( tTestScript* tsc )
{
	int test_i			= 0;
	int top				= 0;
	int left 			= 0;
	char temp_str[500] 	= "";
	char output_data[RESPONSE_SIZE+1] = "";
	
	// set panel not active
	SetPanelAttribute ( mainHandle , ATTR_DIMMED , 1 );	

#ifdef HEADER_FROM_TEST	
	// set panel header
	sprintf    ( temp_str , "   %s     P/N [%s]     S/N [%s]     Operator [%s]\n" ,
	             tsc->Scope , tsc->PartNumber , tsc->SerialNumber , tsc->OperatorName );
	SetPanelAttribute ( mainHandle , ATTR_TITLE , temp_str ); 
	LogWrite   ( temp_str );
#else
	// set panel header
	sprintf    ( temp_str , "   %s     P/N [%s]     S/N [%s]     Operator [%s]\n" ,
				 tsc->Scope , tsc->PartNumber , tsc->SerialNumber , tsc->OperatorName );
	             // tsc->Scope , PartNumber , SerialNumber , OperatorName );
	SetPanelAttribute ( mainHandle , ATTR_TITLE , temp_str ); 
	LogWrite   ( temp_str );
#endif
	
	// set progress bar range and reset to 0
	SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MIN_VALUE , 0            );
	SetCtrlAttribute ( mainHandle, PNL_MAIN_PROGRESS_BAR , ATTR_MAX_VALUE , tsc->NumTest );
	SetCtrlVal       ( mainHandle, PNL_MAIN_PROGRESS_BAR , 0 );			

	SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "Updating GUI with tests from XML script..." ); 
	
	/*
	// set the panel size according to the number of loaded tests
	if ( tsc->NumTest <= LAST_TEST_COLUMN_1 )	// 22,44,66
	{
		SetPanelAttribute ( mainHandle , ATTR_WIDTH ,  995 );
	}
	else
	if ( tsc->NumTest <= LAST_TEST_COLUMN_2 )
	{
		SetPanelAttribute ( mainHandle , ATTR_WIDTH , 1420 );			//1055
	}
	else
	if ( tsc->NumTest <= LAST_TEST_COLUMN_3 )
	{
		SetPanelAttribute ( mainHandle , ATTR_WIDTH , 1880 );
	}
	else
	{
		SetPanelAttribute ( mainHandle , ATTR_WIDTH , 2340 );
		
		sprintf ( temp_str , "Too many test loaded from XML test script file (max: %d)" , LAST_TEST_COLUMN_3 );

		MessagePopup ( "GUI Error" , temp_str );
	}
	*/
	
	// Handles the case "too many test loaded from XML test script file" in the commented section above, To Be Removed if previous part is uncommented.
	if ( tsc->NumTest > LAST_TEST_COLUMN_3 )
	{
		SetPanelAttribute ( mainHandle , ATTR_WIDTH , 2340 );
		
		sprintf ( temp_str , "Too many test loaded from XML test script file (max: %d)" , LAST_TEST_COLUMN_3 );

		MessagePopup ( "GUI Error" , temp_str );
	}
	
	
	int panelWidth = 0;
	GetPanelAttribute(mainHandle, ATTR_WIDTH, &panelWidth);
	
	int panelHeight = 0;
	GetPanelAttribute(mainHandle, ATTR_HEIGHT, &panelHeight);
	
	int YOffset = (int)(panelHeight * 0.11f);
	
	int startOffset = (int)(panelWidth * 0.35f);

	// load GUI elements (checkbox, led and text) for each test acquired from script
	for ( test_i=0 ; test_i<tsc->NumTest ; test_i++ )
	{
		// update the column
		switch ( test_i )
		{
			case 0                 :   top = YOffset;   left = (int)(panelWidth * 0.35f);   break;    // column 1 <--- test 00...21		505
			case LAST_TEST_COLUMN_1:   top = YOffset;   left = (int)(panelWidth * 0.55f);   break;    // column 2 <--- test 22...43		780
			case LAST_TEST_COLUMN_2:   top = YOffset;   left = (int)(panelWidth * 0.73f);   break;    // column 3 <--- test 44...65	   1055
			case LAST_TEST_COLUMN_3:   top = YOffset;   left = (int)(panelWidth * 0.93f);   break;    // column 3 <--- test 66...	       1333
			break;
		}
		
		sprintf ( temp_str , "[%s] %.50s" , tsc->TEST[test_i].id , tsc->TEST[test_i].name );
		
		tsc->TEST[test_i].hChk = NewCtrl ( mainHandle , CTRL_CHECK_BOX  , ""       , top+3 , left    );							
		tsc->TEST[test_i].hLed = NewCtrl ( mainHandle , CTRL_SQUARE_LED , ""       , top   , left+23 );  
		tsc->TEST[test_i].hTxt = NewCtrl ( mainHandle , CTRL_TEXT_MSG   , temp_str , top+4 , left+49 );  

		SetCtrlAttribute ( mainHandle , tsc->TEST[test_i].hLed , ATTR_CALLBACK_FUNCTION_POINTER , TestLedCallback );
		
		top = top + 25;
		
		// text messages: fixed width
		SetCtrlAttribute ( mainHandle , tsc->TEST[test_i].hTxt , ATTR_TEXT_FONT       , "Lucida Console" );
		SetCtrlAttribute ( mainHandle , tsc->TEST[test_i].hTxt , ATTR_TEXT_POINT_SIZE , 10               );
		SetCtrlAttribute ( mainHandle , tsc->TEST[test_i].hTxt , ATTR_TEXT_COLOR      , 0x00FFFFFF       );

		// update the progress bar
		SetCtrlVal ( mainHandle, PNL_MAIN_PROGRESS_BAR , (test_i+1) );
	}		
	
    // deselect "Enable All" checkbox
    SetCtrlVal ( mainHandle , PNL_MAIN_CHECKBOX_ENABLE_ALL , 0 ); 

	// set panel active
	SetPanelAttribute ( mainHandle , ATTR_DIMMED , 0 );

	ProcessSystemEvents();
}


/*****************************************************************************/
/* TestLoadCallback: callback for LOAD TEST FILE button                      */
/*****************************************************************************/
int CVICALLBACK TestLoadCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
		{
			char *pc, cBuf[MAX_PATHNAME_LEN + 1]="";

			GetPrivateProfileString ( "FILES" , "TestFile" , "" , cBuf , sizeof(cBuf) , CFG_FILE_NAME );
			pc = strrchr ( cBuf , '\\' );

			if ( pc )
			{
				*pc = '\0';
			}

			if ( FileSelectPopup ( cBuf , "*.xml" , "*.xml" , "Load Test File" ,
			                       VAL_LOAD_BUTTON , 0 , 1 , 1 , 0 , cBuf      ) == VAL_EXISTING_FILE_SELECTED)
			{
				// clear main panel from previously loaded test
				SetCtrlVal ( mainHandle , PNL_MAIN_STRINGSTATUS , "Clearing GUI..." ); 
				GUI_ClearTest ( &TestSc );
				
				// load selected XML test script file
				if ( TestScript_Load(cBuf) == EXECUTED_FAULT )
				{
					MessagePopup ( "Load Error" , "Invalid XML test script file" );
					SetCtrlAttribute(mainHandle , PNL_MAIN_TEST_START, ATTR_DIMMED, 1);
				}
				else
				{
					GUI_LoadTest ( &TestSc );
					SetCtrlAttribute(mainHandle , PNL_MAIN_TEST_START, ATTR_DIMMED, 0);
				}

				SetCtrlVal ( panel , PNL_MAIN_STRINGSTATUS , "Idle" );
			}
		}
		break;
	}
	
	return 0;
}

		

/*****************************************************************************/
/* PanelCallback: main panel callback		            					 */
/*****************************************************************************/
int CVICALLBACK PanelCallback (int panel, int event, void *callbackData, int eventData1, int eventData2)
{
	
	switch (event)
	{
		case EVENT_GOT_FOCUS:                          break;
		case EVENT_LOST_FOCUS:                         break;
		case EVENT_CLOSE:        ApplicationClose();   break;
		case EVENT_PANEL_SIZE:
			break;
	}

	return 0;
}

/*****************************************************************************/
/* PanelCallback: main panel callback		            					 */
/*****************************************************************************/
int CVICALLBACK PanelEquipmentCallback (int panel, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_GOT_FOCUS:                          break;
		case EVENT_LOST_FOCUS:                         break;
		case EVENT_CLOSE:   
			firstPanelCloseFlag = 1;    
			QuitUserInterface(0);
			break;
	}

	return 0;
}




/*********************************************************************************/
/* TextBoxCallback: on right double click reset the textbox contents             */
/*********************************************************************************/
int CVICALLBACK TextBoxCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_RIGHT_DOUBLE_CLICK:
			ResetTextBox ( panel , control , "" );
		break;
	}
	
	return 0;
}


/**********************************************************************************/
/* SetLedStatus_POWER: update status of the MPMC PSU Primary/Secondary power led  */
/**********************************************************************************/
void SetLedStatus_POWER ( int psu_num , int input_status )
{
	/*switch ( psu_num )
	{
		case PS_PRIMARY:
			SetCtrlVal ( mainHandle , PNL_MAIN_SVTH_FRONT_BUTTON , input_status );
		break;

		case PS_SECONDARY:
			SetCtrlVal ( mainHandle , PNL_MAIN_SVTH_REAR_BUTTON  , input_status );
	 	break;

		case ALLPSU:
			SetCtrlVal ( mainHandle , PNL_MAIN_SVTH_FRONT_BUTTON , input_status );
			SetCtrlVal ( mainHandle , PNL_MAIN_SVTH_REAR_BUTTON  , input_status );
		break;
	}*/
}

		
/********************************************************************************/
/* SetLedStatus_PSU: update status of the PSU status led                        */
/********************************************************************************/
void SetLedStatus_PSU ( int input_status )
{
	/*switch ( input_status )
	{
		case EXECUTED_SUCCESS:
			SetCtrlAttribute ( mainHandle , PNL_MAIN_LED_PSU , ATTR_ON_COLOR , VAL_GREEN   );					//_AM_     VAL_RED ); 
		  	SetCtrlVal       ( mainHandle , PNL_MAIN_LED_PSU , 1 );											//_AM_  (ON - GREEN)
		break;
		
		case NOT_EXECUTED:
			SetCtrlAttribute ( mainHandle , PNL_MAIN_LED_PSU , ATTR_ON_COLOR , VAL_BLACK   );					//_AM_   
		  	SetCtrlVal       ( mainHandle , PNL_MAIN_LED_PSU , 0 );											//_AM_  (OFF - BLACK)
		break;		

		default:    // EXECUTED_FAIL
			SetCtrlAttribute ( mainHandle , PNL_MAIN_LED_PSU , ATTR_ON_COLOR , VAL_RED  );				//_AM_	VAL_BLACK   ); 
		  	SetCtrlVal       ( mainHandle , PNL_MAIN_LED_PSU , 1 );											//_AM_  (ON - RED)
		break;
	}*/
}

		//------------------------------
		//   PNL_MAIN MENU MANAGEMENT   
		//------------------------------


/*****************************************************************************/
/* MenuQuitCallback: menu File\Quit callback                                 */
/*****************************************************************************/
void CVICALLBACK MenuQuitCallback (int menuBar, int menuItem, void *callbackData, int panel)
{
	ApplicationClose();
}


/*****************************************************************************/
/* LoadSignalsCallback: menu Shared Memory\Load Signals callback             */
/*****************************************************************************/
void CVICALLBACK LoadSignalsCallback (int menuBar, int menuItem, void *callbackData, int panel)
{
	char *pc, cBuf[MAX_PATHNAME_LEN + 1]="";

	GetPrivateProfileString ( "FILES" , "ShMemFile" , "" , cBuf , sizeof(cBuf) , CFG_FILE_NAME );
	pc = strrchr ( cBuf , '\\' );

	if ( pc )
	{
		*pc = '\0';
	}

	if ( FileSelectPopup ( cBuf , "*.xml" , "*.xml" , "Load Shared Memory Signals File" ,
	                       VAL_LOAD_BUTTON , 0 , 1 , 1 , 0 , cBuf      ) == VAL_EXISTING_FILE_SELECTED)
	{
		// load selected XML test script file
		if ( ShMem_LoadSignals(cBuf) == EXECUTED_FAULT )
		{
			MessagePopup ( "Load Error" , "Invalid XML Shared memory file" );
			SetCtrlAttribute(mainHandle , PNL_MAIN_TEST_START, ATTR_DIMMED, 1);
		}
		else
			SetCtrlAttribute(mainHandle , PNL_MAIN_TEST_START, ATTR_DIMMED, 0);
	}
}


/*****************************************************************************/
/* ReloadSignalsCallback: menu Shared Memory\Reload Signals callback         */
/*****************************************************************************/
void CVICALLBACK ReloadSignalsCallback (int menuBar, int menuItem, void *callbackData, int panel)
{
	// reload last successfully loaded XML signals file
	if ( ShMem_LoadSignals(Last_ShMemFile) == EXECUTED_FAULT )
	{
		MessagePopup ( "Reload Error" , "Invalid XML Shared Memory file" );
	}
}


void CVICALLBACK Shmem_Reset(int menubar, int menuItem, void *callbackData, int panel){

	ifShMem_Reset();
	if ( ShMem_LoadSignals(Last_ShMemFile) == EXECUTED_FAULT )
	{
		MessagePopup ( "Reload Error" , "Invalid XML Shared Memory file" );
	}
}


int ChkHandle[ID_IF_NUM] = { 0  ,
							 0       ,
							 0     ,
							 0    ,				
							 0 
						   };

int LedHandle[ID_IF_NUM] = { 0                         , //PNL_MAIN_LED_DISCRETE_IO
							 0       ,
							 0     ,
							 0    ,				
							 0 
						   };


/*
// global variables
int ChkHandle[ID_IF_NUM] = { PNL_MAIN_CHK_DISCRETE_IO  ,
							 PNL_MAIN_CHK_RS_COM       ,
							 PNL_MAIN_CHK_ETHERNET     ,
							 PNL_MAIN_CHK_ARINC_429    ,				
							 PNL_MAIN_CHK_MIL_STD_1553 
						   };

int LedHandle[ID_IF_NUM] = { 0                         , //PNL_MAIN_LED_DISCRETE_IO
							 PNL_MAIN_LED_RS_COM       ,
							 PNL_MAIN_LED_ETHERNET     ,
							 PNL_MAIN_LED_ARINC_429    ,				
							 PNL_MAIN_LED_MIL_STD_1553 
						   };
*/

void Ifdummy_InitGui()
{
	// Dummy init gui function
}


void (*IfInitGUIFun[ID_IF_NUM]) ( void ) = {
	 Ifdummy_InitGui ,
	 Ifdummy_InitGui      ,
	 Ifdummy_InitGui, //IfEthManager_InitGUI        ,
	 Ifdummy_InitGui       ,
	 Ifdummy_InitGui     
};

/********************************************************************************/
/* InitGUI: update GUI with information read from XML file                      */
/********************************************************************************/
void InitGUI ( void )
{
	int if_i;
	
	for ( if_i=0 ; if_i<ID_IF_NUM ; if_i++ )
	{
		(*IfInitGUIFun[if_i])();
	}
}
/********************************************************************************/
/* SetIfLedStatus: set an IF led off/on green/on red             				*/
/********************************************************************************/
void SetIfLedStatus ( int if_id , int status )
{
	/*switch ( status )
	{
	case IF_LED_OFF:
		SetCtrlVal       ( mainHandle , LedHandle[if_id] , 0 );
		SetCtrlVal       ( mainHandle , ChkHandle[if_id] , 0 );
	break;
	
	case IF_LED_ON_OK:
		SetCtrlAttribute ( mainHandle , LedHandle[if_id] , ATTR_ON_COLOR , VAL_GREEN );
		SetCtrlVal       ( mainHandle , LedHandle[if_id] , 1 );
		SetCtrlVal       ( mainHandle , ChkHandle[if_id] , 1 );
	break;
	
	case IF_LED_ON_FAIL:
		SetCtrlAttribute ( mainHandle , LedHandle[if_id] , ATTR_ON_COLOR , VAL_RED   );
		SetCtrlVal       ( mainHandle , LedHandle[if_id] , 1 );
		SetCtrlVal       ( mainHandle , ChkHandle[if_id] , 1 );
	break;
	
	default:
		LogWrite ( "ERROR SetIfLedStatus: invalid input parameter" );
	break;
	}*/
	
	ProcessSystemEvents();
}


void CVICALLBACK LoadInterfaceXMLCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	
		char cBuf[MAX_PATHNAME_LEN] = "";
		
		if ( FileSelectPopup ( ".\\" , "*.xml" , "*.xml" , "Load IF Protocol File" ,
		                       VAL_LOAD_BUTTON , 0 , 1 , 1 , 0 , cBuf              ) == VAL_EXISTING_FILE_SELECTED )
		{
			SetPanelAttribute ( panel , ATTR_DIMMED , 1 );
			ProcessSystemEvents();
		
			// stop interface managers
			IfRsComManager_Stop();
			IfEthManager_Stop();
			IfA429Manager_Stop();
			MS1553Manager_Stop();

			// clear textbox
			ResetTextBox ( panel , PNL_MAIN_TEXTBOX , "" );
		
			Delay(0.5);

			// load selected XML test script file
			if ( Xml_FileLoad(cBuf) < 0 )
			{
				MessagePopup ( "Load Error" , "Invalid IF Protocol file" );
			}
			else
			{
				// update GUI with XML contents
				InitGUI();
			}

			SetPanelAttribute ( panel , ATTR_DIMMED , 0 );
			ProcessSystemEvents();
		}
}

int CVICALLBACK LoadEquipment (int panel, int control, int event,
							   void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
		// 1. Stop user interface
		
		QuitUserInterface(0);

			break;
	}
	return 0;
}

int CVICALLBACK SelectEquipment (int panel, int control, int event,
                                 void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_COMMIT:
        {
            int selectedOption = 0;
            GetCtrlVal(panel, control, &selectedOption);  // Get selected item from ring

            // Cast the value to enum
            selected_equipment = (EquipmentType)selectedOption;
            break;
        }

        case EVENT_TIMER_TICK:
            // Optional: add timer-related code here
            break;
    }

    return 0;
}


int CVICALLBACK Ms1553SwitchCallback (int panel, int control, int event,
									  void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
		{
            int chk_val = 0;
            // Read the current control value (checkbox, button, etc.)
            GetCtrlVal(panel, control, &chk_val);

            if (chk_val == 0)
            {
                MS1553Manager_Stop();
            }
            else
            {
                MS1553Manager_Start();
            }
		}

			break;
	}
	return 0;
}

int CVICALLBACK EthernetSwitchCallback (int panel, int control, int event,
										void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
        {
            int chk_val = 0;
            // Read the current control value (checkbox, button, etc.)
            GetCtrlVal(panel, control, &chk_val);

            if (chk_val == 0)
            {
                IfEthManager_Stop();
            }
            else
            {
                IfEthManager_Start();
            }
        }

			break;
	}
	return 0;
}

int CVICALLBACK ArincSwitchCallback (int panel, int control, int event,
									 void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
        {
            int chk_val = 0;
            // Read the current control value (checkbox, button, etc.)
            GetCtrlVal(panel, control, &chk_val);

            if (chk_val == 0)
            {
                IfA429Manager_Stop();
            }
            else
            {
                IfA429Manager_Start();
            }
        }

			break;
	}
	return 0;
}

void CVICALLBACK LoadGUIXMLCallback (int menuBar, int menuItem, void *callbackData,
									 int panel)
{
			
	char *pc, cBuf[MAX_PATHNAME_LEN + 1]="";

			GetPrivateProfileString ( "FILES" , "TestFile" , "" , cBuf , sizeof(cBuf) , CFG_FILE_NAME );
			pc = strrchr ( cBuf , '\\' );

			if ( pc )
			{
				*pc = '\0';
			}

			if ( FileSelectPopup ( cBuf , "*.xml" , "*.xml" , "Load GUI File" ,
			                       VAL_LOAD_BUTTON , 0 , 1 , 1 , 0 , cBuf      ) == VAL_EXISTING_FILE_SELECTED)
			{
				// clear previously loaded panelconfiguration
				ClearLedGui(mainHandle, &PanelConfig);
				
				// load selected XML test script file
				if ( Xml_LoadLedConfig(cBuf, &PanelConfig) == EXECUTED_FAULT )
				{
					MessagePopup ( "Load Error" , "Invalid XML LED GUI file" );
				}
				else
				{
					GenerateLedGui(mainHandle, &PanelConfig);
				}

				SetCtrlVal ( panel , PNL_MAIN_STRINGSTATUS , "LED GUI Loaded" );
			}
}

void CVICALLBACK MenuCallback (int menuBar, int menuItem, void *callbackData, int panel)
{
	int isChecked = 0;
	
	GetMenuBarAttribute(menuBar, menuItem, ATTR_CHECKED, &isChecked);
	
	SetMenuBarAttribute(menuBar, menuItem, ATTR_CHECKED, !isChecked);
	
}

int CVICALLBACK RsSwitchCallback (int panel, int control, int event,
								  void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
        {
            int chk_val = 0;
            // Read the current control value (checkbox, button, etc.)
            GetCtrlVal(panel, control, &chk_val);

            if (chk_val == 0)
            {
                IfRsComManager_Stop();
            }
            else
            {
                IfRsComManager_Start();
            }
        }

			break;
	}
	return 0;
}
