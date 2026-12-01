//==============================================================================
//
// Title:		drv_OSC_PXI-5110.h
// Purpose:		Driver for Scope PXI-5110.
//
// Created on:	15/03/2021 at 14:54:39 by A. Muti.
// Copyright:	Interconsulting. All Rights Reserved.
//
//==============================================================================

#ifndef __drv_OSC_PXI5110_H__
#define __drv_OSC_PXI5110_H__

#ifdef __cplusplus
    extern "C" {
#endif

//==============================================================================
// Include files
#include <WinSock2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ansi_c.h>			

//==============================================================================
// Constants					
#define MICS_STR_OSC_MAX_ERROR_MESSAGE		4096		
		
/* Define Channel Names */    
#define OSC_VAL_CH_1                      "1"	//"CH1"
#define OSC_VAL_CH_2                      "2"	//"CH2"
#define OSC_VAL_CH_3                      "3"	//"CH3"
#define OSC_VAL_CH_4                      "4"	//"CH4"
//#define OSC_VAL_MATH                      "MATH"
//#define OSC_VAL_REF_1                     "REF1"
//#define OSC_VAL_REF_2                     "REF2"
//#define OSC_VAL_REF_3                     "REF3"
//#define OSC_VAL_REF_4                     "REF4"		

//==============================================================================
// Types
		
// enum for oscilloscope available channels
typedef enum {
	  OSC_CH_MATH      = 2
	//---------------------
	, OSC_CH_FIRST     = 1
	, OSC_CH_1	       = 1
	, OSC_CH_2	       = 2
	, OSC_CH_3	       = 3
	, OSC_CH_4	       = 4
	, OSC_CH_LAST      = 4
	, OSC_CH_NUM       = 4
	//---------------------
//	, OSC_REF_FIRST    = 5
//	, OSC_REF_1	       = 5
//	, OSC_REF_2	       = 6
//	, OSC_REF_3	       = 7
//	, OSC_REF_4	       = 8
//	, OSC_REF_LAST     = 8
//	, OSC_REF_NUM      = 4
	//---------------------
//	, OSC_NUM_CHANNELS = 9
	, OSC_NUM_CHANNELS = 4
} tOscAvailChannel;		 


// enum for oscilloscope measurements
typedef enum {
	  OSC_MEAS_AMPLITUDE_V
	, OSC_MEAS_FREQ_HZ
	, OSC_MEAS_RISE_TIME_S
	, OSC_MEAS_FALL_TIME_S
	, OSC_MEAS_VOLTAGE_MAX_V
	, OSC_MEAS_VOLTAGE_MIN_V
	, OSC_MEAS_VOLTAGE_AVG_V
	, OSC_MEAS_VOLTAGE_RMS_V
	, OSC_MEAS_VOLTAGE_VPP_V
	, OSC_MEAS_POS_OVERSHOOT_PC
	, OSC_MEAS_NEG_OVERSHOOT_PC
	//-------------------------
	, OSC_NUM_MEASUREMENTS
} ;	

		
// struct for channel configuration
typedef struct _tOscChannelConfig
{
 	unsigned int Channel;           // 0=Math, 1,2,3,4=Channel 1,2,3,4
	char         VerticalRangeV[16];    // unit V
	char         VerticalOffsetV[16];   // unit V
	int          IsEnabled;         // 1=Enabled, 0=Disabled
} tOscChannelConfig;	

// struct for measured data
typedef struct _tOscMeasureData
{
 	double max_voltage;	   		// unit V
	double min_voltage;	   		// unit V
	double rise_time;	   		 	// unit s
	double voltage_rms;	   		// unit V
	double voltage_vpp;	   		// unit V 
	double freq;		   		 	// unit Hz 
	double positive_overshoot;   	// unit V 
	double negative_overshoot;   	// unit V
	double fall_time;			 	// unit s
	double amplitude;			 	// unit V
	double voltage_average;		// unit V
	float  success;			 
} tOscMeasureData;

// struct for math function configuration
typedef struct _tOscMathConfig
{
	int          IsEnabled;         // 1=Enabled, 0=Disabled
 	unsigned int Source1;           // 1,2,3,4=Channel 1,2,3,4
 	unsigned int Source2;           // 1,2,3,4=Channel 1,2,3,4
	unsigned int MathFunction;      // 1=ADD, 2=SUBTRACT, 3=MULTIPLY, 4=DIVIDE
} tOscMathConfig;


// struct for trigger configuration
typedef struct _tOscTriggerConfig
{
 	unsigned int Source;            // 1,2,3,4=Channel 1,2,3,4
	double       LevelV;            // unit V
	char         Slope;		 		// slope ('R'=Rise, 'F'=Fall, E=Either)	
	char         Mode;		 		// slope (A=Auto, N=Normal)
} tOscTriggerConfig;



//==============================================================================
// External variables

//==============================================================================
// Global functions
// prototypes
int     	OSC_Init                 ( void );
void     	OSC_Close                ( void );

int     	OSC_Config_Timebase      ( char *input_time_sec );
int     	OSC_Config_Channel       ( tOscChannelConfig *CfgChannel );

int     	OSC_Config_Trigger       ( tOscTriggerConfig *CfgTrigger );
int     	OSC_Init_Acquisition     ( int chId );
int			OSC_Stop_Acquisition	 ( int chId );
int     	OSC_Read_Acquisition     ( unsigned int input_ch );
int     	OSC_Get_Measurement      ( int MeasId , unsigned int InputCh , double *MeasValue );

char*   	OSC_GetChName            ( unsigned int input_ch          );



//==============================================================================
// Internal functions
// prototypes
int     	OSC_Config_Math          ( tOscMathConfig    *CfgMath    );
int     	OSC_GetPresetIndex       ( char*        input_preset_name );

#ifdef __cplusplus
    }
#endif

#endif  /* ndef __drv_OSC_PXI5110_H__ */
