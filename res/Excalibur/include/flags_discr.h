#ifndef __FLAGS_DISCR_H
#define __FLAGS_DISCR_H

        /* Init_Module_DISCR */
#define SIMULATE        0xFFFF
#ifndef MAX_REGISTRY_DEVICES
	#define MAX_REGISTRY_DEVICES    16
#endif

#ifndef EXC_4000PCI
	#define EXC_4000PCI	MAX_REGISTRY_DEVICES+9
#endif

#define ENABLE	1
#define DISABLE	0

/* Configure_Discrete_DISCR */
#define	CONFIG_DESIG_IN		0	
#define CONFIG_DESIG_OUT	1
#define CONFIG_THRESH_TTL	0
#define CONFIG_THRESH_AV	2
#define CONFIG_DEBOUNCE_ENABLE	4
#define CONFIG_DEBOUNCE_DISABLE	0

/* Discrete_Designation_DISCR */
#define INDISCRETE		0
#define OUTDISCRETE		1

/* Read_Register_Discretes_DISCR
   Read_FIFO_Discretes_DISCR
   Write_Register_Discretes_DISCR
   Read_Pending_Register_DISCR
   Reset_Pending_DISCR 
*/
#define DISCR0_BIT		0x1
#define DISCR1_BIT		0x2
#define DISCR2_BIT		0x4
#define DISCR3_BIT		0x8
#define DISCR4_BIT		0x10
#define DISCR5_BIT		0x20
#define DISCR6_BIT		0x40
#define DISCR7_BIT		0x80
#define DISCR8_BIT		0x100
#define DISCR9_BIT		0x200
#define DISCR10_BIT		0x400
#define DISCR11_BIT		0x800
#define DISCR12_BIT		0x1000
#define DISCR13_BIT		0x2000
#define DISCR14_BIT		0x4000
#define DISCR15_BIT		0x8000
#define DISCR16_BIT		0x10000
#define DISCR17_BIT		0x20000
#define DISCR18_BIT		0x40000
#define DISCR19_BIT		0x80000
#define DISCR20_BIT		0x100000
#define DISCR21_BIT		0x200000
#define DISCR22_BIT		0x400000
#define DISCR23_BIT		0x800000

#define ALL_DISCR_BITS		0x0FFFFF
#define DISCRFIFO_COUNT_BIT_20_CHANNELS	0x100000
#define DISCRFIFO_COUNT_BIT_24_CHANNELS	0x1000000
//#define	ALL_PENDING_BITS	0x1FFFFFF

/* Set_Discrete_Trigger_DISCR */
#define TRIG_RISING		1
#define TRIG_FALLING		2
#define TRIG_CHANGE		3
#define TRIG_OFF		0

/* Set_Trigger_Destination_DISCR */
#define DEST_INTERRUPT		1
#define DEST_EXT_TRIG		2 
#define DEST_NONE		0
// destination of 3 is both interrupt & external i.e. (DEST_EXT_TRIG | DEST_INTERRUPT)

/* Get_FIFO_Status_DISCR */
#define STATUS_FIFO_NORMAL		0
#define STATUS_FIFO_NEARLY_EMPTY	1
#define STATUS_FIFO_EMPTY		2	
#define STATUS_FIFO_NEARLY_FULL		4
#define STATUS_FIFO_FULL		8

#endif


