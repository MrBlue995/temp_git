#ifndef IFDRV_MILSTD1553_H
#define IFDRV_MILSTD1553_H

#include "glob_def.h"
#include "mng_Ms1553.h"
#include "IfManager_MS1553.h"
#include "mng_TestProc.h"


/* ------------------------------------------------------------------------- */
/*                         Interface Enable / Board Type                     */
/* ------------------------------------------------------------------------- */

// Comment this define to completely disable the 1553 interface
#define ENABLE_IF_1553                       1

// Identifies the 1553 hardware board in use
//   1 = Ballard
//   2 = Excalibur
#define IF_1553_BOARD_TYPE                   2


/* ------------------------------------------------------------------------- */
/*                              Driver Results                               */
/* ------------------------------------------------------------------------- */

#define MS1553_DRV_OK                        0    // Operation completed successfully
#define MS1553_DRV_ERROR                    -1    // Generic error
#define MS1553_DRV_NO_RESP                  -2    // No response from hardware


/* ------------------------------------------------------------------------- */
/*                              Constants                                    */
/* ------------------------------------------------------------------------- */

#define SWD_NOT_RECEIVED                0xFFFF    // Status word not received

// MIL-STD-1553 buffer sizes
#define MS1553_BUFFER_SIZE                 512    // Size for input/output buffers
#define NUM_MESSAGES_BC1553                 15    // Max number of BC messages


/* ------------------------------------------------------------------------- */
/*                              Type Definitions                             */
/* ------------------------------------------------------------------------- */

typedef enum
{
    INIT_1553_OK          = 0,   // Initialization successful
    INIT_1553_FAIL        = 1,   // Initialization failed
    INIT_1553_IN_PROGRESS = 2    // Initialization in progress

} t1553InitStatus;


/* ------------------------------------------------------------------------- */
/*                              Global Variables                             */
/* ------------------------------------------------------------------------- */

int Glob_Init_Status;       // Status of the MS1553_Init
int Glob_SA27_Enabled;      // 0 = SA27 disabled, 1 = SA27 enabled
int Glob_Log_Only_Tx;       // 0 = Log Tx/Rx messages, 1 = Log only Tx (faster)

extern int handle;          // Driver handle (board-specific)


/* ------------------------------------------------------------------------- */
/*                          Function Prototypes                              */
/* ------------------------------------------------------------------------- */

// Initialization / Termination
int MS1553_Init                   (tIfMS3910* if_mil);
int MS1553_Close                  (void);

// Start / Stop operations
int MS1553_Start                  (void);
int MS1553_Stop                   (void);

// Data management
int MS1553_UpdateData             (tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048]);
int MS1553_UpdateDataWithStatus   (tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048], uint16_t* StatusWord);
int MS1553_WriteData              (tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048]);
void CmdExcalibur_SET_DISCRETE	  ( tSingleTest* test , int step_i );
int CmdExcalibur_SET_PWR_OFF	  (void);
int CmdExcalibur_SET_PWR_ON		  (void);

// Frame management
int EXC1553_SendAcyclicFrame      (tIfMS3910AcyclicFrame* frame, tIfMS3910Channel* ch, int frameID);

#endif // IFDRV_MILSTD1553_H
