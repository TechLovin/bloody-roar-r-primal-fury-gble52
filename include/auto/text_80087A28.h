#ifndef AUTO_TEXT_80087A28_H
#define AUTO_TEXT_80087A28_H

#include "common.h"
#include "auto/text_8006BEF8.h"

void drawTestCreate(void);
s32 drawTestTask(s32 *task, u32 msg);

 /* 0x14C */

s32 sndTestCreate(s32 unused);
s32 sndTestTask(s32 *task, u32 msg);
s32 messageTestCreate(s32 kind);
s32 messageTestUnlockTask(s32 *task, u32 msg);
s32 messageTestCardTask(s32 *task, u32 msg);

#endif
