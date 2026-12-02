/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  PNL_MAIN                         1       /* callback function: PanelCallback */
#define  PNL_MAIN_RELOADTESTFILE          2       /* control type: command, callback function: TestReloadCallback */
#define  PNL_MAIN_LOADTESTFILE            3       /* control type: command, callback function: TestLoadCallback */
#define  PNL_MAIN_TEST_START              4       /* control type: command, callback function: TestStartCallback */
#define  PNL_MAIN_TEXTBOX                 5       /* control type: textBox, callback function: TextBoxCallback */
#define  PNL_MAIN_STRINGSTATUS            6       /* control type: string, callback function: (none) */
#define  PNL_MAIN_CHECKBOX_ENABLE_ALL     7       /* control type: radioButton, callback function: EnableAllCheckBox */
#define  PNL_MAIN_PROGRESS_BAR            8       /* control type: scale, callback function: (none) */
#define  PNL_MAIN_DECORATION              9       /* control type: deco, callback function: (none) */
	 

#define  PNL_MAIN_CHK_MIL_STD_1553        1000       /* control type: radioButton, callback function: IfManagerCallback */
#define  PNL_MAIN_LED_RS_COM              1001       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_ARINC_429           1002       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_MIL_STD_1553        1003       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_ETHERNET            1004       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH32           1005       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH31           1006       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH30           1007       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH29           1008       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH28           1009       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH27           1010       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH26           1011       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH25           1012       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH24           1013       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH23           1014       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH32           1015       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH31           1016       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH30           1017       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH29           1018       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH28           1019       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH22           1020       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH27           1021       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH21           1022       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH26           1023       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH20           1024       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH25           1025       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH19           1026       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH18           1027       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH17           1028       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH16           1029       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH15           1030       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH24           1031       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH23           1032       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH22           1033       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH21           1034       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH20           1035       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH14           1036       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH19           1037       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH13           1038       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH18           1039       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH12           1040       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH17           1041       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH11           1042       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH10           1043       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH09           1044       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH08           1045       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH07           1046       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH16           1047       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH15           1048       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH14           1049       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH13           1050       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH12           1051       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH06           1052       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH11           1053       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH05           1054       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH10           1055       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH04           1056       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_LED_A429_CH09           1057       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_A429_CH03           1058       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH02           1059       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_A429_CH01           1060       /* control type: radioButton, callback function: A429ChkCallback */
#define  PNL_MAIN_CHK_ARINC_429           1061       /* control type: radioButton, callback function: IfManagerCallback */
#define  PNL_MAIN_LED_A429_CH08           1062       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH07           1063       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH06           1064       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH05           1065       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH04           1066       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH03           1067       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH02           1068       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_DIO_BOARD1          1069       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_A429_CH01           1070       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_LED_DIO_BOARD0          1071       /* control type: LED, callback function: (none) */
#define  PNL_MAIN_CHK_DISCRETE_IO         1072       /* control type: radioButton, callback function: IfManagerCallback */
#define  PNL_MAIN_DECORATION_9            1073       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_DECORATION_3            1074       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_TABLE_RSCOM             1075       /* control type: table, callback function: (none) */
#define  PNL_MAIN_DECORATION_2            1076       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_CHK_RS_COM              1077       /* control type: radioButton, callback function: IfManagerCallback */
#define  PNL_MAIN_LB_TX_LLT               1078       /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_DE_TX_LLT               1079       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_DE_RX_LLT               1080       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_TEXT_TX_LLT             1081       /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_TEXT_RX_LLT             1082       /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_LB_RX_LLT               1083       /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_DECORATION_5            1084       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_MIL_1553_MODE           1085       /* control type: binary, callback function: (none) */
#define  PNL_MAIN_DECORATION_6            1086       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_GUI_CHKBOX              1087       /* control type: radioButton, callback function: (none) */
#define PNL_MAIN_CHK_ETHERNET 1539	 
	 
// SAMU 
	 
#define PANELHWATP_LED_SPR1   1500
#define PANELHWATP_LED_SPR2   1501
#define PANELHWATP_LED_NAV    1502
#define PANELHWATP_LED_COM    1503
#define PANELHWATP_LED_CLR    1504
#define PANELHWATP_LED_PNT    1505
#define PANELHWATP_LED_N09    1506
#define PANELHWATP_LED_N08    1507
#define PANELHWATP_LED_N07    1508
#define PANELHWATP_LED_N06    1509
#define PANELHWATP_LED_N05    1510
#define PANELHWATP_LED_N04    1511
#define PANELHWATP_LED_N03    1512
#define PANELHWATP_LED_N02    1513
#define PANELHWATP_LED_N01    1514
#define PANELHWATP_LED_N00    1515

#define PANELHWATP_LED_IDENT  1516
#define PANELHWATP_LED_UP     1517
#define PANELHWATP_LED_DOWN   1518
#define PANELHWATP_LED_PLUS   1519
#define PANELHWATP_LED_MINUS  1520
#define PANELHWATP_LED_R4     1521
#define PANELHWATP_LED_R3     1522
#define PANELHWATP_LED_R2     1523
#define PANELHWATP_LED_R1     1524
#define PANELHWATP_LED_L4     1525
#define PANELHWATP_LED_L3     1526
#define PANELHWATP_LED_L2     1527
#define PANELHWATP_LED_L1     1528
#define PNL_MAIN_CHK_ETHERNET 1539	 
	 
#define PANELHWATP_STRINGSTATUS 1529




     /* Control Arrays: */

          /* (no control arrays in the resource file) */


     /* Menu Bars, Menus, and Menu Items: */

#define  MENU                             1
#define  MENU_FILE                        2
#define  MENU_FILE_QUIT                   3       /* callback function: MenuQuitCallback */
#define  MENU_SHMEM                       4
#define  MENU_SHMEM_SIG_LOAD              5       /* callback function: LoadSignalsCallback */
#define  MENU_SHMEM_SIG_RELOAD            6       /* callback function: ReloadSignalsCallback */
#define  MENU_SHMEM_SHMEMRESET            7       /* callback function: Shmem_Reset */
#define  MENU_INTERFACE                   8
#define  MENU_INTERFACE_LOAD_IF           9       /* callback function: LoadInterfaceXMLCallback */


     /* Callback Prototypes: */

int  CVICALLBACK EnableAllCheckBox(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK LoadInterfaceXMLCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK LoadSignalsCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MenuQuitCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK PanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK ReloadSignalsCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK Shmem_Reset(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK TestLoadCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TestReloadCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TestStartCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TextBoxCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif