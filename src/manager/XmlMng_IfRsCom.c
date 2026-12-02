#include <userint.h>
#include "mng_Xml.h"
#include "IfMng_RsCom.h"
#include "cvixml.h"


#define   WRITE_IF_RSCOM_OUTPUT         3   //3


const char         cRsParityStr   [5][MAX_SIZE_FIELD] = { VAL_PARITY_NONE , VAL_PARITY_EVEN , VAL_PARITY_ODD , VAL_PARITY_MARK , VAL_PARITY_SPACE };
const unsigned int cRsParityVal   [5]                 = {   C_PARITY_NONE ,   C_PARITY_EVEN ,   C_PARITY_ODD ,   C_PARITY_MARK ,   C_PARITY_SPACE };
			
const char         cRsDataBitsStr [4][MAX_SIZE_FIELD] = { VAL_DATA_BITS_5 , VAL_DATA_BITS_6 , VAL_DATA_BITS_7 , VAL_DATA_BITS_8 };
const unsigned int cRsDataBitsVal [4]                 = {   C_DATA_BITS_5 ,   C_DATA_BITS_6 ,   C_DATA_BITS_7 ,   C_DATA_BITS_8 };
				                                                             
const char         cRsStopBitsStr [2][MAX_SIZE_FIELD] = { VAL_STOP_BITS_1 , VAL_STOP_BITS_2 };
const unsigned int cRsStopBitsVal [2]                 = {   C_STOP_BITS_1 ,   C_STOP_BITS_2 };

const char         cRsHandshakeStr[3][MAX_SIZE_FIELD] = { VAL_HANDSHAKE_OFF , VAL_HANDSHAKE_RTS , VAL_HANDSHAKE_XON };
const unsigned int cRsHandshakeVal[3]                 = {        C_HSHK_OFF ,    C_HSHK_RTS_CTS ,   C_HSHK_XON_XOFF };

const char         cRsFieldTypeStr[4][MAX_SIZE_FIELD] = { VAL_HEX , VAL_ASCII , VAL_SMVALUE , VAL_CHECKSUM };
const unsigned int cRsFieldTypeVal[4]                 = {   C_HEX ,   C_ASCII ,   C_SMVALUE ,   C_CHECKSUM };

const char         cRsShMemStr[3][MAX_SIZE_FIELD] = { VAL_SHMEM_TYPE_WRITE , VAL_SHMEM_TYPE_SEND , VAL_SHMEM_TYPE_NA };
const unsigned int cRsShMemVal[3]                 = {   C_SHMEM_TYPE_WRITE ,   C_SHMEM_TYPE_SEND ,   C_SHMEM_TYPE_NA };

	
	
		//-----------------------------
		//   XML FILE LOAD: IF_RSCOM
		//-----------------------------
		

/*************************************************************************************/
/* Xml_IfRsCom_LoadAckMsg: loads TX messages (N)ACK section data from the XML file   */
/*************************************************************************************
int Xml_IfRsCom_LoadAckMsg ( CVIXMLElement ack_elem , tIfRsCom_AckMsg* out_ack )
{

	int  i;
	char temp[MAX_SIZE_FIELD]="";
	
	
	IF_Xml_GetChildElemValueByTag  ( ack_elem , LBL_IS_ENABLED      , temp );
	out_ack->is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );

	IF_Xml_GetChildElemValueByTag  ( ack_elem , LBL_RS_NUM_BYTES    , temp );
	sscanf ( temp , "%d" , &(out_ack->num_bytes) );

	// allocate and fill ack data buffer
	IF_Xml_GetChildElemValueByTag  ( ack_elem , LBL_RS_ACK_STRING   , temp );
	Xml_ConvertAsciiToBytes ( temp , out_ack->num_bytes , &(out_ack->data) );

	IF_Xml_GetChildElemValueByTag  ( ack_elem , LBL_RS_TIMEOUT_MSEC , temp );
	sscanf ( temp , "%d" , &(out_ack->rx_timeout_ms) );

	return 0;
}*/


/*****************************************************************************************/
/* Xml_IfRsCom_BuildBaseBuffer: build base buffer with loaded tx message fields;         */
/*    this buffer is constant and is allocated and filled once at start-up; it is used   */
/*    as a template for tx messages; during CSCI operations only SMVALUE and CHECKSUM    */
/*    fields will be updated with current values read from the shared memory or computed */
/*****************************************************************************************/
int Xml_IfRsCom_BuildBaseBuffer ( tIfRsCom_TxMsg* tx_msg )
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
			LogWrite(LOG_EVENT, "ERROR Xml_IfRsCom_BuildBaseBuffer: invalid field type" );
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
		//case C_CHECKSUM:																//_AM_
			// do nothing: bytes for SMVALUE and CHECKSUM fields remain zero
			index = index + tx_msg->FIELD[i].shmem_size;
		break;
		
		case C_CHECKSUM:																//_AM_
			index = index + tx_msg->FIELD[i].num_bytes;
		break;
		}
	}
	
	tx_msg->curr_buffer = (unsigned char*)malloc ( tx_msg->msg_len * sizeof(unsigned char) );
	memcpy ( tx_msg->curr_buffer , tx_msg->base_buffer , tx_msg->msg_len );

	
	return 0;
	
}


/****************************************************************************************/
/* Xml_IfRsCom_LoadTxMsgFields: loads field sections of a TX message from the XML file  */
/****************************************************************************************/
int Xml_IfRsCom_LoadTxMsgFields ( CVIXMLElement parent , tIfRsCom_TxMsg* msg )
{

	int           i;
	char          temp[MAX_SIZE_DATA]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(msg->num_fields) );

	if ( msg->num_fields > 0 )
	{
		msg->FIELD = (tIfRsCom_TxMsgField*)malloc ( msg->num_fields * sizeof(tIfRsCom_TxMsgField) );
		memset ( msg->FIELD , 0x00 , (msg->num_fields * sizeof(tIfRsCom_TxMsgField)) );

		// read each tx message field and fill out structure
		for ( i=0 ; i<msg->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag  ( field_i , LBL_DESCRIPTION   , msg->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_TYPE       , temp );
			msg->FIELD[i].type = Xml_ConvertStringToUint ( temp , 4 , cRsFieldTypeStr , cRsFieldTypeVal ); 


			switch ( msg->FIELD[i].type )
			{
			case C_HEX:
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_VALUE     , temp );
				Xml_ConvertAsciiToBytes ( temp , msg->FIELD[i].num_bytes , &(msg->FIELD[i].data) );
			break;
			
			case C_ASCII:
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_STR_LEN   , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes   ) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_VALUE     , temp );
				
				msg->FIELD[i].data = (unsigned char*)malloc ( (strlen(temp)+1) * sizeof(unsigned char) );
				memset ( msg->FIELD[i].data , 0x00 , ((strlen(temp)+1) * sizeof(unsigned char)) );
				
				strcpy ( msg->FIELD[i].data , temp );
			break;
			
			case C_SMVALUE:
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_SHMEM_ADDRESS , temp );
				sscanf ( temp , "%x" , &(msg->FIELD[i].shmem_address) );

				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_SHMEM_SIZE    , temp );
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
			break;
			
			case C_CHECKSUM:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_RS_NUM_BYTES  , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
				
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_CHK_ALGO	     , temp );
				msg->FIELD[i].chk_algo = Xml_ConvertStringToUint ( temp , C_ALG_NUM , cChecksumAlgoStr , cChecksumAlgoVal ); 
			break;
			
			default:
				LogWrite(LOG_EVENT, "ERROR Xml_LoadIfRsCom_TxMsgFields: invalid field type" );
			break;
			}
		}
		
		// build base address
		Xml_IfRsCom_BuildBaseBuffer ( msg );

	}

	return 0;
}


/*************************************************************************************/
/* Xml_IfRsCom_LoadTxMessages: loads TX messages section data from the XML file      */
/*************************************************************************************/
int Xml_IfRsCom_LoadTxMessages ( CVIXMLElement parent , tIfRsCom_Port* com )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement msg_i=0, ack=0, nack=0, fields=0;
	

	// read number of available TX messages and allocate resources
	CVIXMLGetNumChildElements ( parent , &(com->num_tx_messages) );

	if ( com->num_tx_messages > 0 )
	{
		com->TX_MSG = (tIfRsCom_TxMsg*)malloc ( com->num_tx_messages * sizeof(tIfRsCom_TxMsg) );
		memset ( com->TX_MSG , 0x00 , (com->num_tx_messages * sizeof(tIfRsCom_TxMsg)) );

		// read each TX MESSAGE and fill out structure
		for ( i=0 ; i<com->num_tx_messages ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &msg_i );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_DESCRIPTION        , com->TX_MSG[i].description   );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_RS_TX_PERIOD       , temp );
			sscanf ( temp , "%d" , &(com->TX_MSG[i].tx_period) );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(com->TX_MSG[i].shmem_flag_addr) );
		
			// ACK node
		  //CVIXMLGetChildElementByTag ( msg_i , LBL_RS_ACK     , &ack  );
			
		  //Xml_LoadIfRsCom_AckMsg ( ack  , &(com->TX_MSG[i].ack ) );

			// NACK node
		  //CVIXMLGetChildElementByTag ( msg_i , LBL_RS_NACK    , &nack );
			
		  //Xml_LoadIfRsCom_AckMsg ( nack , &(com->TX_MSG[i].nack) );

			// FIELDS node
			CVIXMLGetChildElementByTag ( msg_i , LBL_MSG_FIELDS , &fields );

			// current TX message: read number of available fields and allocate resources
			Xml_IfRsCom_LoadTxMsgFields ( fields , &(com->TX_MSG[i]) );
		}
	}

	return 0;
}


/****************************************************************************************/
/* Xml_IfRsCom_LoadRxMsgFields: loads field sections of a RX message from the XML file  */
/****************************************************************************************/
int Xml_IfRsCom_LoadRxMsgFields ( CVIXMLElement parent , tIfRsCom_RxMsg* msg )
{

	int           i, len=0;
	char          temp[MAX_SIZE_DATA]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(msg->num_fields) );

	if ( msg->num_fields > 0 )
	{
		msg->FIELD = (tIfRsCom_RxMsgField*)malloc ( msg->num_fields * sizeof(tIfRsCom_RxMsgField) );
		memset ( msg->FIELD , 0x00 , (msg->num_fields * sizeof(tIfRsCom_RxMsgField)) );

		// read each rx message field and fill out structure
		for ( i=0 ; i<msg->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION , msg->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_RS_TYPE     , temp );
			msg->FIELD[i].type = Xml_ConvertStringToUint ( temp , 4 , cRsFieldTypeStr , cRsFieldTypeVal ); 

		  	//IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_OFFSET   , temp );
		  	//sscanf ( temp , "%d" , &(msg->FIELD[i].offset) );

			switch ( msg->FIELD[i].type )
			{
			case C_HEX:
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_NUM_BYTES , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_VALUE     , temp );
				Xml_ConvertAsciiToBytes ( temp , msg->FIELD[i].num_bytes , &(msg->FIELD[i].data) );
				
				len = len + msg->FIELD[i].num_bytes;
			break;
			
			case C_ASCII:
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_STR_LEN   , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
			
				// allocate and fill field data buffer
				IF_Xml_GetChildElemValueByTag  ( field_i , LBL_RS_VALUE     , temp );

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
				
				len = len + msg->FIELD[i].shmem_size;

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
			break;
			
			case C_CHECKSUM:
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_RS_NUM_BYTES  , temp );
				sscanf ( temp , "%d" , &(msg->FIELD[i].num_bytes) );
				
				IF_Xml_GetChildElemValueByTag ( field_i , LBL_CHK_ALGO	     , temp );
				msg->FIELD[i].chk_algo = Xml_ConvertStringToUint ( temp , C_ALG_NUM , cChecksumAlgoStr , cChecksumAlgoVal ); 
				
				len = len + msg->FIELD[i].num_bytes;
			break;

			default:
				LogWrite(LOG_EVENT, "ERROR Xml_LoadIfRsCom_RxMsgFields: invalid field type" );
			break;
			}
		}
		
		msg->msg_len = len;
	}

	return 0;
}


/*************************************************************************************/
/* Xml_IfRsCom_LoadRxMessages: loads RX messages section data from the XML file      */
/*************************************************************************************/
int Xml_IfRsCom_LoadRxMessages ( CVIXMLElement parent , tIfRsCom_Port* com )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement msg_i=0, fields=0;
	

	// read number of available RX messages and allocate resources
	CVIXMLGetNumChildElements ( parent , &(com->num_rx_messages) );

	if ( com->num_rx_messages > 0 )
	{
		com->RX_MSG = (tIfRsCom_RxMsg*)malloc ( com->num_rx_messages * sizeof(tIfRsCom_RxMsg) );
		memset ( com->RX_MSG , 0x00 , (com->num_rx_messages * sizeof(tIfRsCom_RxMsg)) );

		// read each RX MESSAGE and fill out structure
		for ( i=0 ; i<com->num_rx_messages ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &msg_i );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_DESCRIPTION , com->RX_MSG[i].description   );

			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(com->RX_MSG[i].shmem_flag_addr) );
			
			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_ACK , temp );
			sscanf ( temp , "%x" , &(com->RX_MSG[i].ackAddress) );
			
			IF_Xml_GetChildElemValueByTag ( msg_i , LBL_NACK , temp );
			sscanf ( temp , "%x" , &(com->RX_MSG[i].nackAddress) );


			// FIELDS node
			CVIXMLGetChildElementByTag ( msg_i , LBL_MSG_FIELDS  , &fields );

			// current RX message: read number of available fields and allocate resources
			Xml_IfRsCom_LoadRxMsgFields ( fields , &(com->RX_MSG[i]) );
		}
	}

	return 0;
}


/*************************************************************************************/
/* Xml_LoadIfRsCom: loads IF_RSCOM data from the XML file                            */
/*************************************************************************************/
int Xml_LoadIfRsCom ( CVIXMLElement parent , tIfRsCom* out )
{
	int           i=0, j=0, IsValid=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement curr_if=0, com_i=0, tx_messages=0, rx_messages=0;

	// reset struct
	memset ( out , 0x00 , sizeof(tIfRsCom) );


	if ( !CVIXMLGetChildElementByTag ( parent , LBL_IF_RSCOM , &curr_if ) )
	{
		
		// node IF_RSCOM is present ---> read IF configuration
		LogWrite(LOG_EVENT, "\n------------------------------------" );
		LogWrite(LOG_EVENT, "Reading IF_RSCOM configuration..." );

		
		// read number of available COM ports and allocate resources
		CVIXMLGetNumChildElements ( curr_if , &(out->NumComPorts) );

		sprintf  ( log_buffer , "- Number of COM ports: %d" , out->NumComPorts );
		LogWrite(LOG_EVENT,log_buffer );
	

		if ( out->NumComPorts > 0 )
		{
			out->COM = (tIfRsCom_Port*)malloc ( out->NumComPorts * sizeof(tIfRsCom_Port) );
			memset ( out->COM , 0x00 , (out->NumComPorts * sizeof(tIfRsCom_Port)) );
	
			// read each COM port and fill out structure
			for ( i=0 ; i<out->NumComPorts ; i++ )
			{
				CVIXMLGetChildElementByIndex ( curr_if , i , &com_i );
	
				IF_Xml_GetChildElemValueByTag ( com_i , LBL_NAME              , out->COM[i].name          );
				
				IsValid = sscanf(out->COM[i].name , "COM%d" , &(out->COM[i].number) );
				if ( IsValid != 1 )
				{
					sprintf  ( log_buffer , "ERROR Xml_LoadIfRsCom: invalid COM port name (%s)" , out->COM[i].name );
					LogWrite(LOG_EVENT, log_buffer );
				}

				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_DESCRIPTION       , out->COM[i].description   );
				
			  //IF_Xml_GetChildElemValueByTag  ( com_i , LBL_IS_ENABLED        , temp );
			  //out->COM[i].is_enabled = Xml_ConvertStringToUint ( temp , 2 , cIsEnabledStr , cIsEnabledVal );
			
				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_RATE           , temp );
				sscanf ( temp , "%d" , &(out->COM[i].rate) );

				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_PARITY         , temp );
				out->COM[i].parity     = Xml_ConvertStringToUint ( temp , 5 , cRsParityStr    , cRsParityVal    );
																							 
				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_DATA_BITS      , temp );
				out->COM[i].data_bits  = Xml_ConvertStringToUint ( temp , 4 , cRsDataBitsStr  , cRsDataBitsVal  );
				
				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_STOP_BITS      , temp );
				out->COM[i].stop_bits  = Xml_ConvertStringToUint ( temp , 2 , cRsStopBitsStr  , cRsStopBitsVal  );
				
				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_HANDSHAKE      , temp );
				out->COM[i].handshake  = Xml_ConvertStringToUint ( temp , 3 , cRsHandshakeStr , cRsHandshakeVal );

				IF_Xml_GetChildElemValueByTag  ( com_i , LBL_RS_RX_MSG_TO_MSEC , temp );
				sscanf ( temp , "%d" , &(out->COM[i].rx_timeout_ms) );



				
				// TX MESSAGES
				if ( !CVIXMLGetChildElementByTag ( com_i , LBL_TX_MESSAGES , &tx_messages ) )
				{
					Xml_IfRsCom_LoadTxMessages ( tx_messages , &(out->COM[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfRsCom: missing IF_RSCOM TX messages" );
				}

				
				// RX MESSAGES
				if ( !CVIXMLGetChildElementByTag ( com_i , LBL_RX_MESSAGES , &rx_messages ) )
				{
					Xml_IfRsCom_LoadRxMessages ( rx_messages , &(out->COM[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfRsCom: missing IF_RSCOM RX messages" );
				}
			}
		}
				
		LogWrite(LOG_EVENT, "Done!" );

	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING XmlLoader: missing IF_RSCOM configuration" );
	}

	return 0;
}


		//------------------------------
		//   XML DEALLOCATE: IF_RSCOM
		//------------------------------


/*************************************************************************************/
/* Xml_DeallocateIfRsCom: deallocate IF_RSCOM dynamic data                           */
/*************************************************************************************/
void Xml_DeallocateIfRsCom ( tIfRsCom* out ) 
{
	int com_i=0, msg_j=0, field_z=0;
	
	if ( out->COM != NULL )
	{
		for ( com_i=0 ; com_i<out->NumComPorts ; com_i++ )
		{
			if ( out->COM[com_i].TX_MSG != NULL )
			{
				for ( msg_j=0 ; msg_j<out->COM[com_i].num_tx_messages ; msg_j++ )
				{
					if ( out->COM[com_i].TX_MSG[msg_j].FIELD != NULL )
					{
						for ( field_z=0 ; field_z<out->COM[com_i].TX_MSG[msg_j].num_fields ; field_z++ )
						{
							if ( out->COM[com_i].TX_MSG[msg_j].FIELD[field_z].data != NULL )
							{
								free ( out->COM[com_i].TX_MSG[msg_j].FIELD[field_z].data );
							}
						}
						
						free ( out->COM[com_i].TX_MSG[msg_j].FIELD       );
						
						free ( out->COM[com_i].TX_MSG[msg_j].base_buffer );
						free ( out->COM[com_i].TX_MSG[msg_j].curr_buffer );
					}
					
					// ack.data
				  //if ( out->COM[com_i].TX_MSG[msg_j].ack.data != NULL )
				  //{
				  //	free ( out->COM[com_i].TX_MSG[msg_j].ack.data );
				  //}
					
					// nack.data
				  //if ( out->COM[com_i].TX_MSG[msg_j].nack.data != NULL )
				  //{
				  //	free ( out->COM[com_i].TX_MSG[msg_j].nack.data );
				  //}
				}
				
				free ( out->COM[com_i].TX_MSG );
			}

		
			if ( out->COM[com_i].RX_MSG != NULL )
			{
				for ( msg_j=0 ; msg_j<out->COM[com_i].num_rx_messages ; msg_j++ )
				{
					if ( out->COM[com_i].RX_MSG[msg_j].FIELD != NULL )
					{
						for ( field_z=0 ; field_z<out->COM[com_i].RX_MSG[msg_j].num_fields ; field_z++ )
						{
							if ( out->COM[com_i].RX_MSG[msg_j].FIELD[field_z].data != NULL )
							{
								free ( out->COM[com_i].RX_MSG[msg_j].FIELD[field_z].data );
							}
						}
						
						free ( out->COM[com_i].RX_MSG[msg_j].FIELD ) ;
					}
				}
				
				free ( out->COM[com_i].RX_MSG );
			}
		}
		
		free ( out->COM );
	}
}

