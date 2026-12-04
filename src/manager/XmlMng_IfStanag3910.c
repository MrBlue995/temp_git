#include <userint.h>
#include "mng_Xml.h"
#include "IfManager_MS1553.h"
#include "cvixml.h"


#define   WRITE_IF_STANAG_3910_OUTPUT       30      // 1
											             // 2


const char         c3910BusCouplingStr [5][IF_MAX_SIZE_FIELD] = { VAL_COUPLING_ISOLATED, VAL_COUPLING_TRANSFORMER, VAL_COUPLING_DIRECT, VAL_COUPLING_EXTERNAL, VAL_COUPLING_WRAP };
const unsigned int c3910BusCouplingVal [5]                 = {   C_COUPLING_ISOLATED,   C_COUPLING_TRANSFORMER,   C_COUPLING_DIRECT,   C_COUPLING_EXTERNAL,   C_COUPLING_WRAP };

const char         c3910BitRateStr     [2][IF_MAX_SIZE_FIELD] = { VAL_BITRATE_1MHZ , VAL_BITRATE_500KHZ };
const unsigned int c3910BitRateVal     [2]                 = {   C_BITRATE_1MHZ ,   C_BITRATE_500KHZ };

const char         c3910AsyncFramePrioStr     [3][IF_MAX_SIZE_FIELD] = { VAL_ASYNCFR_NOMODE , VAL_ASYNCFR_LOW , VAL_ASYNCFR_HIGH };
const unsigned int c3910AsyncFramePrioVal     [3]                 = {   C_ASYNCFR_NOMODE ,   C_ASYNCFR_LOW ,   C_ASYNCFR_HIGH };
									  
const char         c3910TransferTypeStr[3][IF_MAX_SIZE_FIELD] = { VAL_TRANSFERTYPE_BC_TO_RT, VAL_TRANSFERTYPE_RT_TO_BC, VAL_TRANSFERTYPE_RT_TO_RT };
const unsigned int c3910TransferTypeVal[3]                 = {   C_TRANSFERTYPE_BC_TO_RT,   C_TRANSFERTYPE_RT_TO_BC,   C_TRANSFERTYPE_RT_TO_RT };

const char         c3910BusTypeStr     [3][IF_MAX_SIZE_FIELD] = { VAL_BUSTYPE_BOTH, VAL_BUSTYPE_PRIMARY, VAL_BUSTYPE_SECONDARY };
const unsigned int c3910BusTypeVal     [3]                 = {   C_BUSTYPE_BOTH,   C_BUSTYPE_PRIMARY,   C_BUSTYPE_SECONDARY };

const char         c3910BusStr		   [3][IF_MAX_SIZE_FIELD] = { VAL_SHMEM_TYPE_WRITE , VAL_SHMEM_TYPE_SEND , VAL_SHMEM_TYPE_NA };
const unsigned int c3910BusVal		   [3]                 = {   C_SHMEM_TYPE_WRITE ,   C_SHMEM_TYPE_SEND ,   C_SHMEM_TYPE_NA };


		//------------------------------------
		//   XML FILE LOAD: IF_MIL_STD_1553
		//------------------------------------


/********************************************************************************************************/
/* Xml_LoadIfMilStd1553_TransferFields: loads field sections of a BC channel transfer from the XML file */
/********************************************************************************************************/
int Xml_LoadIfStanag3910_TransferFields ( CVIXMLElement parent , tIfMS3910Transfer* trn )
{
	int           i;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(trn->num_fields) );

	if ( trn->num_fields > 0 )
	{
		trn->FIELD = (tIfMS3910Field*)malloc ( trn->num_fields * sizeof(tIfMS3910Field) );
		memset ( trn->FIELD , 0x00 , (trn->num_fields * sizeof(tIfMS3910Field)) );

		// read each BC channel transfer field and fill out structure
		for ( i=0 ; i<trn->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , trn->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_DATA_WORD , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].data_word) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_START , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_start) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_LEN   , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_len) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS  , temp );
			sscanf ( temp , "%x" , &(trn->FIELD[i].shmem_address) );

			/*
			unsigned int temp_val = 0;
			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DEFAULTDATAWORD  , temp );
			sscanf(temp, "%x", &temp_val);
			trn->FIELD[i].DefaultDataWord = (unsigned short)temp_val;
			*/

			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_DEFAULTDATAWORD  , temp ))
			{
				unsigned int temp_val = 0;
				sscanf(temp, "%x", &temp_val);
				trn->FIELD[i].DefaultDataWord = (unsigned short)temp_val;
			};
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_OFFSET  , temp ))
				sscanf ( temp , "%d" , &(trn->FIELD[i].shmem_offset) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE     , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].shmem_size   ) );
			
			// parameters for 1553 coding
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_SEL_MILSTD_CODING , temp ))
				sscanf ( temp , "%d" , &(trn->FIELD[i].selMilStd1553Coding   ) );
				
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_SCALING_FACTOR    , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].scaling_factor   ) );
			else
				trn->FIELD[i].scaling_factor = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_MAX_RANGE_VALUE   , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].maxRangeValue   ) );
			else
				trn->FIELD[i].maxRangeValue = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_MIN_RANGE_VALUE   , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].minRangeValue   ) );
			else
				trn->FIELD[i].minRangeValue = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_OFFSET_VALUE  	  , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].offset   ) );
			else
				trn->FIELD[i].offset = 0;
			
			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_DATA_TYPE    	  , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].data_type   ) );

		}
	}

	return 0;
}


/**************************************************************************************************************************/
/* Xml_LoadIfMilStd1553_TransferFields_RT_TO_BC: loads field sections of a BC RT_TO_BC channel transfer from the XML file */
/**************************************************************************************************************************/
int Xml_LoadIfStanag3910_TransferFields_RT_TO_BC ( CVIXMLElement parent , tIfMS3910Transfer* trn )
{
	int           i, j;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement field_i=0;

	CVIXMLGetNumChildElements ( parent , &(trn->num_fields) );

	if ( trn->num_fields > 0 )
	{
		trn->FIELD = (tIfMS3910Field*)malloc ( trn->num_fields * sizeof(tIfMS3910Field) );
		memset ( trn->FIELD , 0x00 , (trn->num_fields * sizeof(tIfMS3910Field)) );

		// read each BC channel transfer field and fill out structure
		for ( i=0 ; i<trn->num_fields ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &field_i );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_DESCRIPTION   , trn->FIELD[i].description   );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_DATA_WORD , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].data_word) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_START , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_start) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_BIT_LEN   , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].bit_len) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_ADDRESS  , temp );
			sscanf ( temp , "%x" , &(trn->FIELD[i].shmem_address) );
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_OFFSET  , temp ))
				sscanf ( temp , "%d" , &(trn->FIELD[i].shmem_offset) );

			IF_Xml_GetChildElemValueByTag ( field_i , LBL_SHMEM_SIZE     , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].shmem_size   ) );
			
            // parameters for 1553 coding
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_SEL_MILSTD_CODING , temp ))
				sscanf ( temp , "%d" , &(trn->FIELD[i].selMilStd1553Coding   ) );
				
			//trn->FIELD[i].selMilStd1553Coding = 2;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_SCALING_FACTOR    , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].scaling_factor   ) );
			else
				trn->FIELD[i].scaling_factor = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_MAX_RANGE_VALUE   , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].maxRangeValue   ) );
			else
				trn->FIELD[i].maxRangeValue = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_MIN_RANGE_VALUE   , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].minRangeValue   ) );
			else
				trn->FIELD[i].minRangeValue = 0;
			
			if(!IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_OFFSET_VALUE  	  , temp ))
				sscanf ( temp , "%lf" , &(trn->FIELD[i].offset   ) );
			else
				trn->FIELD[i].offset = 0;
			
			IF_Xml_GetChildElemValueByTag ( field_i , LBL_1553_DATA_TYPE    	  , temp );
			sscanf ( temp , "%d" , &(trn->FIELD[i].data_type   ) );
		}
	}

	return 0;
}


/*********************************************************************************************/
/* Xml_LoadIfMilStd1553_Transfers: loads BC channel transfers section data from the XML file */
/*********************************************************************************************/
int Xml_LoadIfStanag3910_Transfers ( CVIXMLElement parent , tIfMS3910BusController* bc_ch )
{
	int           i;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement trn_i=0, fields=0;
	

	// read number of available BC channel transfers and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_transfers) );

	if ( bc_ch->num_transfers > 0 )
	{
		bc_ch->TRANSFER = (tIfMS3910Transfer*)malloc ( bc_ch->num_transfers * sizeof(tIfMS3910Transfer) );
		memset ( bc_ch->TRANSFER , 0x00 , (bc_ch->num_transfers * sizeof(tIfMS3910Transfer)) );

		// read each transfer and fill out structure
		for ( i=0 ; i<bc_ch->num_transfers ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &trn_i );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_NAME , bc_ch->TRANSFER[i].name        );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_DESCRIPTION        , bc_ch->TRANSFER[i].description );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_TYPE , temp );
			bc_ch->TRANSFER[i].transfer_type = IF_Xml_ConvertStringToUint ( temp , 3 , c3910TransferTypeStr , c3910TransferTypeVal );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_BUS_TYPE      , temp );
			bc_ch->TRANSFER[i].bus_type      = IF_Xml_ConvertStringToUint ( temp , 3 , c3910BusTypeStr      , c3910BusTypeVal      );

			if(!IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_ADDRESS , temp ))
				sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].tx_rt_address) );
			else
				bc_ch->TRANSFER[i].tx_rt_address = 0;

			if(!IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_SA_MC   , temp ))
				sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].tx_rt_sa_mc) );
			else
				bc_ch->TRANSFER[i].tx_rt_sa_mc = 0;

			if(!IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RX_RT_ADDRESS , temp ))
				sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].rx_rt_address) );
			else
				bc_ch->TRANSFER[i].rx_rt_address = 0;

			if(!IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RX_RT_SA_MC   , temp ))
				sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].rx_rt_sa_mc) );
			else
				bc_ch->TRANSFER[i].rx_rt_sa_mc = 0;

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_WC_MC         , temp );
			sscanf ( temp , "%d" , &(bc_ch->TRANSFER[i].wc_mc) );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(bc_ch->TRANSFER[i].shmem_flag_addr) );	
			
			// FIELDS node
			CVIXMLGetChildElementByTag ( trn_i , LBL_MSG_FIELDS , &fields );
			
			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_TYPE , temp ); 
			
			if ( strcmp(temp,"RT_TO_BC") == 0 )
			{
				Xml_LoadIfStanag3910_TransferFields_RT_TO_BC ( fields , &(bc_ch->TRANSFER[i]) );  
			}
			else
			{
				// current BC channel transfer: read number of available fields and allocate resources
				Xml_LoadIfStanag3910_TransferFields ( fields , &(bc_ch->TRANSFER[i]) );
			}
		}
	}

	return 0;
}

int Xml_LoadIfStanag3910_RTTransfers ( CVIXMLElement parent , tIfMS3910RemoteTerminal* rt_ch )
{

	int           i;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement trn_i=0, fields=0;
	

	// read number of available BC channel transfers and allocate resources
	CVIXMLGetNumChildElements ( parent , &(rt_ch->num_transfers) );

	if ( rt_ch->num_transfers > 0 )
	{
		rt_ch->TRANSFER = (tIfMS3910Transfer*)malloc ( rt_ch->num_transfers * sizeof(tIfMS3910Transfer) );
		memset ( rt_ch->TRANSFER , 0x00 , (rt_ch->num_transfers * sizeof(tIfMS3910Transfer)) );

		// read each transfer and fill out structure
		for ( i=0 ; i<rt_ch->num_transfers ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &trn_i );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_NAME , rt_ch->TRANSFER[i].name        );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_DESCRIPTION        , rt_ch->TRANSFER[i].description );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_TYPE , temp );
			rt_ch->TRANSFER[i].transfer_type = IF_Xml_ConvertStringToUint ( temp , 3 , c3910TransferTypeStr , c3910TransferTypeVal );

			//Xml_GetChildElemValueByTag ( trn_i , LBL_1553_BUS_TYPE      , temp );
			//rt_ch->TRANSFER[i].bus_type      = Xml_ConvertStringToUint ( temp , 3 , c1553BusTypeStr      , c1553BusTypeVal      );

			//Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_ADDRESS , temp );
			//sscanf ( temp , "%d" , &(rt_ch->TRANSFER[i].tx_rt_address) );

			//Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TX_RT_SA_MC   , temp );
			//sscanf ( temp , "%d" , &(rt_ch->TRANSFER[i].tx_rt_sa_mc) );

			//Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RX_RT_ADDRESS , temp );
			//sscanf ( temp , "%d" , &(rt_ch->TRANSFER[i].rx_rt_address) );

			if(!IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_RT_SUBADDRESS   , temp ))
				sscanf ( temp , "%d" , &(rt_ch->TRANSFER[i].rt_subaddress) );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_WC_MC         , temp );
			sscanf ( temp , "%d" , &(rt_ch->TRANSFER[i].wc_mc) );

			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(rt_ch->TRANSFER[i].shmem_flag_addr) );		
			
			// FIELDS node
			CVIXMLGetChildElementByTag ( trn_i , LBL_MSG_FIELDS , &fields );
			
			IF_Xml_GetChildElemValueByTag ( trn_i , LBL_1553_TRANSFER_TYPE , temp ); 
			
			Xml_LoadIfStanag3910_TransferFields ( fields , &(rt_ch->TRANSFER[i]) );
		}
	}

	return 0;
}


/******************************************************************************************************/
/* Xml_LoadIfMilStd1553_AcyclicFrames: loads BC channel acyclic frames section data from the XML file */
/******************************************************************************************************/
int Xml_LoadIfStanag3910_AcyclicFrames ( CVIXMLElement parent , tIfMS3910BusController* bc_ch )
{
	int           i=0, j=0;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement frm_i=0, transfers=0, frameid_j=0;
	

	// read number of available BC channel acyclic frames and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_acyclic_frames) );

	if ( bc_ch->num_acyclic_frames > 0 )
	{
		bc_ch->ACYCLIC_FRAME = (tIfMS3910AcyclicFrame*)malloc ( bc_ch->num_acyclic_frames * sizeof(tIfMS3910AcyclicFrame) );
		memset ( bc_ch->ACYCLIC_FRAME , 0x00 , (bc_ch->num_acyclic_frames * sizeof(tIfMS3910AcyclicFrame)) );

		// read each minor frame and fill out structure
		for ( i=0 ; i<bc_ch->num_acyclic_frames ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &frm_i );

			IF_Xml_GetChildElemValueByTag ( frm_i , LBL_1553_ACYCLICF_NAME , bc_ch->ACYCLIC_FRAME[i].name );
			
			IF_Xml_GetChildElemValueByTag ( frm_i , LBL_SHMEM_FLAG_ADDRESS , temp );
			sscanf ( temp , "%x" , &(bc_ch->ACYCLIC_FRAME[i].shmem_flag_addr) );
			
			IF_Xml_GetChildElemValueByTag ( frm_i , LBL_1553_ACYCLICF_PRIORITY , temp );
			bc_ch->ACYCLIC_FRAME[i].msgPriority = IF_Xml_ConvertStringToUint( temp, 3, c3910AsyncFramePrioStr, c3910AsyncFramePrioVal );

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
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553_AcyclicFrames: missing BC channel acyclic frames" );
	}

	return 0;
}


/**************************************************************************************************/
/* Xml_LoadIfMilStd1553_MinorFrames: loads BC channel minor frames section data from the XML file */
/**************************************************************************************************/
int Xml_LoadIfStanag3910_MinorFrames ( CVIXMLElement parent , tIfMS3910BusController* bc_ch )
{
	int           i=0, j=0;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement frm_i=0, transfers=0, frameid_j=0;
	

	// read number of available BC channel minor frames and allocate resources
	CVIXMLGetNumChildElements ( parent , &(bc_ch->num_minor_frames) );

	if ( bc_ch->num_minor_frames > 0 )
	{
		bc_ch->Minor_Frame = (tIfMS3910MinorFrame*)malloc ( bc_ch->num_minor_frames * sizeof(tIfMS3910MinorFrame) );
		memset ( bc_ch->Minor_Frame , 0x00 , (bc_ch->num_minor_frames * sizeof(tIfMS3910MinorFrame)) );

		// read each minor frame and fill out structure
		for ( i=0 ; i<bc_ch->num_minor_frames ; i++ )
		{
			CVIXMLGetChildElementByIndex ( parent , i , &frm_i );

			IF_Xml_GetChildElemValueByTag ( frm_i , LBL_1553_MINORF_NAME , bc_ch->Minor_Frame[i].name );
			
			IF_Xml_GetChildElemValueByTag ( frm_i , LBL_1553_MINORF_TIME_USEC , temp );
			sscanf ( temp , "%d" , &(bc_ch->Minor_Frame[i].minor_frame_time_usec) );
			
			// MINOR FRAME TRANSFERS
			CVIXMLGetChildElementByTag ( frm_i , LBL_1553_MINORF_TRANSFERS , &transfers );

			// read number of available minor frame transfers
			CVIXMLGetNumChildElements ( transfers , &(bc_ch->Minor_Frame[i].num_frame_transfers) );

			for ( j=0 ; j<bc_ch->Minor_Frame[i].num_frame_transfers ; j++ )
			{
				CVIXMLGetChildElementByIndex ( transfers , j , &frameid_j );
	
				// LBL_1553_MINORF_TRANSFER_NAME
				CVIXMLGetElementValue ( frameid_j , bc_ch->Minor_Frame[i].frame_transfer_name[j] );
			}
		}
	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553_MinorFrames: missing BC channel minor frames" );
	}

	return 0;
}


/************************************************************************************************/
/* Xml_LoadIfMilStd1553_MajorFrame: loads BC channel major frame section data from the XML file */
/************************************************************************************************/
int Xml_LoadIfStanag3910_MajorFrame ( CVIXMLElement parent , tIfMS3910BusController* bc_ch )
{
	int           j=0;
	char          temp[IF_MAX_SIZE_FIELD]="";
	CVIXMLElement frames=0, frameid_j=0;
	

	IF_Xml_GetChildElemValueByTag ( parent , LBL_1553_NUM_EXECUTIONS   , temp );
	sscanf ( temp , "%d" , &(bc_ch->MAJOR_FRAME.num_executions) );

	IF_Xml_GetChildElemValueByTag ( parent , LBL_1553_MAJORF_TIME_USEC , temp );
	sscanf ( temp , "%d" , &(bc_ch->MAJOR_FRAME.major_frame_time_usec) );
	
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
int Xml_LoadIfStanag3910 ( CVIXMLElement parent , tIfMS3910* out )
{
	int           i=0;
	char          temp[MAX_SIZE_FIELD]="";
	CVIXMLElement curr_if=0, ch_i=0, m1553_channels=0, transfers=0, frames=0, rttransfers=0;
	CVIXMLElement bc=0, minor=0, major=0, rt=0;		//_AM_

	// reset struct
	memset ( out , 0x00 , sizeof(tIfMS3910) );


	if ( !CVIXMLGetChildElementByTag ( parent , LBL_IF_STANAG_3910 , &curr_if ) )
	{
		
		// node IF_MIL_STD_1553 is present ---> read IF configuration
		LogWrite(LOG_EVENT, "\n------------------------------------" );
		LogWrite(LOG_EVENT, "Reading IF_MIL_STD_1553 configuration..." );

		IF_Xml_GetChildElemValueByTag ( curr_if , LBL_1553_IP_ADDRESS , out->ipAddress );
		
		IF_Xml_GetChildElemValueByTag ( curr_if , LBL_1553_MODULE , temp );
		sscanf ( temp , "%d" , &out->Module );
		
		// M1553 CHANNELS
		CVIXMLGetChildElementByTag ( curr_if , LBL_1553_M1553_CHANNELS , &m1553_channels );
		
		// read number of available 1553 channels and allocate resources
		CVIXMLGetNumChildElements ( m1553_channels , &(out->Num1553Channels) );

		sprintf  ( log_buffer , "- Number of 1553 channels: %d" , out->Num1553Channels );
		LogWrite(LOG_EVENT, log_buffer );
	

		if ( out->Num1553Channels > 0 )
		{
			out->CH = (tIfMS3910Channel*)malloc ( out->Num1553Channels * sizeof(tIfMS3910Channel) );
			memset ( out->CH , 0x00 , (out->Num1553Channels * sizeof(tIfMS3910Channel)) );
	
			// read each 1553 channel and fill out structure
			for ( i=0 ; i<out->Num1553Channels ; i++ )
			{
				CVIXMLGetChildElementByIndex ( m1553_channels , i , &ch_i );
	
				IF_Xml_GetChildElemValueByTag ( ch_i , LBL_NAME                      , out->CH[i].name          );
																				   
				IF_Xml_GetChildElemValueByTag ( ch_i , LBL_DESCRIPTION               , out->CH[i].description   );
				
				IF_Xml_GetChildElemValueByTag ( ch_i , LBL_1553_CH_ID                , temp   );
				sscanf ( temp , "%d" , &(out->CH[i].ch_id) );
				
			    //Xml_GetChildElemValueByTag ( ch_i , LBL_IS_ENABLED                , temp );
			    //out->CH[i].is_enabled = Xml_ConvertStringToUint  ( temp , 2 , cIsEnabledStr , cIsEnabledVal );
			
				CVIXMLGetChildElementByTag ( ch_i , LBL_1553_BUS_CONTROLLER , &bc );    //_AM_	
				
				CVIXMLGetChildElementByTag ( ch_i , LBL_1553_REMOTE_TERMINAL , &rt );    //_AM_	
				
				// TRANSFERS
				if ( !CVIXMLGetChildElementByTag ( rt , LBL_1553_BC_TRANSFERS , &rttransfers ) )						//_AM_				
				{
					IF_Xml_GetChildElemValueByTag ( ch_i , "RT_ADDRESS" ,  temp        );
					sscanf ( temp , "%hd" , &(out->CH[i].RT.rt_address) );
					Xml_LoadIfStanag3910_RTTransfers ( rt , &(out->CH[i].RT) );
					out->CH[i].ch_is_rt = 1;
					continue ;
				}
				
				//if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_BC_TRANSFERS , &transfers ) )					//_AM_
				if ( !CVIXMLGetChildElementByTag ( bc , LBL_1553_BC_TRANSFERS , &transfers ) )						//_AM_				
				{
					Xml_LoadIfStanag3910_Transfers ( transfers , &(out->CH[i].BC) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553: missing BC channel transfers" );
				}

				// ACYCLIC FRAMES
				//if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_ACYCLIC_FRAMES , &frames ) )			//_AM_
				if ( !CVIXMLGetChildElementByTag ( bc , LBL_1553_ACYCLIC_FRAMES , &frames ) )				//_AM_
				{
					//if (out->CH[i].BC.num_acyclic_frames > 0)		//_AM_
					//{
						Xml_LoadIfStanag3910_AcyclicFrames ( frames , &(out->CH[i].BC) );
					//}
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553: missing BC channel acyclic frames" );
				}
				
				// MINOR FRAMES
				//if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_MINOR_FRAMES , &frames ) )		//_AM_
				if ( !CVIXMLGetChildElementByTag ( bc , LBL_1553_MINOR_FRAMES , &minor ) )			//_AM_
				{
					Xml_LoadIfStanag3910_MinorFrames ( minor , &(out->CH[i].BC) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553: missing BC channel minor frames" );
				}
				
				// MAJOR FRAME
				//if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_MAJOR_FRAME , &frames ) )		//_AM_
				if ( !CVIXMLGetChildElementByTag ( bc , LBL_1553_MAJOR_FRAME , &major ) )		//_AM_
				{
					Xml_LoadIfStanag3910_MajorFrame ( major , &(out->CH[i].BC) );
				}
				else
				{
					LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553: missing BC channel major frames" );
				}
				
				//// ACYCLIC FRAMES																			//_AM_    Spostato su
				//if ( !CVIXMLGetChildElementByTag ( ch_i , LBL_1553_ACYCLIC_FRAMES , &frames ) )
				//{
				//	Xml_LoadIfMilStd1553_AcyclicFrames ( frames , &(out->CH[i].BC) );

				//	// log BC channel acyclic frames data
				//	Xml_LogIfMilStd1553_AcyclicFrames ( &(out->CH[i].BC) );
				//}
				//else
				//{
				//	IfLogWrite ( "WARNING Xml_LoadIfMilStd1553: missing BC channel acyclic frames" );
				//}
			}
		}
		else
		{
			LogWrite(LOG_EVENT,"WARNING Xml_LoadIf1553: missing IF_MIL_STD_1553 channels" );
		}				
		
		LogWrite(LOG_EVENT, "Done!/n" );
	}
	else
	{
		LogWrite(LOG_EVENT, "WARNING Xml_LoadIf1553: missing IF_MIL_STD_1553 configuration" );
	}
	
	return 0;
}

		//-------------------------------------
		//   XML DEALLOCATE: IF_MIL_STD_1553
		//-------------------------------------

/*************************************************************************************/
/* Xml_DeallocateIfMilStd1553 deallocate IF_MIL_STD_1553 dynamic data                */
/*************************************************************************************/
void Xml_DeallocateIfStanag3910 ( tIfMS3910* out )
{
	int ch_i, trn_j;
	
	// CH
	if ( out->CH != NULL )
	{
		for ( ch_i=0 ; ch_i<out->Num1553Channels ; ch_i++ )
		{
			// BC TRANSFER
			if ( out->CH[ch_i].BC.TRANSFER != NULL )
			{
				for ( trn_j=0 ; trn_j<out->CH[ch_i].BC.num_transfers ; trn_j++ )
				{
					if ( out->CH[ch_i].BC.TRANSFER[trn_j].FIELD != NULL )
					{
						free ( out->CH[ch_i].BC.TRANSFER[trn_j].FIELD );
					}
				}
				
				free ( out->CH[ch_i].BC.TRANSFER );
			}
			
			// RT TRANSFER
			if ( out->CH[ch_i].RT.TRANSFER != NULL )
			{
				for ( trn_j=0 ; trn_j<out->CH[ch_i].RT.num_transfers ; trn_j++ )
				{
					if ( out->CH[ch_i].RT.TRANSFER[trn_j].FIELD != NULL )
					{
						free ( out->CH[ch_i].RT.TRANSFER[trn_j].FIELD );
					}
				}
				
				free ( out->CH[ch_i].RT.TRANSFER );
			}


			// ACYCLIC FRAME
			if ( out->CH[ch_i].BC.ACYCLIC_FRAME != NULL )
			{
				free ( out->CH[ch_i].BC.ACYCLIC_FRAME );
			}

			// MINOR FRAME
			if ( out->CH[ch_i].BC.Minor_Frame != NULL )
			{
				free ( out->CH[ch_i].BC.Minor_Frame );
			}
		}
		
		free ( out->CH );
	}
}

