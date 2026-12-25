#ifndef AUTO_TEXT_8006BEF8_H
#define AUTO_TEXT_8006BEF8_H

#include "common.h"

s32 unlockRun(s32 unused0);
void *scrCreateFrom(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *scrCreateFromFirst(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
void *scrCreateFirst(s32 arg0, s32 arg1, s32 arg2);
void scrDebugPrint(void *arg0, s32 arg1);
void fn_8006CB4C(); /* no parameter list: callers pass different arguments */
void fn_8006CB50(); /* no parameter list: callers pass different arguments */
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
s32 scrSendMessage(u8 *arg0, s32 a1, u32 *arg2);

#endif
