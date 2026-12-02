#define _ARC_DEFINE_
#include "Data_Manager.h"
#include <userint.h>
#include <ansi_c.h>
#include <utility.h>
#include <stdio.h>
#include <stdlib.h>


int		        num_field	                            =   0;  //2//11//16//3
int 			tst_data_input[LENGTH_DATA_TEST_INT]	= 	DATA_TEST;
int 			tst_data_output[LENGTH_DATA_TEST_INT]	= 	DATA_TEST;
int 			tst_data_diff[LENGTH_DATA_TEST_INT]		= 	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int				tst_dbBinaryCheck[LENGTH_DATA_TEST_INT]	=	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int 			tst_dbBinaryCheck[LENGTH_DATA_TEST_INT];
unsigned int    tst_dbBinary[LENGTH_DATA_TEST_INT];
unsigned char   tst_mean_abs_errore=0;
unsigned char   tst_errore[LENGTH_DATA_TEST_INT] 		=	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
char			tst_Bit32[LENGTH_DATA_TEST_INT]	 		=	{1,0,0,0,0,0,1,1,0,1,0,0,0,0,1,0,1,0,1,1,1,1,0,0,1,0,0,1,0,1,1,1,0,0,1,0,0,1,0,1,1,1,1,1,1,0,0,1,0,1,0,0,1,0,0,0,0,1,1,1,1,0,1,1,0,0,1,1,1,1,0,1,0,0,0,1,1,1,1,1,1,0,0,0,0,1,1,1,0,0,1,0,0,0,0,1,0,1,0,0};
char			tst_Bit16[LENGTH_DATA_TEST_INT]	 		= 	{1,0,0,0,0,0,1,1,0,1,0,0,0,0,1,0,1,0,1,1,1,1,0,0,1,0,0,1,0,1,1,1,0,0,1,0,0,1,0,1,1,1,1,1,1,0,0,1,0,1,0,0,1,0,0,0,0,1,1,1,1,0,1,1,0,0,1,1,1,1,0,1,0,0,0,1,1,1,1,1,1,0,0,0,0,1,1,1,0,0,1,0,0,0,0,1,0,1,0,0};
char 			tst_BitsAt1[LENGTH_DATA_TEST_INT]		=	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
char			tst_TogglingBit32[LENGTH_DATA_TEST_INT]	= 	{0,1,1,1,1,1,0,0,1,0,1,1,1,1,0,1,0,1,0,0,0,0,1,1,0,1,1,0,1,0,0,0,1,1,0,1,1,0,1,0,0,0,0,0,0,1,1,0,1,0,1,1,0,1,1,1,1,0,0,0,0,1,0,0,1,1,0,0,0,0,1,0,1,1,1,0,0,0,0,0,0,1,1,1,1,0,0,0,1,1,0,1,1,1,1,0,1,0,1,1};
char			tst_TogglingBit16[LENGTH_DATA_TEST_INT]	= 	{0,1,1,1,1,1,0,0,1,0,1,1,1,1,0,1,0,1,0,0,0,0,1,1,0,1,1,0,1,0,0,0,1,1,0,1,1,0,1,0,0,0,0,0,0,1,1,0,1,0,1,1,0,1,1,1,1,0,0,0,0,1,0,0,1,1,0,0,0,0,1,0,1,1,1,0,0,0,0,0,0,1,1,1,1,0,0,0,1,1,0,1,1,1,1,0,1,0,1,1};

const int 		xml_selArinc429Coding					=	1;	//1, if BNR; 2, if BCD; 3, if Mixed format; 4, if Discrete Data Format;

const double	xml_maxRangeValue						=	1;  //LENGTH_DATA_TEST_INT;
const double	xml_minRangeValue						=	-1; //-1*(LENGTH_DATA_TEST_INT-1);
const int 		xml_fractionalLength					=	4;
const int 		xml_data_type							= 	type_int16;
const int 		xml_bitStart							=	11;	// input_args_9
const int 		xml_bitLength							=	16;	//input_args_10
const int 		xml_dataType							=	1;	//input_args_11
double 	  		op_weightingVector[xml_max_numberOfBits];
double 	  		op_weightingTable [xml_max_numberOfBits];

double  max_double			=1;				// xml_maxRangeValue-xml_minRangeValue/2;
double  scaling				=1;				// pow(2,-5);
double 	tst_value_in		=0.03125;		// 1.00008;



const unsigned char BYTE_ZERO = 0x00;
const unsigned char BYTE_ONE  = 0x01;


int round(double number)
{
	return (number >= 0) ? (int)(number + 0.5) : (int)(number - 0.5);
}


///*********************************************************************************/
///* DMng_FromMagentaToArinc429_Start: start management of IF_DISCRETE_IO interface*/
///*********************************************************************************/
//int DMng_FromMagentaToArinc429_Start ( void )
//{
//
//	// only if not already started...
//	if ( DMngFromMagentaToArinc429_Thread_Running == 0 )
//	{
//
//		// ...reset thread variables...
//		DMngFromMagentaToArinc429_Thread_Id   = 0;
//		DMngFromMagentaToArinc429_Thread_Exit = 0;
//
//
//		// ...and start IF_DISCRETE_IO manager thread
//		CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          ,
//		                                   DMngFromMagentaToArinc429_Thread ,
//		                               	   NULL , THREAD_PRIORITY_IDLE         ,
//		                               	   NULL , EVENT_TP_THREAD_FUNCTION_END ,
//		                               	   NULL , CmtGetCurrentThreadID()      ,
//		                                   &DMngFromMagentaToArinc429_Thread_Id      );
//	}
//
//
//	return 0;
//
//}

char opBit(unsigned char 	_bitPos			,
		   unsigned char 	_data_type		,
		   void* 			_dataH			,
		   void* 			_dataL			,
		   unsigned char	type_operation
		  )
{
//********************************************************************/
	/*			INPUTS DESCRIPTION
	_bitPos			: the bit change is in the position _bitPos
	_data_type		: this is the input data type
	_dataH			: these are the 32 MSBs for a data input of 64
					bit, or the data input for input with length
					8,16,32
	_dataL			: these are the 32 LSBs for a data input of 64 bit,
	type_operation 	: 1, to choose bit "setBit"; 2, to choose "clearBit";
					  3, to choose toggling;
	*/
//********************************************************************/
	char 					locByte1	=0;//temporary data
	char 					locByte2	=0;//temporary data
	int  					loc2Bytes1	=0;//temporary data
	int  					loc2Bytes2	=0;//temporary data
	long int 				loc4Bytes1	=0;//temporary data
	long int 				loc4Bytes2	=0;//temporary data

	unsigned char 			locUByte1	=0;//temporary data
	unsigned char 			locUByte2	=0;//temporary data
	unsigned int  			locU2Bytes1	=0;//temporary data
	unsigned int  			locU2Bytes2	=0;//temporary data
	unsigned long int 		locU4Bytes1	=0;//temporary data
	unsigned long int 		locU4Bytes2	=0;//temporary data


	switch(_data_type)
	{
		case type_float:
		case type_double:
			if((_bitPos>64) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&loc4Bytes1,_dataL,4);
					
					if 		(type_operation==1)
					{
						loc4Bytes2=loc4Bytes1 |  (long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						loc4Bytes2=loc4Bytes1 & ~(long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						loc4Bytes2=loc4Bytes1 ^  (long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataL,&loc4Bytes2,4);
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&loc4Bytes1,_dataH,4);
					
					if 		(type_operation==1)
					{
						loc4Bytes2=loc4Bytes1  |  (long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						loc4Bytes2=loc4Bytes1  & ~(long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						loc4Bytes2=loc4Bytes1  ^  (long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataH,&loc4Bytes2,4);
				}
			}
		break;

		case type_int8:
			if(( _bitPos>8)|| (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locByte1,_dataH,1);
				if 		(type_operation==1)
				{
					locByte2=locByte1  |  (char)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					locByte2=locByte1  & ~(char)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					locByte2=locByte1  ^  (char)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&locByte2,1);
			}
		break;

		case type_int16:
			if(( _bitPos>16) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&loc2Bytes1,_dataH,2);
				
				if 		(type_operation==1)
				{
					loc2Bytes2=loc2Bytes1 |  (int)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					loc2Bytes2=loc2Bytes1 & ~(int)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					loc2Bytes2=loc2Bytes1 ^  (int)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&loc2Bytes2,2);
			}
		break;

		case type_int32:
			if(( _bitPos>32) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&loc4Bytes1,_dataH,4);
				
				if 		(type_operation==1)
				{
					loc4Bytes2=loc4Bytes1 |  (long int)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					loc4Bytes2=loc4Bytes1 & ~(long int)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					loc4Bytes2=loc4Bytes1 ^  (long int)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&loc4Bytes2,4);
			}
		break;

		case type_int64:
			if((_bitPos>64) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&loc4Bytes1,_dataL,4);
					
					if 		(type_operation==1)
					{
						loc4Bytes2=loc4Bytes1  |  (long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						loc4Bytes2=loc4Bytes1  & ~(long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						loc4Bytes2=loc4Bytes1  ^  (long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataL,&loc4Bytes2,4);
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&loc4Bytes1,_dataH,4);
					if 		(type_operation==1)
					{
						loc4Bytes2=loc4Bytes1 |  (long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						loc4Bytes2=loc4Bytes1 & ~(long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						loc4Bytes2=loc4Bytes1 ^  (long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataH,&loc4Bytes2,4);
				}
			}
		break;

		case type_uint8:
			if(( _bitPos>8)|| (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locUByte1,_dataH,1);
				
				if 		(type_operation==1)
				{
					locUByte2=locUByte1 |  (unsigned char)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					locUByte2=locUByte1 & ~(unsigned char)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					locUByte2=locUByte1 ^  (unsigned char)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&locUByte2,1);
			}
		break;

		case type_uint16:
			if(( _bitPos>16) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locU2Bytes1,_dataH,2);
				
				if 		(type_operation==1)
				{
					locU2Bytes2=locU2Bytes1 |  (unsigned int)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					locU2Bytes2=locU2Bytes1 & ~(unsigned int)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					locU2Bytes2=locU2Bytes1 ^  (unsigned int)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&locU2Bytes2,2);
			}
		break;

		case type_uint32:
			if(( _bitPos>32) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locU4Bytes1,_dataH,4);
				
				if(type_operation==1)
				{
					locU4Bytes2=locU4Bytes1 |  (unsigned long int)(1<<(_bitPos-1));
				}
				else if (type_operation==2)
				{
					locU4Bytes2=locU4Bytes1 & ~(unsigned long int)(1<<(_bitPos-1));
				}
				else if (type_operation==3)
				{
					locU4Bytes2=locU4Bytes1 ^  (unsigned long int)(1<<(_bitPos-1));
				}
				else
				{}
				
				memcpy(_dataH,&locU4Bytes2,4);
			}
		break;

		case type_uint64 :
			if(( _bitPos>64) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&locU4Bytes1,_dataL,4);
					
					if	(type_operation==1)
					{
						locU4Bytes2=locU4Bytes1 |  (unsigned long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						locU4Bytes2=locU4Bytes1 & ~(unsigned long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						locU4Bytes2=locU4Bytes1 ^  (unsigned long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataL,&locU4Bytes2,4);
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&locU4Bytes1,_dataH,4);
					
					if (type_operation==1)
					{
						locU4Bytes2=locU4Bytes1 |  (unsigned long int)(1<<(_bitPos-1));
					}
					else if (type_operation==2)
					{
						locU4Bytes2=locU4Bytes1 & ~(unsigned long int)(1<<(_bitPos-1));
					}
					else if (type_operation==3)
					{
						locU4Bytes2=locU4Bytes1 ^  (unsigned long int)(1<<(_bitPos-1));
					}
					else
					{}
					
					memcpy(_dataH,&locU4Bytes2,4);
				}
			}
		break;

		default:
		break;
	}
	return 0;
}

char whatsBit(unsigned char _bitPos	,
			  unsigned char _data_type,
			  void* _dataH			,
			  void* _dataL
			 )
{
//********************************************************************/
	/*			INPUTS DESCRIPTION
	_bitPos			: this is the bit position under reading
	_data_type		: this is the input data type
	_dataH			: these are the 32 MSBs for a data input of 64
					bit, or the data input for input with length
					8,16,32
	_dataL			: these are the 32 LSBs for a data input of 64 bit,
	*/
//********************************************************************/
	char 					locByte1	=0;//temporary data
	char 					locByte2	=0;//temporary data
	int  					loc2Bytes1	=0;//temporary data
	int  					loc2Bytes2	=0;//temporary data
	long int 				loc4Bytes1	=0;//temporary data
	long int 				loc4Bytes2	=0;//temporary data

	unsigned char 			locUByte1	=0;//temporary data
	unsigned char 			locUByte2	=0;//temporary data
	unsigned int  			locU2Bytes1	=0;//temporary data
	unsigned int  			locU2Bytes2	=0;//temporary data
	unsigned long int 		locU4Bytes1	=0;//temporary data
	unsigned long int 		locU4Bytes2	=0;//temporary data
	char 					outputBit	=0;//temporary data
	double					locD8Bytes1	=0;//temporary data
	double					locD8Bytes2	=0;//temporary data
	float					locF8Bytes1	=0;//temporary data
	float					locF8Bytes2	=0;//temporary data
	switch(_data_type)
	{
		case type_double:
			if((_bitPos>64) || (_bitPos<1))
				return -1;
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&loc4Bytes1,_dataL,4);
					loc4Bytes2=loc4Bytes1 & (1<<(_bitPos-1));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&loc4Bytes1,_dataH,4);
					loc4Bytes2=loc4Bytes1   & (1<<(_bitPos-1));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
			}
		break;

		case type_int8:
			if(( _bitPos>8)|| (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locByte1,_dataH,1);
				locByte2=locByte1   & (1<<(_bitPos-1));
				outputBit= (locByte2 >> (_bitPos-1)) & 0x01;
			}
		break;

		case type_int16:
			if(( _bitPos>16) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&loc2Bytes1,_dataH,2);
				loc2Bytes2=loc2Bytes1  & (1<<(_bitPos-1));
				outputBit= (loc2Bytes2 >> (_bitPos-1)) & 0x0001;
			}
		break;

		case type_int32:
			if(( _bitPos>32) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&loc4Bytes1,_dataH,4);
				loc4Bytes2=loc4Bytes1  & (1<<(_bitPos-1));
				outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
			}
		break;

		case type_int64:
			if((_bitPos>64) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&loc4Bytes1,_dataL,4);
					loc4Bytes2=loc4Bytes1   & (1<<(_bitPos-1));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&loc4Bytes1,_dataH,4);
					loc4Bytes2=loc4Bytes1  & (1<<(_bitPos-1-32));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
			}
		break;

		case type_uint8:
			if(( _bitPos>8)|| (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locUByte1,_dataH,4);
				locUByte2=locUByte1  & (1<<(_bitPos-1));
				outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x01;
			}
		break;

		case type_uint16:
			if(( _bitPos>16) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locU2Bytes1,_dataH,4);
				locU2Bytes2=locU2Bytes1  & (1<<(_bitPos-1));
				outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x0001;
			}
		break;

		case type_uint32:
			if(( _bitPos>32) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				memcpy(&locU4Bytes1,_dataH,4);
				locU4Bytes2=locU4Bytes1  & (1<<(_bitPos-1));
				outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
			}
		break;

		case type_uint64 :
			if(( _bitPos>64) || (_bitPos<1))
			{
				return -1;
			}
			else
			{
				if (_bitPos<=32)
				{
					memcpy(&locU4Bytes1,_dataL,4);
					locU4Bytes2=locU4Bytes1  & (1<<(_bitPos-1));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
				else if ((_bitPos>32) && (_bitPos<=64))
				{
					memcpy(&locU4Bytes1,_dataH,4);
					locU4Bytes2=locU4Bytes1  & (1<<(_bitPos-1-32));
					outputBit= (loc4Bytes2 >> (_bitPos-1)) & 0x00000001;
				}
			}
		break;

		default:
		break;
	}
	
	return outputBit;
}

/*int tst_opBit_whatsBit(void)
{
	char chk_test=0;
	char locBit=0;
	char index=0;
	char ch;
	
	printf("\n***********************************************************\n");
	chk_test=0;
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(10,type_int32,&tst_data_input[index],0) ;
		
		if (locBit==0)
		{
			opBit(10,type_int32,&tst_data_input[index],0,3);
			opBit(10,type_int32,&tst_data_input[index],0,2);
		}
		else if (locBit==1)
		{
			opBit(10,type_int32,&tst_data_input[index],0,3);
			opBit(10,type_int32,&tst_data_input[index],0,1);
		}
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		chk_test=chk_test+abs(tst_data_input[index]-tst_data_output[index]);
	}
	
	if 		(abs(chk_test)==0)
	{
		printf("TST FUNCTION 'opBit-togglingBit-clearbit\n and opBit-togglingBit-setbit'for bit 10:...........PASSED\n");
	}
	else if (abs(chk_test)>0)
	{
		printf("TST FUNCTION 'opBit-togglingBit-clearbit\n and opBit-togglingBit-setbit' for bit 10:......,NOT PASSED\n");
	}
	
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(4,type_int32,&tst_data_input[index],0,3);//TST->togglingBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(4,type_int32,&tst_data_input[index],0,3);//TST->togglingBit
	}

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		chk_test=chk_test+abs(tst_data_input[index]-tst_data_output[index]);
	}
	
	if 		(abs(chk_test)==0)
	{
		printf("TST FUNCTION 'opBit-togglingBit'for bit 4:..........PASSED\n");
	}
	else if (abs(chk_test)>0)
	{
		printf("TST FUNCTION 'opBit-togglingBit' for bit 4:......NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(32,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_Bit32[index]);
	}

	if (chk_test==0)
	{
		printf("TST FUNCTION 'whatsBit' for bit 32:.................PASSED\n");
	}
	else if (chk_test>0)
	{
		printf( "TST FUNCTION 'whatsBit' for bit 32:.............NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(16,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_Bit16[index]);
	}

	if (chk_test==0)
	{
		printf("TST FUNCTION 'whatsBit' for bit 16:.................PASSED\n");
	}
	else if (chk_test>0)
	{
		printf( "TST FUNCTION 'whatsBit' for bit 16:.............NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(32,type_int32,&tst_data_input[index],0,2);//TST->clearBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(32,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_errore[index]);
	}

	if 		(chk_test==0)
	{
		printf("TST FUNCTION 'opBit-clearBit' for bit 32:...........PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION  'opBit-clearBit' for bit 32:......NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------

	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(16,type_int32,&tst_data_input[index],0,2);//TST->clearBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(16,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_errore[index]);
	}

	if 		(chk_test==0)
	{
		printf("TST FUNCTION 'opBit-clearBit' for bit 16:...........PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION  'opBit-clearBit' for bit 16:.......NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------

	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(32,type_int32,&tst_data_input[index],0,1);//TST->setBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(32,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_BitsAt1[index]);
	}

	if 		(chk_test==0)
	{
		printf("TST FUNCTION 'opBit-setBit' for bit 32:.............PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION  'opBit-setBit'for bit 32:.........NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------

	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(16,type_int32,&tst_data_input[index],0,1);//TST->setBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(16,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_BitsAt1[index]);
	}

	if (chk_test==0)
	{
		printf("TST FUNCTION 'opBit-setBit' for bit 16:.............PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION 'opBit-setBit'for bit 16:..........NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(32,type_int32,&tst_data_input[index],0,2);//TST->clearBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(32,type_int32,&tst_data_input[index],0,3);//TST->togglingBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(32,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_BitsAt1[index]);
	}

	if (chk_test==0)
	{
		printf("TST FUNCTION 'opBit-togglingBit' for bit 32:........PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION 'opBit-togglingBit' for bit 32:....NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------
	chk_test=0;

	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		opBit(16,type_int32,&tst_data_input[index],0,3);//TST->togglingBit
	}
	
	for(index=0; index<LENGTH_DATA_TEST_INT; index=index+1)
	{
		locBit=whatsBit(16,type_int32,&tst_data_input[index],0) ;
		chk_test=chk_test+ abs(locBit - tst_errore[index]);
	}

	if (chk_test==0)
	{
		printf("TST FUNCTION 'opBit-togglingBit' for bit 16:........PASSED\n");
	}
	else if (chk_test>0)
	{
		printf("TST FUNCTION 'opBit-togglingBit' for bit 16:....NOT PASSED\n");
	}
//----------------------------------------------------------------------------------------------

	printf("\n***********************************************************\n");
	printf("\nPress any key to continue...\n");
	scanf("%c",&ch);
	
	return 0;
}*/

// prototypes
int  xToBNR( unsigned int    _xml_selArinc429Coding,// input_args_1
			  unsigned int    _xml_numberOfBits     ,// input_args_2
			  char  _data_PosSignBit		,
			  char  _data_SelSetSignBit	,//this is to choose the select mode of sign bit:
			  //	- if 1 then loc_sign_bit	= _xml_numberOfBits+1;
			  // - if 2 then loc_sign_bit	= _data_PosSignBit
			  unsigned int    _xml_maxRangeValue    ,// input_args_3
			  unsigned int    _xml_minRangeValue    ,// input_args_4
			  unsigned int    _xml_fractionalLength ,// input_args_5
			  unsigned int    _xml_bitStart		    ,// input_args_9
			  unsigned int    _xml_bitLength	    ,//input_args_10
			  unsigned int    _xml_dataType		    ,//input_args_11
			  void*  _op_weightingVector   ,// input_args_6
			  void*  _op_weightingTable,// input_args_7
			  void*  _data_input		    ,// input_args_8
			  void*  _data_output
			)
{

	/***********************************************************************************
	//input_args_1:  	xml_selArinc429Coding
	//input_args_2:  	xml_numberOfBits
	//input_args_3:  	xml_maxRangeValue
	//input_args_4:  	xml_minRangeValue
	//input_args_5:  	xml_fractionalLength
	//input_args_9:		xml_bitStart
	//input_args_10:	xml_bitLength
	//input_args_11:	xml_dataType
	//        OPERATIVE PARAMETERS
	//input_args_6:  	op_weightingVector
	//input_args_7:  	op_weightingTable
	//           DATA INPUT
	//input_args_8:  data_input
	***********************************************************************************/
	char					loc_sign_bit			=0;
	char 					locByte1				=0;//temporary data
	char 					locByte2				=0;//temporary data
	short int				loc2Bytes1				=0;//temporary data
	short int				loc2Bytes2				=0;//temporary data
	long int 				loc4Bytes1				=0;//temporary data
	long int 				loc4Bytes2				=0;//temporary data
	float					locF4Bytes1				=0;//temporary data
	float					locF4Bytes2  			=0;//temporary data
	double					locD8Bytes1  			=0;//temporary data
	double					locD8Bytes1_temp		=0;//temporary data
	double					locD8Bytes2  			=0;//temporary data

	unsigned char 			locUByte1				=0;//temporary data
	unsigned char 			locUByte2				=0;//temporary data
	unsigned int  			locU2Bytes1				=0;//temporary data
	unsigned int  			locU2Bytes2				=0;//temporary data
	unsigned long int 		locU4Bytes1				=0;//temporary data
	unsigned long int 		locU4Bytes2				=0;//temporary data
	unsigned long int		locDoubleHLMemHandle[2]	= {0,0};
	unsigned long int 		locBNRData				=0;
	double 	  				loc_op_weightingVector[max_num_of_bits];
	double 	  				loc_op_weightingTable[max_num_of_bits];
	unsigned char			i;
	
	if (_data_SelSetSignBit==1)
	{
		loc_sign_bit=(char)_xml_numberOfBits;
	}
	else if (_data_SelSetSignBit==2)
	{
		loc_sign_bit=_data_PosSignBit ;
	}
	
	switch(_xml_selArinc429Coding)
	{
		case 1 :
			switch(_xml_dataType)
			{
				case type_float:
				case type_double:
					memcpy(locDoubleHLMemHandle,_data_input,sizeof(double));
					memcpy(&locD8Bytes1,locDoubleHLMemHandle,sizeof(double));
					memcpy(&loc_op_weightingVector,_op_weightingVector,(_xml_numberOfBits-1)*sizeof(double));
					memcpy(&loc_op_weightingTable,_op_weightingTable,(_xml_numberOfBits-1)*sizeof(double));//xml_numberOfBits

					locD8Bytes1_temp = locD8Bytes1;

					if( locD8Bytes1<0)
					{
						locD8Bytes1=locD8Bytes1*(-1);
					}

					for (i=1; i<_xml_numberOfBits; i=i+1)
					{
						if (loc_op_weightingTable[i-1]<=locD8Bytes1 )
						{
							opBit(loc_sign_bit-i,type_int32,&locBNRData,0,3);
							locD8Bytes1=locD8Bytes1-loc_op_weightingTable[i-1];
						}
						else
						{
						}
					}
					locBNRData = locBNRData << (19 - _xml_numberOfBits);

					if( locD8Bytes1_temp <0)
					{
						locBNRData = (~locBNRData + 1) & ((1 << 19) -1);
					}

					memset(_data_output,0,4);
					memcpy(_data_output,&locBNRData,4);
				break;//type_double

				case type_uint32:
				case type_int32:
					memcpy(locDoubleHLMemHandle,_data_input,sizeof(double));
					memcpy(&locD8Bytes1,locDoubleHLMemHandle,sizeof(double));
					memcpy(&loc_op_weightingVector,_op_weightingVector,(_xml_numberOfBits-1)*sizeof(double));
					memcpy(&loc_op_weightingTable,_op_weightingTable,(_xml_numberOfBits-1)*sizeof(double));//xml_numberOfBits
					locD8Bytes1_temp = locD8Bytes1;

					if( locD8Bytes1<0)
					{
						locD8Bytes1=locD8Bytes1*(-1);
					}
					for (i=1; i<_xml_numberOfBits; i=i+1)
					{
						if (loc_op_weightingTable[i-1]<=locD8Bytes1 )
						{
							opBit(loc_sign_bit-i,type_int32,&locBNRData,0,3);
							locD8Bytes1=locD8Bytes1-loc_op_weightingTable[i-1];
						}
						else
						{
						}
					}
					locBNRData = locBNRData << (19 - _xml_numberOfBits);

					if( locD8Bytes1_temp <0)
					{
						locBNRData = (~locBNRData + 1) & ((1 << 19) -1);
					}
					memset(_data_output,0,4);
					memcpy(_data_output,&locBNRData,4);
				break;//type_int32

				case type_uint16:
				case type_int16:
					memcpy(locDoubleHLMemHandle,_data_input,sizeof(double));
					memcpy(&locD8Bytes1,locDoubleHLMemHandle,sizeof(double));
					memcpy(&loc_op_weightingVector,_op_weightingVector,(_xml_numberOfBits-1)*sizeof(double));
					memcpy(&loc_op_weightingTable,_op_weightingTable,(_xml_numberOfBits-1)*sizeof(double));//xml_numberOfBits
					locD8Bytes1_temp = locD8Bytes1;

					if( locD8Bytes1<0)
					{
						locD8Bytes1=locD8Bytes1*(-1);
					}
					for (i=1; i<_xml_numberOfBits; i=i+1)
					{
						if (loc_op_weightingTable[i-1]<=locD8Bytes1 )
						{
							opBit(loc_sign_bit-i,type_int16,&locBNRData,0,3);
							locD8Bytes1=locD8Bytes1-loc_op_weightingTable[i-1];
						}
						else
						{
						}
					}
					locBNRData = locBNRData << (19 - _xml_numberOfBits);

					if( locD8Bytes1_temp <0)
					{
						locBNRData = (~locBNRData + 1) & ((1 << 19) -1);
					}
					memset(_data_output,0,4);
					memcpy(_data_output,&locBNRData, 4);
				break;//type_int16

				case type_uint8:
				case type_int8:
					memcpy(locDoubleHLMemHandle,_data_input,sizeof(double));
					memcpy(&locD8Bytes1,locDoubleHLMemHandle,sizeof(double));
					memcpy(&loc_op_weightingVector,_op_weightingVector,(_xml_numberOfBits-1)*sizeof(double));
					memcpy(&loc_op_weightingTable,_op_weightingTable,(_xml_numberOfBits-1)*sizeof(double));//xml_numberOfBits
					locD8Bytes1_temp = locD8Bytes1;

					if( locD8Bytes1<0)
					{
						locD8Bytes1=locD8Bytes1*(-1);
					}
					for (i=1; i<_xml_numberOfBits; i=i+1)
					{
						if (loc_op_weightingTable[i-1]<=locD8Bytes1 )
						{
							opBit(loc_sign_bit-i,type_int8,&locBNRData,0,3);
							locD8Bytes1=locD8Bytes1-loc_op_weightingTable[i-1];
						}
						else
						{
						}
					}
					locBNRData = locBNRData << (19 - _xml_numberOfBits);

					if( locD8Bytes1_temp <0)
					{
						locBNRData = (~locBNRData + 1) & ((1 << 19) -1);
					}
					memset(_data_output,0,4);
					memcpy(_data_output,&locBNRData,4);
				break;//type_int8

				default:
				break;
			}
		break;

		case 2 :
		break;

		case 3 :
		break;

		case 4:
		break;
		
		default:
		break;
	}

	return 0;
}

void bnrToX	( unsigned 	  int  	_xml_selArinc429Coding	,
			  unsigned    int  	_xml_numberOfBits		,
			  char  _xml_BitStart			,
			  char  _data_PosSignBit		,
			  char  _data_SelSetSignBit		,//this is to choose the select mode of sign bit:
			  //	- if 1 then loc_sign_bit	= _xml_numberOfBits+1;
			  // - if 2 then loc_sign_bit	= _data_PosSignBit
			  unsigned 	 int    _xml_dataType		    ,
			  void*  _op_weightingTable		,
			  int* 	_data_input				,
			  void*  _data_output
			 )
{
	float					locD4Bytes1								=0;
	float					locD4Bytes2								=0;
	double					locD8Bytes1  							=0;		//temporary data
	double					locD8Bytes2  							=0;		//temporary data
	double					locMantissaValue						=0;		//temporary data
	double 	  				loc_op_weightingTable[max_num_of_bits];
	unsigned long int 		locU4Bytes1								=0;		//temporary data
	unsigned long int 		locU4Bytes2								=0;		//temporary data
	unsigned long int		locDoubleHLMemHandle[2]					= {0,0};
	long int				loc4Bytes1								=0;
	long int				loc4Bytes2								=0;
	short int				loc2Bytes1								=0;
	short int				loc2Bytes2								=0;
	char					locByte1								=0;
	char					locByte2								=0;
	char					locBit									=0;		//temporary data
	char					locCount1								=0;		//this is an auxiliary counter(e.g. number of one in mantissa)
	char					index1									=0;		//this is an auxiliary counter
	char					loc_sign_bit							=0;
	int 					index2									=0;
	unsigned char			index									=0;
	int						locExp									=0;

	if		(_data_SelSetSignBit==1)
	{
		loc_sign_bit=(char)_xml_numberOfBits;
	}
	else if (_data_SelSetSignBit==2)
	{
		loc_sign_bit=_data_PosSignBit ;
	}

	memcpy(&loc_op_weightingTable,_op_weightingTable,(_xml_numberOfBits-1)*sizeof(double));
	memcpy(&locU4Bytes1,_data_input,sizeof(unsigned long int));
	locBit=whatsBit(loc_sign_bit,type_int32,&locU4Bytes1,0); 					//this is to read the sign bit
	
	switch(_xml_dataType)
	{
		case type_float:
			for (index=loc_sign_bit-1;	index>=loc_sign_bit-(_xml_numberOfBits-1); index=index-1)
			{
				locD4Bytes2=whatsBit(index,type_int32,&locU4Bytes1,0);
				locD4Bytes1=locD4Bytes1+ locD4Bytes2*loc_op_weightingTable[loc_sign_bit-1-index];
			}
			
			if 	( locBit==1)
			{
				locD4Bytes1=((int)(-1))*(loc_op_weightingTable[0]*2 - locD4Bytes1);
			}
			else
			{}
			
			memcpy(_data_output,&locD4Bytes1,sizeof(float));
		break; //type_double
		
		case type_double:
			for (index=loc_sign_bit-1;	index>=loc_sign_bit-(_xml_numberOfBits-1); index=index-1)
			{
				locD8Bytes2=whatsBit(index,type_int32,&locU4Bytes1,0);
				locD8Bytes1=locD8Bytes1+ locD8Bytes2*loc_op_weightingTable[loc_sign_bit-1-index];
			}
			
			if 	( locBit==1)
			{
				locD8Bytes1=((int)(-1))*(loc_op_weightingTable[0]*2 - locD8Bytes1);
			}
			else
			{}
			
			memcpy(_data_output,&locD8Bytes1,sizeof(double));
		break; //type_double
		
		case type_uint32:	
		case type_int32:
			for (index=loc_sign_bit-1;	index>=loc_sign_bit-(_xml_numberOfBits-1); index=index-1)
			{
				loc4Bytes1=whatsBit(index,type_int32,&locU4Bytes1,0);
				loc4Bytes2=loc4Bytes2+ loc4Bytes1*loc_op_weightingTable[loc_sign_bit-1-index];
			}
			
			if 	( locBit==1)
			{
				loc4Bytes2=((int)(-1))*(loc_op_weightingTable[0]*2 - loc4Bytes2);
			}
			else
			{}
			
			memcpy(_data_output,&loc4Bytes2,sizeof(long int));
		break; //type_int32

		case type_uint16:
		case type_int16:
			for (index=loc_sign_bit-1;	index>=loc_sign_bit-(_xml_numberOfBits-1); index=index-1)
			{
				loc4Bytes1=whatsBit(index,type_int16,&locU4Bytes1,0);
				loc2Bytes2=loc2Bytes2+ loc4Bytes1*loc_op_weightingTable[loc_sign_bit-1-index];
			}
			
			if 	( locBit==1)
			{
				loc2Bytes2=((int)(-1))*(loc_op_weightingTable[0]*2 - loc2Bytes2);
			}
			else
			{}
			
			memcpy(_data_output,&loc2Bytes2,sizeof(short int));
		break; //type_int16

		case type_uint8:
		case type_int8:
			for (index=loc_sign_bit-1;	index>=loc_sign_bit-(_xml_numberOfBits-1); index=index-1)
			{
				loc4Bytes1=whatsBit(index,type_int16,&locU4Bytes1,0);
				locByte2=locByte2+ loc4Bytes1*loc_op_weightingTable[loc_sign_bit-1-index];
			}
			
			if 	( locBit==1)
			{
				locByte2=((int)(-1))*(loc_op_weightingTable[0]*2 - locByte2);
			}
			else
			{}
			
			memcpy(_data_output,&locByte2,sizeof(char));
		break; //type_int8

		default:
		break;
	}
}


int tst_xToBNR_bnrToX(void)
{
	char 		cmd_exit[]="exit";
	char		cmd_continue[]="c";
	char 		ch;
	char 		buffer[80];
	int	   		i;
	long int 	tst_value_out1=0;
	double		tst_value_out2=0;
	
	//max_double		  =xml_maxRangeValue-xml_minRangeValue/2;
	//scaling			  =pow(2,-5);
	printf("\n***********************************************************\n");
	
	for (i=0; i<xml_numberOfBits-1; i=i+1)
	{
		op_weightingVector[i]=pow(2,-(i+1));
		op_weightingTable[i]=scaling*max_double*op_weightingVector[i];
	}
	
	printf("\nTST FUNCTION xToBNR-bnrToX \n");
	
	do
	{
		xToBNR(xml_selArinc429Coding	,
			   xml_numberOfBits			,
			   0						,
			   1						,
			   xml_maxRangeValue		,
			   xml_minRangeValue		,
			   xml_fractionalLength 	,
			   xml_bitStart				,
			   xml_bitLength			,
			   xml_dataType				,
			   &op_weightingVector		,
			   &op_weightingTable		,
			   &tst_value_in			,
			   &tst_value_out1
			  );
		
		bnrToX(xml_selArinc429Coding	,
			   xml_numberOfBits			,
			   0						,
			   29						,
			   1						,
			   type_double				,
			   &op_weightingTable		,
			   &tst_value_out1			,
			   &tst_value_out2
			  );
		
		printf("\nInput data number..........................: %3.5f\n" ,tst_value_in);
		printf("\nBNR........................................: %d:\n"	 ,tst_value_out1);
		printf("\nOutputdata number..........................: %3.5f:\n",tst_value_out2);
		
		if(tst_value_in<0)
		{
			tst_value_in=((double)(-1))*tst_value_in;
		}//if(tst_value_out1<0){tst_value_out1=((double)(-1))*tst_value_out1;}
		else
		{}
		
		if(tst_value_out2<0)
		{
			tst_value_out2=((double)(-1))*tst_value_out2;
		}
		else
		{}
		
		if ((tst_value_in- tst_value_out2 )<op_weightingTable[xml_numberOfBits-2])
		{
			printf("\nTST functions xToBnr->bnrToX:...........PASSED....\n");
		}
		else
		{
			printf("\nTST functions xToBnr->bnrToX:.......NOT PASSED....\n");
		}
		
		tst_value_in=tst_value_in+op_weightingTable[xml_numberOfBits-2];
		printf("\nPress any key to continue...\n");
		scanf("%79s",buffer);
		
		if		(strcmp(cmd_exit,buffer)==0)
		{
			return 0;
		}
		else if	(strcmp(cmd_continue,buffer)==0) 
		{}
		else
		{}
	}
	
	while (tst_value_in<max_double );
//	printf("\nPress any key to continue...\n");
//	scanf("%c",&ch);
	printf("\n***********************************************************\n");

	return 0;
}

void tst_init_ArincCoding(void)
{
	int index=0;
	for (index=0; index<max_num_field; index=index+1)
	{
		if	(ptTstARC[index]==NULL)
		{
			ptTstARC[index]=malloc(sizeof(tst_ARC));
		}
		else
		{};
	}
	
	switch(selectDataTypeTest)
	{
		case type_double:
			//------------------------------------------------------------- FIELD 1
			ptTstARC[0]->str_xml_selArinc429Coding		=1;
			ptTstARC[0]->str_xml_numberOfBits			=6;
			ptTstARC[0]->str_xml_maxRangeValue			=1;
			ptTstARC[0]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[0]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[0]->str_str_xml_fractionalLength	=4;
			ptTstARC[0]->str_xml_data_type				=type_double;
			ptTstARC[0]->str_xml_bitStart				=11;
			ptTstARC[0]->str_xml_bitLength				=6;
			ptTstARC[0]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 2
			ptTstARC[1]->str_xml_selArinc429Coding		=1;
			ptTstARC[1]->str_xml_numberOfBits			=7;
			ptTstARC[1]->str_xml_maxRangeValue			=1;
			ptTstARC[1]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[1]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[1]->str_str_xml_fractionalLength	=4;
			ptTstARC[1]->str_xml_data_type				=type_double;
			ptTstARC[1]->str_xml_bitStart				=23;
			ptTstARC[1]->str_xml_bitLength				=7;
			ptTstARC[1]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 3
			ptTstARC[2]->str_xml_selArinc429Coding		=1;
			ptTstARC[2]->str_xml_numberOfBits			=8;
			ptTstARC[2]->str_xml_maxRangeValue			=1;
			ptTstARC[2]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[2]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[2]->str_str_xml_fractionalLength	=4;
			ptTstARC[2]->str_xml_data_type				=type_double;
			ptTstARC[2]->str_xml_bitStart				=22;
			ptTstARC[2]->str_xml_bitLength				=8;
			ptTstARC[2]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 4
			ptTstARC[3]->str_xml_selArinc429Coding		=1;
			ptTstARC[3]->str_xml_numberOfBits			=9;
			ptTstARC[3]->str_xml_maxRangeValue			=1;
			ptTstARC[3]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[3]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[3]->str_str_xml_fractionalLength	=4;
			ptTstARC[3]->str_xml_data_type				=type_double;
			ptTstARC[3]->str_xml_bitStart				=21;
			ptTstARC[3]->str_xml_bitLength				=9;
			ptTstARC[3]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 5
			ptTstARC[4]->str_xml_selArinc429Coding		=1;
			ptTstARC[4]->str_xml_numberOfBits			=10;
			ptTstARC[4]->str_xml_maxRangeValue			=1;
			ptTstARC[4]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[4]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[4]->str_str_xml_fractionalLength	=4;
			ptTstARC[4]->str_xml_data_type				=type_double;
			ptTstARC[4]->str_xml_bitStart				=20;
			ptTstARC[4]->str_xml_bitLength				=10;
			ptTstARC[4]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 6
			ptTstARC[5]->str_xml_selArinc429Coding		=1;
			ptTstARC[5]->str_xml_numberOfBits			=11;
			ptTstARC[5]->str_xml_maxRangeValue			=1;
			ptTstARC[5]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[5]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[5]->str_str_xml_fractionalLength	=4;
			ptTstARC[5]->str_xml_data_type				=type_double;
			ptTstARC[5]->str_xml_bitStart				=19;
			ptTstARC[5]->str_xml_bitLength				=11;
			ptTstARC[5]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 7
			ptTstARC[6]->str_xml_selArinc429Coding		=1;
			ptTstARC[6]->str_xml_numberOfBits			=12;
			ptTstARC[6]->str_xml_maxRangeValue			=1;
			ptTstARC[6]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[6]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[6]->str_str_xml_fractionalLength	=4;
			ptTstARC[6]->str_xml_data_type				=type_double;
			ptTstARC[6]->str_xml_bitStart				=23;
			ptTstARC[6]->str_xml_bitLength				=18;
			ptTstARC[6]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 8
			ptTstARC[7]->str_xml_selArinc429Coding		=1;
			ptTstARC[7]->str_xml_numberOfBits			=13;
			ptTstARC[7]->str_xml_maxRangeValue			=1;
			ptTstARC[7]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[7]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[7]->str_str_xml_fractionalLength	=4;
			ptTstARC[7]->str_xml_data_type				=type_double;
			ptTstARC[7]->str_xml_bitStart				=23;
			ptTstARC[7]->str_xml_bitLength				=17;
			ptTstARC[7]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 9
			ptTstARC[8]->str_xml_selArinc429Coding		=1;
			ptTstARC[8]->str_xml_numberOfBits			=14;
			ptTstARC[8]->str_xml_maxRangeValue			=1;
			ptTstARC[8]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[8]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[8]->str_str_xml_fractionalLength	=4;
			ptTstARC[8]->str_xml_data_type				=type_double;
			ptTstARC[8]->str_xml_bitStart				=23;
			ptTstARC[8]->str_xml_bitLength				=16;
			ptTstARC[8]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 10
			ptTstARC[9]->str_xml_selArinc429Coding		=1;
			ptTstARC[9]->str_xml_numberOfBits			=15;
			ptTstARC[9]->str_xml_maxRangeValue			=1;
			ptTstARC[9]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[9]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[9]->str_str_xml_fractionalLength	=4;
			ptTstARC[9]->str_xml_data_type				=type_double;
			ptTstARC[9]->str_xml_bitStart				=23;
			ptTstARC[9]->str_xml_bitLength				=15;
			ptTstARC[9]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 11
			ptTstARC[10]->str_xml_selArinc429Coding		=1;
			ptTstARC[10]->str_xml_numberOfBits			=16;
			ptTstARC[10]->str_xml_maxRangeValue			=1;
			ptTstARC[10]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[10]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[10]->str_str_xml_fractionalLength	=4;
			ptTstARC[10]->str_xml_data_type				=type_double;
			ptTstARC[10]->str_xml_bitStart				=14;
			ptTstARC[10]->str_xml_bitLength				=16;
			ptTstARC[10]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 12
			ptTstARC[11]->str_xml_selArinc429Coding		=1;
			ptTstARC[11]->str_xml_numberOfBits			=17;
			ptTstARC[11]->str_xml_maxRangeValue			=1;
			ptTstARC[11]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[11]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[11]->str_str_xml_fractionalLength	=4;
			ptTstARC[11]->str_xml_data_type				=type_double;
			ptTstARC[11]->str_xml_bitStart				=13;
			ptTstARC[11]->str_xml_bitLength				=17;
			ptTstARC[11]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 13
			ptTstARC[12]->str_xml_selArinc429Coding		=1;
			ptTstARC[12]->str_xml_numberOfBits			=18;
			ptTstARC[12]->str_xml_maxRangeValue			=1;
			ptTstARC[12]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[12]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[12]->str_str_xml_fractionalLength	=4;
			ptTstARC[12]->str_xml_data_type				=type_double;
			ptTstARC[12]->str_xml_bitStart				=12;
			ptTstARC[12]->str_xml_bitLength				=18;
			ptTstARC[12]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 14
			ptTstARC[13]->str_xml_selArinc429Coding		=1;
			ptTstARC[13]->str_xml_numberOfBits			=19;
			ptTstARC[13]->str_xml_maxRangeValue			=1;
			ptTstARC[13]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[13]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[13]->str_str_xml_fractionalLength	=4;
			ptTstARC[13]->str_xml_data_type				=type_double;
			ptTstARC[13]->str_xml_bitStart				=11;
			ptTstARC[13]->str_xml_bitLength				=19;
			ptTstARC[13]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 15
			ptTstARC[14]->str_xml_selArinc429Coding		=1;
			ptTstARC[14]->str_xml_numberOfBits			=20;
			ptTstARC[14]->str_xml_maxRangeValue			=1;
			ptTstARC[14]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[14]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[14]->str_str_xml_fractionalLength	=4;
			ptTstARC[14]->str_xml_data_type				=type_double;
			ptTstARC[14]->str_xml_bitStart				=10;
			ptTstARC[14]->str_xml_bitLength				=20;
			ptTstARC[14]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 16
			ptTstARC[15]->str_xml_selArinc429Coding		=1;
			ptTstARC[15]->str_xml_numberOfBits			=21;
			ptTstARC[15]->str_xml_maxRangeValue			=1;
			ptTstARC[15]->str_xml_minRangeValue			=-1;//100*pow(2,-16);
			ptTstARC[15]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[15]->str_str_xml_fractionalLength	=4;
			ptTstARC[15]->str_xml_data_type				=type_double;
			ptTstARC[15]->str_xml_bitStart				=9;
			ptTstARC[15]->str_xml_bitLength				=21;
			ptTstARC[15]->str_xml_label					=271;
		break;//type_double

		case type_int32:
			//------------------------------------------------------------- FIELD 1
			ptTstARC[0]->str_xml_selArinc429Coding		=1;
			ptTstARC[0]->str_xml_numberOfBits			=6;
			ptTstARC[0]->str_xml_maxRangeValue			=32;
			ptTstARC[0]->str_xml_minRangeValue			=-32;//100*pow(2,-16);
			ptTstARC[0]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[0]->str_str_xml_fractionalLength	=4;
			ptTstARC[0]->str_xml_data_type				=type_int32;
			ptTstARC[0]->str_xml_bitStart				=11;
			ptTstARC[0]->str_xml_bitLength				=6;
			ptTstARC[0]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 2
			ptTstARC[1]->str_xml_selArinc429Coding		=1;
			ptTstARC[1]->str_xml_numberOfBits			=7;
			ptTstARC[1]->str_xml_maxRangeValue			=64;
			ptTstARC[1]->str_xml_minRangeValue			=-64;//100*pow(2,-16);
			ptTstARC[1]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[1]->str_str_xml_fractionalLength	=4;
			ptTstARC[1]->str_xml_data_type				=type_int32;
			ptTstARC[1]->str_xml_bitStart				=11;
			ptTstARC[1]->str_xml_bitLength				=7;
			ptTstARC[1]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 3
			ptTstARC[2]->str_xml_selArinc429Coding		=1;
			ptTstARC[2]->str_xml_numberOfBits			=8;
			ptTstARC[2]->str_xml_maxRangeValue			=128;
			ptTstARC[2]->str_xml_minRangeValue			=-128;//100*pow(2,-16);
			ptTstARC[2]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[2]->str_str_xml_fractionalLength	=4;
			ptTstARC[2]->str_xml_data_type				=type_int32;
			ptTstARC[2]->str_xml_bitStart				=11;
			ptTstARC[2]->str_xml_bitLength				=8;
			ptTstARC[2]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 4
			ptTstARC[3]->str_xml_selArinc429Coding		=1;
			ptTstARC[3]->str_xml_numberOfBits			=9;
			ptTstARC[3]->str_xml_maxRangeValue			=256;
			ptTstARC[3]->str_xml_minRangeValue			=-256;//100*pow(2,-16);
			ptTstARC[3]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[3]->str_str_xml_fractionalLength	=4;
			ptTstARC[3]->str_xml_data_type				=type_int32;
			ptTstARC[3]->str_xml_bitStart				=11;
			ptTstARC[3]->str_xml_bitLength				=9;
			ptTstARC[3]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 5
			ptTstARC[4]->str_xml_selArinc429Coding		=1;
			ptTstARC[4]->str_xml_numberOfBits			=10;
			ptTstARC[4]->str_xml_maxRangeValue			=512;
			ptTstARC[4]->str_xml_minRangeValue			=-512;//100*pow(2,-16);
			ptTstARC[4]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[4]->str_str_xml_fractionalLength	=4;
			ptTstARC[4]->str_xml_data_type				=type_int32;
			ptTstARC[4]->str_xml_bitStart				=11;
			ptTstARC[4]->str_xml_bitLength				=10;
			ptTstARC[4]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 6
			ptTstARC[5]->str_xml_selArinc429Coding		=1;
			ptTstARC[5]->str_xml_numberOfBits			=11;
			ptTstARC[5]->str_xml_maxRangeValue			=1024;
			ptTstARC[5]->str_xml_minRangeValue			=-1024;//100*pow(2,-16);
			ptTstARC[5]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[5]->str_str_xml_fractionalLength	=4;
			ptTstARC[5]->str_xml_data_type				=type_int32;
			ptTstARC[5]->str_xml_bitStart				=11;
			ptTstARC[5]->str_xml_bitLength				=11;
			ptTstARC[5]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 7
			ptTstARC[6]->str_xml_selArinc429Coding		=1;
			ptTstARC[6]->str_xml_numberOfBits			=12;
			ptTstARC[6]->str_xml_maxRangeValue			=2048;
			ptTstARC[6]->str_xml_minRangeValue			=-2048;//100*pow(2,-16);
			ptTstARC[6]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[6]->str_str_xml_fractionalLength	=4;
			ptTstARC[6]->str_xml_data_type				=type_int32;
			ptTstARC[6]->str_xml_bitStart				=11;
			ptTstARC[6]->str_xml_bitLength				=12;
			ptTstARC[6]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 8
			ptTstARC[7]->str_xml_selArinc429Coding		=1;
			ptTstARC[7]->str_xml_numberOfBits			=13;
			ptTstARC[7]->str_xml_maxRangeValue			=4096;
			ptTstARC[7]->str_xml_minRangeValue			=-4096;//100*pow(2,-16);
			ptTstARC[7]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[7]->str_str_xml_fractionalLength	=4;
			ptTstARC[7]->str_xml_data_type				=type_int32;
			ptTstARC[7]->str_xml_bitStart				=11;
			ptTstARC[7]->str_xml_bitLength				=13;
			ptTstARC[7]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 9
			ptTstARC[8]->str_xml_selArinc429Coding		=1;
			ptTstARC[8]->str_xml_numberOfBits			=14;
			ptTstARC[8]->str_xml_maxRangeValue			=8192;
			ptTstARC[8]->str_xml_minRangeValue			=-8192;//100*pow(2,-16);
			ptTstARC[8]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[8]->str_str_xml_fractionalLength	=4;
			ptTstARC[8]->str_xml_data_type				=type_int32;
			ptTstARC[8]->str_xml_bitStart				=11;
			ptTstARC[8]->str_xml_bitLength				=14;
			ptTstARC[8]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 10
			ptTstARC[9]->str_xml_selArinc429Coding		=1;
			ptTstARC[9]->str_xml_numberOfBits			=15;
			ptTstARC[9]->str_xml_maxRangeValue			=16384;
			ptTstARC[9]->str_xml_minRangeValue			=-16384;//100*pow(2,-16);
			ptTstARC[9]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[9]->str_str_xml_fractionalLength	=4;
			ptTstARC[9]->str_xml_data_type				=type_int32;
			ptTstARC[9]->str_xml_bitStart				=11;
			ptTstARC[9]->str_xml_bitLength				=15;
			ptTstARC[9]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 11
			ptTstARC[10]->str_xml_selArinc429Coding		=1;
			ptTstARC[10]->str_xml_numberOfBits			=16;
			ptTstARC[10]->str_xml_maxRangeValue			=32768;
			ptTstARC[10]->str_xml_minRangeValue			=-32768;//100*pow(2,-16);
			ptTstARC[10]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[10]->str_str_xml_fractionalLength	=4;
			ptTstARC[10]->str_xml_data_type				=type_int32;
			ptTstARC[10]->str_xml_bitStart				=11;
			ptTstARC[10]->str_xml_bitLength				=16;
			ptTstARC[10]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 12
			ptTstARC[11]->str_xml_selArinc429Coding		=1;
			ptTstARC[11]->str_xml_numberOfBits			=17;
			ptTstARC[11]->str_xml_maxRangeValue			=65536;
			ptTstARC[11]->str_xml_minRangeValue			=-65536;//100*pow(2,-16);
			ptTstARC[11]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[11]->str_str_xml_fractionalLength	=4;
			ptTstARC[11]->str_xml_data_type				=type_int32;
			ptTstARC[11]->str_xml_bitStart				=11;
			ptTstARC[11]->str_xml_bitLength				=17;
			ptTstARC[11]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 13
			ptTstARC[12]->str_xml_selArinc429Coding		=1;
			ptTstARC[12]->str_xml_numberOfBits			=18;
			ptTstARC[12]->str_xml_maxRangeValue			=131072;
			ptTstARC[12]->str_xml_minRangeValue			=-131072;//100*pow(2,-16);
			ptTstARC[12]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[12]->str_str_xml_fractionalLength	=4;
			ptTstARC[12]->str_xml_data_type				=type_int32;
			ptTstARC[12]->str_xml_bitStart				=11;
			ptTstARC[12]->str_xml_bitLength				=18;
			ptTstARC[12]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 14
			ptTstARC[13]->str_xml_selArinc429Coding		=1;
			ptTstARC[13]->str_xml_numberOfBits			=19;
			ptTstARC[13]->str_xml_maxRangeValue			=262144;
			ptTstARC[13]->str_xml_minRangeValue			=-262144;//100*pow(2,-16);
			ptTstARC[13]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[13]->str_str_xml_fractionalLength	=4;
			ptTstARC[13]->str_xml_data_type				=type_int32;
			ptTstARC[13]->str_xml_bitStart				=11;
			ptTstARC[13]->str_xml_bitLength				=19;
			ptTstARC[13]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 15
			ptTstARC[14]->str_xml_selArinc429Coding		=1;
			ptTstARC[14]->str_xml_numberOfBits			=20;
			ptTstARC[14]->str_xml_maxRangeValue			=524288;
			ptTstARC[14]->str_xml_minRangeValue			=-524288;//100*pow(2,-16);
			ptTstARC[14]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[14]->str_str_xml_fractionalLength	=4;
			ptTstARC[14]->str_xml_data_type				=type_int32;
			ptTstARC[14]->str_xml_bitStart				=11;
			ptTstARC[14]->str_xml_bitLength				=20;
			ptTstARC[14]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 16
			ptTstARC[15]->str_xml_selArinc429Coding		=1;
			ptTstARC[15]->str_xml_numberOfBits			=21;
			ptTstARC[15]->str_xml_maxRangeValue			=1048576;
			ptTstARC[15]->str_xml_minRangeValue			=-1048576;//100*pow(2,-16);
			ptTstARC[15]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[15]->str_str_xml_fractionalLength	=4;
			ptTstARC[15]->str_xml_data_type				=type_int32;
			ptTstARC[15]->str_xml_bitStart				=11;
			ptTstARC[15]->str_xml_bitLength				=21;
			ptTstARC[15]->str_xml_label					=271;
		break;//type_int32
			
		case type_int16:
			//------------------------------------------------------------- FIELD 1
			ptTstARC[0]->str_xml_selArinc429Coding		=1;
			ptTstARC[0]->str_xml_numberOfBits			=6;
			ptTstARC[0]->str_xml_maxRangeValue			=32;
			ptTstARC[0]->str_xml_minRangeValue			=-32;//100*pow(2,-16);
			ptTstARC[0]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[0]->str_str_xml_fractionalLength	=4;
			ptTstARC[0]->str_xml_data_type				=type_int16;
			ptTstARC[0]->str_xml_bitStart				=24;
			ptTstARC[0]->str_xml_bitLength				=6;
			ptTstARC[0]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 2
			ptTstARC[1]->str_xml_selArinc429Coding		=1;
			ptTstARC[1]->str_xml_numberOfBits			=7;
			ptTstARC[1]->str_xml_maxRangeValue			=64;
			ptTstARC[1]->str_xml_minRangeValue			=-64;//100*pow(2,-16);
			ptTstARC[1]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[1]->str_str_xml_fractionalLength	=4;
			ptTstARC[1]->str_xml_data_type				=type_int16;
			ptTstARC[1]->str_xml_bitStart				=23;
			ptTstARC[1]->str_xml_bitLength				=7;
			ptTstARC[1]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 3
			ptTstARC[2]->str_xml_selArinc429Coding		=1;
			ptTstARC[2]->str_xml_numberOfBits			=8;
			ptTstARC[2]->str_xml_maxRangeValue			=128;
			ptTstARC[2]->str_xml_minRangeValue			=-128;//100*pow(2,-16);
			ptTstARC[2]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[2]->str_str_xml_fractionalLength	=4;
			ptTstARC[2]->str_xml_data_type				=type_int16;
			ptTstARC[2]->str_xml_bitStart				=22;
			ptTstARC[2]->str_xml_bitLength				=8;
			ptTstARC[2]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 4
			ptTstARC[3]->str_xml_selArinc429Coding		=1;
			ptTstARC[3]->str_xml_numberOfBits			=9;
			ptTstARC[3]->str_xml_maxRangeValue			=256;
			ptTstARC[3]->str_xml_minRangeValue			=-256;//100*pow(2,-16);
			ptTstARC[3]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[3]->str_str_xml_fractionalLength	=4;
			ptTstARC[3]->str_xml_data_type				=type_int16;
			ptTstARC[3]->str_xml_bitStart				=21;
			ptTstARC[3]->str_xml_bitLength				=9;
			ptTstARC[3]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 5
			ptTstARC[4]->str_xml_selArinc429Coding		=1;
			ptTstARC[4]->str_xml_numberOfBits			=10;
			ptTstARC[4]->str_xml_maxRangeValue			=512;
			ptTstARC[4]->str_xml_minRangeValue			=-512;//100*pow(2,-16);
			ptTstARC[4]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[4]->str_str_xml_fractionalLength	=4;
			ptTstARC[4]->str_xml_data_type				=type_int16;
			ptTstARC[4]->str_xml_bitStart				=20;
			ptTstARC[4]->str_xml_bitLength				=10;
			ptTstARC[4]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 6
			ptTstARC[5]->str_xml_selArinc429Coding		=1;
			ptTstARC[5]->str_xml_numberOfBits			=11;
			ptTstARC[5]->str_xml_maxRangeValue			=1024;
			ptTstARC[5]->str_xml_minRangeValue			=-1024;//100*pow(2,-16);
			ptTstARC[5]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[5]->str_str_xml_fractionalLength	=4;
			ptTstARC[5]->str_xml_data_type				=type_int16;
			ptTstARC[5]->str_xml_bitStart				=19;
			ptTstARC[5]->str_xml_bitLength				=11;
			ptTstARC[5]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 7
			ptTstARC[6]->str_xml_selArinc429Coding		=1;
			ptTstARC[6]->str_xml_numberOfBits			=12;
			ptTstARC[6]->str_xml_maxRangeValue			=2048;
			ptTstARC[6]->str_xml_minRangeValue			=-2048;//100*pow(2,-16);
			ptTstARC[6]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[6]->str_str_xml_fractionalLength	=4;
			ptTstARC[6]->str_xml_data_type				=type_int16;
			ptTstARC[6]->str_xml_bitStart				=18;
			ptTstARC[6]->str_xml_bitLength				=12;
			ptTstARC[6]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 8
			ptTstARC[7]->str_xml_selArinc429Coding		=1;
			ptTstARC[7]->str_xml_numberOfBits			=13;
			ptTstARC[7]->str_xml_maxRangeValue			=4096;
			ptTstARC[7]->str_xml_minRangeValue			=-4096;//100*pow(2,-16);
			ptTstARC[7]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[7]->str_str_xml_fractionalLength	=4;
			ptTstARC[7]->str_xml_data_type				=type_int16;
			ptTstARC[7]->str_xml_bitStart				=17;
			ptTstARC[7]->str_xml_bitLength				=13;
			ptTstARC[7]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 9
			ptTstARC[8]->str_xml_selArinc429Coding		=1;
			ptTstARC[8]->str_xml_numberOfBits			=14;
			ptTstARC[8]->str_xml_maxRangeValue			=8192;
			ptTstARC[8]->str_xml_minRangeValue			=-8192;//100*pow(2,-16);
			ptTstARC[8]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[8]->str_str_xml_fractionalLength	=4;
			ptTstARC[8]->str_xml_data_type				=type_int16;
			ptTstARC[8]->str_xml_bitStart				=16;
			ptTstARC[8]->str_xml_bitLength				=14;
			ptTstARC[8]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 10
			ptTstARC[9]->str_xml_selArinc429Coding		=1;
			ptTstARC[9]->str_xml_numberOfBits			=15;
			ptTstARC[9]->str_xml_maxRangeValue			=16384;
			ptTstARC[9]->str_xml_minRangeValue			=-16384;//100*pow(2,-16);
			ptTstARC[9]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[9]->str_str_xml_fractionalLength	=4;
			ptTstARC[9]->str_xml_data_type				=type_int16;
			ptTstARC[9]->str_xml_bitStart				=15;
			ptTstARC[9]->str_xml_bitLength				=15;
			ptTstARC[9]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 11
			ptTstARC[10]->str_xml_selArinc429Coding		=1;
			ptTstARC[10]->str_xml_numberOfBits			=16;
			ptTstARC[10]->str_xml_maxRangeValue			=32768;
			ptTstARC[10]->str_xml_minRangeValue			=-32768;//100*pow(2,-16);
			ptTstARC[10]->str_xml_scaling_factor		=1;//pow(2,-2);
			ptTstARC[10]->str_str_xml_fractionalLength	=4;
			ptTstARC[10]->str_xml_data_type				=type_int16;
			ptTstARC[10]->str_xml_bitStart				=14;
			ptTstARC[10]->str_xml_bitLength				=16;
			ptTstARC[10]->str_xml_label					=271;
		break;//type_int16

		case type_int8:
			//------------------------------------------------------------- FIELD 1
			ptTstARC[0]->str_xml_selArinc429Coding		=1;
			ptTstARC[0]->str_xml_numberOfBits			=6;
			ptTstARC[0]->str_xml_maxRangeValue			=32;
			ptTstARC[0]->str_xml_minRangeValue			=-32;//100*pow(2,-16);
			ptTstARC[0]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[0]->str_str_xml_fractionalLength	=0;
			ptTstARC[0]->str_xml_data_type				=type_int8;
			ptTstARC[0]->str_xml_bitStart				=24;
			ptTstARC[0]->str_xml_bitLength				=6;
			ptTstARC[0]->str_xml_label					=271;
			//------------------------------------------------------------- FIELD 2
			ptTstARC[1]->str_xml_selArinc429Coding		=1;
			ptTstARC[1]->str_xml_numberOfBits			=7;
			ptTstARC[1]->str_xml_maxRangeValue			=64;
			ptTstARC[1]->str_xml_minRangeValue			=-64;//100*pow(2,-16);
			ptTstARC[1]->str_xml_scaling_factor			=1;//pow(2,-2);
			ptTstARC[1]->str_str_xml_fractionalLength	=0;
			ptTstARC[1]->str_xml_data_type				=type_int8;
			ptTstARC[1]->str_xml_bitStart				=23;
			ptTstARC[1]->str_xml_bitLength				=7;
			ptTstARC[1]->str_xml_label					=271;
		break;

		default:
		break;
	}
}


char tst_getArincCodingIndex(unsigned int _index)
{
	int 	index	=0;
	char 	exitDo1	=0;
	char    out		=0;
	
	do //1 : this is to find the coding rule related to the input label
	{
		if (ptTstARC[index]->str_xml_label==_index)
		{
			exitDo1=1;
			out=ptTstARC[index]->str_xml_selArinc429Coding;
		}
		else
		{
			index=index+1;
		}
	}
	
	while((exitDo1==0) && (index<num_label-1));
	
	if(exitDo1==1)
	{
		return out;
	}
	else
	{
		return -1; //Error: not recognized  message label.
	}
}


char mngArincData4ShMem(unsigned int _xmlBitStart				,
						unsigned int _xmlBitLength				,
						unsigned int _xmlLabel					,
						int 		 _xml_selArinc429Coding 	,
						double		 _xml_scaling_factor		,
						double		 _xml_maxRangeValue			,
						unsigned int _xml_dataType		  		,
						void*		 _data_input				,
						void*		 _data_output
					   )
{
	int i;
	float					locD4Bytes								=0;
	double					locD8Bytes1  							=0;		//temporary data
	double					locD8Bytes2  							=0;		//temporary data
	double					locMantissaValue						=0;		//temporary data
	double 	  				loc_op_weightingTable[xml_numberOfBits];
	unsigned long int 		locU4Bytes1								=0;		//temporary data
	unsigned long int 		locU4Bytes2								=0;		//temporary data
	long int 				loc4Bytes1								=0;
	long int				loc4Bytes2								=0;
	unsigned long int		locDoubleHLMemHandle[2]					= {0,0};
	short int				loc2Bytes1								=0;
	short int				loc2Bytes2								=0;
	char					locByte1								=0;
	char					locByte2								=0;
	char					locBit									=0;		//temporary data
	char					locCount1								=0;
	char					index1									=0;
	char					loc_sign_bit							=0;
	char					returned_value							=0;
	int 					index2									=0;
	int 					index									=0;
	int						locExp									=0;

	for (i=0; i<_xmlBitLength-1; i=i+1)
	{
		op_weightingVector[i]=pow(2,-(i+1));
		op_weightingTable[i]=_xml_scaling_factor*op_weightingVector[i];
	}

	switch(_xml_selArinc429Coding)
	{
		case 1 :
			switch(_xml_dataType)
			{
				case type_float:
					memcpy(&locU4Bytes1,_data_input,sizeof(unsigned int));
					bnrToX(_xml_selArinc429Coding	,
						   _xmlBitLength			,
						   (char)_xmlBitStart		,
						   0						,
						   1						,
						   type_float				,
						   &op_weightingTable		,
						   &locU4Bytes1			,
						   &locD4Bytes
						  );
					memcpy(_data_output,&locD4Bytes,sizeof(float));
					returned_value=type_float;
				break;
				
				case type_double:
					memcpy(&locU4Bytes1,_data_input,sizeof(unsigned int));
					bnrToX(_xml_selArinc429Coding	,
						   _xmlBitLength			,
						   (char)_xmlBitStart		,
						   0						,
						   1						,
						   type_double				,
						   &op_weightingTable		,
						   &locU4Bytes1			,
						   &locD8Bytes1
						  );
					memcpy(_data_output,&locD8Bytes1,sizeof(double));
					returned_value=type_double;
				break; //type_double

				case type_uint32:
				case type_int32:
					memcpy(&locU4Bytes1,_data_input,sizeof(unsigned int));
					bnrToX(_xml_selArinc429Coding	,
						   _xmlBitLength			,
						   (char)_xmlBitStart		,
						   0						,
						   1						,
						   type_int32				,
						   &op_weightingTable		,
						   &locU4Bytes1			,
						   &loc4Bytes2
						  );
					memcpy(_data_output,&loc4Bytes2,sizeof(long int));
					returned_value=type_int32;
				break; //type_int32

				case type_uint16:
				case type_int16:
					memcpy(&locU4Bytes1,_data_input,sizeof(unsigned int));
					bnrToX(_xml_selArinc429Coding	,
						   _xmlBitLength			,
						   (char)_xmlBitStart		,
						   0						,
						   1						,
						   type_int16				,
						   &op_weightingTable		,
						   &locU4Bytes1			,
						   &loc2Bytes2
						  );
					memcpy(_data_output,&loc2Bytes2,sizeof(short int));
					returned_value=type_int16;
				break; //type_int16

				case type_uint8:
				case type_int8:
					memcpy(&locU4Bytes1,_data_input,sizeof(unsigned int));
					bnrToX(_xml_selArinc429Coding	,
						   _xmlBitLength			,
						   (char)_xmlBitStart		,
						   0						,
						   1						,
						   type_int8				,
						   &op_weightingTable		,
						   &locU4Bytes1			,
						   &locByte2
						  );
					memcpy(_data_output,&locByte2,sizeof(char));
					returned_value=type_int8;
				break; //type_int8

				default:
				break;
			}
		break;

		default:
		break;
	}
	
	return returned_value;
}


char tst_mngArincData4ShMem(void)
{
	char 	 	 cmd_exit[]					="exit";
	char	 	 cmd_continue[]				="c";
	char 	 	 ch;
	char 	 	 buffer[80];
	char 		 toggleSign					=0;
	char		 k							=0;
	long int	 tstPassed					=0;
	long int	 countTst					=0;
	int	   	 	 index1						=0;
	int	   	 	 index2						=0;
	int 		 i;
	unsigned int tst_value_out1				=0;
	double	 	 tst_value_out2				=0;
	double		 chkMaxValue				=0;
	long int 	 tst_value_out3				=0;
	int			 tst_value_out4				=0;
	double	 	 max_double		  			=xml_maxRangeValue-xml_minRangeValue/2;
	double	 	 scaling			  		=0;
	double 	 	 tst_value_in				=0;
	//------------------------------------------------------------------------------------------------
	//											XML PARAMETERS
	//------------------------------------------------------------------------------------------------
	char 	 loc_xml_selArinc429Coding;
	char 	 loc_xml_numberOfBits;
	double 	 loc_xml_maxRangeValue;
	double   loc_xml_minRangeValue;
	double	 loc_xml_scaling_factor;
	char	 loc_xml_fractionalLength;
	char	 loc_xml_data_type;
	char	 loc_xml_bitStart;
	char	 loc_xml_bitLength;
	int		 loc_xml_label;
	
	printf("\n***********************************************************\n");
	printf("\n			TST FUNCTION mngArincData4ShMem\n");

	switch(selectDataTypeTest)
	{
		case type_double:
			toggleSign=0;
			num_field=16;
			
			for (index2=0; index2<num_field; index2=index2+1)
			{
				//--------------------------------------------------------------------------------------------To read xml parameters
				loc_xml_selArinc429Coding		=ptTstARC[index2]->str_xml_selArinc429Coding;
				loc_xml_numberOfBits			=ptTstARC[index2]->str_xml_numberOfBits;
				loc_xml_maxRangeValue			=ptTstARC[index2]->str_xml_maxRangeValue;
				loc_xml_minRangeValue			=ptTstARC[index2]->str_xml_minRangeValue;
				loc_xml_scaling_factor			=ptTstARC[index2]->str_xml_scaling_factor;
				loc_xml_fractionalLength		=ptTstARC[index2]->str_str_xml_fractionalLength;
				loc_xml_data_type				=ptTstARC[index2]->str_xml_data_type;
				loc_xml_bitStart				=ptTstARC[index2]->str_xml_bitStart;
				loc_xml_bitLength				=ptTstARC[index2]->str_xml_bitLength;
				loc_xml_label					=ptTstARC[index2]->str_xml_label;
				//--------------------------------------------------------------------------------------------
				printf("\n _xml_label...................................> %d\n"		,loc_xml_label);
				printf("\n _xml_field...................................> %d\n"		,index2);
				printf("\n _xml_selArinc429Coding.......................> %d\n"		,loc_xml_selArinc429Coding);
				printf("\n _xml_numberOfBits............................> %d\n"		,loc_xml_numberOfBits);
				printf("\n _xml_maxRangeValue...........................> %3.4f\n" 	,loc_xml_maxRangeValue);
				printf("\n _xml_minRangeValue...........................> %3.4f\n" 	,loc_xml_minRangeValue);
				printf("\n _xml_scaling_factor..........................> %3.4f\n" 	,loc_xml_scaling_factor);
				printf("\n _str_xml_fractionalLength....................> %d\n"		,loc_xml_fractionalLength);
				printf("\n _xml_data_type...............................> %d\n"		,loc_xml_data_type);
				printf("\n _xml_bitStart................................> %d\n"		,loc_xml_bitStart);
				printf("\n _xml_bitLength...............................> %d\n"		,loc_xml_bitLength);
				printf("\n Start Test...\n");
				//--------------------------------------------------------------------------------------------

				scaling		=	loc_xml_scaling_factor;
				max_double	= 	loc_xml_maxRangeValue;

				for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
				{
					op_weightingVector[i]=pow(2,-(i+1));
					op_weightingTable[i]=loc_xml_scaling_factor*loc_xml_maxRangeValue*op_weightingVector[i];
				}
				
				tst_value_in=0;// op_weightingTable[loc_xml_numberOfBits-2];
				
				for (index1=1; index1<=pow(2,loc_xml_numberOfBits-1); index1=index1+1)
				{
					//printf("\n %d di %d (%d)...\n",index1,(long int)pow(2,loc_xml_numberOfBits-1),tstPassed);

					if		(selectSign==1) {}
					else if (selectSign==2)
					{
						tst_value_in=(double)(-1)*tst_value_in;
					}
					
					xToBNR(loc_xml_selArinc429Coding	,
						   loc_xml_numberOfBits			,
						   0							,
						   1							,
						   loc_xml_maxRangeValue		,
						   loc_xml_minRangeValue		,
						   loc_xml_fractionalLength 	,
						   loc_xml_bitStart				,
						   loc_xml_bitLength			,
						   loc_xml_data_type			,
						   &op_weightingVector			,
						   &op_weightingTable			,
						   &tst_value_in				,
						   &tst_value_out1
						  );
					
					for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
					{
						op_weightingVector[i]=0;
						op_weightingTable[i]=0;
					}
					
					mngArincData4ShMem(loc_xml_bitStart		 	,//unsigned int _xmlBitStart
									   loc_xml_numberOfBits		,//unsigned int _xmlBitLength
									   loc_xml_label		 	,//unsigned int _xmlLabel
									   loc_xml_selArinc429Coding,//int _xml_selArinc429Coding
									   loc_xml_scaling_factor	,//double _xml_scaling_factor
									   loc_xml_maxRangeValue	,//double _xml_maxRangeValue
									   loc_xml_data_type		,
									   &tst_value_out1			,
									   &tst_value_out2
									  );
					
					if	(tst_value_in<0)
					{
						tst_value_in=((double)(-1))*tst_value_in;
					}
					else
					{}
					
					if	(tst_value_out2<0)
					{
						tst_value_out2=((double)(-1))*tst_value_out2;
						toggleSign=1;
					}
					else
					{}
					
					if 	((tst_value_in- tst_value_out2 )<=pow(2,-(loc_xml_numberOfBits-1)))
					{
						tstPassed=tstPassed+1;
					}
					else
					{
					}

					if(toggleSign==1)
					{
						tst_value_out2=((double)(-1))*tst_value_out2;
						printf("\n %d di %d (%3.10f,%d)...\n",index1,(long int)pow(2,loc_xml_numberOfBits-1),tst_value_out2,tst_value_out1);
						tst_value_out2=((double)(-1))*tst_value_out2;

					}
					else
					{
						printf("\n %d di %d (%3.10f,%d)...\n",index1,(long int)pow(2,loc_xml_numberOfBits-1),tst_value_out2,tst_value_out1);
					}
					
					tst_value_in=tst_value_in+op_weightingTable[loc_xml_numberOfBits-2];
				}
				
				printf("\n Stop Test...\n");
				
				if 	((tstPassed-(pow(2,loc_xml_numberOfBits-1)))==0)
				{
					chkMaxValue=0;
					for   (k=0; k<loc_xml_numberOfBits-1; k=k+1)
					{
						chkMaxValue=chkMaxValue+op_weightingTable[k];
					}
					if (toggleSign==1)
					{
						printf("\n min value:......................>%3.10f\n",(double)(-1)*chkMaxValue);
						printf("\n max value:......................>%3.10f\n",(double)(-1)*op_weightingTable[loc_xml_numberOfBits-2]);
						printf("\n num. of bits:...................>%d plus sign bit\n",(loc_xml_numberOfBits-1));
						chkMaxValue=0;
						toggleSign=0;
					}
					else
					{
						printf("\n min value:......................>%3.10f\n",op_weightingTable[loc_xml_numberOfBits-2]);
						printf("\n max value:......................>%3.10f\n",chkMaxValue);
						printf("\n num. of bits:...................>%d plus sign bit\n",(loc_xml_numberOfBits-1));
						chkMaxValue=0;
					}
					printf("\nTST mngArincData4ShMem:...........PASSED\n");
				}
				else
				{
					printf("\nTST mngArincData4ShMem:.......NOT PASSED\n");
				}
				
				tstPassed=0;
				printf("\nPress any key to continue...\n");
				scanf("%79s",buffer);
				
				if		(strcmp(cmd_exit,buffer)==0)
				{
					return 0;
				}
				else if	(strcmp(cmd_continue,buffer)==0) {}
				else
				{}
				
			}
		break;//type_double

		case type_int32:
			num_field=16;
			
			for (index2=0; index2<num_field; index2=index2+1)
			{
				//--------------------------------------------------------------------------------------------To read xml parameters
				loc_xml_selArinc429Coding		=ptTstARC[index2]->str_xml_selArinc429Coding;
				loc_xml_numberOfBits			=ptTstARC[index2]->str_xml_numberOfBits;
				loc_xml_maxRangeValue			=ptTstARC[index2]->str_xml_maxRangeValue;
				loc_xml_minRangeValue			=ptTstARC[index2]->str_xml_minRangeValue;
				loc_xml_scaling_factor			=ptTstARC[index2]->str_xml_scaling_factor;
				loc_xml_fractionalLength		=ptTstARC[index2]->str_str_xml_fractionalLength;
				loc_xml_data_type				=ptTstARC[index2]->str_xml_data_type;
				loc_xml_bitStart				=ptTstARC[index2]->str_xml_bitStart;
				loc_xml_bitLength				=ptTstARC[index2]->str_xml_bitLength;
				loc_xml_label					=ptTstARC[index2]->str_xml_label;
				//--------------------------------------------------------------------------------------------
				printf("\n _xml_label...................................> %d\n"		,loc_xml_label);
				printf("\n _xml_field...................................> %d\n"		,index2);
				printf("\n _xml_selArinc429Coding.......................> %d\n"		,loc_xml_selArinc429Coding);
				printf("\n _xml_numberOfBits............................> %d\n"		,loc_xml_numberOfBits);
				printf("\n _xml_maxRangeValue...........................> %3.4f\n" 	,loc_xml_maxRangeValue);
				printf("\n _xml_minRangeValue...........................> %3.4f\n" 	,loc_xml_minRangeValue);
				printf("\n _xml_scaling_factor..........................> %3.4f\n" 	,loc_xml_scaling_factor);
				printf("\n _str_xml_fractionalLength....................> %d\n"		,loc_xml_fractionalLength);
				printf("\n _xml_data_type...............................> %d\n"		,loc_xml_data_type);
				printf("\n _xml_bitStart................................> %d\n"		,loc_xml_bitStart);
				printf("\n _xml_bitLength...............................> %d\n"		,loc_xml_bitLength);
				printf("\n Start Test...\n");
				//--------------------------------------------------------------------------------------------

				scaling		=	loc_xml_scaling_factor;
				max_double	= 	loc_xml_maxRangeValue;

				for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
				{
					op_weightingVector[i]=pow(2,-(i+1));
					op_weightingTable[i]=loc_xml_scaling_factor*loc_xml_maxRangeValue*op_weightingVector[i];
				}
				
				tst_value_in= 0;//op_weightingTable[loc_xml_numberOfBits-2];
				countTst=0;
				
				for (index1=0; index1<loc_xml_numberOfBits-1; index1=index1+1)
				{
					countTst=countTst+op_weightingTable[index1];
				}
				
				index1=0;
				for (index1=0; index1<=countTst; index1=index1+1)
				{
					if		(selectSign==1) 
					{}
					else if (selectSign==2)
					{
						tst_value_in=(long int)(-1)*tst_value_in;
					}
					
					xToBNR(loc_xml_selArinc429Coding	,
						   loc_xml_numberOfBits			,
						   0							,
						   1							,
						   loc_xml_maxRangeValue		,
						   loc_xml_minRangeValue		,
						   loc_xml_fractionalLength 	,
						   loc_xml_bitStart				,
						   loc_xml_bitLength			,
						   loc_xml_data_type			,
						   &op_weightingVector			,
						   &op_weightingTable			,
						   &tst_value_in				,
						   &tst_value_out1
						  );
					
					for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
					{
						op_weightingVector[i]=0;
						op_weightingTable[i]=0;
					}
					
					mngArincData4ShMem(loc_xml_bitStart		 	,//unsigned int _xmlBitStart
									   loc_xml_numberOfBits		,//unsigned int _xmlBitLength
									   loc_xml_label		 	,//unsigned int _xmlLabel
									   loc_xml_selArinc429Coding,//int _xml_selArinc429Coding
									   loc_xml_scaling_factor	,//double _xml_scaling_factor
									   loc_xml_maxRangeValue	,//double _xml_maxRangeValue
									   loc_xml_data_type		,
									   &tst_value_out1			,
									   &tst_value_out3
									  );
					
					if(tst_value_in<0)
					{
						tst_value_in=((long int)(-1))*tst_value_in;
					}
					else
					{}
					
					if(tst_value_out3<0)
					{
						tst_value_out3=((long int)(-1))*tst_value_out3;
						toggleSign=1;
					}
					else
					{}
					
					if ((tst_value_in- tst_value_out3 )<=(long int)(loc_xml_scaling_factor*loc_xml_maxRangeValue*pow(2,-(loc_xml_numberOfBits-1))))
					{
						tstPassed=tstPassed+1;
					}
					else
					{
					}
					
					if(toggleSign==1)
					{
						tst_value_out3=((long int)(-1))*tst_value_out3;
						printf("\n %d di %d (%d,%d)...\n",index1,(long int)pow(2,loc_xml_numberOfBits-1),tst_value_out3,tstPassed);
						tst_value_out3=((long int)(-1))*tst_value_out3;
						toggleSign=0;
					}
					else
					{
						printf("\n %d di %d (%d,%d)...\n",index1,(long int)pow(2,loc_xml_numberOfBits-1),tst_value_out3,tstPassed);
					}
					
					tst_value_in=tst_value_in+op_weightingTable[loc_xml_numberOfBits-2];
				}
				
				printf("\n Stop Test...\n");
				
				if 	((tstPassed-(pow(2,loc_xml_numberOfBits-1)))==0)
				{
					printf("\nTST mngArincData4ShMem:...........PASSED\n");
				}
				else
				{
					printf("\nTST mngArincData4ShMem:.......NOT PASSED\n");
				}
				
				tstPassed=0;
				printf("\nPress any key to continue...\n");
				scanf("%79s",buffer);
				if		(strcmp(cmd_exit,buffer)==0)
				{
					return 0;
				}
				else if	(strcmp(cmd_continue,buffer)==0) 
				{}
				else
				{}
			}
		break;//type_int32

		case type_int16:
			num_field=11;
			
			for (index2=0; index2<num_field; index2=index2+1)
			{
				//--------------------------------------------------------------------------------------------To read xml parameters
				loc_xml_selArinc429Coding		=ptTstARC[index2]->str_xml_selArinc429Coding;
				loc_xml_numberOfBits			=ptTstARC[index2]->str_xml_numberOfBits;
				loc_xml_maxRangeValue			=ptTstARC[index2]->str_xml_maxRangeValue;
				loc_xml_minRangeValue			=ptTstARC[index2]->str_xml_minRangeValue;
				loc_xml_scaling_factor			=ptTstARC[index2]->str_xml_scaling_factor;
				loc_xml_fractionalLength		=ptTstARC[index2]->str_str_xml_fractionalLength;
				loc_xml_data_type				=ptTstARC[index2]->str_xml_data_type;
				loc_xml_bitStart				=ptTstARC[index2]->str_xml_bitStart;
				loc_xml_bitLength				=ptTstARC[index2]->str_xml_bitLength;
				loc_xml_label					=ptTstARC[index2]->str_xml_label;
				//--------------------------------------------------------------------------------------------
				printf("\n _xml_label...................................> %d\n"		,loc_xml_label);
				printf("\n _xml_field...................................> %d\n"		,index2);
				printf("\n _xml_selArinc429Coding.......................> %d\n"		,loc_xml_selArinc429Coding);
				printf("\n _xml_numberOfBits............................> %d\n"		,loc_xml_numberOfBits);
				printf("\n _xml_maxRangeValue...........................> %3.4f\n" 	,loc_xml_maxRangeValue);
				printf("\n _xml_minRangeValue...........................> %3.4f\n" 	,loc_xml_minRangeValue);
				printf("\n _xml_scaling_factor..........................> %3.4f\n" 	,loc_xml_scaling_factor);
				printf("\n _str_xml_fractionalLength....................> %d\n"		,loc_xml_fractionalLength);
				printf("\n _xml_data_type...............................> %d\n"		,loc_xml_data_type);
				printf("\n _xml_bitStart................................> %d\n"		,loc_xml_bitStart);
				printf("\n _xml_bitLength...............................> %d\n"		,loc_xml_bitLength);
				printf("\n Start Test...\n");
				//--------------------------------------------------------------------------------------------

				scaling		=	loc_xml_scaling_factor;
				max_double	= 	loc_xml_maxRangeValue;

				for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
				{
					op_weightingVector[i]=pow(2,-(i+1));
					op_weightingTable[i]=loc_xml_scaling_factor*loc_xml_maxRangeValue*op_weightingVector[i];
				}
				
				tst_value_in= 0;//op_weightingTable[loc_xml_numberOfBits-2];
				countTst=0;
				
				for (index1=0; index1<loc_xml_numberOfBits-1; index1=index1+1)
				{
					countTst=countTst+op_weightingTable[index1];
				}
				
				index1=0;				
				for (index1=0; index1<=countTst; index1=index1+1)
				{
					if		(selectSign==1) {}
					else if (selectSign==2)
					{
						tst_value_in=(int)(-1)*tst_value_in;
					}
					
					xToBNR(loc_xml_selArinc429Coding	,
						   loc_xml_numberOfBits			,
						   0							,
						   1							,
						   loc_xml_maxRangeValue		,
						   loc_xml_minRangeValue		,
						   loc_xml_fractionalLength 	,
						   loc_xml_bitStart				,
						   loc_xml_bitLength			,
						   loc_xml_data_type			,
						   &op_weightingVector			,
						   &op_weightingTable			,
						   &tst_value_in				,
						   &tst_value_out1
						  );
					
					for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
					{
						op_weightingVector[i]=0;
						op_weightingTable[i]=0;
					}
					
					mngArincData4ShMem(loc_xml_bitStart		 	,//unsigned int _xmlBitStart
									   loc_xml_numberOfBits		,//unsigned int _xmlBitLength
									   loc_xml_label		 	,//unsigned int _xmlLabel
									   loc_xml_selArinc429Coding,//int _xml_selArinc429Coding
									   loc_xml_scaling_factor	,//double _xml_scaling_factor
									   loc_xml_maxRangeValue	,//double _xml_maxRangeValue
									   loc_xml_data_type		,
									   &tst_value_out1			,
									   &tst_value_out4
									  );
					
					if(tst_value_in<0)
					{
						tst_value_in=((int)(-1))*tst_value_in;
					}
					else
					{}
					
					if(tst_value_out4<0)
					{
						tst_value_out4=((int)(-1))*tst_value_out4;
						toggleSign=1;
					}
					else
					{}
					
					if ((tst_value_in- tst_value_out4 )<=(int)(loc_xml_scaling_factor*loc_xml_maxRangeValue*pow(2,-(loc_xml_numberOfBits-1))))
					{
						tstPassed=tstPassed+1;
					}
					else
					{
					}
					
					if(toggleSign==1)
					{
						tst_value_out4=((int)(-1))*tst_value_out4;
						printf("\n %d di %d (%d,%d)...\n",index1,(int)pow(2,loc_xml_numberOfBits-1),tst_value_out4,tst_value_out1);
						tst_value_out4=((int)(-1))*tst_value_out4;
						toggleSign=0;
					}
					else
					{
						printf("\n %d di %d (%d,%d)...\n",index1,(int)pow(2,loc_xml_numberOfBits-1),tst_value_out4,tst_value_out1);
					}
					
					tst_value_in=tst_value_in+op_weightingTable[loc_xml_numberOfBits-2];
				}
				
				printf("\n Stop Test...\n");
				if 	((tstPassed-(pow(2,loc_xml_numberOfBits-1)))==0)
				{
					printf("\nTST mngArincData4ShMem:...........PASSED\n");
				}
				else
				{
					printf("\nTST mngArincData4ShMem:.......NOT PASSED\n");
				}
				
				tstPassed=0;
				printf("\nPress any key to continue...\n");
				scanf("%79s",buffer);
				
				if (strcmp(cmd_exit,buffer)==0)
				{
					return 0;
				}
				else if	(strcmp(cmd_continue,buffer)==0) {}
				else
				{}
			}
		break;//type_int16

		case type_int8:
			num_field=2;
			
			for (index2=0; index2<num_field; index2=index2+1)
			{
				//--------------------------------------------------------------------------------------------To read xml parameters
				loc_xml_selArinc429Coding		=ptTstARC[index2]->str_xml_selArinc429Coding;
				loc_xml_numberOfBits			=ptTstARC[index2]->str_xml_numberOfBits;
				loc_xml_maxRangeValue			=ptTstARC[index2]->str_xml_maxRangeValue;
				loc_xml_minRangeValue			=ptTstARC[index2]->str_xml_minRangeValue;
				loc_xml_scaling_factor			=ptTstARC[index2]->str_xml_scaling_factor;
				loc_xml_fractionalLength		=ptTstARC[index2]->str_str_xml_fractionalLength;
				loc_xml_data_type				=ptTstARC[index2]->str_xml_data_type;
				loc_xml_bitStart				=ptTstARC[index2]->str_xml_bitStart;
				loc_xml_bitLength				=ptTstARC[index2]->str_xml_bitLength;
				loc_xml_label					=ptTstARC[index2]->str_xml_label;
				//--------------------------------------------------------------------------------------------
				printf("\n _xml_label...................................> %d\n"		,loc_xml_label);
				printf("\n _xml_field...................................> %d\n"		,index2);
				printf("\n _xml_selArinc429Coding.......................> %d\n"		,loc_xml_selArinc429Coding);
				printf("\n _xml_numberOfBits............................> %d\n"		,loc_xml_numberOfBits);
				printf("\n _xml_maxRangeValue...........................> %3.4f\n" 	,loc_xml_maxRangeValue);
				printf("\n _xml_minRangeValue...........................> %3.4f\n" 	,loc_xml_minRangeValue);
				printf("\n _xml_scaling_factor..........................> %3.4f\n" 	,loc_xml_scaling_factor);
				printf("\n _str_xml_fractionalLength....................> %d\n"		,loc_xml_fractionalLength);
				printf("\n _xml_data_type...............................> %d\n"		,loc_xml_data_type);
				printf("\n _xml_bitStart................................> %d\n"		,loc_xml_bitStart);
				printf("\n _xml_bitLength...............................> %d\n"		,loc_xml_bitLength);
				printf("\n Start Test...\n");
				//--------------------------------------------------------------------------------------------

				scaling		=	loc_xml_scaling_factor;
				max_double	= 	loc_xml_maxRangeValue;

				for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
				{
					op_weightingVector[i]=pow(2,-(i+1));
					op_weightingTable[i]=loc_xml_scaling_factor*loc_xml_maxRangeValue*op_weightingVector[i];
				}
				
				tst_value_in= 0;//op_weightingTable[loc_xml_numberOfBits-2];
				countTst=0;
				
				for (index1=0; index1<loc_xml_numberOfBits-1; index1=index1+1)
				{
					countTst=countTst+op_weightingTable[index1];
				}
				
				index1=0;
				for (index1=0; index1<=countTst; index1=index1+1)
				{
					if		(selectSign==1) {}
					else if (selectSign==2)
					{
						tst_value_in=(int)(-1)*tst_value_in;
					}
					
					xToBNR(loc_xml_selArinc429Coding	,
						   loc_xml_numberOfBits			,
						   0							,
						   1							,
						   loc_xml_maxRangeValue		,
						   loc_xml_minRangeValue		,
						   loc_xml_fractionalLength 	,
						   loc_xml_bitStart				,
						   loc_xml_bitLength			,
						   loc_xml_data_type			,
						   &op_weightingVector			,
						   &op_weightingTable			,
						   &tst_value_in				,
						   &tst_value_out1
						  );
					
					for (i=0; i<loc_xml_numberOfBits-1; i=i+1)
					{
						op_weightingVector[i]=0;
						op_weightingTable[i]=0;
					}
					
					mngArincData4ShMem(loc_xml_bitStart		 	,//unsigned int _xmlBitStart
									   loc_xml_numberOfBits		,//unsigned int _xmlBitLength
									   loc_xml_label		 	,//unsigned int _xmlLabel
									   loc_xml_selArinc429Coding,//int _xml_selArinc429Coding
									   loc_xml_scaling_factor	,//double _xml_scaling_factor
									   loc_xml_maxRangeValue	,//double _xml_maxRangeValue
									   loc_xml_data_type		,
									   &tst_value_out1			,
									   &tst_value_out4
									  );
					
					if(tst_value_in<0)
					{
						tst_value_in=((int)(-1))*tst_value_in;
					}
					else
					{}
					
					if(tst_value_out4<0)
					{
						tst_value_out4=((int)(-1))*tst_value_out4;
						toggleSign=1;
					}
					else
					{}
					
					if ((tst_value_in- tst_value_out4 )<=(int)(loc_xml_scaling_factor*loc_xml_maxRangeValue*pow(2,-(loc_xml_numberOfBits-1))))
					{
						tstPassed=tstPassed+1;
					}
					else
					{
					}
					
					if(toggleSign==1)
					{
						tst_value_out4=((int)(-1))*tst_value_out4;
						printf("\n %d di %d (%d,%d)...\n",index1,(int)pow(2,loc_xml_numberOfBits-1),tst_value_out4,tst_value_out1);
						tst_value_out4=((int)(-1))*tst_value_out4;
						toggleSign=0;
					}
					else
					{
						printf("\n %d di %d (%d,%d)...\n",index1,(int)pow(2,loc_xml_numberOfBits-1),tst_value_out4,tst_value_out1);
					}
					
					tst_value_in=tst_value_in+op_weightingTable[loc_xml_numberOfBits-2];
				}
				
				printf("\n Stop Test...\n");
				if 	((tstPassed-(pow(2,loc_xml_numberOfBits-1)))==0)
				{
					printf("\nTST mngArincData4ShMem:...........PASSED\n");
				}
				else
				{
					printf("\nTST mngArincData4ShMem:.......NOT PASSED\n");
				}
				
				tstPassed=0;
				printf("\nPress any key to continue...\n");
				scanf("%79s",buffer);
				
				if (strcmp(cmd_exit,buffer)==0)
				{
					return 0;
				}
				else if	(strcmp(cmd_continue,buffer)==0) 
				{}
				else
				{}
			}
		break;//type_int8

		default:
		break;
	}
	
	return 0;
}
