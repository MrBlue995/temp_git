
#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H


//int DMngFromMagentaToArinc429_Thread_Running = 0;
//int DMngFromMagentaToArinc429_Thread_Id      = 0;
//int DMngFromMagentaToArinc429_Thread_Exit    = 0;


	//#ifndef  _DATA_TEST_
	//#define  _DATA_TEST_

/*********************************************************************************/
/* 							INPUT DATA TEST								         */
/*********************************************************************************/


enum sel_data_type
{
	 defaultval			= 0,
	 type_int8			= 2,
	 type_int16			= 3,
	 type_int32			= 4,
	 type_uint8			= 5, 	
	 type_uint16		= 6,	
	 type_uint32		= 8,
	 type_float			= 9,
	 type_double		= 10,
	 type_int64			= 11,
	 type_uint64		= 12,
	 type_fixedpoint16 	= 13,
};


typedef struct ArincCoding
{ 
    char   str_xml_selArinc429Coding;
    char   str_xml_numberOfBits;
    double str_xml_maxRangeValue;
    double str_xml_minRangeValue;
    double str_xml_scaling_factor;
    char   str_str_xml_fractionalLength;
    char   str_xml_data_type;
    char   str_xml_bitStart;
    char   str_xml_bitLength;
    int    str_xml_label;
} tst_ARC;


#define EN_DEBUG			  1

#define selectDataTypeTest	  1    // 1 is int8; 
							       // 2 is int16;
							       // 3 is int32;
							       // 4 is unsigned int8;
							       // 5 is unsigned int16;
							       // 6 is unsigned int32;
								   // 7 is double
								   // 8 is float
								   // 9 is int64
								   // 10 is unsigned int64


#define selectSign			  1    // 1 is positive;
							       // 2 is negative;

#define num_label			  3
#define max_num_label		  10

#define max_num_field		  16
#define max_num_of_bits		  24
#define const_max_double	  pow(2,1023)
#define const_scaling		  pow(2,-1022)
#define max_uchar 			  255
#define min_uchar 			  0
#define max_uint  			  65535
#define min_uint  			  0
#define max_ulong_int		  4294967295
#define min_ulong_int		  0
#define max_char			  127
#define min_char			  -127
#define max_int				  32767
#define min_int				  -32767
#define max_long_int		  2147483647
#define min_long_int		  -2147483647
#define man_double			  52
#define exp_double		      11
#define man_float			  23
#define exp_float			  8
#define sign_bit			  6  //29
#define dbl_sign_bit		  64
#define man_offset			  1023
#define exp_range			  2046
#define LOG2(X)				  log10(X)/log10(2)
#define ARC_COD_BNR			  1
#define ARC_COD_DISC		  2
#define ARC_COD_BCD			  3
#define LENGTH_DATA_TEST_INT  100



#define DATA_TEST_INT         {-272,6165,150,6907,17191,6955,-1209,-7078,18418,-3818,10490,8553,6760,3899,-5687,7693,-1149,197,-324,-4526,-11911,-4185,12377,20043,-400,6331,4333,-16543,1882,-9118,-15916,-7012,16813,912,-10744,7162,4917,-3095,5593,-2843,-12746,-12579,-1366,-9584,-5242,530,1448,-15655,3132,-931,6442,8553,-13168,6348,1576,13011,1884,-7388,-20463,-10190,-12079,1547,-13467,-13989,1419,19060,-8677,-15963,-23202,-8857,5412,-1731,217,6781,14642,-19276,-4309,-7305,-6799,-25737,-13060,12012,6870,911,7134,-13725,-1560,-3726,7494,14814,-8739,10854,564,12792,9854,-9327,19151,-14392,2149,15819};
#define DATA_TEST	          DATA_TEST_INT	


tst_ARC*        ptTstARC[max_num_field]; 


#define 		xml_numberOfBits							6   //16
#define 		xml_max_numberOfBits						20 

   
#define INIT_OPERATIVE(l) for (i=2; i<l;i++) {op_weightingVector(i)=2^(-(i-1)); } for (i=1; i<l-1;i++) {op_weightingTable(i)=xml_maxRangeValue*op_weightingVector(i+1); }
                      

	//#endif


// prototypes
extern int  xToBNR	( unsigned  int    _xml_selArinc429Coding,
                      unsigned  int    _xml_numberOfBits     ,
					  			char   _data_PosSignBit		 ,
					  			char   _data_SelSetSignBit	 , //this is to choose the select mode of sign bit: 
					  			  							   //	- if 1 then loc_sign_bit	= _xml_numberOfBits+1; 
					  			  							   // - if 2 then loc_sign_bit	= _data_PosSignBit                      
                      unsigned  int    _xml_maxRangeValue    ,
                      unsigned  int    _xml_minRangeValue    ,
                      unsigned  int    _xml_fractionalLength ,
                      unsigned  int    _xml_bitStart		 ,
                      unsigned  int    _xml_bitLength		 ,
                      unsigned  int    _xml_dataType		 ,
                      		   void*   _op_weightingVector   ,
                      		   void*   _op_weightingTable	 ,
                      		   void*   _data_input		     ,
                      		   void*   _data_output          );

extern void bnrToX  ( unsigned 	  int  	_xml_selArinc429Coding	,
					  unsigned    int  	_xml_numberOfBits		,
					  			  char  _xml_BitStart			,
					  			  char  _data_PosSignBit		,
					  			  char  _data_SelSetSignBit		,  //this is to choose the select mode of sign bit: 
					  			  								   //	- if 1 then loc_sign_bit	= _xml_numberOfBits+1; 
					  			  								   // - if 2 then loc_sign_bit	= _data_PosSignBit
                      unsigned 	 int    _xml_dataType		    ,					  			  								 
						 		 void*  _op_weightingTable		,
						 		  int* 	_data_input				,
						 		 void*  _data_output	        );

extern char opBit (unsigned char _bitPos			    , 
			       unsigned char 		_data_type		,
			       void* 				_dataH			,
			       void* 				_dataL			,
			       unsigned char		type_operation	);

extern char whatsBit(unsigned char _bitPos	,                                  
			unsigned char _data_type		,                                    
			void* _dataH					,
			void* _dataL                    );                      

char mngArincData4ShMem(unsigned int _xmlBitStart				,
						unsigned int _xmlBitLength				, 
						unsigned int _xmlLabel					,
						int 		 _xml_selArinc429Coding 	,
						double		 _xml_scaling_factor		,
						double		 _xml_maxRangeValue			,
                     	unsigned int _xml_dataType		  		,						
						void*		 _data_input				,						
						void*		 _data_output 						
						); 
extern int 	tst_opBit_whatsBit(void);
extern int 	tst_xToBNR_bnrToX (void);
extern void tst_init_ArincCoding(void);
extern char tst_getArincCodingIndex(unsigned int _index);
extern char tst_mngArincData4ShMem(void);


extern const unsigned char BYTE_ZERO;
extern const unsigned char BYTE_ONE;



#endif	//DATA_MANAGER_H 
