//==============================================================================
//
// Title:		IfDrv_Stanag3910.c
// Purpose:		A short description of the implementation.
//
// Created on:	28/07/2023 at 10:35:29 by .
// Copyright:	. All Rights Reserved.
//
//==============================================================================

//==============================================================================
// Include files

#include "IfDrv_Stanag3910.h"
#include "IfMng_Stanag3910.h"
#include <utility.h>
#include <userint.h>
#include <ansi_c.h>
#include "GUI.h"

int	check3910Return( int errval );
#define AIM_CHECK_RESULT_RETURN_TRACE	check3910Return
#define AIM_CHECK_RESULT_RETURN			check3910Return
#define AIM_TRACE_RETURN				check3910Return

#define GLOBAL_RECORDING_BUFFER_SIZE (128*1024)

#define MIL_UTIL_BM_INIT_ITERATOR( iterator, start, size ) { (iterator)->iterator_position = (AiUInt32*)start; (iterator)->buffer_end = (AiUInt32*)((AiUInt8*)start + size); }
typedef struct mil_util_bm_iterator
{
    AiUInt32 * iterator_position;
    AiUInt32 * buffer_end;
} MIL_UTIL_BM_ITERATOR;







#define SW_TF_MASK     		0x0001   // bit 0
#define SW_DBC_MASK         0x0002   // bit 1
#define SW_SS_MASK      	0x0004   // bit 2
#define SW_BUSY_MASK    	0x0008   // bit 3
#define SW_BCR_MASK       	0x0010   // bit 4
#define SW_SR_MASK        	0x0100   // bit 9
#define SW_MSGERR_MASK		0x0200   // bit 10
#define SW_INSTR_MASK    	0x0400   // bit 11
#define SW_TA_MASK      	0xF800  // 11–15



#define ENABLE_IF_1553 1

static AiUInt32 g_rt_hid = 1;
static AiUInt32 g_bid    = 1;

int	tr_num = 0;


typedef struct {
    unsigned int boardHandleIn;
    AiUInt8 ucQueueId;
} tArgumentThreadMonitor;




int threadMonitoringid;


unsigned char flagStopThread = 0;


AiUInt32 MilUtilNextRTHid()
{
    AiUInt32 id = g_rt_hid;
    g_rt_hid++;
    return id;
}

AiUInt32 MilUtilNextBid()
{
    AiUInt32 id = g_bid;
    g_bid++;
    return id;
}


AiInt16 MilUtilEnableRT( AiUInt32 ulModHandle, AiUInt8 ucRt )
{
    AiReturn wRetVal = 0;

    /* ApiCmdRTIni( module, biu,  RT,  simulation, bus, response_time, status_word (RT<<11) ); */
    wRetVal = ApiCmdRTIni( ulModHandle, 0, ucRt, API_RT_ENABLE_SIMULATION, API_RT_RSP_BOTH_BUSSES, 8, (AiUInt16)(ucRt << 11) );

    AIM_CHECK_RESULT_RETURN( wRetVal );

    /* Enable RT3 */
    wRetVal = ApiCmdRTEnaDis( ulModHandle, 0, ucRt, API_ENA );

    AIM_CHECK_RESULT_RETURN( wRetVal );

    return 0;
}



AiInt16 MilUtilEnableRTSABufferQueue(  AiUInt32 ulModHandle, 
                                       AiUInt8  ucRt, 
                                       AiUInt8  ucSa, 
                                       AiUInt8  ucType, 
                                       AiUInt16 uwHeaderId, 
                                       AiUInt8  ucQueueSize )
{
    int      i              = 0;
    int      bid_count      = 0;
    AiReturn wRetVal        = 0;
    AiUInt16 uwOutIndex     = 0;
    AiUInt32 ulOutAddr      = 0;
    AiUInt16 uwBufferId     = (AiUInt16)MilUtilNextBid(ucQueueSize);

    AiUInt16 auwMessageData[32];
    TY_API_RT_BH_INFO xBhInfo;

    memset( &xBhInfo, 0, sizeof(xBhInfo) );

    memset( &auwMessageData, 0, sizeof(auwMessageData) );

    bid_count = 1 << ucQueueSize;

    /* ApiCmdRTBHDef(   module, 0, HID,     BID, 0, 0, */
    wRetVal = ApiCmdRTBHDef( ulModHandle, 0, uwHeaderId, uwBufferId, 0, 0, 
                                          ucQueueSize,        /* buffer/status queue size in pow(2,n) */
                                          API_BQM_CYCLIC,          /* cyclic buffer queue  */
                                          API_BSM_RX_KEEP_CURRENT, /* keep same buffer on error */
                                          API_SQM_AS_QSIZE,        /* enable status queue */
                                          0, 0, &xBhInfo );

    AIM_CHECK_RESULT_RETURN( wRetVal );

    for( i=1; i<=bid_count; i++ )
    {
        auwMessageData[0] = (AiUInt16)(ucSa <<8 | i );

        /* ApiCmdBufDef(   module, 0, rt/bc,            HID, relative offset, Word count, data,           info_out,      addr_out ); */
        wRetVal = ApiCmdBufDef( ulModHandle, 0, API_BUF_RT_MSG, uwHeaderId, (AiUInt16)i,         32, auwMessageData, &uwOutIndex, &ulOutAddr );
        AIM_CHECK_RESULT_RETURN( wRetVal );
    }

    /* ApiCmdRTSACon(   module, 0, RT,   SA,     HID,  type,                    enabled,          0, 0, 0 ); */
    wRetVal = ApiCmdRTSACon( ulModHandle, 0, ucRt, ucSa, uwHeaderId,  ucType, API_RT_ENABLE_SA, 0, 0, 0 );

    AIM_CHECK_RESULT_RETURN( wRetVal );

    return 0;
}

AiInt16 MilUtilEnableRTSA( AiUInt32 ulModHandle, 
                           AiUInt8 ucRt, 
                           AiUInt8 ucSa, 
                           AiUInt8 ucType, 
                           AiUInt16 uwHeaderId )
{
    return MilUtilEnableRTSABufferQueue( ulModHandle, ucRt, ucSa, ucType, uwHeaderId, API_QUEUE_SIZE_1 );
}	   
//  -----------------------------------------------------------------------------
static AiUInt32 g_hs_rt_hid = 1;

AiUInt32 MilHsUtilNextRTHid()
{
    AiUInt32 id = g_hs_rt_hid;
    g_hs_rt_hid++;
    return id;
}



AiReturn MilHsUtilEnableRTMID(AiUInt32 ulModHandle,
                             AiUInt8 ucRt,
                             AiUInt8 ucMid,
                             AiUInt8 ucType,
                             AiUInt32 ulWordCount,
                             AiUInt16 uwHsHeaderId)
{
    AiUInt16 uwOutIndex  = 0;
    AiUInt16 uwAllocInfo = 0;
    AiUInt32 ulOutAddr   = 0;
    AiReturn wRetVal     = 0;

    AiUInt16 auwData[3];

    memset(&auwData, 0, sizeof(auwData));

    wRetVal = Api3910CmdHsRTBHDef(ulModHandle,
                                  uwHsHeaderId, 0, 0, 0,
                                  API_QUEUE_SIZE_1,
                                  API_BQM_CYCLIC,
                                  API_BSM_RX_KEEP_CURRENT,
                                  API_SQM_AS_QSIZE, 0, 0, 0);

    AIM_CHECK_RESULT_RETURN(wRetVal);

    if (ucType == API_HS_RT_TYPE_TRANSMIT_MID)
    {
        /* Initialze FCPA/DA*/
        /* Set FcPa/DA */
        auwData[0] = 0xC000|ucRt;
        auwData[1] = 0x8101;
        auwData[2] = 0;
    }

    wRetVal = Api3910CmdHsBufDef(ulModHandle, 
                                 API_BUF_RT_MSG, 
                                 uwHsHeaderId,          /* HS HID defined with Api3910CmdHsRTBHDef   */
                                 1,                     /* Fist buffer in buffer queue               */ 
                                 (AiUInt16)ulWordCount + 3,   /* Size of buffer to allocate                */
                                 0,                     /* Write data to first data word (fcpa/da)   */ 
                                 3,                     /* Write only 3 data words (fcpa/da)         */ 
                                 auwData,               /* Data array                                */ 
                                 &uwOutIndex, &uwAllocInfo, &ulOutAddr);

    AIM_CHECK_RESULT_RETURN(wRetVal);

    /* Configure MID */
    wRetVal = Api3910CmdHsRTMIDDef(ulModHandle, ucRt, ucMid, uwHsHeaderId, ucType, API_RT_SA_ENA, 0);

    AIM_CHECK_RESULT_RETURN(wRetVal);

    return 0;
}
// ---------------------------------------------------------------------------------

#define   LOG_FILE_FOLDER_1553                     ".\\log\\"
#define   LOG_FILE_NAME_1553                       "STTE_IF_Manager_log_3910.txt"

FILE* ptW3910 = NULL;

AiUInt32 ulModHandle;

TY_API_BC_FRAME		xMinorFrame[MAX_BC_MINOR_FRAMES];
TY_API_BC_ACYC		xAcyclicFrame[MAX_BC_ACYCLIC_TRANSFERS];
TY_API_BC_MFRAME_EX	xMajorFrame;
AiInt16				headerID;
AiInt16				dataBlockID;
AiInt16				frameID;

enum{
	HS_MODE,
	LS_MODE,
};
	
int	speedSwitch = HS_MODE;
        //------------------------
        //   1553 CHANNEL SETUP
        //------------------------


void setSpeed( int speed ){
	speedSwitch = LS_MODE;
}

/*********************************************************************************/
/* check1553Return: checks 1553 function return and print its error              */
/*********************************************************************************/
int	check3910Return( int errval ){
	
	char *errMsg;
	
	if (errval)
	{
		errMsg = ApiGetErrorMessage(errval);
		sprintf  ( m3910_log_buffer , "Error on 3910 card: %s\n", errMsg );
    	LogWrite(LOG_EVENT, m3910_log_buffer);
		
		return (MS1553_DRV_ERROR);
	}
	return (MS1553_DRV_OK);
}

/*********************************************************************************/
/* Setup1553Channel: performs setup of a MIL-STD-1553 channel                    */
/*********************************************************************************/
int Setup3910Channel ( tIfMS3910Channel* ch )
{
	int         res     = MS1553_DRV_OK;    // default: setup ok
	
#ifdef ENABLE_IF_1553 
	// channel reset (initialize the 1553 memory and register space to its defaults)
	
	// channel self test
	
	// set response timeout (of the simulation and bus monitor operations)
	// the response timeout value is the maximum time the bus controller will wait 
	// for a status word response from a remote terminal. (default: 14 microseconds)
	
	// set channel's electrical coupling mode
		
	
	// TODO: verificare se serve questa programmazione per canale
	// set channel's output amplitude
	//		ULONG  	configval, 	//Configuration options to set     PARAMCFG1553_DEFAULT(D/P)/PARAMCFG1553_AMPLON(D/P)/PARAMCFG1553_AMPLOFF(D/P)/PARAMCFG1553_AMPLHI(P)/PARAMCFG1553_AMPLLO(P)
	//		USHORT 	dacval,    	//12-bit digital-analog converter value
	//		INT 	channel, 	//Channel number
	//		HCORE	hCore 		//Core handle
	
	//res = BTI1553_ParamAmplitudeConfig(PARAMCFG1553_DEFAULT,dacval,channum,hCore);
	//if (res < 0)
	//{
	//	printf("\nError:  An error was encountered (%i) while configuring",res);
	//	printf("\n        the amplitude on channel #%d on core #%d.",channum,corenum);
	//	printf("\n        (%s)\n\n",BTICard_ErrDescStr(res,hCard));
	//	BTICard_CardClose(hCard);
	//	res = MS1553_DRV_ERROR;
	//}

	
	//  set channel's output baud rate
#endif
	
	return res;
}

        //------------------------
        //   BC TRANSFERS SETUP
        //------------------------

/****************************************************************************************/
/* BC1553_SetupTransfers: performs setup of all bus controller transfers                */
/****************************************************************************************/
int BC3910_SetupTransfers ( tIfMS3910Channel* ch )
{
	int         res     = MS1553_DRV_OK;    // default: setup ok
	int         curr_id = 0;                // transfer index (progressive number: 1, 2, ...)
	int         i       = 0;
	int			rc 		= 0;
	int			mode	= API_BC_XFER_BUS_PRIMARY;
	short int			modeHs	= API_HS_CHANNEL_A;
	
	
#ifdef ENABLE_IF_1553 	
	
	
	
	
	headerID = 1;
	
	for ( i = 0 ; i < ch->BC.num_transfers ; i++ )
	{
		
    	AiUInt32	ulGap				= 0;
    	AiUInt16	uwOutIndex			= 0;
    	AiUInt16	uwAllocInfo			= 0;
    	AiUInt32	ulOutAddr			= 0;
    	AiUInt16	auwData[121]			= {0};
   		AiUInt16	uwBufferOffset		= 0;
    	AiUInt32	ulBufferCount		= 0;
    	AiUInt16	auwMessageData[4096];
		//  OLD --------------------------------------------------------------------------------------------------------------------------------------
		// transfer bus type
		switch ( ch->BC.TRANSFER[i].bus_type )
		{
		case C_BUSTYPE_BOTH:
			// add 2 transfers, one for chA and one for chB
			curr_id = curr_id + 1;
			//rc = BC1553_AddTransfer ( ch->channelHandle , &(ch->BC.TRANSFER[i]) , curr_id , M1553_BUS_PRIMARY   );
			ch->BC.TRANSFER[i].transfer_id_A = i;   //curr_id;
			if ( rc < 0 )
			{
				res = MS1553_DRV_ERROR;
			}
			
			curr_id = curr_id + 1;
			//rc = BC1553_AddTransfer ( ch->channelHandle , &(ch->BC.TRANSFER[i]) , curr_id , M1553_BUS_SECONDARY );
			ch->BC.TRANSFER[i].transfer_id_B = i;   //curr_id;
			if ( rc < 0 )
			{
				res = MS1553_DRV_ERROR;
			}
		break;
		
		case C_BUSTYPE_PRIMARY:
			// add 1 transfer for chA
			curr_id = curr_id + 1;
			// rc = BC1553_AddTransfer ( ch->channelHandle , &(ch->BC.TRANSFER[i]) , curr_id , M1553_BUS_PRIMARY   );
			ch->BC.TRANSFER[i].transfer_id_A = i;	//curr_id;
			ch->BC.TRANSFER[i].transfer_id_B = 255;	//0;
			if ( rc < 0 )
			{
				res = MS1553_DRV_ERROR;
			}
		break;
		
		case C_BUSTYPE_SECONDARY:
			// add 1 transfer for chB
			curr_id = curr_id + 1;
			//rc = BC1553_AddTransfer ( ch->channelHandle , &(ch->BC.TRANSFER[i]) , curr_id , M1553_BUS_SECONDARY );
			ch->BC.TRANSFER[i].transfer_id_A = 255;	//0;
			ch->BC.TRANSFER[i].transfer_id_B = i;	//curr_id;
			mode = API_BC_XFER_BUS_SECONDARY;
			modeHs = API_HS_CHANNEL_B;
			if ( rc < 0 )
			{
				res = MS1553_DRV_ERROR;
			}
		break;
		}
		
		if (speedSwitch == HS_MODE){
    		TY_API_HS_BC_XFER xTransfer;
		
    		memset(&xTransfer, 0, sizeof(xTransfer));
    		memset(auwData, 0, sizeof(auwData));
    		memset(auwMessageData, 0, sizeof(auwMessageData));
			
			ulBufferCount = 1 << API_QUEUE_SIZE_1;
    		xTransfer.x_Hs.ul_HsXmt = 0;
    		xTransfer.x_Hs.ul_HsXmt |= (104 << 0);  /* Transmitter Initialise Time (26us) */
    		xTransfer.x_Hs.ul_HsXmt |= (40 << 16); /* Preambles */
			
			res = check3910Return( Api3910CmdHsBCBHDef(ulModHandle,
    		    headerID, 0, 0, 0,
    		    API_QUEUE_SIZE_1,
    		    API_BQM_CYCLIC,
    		    API_BSM_RX_KEEP_CURRENT,
    		    API_SQM_AS_QSIZE, 0, 0, 0) );
			
			/* Set FcPa/DA (Not neccessary for receive buffers, but does not harm also) */
    		auwData[0] = 0xC000|31;
    		auwData[1] = 0x8101;
    		auwData[2] = 0;  			
			
			//memcpy(ch->BC.TRANSFER[i].LastDataWord, auwData, sizeof(auwData));
			res = check3910Return( Api3910CmdHsBufDef(ulModHandle,
    		    API_BUF_BC_MSG,
    		    headerID,         							  /* HS HID defined with Api3910CmdHsRTBHDef   */
    		    1,                    						  /* Fist buffer in buffer queue               */
    		    (AiInt16)ch->BC.TRANSFER[i].wc_mc +3,       /* Size of buffer to allocate                */
    		    0,                    						  /* Write data to first data word (fcpa/da)   */
    		    3,       /* Write only 3 data words (fcpa/da)         */
    		    auwData,               						  /* Data array                                */
    		    &uwOutIndex, &uwAllocInfo, &ulOutAddr) );
			
			switch(ch->BC.TRANSFER[i].transfer_type){
				case C_TRANSFERTYPE_BC_TO_RT:
					xTransfer.x_Common.uc_XferType = API_HS_BC_TYPE_BCRT;
					break;
				case C_TRANSFERTYPE_RT_TO_BC:
					xTransfer.x_Common.uc_XferType = API_HS_BC_TYPE_RTBC;
					break;
				case C_TRANSFERTYPE_RT_TO_RT:
					xTransfer.x_Common.uc_XferType = API_HS_BC_TYPE_RTRT;
					break;
			}
			
    		/* define transfer */
    		xTransfer.x_Common.uw_XferId   = headerID;
    		xTransfer.x_Common.uw_HeaderId = headerID;
    		xTransfer.x_Common.uc_MsgSize  = (AiInt8)(ch->BC.TRANSFER[i].wc_mc / 32); /* Size in blocks of 32 words */
		
    		/* set transmit and receive terminals */
    		xTransfer.x_Common.uw_Rt  = (AiInt16)(ch->BC.TRANSFER[i].rx_rt_address << 8);  /* Receive RT */
    		xTransfer.x_Common.uw_Rt |= (AiInt16)(ch->BC.TRANSFER[i].tx_rt_address << 0); /* Transmit RT */
		
    		xTransfer.x_Common.uw_Mid  = (AiInt16)(ch->BC.TRANSFER[i].rx_rt_sa_mc << 8);   /* Receive  Message Id */
    		xTransfer.x_Common.uw_Mid |= (AiInt16)(ch->BC.TRANSFER[i].tx_rt_sa_mc << 0); /* Transmit Message Id */
		
    		/* transfer interrupt */
    		xTransfer.x_Hs.ul_HsChnIr = (mode << 8) | API_BC_TIC_NO_INT;
		
    		/* (Transmitter Initialise Time) + (Transfered Bits / 20Mbit * 1000000 ) + gap */
    		ulGap = 26 + (16* ch->BC.TRANSFER[i].wc_mc / 20) + 50;
		
    		if (xTransfer.x_Common.uc_XferType == API_HS_BC_TYPE_RTRT)
    		    /* Second LS transfer for RT to RT */
    		    xTransfer.x_Common.x_SecondXfer.ul_Gap = ulGap;
    		else
    		    xTransfer.x_Common.x_FirstXfer.ul_Gap   = ulGap;
		
    		/* install transfer onboard */							
    		res = check3910Return( Api3910CmdHsBCXferDef(ulModHandle, &xTransfer) );
		}
		else if (speedSwitch == LS_MODE){
    		TY_API_BC_BH_INFO	xBhInfo;
			TY_API_BC_XFER		xXferDescriptor;
   			AiUInt16			uwBufferId = (AiUInt16)MilUtilNextBid(API_QUEUE_SIZE_1);
			
			memset(&xBhInfo, 0, sizeof(xBhInfo));
			memset(&xXferDescriptor, 0, sizeof(xXferDescriptor));
			memset(&auwMessageData, 0, sizeof(auwMessageData));
			ulBufferCount = 1 << API_QUEUE_SIZE_1;

			xXferDescriptor.xid    = headerID;
    		xXferDescriptor.hid    = headerID;
    		xXferDescriptor.chn    = (AiUInt8)mode;
    		xXferDescriptor.xmt_rt = (AiInt8)ch->BC.TRANSFER[i].tx_rt_address;
    		xXferDescriptor.xmt_sa = (AiInt8)ch->BC.TRANSFER[i].tx_rt_sa_mc;
    		xXferDescriptor.rcv_rt = (AiInt8)ch->BC.TRANSFER[i].rx_rt_address;
    		xXferDescriptor.rcv_sa = (AiInt8)ch->BC.TRANSFER[i].rx_rt_sa_mc;
    		xXferDescriptor.wcnt   = (AiInt8)ch->BC.TRANSFER[i].wc_mc == 32 ? 0 : (AiInt8)ch->BC.TRANSFER[i].wc_mc;
			xXferDescriptor.tic    = API_BC_TIC_NO_INT;
			switch(ch->BC.TRANSFER[i].transfer_type){
				case C_TRANSFERTYPE_BC_TO_RT:
					xXferDescriptor.type = API_BC_TYPE_BCRT;
					break;
				case C_TRANSFERTYPE_RT_TO_BC:
					xXferDescriptor.type = API_BC_TYPE_RTBC;
					break;
				case C_TRANSFERTYPE_RT_TO_RT:
					xXferDescriptor.type = API_BC_TYPE_RTRT;
					break;
			}
			
			res = check3910Return( ApiCmdBCXferDef(ulModHandle, 0, &xXferDescriptor, &ulOutAddr) );
			res = check3910Return( ApiCmdBCBHDef(ulModHandle, 0, headerID, uwBufferId, 0, 0,
									API_QUEUE_SIZE_1,       /* buffer/status queue size in pow(2,n) */
									API_BQM_CYCLIC,         /* cyclic buffer queue */
									API_BSM_TX_KEEP_SAME,   /* keep same buffer on error */
									API_SQM_AS_QSIZE,       /* enable status queue */
									0, 0, &xBhInfo) );
		}
		ch->BC.TRANSFER[i].headerId = headerID;
		headerID++;
	}
#endif
	return(res);
}
        
        //-----------------------------
        //   BC ACYCLIC FRAMES SETUP
        //-----------------------------

/*******************************************************************************************/
/* GetTransferIndexFromName: search input_name among BC transfers names; return 1 if found */
/*                           (with idA and idB), 0 otherwise                               */
/*******************************************************************************************/
int GetTransferIndexFromName3910 ( tIfMS3910BusController* bc           ,
                               char*                   input_name   ,
                               unsigned int*           trn_bus_type ,
                               unsigned int*           trn_id_A     ,
                               unsigned int*           trn_id_B     )
{
	int i , res;
	
	// default: name not found
	res           = 0;
	*trn_bus_type = 0;
	*trn_id_A     = 255;
	*trn_id_B     = 255;

#ifdef ENABLE_IF_1553 
	
	for ( i = 0 ; i < bc->num_transfers ; i++ )
	{
		if ( strcmp(input_name,bc->TRANSFER[i].name) == 0 )
		{
			res           = 1;
			*trn_bus_type = bc->TRANSFER[i].bus_type;
			*trn_id_A     = bc->TRANSFER[i].transfer_id_A;
			*trn_id_B     = bc->TRANSFER[i].transfer_id_B;
			
			// exit
			i = bc->num_transfers;
		}
	}	
	
#endif	
	
	return res;
}


/*******************************************************************************************/
/* GetMinorFrameIndexFromName: search input_name among BC minor frames names;			   */
/*                             return 1 if found, 0 otherwise                              */
/*******************************************************************************************/
int GetMinorFrameIndexFromName3910 ( tIfMS3910BusController* bc         ,
                                 char*                   input_name ,
                                 unsigned int*           minorf_id  )
{
    int i;
    int res = 0;

    if (bc == NULL || input_name == NULL || minorf_id == NULL)
        return 0;

    *minorf_id = 0;

#ifdef ENABLE_IF_1553

    for (i = 0; i < bc->num_minor_frames; i++)
    {
        if (strcmp(input_name, bc->Minor_Frame[i].name) == 0)
        {
            *minorf_id = (unsigned int)i;
            res = 1;
            break;
        }
    }

#endif

    return res;
}


/****************************************************************************************/
/* BC1553_SetupAcyclicFrames: performs setup of all bus controller acyclic frames       */
/****************************************************************************************/
int BC3910_SetupAcyclicFrames ( tIfMS3910Channel* ch )
{
	int					res = MS1553_DRV_OK;    // default: setup ok
	int					errval = 0;
	int                 i;							// idx of MAJOR_FRAME
    int					j;							// idx of MINOR_FRAME
	int 				rc = 0;
	
	frameID = 0;
	for ( i = 0 ; i < ch->BC.num_acyclic_frames ; i++ ){
		
		tr_num = 0;
		if (res == MS1553_DRV_ERROR)
		{
			//exit from loop
			break;
		}
		frameID                   = frameID + 1;				
		//found acyclic frame
		// define the sequence of transfers within a minor frame
    	for ( j = 0 ; j < ch->BC.ACYCLIC_FRAME[i].num_frame_transfers ; j++ )
		{
			unsigned int trn_id_A     = 255;
			unsigned int trn_id_B     = 255;
			unsigned int trn_bus_type = 0;
			
			rc = GetTransferIndexFromName3910 ( &(ch->BC) , ch->BC.ACYCLIC_FRAME[i].frame_transfer_name[j] ,
			                                                   &trn_bus_type , &trn_id_A , &trn_id_B );
			if ( rc == 1 )
			{
				for (int tr_id = 0; tr_id < ch->BC.num_transfers; tr_id++)
					if (!strcmp(ch->BC.ACYCLIC_FRAME[i].frame_transfer_name[j], ch->BC.TRANSFER[tr_id].name))
						break ;
					
				xAcyclicFrame[frameID - 1].xid[tr_num] = (AiInt8)ch->BC.TRANSFER[tr_id].headerId;
				xAcyclicFrame[frameID - 1].instr[tr_num] = API_BC_INSTR_TRANSFER;
				tr_num++;
			}
			else
			{
				// error: transfer name not found
				sprintf  ( m3910_log_buffer , "ERROR Setup1553BusController: transfer name %s into acyclic frame not found" , ch->BC.ACYCLIC_FRAME[i].frame_transfer_name[j] );
				LogWrite(LOG_EVENT, m3910_log_buffer );
	
				res = MS1553_DRV_ERROR;
				break;
			}
		}
		xAcyclicFrame[i].cnt = (AiInt8)ch->BC.ACYCLIC_FRAME[i].num_frame_transfers;
	}

	if (errval != 0)
		return (MS1553_DRV_ERROR);
	return res;
}
        
        //---------------------------
        //   BC MINOR FRAMES SETUP
        //---------------------------

/****************************************************************************************/
/* BC1553_SetupMinorFrames: performs setup of all bus controller minor frames           */
/****************************************************************************************/
int BC3910_SetupMajorMinorFrames(tIfMS3910Channel* ch)
{
    int res = MS1553_DRV_OK;
    int i;
    int j;
    int rc;
    short nMinorFrame = 0;

    frameID = 0;

    for (i = 0;
         i < ch->BC.MAJOR_FRAME.num_minor_frames &&
         i < MAX_BC_MINOR_FRAMES;
         i++)
    {
        unsigned int minorf_id = 255;

        if (res == MS1553_DRV_ERROR)
            break;

        rc = GetMinorFrameIndexFromName3910(
            &ch->BC,
            ch->BC.MAJOR_FRAME.frame_transfer_name[i],
            &minorf_id);

        if (rc != 1)
        {
            sprintf(
                m3910_log_buffer,
                "ERROR Setup3910BusController: major-frame minor '%s' not found",
                ch->BC.MAJOR_FRAME.frame_transfer_name[i]);

            LogWrite(LOG_EVENT, m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        frameID++;

        /*
         * IMPORTANT:
         * The transfer index is local to each hardware minor frame.
         */
        tr_num = 0;

        /*
         * Clear the descriptor in case the function is called again or a
         * previous frame contained more transfers.
         */
        memset(
            &xMinorFrame[frameID - 1],
            0,
            sizeof(xMinorFrame[frameID - 1]));

        for (j = 0;
             j < ch->BC.Minor_Frame[minorf_id].num_frame_transfers &&
             j < MAX_BC_FRAME_TRANSFERS;
             j++)
        {
            unsigned int trn_id_A = 255;
            unsigned int trn_id_B = 255;
            unsigned int trn_bus_type = 0;
            int tr_id;

            const char* transfer_name =
                ch->BC.Minor_Frame[minorf_id].frame_transfer_name[j];

            rc = GetTransferIndexFromName3910(
                &ch->BC,
                transfer_name,
                &trn_bus_type,
                &trn_id_A,
                &trn_id_B);

            if (rc != 1)
            {
                sprintf(
                    m3910_log_buffer,
                    "ERROR Setup3910BusController: transfer '%s' "
                    "in minor frame '%s' not found",
                    transfer_name,
                    ch->BC.Minor_Frame[minorf_id].name);

                LogWrite(LOG_EVENT,m3910_log_buffer);
                return MS1553_DRV_ERROR;
            }

            for (tr_id = 0; tr_id < ch->BC.num_transfers; tr_id++)
            {
                if (strcmp(
                        transfer_name,
                        ch->BC.TRANSFER[tr_id].name) == 0)
                {
                    break;
                }
            }

            if (tr_id >= ch->BC.num_transfers)
            {
                sprintf(
                    m3910_log_buffer,
                    "ERROR: transfer index for '%s' not found",
                    transfer_name);

                LogWrite(LOG_EVENT,m3910_log_buffer);
                return MS1553_DRV_ERROR;
            }

            xMinorFrame[frameID - 1].xid[tr_num] =
                (AiInt8)ch->BC.TRANSFER[tr_id].headerId;

            xMinorFrame[frameID - 1].instr[tr_num] =
                API_BC_INSTR_TRANSFER;

            tr_num++;
        }

        /*
         * Use the number actually inserted, not the XML count blindly.
         */
        xMinorFrame[frameID - 1].cnt = (AiInt8)tr_num;
        xMinorFrame[frameID - 1].id = (AiUInt8)frameID;

        xMajorFrame.fid[frameID - 1] = (AiUInt8)frameID;

        res = check3910Return(
            ApiCmdBCFrameDef(
                ulModHandle,
                0,
                &xMinorFrame[frameID - 1]));

        if (res != MS1553_DRV_OK)
        {
            sprintf(
                m3910_log_buffer,
                "ApiCmdBCFrameDef failed for minor '%s', "
                "frameID=%d, transfer count=%d",
                ch->BC.Minor_Frame[minorf_id].name,
                frameID,
                tr_num);

            LogWrite(LOG_EVENT,m3910_log_buffer);
            return res;
        }

        nMinorFrame++;
    }

    xMajorFrame.cnt = nMinorFrame;

    res = check3910Return(
        ApiCmdBCMFrameDefEx(
            ulModHandle,
            0,
            &xMajorFrame));

    return res;
}
	
		//--------------------------
        //   BC MAJOR FRAME SETUP
        //--------------------------


/****************************************************************************************/
/* BC1553_SetupMajorFrame: performs setup of the bus controller major frame             */
/****************************************************************************************/
int BC3910_SetupMajorFrame ( tIfMS3910Channel* ch )
{
	int                    	res     = MS1553_DRV_OK;    // default: setup ok
	int                    	i, idx;
	int 					rc = 0;;
	
	//TODO: da rivedere completamente
	
#ifdef ENABLE_IF_1553 
	
	//------ ESTRATTO DAL VECCHIO ---------------------------
	
	// define the sequence of minor frames within the major frame
	
	idx                           = 0;
	
	// only one minor frame: set id=1
	ch->BC.MAJOR_FRAME.frame_id = 1;
	
    for ( i=0 ; i<ch->BC.MAJOR_FRAME.num_minor_frames ; i++ )
	{
		unsigned int minorf_id = 0;
		
		rc = GetMinorFrameIndexFromName3910 ( &(ch->BC) , ch->BC.MAJOR_FRAME.frame_transfer_name[i] , &minorf_id );
		if ( rc == 1 )
		{
			//TODO
		}
		else
		{
			// error: transfer not found
			sprintf  ( m3910_log_buffer , "ERROR BC1553_SetupMajorFrame: minor frame %s not found" , ch->BC.MAJOR_FRAME.frame_transfer_name[i] );
			LogWrite(LOG_EVENT, m3910_log_buffer );
	
			res = MS1553_DRV_ERROR;
			break;
		}		
	}
	
	if ( rc < 0 )
	{
		LogWrite(LOG_EVENT, "ERROR Setup1553BusController: could not create major frame" );

		res = MS1553_DRV_ERROR;
	}
	
#endif
	
	return res;
}
        
        //--------------
        //   BC SETUP
        //--------------

/****************************************************************************************/
/* Setup1553BusController: performs setup of a bus controller on a MIL-STD-1553 channel */
/****************************************************************************************/
int Setup3910BusController ( tIfMS3910Channel* ch )
{
	int                     res = MS1553_DRV_OK, errval = 0;
	int                    	i;							// idx of MAJOR_FRAME
    int						j;							// idx of MINOR_FRAME
	int 					rc = 0;
	short					nMinorFrame = 0;
	
#ifdef ENABLE_IF_1553 
	
		// setup of all transfersl 
		res = BC3910_SetupTransfers (ch);
		if ( !res ){
			
			memset(&xMinorFrame, 0, sizeof(xMinorFrame));
    		memset(&xMajorFrame, 0, sizeof(xMajorFrame));
			memset(&xAcyclicFrame, 0, sizeof(xAcyclicFrame));
			
			tr_num = 0;
			res = BC3910_SetupMajorMinorFrames( ch );
			
			tr_num = 0;
			res = BC3910_SetupAcyclicFrames( ch );
		}
	
#endif	
		return res;
}


        //-----------------------
        //   BUS MONITOR SETUP
        //-----------------------

/****************************************************************************************/
/* Setup1553BusMonitor: performs setup of a bus monitor on a MIL-STD-1553 channel       */
/****************************************************************************************/
/*int Setup1553BusMonitor ( tIfMS1553Channel* ch )
{
	ERRVAL  errval = MS1553_DRV_OK; 
	
#ifdef ENABLE_IF_1553   		
			//Create Bus Monitor terminal
			BTI1553_MonConfig(MONCFG1553_DEFAULT, CH0, hCore);
			
			//Configure Sequential Monitor
			BTICard_SeqConfig(SEQCFG_CONTINUOUS | SEQCFG_128K | SEQCFG_NOLOGFULL, hCore);      //SEQCFG_DEFAULT	
#endif
	
	return errval;
}*/

        //-----------------------
        //   DRIVER OPERATIONS
        //-----------------------

/****************************************************************************************/
/* setupRtDataBlock: performs setup of Remote terminal data blocks to read data         */
/****************************************************************************************/
/*int setupRtDataBlock ( tIfMS1553RemoteTerminal* rt ){
	
	int errval = MS1553_DRV_OK;
	
	for (int tr_id = 0; tr_id < rt->num_transfers; tr_id++ ){
		 errval = check1553Return( aceRTDataBlkCreate( CARDNUM, (short)tr_id, ACE_RT_DBLK_DOUBLE, NULL, 0 ) );
   		 errval = check1553Return( aceRTDataBlkMapToSA( CARDNUM, (short)tr_id, (short)rt->TRANSFER[tr_id].rt_subaddress, ACE_RT_MSGTYPE_RX | ACE_RT_MSGTYPE_TX, 0, TRUE ) );
		 
		 if (errval)
			 break ;
	}
	
	return (errval);
}*/


void DecodeAIM1553StatusWord(uint16_t StatusWord)
{
	static uint16_t previousStatusWord = 0;
	
    if (!StatusWord) return;

    uint16_t sw = StatusWord;
	
	if (StatusWord  == previousStatusWord) return;
	
	previousStatusWord = StatusWord;
    
	uint8_t terminal_flag = (sw & SW_TF_MASK) ? 1 : 0;
	uint8_t dynamic_bus   = (sw & SW_DBC_MASK) ? 1 : 0;
	uint8_t subsystem     = (sw & SW_SS_MASK) ? 1 : 0;
	uint8_t busy          = (sw & SW_BUSY_MASK) ? 1 : 0;
	uint8_t broadcast_cmd = (sw & SW_BCR_MASK) ? 1 : 0;
	uint8_t service_req   = (sw & SW_SR_MASK) ? 1 : 0;
	uint8_t msg_error     = (sw & SW_MSGERR_MASK) ? 1 : 0;
	uint8_t instr_bit     = (sw & SW_INSTR_MASK) ? 1 : 0;
	uint8_t terminal_addr = (sw & SW_TA_MASK) >> 11;   
	
	char buf[64];

	// Terminal address
	sprintf(buf, "RT Address: %u", terminal_addr);
	SetCtrlVal(mainHandle, PNL_MAIN_RT_ADDRESS, buf);

	// Message Error
	sprintf(buf, "Message Error: %u", msg_error);
	SetCtrlVal(mainHandle, PNL_MAIN_MSG_ERROR, buf);

	// Instrumentation Bit
	sprintf(buf, "Instrumentation Bit: %u", instr_bit);
	SetCtrlVal(mainHandle, PNL_MAIN_INSTRUMENTATION_BIT, buf);

	// Service Request
	sprintf(buf, "Service Request: %u", service_req);
	SetCtrlVal(mainHandle, PNL_MAIN_SERVICE_REQUEST, buf);

	// Broadcast Command
	sprintf(buf, "Broadcast Command: %u", broadcast_cmd);
	SetCtrlVal(mainHandle, PNL_MAIN_BROADCAST_CMD, buf);

	// Busy
	sprintf(buf, "Busy: %u", busy);
	SetCtrlVal(mainHandle, PNL_MAIN_BUSY, buf);

	// Subsystem Flag
	sprintf(buf, "Subsystem Flag: %u", subsystem);
	SetCtrlVal(mainHandle, PNL_MAIN_SUBSYSTEM_FLAG, buf);

	// Dynamic Bus Control
	sprintf(buf, "Dynamic Bus Control: %u", dynamic_bus);
	SetCtrlVal(mainHandle, PNL_MAIN_DYNAMIC_BUS_CTRL, buf);

	// Terminal Flag
	sprintf(buf, "Terminal Flag: %u", terminal_flag);
	SetCtrlVal(mainHandle, PNL_MAIN_TERMINAL_FLAG, buf);

}


AiReturn IsQueueDataAvailable(AiUInt32 boardHandleIn, AiUInt8 ucQueueId, AiUInt32 * pulDataAvailable)
{
    AiReturn                 retVal     = 0;
    TY_API_DATA_QUEUE_READ   xDataQueue;
    TY_API_DATA_QUEUE_STATUS xDataQueuStatus;

    memset(&xDataQueue,      0, sizeof(xDataQueue));
    memset(&xDataQueuStatus, 0, sizeof(xDataQueuStatus));

    // read 0 bytes to check if data is available
    xDataQueue.id             = ucQueueId;
    xDataQueue.bytes_to_read  = 0;
    xDataQueue.buffer         = NULL;

    retVal = ApiCmdDataQueueRead(boardHandleIn, &xDataQueue, &xDataQueuStatus);
    AIM_CHECK_RESULT_RETURN( retVal );

    if( pulDataAvailable ) 
        *pulDataAvailable = xDataQueuStatus.bytes_in_queue;

    return 0;
}


AiReturn MilUtilBMLsShowData(MIL_UTIL_BM_ITERATOR * pIterator)
{
    AiUInt8  ucBMEntryType = 0;
    AiUInt32 ulBMEntryData = 0;
    AiUInt32 ulCurrentEntry = 0;
    AiReturn ret = API_OK;

    if (pIterator->iterator_position >= pIterator->buffer_end)
        return API_ERR_QUEUE_EMPTY;

    if ((pIterator->iterator_position + 3) > pIterator->buffer_end)
        return API_ERR;

    do
    {
        // Interpret BM entry
        ulCurrentEntry = BSWAP32(*pIterator->iterator_position);
        ucBMEntryType = (AiUInt8)(ulCurrentEntry >> 28); // Bits 28 .. 31
        ulBMEntryData = (AiUInt32)(ulCurrentEntry & 0x3ffffff); // Bits  0 .. 26

        // -- Message data interpretation ---
		
        // RT RECEIVE: COMMAND WORD -> STATUS WORD -> DATA WORD
        // RT ADdress, Dataword count, data word value
        switch (ucBMEntryType)
        {

		AiUInt32 StatusWord = 0;
        	case 0xb: // Status Word    (Pri)
			
			StatusWord = (uint16_t)(ulBMEntryData & 0xFFFF);
			
			DecodeAIM1553StatusWord(StatusWord);
			/*
            receivedFrame.status_word = (ulBMEntryData & 0xFFFF);

            //if(receivedFrame.word_num!=0 && receivedFrame.type == TYPE_BC_TO_RT && callRegisterCallBack==0) // Call print data callback
            if(receivedFrame.type == TYPE_BC_TO_RT && callRegisterCallBack!=0) // Call print data callback
                CallCallback();
			
			*/

            //printf(")\n");
            break;
        default: // Reserved 4..7
            // Ignored
            break;
        }

        pIterator->iterator_position++;

        if (pIterator->iterator_position >= pIterator->buffer_end)
            break;

    } while (ret == API_OK);

    // -- clean up ---- 

    return ret;
}


AiReturn ReadData(AiUInt32 boardHandleIn, AiUInt8 ucQueueId, AiUInt32 ulDataAvailable)
{
    AiReturn retVal = 0;
    AiUInt8 *aucRecordingBuffer;
    TY_API_DATA_QUEUE_READ xDataQueue;
    TY_API_DATA_QUEUE_STATUS xDataQueuStatus;
    MIL_UTIL_BM_ITERATOR   xBmIterator;

    aucRecordingBuffer = (AiUInt8 *)AiOsMalloc(ulDataAvailable);
    if(aucRecordingBuffer==0)
    {
        //printf("unable to allocate aucRecordingBuffer\n");
        return 1;
    }

    memset( aucRecordingBuffer, 0, ulDataAvailable );
    memset(&xDataQueue, 0, sizeof(xDataQueue));
    memset(&xDataQueuStatus, 0, sizeof(xDataQueuStatus));

    xDataQueue.id     = ucQueueId;
    xDataQueue.buffer = aucRecordingBuffer;

    xDataQueue.bytes_to_read = ulDataAvailable;


    retVal = ApiCmdDataQueueRead(boardHandleIn, &xDataQueue, &xDataQueuStatus);
    AIM_CHECK_RESULT_RETURN( retVal );

    if ((xDataQueuStatus.status & 0xFFFF))
    {
        //printf("Error : ApiCmdDataQueueRead failed with status 0x%X\n", xDataQueuStatus.status);
        return 1;
    }

    // Save buffer to file
    //FILE *pFile = fopen( "file.txt" , "a" );
    //fwrite(aucRecordingBuffer, 1, xDataQueuStatus.bytes_transfered, pFile);
    //fclose(pFile);

    MIL_UTIL_BM_INIT_ITERATOR(&xBmIterator, aucRecordingBuffer, xDataQueuStatus.bytes_transfered);

    retVal = MilUtilBMLsShowData(&xBmIterator);
    if (retVal != API_ERR_QUEUE_EMPTY)
        AIM_CHECK_RESULT_RETURN( retVal );

    AiOsFree( aucRecordingBuffer );

    return 0;
}


int CVICALLBACK threadMonitoring(void *args)
{
    AiReturn retVal = 0;
    tArgumentThreadMonitor *threadArgs = (tArgumentThreadMonitor *)args;
    unsigned int boardHandleIn = threadArgs->boardHandleIn;
    AiUInt32 timeout_counter = 0;
    AiUInt32 ulDataAvailable = 0;
    AiUInt8 ucQueueId = threadArgs->ucQueueId;

    flagStopThread = 0;

    do
    {
        retVal = IsQueueDataAvailable(boardHandleIn, ucQueueId, &ulDataAvailable);
        if (retVal != 0)
            break;

        if (timeout_counter < 10)
        {
            if (ulDataAvailable < GLOBAL_RECORDING_BUFFER_SIZE)
            {
                AiOsSleep(50);
                timeout_counter++;
                continue;
            }
            else
            {
                timeout_counter = 0;
            }
        }

        if (ulDataAvailable > 0)
        {
            retVal = ReadData(boardHandleIn, ucQueueId, ulDataAvailable);
            if (retVal != 0)
                break;
        }

        if (flagStopThread == 1)
            break;

    } while (1);

    AiOsSleep(100);

    ApiCmdBMHalt(boardHandleIn, 0);
    ApiCmdDataQueueControl(boardHandleIn, ucQueueId, API_DATA_QUEUE_CTRL_MODE_STOP);

    AiOsSleep(300);

    do
    {
        retVal = IsQueueDataAvailable(boardHandleIn, ucQueueId, &ulDataAvailable);
        if (retVal != 0)
            break;

        if (ulDataAvailable == 0)
            break;

        retVal = ReadData(boardHandleIn, ucQueueId, ulDataAvailable);
        if (retVal != 0)
            break;

    } while (1);

    ApiCmdDataQueueClose(boardHandleIn, ucQueueId);

    free(threadArgs);

    return 0;
}



/*********************************************************************************/
/* MS1553_Init: open and configure MIL-STD-1553 communication (BC)               */
/*********************************************************************************/
int MS3910_BCInit ( tIfMS3910* if_mil )
{
	char		errMsg[80] = {0};
	int  		errval = MS1553_DRV_OK; 
	int     	i;
   	TY_API_OPEN	xApiOpen ;
	AiUInt32 ulMajorAddr = 0;
    AiUInt32 aulMinorAddr[64];
    AiInt16  wBoardCount = 0;
	
#ifdef ENABLE_IF_1553   		
	
	// Board Init

	ApiInit();
	
	for (i = 0; i < if_mil->Num1553Channels; i++)
    {
		// channel open
		// ......
		if (if_mil->CH[i].ch_is_rt)
			continue ;
		
		
		xApiOpen.ul_Module = if_mil->Module-1;
		
		
		if( if_mil->CH[i].ch_id == 1 )		xApiOpen.ul_Stream = API_STREAM_1;
		else if( if_mil->CH[i].ch_id == 2 )	xApiOpen.ul_Stream = API_STREAM_2;
    	errval = check3910Return( ApiConnectToServer ( if_mil->ipAddress , &wBoardCount ) );
    	if (errval)
    		return(MS1553_DRV_ERROR);
		
    	AiOsSnprintf(xApiOpen.ac_SrvName, 28, AiTrue, "%s", if_mil->ipAddress);
		errval = check3910Return( ApiOpenEx( &xApiOpen, &ulModHandle ) );
    	if (errval)
    		return(MS1553_DRV_ERROR);		
		
		errval = check3910Return( ApiCmdBCIni( ulModHandle, 0, 0, 0, 0, 0 ) );
    	if (errval)
    		return(MS1553_DRV_ERROR);								/*Return the error*/
		
		ApiCmdCalCplCon(ulModHandle, 0, API_CAL_BUS_PRIMARY, API_CAL_CPL_EXTERNAL);
		ApiCmdCalCplCon(ulModHandle, 0, API_CAL_BUS_SECONDARY, API_CAL_CPL_EXTERNAL);
		
		// channel configuration
		errval = Setup3910Channel ( &(if_mil->CH[i]) );
		if ( errval < 0 )
		{
			if_mil->CH[i].status = MS1553_DRV_ERROR;
			errval               = MS1553_DRV_ERROR;
			break;
		}	
		
		if ( errval == MS1553_DRV_OK )
		{					
			// BC start configuration
		    memset ( &(if_mil->CH[i].BC.bcStart) , 0 , sizeof(M3910BCStartIn) );
		    // - start BC operation immediately
		    if_mil->CH[i].BC.bcStart.mStartMode = M3910_BC_START_IMMEDIATELY;
		    // - 0=execute the major frame continuously
		    if_mil->CH[i].BC.bcStart.mCount     = if_mil->CH[i].BC.MAJOR_FRAME.num_executions;
		    // - // minor frame time (msec)
		    if_mil->CH[i].BC.bcStart.mFrameTime =   (M1553Float)(if_mil->CH[i].BC.MAJOR_FRAME.major_frame_time_usec)
		                                          / (M1553Float)(1000.0);				
			
			// BC setup ------------------------------------------------------------------------------------------------------------------------
		    errval = (short)Setup3910BusController ( &(if_mil->CH[i]) );   		
			if ( errval < 0)
			{
				/*sprintf  ( m3910_log_buffer , "ERROR MS1553_Init: setup error for BC on channel %d" , if_mil->CH[i].ch_id );
				IfLogWrite ( m3910_log_buffer );*/
				
				return(MS1553_DRV_ERROR);
			}
			// BC setup fine -----------------------------------------------------------------------------------------------------------
		}
		// BC start
		errval = check3910Return( ApiCmdBCStart( ulModHandle, 0, API_BC_START_IMMEDIATELY, if_mil->CH[i].BC.MAJOR_FRAME.num_executions,  if_mil->CH[i].BC.bcStart.mFrameTime, 0, &ulMajorAddr, aulMinorAddr ) );
		
		
		
		// SET UP BUS MONITOR 
	    TY_API_BM_CAP_SETUP xCaptureMode;
   		AiUInt32  size = 0;
		

	    tArgumentThreadMonitor *args = malloc(sizeof *args);
	    args->boardHandleIn = ulModHandle;


	    // Setup Bus Monitor for Low speed Recording
	    errval = ApiCmdBMIni( ulModHandle, 0 );
		
		AIM_CHECK_RESULT_RETURN(errval);

	    memset( &xCaptureMode, 0, sizeof(xCaptureMode) );
	    xCaptureMode.cap_mode = API_BM_CAPMODE_RECORDING;
	    errval = ApiCmdBMCapMode( ulModHandle, 0, &xCaptureMode );
		
		AIM_CHECK_RESULT_RETURN(errval);

	    // Start Bus Monitor
	    errval = ApiCmdBMStart( ulModHandle, 0 );
		
		AIM_CHECK_RESULT_RETURN(errval);
		
		if( if_mil->CH[i].ch_id == 1 )		args->ucQueueId = API_DATA_QUEUE_ID_BM_REC_BIU1;
		else if( if_mil->CH[i].ch_id == 2 )	args->ucQueueId = API_DATA_QUEUE_ID_BM_REC_BIU2;
		

	    // open data queue
	    errval = ApiCmdDataQueueOpen(ulModHandle, args->ucQueueId, &size);
	    AIM_CHECK_RESULT_RETURN(errval);

	    // start data queue
	    errval = ApiCmdDataQueueControl(ulModHandle, args->ucQueueId, API_DATA_QUEUE_CTRL_MODE_START);
	    AIM_CHECK_RESULT_RETURN(errval);

	    // Start thread monitoring
	    //pthread_create(&threadMonitoringid, NULL, threadMonitoring, args);
	    CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE, threadMonitoring, args, &threadMonitoringid);
		
	}
	
		
#endif

	return(MS1553_DRV_OK);
}

int stopBusMonitoring(unsigned int boardHandleIn)
{
    flagStopThread = 1;

    //pthread_join(threadMonitoringid, NULL);
	
	if(threadMonitoringid)
	{
		CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE, threadMonitoringid, 0);
	}
	
    return 0;
}



/*********************************************************************************/
/* MS1553_Close: close MIL-STD-1553 communication                                */
/*********************************************************************************/
int MS3910_BCClose ( tIfMS3910* if_mil )
{
	int res = MS1553_DRV_OK;
	stopBusMonitoring(ulModHandle);
	
#ifdef ENABLE_IF_1553    
	//stop bus controller
	res = check3910Return( ApiCmdBCHalt( ulModHandle, 0 ) );
	res = check3910Return( ApiClose ( ulModHandle ) );
	ApiExit() ;
	
#endif
	
	return(res);
}

int write3910DataBlock  ( tIfMS3910Transfer* trn, AiUInt16 *CurrDataWord, int nDataBlkID ){

	int res = MS1553_DRV_OK;
	
	int res_get_lock = CmtGetLock( lockHandle );
	
	if( speedSwitch == HS_MODE ){
		AiUInt16 uwOutIndex  = 0;
    	AiUInt16 uwAllocInfo = 0;
		AiUInt32 ulOutAddr = 0;
		res = check3910Return( Api3910CmdHsBufDef(ulModHandle,
    	    					API_BUF_RT_MSG,
    	    					(AiUInt16)nDataBlkID,          /* HS HID defined with Api3910CmdHsRTBHDef     */
    	    					1,          /* Index in buffer queue                       */
    	    					(AiUInt16)trn->wc_mc + 3, /* Size of buffer to allocate                  */
    	    					3,                             /* Write data to first data word after fcpa/da */
    	    					(AiUInt16)trn->wc_mc,     /* Copy all data                               */
    	    					CurrDataWord,                  /* Data array                                  */
    	    					&uwOutIndex, &uwAllocInfo, &ulOutAddr) );
	}
	else if( speedSwitch == LS_MODE ){
		AiUInt16 uwBufferId  = 0;
    	AiUInt32 ulBufferAddress = 0;
		res = check3910Return( ApiCmdBufDef(ulModHandle, 0,
    	    API_BUF_RT_MSG,
    	    (AiUInt16)nDataBlkID,          /* HS HID defined with Api3910CmdHsRTBHDef     */
    	    1,          				/* buffer index in buffer queue                */
    	    (AiUInt8)trn->wc_mc,     /* Copy all data                               */
    	    CurrDataWord,
    	    &uwBufferId,
    	    &ulBufferAddress) );
	}
	
	int res_release_lock = CmtReleaseLock ( lockHandle );
	
	return (res);
}

int read3910TrDataBlock ( tIfMS3910Transfer* trn, AiUInt16 *CurrDataWord, int nDataBlkID )
{
	int res = MS1553_DRV_OK;
	
	int res_get_lock = CmtGetLock( lockHandle );
	
	if( speedSwitch == HS_MODE ){
		AiUInt16 uwBufferId  = 0;
    	AiUInt32 ulBufferAddress = 0;
		res = check3910Return( Api3910CmdHsBufRead(ulModHandle,
    	    					API_BUF_RT_MSG,
    	    					(AiUInt16)nDataBlkID,          /* HS HID defined with Api3910CmdHsRTBHDef     */
    	    					1,
    	    					3,           		           /* Skip FCPA/DA                                */
    	    					(AiUInt16)trn->wc_mc,     /* Copy all data                               */
    	    					&uwBufferId,
    	    					&ulBufferAddress,
    	    					CurrDataWord) );
	}										  
	else if ( speedSwitch == LS_MODE ){
    	AiUInt16 uwOutIndex     = 0;
    	AiUInt32 ulOutAddr      = 0;

    	res = check3910Return( ApiCmdBufRead(ulModHandle,
       							0,
       							API_BUF_RT_MSG,
       							(AiUInt16)nDataBlkID,
       							1,
       							(AiUInt8)trn->wc_mc,
       							CurrDataWord,
       							&uwOutIndex,
       							&ulOutAddr) );
	}
	
	int res_release_lock = CmtReleaseLock ( lockHandle );
	
	return (res);
}

/*********************************************************************************/
/* MS1553_ReadData: reads data from a BC channel transfer                        */
/*********************************************************************************/
int MS3910_ReadData ( M3910Handle ch_handle , tIfMS3910Transfer* trn , uint16_t CurrDataWord[2048], int nDataBlkID )
{    
	int res = MS1553_DRV_OK;
	
#ifdef ENABLE_IF_1553    
	
	int res_get_lock = CmtGetLock( lockHandle );
	
	//printf("R<--------- inizio : %d\n", *(int*)ch_handle.value);

	int idx = 255;
	if (trn->transfer_id_A != 255)
	{
		idx = trn->transfer_id_A;
	}
	else if (trn->transfer_id_B != 255)
	{
		idx = trn->transfer_id_B;
	}	

	if (idx != 255)
	{
		if( speedSwitch == HS_MODE ){
			AiUInt16 uwBufferId  = 0;
    		AiUInt32 ulBufferAddress = 0;
			res = check3910Return( Api3910CmdHsBufRead(ulModHandle,
    		    					API_BUF_BC_MSG,
    		    					(AiUInt16)nDataBlkID,          /* HS HID defined with Api3910CmdHsRTBHDef     */
    		    					1,          /* buffer index in buffer queue                */
    		    					3,           		           /* Skip FCPA/DA                                */
    		    					(AiUInt16)trn->wc_mc,     /* Copy all data                               */
    		    					&uwBufferId,
    		    					&ulBufferAddress,
    		    					CurrDataWord) );
		} 				 /*Read the data received by the RT*/
		else if ( speedSwitch == LS_MODE ){
    		AiUInt16 uwOutIndex     = 0;
    		AiUInt32 ulOutAddr      = 0;

    		res = check3910Return( ApiCmdBufRead(ulModHandle,
        							0,
        							API_BUF_BC_MSG,
        							(AiUInt16)nDataBlkID,
        							1,
        							(AiUInt8)trn->wc_mc,
        							CurrDataWord,
        							&uwOutIndex,
        							&ulOutAddr) );
		}		
	}
	else
	{
		// error : transfer id not valid
		sprintf  ( m3910_log_buffer , "ERROR ST3910BC_ReadData: transfer id (A/B) of transfer %s not valid",trn->name);
		res = MS1553_DRV_ERROR;
	}
	
	// ADD the status word pointer
	
	/*
	
        // Extract status word depending on transfer type
        if (trn->transfer_type == C_TRANSFERTYPE_RT_TO_BC) {
            // RT?BC: [CW][SW][Data...]
            if (StatusWord) *StatusWord = raw[1];
            memcpy(CurrDataWord, &raw[2], trn->wc_mc * sizeof(uint16_t));
        } else {
            // BC?RT: [CW][Data...][SW]
            if (StatusWord) *StatusWord = raw[1 + trn->wc_mc];  // SW after data words
            memcpy(CurrDataWord, &raw[1], trn->wc_mc * sizeof(uint16_t));
        }
	
	
	*/
	
	//// 
	
	
	/*
	// ---- DEBUG: dump RX CurrDataWord only ----
	if (trn->name && strcmp(trn->name, "Status") != 0)
	{
	    char *p = m3910_log_buffer;
	    int offset = 0;

	    int max_dw = (int)trn->wc_mc - 1;
	    if (max_dw < 0) max_dw = 0;
	    if (max_dw > 2047) max_dw = 2047;

	    offset += sprintf(p + offset, "RX [%s] :", trn->name);

	    for (int j = 0; j <= max_dw; j++)
	    {
	        offset += sprintf(p + offset, " %04X", CurrDataWord[j]);

	        if (offset > 1800)
	        {
	            IfLogWrite_TEMP(m3910_log_buffer);
	            offset = 0;
	            offset += sprintf(p + offset, "RX [%s] cont:", trn->name);
	        }
	    }

	    IfLogWrite_TEMP(m3910_log_buffer);
	}
	*/

	
	
	//printf("R<--------- fine   : %d\n", *(int*)ch_handle.value);
	
	int res_release_lock = CmtReleaseLock ( lockHandle );
	
#endif
     
    return(res);
}


/*********************************************************************************/
/* MS1553_WriteData: updates data on a BC channel transfer                       */
/*********************************************************************************/
int MS3910_WriteData ( M3910Handle ch_handle , tIfMS3910Transfer* trn , uint16_t CurrDataWord[2048], int nDataBlkID )
{
	int res = MS1553_DRV_OK;
	
#ifdef ENABLE_IF_1553    
	
	int res_get_lock = CmtGetLock( lockHandle );
	
	//printf("W---------> inizio : %d\n", *(int*)ch_handle.value);
	
	int idx = 255;
	if (trn->transfer_id_A != 255)
	{
		idx = trn->transfer_id_A;
	}
	else if (trn->transfer_id_B != 255)
	{
		idx = trn->transfer_id_B;
	}	

	if (idx != 255)
	{
		if( speedSwitch == HS_MODE ){
			AiUInt16 uwOutIndex  = 0;
    		AiUInt16 uwAllocInfo = 0;
			res = check3910Return( Api3910CmdHsBufDef(ulModHandle,
    		    					API_BUF_BC_MSG,
    		    					(AiUInt16)nDataBlkID,       /* HS HID defined with Api3910CmdHsRTBHDef     */
    		    					1,       /* Index in buffer queue                       */
    		    					(AiUInt8)trn->wc_mc + 3,            /* Size of buffer to allocate                  */
    		    					3,                          /* Write data to first data word after fcpa/da */
    		    					(AiUInt8)trn->wc_mc ,  /* Copy all data                               */
    		    					CurrDataWord,               /* Data array                                  */
    		    					&uwOutIndex, &uwAllocInfo, NULL) );
		}
		else if ( speedSwitch == LS_MODE ){
			
    		AiUInt16 uwOutIndex     = 0;
    		AiUInt32 ulLocalOutAddr = 0;
			uint16_t LsCurrDataWord[64] = {0};
			memcpy(LsCurrDataWord, CurrDataWord, 64);
			res = check3910Return( ApiCmdBufDef(ulModHandle, 0,
        							API_BUF_BC_MSG,
        							(AiUInt16)nDataBlkID,
        							1, /* write to buffer at index 1..n */
        							(AiUInt8)trn->wc_mc,
        							LsCurrDataWord,
        							&uwOutIndex,
        							&ulLocalOutAddr) );
		}
	}
	else
	{
		// error : transfer id not valid
		sprintf  ( m3910_log_buffer , "ERROR ST3910BC_WriteData: transfer id (A/B) of transfer %s not valid",trn->name);
		res = MS1553_DRV_ERROR;
	}
	

	//printf("W---------> fine   : %d\n", *(int*)ch_handle.value);
	
	int res_release_lock = CmtReleaseLock ( lockHandle );
	
#endif	

	return(res);
}


/*********************************************************************************/
/* MS1553_SendAcyclicFrame: sends an input acyclic frame on an input BC channel  */
/*********************************************************************************/
int MS3910_SendAcyclicFrame ( tIfMS3910AcyclicFrame frame, tIfMS3910Channel ch, int frameID )
{
	int 		res					= MS1553_DRV_OK;
	char *errMsg;
	
	res = ApiCmdBCAcycPrep(ulModHandle, 0, &xAcyclicFrame[frameID]);
	
	
	if (res)
	{
		errMsg = ApiGetErrorMessage(res);
		sprintf  ( m3910_log_buffer , "Error on 3910 card: %s\n", errMsg );
    	LogWrite(LOG_EVENT, m3910_log_buffer);
	}
	
	res = ApiCmdBCAcycSend(ulModHandle, 0, API_BC_ACYC_SEND_IMMEDIATELY, 0, 0);
	
	return(res);
}
