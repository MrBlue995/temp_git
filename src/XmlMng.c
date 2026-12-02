#include "XmlMng.h"
#include <userint.h>
#include "IfMng_Arinc429.h"
#include "IfMng_Ethernet.h"
#include "IfMng_Stanag3910.h"
#include "cvixml.h"

const char         cIsEnabledStr[2][IF_MAX_SIZE_FIELD] = { VAL_DISABLED , VAL_ENABLED };
const unsigned int cIsEnabledVal[2]                 = { C_FALSE      , C_TRUE      };

extern const char         cChecksumAlgoStr[C_ALG_NUM][MAX_SIZE_FIELD];
extern const unsigned int cChecksumAlgoVal[C_ALG_NUM];

extern int  Xml_LoadIfEthernet         ( CVIXMLElement parent , tIfEthernet*   out );
extern int  Xml_LoadIfArinc429         ( CVIXMLElement parent , tIfArinc429*   out );
extern int  Xml_LoadIfStanag3910       ( CVIXMLElement parent , tIfMS3910*	   out );

extern void Xml_DeallocateIfEthernet   ( tIfEthernet*   );
extern void Xml_DeallocateIfArinc429   ( tIfArinc429*   );
extern void Xml_DeallocateIfStanag3910 ( tIfMS3910*     );

int	interfaceIdAddress = 0;
int	OUTOFRANGEFLAG = 0;
int	OUTOFRANGENADDR = 0;
		
		//-------------------
		//   UTILITIES XML
		//-------------------


/********************************************************************************/
/* Xml_GetParentN: goes "parent up" numLevels times and returns the element		*/
/********************************************************************************/
CVIXMLElement Xml_GetParentN ( CVIXMLElement  currElem  ,
                               int            numLevels )
{
	int           i=0;
	CVIXMLElement currChild=0, currParent=0;
	
    currChild = currElem;
    for ( i=0 ; i<numLevels ; i++ )
    {
    	CVIXMLGetParentElement ( currChild , &currParent );
    	currChild = currParent;
    }
    
    return currParent;
}


/*********************************************************************************/
/* Xml_AddChild: appends a child to input parent and sets label and string value */
/*********************************************************************************/
void Xml_AddChild ( CVIXMLElement  parent      ,
                    char*          child_label ,
                    char*          child_value ,
                    CVIXMLElement* child       )
{
    CVIXMLNewElement      (  parent , -1 , child_label , child );
	CVIXMLSetElementValue ( *child  , child_value );
}


/*********************************************************************************/
/* Xml_AddComment: appends a comment node after input element                    */
/*********************************************************************************/
void Xml_AddComment ( CVIXMLDocument inputXmlDoc  ,
                      CVIXMLElement  inputXmlElem ,
                      char*          input_text   )
{
	MSXMLObj_IXMLDOMDocument actX_docHandle =0;
	MSXMLObj_IXMLDOMElement  actX_elemHandle=0;
	MSXMLObj_IXMLDOMComment  actX_commHandle=0;
	MSXMLObj_IXMLDOMNode     actX_nodeHandle=0;

	CVIXMLGetDocumentActiveXHandle ( inputXmlDoc  , &actX_docHandle );
	CVIXMLGetElementActiveXHandle  ( inputXmlElem , &actX_elemHandle );

	MSXML_IXMLDOMDocumentcreateComment ( actX_docHandle , NULL, input_text     , &actX_commHandle );
    MSXML_IXMLDOMElementappendChild    ( actX_elemHandle, NULL, actX_commHandle, &actX_nodeHandle );
    
    CA_DiscardObjHandle ( actX_docHandle  );
    CA_DiscardObjHandle ( actX_elemHandle );
    CA_DiscardObjHandle ( actX_commHandle );
    CA_DiscardObjHandle ( actX_nodeHandle );
}


/*******************************************************************************************/
/* Xml_DisplayNode: prints labels and values of the num_node_childs childs of input parent */
/*******************************************************************************************/
void Xml_DisplayNode ( CVIXMLElement parent, int num_node_childs )
{
	int           i=0, currTagLen=0, currValLen=0;
	char          currTag[500]="", currVal[500]="";
	CVIXMLElement currChild;
	
	LogWrite ( "\n\n NODE:" );
	
	for (i=0; i<num_node_childs ; i++)
	{
		CVIXMLGetChildElementByIndex (parent, i , &currChild);
		
		CVIXMLGetElementTag         ( currChild ,  currTag    );
		CVIXMLGetElementTagLength   ( currChild , &currTagLen );
		CVIXMLGetElementValue       ( currChild ,  currVal    );
		CVIXMLGetElementValueLength ( currChild , &currValLen );
		
		sprintf  ( log_buffer , "- idx:%d   tagL:%02d, tag [%s]   vaL:%02d, val [%s]",
		                                   i, currTagLen, currTag, currValLen, currVal );
		LogWrite ( log_buffer );
		
		CVIXMLDiscardElement( currChild );

	}
}


/*********************************************************************************/
/* Xml_Check: if status!=0 get and print the error string, otherwise do nothing  */
/*********************************************************************************/
int Xml_Check ( CVIXMLStatus status )
{
    int res=0;
    
    if ( status != 0 )
    {
    	char ErrBuffer[ERR_BUFFER_SIZE]="";
    	int  ErrBufferLen=ERR_BUFFER_SIZE;
    	
    	CVIXMLGetErrorString ( status , ErrBuffer , ErrBufferLen );
    	
    	sprintf  ( log_buffer , "ERROR Xml_Check: [%s]" , ErrBuffer );
		LogWrite ( log_buffer );
    	
    	res = -1;
    }
    
    return res;
}


/*************************************************************************************/
/* Xml_GetChildElemValueByTag: given a parent element, searches for the child by tag */
/*                             and provides the associated string value              */
/*************************************************************************************/
int Xml_GetChildElemValueByTag ( CVIXMLElement parent , char* input_tag , char* output_value )
{
	int res = 0;
	
	CVIXMLElement loc_child=0;
	
	res = CVIXMLGetChildElementByTag ( parent , input_tag , &loc_child );
	
	res = CVIXMLGetElementValue      ( loc_child , output_value );
	
	CVIXMLDiscardElement( loc_child );
	
	return (res);
}


/**************************************************************************************/
/* Xml_ConvertStringToUint: searches input_string in stringx array; if found, returns */
/*                          the corresponding unsigned int value in valx array,       */
/*                          otherwise prints an error string                          */
/**************************************************************************************/
unsigned int Xml_ConvertStringToUint ( char*               input_string              ,
									   int                 num_possible_values       ,
                                       const char          stringx[][MAX_SIZE_FIELD] ,
                                       const unsigned int* valx                      )
{
	int i;
	
	for ( i=0 ; i<num_possible_values ; i++ )
	{
		if ( !strcmp ( (const char*)(input_string) , stringx[i] ) )
		{
			return valx[i];
		}
	}
	
	// error: not found matching string
	sprintf  ( log_buffer , "ERROR Xml_ConvertStringToUint: invalid value [%s][%d][%s]" ,
	                                    input_string , num_possible_values , stringx[0] );
	LogWrite ( log_buffer );
	
	return -1;
}

		
/*************************************************************************************/
/* Xml_ConvertAsciiToBytes: converts ASCII hex (ex.: "FF1122", len=3) to byte values */
/*                 (ex.: 0xFF 0x11 0x22); out_data is allocated inside this function */
/*************************************************************************************/
int Xml_ConvertAsciiToBytes ( char*           input_string ,
                              unsigned int    num_bytes    ,
                              unsigned char** out_data     )
{
	int  i, temp_val=0;
	char single_byte[3] = { 0x00 , 0x00 , 0x00 };

	if ( num_bytes > 0 )
	{
		// allocate and fill data buffer
		*out_data = (unsigned char*)malloc ( num_bytes * sizeof(unsigned char) );
		memset ( *out_data , 0x00 , (num_bytes * sizeof(unsigned char)) );
	
		for ( i=0 ; i<((strlen(input_string)+1)/3) ; i++ )
		{
			// copy each byte
			memcpy ( single_byte , &(input_string[i*3]) , 2 );
			
			// "FF " ---> 0xFF
			sscanf ( single_byte , "%x" , &temp_val );
			(*out_data)[i] = (unsigned char)temp_val;
		}
	}
	
	return 0;
}


/*************************************************************************************/
/* Xml_CreateHexString: creates ASCII string from buffer of hex value                */
/*                      ex.: 0x12 0x13 0x14 ---> "[0x12][0x13][0x14]"                */
/*************************************************************************************/
void Xml_CreateHexString ( unsigned char* input_string , unsigned int num_bytes , char* output_string )
{
	int  i , val;
	char temp[10]="";
	
	output_string[0] = '\0';

	for ( i=0 ; i<num_bytes ; i++ )
	{
		val = (int)input_string[i];
		
		sprintf  ( temp , "[0x%02x]" , val );

		strcat ( output_string , temp );
	}
}

		//--------------------
		//   XML DEALLOCATE
		//--------------------


/*************************************************************************************/
/* Xml_Deallocate: deallocates all structures allocated during XML file read         */
/*************************************************************************************/
void Xml_Deallocate ( void )
{
	
	// IF_DISCRETE_IO
	Xml_DeallocateIfDiscreteIo ( &IfDiscreteIo );
	
	
	// IF_RSCOM
	Xml_DeallocateIfRsCom      ( &IfRsCom      );
	
	
	// IF_ETHERNET
	Xml_DeallocateIfEthernet   ( &IfEthernet   );
	
	
	// IF_ARINC_429
	Xml_DeallocateIfArinc429   ( &IfArinc429   );
	
	
	// IF_MIL_STD_1553
	Xml_DeallocateIfStanag3910 ( &IfMS3910     );
	
	
}	


		//----------------
		//   XML LOADER
		//----------------


/*************************************************************************************/
/* Xml_FileLoad: reads input XML file contents and fills all IF structures           */
/*************************************************************************************/
int Xml_FileLoad ( char* XmlIcdFile )
{
	
	int            res=0;
	CVIXMLDocument currXmlDoc =0;
	CVIXMLElement  XmlRootElem=0;
    char	temp[100] = {0};

	OUTOFRANGENADDR = 0;
    
	sprintf  ( log_buffer , "\nLoading XML file [%s]...\n" , XmlIcdFile );
	LogWrite ( log_buffer );

    res += Xml_Check ( CVIXMLLoadDocument   ( XmlIcdFile , &currXmlDoc  ) );

    res += Xml_Check ( CVIXMLGetRootElement ( currXmlDoc , &XmlRootElem ) );
    
    
	if ( res < 0 )
	{
		LogWrite ( "ERROR Xml_FileLoad: could not load XML file contents" );
	}
	else
	{
		
		// Deallocate all IF structures
		Xml_Deallocate();
	
	
		// IF_DISCRETE_IO
		Xml_LoadIfDiscreteIo ( XmlRootElem , &IfDiscreteIo );
	
	
		// IF_RSCOM
		Xml_LoadIfRsCom      ( XmlRootElem , &IfRsCom      );
	
	
		// IF_ETHERNET
		Xml_LoadIfEthernet   ( XmlRootElem , &IfEthernet   );
	
	
		// IF_ARINC_429
		Xml_LoadIfArinc429   ( XmlRootElem , &IfArinc429   );
	

		// IF_MIL_STD_1553
		Xml_LoadIfStanag3910 ( XmlRootElem , &IfMS3910     );

		//out of range address e interface toggles
		if(!Xml_GetChildElemValueByTag ( XmlRootElem , LBL_INTIDADDR , temp ))
			sscanf ( temp , "%x" , &interfaceIdAddress );
		else{
			LogWrite("\n--------------------\nWARNING: INTERFACEIDADDRESS not found, application won't be able to toggles interfaces with signals\n--------------------\n");
			interfaceIdAddress = -1;
		}
		
		if(!Xml_GetChildElemValueByTag ( XmlRootElem , LBL_OUTADDRSTART , temp )){
			sscanf ( temp , "%x" , &OUTOFRANGEFLAG );
			IfShMem_Read((unsigned char *)&OUTOFRANGENADDR, OUTOFRANGEFLAG, 2);
			if (OUTOFRANGENADDR <= 0)
				LogWrite("\n--------------------\nWARNING: no bytes allocated for out of range buffer, application won't be able to send out of range signals\n--------------------\n");
			OUTOFRANGEFLAG += 2;
		}
		else{
			LogWrite("\n--------------------\nWARNING: OUTRANGEADDRSTART not found, application won't be able to send out of range signals\n--------------------\n");
			OUTOFRANGEFLAG = -1;
			OUTOFRANGENADDR = -1;
		}
		
	}
	

	CVIXMLDiscardElement (XmlRootElem);
	CVIXMLDiscardDocument(currXmlDoc );
	XmlRootElem=0;
    currXmlDoc =0;
    
    
    return res;
    
}
