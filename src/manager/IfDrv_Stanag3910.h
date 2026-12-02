//==============================================================================
//
// Title:		IfDrv_Stanag3910.h
// Purpose:		A short description of the interface.
//
// Created on:	28/07/2023 at 10:35:29 by .
// Copyright:	. All Rights Reserved.
//
//==============================================================================

#ifndef __IfDrv_Stanag3910_H__
#define __IfDrv_Stanag3910_H__

#ifdef __cplusplus
    extern "C" {
#endif

//==============================================================================
// Include files

#include "cvidef.h"
#include "IfManager_MS1553.h"
#include "glob_def.h"

typedef unsigned __INT16_TYPE__ uint16_t;
	
#ifdef ENABLE_IF_ALL

// comment this define to disable interface
#define   ENABLE_IF_1553                   1 	//#define / #undef

#endif


//#define ENABLE_BUS_MONITOR						//#define / #undef
#define ENABLE_IF_1553_REPORT_STATUS_BM			//#define / #undef

// driver operation results
#define   MS1553_DRV_OK                       0
#define   MS1553_DRV_ERROR                   -1
#define   MS1553_DRV_TIMEOUT                 -2
#define   MS1553_DRV_NOT_CONNECTED           -3

// MIL-STD-1553 size for input and output buffers
//#define   MS1553_BUFFER_SIZE                512

/****************************************************************/
/**
 * @brief The maximum number of Acyclic frames.
 */
#define MAX_BC_ACYCLIC_TRANSFERS 64
/**
 * @brief The maximum number BC minor frames.
 */
#define MAX_BC_MINOR_FRAMES 64
/**
 * @brief The maximum number of transfers allowed within a frame.
 */
#define MAX_BC_FRAME_TRANSFERS 128

#define	MAX_CORES                       4					//_AM_   4 ???
#define	MAX_CHANNELS                    32


static int     channum=MAX_CHANNELS;	/*Channel number*/    //_AM_     channum=0;

/******************************************************************/
	
// prototypes
int		MS3910_BCInit            ( tIfMS3910* if_mil );
int		MS3910_BCClose           ( tIfMS3910* if_mil );
int		MS3910_RTInit            ( tIfMS3910* if_mil );
int		MS3910_RTClose           ( tIfMS3910* if_mil );
int		read3910TrDataBlock 	 ( tIfMS3910Transfer* trn, AiUInt16 *CurrDataWord, int nDataBlkID );
int		write3910DataBlock		 ( tIfMS3910Transfer* trn, AiUInt16 *CurrDataWord, int nDataBlkID );
int		MS3910_ReadData          ( M3910Handle ch_handle , tIfMS3910Transfer* trn , uint16_t CurrDataWord[32], int nDataBlkID );
int		MS3910_WriteData         ( M3910Handle ch_handle , tIfMS3910Transfer* trn , uint16_t CurrDataWord[32], int nDataBlkID );
int		MS3910_SendAcyclicFrame  ( tIfMS3910AcyclicFrame frame, tIfMS3910Channel ch, int frameID );
int		MS3910_PerformRtCommTest ( tIfMS3910* if_mil , int ch_idx , int num_iterations );
int		MS3910_ReportStatus 	 ( M3910Handle channelHandle );
void	setSpeed				 ( int speed );

int MS3910_SendToPanel(char* input_string, BOOL write_to_file);

#ifdef __cplusplus
    }
#endif

#endif  /* ndef __IfDrv_Stanag3910_H__ */
