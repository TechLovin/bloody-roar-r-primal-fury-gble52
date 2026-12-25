#ifndef SYSDOLPHIN_BASELIB_GOBJOBJECT_H
#define SYSDOLPHIN_BASELIB_GOBJOBJECT_H

#include "common.h"
#include "sysdolphin/baselib/gobjplink.h"

extern u32 *gobjRemoveFuncs;

N163 *gobjFindInLink(u16 id, u8 idx);
N163 *gobjFind(u16 id);
void gobjSetObj(u8 *arg0, u8 arg1, s32 arg2);
void gobjFreeObj(u8 *arg0);

#endif
