#include "mng_SharedMemory.h"
#include "drv_SharedMemory.h"
#include "mng_Xml.h"

#include "cvixml.h"
#include <stdlibex.h>
#include <formatio.h>
#include <utility.h>
#include "GUI.h" 


		//---------------
		//   UTILITIES   
		//---------------


/*****************************************************************************/
/* Get_Signal_Index: from signal name to ShMem.SIGNAL[] index;               */
/*                   if name does not exist return -1                        */
/*****************************************************************************/
int Get_Signal_Index ( char* signal_name )
{
	int i;
	
	for ( i=0 ; i<ShMem.NumSignals ; i++ )
	{
		if ( strcmp(ShMem.SIGNAL[i].name,signal_name) == 0 )
		{
			return i;    // found
		}
	}

	return -1;    // not found
}


/*************************************************************************************/
/* ConvertAsciiToBytes: converts ASCII hex (ex.: "FF 11 22", len=3) to byte values */
/*                 (ex.: 0xFF 0x11 0x22); out_data is allocated inside this function */
/*************************************************************************************/
void ConvertAsciiToBytes ( char*           input_string ,    // with spaces, no "0x"
                           unsigned char** out_data     ,
                           unsigned int*   out_data_len )
{
	int  i, temp_val=0;
	char single_byte[3]="";

	// init output parameters
	*out_data     = NULL;
	*out_data_len = ( strlen(input_string) + 1 ) / 3;

	if ( *out_data_len > 0 )
	{
		// allocate and fill data buffer
		*out_data = (unsigned char*)malloc ( (*out_data_len) * sizeof(unsigned char) );
		memset ( *out_data , 0x00 , ((*out_data_len) * sizeof(unsigned char)) );
	
		for ( i=0 ; i<(*out_data_len) ; i++ )
		{
			// copy each byte
			memcpy ( single_byte , &(input_string[i*3]) , 2 );
			
			// "FF" ---> 0xFF
			sscanf ( single_byte , "%x" , &temp_val );
			(*out_data)[i] = (unsigned char)temp_val;
		}
	}
}




/*************************************************************************************/
/* ConvertBytesToAscii: converts byte values (ex.: 0xFF 0x11 0x22) to ASCII hex      */
/*              (ex.: "FF 11 22", len=3); output_string shall be already allocated   */
/*************************************************************************************/
void ConvertBytesToAscii ( unsigned char*  input_data     ,
                           unsigned int    input_data_len ,
                           char*           output_string  )    // with spaces, no "0x"
{
	int  i;
	char single_byte[3]="";

	for ( i=0 ; i<input_data_len ; i++ )
	{
		// 0xFF ---> "FF"
		sprintf ( single_byte , "%02x" , input_data[i] );

		// copy each byte
		memcpy ( &(output_string[i*3]) , single_byte , 2 );
		
		if ( i == (input_data_len-1) )
		{
			// string terminator
			output_string[(i*3)+2] = '\0';
		}
		else
		{
			// space
			output_string[(i*3)+2] = ' ';
		}
	}
}


/**************************************************************************************/
/* CompareAsciiBuffers: compares two ASCII data buffers (ex.: "FF 11 22") and returns */
/*                      0 if equal, -1 if not equal; "XX" bytes are ignored           */
/**************************************************************************************/
int CompareAsciiBuffers ( char* data1 , char* data2 , char* tolerance )
{	
	int  i, len, num_bytes, compare_res;
	char single_byte1[3] = { 0x00 };
	char single_byte2[3] = { 0x00 };
	char tol[3] = { 0x00 };
	int	hex1, hex2, tolHex = 0;
	
	// verify that lenght is the same
	len = strlen(data1);
	
	if ( len != strlen(data2) )
	{
		// different lenght ---> different buffers
		return -1;
	}	
	
	// now len contains the lenght of both buffers
	num_bytes = ( len + 1 ) / 3;	
	
	// default: buffers are equal
	compare_res = 0;
	
	for ( i=0 ; i<num_bytes ; i++ )
	{
		// copy each byte
		memcpy ( single_byte1 , &(data1[i*3]) , 2 );
		memcpy ( single_byte2 , &(data2[i*3]) , 2 );
		if (strlen(tolerance))
			memcpy ( tol , &(tolerance[i*3]) , 2 );
		
		// convert to upper case
		StringUpperCase ( single_byte1 );
		StringUpperCase ( single_byte2 );
		
		hex1 = getHexValue(single_byte1[0], single_byte1[1], "0123456789ABCDEF");
		hex2 = getHexValue(single_byte2[0], single_byte2[1], "0123456789ABCDEF");
		if (strlen(tolerance))
			tolHex = getHexValue(tol[0], tol[1], "0123456789ABCDEF");
		
		if (    ( single_byte1[0] != 'X' ) && ( single_byte1[1] != 'X' )
		     && ( single_byte2[0] != 'X' ) && ( single_byte2[1] != 'X' ) )
		{
			if (    ( hex1 <  hex2 - tolHex || hex1 >  hex2 + tolHex )		)
			{
				// buffers are different
				compare_res = -1;
			}
		}
	}	
	
	return compare_res;	
}


		//--------------------------
		//   SHARED MEMORY ACCESS   
		//--------------------------


/***************************************************************************/
/* ShMem_SetBit: on shared memory set a discrete on ("1") / off ("0");     */
/*               returns NOT_EXECUTED for invalid input, otherwise SUCCESS */
/***************************************************************************/



/* Old implementation using mask to extract the proper bit from the saved byte, current implementation uses 1 byte for each bit so there is no need to use the mask.

int ShMem_SetBit ( int sig_index , char inp_status )
{	
	int           res      = EXECUTED_SUCCESS;
	unsigned char CurrByte = 0x00;
	unsigned char  NewByte = 0x00;
	unsigned char     Mask = 0x00;				//_AM_
		
	// get current byte from shared memory 
	IfShMem_Read ( &CurrByte , ShMem.SIGNAL[sig_index].address , 1 );	
	
	// compute new byte value
	if ( inp_status == '1' )
	{
		// turn bit on	
		//NewByte = CurrByte |  ShMem.SIGNAL[sig_index].mask;		//_AM_
		Mask = (unsigned char)ShMem.SIGNAL[sig_index].mask;			//_AM_
		
		NewByte = CurrByte | Mask;									//_AM_
		NewByte = CurrByte;
	 	// write new byte value on shared memory
	 	IfShMem_Write ( &NewByte , ShMem.SIGNAL[sig_index].address , 1 , SM_SEND );
	}	
	else if ( inp_status == '0' )
	{
		// turn bit off
		NewByte = CurrByte & ~ShMem.SIGNAL[sig_index].mask;

	 	// write new byte value on shared memory
	 	IfShMem_Write ( &NewByte , ShMem.SIGNAL[sig_index].address , 1 , SM_SEND );
	}
	else
	{
		// invalid input
		res = NOT_EXECUTED;
	}	
	
	return res;	
}
*/

int ShMem_SetBit(int sig_index, char inp_status)
{
    int res = EXECUTED_SUCCESS;
    unsigned char newByte;

    if (inp_status == '1')
    {
        newByte = 0x01U;
    }
    else if (inp_status == '0')
    {
        newByte = 0x00U;
    }
    else
    {
        res = NOT_EXECUTED;
    }

    if (res == EXECUTED_SUCCESS)
    {
        IfShMem_Write(&newByte, ShMem.SIGNAL[sig_index].address, 1, SM_SEND);
    }

    return res;
}


/**********************************************************************************/
/* ShMem_GetBit: from shared memory get value of a discrete on ("1") / off ("0"); */
/*               and put it in out_status; returns:                               */
/*                   NOT_EXECUTED for invalid input                               */
/*                   SUCCESS      if read value is equal to exp_status            */
/*                   FAULT        if read value is not equal to exp_status        */
/**********************************************************************************/
int ShMem_GetBit ( int sig_index , char* exp_status , char* out_status )
{
	int           res      = EXECUTED_SUCCESS;
	unsigned char CurrByte = 0x0; 

	// get current byte on shared memory 
 	IfShMem_Read ( &CurrByte , ShMem.SIGNAL[sig_index].address, 1 );
	if ( (CurrByte & ShMem.SIGNAL[sig_index].mask) == ShMem.SIGNAL[sig_index].mask )
	{	
		out_status[0] = '1';
	}
	else
	{
		out_status[0] = '0';
	}
	
	if ( CurrByte == 1 )
	{	
		out_status[0] = '1';
	}
	else
	{
		out_status[0] = '0';
	}
	 	
 	// compare read value with the expected one (if any)
 	if ( exp_status != NULL )
 	{
 		if ( out_status[0] != exp_status[0] )
 		{
			res = EXECUTED_FAULT;
		}
	}	
	
	return res;	
}


/******************************************************************************/
/* ShMem_SetBuffer: on shared memory set a signal buffer (ascii: "FF F5 01"); */
/*                  returns NOT_EXECUTED for invalid input, otherwise SUCCESS */
/******************************************************************************/


int ShMem_SetBuffer(int sig_index, char* inp_buffer)
{
    int res = EXECUTED_SUCCESS;

    unsigned int data_buf_len = 0;
    unsigned char* data_buf = NULL;

    unsigned int full_len;
    unsigned int addr;

    unsigned char zeros[64] = {0};

    unsigned int left;
    unsigned int a;
    unsigned int chunk;
    unsigned int i;

    unsigned char readback[64] = {0};

    int mismatch = 0;

    /* ============================================================
     * DIAGNOSTIC 1 - INPUT VALIDATION
     * ============================================================ */

    if (inp_buffer == NULL)
    {
        DebugPrintf("[SHMEM ERROR] Input buffer is NULL\n");
        return EXECUTED_FAULT;
    }

    full_len = ShMem.SIGNAL[sig_index].num_bytes;
    addr     = ShMem.SIGNAL[sig_index].address;

    DebugPrintf("\n========== SHMEM SET BUFFER ==========\n");

    DebugPrintf("[SHMEM] Signal index : %d\n", sig_index);
    DebugPrintf("[SHMEM] Address      : 0x%04X\n", addr);
    DebugPrintf("[SHMEM] Config size  : %u bytes\n", full_len);
    DebugPrintf("[SHMEM] ASCII input  : '%s'\n", inp_buffer);
    DebugPrintf("[SHMEM] ASCII length : %u\n",
           (unsigned int)strlen(inp_buffer));

    /* ============================================================
     * DIAGNOSTIC 2 - ASCII CONVERSION
     * ============================================================ */

    ConvertAsciiToBytes(inp_buffer, &data_buf, &data_buf_len);

    DebugPrintf("[SHMEM] Converted bytes : %u\n", data_buf_len);

    if (data_buf_len > 0 && data_buf == NULL)
    {
        DebugPrintf("[SHMEM ERROR] Conversion allocation failed\n");
        return EXECUTED_FAULT;
    }

    if (data_buf != NULL)
    {
        DebugPrintf("[SHMEM] Converted data : ");

        for (i = 0; i < data_buf_len; i++)
        {
            DebugPrintf("%02X ", data_buf[i]);
        }

        DebugPrintf("\n");
    }

    /* ============================================================
     * DIAGNOSTIC 3 - SIZE VALIDATION
     * ============================================================ */

    if (full_len == 0 || data_buf_len > full_len)
    {
        DebugPrintf("[SHMEM ERROR] Invalid signal size\n");
        DebugPrintf("[SHMEM ERROR] Config=%u Input=%u\n",
               full_len, data_buf_len);

        if (data_buf != NULL)
            free(data_buf);

        return EXECUTED_FAULT;
    }

    /* ============================================================
     * DIAGNOSTIC 4 - CLEAR SHARED MEMORY
     * ============================================================ */

    DebugPrintf("[SHMEM] Clearing address 0x%04X (%u bytes)\n",
           addr, full_len);

    left = full_len;
    a = addr;

    while (left > 0)
    {
        chunk = (left > sizeof(zeros)) ?
                sizeof(zeros) : left;

        IfShMem_Write(zeros, a, chunk, SM_SEND);

        a += chunk;
        left -= chunk;
    }

    /* ============================================================
     * DIAGNOSTIC 5 - WRITE CONVERTED DATA
     * ============================================================ */

    if (data_buf_len > 0)
    {
        DebugPrintf("[SHMEM] Writing %u bytes at 0x%04X\n",
               data_buf_len, addr);

        IfShMem_Write(data_buf,
                      addr,
                      data_buf_len,
                      SM_SEND);
    }

    /* ============================================================
     * DIAGNOSTIC 6 - READBACK VERIFICATION
     * ============================================================ */

    /*
     * Readback uses chunks of 64 bytes to avoid
     * overflowing the diagnostic buffer.
     */

    left = full_len;
    a = addr;
    i = 0;

    while (left > 0)
    {
        unsigned int j;
        unsigned int offset = a - addr;

        chunk = (left > sizeof(readback)) ?
                sizeof(readback) : left;

        memset(readback, 0xFF, sizeof(readback));

        IfShMem_Read(readback, a, chunk);

        DebugPrintf("[SHMEM] READBACK 0x%04X : ", a);

        for (j = 0; j < chunk; j++)
        {
            unsigned char expected;

            if ((offset + j) < data_buf_len)
                expected = data_buf[offset + j];
            else
                expected = 0x00;

            DebugPrintf("%02X ", readback[j]);

            if (readback[j] != expected)
            {
                mismatch = 1;

                DebugPrintf("[MISMATCH expected=%02X] ",
                       expected);
            }
        }

        DebugPrintf("\n");

        a += chunk;
        left -= chunk;
    }

    /* ============================================================
     * DIAGNOSTIC 7 - FINAL RESULT
     * ============================================================ */

    if (mismatch)
    {
        DebugPrintf("[SHMEM ERROR] READBACK MISMATCH\n");
        res = EXECUTED_FAULT;
    }
    else
    {
        DebugPrintf("[SHMEM OK] Write verified successfully\n");
    }

    DebugPrintf("======================================\n\n");

    if (data_buf != NULL)
        free(data_buf);

    return res;
}





/********************************************************************************/
/* ShMem_GetBuffer: from shared memory get a signal buffer (ascii: "FF F5 01"); */
/*                  and put it in out_buffer; returns:                          */
/*                      NOT_EXECUTED for invalid input                          */
/*                      SUCCESS      if read value is equal to exp_status       */
/*                      FAULT        if read value is not equal to exp_status   */
/********************************************************************************/
int ShMem_GetBuffer ( int sig_index , char* exp_buffer , char* out_buffer , char* tolerance )
{
	int            res 			= EXECUTED_SUCCESS;
	int            CompareRes   = 0;
	unsigned char* data_buf     = NULL;	 	
	 	
 	// the number of bytes to read is the length of the expected buffer
 	//unsigned int data_buf_len = ( strlen(exp_buffer) + 1 ) / 3;        // ex.: ASCII "FF F5 00 01 02" ---> len=5	 	

	// allocate hex data buffer
	data_buf = (unsigned char*)malloc ( ShMem.SIGNAL[sig_index].num_bytes * sizeof(unsigned char) );
	memset ( data_buf , 0x00 , ( ShMem.SIGNAL[sig_index].num_bytes * sizeof(unsigned char) ) );
 	
 	// get current data (hex) on shared memory
 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address , ShMem.SIGNAL[sig_index].num_bytes );	
 	
 	// convert read data to ASCII format
	ConvertBytesToAscii ( data_buf , ShMem.SIGNAL[sig_index].num_bytes , out_buffer );	 	
	 	
 	// compare output buffer with the expected one (if any)
 	if ( exp_buffer != NULL )
 	{
	 	if ( CompareAsciiBuffers ( exp_buffer , out_buffer , tolerance) < 0 )
	 	{
			res = EXECUTED_FAULT;
		}
	}
	
	free ( data_buf );	
	
	return res;	
}


		//--------------------------------------
		//   SHARED MEMORY INTERFACE COMMANDS   
		//--------------------------------------


/*****************************************************************************/
/* ShMem_SignalSet: write input data for an input signal on shared memory    */
/*****************************************************************************/
int ShMem_SignalSet ( char* input_signame , char* input_data)
{	
	int sig_index , res;	
	
	// get ShMem.SIGNAL index from signal name
	sig_index = Get_Signal_Index ( input_signame );
	
	if ( sig_index < 0 )
	{
		
		sprintf  ( log_buffer , "ShMem_SignalSet: ATTENTION !!! The name of signal %s not found\n" , input_signame );
			LogWrite(LOG_EVENT, log_buffer );		
		
		// signal name not found in ShMem.SIGNAL
		res = NOT_EXECUTED;		
	}
	else
	{		
		unsigned char data_buf[8] = { 0x00 };    // contains the raw data to write on shared memory

		// default: ok
		res = EXECUTED_SUCCESS;		
		
		// set input data according to signal type
		switch ( ShMem.SIGNAL[sig_index].type )
		{
			case C_SHMEM_TYPE_BIT:        // bit (for discrete I/O)
				res = ShMem_SetBit ( sig_index , input_data[0] );    //data: first byte is '0' or '1'
			break;
		
			case C_SHMEM_TYPE_S08:        // signed char (1 byte)
			{
				char input_value = (char)(atoi(input_data));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_S16:        // signed short int (2 bytes, little endian)
			{
				short int input_value = (short int)(atoi(input_data));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_S32:        // signed int (4 bytes, little endian)
			{
				int input_value = (int)(atoi(input_data));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
			
			case C_SHMEM_TYPE_S64:        // unsigned long long int (8 bytes, little endian)
			{
				long long int input_value = strtoll(input_data, NULL, 10);
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_FLG:        // flag (byte 0/1)
			{
				unsigned char input_value = (unsigned char)(strtoul(input_data, NULL, 10));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_U08:        // unsigned char (1 byte)
			{
				unsigned char input_value = (unsigned char)(strtoul(input_data, NULL, 10));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_U16:        // unsigned short int (2 bytes, little endian)
			{
				unsigned short int input_value = (unsigned short int)(strtoul(input_data, NULL, 10));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_U24:        // unsigned int (3 bytes, little endian)
			case C_SHMEM_TYPE_U32:        // unsigned int (4 bytes, little endian)
			{
				unsigned int input_value = (unsigned int)(strtoul(input_data, NULL, 10));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
			
			case C_SHMEM_TYPE_U64:        // unsigned int (4 bytes, little endian)
			{
				unsigned long long int input_value = strtoull(input_data, NULL, 10);
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_FLT:        // float (32 bit)
			{
				float input_value = (float)(atof(input_data));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_DBL:        // double (64 bit)
			{
				double input_value = (double)(strtod(input_data, NULL));
				
				memcpy ( data_buf , &input_value , ShMem.SIGNAL[sig_index].num_bytes );
				
			 	IfShMem_Write ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			}
			break;
		
			case C_SHMEM_TYPE_STR:        // ASCII string
			 	IfShMem_Write ( input_data , ShMem.SIGNAL[sig_index].address , ShMem.SIGNAL[sig_index].num_bytes , SM_SEND );
			break;
		
			case C_SHMEM_TYPE_BUF:        // hex buffer
				res = ShMem_SetBuffer ( sig_index , input_data );    // "FF F5 00 01 02"
			break;
		
			default:
				// invalid signal type
				res = NOT_EXECUTED;
			break;
		}
	}	
	
	return res;	
}

		
/*****************************************************************************/
/* ShMem_SignalGet: read data for an input signal from shared memory         */
/*****************************************************************************/
int ShMem_SignalGet ( char* input_signame , char* expected_data , char* output_data , char* tolerance, unsigned int waitForMs )
{	
	int 	sig_index , res, iTolerance = 0;
	float	fTolerance = 0;
	clock_t			start = 0, end = 0;
	double			elapsed_time = 0;
	
	// get ShMem.SIGNAL index from signal name
	sig_index = Get_Signal_Index ( input_signame );
	
	if ( sig_index < 0 )
	{
		// signal name not found in ShMem.SIGNAL
		res = NOT_EXECUTED;
	}
	else
	{		
		unsigned char data_buf[8] = { 0x00 };    // contains the raw data read from the shared memory		

		// default: ok
		
		start = clock();
		// set input data according to signal type
		do{
			res = EXECUTED_SUCCESS;		
			switch ( ShMem.SIGNAL[sig_index].type )
			{
				case C_SHMEM_TYPE_BIT:        // bit (for discrete I/O)
					res = ShMem_GetBit ( sig_index , expected_data , output_data );    //data: first byte is '0' or '1'
				break;
				
				case C_SHMEM_TYPE_S08:        // signed char (1 byte)
				{
					char out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%d" , (int)(out_value) );
					
					if ( expected_data != NULL )
					{
						char exp_value = (char)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
				
				case C_SHMEM_TYPE_S16:        // signed short int (2 bytes, little endian)
				{
					short int out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%d" , (int)(out_value) );
					
					if ( expected_data != NULL )
					{
						short int exp_value = (short int)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_S32:        // signed int (4 bytes, little endian)
				{
					int out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%d" , (int)(out_value) );
					
					if ( expected_data != NULL )
					{
						int exp_value = (int)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
				
				case C_SHMEM_TYPE_S64:        // unsigned long long int (8 bytes, little endian)
				{
					long long int out_value=0;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%lld" , out_value );
					
					if ( expected_data != NULL )
					{
						long long int exp_value = strtoll(expected_data, NULL, 10);
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_FLG:        // flag (byte 0/1)
				{
					unsigned char out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%d" , (int)(out_value) );
					
					if ( expected_data != NULL )
					{
						unsigned char exp_value = (unsigned char)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_U08:        // unsigned char (1 byte)
				{
					unsigned char out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%u" , (unsigned char)(out_value) );
					
					if ( expected_data != NULL )
					{
						unsigned char exp_value = (unsigned char)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_U16:        // unsigned short int (2 bytes, little endian)
				{
					unsigned short int out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%u" , (unsigned short)(out_value) );
					
					if ( expected_data != NULL )
					{
						unsigned short int exp_value = (unsigned short int)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_U24:        // unsigned int (3 bytes, little endian)
				case C_SHMEM_TYPE_U32:        // unsigned int (4 bytes, little endian)
				{
					unsigned int out_value=0;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%u" , (unsigned int)(out_value) );
					
					if ( expected_data != NULL )
					{
						unsigned int exp_value = (unsigned int)(atoi(expected_data));
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
				
				case C_SHMEM_TYPE_U64:        // unsigned long long int (8 bytes, little endian)
				{
					unsigned long long int out_value=0;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%llu" , out_value );
					
					if ( expected_data != NULL )
					{
						unsigned long long int exp_value = strtoull(expected_data, NULL, 10);
						if (tolerance && strlen(tolerance))
							iTolerance = atoi(tolerance);
						
						if ( out_value < exp_value - iTolerance || out_value > exp_value + iTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_FLT:        // float (32 bit)
				{
					float out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
					
					sprintf ( output_data , "%f" , out_value );
					
					if ( expected_data != NULL )
					{
						float exp_value = (float)(atof(expected_data));
						if (tolerance && strlen(tolerance))
							fTolerance = atof(tolerance);
						
						if ( out_value < exp_value - fTolerance || out_value > exp_value + fTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_DBL:        // double (64 bit)
				{
					double out_value;
					
				 	IfShMem_Read ( data_buf , ShMem.SIGNAL[sig_index].address + 1 , ShMem.SIGNAL[sig_index].num_bytes );
	
					memcpy ( &out_value , data_buf , ShMem.SIGNAL[sig_index].num_bytes );
	
					sprintf ( output_data , "%f" , out_value );
					
					if ( expected_data != NULL )
					{
						double exp_value = (double)(atof(expected_data));
						if (tolerance && strlen(tolerance))
							fTolerance = atof(tolerance);
						
						if ( out_value < exp_value - fTolerance || out_value > exp_value + fTolerance )
						{
							res = EXECUTED_FAULT;
						}
					}
				}
				break;
			
				case C_SHMEM_TYPE_STR:        // ASCII string
				 	IfShMem_Read ( output_data , ShMem.SIGNAL[sig_index].address , ShMem.SIGNAL[sig_index].num_bytes );
					
					if ( expected_data != NULL )
					{
						if ( strcmp(output_data,expected_data) != 0 )
						{
							res = EXECUTED_FAULT;
						}
					}
				break;
			
				case C_SHMEM_TYPE_BUF:        // hex buffer
					res = ShMem_GetBuffer ( sig_index , expected_data , output_data , tolerance );    // "FF F5 00 01 02"
				break;
			
				default:
					// invalid signal type
					res = NOT_EXECUTED;
				break;
			}	
			end = clock();
			elapsed_time = (double)(end - start) / CLOCKS_PER_SEC * 1000 ;
		}	while ( res != EXECUTED_SUCCESS && elapsed_time < waitForMs );
	}	
	
	return res;	
}

		
		//---------------------------------
		//   SIGNALS XML FILE MANAGEMENT
		//---------------------------------


/*****************************************************************************/
/* ShMem_LoadSignals: read XML file and fill shared memory signals struct    */
/*****************************************************************************/
int ShMem_LoadSignals ( char* inputXmlFile )
{
	
	int  res = EXECUTED_SUCCESS;
   	char ShMemFile[MAX_PATHNAME_LEN] = "";		
	const char	defaultValue[9] = "00000000";

	// free previously allocated resources
	ShMem_Deallocate();	
	
	if ( inputXmlFile[0] == '\0' )
	{
		// input file name not specified: load the file specified in CFG_FILE_NAME
		GetPrivateProfileString ( "FILES" , "ShMemFile" , "" , ShMemFile , sizeof(ShMemFile) , CFG_FILE_NAME );
	}
	else
	{
		strcpy ( ShMemFile , inputXmlFile );
	}
	
	// load test file
	res = Xml_LoadShMemSignals ( ShMemFile , &ShMem );
	
	for (int sh_i = 0; sh_i < ShMem.NumSignals; sh_i++)
		if (strlen(ShMem.SIGNAL[sh_i].defaultValue))
			ShMem_SignalSet(ShMem.SIGNAL[sh_i].name, ShMem.SIGNAL[sh_i].defaultValue);
		else
			ShMem_SignalSet(ShMem.SIGNAL[sh_i].name, defaultValue);

	// store last successfully loaded shared memory signals file
	if ( res == EXECUTED_SUCCESS )
	{
		strcpy ( Last_ShMemFile , ShMemFile );
	}
	
	return res;	
}


/*****************************************************************************/
/* ShMem_Deallocate: free shared memory signals struct allocated memory      */
/*****************************************************************************/
void ShMem_Deallocate ( void )
{
	if ( ShMem.SIGNAL != NULL )
	{
		free ( ShMem.SIGNAL );
		
		ShMem.SIGNAL = NULL;
	}	

	ShMem.NumSignals = 0;
}


/*****************************************************************************/
/* ShMem_SetAllDiscreteIO: set all discrete IO (type=BIT) to '0' or '1'      */
/*****************************************************************************/
int ShMem_SetAllDiscreteIO ( char* value )
{	
	int           res = EXECUTED_SUCCESS , sig_i;
	unsigned char byte_value;	
	
	//'0', '1'
	byte_value = value[0];

	for ( sig_i=0 ; sig_i<ShMem.NumSignals ; sig_i++ )
	{
		if ( ShMem.SIGNAL[sig_i].type == C_SHMEM_TYPE_BIT )
		{
			if ( ShMem_SetBit(sig_i,byte_value) != EXECUTED_SUCCESS )
			{
				res = EXECUTED_FAULT;
			}
		}
	}	

	return res;
}

const char* GetSignalNameByAddress(const tSharedMemory* shmem, unsigned int searchAddress)
{
    if (!shmem || !shmem->SIGNAL || shmem->NumSignals == 0)
        return NULL;  // invalid input

    for (unsigned int i = 0; i < shmem->NumSignals; i++)
    {
        if (shmem->SIGNAL[i].address == searchAddress)
        {
            return shmem->SIGNAL[i].name;  // found match
        }
    }

    return NULL; // not found
}

