#include "GUI.h"
#include "mng_SharedMemory.h"
#include "mng_Xml.h"
#include "Data_Manager.h"
#include "IfDrv_Stanag3910.h"
#include "IfDrv_Excalibur1553.h"

#include <ansi_c.h>
#include <utility.h>

#include "proto_px.h"

#define  _ARC_DEFINE_

// ============================================================================
// Configuration Constants
// ============================================================================
#define DEFAULT_NUM_RT_ITERATIONS   (100)   // Number of 1553 transactions (STTE as RT)
#define NUM_BC                      (1)     // Number of Bus Controllers

#define SW_TF_MASK     		0x0001   // bit 0
#define SW_DBC_MASK         0x0002   // bit 1
#define SW_SS_MASK      	0x0004   // bit 2
#define SW_BUSY_MASK    	0x0008   // bit 3
#define SW_BCR_MASK       	0x0010   // bit 4
#define SW_SR_MASK        	0x0100   // bit 9
#define SW_MSGERR_MASK		0x0200   // bit 10
#define SW_INSTR_MASK    	0x0400   // bit 11
#define SW_TA_MASK      	0xF800  // 11–15


// ============================================================================
// Thread Management Variables
// These variables are used by IfMS3910Manager_BCThread and IfMS3910Manager_RTThread
// ============================================================================
int MS1553Manager_Thread_Id        = 0;
int MS1553Manager_Thread_Running   = 0;
int MS1553Manager_Thread_Exit      = 0;

// ============================================================================
// Bit Length Word Mask for 1553
// Index is 1-based for convenience; element 0 is unused.
// ============================================================================
const uint16_t BitLenWordMask1553[33] =
{
    0x00000000,  // [0]  Unused (1-based indexing)
    0x00000001,  // [1]  0000 0000 0000 0001
    0x00000003,  // [2]  0000 0000 0000 0011
    0x00000007,  // [3]  0000 0000 0000 0111
    0x0000000F,  // [4]  0000 0000 0000 1111
    0x0000001F,  // [5]  0000 0000 0001 1111
    0x0000003F,  // [6]  0000 0000 0011 1111
    0x0000007F,  // [7]  0000 0000 0111 1111
    0x000000FF,  // [8]  0000 0000 1111 1111
    0x000001FF,  // [9]  0000 0001 1111 1111
    0x000003FF,  // [10] 0000 0011 1111 1111
    0x000007FF,  // [11] 0000 0111 1111 1111
    0x00000FFF,  // [12] 0000 1111 1111 1111
    0x00001FFF,  // [13] 0001 1111 1111 1111
    0x00003FFF,  // [14] 0011 1111 1111 1111
    0x00007FFF,  // [15] 0111 1111 1111 1111
    0x0000FFFF   // [16] 1111 1111 1111 1111
};


/*********************************************************************************/
/* MS1553Manager_InitGUI                                                         */
/* Initialize all GUI sections related to the MIL-STD-1553 interface.            */
/*********************************************************************************/
void MS1553Manager_InitGUI(void)
{
    // Currently empty – add GUI initialization code if needed.
}


/*********************************************************************************/
/* MS1553Manager_BCInit                                                           */
/* Open and configure all MIL-STD-1553 channels for the selected equipment.       */
/*                                                                                */
/* Returns:                                                                       */
/*   MS1553_DRV_OK     on success                                                 */
/*   MS1553_DRV_ERROR  on failure                                                 */
/*********************************************************************************/
int MS1553Manager_BCInit(void)
{
    int ch_i, frm_j;
    int res = 0;

    // ----------------------------------------------------------------------------
    // Select initialization routine based on equipment type
    // ----------------------------------------------------------------------------
    if (selected_equipment == AIM) {
        res = MS3910_BCInit(&IfMS3910);
    } 
    else if (selected_equipment == EXCALIBUR) {
        res = MS1553_Init(&IfMS3910);
    }

    // ----------------------------------------------------------------------------
    // Reset all shared memory flag bytes for acyclic frames and transfers
    // ----------------------------------------------------------------------------
    if (res == MS1553_DRV_OK) {
        for (ch_i = 0; ch_i < IfMS3910.Num1553Channels; ch_i++) {
            
            // Reset flags for all acyclic frames
            for (frm_j = 0; frm_j < IfMS3910.CH[ch_i].BC.num_acyclic_frames; frm_j++) {
                IfShMem_Write(&BYTE_ZERO,
                              IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr,
                              1, SM_SEND);
            }

            // Reset flags for all transfers
            for (frm_j = 0; frm_j < IfMS3910.CH[ch_i].BC.num_transfers; frm_j++) {
                IfShMem_Write(&BYTE_ZERO,
                              IfMS3910.CH[ch_i].BC.TRANSFER[frm_j].shmem_flag_addr,
                              1, SM_SEND);
            }
        }
    }

    return res;
}


/*********************************************************************************/
/* MS1553Manager_BCClose                                                          */
/* Close all configured MIL-STD-1553 channels for the selected equipment.         */
/*                                                                                */
/* Returns:                                                                       */
/*   MS1553_DRV_OK     on success                                                 */
/*   MS1553_DRV_ERROR  on failure                                                 */
/*********************************************************************************/
int MS1553Manager_BCClose(void)
{
    int res = 0;

    // ----------------------------------------------------------------------------
    // Select close routine based on equipment type
    // ----------------------------------------------------------------------------
    if (selected_equipment == AIM) {          // VMS / NIU
        res = MS3910_BCClose(&IfMS3910);
    } 
    else if (selected_equipment == EXCALIBUR) {     // DTS / SAMU
        res = MS1553_Close();
    }

    return res;
}


/*****************************************************************************************/
/* IfMS3910Manager_BuildTxDataWordArray                                                  */
/*                                                                                       */
/* Build the TX data word array from field values in shared memory.                      */
/*****************************************************************************************/
int MS1553Manager_BuildTxDataWordArray ( tIfMS3910Transfer* trn , uint16_t out_wa[2048] )
{
	int fld_i;

	// Working variables
	unsigned long long int CurrFieldValue_dbl_num = 0;
	double          CurrFieldValue_dbl            = 0;
	unsigned char   CurrFieldValue_dbl_a[8]       = {0};
	long int        CurrFieldValue_lngInt         = 0;
	unsigned char   CurrFieldValue_lngInt_a[4]    = {0};
	unsigned int    CurrFieldValue_u32            = 0;
	uint16_t        CurrFieldValue_u16            = 0;
	unsigned char   CurrFieldValue_a[2]           = {0};

	// Clear output buffer
	memset ( out_wa , 0x00 , sizeof(uint16_t)*2048 );
	
	for ( fld_i=0 ; fld_i<trn->num_fields ; fld_i++ )
	{
		CurrFieldValue_u16 = 0;
		memset(CurrFieldValue_a, 0x00, sizeof(CurrFieldValue_a));

		switch(trn->FIELD[fld_i].selMilStd1553Coding)
		{
			// ----------------------------------------------------------
			// BNR Management
			// ----------------------------------------------------------
			case 1:  
				// Floating-point (double/float)
				if(trn->FIELD[fld_i].data_type == type_double || trn->FIELD[fld_i].data_type == type_float)
				{
					// Read value from shared memory
					switch( trn->FIELD[fld_i].shmem_size ){
						case 4: IfShMem_Read ( &CurrFieldValue_dbl_a[4] , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_dbl , &CurrFieldValue_dbl_a[4], 4 ); break;
						case 8: IfShMem_Read ( CurrFieldValue_dbl_a , trn->FIELD[fld_i].shmem_address + 1 , 8); memcpy ( &CurrFieldValue_dbl , CurrFieldValue_dbl_a, 8 ); break;
						default: return -1;                                    
					}
				
					// Apply offset and scaling
					CurrFieldValue_dbl += trn->FIELD[fld_i].offset;
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_dbl *= trn->FIELD[fld_i].scaling_factor;     

					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrFieldValue_dbl < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_dbl > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					// Bit manipulation
					memcpy ( &CurrFieldValue_dbl_num , &CurrFieldValue_dbl , 8 );	 
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_dbl_num >>= trn->FIELD[fld_i].shmem_offset;
					CurrFieldValue_dbl_num &= BitLenWordMask1553[trn->FIELD[fld_i].bit_len];
					CurrFieldValue_dbl_num <<= trn->FIELD[fld_i].bit_start;

					memcpy(&CurrFieldValue_u16, &CurrFieldValue_dbl_num, 2);
					out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
				// Signed integers
				else if(trn->FIELD[fld_i].data_type == type_int32 || trn->FIELD[fld_i].data_type == type_int16 || trn->FIELD[fld_i].data_type == type_int8)
				{
					// Read value from shared memory
					switch( trn->FIELD[fld_i].shmem_size ){
						case 1: IfShMem_Read ( &CurrFieldValue_lngInt_a[3] , trn->FIELD[fld_i].shmem_address + 1 , 1); memcpy ( &CurrFieldValue_lngInt , &CurrFieldValue_lngInt_a[3], 1 ); break;
						case 2: IfShMem_Read ( &CurrFieldValue_lngInt_a[2] , trn->FIELD[fld_i].shmem_address + 1 , 2); memcpy ( &CurrFieldValue_lngInt , &CurrFieldValue_lngInt_a[2], 2 ); break;
						case 4: IfShMem_Read ( CurrFieldValue_lngInt_a , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_lngInt , CurrFieldValue_lngInt_a, 4 ); break;
						default: return -1;                                    
					}
					
					// Apply offset and scaling
					CurrFieldValue_lngInt += trn->FIELD[fld_i].offset;
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_lngInt *= trn->FIELD[fld_i].scaling_factor;     

					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrFieldValue_lngInt < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_lngInt > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					// Bit manipulation
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_lngInt >>= (trn->FIELD[fld_i].shmem_offset * 8);
					CurrFieldValue_lngInt &= BitLenWordMask1553[trn->FIELD[fld_i].bit_len];
					CurrFieldValue_lngInt <<= trn->FIELD[fld_i].bit_start;

					memcpy(&CurrFieldValue_u16, &CurrFieldValue_lngInt, 2);
					out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
				// Unsigned integers
				else if(trn->FIELD[fld_i].data_type == type_uint32 || trn->FIELD[fld_i].data_type == type_uint16 || trn->FIELD[fld_i].data_type == type_uint8)
				{
					// Read value from shared memory
					switch( trn->FIELD[fld_i].shmem_size ){
						case 1: IfShMem_Read ( &CurrFieldValue_lngInt_a[3] , trn->FIELD[fld_i].shmem_address + 1 , 1); memcpy ( &CurrFieldValue_u32 , &CurrFieldValue_lngInt_a[3], 1 ); break;
						case 2: IfShMem_Read ( &CurrFieldValue_lngInt_a[2] , trn->FIELD[fld_i].shmem_address + 1 , 2); memcpy ( &CurrFieldValue_u32 , &CurrFieldValue_lngInt_a[2], 2 ); break;
						case 4: IfShMem_Read ( CurrFieldValue_lngInt_a , trn->FIELD[fld_i].shmem_address + 1 , 4); memcpy ( &CurrFieldValue_u32 , CurrFieldValue_lngInt_a, 4 ); break;
						default: return -1;                                    
					}
					
					// Apply offset and scaling
					CurrFieldValue_u32 += trn->FIELD[fld_i].offset;
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrFieldValue_u32 *= trn->FIELD[fld_i].scaling_factor;     

					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrFieldValue_u32 < trn->FIELD[fld_i].minRangeValue || CurrFieldValue_u32 > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 1;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
					
					// Bit manipulation
					if (trn->FIELD[fld_i].shmem_offset > 0)
						CurrFieldValue_u32 >>= (trn->FIELD[fld_i].shmem_offset * 8);
					CurrFieldValue_u32 &= BitLenWordMask1553[trn->FIELD[fld_i].bit_len];
					CurrFieldValue_u32 <<= trn->FIELD[fld_i].bit_start;

					memcpy(&CurrFieldValue_u16, &CurrFieldValue_u32, 2);
					out_wa[trn->FIELD[fld_i].data_word] = CurrFieldValue_u16;
				}
				else if (trn->FIELD[fld_i].data_type == type_fixedpoint16)
				{
				    /*
				     * Encode signed 16-bit fixed-point:
				     *
				     * rawValue = engineeringValue * 16384 / MSB
				     *
				     * This is the inverse of the RX conversion:
				     *
				     * engineeringValue = rawValue * MSB / 16384
				     */

				    float engineeringValue = 0.0f;
				    unsigned char engineeringValue_a[sizeof(float)] = {0};

				    double rawValue_dbl = 0.0;
				    long rawValue_lng = 0;
				    int16_t rawValue_i16 = 0;
				    uint16_t rawValue_u16 = 0;

				    uint16_t dataWord;
				    uint16_t bitLength;
				    uint16_t bitStart;
				    uint16_t fieldMask;
				    uint16_t shiftedValue;
				    uint16_t clearMask;

				    /* scaling_factor contains the MSB value. */
				    if (trn->FIELD[fld_i].scaling_factor <= 0.0)
				    {
				        return -1;
				    }

				    /* The engineering value is stored in shared memory as a float. */
				    if (trn->FIELD[fld_i].shmem_size != sizeof(float))
				    {
				        return -1;
				    }

				    bitLength = (uint16_t)trn->FIELD[fld_i].bit_len;
				    bitStart  = (uint16_t)trn->FIELD[fld_i].bit_start;
				    dataWord  = (uint16_t)trn->FIELD[fld_i].data_word;

				    /* Validate the field position inside the 16-bit MIL-STD-1553 word. */
				    if ((bitLength == 0U) || (bitLength > 16U) || (((uint32_t)bitStart + (uint32_t)bitLength) > 16U))
				    {
				        return -1;
				    }
					
					uint16_t raw;

					IfShMem_Read((unsigned char *)&raw,
					             trn->FIELD[fld_i].shmem_address + 2,
					             sizeof(raw));

					raw = (uint16_t)((raw >> 8) | (raw << 8));

					engineeringValue = (float)raw;

				    /* Convert engineering units into signed fixed-point counts. */
				    rawValue_dbl = ((double)engineeringValue * 16384.0) / trn->FIELD[fld_i].scaling_factor;

				    /* Round to the nearest integer. */
				    if (rawValue_dbl >= 0.0)
				    {
				        rawValue_lng = (long)(rawValue_dbl + 0.5);
				    }
				    else
				    {
				        rawValue_lng = (long)(rawValue_dbl - 0.5);
				    }

				    /* Verify that the result fits in a signed 16-bit value. */
				    if ((rawValue_lng < -32768L) || (rawValue_lng > 32767L))
				    {
				        return -1;
				    }

				    /* Preserve the signed two's-complement bit representation. */
				    rawValue_i16 = (int16_t)rawValue_lng;
				    rawValue_u16 = (uint16_t)rawValue_i16;

				    /* Build the field mask and position the value in the data word. */
				    fieldMask = (uint16_t)BitLenWordMask1553[bitLength];

				    shiftedValue = (uint16_t)(rawValue_u16 & fieldMask);
				    shiftedValue = (uint16_t)(shiftedValue << bitStart);

				    /*
				     * Clear only the bits assigned to this field, then insert the
				     * fixed-point value without overwriting other fields in the word.
				     */
				    clearMask = (uint16_t)(fieldMask << bitStart);

				    out_wa[dataWord] = (uint16_t)((out_wa[dataWord] & (uint16_t)(~clearMask)) | shiftedValue);
				}
			break;
			
			// ----------------------------------------------------------
			// Default Management (16-bit fields)
			// ----------------------------------------------------------
			default:
			{
			    /* Read value from shared memory */
			    switch (trn->FIELD[fld_i].shmem_size)
			    {
			        case 1:
						IfShMem_Read(&(CurrFieldValue_a[0]), trn->FIELD[fld_i].shmem_address, 1);
    					break;

			        case 2:
			            IfShMem_Read(&(CurrFieldValue_a[0]), trn->FIELD[fld_i].shmem_address, 2);
			            break;

			        default:
			            return -1;
			    }

			    /* Convert to uint16 */
			    memcpy(&CurrFieldValue_u16, CurrFieldValue_a, 2);

			    /* Build the bit-slice to insert */
			    {
			        const uint16_t dw = (uint16_t)trn->FIELD[fld_i].data_word;
			        const uint16_t bl = (uint16_t)trn->FIELD[fld_i].bit_len;
			        const uint16_t bs = (uint16_t)trn->FIELD[fld_i].bit_start;

			        uint16_t slice_mask = (uint16_t)BitLenWordMask1553[bl];      /* e.g. 0x00FF */
			        uint16_t slice_val  = (uint16_t)(CurrFieldValue_u16 & slice_mask);
			        slice_val = (uint16_t)(slice_val << bs);

			        /* Clear ONLY the bits covered by this field, then merge */
			        uint16_t clear_mask = (uint16_t)(slice_mask << bs);
			        out_wa[dw] = (uint16_t)((out_wa[dw] & (uint16_t)(~clear_mask)) | slice_val);
			    }
			}
			break;
		}
	}	
	
		/* ---- DEBUG: dump out_wa in NORMAL 16-bit word order ---- */
{
    char *p = m3910_log_buffer;
    int offset = 0;
    int max_dw = 0;

    /* find highest used data_word */
    for (int i = 0; i < trn->num_fields; i++)
    {
        if (trn->FIELD[i].data_word > max_dw)
            max_dw = trn->FIELD[i].data_word;
    }

    /* ---- Add transfer/frame name ---- */
    offset += sprintf(p + offset,
                      "TX [%s] :",
                      trn->name);

    /* print from first word to last */
    for (int j = 0; j <= max_dw; j++)
    {
        //offset += sprintf(p + offset, " %04X", out_wa[j]);
		
		if (max_dw ==0)
		{
			uint16_t w = out_wa[j];
			uint16_t swapped = w;
			offset += sprintf(p + offset, " %04X", swapped);
		} else
		{
			uint16_t w = out_wa[j];
			//uint16_t swapped = (w >> 8) | (w << 8);
			//offset += sprintf(p + offset, " %04X", swapped);	
			offset += sprintf(p + offset, " %04X", w);	
		}

        if (offset > 1800)
        {
            LogWrite(LOG_TRAFFIC,m3910_log_buffer);
            offset = 0;
            offset += sprintf(p + offset,
                              "TX [%s] cont:",
                              trn->name);
        }
    }

    LogWrite(LOG_TRAFFIC,m3910_log_buffer);
}
	return 0;
}

/*****************************************************************************************/
/* MS1553Manager_ExtractRxData                                                         */
/*                                                                                       */
/* Description:                                                                          */
/*   Extracts values from the RX data word array and updates corresponding fields in     */
/*   shared memory. Handles BNR encoding (floating-point, signed/unsigned integers)      */
/*   and default 16-bit fields. Includes offset, scaling, and range validation.          */
/*****************************************************************************************/
int MS1553Manager_ExtractRxData ( tIfMS3910Transfer* trn , uint16_t in_wa[32] )
{
	int fld_i;

	// Working variables
	uint16_t        CurrFieldValue_u16   = 0;
	unsigned char   CurrFieldValue_a[2]  = {0};

	unsigned long long int CurrNumValue  = 0;
	signed int             CurrNum32     = 0;
	unsigned char          CurrNum32_a[4] = {0};
	unsigned int           CurrNumU32    = 0;
	unsigned char          CurrNumU32_a[4] = {0};
	double                 CurrNumDbl    = 0;
	unsigned char          CurrNumDbl_a[8] = {0};
	
	int16_t CurrFixed16 = 0;
	float CurrFixedScaled = 0.0f;
	unsigned char CurrFixedScaled_a[sizeof(float)] = {0};

	for ( fld_i = 0 ; fld_i < trn->num_fields ; fld_i++ )
	{
		switch(trn->FIELD[fld_i].selMilStd1553Coding)
		{
			// ----------------------------------------------------------
			// BNR Management
			// ----------------------------------------------------------
			case 1:
				// Extract data word
			    CurrFieldValue_u16 = in_wa[trn->FIELD[fld_i].data_word] >> (trn->FIELD[fld_i].bit_start);	
			    CurrFieldValue_u16 &= BitLenWordMask1553[trn->FIELD[fld_i].bit_len];
				
				
				// Accumulate into current value
				CurrNumValue = (CurrFieldValue_u16 << (trn->FIELD[fld_i].shmem_offset * 8)) | CurrNumValue;
				
				// If the next field continues at the same shmem address, skip processing until done
				if (fld_i+1 < trn->num_fields && trn->FIELD[fld_i].shmem_address == trn->FIELD[fld_i+1].shmem_address) 
					break;
				
				// -----------------
				// Floating-point (double/float)
				// -----------------
				if (trn->FIELD[fld_i].data_type == type_double || trn->FIELD[fld_i].data_type == type_float)
				{
					memcpy(&CurrNumDbl, &CurrNumValue, trn->FIELD[fld_i].shmem_size);

					// Apply scaling and offset
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNumDbl /= trn->FIELD[fld_i].scaling_factor;
					CurrNumDbl -= trn->FIELD[fld_i].offset;
	    	
					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrNumDbl < trn->FIELD[fld_i].minRangeValue || CurrNumDbl > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	// Write back to shared memory
					switch (trn->FIELD[fld_i].shmem_size){
						case 4: memcpy(&CurrNumDbl_a[4], &CurrNumDbl, 4); IfShMem_Write( &CurrNumDbl_a[4], trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 8: memcpy(CurrNumDbl_a, &CurrNumDbl, 8); IfShMem_Write( CurrNumDbl_a, trn->FIELD[fld_i].shmem_address+1, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default: return -1;
					}
				}
				// -----------------
				// Signed integers
				// -----------------
				else if (trn->FIELD[fld_i].data_type == type_int32 || trn->FIELD[fld_i].data_type == type_int16 || trn->FIELD[fld_i].data_type == type_int8)
				{
					memcpy(&CurrNum32, &CurrNumValue, trn->FIELD[fld_i].shmem_size);

					// Apply scaling and offset
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNum32 /= trn->FIELD[fld_i].scaling_factor;
					CurrNum32 -= trn->FIELD[fld_i].offset;
	    	
					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrNum32 < trn->FIELD[fld_i].minRangeValue || CurrNum32 > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	// Write back to shared memory
					switch (trn->FIELD[fld_i].shmem_size){
						case 1: memcpy(&CurrNum32_a[3], &CurrNum32, 1); IfShMem_Write( &CurrNum32_a[3], trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 2: memcpy(&CurrNum32_a[2], &CurrNum32, 2); IfShMem_Write( &CurrNum32_a[2], trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 4: memcpy(CurrNum32_a, &CurrNum32, 4); IfShMem_Write( CurrNum32_a, trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default: return -1;
					}
				}
				// -----------------
				// Unsigned integers
				// -----------------
				else if (trn->FIELD[fld_i].data_type == type_uint32 || trn->FIELD[fld_i].data_type == type_uint16 || trn->FIELD[fld_i].data_type == type_uint8)
				{
					memcpy(&CurrNumU32, &CurrNumValue, trn->FIELD[fld_i].shmem_size);

					// Apply scaling and offset
					if (trn->FIELD[fld_i].scaling_factor > 0)
						CurrNumU32 /= trn->FIELD[fld_i].scaling_factor;
					CurrNumU32 -= trn->FIELD[fld_i].offset;
	    	
					// Range check
					if ((OUTOFRANGEFLAG > -1 && OUTOFRANGENADDR) &&
						(trn->FIELD[fld_i].minRangeValue != trn->FIELD[fld_i].maxRangeValue) && 
						(CurrNumU32 < trn->FIELD[fld_i].minRangeValue || CurrNumU32 > trn->FIELD[fld_i].maxRangeValue))
					{
						unsigned char outofrange[5] = {0};
						int address = trn->FIELD[fld_i].shmem_address * 10 + 2;
						memcpy(outofrange, &address, 4);
						IfShMem_Write(outofrange, OUTOFRANGEFLAG + outRangeOffset, 4, 1);
						outRangeOffset += 4;
						if (outRangeOffset == 4 * OUTOFRANGENADDR)
							outRangeOffset = 0;
					}
	
			    	// Write back to shared memory
					switch (trn->FIELD[fld_i].shmem_size){
						case 1: memcpy(&CurrNumU32_a[3], &CurrNumU32, 1); IfShMem_Write( &CurrNumU32_a[3], trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 2: memcpy(&CurrNumU32_a[2], &CurrNumU32, 2); IfShMem_Write( &CurrNumU32_a[2], trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						case 4: memcpy(CurrNumU32_a, &CurrNumU32, 4); IfShMem_Write( CurrNumU32_a, trn->FIELD[fld_i].shmem_address, trn->FIELD[fld_i].shmem_size, SM_SEND ); break;
						default: return -1;
					}
				}
				else if (trn->FIELD[fld_i].data_type == type_fixedpoint16)
				{
				    /*
				     * Decode signed 16-bit fixed-point:
				     *
				     * engineeringValue = rawValue * MSB / 16384
				     *
				     * Example:
				     * rawValue = 39
				     * MSB      = 512
				     *
				     * engineeringValue = 39 * 512 / 16384
				     *                  = 1.21875
				     */

				    if (trn->FIELD[fld_i].scaling_factor <= 0.0)
				    {
				        return -1;
				    }

				    if (trn->FIELD[fld_i].shmem_size != 4U)
				    {
				        return -1;
				    }

				    /* Interpret the received 16-bit value as signed two's complement. */
				    CurrFixed16 = (int16_t)(uint16_t)CurrNumValue;
					
					if (CurrFixed16 != 0)
					{
						
					}

				    /* Convert the raw fixed-point value to engineering units. */
				    CurrFixedScaled = ((float)CurrFixed16 * (float)trn->FIELD[fld_i].scaling_factor) / 16384.0f;

				    /* Copy the float representation to the shared-memory buffer. */
				    memcpy(CurrFixedScaled_a, &CurrFixedScaled, sizeof(CurrFixedScaled));

				    /* Write the decoded 4-byte float to shared memory. */
				    IfShMem_Write(CurrFixedScaled_a, trn->FIELD[fld_i].shmem_address, sizeof(CurrFixedScaled), SM_SEND);
				}
				CurrNumValue = 0;
			break;
			
			// ----------------------------------------------------------
			// Default Management (16-bit fields)
			// ----------------------------------------------------------
			default:
			{
			    /* Extract field bits */
			    CurrFieldValue_u16 = in_wa[trn->FIELD[fld_i].data_word] >> trn->FIELD[fld_i].bit_start;
			    CurrFieldValue_u16 &= BitLenWordMask1553[trn->FIELD[fld_i].bit_len];
				
				// Apply scaling and offset
				if (trn->FIELD[fld_i].scaling_factor > 0)
					CurrFieldValue_u16 /= trn->FIELD[fld_i].scaling_factor;

			    /* Convert to bytes in CPU endianness (little-endian on Windows) */
			    memcpy(CurrFieldValue_a, &CurrFieldValue_u16, 2);

			    /* IMPORTANT:
			       - Do NOT swap here (TX default doesn't swap either).
			       - Use +1 to match your SHMEM payload convention used elsewhere.
			    */
			    switch (trn->FIELD[fld_i].shmem_size)
			    {
			        case 1:
			            /* For 8-bit fields the extracted value is in the LSB -> byte[0] */
			            IfShMem_Write(&(CurrFieldValue_a[0]), trn->FIELD[fld_i].shmem_address, 1, SM_SEND);
			            break;

			        case 2:
			            /* Write both bytes as-is */
			            IfShMem_Write(&(CurrFieldValue_a[0]), trn->FIELD[fld_i].shmem_address, 2, SM_SEND);
			            break;

			        default:
			            return -1;
			    }
			}
			break;
		}	    
	}	

	return 0;
}

ControlConfig* FindControlBySignalName(const char* searchName)
{
    if (!searchName || PanelConfig.groupCount <= 0)
        return NULL; // Invalid input

    for (int g = 0; g < PanelConfig.groupCount; g++)
    {
        ControlGroupConfig* group = &PanelConfig.groups[g];
        for (int c = 0; c < group->controlCount; c++)
        {
            ControlConfig* ctrl = &group->controls[c];
            if (strcmp(ctrl->signalName, searchName) == 0)
            {
                return ctrl;  // Return pointer to the control
            }
        }
    }

    return NULL; // Not found
}

int FindControlIdByName(const char* searchName, ControlType* outType)
{
    if (!searchName || PanelConfig.groupCount <= 0)
        return -1; // Not found / invalid input

    for (int g = 0; g < PanelConfig.groupCount; g++) {
        ControlGroupConfig* group = &PanelConfig.groups[g];

        for (int c = 0; c < group->controlCount; c++) {
            ControlConfig* ctrl = &group->controls[c];

            if (strcmp(ctrl->name, searchName) == 0) {
                if (outType) *outType = ctrl->type;
                return ctrl->ctrlId;  // Found ? return control ID
            }
        }
    }

    return -1; // Not found
}

void Decode1553StatusWord(uint16_t *StatusWord)
{
	static uint16_t previousStatusWord = 0;
	
    if (!StatusWord) return;

    uint16_t sw = *StatusWord;
	
	if (sw  == previousStatusWord) return;
	
	previousStatusWord = sw;
	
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


/*********************************************************************************/
/* IfMS1553Manager_BCThread: IF_MIL_STD_1553 BC manager thread                   */
/*********************************************************************************/
static int CVICALLBACK MS1553Manager_BCThread (void *functionData)
{
	// Loop indices
	int ch_i = 0;
	int trn_j = 0;
	int frm_j = 0;
	int i = 0;
	int fld_i = 0;
	int j = 0, k = 0;

	// Status and result variables
	int init_res = 0;
	int res = MS1553_DRV_OK;
	int MS1553_PerformedSomeOperations = 0;

	// MIL-STD-1553 data word buffers
	uint16_t CurrDataWord[2048]         = {0};
	uint16_t CurrDataWordRx[2048]       = {0};
	uint16_t CurrDataWordRxAppo[2048] = {0};
	
	uint16_t StatusWord = 0;

	uint16_t size_of_CurrDataWord;
	uint16_t size_of_CurrDataWordRx;
	uint16_t size_of_CurrDataWordRxAppo;

	// Shared memory and Bus Controller (BC) flag variables
	unsigned char ShMemFlagByte = 0;  
	unsigned int  bc_i           = 0;  

	// Temporary storage for field values
	unsigned char CurrFieldValue_a[4] = {0};    // general-purpose array
	uint16_t      CurrFieldValue_u16  = 0;      
	unsigned int  CurrFieldValue_u32  = 0;
	double        CurrFieldValue_dbl  = 0;
	
	// NIU Subaddress 3 variables
	static uint16_t NIU_subaddress3_acknowledge_buffer_counter = INT_MAX;
	static uint16_t	NIU_subaddress3_buffer_counter = 0;

	// Loopback-specific variables, only active if EN_LOOPBACK_MILSTD_1553 is defined
	#ifdef EN_LOOPBACK_MILSTD_1553
	unsigned char CurrFieldValue_dbl_a[8]  = {0};
	double        _1553_op_weightingVector[20] = {0};
	double        _1553_op_weightingTable[20]  = {0};

	// Char-based field
	char  CurrFieldValue_Ch    = 0;
	char  CurrFieldValue_Ch_a[1] = {0};

	// 16-bit integer field
	short int CurrFieldValue_Int_16       = 0;
	char      CurrFieldValue_Int_16_a[2] = {0, 0};

	// 32-bit integer field
	int   CurrFieldValue_Int_32       = 0;
	char  CurrFieldValue_Int_32_a[4] = {0, 0, 0, 0};
	#endif

	// Initialize buffer sizes
	size_of_CurrDataWord       = sizeof(CurrDataWord);
	size_of_CurrDataWordRx     = sizeof(CurrDataWordRx);
	size_of_CurrDataWordRxAppo = sizeof(CurrDataWordRxAppo);
	
	// Set thread status flag to running
	MS1553Manager_Thread_Running = 1;

	// Log the start of the thread
		LogWrite(LOG_EVENT,"\nIF_MIL_STD_1553 BC manager thread started");

	// Initialize MIL-STD-1553 operations
	init_res = MS1553Manager_BCInit();

	// Check if initialization was successful
	if (init_res < 0)  
	{
		// Initialization failed: set LED status and signal thread exit
		SetIfLedStatus(ID_IF_MIL_STD_1553, IF_LED_ON_FAIL);
		MS1553Manager_Thread_Exit = 1;
	}  
	else  
	{
		// Initialization successful: set LED status
		SetIfLedStatus(ID_IF_MIL_STD_1553, IF_LED_ON_OK);
	}

	#ifdef EN_LOOPBACK_MILSTD_1553

	// For each configured Bus Controller (BC) channel
	for ( ch_i = 0; ch_i < IfMS1553.Num1553Channels; ch_i++ )
	{
		// For each transfer configured for the channel
		for ( trn_j = 0; trn_j < IfMS1553.CH[ch_i].BC.num_transfers; trn_j++ )
		{
			// Process BC-TO-RT transfers (loopback)
			if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_BC_TO_RT )
			{
				// Build the data word array for transmission from values in shared memory
				for ( fld_i = 0; fld_i < IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].num_fields; fld_i++ )
				{					
					// Read 8-byte value from shared memory
					IfShMem_Read ( &(CurrFieldValue_dbl_a[0]) , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].shmem_address , 8 );  
					
					// Copy the value to a double variable
					memcpy ( &CurrFieldValue_dbl , CurrFieldValue_dbl_a, 8 );
					
					// Prepare weighting vectors for Binary Number Representation (BNR) conversion
					for ( j = 0; j < IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len - 1; j++ )
					{
						_1553_op_weightingVector[j] = pow(2, -(j + 1));
						_1553_op_weightingTable[j] = _1553_op_weightingVector[j];
					}			
					
					// Convert the double value to BNR and store it in an unsigned 32-bit integer
					xToBNR(1, IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len,
						   0, 1, 1, -1, 0,
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start,
						   IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len,
						   1, &_1553_op_weightingVector, &_1553_op_weightingTable,
						   &CurrFieldValue_dbl, &CurrFieldValue_u32);
					
					// Copy the converted value to a character array
					memcpy ( &CurrFieldValue_a ,&CurrFieldValue_u32 , 4 );						
					
					// Copy from character array to a 16-bit unsigned integer
					memcpy ( &CurrFieldValue_u16 , CurrFieldValue_a , 2 );

					// Mask off unwanted bits
					CurrFieldValue_u16 &= BitLenWordMask3910[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_len];

					// Shift the field value to its correct position in the 1553 data word
					CurrFieldValue_u16 <<= IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].bit_start;

					// Combine the shifted value with the existing data word
					CurrDataWord[IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].FIELD[fld_i].data_word] |= CurrFieldValue_u16;					
				}
				
				// Check if the data word array has changed
				if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
				{
					// Log the data update
					#ifdef DEBUG_PRINTF_ON 							
					printf("IfMS1553Manager_Thread - TX (BC_TO_RT) DATA UPDATED (ch: %d)(trn: %d)\n" , ch_i , trn_j );
					for(i = 0; i < 5; i++)
					{
						printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS1553.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
					}
					#endif
					
					// Update the last transmitted data word array
					memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

					// A write operation has been performed
					MS1553_PerformedSomeOperations = 1;	
				}			
			}
			// Process RT-TO-BC transfers (loopback)
			else if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_BC )
			{
				// Read data word array of the current transfer
				res = MS1553_DRV_OK;
				if ( res == MS1553_DRV_OK )
				{
					// If received data has changed
					if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , size_of_CurrDataWord ) )
					{
						// Log the data update
						#ifdef DEBUG_PRINTF_ON 							
						printf("IfMS1553Manager_Thread - RX (RT_TO_BC) DATA UPDATED (ch: %d)(trn: %d)\n" , ch_i , trn_j );
						for(i = 0; i < 20; i++)
						{
							printf("    word%02d: 0x%04X ---> 0x%04X\n" , i , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] , CurrDataWord[i] );
						}
						#endif	
						
						// Extract fields and update shared memory
						IfMS3910Manager_ExtractRxData ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
						
						// Update the last received data word array
						memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , size_of_CurrDataWord );

						// A read operation has been performed
						MS1553_PerformedSomeOperations = 1;
					}
				}
				
				// Reset data word buffers
				memset ( CurrDataWord , 0x00 , size_of_CurrDataWord );
				memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord, size_of_CurrDataWord); 			
			}
			else
			{
				// No action required
			}
		}
	}
	#else
	
	// Non-loopback mode
	// Initialize LastDataWord to zero for all transfers
	for ( trn_j = 0; trn_j < IfMS3910.CH && trn_j < IfMS3910.CH[ch_i].BC.num_transfers; trn_j++ )
	{	
		for (int i = 0; i < 32; i++)
		{
			IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord[i] = 0;
		}
	}
	
	// Main thread loop
	while ( MS1553Manager_Thread_Exit == 0)
	{
		// Default: no operation performed during this cycle
		MS1553_PerformedSomeOperations = 0;
		
		//--------------------------------
		// MIL-STD-1553 OUTPUT MANAGEMENT
		//--------------------------------
	
		// For each configured BC channel
		for ( ch_i = 0; ch_i < IfMS3910.Num1553Channels; ch_i++ )
		{	
			// Skip if the channel is an RT
			if( IfMS3910.CH[ch_i].ch_is_rt)
				continue;
			
			// For each BC-TO-RT transfer
			for ( trn_j = 0; trn_j < IfMS3910.CH[ch_i].BC.num_transfers; trn_j++ )
			{
				if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_BC_TO_RT )
				{
					// Read the transmission flag from shared memory
					IfShMem_Read ( &ShMemFlagByte , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].shmem_flag_addr , 1 );
					
					if ( ShMemFlagByte == 1 )
					{					
						// Build the data word array to be transmitted
						MS1553Manager_BuildTxDataWordArray ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWord );
						
						// Check if the data word array needs to be updated
						if ( memcmp ( CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc * sizeof(uint16_t) ) )
						{
							
							// Handle Subaddress 3 for NIU Protocol
							if (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name != NULL && strcmp(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name, "MC-NIU SubAddress 3") == 0)
							{
								NIU_subaddress3_acknowledge_buffer_counter = CurrDataWord[1];			
							}
								
							// Log the data update
							/*
							sprintf(m3910_log_buffer, "If1553Manager_Thread - TX (BC_TO_RT) DATA UPDATED (bc_ch: %d)(trn: %d) (rx_rt_addres:%d) (rx_rt_sa:%d), word %X\n" , bc_i , trn_j,
									IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_address,
									IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].rx_rt_sa_mc,
									CurrDataWord[0]
								 );
							IfLogWrite(m3910_log_buffer);
							*/
							
							if (selected_equipment == AIM)   					
							{
								res = MS3910_WriteData ( IfMS3910.CH[ch_i].BC.channelHandle, &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]), CurrDataWord, IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].headerId );
							} else if(selected_equipment == EXCALIBUR)				
							{
								res = MS1553_WriteData(&(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]), CurrDataWord);
							}
							// Update the last transmitted data word array
							memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc * sizeof(uint16_t) );

							// Indicate that a write operation has occurred
							MS1553_PerformedSomeOperations = 1;
						}
						
						// Reset the transmission flag in shared memory
						IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].shmem_flag_addr , 1 , SM_SEND );
					}
				}
			}
		}
		
		// Loop through channels to handle acyclic frames
		for ( ch_i = 0; ch_i < IfMS3910.Num1553Channels; ch_i++ )
		{	
			// Skip if the channel is an RT
			if( IfMS3910.CH[ch_i].ch_is_rt)
				continue;
			
			// For each configured acyclic frame
			for ( frm_j = 0; frm_j < IfMS3910.CH[ch_i].BC.num_acyclic_frames; frm_j++ )
			{
				// Read the transmission flag from shared memory
				IfShMem_Read ( &ShMemFlagByte , IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 );
				if ( ShMemFlagByte == 1 )
				{
					// Force the transmission of the acyclic frame					
					if (selected_equipment == AIM)   					
					{
						MS3910_SendAcyclicFrame ( IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j] , IfMS3910.CH[ch_i], frm_j );
					} else if (selected_equipment == EXCALIBUR)				
					{
						EXC1553_SendAcyclicFrame(&IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j], &IfMS3910.CH[ch_i], frm_j);
					}
					
					// Reset the transmission flag
					IfShMem_Write ( &BYTE_ZERO , IfMS3910.CH[ch_i].BC.ACYCLIC_FRAME[frm_j].shmem_flag_addr , 1 , SM_SEND );
				
					// Indicate that a write operation has occurred
					MS1553_PerformedSomeOperations = 1;
					
					// Log the transmission
					sprintf( m3910_log_buffer, "If1553Manager_Thread - ACYCLIC FRAME %d TRANSMITTED\n", frm_j );
					LogWrite(LOG_EVENT, m3910_log_buffer );
				}
			}
		}
		
		//-------------------------------
		// MIL-STD-1553 INPUT MANAGEMENT
		//-------------------------------
		// For each configured BC channel
		for ( ch_i = 0; ch_i < IfMS3910.Num1553Channels; ch_i++ )
		{	
			// Skip if the channel is an RT
			if( IfMS3910.CH[ch_i].ch_is_rt)
				continue;
			
			// For each transfer
			for ( trn_j = 0; trn_j < IfMS3910.CH[ch_i].BC.num_transfers; trn_j++ )
			{				
				// Process RT-TO-BC transfers
				if ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].transfer_type == C_TRANSFERTYPE_RT_TO_BC )
				{
					// Reset input management buffers
					memset ( CurrDataWordRx, 0x00 , size_of_CurrDataWordRx );
					memset ( CurrDataWordRxAppo, 0x00 , size_of_CurrDataWordRxAppo );
					
					// Read the data word array for the current transfer					
					if (selected_equipment == AIM)   				
					{
						res = MS3910_ReadData ( IfMS3910.CH[ch_i].BC.channelHandle, &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]), CurrDataWordRx, IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].headerId );		
					} else if (selected_equipment == EXCALIBUR)				
					{
						//res = MS1553_UpdateData(&(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]), CurrDataWordRx);
						res = MS1553_UpdateDataWithStatus(&(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]), CurrDataWordRx, &StatusWord);
						
						if ( res >= 0 )
						{
							Decode1553StatusWord(&StatusWord);
						}
					}
					
					if ( res >= 0 )
					{
								
						// Check if the received data word array has changed
						if ( memcmp ( CurrDataWordRx , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc * sizeof(uint16_t) ) )
						{
							// Log the data update
							/*
							sprintf(m3910_log_buffer, "If1553Manager_Thread - RX (RT_TO_BC) DATA UPDATED (bc_ch:%d) (trn:%d) (tx_rt_addres:%d) (tx_rt_sa:%d) Word %X\n" , bc_i , trn_j,
								IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_address,
								IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc,
								CurrDataWordRx[0]
								 );
							IfLogWrite( m3910_log_buffer );
							*/
							
							
							
							// Extract fields and update shared memory
							MS1553Manager_ExtractRxData ( &(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j]) , CurrDataWordRx );
							
							// Update the last received data word array
							memcpy ( IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord , CurrDataWordRx , IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc * sizeof(uint16_t) );
							
							// Indicate that a read operation has occurred
							MS1553_PerformedSomeOperations = 1;
							
							// Handle Subaddress 3 for NIU Protocol
							if (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name != NULL && strcmp(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name, "NIU SubAddress 3") == 0)
							{
							    // First received word contains the buffer counter.
							    NIU_subaddress3_buffer_counter = CurrDataWordRx[0];
								
								if (NIU_subaddress3_buffer_counter == 1)
								{
									uint16_t  no_command[2]       = {0};
									// EMS COMMAND shared memory address is hex 0391 --> dec 913
								    IfShMem_Write((unsigned char *)&no_command, 913, sizeof(no_command), SM_SEND);
								}
								
								if (NIU_subaddress3_buffer_counter == (NIU_subaddress3_acknowledge_buffer_counter + 1))
								{
									// Update the acknowledge_buffer_counter
   									NIU_subaddress3_acknowledge_buffer_counter = NIU_subaddress3_buffer_counter;
								    // Write the buffer counter into shared memory.
									
									// The shmemory address should be the address of the word 2 of MCtoNiu subaddress 3
									// ACKNOWLEDGE_BUFFER_COUNT shared memory address is hex 0393 --> dec 915
								    IfShMem_Write((unsigned char *)&NIU_subaddress3_buffer_counter, 915, sizeof(NIU_subaddress3_buffer_counter), SM_SEND);
								    // Write 1 into the shared-memory address of the transfer flag (hex 0390 --> dec 912)
    								unsigned char flagValue = 1U;
								    IfShMem_Write(&flagValue, 912, 1, SM_SEND);										   
												   
									// Log the received message in the dedicated file
							        char *p = m3910_log_buffer;
							        int offset = 0;

							        for (int w = 0; w < IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc; w++)
							        {
							            offset += sprintf(p + offset, " %04X", CurrDataWordRx[w]);
							        }

							        IfLogWrite_NiuSubaddress3(m3910_log_buffer);
								}
							}
							////////////////////////////////////////////////////
							////////////////////////////////////////////////////
							
							//if (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name && strcmp(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name, "Status") != 0)
							//if (IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name && strcmp(IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name, "NIU SubAddress 2") != 0
							int menuBarHandle;
							int status;
							int isChecked = 0;
							
							menuBarHandle = GetPanelMenuBar(mainHandle);
							
							status = GetMenuBarAttribute(menuBarHandle,  MENU_MENUGUI_SAFILTER_SA1 + (int)IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].tx_rt_sa_mc - 1, ATTR_CHECKED, &isChecked);
							if (isChecked == 1)
							{
								 
								unsigned short *data = IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].LastDataWord;

								
					
								// Read incoming data
								char *p = m3910_log_buffer;
								int offset = 0;

								offset += sprintf(p + offset, "RX [%s] :", IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].name);

								for (int w = 0; w < IfMS3910.CH[ch_i].BC.TRANSFER[trn_j].wc_mc; w++) {
								    offset += sprintf(p + offset, " %04X", data[w]);
								}
								
								LogWrite(LOG_TRAFFIC,m3910_log_buffer);
							}
							
							
						}
					}					
				}
			}		
		}
		
		
		for (int sig_i = 0; sig_i < ShMem.NumSignals; sig_i++)
		{
		    tShMemSignal* sig = &ShMem.SIGNAL[sig_i];

		    ControlConfig* ctrlConfig = FindControlBySignalName(sig->name);

		    if (!ctrlConfig)
		        continue;

		    unsigned int startOffset = sig->address;
		    unsigned int numOfBytes  = sig->num_bytes;

		    if (numOfBytes == 0)
		        continue;

		    unsigned char readBuf[256] = {0};

		    if (numOfBytes > sizeof(readBuf))
		        numOfBytes = sizeof(readBuf);

		    if (IfShMem_Read(readBuf, startOffset, numOfBytes) == 0)
		    {
		        int readValue = 0;
		        memcpy(&readValue, readBuf, numOfBytes);

		        int targetPanel = ctrlConfig->targetPanelHandle;

		        if (targetPanel <= 0)
		        {
		            targetPanel = mainHandle;
		        }

		        switch (ctrlConfig->type)
		        {
		            case CTRL_TYPE_LED:
		                SetCtrlVal(targetPanel, ctrlConfig->ctrlId, (readValue ? 1 : 0));
		                break;

		            case CTRL_TYPE_NUMERIC:
		                SetCtrlVal(targetPanel, ctrlConfig->ctrlId, (double)readValue);
		                break;

			        case CTRL_TYPE_CONVERTED_FIXEDPOINT16:
			        {
			            float engineeringValue = 0.0f;

			            if (numOfBytes == sizeof(engineeringValue))
			            {
			                memcpy(&engineeringValue, readBuf, sizeof(engineeringValue));

			                SetCtrlVal(targetPanel, ctrlConfig->ctrlId, (double)engineeringValue);
			            }
						
						// Add the case for a data splitted in MSB and LSB (which will be stored as two adjacent floats (total memory 8 bytes)

			            break;
			        }


		            case CTRL_TYPE_NUMERIC_S08:
		            {
		                int8_t value = (int8_t)readValue;
		                char buf[32];

		                if (ctrlConfig->hasNaValue && value == (int8_t)ctrlConfig->naValue)
		                {
		                    strcpy(buf, "N/A");
		                }
		                else
		                {
		                    sprintf(buf, "%d", value);
		                }

		                SetCtrlVal(targetPanel, ctrlConfig->ctrlId, buf);
		                break;
		            }

		            case CTRL_TYPE_TEXT:
		            {
		                const char* displayText = "...";

		                for (int i = 0; i < ctrlConfig->textMapCount; i++)
		                {
		                    if (ctrlConfig->textMap[i].value == (int)readValue)
		                    {
		                        displayText = ctrlConfig->textMap[i].text;
		                        break;
		                    }
		                }

		                SetCtrlVal(targetPanel, ctrlConfig->ctrlId, displayText);
		                break;
		            }

		            default:
		                break;
		        }
		    }
		}
		//------------------------------------
		// MIL-STD-1553 BUS MONITOR MANAGEMENT
		//------------------------------------
		
		// TEST RECEIVE
		//MS1553_PrintBCStatus_Diag();
   		//Delay(0.5);                        // delay
		
		// Sleep only if no read/write operation was performed
		if ( MS1553_PerformedSomeOperations == 0 )
		{
			Delay(0.2);
		}
	}
	
	// Perform MIL-STD-1553 close operations
	MS1553Manager_BCClose();
	
	// Set thread status flag to not running
	MS1553Manager_Thread_Running = 0;

	// Log the termination of the thread
	LogWrite(LOG_EVENT, "IF_MIL_STD_1553 BC manager thread terminated" );
	
	
	SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_MS1553, 0); 
	
	// Set interface LED status to OFF
	SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_OFF );
	#endif

	return 0;	
}


/*********************************************************************************/
/* IfMS1553Manager_Start: start management of IF_MIL_STD_1553 interface          */
/*********************************************************************************/
int MS1553Manager_Start ( void )
{
	int	binary_state = 0, speed_state = 0;
	

    // Set the visible state of the switch (ON)
    SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_MS1553, 1);
	
	// Check if the thread is already running
	if ( MS1553Manager_Thread_Running == 0 )
	{
		// Reset thread variables
		MS1553Manager_Thread_Id   = 0;
		MS1553Manager_Thread_Exit = 0;	
		
		// Set the speed state (implementation is in setSpeed function)
		setSpeed(speed_state);
			

		// Schedule the BC manager thread to run in the default thread pool
		CmtScheduleThreadPoolFunctionAdv (  DEFAULT_THREAD_POOL_HANDLE,
											MS1553Manager_BCThread,
											NULL,
											THREAD_PRIORITY_IDLE,
											NULL,
											EVENT_TP_THREAD_FUNCTION_END,
											NULL,
											CmtGetCurrentThreadID(),
											&MS1553Manager_Thread_Id );
	}
	
	return 0;	
}

/*********************************************************************************/
/* IfMS1553Manager_Stop: stop management of IF_MIL_STD_1553 interface            */
/*********************************************************************************/
int MS1553Manager_Stop ( void )
{
	// Set the exit flag to signal the thread to terminate
	MS1553Manager_Thread_Exit = 1;
	

    // Set the visible state of the switch (ON)
    SetCtrlVal(mainHandle, PNL_MAIN_BINARYSWITCH_MS1553, 0);
	
	// Wait until the thread has fully terminated
	while ( MS1553Manager_Thread_Running != 0 )
	{
		// Introduce a small delay to avoid busy-waiting
		Delay(0.2);
	}
	
	return 0;
}