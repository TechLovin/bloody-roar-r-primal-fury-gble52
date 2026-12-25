#ifndef SYSDOLPHIN_BASELIB_GOBJOBJECT_H
#define SYSDOLPHIN_BASELIB_GOBJOBJECT_H

#include "common.h"

extern u32 *gobjRemoveFuncs;

void gobjSetObj(u8 *arg0, u8 arg1, s32 arg2);
void gobjFreeObj(u8 *arg0);

#endif
