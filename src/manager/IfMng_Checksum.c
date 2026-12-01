#include "IfMng_Checksum.h"

const char         cChecksumAlgoStr[C_ALG_NUM][IF_MAX_SIZE_FIELD] = { VAL_SUM32 , VAL_SUM16 , VAL_SUM08 , VAL_CRC16 , VAL_CRC32 };
const unsigned int cChecksumAlgoVal[C_ALG_NUM]                 = {   C_SUM32 ,   C_SUM16 ,   C_SUM08 ,   C_CRC16 ,   C_CRC32 };	

void	*(*checkSumAlgTable[C_ALG_NUM])( unsigned char* input_data , int input_data_size ) = {
	&SUM32,
	&SUM16,
	&SUM08,
	&CRC16,
	&CRC32
};

/*****************************************************************************/
/* SUM32: return the unsigned short sum of input bytes    				     */
/*****************************************************************************/
void	*SUM32( unsigned char* input_data , int input_data_size ) {
    unsigned int sum = 0, i;
    
   	for ( i=0 ; i<input_data_size ; i++ )
	{
		sum = sum + (unsigned int)(input_data[i]);
	}
    return (void*)sum;
}

  				
/*****************************************************************************/
/* SUM16: return the unsigned short sum of input bytes                       */
/*****************************************************************************/
void	*SUM16 ( unsigned char* input_data , int input_data_size )
{
	int            i;
	unsigned short sum=0;

	for ( i=0 ; i<input_data_size ; i++ )
	{
		sum = sum + (unsigned short)(input_data[i]);
	}
	
	return (void*)sum;
}

/*****************************************************************************/
/* SUM08: return the unsigned short sum of input bytes    				     */
/*****************************************************************************/
void	*SUM08 ( unsigned char* input_data , int input_data_size )
{
	unsigned char sum = 0, i;
    
   	for ( i=0 ; i<input_data_size ; i++ )
	{
		sum = sum + input_data[i];
	}
    return (void*)sum;
}

/**************************************************************************************/
/* CRC16: return the unsigned short CRC16/MODBUS of input bytes    				      */
/**************************************************************************************/
void	*CRC16 ( unsigned char* input_data , int input_data_size )
{
	unsigned short crc = 0xFFFF;
	
	for (size_t i = 0; i < input_data_size; i++) {
	    crc ^= (unsigned short)input_data[i];
	
	    for (int j = 0; j < 8; j++) {
	        if (crc & 0x0001) {
	            crc >>= 1;
	            crc ^= 0xA001;
	        } else {
	            crc >>= 1;
	        }
	    }
	}
	
	return (void*)crc;
}

/**************************************************************************************/
/* CRC32: return the unsigned short CRC32 of input bytes	    				      */
/**************************************************************************************/
void	*CRC32 ( unsigned char* input_data , int input_data_size ) {
   unsigned int crc = 0xFFFFFFFF;
    
    for (unsigned int i = 0; i < input_data_size; i++) {
        crc ^= input_data[i];
        
        for (int j = 0; j < 8; j++) {
            unsigned int mask = -(crc & 1);
            crc = (crc >> 1) ^ (0xEDB88320 & mask);
        }
    }
    
    return (void*)(crc ^ 0xFFFFFFFF);
}
