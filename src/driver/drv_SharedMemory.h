#ifndef DRV_SHAREDMEMORY_H
#define DRV_SHAREDMEMORY_H
	
	
// comment this define to disable interface
#define   ENABLE_IF_SHARED_MEMORY          1


#define   SM_SEND                          1		// write & send
#define   SM_NO_SEND                       0		// write only


int IfShMem_Read  ( unsigned char*      destBuffer  ,     // [O] destination data buffer
                    const unsigned int  startOffset ,     // [I] starting location of the buffer to be copied
                    const unsigned int  numOfBytes  );    // [I] number of bytes to be stored in destBuffer

	
int IfShMem_Write ( const unsigned char* sourceBuffer ,   // [I] source data buffer
                    const unsigned int   startOffset  ,   // [I] starting location of the buffer to be copied
                    const unsigned int   numOfBytes   ,   // [I] number of bytes to be stored in the shared memory
                    const unsigned int   performSend  );  // [I] 0=write only, 1= write & send

	
int IfShMem_Init  ( void );
int IfShMem_Close ( void );
void ifShMem_Reset( void );


#endif	//DRV_SHAREDMEMORY_H
