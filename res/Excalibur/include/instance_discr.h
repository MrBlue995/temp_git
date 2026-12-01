#ifndef __DISCR_INSTANCE_H
#define __DISCR_INSTANCE_H

typedef struct
{
	BOOL		allocated; 
	int		card_addr;
	char		devname[20];	/*for visa and rt*/
	unsigned int	instr;		/*for vme */
	void 		*card_address;	/*for vme */
	int		module;
	int		originalModuleNumber;
	int		intnum;
	unsigned int	discreteDesig; 
	unsigned short int	maxDiscretes;
	unsigned short int	discreteMidChannelNumber;
	BOOL	isUNet;							// flag to indicate that the device is a UNet device
	BOOL	isDebounceSupported;			// flag to indicate that the device supports debounce
	BOOL	isExternalTrigSupported;		// flag to indicate that the device supports external trigger
	BOOL	isTimetagSupported;				// flag to indicate that the device supports timetags

	// shadow of output discrete registers - for reading; read of actual IO registers reads their current value rather than what the user wrote
	unsigned short int 	outputShadowReg[2];

	t_exc_discr_reg	*exc_dioreg; 
} t_INSTANCE_DISCR;

#endif


