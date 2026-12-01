/******************************************************************************

           Copyright (c) AIM GmbH 2001, 79111 Freiburg, Germany.

            All rights reserved.  No part of this software may
            be published, distributed, translated or otherwise
            reproduced by any means or for any purpose without
            the prior written consent of AIM GmbH, Freiburg.

-------------------------------------------------------------------------------
    Description:

    -
******************************************************************************/
#ifndef API_1553_H
#define API_1553_H

#include "Ai_cdef.h"
#include "Ai1553Com.h"
#include "Ai1553i_def.h"
#include "Ai1553i_fnc.h"

#ifdef _AIM_VME
#include "AiVmeGeneric.h"
#endif

#ifdef _NI_i386_        /* LabWindows CVI */
  #if !defined(_VXI_PP_WIN32)
    #include "Api1553Cvi.h"
  #endif
#endif

#endif
/* end: 1553_def.h */
