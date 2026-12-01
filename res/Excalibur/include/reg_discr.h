#ifndef __REGISTER_H
#define __REGISTER_H

typedef struct /* structure for exc discretes */
{
	WORD start;		/* 00-01h */
	WORD ioValue[2];	/* 02-05h */
	WORD nextFifoDataVal;	/* 06-07h */
	WORD nextFifoDataType;	/* 08-09h */
	WORD fifoUsage;		/* 0a-0bh */ 
	WORD fifoStatus;	/* 0c-0dh bit 0:nearlyE 1:E 2:nearlyF 3:F  */
	WORD reset;		/* 0e-0fh */
	WORD pending[2];	/* 10-13h */
	WORD resetPending[2];	/* 14-17h */
	WORD intOnFifo;		/* 18-19h */
	WORD intCountVal;	/* 1a-1bh */
	WORD hwrev;		/* 1c-1dh */
	WORD reserved2;		/* 1e-1fh */
	WORD trigEnable[2];	/* 20-23h */  /* was mask */
	WORD trigOnRiseOrFall[2]; /* 24-27h */ /* was value */
	WORD trigOnChange[2];	/* 28-2bh */
	WORD trigDest;		/* 2c-2dh */
	WORD reserved3;		/* 2e-2fh */
	WORD config[5];		/* 30-39h */
	WORD ttaglo;		/* 3a-3bh */
	WORD ttaghi;		/* 3c-3dh */
	WORD unetFeatures;	/* 3e-3fh */
	WORD intCounter;	/* 40-41h */

}t_exc_discr_reg;


#endif


