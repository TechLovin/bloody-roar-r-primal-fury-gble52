#ifndef AUTO_TEXT_80087A28_H
#define AUTO_TEXT_80087A28_H

#include "common.h"
#include "auto/text_8006BEF8.h"

void drawTestCreate(void);
s32 drawTestTask(s32 *arg0, u32 arg1);

 /* 0x14C */

s32 sndTestCreate(); /* no parameter list: callers pass different arguments */
s32 sndTestTask(s32 *arg0, u32 arg1);
s32 messageTestCreate(s32 arg0);
s32 messageTestUnlockTask(s32 *arg0, u32 arg1);
s32 messageTestCardTask(s32 *arg0, u32 arg1);

#endif
