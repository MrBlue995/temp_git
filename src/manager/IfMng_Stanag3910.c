#include "IfMng_Stanag3910.h"
#include "GUI.h"
#include "mng_Xml.h"
#include "IfDrv_Stanag3910.h"
#include "mng_SharedMemory.h"
#include <ansi_c.h>
#include <utility.h>
#include "Data_Manager.h"    // TODO_MC

//#define  _DATA_TEST_        // TODO_MC
#define  _ARC_DEFINE_        // TODO_MC

#define DEFAULT_NUM_RT_ITERATIONS   100      // number of 1553 transaction (STTE as RT)

#define NUM_BC						1	//_AM_
	
int IfMS3910Manager_Thread_Id      							= 0;
int IfMS3910Manager_Thread_Running 							= 0;
int IfMS3910Manager_Thread_Exit    							= 0;

//------------------------------------------------------------------------
//#define THREAD_SA30_LLT
#ifdef  THREAD_SA30_LLT
int 				IfMS3910Manager_SA30LLT_Thread_Id      	= 0;
int 				IfMS3910Manager_SA30LLT_Thread_Running 	= 0;
int 				IfMS3910Manager_SA30LLT_Thread_Exit    	= 0;
tIfMS3910Transfer*	bc2rt_trn_continuosly 					= NULL;
tIfMS3910Transfer*	rt2bc_trn_continuosly 					= NULL;
int					bc2rt_trn_idx 							= -1;
int					rt2bc_trn_idx 							= -1;
BOOL 				finish_1553_init 						= FALSE;


char 				cText[20]								= "";
#endif
//------------------------------------------------------------------------


extern const unsigned char BYTE_ZERO;
extern const unsigned char BYTE_ONE;


const uint16_t BitLenWordMask3910[33] =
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
};     


		//------------------
		//   INIT / CLOSE
		//------------------


/*********************************************************************************/
/* IfMS1553Manager_InitGUI: initialize GUI sections related to 1553 interface    */
/*********************************************************************************/
void IfMS3910Manager_InitGUI ( void )
{
}

/*********************************************************************************/
/* IfMS1553Manager_Init: open all configured MIL-STD-1553 channels               */
/*********************************************************************************/
int IfMS3910Manager_BCInit ( void )
{
	int ch_i , frm_j , res = 0;

	res = MS3910_BCInit ( &IfMS3910 );	
	
	if (res == MS1553_DRV_OK )
	{	
		// shared memory: reset all flag bytes for acyclic frames
		for ( ch_i=0 ; ch_i<IfMS3910.Num1553Channels ; ch_i++ )
		{
			for ( frm_j=0 ; frm_j<IfMS3910.CH[ch_i].BC.num_acyclic_frames ; frm_j++ )
			{
	  			IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 , SM_SEND );
			}
			
			for ( frm_j=0 ; frm_j<IfMS3910.CH[ch_i].BC.num_transfers ; frm_j++ )
			{
#ifdef THREAD_SA30_LLT
					if (bc2rt_trn_continuosly != NULL)
					{
						if ( IfMS3910.CH[ch_i].BC.TRANSFER[frm_j].tx_rt_sa_mc == bc2rt_trn_continuosly->tx_rt_sa_mc )
						{ 
							//skip subaddress continuous
							continue;
						}
					}
#endif					 
	  			IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.TRANSFER[frm_j].shmem_flag_addr , 1 , SM_SEND );
			}						
		}
	}

	return res;	
}

int IfMS3910Manager_RTInit ( void )
{
	int ch_i , frm_j , res = 0;

	res = MS3910_RTInit ( &IfMS3910 );
	

	return res;	
}


/*********************************************************************************/
/* IfMS1553Manager_Close: close all configured MIL-STD-1553 channels             */
/*********************************************************************************/
int IfMS3910Manager_BCClose ( void )
{	
	int res = 0;

    res = MS3910_BCClose ( &IfMS3910 );	
	
	return res;
}

int IfMS3910Manager_RTClose ( void )
{	
	int res = 0;

    res = MS3910_RTClose ( &IfMS3910 );	
	
	return res;
}

		//----------------
		//   MESSAGE TX
		//----------------


/*****************************************************************************************/
/* IfMS1553Manager_BuildTxDataWordArray: build the tx data word array from fields values */
/*                                       on shared memory                                */
/*****************************************************************************************/
int IfMS3910Manager_BuildTxDataWordArray ( tIfMS3910Transfer* trn , uint16_t out_wa[2048] )
{
	int fld_i;

// TODO_MC begin
	unsigned long long int CurrFieldValue_dbl_num = 0;
	double 			CurrFieldValue_dbl		   = 0;
	unsigned char 	CurrFieldValue_dbl_a[8]	   = {0};
	long 	 int	CurrFieldValue_lngInt	   = 0;
	unsigned char 	CurrFieldValue_lngInt_a[4] = {0};
	unsigned int  	CurrFieldValue_u32  	   = 0;
	uint16_t        CurrFieldValue_u16         = 0;
	unsigned char   CurrFieldValue_a[2]        = {0};
// TODO_MC end

	memset ( out_wa , 0x00 , sizeof(uint16_t)*2048 );	         //_AM_
	
	//printf("size array out_wa:%d",(sizeof(uint16_t)*32));
	
	for ( fld_i=0 ; fld_i<trn->num_fields ; fld_i++ )
	{
		//----------------------------------------------------------    //_AM_
		CurrFieldValue_u16 = 0;
		memset(CurrFieldValue_a, 0x00, sizeof(CurrFieldValue_a));
		//----------------------------------------------------------
// TODO_MC begin
		switch(trn->FIELD[fld_i].selMilStd1553Coding)
		{
			case 1: // BNR Management  
				if(trn->FIELD[fld_i].data_type == type_double || trn->FIELD[fld_i].data_type == type_float)//type_double
				{
					// read field value from shared memory to array of unsigned char  
					switch( trn->FIELD[fld_i].shmem_size ){
						case 4: IfShMem_Read ( &CurrFieldValue_dbl_a[4] , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_dbl , &CurrFieldValue_dbl_a[4], 4 ); break;
						case 8: IfShMem_Read ( CurrFieldValue_dbl_a , trn->FIELD[fld_i].shmem_address + 1 , 8); memcpy ( &CurrFieldValue_dbl , CurrFieldValue_dbl_a, 8 ); break;
						default:   return -1;                                    
					}
				
					// CurrFieldValue_dbl contains the field value starting from right-most bit
					
					//then we add the offset
					CurrFieldValue_dbl += trn->FIELD[fld_i].offset;
					
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_dbl *= trn->FIELD[fld_i].scaling_factor;     

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_dbl < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_dbl > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					memcpy ( &CurrFieldValue_dbl_num ,&CurrFieldValue_dbl  , 8 );	 
					
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_dbl_num = CurrFieldValue_dbl_num >> trn->FIELD[fld_i].shmem_offset;
					
				  	// be sure to zeroize all other bits				                       1 .. 16
				    CurrFieldValue_dbl_num = CurrFieldValue_dbl_num & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------
	    
				    // shift value to its position in 1553 data word              0 ... 15
				    CurrFieldValue_dbl_num = (uint16_t)(CurrFieldValue_dbl_num << (trn->FIELD[fld_i].bit_start));
					
					memcpy(&CurrFieldValue_u16, &CurrFieldValue_dbl_num, 2);
				    //                       0 ... 31
				    out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
				else if(trn->FIELD[fld_i].data_type == type_int32 || trn->FIELD[fld_i].data_type == type_int16 ||trn->FIELD[fld_i].data_type == type_int8)
				{
					// read field value from shared memory to array of unsigned char
					switch( trn->FIELD[fld_i].shmem_size ){
						case 1: IfShMem_Read ( &CurrFieldValue_lngInt_a[3] , trn->FIELD[fld_i].shmem_address + 1 , 1); memcpy ( &CurrFieldValue_lngInt , &CurrFieldValue_lngInt_a[3], 1 ); break;
						case 2: IfShMem_Read ( &CurrFieldValue_lngInt_a[2] , trn->FIELD[fld_i].shmem_address + 1 , 2); memcpy ( &CurrFieldValue_lngInt , &CurrFieldValue_lngInt_a[2], 2 ); break;
						case 4: IfShMem_Read ( CurrFieldValue_lngInt_a , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_lngInt , CurrFieldValue_lngInt_a, 4 ); break;
						default:   return -1;                                    
					}
					
					//then we add the offset
					CurrFieldValue_lngInt += trn->FIELD[fld_i].offset;
					
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_lngInt *= trn->FIELD[fld_i].scaling_factor;     

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_lngInt < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_lngInt > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_lngInt = CurrFieldValue_lngInt >> (trn->FIELD[fld_i].shmem_offset * 8);
					
				  	// be sure to zeroize all other bits				                       1 .. 16
				    CurrFieldValue_lngInt = CurrFieldValue_lngInt & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------
	    
				    // shift value to its position in 1553 data word              0 ... 15
				    CurrFieldValue_lngInt = (uint16_t)(CurrFieldValue_lngInt << (trn->FIELD[fld_i].bit_start));
					
					memcpy(&CurrFieldValue_u16, &CurrFieldValue_lngInt, 2);
				    //                       0 ... 31
				    out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
				else if(trn->FIELD[fld_i].data_type == type_uint32 || trn->FIELD[fld_i].data_type == type_uint16 ||trn->FIELD[fld_i].data_type == type_uint8)
				{
					// read field value from shared memory to array of unsigned char
					switch( trn->FIELD[fld_i].shmem_size ){
						case 1: IfShMem_Read ( &CurrFieldValue_lngInt_a[3] , trn->FIELD[fld_i].shmem_address + 1 , 1); memcpy ( &CurrFieldValue_u32 , &CurrFieldValue_lngInt_a[3], 1 ); break;
						case 2: IfShMem_Read ( &CurrFieldValue_lngInt_a[2] , trn->FIELD[fld_i].shmem_address + 1 , 2); memcpy ( &CurrFieldValue_u32 , &CurrFieldValue_lngInt_a[2], 2 ); break;
						case 4: IfShMem_Read ( CurrFieldValue_lngInt_a , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_u32 , CurrFieldValue_lngInt_a, 4 ); break;
						default:   return -1;                                    
					}
					
					//then we add the offset
					CurrFieldValue_u32 += trn->FIELD[fld_i].offset;
					
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_u32 *= trn->FIELD[fld_i].scaling_factor;     

					//first we check if data is within range
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrFieldValue_u32 < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_u32 > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_u32 = CurrFieldValue_u32 >> (trn->FIELD[fld_i].shmem_offset * 8);
					
				  	// be sure to zeroize all other bits				                       1 .. 16
				    CurrFieldValue_u32 = CurrFieldValue_u32 & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------
	    
				    // shift value to its position in 1553 data word              0 ... 15
				    CurrFieldValue_u32 = (uint16_t)(CurrFieldValue_u32 << (trn->FIELD[fld_i].bit_start));
					
					memcpy(&CurrFieldValue_u16, &CurrFieldValue_u32, 2);
				    //                       0 ... 31
				    out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
			break;
			
			default:
// TODO_MC end
				// read field value from shared memory to array of unsigned char
				switch ( trn->FIELD[fld_i].shmem_size )    // use max 16 bits
				{
			    	case 1:    IfShMem_Read ( &(CurrFieldValue_a[1]) , 	   trn->FIELD[fld_i].shmem_address , 1 );   break;
			    	case 2:    IfShMem_Read ( &(CurrFieldValue_a[0]) , 	   trn->FIELD[fld_i].shmem_address , 2 );   break;
					default:   return -1;                                                                       	break;
			    }	    
				
				unsigned char temp = CurrFieldValue_a[0];
				CurrFieldValue_a[0] = CurrFieldValue_a[1];
				CurrFieldValue_a[1] = temp;
			    // from array of unsigned char to unsigned int:
			    // CurrFieldValue_u16 contains the field value starting from right-most bit
			    memcpy ( &CurrFieldValue_u16 , CurrFieldValue_a , 2 );	    
				
			  	// be sure to zeroize all other bits				                       1 .. 16
			    CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];

				// -----------------
				// | 15 14 ... 1 0 |
				// |   Data Word   |
				// -----------------
	    
			    // shift value to its position in 1553 data word              0 ... 15
			    CurrFieldValue_u16 = (uint16_t)(CurrFieldValue_u16 << (trn->FIELD[fld_i].bit_start));

			    //                       0 ... 31
			    out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;		
							
			break;
		}
	}	

	return 0;
}

		
		//----------------
		//   MESSAGE RX
		//----------------


/*****************************************************************************************/
/* IfMS1553Manager_ExtractRxData: extract data from the rx data word array and updates   */
/*                                fields values on shared memory                         */
/*****************************************************************************************/
int IfMS3910Manager_ExtractRxData ( tIfMS3910Transfer* trn , uint16_t in_wa[32] )
{
	int fld_i;

// TODO_MC begin
	uint16_t      CurrFieldValue_u16  				= 0;
	unsigned char CurrFieldValue_a[2] 				= {0};

	unsigned long long int	CurrNumValue = 0;
	unsigned int			CurrNum32 = 0;
	unsigned char			CurrNum32_a[4] = {0};
	int						CurrNumU32 = 0;
	unsigned char			CurrNumU32_a[4] = {0};
	double					CurrNumDbl = 0;
	unsigned char			CurrNumDbl_a[8] = {0};

	for ( fld_i=0 ; fld_i<trn->num_fields ; fld_i++ )
	{
// TODO_MC begin
		switch(trn->FIELD[fld_i].selMilStd1553Coding)
		{
			case 1:
			    //                                            0 ... 31
			    CurrFieldValue_u16 = in_wa[trn->FIELD[fld_i].data_word];		

				// -----------------
				// | 15 14 ... 1 0 |
				// |   Data Word   |
				// -----------------
				
			  	// be sure to zeroize all other bits				                       1 .. 16
			    CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];
				
				CurrNumValue = (CurrFieldValue_u16 << (trn->FIELD[fld_i].shmem_offset * 8)) | CurrNumValue;
				
				if (fld_i+1 < trn->num_fields && trn->FIELD[fld_i].shmem_address == trn->FIELD[fld_i+1].shmem_address) break;
				
				if (trn->FIELD[fld_i].data_type == type_double || trn->FIELD[fld_i].data_type == type_float){
					
					memcpy(&CurrNumDbl, &CurrNumValue, trn->FIELD[fld_i].shmem_size);
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNumDbl /= trn->FIELD[fld_i].scaling_factor;
					
					//then we add the offset
					CurrNumDbl -= trn->FIELD[fld_i].offset;
	    	
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrNumDbl < trn->FIELD[fld_i].minRangeValue || CurrNumDbl > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	// from unsigned int to array of unsigned char:
					switch (trn->FIELD[fld_i].shmem_size){
						case 4: memcpy(&CurrNumDbl_a[4], &CurrNumDbl, 4); IfShMem_Write( &CurrNumDbl_a[4], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 8: memcpy(CurrNumDbl_a, &CurrNumDbl, 8); IfShMem_Write( CurrNumDbl_a, trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default:   return -1;
					}
				}
				else if (trn->FIELD[fld_i].data_type == type_int32 || trn->FIELD[fld_i].data_type == type_int16 || trn->FIELD[fld_i].data_type == type_int8 ){
					
					memcpy(&CurrNum32, &CurrNumValue, trn->FIELD[fld_i].shmem_size);
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNum32 /= trn->FIELD[fld_i].scaling_factor;
					
					//then we add the offset
					CurrNum32 -= trn->FIELD[fld_i].offset;
	    	
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrNum32 < trn->FIELD[fld_i].minRangeValue || CurrNum32 > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	// from unsigned int to array of unsigned char:
					switch (trn->FIELD[fld_i].shmem_size){
						case 1: memcpy(&CurrNum32_a[3], &CurrNum32, 1); IfShMem_Write( &CurrNum32_a[3], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 2: memcpy(&CurrNum32_a[2], &CurrNum32, 2); IfShMem_Write( &CurrNum32_a[2], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 4: memcpy(CurrNum32_a, &CurrNum32, 4); IfShMem_Write( CurrNum32_a, trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default:   return -1;
					}
				}
				else if (trn->FIELD[fld_i].data_type == type_uint32 || trn->FIELD[fld_i].data_type == type_uint16 || trn->FIELD[fld_i].data_type == type_uint8 ){
					
					memcpy(&CurrNumU32, &CurrNumValue, trn->FIELD[fld_i].shmem_size);
					//then we multiply for the scaling factor
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNumU32 /= trn->FIELD[fld_i].scaling_factor;
					
					//then we add the offset
					CurrNumU32 -= trn->FIELD[fld_i].offset;
	    	
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
							(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
							(CurrNumU32 < trn->FIELD[fld_i].minRangeValue || CurrNumU32 > trn->FIELD[fld_i].maxRangeValue)){
						unsigned char	outofrange[5] = {0};
						int				address = 0;
						address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	switch (trn->FIELD[fld_i].shmem_size){
						case 1: memcpy(&CurrNumU32_a[3], &CurrNumU32, 1); IfShMem_Write( &CurrNumU32_a[3], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 2: memcpy(&CurrNumU32_a[2], &CurrNumU32, 2); IfShMem_Write( &CurrNumU32_a[2], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 4: memcpy(CurrNumU32_a, &CurrNumU32, 4); IfShMem_Write( CurrNumU32_a, trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default:   return -1;
					}
				}
				CurrNumValue = 0;
			break;
			
			default:
// TODO_MC end
			    //                                            0 ... 31
			    CurrFieldValue_u16 = in_wa[trn->FIELD[fld_i].data_word];		

				// -----------------
				// | 15 14 ... 1 0 |
				// |   Data Word   |
				// -----------------
	    
			  	// be sure to zeroize all other bits				                       1 .. 16
			    CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[trn->FIELD[fld_i].bit_len];
				
			    // from unsigned int to array of unsigned char:
			    // CurrFieldValue_u16 contains the field value starting from right-most bit
			    memcpy ( CurrFieldValue_a , &CurrFieldValue_u16 , 2 );
				
				unsigned char temp = CurrFieldValue_a[0];
				CurrFieldValue_a[0] = CurrFieldValue_a[1];
				CurrFieldValue_a[1] = temp;

				// write field value (array of unsigned char) into shared memory
				switch ( trn->FIELD[fld_i].shmem_size )    // use max 16 bits
				{
			    	case 1:    IfShMem_Write ( &(CurrFieldValue_a[1]) , trn->FIELD[fld_i].shmem_address , 1 , SM_SEND );   break;
			    	case 2:    IfShMem_Write ( &(CurrFieldValue_a[0]) , trn->FIELD[fld_i].shmem_address , 2 , SM_SEND );   break;
					default:   return -1;                                                                                  break;
			    }			
			break;
		}	    
	}	

	return 0;
}

		
		//-------------------
		//   IF MANAGEMENT
		//-------------------


/*********************************************************************************/
/* IfMS1553Manager_BCThread: IF_MIL_STD_1553 BC manager thread                   */
/*********************************************************************************/
static int CVICALLBACK IfMS3910Manager_BCThread (void *functionData)
{
	int           ch_i=0, trn_j=0, frm_j=0, i,fld_i;
	int           init_res = 0;
	int           res = MS1553_DRV_OK;
	int           MS1553_PerformedSomeOperations;
	
    // MIL-STD-1553 read/write management
	uint16_t      CurrDataWord[2048] 		 		= { 0 };
	uint16_t      CurrDataWordRx[2048] 	 		= { 0 };	
	uint16_t      CurrDataWordRxAppo[2048] 		= { 0 };
	uint16_t  	  size_of_CurrDataWord;
	uint16_t  	  size_of_CurrDataWordRx;
	uint16_t  	  size_of_CurrDataWordRxAppo;
	
	unsigned char ShMemFlagByte          		= 0;		// _AM_
	unsigned int  bc_i							= 0; 		// _AM_
	unsigned char CurrFieldValue_a[2] 			= {0};		// _AM_
	uint16_t      CurrFieldValue_u16  			= 0;		// _AM_
	
// TODO_MC begin
//#define EN_LOOPBACK_MILSTD_1553   			//_AM_	
#ifdef EN_LOOPBACK_MILSTD_1553	
	unsigned char 		CurrFieldValue_dbl_a[8]			={0,0,0,0,0,0,0,0 };
	uint16_t      		CurrFieldValue_u16  			=0;
	unsigned char 		CurrFieldValue_a[4] 			={0,0,0,0 };
	double 				CurrFieldValue_dbl				=0;
	unsigned int  		CurrFieldValue_u32  			=0;
	double 	  			_1553_op_weightingVector[20]	={ 0 };
	double 	  			_1553_op_weightingTable[20]		={ 0 }; 
	int 				j,k								=0;
    char			    CurrFieldValue_Ch				=0;
    char   				CurrFieldValue_Ch_a[1]			={0};
    short 	 int		CurrFieldValue_Int_16			=0;
    		 char 		CurrFieldValue_Int_16_a[2]		={0,0};
    	 	 int		CurrFieldValue_Int_32			=0;
    		 char 		CurrFieldValue_Int_32_a[4]		={0,0,0,0};   		 
#endif
// TODO_MC end
		                                                                          
	size_of_CurrDataWord 		= sizeof(CurrDataWord);
	size_of_CurrDataWordRx 		= sizeof(CurrDataWordRx);
	size_of_CurrDataWordRxAppo 	= sizeof(CurrDataWordRxAppo);
	
	//printf("size_of_CurrDataWord:%d\n",size_of_CurrDataWord);
	
	IfMS3910Manager_Thread_Running = 1;
  	
  	IfLogWrite ( "\nIF_MIL_STD_1553 BC manager thread started" );
  	
	// MIL-STD-1553 init operations
	init_res = IfMS3910Manager_BCInit();

	if ( init_res < 0 )
	{
		SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL );
		IfMS3910Manager_Thread_Exit = 1;
#ifdef THREAD_SA30_LLT	
		finish_1553_init = FALSE;	
#endif		
	}
	else
	{
		SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_OK   );
#ifdef THREAD_SA30_LLT	
		finish_1553_init = TRUE;	
#endif		
	}

// TODO_MC begin
#ifdef EN_LOOPBACK_MILSTD_1553

	// for each configured BC channel...
	for ( ch_i=0 ; ch_i<IfMS1553.Num1553Channels ; ch_i++ )
	{
		// for each transfer
		for ( trn_j=0 ; trn_j<IfMS1553.CH[ch_i].BC.num_transfers ; trn_j++ )
		{
			if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_BC_TO_RT )
			{
				// build the 32 data word array to be transmitted from values on shared memory
//                IfMS1553Manager_BuildTxDataWordArray ( &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
				for ( fld_i=0 ; fld_i<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields ; fld_i++ )
				{					
					IfShMem_Read ( &(CurrFieldValue_dbl_a[0]) , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].shmem_address , 8 ); 
					
					// CurrFieldValue_dbl contains the field value starting from right-most bit
			    	memcpy ( &CurrFieldValue_dbl , CurrFieldValue_dbl_a, 8 );
					for (j=0; j<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len-1; j=j+1)
					{
						_1553_op_weightingVector[j]=pow(2,-(j+1));
						_1553_op_weightingTable[j]=1*1*_1553_op_weightingVector[j];
					}			    	
					
					xToBNR(1																		,//loc_xml_selMilStd1553Coding
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_numberOfBits
					   	   0																		,//
					   	   1																		,//				   
						   1																		,//loc_xml_maxRangeValue
						   -1																		,//loc_xml_minRangeValue
						   0						 												,//loc_xml_fractionalLength
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start				,//loc_xml_bitStart
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_bitLength
						   1																		,//loc_xml_data_type
						   &_1553_op_weightingVector												,//
						   &_1553_op_weightingTable													,//
						   &CurrFieldValue_dbl														,//
						   &CurrFieldValue_u32			 	 										 //
						   );
					memcpy ( &CurrFieldValue_a ,&CurrFieldValue_u32  , 4 );						
					
					// from array of unsigned char to unsigned int:
					// CurrFieldValue_u16 contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_u16 , CurrFieldValue_a , 2 );

					// be sure to zeroize all other bits				                       1 .. 16
					CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------

					// shift value to its position in 1553 data word              0 ... 15
					CurrFieldValue_u16 = CurrFieldValue_u16 << (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start);

					//                       0 ... 31
					CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] = CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] | CurrFieldValue_u16;					
					// if data word array shall be updated...
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
#ifdef DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_Thread - TX (BC_TO_RT) DATA UPDATED (ch: %d)(trn: %d)\n" , ch_i , trn_j );
						for(i=0;i<5;i++)    //32   
						{
							printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS1553.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
#endif
						//update 1553 data word array for this label
//						MS1553_WriteData ( IfMS1553.CH[ch_i].BC.channelHandle      ,
//						                   &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) ,
//						                   CurrDataWord                            );

						// update last transmitted data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// a write operation has been performed during this cycle
						MS1553_PerformedSomeOperations = 1;	
					}			
				}
			}
			else if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_BC ) 
			{
				// read data word array of the current transfer
//				res = MS1553_ReadData ( IfMS1553.CH[ch_i].BC.channelHandle      ,
//				                        &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) ,
//				                        CurrDataWord                            );
				
				res=MS1553_DRV_OK;
				if ( res == MS1553_DRV_OK )
				{
					// if received data word array has changed...
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
#ifdef DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_Thread - RX (RT_TO_BC) DATA UPDATED (ch: %d)(trn: %d)\n" , ch_i , trn_j );
						for(i=0;i<20;i++)    //32   
						{
						   printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
#endif	
	                    IfMS3910Manager_ExtractRxData ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
				
						// update last transmitted data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// a read operation has been performed during this cycle
						MS1553_PerformedSomeOperations = 1;
					}
				}
				
				memset ( CurrDataWord , 0x00 , size_of_CurrDataWord );
				memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord, size_of_CurrDataWord); 			
			}
			else if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_RT ) 
			{
#define RT_TO_RT_2
#ifdef RT_TO_RT_2
				// build the 32 data word array to be transmitted from values on shared memory
//                IfMS1553Manager_BuildTxDataWordArray ( &(IfMS1553.CH[ch_i].BCTRANSFER[trn_j]) , CurrDataWord );
				for ( fld_i=0 ; fld_i<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields ; fld_i++ )
				{					
					IfShMem_Read ( CurrFieldValue_Ch_a , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].shmem_address , sizeof(char) ); 					
					
			    	memcpy ( &CurrFieldValue_Ch , &CurrFieldValue_Ch_a, sizeof(char) );
			    	
			    	CurrFieldValue_dbl=(double) CurrFieldValue_Ch ;	
			    	
					for (j=0; j<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len-1; j=j+1)
					{
						_1553_op_weightingVector[j]=pow(2,-(j+1));
						_1553_op_weightingTable[j]=64*1*_1553_op_weightingVector[j];
					}	
					
					xToBNR(1																		,//loc_xml_selMilStd1553Coding
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_numberOfBits
					   	   0																		,//
					   	   1																		,//				   
						   64																	,//loc_xml_maxRangeValue
						   -64																	,//loc_xml_minRangeValue
						   0						 												,//loc_xml_fractionalLength
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start				,//loc_xml_bitStart
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_bitLength
						   2																		,//loc_xml_data_type
						   &_1553_op_weightingVector												,//
						   &_1553_op_weightingTable													,//
						   &CurrFieldValue_dbl														,//
						   &CurrFieldValue_u32			 	 										 //
						   );
					memcpy ( &CurrFieldValue_Ch_a ,&CurrFieldValue_u32  , sizeof(char) );					
					
					// from array of unsigned char to unsigned int:
					// CurrFieldValue_u16 contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_u16 , CurrFieldValue_Ch_a , sizeof(char) );

					// be sure to zeroize all other bits				                       1 .. 16
					CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------

					// shift value to its position in 1553 data word              0 ... 15
					CurrFieldValue_u16 = CurrFieldValue_u16 << (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start);

					//                       0 ... 31
					CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] = CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] | CurrFieldValue_u16;					
					// if data word array shall be updated...
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
#ifdef DEBUG_PRINTF_ON 	
						printf("IfMS1553Manager_Thread - TX (RT_TO_RT) DATA UPDATED (ch: %d)(trn: %d)\n" , ch_i , trn_j );
						for(i=0;i<20;i++)    //32   
						{
							printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
#endif
						//update 1553 data word array for this label
//						MS1553_WriteData ( IfMS1553.CH[ch_i].BC.channelHandle      ,
//						                   &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) ,
//						                   CurrDataWord                            );

						// update last transmitted data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// a write operation has been performed during this cycle
						MS1553_PerformedSomeOperations = 1;	
					}			
				}
#else				
#ifdef RT_TO_RT_3
				// build the 32 data word array to be transmitted from values on shared memory
//                IfMS1553Manager_BuildTxDataWordArray ( &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
				for ( fld_i=0 ; fld_i<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields ; fld_i++ )
				{					
					IfShMem_Read ( CurrFieldValue_Int_16_a , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].shmem_address , sizeof(short int) ); 					
					
			    	memcpy ( &CurrFieldValue_Int_16 , &CurrFieldValue_Int_16_a, sizeof(short int) );
			    	
			    	CurrFieldValue_dbl=(double) CurrFieldValue_Int_16 ;	
			    	
					for (j=0; j<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len-1; j=j+1)
					{
						_1553_op_weightingVector[j]=pow(2,-(j+1));
						_1553_op_weightingTable[j]=1*32768*_1553_op_weightingVector[j];
					}			
    	
					xToBNR(1																		,//loc_xml_selMilStd1553Coding
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_numberOfBits
					   	   0																		,//
					   	   1																		,//				   
						   32768																		,//loc_xml_maxRangeValue
						   -32768																		,//loc_xml_minRangeValue
						   0						 												,//loc_xml_fractionalLength
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start				,//loc_xml_bitStart
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_bitLength
						   3																		,//loc_xml_data_type
						   &_1553_op_weightingVector												,//
						   &_1553_op_weightingTable													,//
						   &CurrFieldValue_dbl														,//
						   &CurrFieldValue_u32			 	 										 //
						   );
					memcpy ( &CurrFieldValue_Int_16_a ,&CurrFieldValue_u32  , sizeof(short int) );	   					
					
					// from array of unsigned char to unsigned int:
					// CurrFieldValue_u16 contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_u16 , CurrFieldValue_Int_16_a , sizeof(short int) );

					// be sure to zeroize all other bits				                       1 .. 16
					CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------

					// shift value to its position in 1553 data word              0 ... 15
					CurrFieldValue_u16 = CurrFieldValue_u16 << (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start);

					//                       0 ... 31
					CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] = CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] | CurrFieldValue_u16;					
					// if data word array shall be updated...
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
#ifdef DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_Thread - TX (RT_TO_RT) DATA UPDATED (bc_ch: %d)(trn: %d)\n" , bc_i , trn_j );
						for(i=0;i<20;i++)    //32   
						{
							printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
#endif

						//update 1553 data word array for this label
//						MS1553_WriteData ( IfMS1553.CH[ch_i].BC.channelHandle      ,
//						                   &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) ,
//						                   CurrDataWord                            );

						// update last transmitted data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// a write operation has been performed during this cycle
						MS1553_PerformedSomeOperations = 1;	
					}			
				}
#else
#ifdef RT_TO_RT_4
				// build the 32 data word array to be transmitted from values on shared memory
//                IfMS1553Manager_BuildTxDataWordArray ( &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
				for ( fld_i=0 ; fld_i<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields ; fld_i++ )
				{					
					IfShMem_Read ( CurrFieldValue_Int_32_a , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].shmem_address , sizeof(short) ); 
										
			    	memcpy ( &CurrFieldValue_Int_32 , &CurrFieldValue_Int_32_a, sizeof(short) );
			    	
			    	//CurrFieldValue_Int_32=CurrFieldValue_Int_32 >> 16;
			    	
			    	CurrFieldValue_dbl=(double) CurrFieldValue_Int_32 ;	
			    	
					for (j=0; j<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len-1; j=j+1)
					{
						_1553_op_weightingVector[j]=pow(2,-(j+1));
						_1553_op_weightingTable[j]=32768*1*_1553_op_weightingVector[j];
					}			    	
					
					xToBNR(1																		,//loc_xml_selMilStd1553Coding
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_numberOfBits
					   	   0																		,//
					   	   1																		,//				   
						   32768																		,//loc_xml_maxRangeValue
						   -32768																		,//loc_xml_minRangeValue
						   0						 												,//loc_xml_fractionalLength
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start				,//loc_xml_bitStart
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len				,//loc_xml_bitLength
						   4																		,//loc_xml_data_type
						   &_1553_op_weightingVector												,//
						   &_1553_op_weightingTable													,//
						   &CurrFieldValue_dbl														,//
						   &CurrFieldValue_u32			 	 										 //
						   );
					
					memcpy ( &CurrFieldValue_Int_16_a ,&CurrFieldValue_u32  , sizeof(short int) );	   

					// from array of unsigned char to unsigned int:
					// CurrFieldValue_u16 contains the field value starting from right-most bit
					memcpy ( &CurrFieldValue_u16 , CurrFieldValue_Int_16_a , sizeof(short int) );

					// be sure to zeroize all other bits				                       1 .. 16
					CurrFieldValue_u16 = CurrFieldValue_u16 & BitLenWordMask3910[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len];

					// -----------------
					// | 15 14 ... 1 0 |
					// |   Data Word   |
					// -----------------

					// shift value to its position in 1553 data word              0 ... 15
					CurrFieldValue_u16 = CurrFieldValue_u16 << (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start);

					//                       0 ... 31
					CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] = CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] | CurrFieldValue_u16;					
					// if data word array shall be updated...
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
#ifdef DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_Thread - TX (RT_TO_RT) DATA UPDATED (bc_ch: %d)(trn: %d)\n" , bc_i , trn_j );
						for(i=0;i<20;i++)    //32   
						{
							printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
#endif

						//update 1553 data word array for this label
//						MS1553_WriteData ( IfMS1553.CH[ch_i].BC.channelHandle      ,
//						                   &(IfMS1553.CH[ch_i].BC.TRANSFER[trn_j]) ,
//						                   CurrDataWord                            );

						// update last transmitted data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// a write operation has been performed during this cycle
						MS1553_PerformedSomeOperations = 1;	
					}			
				}
#else
#endif
#endif
#endif
			}
			else
			{
				//nothing to do
			}
		}
	}

#else
// TODO_MC end	
	
	for ( trn_j=0 ; trn_j<IfMS3910.CH && trn_j<IfMS3910.CH[ch_i].BC.num_transfers ; trn_j++ )
	{
		
#ifdef THREAD_SA30_LLT
		if (bc2rt_trn_continuosly != NULL)
		{
			if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc == bc2rt_trn_continuosly->tx_rt_sa_mc )
			{ 
				//skip subaddress continuous
				continue;
			}
		}
#endif			
	
		for (int i=0 ; i<32 ; i++)
		{
			IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] = 0;
		}
	}

  	while ( IfMS3910Manager_Thread_Exit == 0)
  	{  		
 		// default: no operation performed during this cycle
  		MS1553_PerformedSomeOperations = 0;  					
		
  		//--------------------------------
  		// MIL-STD-1553 OUTPUT MANAGEMENT
  		//--------------------------------	
  		
  		// for each configured BC channel...
		for ( ch_i=0 ; ch_i<IfMS3910.Num1553Channels; ch_i++ )									// _AM_
		{	

			if( IfMS3910.CH[ch_i].ch_is_rt)	//skip if channel is rt
				continue ;		
			// for each BC_TO_RT transfer (to be noted that also acyclic frames are involved!!!)
			for ( trn_j=0 ; trn_j<IfMS3910.CH[ch_i].BC.num_transfers ; trn_j++ )
			{
				if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_BC_TO_RT )
				{				
					
#ifdef THREAD_SA30_LLT
					if (bc2rt_trn_continuosly != NULL)
					{
						if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc == bc2rt_trn_continuosly->tx_rt_sa_mc )
						{ 
							//skip subaddress continuous
							continue;
						}
					}
#endif					
					
					// read corresponding tx flag value
					IfShMem_Read ( &ShMemFlagByte , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].shmem_flag_addr , 1 );
					if ( ShMemFlagByte == 1 )
					{					
						// build the 32 data word array to be transmitted from values on shared memory
		                IfMS3910Manager_BuildTxDataWordArray ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
			
						// if data word array shall be updated...
						if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc*sizeof(uint16_t) ) )
						{
							sprintf(m3910_log_buffer, "If1553Manager_Thread - TX (BC_TO_RT) DATA UPDATED (bc_ch: %d)(trn: %d) (rx_rt_addres:%d) (rx_rt_sa:%d), word %X\n" , bc_i , trn_j, 
									   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_address, 
									   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_sa_mc,
									   CurrDataWord[0]
								  );
							IfLogWrite(m3910_log_buffer);
							
							//update 1553 data word array for this label
							res = MS3910_WriteData ( IfMS3910.CH[ch_i].BC.channelHandle      ,
							                         &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) ,
							                         CurrDataWord                            ,
												     IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].headerId );
						
							// update last transmitted data word array							
							memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc*sizeof(uint16_t) );  

							// a write operation has been performed during this cycle
							MS1553_PerformedSomeOperations = 1;														
						}
						// reset flag
		  				IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].shmem_flag_addr , 1 , SM_SEND );
					}
				}
			}
			
	//--------------------------------------------------------------------------------------------
	// 		_AM_ la gestione dei acyclic frame è stata messa fuori dal ciclo della gestione dei messaggi ciclici
	//
	//		// for each configured acyclic frame...
	//		for ( frm_j=0 ; frm_j<IfMS1553.CH[ch_i].BC.num_acyclic_frames ; frm_j++ )
	//		{
	//			// read corresponding tx flag value
	//			IfShMem_Read ( &ShMemFlagByte , IfMS1553.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 );
	//
	//			if ( ShMemFlagByte == 1 )
	//			{
	//				// force acyclic frame transmission
	//		        MS1553_SendAcyclicFrame ( IfMS1553.CH[ch_i].BC.channelHandle                 ,
	//		                                  IfMS1553.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].frame_id );
	//				
	//				// reset flag
	//	  			IfShMem_Write ( &BYTE_ZERO , IfMS1553.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 , SM_SEND );
	//			
	//				// a write operation has been performed during this cycle
	//				MS1553_PerformedSomeOperations = 1;
	//				printf("IfMS1553Manager_Thread - ACYCLIC FRAME %d TRANSMITTED\n", frm_j );
	//			}
	//		}
	//--------------------------------------------------------------------------------------------------
		}
		for ( ch_i=0 ; ch_i<IfMS3910.Num1553Channels; ch_i++ )									// _AM_
		{	
			if( IfMS3910.CH[ch_i].ch_is_rt)	//skip if channel is rt
				continue ;
			// for each configured acyclic frame...
			for ( frm_j=0 ; frm_j<IfMS3910.CH[ch_i].BC.num_acyclic_frames ; frm_j++ )
			{
				// read corresponding tx flag value
				IfShMem_Read ( &ShMemFlagByte , IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 );
				if ( ShMemFlagByte == 1 )
				{
					// force acyclic frame transmission
			        MS3910_SendAcyclicFrame ( IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j] , IfMS3910.CH[ch_i], frm_j );
					
					// reset flag
	  				IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 , SM_SEND );
				
					// a write operation has been performed during this cycle
					MS1553_PerformedSomeOperations = 1;
	
					sprintf( m3910_log_buffer, "If1553Manager_Thread - ACYCLIC FRAME %d TRANSMITTED\n", frm_j );
					IfLogWrite( m3910_log_buffer );
				}
			}
		}
		
 		//-------------------------------
  		// MIL-STD-1553 INPUT MANAGEMENT
  		//-------------------------------	
 			
  		//for each configured BC channel...		
		for ( ch_i=0 ; ch_i<IfMS3910.Num1553Channels; ch_i++ )									// _AM_
		{	
			if( IfMS3910.CH[ch_i].ch_is_rt)	//skip if channel is rt
				continue ;				
			// for each transfer
			for ( trn_j=0 ; trn_j<IfMS3910.CH[ch_i].BC.num_transfers ; trn_j++ )
			{				
				if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_BC )
				{				
					
#ifdef THREAD_SA30_LLT
					if ( (bc2rt_trn_continuosly != NULL) && (rt2bc_trn_continuosly != NULL) )
					{
						if (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_sa_mc == rt2bc_trn_continuosly->rx_rt_sa_mc)
						{ 
							//skip subaddress continuous
							continue;
						}
					}
#endif							
					
					// reset variables for input management
					memset ( CurrDataWordRx     , 0x00 , size_of_CurrDataWordRx     );
					memset ( CurrDataWordRxAppo , 0x00 , size_of_CurrDataWordRxAppo );
			
					// read data word array of the current transfer				
					res = MS3910_ReadData ( IfMS3910.CH[ch_i].BC.channelHandle      ,
					                        &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) ,
					                        CurrDataWordRx                          ,
										    IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].headerId );		
					if ( res >= 0 )
					{					
						// if received data word array has changed...						
						if ( memcmp ( CurrDataWordRx , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc*sizeof(uint16_t) ) )
						{
							sprintf(m3910_log_buffer, "If1553Manager_Thread - RX (RT_TO_BC) DATA UPDATED (bc_ch:%d) (trn:%d) (tx_rt_addres:%d) (tx_rt_sa:%d) Word %X\n" , bc_i , trn_j, 
								   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_address, 
								   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc,
								   CurrDataWordRx[0]
								  );
							
							IfLogWrite( m3910_log_buffer );
							// get fields data and update shared memory
                            IfMS3910Manager_ExtractRxData ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWordRx );
					
							// update last transmitted data word array
							memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWordRx , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc*sizeof(uint16_t) );
					
							// a read operation has been performed during this cycle
							MS1553_PerformedSomeOperations = 1;
						}
					}					
				}
			}		
		}	
		
 		//------------------------------------
  		// MIL-STD-1553 BUS MONITOR MANAGEMENT
  		//------------------------------------
			
		// perform a sleep only if during the cycle no read/write operation has been performed
		if ( MS1553_PerformedSomeOperations == 0 )
		{
			Delay(0.2);				//ex 0.5 _AM_
		}  	
  	}  
  	
	// MIL-STD-1553 close operations
	IfMS3910Manager_BCClose();  	
  	
  	IfMS3910Manager_Thread_Running = 0;

  	IfLogWrite ( "IF_MIL_STD_1553 BC manager thread terminated" );
	
  	SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_OFF );
#endif

	return 0;	
}





#ifdef THREAD_SA30_LLT

/*********************************************************************************/
/* IfMS1553Manager_SA30LLT_Thread: IF_MIL_STD_1553 manager SA 30 LLT thread      */
/*********************************************************************************/
static int CVICALLBACK IfMS3910Manager_SA30LLT_Thread (void *functionData)
{	
	int 				MS1553_SA30LLT_PerformedSomeOperations 	= 0;	
	unsigned char 		ShMemFlagByte          					= 0;
	int 				i										= 0;
	int          		res 									= MS1553_DRV_OK;
	unsigned char 		CurrFieldValue_a[2] 					= {0};		
	uint16_t      		CurrFieldValue_u16  					= 0;	
	
   // MIL-STD-1553 read/write management
	uint16_t      CurrDataWord[121] 		 		= { 0 };
	uint16_t      CurrDataWordRx[121] 	 		= { 0 };	
	uint16_t      CurrDataWordRxAppo[121] 		= { 0 };
	uint16_t  	  size_of_CurrDataWord;
	uint16_t  	  size_of_CurrDataWordRx;
	uint16_t  	  size_of_CurrDataWordRxAppo;
	int ch_i									= 0;
	
	int				ProgTX						= 0;
	int				ProgRx 						= 0;

#if 0
	//-------------------------------------------------------------------------------
	int a = 2;		//2= IfMS1553Manager_SA30LLT_Thread		//_AM_ TEST da levare TODO
	M1553Handle b;											//_AM_ TEST da levare
	b.value = (void*)&a;									//_AM_ TEST da levare
	IfMS1553.CH[ch_i].BC.channelHandle = b;					//_AM_ TEST da levare
	//-------------------------------------------------------------------------------	
#endif 
	
	size_of_CurrDataWord 		= sizeof(CurrDataWord);
	size_of_CurrDataWordRx 		= sizeof(CurrDataWordRx);
	size_of_CurrDataWordRxAppo 	= sizeof(CurrDataWordRxAppo);
	
	//wait the init 1553 is finish	
	while (!finish_1553_init)
	{
		Delay(0.2);
	}
	
	IfMS3910Manager_SA30LLT_Thread_Running = 1;  	
  	IfLogWrite ( "IF_MIL_STD_1553 manager sa 30 LLT thread started" );	
	
	sprintf  ( cText , "%09d" , ProgTX );
	SetCtrlAttribute ( mainHandle , PNL_MAIN_TEXT_TX_LLT , ATTR_CTRL_VAL , cText );
	sprintf  ( cText , "%09d" , ProgRx );
	SetCtrlAttribute ( mainHandle , PNL_MAIN_TEXT_RX_LLT , ATTR_CTRL_VAL , cText );	
	
	if (bc2rt_trn_continuosly != NULL)
	{
		for(i=0 ; i<bc2rt_trn_continuosly->num_fields ; i++)    //32   
		{
			bc2rt_trn_continuosly->LastDataWord[i] = 0x00;
		}
	}
	
	
  	while ( IfMS3910Manager_SA30LLT_Thread_Exit == 0 )
  	{
 		// default: no operation performed during this cycle
  		MS1553_SA30LLT_PerformedSomeOperations = 0;		
		
		if (bc2rt_trn_continuosly != NULL)
		{				
	 		//--------------------------------
	  		// MIL-STD-1553 OUTPUT MANAGEMENT
	  		//--------------------------------		
			
			// read corresponding tx flag value
			IfShMem_Read ( &ShMemFlagByte , bc2rt_trn_continuosly->shmem_flag_addr , 1 );
			if ( ShMemFlagByte == 1 )
			{					
				// build the 32 data word array to be transmitted from values on shared memory
                IfMS1553Manager_BuildTxDataWordArray ( bc2rt_trn_continuosly , CurrDataWord );
	
				// if data word array shall be updated...
				if ( memcmp ( CurrDataWord , bc2rt_trn_continuosly->LastDataWord , bc2rt_trn_continuosly->num_fields*sizeof(uint16_t) ) )
				{
#ifdef _DEBUG_PRINTF_ON 								
					printf("IfMS1553Manager_SA30LLT_Thread - TX (BC_TO_RT) DATA UPDATED (bc_ch: %d)(trn: %d) (tx_rt_addres:%d) (tx_rt_sa:%d) (transfer_id_A:%d) (transfer_id_B:%d) (BCMsgs[%d]:%d)\n" , 
						       0 , 
							   bc2rt_trn_idx, 
							   bc2rt_trn_continuosly->tx_rt_address, 
							   bc2rt_trn_continuosly->tx_rt_sa_mc,  
						   	   bc2rt_trn_continuosly->transfer_id_A,
						       bc2rt_trn_continuosly->transfer_id_B, 
						       bc2rt_trn_idx, BCMsgs[bc2rt_trn_idx] 
						  );
#if 0							
					printf("TX* LastDataWord   ---> CurrDataWord\n");
					for(i=0 ; i<bc2rt_trn_continuosly->num_fields ; i++)    //32   
					{
						printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , bc2rt_trn_continuosly->LastDataWord[i] , CurrDataWord[i] );
					}
#endif
#endif
					//update 1553 data word array for this label
					res = MS3910_WriteData ( IfMS3910.CH[ch_i].BC.channelHandle ,
					                         bc2rt_trn_continuosly              ,
					                         CurrDataWord                        );
					
					ProgTX++;
					sprintf  ( cText , "%09d" , ProgTX );
					SetCtrlAttribute ( mainHandle , PNL_MAIN_TEXT_TX_LLT , ATTR_CTRL_VAL , cText );					
				
					// update last transmitted data word array							
					memcpy ( bc2rt_trn_continuosly->LastDataWord , CurrDataWord , bc2rt_trn_continuosly->num_fields*sizeof(uint16_t) );  

					// a write operation has been performed during this cycle
					MS1553_SA30LLT_PerformedSomeOperations = 1;														
				}
				// reset flag
  				IfShMem_Write ( &BYTE_ZERO , bc2rt_trn_continuosly->shmem_flag_addr , 1 , SM_SEND );
			}
			
	 		//-------------------------------
	  		// MIL-STD-1553 INPUT MANAGEMENT
	  		//-------------------------------		
			
			if ( rt2bc_trn_continuosly != NULL)
			{
				// reset variables for input management
				memset ( CurrDataWordRx     , 0x00 , size_of_CurrDataWordRx     );
				memset ( CurrDataWordRxAppo , 0x00 , size_of_CurrDataWordRxAppo );

				// read data word array of the current transfer
				res = MS3910_ReadData ( IfMS3910.CH[ch_i].BC.channelHandle ,
				                        rt2bc_trn_continuosly              ,
				                        CurrDataWordRx                      );			

				if ( res == MS1553_DRV_OK )
				{					
					// if received data word array has changed...						
					if ( memcmp ( CurrDataWordRx , rt2bc_trn_continuosly->LastDataWord , rt2bc_trn_continuosly->num_fields*sizeof(uint16_t) ) )
					{
						
					ProgRx++;
					sprintf  ( cText , "%09d" , ProgRx );
					SetCtrlAttribute ( mainHandle , PNL_MAIN_TEXT_RX_LLT , ATTR_CTRL_VAL , cText );		
					
#ifdef _DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_SA30LLT_Thread - RX (RT_TO_BC) DATA UPDATED (bc_ch:%d) (trn:%d) (rx_rt_addres:%d) (rx_rt_sa:%d) (transfer_id_A:%d) (transfer_id_B:%d) (BCMsgs[%d]:%d)\n" , 
							   0 , 
							   rt2bc_trn_idx, 
							   rt2bc_trn_continuosly->rx_rt_address, 
							   rt2bc_trn_continuosly->rx_rt_sa_mc,  
							   rt2bc_trn_continuosly->transfer_id_A,
							   rt2bc_trn_continuosly->transfer_id_B, 
							   rt2bc_trn_idx, BCMsgs[rt2bc_trn_idx]
							  );

#if 0							
						printf("RX* LastDataWord <--- CurrDataWordRx\n");							
						for(i=0 ; i<rt2bc_trn_continuosly->num_fields ; i++)    //32  
						{
							printf("    word%02d: 0x%04X <--- 0x%04X\n" , i , rt2bc_trn_continuosly->LastDataWord[i] , CurrDataWordRx[i] );
						}
#endif
#endif

						// incremento di 1 di ogni word ricevuta e la metto nella shmem del messaggio di Tx
						for (int k=0 ; k<rt2bc_trn_continuosly->num_fields ; k++)
						{
							CurrFieldValue_u16  = 0;
							CurrFieldValue_u16 = CurrDataWordRx[k]+1;
							memcpy ( CurrFieldValue_a , &CurrFieldValue_u16 , 2 );
							IfShMem_Write ( &(CurrFieldValue_a[0]) , bc2rt_trn_continuosly->FIELD[k].shmem_address , 2 , SM_SEND );
						}

						// set flag for send continuosly
						IfShMem_Write ( &BYTE_ONE , bc2rt_trn_continuosly->shmem_flag_addr , 1 , SM_SEND );
						
						// get fields data and update shared memory
		                IfMS3910Manager_ExtractRxData ( rt2bc_trn_continuosly , CurrDataWordRx );
				
						// update last transmitted data word array
						memcpy ( rt2bc_trn_continuosly->LastDataWord , CurrDataWordRx , rt2bc_trn_continuosly->num_fields*sizeof(uint16_t) );
				
						// a read operation has been performed during this cycle
						MS1553_SA30LLT_PerformedSomeOperations = 1;
					}
				}
			}		
		}
	
		// perform a sleep only if during the cycle no read/write operation has been performed
		if ( MS1553_SA30LLT_PerformedSomeOperations == 0 )
		{
			Delay(0.03);				
		}  	 
	}	
	
	IfMS3910Manager_SA30LLT_Thread_Running = 0;

  	IfLogWrite ( "IF_MIL_STD_1553 manager sa 30 LLT thread terminated" );
	
	return 0;
}

#endif



static int CVICALLBACK IfMS3910Manager_RTThread (void *functionData)
{
	int           init_res;
	int           res = MS1553_DRV_OK;
	int			  operation_performed;
	
    unsigned short wBuffer[2048] = { 0 };
    unsigned short CurrDataWord[2048] = { 0 };
    static unsigned short wPrevBuffer[2048] = { 0 };
	unsigned char ShMemFlagByte          		= 0;		// _AM_
	
	IfMS3910Manager_Thread_Running = 1;
  	
  	IfLogWrite ( "\nIF_MIL_STD_1553 RT manager thread started" );
  	
	// MIL-STD-1553 init operations
	init_res = IfMS3910Manager_RTInit();
	
	if ( init_res < 0 )
	{
		SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL );
		IfMS3910Manager_Thread_Exit = 1;
#ifdef THREAD_SA30_LLT	
		finish_1553_init = FALSE;	
#endif		
	}
	else
	{
		SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_OK   );
#ifdef THREAD_SA30_LLT	
		finish_1553_init = TRUE;	
#endif		
	}
	
	while ( IfMS3910Manager_Thread_Exit == 0 ){
		
		operation_performed = 0;
		for (int ch_id = 0; ch_id < IfMS3910.Num1553Channels; ch_id++){
				
			if (!IfMS3910.CH[ch_id].ch_is_rt)
				continue ;
			
			for (int tr_id = 0; tr_id < IfMS3910.CH[ch_id].RT.num_transfers; tr_id++){
				
				if(IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].transfer_type == C_TRANSFERTYPE_BC_TO_RT){
				
					res = read3910TrDataBlock( &IfMS3910.CH[ch_id].RT.TRANSFER[tr_id] , wBuffer, IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].headerId );
				
					if (memcmp(IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].LastDataWord, wBuffer, IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].wc_mc*sizeof(uint16_t)) == 0)
	    				continue ;												//Word hasn't changed
					
					IfMS3910Manager_ExtractRxData( &IfMS3910.CH[ch_id].RT.TRANSFER[tr_id], wBuffer );
				
					sprintf(m3910_log_buffer, "If1553Manager_Thread - Received new message on address %d, subaddress %d\n", IfMS3910.CH[ch_id].RT.rt_address, IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].rt_subaddress);
					IfLogWrite(m3910_log_buffer);
				
					operation_performed = 1;
				
					memcpy(IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].LastDataWord, wBuffer, IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].wc_mc*sizeof(uint16_t));
				}
				else{
				
					IfShMem_Read ( &ShMemFlagByte , IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].shmem_flag_addr , 1 );
					if ( ShMemFlagByte == 1 )
					{					
						// build the 32 data word array to be transmitted from values on shared memory
		                IfMS3910Manager_BuildTxDataWordArray ( &(IfMS3910.CH[ch_id].RT.TRANSFER[tr_id]) , CurrDataWord );
			
						// if data word array shall be updated...
						if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].LastDataWord , IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].wc_mc*sizeof(uint16_t) ) )
						{
							
							sprintf(m3910_log_buffer, "If1553Manager_RTThread - TX (rt_to_bc) DATA UPDATED (rt_ch: %d)(trn: %d) (tx_rt_addres:%d) (tx_rt_sa:%d), word %X\n" , ch_id , tr_id, 
									   IfMS3910.CH[ch_id].RT.rt_address, 
									   IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].rt_subaddress,  
									   CurrDataWord[0]
							);
							
							IfLogWrite(m3910_log_buffer);
							//update 1553 data word array for this label
							res = write3910DataBlock ( &IfMS3910.CH[ch_id].RT.TRANSFER[tr_id] , CurrDataWord, IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].headerId );
						
							// update last transmitted data word array	
							if (!res)
								memcpy ( IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].LastDataWord , CurrDataWord , IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].wc_mc*sizeof(uint16_t) );  

							// a write operation has been performed during this cycle
							operation_performed = 1;														
						}
						// reset flag
		  				IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_id].RT.TRANSFER[tr_id].shmem_flag_addr , 1 , SM_SEND );
					}
				}
			}
		}
		if (operation_performed == 0)
			Delay(0.2);
	}	   

	
	IfMS3910Manager_RTClose();
	
	IfMS3910Manager_Thread_Running = 0;

  	IfLogWrite ( "IF_MIL_STD_1553 RT manager thread terminated" );
	
  	SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_OFF );
	
	return (0);
}





/*********************************************************************************/
/* IfMS1553Manager_Start: start management of IF_MIL_STD_1553 interface          */
/*********************************************************************************/
int IfMS3910Manager_Start ( void )
{	
	int	binary_state = 0, speed_state = 0;
	// only if not already started...
	if ( IfMS3910Manager_Thread_Running == 0 )
	{		
		// ...reset thread variables...
		IfMS3910Manager_Thread_Id   = 0;
		IfMS3910Manager_Thread_Exit = 0;
		
		
#ifdef THREAD_SA30_LLT				
		int           		ch_i 			= 0;
		int     			trn_j 			= 0;	
		unsigned int  		bc_i			= 0;
		unsigned char 		ShMemFlagByte  	= 0;
		unsigned char CurrFieldValue_a[2] 	= {0};		
		uint16_t      CurrFieldValue_u16  	= 0;	
		
		//search if there is a trasfer defined as continuos
		// for each configured BC channel...
		for ( bc_i=0 ; bc_i<NUM_BC ; bc_i++ )									
		{			
			// for each BC_TO_RT transfer (to be noted that also acyclic frames are involved!!!)
			for ( trn_j=0 ; trn_j<IfMS1553.CH[ch_i].BC.num_transfers ; trn_j++ )
			{				
				if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_BC_TO_RT )
				{				
					if (bc2rt_trn_continuosly == NULL)
					{
						if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc == SubAddressContinuous )
						{			
							// save the pointer of BC2RT transfert (subaddress 30)
							bc2rt_trn_continuosly = &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]);
							bc2rt_trn_idx = trn_j;
	
							// inizializze shmem of field with start value
							for (uint16_t k=0 ; k<IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields ; k++)
							{
								CurrFieldValue_u16  = k+1;
								memcpy ( CurrFieldValue_a , &CurrFieldValue_u16 , 2 );										
								IfShMem_Write ( &(CurrFieldValue_a[0]) , bc2rt_trn_continuosly->FIELD[k].shmem_address , 2 , SM_SEND );
							}
							
							// set flag for send first time
  							IfShMem_Write ( &BYTE_ONE , bc2rt_trn_continuosly->shmem_flag_addr , 1 , SM_SEND );							
						}
						else
						{						
							;   //nothing, search next transfer
						}						
					}			
					//else
					//{	
					//}
				}
				else
				{
					if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_BC )
					{
						if (rt2bc_trn_continuosly == NULL)
						{
							if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_sa_mc == SubAddressContinuous )
							{
								rt2bc_trn_continuosly = &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]);
								rt2bc_trn_idx = trn_j;
							}
							else
							{						
								;   //nothing, search next transfer
							}	
						}
						//else
						//{
						//}
					}
					else
					{
						; // error
					}
				}
			}
		}		

		finish_1553_init = FALSE;			
#endif		
		
		// enable monitor menu
		//SetMenuBarAttribute ( menuHandle , MENU_VIEW_MS1553 , ATTR_DIMMED , 0 );		
		GetCtrlVal( mainHandle, PNL_MAIN_MIL_1553_MODE, &binary_state );
		
		setSpeed(speed_state);
		
		if (binary_state == MIL3910_BC_MODE){
		// ...and start IF_MIL_STD_1553 manager thread
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
		                                   	   IfMS3910Manager_BCThread            ,
		                               	       NULL , THREAD_PRIORITY_IDLE         ,
		                               	       NULL , EVENT_TP_THREAD_FUNCTION_END ,
		                               	       NULL , CmtGetCurrentThreadID()      ,
		                                       &IfMS3910Manager_Thread_Id           );
		}
		else{
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
		   	                               	   IfMS3910Manager_RTThread            ,
		   	                            	   NULL , THREAD_PRIORITY_IDLE         ,
		   	                            	   NULL , EVENT_TP_THREAD_FUNCTION_END ,
		   	                            	   NULL , CmtGetCurrentThreadID()      ,
		   	                                   &IfMS3910Manager_Thread_Id           );
		}
		
		
#ifdef THREAD_SA30_LLT
		// only if not already started...
		if ( IfMS3910Manager_SA30LLT_Thread_Running == 0 )
		{		
			// ...reset thread variables...
			IfMS3910Manager_SA30LLT_Thread_Id   = 0;
			IfMS3910Manager_SA30LLT_Thread_Exit = 0;
			
			// ...and start IF_MIL_STD_1553 manager SA30LLT thread
			CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
			                                   IfMS3910Manager_SA30LLT_Thread      ,
			                               	   NULL , THREAD_PRIORITY_IDLE         ,
			                               	   NULL , EVENT_TP_THREAD_FUNCTION_END ,
			                               	   NULL , CmtGetCurrentThreadID()      ,
			                                   &IfMS3910Manager_SA30LLT_Thread_Id   );
		}
		
#endif		
	}
	
	return 0;	
}


/*********************************************************************************/
/* IfMS1553Manager_Stop: stop management of IF_MIL_STD_1553 interface            */
/*********************************************************************************/
int IfMS3910Manager_Stop ( void )
{  	
  	IfMS3910Manager_Thread_Exit = 1;  		

#ifdef THREAD_SA30_LLT
	IfMS3910Manager_SA30LLT_Thread_Exit = 1; 
	
  	// wait until task is terminated
  	while ( IfMS3910Manager_SA30LLT_Thread_Running != 0 )
  	{
  		Delay(0.2);
  	}	
	
					
	if ( bc2rt_trn_continuosly != NULL )
	{			
		//clear pointer 
		bc2rt_trn_continuosly = NULL;
		bc2rt_trn_idx = -1;
		
		rt2bc_trn_continuosly = NULL;
		rt2bc_trn_idx = -1;
	}
	
	finish_1553_init = FALSE;	
	
#endif	
		
  	// wait until task is terminated
  	while ( IfMS3910Manager_Thread_Running != 0 )
  	{
  		Delay(0.2);
  	}
	
	return 0;	
}

/*********************************************************************************/
/* IfMS1553Manager_PerformRtComm: MS1553 communication (STTE as RT)              */
/*            is_front = 1/0 ---> FRONT/REAR                                     */
/*********************************************************************************/
int IfMS3910Manager_PerformRtComm ( int is_front )
{  	
	switch ( is_front )
	{
		case 1:
			if ( IfMS3910.Num1553Channels >= 1 )    // there is at least one configured 1553 channel
			{
				MS3910_PerformRtCommTest ( &IfMS3910 , 0 , DEFAULT_NUM_RT_ITERATIONS );    // CHANNEL 0 (usually FRONT)
			}
			else
			{
				MessagePopup ( "" , "No 1553 channel is configured in XML file" );
			}
		break;

		case 0:
			if ( IfMS3910.Num1553Channels >= 2 )    // there are at least two configured 1553 channels
			{
				MS3910_PerformRtCommTest ( &IfMS3910 , 1 , DEFAULT_NUM_RT_ITERATIONS );    // CHANNEL 1 (usually REAR)
			}
			else
			{
				MessagePopup ( "" , "Only 1553 channel 0 is configured in XML file" );
			}
		break;
	}	
	
	return 0;	
}
