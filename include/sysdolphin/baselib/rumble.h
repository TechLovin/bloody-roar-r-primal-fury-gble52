#ifndef SYSDOLPHIN_BASELIB_RUMBLE_H
#define SYSDOLPHIN_BASELIB_RUMBLE_H

#include "common.h"

void HSD_PadRumbleRemove(u8 arg0);
void HSD_PadRumbleRemoveAll(void);
s32 HSD_PadRumbleAdd(u8 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
void rumbleSetMax(s16 arg0);
void HSD_PadRumbleInterpret(void);
void HSD_PadRumbleInit(u16 arg0, s32 arg1);

#endif
