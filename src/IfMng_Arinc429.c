#include "GUI.h"
#include "mng_Xml.h"
#include "IfMng_Arinc429.h"
#include "IfDrv_Arinc429.h"
#include "mng_SharedMemory.h"
#include <userint.h>
#include <ansi_c.h>
#include <utility.h>
#include "Data_Manager.h"    // TODO_MC

//#define  _DATA_TEST_         // TODO_MC
#define  _ARC_DEFINE_        // TODO_MC


int IfA429Manager_Thread_Id      = 0;
int IfA429Manager_Thread_Running = 0;
int IfA429Manager_Thread_Exit    = 0;

char	binaryString[33];

BOOL	channelsOn[A429_MAX_NUM_CHANNELS] = {0};

const unsigned int BitLenMask[33] =
{
	0x00000000 ,        // unused (defined only for having 1-index based array)
	//-------------------------------------------------------------------------
	0x00000001 ,        // 0000 0000 0000 0000 0000 0000 0000 0001
	0x00000003 ,        // 0000 0000 0000 0000 0000 0000 0000 0011
	0x00000007 ,        // 0000 0000 0000 0000 0000 0000 0000 0111
	0x0000000F ,        // 0000 0000 0000 0000 0000 0000 0000 1111
	0x0000001F ,        // 0000 0000 0000 0000 0000 0000 0001 1111
	0x0000003F ,        // 0000 0000 0000 0000 0000 0000 0011 1111
	0x0000007F ,        // 0000 0000 0000 0000 0000 0000 0111 1111
	0x000000FF ,        // 0000 0000 0000 0000 0000 0000 1111 1111
	0x000001FF ,        // 0000 0000 0000 0000 0000 0001 1111 1111
	0x000003FF ,        // 0000 0000 0000 0000 0000 0011 1111 1111
	0x000007FF ,        // 0000 0000 0000 0000 0000 0111 1111 1111
	0x00000FFF ,        // 0000 0000 0000 0000 0000 1111 1111 1111
	0x00001FFF ,        // 0000 0000 0000 0000 0001 1111 1111 1111
	0x00003FFF ,        // 0000 0000 0000 0000 0011 1111 1111 1111
	0x00007FFF ,        // 0000 0000 0000 0000 0111 1111 1111 1111
	0x0000FFFF ,        // 0000 0000 0000 0000 1111 1111 1111 1111
	0x0001FFFF ,        // 0000 0000 0000 0001 1111 1111 1111 1111
	0x0003FFFF ,        // 0000 0000 0000 0011 1111 1111 1111 1111
	0x0007FFFF ,        // 0000 0000 0000 0111 1111 1111 1111 1111
	0x000FFFFF ,        // 0000 0000 0000 1111 1111 1111 1111 1111
	0x001FFFFF ,		// 0000 0000 0001 1111 1111 1111 1111 1111
	0x003FFFFF ,		// 0000 0000 0011 1111 1111 1111 1111 1111
	0x007FFFFF ,		// 0000 0000 0111 1111 1111 1111 1111 1111
	0x00FFFFFF ,		// 0000 0000 1111 1111 1111 1111 1111 1111
	0x01FFFFFF ,		// 0000 0001 1111 1111 1111 1111 1111 1111
	0x03FFFFFF ,		// 0000 0011 1111 1111 1111 1111 1111 1111
	0x07FFFFFF ,		// 0000 0111 1111 1111 1111 1111 1111 1111
	0x0FFFFFFF ,		// 0000 1111 1111 1111 1111 1111 1111 1111
	0x1FFFFFFF ,		// 0001 1111 1111 1111 1111 1111 1111 1111
	0x3FFFFFFF ,		// 0011 1111 1111 1111 1111 1111 1111 1111
	0x7FFFFFFF ,		// 0111 1111 1111 1111 1111 1111 1111 1111
	0xFFFFFFFF ,		// 1111 1111 1111 1111 1111 1111 1111 1111
};       				
//-------------------------------------------------------------------------

int A429LedHandle[1] =
{
	0
};

/*
int A429LedHandle[A429_MAX_NUM_CHANNELS] =
{
	PNL_MAIN_LED_A429_CH01 ,PNL_MAIN_LED_A429_CH02 ,PNL_MAIN_LED_A429_CH03 ,PNL_MAIN_LED_A429_CH04 ,
	PNL_MAIN_LED_A429_CH05 ,PNL_MAIN_LED_A429_CH06 ,PNL_MAIN_LED_A429_CH07 ,PNL_MAIN_LED_A429_CH08 ,
	PNL_MAIN_LED_A429_CH09 ,PNL_MAIN_LED_A429_CH10 ,PNL_MAIN_LED_A429_CH11 ,PNL_MAIN_LED_A429_CH12 ,
	PNL_MAIN_LED_A429_CH13 ,PNL_MAIN_LED_A429_CH14 ,PNL_MAIN_LED_A429_CH15 ,PNL_MAIN_LED_A429_CH16 ,
	PNL_MAIN_LED_A429_CH17 ,PNL_MAIN_LED_A429_CH18 ,PNL_MAIN_LED_A429_CH19 ,PNL_MAIN_LED_A429_CH20 ,
	PNL_MAIN_LED_A429_CH21 ,PNL_MAIN_LED_A429_CH22 ,PNL_MAIN_LED_A429_CH23 ,PNL_MAIN_LED_A429_CH24 ,
	PNL_MAIN_LED_A429_CH25 ,PNL_MAIN_LED_A429_CH26 ,PNL_MAIN_LED_A429_CH27 ,PNL_MAIN_LED_A429_CH28 ,
	PNL_MAIN_LED_A429_CH29 ,PNL_MAIN_LED_A429_CH30 ,PNL_MAIN_LED_A429_CH31 ,PNL_MAIN_LED_A429_CH32 
};
*/

int A429ChkHandle[1] =
{
	0
};

/*
int A429ChkHandle[A429_MAX_NUM_CHANNELS] =
{
	PNL_MAIN_CHK_A429_CH01 ,PNL_MAIN_CHK_A429_CH02 ,PNL_MAIN_CHK_A429_CH03 ,PNL_MAIN_CHK_A429_CH04 ,
	PNL_MAIN_CHK_A429_CH05 ,PNL_MAIN_CHK_A429_CH06 ,PNL_MAIN_CHK_A429_CH07 ,PNL_MAIN_CHK_A429_CH08 ,
	PNL_MAIN_CHK_A429_CH09 ,PNL_MAIN_CHK_A429_CH10 ,PNL_MAIN_CHK_A429_CH11 ,PNL_MAIN_CHK_A429_CH12 ,
	PNL_MAIN_CHK_A429_CH13 ,PNL_MAIN_CHK_A429_CH14 ,PNL_MAIN_CHK_A429_CH15 ,PNL_MAIN_CHK_A429_CH16 ,
	PNL_MAIN_CHK_A429_CH17 ,PNL_MAIN_CHK_A429_CH18 ,PNL_MAIN_CHK_A429_CH19 ,PNL_MAIN_CHK_A429_CH20 ,
	PNL_MAIN_CHK_A429_CH21 ,PNL_MAIN_CHK_A429_CH22 ,PNL_MAIN_CHK_A429_CH23 ,PNL_MAIN_CHK_A429_CH24 ,
	PNL_MAIN_CHK_A429_CH25 ,PNL_MAIN_CHK_A429_CH26 ,PNL_MAIN_CHK_A429_CH27 ,PNL_MAIN_CHK_A429_CH28 ,
	PNL_MAIN_CHK_A429_CH29 ,PNL_MAIN_CHK_A429_CH30 ,PNL_MAIN_CHK_A429_CH31 ,PNL_MAIN_CHK_A429_CH32 
};
*/


//------------------
//   INIT / CLOSE
//------------------


/*********************************************************************************/
/* IfA429Manager_InitGUI: initialize GUI sections related to ARINC 429 interface */
/*********************************************************************************/
void IfA429Manager_InitGUI ( void )
{
	int  ch_i;
	char ch_string[20]="00";

	// update channel led labels
	for ( ch_i=0 ; ch_i<A429_MAX_NUM_CHANNELS ; ch_i++ )
	{
		sprintf ( ch_string , "%02d" , (ch_i + 1) );

		SetCtrlAttribute ( mainHandle , A429LedHandle[ch_i] , ATTR_CTRL_VAL   , 0         );    // led off
		SetCtrlAttribute ( mainHandle , A429LedHandle[ch_i] , ATTR_LABEL_TEXT , ch_string );	// label=ch num
		SetCtrlAttribute ( mainHandle , A429LedHandle[ch_i] , ATTR_DIMMED     , 1         );    // led dimmed
		SetCtrlAttribute ( mainHandle , A429ChkHandle[ch_i] , ATTR_CTRL_VAL   , 0         );    // checkbox deselected
		SetCtrlAttribute ( mainHandle , A429ChkHandle[ch_i] , ATTR_DIMMED     , 1         );    // checkbox dimmed
	}

	// select configured TX channels
	for ( ch_i=0 ; ch_i<IfArinc429.NumTxChannels ; ch_i++ )
	{
		switch ( IfArinc429.TX_CH[ch_i].ch_speed )
		{
			case CHANNEL_SPEED_HIGH:
				sprintf ( ch_string , "%02d T/H" , IfArinc429.TX_CH[ch_i].ch_num );
				break;
			case CHANNEL_SPEED_LOW:
				sprintf ( ch_string , "%02d T/L" , IfArinc429.TX_CH[ch_i].ch_num );
				break;
		}

		// set led label, set led and checkbox not dimmed
		IfArinc429.TX_CH[ch_i].is_selected = 1;
		IfArinc429.TX_CH[ch_i].led_hnd     = A429LedHandle[IfArinc429.TX_CH[ch_i].ch_num - 1];
		IfArinc429.TX_CH[ch_i].chk_hnd     = A429ChkHandle[IfArinc429.TX_CH[ch_i].ch_num - 1];

		SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_LABEL_TEXT , ch_string );
		SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_DIMMED     , 0         );
		SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].chk_hnd , ATTR_CTRL_VAL   , 1         );
		SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].chk_hnd , ATTR_DIMMED     , 0         );
		
		channelsOn[IfArinc429.TX_CH[ch_i].ch_num] = 1;
	}

	// select configured RX channels
	for ( ch_i=0 ; ch_i<IfArinc429.NumRxChannels ; ch_i++ )
	{
		switch ( IfArinc429.RX_CH[ch_i].ch_speed )
		{
			case CHANNEL_SPEED_HIGH:
				sprintf ( ch_string , "%02d R/H" , IfArinc429.RX_CH[ch_i].ch_num );
				break;
			case CHANNEL_SPEED_LOW:
				sprintf ( ch_string , "%02d R/L" , IfArinc429.RX_CH[ch_i].ch_num );
				break;
		}

		// set led label, set led and checkbox not dimmed
		IfArinc429.RX_CH[ch_i].is_selected = 1;
		IfArinc429.RX_CH[ch_i].led_hnd     = A429LedHandle[IfArinc429.RX_CH[ch_i].ch_num - 1];
		IfArinc429.RX_CH[ch_i].chk_hnd     = A429ChkHandle[IfArinc429.RX_CH[ch_i].ch_num - 1];

		SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_LABEL_TEXT , ch_string );
		SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_DIMMED     , 0         );
		SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].chk_hnd , ATTR_CTRL_VAL   , 1         );
		SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].chk_hnd , ATTR_DIMMED     , 0         );
	}
}


/*********************************************************************************/
/* IfA429Manager_Init: open all configured ARINC 429 channels                    */
/*********************************************************************************/
int IfA429Manager_Init ( void )
{
	int ch_i, res=0;
	
	// check current checkbox status and update is_selected
	for ( ch_i=0 ; ch_i<IfArinc429.NumTxChannels ; ch_i++ )
	{
		GetCtrlVal ( mainHandle , IfArinc429.TX_CH[ch_i].chk_hnd , &(IfArinc429.TX_CH[ch_i].is_selected) );
	}

	for ( ch_i=0 ; ch_i<IfArinc429.NumRxChannels ; ch_i++ )
	{
		GetCtrlVal ( mainHandle , IfArinc429.RX_CH[ch_i].chk_hnd , &(IfArinc429.RX_CH[ch_i].is_selected) );
	}

	// init current ARINC configuration
	res = Arinc429_Init ( &IfArinc429 );

	// check current checkbox status and update is_selected
	for ( ch_i=0 ; ch_i<IfArinc429.NumTxChannels ; ch_i++ )
	{
		if ( IfArinc429.TX_CH[ch_i].is_selected )
		{
			SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].chk_hnd , ATTR_DIMMED , 1 );

			if ( IfArinc429.TX_CH[ch_i].status < 0 )
			{
				SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 1         );
				SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_ON_COLOR , VAL_RED   );
			}
			else
			{
				SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 1         );
				SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_ON_COLOR , VAL_GREEN );
			}
		}
	}

	for ( ch_i=0 ; ch_i<IfArinc429.NumRxChannels ; ch_i++ )
	{
		if ( IfArinc429.RX_CH[ch_i].is_selected )
		{
			SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].chk_hnd , ATTR_DIMMED , 1 );

			if ( IfArinc429.RX_CH[ch_i].status < 0 )
			{
				SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 1         );
				SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_ON_COLOR , VAL_RED   );
			}
			else
			{
				SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 1         );
				SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_ON_COLOR , VAL_GREEN );
			}
		}
	}

	return res;
}


/*********************************************************************************/
/* IfA429Manager_Close: close all configured ARINC channels                      */
/*********************************************************************************/
int IfA429Manager_Close ( void )
{
	int ch_i, res=0;

	res = Arinc429_Close ( &IfArinc429 );

	for ( ch_i=0 ; ch_i<IfArinc429.NumTxChannels ; ch_i++ )
	{
		if ( IfArinc429.TX_CH[ch_i].is_selected )
		{
			SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].chk_hnd , ATTR_DIMMED   , 0 );
			SetCtrlAttribute ( mainHandle , IfArinc429.TX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 0 );
		}
	}

	for ( ch_i=0 ; ch_i<IfArinc429.NumRxChannels ; ch_i++ )
	{
		if ( IfArinc429.RX_CH[ch_i].is_selected )
		{
			SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].chk_hnd , ATTR_DIMMED   , 0 );
			SetCtrlAttribute ( mainHandle , IfArinc429.RX_CH[ch_i].led_hnd , ATTR_CTRL_VAL , 0 );
		}
	}

	return res;
}

/*********************************************************************************************/
/* intToBinaryString: unsigned int to binary conversion										 */
/*********************************************************************************************/
void intToBinaryString(uint32_t number) {
    memset(binaryString, 0, 33);
    // Genera la rappresentazione binaria
    for (int i = 31; i >= 0; i--) {
        binaryString[i] = (number & 1) ? '1' : '0';  // Prende il bit meno significativo
        number >>= 1;  // Sposta il numero di un bit verso destra
    }
}

//----------------
//   MESSAGE TX
//----------------


/*********************************************************************************************/
/* IfA429Manager_BuildTxDataWord: build the tx data word from fields values on shared memory */
/*********************************************************************************************/
int IfA429Manager_BuildTxDataWord ( tIfArinc429TxLabel* lbl , UINT32* OutWord )
{
	int           fld_i     = 0;
	unsigned int  curr_data = 0;
	unsigned char shMemType = 0;    // reset current data word
	unsigned char curr_sdi  = 0,
				  curr_ssm  = 0;

// TODO_MC begin
	double        CurrFieldValue_dbl         = 0;
	unsigned char CurrFieldValue_dbl_a[8]    = {0,0,0,0,0,0,0,0};
	float         CurrFieldValue_flt         = 0;
	unsigned char CurrFieldValue_flt_a[4]    = {0};
	long 	 int  CurrFieldValue_lngInt      = 0;
	unsigned char CurrFieldValue_lngInt_a[4] = {0,0,0,0};
	short 	 int  CurrFieldValue_Int         = 0;
	unsigned char CurrFieldValue_Int_a[2]    = {0,0};
	char          CurrFieldValue_Ch          = 0;
	unsigned char CurrFieldValue_Ch_a[1]     = {0};
	unsigned int  CurrFieldValue_u32         = 0;
	unsigned char CurrFieldValue_a[4]        = {0,0,0,0};
	unsigned char locTstByte[8]              = {0,0,0,0,0,0,0,0};
// TODO_MC end

	for ( fld_i=0 ; fld_i<lbl->num_fields ; fld_i++ )
	{
// TODO_MC begin
		IfShMem_Read(&shMemType, lbl->FIELD[fld_i].shmem_address, 1);
		switch ( lbl->FIELD[fld_i].selArinc429Coding )
		{
			case 1:
				if ( shMemType == type_double )    // type_double
				{
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_dbl_a , lbl->FIELD[fld_i].shmem_address + 1 , 8);

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_dbl , CurrFieldValue_dbl_a, 8 );
				
					//then we add the offset
					CurrFieldValue_dbl += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_dbl *= lbl->FIELD[fld_i].scaling_factor;
					
					//first we check if data is within range
						if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
								(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
								(CurrFieldValue_dbl < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_dbl > lbl->FIELD[fld_i].maxRangeValue)){
							unsigned char	outofrange[5] = {0};
							int				address = 0;
							address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
							memcpy(outofrange, &address, 4);
							IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
							outRangeOffset += 4;
							if (outRangeOffset == 4 * OUTOFRANGENADDR)
								outRangeOffset = 0;
						}
				
					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    //
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);

					curr_data = curr_data | CurrFieldValue_u32;
				}
				else if (shMemType == type_float){
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_flt_a , lbl->FIELD[fld_i].shmem_address + 1 , 4);

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_flt , CurrFieldValue_flt_a, 4 );
				
					CurrFieldValue_flt += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_flt *= lbl->FIELD[fld_i].scaling_factor;
					
					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_flt < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_flt > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					CurrFieldValue_dbl=(double) CurrFieldValue_flt;
				
					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    //
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);

					curr_data = curr_data | CurrFieldValue_u32;
				}
				else if ( shMemType == type_int32 )    //type_int32
				{
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_lngInt_a , lbl->FIELD[fld_i].shmem_address + 1 , 4 );

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_lngInt , CurrFieldValue_lngInt_a , 4 );
				
					//then we add the offset
					CurrFieldValue_lngInt += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_lngInt *= lbl->FIELD[fld_i].scaling_factor;

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_lngInt < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_lngInt > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					if (lbl->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_lngInt = CurrFieldValue_lngInt >> lbl->FIELD[fld_i].shmem_offset;
					
					// be sure to zeroize all other bits				                   1 .. 21
					CurrFieldValue_lngInt = CurrFieldValue_lngInt & BitLenMask[lbl->FIELD[fld_i].bit_len];
						
					CurrFieldValue_dbl=(double) CurrFieldValue_lngInt;
					
					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    // CurrFieldValue_lngInt
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);
					
					curr_data = curr_data | CurrFieldValue_u32;
				}
				else if ( shMemType == type_int16 )    // type_int16
				{
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_Int_a , lbl->FIELD[fld_i].shmem_address + 1 , sizeof(short int) );

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_Int , CurrFieldValue_Int_a , sizeof(short int));
				
					CurrFieldValue_Int += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_Int *= lbl->FIELD[fld_i].scaling_factor;

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_Int < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_Int > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}

					if (lbl->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_Int = CurrFieldValue_Int >> lbl->FIELD[fld_i].shmem_offset;
					
					// be sure to zeroize all other bits				                   1 .. 21
					CurrFieldValue_Int = CurrFieldValue_Int & BitLenMask[lbl->FIELD[fld_i].bit_len];
				
					CurrFieldValue_dbl=(double)( CurrFieldValue_Int);

					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    // CurrFieldValue_lngInt
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);
							
					curr_data = curr_data | CurrFieldValue_u32;
				}
				else if ( shMemType == type_int8 )    // type_int8
				{
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_Ch_a , lbl->FIELD[fld_i].shmem_address + 1, sizeof(char) );

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_Ch , CurrFieldValue_Ch_a , sizeof(char) );
				
					CurrFieldValue_Ch += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_Ch *= lbl->FIELD[fld_i].scaling_factor;
					
					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_Ch < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_Ch > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}

					if (lbl->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_Ch = CurrFieldValue_Ch >> lbl->FIELD[fld_i].shmem_offset;
					
					// be sure to zeroize all other bits				                   1 .. 21
					CurrFieldValue_Ch = CurrFieldValue_Ch & BitLenMask[lbl->FIELD[fld_i].bit_len];
				
					CurrFieldValue_dbl=(double) CurrFieldValue_Ch ;

					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    // CurrFieldValue_lngInt
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);

					curr_data = curr_data | CurrFieldValue_u32;
				}
				else if ( shMemType == type_uint32 || shMemType == type_uint16 || shMemType == type_uint8)    //type_int32
				{
					// read field value from shared memory to array of unsigned char
					IfShMem_Read ( CurrFieldValue_a , lbl->FIELD[fld_i].shmem_address + 1 , lbl->FIELD[fld_i].shmem_size );

					// CurrFieldValue_dbl contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_u32 , CurrFieldValue_a , lbl->FIELD[fld_i].shmem_size );
				
					CurrFieldValue_u32 += lbl->FIELD[fld_i].offset;
					
					if (lbl->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_u32 *= lbl->FIELD[fld_i].scaling_factor;

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_u32 < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_u32 > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					if (lbl->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_u32 = CurrFieldValue_u32 >> lbl->FIELD[fld_i].shmem_offset;
					
					// be sure to zeroize all other bits				                   1 .. 21
					CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[lbl->FIELD[fld_i].bit_len];
					
					CurrFieldValue_dbl=(double) CurrFieldValue_u32;
					CurrFieldValue_u32 = 0;
					
					xToBNR(lbl->FIELD[fld_i].selArinc429Coding		,    // loc_xml_selArinc429Coding
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_numberOfBits
						   0										,    //
						   1										,    //
						   lbl->FIELD[fld_i].maxRangeValue			,    // loc_xml_maxRangeValue
						   lbl->FIELD[fld_i].minRangeValue			,    // loc_xml_minRangeValue
						   0						 				,    // loc_xml_fractionalLength
						   lbl->FIELD[fld_i].bit_start				,    // loc_xml_bitStart
						   lbl->FIELD[fld_i].bit_len				,    // loc_xml_bitLength
						   lbl->FIELD[fld_i].data_type				,    // loc_xml_data_type
						   &lbl->FIELD[fld_i].op_weightingVector	,    //
						   &lbl->FIELD[fld_i].op_weightingTable		,    //
						   &CurrFieldValue_dbl						,    // CurrFieldValue_lngInt
						   &CurrFieldValue_u32			 	        );

					// ---------------------------------------------------
					// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
					// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
					// ---------------------------------------------------
					
					// be sure to zeroize all other bits				                   1 .. 21
					if (!lbl->use_sdi_for_data)
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[19];
					else
						CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[21];

					// shift value to its position in ARINC data
					CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);

					curr_data = curr_data | CurrFieldValue_u32;
				}
				else
				{
				}
				break;

			default:     // old management
// TODO_MC end
				// read field value from shared memory to array of unsigned char
				switch ( lbl->FIELD[fld_i].shmem_size )    // use max 21 bits
				{
					case 1:
						if( !lbl->FIELD[fld_i].data_type )
							IfShMem_Read ( &(CurrFieldValue_a[3]) , lbl->FIELD[fld_i].shmem_address , 1 );
						else
							IfShMem_Read ( &(CurrFieldValue_a[3]) , lbl->FIELD[fld_i].shmem_address+1 , 1 );
						break;
					case 2:
						if( !lbl->FIELD[fld_i].data_type )
							IfShMem_Read ( &(CurrFieldValue_a[2]) , lbl->FIELD[fld_i].shmem_address , 2 );
						else
							IfShMem_Read ( &(CurrFieldValue_a[2]) , lbl->FIELD[fld_i].shmem_address+1 , 2 );
						break;
					case 3:
						if( !lbl->FIELD[fld_i].data_type )
							IfShMem_Read ( &(CurrFieldValue_a[1]) , lbl->FIELD[fld_i].shmem_address , 3 );
						else
							IfShMem_Read ( &(CurrFieldValue_a[1]) , lbl->FIELD[fld_i].shmem_address+1 , 3 );
						break;
					case 4:
						if( !lbl->FIELD[fld_i].data_type )
							IfShMem_Read ( &(CurrFieldValue_a[0]) , lbl->FIELD[fld_i].shmem_address , 4 );
						else
							IfShMem_Read ( &(CurrFieldValue_a[0]) , lbl->FIELD[fld_i].shmem_address+1 , 4 );
						break;
					default:
						return -1;
						break;
				}

				// from array of unsigned char to unsigned int:
				// CurrFieldValue_u32 contains the field value starting from right-most bit
				memcpy ( &CurrFieldValue_u32 , CurrFieldValue_a , 4 );

				CurrFieldValue_u32 = ((CurrFieldValue_u32 >> 24) & 0x000000FF) | ((CurrFieldValue_u32 >> 8) & 0x0000FF00) | ((CurrFieldValue_u32 << 8) & 0x00FF0000) | ((CurrFieldValue_u32 << 24) & 0xFF000000);
				
				// ---------------------------------------------------
				// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
				// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
				// ---------------------------------------------------

				if (lbl->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_u32 = CurrFieldValue_u32 >> lbl->FIELD[fld_i].shmem_offset;
				
				// be sure to zeroize all other bits				                   1 .. 21
				CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[lbl->FIELD[fld_i].bit_len];
				
				// shift value to its position in ARINC data;
				CurrFieldValue_u32 = CurrFieldValue_u32 << (lbl->FIELD[fld_i].bit_start - 1);

				curr_data = curr_data | CurrFieldValue_u32;
				break ;
		}
	}

	// SDI
	IfShMem_Read ( &curr_sdi , lbl->shmem_sdi_address + 1 , 1 );

	// SSM
	IfShMem_Read ( &curr_ssm , lbl->shmem_ssm_address + 1 , 1 );

	// Create ARINC word
	*OutWord = Arinc429_CreateWord ( lbl->label_dec_num , (unsigned int)(curr_ssm) , (unsigned int)(curr_sdi) ,			//_AM_
											curr_data , lbl->use_sdi_for_data );

	/**OutWord = Arinc429_CreateWord ( lbl->label_dec_num , (unsigned int)(lbl->shmem_ssm_value) , (unsigned int)(lbl->shmem_sdi_value) ,
									 (curr_data >> (10)) , lbl->use_sdi_for_data );*/

	return 0;
}


//----------------
//   MESSAGE RX
//----------------


/*********************************************************************************/
/* IfA429Manager_GetIndexFromRxLabel: from label, get index of rx_ch->LABEL;     */
/*                                    if not found, return -1                    */
/*********************************************************************************/
int IfA429Manager_GetIndexFromRxLabel ( tIfArinc429RxChannel* rx_ch , unsigned int label_dec )
{
	int i, lbl_idx = -1;

	for ( i=0 ; i<rx_ch->num_labels ; i++ )
	{
		if ( label_dec == rx_ch->LABEL[i].label_dec_num )
		{
			lbl_idx = i;
		}
	}

	return lbl_idx;
}


/*********************************************************************************/
/* IfA429Manager_GetIndexFromRxLabel: get fields data from input ARINC word and  */
/*                                    update related locations in shared memory  */
/*********************************************************************************/
int IfA429Manager_ExtractRxLabelData ( tIfArinc429RxLabel* lbl , UINT32 in_u23bit_data , tIfArinc429RxLabel *LABEL, unsigned int lbl_idx, unsigned int num_labels)
{
	int          fld_i     			= 0;
	char		 index				= 0;
	double		 tmp_value_dbl		= 0;
	UINT8  	 out_ssm  			= 0;
	UINT8  	 out_sdi  			= 0;
	UINT32 	 out_data 			= 0;

// TODO_MC begin
	float 			CurrFieldValue_flt         = 0;
	unsigned char 	CurrFieldValue_flt_a[4]    = {0};
	double 			CurrFieldValue_dbl         = 0;
	unsigned char 	CurrFieldValue_dbl_a[8]    = {0,0,0,0,0,0,0,0};
	long 	 int	CurrFieldValue_lngInt      = 0;
	unsigned char 	CurrFieldValue_lngInt_a[4] = {0,0,0,0};
	short int       CurrFieldValue_Int         = 0;
	unsigned char 	CurrFieldValue_Int_a[2]    = {0,0};
	char            CurrFieldValue_Ch          = 0;
	char            CurrFieldValue_Ch_a[1]     = {0};
// TODO_MC end

	// extract data from input ARINC word
	Arinc429_ParseWord ( lbl->use_sdi_for_data , in_u23bit_data , &out_ssm , &out_sdi , &out_data );

	for ( fld_i=0 ; fld_i<lbl->num_fields ; fld_i++ )
	{
// TODO_MC begin
		unsigned int  CurrFieldValue_u32  =   0;
		unsigned char CurrFieldValue_a[4] = { 0 };
		unsigned char CurrFieldValue_f[8] = { 0 };
		int			  start = 0, end = 0;
		
		unsigned char shMemType;
		IfShMem_Read(&shMemType, lbl->FIELD[fld_i].shmem_address, 1);
		switch ( lbl->FIELD[fld_i].selArinc429Coding )
		{
			case 1:
				CurrFieldValue_u32 = (unsigned int)out_data;

				// ---------------------------------------------------
				// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
				// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
				// ---------------------------------------------------
				// shift value to its position in ARINC data
				CurrFieldValue_u32 = CurrFieldValue_u32 >> (lbl->FIELD[fld_i].bit_start - 1) + (19 - lbl->FIELD[fld_i].bit_len);
				
				CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[lbl->FIELD[fld_i].bit_len + 1];
				
				if ( shMemType == type_double )    // type_double
				{
					
					mngArincData4ShMem(	lbl->FIELD[fld_i].bit_start	 		,//loc_xml_bitStart
										lbl->FIELD[fld_i].bit_len			,//loc_xml_numberOfBits
										lbl->label_dec_num			 		,//loc_xml_label
										lbl->FIELD[fld_i].selArinc429Coding	,//loc_xml_selArinc429Coding
										lbl->FIELD[fld_i].bnr_scale			,//loc_xml_scaling_factor
										lbl->FIELD[fld_i].maxRangeValue		,//loc_xml_maxRangeValue
										lbl->FIELD[fld_i].data_type			,//loc_xml_data_type
										&CurrFieldValue_u32					,
										&CurrFieldValue_dbl
									  );
					
					//then we subtract the offset
					CurrFieldValue_dbl -= lbl->FIELD[fld_i].offset;
					
					//then we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_dbl < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_dbl > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					// CurrFieldValue_u32 contains the field value starting from right-most bit
					memcpy ( CurrFieldValue_dbl_a , &CurrFieldValue_dbl , 8 );
					IfShMem_Write ( &(CurrFieldValue_dbl_a[0]) , lbl->FIELD[fld_i].shmem_address + 1 , 8 , lbl->FIELD[fld_i].shmem_wtype );//SM_SEND
				}
				else if ( shMemType == type_float )    // type_float
				{
					mngArincData4ShMem(	lbl->FIELD[fld_i].bit_start	 		,//loc_xml_bitStart
										lbl->FIELD[fld_i].bit_len			,//loc_xml_numberOfBits
										lbl->label_dec_num			 		,//loc_xml_label
										lbl->FIELD[fld_i].selArinc429Coding	,//loc_xml_selArinc429Coding
										lbl->FIELD[fld_i].bnr_scale			,//loc_xml_scaling_factor
										lbl->FIELD[fld_i].maxRangeValue		,//loc_xml_maxRangeValue
										lbl->FIELD[fld_i].data_type			,//loc_xml_data_type
										&CurrFieldValue_u32					,
										&CurrFieldValue_flt
									  );
					
					//then we subtract the offset
					CurrFieldValue_flt -= lbl->FIELD[fld_i].offset;
					
					//then we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_flt < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_flt > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					// CurrFieldValue_u32 contains the field value starting from right-most bit
					memcpy ( CurrFieldValue_flt_a , &CurrFieldValue_flt , 4 );
					IfShMem_Write ( &(CurrFieldValue_flt_a[0]) , lbl->FIELD[fld_i].shmem_address + 1 , 4 , lbl->FIELD[fld_i].shmem_wtype );//SM_SEND
				}
				else if ( shMemType == type_int32 || shMemType == type_uint32 || shMemType == type_uint16 || shMemType == type_uint8)    // type_int32
				{
					mngArincData4ShMem(	lbl->FIELD[fld_i].bit_start	 		,//loc_xml_bitStart
										lbl->FIELD[fld_i].bit_len			,//loc_xml_numberOfBits
										lbl->label_dec_num			 		,//loc_xml_label
										lbl->FIELD[fld_i].selArinc429Coding	,//loc_xml_selArinc429Coding
										lbl->FIELD[fld_i].bnr_scale			,//loc_xml_scaling_factor
										lbl->FIELD[fld_i].maxRangeValue		,//loc_xml_maxRangeValue
										lbl->FIELD[fld_i].data_type			,//loc_xml_data_type
										&CurrFieldValue_u32					,
										&CurrFieldValue_lngInt
									  );
				
					CurrFieldValue_lngInt = CurrFieldValue_lngInt << lbl->FIELD[fld_i].shmem_offset;
					
					//check for supersized words
					if ((lbl_idx > 0 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx - 1].FIELD[LABEL->num_fields - 1].shmem_address) || 
						(lbl_idx < num_labels - 1 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx + 1].FIELD[0].shmem_address)){
						int allReceived = 1;
						for (start = lbl_idx - 1; start >= 0 && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[start].FIELD[LABEL->num_fields - 1].shmem_address; start--)
							if (!LABEL[start].isReceived)
								allReceived = 0;
						for (end = lbl_idx + 1; end < num_labels && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[end].FIELD[0].shmem_address; end++)
							if (!LABEL[end].isReceived)
								allReceived = 0;
						if (!allReceived){
							lbl->previousWord = CurrFieldValue_lngInt;
							lbl->isReceived = 1;
							break ;
						}
					}
				
					//build data from all the labels that have the same shmem address
					for (start = start + 1; start < end; start++){
						if (start != lbl_idx)
							CurrFieldValue_lngInt |= LABEL[start].previousWord;
						LABEL[start].isReceived = 0;
					}
					
					//then we subtract the offset
					CurrFieldValue_lngInt -= lbl->FIELD[fld_i].offset;
					
					//then we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_lngInt < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_lngInt > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					// CurrFieldValue_u32 contains the field value starting from right-most bit
					memcpy ( CurrFieldValue_lngInt_a , &CurrFieldValue_lngInt , 4 );
					IfShMem_Write ( &(CurrFieldValue_lngInt_a[0]) , lbl->FIELD[fld_i].shmem_address + 1 , 4 , lbl->FIELD[fld_i].shmem_wtype );//SM_SEND
				}
				else if ( shMemType == type_int16 )    // type_int16
				{
					mngArincData4ShMem(	lbl->FIELD[fld_i].bit_start	 		,//loc_xml_bitStart
										lbl->FIELD[fld_i].bit_len			,//loc_xml_numberOfBits
										lbl->label_dec_num			 		,//loc_xml_label
										lbl->FIELD[fld_i].selArinc429Coding	,//loc_xml_selArinc429Coding
										lbl->FIELD[fld_i].bnr_scale			,//loc_xml_scaling_factor
										lbl->FIELD[fld_i].maxRangeValue		,//loc_xml_maxRangeValue
										lbl->FIELD[fld_i].data_type			,//loc_xml_data_type
										&CurrFieldValue_u32					,
										&CurrFieldValue_Int
									  );
				
					CurrFieldValue_Int = (short)(CurrFieldValue_Int << lbl->FIELD[fld_i].shmem_offset);
					
					//check for supersized words
					if ((lbl_idx > 0 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx - 1].FIELD[LABEL->num_fields - 1].shmem_address) || 
						(lbl_idx < num_labels - 1 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx + 1].FIELD[0].shmem_address)){
						int allReceived = 1;
						for (start = lbl_idx - 1; start >= 0 && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[start].FIELD[LABEL->num_fields - 1].shmem_address; start--)
							if (!LABEL[start].isReceived)
								allReceived = 0;
						for (end = lbl_idx + 1; end < num_labels && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[end].FIELD[0].shmem_address; end++)
							if (!LABEL[end].isReceived)
								allReceived = 0;
						if (!allReceived){
							lbl->previousWord = CurrFieldValue_Int;
							lbl->isReceived = 1;
							break ;
						}
					}
				
					//build data from all the labels that have the same shmem address
					for (start = start + 1; start < end; start++){
						if (start != lbl_idx)
							CurrFieldValue_Int |= LABEL[start].previousWord;
						LABEL[start].isReceived = 0;
					}
					
					//then we subtract the offset
					CurrFieldValue_Int -= lbl->FIELD[fld_i].offset;
					
					//then we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_Int < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_Int > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					// CurrFieldValue_u32 contains the field value starting from right-most bit
					memcpy ( CurrFieldValue_Int_a , &CurrFieldValue_Int , 2 );
					IfShMem_Write ( &(CurrFieldValue_Int_a[0]) , lbl->FIELD[fld_i].shmem_address + 1 , 2 , lbl->FIELD[fld_i].shmem_wtype );//SM_SEND
				}
				else if ( shMemType == type_int8 )    // type_int8
				{
					mngArincData4ShMem(	lbl->FIELD[fld_i].bit_start	 		,//loc_xml_bitStart
										lbl->FIELD[fld_i].bit_len			,//loc_xml_numberOfBits
										lbl->label_dec_num			 		,//loc_xml_label
										lbl->FIELD[fld_i].selArinc429Coding	,//loc_xml_selArinc429Coding
										lbl->FIELD[fld_i].bnr_scale			,//loc_xml_scaling_factor
										lbl->FIELD[fld_i].maxRangeValue		,//loc_xml_maxRangeValue
										lbl->FIELD[fld_i].data_type			,//loc_xml_data_type
										&CurrFieldValue_u32					,
										&CurrFieldValue_Ch
									  );
				
					CurrFieldValue_Ch = (char)(CurrFieldValue_Ch << lbl->FIELD[fld_i].shmem_offset);
					
					//check for supersized words
					if ((lbl_idx > 0 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx - 1].FIELD[LABEL->num_fields - 1].shmem_address) || 
						(lbl_idx < num_labels - 1 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx + 1].FIELD[0].shmem_address)){
						int allReceived = 1;
						for (start = lbl_idx - 1; start >= 0 && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[start].FIELD[LABEL->num_fields - 1].shmem_address; start--)
							if (!LABEL[start].isReceived)
								allReceived = 0;
						for (end = lbl_idx + 1; end < num_labels && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[end].FIELD[0].shmem_address; end++)
							if (!LABEL[end].isReceived)
								allReceived = 0;
						if (!allReceived){
							lbl->previousWord = CurrFieldValue_Ch;
							lbl->isReceived = 1;
							break ;
						}
					}
				
					//build data from all the labels that have the same shmem address
					for (start = start + 1; start < end; start++){
						if (start != lbl_idx)
							CurrFieldValue_Ch |= LABEL[start].previousWord;
						LABEL[start].isReceived = 0;
					}
					
					//then we subtract the offset
					CurrFieldValue_Ch -= lbl->FIELD[fld_i].offset;
					
					//then we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(lbl->FIELD[fld_i].minRangeValue != lbl->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_Ch < lbl->FIELD[fld_i].minRangeValue || CurrFieldValue_Ch > lbl->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = lbl->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					// CurrFieldValue_u32 contains the field value starting from right-most bit
					memcpy ( CurrFieldValue_Ch_a , &CurrFieldValue_Ch , 1 );
					IfShMem_Write ( &(CurrFieldValue_Ch_a[0]) , lbl->FIELD[fld_i].shmem_address + 1 , sizeof(char) , lbl->FIELD[fld_i].shmem_wtype );//SM_SEND
				}
				else
				{
				}
				break;

			default:
// TODO_MC end
				CurrFieldValue_u32 = (unsigned int)out_data;

				// ---------------------------------------------------
				// | 32 | 31 30 | 29 28 ... 12 11 | 10 9 | 8 7 ... 1 |
				// |  P |  SSM  |       DATA      |  SDI |   LABEL   |
				// ---------------------------------------------------

				// shift value to its position in ARINC data
				CurrFieldValue_u32 = CurrFieldValue_u32 >> (lbl->FIELD[fld_i].bit_start - 1);
				
				// restore the bits
				CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenMask[lbl->FIELD[fld_i].bit_len];
				
				CurrFieldValue_u32 = CurrFieldValue_u32 << lbl->FIELD[fld_i].shmem_offset;
				
				//check for supersized words
				if ((lbl_idx > 0 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx - 1].FIELD[LABEL->num_fields - 1].shmem_address) || 
					(lbl_idx < num_labels - 1 && lbl->FIELD[fld_i].shmem_address == LABEL[lbl_idx + 1].FIELD[0].shmem_address)){
					int allReceived = 1;
					for (start = lbl_idx - 1; start >= 0 && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[start].FIELD[LABEL->num_fields - 1].shmem_address; start--)
						if (!LABEL[start].isReceived)
							allReceived = 0;
					for (end = lbl_idx + 1; end < num_labels && allReceived && lbl->FIELD[fld_i].shmem_address == LABEL[end].FIELD[0].shmem_address; end++)
						if (!LABEL[end].isReceived)
							allReceived = 0;
					if (!allReceived){
						lbl->previousWord = CurrFieldValue_u32;
						lbl->isReceived = 1;
						break ;
					}
				}
				
				//build data from all the labels that have the same shmem address
				for (start = start + 1; start < end; start++){
					if (start != lbl_idx)
						CurrFieldValue_u32 |= LABEL[start].previousWord;
					LABEL[start].isReceived = 0;
				}

				CurrFieldValue_u32 = ((CurrFieldValue_u32 >> 24) & 0x000000FF) | ((CurrFieldValue_u32 >> 8) & 0x0000FF00) | ((CurrFieldValue_u32 << 8) & 0x00FF0000) | ((CurrFieldValue_u32 << 24) & 0xFF000000);
				
				// from unsigned int to array of unsigned char:
				// CurrFieldValue_u32 contains the field value starting from right-most bit
				memcpy ( CurrFieldValue_a , &CurrFieldValue_u32 , 4 );

				// write field value (array of unsigned char) into shared memory
				switch ( lbl->FIELD[fld_i].shmem_size )    // use max 21 bits
				{
					case 1:
						IfShMem_Write ( &(CurrFieldValue_a[3]) , lbl->FIELD[fld_i].shmem_address , 1 , SM_SEND );
						break;
					case 2:
						IfShMem_Write ( &(CurrFieldValue_a[2]) , lbl->FIELD[fld_i].shmem_address , 2 , SM_SEND );
						break;
					case 3:
						IfShMem_Write ( &(CurrFieldValue_a[1]) , lbl->FIELD[fld_i].shmem_address , 3 , SM_SEND );
						break;
					case 4:
						IfShMem_Write ( &(CurrFieldValue_a[0]) , lbl->FIELD[fld_i].shmem_address , 4 , SM_SEND );
						break;
					default:
						return -1;
						break;
				}
				break;
		}
	}

	// SDI
	IfShMem_Write ( &out_sdi , lbl->shmem_sdi_address + 1 , 1 , SM_SEND );

	// SSM
	IfShMem_Write ( &out_ssm , lbl->shmem_ssm_address + 1 , 1 , SM_SEND );

	return 0;
}


//-------------------
//   IF MANAGEMENT
//-------------------
void RxDatawordCb(unsigned char channelId, unsigned int dataWord){
	
	tIfArinc429RxData out_data;
	int lbl_idx = 0;
	int	ch_i = 0;
	
	out_data.label_dec   = dataWord & 0xFF;
	out_data.u23bit_data = dataWord;
	
	UINT32	CurrDataWord = dataWord >> 8;
	
	for(; ch_i < IfArinc429.NumRxChannels; ch_i++)
		if (IfArinc429.RX_CH[ch_i].ch_num == channelId)
			break ;
	
	lbl_idx = IfA429Manager_GetIndexFromRxLabel ( &(IfArinc429.RX_CH[ch_i]) , out_data.label_dec );
	if ( lbl_idx < 0 )
	{
		// index not found
		sprintf  ( a429_log_buffer , "ERROR IfA429Manager_Thread: invalid RX label (%d) on ch %d\n" , out_data.label_dec, channelId);
		LogWrite(LOG_EVENT, a429_log_buffer );
	}
	else
	{
			//log the message
			intToBinaryString(out_data.u23bit_data);
			sprintf  ( a429_log_buffer , "Received Label %d, on RX channel %d\nSDI %d\nData %X\nSSM %d\n" , out_data.label_dec,  IfArinc429.RX_CH[ch_i].ch_num,
									   CurrDataWord & 0x3, (CurrDataWord >> 2) & 0x7FFFF, (CurrDataWord >> 21) & 0x3);
			LogWrite(LOG_EVENT, a429_log_buffer );
			
			// get fields data and update shared memory
			IfA429Manager_ExtractRxLabelData ( &(IfArinc429.RX_CH[ch_i].LABEL[lbl_idx]) ,
											   out_data.u23bit_data , IfArinc429.RX_CH[ch_i].LABEL, lbl_idx, IfArinc429.RX_CH[ch_i].num_labels);

			// update last received data word
			IfArinc429.RX_CH[ch_i].LABEL[lbl_idx].LastU23bitData = out_data.u23bit_data;
	}
}

/*********************************************************************************/
/* IfA429Manager_Thread: IF_ARINC_429 manager thread                             */
/*********************************************************************************/
static int CVICALLBACK IfA429Manager_Thread (void *functionData)
{
//#define EN_LOOPBACK_ARINC_429

	int      ch_i=0, lbl_j=0, i=0, lbl_idx=0;
	int      init_res=0 , res;
	int      A429_PerformedSomeOperations;
	unsigned char	  ShMemFlagByte = 0;

	// ARINC 429 read/write management
	UINT32          CurrDataWord=0;
	unsigned int      num_out_data_words=0 , size_of_out_data=0;
	tIfArinc429RxData out_data[A429_BUFFER_SIZE];

// TODO_MC begin
#ifdef	EN_LOOPBACK_ARINC_429
	// ARINC 429 data for tx/rx loop-back tst
	int               tst_ch_i=0, tst_lbl_j=0, tst_i=0, tst_lbl_idx=0;
	tIfArinc429RxData out_data_for_tst_tx[A429_BUFFER_SIZE];
	tIfArinc429RxData out_data_for_tst_rx[A429_BUFFER_SIZE];
	int 			  index1=0;
	int				  index2=0;
	int 			  lengthTST_TXRX_Arinc429=2;

	// for each configured TX channel...
	for ( tst_ch_i=0 ; tst_ch_i<IfArinc429.NumTxChannels ; tst_ch_i=tst_ch_i+1 )
	{
		for ( tst_lbl_j=0 ; tst_lbl_j<IfArinc429.TX_CH[tst_ch_i].num_labels ; tst_lbl_j=tst_lbl_j+1 )
		{
			IfA429Manager_BuildTxDataWord 	( &(IfArinc429.TX_CH[tst_ch_i].LABEL[tst_lbl_j]) , &CurrDataWord );
			out_data_for_tst_tx[index1].label_dec	 	=index1;
			out_data_for_tst_tx[index1].u23bit_data	=CurrDataWord;
			// if data word shall be updated...
			if ( CurrDataWord != IfArinc429.TX_CH[tst_ch_i].LABEL[tst_lbl_j].LastDataWord )
			{
#ifdef DEBUG_PRINTF_ON 					
				printf("IfA429Manager_Thread - TX DATA UPDATED (tx ch: %d)(tx lbl: %d)   (prev: 0x%04x)(curr: 0x%04x)\n" ,
					   tst_ch_i , tst_lbl_j , IfArinc429.TX_CH[tst_ch_i].LABEL[tst_lbl_j].LastDataWord , CurrDataWord );
#endif
				//	update ARINC word for this label
				A429_WriteData (tst_ch_i, &(IfArinc429.TX_CH[tst_ch_i]) , tst_lbl_j , CurrDataWord );

				// update last transmitted data word
				IfArinc429.TX_CH[tst_ch_i].LABEL[tst_lbl_j].LastDataWord = CurrDataWord;

				// a write operation has been performed during this cycle
				A429_PerformedSomeOperations = 1;
			}
#ifdef DEBUG_PRINTF_ON 				
			printf("IfA429Manager_Thread - RX DATA UPDATED (rx ch: %d)(rx lbl: %d)   (prev: 0x%08x)(curr: 0x%08x)\n" ,
				   tst_ch_i , tst_lbl_j , IfArinc429.RX_CH[tst_ch_i].LABEL[tst_lbl_idx].LastU23bitData , out_data_for_tst_tx[index1].u23bit_data );
#endif
			out_data_for_tst_rx[index1].label_dec=index1;
			IfA429Manager_ExtractRxLabelData( &(IfArinc429.RX_CH[tst_ch_i].LABEL[tst_lbl_j]) , out_data_for_tst_tx[index1].u23bit_data );
			index1=index1+1;
		}
	}
#else
// TODO_MC end
	
	size_of_out_data = sizeof(out_data);

	IfA429Manager_Thread_Running = 1;

	LogWrite(LOG_EVENT, "\nIF_ARINC_429 manager thread started" );

	// ARINC 429 init operations
	init_res = IfA429Manager_Init();

	if ( init_res < 0 )
	{
		SetIfLedStatus ( ID_IF_ARINC_429 , IF_LED_ON_FAIL );
		Delay(3);
	}
	else
	{
	
		SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_ARINC429, 0);
		SetIfLedStatus ( ID_IF_ARINC_429 , IF_LED_ON_OK   );
	}

	while ( init_res > -1 && IfA429Manager_Thread_Exit == 0 )
	{
		// default: no operation performed during this cycle
		A429_PerformedSomeOperations = 0;

		//-----------------------------
		// ARINC 429 OUTPUT MANAGEMENT
		//-----------------------------

		// for each configured TX channel...
		for ( ch_i=0 ; ch_i<IfArinc429.NumTxChannels ; ch_i++ )
		{
			if (!IfArinc429.TX_CH[ch_i].is_selected)
				continue ;
			for ( lbl_j=0 ; lbl_j<IfArinc429.TX_CH[ch_i].num_labels ; lbl_j++ )
			{
				
				// build the data word to be transmitted from values on shared memory
				IfShMem_Read ( &ShMemFlagByte , IfArinc429.TX_CH[ch_i].LABEL[lbl_j].shmem_flag_address , 1 );
				IfA429Manager_BuildTxDataWord ( &(IfArinc429.TX_CH[ch_i].LABEL[lbl_j]) , &CurrDataWord );
				
				unsigned int dataWord = CurrDataWord >> 8;

				// if data word shall be updated...
				if (ShMemFlagByte == 1 || ((IfArinc429.TX_CH[ch_i].LABEL[lbl_j].transfer_period_msec != 0 && CurrDataWord != IfArinc429.TX_CH[ch_i].LABEL[lbl_j].label_dec_num 
										   && CurrDataWord != IfArinc429.TX_CH[ch_i].LABEL[lbl_j].LastDataWord) || 
											(IfArinc429.TX_CH[ch_i].LABEL[lbl_j].transfer_period_msec != 0 && CurrDataWord == IfArinc429.TX_CH[ch_i].LABEL[lbl_j].label_dec_num && CurrDataWord != IfArinc429.TX_CH[ch_i].LABEL[lbl_j].LastDataWord)))
				{
					//log the word
					intToBinaryString(CurrDataWord);
					if (ShMemFlagByte == 1){
						sprintf  ( a429_log_buffer , "Updated async Label %d, on TX channel %d\nSDI %d\nData %X\nSSM %d\n%X\n" , IfArinc429.TX_CH[ch_i].LABEL[lbl_j].label_dec_num,  IfArinc429.TX_CH[ch_i].ch_num,
									   dataWord & 0x3, (dataWord >> 2) & 0x7FFFF, (dataWord >> 21) & 0x3, CurrDataWord);
						LogWrite(LOG_EVENT, a429_log_buffer );
					}
					else{
						sprintf  ( a429_log_buffer , "Updated periodic Label %d, on TX channel %d, time between transmissions %d\nSDI %d\nData %X\nSSM %d\n%X\n" , IfArinc429.TX_CH[ch_i].LABEL[lbl_j].label_dec_num, 
								   IfArinc429.TX_CH[ch_i].ch_num, IfArinc429.TX_CH[ch_i].LABEL[lbl_j].transfer_period_msec,
									dataWord & 0x3, (dataWord >> 2) & 0x7FFFF, (dataWord >> 21) & 0x3, CurrDataWord);
						LogWrite(LOG_EVENT, a429_log_buffer );
					}
						
					//	update ARINC word for this label
					A429_WriteData ( &IfArinc429, ch_i, &(IfArinc429.TX_CH[ch_i]) , lbl_j , CurrDataWord );

					// update last transmitted data word
					IfArinc429.TX_CH[ch_i].LABEL[lbl_j].LastDataWord = CurrDataWord;

					// a write operation has been performed during this cycle
					A429_PerformedSomeOperations = 1;
					
					//reset flag
					if (!IfArinc429.TX_CH[ch_i].LABEL[lbl_j].transfer_period_msec){
						ShMemFlagByte = 0;
						IfShMem_Write ( &ShMemFlagByte , IfArinc429.TX_CH[ch_i].LABEL[lbl_j].shmem_flag_address , 1 , SM_SEND);
					}
					
					Delay(0.20);
				}
			}
		}

#ifdef ARINC429_SEQUENTIAL_MONITOR_CONFIG			
		//res = A429_ReportStatus(&IfArinc429);
		res = A429_DRV_OK;
		if (res == A429_DRV_ERROR)
		{
			Delay(0.1);
		}
#endif		
		
		// perform a sleep only if during the cycle no read/write operation has been performed
		if ( A429_PerformedSomeOperations == 0 )
		{
			Delay(0.1);			
		}
	}

	// ARINC 429 close operations
	IfA429Manager_Close();

	IfA429Manager_Thread_Running = 0;

	LogWrite(LOG_EVENT, "IF_ARINC_429 manager thread terminated" );
	
	SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_ARINC429, 0);

	SetIfLedStatus ( ID_IF_ARINC_429 , IF_LED_OFF );

#endif    //disable EN_LOOPBACK_ARINC_429 to disable the loop-back

	return 0;

}

/*********************************************************************************/
/* IfA429Manager_Start: start management of IF_ARINC_429 interface               */
/*********************************************************************************/
int IfA429Manager_Start ( void )
{
	// only if not already started...
	
	/*
	if ( IfA429Manager_Thread_Running == 0 )
	{
		// ...reset thread variables...
		IfA429Manager_Thread_Id   = 0;
		IfA429Manager_Thread_Exit = 0;
		
		// ...and start IF_A429 manager thread
		CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          ,
										   IfA429Manager_Thread                ,
										   NULL , THREAD_PRIORITY_IDLE         ,
										   NULL , EVENT_TP_THREAD_FUNCTION_END ,
										   NULL , CmtGetCurrentThreadID()      ,
										   &IfA429Manager_Thread_Id            );
	}
	*/
	return 0;
}


/*********************************************************************************/
/* IfA429Manager_Stop: stop management of IF_ARINC_429 interface                 */
/*********************************************************************************/
int IfA429Manager_Stop ( void )
{
	IfA429Manager_Thread_Exit = 1;

	/*
	// wait until task is terminated
	while ( IfA429Manager_Thread_Running != 0 )
	{
		Delay(0.05);
	}
	*/

	return 0;
}


/*********************************************************************************/
/* A429ChkCallback: callback for ARINC 429 checkboxes management                 */
/*********************************************************************************/
int CVICALLBACK A429ChkCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			break;
	}
	
	return 0;
}
