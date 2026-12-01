#ifndef MNG_XML_H
#define MNG_XML_H

	
#include "mng_SharedMemory.h"
#include "mng_TestProc.h"
//#include "mng_TestProc_RPC.h"
#include "cvixml.h"
#include "IfMng_Checksum.h"


// path of CSCI XML files
#define   XML_TEST_SCRIPT_PATH   		 ".\\STTE_TEST_PROC.xml"


// max size for error string
#define   ERR_BUFFER_SIZE                500


// generic labels and values
#define	  LBL_CARDNUM				 	 "MODULE_NUMBER"
#define   LBL_STTE_SW                    "STTE_SW"
#define   LBL_NAME                       "NAME"
#define   LBL_DESCRIPTION                "DESCRIPTION"
#define   LBL_IS_ENABLED                 "IS_ENABLED"
#define   LBL_MSG_FIELDS                 "MSG_FIELDS"
#define   LBL_FIELD                      "FIELD"
#define   LBL_TX_MESSAGES				 "TX_MESSAGES"
#define   LBL_MSG_TX					 "MSG_TX"
#define   LBL_RX_MESSAGES				 "RX_MESSAGES"
#define   LBL_MSG_RX                     "MSG_RX"
#define   LBL_SHMEM_ADDRESS              "SHMEM_ADDRESS"
#define   LBL_DEFAULTDATAWORD			 "DEFAULT_DATAWORD"
#define   LBL_SHMEM_OFFSET               "SHMEM_OFFSET"
#define   LBL_SCALING_FACTOR             "SCALING_FACTOR"
#define   LBL_MAXRANGE_VALUE             "MAXRANGEVALUE"
#define   LBL_MINRANGE_VALUE             "MINRANGEVALUE"
#define   LBL_OFFSET_VALUE               "OFFSET"
#define	  LBL_DATA_TYPE					 "DATA_TYPE"
#define   LBL_SHMEM_SIZE                 "SHMEM_SIZE"
#define   LBL_SHMEM_FLAG_ADDRESS         "SHMEM_FLAG_ADDRESS"
#define   LBL_SHMEM_FLAG_CONTINUOUS      "SHMEM_FLAG_CONTINUOUS"
#define   LBL_SHMEM_MASK                 "SHMEM_MASK"
#define   LBL_SHMEM_WTYPE				 "SHMEM_WTYPE"
#define   LBL_CHK_ALGO                   "CHK_ALGO"

#define   VAL_ENABLED                    "TRUE"
#define   VAL_DISABLED                   "FALSE"

#define   VAL_HEX                        "HEX"
#define   VAL_ASCII                      "ASCII"
#define   VAL_SMVALUE                    "SMVALUE"
#define   VAL_CHECKSUM                   "CHECKSUM"
#define	  VAL_SHMEM_TYPE_WRITE			 "WRITE"
#define   VAL_SHMEM_TYPE_SEND			 "SEND"
#define	  VAL_SHMEM_TYPE_NA				 "NA"

#define   C_HEX							 0
#define   C_ASCII						 1
#define   C_SMVALUE                      2
#define   C_CHECKSUM                     3
#define	  C_SHMEM_TYPE_WRITE			 0
#define   C_SHMEM_TYPE_SEND			     1 
#define	  C_SHMEM_TYPE_NA				 2

#define   VAL_ASYNC_TX                   "ASYNC"


// specific labels and values for IF_DISCRETE_IO
#define   LBL_IF_DISCRETE_IO             "IF_DISCRETE_IO"
#define   LBL_PXI_BOARDS                 "PXI_BOARDS"
#define   LBL_BOARD0_NAME                "BOARD_0_NAME"
#define   LBL_BOARD1_NAME                "BOARD_1_NAME"
#define   LBL_BOARD2_NAME                "BOARD_2_NAME"
#define   LBL_BOARD3_NAME                "BOARD_3_NAME"
#define   LBL_BOARD4_NAME                "BOARD_4_NAME"
#define   LBL_BOARD5_NAME                "BOARD_5_NAME"
#define   LBL_BOARD6_NAME                "BOARD_6_NAME"
#define   LBL_BOARD7_NAME                "BOARD_7_NAME"
#define   LBL_PXI_PORTS                  "PXI_PORTS"
#define   LBL_PORT0_NAME                 "INPUT_PORT_0_NAME"
#define   LBL_PORT1_NAME                 "INPUT_PORT_1_NAME"
#define   LBL_PORT2_NAME                 "INPUT_PORT_2_NAME"
#define   LBL_PORT3_NAME                 "OUTPUT_PORT_3_NAME"
#define   LBL_PORT4_NAME                 "OUTPUT_PORT_4_NAME"
#define   LBL_PORT5_NAME                 "OUTPUT_PORT_5_NAME"
#define   LBL_SIGNALS                    "SIGNALS"
#define   LBL_SIGNAL                     "SIGNAL"
#define   LBL_DIO_TYPE                   "TYPE"
#define   LBL_DIO_BOARD                  "BOARD"
#define   LBL_DIO_PORT                   "PORT"
#define   LBL_DIO_PIN                    "PIN"
#define   LBL_DIO_ON_VALUE               "ON_VALUE"

#define   VAL_BOARD0                     "0"
#define   VAL_BOARD1                     "1"
#define   VAL_BOARD2                     "2"
#define   VAL_BOARD3                     "3"
#define   VAL_BOARD4                     "4"
#define   VAL_BOARD5                     "5"
#define   VAL_BOARD6                     "6"
#define   VAL_BOARD7                     "7"

#define   VAL_PORT0                      "0"
#define   VAL_PORT1                      "1"
#define   VAL_PORT2                      "2"
#define   VAL_PORT3                      "3"
#define   VAL_PORT4                      "4"
#define   VAL_PORT5                      "5"

#define   VAL_PIN0                       "0"
#define   VAL_PIN1                       "1"
#define   VAL_PIN2                       "2"
#define   VAL_PIN3                       "3"
#define   VAL_PIN4                       "4"
#define   VAL_PIN5                       "5"
#define   VAL_PIN6                       "6"
#define   VAL_PIN7                       "7"

#define   VAL_INPUT                      "INPUT"
#define   VAL_OUTPUT                     "OUTPUT"
#define   VAL_ON_HIGH                    "1"
#define   VAL_ON_LOW                     "0"
#define   VAL_MASK_BIT0                  "01"
#define   VAL_MASK_BIT1                  "02"
#define   VAL_MASK_BIT2                  "04"
#define   VAL_MASK_BIT3                  "08"
#define   VAL_MASK_BIT4                  "10"
#define   VAL_MASK_BIT5                  "20"
#define   VAL_MASK_BIT6                  "40"
#define   VAL_MASK_BIT7                  "80"


// specific labels and values for IF_RSCOM
#define   LBL_IF_RSCOM					 "IF_RSCOM"
#define   LBL_RS_COM                     "COM"
#define   LBL_RS_RATE                    "RS_RATE"
#define   LBL_RS_PARITY                  "RS_PARITY"
#define   LBL_RS_DATA_BITS               "RS_DATA_BITS"
#define   LBL_RS_STOP_BITS               "RS_STOP_BITS"
#define   LBL_RS_HANDSHAKE               "RS_HANDSHAKE"
#define   LBL_RS_RX_MSG_TO_MSEC          "RS_RX_MSG_TO_MSEC"
#define   LBL_RS_TERM_FILE               "RS_TERMINAL_FILE"
#define   LBL_RS_TX_PERIOD               "RS_TX_PERIOD"
#define   LBL_RS_ACK                     "RS_ACK"
#define   LBL_RS_NUM_BYTES               "RS_NUM_BYTES"
#define   LBL_RS_ACK_STRING              "RS_ACK_STRING"
#define   LBL_RS_TIMEOUT_MSEC            "RS_TIMEOUT_MSEC"
#define   LBL_RS_NACK                    "RS_NACK"
#define   LBL_RS_TYPE                    "RS_TYPE"
//#define   LBL_RS_OFFSET                  "RS_OFFSET"
#define   LBL_RS_VALUE                   "RS_VALUE"
#define   LBL_RS_STR_LEN                 "RS_STR_LEN"

#define   VAL_PARITY_NONE                "NONE"
#define   VAL_PARITY_EVEN                "EVEN"
#define   VAL_PARITY_ODD                 "ODD"
#define   VAL_PARITY_MARK                "MARK"
#define   VAL_PARITY_SPACE               "SPACE"
#define   VAL_DATA_BITS_5                "5"
#define   VAL_DATA_BITS_6                "6"
#define   VAL_DATA_BITS_7                "7"
#define   VAL_DATA_BITS_8                "8"
#define   VAL_STOP_BITS_1                "1"
#define   VAL_STOP_BITS_2                "2"
#define   VAL_HANDSHAKE_OFF              "OFF"
#define   VAL_HANDSHAKE_RTS              "RTS/CTS"
#define   VAL_HANDSHAKE_XON              "XON/XOFF"


// specific labels and values for IF_ETHERNET
#define   LBL_IF_ETHERNET                "IF_ETHERNET"
#define   LBL_ETH_SOCKET                 "SOCKET"
#define   LBL_ETH_PROTOCOL               "PROTOCOL"
#define   LBL_ETH_LOCAL_IP               "LOCAL_IP"
#define   LBL_ETH_LOCAL_PORT             "LOCAL_PORT"
#define   LBL_ETH_REMOTE_IP              "UDP_REMOTE_IP"
#define   LBL_ETH_REMOTE_PORT            "UDP_REMOTE_PORT"
#define   LBL_ETH_TX_PERIOD              "TX_PERIOD"
#define   LBL_ETH_ACK                    "ACK"
#define   LBL_ETH_NUM_BYTES              "NUM_BYTES"
#define   LBL_ETH_ACK_STRING             "ACK_STRING"
#define   LBL_ETH_TIMEOUT_MSEC           "TIMEOUT_MSEC"
#define   LBL_ETH_NACK                   "NACK"
#define   LBL_ETH_TYPE                   "TYPE"
//#define   LBL_ETH_OFFSET               "OFFSET"
#define   LBL_ETH_VALUE                  "VALUE"
#define   LBL_ETH_STR_LEN                "STR_LEN"

#define   VAL_UDP                        "UDP"
#define   VAL_TCP                        "TCP"


// specific labels and values for IF_ARINC_429
#define   LBL_IF_ARINC_429               "IF_ARINC_429"
#define   LBL_429_CHANNELS_TX		     "CHANNELS_TX"
#define   LBL_429_CHANNELS_RX			 "CHANNELS_RX"
#define   LBL_429_CHANNEL				 "CHANNEL"
#define   LBL_429_CHANNEL_NUM            "CHANNEL_NUM"
#define   LBL_429_CHANNEL_PARITY         "CHANNEL_PARITY"
#define   LBL_429_CHANNEL_SPEED          "CHANNEL_SPEED"
#define	  LBL_429_CHANNEL_FRAME_TIME	 "CHANNEL_FRAME_TIME_MS"
#define   LBL_429_LABELS                 "LABELS"
#define   LBL_429_LABEL                  "LABEL"
#define   LBL_429_LABEL_DEC_NUM          "LABEL_DEC_NUM"
#define   LBL_429_TRANSFER_PERIOD_MSEC   "TRANSFER_PERIOD_MSEC"
#define   LBL_429_USE_SDI_FOR_DATA       "USE_SDI_FOR_DATA"
#define   LBL_SHMEM_SDI_ADDRESS          "SHMEM_SDI_ADDRESS"
#define   LBL_SHMEM_SSM_ADDRESS          "SHMEM_SSM_ADDRESS"
#define   LBL_SHMEM_FLAG_ADDRESS         "SHMEM_FLAG_ADDRESS"
#define   LBL_ACK						 "ACK"
#define   LBL_NACK						 "NACK"
#define   LBL_SHMEM_OFFSET               "SHMEM_OFFSET"
/*gt*/
#define   LBL_SHMEM_SDI_VALUE            "SHMEM_SDI_VALUE"
#define   LBL_SHMEM_SSM_VALUE            "SHMEM_SSM_VALUE"
/*gt*/
#define   LBL_429_BIT_START              "BIT_START"
#define   LBL_429_BIT_LEN                "BIT_LEN"
#define   LBL_429_SEL_ARINC_CODING		 "SELARINC429CODING"
#define   LBL_429_BNR_SCALE				 "BNR_SCALE"
#define   LBL_429_MAX_RANGE_VALUE		 "MAXRANGEVALUE"
#define   LBL_429_MIN_RANGE_VALUE		 "MINRANGEVALUE"
#define   LBL_429_OFFSET_VALUE		 	 "OFFSET"
#define   LBL_429_DATA_TYPE				 "DATA_TYPE"

#define   VAL_ARINC_SPEED_HIGH           "HIGH"
#define   VAL_ARINC_SPEED_LOW            "LOW"
#define   VAL_USE_SDI_FOR_DATA           "TRUE"
#define   VAL_DONT_USE_SDI_FOR_DATA      "FALSE"


// specific labels and values for IF_MIL_STD_1553 STANAG
#define   LBL_IF_STANAG_3910             "IF_MIL_STD_1553"
#define   LBL_1553_IP_ADDRESS            "IP_ADDRESS"
#define   LBL_1553_MODULE                "MODULE"
#define   LBL_1553_M1553_CHANNELS        "M1553_CHANNELS"
#define   LBL_1553_M1553_CHANNEL         "M1553_CHANNEL"
#define   LBL_1553_BUS_CONTROLLER        "BUS_CONTROLLER"
#define   LBL_1553_CH_ID                 "CH_ID"
#define   LBL_1553_CH_RESP_TIMEOUT_USEC  "CH_RESPONSE_TIMEOUT_USEC"
#define   LBL_1553_CH_BUS_COUPLING       "CH_BUS_COUPLING"
#define   LBL_1553_CH_BUS_TERMINATION    "CH_BUS_TERMINATION"
#define   LBL_1553_CH_BIT_RATE           "CH_BIT_RATE"
#define   LBL_1553_BC_TRANSFERS			 "TRANSFERS"
#define   LBL_1553_BC_TRANSFER           "TRANSFER"
#define   LBL_1553_TRANSFER_NAME         "TRANSFER_NAME"
#define   LBL_1553_TRANSFER_TYPE         "TRANSFER_TYPE"
#define   LBL_1553_BUS_TYPE              "BUS_TYPE"
#define   LBL_1553_TX_RT_ADDRESS         "TX_RT_ADDRESS"
#define   LBL_1553_TX_RT_SA_MC           "TX_RT_SUBADDRESS_MODECODE"
#define   LBL_1553_RX_RT_ADDRESS         "RX_RT_ADDRESS"
#define   LBL_1553_RX_RT_SA_MC           "RX_RT_SUBADDRESS_MODECODE"
#define   LBL_1553_WC_MC                 "WORDCOUNT_MODECODE"
#define   LBL_1553_DATA_WORD			 "DATA_WORD"
#define   LBL_1553_BIT_START			 "BIT_START"
#define   LBL_1553_BIT_LEN               "BIT_LEN"
#define   LBL_1553_MINOR_FRAMES          "MINOR_FRAMES"
#define   LBL_1553_MINOR_FRAME           "MINOR_FRAME"
#define   LBL_1553_MINORF_TIME_USEC      "MINOR_FRAME_TIME_USEC"
#define   LBL_1553_MINORF_NAME           "MINOR_FRAME_NAME"
#define   LBL_1553_MINORF_TRANSFERS      "MINOR_FRAME_TRANSFERS"
#define   LBL_1553_MINORF_TRANSFER_NAME  "MINOR_FRAME_TRANSFER_NAME"
#define   LBL_1553_MAJOR_FRAME           "MAJOR_FRAME"
#define   LBL_1553_NUM_EXECUTIONS        "NUMBER_OF_EXECUTIONS"
#define   LBL_1553_MAJORF_TIME_USEC      "MAJOR_FRAME_TIME_USEC"
#define   LBL_1553_MAJORF_MINORFRAMES    "MAJOR_FRAME_MINOR_FRAMES"
#define   LBL_1553_MAJORF_MINORF_NAME    "MAJOR_FRAME_MINOR_FRAME_NAME"
#define   LBL_1553_ACYCLIC_FRAMES        "ACYCLIC_FRAMES"
#define   LBL_1553_ACYCLIC_FRAME         "ACYCLIC_FRAME"
#define   LBL_1553_ACYCLICF_PRIORITY     "FRAME_PRIORITY"
#define   LBL_1553_ACYCLICF_NAME         "ACYCLIC_FRAME_NAME"
#define   LBL_1553_ACYCLICF_TRANSFERS    "ACYCLIC_FRAME_TRANSFERS"
#define   LBL_1553_ACYCLICF_TRANSF_NAME  "ACYCLIC_FRAME_TRANSFER_NAME"
#define   LBL_1553_REMOTE_TERMINAL       "REMOTE_TERMINAL"
#define   LBL_1553_RT_ADDRESS	         "RT_ADDRESS"
#define   LBL_1553_RT_SUBADDRESS         "RT_SUBADDRESS"

#define   LBL_1553_SEL_MILSTD_CODING	 "SELMILSTD1553CODING"
#define   LBL_1553_SCALING_FACTOR		 "SCALING_FACTOR"
#define   LBL_1553_MAX_RANGE_VALUE		 "MAXRANGEVALUE"
#define   LBL_1553_MIN_RANGE_VALUE		 "MINRANGEVALUE"
#define   LBL_1553_OFFSET_VALUE		 	 "OFFSET"
#define   LBL_1553_DATA_TYPE			 "DATA_TYPE"

#define   VAL_COUPLING_TRANSFORMER       "TRANSFORMER"
#define   VAL_COUPLING_DIRECT			 "DIRECT"
#define   VAL_COUPLING_ISOLATED     	 "ISOLATED"
#define   VAL_COUPLING_EXTERNAL			 "EXTERNAL"
#define   VAL_COUPLING_WRAP				 "WRAP"

#define   VAL_TERMINATION_NONE           "NONE"
#define   VAL_TERMINATION_HALF           "HALF"
#define   VAL_TERMINATION_FULL           "FULL"

#define   VAL_ASYNCFR_NOMODE             "NA"
#define   VAL_ASYNCFR_LOW                "LOW"
#define   VAL_ASYNCFR_HIGH               "HIGH"

#define   VAL_BITRATE_1MHZ               "1MHZ"
#define   VAL_BITRATE_500KHZ             "500KHZ"

#define   VAL_TRANSFERTYPE_BC_TO_RT      "BC_TO_RT"
#define   VAL_TRANSFERTYPE_RT_TO_BC      "RT_TO_BC"
#define   VAL_TRANSFERTYPE_RT_TO_RT      "RT_TO_RT"

#define   VAL_BUSTYPE_BOTH               "BOTH"
#define   VAL_BUSTYPE_PRIMARY            "PRIMARY"
#define   VAL_BUSTYPE_SECONDARY          "SECONDARY"

#define   VAL_CONTINUOUSLY               "CONTINUOUSLY"





// specific labels and values for IF_MIL_STD_1553
#define   LBL_IF_MIL_STD_1553            "IF_MIL_STD_1553"
#define   LBL_1553_BC_CHANNELS           "BC_CHANNELS"
#define   LBL_1553_BC_CHANNEL            "BC_CHANNEL"
#define   LBL_1553_CH_ID                 "CH_ID"
#define   LBL_1553_CH_RESP_TIMEOUT_USEC  "CH_RESPONSE_TIMEOUT_USEC"
#define   LBL_1553_CH_BUS_COUPLING       "CH_BUS_COUPLING"
#define   LBL_1553_CH_BIT_RATE           "CH_BIT_RATE"
#define   LBL_1553_BC_TRANSFERS			 "TRANSFERS"
#define   LBL_1553_BC_TRANSFER           "TRANSFER"
#define   LBL_1553_TRANSFER_NAME         "TRANSFER_NAME"
#define   LBL_1553_TRANSFER_TYPE         "TRANSFER_TYPE"
#define   LBL_1553_BUS_TYPE              "BUS_TYPE"
#define   LBL_1553_TX_RT_ADDRESS         "TX_RT_ADDRESS"
#define   LBL_1553_TX_RT_SA_MC           "TX_RT_SUBADDRESS_MODECODE"
#define   LBL_1553_RX_RT_ADDRESS         "RX_RT_ADDRESS"
#define   LBL_1553_RX_RT_SA_MC           "RX_RT_SUBADDRESS_MODECODE"
#define   LBL_1553_WC_MC                 "WORDCOUNT_MODECODE"
#define   LBL_1553_DATA_WORD			 "DATA_WORD"
#define   LBL_1553_BIT_START			 "BIT_START"
#define   LBL_1553_BIT_LEN               "BIT_LEN"
#define   LBL_1553_MINOR_FRAMES          "MINOR_FRAMES"
#define   LBL_1553_MINOR_FRAME           "MINOR_FRAME"
#define   LBL_1553_MINORF_NAME           "MINOR_FRAME_NAME"
#define   LBL_1553_MINORF_TRANSFERS      "MINOR_FRAME_TRANSFERS"
#define   LBL_1553_MINORF_TRANSFER_NAME  "MINOR_FRAME_TRANSFER_NAME"
#define   LBL_1553_MAJOR_FRAME           "MAJOR_FRAME"
#define   LBL_1553_NUM_EXECUTIONS        "NUMBER_OF_EXECUTIONS"
#define   LBL_1553_MINORF_TIME_USEC      "MINOR_FRAME_TIME_USEC"
#define   LBL_1553_MAJORF_MINORFRAMES    "MAJOR_FRAME_MINOR_FRAMES"
#define   LBL_1553_MAJORF_MINORF_NAME    "MAJOR_FRAME_MINOR_FRAME_NAME"
#define   LBL_1553_ACYCLIC_FRAMES        "ACYCLIC_FRAMES"
#define   LBL_1553_ACYCLIC_FRAME         "ACYCLIC_FRAME"
#define   LBL_1553_ACYCLICF_NAME         "ACYCLIC_FRAME_NAME"
#define   LBL_1553_ACYCLICF_TRANSFERS    "ACYCLIC_FRAME_TRANSFERS"
#define   LBL_1553_ACYCLICF_TRANSF_NAME  "ACYCLIC_FRAME_TRANSFER_NAME"


#define   VAL_COUPLING_ISOLATED          "ISOLATED"
#define   VAL_COUPLING_TRANSFORMER       "TRANSFORMER"
#define   VAL_COUPLING_DIRECT			 "DIRECT"
#define   VAL_COUPLING_EXTERNAL			 "EXTERNAL"
#define   VAL_COUPLING_WRAP              "WRAP"

#define   VAL_BITRATE_1MHZ               "1MHZ"
#define   VAL_BITRATE_500KHZ             "500KHZ"

#define   VAL_TRANSFERTYPE_BC_TO_RT      "BC_TO_RT"
#define   VAL_TRANSFERTYPE_RT_TO_BC      "RT_TO_BC"
#define   VAL_TRANSFERTYPE_RT_TO_RT      "RT_TO_RT"

#define   VAL_BUSTYPE_BOTH               "BOTH"
#define   VAL_BUSTYPE_PRIMARY            "PRIMARY_ONLY"
#define   VAL_BUSTYPE_SECONDARY          "SECONDARY_ONLY"

#define   VAL_CONTINUOUSLY               "CONTINUOUSLY"

// specific labels and values for XML test scripts
#define   LBL_STTE_TEST_PROC             "STTE_TEST_PROC"
#define   LBL_STEPS                      "STEPS"
#define   LBL_STEP                       "STEP"
#define   LBL_STEP_OP_TYPE               "OPERATION"
#define   LBL_STEP_WR_BYTES  			 "HEX_DATA"
#define   LBL_STEP_POST_DELAY			 "POST_DELAY_MSEC"

#define   VAL_SM_WRITE                   "SM_WRITE"
#define   VAL_SM_READ					 "SM_READ"



const char         cIsEnabledStr[2][IF_MAX_SIZE_FIELD];
const unsigned int cIsEnabledVal[2];
const char         cChecksumAlgoStr[C_ALG_NUM][IF_MAX_SIZE_FIELD];
const unsigned int cChecksumAlgoVal[C_ALG_NUM];


void          Xml_GetChildElemValueByTag ( CVIXMLElement , char* , char* );
int          Xml_GetAttributeValueByTag ( CVIXMLElement parent , char* input_tag , char* output_value );
unsigned int  Xml_ConvertStringToUint    ( char* , int , const char [][MAX_SIZE_FIELD] , const unsigned int* );


// XML utilities
CVIXMLElement Xml_GetParentN             ( CVIXMLElement , int );
void          Xml_AddChild               ( CVIXMLElement , char* , char* , CVIXMLElement* );
void          Xml_AddComment             ( CVIXMLDocument , CVIXMLElement , char* );
int	          IF_Xml_GetChildElemValueByTag ( CVIXMLElement , char* , char* );

unsigned int  IF_Xml_ConvertStringToUint    ( char* , int , const char [][IF_MAX_SIZE_FIELD] , const unsigned int* );
int           Xml_ConvertAsciiToBytes    ( char* , unsigned int , unsigned char** );
void          Xml_CreateHexString        ( unsigned char* , unsigned int , char* );


// XML file generate/load/deallocate
int  Xml_FileGenerate ( void );
int  Xml_FileLoad     ( char* XmlIcdFile );
void Xml_Deallocate   ( void );


// XML test script management
int  Xml_WriteTestScript      ( void );
int  Xml_LoadTestScript       ( char* script_file , tTestScript* out );
void Xml_DeallocateTestScript ( tTestScript* out );


			
// prototypes
int		Xml_LoadShMemSignals ( char* inputXmlFile , tSharedMemory* out );
int		Xml_LoadTestScript   ( char* inputXmlFile , tTestScript*   out );
int		Xml_LoadSwiSignals   ( char* inputXmlFile , tSwiSignals*   out );

int Xml_LoadLedConfig(const char* inputXmlFile, ControlPanelConfig* out);
void GenerateLedGui(int panelHandle, ControlPanelConfig* cfg);
void ClearLedGui(int panelHandle, ControlPanelConfig* cfg);




















#endif	//MNG_XML_H

