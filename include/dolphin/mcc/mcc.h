#ifndef DOLPHIN_MCC_MCC_H
#define DOLPHIN_MCC_MCC_H

#include <dolphin/types.h>

s32 MCCInit(u32 arg0, u8 arg1, void (*arg2)(s32));
void MCCExit(void);
s32 MCCEnumDevices(u32 arg0);
u8 MCCGetLastError(void);

#endif
