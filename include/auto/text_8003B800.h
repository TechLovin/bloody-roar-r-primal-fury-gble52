#ifndef AUTO_TEXT_8003B800_H
#define AUTO_TEXT_8003B800_H

#include "common.h"

void playerLose(s32 arg0, s32 arg1);
void playerLeave(void *arg0, s32 arg1);
void playerDraw(void *arg0, int arg1);
void chrInitWork(s32 *p, s16 *q, s32 arg2, s32 unused3);
void *chrCreateForPlayer(s16 *arg0, s32 arg1);
void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void chrInitRound(u8 *p, s32 arg1);
void chrUpdateInput(); /* no parameter list: callers pass different arguments */
void chrUpdateAction(); /* no parameter list: callers pass different arguments */
void chrUpdateMotion(); /* no parameter list: callers pass different arguments */
void chrUpdateModel(void *p, s32 arg1);
void chrUpdateContact(); /* no parameter list: callers pass different arguments */
void fn_8003D618(); /* no parameter list: callers pass different arguments */

#endif
