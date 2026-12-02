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

#define  PNL_EQP                          1       /* callback function: PanelEquipmentCallback */
#define  PNL_EQP_RING                     2       /* control type: ring, callback function: SelectEquipment */
#define  PNL_EQP_LOADDRIVER               3       /* control type: command, callback function: LoadEquipment */

#define  PNL_MAIN                         2       /* callback function: PanelCallback */
#define  PNL_MAIN_LOADTESTFILE            2       /* control type: command, callback function: TestLoadCallback */
#define  PNL_MAIN_TEST_START              3       /* control type: command, callback function: TestStartCallback */
#define  PNL_MAIN_TEXTBOX                 4       /* control type: textBox, callback function: TextBoxCallback */
#define  PNL_MAIN_TEXTBOX_2               5       /* control type: textBox, callback function: TextBoxCallback */
#define  PNL_MAIN_STRINGSTATUS            6       /* control type: string, callback function: (none) */
#define  PNL_MAIN_CHECKBOX_ENABLE_ALL     7       /* control type: radioButton, callback function: EnableAllCheckBox */
#define  PNL_MAIN_PROGRESS_BAR            8       /* control type: scale, callback function: (none) */
#define  PNL_MAIN_DECORATION_3            9       /* control type: deco, callback function: (none) */
#define  PNL_MAIN_DECORATION_4            10      /* control type: deco, callback function: (none) */
#define  PNL_MAIN_DECORATION              11      /* control type: deco, callback function: (none) */
#define  PNL_MAIN_1553STATUS              12      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_BROADCAST_CMD           13      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_SERVICE_REQUEST         14      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_INSTRUMENTATION_BIT     15      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_MSG_ERROR               16      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_TERMINAL_FLAG           17      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_DYNAMIC_BUS_CTRL        18      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_SUBSYSTEM_FLAG          19      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_BUSY                    20      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_RT_ADDRESS              21      /* control type: textMsg, callback function: (none) */
#define  PNL_MAIN_BINARYSWITCH_ARINC429   22      /* control type: binary, callback function: ArincSwitchCallback */
#define  PNL_MAIN_BINARYSWITCH_RS         23      /* control type: binary, callback function: RsSwitchCallback */
#define  PNL_MAIN_BINARYSWITCH_ETHERNET   24      /* control type: binary, callback function: EthernetSwitchCallback */
#define  PNL_MAIN_BINARYSWITCH_MS1553     25      /* control type: binary, callback function: Ms1553SwitchCallback */


     /* Control Arrays: */

#define  CTRLARRAY                        1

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
#define  MENU_MENUGUI                     10
#define  MENU_MENUGUI_LOADGUIXML          11      /* callback function: LoadGUIXMLCallback */
#define  MENU_MENUGUI_SAFILTER            12
#define  MENU_MENUGUI_SAFILTER_SUBMENU    13
#define  MENU_MENUGUI_SAFILTER_SA1        14      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA2        15      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA3        16      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA4        17      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA5        18      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA6        19      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA7        20      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA8        21      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA9        22      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA10       23      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA11       24      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA12       25      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA13       26      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA14       27      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA15       28      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA16       29      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA17       30      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA18       31      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA20       32      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA21       33      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA22       34      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA23       35      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA24       36      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA25       37      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA26       38      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA27       39      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA28       40      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA29       41      /* callback function: MenuCallback */
#define  MENU_MENUGUI_SAFILTER_SA30       42      /* callback function: MenuCallback */


     /* Callback Prototypes: */

int  CVICALLBACK ArincSwitchCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK EnableAllCheckBox(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK EthernetSwitchCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK LoadEquipment(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK LoadGUIXMLCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK LoadInterfaceXMLCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK LoadSignalsCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MenuCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MenuQuitCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK Ms1553SwitchCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK PanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK PanelEquipmentCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK ReloadSignalsCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK RsSwitchCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SelectEquipment(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK Shmem_Reset(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK TestLoadCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TestStartCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TextBoxCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif