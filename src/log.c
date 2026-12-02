#include <Windows.h>
#include <formatio.h>
#include <utility.h>
#include <ansi_c.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GUI.h"
#include "glob_def.h"

/* Output configuration. Set a switch to 0 to disable that output. */
#define LOG_ENABLE_FPRINTF   1
#define LOG_ENABLE_TEXT_BOX  1
#define LOG_ENABLE_PRINTF    0

#define LOG_DIRECTORY        ".\\log"
#define ATP_LOG_NAME         "EQUIPMENT_ATP_log.txt"
#define NIU_SA3_LOG_NAME     "NIU_Subaddress3_log.txt"

#ifdef ENABLE_REPORT
#define REPORT_DIRECTORY     ".\\Report"
#endif

/* Existing application globals used by the interface modules. */
uint64_t timestamp;
unsigned long long log_timestart;

char temp_str[LOG_BUFFER_SIZE];
char log_buffer[LOG_BUFFER_SIZE];
char IF_log_buffer[IF_LOG_BUFFER_SIZE];
char a429_log_buffer[IF_LOG_BUFFER_SIZE];
char Ethernet_log_buffer[IF_LOG_BUFFER_SIZE];
char m3910_log_buffer[IF_LOG_BUFFER_SIZE];
char RsCom_log_buffer[IF_LOG_BUFFER_SIZE];
char log1553_buffer[SAMU_DTS_LOG_BUFFER_SIZE];
char temp1553_str[IF_LOG_BUFFER_SIZE] = "";

int Log1553Enabled = 0;
int LogTempEnabled = 0;
unsigned char logFlag = 0;
unsigned char logRunning = 0;
int ctrVal = 0;

/* Static initialization also covers simultaneous first calls from workers. */
static SRWLOCK logLock = SRWLOCK_INIT;
static FILE *atpFile = NULL;
static FILE *niuFile = NULL;
static unsigned long fileSequence = 0;
static int logClosed = 0;

#ifdef ENABLE_REPORT
FILE *ptWR = NULL;
#endif

/*
 * Call with logLock held. The sequence distinguishes two test starts
 * in the same millisecond. Append mode protects an existing file.
 */
static FILE *OpenSessionFile(const char *directory,
                             const char *suffix,
                             const SYSTEMTIME *now)
{
    char path[512];
    int length;

    if (!CreateDirectoryA(directory, NULL) &&
        GetLastError() != ERROR_ALREADY_EXISTS)
    {
        OutputDebugStringA("Log: could not create directory ");
        OutputDebugStringA(directory);
        OutputDebugStringA("\n");
        return NULL;
    }

    length = snprintf(
        path, sizeof path,
        "%s\\%04u%02u%02u %02u%02u%02u-%03u-%lu-%lu %s",
        directory,
        (unsigned)now->wYear, (unsigned)now->wMonth,
        (unsigned)now->wDay, (unsigned)now->wHour,
        (unsigned)now->wMinute, (unsigned)now->wSecond,
        (unsigned)now->wMilliseconds,
        (unsigned long)GetCurrentProcessId(), ++fileSequence, suffix);

    if (length < 0 || (size_t)length >= sizeof path)
    {
        OutputDebugStringA("Log: file path is too long.\n");
        return NULL;
    }

    {
        FILE *file = fopen(path, "a");

        if (file == NULL)
        {
            OutputDebugStringA("Log: could not open ");
            OutputDebugStringA(path);
            OutputDebugStringA("\n");
        }
        return file;
    }
}

static void LogCloseStream(FILE **file)
{
    if (*file != NULL)
    {
        if (fclose(*file) != 0)
            OutputDebugStringA("Log: closing a file failed.\n");

        *file = NULL;
    }
}

/*
 * Existing callers sometimes add CR/LF before or after their message.
 * Remove those outer line breaks and preserve intentional internal lines.
 * The returned entry owns its memory and ends in exactly one newline.
 */
static char *MakeEntry(const char *message, const SYSTEMTIME *timestampOrNull,
                       size_t *messageOffset)
{
    char prefix[40];
    size_t prefixLength = 0;
    size_t messageLength;
    char *entry;

    if (timestampOrNull != NULL)
    {
        const SYSTEMTIME *t = timestampOrNull;
        int n = snprintf(
            prefix, sizeof prefix,
            "[%04u/%02u/%02u %02u:%02u:%02u.%03u] ",
            (unsigned)t->wYear, (unsigned)t->wMonth,
            (unsigned)t->wDay, (unsigned)t->wHour,
            (unsigned)t->wMinute, (unsigned)t->wSecond,
            (unsigned)t->wMilliseconds);

        if (n < 0 || (size_t)n >= sizeof prefix)
            return NULL;

        prefixLength = (size_t)n;
    }

    while (*message == '\r' || *message == '\n')
        ++message;

    messageLength = strlen(message);
    while (messageLength > 0 &&
           (message[messageLength - 1] == '\r' ||
            message[messageLength - 1] == '\n'))
    {
        --messageLength;
    }

    if (messageLength > (size_t)-1 - prefixLength - 2)
        return NULL;

    entry = malloc(prefixLength + messageLength + 2);
    if (entry == NULL)
        return NULL;

    if (prefixLength != 0)
        memcpy(entry, prefix, prefixLength);

    memcpy(entry + prefixLength, message, messageLength);
    entry[prefixLength + messageLength] = '\n';
    entry[prefixLength + messageLength + 1] = '\0';
    
	if (messageOffset != NULL)
    *messageOffset = prefixLength;

    return entry;
}

#if LOG_ENABLE_FPRINTF
/* Call with logLock held so an entry cannot overlap a write or rotation. */
static void AppendEntry(FILE **file, const char *name,
                        const SYSTEMTIME *now, const char *entry,
                        int flushImmediately)
{
    if (*file == NULL)
        *file = OpenSessionFile(LOG_DIRECTORY, name, now);

    if (*file == NULL)
        return;

    if (fputs(entry, *file) == EOF ||
        (flushImmediately && fflush(*file) == EOF))
    {
        OutputDebugStringA("Log: write or flush failed for ");
        OutputDebugStringA(name);
        OutputDebugStringA("\n");
    }
}
#endif

void LogWrite(LogKind kind, const char *message)
{
    SYSTEMTIME now;
    char *entry;
	size_t messageOffset = 0;
    const char *displayEntry;

    if (message == NULL || (kind != LOG_EVENT && kind != LOG_TRAFFIC))
        return;

    AcquireSRWLockExclusive(&logLock);

    if (logClosed)
    {
        ReleaseSRWLockExclusive(&logLock);
        return;
    }

    GetLocalTime(&now);    
	entry = MakeEntry(message, &now, &messageOffset);
	if (entry == NULL)
	{
	    ReleaseSRWLockExclusive(&logLock);
	    OutputDebugStringA("Log: could not format ATP entry.\n");
	    return;
	}

	displayEntry = (kind == LOG_EVENT) ? entry + messageOffset : entry;

#if LOG_ENABLE_FPRINTF
    AppendEntry(&atpFile, ATP_LOG_NAME, &now, entry, kind == LOG_TRAFFIC);
#endif

#if LOG_ENABLE_PRINTF
    fputs(displayEntry, stdout);
#endif

    ReleaseSRWLockExclusive(&logLock);

#if LOG_ENABLE_TEXT_BOX
    /* Keep CVI calls outside the file lock. Each call owns its entry. */
    if (mainHandle > 0)
    {
        int control = (kind == LOG_TRAFFIC)
                      ? PNL_MAIN_TEXTBOX_2
                      : PNL_MAIN_TEXTBOX;

        SetCtrlVal(mainHandle, control, displayEntry);
    }
#endif

    free(entry);
}

void IfLogWrite_NiuSubaddress3(char *message)
{
    SYSTEMTIME now;
    char *entry;

    if (message == NULL)
        return;

    AcquireSRWLockExclusive(&logLock);

    if (!logClosed)
    {
        GetLocalTime(&now);
        entry = MakeEntry(message, NULL, NULL);

        if (entry != NULL)
        {
#if LOG_ENABLE_FPRINTF
            AppendEntry(&niuFile, NIU_SA3_LOG_NAME, &now, entry, 1);
#endif
#if LOG_ENABLE_PRINTF
            fputs(entry, stdout);
#endif
            free(entry);
        }
        else
        {
            OutputDebugStringA("Log: could not format NIU entry.\n");
        }
    }

    ReleaseSRWLockExclusive(&logLock);
}

void LogHexBuffer(unsigned char *buf, unsigned int buf_len)
{
    static const char digits[] = "0123456789abcdef";
    size_t count = (size_t)buf_len;
    size_t i;
    char *message;
    char *out;

    if ((buf == NULL && count != 0) || count > ((size_t)-1 - 1) / 4)
        return;

    message = malloc(count * 4 + 1);
    if (message == NULL)
    {
        OutputDebugStringA("Log: could not allocate hex entry.\n");
        return;
    }

    out = message;
    for (i = 0; i < count; ++i)
    {
        unsigned int byte = buf[i];
        *out++ = '[';
        *out++ = digits[byte >> 4];
        *out++ = digits[byte & 0x0F];
        *out++ = ']';
    }
    *out = '\0';

    LogWrite(LOG_EVENT, message);
    free(message);
}

/* Start a fresh ATP file on the next entry, as the Start button expects. */
void LogStartNewTest(void)
{
    AcquireSRWLockExclusive(&logLock);
    LogCloseStream(&atpFile);
    ReleaseSRWLockExclusive(&logLock);
}

#ifdef ENABLE_REPORT
void ReportWrite(char *message)
{
    SYSTEMTIME now;

    if (message == NULL)
        return;

    AcquireSRWLockExclusive(&logLock);

    if (!logClosed)
    {
        GetLocalTime(&now);

        if (ptWR == NULL)
        {
            char suffix[sizeof PartNumber + sizeof SerialNumber + 24];
            int n = snprintf(suffix, sizeof suffix, "PN-%s SN-%s Report.txt",
                             PartNumber, SerialNumber);

            if (n >= 0 && (size_t)n < sizeof suffix)
                ptWR = OpenSessionFile(REPORT_DIRECTORY, suffix, &now);
        }

        if (ptWR != NULL &&
            fprintf(ptWR, "(Date Time: %02u/%02u/%04u %02u:%02u:%02u) %s\n",
                    (unsigned)now.wMonth, (unsigned)now.wDay,
                    (unsigned)now.wYear, (unsigned)now.wHour,
                    (unsigned)now.wMinute, (unsigned)now.wSecond,
                    message) < 0)
        {
            OutputDebugStringA("Log: report write failed.\n");
        }
    }

    ReleaseSRWLockExclusive(&logLock);
}

void ReportClose(void)
{
    AcquireSRWLockExclusive(&logLock);
    LogCloseStream(&ptWR);
    ReleaseSRWLockExclusive(&logLock);
}
#endif

/* Application shutdown. Call after stopping the worker threads. */
void LogClose(void)
{
    AcquireSRWLockExclusive(&logLock);
    logClosed = 1;
    LogCloseStream(&atpFile);
    LogCloseStream(&niuFile);
#ifdef ENABLE_REPORT
    LogCloseStream(&ptWR);
#endif
    ReleaseSRWLockExclusive(&logLock);
}