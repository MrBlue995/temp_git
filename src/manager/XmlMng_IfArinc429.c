#include <userint.h>
#include "mng_Xml.h"
#include "IfMng_Arinc429.h"
#include "cvixml.h"


#define   WRITE_IF_ARINC_429_OUTPUT      30    // 1 is double; 
							 			       // 2 is int8;
							 			       // 3 is int16; 
							 			       // 4 is int32; 
							 			       // 5 is int64;
							 			       // 6 is unsigned int8;
							 			       // 7 is unsigned int16;
							 			       // 8 is unsigned int32;
							 			       // 9 is unsigned int64 
                                               // 10 LP1 1
                                               // 20 LP1 2
                                               // 30 LPI campi nuovi, 

const char		   cArincParityStr	[2][MAX_SIZE_FIELD] = { "DISABLE"    		   , "ENABLE"              };
const unsigned int cArincParityVal  [2]                 = { CHANNEL_PARITY_DISABLE , CHANNEL_PARITY_ENABLE };

const char         cArincSpeedStr   [2][MAX_SIZE_FIELD] = { VAL_ARINC_SPEED_HIGH , VAL_ARINC_SPEED_LOW };
const unsigned int cArincSpeedVal   [2]                 = { CHANNEL_SPEED_HIGH   , CHANNEL_SPEED_LOW   };

const char         cUseSdiForDataStr[2][MAX_SIZE_FIELD] = { VAL_DONT_USE_SDI_FOR_DATA , VAL_USE_SDI_FOR_DATA };
const unsigned int cUseSdiForDataVal[2]                 = { C_DONT_USE_SDI_FOR_DATA   , C_USE_SDI_FOR_DATA   };

const char         cArinc429ShMemStr[3][MAX_SIZE_FIELD] = { VAL_SHMEM_TYPE_WRITE , VAL_SHMEM_TYPE_SEND , VAL_SHMEM_TYPE_NA };
const unsigned int cArinc429ShMemVal[3]                 = {   C_SHMEM_TYPE_WRITE ,   C_SHMEM_TYPE_SEND ,   C_SHMEM_TYPE_NA };


		//---------------------------------
		//   XML FILE LOAD: IF_ARINC_429
		//---------------------------------


/***************************************************************************************************/
/* Xml_LoadIfArinc429_TxLabelFields: loads field sections of a TX channel label from the XML file  */
/***************************************************************************************************/
int Xml_LoadIfArinc429_TxLabelFields ( CVIXMLElement parent , tIfArinc429TxLabel* lbl )
{

	int           i, j;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(lbl->num_fields) );

	if ( lbl->num_fields > 0 )
	{
		lbl->FIELD = (tIfArinc429TxField*)malloc ( lbl->num_fields * sizeof(tIfArinc429TxField) );
		memset ( lbl->FIELD , 0x00 , (lbl->num_fields * sizeof(tIfArinc429TxField)) );

		// read each tx channel label field and fill out structure
		for ( i=0 ; i<lbl->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , lbl->FIELD[i].description   );

			Xml_GetChildElemValueByTag ( field_i , LBL_429_BIT_START , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].bit_start) );

			Xml_GetChildElemValueByTag ( field_i , LBL_429_BIT_LEN   , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].bit_len) );
			
			if (lbl->FIELD[i].bit_len > 19){
				LogWrite(LOG_EVENT,"ERROR: single field value can't be greater than 19 bits");
				lbl->FIELD[i].bit_len = 0;
				return (1);
			}

			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_OFFSET   , temp ))
				sscanf ( temp , "%d" , &(lbl->FIELD[i].shmem_offset) );
			else
				lbl->FIELD[i].shmem_offset = 0;

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS , temp );
			sscanf ( temp , "%x" , &(lbl->FIELD[i].shmem_address) );

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE    , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].shmem_size   ) );
			
			if (lbl->FIELD[i].shmem_offset > lbl->FIELD[i].shmem_size * 8){
				LogWrite(LOG_EVENT,"ERROR: Shmem Offset can't be greater than the value itself");
				lbl->FIELD[i].shmem_offset = 0;
				return (1);
			}
			
			// parameters for ARINC coding
			Xml_GetChildElemValueByTag ( field_i , LBL_429_SEL_ARINC_CODING , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].selArinc429Coding ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_BNR_SCALE   , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].bnr_scale   ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SCALING_FACTOR   , temp ))
				sscanf ( temp , "%u" , &(lbl->FIELD[i].scaling_factor   ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_MAX_RANGE_VALUE  , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].maxRangeValue    ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_MIN_RANGE_VALUE  , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].minRangeValue    ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_OFFSET_VALUE 	, temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].offset    ) );
			
			Xml_GetChildElemValueByTag ( field_i , LBL_429_DATA_TYPE        , temp );
			sscanf ( temp , "%d"  , &(lbl->FIELD[i].data_type        ) );	
			
			for ( j=0 ; j<lbl->FIELD[i].bit_len-1 ; j++ )
			{
				lbl->FIELD[i].op_weightingVector[j] = pow ( 2 , -(j+1) );
				lbl->FIELD[i].op_weightingTable [j] = lbl->FIELD[i].bnr_scale * lbl->FIELD[i].op_weightingVector[j];
			}			
		}
	}

	return 0;
}


/***************************************************************************************/
/* Xml_LoadIfArinc429_TxLabels: loads TX channel lables section data from the XML file */
/***************************************************************************************/
int Xml_LoadIfArinc429_TxLabels ( CVIXMLElement parent , tIfArinc429TxChannel* tx_ch )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement lbl_i=0, fields=0;
	

	// read number of available TX channel labels and allocate resources
	CVIXMLGetNumChildElements ( parent , &(tx_ch->num_labels) );

	if ( tx_ch->num_labels > 0 )
	{
		tx_ch->LABEL = (tIfArinc429TxLabel*)malloc ( tx_ch->num_labels * sizeof(tIfArinc429TxLabel) );
		memset ( tx_ch->LABEL , 0x00 , (tx_ch->num_labels * sizeof(tIfArinc429TxLabel)) );

		// read each lable and fill out structure
		for ( i=0 ; i<tx_ch->num_labels ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &lbl_i );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_LABEL_DEC_NUM        , temp );
			sscanf ( temp , "%d" , &(tx_ch->LABEL[i].label_dec_num) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_DESCRIPTION              , tx_ch->LABEL[i].description   );

          //Xml_GetChildElemValueByTag ( lbl_i , LBL_IS_ENABLED               , temp );
		  //tx_ch->LABEL[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_TRANSFER_PERIOD_MSEC , temp );
			if (!strcmp(temp, "PERIOD"))
					tx_ch->LABEL[i].transfer_period_msec = 1;
			else
					tx_ch->LABEL[i].transfer_period_msec = 0;
					
			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_USE_SDI_FOR_DATA     , temp );
			tx_ch->LABEL[i].use_sdi_for_data = Xml_ConvertStringToUint ( temp , 2 , cUseSdiForDataStr , cUseSdiForDataVal );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SDI_ADDRESS        , temp );
			sscanf ( temp , "%x" , &(tx_ch->LABEL[i].shmem_sdi_address) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SSM_ADDRESS        , temp );
			sscanf ( temp , "%x" , &(tx_ch->LABEL[i].shmem_ssm_address) );
			
			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_FLAG_ADDRESS        , temp );
			sscanf ( temp , "%x" , &(tx_ch->LABEL[i].shmem_flag_address) );

/*gt*/
			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SDI_VALUE , temp );
			sscanf ( temp , "%d" , &(tx_ch->LABEL[i].shmem_sdi_value) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SSM_VALUE , temp );
			sscanf ( temp , "%d" , &(tx_ch->LABEL[i].shmem_ssm_value) );

/*gt*/
			// FIELDS node
			CVIXMLGetChildElementByTag ( lbl_i , LBL_MSG_FIELDS , &fields );

			// current TX channel label: read number of available fields and allocate resources
			Xml_LoadIfArinc429_TxLabelFields ( fields , &(tx_ch->LABEL[i]) );
		}
	}

	return 0;
}


/***************************************************************************************************/
/* Xml_LoadIfArinc429_RxLabelFields: loads field sections of a RX channel label from the XML file  */
/***************************************************************************************************/
int Xml_LoadIfArinc429_RxLabelFields ( CVIXMLElement parent , tIfArinc429RxLabel* lbl )
{

	int           i, j;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(lbl->num_fields) );

	if ( lbl->num_fields > 0 )
	{
		lbl->FIELD = (tIfArinc429RxField*)malloc ( lbl->num_fields * sizeof(tIfArinc429RxField) );
		memset ( lbl->FIELD , 0x00 , (lbl->num_fields * sizeof(tIfArinc429RxField)) );

		// read each rx channel label field and fill out structure
		for ( i=0 ; i<lbl->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );
			
			Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , lbl->FIELD[i].description   );

			Xml_GetChildElemValueByTag ( field_i , LBL_429_BIT_START , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].bit_start) );

			Xml_GetChildElemValueByTag ( field_i , LBL_429_BIT_LEN   , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].bit_len) );

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS , temp );
			sscanf ( temp , "%x" , &(lbl->FIELD[i].shmem_address) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_OFFSET   , temp ))
				sscanf ( temp , "%d" , &(lbl->FIELD[i].shmem_offset) );

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE    , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].shmem_size   ) );

			// parameters for ARINC coding
			Xml_GetChildElemValueByTag ( field_i , LBL_429_SEL_ARINC_CODING , temp );
			sscanf ( temp , "%d" , &(lbl->FIELD[i].selArinc429Coding ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_BNR_SCALE   , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].bnr_scale   ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SCALING_FACTOR   , temp ))
				sscanf ( temp , "%u" , &(lbl->FIELD[i].scaling_factor   ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_MAX_RANGE_VALUE  , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].maxRangeValue    ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_MIN_RANGE_VALUE  , temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].minRangeValue    ) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_429_OFFSET_VALUE 	, temp ))
				sscanf ( temp , "%lf" , &(lbl->FIELD[i].offset    ) );
			
			Xml_GetChildElemValueByTag ( field_i , LBL_429_DATA_TYPE    	, temp );
			sscanf ( temp , "%d"  , &(lbl->FIELD[i].data_type        ) );	
			
			for ( j=0 ; j<lbl->FIELD[i].bit_len-1 ; j++ )
			{
				lbl->FIELD[i].op_weightingVector[j] = pow ( 2 , -(j+1) );
				//lbl->FIELD[i].op_weightingTable [j] = lbl->FIELD[i].scaling_factor * lbl->FIELD[i].maxRangeValue * lbl->FIELD[i].op_weightingVector[j];
				lbl->FIELD[i].op_weightingTable [j] = lbl->FIELD[i].bnr_scale * lbl->FIELD[i].op_weightingVector[j];
			}			
		}
	}

	return 0;
}


/***************************************************************************************/
/* Xml_LoadIfArinc429_RxLabels: loads RX channel lables section data from the XML file */
/***************************************************************************************/
int Xml_LoadIfArinc429_RxLabels ( CVIXMLElement parent , tIfArinc429RxChannel* rx_ch )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement lbl_i=0, fields=0;
	

	// read number of available RX channel labels and allocate resources
	CVIXMLGetNumChildElements ( parent , &(rx_ch->num_labels) );

	if ( rx_ch->num_labels > 0 )
	{
		rx_ch->LABEL = (tIfArinc429RxLabel*)malloc ( rx_ch->num_labels * sizeof(tIfArinc429RxLabel) );
		memset ( rx_ch->LABEL , 0x00 , (rx_ch->num_labels * sizeof(tIfArinc429RxLabel)) );

		// read each lable and fill out structure
		for ( i=0 ; i<rx_ch->num_labels ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &lbl_i );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_LABEL_DEC_NUM        , temp );
			sscanf ( temp , "%d" , &(rx_ch->LABEL[i].label_dec_num) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_DESCRIPTION              , rx_ch->LABEL[i].description   );

		  //Xml_GetChildElemValueByTag ( lbl_i , LBL_IS_ENABLED               , temp );
		  //rx_ch->LABEL[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_TRANSFER_PERIOD_MSEC , temp );
			sscanf ( temp , "%d" , &(rx_ch->LABEL[i].transfer_period_msec) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_429_USE_SDI_FOR_DATA     , temp );
			rx_ch->LABEL[i].use_sdi_for_data = Xml_ConvertStringToUint ( temp , 2 , cUseSdiForDataStr , cUseSdiForDataVal );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SDI_ADDRESS        , temp );
			sscanf ( temp , "%x" , &(rx_ch->LABEL[i].shmem_sdi_address) );

			Xml_GetChildElemValueByTag ( lbl_i , LBL_SHMEM_SSM_ADDRESS        , temp );
			sscanf ( temp , "%x" , &(rx_ch->LABEL[i].shmem_ssm_address) );
			
			// FIELDS node
			CVIXMLGetChildElementByTag ( lbl_i , LBL_MSG_FIELDS , &fields );

			// current RX channel label: read number of available fields and allocate resources
			Xml_LoadIfArinc429_RxLabelFields ( fields , &(rx_ch->LABEL[i]) );
		}
	}

	return 0;
}



/*************************************************************************************/
/* Xml_LoadIfArinc429: loads IF_ARINC_429 data from the XML file                     */
/*************************************************************************************/
int Xml_LoadIfArinc429 ( CVIXMLElement parent , tIfArinc429* out )
{
	int           i=0;
	char          temp[MAX_SIZE_FIELD]="";
	int ch_id;
	CVIXMLElement curr_if=0, tx_channels=0, rx_channels=0, ch_i=0, lables=0;

	// reset struct
	memset ( out , 0x00 , sizeof(tIfArinc429) );

	for (ch_id = 0; ch_id < 32; ch_id++)
		out->channelConfList.channels[ch_id].id = ch_id+1;
			
	if ( !CVIXMLGetChildElementByTag ( parent , LBL_IF_ARINC_429 , &curr_if ) )
	{
		
		// node IF_ARINC_429 is present ---> read IF configuration
		LogWrite(LOG_EVENT, "\n------------------------------------" );
		LogWrite(LOG_EVENT, "Reading IF_ARINC_429 configuration..." );

		Xml_GetChildElemValueByTag ( curr_if , LBL_CARDNUM , temp );
		sscanf ( temp , "%d" , &CARDNUM );
		
		// TX CHANNELS
		CVIXMLGetChildElementByTag ( curr_if , LBL_429_CHANNELS_TX , &tx_channels );
		
		// read number of available TX channels and allocate resources
		CVIXMLGetNumChildElements ( tx_channels , &(out->NumTxChannels) );

		sprintf  ( log_buffer , "- Number of TX channels: %d" , out->NumTxChannels );
		LogWrite(LOG_EVENT, log_buffer );
	

		if ( out->NumTxChannels > 0 )
		{
			out->TX_CH = (tIfArinc429TxChannel*)malloc ( out->NumTxChannels * sizeof(tIfArinc429TxChannel) );
			memset ( out->TX_CH , 0x00 , (out->NumTxChannels * sizeof(tIfArinc429TxChannel)) );
	
			// read each TX channel and fill out structure
			for ( i=0 ; i<out->NumTxChannels ; i++ )
			{
				
				CVIXMLGetChildElementByIndex ( tx_channels , i , &ch_i );
	
				Xml_GetChildElemValueByTag ( ch_i , LBL_NAME              , out->TX_CH[i].name          );
				

				Xml_GetChildElemValueByTag ( ch_i , LBL_DESCRIPTION       , out->TX_CH[i].description   );
				
			  //Xml_GetChildElemValueByTag ( ch_i , LBL_IS_ENABLED        , temp );
			  //out->TX_CH[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );
			
				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_NUM   , temp );
				sscanf ( temp , "%d" , &(out->TX_CH[i].ch_num) );
				
				if(!(IF_Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_FRAME_TIME   , temp )))	sscanf ( temp , "%d" , &(out->TX_CH[i].frame_time) );
				else	out->TX_CH[i].frame_time = 0;

				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_SPEED , temp );
				out->TX_CH[i].ch_speed   = Xml_ConvertStringToUint ( temp , 2 , cArincSpeedStr , cArincSpeedVal );

				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_PARITY , temp );
				out->TX_CH[i].ch_parity   = Xml_ConvertStringToUint ( temp , 2 , cArincParityStr , cArincParityVal );
																	
				if (out->TX_CH[i].ch_num > out->channelConfList.channels_num)	out->channelConfList.channels_num = out->TX_CH[i].ch_num;
        		out->channelConfList.channels[out->TX_CH[i].ch_num-1].frame_time = out->TX_CH[i].frame_time;
        		out->channelConfList.channels[out->TX_CH[i].ch_num-1].parity = out->TX_CH[i].ch_parity;
        		out->channelConfList.channels[out->TX_CH[i].ch_num-1].speed = out->TX_CH[i].ch_speed;
	       		out->channelConfList.channels[out->TX_CH[i].ch_num-1].type = CHANNEL_TYPE_TX;
				
				// TX LABELS
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_429_LABELS , &lables ) )
				{
					Xml_LoadIfArinc429_TxLabels ( lables , &(out->TX_CH[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfArinc429: missing TX channel lables" );
				}
			}
		}
		else
		{
			LogWrite(LOG_EVENT, "WARNING Xml_LoadIfArinc429: missing IF_ARINC_429 TX channels" );
		}
				
		
		// RX CHANNELS
		CVIXMLGetChildElementByTag ( curr_if , LBL_429_CHANNELS_RX , &rx_channels );

		// read number of available RX channels and allocate resources
		CVIXMLGetNumChildElements ( rx_channels , &(out->NumRxChannels) );

		sprintf  ( log_buffer , "- Number of RX channels: %d" , out->NumRxChannels );
		LogWrite(LOG_EVENT, log_buffer );
	
		if ( out->NumRxChannels > 0 )
		{
			out->RX_CH = (tIfArinc429RxChannel*)malloc ( out->NumRxChannels * sizeof(tIfArinc429RxChannel) );
			memset ( out->RX_CH , 0x00 , (out->NumRxChannels * sizeof(tIfArinc429RxChannel)) );
	
			// read each RX channel and fill out structure
			for ( i=0 ; i<out->NumRxChannels ; i++ )
			{
				CVIXMLGetChildElementByIndex ( rx_channels , i , &ch_i );
	
				Xml_GetChildElemValueByTag ( ch_i , LBL_NAME              , out->RX_CH[i].name          );

				Xml_GetChildElemValueByTag ( ch_i , LBL_DESCRIPTION       , out->RX_CH[i].description   );
				
			  //Xml_GetChildElemValueByTag ( ch_i , LBL_IS_ENABLED        , temp );
			  //out->RX_CH[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );
			
				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_NUM   , temp );
				sscanf ( temp , "%d" , &(out->RX_CH[i].ch_num) );
				
				if(!(IF_Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_FRAME_TIME   , temp )))	sscanf ( temp , "%d" , &(out->RX_CH[i].frame_time) );
				else	out->RX_CH[i].frame_time = 0;

				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_SPEED , temp );
				out->RX_CH[i].ch_speed   = Xml_ConvertStringToUint ( temp , 2 , cArincSpeedStr , cArincSpeedVal );

				Xml_GetChildElemValueByTag ( ch_i , LBL_429_CHANNEL_PARITY , temp );
				out->RX_CH[i].ch_parity   = Xml_ConvertStringToUint ( temp , 2 , cArincParityStr , cArincParityVal );
														
				if (out->RX_CH[i].ch_num > out->channelConfList.channels_num)	out->channelConfList.channels_num = out->RX_CH[i].ch_num;
        		out->channelConfList.channels[out->RX_CH[i].ch_num-1].frame_time = out->RX_CH[i].frame_time;
        		out->channelConfList.channels[out->RX_CH[i].ch_num-1].parity = out->RX_CH[i].ch_parity;
        		out->channelConfList.channels[out->RX_CH[i].ch_num-1].speed = out->RX_CH[i].ch_speed;
	       		out->channelConfList.channels[out->RX_CH[i].ch_num-1].type = CHANNEL_TYPE_RX;
				
				// RX LABELS
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_429_LABELS , &lables ) )
				{
					Xml_LoadIfArinc429_RxLabels ( lables , &(out->RX_CH[i]) );

				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfArinc429: missing RX channel lables" );
				}
			}
		}
		else
		{
			LogWrite(LOG_EVENT, "WARNING Xml_LoadIfArinc429: missing IF_ARINC_429 RX channels" );
		}
		
		
		LogWrite(LOG_EVENT, "Done!" );

	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIfArinc429: missing IF_ARINC_429 configuration" );
	}

	return 0;
}


		//----------------------------------
		//   XML DEALLOCATE: IF_ARINC_429
		//----------------------------------


/*************************************************************************************/
/* Xml_DeallocateIfArinc429 deallocate IF_ARINC_429 dynamic data                     */
/*************************************************************************************/
void Xml_DeallocateIfArinc429 ( tIfArinc429* out )
{
	int ch_i, lbl_j;
	
	if ( out->frameList.frames )
		free ( out->frameList.frames );
	
	for ( int frm_i = 0; frm_i < out->schedulerFrame.major_frames_num; frm_i++ )
		free ( out->schedulerFrame.majorFrames[frm_i].minorFrames[0].frame_item );
	
	// TX_CH
	if ( out->TX_CH != NULL )
	{
		for ( ch_i=0 ; ch_i<out->NumTxChannels ; ch_i++ )
		{
			if ( out->TX_CH[ch_i].LABEL != NULL )
			{
				for ( lbl_j=0 ; lbl_j<out->TX_CH[ch_i].num_labels ; lbl_j++ )
				{
					if ( out->TX_CH[ch_i].LABEL[lbl_j].FIELD != NULL )
					{
						free ( out->TX_CH[ch_i].LABEL[lbl_j].FIELD );
					}
				}
				
				free ( out->TX_CH[ch_i].LABEL );
			}
		}
		
		free ( out->TX_CH );
	}

	// RX_CH
	if ( out->RX_CH != NULL )
	{
		for ( ch_i=0 ; ch_i<out->NumRxChannels ; ch_i++ )
		{
			if ( out->RX_CH[ch_i].LABEL != NULL )
			{
				for ( lbl_j=0 ; lbl_j<out->RX_CH[ch_i].num_labels ; lbl_j++ )
				{
					if ( out->RX_CH[ch_i].LABEL[lbl_j].FIELD != NULL )
					{
						free ( out->RX_CH[ch_i].LABEL[lbl_j].FIELD );
					}
				}
				
				free ( out->RX_CH[ch_i].LABEL );
			}
		}
		
		free ( out->RX_CH );
	}
}

