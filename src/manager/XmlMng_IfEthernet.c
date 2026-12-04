#include <userint.h>
#include "mng_Xml.h"
#include "IfMng_Ethernet.h"
#include "cvixml.h"


#define   WRITE_IF_ETHERNET_OUTPUT         3   //-1    // 2


const char         cEthProtocolStr [2][IF_MAX_SIZE_FIELD] = { VAL_UDP , VAL_TCP };
const unsigned int cEthProtocolVal [2]                 = {   C_UDP ,   C_TCP };
			
const char         cEthFieldTypeStr[4][IF_MAX_SIZE_FIELD] = { VAL_HEX , VAL_ASCII , VAL_SMVALUE , VAL_CHECKSUM };
const unsigned int cEthFieldTypeVal[4]                 = {   C_HEX ,   C_ASCII ,   C_SMVALUE ,   C_CHECKSUM };

const char         cEthShMemStr[3][IF_MAX_SIZE_FIELD] = { VAL_SHMEM_TYPE_WRITE , VAL_SHMEM_TYPE_SEND , VAL_SHMEM_TYPE_NA };
const unsigned int cEthShMemVal[3]                 = {   C_SHMEM_TYPE_WRITE ,   C_SHMEM_TYPE_SEND ,   C_SHMEM_TYPE_NA };

	
		//--------------------------------
		//   XML FILE LOAD: IF_ETHERNET
		//--------------------------------
		

/*************************************************************************************/
/* Xml_IfEth_LoadAckMsg: loads TX messages (N)ACK section data from the XML file     */
/*************************************************************************************
int Xml_IfEth_LoadAckMsg ( CVIXMLElement ack_elem , tIfEth_AckMsg* out_ack )
{

	int  i;
	char temp[MAX_SIZE_FIELD]="";
	
	
	Xml_GetChildElemValueByTag ( ack_elem , LBL_IS_ENABLED       , temp );
	out_ack->is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );

	Xml_GetChildElemValueByTag ( ack_elem , LBL_ETH_NUM_BYTES    , temp );
	sscanf ( temp , "%d" , &(out_ack->num_bytes) );

	// allocate and fill ack data buffer
	Xml_GetChildElemValueByTag ( ack_elem , LBL_ETH_ACK_STRING   , temp );
	Xml_ConvertAsciiToBytes ( temp , out_ack->num_bytes , &(out_ack->data) );

	Xml_GetChildElemValueByTag ( ack_elem , LBL_ETH_TIMEOUT_MSEC , temp );
	sscanf ( temp , "%d" , &(out_ack->rx_timeout_ms) );

	return 0;
}*/


/*****************************************************************************************/
/* Xml_IfEth_BuildBaseBuffer: build base buffer with loaded tx message fields;           */
/*    this buffer is constant and is allocated and filled once at start-up; it is used   */
/*    as a template for tx messages; during CSCI operations only SMVALUE and CHECKSUM    */
/*    fields will be updated with current values read from the shared memory or computed */
/*****************************************************************************************/
int Xml_IfEth_BuildBaseBuffer ( tIfEth_TxMsg* tx_msg )
{
	
	int          i=0, index=0;
	unsigned int buf_len=0;
	
	
	// calculate buffer length
	for ( i=0 ; i<tx_msg->num_fields ; i++ )
	{
		switch ( tx_msg->FIELD[i].type )
		{
		case C_HEX:
		case C_ASCII:
		case C_CHECKSUM:
			buf_len =  buf_len + tx_msg->FIELD[i].num_bytes;
		break;
		
		case C_SMVALUE:
			buf_len =  buf_len + tx_msg->FIELD[i].shmem_size;
		break;
		
		default:
			LogWrite(LOG_EVENT, "ERROR Xml_IfEth_BuildBaseBuffer: invalid field type" );
			return -1;
		break;
		}
	}
	
	
	// computed buffer length is valid so it is stored
	tx_msg->msg_len = buf_len;
	
	
	// allocate and fill buffers
	tx_msg->base_buffer = (unsigned char*)malloc ( tx_msg->msg_len * sizeof(unsigned char) );
	memset ( tx_msg->base_buffer , 0x00 , ( tx_msg->msg_len * sizeof(unsigned char)) );

	// insert constant HEX and ASCII fields
	index=0;
	
	for ( i=0 ; i<tx_msg->num_fields ; i++ )
	{
		switch ( tx_msg->FIELD[i].type )
		{
		case C_HEX:
		case C_ASCII:
			memcpy ( &(tx_msg->base_buffer[index]) , tx_msg->FIELD[i].data , tx_msg->FIELD[i].num_bytes );
			index = index + tx_msg->FIELD[i].num_bytes;
		break;
		
		case C_SMVALUE:
		case C_CHECKSUM:
			// do nothing: bytes for SMVALUE and CHECKSUM fields remain zero
			index = index + tx_msg->FIELD[i].shmem_size;
		break;
		}
	}
	
	tx_msg->curr_buffer = (unsigned char*)malloc ( tx_msg->msg_len * sizeof(unsigned char) );
	memcpy ( tx_msg->curr_buffer , tx_msg->base_buffer , tx_msg->msg_len );

	
	return 0;
	
}


/****************************************************************************************/
/* Xml_IfEth_LoadTxMsgFields: loads field sections of a TX message from the XML file    */
/****************************************************************************************/
int Xml_IfEth_LoadTxMsgFields ( CVIXMLElement parent , tIfEth_TxMsg* msg )
{

	int           i;
	char          temp[IF_MAX_SIZE_DATA]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(msg->num_fields) );

	if ( msg->num_fields > 0 )
	{
		msg->FIELD = (tIfEth_TxMsgField*)malloc ( msg->num_fields * sizeof(tIfEth_TxMsgField) );
		memset ( msg->FIELD , 0x00 , (msg->num_fields * sizeof(tIfEth_TxMsgField)) );

		// read each tx message field and fill out structure
		for ( i=0 ; i<msg->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , msg->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_TYPE       , temp );
			msg->FIELD[i].type = IF_Xml_ConvertStringToUint ( temp , 4 , cEthFieldTypeStr , cEthFieldTypeVal ); 


			switch ( msg->FIELD[i].type )
			{
			case C_HEX:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_VALUE     , temp );
				Xml_ConvertAsciiToBytes ( temp , msg->FIELD[i].num_bytes , &(msg->FIELD[i].data) );
			break;
			
			case C_ASCII:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_STR_LEN   , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes   ) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_VALUE     , temp );
				
				msg->FIELD[i].data = (unsigned char*)malloc ( (strlen(temp)+1) * sizeof(unsigned char) );
				memset ( msg->FIELD[i].data , 0x00 , ((strlen(temp)+1) * sizeof(unsigned char)) );
				
				strcpy ( msg->FIELD[i].data , temp );
			break;
			
			case C_SMVALUE:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS , temp );
				sscanf ( temp , "%x" , &(msg->FIELD[i].shmem_address) );

				IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE    , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].shmem_size   ) );
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_SCALING_FACTOR    , temp )))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].scalingFactor   ) );
				else
					msg->FIELD[i].scalingFactor = 0;
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_MAXRANGE_VALUE    , temp )))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].maxRangeValue   ) );
				else
					msg->FIELD[i].maxRangeValue = 0;
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_MINRANGE_VALUE    , temp )))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].minRangeValue   ) );
				else
					msg->FIELD[i].minRangeValue = 0;
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_OFFSET_VALUE    , temp )))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].offset   ) );
				else
					msg->FIELD[i].offset = 0;
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_DATA_TYPE    , temp )))
					sscanf ( temp , "%u" , &(msg->FIELD[i].data_type   ) );
				else
					msg->FIELD[i].data_type = 0;
			break;
			
			case C_CHECKSUM:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
				
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_CHK_ALGO	     , temp );
				msg->FIELD[i].chk_algo = IF_Xml_ConvertStringToUint ( temp , C_ALG_NUM , cChecksumAlgoStr , cChecksumAlgoVal ); 
			break;
			
			default:
				LogWrite(LOG_EVENT, "ERROR Xml_LoadIfEth_TxMsgFields: invalid field type" );
			break;
			}
		}
		
		// build base address
		Xml_IfEth_BuildBaseBuffer ( msg );

	}

	return 0;
}


/*************************************************************************************/
/* Xml_IfEth_LoadTxMessages: loads TX messages section data from the XML file        */
/*************************************************************************************/
int Xml_IfEth_LoadTxMessages ( CVIXMLElement parent , tIfEth_Socket* sck )
{

	int           i;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement msg_i=0, ack=0, nack=0, fields=0;
	

	// read number of available TX messages and allocate resources
	CVIXMLGetNumChildElements ( parent , &(sck->num_tx_messages) );

	if ( sck->num_tx_messages > 0 )
	{
		sck->TX_MSG = (tIfEth_TxMsg*)malloc ( sck->num_tx_messages * sizeof(tIfEth_TxMsg) );
		memset ( sck->TX_MSG , 0x00 , (sck->num_tx_messages * sizeof(tIfEth_TxMsg)) );

		// read each TX MESSAGE and fill out structure
		for ( i=0 ; i<sck->num_tx_messages ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &msg_i );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_DESCRIPTION        , sck->TX_MSG[i].description   );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_ETH_TX_PERIOD      , temp );
			sscanf ( temp , "%d" , &(sck->TX_MSG[i].tx_period) );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(sck->TX_MSG[i].shmem_flag_addr) );

			// ACK node
		  //CVIXMLGetChildElementByTag ( msg_i , LBL_ETH_ACK  , &ack  );
			
		  //Xml_LoadIfEth_AckMsg ( ack  , &(sck->TX_MSG[i].ack ) );

			// NACK node
		  //CVIXMLGetChildElementByTag ( msg_i , LBL_ETH_NACK , &nack );
			
		  //Xml_LoadIfEth_AckMsg ( nack , &(sck->TX_MSG[i].nack) );

			// FIELDS node
			CVIXMLGetChildElementByTag ( msg_i , LBL_MSG_FIELDS , &fields );

			// current TX message: read number of available fields and allocate resources
			Xml_IfEth_LoadTxMsgFields ( fields , &(sck->TX_MSG[i]) );
		}
	}

	return 0;
}


/****************************************************************************************/
/* Xml_IfEth_LoadRxMsgFields: loads field sections of a RX message from the XML file  */
/****************************************************************************************/
int Xml_IfEth_LoadRxMsgFields ( CVIXMLElement parent , tIfEth_RxMsg* msg )
{

	int           i, len=0;
	char          temp[MAX_SIZE_DATA]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(msg->num_fields) );

	if ( msg->num_fields > 0 )
	{
		msg->FIELD = (tIfEth_RxMsgField*)malloc ( msg->num_fields * sizeof(tIfEth_RxMsgField) );
		memset ( msg->FIELD , 0x00 , (msg->num_fields * sizeof(tIfEth_RxMsgField)) );

		// read each rx message field and fill out structure
		for ( i=0 ; i<msg->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION , msg->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_TYPE    , temp );
			msg->FIELD[i].type = IF_Xml_ConvertStringToUint ( temp , 4 , cEthFieldTypeStr , cEthFieldTypeVal ); 

		  //Xml_GetChildElemValueByTag ( field_i , LBL_ETH_OFFSET  , temp );
		  //sscanf ( temp , "%d" , &(msg->FIELD[i].offset) );

			switch ( msg->FIELD[i].type )
			{
			case C_HEX:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_VALUE     , temp );
				Xml_ConvertAsciiToBytes ( temp , msg->FIELD[i].num_bytes , &(msg->FIELD[i].data) );
				
				len = len + msg->FIELD[i].num_bytes;
			break;
			
			case C_ASCII:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_STR_LEN   , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_VALUE     , temp );

				msg->FIELD[i].data = (unsigned char*)malloc ( (strlen(temp)+1) * sizeof(unsigned char) );
				memset ( msg->FIELD[i].data , 0x00 , ((strlen(temp)+1) * sizeof(unsigned char)) );

				strcpy ( msg->FIELD[i].data , temp );
				
				len = len + msg->FIELD[i].num_bytes;
			break;
			
			case C_SMVALUE:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS , temp );
				sscanf ( temp , "%x" , &(msg->FIELD[i].shmem_address) );

				IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE    , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].shmem_size   ) );
				
				if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SCALING_FACTOR    , temp ))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].scalingFactor   ) );
				else
					msg->FIELD[i].scalingFactor = 0;
				
				if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_MAXRANGE_VALUE    , temp ))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].maxRangeValue   ) );
				else
					msg->FIELD[i].maxRangeValue = 0;
				
				if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_MINRANGE_VALUE    , temp ))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].minRangeValue   ) );
				else
					msg->FIELD[i].minRangeValue = 0;
				
				if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_OFFSET_VALUE    , temp ))
					sscanf ( temp , "%lf" , &(msg->FIELD[i].offset   ) );
				else
					msg->FIELD[i].offset = 0;
				
				if(!(IF_Xml_GetChildElemValueByTag ( field_i , LBL_DATA_TYPE    , temp )))
					sscanf ( temp , "%u" , &(msg->FIELD[i].data_type   ) );
				else
					msg->FIELD[i].data_type = 0;
				
				len = len + msg->FIELD[i].shmem_size;
							
				
			break;
			
			case C_CHECKSUM:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_ETH_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
				
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_CHK_ALGO	     , temp );
				msg->FIELD[i].chk_algo = IF_Xml_ConvertStringToUint ( temp , C_ALG_NUM , cChecksumAlgoStr , cChecksumAlgoVal ); 
				
				len = len + msg->FIELD[i].num_bytes;
			break;
			
			default:
				LogWrite(LOG_EVENT, "ERROR Xml_LoadIfEth_RxMsgFields: invalid field type" );
			break;
			}
		}
		
		msg->msg_len = len;
	}

	return 0;
}


/*************************************************************************************/
/* Xml_IfEth_LoadRxMessages: loads RX messages section data from the XML file      */
/*************************************************************************************/
int Xml_IfEth_LoadRxMessages ( CVIXMLElement parent , tIfEth_Socket* sck )
{

	int           i;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement msg_i=0, fields=0;
	

	// read number of available RX messages and allocate resources
	CVIXMLGetNumChildElements ( parent , &(sck->num_rx_messages) );

	if ( sck->num_rx_messages > 0 )
	{
		sck->RX_MSG = (tIfEth_RxMsg*)malloc ( sck->num_rx_messages * sizeof(tIfEth_RxMsg) );
		memset ( sck->RX_MSG , 0x00 , (sck->num_rx_messages * sizeof(tIfEth_RxMsg)) );

		// read each RX MESSAGE and fill out structure
		for ( i=0 ; i<sck->num_rx_messages ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &msg_i );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_DESCRIPTION , sck->RX_MSG[i].description   );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(sck->RX_MSG[i].shmem_flag_addr) );
			
			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_ACK , temp );
			sscanf ( temp , "%x" , &(sck->RX_MSG[i].ackAddress) );
			
			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_NACK , temp );
			sscanf ( temp , "%x" , &(sck->RX_MSG[i].nackAddress) );

			// FIELDS node
			CVIXMLGetChildElementByTag ( msg_i , LBL_MSG_FIELDS  , &fields );

			// current RX message: read number of available fields and allocate resources
			Xml_IfEth_LoadRxMsgFields ( fields , &(sck->RX_MSG[i]) );
		}
	}

	return 0;
}


/*************************************************************************************/
/* Xml_LoadIfEthernet: loads IF_ETHERNET data from the XML file                      */
/*************************************************************************************/
int Xml_LoadIfEthernet ( CVIXMLElement parent , tIfEthernet* out )
{
	int           i=0, j=0, IsValid=0;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement curr_if=0, sck_i=0, tx_messages=0, rx_messages=0;

	// reset struct
	memset ( out , 0x00 , sizeof(tIfEthernet) );


	if ( !CVIXMLGetChildElementByTag ( parent , LBL_IF_ETHERNET , &curr_if ) )
	{
		
		// node IF_ETHERNET is present ---> read IF configuration
		LogWrite(LOG_EVENT, "\n------------------------------------" );
		LogWrite(LOG_EVENT, "Reading IF_ETHERNET configuration..." );

		
		// read number of available sockets and allocate resources
		CVIXMLGetNumChildElements ( curr_if , &(out->NumSockets) );

		sprintf  ( log_buffer , "- Number of sockets: %d" , out->NumSockets );
		LogWrite(LOG_EVENT, log_buffer );
	

		if ( out->NumSockets > 0 )
		{
			out->SCK = (tIfEth_Socket*)malloc ( out->NumSockets * sizeof(tIfEth_Socket) );
			memset ( out->SCK , 0x00 , (out->NumSockets * sizeof(tIfEth_Socket)) );
	
			// read each socket and fill out structure
			for ( i=0 ; i<out->NumSockets ; i++ )
			{
				CVIXMLGetChildElementByIndex ( curr_if , i , &sck_i );
	
				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_NAME              , out->SCK[i].name          );
				
				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_DESCRIPTION       , out->SCK[i].description   );

			  //Xml_GetChildElemValueByTag ( sck_i , LBL_IS_ENABLED        , temp );
			  //out->SCK[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );
				
			    IF_Xml_GetChildElemValueByTag ( sck_i , LBL_ETH_PROTOCOL      , temp );
			    out->SCK[i].protocol = IF_Xml_ConvertStringToUint ( temp , 2 , cEthProtocolStr , cEthProtocolVal );
			
				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_ETH_LOCAL_IP      , out->SCK[i].local_ip      );

				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_ETH_LOCAL_PORT    , temp );
				sscanf ( temp , "%d" , &(out->SCK[i].local_port) );

				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_ETH_REMOTE_IP     , out->SCK[i].remote_ip     );

				IF_Xml_GetChildElemValueByTag ( sck_i , LBL_ETH_REMOTE_PORT   , temp );
				sscanf ( temp , "%d" , &(out->SCK[i].remote_port) );

				
				// TX MESSAGES
				if ( !CVIXMLGetChildElementByTag ( sck_i , LBL_TX_MESSAGES , &tx_messages ) )
				{
					Xml_IfEth_LoadTxMessages ( tx_messages , &(out->SCK[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfEthernet: missing IF_ETHERNET TX messages" );
				}

				
				// RX MESSAGES
				if ( !CVIXMLGetChildElementByTag ( sck_i , LBL_RX_MESSAGES , &rx_messages ) )
				{
					Xml_IfEth_LoadRxMessages ( rx_messages , &(out->SCK[i]) );

				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfEthenet: missing IF_ETHERNET RX messages" );
				}
			}
		}
				
		LogWrite(LOG_EVENT, "Done!" );

	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING XmlLoader: missing IF_ETHERNET configuration" );
	}

	return 0;
}


		//---------------------------------
		//   XML DEALLOCATE: IF_ETHERNET
		//---------------------------------


/*************************************************************************************/
/* Xml_DeallocateIfEthernet: deallocate IF_ETHERNET dynamic data                     */
/*************************************************************************************/
void Xml_DeallocateIfEthernet ( tIfEthernet* out ) 
{
	int sck_i=0, msg_j=0, field_z=0;
	
	if ( out->SCK != NULL )
	{
		for ( sck_i=0 ; sck_i<out->NumSockets ; sck_i++ )
		{
			if ( out->SCK[sck_i].TX_MSG != NULL )
			{
				for ( msg_j=0 ; msg_j<out->SCK[sck_i].num_tx_messages ; msg_j++ )
				{
					if ( out->SCK[sck_i].TX_MSG[msg_j].FIELD != NULL )
					{
						for ( field_z=0 ; field_z<out->SCK[sck_i].TX_MSG[msg_j].num_fields ; field_z++ )
						{
							if ( out->SCK[sck_i].TX_MSG[msg_j].FIELD[field_z].data != NULL )
							{
								free ( out->SCK[sck_i].TX_MSG[msg_j].FIELD[field_z].data );
							}
						}
						
						free ( out->SCK[sck_i].TX_MSG[msg_j].FIELD       );
						
						free ( out->SCK[sck_i].TX_MSG[msg_j].base_buffer );
						free ( out->SCK[sck_i].TX_MSG[msg_j].curr_buffer );
					}
					
					// ack.data
				  //if ( out->SCK[sck_i].TX_MSG[msg_j].ack.data != NULL )
				  //{
				  //	free ( out->SCK[sck_i].TX_MSG[msg_j].ack.data );
				  //}
					
					// nack.data
				  //if ( out->SCK[sck_i].TX_MSG[msg_j].nack.data != NULL )
				  //{
				  //	free ( out->SCK[sck_i].TX_MSG[msg_j].nack.data );
				  //}
				}
				
				free ( out->SCK[sck_i].TX_MSG );
			}

		
			if ( out->SCK[sck_i].RX_MSG != NULL )
			{
				for ( msg_j=0 ; msg_j<out->SCK[sck_i].num_rx_messages ; msg_j++ )
				{
					if ( out->SCK[sck_i].RX_MSG[msg_j].FIELD != NULL )
					{
						for ( field_z=0 ; field_z<out->SCK[sck_i].RX_MSG[msg_j].num_fields ; field_z++ )
						{
							if ( out->SCK[sck_i].RX_MSG[msg_j].FIELD[field_z].data != NULL )
							{
								free ( out->SCK[sck_i].RX_MSG[msg_j].FIELD[field_z].data );
							}
						}
						
						free ( out->SCK[sck_i].RX_MSG[msg_j].FIELD ) ;
					}
				}
				
				free ( out->SCK[sck_i].RX_MSG );
			}
		}
		
		free ( out->SCK );
	}
}

