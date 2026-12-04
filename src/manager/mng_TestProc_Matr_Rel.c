#include "mng_TestProc.h"
#include "Pilpxi.h"
#include <string.h>

DWORD BusList[6];
DWORD SlotList[6];
DWORD cardNum[6];

int openCards( ){
	
	DWORD NumCards;
	int ret = 0, res = 0;
	
	ret = PIL_CountFreeCards(&NumCards);
	if (NumCards <= 0){
		sprintf  ( log_buffer , "Matrix/Relay Cards not found\n" );
		LogWrite(LOG_EVENT,log_buffer);
		return 1;
	}
	
	ret = PIL_FindFreeCards(6, BusList, SlotList);
	if (ret != 0){
		sprintf  ( log_buffer , "Matrix/Relay Cards could not be freed\n" );
		LogWrite(LOG_EVENT,log_buffer);
		return 1;
	}
	
	for(int cnt=0; cnt<(int)NumCards; cnt++){
	
		char ID_String[256];
		ret = PIL_OpenSpecifiedCard(BusList[cnt], SlotList[cnt], &cardNum[cnt]);
		ret += PIL_CardId(cardNum[cnt], ID_String);
		ret += PIL_ClearCard(cardNum[cnt]);
		if (ret != 0){
			sprintf  ( log_buffer , "Matrix/Relay Cards not found at bus %d, slot %d\n",  BusList[cnt], SlotList[cnt]);
			LogWrite(LOG_EVENT,log_buffer);
			res = 1;
		}
	}
	return res;
}

void closeCards( ){

	for (int i = 0; i < 6; i++)
		PIL_CloseSpecifiedCard(cardNum[i]);
}

void CmdMat_SET_ON	( tSingleTest* test , int step_i ){

	int ret = 0;
	DWORD bus, slot;
	sscanf(test->STEP[step_i].sig_name, "%d/%d", &bus, &slot);
	
	for(int cnt=0; cnt<6; cnt++)	
		if((bus == BusList[cnt] && slot == SlotList[cnt]))
			break;
	
	if( cnt == 6 ){
		test->STEP[step_i].Result = EXECUTED_FAULT;
		sprintf  ( log_buffer , "Step %02d: Matrix switch on\n Could not find a Matrix device at bus %d, slot %d\n", (step_i+1), bus, slot );
		LogWrite(LOG_EVENT,log_buffer);
		return ;
	}
	
	DWORD Rows=0, Cols=0, subUnit=0;
	BOOL state;
	
	sscanf(test->STEP[step_i].data, "%d/%d/%d", &Rows, &Cols, &subUnit);
	sprintf  ( log_buffer , "Step %02d: Matrix switch on\n Switching on slot:\n Row: %d\n Column: %d\n Subunit:%d\n", (step_i+1), Rows, Cols, subUnit );
	LogWrite(LOG_EVENT,log_buffer);
	
	ret = PIL_OpCrosspoint(cardNum[cnt], subUnit, Rows, Cols, 1);
	if (ret != 0)
		test->STEP[step_i].Result = EXECUTED_FAULT;
	
}

void CmdMat_SET_OFF	( tSingleTest* test , int step_i ){
	const DWORD NumCards = 6;
	int ret;

	DWORD bus, slot;
	sscanf(test->STEP[step_i].sig_name, "%d/%d", &bus, &slot);
	
	for(int cnt=0; cnt<(int)NumCards; cnt++)
		if((bus == BusList[cnt] && slot == SlotList[cnt]))
			break;
	
	if( cnt == (int)NumCards ){
		test->STEP[step_i].Result = EXECUTED_FAULT;
		sprintf  ( log_buffer , "Step %02d: Matrix switch off\n Could not find a Matrix device at bus %d, slot %d\n", (step_i+1), bus, slot );
		LogWrite(LOG_EVENT,log_buffer);
		return ;
	}
	
	DWORD Rows=0, Cols=0, subUnit=0;
	BOOL state;
	
	sscanf(test->STEP[step_i].data, "%d/%d/%d", &Rows, &Cols, &subUnit);
	sprintf  ( log_buffer , "Step %02d: Matrix switch off\n Switching off slot:\n Row: %d\n Column: %d\n Subunit:%d\n", (step_i+1), Rows, Cols, subUnit );
	LogWrite(LOG_EVENT,log_buffer);
	
	ret = PIL_OpCrosspoint(cardNum[cnt], subUnit, Rows, Cols, 0);
	if (ret != 0)
		test->STEP[step_i].Result = EXECUTED_FAULT;
	
}

void CmdRel_SET_ON	( tSingleTest* test , int step_i ){
	const DWORD NumCards = 6;
	int ret;

	DWORD bus, slot;
	sscanf(test->STEP[step_i].sig_name, "%d/%d", &bus, &slot);
	
	for(int cnt=0; cnt<(int)NumCards; cnt++)
		if((bus == BusList[cnt] && slot == SlotList[cnt]))
			break;
	
	if( cnt == (int)NumCards ){
		test->STEP[step_i].Result = EXECUTED_FAULT;
		sprintf  ( log_buffer , "Step %02d: Relay switch on\n Could not find a Relay device at bus %d, slot %d\n", (step_i+1), bus, slot );
		LogWrite(LOG_EVENT,log_buffer);
		return ;
	}
	
	DWORD Slot=0, subUnit=0;
	BOOL state;
	
	sscanf(test->STEP[step_i].data, "%d/%d", &Slot, &subUnit);
	sprintf  ( log_buffer , "Step %02d: Relay switch on\n Switching on slot:\n Slot: %d\n Subunit:%d\n", (step_i+1), Slot, subUnit );
	LogWrite(LOG_EVENT,log_buffer);
	
	ret = PIL_OpBit(cardNum[cnt], subUnit, Slot, 1);
	if (ret != 0)
		test->STEP[step_i].Result = EXECUTED_FAULT;
	
}

void CmdRel_SET_OFF	( tSingleTest* test , int step_i ){
	const DWORD NumCards = 6;
	int ret;
	
	DWORD bus, slot;
	sscanf(test->STEP[step_i].sig_name, "%d/%d", &bus, &slot);
	
	for(int cnt=0; cnt<(int)NumCards; cnt++)
		if((bus == BusList[cnt] && slot == SlotList[cnt]))
			break;
	
	if( cnt == (int)NumCards ){
		test->STEP[step_i].Result = EXECUTED_FAULT;
		sprintf  ( log_buffer , "Step %02d: Relay switch off\n Could not find a Relay device at bus %d, slot %d\n", (step_i+1), bus, slot );
		LogWrite(LOG_EVENT,log_buffer);
		return ;
	}
	
	DWORD Slot=0, subUnit=0;
	BOOL state;
	
	sscanf(test->STEP[step_i].data, "%d/%d", &Slot, &subUnit);
	sprintf  ( log_buffer , "Step %02d: Relay switch off\n Switching off slot:\n Slot: %d\n Subunit:%d\n", (step_i+1), Slot, subUnit );
	LogWrite(LOG_EVENT,log_buffer);
	
	ret = PIL_OpBit(cardNum[cnt], subUnit, Slot, 0);
	if (ret != 0)
		test->STEP[step_i].Result = EXECUTED_FAULT;
	
}