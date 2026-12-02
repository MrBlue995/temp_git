#ifndef _DISCR_INCL_H
#define _DISCR_INCL_H

/*
This file is include file for the DISCR dll code, not for applications.
In application programs use proto_dio instead of including each header file separately.
*/

#ifdef _WIN32
#include <windows.h>
#else
#include "exclinuxdef.h"
#endif

#include "excdef.h"
#ifndef VMEVXI
#include "deviceio.h"
#endif
#include "proto_discr.h"
#include "discrflags.h"
#include "reg_discr.h"
#include "instance_discr.h"


#endif


