#define _AIM_WINDOWS
#include "AiOs.h"
#include "Api429.h"
#include "Api429Lib.h"
#include "arinc429IF.h"
#include <stdio.h>
#include <stdlib.h>

/*
#define AIM_CHECK_RESULT( x ) if( x != 0 ){ \
                                    fprintf( stderr, "\r\n"); \
                                    fprintf( stderr, "ERROR: %s (%d)\r\n", Api429LibErrorDescGet(x), x); \
                                    fprintf( stderr, "%s:%d\r\n", __FILE__, __LINE__ ); \
                                    fprintf( stderr, "\r\n"); \
                              };
*/
/*                              
#define AIM_CHECK_RESULT_RETURN( x ) if( x != 0 ){ \
                                            AIM_CHECK_RESULT( x ); \
                                            return x; \
                                     };
*/

#define AIM_CHECK_RESULT_RETURN( x ) if( x != 0 ){ \
                                            return x; \
                                     };

callbackRxDataWord callRegisterCallBack;

static void AI_CALL_CONV monitoringInterruptFunction(AiUInt8 boardHandle, AiUInt8 channelId, enum api429_event_type type, struct api429_intr_loglist_entry* x_Info);


int getChannelInfo(tChannelConfList channelConfList, unsigned int channel_id, AiBoolean *getAuto_parity, enum api429_speed *getChSpeed, AiUInt16 *getFtm, enum eChannelType *type)
{
    unsigned char foundItem = 0;

    // Get channel configuration
    for(unsigned int cntCh=0; cntCh<channelConfList.channels_num; cntCh++)
    {
        if(channelConfList.channels[cntCh].id==channel_id)
        {
            // Get Parity
            if(channelConfList.channels[cntCh].parity==CHANNEL_PARITY_DISABLE)
                *getAuto_parity = 0;
            else
                *getAuto_parity = 1;

            // Get Speed
            if(channelConfList.channels[cntCh].speed==CHANNEL_SPEED_LOW)
                *getChSpeed = API429_LO_SPEED;
            else
                *getChSpeed = API429_HI_SPEED;

            // Get type
            *type = channelConfList.channels[cntCh].type;

            // Get frame time
            *getFtm = channelConfList.channels[cntCh].frame_time;

            foundItem = 1;

            break;
        }
    }

    if(foundItem==0)
    {
        // Channel not found. Invalid data
        return AI429_ERR_INVALID_CHANNEL_MODE;
    }

    return 0;
}

char* getErrorStringArinc429(int retVal)
{
    char *error;
    error = (char*)malloc(sizeof(char) * 256);
    sprintf(error, "%.256s", Api429LibErrorDescGet(retVal));
    return error;
}

int initArinc429(unsigned char *boardHandle)
{
	int ret = Api429LibInit();
    AiReturn retVal = 0;

    //printf("\nInit 429. Board found: %d '%s'\n", ret, Api429LibErrorDescGet(0));

    retVal = Api429BoardOpen(API429_BOARD_1, "local" , boardHandle ); // localhost
    AIM_CHECK_RESULT_RETURN(retVal);

    return 0;
}

int closeArinc429(unsigned char boardHandle)
{
    AiReturn retVal = 0;

    for(int cntChannel=0; cntChannel<32;cntChannel++)
    {
        retVal = Api429ChannelClear( boardHandle , cntChannel+1 ) ;
        AIM_CHECK_RESULT_RETURN(retVal);
		
    }

    retVal = Api429BoardClose ( boardHandle ) ;
    AIM_CHECK_RESULT_RETURN(retVal);

    Api429LibExit();

    return 0;
}

int sendSingleFrame(unsigned char boardHandleIn, tChannelConfList channelConfList, unsigned char channelIdIn, tFrameList frameList, tMinorFrame minorFrame, unsigned int *sentFrameCount)
{
    AiUInt8 boardHandle = (AiUInt8)boardHandleIn;
    AiUInt8 channelId = (AiUInt8)channelIdIn;
    AiReturn retVal = 0;
    AiUInt32 *aulLabels;
    AiUInt32 ulEntriesWritten;
    AiUInt8 b_TxStatus;
    AiUInt32 l_GlbCnt;
    AiBoolean auto_parity = 0;
    AiUInt16 w_Ftm = 10;
    enum api429_speed chSpeed;
    unsigned int cntSendFrame = 0;
    enum eChannelType chType;

    *sentFrameCount = 0;

    // Get channel configuration
    retVal = getChannelInfo(channelConfList,
                            channelId,
                            &auto_parity,
                            &chSpeed,
                            &w_Ftm,
                            &chType);
    AIM_CHECK_RESULT_RETURN(retVal);

    if(chType!=CHANNEL_TYPE_TX)
        return AI429_ERR_INVALID_CHANNEL;

    // Enable TX FIFO mode (check the auto parity setting)
    retVal = Api429TxInit(boardHandle, channelId, API429_TX_MODE_FIFO, auto_parity);
    AIM_CHECK_RESULT_RETURN(retVal);

    // Set channel velocity
    retVal = Api429ChannelSpeedSet( boardHandle, channelId, chSpeed);
    AIM_CHECK_RESULT_RETURN(retVal);

    // Start the TX channel
    retVal = Api429ChannelStart(boardHandle, channelId);
    AIM_CHECK_RESULT_RETURN(retVal);

    // put new data into the FIFO
    aulLabels = (AiUInt32*)malloc(sizeof(AiUInt32) * minorFrame.frame_item_num);
    for(unsigned int cntFrmItem=0; cntFrmItem<minorFrame.frame_item_num; cntFrmItem++)
    {
        // Build the FRAME
        for(unsigned int cntFramList=0; cntFramList<frameList.frames_num; cntFramList++)
        {
            if(frameList.frames[cntFramList].id == minorFrame.frame_item[cntFrmItem].frame_id)
            {
                aulLabels[cntFrmItem] = frameList.frames[cntFramList].WORD;
                cntSendFrame++;
            }
        }
    }

    // Check frames size
    if(cntSendFrame!=minorFrame.frame_item_num)
        return AI429_ERR_INVALID_SIZE;

    retVal = Api429TxFifoDataWordsWrite(boardHandle, channelId, minorFrame.frame_item_num, aulLabels, AiFalse, &ulEntriesWritten);
    AIM_CHECK_RESULT_RETURN(retVal);

    // clean up
    retVal = Api429ChannelHalt(boardHandle, channelId);
    AIM_CHECK_RESULT_RETURN(retVal);

    Sleep(1);

    // Get sent frame
    retVal = Api429TxStatusGet(boardHandle, channelId, &b_TxStatus, sentFrameCount);
    AIM_CHECK_RESULT_RETURN(retVal);

    free(aulLabels);

    return 0;
}

int startScheduler(unsigned char boardHandleIn, tSchedulerFrame schedulerFrame, tChannelConfList channelConfList, tFrameList frameList)
{
    AiUInt8 boardHandle = (AiUInt8)boardHandleIn;
    AiReturn retVal = 0;
    AiUInt32 *aul_Frames;

    // Build the MAJOR FRAME
    for(unsigned int cntMajFrm=0; cntMajFrm<schedulerFrame.major_frames_num; cntMajFrm++)
    {
		if( !schedulerFrame.majorFrames[cntMajFrm].minorFrames[0].frame_item_num )
			continue;
		
        AiBoolean auto_parity = 0;
        AiUInt8 channelId = schedulerFrame.majorFrames[cntMajFrm].channel_id;
        AiUInt16 w_Ftm = 10;
        enum api429_speed chSpeed;
        enum eChannelType chType;

        // Get channel configuration
        retVal = getChannelInfo(channelConfList,
                                schedulerFrame.majorFrames[cntMajFrm].channel_id,
                                &auto_parity,
                                &chSpeed,
                                &w_Ftm,
                                &chType);
        AIM_CHECK_RESULT_RETURN(retVal);

        if(chType!=CHANNEL_TYPE_TX)
            return AI429_ERR_INVALID_CHANNEL;

        // Setup a TX channel
        retVal = Api429TxInit(boardHandle, schedulerFrame.majorFrames[cntMajFrm].channel_id, API429_TX_MODE_FRAMING, auto_parity);
        AIM_CHECK_RESULT_RETURN(retVal);

        // Set channel velocity
        retVal = Api429ChannelSpeedSet( boardHandle, channelId, chSpeed );
        AIM_CHECK_RESULT_RETURN(retVal);

        // Change Frame time
        retVal = Api429TxFrameTimeSet(boardHandle, channelId, w_Ftm);
        AIM_CHECK_RESULT_RETURN(retVal);

        // Minor frame
        aul_Frames = (AiUInt32*)malloc(sizeof(AiUInt32) * schedulerFrame.majorFrames[cntMajFrm].minor_frames_num);
        for(unsigned int cntMinFrm=0; cntMinFrm<schedulerFrame.majorFrames[cntMajFrm].minor_frames_num; cntMinFrm++)
        {
            // Frame list
            struct api429_mframe_in  x_MFrame;
            struct api429_mframe_out x_MFrameInfo;
            AiUInt32 *aul_Xfers = (AiUInt32*)malloc(sizeof(AiUInt32) * schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item_num);
            for(unsigned int cntFrmItem=0; cntFrmItem<schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item_num; cntFrmItem++)
            {
                // Build the FRAME
                for(unsigned int cntFramList=0; cntFramList<frameList.frames_num; cntFramList++)
                {
                    if(frameList.frames[cntFramList].id == schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item[cntFrmItem].frame_id)
                    {
                        struct api429_xfer x_Xfer;
                        struct api429_xfer_out x_XferInfo;
                        AiUInt32 aul_XferLWord[1];

                        aul_XferLWord[0] = frameList.frames[cntFramList].WORD;

                        // Setup the frame
                        memset(&x_Xfer, 0, sizeof(x_Xfer));
                        x_Xfer.xfer_id = schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item[cntFrmItem].frame_id;
                        x_Xfer.xfer_type = API429_TX_LAB_XFER;
                        x_Xfer.err_type = API429_XFER_ERR_DIS;
                        x_Xfer.buf_size = 1;
                        x_Xfer.xfer_gap = 1;
                        retVal = Api429TxXferCreate(boardHandle, channelId, &x_Xfer, &x_XferInfo);
                        AIM_CHECK_RESULT_RETURN(retVal);

                        if ((x_XferInfo.ul_Status != 0) || (x_XferInfo.ul_FreeMem == 0))
                        {
                            // Api429TxXferCreate was unable to allocate memory
                            return AI429_ERR_NO_MORE_MEMORY;
                        }

                        // Setting the data to be sent
                        retVal = Api429TxXferBufferWrite(boardHandle, channelId, x_Xfer.xfer_id, 1, x_Xfer.buf_size, aul_XferLWord);
                        AIM_CHECK_RESULT_RETURN(retVal);

                        break;
                    }
                }

                aul_Xfers[cntFrmItem] = schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item[cntFrmItem].frame_id;
            }

            // Send the transfer defined above within Minor Frame 0
            memset(&x_MFrame, 0, sizeof(x_MFrame));
            x_MFrame.ul_FrmId = schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].id;
            x_MFrame.ul_XferCnt = schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].frame_item_num;
            x_MFrame.pul_Xfers = &aul_Xfers[0];
            retVal = Api429TxMinorFrameCreate(boardHandle, channelId, &x_MFrame, &x_MFrameInfo);
            AIM_CHECK_RESULT_RETURN(retVal);

            aul_Frames[cntMinFrm] = schedulerFrame.majorFrames[cntMajFrm].minorFrames[cntMinFrm].id;

            free(aul_Xfers);
        }

        // Build major frame
        retVal = Api429TxMajorFrameCreate(boardHandle, channelId, schedulerFrame.majorFrames[cntMajFrm].minor_frames_num, aul_Frames);
        AIM_CHECK_RESULT_RETURN(retVal);

        free(aul_Frames);
    }

    // Start all the TX channel
    for(unsigned int cntChId=0; cntChId<channelConfList.channels_num; cntChId++)
    {
        if(channelConfList.channels[cntChId].type == CHANNEL_TYPE_TX)
        {
            retVal = Api429ChannelStart(boardHandle, channelConfList.channels[cntChId].id);
            AIM_CHECK_RESULT_RETURN(retVal);
        }
    }

    return 0;
}

int stopScheduler(unsigned char boardHandleIn, tSchedulerFrame schedulerFrame, tChannelConfList channelConfList, tChannelTXResult channelTXResult)
{
    AiUInt8 boardHandle = (AiUInt8)boardHandleIn;
    AiReturn retVal = 0;
    AiUInt8 b_TxStatus;

    // Init tx results
    for(unsigned int cntChId=0; cntChId<channelConfList.channels_num; cntChId++)
        channelTXResult.results[cntChId].frame_count = 0;

    for(unsigned int cntMajFrm=0; cntMajFrm<schedulerFrame.major_frames_num; cntMajFrm++)
    {
		
        AiBoolean auto_parity = 0;
        AiUInt16 w_Ftm = 10;
        enum api429_speed chSpeed;
        enum eChannelType chType;

        // Get channel configuration
        retVal = getChannelInfo(channelConfList,
                                schedulerFrame.majorFrames[cntMajFrm].channel_id,
                                &auto_parity,
                                &chSpeed,
                                &w_Ftm,
                                &chType);
        AIM_CHECK_RESULT_RETURN(retVal);

        if(chType!=CHANNEL_TYPE_TX)
            return AI429_ERR_INVALID_CHANNEL;
    }

    // Stop all the TX channel
    for(cntChId=0; cntChId<channelConfList.channels_num; cntChId++)
    {
        if(channelConfList.channels[cntChId].type == CHANNEL_TYPE_TX && schedulerFrame.majorFrames[cntChId].minorFrames[0].frame_item_num > 0)
        {
            // Get sent frame
            retVal = Api429TxStatusGet(boardHandle, channelConfList.channels[cntChId].id, &b_TxStatus, &channelTXResult.results[cntChId].frame_count);
            AIM_CHECK_RESULT_RETURN(retVal);
        }
    }

    Sleep(1);

    // Get results all the TX channel
    for(cntChId=0; cntChId<channelConfList.channels_num; cntChId++)
    {
        if(channelConfList.channels[cntChId].type == CHANNEL_TYPE_TX && schedulerFrame.majorFrames[cntChId].minorFrames[0].frame_item_num > 0)
        {
            // Get sent frame
            retVal = Api429TxStatusGet(boardHandle, channelConfList.channels[cntChId].id, &b_TxStatus, &channelTXResult.results[cntChId].frame_count);
            AIM_CHECK_RESULT_RETURN(retVal);
        }
    }

    return 0;
}

int startMonitoring(unsigned char boardHandleIn, tChannelConfList channelConfList, callbackRxDataWord cbFunction)
{
    AiUInt8 boardHandle = (AiUInt8)boardHandleIn;
    AiReturn retVal = 0;
    AiBoolean auto_parity = 0;
    AiUInt16 w_Ftm = 10;
    enum api429_speed chSpeed;

    // registration external callback
    callRegisterCallBack = cbFunction;

    // check if registered the callback
    if(callRegisterCallBack==0)
        return AI429_ERR_NULL_POINTER;

    for(unsigned int cntCh=0; cntCh<channelConfList.channels_num; cntCh++)
    {
        AiUInt8 channelId = (AiUInt8)cntCh+1;
        enum eChannelType chType;

        // Get channel configuration
        retVal = getChannelInfo(channelConfList,
                                channelId,
                                &auto_parity,
                                &chSpeed,
                                &w_Ftm,
                                &chType);
        AIM_CHECK_RESULT_RETURN(retVal);

        if(chType!=CHANNEL_TYPE_RX)
            continue;

        // install the Interrupt Handler Functions
        retVal = Api429ChannelCallbackRegister(boardHandle, channelId, 0, monitoringInterruptFunction);
        AIM_CHECK_RESULT_RETURN(retVal);

        // Intialize the receiver to normal mode and use MSB as parity bit
        retVal = Api429RxInit(boardHandle, channelId, AiFalse, channelConfList.channels[cntCh].parity);
        AIM_CHECK_RESULT_RETURN(retVal);

        // loop over all labels 0..255 = 256 possible labels
        for (AiUInt32 ul_LabIndex = 0; ul_LabIndex <= 255; ul_LabIndex++)
        {
            AiUInt8   uc_Status;
            AiUInt32  ul_FreeMem;
            struct api429_rx_label_setup  label_setup;

            label_setup.label = ul_LabIndex;
            label_setup.sdi = 0;
            label_setup.con = AiTrue;
            label_setup.irCon = 0x7; /* enable all interrupt sources */
            label_setup.irIndex = 1;
            label_setup.bufSize = 1;
            retVal = Api429RxLabelConfigure(boardHandle, channelId, &label_setup, &uc_Status, &ul_FreeMem);
            AIM_CHECK_RESULT_RETURN(retVal);

            if (0 != uc_Status)
            {
                // Api429RxLabelConfigure was unable to allocate a label buffer
                // Not enough memory on board
                return AI429_ERR_NO_MORE_MEMORY;
            }
        }

        // Set channel velocity
        retVal = Api429ChannelSpeedSet( boardHandle, channelId, chSpeed);
        AIM_CHECK_RESULT_RETURN(retVal);

        // Channel start
        retVal = Api429ChannelStart(boardHandle, channelId);
        AIM_CHECK_RESULT_RETURN(retVal);
    }

    return 0;
}

int stopMonitoring(unsigned char boardHandleIn, tChannelConfList channelConfList, unsigned int *receivedFrameCount)
{
    AiUInt8 boardHandle = (AiUInt8)boardHandleIn;
    AiReturn retVal = 0;
    *receivedFrameCount = 0;

    for(unsigned int cntCh=0; cntCh<channelConfList.channels_num; cntCh++)
    {
        AiUInt8 channelId = (AiUInt8)cntCh+1;
        AiBoolean auto_parity = 0;
        AiUInt16 w_Ftm = 10;
        enum api429_speed chSpeed;
        enum eChannelType chType;
        AiUInt8 ucRxStatus;
        AiUInt32 ulMsgCnt = 0;
        AiUInt32 ulErrCnt = 0;


        // Get channel configuration
        retVal = getChannelInfo(channelConfList,
                                channelId,
                                &auto_parity,
                                &chSpeed,
                                &w_Ftm,
                                &chType);
        AIM_CHECK_RESULT_RETURN(retVal);

        if(chType!=CHANNEL_TYPE_RX)
            continue;

        // Read how many transfer were received
        retVal = Api429RxStatusGet(boardHandle, channelId, &ucRxStatus, &ulMsgCnt, &ulErrCnt);
        AIM_CHECK_RESULT_RETURN(retVal);

        *receivedFrameCount = (*receivedFrameCount) + ulMsgCnt;

        retVal = Api429ChannelHalt(boardHandle, channelId);
        AIM_CHECK_RESULT_RETURN(retVal);

        // uninstall the Interrupt Handler Functions
        retVal = Api429ChannelCallbackUnregister(boardHandle, channelId, 0);
        AIM_CHECK_RESULT_RETURN(retVal);
    }

    return 0;
}

static void AI_CALL_CONV monitoringInterruptFunction(AiUInt8 boardHandle, AiUInt8 channelId, enum api429_event_type type, struct api429_intr_loglist_entry* x_Info)
{
    AiUInt32 aul_Data[1 + 1];
    AiUInt32 ul_DataBufferBaseAddr;
    AiUInt32 ul_BytesRead;
    AiReturn retVal;

    // initialize important data
    aul_Data[0] = 0; // buffer header
    aul_Data[1] = 0; // transmitted data
//printf("\nRECEIVED DATA ch %d", channelId);
    if ((type == API429_EVENT_RX_ANY_LABEL) ||
        (type == API429_EVENT_RX_ERROR) ||
        (type == API429_EVENT_RX_INDEX) )
    {
        ul_DataBufferBaseAddr = x_Info->ul_Lld & 0x00FFFFFF;

        // read buffer contents plus buffer header word
        retVal = Api429BoardMemBlockRead(boardHandle, AI_MEMTYPE_GLOBAL, ul_DataBufferBaseAddr, 4, (void *)aul_Data, 1 + 1, &ul_BytesRead);
        
        // Call external callback
        if(retVal==0 && callRegisterCallBack!=0)
            callRegisterCallBack(channelId, aul_Data[1]);
    }
}
