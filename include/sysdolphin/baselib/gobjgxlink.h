#ifndef SYSDOLPHIN_BASELIB_GOBJGXLINK_H
#define SYSDOLPHIN_BASELIB_GOBJGXLINK_H

#include "common.h"

void GObj_GXReorder(void *arg0, s32 arg1);
void gobjMoveGXLinkAfter(u8 *arg0, u8 *arg1);
void gobjMoveGXLinkMaxAfter(u8 *arg0, u8 *arg1);
void gobjMoveGXLinkMaxBefore(u8 *arg0, u8 *arg1);

#endif
