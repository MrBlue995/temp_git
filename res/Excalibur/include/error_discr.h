#ifndef __DISCR_ERROR_H
#define __DISCR_ERROR_H


/* *****************************************************************
   NOTE: Whenever you add a new error, it must be added in the
         following places:
         (a) in the Print_Error routine in the file ERROR.C 
        
   ***************************************************************** */



/* Error codes: */
#define einval		-2  /* illegal value used as input */
#define sim_no_mem	-5  /* Init failed in Simulate mode due to Malloc call failure */
#define eboardnotalloc      -24 /* (***COPIED FROM PX***) attempt to switch to board which was not allocated in init_card */
#define enoid		-25 /* Init could not find a card at given device number */
#define etimeoutreset	-26
#define ewrngmodule	-27
#define enomodule	-28
#define ebadhandle	-33
#define eboardtoomany	-36        /* too many boards initialized */
#define enotsupported	-37		//function not supported in this hw rev

#define ebaddisnum	-500
#define estarted	-501
#define edisFIFOempty	-502
#define edesig		-503
#define estopped	-504

#endif


