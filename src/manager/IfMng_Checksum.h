//==============================================================================
//
// Title:		IfMng_Checksum.h
// Purpose:		A short description of the interface.
//
// Created on:	19/05/2023 at 16:25:10 by .
// Copyright:	. All Rights Reserved.
//
//==============================================================================

#ifndef __IfMng_Checksum_H__
#define __IfMng_Checksum_H__

#ifdef __cplusplus
    extern "C" {
#endif

//==============================================================================
// Include files

#include "cvidef.h"
#include "glob_def.h"

//==============================================================================
// Constants
		
// checksum algorithms
#define   VAL_SUM32                "CHK_ALGO_01"
#define   VAL_SUM16                "CHK_ALGO_02"
#define   VAL_SUM08                "CHK_ALGO_03"
#define   VAL_CRC16                "CHK_ALGO_04"
#define   VAL_CRC32                "CHK_ALGO_05"

#define   C_SUM32					0
#define   C_SUM16					1
#define   C_SUM08					2
#define   C_CRC16					3
#define   C_CRC32					4
#define   C_ALG_NUM					5    // number of managed algorithms
		
//==============================================================================
// Types

//==============================================================================
// External variables

extern void	*(*checkSumAlgTable[C_ALG_NUM])( unsigned char* input_data , int input_data_size );	

//==============================================================================
// Global functions

void	*CRC16 ( unsigned char* input_data , int input_data_size );
void	*CRC32 ( unsigned char* input_data , int input_data_size );
void	*SUM08 ( unsigned char* input_data , int input_data_size );
void	*SUM16 ( unsigned char* input_data , int input_data_size );
void	*SUM32 ( unsigned char* input_data , int input_data_size );

#ifdef __cplusplus
    }
#endif

#endif  /* ndef __IfMng_Checksum_H__ */
