#include <userint.h>
#include "mng_Xml.h"
#include "mng_Ms1553.h"
#include "cvixml.h"


const char         c1553BusCouplingStr [5][SAMU_DTS_MAX_SIZE_FIELD] = { VAL_COUPLING_ISOLATED, VAL_COUPLING_TRANSFORMER, VAL_COUPLING_DIRECT, VAL_COUPLING_EXTERNAL, VAL_COUPLING_WRAP };
const unsigned int c1553BusCouplingVal [5]                 = {   C_COUPLING_ISOLATED,   C_COUPLING_TRANSFORMER,   C_COUPLING_DIRECT,   C_COUPLING_EXTERNAL,   C_COUPLING_WRAP };

const char         c1553BitRateStr     [2][SAMU_DTS_MAX_SIZE_FIELD] = { VAL_BITRATE_1MHZ , VAL_BITRATE_500KHZ };
const unsigned int c1553BitRateVal     [2]                 = {   C_BITRATE_1MHZ ,   C_BITRATE_500KHZ };
									  
const char         c1553TransferTypeStr[3][SAMU_DTS_MAX_SIZE_FIELD] = { VAL_TRANSFERTYPE_BC_TO_RT, VAL_TRANSFERTYPE_RT_TO_BC, VAL_TRANSFERTYPE_RT_TO_RT };
const unsigned int c1553TransferTypeVal[3]                 = {   C_TRANSFERTYPE_BC_TO_RT,   C_TRANSFERTYPE_RT_TO_BC,   C_TRANSFERTYPE_RT_TO_RT };

const char         c1553BusTypeStr     [3][SAMU_DTS_MAX_SIZE_FIELD] = { VAL_BUSTYPE_BOTH, VAL_BUSTYPE_PRIMARY, VAL_BUSTYPE_SECONDARY };
const unsigned int c1553BusTypeVal     [3]                 = {   C_BUSTYPE_BOTH,   C_BUSTYPE_PRIMARY,   C_BUSTYPE_SECONDARY };

		
		//----------------------------------------
		//   XML FILE GENERATE: IF_MIL_STD_1553
		//----------------------------------------


/**********************************************************************************************/
/* Xml_MS1553_BcChannel: writes data related to a 1553 Bus Controller channel in the XML file */
/**********************************************************************************************/
void Xml_MS1553_BcChannel ( CVIXMLElement parent          ,      // es.:
                            char*         name            ,		// "BC_CH0"
                            char*         descr           ,		// "Used for communication with device 51"
                            char*         is_enabled      ,		// "TRUE", "FALSE"
                            char*         ch_id           ,		// "0" , "1"
                            char*         ch_resp_timeout ,     // "14" microseconds   
                            char*         ch_bus_coupling ,     // "TRANSFORMER" , "ISOLATED"
                            char*         ch_bit_rate     )		// "1MHZ , "500KHZ"
                           
                          
{
	CVIXMLElement child=0;
	
	Xml_AddChild ( parent, LBL_NAME                      , name            , &child );
	Xml_AddChild ( parent, LBL_DESCRIPTION               , descr           , &child );
  //Xml_AddChild ( parent, LBL_IS_ENABLED                , is_enabled      , &child );
	Xml_AddChild ( parent, LBL_1553_CH_ID                , ch_id           , &child );
	Xml_AddChild ( parent, LBL_1553_CH_RESP_TIMEOUT_USEC , ch_resp_timeout , &child );
	Xml_AddChild ( parent, LBL_1553_CH_BUS_COUPLING      , ch_bus_coupling , &child );
	Xml_AddChild ( parent, LBL_1553_CH_BIT_RATE          , ch_bit_rate     , &child );
}


/*************************************************************************************/
/* Xml_MS1553_BcTransfer: writes data related to a 1553 BC transfer in the XML file  */
/*************************************************************************************/
void Xml_MS1553_BcTransfer ( CVIXMLElement  parent        ,     // es.:
                             char*          transfer_name ,	    // "TRN_01"
                             char*          descr         ,     // "Transfer description"
                             char*          transfer_type ,     // "BC_TO_RT" , "RT_TO_BC" , "RT_TO_RT"
                             char*          bus_type      ,     // "BOTH" , "PRIMARY_ONLY" , "SECONDARY_ONLY"
                             char*          tx_rt_address ,     // "0" ... "31" (31=broadcast)
                             char*          tx_sa_mc      ,     // "0" ... "31" (0, 31 = mode code)
                             char*          rx_rt_address ,     // "0" ... "31" (31=broadcast)
                             char*          rx_sa_mc      ,     // "0" ... "31" (0, 31 = mode code)
                             char*          wc_mc         ,     // "0" ... "31" (0=32 data words)
                             CVIXMLElement* child		          )
{
	CVIXMLElement loc_parent=parent , loc_child=0;
	
	Xml_AddChild ( loc_parent, LBL_1553_BC_TRANSFER , "" , &loc_child );
	
	loc_parent = loc_child;
	
	Xml_AddChild ( loc_parent, LBL_1553_TRANSFER_NAME , transfer_name , &loc_child );
	Xml_AddChild ( loc_parent, LBL_DESCRIPTION        , descr         , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_TRANSFER_TYPE , transfer_type , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_BUS_TYPE      , bus_type      , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_TX_RT_ADDRESS , tx_rt_address , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_TX_RT_SA_MC   , tx_sa_mc      , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_RX_RT_ADDRESS , rx_rt_address , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_RX_RT_SA_MC   , rx_sa_mc      , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_WC_MC         , wc_mc         , &loc_child );
	
	*child = loc_child;
}


/*****************************************************************************************/
/* Xml_MS1553_BcMinorFrame: writes data related to a 1553 BC minor frame in the XML file */
/*****************************************************************************************/
void Xml_MS1553_BcMinorFrame ( CVIXMLElement  parent           ,    // es.:
                               char*          minor_frame_name ,    // "MINORF_01"
                               CVIXMLElement* child		       )
{
	CVIXMLElement loc_parent=parent , loc_child=0;
	
	Xml_AddChild ( loc_parent, LBL_1553_MINOR_FRAME     , ""              , &loc_child );
	
	loc_parent = loc_child;
	
	Xml_AddChild ( loc_parent, LBL_1553_MINORF_NAME     , minor_frame_name, &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_MINORF_TRANSFERS, ""              , &loc_child );
	
	*child = loc_child;
}


/*********************************************************************************************/
/* Xml_MS1553_BcAcyclicFrame: writes data related to a 1553 BC acyclic frame in the XML file */
/*********************************************************************************************/
void Xml_MS1553_BcAcyclicFrame ( CVIXMLElement  parent             ,    // es.:
                                 char*          acyclic_frame_name ,    // "1"
                                 char*          shmem_flag_addr    ,    // "3001"
                                 CVIXMLElement* child		       )
{
	CVIXMLElement loc_parent=parent , loc_child=0;
	
	Xml_AddChild ( loc_parent, LBL_1553_ACYCLIC_FRAME     , ""                , &loc_child );
	
	loc_parent = loc_child;
	
	Xml_AddChild ( loc_parent, LBL_1553_ACYCLICF_NAME 	  , acyclic_frame_name, &loc_child );
	Xml_AddChild ( loc_parent, LBL_SHMEM_FLAG_ADDRESS     , shmem_flag_addr   , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_ACYCLICF_TRANSFERS, ""                , &loc_child );
	
	*child = loc_child;
}


/******************************************************************************************/
/* Xml_MS1553_Field: writes data related to a field of a 1553 BC transfer in the XML file */
/******************************************************************************************/
void Xml_MS1553_Field ( CVIXMLElement  parent     ,   // es.:
                        char*          descr      ,	  // "Message Header"
                        char*          data_word  ,	  // "0" ...  "31"
                        char*          bit_start  ,	  // "0" ... "15"
                        char*          bit_len    ,	  // "1" ... "16"
                        char*          shmem_addr ,	  // "1201" (hex)
                        char*          shmem_size )   // "1"    (bytes)
{
	CVIXMLElement loc_parent=parent, loc_child=0;
	
	Xml_AddChild ( loc_parent, LBL_FIELD , "" , &loc_child );
	
	loc_parent = loc_child;
	
	Xml_AddChild ( loc_parent, LBL_DESCRIPTION    , descr      , &loc_child );		
	Xml_AddChild ( loc_parent, LBL_1553_DATA_WORD , data_word  , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_BIT_START , bit_start  , &loc_child );
	Xml_AddChild ( loc_parent, LBL_1553_BIT_LEN   , bit_len    , &loc_child );		
	Xml_AddChild ( loc_parent, LBL_SHMEM_ADDRESS  , shmem_addr , &loc_child );
	Xml_AddChild ( loc_parent, LBL_SHMEM_SIZE     , shmem_size , &loc_child );
}


/*************************************************************************************/
/* Xml_WriteIfMilStd1553: writes IF_MIL_STD_1553 data in the XML file                */
/*************************************************************************************/
int Xml_WriteIfMilStd1553 ( CVIXMLDocument currXmlDoc , CVIXMLElement XmlRootElem )
{

	CVIXMLElement parent=0, child=0, curr_if=0, bc_channels=0, bc_channel=0, transfers=0, frames=0, frame=0;

	
	// <IF_MIL_STD_1553> 
	parent = XmlRootElem;
	Xml_AddChild ( parent, LBL_IF_MIL_STD_1553, "", &curr_if );
	Xml_AddComment ( currXmlDoc, curr_if, "Inserire descrizione interfaccia");
	
	
	// <BC_CHANNELS>
	parent = curr_if;
	Xml_AddChild ( parent, LBL_1553_BC_CHANNELS, "", &bc_channels );

	
	// <BC_CHANNEL>
	Xml_AddChild ( bc_channels, LBL_1553_BC_CHANNEL, "", &bc_channel );
	Xml_AddComment ( currXmlDoc, child, "Inserire descrizione Canale BC: BC_CH1");
	
	Xml_MS1553_BcChannel ( bc_channel , "BC_CH0" , "Used for communication with device 51" ,
					       VAL_ENABLED , "0" , "14" , VAL_COUPLING_TRANSFORMER , VAL_BITRATE_1MHZ );

	
	// <TRANSFERS>
	Xml_AddChild ( bc_channel, LBL_1553_BC_TRANSFERS , "" , &transfers );


	// <TRANSFER>
	Xml_MS1553_BcTransfer ( transfers , "TRN_01" , "Transfer 1 description" , 
	                        VAL_TRANSFERTYPE_BC_TO_RT , VAL_BUSTYPE_BOTH    , "0" , "0" , "1" , "1" , "8" , &child );
	parent = Xml_GetParentN ( child , 1 );
	Xml_AddChild ( parent, LBL_MSG_FIELDS , "" , &child );
	Xml_MS1553_Field ( child , "Pos X" , "0" , "0" , "6" , "1200" , "1" );    // Px: 6 bits
	Xml_MS1553_Field ( child , "Pos Y" , "1" , "1" , "7" , "1201" , "1" );    // Py: 7 bits
	Xml_MS1553_Field ( child , "Pos Z" , "2" , "2" , "8" , "1202" , "1" );    // Pz: 8 bits


	// <TRANSFER>
	Xml_MS1553_BcTransfer ( transfers , "TRN_02" , "Transfer 2 description" , 
	                        VAL_TRANSFERTYPE_RT_TO_BC , VAL_BUSTYPE_PRIMARY , "2" , "2" , "0" , "0" , "16" , &child );
	parent = Xml_GetParentN ( child , 1 );
	Xml_AddChild ( parent, LBL_MSG_FIELDS , "" , &child );
	Xml_MS1553_Field ( child , "Vel X" , "3" , "3" , "7" , "1300" , "1" );    // Vx: 7 bits
	Xml_MS1553_Field ( child , "Vel Y" , "4" , "4" , "8" , "1301" , "1" );    // Vy: 8 bits
	Xml_MS1553_Field ( child , "Vel Z" , "5" , "5" , "6" , "1302" , "1" );    // Vz: 6 bits


	// <TRANSFER>
	Xml_MS1553_BcTransfer ( transfers , "TRN_03" , "Transfer 3 description" , 
	                        VAL_TRANSFERTYPE_RT_TO_RT , VAL_BUSTYPE_SECONDARY , "3" , "3" , "4" , "4" , "0" , &child );
	parent = Xml_GetParentN ( child , 1 );
	Xml_AddChild ( parent, LBL_MSG_FIELDS , "" , &child );
	Xml_MS1553_Field ( child , "Acc X" , "6" , "6" , "8" , "1400" , "1" );    // Ax: 8 bits
	Xml_MS1553_Field ( child , "Acc Y" , "7" , "7" , "6" , "1401" , "1" );    // Ay: 6 bits
	Xml_MS1553_Field ( child , "Acc Z" , "8" , "8" , "7" , "1402" , "1" );    // Az: 7 bits


	// <ACYCLIC_FRAMES>
	Xml_AddChild ( bc_channel, LBL_1553_ACYCLIC_FRAMES, "" , &frames );

	
	// <ACYCLIC_FRAME>
	Xml_MS1553_BcAcyclicFrame ( frames , "ACYCF_01" , "4501" , &child );
	parent = child;
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_01", &child  );
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_02", &child  );
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_03", &child  );
	
	
	// <ACYCLIC_FRAME>
	Xml_MS1553_BcAcyclicFrame ( frames , "ACYCF_02" , "4502" , &child );
	parent = child;
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_03", &child  );
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_02", &child  );
	Xml_AddChild ( parent, LBL_1553_ACYCLICF_TRANSF_NAME, "TRN_01", &child  );
	
	
	// <MINOR_FRAMES>
	Xml_AddChild ( bc_channel, LBL_1553_MINOR_FRAMES, "" , &frames );

	
	// <MINOR_FRAME>
	Xml_MS1553_BcMinorFrame ( frames , "MINORF_01" , &child );
	parent = child;
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_01", &child  );
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_02", &child  );
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_03", &child  );

	
	// <MINOR_FRAME>
	Xml_MS1553_BcMinorFrame ( frames , "MINORF_02" , &child );
	parent = child;
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_01", &child  );
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_02", &child  );
	

	// <MINOR_FRAME>
	Xml_MS1553_BcMinorFrame ( frames , "MINORF_03" , &child );
	parent = child;
	Xml_AddChild ( parent, LBL_1553_MINORF_TRANSFER_NAME, "TRN_03", &child  );

	
	// <MAJOR_FRAME>
	Xml_AddChild ( bc_channel, LBL_1553_MAJOR_FRAME, "" , &frame  );

	parent = frame;
	Xml_AddChild ( parent, LBL_1553_NUM_EXECUTIONS    , VAL_CONTINUOUSLY, &child );
	Xml_AddChild ( parent, LBL_1553_MINORF_TIME_USEC  , "50000"         , &child );
	Xml_AddChild ( parent, LBL_1553_MAJORF_MINORFRAMES, ""              , &child );

	parent = child;
	Xml_AddChild ( parent, LBL_1553_MAJORF_MINORF_NAME, "MINORF_01"     , &child  );
	Xml_AddChild ( parent, LBL_1553_MAJORF_MINORF_NAME, "MINORF_02"     , &child  );
	Xml_AddChild ( parent, LBL_1553_MAJORF_MINORF_NAME, "MINORF_03"     , &child  );

	
	return 0;

}


		//------------------------------------
		//   LOG UTILITIES: IF_MIL_STD_1553
		//------------------------------------


/***************************************************************************************/
/* Xml_LogIfMilStd1553_BcChannel: log general data related to an input 1553 BC channel */
/***************************************************************************************/
void Xml_LogIfMilStd1553_BcChannel ( tIfMS1553BcChannel* bc_ch , int bc_ch_index )
{
	sprintf ( log_buffer , "- BC Channel %d:\n"
				           "-   Name                          [%s]\n"
				           "-   Description                   [%s]\n" 
				         //"-   IsEnabled                     [%d][%s]\n"
				           "-   Channel Id                    [%d]\n"
				           "-   Channel Resp Timeout microsec [%d]\n"
				           "-   Channel Bus Coupling          [%d][%s]\n"
				           "-   Channel Bit Rate              [%d][%s]" ,
	                 bc_ch_index                 ,
	                 bc_ch->name                 , 
	                 bc_ch->description          , 
	               //bc_ch->is_enabled           , cIsEnabledStr      [bc_ch->is_enabled     ] ,
	                 bc_ch->ch_id                , 
	                 bc_ch->ch_resp_timeout_usec , 
	                 bc_ch->ch_bus_coupling      , c1553BusCouplingStr[bc_ch->ch_bus_coupling] ,
	                 bc_ch->ch_bit_rate          , c1553BitRateStr    [bc_ch->ch_bit_rate    ] );
	LogWrite(LOG_EVENT, log_buffer );
}


/*************************************************************************************/
/* Xml_LogIfMilStd1553_Transfers: log transfers data related to a 1553 BC channel    */
/*************************************************************************************/
void Xml_LogIfMilStd1553_Transfers ( tIfMS1553BcChannel* bc_ch )
{
	int i , j;
	
	sprintf  ( log_buffer , "-   Number of transfers: %d" , bc_ch->num_transfers );
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<bc_ch->num_transfers ; i++ )
	{
		sprintf ( log_buffer , "-   TRANSFER: %d:\n"
                               "-     Transfer Name         [%s]\n"
                               "-     Description           [%s]\n" 
                               "-     Transfer Type         [%d][%s]\n"
                               "-     Bus Type              [%d][%s]\n"
                               "-     TX RT Address         [%d]\n"
                               "-     TX Subaddress/ModeCode[%d]\n"
                               "-     RX RT Address         [%d]\n"
                               "-     RX Subaddress/ModeCode[%d]\n"
                               "-     WordCount/ModeCode    [%d]"   ,
                                   i                                ,
                                   bc_ch->TRANSFER[i].name          ,
                                   bc_ch->TRANSFER[i].description   ,
                                   bc_ch->TRANSFER[i].transfer_type , c1553TransferTypeStr[bc_ch->TRANSFER[i].transfer_type] ,
                                   bc_ch->TRANSFER[i].bus_type      , c1553BusTypeStr     [bc_ch->TRANSFER[i].bus_type     ] ,
                                   bc_ch->TRANSFER[i].tx_rt_address ,
                                   bc_ch->TRANSFER[i].tx_rt_sa_mc   ,
                                   bc_ch->TRANSFER[i].rx_rt_address ,
                                   bc_ch->TRANSFER[i].rx_rt_sa_mc   ,
                                   bc_ch->TRANSFER[i].wc_mc         );
		LogWrite(LOG_EVENT, log_buffer );

		sprintf  ( log_buffer , "-     Number of Fields: %d" , bc_ch->TRANSFER[i].num_fields );
		LogWrite(LOG_EVENT, log_buffer );


		for ( j=0 ; j<bc_ch->TRANSFER[i].num_fields ; j++ )
		{
			sprintf ( log_buffer , "-       Field: %d\n"
                                   "-         Description    [%s]\n" 
	                               "-         DataWord       [%d]\n"
	                               "-         BitStart       [%d]\n"
	                               "-         BitLen         [%d]\n"
	                               "-         ShMemAddress   [0x%x]\n"
	                               "-         ShMemSize      [%d]"            ,
                                       j                                      ,
                                       bc_ch->TRANSFER[i].FIELD[j].description   ,
                                       bc_ch->TRANSFER[i].FIELD[j].data_word     ,
                                       bc_ch->TRANSFER[i].FIELD[j].bit_start     ,
                                       bc_ch->TRANSFER[i].FIELD[j].bit_len       ,
									   bc_ch->TRANSFER[i].FIELD[j].shmem_address ,
	                                   bc_ch->TRANSFER[i].FIELD[j].shmem_size    );
			LogWrite(LOG_EVENT, log_buffer );
		}
	}
}		

		
/*******************************************************************************************/
/* Xml_LogIfMilStd1553_AcyclicFrames: log acyclic frames data related to a 1553 BC channel */
/*******************************************************************************************/
void Xml_LogIfMilStd1553_AcyclicFrames ( tIfMS1553BcChannel* bc_ch )
{
	int i , j;
	
	sprintf  ( log_buffer , "-   Number of acyclic frames: %d" , bc_ch->num_acyclic_frames );
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<bc_ch->num_acyclic_frames ; i++ )
	{
		sprintf  ( log_buffer , "-   ACYCLIC FRAME: %d:\n"
                                "-     Frame Name             [%s]\n"
                                "-     ShmemFlagAddress       [0x%x]" ,
                              i                                       ,
                              bc_ch->ACYCLIC_FRAME[i].name            ,
                              bc_ch->ACYCLIC_FRAME[i].shmem_flag_addr );
		LogWrite(LOG_EVENT, log_buffer );

		sprintf  ( log_buffer , "-     Number of Transfers: %d" , bc_ch->ACYCLIC_FRAME[i].num_frame_transfers );
		LogWrite(LOG_EVENT, log_buffer );


		for ( j=0 ; j<bc_ch->ACYCLIC_FRAME[i].num_frame_transfers ; j++ )
		{
			sprintf  ( log_buffer , "-       index: %d     Transfer Name: [%s]" ,
                             j , bc_ch->ACYCLIC_FRAME[i].frame_transfer_name[j] );
			LogWrite(LOG_EVENT, log_buffer );
		}
	}
}

		
/*****************************************************************************************/
/* Xml_LogIfMilStd1553_MinorFrames: log minor frames data related to a 1553 BC channel   */
/*****************************************************************************************/
void Xml_LogIfMilStd1553_MinorFrames ( tIfMS1553BcChannel* bc_ch )
{
	int i , j;
	
	sprintf  ( log_buffer , "-   Number of minor frames: %d" , bc_ch->num_minor_frames );
	LogWrite(LOG_EVENT, log_buffer );
	
	for ( i=0 ; i<bc_ch->num_minor_frames ; i++ )
	{
		sprintf  ( log_buffer , "-   MINOR FRAME: %d:\n"
                                "-     Frame Name             [%s]" ,
                                         i                          ,
                                         bc_ch->MINOR_FRAME[i].name );
		LogWrite(LOG_EVENT, log_buffer );

		sprintf  ( log_buffer , "-     Number of Transfers: %d" , bc_ch->MINOR_FRAME[i].num_frame_transfers );
		LogWrite(LOG_EVENT, log_buffer );


		for ( j=0 ; j<bc_ch->MINOR_FRAME[i].num_frame_transfers ; j++ )
		{
			sprintf  ( log_buffer , "-       index: %d     Transfer Name: [%s]" ,
                               j , bc_ch->MINOR_FRAME[i].frame_transfer_name[j] );
			LogWrite(LOG_EVENT, log_buffer );
		}
	}
}

		
/*************************************************************************************/
/* Xml_LogIfMilStd1553_MajorFrame: log major frame data related to a 1553 BC channel */
/*************************************************************************************/
void Xml_LogIfMilStd1553_MajorFrame ( tIfMS1553BcChannel* bc_ch )
{
	int i , j;
	
	sprintf  ( log_buffer , "-   MAJOR FRAME:\n"
                            "-     Number of Executions         [%d]\n"
                            "-     Minor Frame Time (microsec)  [%d]"   ,
                            bc_ch->MAJOR_FRAME.num_executions        ,
                            bc_ch->MAJOR_FRAME.minor_frame_time_usec );
	LogWrite(LOG_EVENT, log_buffer );

	sprintf  ( log_buffer , "-     Number of minor frames: %d" , bc_ch->MAJOR_FRAME.num_minor_frames );
	LogWrite(LOG_EVENT, log_buffer );


	for ( j=0 ; j<bc_ch->MAJOR_FRAME.num_minor_frames ; j++ )
	{
		sprintf  ( log_buffer , "-       index: %d     Minor Frame Name: [%s]" ,
                                 j , bc_ch->MAJOR_FRAME.frame_transfer_name[j] );
		LogWrite(LOG_EVENT, log_buffer );
	}
}

		
		//------------------------------------
		//   XML FILE LOAD: IF_MIL_STD_1553
		//------------------------------------


/********************************************************************************************************/
/* Xml_LoadIfMilStd1553_TransferFields: loads field sections of a BC channel transfer from the XML file */
/********************************************************************************************************/
int Xml_LoadIfMilStd1553_TransferFields ( CVIXMLElement parent , tIfMS1553Transfer* trn )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(trn->num_fields) );

	if ( trn->num_fields > 0 )
	{
		trn->FIELD = (tIfMS1553Field*)malloc ( trn->num_fields * sizeof(tIfMS1553Field) );
		memset ( trn->FIELD , 0x00 , (trn->num_fields * sizeof(tIfMS1553Field)) );

		// read each BC channel transfer field and fill out structure
		for ( i=0 ; i<trn->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , trn->FIELD[i].description   );

			Xml_GetChildElemValueByTag ( field_i , LBL_1553_DATA_WORD , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].data_word) );

			Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_START , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_start) );

			Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_LEN   , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_len) );

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS  , temp );
			sscanf ( temp , "%x" , &(trn->FIELD[i].shmem_address) );

			Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE     , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].shmem_size   ) );
		}
	}

	return 0;
}


/*********************************************************************************************/
/* Xml_LoadIfMilStd1553_Transfers: loads BC channel transfers section data from the XML file */
/*********************************************************************************************/
int Xml_LoadIfMilStd1553_Transfers ( CVIXMLElement parent , tIfMS1553BcChannel* bc_ch )
{

	int           i;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement trn_i=0, fields=0;
	

	// read number of available BC channel transfers and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_transfers) );

	if ( bc_ch->num_transfers > 0 )
	{
		bc_ch->TRANSFER = (tIfMS1553Transfer*)malloc ( bc_ch->num_transfers * sizeof(tIfMS1553Transfer) );
		memset ( bc_ch->TRANSFER , 0x00 , (bc_ch->num_transfers * sizeof(tIfMS1553Transfer)) );

		// read each transfer and fill out structure
		for ( i=0 ; i<bc_ch->num_transfers ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &trn_i );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_NAME , bc_ch->TRANSFER[i].name        );

			Xml_GetChildElemValueByTag ( trn_i , LBL_DESCRIPTION        , bc_ch->TRANSFER[i].description );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_TYPE , temp );
			bc_ch->TRANSFER[i].transfer_type = Xml_ConvertStringToUint ( temp , 3 , c1553TransferTypeStr , c1553TransferTypeVal );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_BUS_TYPE      , temp );
			bc_ch->TRANSFER[i].bus_type      = Xml_ConvertStringToUint ( temp , 3 , c1553BusTypeStr      , c1553BusTypeVal      );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_ADDRESS , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].tx_rt_address) );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_SA_MC   , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].tx_rt_sa_mc) );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RX_RT_ADDRESS , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].rx_rt_address) );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RX_RT_SA_MC   , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].rx_rt_sa_mc) );

			Xml_GetChildElemValueByTag ( trn_i , LBL_1553_WC_MC         , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].wc_mc) );


			// FIELDS node
			CVIXMLGetChildElementByTag ( trn_i , LBL_MSG_FIELDS , &fields );

			// current BC channel transfer: read number of available fields and allocate resources
			Xml_LoadIfMilStd1553_TransferFields ( fields , &(bc_ch->TRANSFER[i]) );
		}
	}

	return 0;
}


/******************************************************************************************************/
/* Xml_LoadIfMilStd1553_AcyclicFrames: loads BC channel acyclic frames section data from the XML file */
/******************************************************************************************************/
int Xml_LoadIfMilStd1553_AcyclicFrames ( CVIXMLElement parent , tIfMS1553BcChannel* bc_ch )
{

	int           i=0, j=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement frm_i=0, transfers=0, frameid_j=0;
	

	// read number of available BC channel acyclic frames and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_acyclic_frames) );

	if ( bc_ch->num_acyclic_frames > 0 )
	{
		bc_ch->ACYCLIC_FRAME = (tIfMS1553AcyclicFrame*)malloc ( bc_ch->num_acyclic_frames * sizeof(tIfMS1553AcyclicFrame) );
		memset ( bc_ch->ACYCLIC_FRAME , 0x00 , (bc_ch->num_acyclic_frames * sizeof(tIfMS1553AcyclicFrame)) );

		// read each minor frame and fill out structure
		for ( i=0 ; i<bc_ch->num_acyclic_frames ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &frm_i );

			Xml_GetChildElemValueByTag ( frm_i , LBL_1553_ACYCLICF_NAME , bc_ch->ACYCLIC_FRAME[i].name );
			
			Xml_GetChildElemValueByTag ( frm_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(bc_ch->ACYCLIC_FRAME[i].shmem_flag_addr) );

			// ACYCLIC FRAME TRANSFERS
			CVIXMLGetChildElementByTag ( frm_i , LBL_1553_ACYCLICF_TRANSFERS , &transfers );

			// read number of available acyclic frame transfers
			CVIXMLGetNumChildElements ( transfers , &(bc_ch->ACYCLIC_FRAME[i].num_frame_transfers) );

			for ( j=0 ; j<bc_ch->ACYCLIC_FRAME[i].num_frame_transfers ; j++ )
			{
				CVIXMLGetChildElementByIndex ( transfers , j , &frameid_j );
	
				// LBL_1553_ACYCLICF_TRANSFER_NAME
				CVIXMLGetElementValue ( frameid_j , bc_ch->ACYCLIC_FRAME[i].frame_transfer_name[j] );
			}
		}
	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553_AcyclicFrames: missing BC channel acyclic frames" );
	}

	return 0;
}


/**************************************************************************************************/
/* Xml_LoadIfMilStd1553_MinorFrames: loads BC channel minor frames section data from the XML file */
/**************************************************************************************************/
int Xml_LoadIfMilStd1553_MinorFrames ( CVIXMLElement parent , tIfMS1553BcChannel* bc_ch )
{

	int           i=0, j=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement frm_i=0, transfers=0, frameid_j=0;
	

	// read number of available BC channel minor frames and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_minor_frames) );

	if ( bc_ch->num_minor_frames > 0 )
	{
		bc_ch->MINOR_FRAME = (tIfMS1553MinorFrame*)malloc ( bc_ch->num_minor_frames * sizeof(tIfMS1553MinorFrame) );
		memset ( bc_ch->MINOR_FRAME , 0x00 , (bc_ch->num_minor_frames * sizeof(tIfMS1553MinorFrame)) );

		// read each minor frame and fill out structure
		for ( i=0 ; i<bc_ch->num_minor_frames ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &frm_i );

			Xml_GetChildElemValueByTag ( frm_i , LBL_1553_MINORF_NAME , bc_ch->MINOR_FRAME[i].name );
			
			// MINOR FRAME TRANSFERS
			CVIXMLGetChildElementByTag ( frm_i , LBL_1553_MINORF_TRANSFERS , &transfers );

			// read number of available minor frame transfers
			CVIXMLGetNumChildElements ( transfers , &(bc_ch->MINOR_FRAME[i].num_frame_transfers) );

			for ( j=0 ; j<bc_ch->MINOR_FRAME[i].num_frame_transfers ; j++ )
			{
				CVIXMLGetChildElementByIndex ( transfers , j , &frameid_j );
	
				// LBL_1553_MINORF_TRANSFER_NAME
				CVIXMLGetElementValue ( frameid_j , bc_ch->MINOR_FRAME[i].frame_transfer_name[j] );
			}
		}
	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553_MinorFrames: missing BC channel minor frames" );
	}

	return 0;
}


/************************************************************************************************/
/* Xml_LoadIfMilStd1553_MajorFrame: loads BC channel major frame section data from the XML file */
/************************************************************************************************/
int Xml_LoadIfMilStd1553_MajorFrame ( CVIXMLElement parent , tIfMS1553BcChannel* bc_ch )
{

	int           j=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement frames=0, frameid_j=0;
	

	Xml_GetChildElemValueByTag ( parent , LBL_1553_NUM_EXECUTIONS   , temp );
	sscanf ( temp , "%d" , &(bc_ch->MAJOR_FRAME.num_executions) );

	Xml_GetChildElemValueByTag ( parent , LBL_1553_MINORF_TIME_USEC , temp );
	sscanf ( temp , "%d" , &(bc_ch->MAJOR_FRAME.minor_frame_time_usec) );
	
	// MAJOR FRAME MINOR FRAMES
	CVIXMLGetChildElementByTag ( parent , LBL_1553_MAJORF_MINORFRAMES , &frames );

	// read number of available major frame minor frames
	CVIXMLGetNumChildElements ( frames , &(bc_ch->MAJOR_FRAME.num_minor_frames) );

	for ( j=0 ; j<bc_ch->MAJOR_FRAME.num_minor_frames ; j++ )
	{
		CVIXMLGetChildElementByIndex ( frames , j , &frameid_j );

		// LBL_1553_MAJORF_MINORFRAME_NAME
		CVIXMLGetElementValue ( frameid_j , bc_ch->MAJOR_FRAME.frame_transfer_name[j] );
	}

	return 0;
}


/*************************************************************************************/
/* Xml_LoadIfMilStd1553: loads IF_MIL_STD_1553 data from the XML file                */
/*************************************************************************************/
int Xml_LoadIfMilStd1553 ( CVIXMLElement parent , tIfMS1553* out )
{
	int           i=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement curr_if=0, ch_i=0, bc_channels=0, transfers=0, frames=0;

	// reset struct
	memset ( out , 0x00 , sizeof(tIfMS1553) );


	if ( !CVIXMLGetChildElementByTag ( parent , LBL_IF_MIL_STD_1553 , &curr_if ) )
	{
		
		// node IF_MIL_STD_1553 is present ---> read IF configuration
		LogWrite(LOG_EVENT, "\n------------------------------------" );
		LogWrite(LOG_EVENT, "Reading IF_MIL_STD_1553 configuration..." );

		
		// BC CHANNELS
		CVIXMLGetChildElementByTag ( curr_if , LBL_1553_BC_CHANNELS , &bc_channels );
		
		// read number of available BC channels and allocate resources
		CVIXMLGetNumChildElements ( bc_channels , &(out->NumBcChannels) );

		sprintf  ( log_buffer , "- Number of BC channels: %d" , out->NumBcChannels );
		LogWrite(LOG_EVENT, log_buffer );
	

		if ( out->NumBcChannels > 0 )
		{
			out->BC_CH = (tIfMS1553BcChannel*)malloc ( out->NumBcChannels * sizeof(tIfMS1553BcChannel) );
			memset ( out->BC_CH , 0x00 , (out->NumBcChannels * sizeof(tIfMS1553BcChannel)) );
	
			// read each BC channel and fill out structure
			for ( i=0 ; i<out->NumBcChannels ; i++ )
			{
				CVIXMLGetChildElementByIndex ( bc_channels , i , &ch_i );
	
				Xml_GetChildElemValueByTag ( ch_i , LBL_NAME                      , out->BC_CH[i].name          );
																				   
				Xml_GetChildElemValueByTag ( ch_i , LBL_DESCRIPTION               , out->BC_CH[i].description   );
				
			  //Xml_GetChildElemValueByTag ( ch_i , LBL_IS_ENABLED                , temp );
			  //out->BC_CH[i].is_enabled = Xml_ConvertStringToUint      ( temp , 2 , cIsEnabledStr       , cIsEnabledVal       );
			
				Xml_GetChildElemValueByTag ( ch_i , LBL_1553_CH_ID                , temp );
				sscanf ( temp , "%d" , &(out->BC_CH[i].ch_id) );
			
				Xml_GetChildElemValueByTag ( ch_i , LBL_1553_CH_RESP_TIMEOUT_USEC , temp );
				sscanf ( temp , "%d" , &(out->BC_CH[i].ch_resp_timeout_usec) );

				Xml_GetChildElemValueByTag ( ch_i , LBL_1553_CH_BUS_COUPLING      , temp );
				out->BC_CH[i].ch_bus_coupling = Xml_ConvertStringToUint ( temp , 5 , c1553BusCouplingStr , c1553BusCouplingVal );

				Xml_GetChildElemValueByTag ( ch_i , LBL_1553_CH_BIT_RATE          , temp );
				out->BC_CH[i].ch_bit_rate     = Xml_ConvertStringToUint ( temp , 2 , c1553BitRateStr     , c1553BitRateVal     );
																							 
				// log transfer
				Xml_LogIfMilStd1553_BcChannel ( &(out->BC_CH[i]) , i );

				
				// TRANSFERS
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_BC_TRANSFERS , &transfers ) )
				{
					Xml_LoadIfMilStd1553_Transfers ( transfers , &(out->BC_CH[i]) );

					// log BC channel transfers data
					Xml_LogIfMilStd1553_Transfers ( &(out->BC_CH[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing BC channel transfers" );
				}

				
				// MINOR FRAMES
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_MINOR_FRAMES , &frames ) )
				{
					Xml_LoadIfMilStd1553_MinorFrames ( frames , &(out->BC_CH[i]) );

					// log BC channel minor frames data
					Xml_LogIfMilStd1553_MinorFrames ( &(out->BC_CH[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing BC channel minor frames" );
				}

				
				// MAJOR FRAME
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_MAJOR_FRAME , &frames ) )
				{
					Xml_LoadIfMilStd1553_MajorFrame ( frames , &(out->BC_CH[i]) );

					// log BC channel major frame data
					Xml_LogIfMilStd1553_MajorFrame ( &(out->BC_CH[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing BC channel major frames" );
				}

				
				// ACYCLIC FRAMES
				if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_ACYCLIC_FRAMES , &frames ) )
				{
					Xml_LoadIfMilStd1553_AcyclicFrames ( frames , &(out->BC_CH[i]) );

					// log BC channel acyclic frames data
					Xml_LogIfMilStd1553_AcyclicFrames ( &(out->BC_CH[i]) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing BC channel acyclic frames" );
				}
			}
		}
		else
		{
			LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing IF_MIL_STD_1553 BC channels" );
		}
				
		
		LogWrite(LOG_EVENT, "Done!" );

	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIfMilStd1553: missing IF_MIL_STD_1553 configuration" );
	}

	
	return 0;

}


		//-------------------------------------
		//   XML DEALLOCATE: IF_MIL_STD_1553
		//-------------------------------------


/*************************************************************************************/
/* Xml_DeallocateIfMilStd1553 deallocate IF_MIL_STD_1553 dynamic data                */
/*************************************************************************************/
void Xml_DeallocateIfMilStd1553 ( tIfMS1553* out )
{
	int ch_i, trn_j;
	
	// BC_CH
	if ( out->BC_CH != NULL )
	{
		for ( ch_i=0 ; ch_i<out->NumBcChannels ; ch_i++ )
		{
			// TRANSFER
			if ( out->BC_CH[ch_i].TRANSFER != NULL )
			{
				for ( trn_j=0 ; trn_j<out->BC_CH[ch_i].num_transfers ; trn_j++ )
				{
					if ( out->BC_CH[ch_i].TRANSFER[trn_j].FIELD != NULL )
					{
						free ( out->BC_CH[ch_i].TRANSFER[trn_j].FIELD );
					}
				}
				
				free ( out->BC_CH[ch_i].TRANSFER );
			}

			// ACYCLIC FRAME
			if ( out->BC_CH[ch_i].ACYCLIC_FRAME != NULL )
			{
				free ( out->BC_CH[ch_i].ACYCLIC_FRAME );
			}

			// MINOR FRAME
			if ( out->BC_CH[ch_i].MINOR_FRAME != NULL )
			{
				free ( out->BC_CH[ch_i].MINOR_FRAME );
			}
		}
		
		free ( out->BC_CH );
	}
}

