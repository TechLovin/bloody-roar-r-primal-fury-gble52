#ifndef SYSDOLPHIN_BASELIB_CONTROLLER_H
#define SYSDOLPHIN_BASELIB_CONTROLLER_H

#include "common.h"

extern u8 HSD_PadLibData[0x34];

u8 HSD_PadGetRawQueueCount(void);
void HSD_PadRenewRawStatus(); /* no parameter list: callers pass different arguments */
void HSD_PadFlushQueue(s32 arg0);
void HSD_PadRenewMasterStatus(void);
void HSD_PadRenewCopyStatus(void);
void HSD_PadInit(u8 arg0, s32 arg1, u16 arg2, s32 arg3);

#endif
