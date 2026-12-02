/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 2001-2021.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       cvixml.h                                                      */
/* Purpose:     provides functions to create and edit XML documents           */
/*                                                                            */
/*============================================================================*/

#ifndef _CVIXML_HEADER_
#define _CVIXML_HEADER_

//-----------------------------------------------------------------------------
// Include files
//-----------------------------------------------------------------------------
#include "msxmldom.h"
#include <toolbox.h>

#ifdef __cplusplus
extern "C" {
#endif

//-----------------------------------------------------------------------------
// Constants and macros
//-----------------------------------------------------------------------------
#define E_CVIXML_INVALID_INDEX 		(E_CVIAUTO_USER_ERROR_BASE + (0x100))
#define E_CVIXML_INVALID_PATH 		(E_CVIAUTO_USER_ERROR_BASE + (0x101))
#define E_CVIXML_INVALID_DOCUMENT	(E_CVIAUTO_USER_ERROR_BASE + (0x102))

//-----------------------------------------------------------------------------
// Type definitions
//-----------------------------------------------------------------------------
typedef intptr_t	CVIXMLDocument;
typedef intptr_t	CVIXMLElement;
typedef intptr_t	CVIXMLAttribute;
typedef HRESULT		CVIXMLStatus;

//-----------------------------------------------------------------------------
// Document functions
//-----------------------------------------------------------------------------
CVIXMLStatus CVIFUNC CVIXMLLoadDocumentAnsi(const char *fullPath,
	CVIXMLDocument *doc);
CVIXMLStatus CVIFUNC CVIXMLLoadDocumentUtf8(const char *fullPath,
	CVIXMLDocument *doc);
CVIXMLStatus CVIFUNC CVIXMLNewDocumentAnsi(const char *rootElementName,
	CVIXMLDocument *doc);
CVIXMLStatus CVIFUNC CVIXMLNewDocumentUtf8(const char *rootElementName,
	CVIXMLDocument *doc);
CVIXMLStatus CVIFUNC CVIXMLSaveDocumentAnsi(CVIXMLDocument doc,
	int formatDoc,
	const char *fullPath);
CVIXMLStatus CVIFUNC CVIXMLSaveDocumentUtf8(CVIXMLDocument doc,
	int formatDoc,
	const char *fullPath);
void CVIFUNC CVIXMLDiscardDocument(CVIXMLDocument doc);
CVIXMLStatus CVIFUNC CVIXMLGetRootElement(CVIXMLDocument doc,
	CVIXMLElement *elem);
void CVIFUNC CVIXMLLineFormatXMLDocumentAnsi(const char *fullPath);
void CVIFUNC CVIXMLLineFormatXMLDocumentUtf8(const char *fullPath);

#ifdef CVI_UTF8
#define CVIXMLLoadDocument          CVIXMLLoadDocumentUtf8
#define CVIXMLNewDocument           CVIXMLNewDocumentUtf8
#define CVIXMLSaveDocument          CVIXMLSaveDocumentUtf8
#define CVIXMLLineFormatXMLDocument CVIXMLLineFormatXMLDocumentUtf8
#else
#define CVIXMLLoadDocument          CVIXMLLoadDocumentAnsi
#define CVIXMLNewDocument           CVIXMLNewDocumentAnsi
#define CVIXMLSaveDocument          CVIXMLSaveDocumentAnsi
#define CVIXMLLineFormatXMLDocument CVIXMLLineFormatXMLDocumentAnsi
#endif

//-----------------------------------------------------------------------------
// Element functions
//-----------------------------------------------------------------------------
CVIXMLStatus CVIFUNC CVIXMLNewElementAnsi(CVIXMLElement parent, int index,
	const char *tag, CVIXMLElement *elem);
CVIXMLStatus CVIFUNC CVIXMLNewElementUtf8(CVIXMLElement parent, int index,
	const char *tag, CVIXMLElement *elem);
CVIXMLStatus CVIFUNC CVIXMLSetElementValueAnsi(CVIXMLElement elem,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLSetElementValueUtf8(CVIXMLElement elem,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLGetElementTagLengthAnsi(CVIXMLElement elem,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetElementTagLengthUtf8(CVIXMLElement elem,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetElementTagAnsi(CVIXMLElement elem, char tag[]);
CVIXMLStatus CVIFUNC CVIXMLGetElementTagUtf8(CVIXMLElement elem, char tag[]);
CVIXMLStatus CVIFUNC CVIXMLGetElementValueLengthAnsi(CVIXMLElement elem,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetElementValueLengthUtf8(CVIXMLElement elem,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetElementValueAnsi(CVIXMLElement elem, char value[]);
CVIXMLStatus CVIFUNC CVIXMLGetElementValueUtf8(CVIXMLElement elem, char value[]);
CVIXMLStatus CVIFUNC CVIXMLCopyElement(CVIXMLElement srcElem,
	int copyChildElements,
	CVIXMLElement destParent,
	int index,
	CVIXMLElement *destElem);
CVIXMLStatus CVIFUNC CVIXMLFindElementsAnsi(CVIXMLElement parent,
	const char *tag, ListType *elemList);
CVIXMLStatus CVIFUNC CVIXMLFindElementsUtf8(CVIXMLElement parent,
	const char *tag, ListType *elemList);
CVIXMLStatus CVIFUNC CVIXMLRemoveElement(CVIXMLElement elem);
void CVIFUNC CVIXMLDiscardElement(CVIXMLElement elem);

#ifdef CVI_UTF8
#define CVIXMLNewElement                   CVIXMLNewElementUtf8
#define CVIXMLSetElementValue              CVIXMLSetElementValueUtf8
#define CVIXMLGetElementTagLength          CVIXMLGetElementTagLengthUtf8
#define CVIXMLGetElementTag                CVIXMLGetElementTagUtf8
#define CVIXMLGetElementValueLength        CVIXMLGetElementValueLengthUtf8
#define CVIXMLGetElementValue              CVIXMLGetElementValueUtf8
#define CVIXMLFindElements                 CVIXMLFindElementsUtf8
#else
#define CVIXMLNewElement                   CVIXMLNewElementAnsi
#define CVIXMLSetElementValue              CVIXMLSetElementValueAnsi
#define CVIXMLGetElementTagLength          CVIXMLGetElementTagLengthAnsi
#define CVIXMLGetElementTag                CVIXMLGetElementTagAnsi
#define CVIXMLGetElementValueLength        CVIXMLGetElementValueLengthAnsi
#define CVIXMLGetElementValue              CVIXMLGetElementValueAnsi
#define CVIXMLFindElements                 CVIXMLFindElementsAnsi
#endif

//-----------------------------------------------------------------------------
// Child Element functions
//-----------------------------------------------------------------------------
CVIXMLStatus CVIFUNC CVIXMLGetNumChildElements(CVIXMLElement parent,
	int *numChildren);
CVIXMLStatus CVIFUNC CVIXMLGetChildElementByIndex(CVIXMLElement parent,
	int index,
	CVIXMLElement *child);
CVIXMLStatus CVIFUNC CVIXMLGetChildElementByTagAnsi(CVIXMLElement parent,
	const char *tag,
	CVIXMLElement *child);
CVIXMLStatus CVIFUNC CVIXMLGetChildElementByTagUtf8(CVIXMLElement parent,
	const char *tag,
	CVIXMLElement *child);
CVIXMLStatus CVIFUNC CVIXMLGetNextElement(CVIXMLElement elem,
	CVIXMLElement *sibElem);
CVIXMLStatus CVIFUNC CVIXMLGetPreviousElement(CVIXMLElement elem,
	CVIXMLElement *sibElem);
CVIXMLStatus CVIFUNC CVIXMLGetParentElement(CVIXMLElement child,
	CVIXMLElement *parent);

#ifdef CVI_UTF8
#define CVIXMLGetChildElementByTag CVIXMLGetChildElementByTagUtf8
#else
#define CVIXMLGetChildElementByTag CVIXMLGetChildElementByTagAnsi
#endif

//-----------------------------------------------------------------------------
// Attribute functions
//-----------------------------------------------------------------------------
CVIXMLStatus CVIFUNC CVIXMLAddAttributeAnsi(CVIXMLElement elem, const char *name,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLAddAttributeUtf8(CVIXMLElement elem, const char *name,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLGetNumAttributes(CVIXMLElement elem, int *numAttrs);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeByIndex(CVIXMLElement elem, int index,
	CVIXMLAttribute *attr);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeByNameAnsi(CVIXMLElement elem,
	const char *name,
	CVIXMLAttribute *attr);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeByNameUtf8(CVIXMLElement elem,
	const char *name,
	CVIXMLAttribute *attr);
CVIXMLStatus CVIFUNC CVIXMLGetNextAttribute(CVIXMLAttribute attr,
	CVIXMLAttribute *sibAttr);
CVIXMLStatus CVIFUNC CVIXMLGetPreviousAttribute(CVIXMLAttribute attr,
	CVIXMLAttribute *sibAttr);
CVIXMLStatus CVIFUNC CVIXMLSetAttributeValueAnsi(CVIXMLAttribute attr,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLSetAttributeValueUtf8(CVIXMLAttribute attr,
	const char *value);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeNameLengthAnsi(CVIXMLAttribute attr,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeNameLengthUtf8(CVIXMLAttribute attr,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeNameAnsi(CVIXMLAttribute attr, char name[]);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeNameUtf8(CVIXMLAttribute attr, char name[]);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeValueLengthAnsi(CVIXMLAttribute attr,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeValueLengthUtf8(CVIXMLAttribute attr,
	int *length);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeValueAnsi(CVIXMLAttribute attr,
	char value[]);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeValueUtf8(CVIXMLAttribute attr,
	char value[]);
CVIXMLStatus CVIFUNC CVIXMLRemoveAttribute(CVIXMLAttribute attr);
void CVIFUNC CVIXMLDiscardAttribute(CVIXMLAttribute attr);

#ifdef CVI_UTF8
#define CVIXMLAddAttribute            CVIXMLAddAttributeUtf8
#define CVIXMLGetAttributeByName      CVIXMLGetAttributeByNameUtf8
#define CVIXMLSetAttributeValue       CVIXMLSetAttributeValueUtf8
#define CVIXMLGetAttributeNameLength  CVIXMLGetAttributeNameLengthUtf8
#define CVIXMLGetAttributeName        CVIXMLGetAttributeNameUtf8
#define CVIXMLGetAttributeValueLength CVIXMLGetAttributeValueLengthUtf8
#define CVIXMLGetAttributeValue       CVIXMLGetAttributeValueUtf8
#else
#define CVIXMLAddAttribute            CVIXMLAddAttributeAnsi
#define CVIXMLGetAttributeByName      CVIXMLGetAttributeByNameAnsi
#define CVIXMLSetAttributeValue       CVIXMLSetAttributeValueAnsi
#define CVIXMLGetAttributeNameLength  CVIXMLGetAttributeNameLengthAnsi
#define CVIXMLGetAttributeName        CVIXMLGetAttributeNameAnsi
#define CVIXMLGetAttributeValueLength CVIXMLGetAttributeValueLengthAnsi
#define CVIXMLGetAttributeValue       CVIXMLGetAttributeValueAnsi
#endif

//-----------------------------------------------------------------------------
// Error functions
//-----------------------------------------------------------------------------
void CVIFUNC CVIXMLGetErrorStringAnsi(CVIXMLStatus error, char buffer[],
	size_t bufferLength);
void CVIFUNC CVIXMLGetErrorStringUtf8(CVIXMLStatus error, char buffer[],
	size_t bufferLength);
HRESULT CVIFUNC CVIXMLGetLastErrorInfoAnsi(ERRORINFO *errorInfo);
HRESULT CVIFUNC CVIXMLGetLastErrorInfoUtf8(ERRORINFO *errorInfo);

#ifdef CVI_UTF8
#define CVIXMLGetErrorString   CVIXMLGetErrorStringUtf8
#define CVIXMLGetLastErrorInfo CVIXMLGetLastErrorInfoUtf8
#else
#define CVIXMLGetErrorString   CVIXMLGetErrorStringAnsi
#define CVIXMLGetLastErrorInfo CVIXMLGetLastErrorInfoAnsi
#endif

//-----------------------------------------------------------------------------
// Handle functions
//-----------------------------------------------------------------------------
CVIXMLStatus CVIFUNC CVIXMLGetDocumentActiveXHandle(CVIXMLDocument doc,
	MSXMLObj_IXMLDOMDocument *xmlHdl);
CVIXMLStatus CVIFUNC CVIXMLGetElementActiveXHandle(CVIXMLElement elem,
	MSXMLObj_IXMLDOMElement *elemHdl);
CVIXMLStatus CVIFUNC CVIXMLGetAttributeActiveXHandle(CVIXMLAttribute attr,
	MSXMLObj_IXMLDOMAttribute *attrHdl);

#ifdef __cplusplus
}
#endif

#endif // _CVIXML_HEADER_
