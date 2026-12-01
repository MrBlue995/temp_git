#ifndef __DISCR_FLAGS_H
#define __DISCR_FLAGS_H

// #define DEBUG_PRINT_FIFO_READ 1
// otherwise the FIFO_DATA is read first and then the WordType
// #define READ_FIFO_DATA_SECOND 1

#include "ExcUnetMs.h"

// Original GETBIT / SETBITs
#define GETBIT(x,y)		(((x) & (1<<(y))) != 0)	/* get yth bit of x */
#define SETBIT1(x,y)	((x) |= (DWORD)(1<<(y)))	/* set yth bit of x to 1 */
#define SETBIT0(x,y)	((x) &= (DWORD)(~(1<<(y))))	/* set yth bit of x to 0 */

// Redefined GETBIT / SETBITs for UNet
#define GETBIT_D2H(x,y)	    ( ( RWORD_D2H(x) & (1<<(y)) ) != 0)												/* get yth bit of x */
#define SETBIT1_H2D(x,y)	{WORD tmp; tmp = RWORD_D2H(x); tmp |= ((DWORD)  (1<<(y)));  WWORD_H2D(x, tmp);}	/* set yth bit of x to 1 */
#define SETBIT0_H2D(x,y)	{WORD tmp; tmp = RWORD_D2H(x); tmp &= ((DWORD)(~(1<<(y)))); WWORD_H2D(x, tmp);}	/* set yth bit of x to 0 */

#define DISBIT(discreteNum, discreteMidChannelNumber)	((discreteNum) % discreteMidChannelNumber)
#define DISGROUP(discreteNum, discreteMidChannelNumber)	((discreteNum) >= discreteMidChannelNumber)

#define DISCRETE_MID_CHANNEL_20_PROG	10
#define DISCRETE_MID_CHANNEL_24_PROG	12
#define DISCRETE_MID_CHANNEL_08_PROG	8	// UNet

#define MAXDISCRETES_20_PROG	20
#define MAXDISCRETES_24_PROG	24
#define MAXDISCRETES_08_PROG	8	// UNet

//#define MAXDISCRETES	20
//#define LODISCRETEMASK 0x3FF
#define MAXENTRIES	1023

        /* Init_Card */
#define NUMBOARDS 16
/* for 4000PCI family, change this number fom 4 to 16 - due to P104plus, AFDX cards*/
#define NUMMODULES 16
#define NUMCARDS ((NUMBOARDS * NUMMODULES) + 1)

#define RESET_DELAY 500

// bits in the unetFeatures register (0x3e)
#define FEATURE_DEBOUNCE_BIT 0				// bit 0 (double duty bit indicates that Debounce feature and Timetag feature are available)
#define FEATURE_TIMETAG_BIT 0				// bit 0 (again)
#define FEATURE_EXTERNAL_TRIGGER_BIT 1		// bit 1

/* Get_FIFO_Status_DISCR */
#define STATUS_FIFO_NEMPTY_BIT	0
#define STATUS_FIFO_EMPTY_BIT	1
#define STATUS_FIFO_NFULL_BIT	2
#define STATUS_FIFO_FULL_BIT	3

/* Read FIFO Discretes */
#define DISCR_ENTRY_SIZE	4
#define WTYPE_DATALO		0
#define WTYPE_DATAHI		1
#define WTYPE_TIMETAGLO 	2
#define WTYPE_TIMETAGHI 	3

#endif


