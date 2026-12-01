#ifndef IFDRV_RSCOM_H
#define IFDRV_RSCOM_H
	
	
#include "glob_def.h"

	
#ifdef ENABLE_IF_ALL

// comment this define to disable interface
#define   ENABLE_IF_RSCOM                1

#endif


// driver operation results
#define   RSCOM_DRV_OK                     0
#define   RSCOM_DRV_ERROR                 -1
#define   RSCOM_DRV_TIMEOUT               -2

	
// RS COM size for input and output buffers
#define   RSCOM_INPUT_QUEUE_SIZE         512
#define   RSCOM_OUTPUT_QUEUE_SIZE        512

	   
// prototypes
int	RsCom_Init      ( unsigned int   inputComNum        ,
                      unsigned int   inputRate          ,
                      unsigned int   inputParity        ,
                      unsigned int   inputDataBits      ,
                      unsigned int   inputStopBits      ,
                      unsigned int   inputHandshake     ,
                      unsigned int   inputRxTimeoutMsec );

int RsCom_Close     ( unsigned int   inputComNum        );

int RsCom_ReadData  ( unsigned int   inputComNum        ,
                      unsigned char* DataBuffer         ,
                      int*           NumReadBytes       );

int RsCom_WriteData ( unsigned int   inputComNum        ,
                      unsigned char* DataBuffer         ,
                      int            NumBytesToWrite    );

	
#endif	//IFDRV_RSCOM_H
