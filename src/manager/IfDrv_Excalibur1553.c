#include "IfDrv_Excalibur1553.h"


#if IF_1553_BOARD_TYPE == 2    // 1=Ballard, 2=Excalibur

#include <ansi_c.h>
#include "galahad.h"
#include "flags_px.h"
#include "proto_discr.h"
#include <utility.h>
#include "IfManager_MS1553.h"
#include "mng_TestProc.h"

// Excalibur board data
#define   EXC_DEVICE                        0
#define   EXC_MODULE                        1
#define   EXC_MODULE_DISCRETE               2
#define   EXC_DIO_POWER                     6        // discrete for power interruption
#define   EXC_GAP_TIME                      50

#define	  FRAMETIME                     	20000        // frame time in microseconds (20 msec)
#define   MAX_NUM_WORD                     	36


// Excalibur board management
int                handle             = 0;                      // 1553 handle
int                handleDiscrete     = 0;                      // discrete handle
int                frameid            = 0;                      // frame handle
struct FRAME       framestruct[NUM_MESSAGES_BC1553+1];          // note: last frame is used as End of Frame

/****************************************************************************************/
/* BC1553_Setup: performs setup and configuration of the 1553 card and channel          */
/****************************************************************************************/
int BC1553_Setup ( void )
{
	
	int  status      = 0;
	char errstr[255] = "";


#ifdef ENABLE_IF_1553    
	// init card
	status = Init_Module_Px ( EXC_DEVICE , EXC_MODULE );
	
	if ( status < 0 )
	{
		Get_Error_String_Px ( status , errstr );
		
		sprintf  ( log_buffer , "ERROR BC1553_Setup: Init_Module_Px failure (%s)" , errstr );
		LogWrite(LOG_EVENT,  log_buffer );
		
		return MS1553_DRV_ERROR;
	}
	
	
	// store board handle
	handle = status;

	
	// get 1553 board status
	status = Get_Board_Status_Px ( handle );

	sprintf ( log_buffer , "Board status is:"    );
	if ( status & SELF_TEST_OK )   { strcat ( log_buffer , "\n- Self Test Ok"    ); }
	if ( status & RAM_OK       )   { strcat ( log_buffer , "\n- Ram Ok"          ); }
	if ( status & TIMERS_OK    )   { strcat ( log_buffer , "\n- Timers Ok"       ); }
	if ( status & BOARD_READY  )   { strcat ( log_buffer , "\n- Board READY"     ); }
	else                           { strcat ( log_buffer , "\n- Board NOT READY" ); }
	LogWrite(LOG_EVENT,  log_buffer );

	
	// get the board id: ('E' if the board is present)
	sprintf  ( log_buffer , "Board Id = %c" , Get_Id_Px(handle) );
	LogWrite(LOG_EVENT,  log_buffer );


	// set Bus Controller mode
	status = Set_Mode_Px ( handle , BC_RT_MODE );
   	if ( status < 0 )
	{
		sprintf  ( log_buffer , "Set_Mode_Px returned error: %s" , Print_Error_Px(status) );
		LogWrite(LOG_EVENT,  log_buffer );
		
		Release_Module_Px ( handle );

		return MS1553_DRV_ERROR;
	}
	
	
	// verify current mode
	status = Get_Mode_Px ( handle );
	
	if ( status == BC_RT_MODE )
	{
		sprintf  ( log_buffer , "Board correctly configured as Bus Controller concurrent RT(s)" );
		LogWrite(LOG_EVENT,  log_buffer );
	}
	else
	{
		switch ( status )
		{
		case RT_MODE:      sprintf ( log_buffer , "ERROR BC1553_Setup: board configured as Remote Terminal(s)"           );   break;
		case MON_BLOCK:    sprintf ( log_buffer , "ERROR BC1553_Setup: board configured as Monitor in Sequential Mode"   );   break;
		case MON_LOOKUP:   sprintf ( log_buffer , "ERROR BC1553_Setup: board configured as Monitor in Table Lookup Mode" );   break;
		case BC_MODE:      sprintf ( log_buffer , "ERROR BC1553_Setup: board configured as Bus Controller"               );   break;
		default:           sprintf ( log_buffer , "ERROR BC1553_Setup: bad configuration = 0x%x" , status );                  break;
		}
		
		LogWrite(LOG_EVENT,  log_buffer );

		Release_Module_Px ( handle );
		
		return MS1553_DRV_ERROR;
	}
	
	
	// get the board revision level
	status = Get_Rev_Level_Px ( handle );
	sprintf  ( log_buffer , "Board revision level: %d.%d" , (status/16) , (status%16) );
	LogWrite(LOG_EVENT,  log_buffer );
#endif

	return MS1553_DRV_OK;
	
}

int EXC1553_SetupTransfers(tIfMS3910Channel* ch)
{
    if (!ch) return MS1553_DRV_ERROR;

    tIfMS3910BusController* bc = &ch->BC;

    for (int i = 0; i < bc->num_transfers; i++)
    {
        tIfMS3910Transfer* tr = &bc->TRANSFER[i];
        short msg_id = 0;
        int rc;
		
        Command_Word_Px(tr->transfer_type == C_TRANSFERTYPE_RT_TO_BC ? tr->tx_rt_address : tr->rx_rt_address,
                        tr->transfer_type == C_TRANSFERTYPE_RT_TO_BC ? TRANSMIT : RECEIVE,
                        tr->transfer_type == C_TRANSFERTYPE_RT_TO_BC ? tr->tx_rt_sa_mc : tr->rx_rt_sa_mc,
                        tr->wc_mc,
                        &tr->LastDataWord[0]);

		for (int f = 0; f < tr->num_fields; f++)
		{
			tr->LastDataWord[f + 1] = tr->FIELD[f].DefaultDataWord;
		}

        // Create the message (Excalibur expects CW at [0] followed by data)
        switch (tr->transfer_type) {
            case C_TRANSFERTYPE_BC_TO_RT:
                rc = Create_1553_Message_Px(handle, BC2RT, tr->LastDataWord, &msg_id);
                break;
            case C_TRANSFERTYPE_RT_TO_BC:
                rc = Create_1553_Message_Px(handle, RT2BC, tr->LastDataWord, &msg_id);
                break;
            case C_TRANSFERTYPE_RT_TO_RT:
                rc = Create_1553_Message_Px(handle, RT2RT, tr->LastDataWord, &msg_id);
                break;
            default:
                sprintf(m3910_log_buffer, "EXC_SetupTransfers: invalid transfer_type for %s", tr->name);
                LogWrite(LOG_EVENT, m3910_log_buffer);
                return MS1553_DRV_ERROR;
        }

        if (rc != 0) {
            sprintf(m3910_log_buffer, "Create_1553_Message_Px failed (%d) for transfer %s", rc, tr->name);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        tr->headerId = (unsigned int)msg_id;  // store for Alter/Read/Get_Status
    }

    return MS1553_DRV_OK;
}


static int EXC1553_SetupMajorMinorFrames_TEST(tIfMS3910Channel* ch)
{
    if (!ch) return MS1553_DRV_ERROR;

    tIfMS3910BusController* bc = &ch->BC;

    // Flatten all minor-frames (in the order listed by MAJOR) into a single frame
    memset(framestruct, 0, sizeof(framestruct));
    int fr_i = 0;

    for (int i = 0; i < bc->MAJOR_FRAME.num_minor_frames; i++) {
        const char* minor_name = bc->MAJOR_FRAME.frame_transfer_name[i];

        // Find the minor frame by name
        int minor_idx = -1;
        for (int m = 0; m < bc->num_minor_frames; m++) {
            if (strcmp(minor_name, bc->Minor_Frame[m].name) == 0) {
                minor_idx = m;
                break;
            }
        }
        if (minor_idx < 0) {
            sprintf(m3910_log_buffer, "EXC_SetupMajorMinorFrames: minor '%s' not found", minor_name);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        // Append each transfer ID for this minor
        for (int t = 0; t < bc->Minor_Frame[minor_idx].num_frame_transfers; t++) {
            const char* tr_name = bc->Minor_Frame[minor_idx].frame_transfer_name[t];

            int tr_k = -1;
            for (int k = 0; k < bc->num_transfers; k++) {
                if (strcmp(tr_name, bc->TRANSFER[k].name) == 0) { tr_k = k; break; }
            }
            if (tr_k < 0) {
                sprintf(m3910_log_buffer, "EXC_SetupMajorMinorFrames: transfer '%s' not found", tr_name);
                LogWrite(LOG_EVENT,m3910_log_buffer);
                return MS1553_DRV_ERROR;
            }

            // Stuff message id (headerId) into frame list
            framestruct[fr_i].id      = (short)bc->TRANSFER[tr_k].headerId;
            framestruct[fr_i].gaptime = bc->Minor_Frame[minor_idx].minor_frame_time_usec;
            fr_i++;

            // Avoid overflow; reserve 1 slot for terminator
            if (fr_i >= (int)(sizeof(framestruct)/sizeof(framestruct[0])) - 1) {
                LogWrite(LOG_EVENT,"EXC_SetupMajorMinorFrames: too many transfers for one frame");
                return MS1553_DRV_ERROR;
            }
        }
    }

    // Terminator
    framestruct[fr_i].id      = 0;
	framestruct[fr_i].gaptime = 0;
	
  
    // Create one cyclic major frame
    int major_frame_id = Create_Frame_Px(handle, &framestruct[0]);
    if (major_frame_id < 0) {
        sprintf(m3910_log_buffer, "Create_Frame_Px failed for MAJOR (rc=%d)", major_frame_id);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Select it as the active cyclic frame now
    int rc = Start_Frame_Px(handle, major_frame_id, FULLFRAME);
    if (rc != 0) {
        sprintf(m3910_log_buffer, "Start_Frame_Px failed for MAJOR (id=%d, rc=%d)", major_frame_id, rc);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Timing (use configuration; units are microseconds)
    Set_Frame_Time_Px(handle, (long)bc->MAJOR_FRAME.major_frame_time_usec);
	
  	// request END of FRAME interrupt from the card
  	Set_Interrupt_Px(handle, END_OF_FRAME);

    // Store for future restore (used after acyclic transmissions)
    bc->MAJOR_FRAME.frame_id = major_frame_id;
	

    return MS1553_DRV_OK;
}

static int EXC1553_SetupMajorMinorFrames(tIfMS3910Channel* ch)
{
    if (!ch) return MS1553_DRV_ERROR;

    tIfMS3910BusController* bc = &ch->BC;

    // Loop su tutti i minor frame elencati nel MAJOR_FRAME
    for (int i = 0; i < bc->MAJOR_FRAME.num_minor_frames; i++)
    {
        const char* minor_name = bc->MAJOR_FRAME.frame_transfer_name[i];

        // Trova l'indice del minor frame
        int minor_idx = -1;
        for (int m = 0; m < bc->num_minor_frames; m++) {
            if (strcmp(minor_name, bc->Minor_Frame[m].name) == 0) {
                minor_idx = m;
                break;
            }
        }
        if (minor_idx < 0) {
            sprintf(m3910_log_buffer, "EXC_SetupMajorMinorFrames: minor '%s' not found", minor_name);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        // Costruisci frame per questo minor frame
        memset(framestruct, 0, sizeof(framestruct));
        int fr_i = 0;

        for (int t = 0; t < bc->Minor_Frame[minor_idx].num_frame_transfers; t++) {
            const char* tr_name = bc->Minor_Frame[minor_idx].frame_transfer_name[t];

            // Trova l’indice del transfer
            int tr_k = -1;
            for (int k = 0; k < bc->num_transfers; k++) {
                if (strcmp(tr_name, bc->TRANSFER[k].name) == 0) {
                    tr_k = k;
                    break;
                }
            }
            if (tr_k < 0) {
                sprintf(m3910_log_buffer, "EXC_SetupMajorMinorFrames: transfer '%s' not found", tr_name);
                LogWrite(LOG_EVENT,m3910_log_buffer);
                return MS1553_DRV_ERROR;
            }

            // Inserisci il transfer nel frame corrente
            framestruct[fr_i].id = (short)bc->TRANSFER[tr_k].headerId;
            framestruct[fr_i].gaptime = EXC_GAP_TIME;
            fr_i++;

            // Protezione overflow
            if (fr_i >= (int)(sizeof(framestruct) / sizeof(framestruct[0])) - 1) {
                LogWrite(LOG_EVENT,"EXC_SetupMajorMinorFrames: too many transfers for one frame");
                return MS1553_DRV_ERROR;
            }
        }

        // Terminatore frame
        framestruct[fr_i].id = 0;
        framestruct[fr_i].gaptime = 0;

        // Crea frame hardware per questo minor frame
        int frame_id = Create_Frame_Px(handle, &framestruct[0]);
        if (frame_id < 0) {
            sprintf(m3910_log_buffer, "Create_Frame_Px failed for minor '%s' (rc=%d)", minor_name, frame_id);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        // Imposta tempo del frame usando la configurazione del minor frame
        Set_Frame_Time_Px(handle, (long)bc->Minor_Frame[minor_idx].minor_frame_time_usec);

        // Avvia il frame
        int rc = Start_Frame_Px(handle, frame_id, FULLFRAME);
        if (rc != 0) {
            sprintf(m3910_log_buffer, "Start_Frame_Px failed for minor '%s' (id=%d, rc=%d)", minor_name, frame_id, rc);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        // Richiedi interrupt a fine frame
        Set_Interrupt_Px(handle, END_OF_FRAME);

        // Salva l’ID del frame per possibili usi futuri
        bc->Minor_Frame[minor_idx].frame_id = frame_id;

        // A questo punto il frame i-esimo è stato eseguito prima di passare al successivo
    }

    return MS1553_DRV_OK;
}


static int EXC1553_SetupAcyclicFrames(tIfMS3910Channel* ch)
{
    if (!ch) return MS1553_DRV_ERROR;

    tIfMS3910BusController* bc = &ch->BC;

    for (int i = 0; i < bc->num_acyclic_frames; i++) {
        int fr_i = 0;
        memset(framestruct, 0, sizeof(framestruct));

        // Build this acyclic frame from transfer names
        for (int j = 0; j < bc->ACYCLIC_FRAME[i].num_frame_transfers; j++) {
            const char* tr_name = bc->ACYCLIC_FRAME[i].frame_transfer_name[j];

            int tr_k = -1;
            for (int k = 0; k < bc->num_transfers; k++) {
                if (strcmp(tr_name, bc->TRANSFER[k].name) == 0) { tr_k = k; break; }
            }
            if (tr_k < 0) {
                sprintf(m3910_log_buffer, "EXC_SetupAcyclicFrames: transfer '%s' not found", tr_name);
                LogWrite(LOG_EVENT,m3910_log_buffer);
                return MS1553_DRV_ERROR;
            }

            framestruct[fr_i].id      = (short)bc->TRANSFER[tr_k].headerId;
            framestruct[fr_i].gaptime = EXC_GAP_TIME;
            fr_i++;

            if (fr_i >= (int)(sizeof(framestruct)/sizeof(framestruct[0])) - 1) {
                LogWrite(LOG_EVENT,"EXC_SetupAcyclicFrames: too many transfers for one frame");
                return MS1553_DRV_ERROR;
            }
        }

        // Terminator
        framestruct[fr_i].id = 0;

        // Create acyclic frame now; run it later on demand
        int acyc_id = Create_Frame_Px(handle, framestruct);
        if (acyc_id < 0) {
            sprintf(m3910_log_buffer, "Create_Frame_Px failed for ACYCLIC[%d] (rc=%d)", i, acyc_id);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }

        // Store for on-demand sending
        bc->ACYCLIC_FRAME[i].frame_id = acyc_id;
    }

    return MS1553_DRV_OK;
}


int EXC1553_SetupBusController(tIfMS3910Channel* ch)
{
#ifdef ENABLE_IF_1553
    int rc = EXC1553_SetupTransfers(ch);
    if (rc != MS1553_DRV_OK) return rc;

    rc = EXC1553_SetupMajorMinorFrames_TEST(ch);
    if (rc != MS1553_DRV_OK) return rc;

    rc = EXC1553_SetupAcyclicFrames(ch);
    if (rc != MS1553_DRV_OK) return rc;

    // Enable end-of-frame interrupts AFTER frames exist
    Set_Interrupt_Px(handle, END_OF_FRAME);

	
    // Start BC (0 = continuous)
    int status = Run_BC_Px(handle, ch->BC.MAJOR_FRAME.num_executions);
    if (status != 0) {
        sprintf(log_buffer, "ERROR MS1553_Init: Run_BC_Px returned 0x%x", status);
        LogWrite(LOG_EVENT, log_buffer);
        Glob_Init_Status = INIT_1553_FAIL;
        return MS1553_DRV_ERROR;
    }
	
    LogWrite(LOG_EVENT, "1553 card started");
#endif
    return MS1553_DRV_OK;
}

int EXC1553_SendAcyclicFrame(tIfMS3910AcyclicFrame* frame, tIfMS3910Channel* ch, int frameIndex)
{
    if (!frame || !ch) return MS1553_DRV_ERROR;

    const int acyc_id  = (int)frame->frame_id;

    if (acyc_id <= 0) {
        sprintf(m3910_log_buffer, "EXC_SendAcyclic: invalid acyclic frame_id (idx=%d)", frameIndex);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Prepare the async frame for one-shot execution
    int rc = Select_Async_Frame_Px(handle, acyc_id, FULLFRAME);
    if (rc != 0) {
        sprintf(m3910_log_buffer, "Select_Async_Frame_Px failed (id=%d, rc=%d)", acyc_id, rc);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Trigger it after the current message completes
    rc = Send_Async_Frame_Px(handle);
    if (rc != 0) {
        sprintf(m3910_log_buffer, "Send_Async_Frame_Px failed (id=%d, rc=%d)", acyc_id, rc);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Major frame keeps running automatically, no need to restart it manually
    return MS1553_DRV_OK;
}


/*****************************************************************************************/
/* MS1553_SetupDiscrete: performs setup and configuration of Excalibur discrete module   */
/*****************************************************************************************/
int MS1553_SetupDiscrete ( void )
{
	int  status=0;
	char errstr[255]="";
	
	
	// init discrete module
	status = Init_Module_DISCR ( EXC_DEVICE , EXC_MODULE_DISCRETE );
	
	if ( status < 0 )
	{
		Get_Error_String_DISCR ( status , 255 , errstr );
		
		sprintf  ( log_buffer , "ERROR MS1553_SetupDiscrete: Init_Module_DISCR failure [%s]" , errstr );
		LogWrite(LOG_EVENT,  log_buffer );

		return MS1553_DRV_ERROR;
	}
	
	
	// store discrete handle
	handleDiscrete = status;

	
	// configure discrete output
	status = Configure_Output_Discrete_DISCR ( handleDiscrete , EXC_DIO_POWER );
	
	if ( status < 0 )
	{
		Get_Error_String_DISCR ( status , 255 , errstr );
		
		sprintf  ( log_buffer , "ERROR MS1553_SetupDiscrete: Configure_Discrete_DISCR Output failure [%s]" , errstr );
		LogWrite(LOG_EVENT,  log_buffer );

		Release_Module_DISCR ( handleDiscrete );

		return MS1553_DRV_ERROR;
	}

	
	// start discrete module
	status = Start_Discrete_DISCR ( handleDiscrete );
	
	if ( status < 0 )
	{
		Get_Error_String_DISCR ( status , 255 , errstr );
		
		sprintf  ( log_buffer , "ERROR MS1553_SetupDiscrete: Start_Discrete_DISCR failure [%s]" , errstr );
		LogWrite(LOG_EVENT,  log_buffer );

		Release_Module_DISCR ( handleDiscrete );

		return MS1553_DRV_ERROR;
	}

	
	return MS1553_DRV_OK;
	
}


/*********************************************************************************/
/* MS1553_Init: open and configure MIL-STD-1553 communication                    */
/*********************************************************************************/
int MS1553_Init(tIfMS3910* if_mil)
{
    Glob_Init_Status = INIT_1553_IN_PROGRESS;

#ifdef ENABLE_IF_1553
    
	if (MS1553_SetupDiscrete() == MS1553_DRV_ERROR) {
        LogWrite(LOG_EVENT,"ERROR MS1553_Init: discrete module setup error");
        Glob_Init_Status = INIT_1553_FAIL;
        return MS1553_DRV_ERROR;
    }

    if (BC1553_Setup() == MS1553_DRV_ERROR) {  // board init + mode
        Glob_Init_Status = INIT_1553_FAIL;
        return MS1553_DRV_ERROR;
    }

	// configure BC (RT address is a parameter)
	// BC1553_Config ( rt_address );
    // Configure all non-RT channels as BC
    for (int i = 0; i < if_mil->Num1553Channels; i++) {
        tIfMS3910Channel* ch = &if_mil->CH[i];
        //if (ch->ch_is_rt) continue;

        int rc = EXC1553_SetupBusController(ch);
        if (rc != MS1553_DRV_OK) {
            sprintf(m3910_log_buffer, "EXC SetupBusController failed for channel %d", ch->ch_id);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            Glob_Init_Status = INIT_1553_FAIL;
            return MS1553_DRV_ERROR;
        }
    }

    // DOUT=1
    // Write_Single_Discrete_DISCR(handleDiscrete, EXC_DIO_POWER, 1);
    // LogWrite("1553 card DOUT=1");
#endif

    Glob_Init_Status = INIT_1553_OK;
    return MS1553_DRV_OK;
}


	
/*********************************************************************************/
/* MS1553_Close: close MIL-STD-1553 communication                                */
/*********************************************************************************/
int MS1553_Close ( void )
{

#ifdef ENABLE_IF_1553
	// stop and close 1553 module
	Stop_Px              ( handle         );
	Release_Module_Px    ( handle         );

	// stop and close discrete module
	Stop_Discrete_DISCR  ( handleDiscrete );
	Release_Module_DISCR ( handleDiscrete );
#endif

	
	return MS1553_DRV_OK;
	
}


/*********************************************************************************/
/* MS1553_Start: start MIL-STD-1553 communication (card already configured)      */
/*********************************************************************************/
int MS1553_Start ( void )
{

#ifdef ENABLE_IF_1553    
	int status=0;

	// start Bus Controller (0=continuous)
	status = Run_BC_Px ( handle , 0 ); 
	
	if ( status )
	{
		LogWrite(LOG_EVENT,  "ERROR MS1553_Start: cannot start 1553 card" );
		
		return MS1553_DRV_ERROR;
	}
#endif

	
	return MS1553_DRV_OK;
	
}


/*********************************************************************************/
/* MS1553_Stop: stop MIL-STD-1553 communication                                  */
/*********************************************************************************/
int MS1553_Stop ( void )
{

#ifdef ENABLE_IF_1553
	// stop card
	Stop_Px ( handle );
#endif

	
	return MS1553_DRV_OK;
	
}

int MS1553_UpdateData(tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048])
{
    if (!trn || trn->headerId == 0) {
        LogWrite(LOG_EVENT,"UpdateData_TEST: invalid transfer/headerId");
        return MS1553_DRV_ERROR;
    }

#ifdef ENABLE_IF_1553
    int sw = Get_Msg_Status_Px(handle, (short)trn->headerId);

    if ((sw != 0) && (sw != 0x7FFF) && ((sw & END_OF_MSG) == END_OF_MSG)) {

        // detect unplug case (keep your 0x8201 handling if desired)
        if (sw == 0x8201) {
            // Treat as no response; leave CurrDataWord untouched or zero it.
            return MS1553_DRV_OK;
        }

        unsigned short raw[36] = {0};
        int rc = Read_Message_Px(handle, (short)trn->headerId, raw);
        if (rc < 0) {
            sprintf(m3910_log_buffer, "Read_Message_Px error %d (msg_id=%d)", rc, (int)trn->headerId);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }
		

        // Layout reminder:
        //   RT2BC: [CW][SW][DW1..DWn]
        //   BC2RT: [CW][DW1..DWn][SW]
        if (trn->transfer_type == C_TRANSFERTYPE_RT_TO_BC) {
            memcpy(CurrDataWord, &raw[2], trn->wc_mc * sizeof(uint16_t)); // skip CW+SW
        } else { // BC2RT / RTRT receiving leg
            memcpy(CurrDataWord, &raw[1], trn->wc_mc * sizeof(uint16_t)); // skip CW
        }
    } else {
		return MS1553_DRV_NO_RESP;
	}
	
#endif
	
	
					

    return MS1553_DRV_OK;
}

int MS1553_UpdateDataWithStatus(tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048], uint16_t *StatusWord)
{
    if (!trn || trn->headerId == 0) {
        LogWrite(LOG_EVENT,"UpdateData_TEST: invalid transfer/headerId");
        return MS1553_DRV_ERROR;
    }

#ifdef ENABLE_IF_1553
    int sw = Get_Msg_Status_Px(handle, (short)trn->headerId);

    if ((sw != 0) && (sw != 0x7FFF) && ((sw & END_OF_MSG) == END_OF_MSG)) {

        // detect unplug case (keep your 0x8201 handling if desired)
        if (sw == 0x8201) {
            return MS1553_DRV_OK;
        }

        unsigned short raw[36] = {0};
        int rc = Read_Message_Px(handle, (short)trn->headerId, raw);
		
		
		
		
		
		
		
		
		
        if (rc < 0) {
            sprintf(m3910_log_buffer, "Read_Message_Px error %d (msg_id=%d)", rc, (int)trn->headerId);
            LogWrite(LOG_EVENT,m3910_log_buffer);
            return MS1553_DRV_ERROR;
        }
        // Extract status word depending on transfer type
        if (trn->transfer_type == C_TRANSFERTYPE_RT_TO_BC) {
            // RT?BC: [CW][SW][Data...]
            if (StatusWord) *StatusWord = raw[1];
            memcpy(CurrDataWord, &raw[2], trn->wc_mc * sizeof(uint16_t));
        } else {
            // BC?RT: [CW][Data...][SW]
            if (StatusWord) *StatusWord = raw[1 + trn->wc_mc];  // SW after data words
            memcpy(CurrDataWord, &raw[1], trn->wc_mc * sizeof(uint16_t));
        }
		
		
		/*
// ---- DEBUG: dump RX CurrDataWord only ----
if (trn->name && strcmp(trn->name, "Status") != 0)
{
    char *p = m3910_log_buffer;
    int offset = 0;

    int max_dw = (int)trn->wc_mc - 1;
    if (max_dw < 0) max_dw = 0;
    if (max_dw > 2047) max_dw = 2047;

    offset += sprintf(p + offset, "RX [%s] :", trn->name);

    for (int j = 0; j <= max_dw; j++)
    {
        offset += sprintf(p + offset, " %04X", CurrDataWord[j]);

        if (offset > 1800)
        {
            IfLogWrite_TEMP(m3910_log_buffer);
            offset = 0;
            offset += sprintf(p + offset, "RX [%s] cont:", trn->name);
        }
    }

    IfLogWrite_TEMP(m3910_log_buffer);
}
		*/

    } else {
        return MS1553_DRV_NO_RESP;
    }
#endif

    return MS1553_DRV_OK;
}

int MS1553_WriteData(tIfMS3910Transfer* trn, uint16_t CurrDataWord[2048])
{
    if (!trn || trn->headerId == 0) {
        LogWrite(LOG_EVENT,"WriteData_TEST: invalid transfer/headerId");
        return MS1553_DRV_ERROR;
    }

#ifdef ENABLE_IF_1553
    short msg_id = (short)trn->headerId;

    // Excalibur expects only the DATA words array here.
    int rc = Alter_Message_Px(handle, msg_id, (usint*)CurrDataWord);
    if (rc != 0) {
        sprintf(m3910_log_buffer, "Alter_Message_Px failed (msg_id=%d, rc=%d)", msg_id, rc);
        LogWrite(LOG_EVENT,m3910_log_buffer);
        return MS1553_DRV_ERROR;
    }

    // Mirror into our cache
    //memcpy(trn->LastDataWord + 1, CurrDataWord, trn->wc_mc * sizeof(uint16_t)); // +1 if LastDataWord[0] is CW
    memcpy(trn->LastDataWord, CurrDataWord, trn->wc_mc * sizeof(uint16_t));
#endif
    return MS1553_DRV_OK;
}

int CmdExcalibur_SET_PWR_OFF ()
{
	int ret = 0;
	ret = Write_Single_Discrete_DISCR(handleDiscrete, EXC_DIO_POWER, 0);
	
	return ret;
}



int CmdExcalibur_SET_PWR_ON ()
{
	int ret = 0;
	ret = Write_Single_Discrete_DISCR(handleDiscrete, EXC_DIO_POWER, 1);
	
	return ret;
}





#endif    // IF_1553_BOARD_TYPE = 2
