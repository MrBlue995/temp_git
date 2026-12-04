// Includes
#include <windows.h>
#include <cviauto.h>
#include <ansi_c.h>
#include <userint.h>
#include <utility.h>

#include "glob_def.h"
#include "GUI.h"
#include "mng_SharedMemory.h"
#include "mng_TestProc.h"
#include "drv_SharedMemory.h"
#include "mng_Xml.h"
#include "IfMng_Arinc429.h"
#include "IfMng_Ethernet.h"
#include "IfManager_MS1553.h"
#include "IfMng_RsCom.h"
#include "mng_Ms1553.h"


// External Functions (UI Panel Close Handlers)
extern int ClosePNLR1(void);   
extern int ClosePNLR2(void);   
extern int ClosePNLR3(void);  
extern int ClosePNLR4(void);   
extern int ClosePNLR5(void);   
extern int ClosePNLR6(void);   

// Dummy Start/Stop Functions (Used as placeholders for unimplemented interfaces)
int dummy_start(void) { return 0; }
int dummy_stop(void)  { return 0; }

// Global Function Pointers for Interface Managers
int (*IfStartFun[ID_IF_NUM])(void) = {
    dummy_start,
    IfRsComManager_Start,
	IfEthManager_Start,
    IfA429Manager_Start,
	MS1553Manager_Start // IfMS1553Manager_Start, IfMS3910Manager_Start,
};

int (*IfStopFun[ID_IF_NUM])(void) = {
    dummy_stop,
    IfRsComManager_Stop,
	IfEthManager_Stop,
    IfA429Manager_Stop,
 	MS1553Manager_Stop// IfMS1553Manager_Stop, IfMS3910Manager_Stop,
};

firstPanelCloseFlag = 0;

// Globals
extern int ChkHandle[ID_IF_NUM];

int interfaceToggleThreadI          = 0;   // Exit flag for interface toggle thread
int interfaceToggleThreadIsRunning  = 0;   // Indicates if toggle thread is active
void InitGUI ( void );		

// Application Lifecycle
int ApplicationClose(void);

// External Dependencies
extern int  TestExe_Stop(void);
extern void GUI_LoadTest(tTestScript* tsc);  

// ReadOptions: Reads application options from configuration file and initializes globals
void ReadOptions(void)
{	
    char strOption[300] = "";

    GetPrivateProfileString("OPTIONS", "VerboseLog", "0",
                            strOption, sizeof(strOption), CFG_FILE_NAME);
    EnableVerboseLog = atoi(strOption);	

    GetPrivateProfileString("OPTIONS", "PartNumber", "204579V01",
                            strOption, sizeof(strOption), CFG_FILE_NAME);
    strcpy(PartNumberOption, strOption);

    GetPrivateProfileString("OPTIONS", "OperatorName", "",
                            strOption, sizeof(strOption), CFG_FILE_NAME);
    strcpy(OperatorNameOption, strOption);
	
	// IF MANAGER OPTIONS

    GetPrivateProfileString("OPTIONS", "ViewBM", "0", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    ViewBM = atoi(strOption);	

    GetPrivateProfileString("OPTIONS", "SubAddressContinuous", "-1", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    SubAddressContinuous = atoi(strOption);	

    // --- Auto-start Interfaces ---
    GetPrivateProfileString("OPTIONS", "AutoStart_Ethernet", "0", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    AutoStart[ID_IF_ETHERNET] = atoi(strOption);

    GetPrivateProfileString("OPTIONS", "AutoStart_Arinc429", "0", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    AutoStart[ID_IF_ARINC_429] = atoi(strOption);

    GetPrivateProfileString("OPTIONS", "AutoStart_MilStd1553", "0", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    AutoStart[ID_IF_MIL_STD_1553] = atoi(strOption);

    // --- Default ICD File ---
    GetPrivateProfileString("FILES", "IcdFile", "", strOption,
                            sizeof(strOption), CFG_FILE_NAME);
    strcpy(DefaultXmlIcdFile, strOption);	
}


// RequestInfoSessionTest : Requests user input for session test information (P/N, S/N, Operator). Uses a popup dialog and validates input as alphanumeric and non-empty.
int RequestInfoSessionTest(char *output_data, int index)
{
    int Result       = NOT_EXECUTED;
    int action_res;
    int LoopContinue = 1;
    int i;
	
    const char RequestInfo[3][20] = {
        "Insert P/N",
        "Insert S/N",
        "Insert Operator"
    };   
	
    while (LoopContinue)
    {
        // Show popup requesting info
        action_res = GenericMessagePopup("Request Info Data Test",
                                         RequestInfo[index],
                                         "ENTER", 0, 0,
                                         output_data, RESPONSE_SIZE, 0,
                                         VAL_GENERIC_POPUP_BTN1,
                                         VAL_GENERIC_POPUP_NO_CTRL,
                                         VAL_GENERIC_POPUP_NO_CTRL);

        switch (action_res)
        {
            case VAL_GENERIC_POPUP_BTN1:
                Result = EXECUTED_SUCCESS;
                break;
            default:
                Result = NOT_EXECUTED;
                break;
        }

        // Validate input: must be non-empty and alphanumeric
        for (i = 0; isalnum(output_data[i]); i++)
            ;
        
        if (strlen(output_data) == 0)
        {
            	LogWrite(LOG_EVENT,"The information request is mandatory. Please insert information request.");
        }
        else if (i != strlen(output_data))
        {
            	LogWrite(LOG_EVENT,"Please insert only alphanumeric characters.");
        }
        else
        {
            LoopContinue = 0;			
        }
    }
	
    return Result;
}

int LoadSelectedEquipmentGUI(void)
{
    char xmlPath[MAX_PATHNAME_LEN + 1] = "";

    // 1. Load LEDFile full path directly from INI file
    GetPrivateProfileString("FILES", "LEDFile", "", xmlPath, sizeof(xmlPath), CFG_FILE_NAME);

    // 2. Check if file path exists
    if (strlen(xmlPath) == 0)
    {
        return -1;
    }

    // 3. Clear previously loaded configuration
    ClearLedGui(mainHandle, &PanelConfig);

    // 4. Load the XML file
    if (Xml_LoadLedConfig(xmlPath, &PanelConfig) == EXECUTED_FAULT)
    {
        char errMsg[256];
        sprintf(errMsg, "Failed to load XML file: %s", xmlPath);
        return -1;
    }

    // 5. Generate GUI from loaded configuration
    GenerateLedGui(mainHandle, &PanelConfig);

    // 6. Update status string
    SetCtrlVal(mainHandle, PNL_MAIN_STRINGSTATUS, "LED GUI Loaded");

    return 0;
}



// ApplicationInit
int ApplicationInit(char *argv[])
{
    int res = EXECUTED_SUCCESS;
    int if_i;

    // 1. Create synchronization primitives
    int res_new_lock = CmtNewLock(NULL, 0, &lockHandle);

    // 2. Set process and thread priorities
    SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);              // App priority: HIGH
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);     // GUI thread: ABOVE NORMAL

    // 3. Configure COM threading model for ActiveX usage
    unsigned int threadStyle = COINIT_APARTMENTTHREADED;
    CA_InitActiveXThreadStyleForCurrentThread(0, threadStyle);

    // 4. Initialize CVI runtime environment
    if (InitCVIRTE(0, argv, 0) == 0)
    {
        	LogWrite(LOG_EVENT,"ERROR ApplicationInit: InitCVIRTE error (ret=0)");
        return EXECUTED_FAULT;
    }
	
	// 4.5 Select the equipment
	equipmentHandle = LoadPanel   (0, GUI_PATH "GUI.uir", PNL_EQP);
    DisplayPanel(equipmentHandle);
    RunUserInterface();
	HidePanel(equipmentHandle);
	
	if (firstPanelCloseFlag == 1) return -1;

    // 5. Load GUI panels and menus
    mainHandle   = LoadPanel   (mainHandle, GUI_PATH "GUI.uir", PNL_MAIN);
    menuHandle   = LoadMenuBar (menuHandle, GUI_PATH "GUI.uir", MENU);
	
	// 5.5 Load the Equipment specific GUI 
	LoadSelectedEquipmentGUI();	

    if ((mainHandle < 0) || (menuHandle < 0))
    {
        	LogWrite(LOG_EVENT,"ERROR ApplicationInit: LoadPanel error (handle<0)");
        return EXECUTED_FAULT;
    }

    // 6. Load configuration files
    ReadOptions();

    // 7. Display main panel
    DisplayPanel(mainHandle);
	
    // 8. Load shared memory signals from XML
    if (ShMem_LoadSignals("") != EXECUTED_SUCCESS)
    {
        	LogWrite(LOG_EVENT,"ERROR: invalid Shared memory xml file");
        SetCtrlAttribute(mainHandle, PNL_MAIN_TEST_START, ATTR_DIMMED, 1);
    }

	
	
#ifndef HEADER_FROM_TEST
    // 9. Request mandatory session information (PN, SN, Operator)
    int Result = EXECUTED_SUCCESS;

    if (strlen(PartNumberOption) == 0)
        Result = RequestInfoSessionTest(PartNumber, P_N);
    else
        strcpy(PartNumber, PartNumberOption);

    // Result = RequestInfoSessionTest(SerialNumber, S_N);

    if (strlen(OperatorNameOption) == 0)
        Result = RequestInfoSessionTest(OperatorName, OPERATOR);
    else
        strcpy(OperatorName, OperatorNameOption);
#endif
	

    // 10. Load default test script
    if (TestScript_Load("") == EXECUTED_FAULT)
    {
        	LogWrite(LOG_EVENT,"ERROR: invalid Test xml file");
        SetCtrlAttribute(mainHandle, PNL_MAIN_TEST_START, ATTR_DIMMED, 1);
    }
    else
    {
        GUI_LoadTest(&TestSc);
    }

    SetCtrlVal(mainHandle, PNL_MAIN_STRINGSTATUS, "Idle");

    // 12. Load IF Manager options and default ICD file
    Xml_FileLoad(DefaultXmlIcdFile);
	
	InitGUI();	

    // 13. Start/Stop interfaces based on AutoStart[]
    for (if_i = 0; if_i < ID_IF_NUM; if_i++)
    {
        if (AutoStart[if_i])
            (*IfStartFun[if_i])();
        else
            (*IfStopFun[if_i])();
    }
	
	SetPanelAttribute(mainHandle, ATTR_SIZABLE, 1);
	
    return res;
}

// ApplicationClose: Perform cleanup and shutdown operations
int ApplicationClose(void)
{
    // 1. Stop user interface
    QuitUserInterface(0);

    // 2. Stop InterfaceToggle_Thread
    interfaceToggleThreadI = 1;                   // Signal thread to stop
    while (interfaceToggleThreadIsRunning)        // Busy wait until it exits
        ;

    // 3. Stop all interface managers
    IfEthManager_Stop();
    IfA429Manager_Stop();
    MS1553Manager_Stop();

    // 4. Dim GUI to indicate shutdown
    SetPanelAttribute(mainHandle, ATTR_DIMMED, 1);
    ProcessSystemEvents();

    // 5. Stop test execution thread
    TestExe_Stop();

    // 7. Finalize logs
    LogClose();

    // 8. Free allocated resources
    Xml_Deallocate();
    ShMem_Deallocate();
    TestScript_Deallocate();

    // 9. Close shared memory interface
    IfShMem_Close();

    // 10. Discard synchronization primitives
    int res_discard_lock = CmtDiscardLock(lockHandle);

    return 0;
}

// InterfaceToggle_Thread: Toggles an interface based on shared memory control
/* Logic:                                                                       */
/*   - Wait until shared memory is ready                                        */
/*   - Continuously read interface toggle commands                              */
/*   - Start/stop interfaces according to control values                        */
int CVICALLBACK InterfaceToggle_Thread(void *functionData)
{
    unsigned char interfaceToggleID = 0;
    unsigned char interfaceToggleEn = 0;
    unsigned char buffer[5] = {0};
    unsigned int interfaceToggleMs = 0;

    interfaceToggleThreadIsRunning = 1;

    /* Main loop: check for interface toggle commands */
    while (!interfaceToggleThreadI)
    {
        /* Read interface ID */
        IfShMem_Read(&interfaceToggleID, interfaceIdAddress + 1, 1);
        if (!interfaceToggleID)
            continue;

        Delay(0.25);

        /* Read timing/control parameters */
        IfShMem_Read(buffer, interfaceIdAddress + 3, 4);
        memcpy(&interfaceToggleMs, buffer, 4);

        interfaceToggleEn = interfaceToggleMs % 10;

        if (interfaceToggleID >= 1 && interfaceToggleID <= 5)
        {
            /* Execute start/stop */
            if (interfaceToggleEn == 1)
                IfStartFun[interfaceToggleID - 1]();
            else if (interfaceToggleEn == 2)
                IfStopFun[interfaceToggleID - 1]();
            else
                continue;

            /* Apply temporary toggle if timing > 0 */
            if (interfaceToggleMs / 10 > 0)
            {
                Sleep(interfaceToggleMs / 10);

                if (interfaceToggleEn == 1)
                    IfStopFun[interfaceToggleID - 1]();
                else if (interfaceToggleEn == 2)
                    IfStartFun[interfaceToggleID - 1]();
            }

            /* Reset shared memory control fields */
            interfaceToggleID = 0;
            memset(buffer, 0, 4);
            IfShMem_Write(&interfaceToggleID, interfaceIdAddress + 1, 1, 1);
            IfShMem_Write(buffer, interfaceIdAddress + 3, 4, 1);
        }
    }

    interfaceToggleThreadIsRunning = 0;
    return 0;
}


// main
/*    Steps:                                                                    */
/*   - Initialize application                                                   */
/*   - Schedule background interface toggle thread                              */
/*   - Run user interface                                                       */
/*   - Clean up GUI resources after exit                                        */
/********************************************************************************/
int main(int argc, char *argv[])
{
    int mainInterfaceToggleId = 1;

    // 1. Initialize application
    if (ApplicationInit(argv) < 0)
        return -1;

    // 2. Start background interface toggle thread
    CmtScheduleThreadPoolFunctionAdv(DEFAULT_THREAD_POOL_HANDLE,
                                     InterfaceToggle_Thread,
                                     NULL,
                                     THREAD_PRIORITY_IDLE,
                                     NULL,
                                     EVENT_TP_THREAD_FUNCTION_END,
                                     NULL,
                                     CmtGetCurrentThreadID(),
                                     &mainInterfaceToggleId);

    // 3. Run user interface
    RunUserInterface();

    // 4. Clean up GUI resources
    if (mainHandle > 0)
    {
        DiscardMenuBar(menuHandle);
        DiscardPanel(mainHandle);
    }

    return 0;
}
