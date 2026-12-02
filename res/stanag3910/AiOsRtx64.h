/******************************************************************************

           Copyright (c) AIM GmbH 2019, 79111 Freiburg, Germany.

            All rights reserved.  No part of this software may
            be published, distributed, translated or otherwise
            reproduced by any means or for any purpose without
            the prior written consent of AIM GmbH, Freiburg.
-------------------------------------------------------------------------------

    Description:
-------------------------------------------------------------------------------

 

/*! \file AiOsRtx64.h

    Include file for RTX64 windows operating systems extension specific functionality
*/


#ifndef AIOSRTX64_H
#define AIOSRTX64_H

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "ai_cdef.h"

#ifdef _AIM_RTX64
#include <rtapi.h>      // RTX64 APIs that can be used in real-time or Windows applications.
#ifdef UNDER_RTSS
#include <rtssapi.h>    // RTX64 APIs that can only be used in real-time applications.
#endif // UNDER_RTSS
#endif

#define STRICMP(a,b) _stricmp(a,b) 
#define STRNCPY(dest,src,count) strncpy(dest, src, count)
#define STRNCAT(dest,src,count) strncat(dest, src, count)
#define VSNPRINTF(dest,count,format,args) vsnprintf(dest, count, format, args)


/*! \def AI_OS_MAX_PATH
 * Define for maximum, OS specific path length */
#define AI_OS_MAX_PATH MAX_PATH

/*! \def DIR_SEPARATOR
 * Define for OS specific path separator */
#define DIR_SEPARATOR "\\"

/*! \def DIR_SEPARATOR_CHAR
 *  Define for OS specific path separator character
 */
#define DIR_SEPARATOR_CHAR '\\'




#define STDCALL __stdcall

/*! \brief Allocate a block of heap memory with a specified size.
 *
 * This function allocates a block of heap memory and returns a pointer.
 * \param size is the size of memory in bytes to allocate.
 * \return A pointer to the allocated memory or zero if the allocation was unsucessful
 */
static _inline void * AiOsMalloc(size_t size)
{
    return RtAllocateLocalMemory((ULONG)size);
}


/*! \brief Free the memory referenced by the specified pointer.
 *
 * This function frees a block of heap memory referenced by a pointer.
 * \param ptr is the pointer to the memory.
 */
static _inline void AiOsFree(void * ptr)
{
    RtFreeLocalMemory(ptr);
}


/*! \brief Get a character from stdin
 *
 * Because we do not have stdin on RTX64 we do always return a carriage return.
 * \return A newline character
 */
static _inline char AiOsGetChar()
{
    return (char)'\n';
}

/*! \brief Sleep for some milliseconds
 *
 * Uses the default sleep function to delay the current thread for several milliseconds.
 * \param iMilliseconds is the delay to wait
 */
static _inline void AiOsSleep( int iMilliseconds )
{
    /* 
       We use RtSleepFt in TSW and DLL OS layer as it has a higher resolution/accuracy.
       However RtSleepFt can only sleep a maximum of 1 second. We use RtSleep here as 
       this function is mainly used in the sample where bigger delays might occure
       and timing is not critical.
     */

    RtSleep( iMilliseconds );
} 


/*! \brief Compare two strings
 *
 * Returns true if the strings are equal.
 * \param sz1 the first string
 * \param sz2 the second string
 * \return returns true if the two strings are equal
 */
static _inline char AiOsStringCmp( const char * sz1, const char * sz2 )
{
    return (char)( STRICMP( sz1, sz2 ) == 0 );
}



/*! \brief Get the size in bytes of the specified file
 *
 * Windows API GetFileAttributesEx is not available in RTX. Use fseek instead.
 * \param szTempPath array of characters that represent the filen name including the path
 * \param pulFileSize is a pointer to store the size of the file
 * \return returns 0 on success, -1 otherwise
 */
static _inline int AiOsGetFileSize( const char * szFileName, unsigned int * pulFileSize )
{
    FILE * fp = NULL;
    
    fp = fopen(szFileName, "rb");
	
	if(fp)
	{
		fseek(fp, 0L, SEEK_END);
		*pulFileSize = ftell(fp);
		fclose(fp);
		return 0;
	}
	
    return -1;
}

/*! \brief Gets an input string from stdin
 *
 * Because we do not have any stdin on RTX64 we just return the default value as input.
 * \param szTempPath array of characters that path is copied into
 * \param MaxSize maximum size path can have (size of szAppDataPath)
 * \return returns 0 on success, -1 otherwise
 */
static _inline int AiOsGetString( char * szDest, int size, char * szDefault )
{
    // Always return the default string as we have no stdin
    STRNCPY(szDest, szDefault, size);

    return 0;
}


/*! \brief Gets the path for storing temporary data
 *
 * Gets the path of the directory the application shall write temporary
 * data into.
 * \param szTempPath array of characters that path is copied into
 * \param MaxSize maximum size path can have (size of szAppDataPath)
 * \return returns 0 on success, -1 otherwise
 */
static _inline int AiOsGetTempPath( char* szTempPath, size_t MaxSize )
{
    // AiOsGetTempPath is not available. Use fixed path
    STRNCPY(szTempPath, "C:\\Windows\\Temp\\", MaxSize );

    return 0;
}

/*! \brief Gets the application's path for storing data
 *
 * Gets the path of the directory the application shall write into
 * \param szAppDataPath array of characters that path is copied into
 * \param MaxSize maximum size path can have (size of szAppDataPath)
 * \return returns 0 on success, -1 otherwise
 */
static _inline int AiOsGetAppDataPath( char* szAppDataPath, size_t MaxSize )
{
    // SHGetFolderPathA is not available. Use fixed path
    STRNCPY(szAppDataPath, "C:\\Windows\\Temp\\", MaxSize);

    return 0;
}


/*! \brief Removes line delimiters from a string
 *
 * This function is used to remove CR and LF from end of a string
 * and replaces them by '\0'
 * \param ac_String zero-terminated string that contains line delimiters at its end
 */
static _inline void AiOsRemoveLineDelimiters(char* ac_String)
{
    /*Eliminate End of Line (LF+CR for Windows, LF for Linux */
    while( (strlen(ac_String) > 0) &&
           ((ac_String[strlen(ac_String) - 1] == 0x0a) || (ac_String[strlen(ac_String) - 1] == 0x0d)))
    {
        ac_String[strlen(ac_String) - 1] = '\0';
    }
}


/*! Save copy function for zero-terminated ASCII strings
*
* This function copies a string while ensuring that the destination buffer is not exceeded
* and the resulting string is zero-terminated. \n
* If length of source string is equal or greater than the size of the destination buffer, \n
* the function returns an error unless \truncate parameter is set to true. \n
* In this case, the resulting string will be truncated and the function returns no error.
* @param dest buffer where string will be copied into
* @param source string that shall be copied (must be zero-terminated
* @param destSize size of destination buffer in bytes
* @param truncate signifies if truncation of string is allowed
* @return returns 0 on success, !0 otherwise
*/
static _inline int AiOsStrncpy(char* dest, const char* source, size_t destSize, AiBoolean truncate)
{
	if (!dest)
	{
		return -1;
	}

	if (!source)
	{
		dest[0] = '\0';
		return -1;
	}

	/* source string does not fit into destination buffer and
	* must not be truncated, so return error
	*/
	if (strlen(source) >= destSize && !truncate)
	{
		dest[0] = '\0';
		return -1;
	}

    STRNCPY(dest, source, destSize);

	/* Ensure, that the destination string is zero terminated.
	* Keep in mind that the string can be truncated when strlen(source) >= maxLength and truncated parameter is true
	*/
	if (destSize > 0)
	{
		dest[destSize - 1] = '\0';
	}

	return 0;
}


/*! \brief Returns the parent directory path of a given file path
 *
 * This function is used to return the parent directory of a given file.
 * It returns the directory path with a file delimiter at its end. If the file
 * is in the current working directory, or an empty string is provided, ".\\" is returned.
 * \param ac_Filepath zero-terminated string that contains a file path
 * \param MaxSize maximum size of \ref ac_Filepath in bytes
 * \return returns 0 in case of success, -1 otherwise.
 */
static _inline int AiOsDirname(char *ac_Filepath, size_t MaxSize)
{
  char *pc_LastDelimiter1;
  char *pc_LastDelimiter2;

  /* In Windows we have two valid file separators
   * Get the location of both file separators if available */
  pc_LastDelimiter1 = strrchr(ac_Filepath, '\\');
  pc_LastDelimiter2 = strrchr(ac_Filepath, '/');

  /* if no file separator is found, return ".\\" */
  if( (pc_LastDelimiter1 == NULL) &&
      (pc_LastDelimiter2 == NULL) )
  {
	  return AiOsStrncpy(ac_Filepath, ".\\", MaxSize, AiFalse);
  }


  /* Truncate string at the last file separator */
  if( pc_LastDelimiter1 > pc_LastDelimiter2 )
  {
    pc_LastDelimiter1++;
    *pc_LastDelimiter1 = 0;
  }
  else
  {
    pc_LastDelimiter2++;
    *pc_LastDelimiter2 = 0;
  }

  return 0;
}



/*! \brief Save version of sprintf function
 *
 * This function prints a formatted string to a buffer, ensuring that the destination buffer is not exceeded
 * and the resulting string is zero-terminated. \n
 * If formatted string does not fit into the destination buffer and truncate parameter is set to false,
 * the function returns an error.
 * @param dest buffer the formatted string is printed into
 * @param destSize size of the destination buffer in bytes
 * @param truncate signifies if string can be truncated without returning an error
 * @param format format string
 * @return returns number of characters printed (excluding terminating null-byte) on success, negative error code otherwise
 */
static _inline int AiOsSnprintf(char* dest, size_t destSize, AiBoolean truncate, const char* format, ...)
{
    int ret = 0;
    va_list args;

    if(!dest)
    {
        return -1;
    }

    if(!format)
    {
        dest[0] = '\0';
        return -1;
    }

    va_start(args, format);

    ret = VSNPRINTF(dest, destSize, format, args);
    if((ret < 0) && (!truncate))
       return -1;

    va_end(args);

    return (int)strlen(dest);
}

/*! \brief Check if a key has been pressed
*
* This function checks if a key has been pressed.
* @return returns a nonzero value if a key has been pressed. Otherwise, it returns 0.
*/
static _inline int AiOsKbhit(void)
{
    /* not implemented yet */
    return 0;
}
#endif // AIOSRTX64_H

