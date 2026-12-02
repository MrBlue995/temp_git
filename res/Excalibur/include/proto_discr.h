#ifndef __DISCR_PROTO_H
#define __DISCR_PROTO_H


#include "error_discr.h"
#include "error_devio.h"
#include "flags_discr.h"

#ifdef  _WIN32
#define borland_dll __declspec(dllexport)
#include <windows.h>
#else
#include "exclinuxdef.h"
#define borland_dll 
#endif

/* function prototypes */
#ifdef __cplusplus
extern "C" {
#endif



/* ERROR.C */
char * Print_Error_DISCR (int errorcode);
int borland_dll Get_Error_String_DISCR(int errcode, int errlen, char *errstring);

/* API_DISCR.C  */
int borland_dll Configure_Input_Discrete_DISCR (int handledio, int discreteNum, int threshold, int debounce);
int borland_dll Configure_Output_Discrete_DISCR (int handledio, int discreteNum);
int borland_dll Configure_Discrete_DISCR (int handledio, int discreteNum, int designation, int threshold, int debounce);
int borland_dll Discrete_Designation_DISCR(int handledio, int discreteNum);
int borland_dll Set_Trigger_Destination_DISCR (int handledio, WORD triggerDest);
int borland_dll Set_Discrete_Trigger_DISCR(int handledio, int discreteNum, int triggerVal);
int borland_dll Set_FIFO_Interrupt_DISCR (int handledio, int interruptFlag, WORD entrycount);
int borland_dll Start_Discrete_DISCR (int handledio);
int borland_dll Stop_Discrete_DISCR (int handledio);

int borland_dll Read_Single_Discrete_DISCR (int handledio, int discreteNum, int *discreteVal);
int borland_dll Read_Register_Discretes_DISCR (int handledio, DWORD *discreteData);
int borland_dll Read_FIFO_Discretes_DISCR (int handledio, DWORD *discretedata, DWORD *timetag);
int borland_dll Write_Single_Discrete_DISCR (int handledio, int discreteNum, int discreteVal);
int borland_dll Write_Register_Discretes_DISCR (int handledio, DWORD discreteData);
int borland_dll Is_Discrete_Pending_DISCR (int handledio, int discreteNum, BOOL *pendingVal);
int borland_dll Read_Pending_Register_DISCR (int handledio, DWORD *pendingregVal);
int borland_dll Reset_Pending_DISCR (int handledio, DWORD resetVal);
int borland_dll Get_FIFO_Status_DISCR (int handledio, int *fifoStatus);
int borland_dll Get_FIFO_Usage_DISCR(int handledio, WORD *usage);
int borland_dll Peek_DISCR(int handledio, WORD offset, WORD *val);
int borland_dll Poke_DISCR(int handledio, WORD offset, WORD val);

/* INITCARD.C */
int borland_dll Init_Module_DISCR (int devnum, int modnum);
int borland_dll Release_Module_DISCR(int brddio);
int borland_dll Reset_DISCR(int handledio);
int borland_dll Get_HWRev_DISCR(int handledio, WORD *hwRev);
void StartTimer_DISCR(DWORD *MinMsDelay, LARGE_INTEGER *lFreq, LARGE_INTEGER *lStartTime);
int EndTimer_DISCR(DWORD MsDelay, LARGE_INTEGER lFreq, LARGE_INTEGER lStartTime);
int borland_dll Get_Time_Tag_DISCR (int handledio, unsigned int *ttag);
int borland_dll Get_Number_Of_Channels_DISCR (int handledio, int *pNumberOfChannels);

/* DEVICEIO.C */
int borland_dll Wait_For_Interrupt_DISCR(int brd, unsigned int timeout);
int borland_dll Get_Interrupt_Count_DISCR(int brd, unsigned int*);
int borland_dll Wait_For_Multiple_Interrupts_DISCR(int numints, int *brd_array, unsigned int timeout, unsigned long *Interrupt_Bitfield);
int borland_dll  InitializeInterrupt_DISCR(int handledio);
int borland_dll Request_Interrupt_Notification_DISCR (int handledio, HANDLE hEvent);
int borland_dll Cancel_Interrupt_Notification_DISCR(int handledio);

#ifndef _WIN32
/* kbhit.c */
int kbhit();
#endif
#ifdef __cplusplus
}
#endif

#endif


