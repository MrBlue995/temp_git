/******************************************************************************

           Copyright (c) AIM GmbH 2016, 79111 Freiburg, Germany.                 
                                                                             
            All rights reserved.  No part of this software may                
            be published, distributed, translated or otherwise                
            reproduced by any means or for any purpose without                
            the prior written consent of AIM GmbH, Freiburg.                  

******************************************************************************/
/*! \file ApiLsQue.h
 *
 *  This header file contains declarations for
 *  queueing API functionality
 *
 */


#ifndef API_LS_QUE_H
#define API_LS_QUE_H


/************/
/* defines  */
/************/





/**************************/
/* structs and typedefs   */
/**************************/

typedef struct ty_api_queue_buf
{
    AiUInt8  rt_addr;
    AiUInt8  sa_mc;
    AiUInt8  sa_type;
    AiUInt8  rt_addr2;
    AiUInt8  sa_mc2;
    AiUInt8  sa_type2;
    AiUInt8  word_cnt;
    AiUInt8  rbf_trw;
    AiUInt16 msg_trw ;
    AiUInt16 status_word1;
    AiUInt16 status_word2;
    AiUInt16 buffer[32];
    AiUInt32 ttag;
} TY_API_QUEUE_BUF;


/***********************/
/* interface functions */
/***********************/

AI_LIB_FUNC AiReturn AI_CALL_CONV ApiCmdQueueIni          (AiUInt32 bModule, AiUInt8 biu);
AI_LIB_FUNC AiReturn AI_CALL_CONV ApiCmdQueueRead         (AiUInt32 bModule, AiUInt8 biu, TY_API_QUEUE_BUF *qmesg);
AI_LIB_FUNC AiReturn AI_CALL_CONV ApiCmdQueueFlush        (AiUInt32 bModule, AiUInt8 biu);
AI_LIB_FUNC AiReturn AI_CALL_CONV ApiCmdQueueStart        (AiUInt32 bModule, AiUInt8 biu);
AI_LIB_FUNC AiReturn AI_CALL_CONV ApiCmdQueueHalt         (AiUInt32 bModule, AiUInt8 biu);


/**********************/
/* internal functions */
/**********************/

AiInt16 ApiCmdQueueIni_(AiUInt32 bModule, AiUInt8 biu);
AiInt16 ApiCmdQueueFlush_(AiUInt32 bModule, AiUInt8 biu);
AiInt16 ApiCmdQueueStart_(AiUInt32 bModule, AiUInt8 biu);
AiInt16 ApiCmdQueueHalt_(AiUInt32 bModule, AiUInt8 biu);
AiInt16 ApiCmdQueueRead_(AiUInt32 bModule, AiUInt8 biu, TY_API_QUEUE_BUF *qmesg);

#endif

