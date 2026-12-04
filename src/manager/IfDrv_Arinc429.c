#define _AIM_WINDOWS
#include "IfDrv_Arinc429.h"
#include "AiOs.h"
#include "Api429.h"
#include <utility.h>
#include <ansi_c.h>

#define MAX_STRING_LEN          256
#define MAX_NUM_LABLE			256

#define   LOG_FILE_FOLDER_A429                     ".\\log\\"

#define ENABLE_IF_ARINC_429 1

FILE* ptWA429 = NULL;

char error_text[MAX_STRING_LEN] = {0};

unsigned int 		A429_inited		= 0  , a429Channels = 0;
unsigned long int	timestamp[16]	= {0};
static short		offset[16]		= {0};
int					CARDNUM;



/*********************************************************************************/
/* Arinc429_CreateWord: creates an ARINC 429 word starting from label, SSM, data */
/*                      and SDI (if any)										 */
/*********************************************************************************/


UINT32 Arinc429_CreateWord ( unsigned int in_label_dec     ,
                               unsigned int in_ssm           ,
                               unsigned int in_sdi           ,
                               unsigned int in_data          ,
                               unsigned int use_sdi_for_data )
{    
    unsigned int	out_arinc_word = 0;
	unsigned int	parity = 0;

	/*if (in_data != 0)
		;*/
	out_arinc_word |= (in_label_dec & 0xFF);
	switch ( use_sdi_for_data )
	{
		case C_DONT_USE_SDI_FOR_DATA:
			out_arinc_word |= ((in_sdi & 0x3) << 8);
        	out_arinc_word |= in_data;
			break;

		case C_USE_SDI_FOR_DATA:
        	out_arinc_word |= in_data;
			break;
	}
	out_arinc_word |= ((in_ssm & 0x3) << 29);
	out_arinc_word |= ((parity & 0x1) << 31);
	return ((UINT32)out_arinc_word);
}

/**************************************************************************************/
/* Arinc429_ParseWord: parses an ARINC 429 word extracting SSM, data and SDI (if any) */
/**************************************************************************************/

void Arinc429_ParseWord ( unsigned int in_use_sdi_for_data ,
                          UINT32     in_arinc_word       ,
                          UINT8*     out_ssm             ,
                          UINT8*     out_sdi             ,
                          UINT32*    out_data            )
{
	*out_ssm = (in_arinc_word >> 29) & 0x03;
	if (!in_use_sdi_for_data)
		*out_sdi = (in_arinc_word >> 8) & 0x03;
	*out_data = in_arinc_word & 0x1FFFFF00;
}

void PrepareFrame ( tIfArinc429* if429 ){

	int lbl_i, ch_i, mjfrm_i = 0;
	
	if429->schedulerFrame.major_frames_num = 0;
	for( ch_i = 0; ch_i < if429->NumTxChannels; ch_i++ ){
		if( if429->TX_CH[ch_i].is_selected ){
		
			if429->schedulerFrame.major_frames_num++;
			if429->schedulerFrame.majorFrames[mjfrm_i].channel_id = (unsigned char)if429->TX_CH[ch_i].ch_num;
			if429->schedulerFrame.majorFrames[mjfrm_i].frame_time = if429->TX_CH[ch_i].frame_time;
			if429->schedulerFrame.majorFrames[mjfrm_i].minor_frames_num = 1;
			
			int MnFrameItem = 0, mnfrm_i = 0;
			for( lbl_i = 0; lbl_i < if429->TX_CH[ch_i].num_labels; lbl_i++ )
				if( if429->TX_CH[ch_i].LABEL[lbl_i].transfer_period_msec )
					MnFrameItem++;
			
			if429->schedulerFrame.majorFrames[mjfrm_i].minorFrames[0].id = 1;
            if429->schedulerFrame.majorFrames[mjfrm_i].minorFrames[0].frame_item_num = MnFrameItem;
            if429->schedulerFrame.majorFrames[mjfrm_i].minorFrames[0].frame_item = (tMinorFrameItem*)calloc(if429->schedulerFrame.majorFrames[mjfrm_i].minorFrames[0].frame_item_num, sizeof(tMinorFrameItem));
			for( lbl_i = 0; lbl_i < if429->TX_CH[ch_i].num_labels; lbl_i++ )
				if( if429->TX_CH[ch_i].LABEL[lbl_i].transfer_period_msec ){
					if429->schedulerFrame.majorFrames[mjfrm_i].minorFrames[0].frame_item[mnfrm_i].frame_id = if429->TX_CH[ch_i].LABEL[lbl_i].frameID;
					mnfrm_i++;
				}
			mjfrm_i++;
		}
	}
}

void PrepareLabels ( tIfArinc429* if429, int frameCount ){

	int lbl_i, ch_i, frm_i = 0;
	
	if429->frameList.frames_num = frameCount;
	if429->frameList.frames = (tFrame*)calloc(if429->frameList.frames_num, sizeof(tFrame));
	for( ch_i = 0; ch_i < if429->NumTxChannels; ch_i++ )
		if( if429->TX_CH[ch_i].is_selected )
			for( lbl_i = 0; lbl_i < if429->TX_CH[ch_i].num_labels; lbl_i++ ){
			
				unsigned int dataWord = if429->TX_CH[ch_i].LABEL[lbl_i].label_dec_num;
        		sprintf(if429->frameList.frames[frm_i].description, "%s", if429->TX_CH[ch_i].LABEL[lbl_i].description);
        		if429->frameList.frames[frm_i].id = frm_i+1; 
        		if429->frameList.frames[frm_i].WORD = dataWord;
				if429->TX_CH[ch_i].LABEL[lbl_i].frameID = frm_i+1;
				frm_i++;
			}
}

/*********************************************************************************/
/* Arinc429_Init: open and configure ARINC 429 communication                     */
/*********************************************************************************/


int	Arinc429_Init ( tIfArinc429* if429 ){
	
	int				errval = A429_DRV_OK, retVal = 0, i;
	int				frameNum = 0;

	retVal = initArinc429(&(if429->boardHandle));
    if(retVal!=0)
    {
        sprintf(a429_log_buffer, "\nArinc429 ERROR during init: %s", getErrorStringArinc429(retVal));
		LogWrite(LOG_EVENT, a429_log_buffer);
        return A429_DRV_ERROR;
    }
	
	for(i = 0 ; i < if429->NumTxChannels; i++)
		if (if429->TX_CH[i].is_selected)
			frameNum += if429->TX_CH[i].num_labels;
	
	PrepareLabels(if429, frameNum);

	PrepareFrame(if429);
	
	int periodMsg = 0;
	for ( i = 0; i < if429->NumTxChannels; i++ )
		periodMsg += if429->schedulerFrame.majorFrames[i].minorFrames[0].frame_item_num;

	if(if429->NumRxChannels > 0){
		retVal = startMonitoring(if429->boardHandle, if429->channelConfList, RxDatawordCb);
		if(retVal!=0)
    	{
			sprintf(a429_log_buffer, "\nArinc429 ERROR during monitoring: %s", getErrorStringArinc429(retVal));
			LogWrite(LOG_EVENT,a429_log_buffer);
			closeArinc429(if429->boardHandle);
    	    return A429_DRV_ERROR;
    	}
	}
	
	if(if429->NumTxChannels > 0 && periodMsg > 0){
		retVal = startScheduler(if429->boardHandle, if429->schedulerFrame, if429->channelConfList, if429->frameList);
    	if(retVal!=0)
    	{
    	    sprintf(a429_log_buffer, "\nArinc429 ERROR during scheduling: %s", getErrorStringArinc429(retVal));
			LogWrite(LOG_EVENT,a429_log_buffer);
			closeArinc429(if429->boardHandle);
    	    return A429_DRV_ERROR;
    	}
	}
	
	return (errval);
}

/*********************************************************************************/
/* Arinc429_Close: close ARINC 429 communication                                 */
/*********************************************************************************/

int	Arinc429_Close ( tIfArinc429* if429 )
{	
    int	res = A429_DRV_OK, retVal = 0; 
	int	receivedFrameCount = 0;

#ifdef ENABLE_IF_ARINC_429
	tChannelTXResult channelTxResult;
    channelTxResult.results_num = if429->channelConfList.channels_num;
    channelTxResult.results = (tTXResult*)malloc(sizeof(tTXResult) * channelTxResult.results_num);

	if(if429->NumTxChannels > 0){
    	retVal = stopScheduler(if429->boardHandle, if429->schedulerFrame, if429->channelConfList, channelTxResult);
    	if(retVal!=0)
    	{
    	    sprintf(a429_log_buffer, "\nArinc429 ERROR: %s", getErrorStringArinc429(retVal));
			LogWrite(LOG_EVENT, a429_log_buffer);
			closeArinc429(if429->boardHandle);
    	    return A429_DRV_ERROR;
    	}
	}
	
	if(if429->NumRxChannels > 0){
		retVal = stopMonitoring(if429->boardHandle, if429->channelConfList, &receivedFrameCount);
    	if(retVal!=0)
    	{
    	    sprintf(a429_log_buffer, "\nArinc429 ERROR: %s", getErrorStringArinc429(retVal));
			LogWrite(LOG_EVENT,a429_log_buffer);
			closeArinc429(if429->boardHandle);
    	    return A429_DRV_ERROR;
    	}
	}
	
	retVal = closeArinc429(if429->boardHandle);
    if(retVal!=0)
    {
        sprintf(a429_log_buffer, "\nArinc429 ERROR: %s", getErrorStringArinc429(retVal));
		LogWrite(LOG_EVENT,a429_log_buffer);
        return A429_DRV_ERROR;
    }
#endif
	
	return res;	
}


/*********************************************************************************/
/* A429_ReadData: reads data from a RX channel                                   */
/*********************************************************************************/

int A429_ReadData ( int                   ch_i                       ,			// _AM_
					tIfArinc429RxChannel* rx_ch                      ,
                    unsigned int*         num_out_data_words         ,
                    tIfArinc429RxData     out_data[A429_BUFFER_SIZE] )
{
	int 	res 		= A429_DRV_OK;
	short 	label	    = 0;
	UINT32	data 		= 0;
	short	Status;
	char	err_msg[100];
	
#ifdef ENABLE_IF_ARINC_429
	if (!rx_ch->is_selected)
		return (A429_DRV_ERROR);
	
	
#else

	*num_out_data_words = 0;

#endif

	return res;
}

/*********************************************************************************/
/* A429_WriteData: updates data on a TX channel                                  */
/*********************************************************************************/

int A429_WriteData ( tIfArinc429* if429, int ch_i, tIfArinc429TxChannel* tx_ch , unsigned int lbl_idx , UINT32 NewArincWord ){
	int				res	= A429_DRV_OK, sentFrameCount = 0;
	short			status = 0;
	char			err_msg[100];	

	if (!tx_ch->is_selected)
		return (res);
	
	if( tx_ch->LABEL[lbl_idx].transfer_period_msec == 1 ){
		
		res = Api429TxXferBufferWrite(if429->boardHandle, (AiUInt8)tx_ch->ch_num , tx_ch->LABEL[lbl_idx].frameID, 1, 1, &NewArincWord);
		if(res!=0)
    	{
    	    sprintf(a429_log_buffer, "\nArinc429 ERROR updating label %d: %s", tx_ch->LABEL[lbl_idx].label_dec_num, getErrorStringArinc429(res));
			LogWrite(LOG_EVENT,a429_log_buffer);
    	    return A429_DRV_ERROR;
    	}
	}
	else if( tx_ch->LABEL[lbl_idx].transfer_period_msec == 0 ){
	
		tMinorFrame minorFrame;
    	minorFrame.id = 1;
    	minorFrame.frame_item_num = 1;
    	minorFrame.frame_item = (tMinorFrameItem*)malloc(sizeof(tMinorFrameItem) * minorFrame.frame_item_num);
		minorFrame.frame_item[0].frame_id = tx_ch->LABEL[lbl_idx].frameID;
		
		if429->frameList.frames[tx_ch->LABEL[lbl_idx].frameID-1].WORD = NewArincWord;
		
		res = sendSingleFrame(if429->boardHandle, if429->channelConfList, (AiUInt8)tx_ch->ch_num, if429->frameList, minorFrame, &sentFrameCount);
		free(minorFrame.frame_item);
		if(res!=0)
    	{
    	    sprintf(a429_log_buffer, "\nArinc429 ERROR sending label: %s", getErrorStringArinc429(res));
			LogWrite(LOG_EVENT,a429_log_buffer);
    	    return A429_DRV_ERROR;
    	}
	}
	
	return (res);
}

/********************************************************************************************/
/* A429_SendToPanel: send data (monitor) to file                                            */
/********************************************************************************************/
int A429_SendToPanel(char* input_string, BOOL write_to_file)
{
	int res = 0;	
	
	if 	(write_to_file)
	{
	   	if ( ptWA429 == NULL )
	    {
	    	char  temp_log_file_name[500]="";
			char* dateint = DateStr();
			char* timeint = TimeStr();
	    	
			sprintf ( temp_log_file_name , "%s%c%c%c%c%c%c%c%c %c%c%c%c%c%c" ,
			                               LOG_FILE_FOLDER_A429 ,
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
			                               timeint[7] 
			                               /*LOG_FILE_NAME_A429*/ );
			
			// init log file
	       	ptWA429 = fopen ( temp_log_file_name , "w" );
	    }	
		
		fprintf ( ptWA429 , "%s\n" , input_string );
    	fflush  ( ptWA429 );
	}
	
	//SetCtrlAttribute ( A429Handle , PNL_A429_TEXTBOX , ATTR_CTRL_VAL , input_string );    // insert and scroll to last line
    //SetCtrlVal       ( A429Handle , PNL_A429_TEXTBOX , "\n" );
	
	return(res);
}

/********************************************************************************************/
/*  A429_ReportStatus: read and print data from Monitorig       							*/
/********************************************************************************************/

int  A429_ReportStatus ( tIfArinc429* if429 )
{
	int		res = A429_DRV_OK;
	short	txNum, rpNum;
	short	labels[10];
	char	bufferout[1024];
	char	bufferin[1024];
	
#ifdef ARINC429_SEQUENTIAL_MONITOR_CONFIG    
	
	//clear buffer
	

#endif	
	
	return(res);	
}
