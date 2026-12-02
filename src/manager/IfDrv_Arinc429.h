#ifndef IFDRV_ARINC429_H
#define IFDRV_ARINC429_H	
	
#include <winsock2.h>
#include "IfMng_Arinc429.h"
#include "glob_def.h"

#define	MAX_CORES     2				//_AM_ 2 ???    4	???
#define	MAX_CHANNELS  32
#define	RX_CHANNEL 	  1
#define TX_CHANNEL	  2

USHORT         seqbuf[2048];
ULONG          seqcount;
ULONG          blkcnt;

typedef enum
{
	TYPE_CHANNEL_NOT_PRESENT = 0,
	TYPE_CHANNEL_XMT,
	TYPE_CHANNEL_RCV,
	TYPE_CHANNEL_BOTH
};

static int type_channel[MAX_CHANNELS];		//0 = not present ; 1 = xmt ; 2 = rcv 


#ifdef ENABLE_IF_ALL
	// comment this define to disable interface
	#define   	ENABLE_IF_ARINC_429               	1					
	#define 	ARINC429_SEQUENTIAL_MONITOR_CONFIG	
#endif

// driver operation results
#define   A429_DRV_OK                       0
#define   A429_DRV_ERROR                   -1
#define   A429_DRV_TIMEOUT                 -2
#define   A429_DRV_NOT_CONNECTED           -3


// ARINC 429 size for input buffer
#define   A429_BUFFER_SIZE                512

// typedefs
typedef struct
{
	UINT8      label_dec;                      // label in decimal format
	UINT32     u23bit_data;                    // ssm + data + sdi (bits 31 ... 8)
    
} tIfArinc429RxData;


// prototypes
int	Arinc429_Init            ( tIfArinc429* if429 );
                             
int	Arinc429_Close           ( tIfArinc429* if429 );
                             
int A429_ReadData            ( int                   ch_i                       ,
					           tIfArinc429RxChannel* rx_ch                      ,
                               unsigned int*         num_out_data_words         ,
                               tIfArinc429RxData     out_data[A429_BUFFER_SIZE] );
                             
int A429_WriteData           ( tIfArinc429* 		 if429						,
							   int                   ch_i                       , 
					           tIfArinc429TxChannel* tx_ch                      ,
                               unsigned int          lbl_idx                    ,
                               UINT32                NewArinWord                );
                             
UINT32 Arinc429_CreateWord   ( unsigned int        in_label_dec                 ,
                               unsigned int  in_ssm                             ,
                               unsigned int  in_sdi                             ,
                               unsigned int  in_data                            ,
                               unsigned int  use_sdi_for_data                   );

void     Arinc429_ParseWord  ( unsigned int  in_use_sdi_for_data                ,
                               UINT32        in_arinc_word                      ,
                               UINT8*        out_ssm                            ,
                               UINT8*        out_sdi                            ,
                               UINT32*       out_data                           );

int  A429_ReportStatus       ( tIfArinc429* if429 );

#endif	//IFDRV_ARINC429_H