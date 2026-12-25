#ifndef AUTO_TEXT_800885B4_H
#define AUTO_TEXT_800885B4_H

#include "common.h"

s32 sndTestCreate(); /* no parameter list: callers pass different arguments */
s32 sndTestTask(s32 *arg0, u32 arg1);
s32 messageTestCreate(s32 arg0);
s32 messageTestUnlockTask(s32 *arg0, u32 arg1);
s32 messageTestCardTask(s32 *arg0, u32 arg1);
s32 *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 obj2dTask(s32 *arg0, u32 arg1);
void obj2dDraw(void *p);

#endif
