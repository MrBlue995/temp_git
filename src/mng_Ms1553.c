#include "GUI.h"
#include "mng_Xml.h"
#include "mng_Ms1553.h"
#include "drv_Ms1553.h"
#include "drv_SharedMemory.h"
#include <userint.h>
#include <ansi_c.h>
#include <utility.h>

#include "proto_px.h"

// color definitions
#define   COLOR_OFF               VAL_BLACK
#define   COLOR_ON            VAL_WHITE
#define   COLOR_PASS              VAL_GREEN
#define   COLOR_FAIL        VAL_RED
#define   COLOR_WARN        VAL_YELLOW

// defines for brightness management
#define   BRIGHTNESS_MIN                   1
#define   BRIGHTNESS_MAX                4095
#define   BRIGHTNESS_STEP                164


// global variables
int IfMS1553Manager_Thread_Id      = 0;
int IfMS1553Manager_Thread_Running = 0;
int IfMS1553Manager_Thread_Exit    = 0;

double PrevNoRespPercentage, CurrNoRespPercentage;

double PrevLogTempTime, CurrLogTempTime;

int    PrevPbitInProgress  , CurrPbitInProgress;
double Pbit_TimeSecGuiStart           = 0.0;
int    Pbit_TimeSecSa27DataReady_Flag = 0;
double Pbit_TimeSecSa27DataReady      = 0.0;
double Pbit_TimeSecFlagStart          = 0.0;
double Pbit_TimeSecFlagEnd            = 0.0;


tFlag FunKey[NUM_FLAGS_FUN_KEYS] = {    // mod CNRP
     { PANELHWATP_LED_SPR1  , 0x8000 , "SPARE1"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_SPR2  , 0x4000 , "SPARE2"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_NAV   , 0x2000 , "NAV"       , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_COM   , 0x1000 , "COMM"      , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_CLR   , 0x0800 , "IDENT/CLR" , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_PNT   , 0x0400 , "./COM"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N09   , 0x0200 , "9/HUD"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N08   , 0x0100 , "8/MISC"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N07   , 0x0080 , "7/TAWS"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N06   , 0x0040 , "6/ENG"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N05   , 0x0020 , "5/DISP"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N04   , 0x0010 , "4/ACAWS"   , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N03   , 0x0008 , "3/MAP"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N02   , 0x0004 , "2/PTRS"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N01   , 0x0002 , "1/NAV"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_N00   , 0x0001 , "0/PFD"     , COLOR_OFF , COLOR_ON }
};


tFlag MenuKey[NUM_FLAGS_MENU_KEYS] = {    // mod CNRP
      { PANELHWATP_LED_IDENT , 0x1000 , "IDENT" , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_UP    , 0x0800 , "UP"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_DOWN  , 0x0400 , "DOWN"  , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_PLUS  , 0x0200 , "+"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_MINUS , 0x0100 , "-"     , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_R4    , 0x0080 , "R4"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_R3    , 0x0040 , "R3"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_R2    , 0x0020 , "R2"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_R1    , 0x0010 , "R1"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_L4    , 0x0008 , "L4"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_L3    , 0x0004 , "L3"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_L2    , 0x0002 , "L2"    , COLOR_OFF , COLOR_ON }
    , { PANELHWATP_LED_L1    , 0x0001 , "L1"    , COLOR_OFF , COLOR_ON }
};


tFlag HighTemp    = { PNL_MAIN_LED_HIGH_TEMP , 0x0004 , "HIGH TEMP"    , COLOR_PASS , COLOR_FAIL };


tFlag Toggle      = { PNL_MAIN_LED_TOGGLE    , 0x0800 , "TOGGLE"       , COLOR_OFF  , COLOR_ON   };


tFlag TimeOut1553 = { PNL_MAIN_LED_1553_TO   , 0x0400 , "1553 TIMEOUT" , COLOR_PASS , COLOR_FAIL };


tFlag BitStatus[NUM_FLAGS_BIT_STATUS] = {
      { PNL_MAIN_LED_LRU_FAILED     , 0x8000 , "BITSTATUS LRU FAILED"  , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_LRU_FAULT      , 0x4000 , "BITSTATUS LRU FAULT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_LAMP           , 0x2000 , "BITSTATUS LAMP"        , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_STUCK_KEY      , 0x1000 , "BITSTATUS STUCK KEY"   , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_FAN            , 0x0800 , "BITSTATUS FAN"         , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_HEATER         , 0x0400 , "BITSTATUS HEATER"      , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_TEMP_SENSOR    , 0x0200 , "BITSTATUS TEMP SENSOR" , COLOR_PASS , COLOR_WARN }
};


tFlag PBIT[NUM_FLAGS_PBIT_FAIL] = {
      { PNL_MAIN_LED_PBIT_VIDEO_PLD , 0x8000 , "PBIT VIDEO PLD"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_ETI       , 0x4000 , "PBIT ETI"         , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_DC_DC     , 0x2000 , "PBIT DC/DC"       , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_DISPLAY   , 0x1000 , "PBIT DISPLAY"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_BACKLIGHT , 0x0800 , "PBIT BACKLIGHT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_FAULT_LOG , 0x0400 , "PBIT FAULT LOG"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_FAN       , 0x0200 , "PBIT FAN"         , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_HEATER    , 0x0100 , "PBIT HEATER"      , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_VIDEO_INT , 0x0080 , "PBIT VIDEO INT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_PBIT_MIL_1553  , 0x0040 , "PBIT MIL 1553"    , COLOR_PASS , COLOR_FAIL }
  , { PNL_MAIN_LED_PBIT_RTI_TIMER , 0x0020 , "PBIT RTI TIMER"   , COLOR_PASS , COLOR_FAIL }
};


tFlag CBIT[NUM_FLAGS_CBIT_FAIL] = {
      { PNL_MAIN_LED_CBIT_VIDEO_PLD , 0x8000 , "CBIT VIDEO PLD"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_ETI       , 0x4000 , "CBIT ETI"         , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_DC_DC     , 0x2000 , "CBIT DC/DC"       , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_DISPLAY   , 0x1000 , "CBIT DISPLAY"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_BACKLIGHT , 0x0800 , "CBIT BACKLIGHT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_FAULT_LOG , 0x0400 , "CBIT FAULT LOG"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_FAN       , 0x0200 , "CBIT FAN"         , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_HEATER    , 0x0100 , "CBIT HEATER"      , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_VIDEO_INT , 0x0080 , "CBIT VIDEO INT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_CBIT_MIL_1553  , 0x0040 , "CBIT MIL 1553"    , COLOR_PASS , COLOR_FAIL }
};


tFlag BitMode27[NUM_FLAGS_BIT_MODE_27] = {
      { PNL_MAIN_LED_BM27_LRUFAILURE     , 0x8000 , "BITMODE27 LRU FAILURE" , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BM27_LRUFAULT       , 0x4000 , "BITMODE27 LRU FAULT"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BM27_LAMP           , 0x2000 , "BITMODE27 LAMP"        , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_STUCK_KEY      , 0x1000 , "BITMODE27 STUCK KEY"   , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_FAN            , 0x0800 , "BITMODE27 FAN"         , COLOR_OFF  , COLOR_ON   }
    , { PNL_MAIN_LED_BM27_HEATER         , 0x0400 , "BITMODE27 HEATER"      , COLOR_OFF  , COLOR_ON   }
    , { PNL_MAIN_LED_BM27_TEMP_SENSOR    , 0x0200 , "BITMODE27 TEMP SENSOR" , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_NTC1_SINGLE    , 0x0100 , "BITMODE27 NTC1 SINGLE" , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_NTC1_DIFF    , 0x0080 , "BITMODE27 NTC1 DIFF"   , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_NTC2_SINGLE    , 0x0040 , "BITMODE27 NTC2 SINGLE" , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_NTC2_DIFF    , 0x0020 , "BITMODE27 NTC2 DIFF"   , COLOR_PASS , COLOR_WARN }
    , { PNL_MAIN_LED_BM27_VIDEOBLANK     , 0x0010 , "BITMODE27 VIDEO BLANK" , COLOR_PASS , COLOR_WARN }
};


tFlag BitFail1[NUM_FLAGS_BITFAIL1] = {
      { PNL_MAIN_LED_BF1_PBBUSY  , 0x8000 , "BITFAIL1 PBBUSY"  , COLOR_OFF  , COLOR_ON   }
    , { PNL_MAIN_LED_BF1_ETI     , 0x4000 , "BITFAIL1 ETI"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_FAN     , 0x2000 , "BITFAIL1 FAN"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_HEATER  , 0x1000 , "BITFAIL1 HEATER"  , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_PWM4    , 0x0400 , "BITFAIL1 PWM4"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_PWM3    , 0x0200 , "BITFAIL1 PWM3"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_PWM2    , 0x0100 , "BITFAIL1 PWM2"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_PWM1    , 0x0080 , "BITFAIL1 PWM1"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_1V5DB   , 0x0040 , "BITFAIL1 1V5DB"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_1V5DA   , 0x0020 , "BITFAIL1 1V5DA"   , COLOR_PASS , COLOR_FAIL }
  , { PNL_MAIN_LED_BF1_3V3PROC , 0x0010 , "BITFAIL1 3V3PROC" , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_12V     , 0x0008 , "BITFAIL1 12V"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_3V3DA   , 0x0004 , "BITFAIL1 3V3DA"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_3V3DISP , 0x0002 , "BITFAIL1 3V3DISP" , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF1_3V3DB   , 0x0001 , "BITFAIL1 3V3DB"   , COLOR_PASS , COLOR_FAIL }
};


tFlag BitFail2[NUM_FLAGS_BITFAIL2] = {
      { PNL_MAIN_LED_BF2_BITRUN  , 0x8000 , "BITFAIL2 BITRUN"  , COLOR_OFF  , COLOR_ON   }
    , { PNL_MAIN_LED_BF2_WDI     , 0x0080 , "BITFAIL2 WDI"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_VBTI    , 0x0040 , "BITFAIL2 VBTI"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_SRAM2   , 0x0020 , "BITFAIL2 SRAM2"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_SRAM1   , 0x0010 , "BITFAIL2 SRAM1"   , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_VPLD    , 0x0008 , "BITFAIL2 VPLD"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_KLIC    , 0x0004 , "BITFAIL2 KLIC"    , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_DIF     , 0x0002 , "BITFAIL2 DIF"     , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_BF2_DMC     , 0x0001 , "BITFAIL2 DMC"     , COLOR_PASS , COLOR_FAIL }
};


tFlag StatusWord1553[NUM_FLAGS_SWD_DATA] = {
      { PNL_MAIN_LED_SW_MSGERR , 0x0400 , "SWD MESSAGE ERROR"  , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_SW_BUSY   , 0x0008 , "SWD BUSY"           , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_SW_SUBSYS , 0x0004 , "SWD SUBSYSTEM FLAG" , COLOR_PASS , COLOR_FAIL }
    , { PNL_MAIN_LED_SW_TERM   , 0x0001 , "SWD TERMINAL FLAG"  , COLOR_PASS , COLOR_FAIL }
};


tTemperature TempTVAL[NUM_TEMP_TVAL] = {
      { PNL_MAIN_NUM_TEMP_TVAL1 , TEMP_TYPE_TVAL , "TVAL1"  }
    , { PNL_MAIN_NUM_TEMP_TVAL2 , TEMP_TYPE_TVAL , "TVAL2"  }
    , { PNL_MAIN_NUM_TEMP_TVAL3 , TEMP_TYPE_TVAL , "TVAL3"  }
    , { PNL_MAIN_NUM_TEMP_TVAL4 , TEMP_TYPE_TVAL , "TVAL4"  }
};


tTemperature TempTNTC[NUM_TEMP_TNTC] = {
      { PNL_MAIN_NUM_TEMP_TNTC1 , TEMP_TYPE_TNTC , "TCNTC1" }
    , { PNL_MAIN_NUM_TEMP_TNTC2 , TEMP_TYPE_TNTC , "TCNTC2" }
};


extern int handle;

    
    //------------------
    //   INIT / CLOSE
    //------------------


/*********************************************************************************/
/* IfMS1553Manager_Init: open all configured MIL-STD-1553 channels               */
/*********************************************************************************/
int IfMS1553Manager_Init ( int rt_address )
{
  return MS1553_Init ( rt_address );
}


/*********************************************************************************/
/* IfMS1553Manager_Close: close all configured MIL-STD-1553 channels             */
/*********************************************************************************/
int IfMS1553Manager_Close ( void )
{
  return MS1553_Close();
}


    //------------------------------
    //   BC TO RT DATA MANAGEMENT
    //------------------------------

  
/**********************************************************************************/
/* SetClearFault: set input CLR FLT value on SAMU_CNRP_Control message            */
/**********************************************************************************/
void SetClearFault ( int input_status )
{

  static unsigned short CurrDataWord[32];
  
  
  memset ( CurrDataWord , 0x00 , (32*sizeof(unsigned short)) );

  
  // read current words
  MS1553_ReadData  ( SAMU_CNRP_Control , CurrDataWord );
  
  
  // set word to 0/1
  CurrDataWord[0] = (unsigned short)(input_status);
  
  
  // write updated words
  MS1553_WriteData ( SAMU_CNRP_Control , CurrDataWord );

}


/**********************************************************************************/
/* SetBrightness: set input display parameters on SAMU_CNRP_Control message       */
/**********************************************************************************/
void SetBrightness ( int mode , int displ_brght , int bezel_brght )
{
  
  static unsigned short CurrDataWord[32];
  
  
  memset ( CurrDataWord , 0x00 , (32*sizeof(unsigned short)) );

  
  // read current words
  MS1553_ReadData  ( SAMU_CNRP_Control , CurrDataWord );

  
  // update display brightness
  CurrDataWord[1] = (unsigned short)(displ_brght);
  
  // update bezel brightness
  CurrDataWord[3] = (unsigned short)(bezel_brght);

  // update Day/NVIS mode
  switch ( mode )
  {
  case DISP_MODE_THUNDERSTORM:   CurrDataWord[4] = 0x03CE;   break;
    case DISP_MODE_DAY         :   CurrDataWord[4] = 0x03CE;   break;
    case DISP_MODE_NIGHT       :   CurrDataWord[4] = 0x03CD;   break;
  }
  
  
  // write updated words
  MS1553_WriteData ( SAMU_CNRP_Control , CurrDataWord );
   Delay(0.1);
  switch ( mode )
  {
  case DISP_MODE_THUNDERSTORM:   CurrDataWord[4] = 0x03DE;   break;
    case DISP_MODE_DAY         :   CurrDataWord[4] = 0x03DE;   break;
    case DISP_MODE_NIGHT       :   CurrDataWord[4] = 0x03DD;   break;
  }
  
  MS1553_WriteData ( SAMU_CNRP_Control , CurrDataWord );   
  


//printf ( " --- %04x %04x %04x %04x %04x\n ---\n" , CurrDataWord[0] , CurrDataWord[1] , CurrDataWord[2] , CurrDataWord[3] , CurrDataWord[4] );

}


/**********************************************************************************/
/* AddBrightnessStep: increase/decrease both brightnesses (1 step)                */
/**********************************************************************************/
void AddBrightnessStep ( int is_step_up )
{
  
  static unsigned short CurrDataWord[32];
  int                   NewBrightness=0;

  
  memset ( CurrDataWord , 0x00 , (32*sizeof(unsigned short)) );

  
  // read current words
  MS1553_ReadData  ( SAMU_CNRP_Control , CurrDataWord );

  
  if ( is_step_up )
  {
    // add step to current display brightness
    NewBrightness = CurrDataWord[1] + BRIGHTNESS_STEP;
    if ( NewBrightness > BRIGHTNESS_MAX )   { CurrDataWord[1] = BRIGHTNESS_MAX;                  }
    else                                    { CurrDataWord[1] = (unsigned short)(NewBrightness); }
  
    // add step to current bezel brightness
    NewBrightness = CurrDataWord[3] + BRIGHTNESS_STEP;
    if ( NewBrightness > BRIGHTNESS_MAX )   { CurrDataWord[3] = BRIGHTNESS_MAX;                  }
    else                                    { CurrDataWord[3] = (unsigned short)(NewBrightness); }
  }
  else
  {
    // add step to current display brightness
    NewBrightness = CurrDataWord[1] - BRIGHTNESS_STEP;
    if ( NewBrightness < BRIGHTNESS_MIN )   { CurrDataWord[1] = BRIGHTNESS_MIN;                  }
    else                                    { CurrDataWord[1] = (unsigned short)(NewBrightness); }
  
    // add step to current bezel brightness
    NewBrightness = CurrDataWord[3] - BRIGHTNESS_STEP;
    if ( NewBrightness < BRIGHTNESS_MIN )   { CurrDataWord[3] = BRIGHTNESS_MIN;                  }
    else                                    { CurrDataWord[3] = (unsigned short)(NewBrightness); }
  }
  

  // write updated words
  MS1553_WriteData ( SAMU_CNRP_Control , CurrDataWord );

//printf ( " --- %04x %04x %04x %04x %04x\n ---\n" , CurrDataWord[0] , CurrDataWord[1] , CurrDataWord[2] , CurrDataWord[3] , CurrDataWord[4] );

}

    //----------------------------
    //   RT TO BC DATA ANALYSIS
    //---------------------------

  
/**********************************************************************************/
/* Evaluate1553Quality: provides GUI information about 1553 communication quality */
/**********************************************************************************/
void Evaluate1553Quality ( int NumResponseMsg , int NumNoResponseMsg )
{
  
  if ( (NumResponseMsg + NumNoResponseMsg) == 0 )
  {
    // no communication
    SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL );
    SetCtrlVal ( mainHandle , PANELHWATP_STRINGSTATUS , "No 1553 communication" );
  }
  else
  {
    // display the communication quality
    CurrNoRespPercentage = (double)(NumNoResponseMsg)/(double)(NumResponseMsg+NumNoResponseMsg);
    
    // if quality has changed
    if ( CurrNoRespPercentage != PrevNoRespPercentage )
    {
      if ( CurrNoRespPercentage > 15.0 )
      {
        SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL    );    // > 15%      ---> led red
        SetCtrlVal ( mainHandle , PANELHWATP_STRINGSTATUS , "1553 communication: NoRespPercentage error" );
      }
      else
      if ( CurrNoRespPercentage >  5.0 )
      {
        SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_WARNING );    // ]5% , 15%] ---> led yellow
        SetCtrlVal ( mainHandle , PANELHWATP_STRINGSTATUS , "1553 communication: NoRespPercentage warning" );
      }
      else
      {
        SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_OK      );    // < 5%       ---> led green
        SetCtrlVal ( mainHandle , PANELHWATP_STRINGSTATUS , "1553 communication ok" );
      }
    }
  }
}


/*********************************************************************************/
/* UpdateFlagLed: manages color and status of a led related to a flag bit        */
/*********************************************************************************/
void UpdateFlagLed ( unsigned short dataword , tFlag* flag )
{
  if ( (dataword  & flag->Mask) == flag->Mask )
  {
    // bit 1 ---> led on color
    SetCtrlAttribute ( mainHandle , flag->LedHnd , ATTR_ON_COLOR , flag->OnColor  );
  }
  else
  {
    // bit 0 ---> led off color
    SetCtrlAttribute ( mainHandle , flag->LedHnd , ATTR_ON_COLOR , flag->OffColor );
  }
}


/*********************************************************************************/
/* LogFlagStatus: log changes of the status of the input flag                    */
/*********************************************************************************/
void LogFlagStatus ( unsigned short dataword , unsigned short prev_dataword , tFlag* flag )
{
  // log flag changes
  if (    (      dataword & flag->Mask )
       != ( prev_dataword & flag->Mask ) )
  {                
    sprintf  ( log_buffer , "\n************************************************************\n"
                              "[%s][%s]   Flag [%s] ---> [%d]\n"
                              "************************************************************\n" ,
                                                           DateStr()                 ,
                                                           TimeStr()                 ,
                                                           flag->Name                ,
                                                           (dataword&flag->Mask)?1:0 );
    LogWrite ( log_buffer );
  }
}


/*************************************************************************************/
/* UpdateTemperatureValue: converts input temperature raw data into double value     */
/*************************************************************************************/
void UpdateTemperatureValue ( int dataword , tTemperature* temp )
{
  unsigned int tmp=0;
  double       retVal=0.0;
  
  switch ( temp->Type )
  {
  case TEMP_TYPE_TVAL:
    temp->LastMeas = ( (double)(dataword) / (double)(8.0) ) * (double)(0.0625);
  break;
  
  case TEMP_TYPE_TNTC:
    temp->LastMeas = ( ( (double)(dataword) * (double)(0.000000625) ) - (double)(2.114) ) / (double)(-0.04);
  break;

  default:
    temp->LastMeas = -999.0;    // error: unexpected type
  break;
  }
}


/*********************************************************************************/
/* LogTemperatures: log all temperatures (period: 1 minute)                      */
/*********************************************************************************/
void LogTemperatures ( void )
{

  CurrLogTempTime = Timer();    // seconds
  
  
  // if one minute elapsed
  if ( (CurrLogTempTime-PrevLogTempTime) >= 60.0 )
  {
    int  i;
    char temp_buff1[500]="", temp_buff2[500]="";
    
    // log temperature changes
    sprintf ( temp_buff1 , "\n- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -\n"
                             "[%s][%s]   Temperatures Log:\n" , DateStr() , TimeStr() );

    // TVAL
    for ( i=0 ; i<NUM_TEMP_TVAL ; i++ )
    {
    sprintf ( temp_buff2 , "                 %s: %f\n" , TempTVAL[i].Name , TempTVAL[i].LastMeas );
    strcat  ( temp_buff1 , temp_buff2 );
    }
  
    // TNTC
    for ( i=0 ; i<NUM_TEMP_TNTC ; i++ )
    {
    sprintf ( temp_buff2 , "                 %s: %f\n" , TempTNTC[i].Name , TempTNTC[i].LastMeas );
    strcat  ( temp_buff1 , temp_buff2 );
    }

    strcat   ( temp_buff1 , "- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -\n" );
    
    LogWrite ( temp_buff1 );
    
    PrevLogTempTime = CurrLogTempTime;
  }
}


/*********************************************************************************/
/* AnalyzeSamuStatus: analyze SA3 data and updates related GUI leds              */
/*********************************************************************************/
void AnalyzeSamuStatus ( unsigned short status[32] , unsigned short prev_status[32] )
{
  
  int                   i, p;
  static unsigned short kFun, kFunPrev, kMenu, kMenuPrev, bitstatus, bitstatusPrev;
  
  
  p         = mainHandle;
  kFun      = status[2];    kFunPrev      = prev_status[2];
  kMenu     = status[4];    kMenuPrev     = prev_status[4];
  bitstatus = status[7];    bitstatusPrev = prev_status[7];
  
  
  // fun keys
  if ( kFun != kFunPrev )
  {
    for ( i=0 ; i<NUM_FLAGS_FUN_KEYS  ; i++ )
    {
      UpdateFlagLed ( kFun , &(FunKey[i]) );
    }
  }
  
  // menu keys
  if ( kMenu != kMenuPrev )
  {
    for ( i=0 ; i<NUM_FLAGS_MENU_KEYS ; i++ )
    {
      UpdateFlagLed ( kMenu , &(MenuKey[i]) );
    
      if ( MenuKey[i].LedHnd == PANELHWATP_LED_PLUS  )
      {
        if ( (kMenu  & MenuKey[i].Mask) == MenuKey[i].Mask )
        {
          // pressed "+" ---> increase
          AddBrightnessStep(1);
        }   
      }
      else
      if ( MenuKey[i].LedHnd == PANELHWATP_LED_MINUS )
      {
        if ( (kMenu  & MenuKey[i].Mask) == MenuKey[i].Mask )
        {
          // pressed "-" ---> decrease
          AddBrightnessStep(0);
        }   
      }
    }
  }
  
  // BIT status
  if ( bitstatus != bitstatusPrev )
  {
//printf("*** bitstatus: from 0x%04x to 0x%04x\n",bitstatusPrev,bitstatus);
    for ( i=0 ; i<NUM_FLAGS_BIT_STATUS ; i++ )
    {
      UpdateFlagLed ( bitstatus , &(BitStatus[i]) );
      
      LogFlagStatus ( bitstatus , bitstatusPrev , &(BitStatus[i]) );
    }
  }
  
  // High Temperature
  if ( status[5] != prev_status[5] )
  {
    UpdateFlagLed ( status[5] , &HighTemp );
      
    LogFlagStatus ( status[5] , prev_status[5] , &HighTemp );
  } 

  // Status Register
  if ( status[8] != prev_status[8] )
  {
    UpdateFlagLed ( status[8] , &Toggle      );
    UpdateFlagLed ( status[8] , &TimeOut1553 );
  }
  
}


/*********************************************************************************/
/* Set_Pbit_TimeSecGuiStart: store PBIT start time (user press button on GUI)    */
/*********************************************************************************/
void Set_Pbit_TimeSecGuiStart ( double input_time )
{
  Pbit_TimeSecGuiStart = input_time;
  
  // activate flag to compute PBIT data readiness time
  Pbit_TimeSecSa27DataReady_Flag = 1;
  Pbit_TimeSecSa27DataReady      = 0.0;
  MS1553_Set_SA27_StatusWord ( SWD_NOT_RECEIVED );
//printf("XXX\n");
}


/*********************************************************************************/
/* AnalyzeSamuBit: analyze SA27 data and updates related GUI leds                */
/*********************************************************************************/
void AnalyzeSamuBit ( unsigned short bitdata[32] , unsigned short prev_bitdata[32] )
{
  
  int                   i, p;
  static unsigned short pbit     , pbitPrev     ,
                        cbit     , cbitPrev     ,
                        bitmode27, bitmode27Prev,
                        bitfail1 , bitfail1Prev ,
                        bitfail2 , bitfail2Prev ;
  unsigned int          appo=0;
  static short          tVal[NUM_TEMP_TVAL], tValPrev[NUM_TEMP_TVAL];
  static int            tNtc[NUM_TEMP_TNTC], tNtcPrev[NUM_TEMP_TNTC]; 
  
  
  p         = mainHandle;
  pbit      = bitdata[0];    pbitPrev      = prev_bitdata[0];
  cbit      = bitdata[1];    cbitPrev      = prev_bitdata[1];
  bitmode27 = bitdata[2];    bitmode27Prev = prev_bitdata[2];
  bitfail1  = bitdata[3];    bitfail1Prev  = prev_bitdata[3];
  bitfail2  = bitdata[4];    bitfail2Prev  = prev_bitdata[4];
  
  for ( i=0 ; i<NUM_TEMP_TVAL ; i++ )
  {            //5,6,7,8 (unsigned short ---> short)
    memcpy ( &(tVal    [i]) , &(bitdata     [5+i]) , 2 );    tVal    [i] = tVal    [i] & 0xFFF8;
    memcpy ( &(tValPrev[i]) , &(prev_bitdata[5+i]) , 2 );  tValPrev[i] = tValPrev[i] & 0xFFF8;
  }
  
  // 2 unsigned short ---> unsigned int ---> int
  appo = ((unsigned int)(bitdata     [10]) << 16 ) | bitdata     [ 9];
  memcpy ( &(tNtc    [0]) , &appo , 4 );
  appo = ((unsigned int)(prev_bitdata[10]) << 16 ) | prev_bitdata[ 9];
  memcpy ( &(tNtcPrev[0]) , &appo , 4 ); 

  appo = ((unsigned int)(bitdata     [12]) << 16 ) | bitdata     [11];
  memcpy ( &(tNtc    [1]) , &appo , 4 ); 
  appo = ((unsigned int)(prev_bitdata[12]) << 16 ) | prev_bitdata[11];
  memcpy ( &(tNtcPrev[1]) , &appo , 4 ); 
  
  
  // PBIT
  if ( pbit != pbitPrev )
  {
    for ( i=0 ; i<NUM_FLAGS_PBIT_FAIL  ; i++ )
    {
      UpdateFlagLed ( pbit , &(PBIT[i]) );

      LogFlagStatus ( pbit , pbitPrev , &(PBIT[i]) );
    }
  }
  
  // CBIT
  if ( cbit != cbitPrev )
  {
//printf("*** cbit: from 0x%04x to 0x%04x\n",cbitPrev,cbit);
    for ( i=0 ; i<NUM_FLAGS_CBIT_FAIL ; i++ )
    {
      UpdateFlagLed ( cbit , &(CBIT[i]) );

      LogFlagStatus ( cbit , cbitPrev , &(CBIT[i]) );
    }
  }
  
  // BIT MODE (SA27)
  if ( bitmode27 != bitmode27Prev )
  {
    for ( i=0 ; i<NUM_FLAGS_BIT_MODE_27 ; i++ )
    {
      UpdateFlagLed ( bitmode27 , &(BitMode27[i]) );

      LogFlagStatus ( bitmode27 , bitmode27Prev , &(BitMode27[i]) );
    }
  }
  
  // BITFAIL1
  if ( bitfail1 != bitfail1Prev )
  {
    for ( i=0 ; i<NUM_FLAGS_BITFAIL1 ; i++ )
    {
      UpdateFlagLed ( bitfail1 , &(BitFail1[i]) );

      LogFlagStatus ( bitfail1 , bitfail1Prev , &(BitFail1[i]) );
    }
  }
  
  // BITFAIL2
  if ( bitfail2 != bitfail2Prev )
  {
    for ( i=0 ; i<NUM_FLAGS_BITFAIL2 ; i++ )
    {
      UpdateFlagLed ( bitfail2 , &(BitFail2[i]) );

      LogFlagStatus ( bitfail2 , bitfail2Prev , &(BitFail2[i]) );
    }
  }
  
  // PBIT in progress/completed
  if ( (bitfail1 & 0x8000) == 0x8000 )
  {
    CurrPbitInProgress = 1;
    
    if ( CurrPbitInProgress != PrevPbitInProgress )
    {
      // PBIT in progress ---> led dimmed
      Pbit_TimeSecFlagStart = Timer();
      
      LogWrite ( "PBIT in progress" );
      
      for ( i=0 ; i<NUM_FLAGS_PBIT_FAIL  ; i++ )
      {
        SetCtrlAttribute ( p , PBIT[i].LedHnd , ATTR_DIMMED , 1 );
      }
      
      PrevPbitInProgress = CurrPbitInProgress;
    }
  }
  else
  {
    CurrPbitInProgress = 0;
    
    if ( CurrPbitInProgress != PrevPbitInProgress )
    {                                
      // PBIT completed ---> led not dimmed
      Pbit_TimeSecFlagEnd = Timer();
      
      sprintf  ( log_buffer , "PBIT data readiness time: %f seconds\n\n"
                            //"PBIT busy flag set after %f seconds\n\n"
                            //"PBIT busy for %f seconds\n\n"
                              "PBIT completed in %f seconds" ,
                                  (Pbit_TimeSecSa27DataReady-Pbit_TimeSecGuiStart ) ,
                                //(Pbit_TimeSecFlagStart    -Pbit_TimeSecGuiStart ) , 
                                //(Pbit_TimeSecFlagEnd      -Pbit_TimeSecFlagStart) , 
                                  (Pbit_TimeSecFlagEnd      -Pbit_TimeSecGuiStart ) ); 
      LogWrite ( log_buffer );

      for ( i=0 ; i<NUM_FLAGS_PBIT_FAIL  ; i++ )
      {
        SetCtrlAttribute ( p , PBIT[i].LedHnd , ATTR_DIMMED , 0 );
      }
      
      PrevPbitInProgress = CurrPbitInProgress;
    }
  }

  // TVAL 1,2,3,4
  for ( i=0 ; i<NUM_TEMP_TVAL ; i++ )
  {
    if ( tVal[i] != tValPrev[i] )
    {
      UpdateTemperatureValue ( (int)(tVal[i]) , &(TempTVAL[i]) );
    
      SetCtrlVal ( p , TempTVAL[i].NumHnd , TempTVAL[i].LastMeas );
    }
  }
  

  // TNTC 1,2
  for ( i=0 ; i<NUM_TEMP_TNTC ; i++ )
  {
    if ( tNtc[i] != tNtcPrev[i] )
    {
      UpdateTemperatureValue ( (int)(tNtc[i]) , &(TempTNTC[i]) );
    
      SetCtrlVal ( p , TempTNTC[i].NumHnd , TempTNTC[i].LastMeas );
    }
  }
    
    
  // if enabled, perform temperature log operations
  if ( GetLogTempStatus() == 1 )
  {
    LogTemperatures();
  }
}
    

/*********************************************************************************/
/* AnalyzeStatusWord: analyze status word and updates related GUI leds           */
/*********************************************************************************/
void AnalyzeStatusWord ( unsigned short CurrSwd )
{
  //----------------------------------------------------------------------------------------------------------
  // RT address | MsgErr | Instr | SrvReq | Reserved | BroadCmdRx | Busy | SubsysFlag | DynBusAcc | TermFlag |
  //      5     |    1   |   1   |    1   |     3    |      1     |   1  |      1     |     1     |     1    |
  //----------------------------------------------------------------------------------------------------------
  
    int i;
  
  if ( CurrSwd == 0x0000 )
  {
    SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_OK   );

      for ( i=0 ; i<NUM_FLAGS_SWD_DATA ; i++ )
      {
        UpdateFlagLed ( CurrSwd , &(StatusWord1553[i]) );
      }
  }
  else
  {
    SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL );

      for ( i=0 ; i<NUM_FLAGS_SWD_DATA ; i++ )
      {
        UpdateFlagLed ( 0xFFFF , &(StatusWord1553[i]) );
      }
  }
}

    
    //-------------------
    //   IF MANAGEMENT
    //-------------------


/*********************************************************************************/
/* IfMS1553Manager_Thread: IF_MIL_STD_1553 manager thread                        */
/*********************************************************************************/
static int CVICALLBACK IfMS1553Manager_Thread (void *functionData)
{
  int            init_res, res;
  int            NumResponseMsg, NumNoResponseMsg;
  unsigned short CurrStatus[32], PrevStatus[32], CurrBIT[32], PrevBIT[32], CurrSwd, PrevSwd;
  unsigned int   size_of_1553_data;
  int bcStatus;
  int i;

  // reset variables
  size_of_1553_data    = sizeof(CurrStatus);
  PrevNoRespPercentage = 1.0;
  CurrNoRespPercentage = 0.0;
  PrevPbitInProgress   = 0;
  CurrPbitInProgress   = 0;
  PrevSwd              = 1;
  CurrSwd              = 0;
  CurrLogTempTime      = 0.0;
  PrevLogTempTime      = -99999.0;
  memset ( CurrStatus , 0x00 , size_of_1553_data );
  memset ( PrevStatus , 0xFF , size_of_1553_data );
  memset ( CurrBIT    , 0x00 , size_of_1553_data );
  memset ( PrevBIT    , 0xFF , size_of_1553_data );

  for ( i=0 ; i < NUM_MESSAGES_BC1553 ; i++ )
    MS1553_UpdateStatusWord( i , 0 );

  IfMS1553Manager_Thread_Running = 1;

  LogWrite ( "IF_MIL_STD_1553 manager thread started" );

  // MIL-STD-1553 init operations
  
  // Note: Glob_RT_Address shall be set before calling this thread
  init_res = IfMS1553Manager_Init ( Glob_RT_Address );

  if ( init_res < 0 )
  {
    SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_FAIL );
    IfMS1553Manager_Close();
    LogWrite ( "IF_MIL_STD_1553 manager thread terminated" );
    IfMS1553Manager_Thread_Running = 0;
    IfMS1553Manager_Stop();
    return ( 0 );
  }
  else
  {
    SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_ON_OK   );
  }

  while ( IfMS1553Manager_Thread_Exit == 0 )
  {
    // Wait for the end of the current frame
    Wait_For_Interrupt_Px(handle, INFINITE);

    // Get the status register to determine the cause of this interrupt
    bcStatus = Get_BC_Status_Px(handle);
    Reset_BC_Status_Px(handle);

    if ((bcStatus & END_OF_FRAME) == END_OF_FRAME)
    {
      // interrupt due to end of frame: --> update data buffers for all RT to BC messages
      MS1553_UpdateData();

      // evaluate SAMU SA3 (status)
      MS1553_ReadData ( SAMU_CNRP_Status , CurrStatus );

      if ( memcmp ( CurrStatus , PrevStatus , size_of_1553_data ) != 0 )
      {
        // if something changed, update GUI according to received status
        AnalyzeSamuStatus ( CurrStatus , PrevStatus );

        // update PrevStatus
        memcpy ( PrevStatus , CurrStatus , size_of_1553_data );
      }

      if ( Glob_SA27_Enabled )
      {
        // evaluate SAMU SA27 (BIT)
        MS1553_ReadData ( BuiltInTest , CurrBIT );

        if ( memcmp ( CurrBIT , PrevBIT , size_of_1553_data ) != 0 )
        {
          // if something changed, update GUI according to received status
          AnalyzeSamuBit ( CurrBIT , PrevBIT );

          // update PrevBIT
          memcpy ( PrevBIT , CurrBIT , size_of_1553_data );
        }

        // check flag for computing the PBIT data readiness time
        if ( Pbit_TimeSecSa27DataReady_Flag == 1 )
        {
          unsigned short int sa27sw = MS1553_Get_SA27_StatusWord();

          // verify that the UUT replies on 1553 SA27 within 3 seconds
          if ( (sa27sw & 0x07FF) == 0x0000 )
          {
            Pbit_TimeSecSa27DataReady = Timer();

            Pbit_TimeSecSa27DataReady_Flag = 0;
          }
        }
      }

      // evaluate 1553 status word
      CurrSwd = MS1553_GetOverallStatusWord();

      if ( CurrSwd != PrevSwd )
      {
        AnalyzeStatusWord ( CurrSwd );

        PrevSwd = CurrSwd;
      }

      // manage data collected from Bus Monitor (log)
      MS1553_ManageBusMonitorData ( &NumResponseMsg , &NumNoResponseMsg );

      // evaluate 1553 communication quality
      // Evaluate1553Quality ( NumResponseMsg , NumNoResponseMsg );

      ProcessSystemEvents();
    }
  }

  // MIL-STD-1553 close operations
  IfMS1553Manager_Close();
 
  IfMS1553Manager_Thread_Running = 0;

  LogWrite ( "IF_MIL_STD_1553 manager thread terminated" );

  SetCtrlVal ( mainHandle , PANELHWATP_STRINGSTATUS , "" );

  SetIfLedStatus ( ID_IF_MIL_STD_1553 , IF_LED_OFF );

  return 0;
}


/********************************************************************************/
/* SetAllLeds: turn all leds off (0) / on (1)                                 */
/********************************************************************************/
void SetAllLeds ( int status )
{
  /*
  int i, p=mainHandle;
  
  for ( i=0 ; i<NUM_FLAGS_MENU_KEYS   ; i++ )   { SetCtrlVal ( p , MenuKey       [i].LedHnd , status ); }    // menu keys
  for ( i=0 ; i<NUM_FLAGS_FUN_KEYS    ; i++ )   { SetCtrlVal ( p , FunKey        [i].LedHnd , status ); }    // fun keys
  for ( i=0 ; i<NUM_FLAGS_PBIT_FAIL   ; i++ )   { SetCtrlVal ( p , PBIT          [i].LedHnd , status ); }    // PBIT
  for ( i=0 ; i<NUM_FLAGS_CBIT_FAIL   ; i++ )   { SetCtrlVal ( p , CBIT          [i].LedHnd , status ); }    // CBIT
  for ( i=0 ; i<NUM_FLAGS_BIT_STATUS  ; i++ )   { SetCtrlVal ( p , BitStatus     [i].LedHnd , status ); }    // BIT status
  for ( i=0 ; i<NUM_FLAGS_BIT_MODE_27 ; i++ )   { SetCtrlVal ( p , BitMode27     [i].LedHnd , status ); }    // BIT mode (SA27)
  for ( i=0 ; i<NUM_FLAGS_BITFAIL1    ; i++ )   { SetCtrlVal ( p , BitFail1      [i].LedHnd , status ); }    // BIT status
  for ( i=0 ; i<NUM_FLAGS_BITFAIL2    ; i++ )   { SetCtrlVal ( p , BitFail2      [i].LedHnd , status ); }    // BIT status
  for ( i=0 ; i<NUM_FLAGS_SWD_DATA    ; i++ )   { SetCtrlVal ( p , StatusWord1553[i].LedHnd , status ); }    // BIT status
  
  SetCtrlVal ( p , PANELHWATP_LED_HIGH_TEMP , status );    // High Temperature
  
  SetCtrlVal ( p , PANELHWATP_LED_TOGGLE    , status );    // Status Register
  SetCtrlVal ( p , PANELHWATP_LED_1553_TO   , status );
  */
}


/*********************************************************************************/
/* IfMS1553Manager_Start: start management of IF_MIL_STD_1553 interface          */
/*********************************************************************************/
int IfMS1553Manager_Start ( void )
{
  
  // only if not already started...
  if ( IfMS1553Manager_Thread_Running == 0 )
  {
    // turn all leds on
    SetAllLeds(1);


    // ...reset thread variables...
    IfMS1553Manager_Thread_Id   = 0;
    IfMS1553Manager_Thread_Exit = 0;

    
    // select checkbox
    //SetCtrlVal ( mainHandle , PANELHWATP_CHK_IFMIL1553 , 1 );

  
    // ...and start IF_ETHERNET manager thread
    CmtScheduleThreadPoolFunctionAdv ( DEFAULT_THREAD_POOL_HANDLE          , 
                                       IfMS1553Manager_Thread              ,
                                       NULL , THREAD_PRIORITY_IDLE         ,
                                       NULL , EVENT_TP_THREAD_FUNCTION_END ,
                                       NULL , CmtGetCurrentThreadID()      ,
                                       &IfMS1553Manager_Thread_Id          );
  }
  
  
  return 0;
  
}

/*********************************************************************************/
/* IfMS1553Manager_Stop: stop management of IF_MIL_STD_1553 interface            */
/*********************************************************************************/
int IfMS1553Manager_Stop ( void )
{
    
    IfMS1553Manager_Thread_Exit = 1;
    
    
    // wait until task is terminated
    while ( IfMS1553Manager_Thread_Running != 0 )
    {
      Delay(0.5);
    }


  // turn all leds off
  SetAllLeds(0);
  
  
  // deselect checkbox
  //SetCtrlVal ( mainHandle , PANELHWATP_CHK_IFMIL1553 , 0 );

  
  return 0;
  
}

