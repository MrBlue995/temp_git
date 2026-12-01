#include <Windows.h>
#include <formatio.h>
#include <utility.h>
#include <ansi_c.h>
#include <time.h>
#include "GUI.h"
#include "glob_def.h"

//=============================================================================
//  LOG CONFIGURATION
//=============================================================================
#define LOG_ENABLE_FPRINTF     1
#define LOG_ENABLE_TEXT_BOX    1
//#define LOG_ENABLE_PRINTF    1

#define LOG_FILE_FOLDER       					".\\log\\"
#define LOG_FILE_NAME          					"EQUIPMENT_ATP_log.txt"
#define NIU_SUBADDRESS3_LOG_FILE_NAME          	"NIU_Subaddress3_log.txt"




#ifdef ENABLE_REPORT
#define REPORT_FILE_FOLDER     ".\\Report\\"
#define REPORT_FILE_NAME       "Report.txt"
#endif


char temp1553_str  [IF_LOG_BUFFER_SIZE] = "";

int  Log1553Enabled = 0;
int  LogTempEnabled = 0;


//=============================================================================
//  GLOBALS
//=============================================================================
uint64_t timestamp;
unsigned long long log_timestart;

FILE* ptW = NULL;            // Log file handle

FILE* ptWNiuSA3 = NULL;            


char temp_str[LOG_BUFFER_SIZE];
char log_buffer[LOG_BUFFER_SIZE];

char IF_log_buffer[IF_LOG_BUFFER_SIZE];
char a429_log_buffer[IF_LOG_BUFFER_SIZE];
char Ethernet_log_buffer[IF_LOG_BUFFER_SIZE];
char m3910_log_buffer[IF_LOG_BUFFER_SIZE];
char RsCom_log_buffer[IF_LOG_BUFFER_SIZE];
char log1553_buffer[SAMU_DTS_LOG_BUFFER_SIZE];

HANDLE logMutex = NULL;      // Mutex for log writes
unsigned char logFlag = 0;
unsigned char logRunning;
int ctrVal = 0;

#ifdef ENABLE_REPORT
FILE* ptWR = NULL;           // Report file handle
#endif


//=============================================================================
//  REPORT UTILITIES
//=============================================================================
#ifdef ENABLE_REPORT
void ReportWrite(char* input_string)
{
    char* timeStrRow;
    char* dateStrRow;

    // Create report file if not already opened
    if (ptWR == NULL) {
        char temp_log_file_name[500] = "";
        char* dateStr = DateStr();
        char* timeStr = TimeStr();

        sprintf(temp_log_file_name,
                "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c PN-%s SN-%s %s",
                REPORT_FILE_FOLDER,
                dateStr[6], dateStr[7], dateStr[8], dateStr[9],
                dateStr[0], dateStr[1], dateStr[3], dateStr[4],
                timeStr[0], timeStr[1], timeStr[3], timeStr[4],
                timeStr[6], timeStr[7],
                PartNumber, SerialNumber, REPORT_FILE_NAME);

        ptWR = fopen(temp_log_file_name, "w");
    }

    timeStrRow = TimeStr();
    dateStrRow = DateStr();
    sprintf(temp_str, "(Date Time: %s %s) %s\n", dateStrRow, timeStrRow, input_string);

    fprintf(ptWR, "%s", temp_str);
}

void ReportClose(void)
{
    if (ptWR != NULL) {
        fflush(ptWR);
        fclose(ptWR);
    }
    ptWR = NULL;
}
#endif


//=============================================================================
//  LOG UTILITIES
//=============================================================================
/*
static int CVICALLBACK logManager_Thread(void *functionData)
{
    logRunning = 1;
    while (logFlag) {
        GetCtrlAttribute(mainHandle, PNL_MAIN_GUI_CHKBOX, ATTR_CTRL_VAL, &ctrVal);
        Delay(0.25);
    }
    logRunning = 0;
    return 0;
}
*/

void LogWrite(char* input_string)
{
    if (!logMutex)
        logMutex = CreateMutex(NULL, FALSE, NULL);
    WaitForSingleObject(logMutex, INFINITE);

    char* dateStr = DateStr();
    char* timeStr = TimeStr();

    sprintf(temp_str, "[%c%c%c%c/%c%c/%c%c %c%c:%c%c:%c%c]\n %s\n",
            dateStr[6], dateStr[7], dateStr[8], dateStr[9],
            dateStr[0], dateStr[1], dateStr[3], dateStr[4],
            timeStr[0], timeStr[1], timeStr[3], timeStr[4],
            timeStr[6], timeStr[7],
            input_string);

#ifdef LOG_ENABLE_PRINTF
    printf("%s", temp_str);
#endif

#ifdef LOG_ENABLE_FPRINTF
    // Open log file if not already done
    if (ptW == NULL) {
        char temp_log_file_name[500] = "";
        sprintf(temp_log_file_name,
                "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c %s",
                LOG_FILE_FOLDER,
                dateStr[6], dateStr[7], dateStr[8], dateStr[9],
                dateStr[0], dateStr[1], dateStr[3], dateStr[4],
                timeStr[0], timeStr[1], timeStr[3], timeStr[4],
                timeStr[6], timeStr[7],
                LOG_FILE_NAME);

        ptW = fopen(temp_log_file_name, "w");
    }
    fprintf(ptW, "%s", temp_str);
#endif

#ifdef LOG_ENABLE_TEXT_BOX
    if (mainHandle > 0) 
	{
		SetCtrlVal(mainHandle, PNL_MAIN_TEXTBOX, temp_str);   // Append in GUI log box
		SetCtrlVal       ( mainHandle , PNL_MAIN_TEXTBOX , "\n" );
	}
#endif

    ReleaseMutex(logMutex);
}

void IfLogWrite(char* input_string)
{
    if (!logMutex)
        logMutex = CreateMutex(NULL, FALSE, NULL);
    WaitForSingleObject(logMutex, INFINITE);

    char* dateStr = DateStr();
    char* timeStr = TimeStr();

    sprintf(temp_str, "[%c%c%c%c/%c%c/%c%c %c%c:%c%c:%c%c]\n %s\n",
            dateStr[6], dateStr[7], dateStr[8], dateStr[9],
            dateStr[0], dateStr[1], dateStr[3], dateStr[4],
            timeStr[0], timeStr[1], timeStr[3], timeStr[4],
            timeStr[6], timeStr[7],
            input_string);

#ifdef LOG_ENABLE_PRINTF
    printf("%s", temp_str);
#endif

#ifdef LOG_ENABLE_FPRINTF
    // Open log file if not already done
    if (ptW == NULL) {
        char temp_log_file_name[500] = "";
        sprintf(temp_log_file_name,
                "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c %s",
                LOG_FILE_FOLDER,
                dateStr[6], dateStr[7], dateStr[8], dateStr[9],
                dateStr[0], dateStr[1], dateStr[3], dateStr[4],
                timeStr[0], timeStr[1], timeStr[3], timeStr[4],
                timeStr[6], timeStr[7],
                LOG_FILE_NAME);

        ptW = fopen(temp_log_file_name, "w");
    }
    fprintf(ptW, "%s", temp_str);
#endif

#ifdef LOG_ENABLE_TEXT_BOX
    SetCtrlVal(mainHandle, PNL_MAIN_TEXTBOX, temp_str);   // Append in GUI log box
	SetCtrlVal       ( mainHandle , PNL_MAIN_TEXTBOX , "\n" );
#endif

    ReleaseMutex(logMutex);
}


void IfLogWrite_TEMP(char* input_string)
{
    if (!logMutex)
    {
        logMutex = CreateMutex(NULL, FALSE, NULL);
    }

    WaitForSingleObject(logMutex, INFINITE);

    char* dateStr = DateStr();
    char* timeStr = TimeStr();

    sprintf(temp_str, "%s\n", input_string);

#ifdef LOG_ENABLE_PRINTF

    printf("%s", temp_str);

#endif

#ifdef LOG_ENABLE_FPRINTF

    /* Open the log file if it is not already open. */
    if (ptW == NULL)
    {
        char temp_log_file_name[500] = "";

        sprintf(
            temp_log_file_name,
            "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c %s",
            LOG_FILE_FOLDER,

            dateStr[6],
            dateStr[7],
            dateStr[8],
            dateStr[9],

            dateStr[0],
            dateStr[1],

            dateStr[3],
            dateStr[4],

            timeStr[0],
            timeStr[1],

            timeStr[3],
            timeStr[4],

            timeStr[6],
            timeStr[7],

            LOG_FILE_NAME
        );

        ptW = fopen(temp_log_file_name, "w");
    }

    if (ptW != NULL)
    {
        fprintf(ptW, "%s", temp_str);
        fflush(ptW);
    }

#endif

#ifdef LOG_ENABLE_TEXT_BOX

    /* Append the message to the GUI log box. */
    SetCtrlVal(
        mainHandle,
        PNL_MAIN_TEXTBOX_2,
        temp_str
    );

    SetCtrlVal(
        mainHandle,
        PNL_MAIN_TEXTBOX_2,
        "\n"
    );

#endif

    ReleaseMutex(logMutex);
	
	
}


void IfLogWrite_NiuSubaddress3(char* input_string)
{
    if (!logMutex)
    {
        logMutex = CreateMutex(NULL, FALSE, NULL);
    }

    WaitForSingleObject(logMutex, INFINITE);

    char* dateStr = DateStr();
    char* timeStr = TimeStr();

    sprintf(temp_str, "%s\n", input_string);

#ifdef LOG_ENABLE_PRINTF

    printf("%s", temp_str);

#endif

#ifdef LOG_ENABLE_FPRINTF

    /* Open the log file if it is not already open. */
    if (ptWNiuSA3 == NULL)
    {
        char temp_log_file_name[500] = "";

        sprintf(
            temp_log_file_name,
            "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c %s",
            LOG_FILE_FOLDER,

            dateStr[6],
            dateStr[7],
            dateStr[8],
            dateStr[9],

            dateStr[0],
            dateStr[1],

            dateStr[3],
            dateStr[4],

            timeStr[0],
            timeStr[1],

            timeStr[3],
            timeStr[4],

            timeStr[6],
            timeStr[7],

            NIU_SUBADDRESS3_LOG_FILE_NAME
        );

        ptWNiuSA3 = fopen(temp_log_file_name, "w");
    }

    if (ptWNiuSA3 != NULL)
    {
        fprintf(ptWNiuSA3, "%s", temp_str);
        fflush(ptWNiuSA3);
    }

#endif
    ReleaseMutex(logMutex);	
}

void LogHexBuffer(unsigned char* buf, unsigned int buf_len)
{
    char str_elem[10] = "";
    char str_buffer[3000] = "";
    str_buffer[0] = '\0';

    for (unsigned int i = 0; i < buf_len; i++) {
        sprintf(str_elem, "[%02x]", buf[i]);
        strcat(str_buffer, str_elem);
    }
    strcat(str_buffer, "\n");

    LogWrite(str_buffer);
}

void LogClose(void)
{
    if (ptW != NULL) {
        fflush(ptW);
        fclose(ptW);
        ptW = NULL;
    }
	
    if (ptWNiuSA3 != NULL) {
        fflush(ptWNiuSA3);
        fclose(ptWNiuSA3);
        ptWNiuSA3 = NULL;
    }
}



void Log1553Write ( char* input_string )
{

	if ( Log1553Enabled == 1 )
	{
		char* dateint = DateStr();
		char* timeint = TimeStr();

		// add date, time and newline
	    sprintf ( temp1553_str , "[%s][%s]:   %s" , dateint , timeint , input_string );
	  //sprintf ( temp1553_str , "%s\n" , input_string );
	

	#ifdef LOG1553_ENABLE_PRINTF
	    printf ( "%s" , temp1553_str );
	#endif


	#ifdef LOG1553_ENABLE_FPRINTF
	    if ( ptW1553 == NULL )
	    {
	    	char temp_log1553_file_name[500]="";
    	
			sprintf ( temp_log1553_file_name , "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c %s" ,
			                               LOG1553_FILE_FOLDER ,
			                               dateint[6] ,
			                               dateint[7] ,
			                               dateint[8] ,
			                               dateint[9] ,
			                               dateint[0] ,
			                               dateint[1] ,
			                               dateint[3] ,
			                               dateint[4] ,
			                               timeint[0] ,
			                               timeint[1] ,
			                               timeint[3] ,
			                               timeint[4] ,
			                               timeint[6] ,
			                               timeint[7] ,
			                               LOG1553_FILE_NAME );
		
			// init log file
	       	ptW1553 = fopen ( temp_log1553_file_name , "w" );
	    
		    fprintf ( ptW1553 , "-------------------------------------------------------------\n"
		                        "----- MIL-STD-1553 SESSION START [%s][%s] -----\n"
		                        "-------------------------------------------------------------\n\n" , dateint , timeint );
	    }

	    fprintf ( ptW1553 , "%s" , temp1553_str );
	    fflush  ( ptW1553 );
	#endif
	
	}
}


/********************************************************************************/
/* Log1553Close: terminates 1553 log                                            */
/********************************************************************************/
void Log1553Close(void)
{
#ifdef LOG1553_ENABLE_FPRINTF
    if ( ptW1553 != NULL )
    {
	    fclose(ptW1553);
	    ptW1553 = NULL;
	}
#endif
}



/***********************************************************************************/
/* GetLog1553Status: returns 0/1 if 1553 log write operations are disabled/enabled */
/***********************************************************************************/
int GetLog1553Status(void)
{
	return Log1553Enabled;
}


/********************************************************************************/
/* Log1553Disable: disables 1553 log write operations                           */
/********************************************************************************/
void Log1553Disable(void)
{
	Log1553Enabled = 0;
}


/********************************************************************************/
/* Log1553Enable: enables 1553 log write operations                             */
/********************************************************************************/
void Log1553Enable(void)
{
	Log1553Enabled = 1;
}


/******************************************************************************************/
/* GetLogTempStatus: returns 0/1 if temperature log write operations are disabled/enabled */
/******************************************************************************************/
int GetLogTempStatus(void)
{
	return LogTempEnabled;
}


/********************************************************************************/
/* LogTempDisable: disables temperature log write operations                    */
/********************************************************************************/
void LogTempDisable(void)
{
	LogTempEnabled = 0;
}


/********************************************************************************/
/* LogTempEnable: enables temperature log write operations                      */
/********************************************************************************/
void LogTempEnable(void)
{
	LogTempEnabled = 1;
}
