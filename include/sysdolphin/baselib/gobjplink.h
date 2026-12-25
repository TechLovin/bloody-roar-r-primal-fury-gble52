#ifndef SYSDOLPHIN_BASELIB_GOBJPLINK_H
#define SYSDOLPHIN_BASELIB_GOBJPLINK_H

#include "common.h"

extern char gobjAllocData[44];

s32 GObj_Create(s32 arg0, s32 arg1, s32 arg2);
void gobjCreateFirst(s32 arg0, s32 arg1, s32 arg2);
void gobjCreateAfter(s32 arg0, void *arg1);
void gobjCreateBefore(s32 arg0, void *arg1);

#endif
