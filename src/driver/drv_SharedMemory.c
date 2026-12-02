#include <ansi_c.h>
#include <windows.h>
#include <userint.h>
#include "glob_def.h"
#include "drv_SharedMemory.h"

	
#ifdef ENABLE_IF_SHARED_MEMORY

#include "MFSharedMem.h"

#else

#define   FAKE_SHMEM_SIZE		20

unsigned char FakeShMem[FAKE_SHMEM_SIZE];
	
#endif


int IfShMem_Init ( void )
{
	
#ifdef ENABLE_IF_SHARED_MEMORY

    int  res;
    //char NetFile[MAX_PATHNAME_LEN + 1]="";    
	
	// get net file path from configuration file
	//GetPrivateProfileString ( "FILES" , "ShMemNetFile" , "" , NetFile , sizeof(NetFile) , CFG_FILE_NAME );
	// start shared memory
    //res = (int)MFShMemEnableComm ( NetFile );
    
    res = (int)MFShMemDisableComm();

    //if ( res == 1 )
    //{
    //	LogWrite ( "ERROR IfShMem_Init" );
    //}
    //else
    if ( res != 0 )
    {
    	sprintf  ( log_buffer , "ERROR IfShMem_Init: error code %d" , res );
    	LogWrite(LOG_EVENT,  log_buffer );
		LogWrite(LOG_EVENT, log_buffer);
    }
	
#else

	// reset buffer
	memset ( FakeShMem , 0x00 , FAKE_SHMEM_SIZE );

#endif
                                                
	return 0;
}


int IfShMem_Close ( void )
{

#ifdef ENABLE_IF_SHARED_MEMORY

    int res=0;
    
    MFShMemClose();

    if ( res != 0 )
    {
    	sprintf  ( log_buffer , "ERROR IfShMem_Close: error code %d" , res );
    	LogWrite(LOG_EVENT, log_buffer );
    }
	
	CloseHandle(shMemHandle);

#else

	// reset buffer
	memset ( FakeShMem , 0x00 , FAKE_SHMEM_SIZE );

#endif
                                                
	return 0;
}


/*********************************************************************************/
/* IfShMem_Read: read a data buffer from the shared memory                       */
/*********************************************************************************/
int IfShMem_Read ( unsigned char*     destBuffer  ,   // [O] destination data buffer
                   const unsigned int startOffset ,	  // [I] starting location of the buffer to be copied
                   const unsigned int numOfBytes  )	  // [I] number of bytes to be stored in destBuffer
{

#ifdef ENABLE_IF_SHARED_MEMORY
	
	MFShMemRead ( destBuffer , startOffset , numOfBytes );

#else

	memcpy ( destBuffer , &(FakeShMem[startOffset]) , numOfBytes );

#endif
                                                
	return 0;
}


/*********************************************************************************/
/* IfShMem_Write: writes a data buffer into the shared memory                    */
/*********************************************************************************/
int IfShMem_Write ( const unsigned char* sourceBuffer ,   // [I] source data buffer
                    const unsigned int   startOffset  ,	  // [I] starting location of the buffer to be copied
                    const unsigned int   numOfBytes   ,	  // [I] number of bytes to be stored in the shared memory
                    const unsigned int   performSend  )   // [I] 0=write only, 1= write & send
{
	//char cRes=120;													//_AM_

#ifdef ENABLE_IF_SHARED_MEMORY
	
	MFShMemWrite ( sourceBuffer, startOffset, numOfBytes );
	
	if ( performSend )
	{
		//cRes = MFShMemSend (            startOffset, numOfBytes );	//_AM_
		MFShMemSend (            startOffset, numOfBytes );
	}

#else

	memcpy ( &(FakeShMem[startOffset]) , sourceBuffer , numOfBytes );

#endif
                                                
	return 0;
}

void ifShMem_Reset( void ){

	MFShMemDisableComm();
}