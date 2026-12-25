#ifndef AUTO_TEXT_8003B800_H
#define AUTO_TEXT_8003B800_H

#include "common.h"

typedef struct Player8003B800 { u16 flags; s16 f2; s16 index; s16 state; s32 f8; s32 color; s32 f10; s32 playTime; s32 stateTime; u8 pad1C[0x154]; } Player8003B800;

void playerLose(s32 arg0, s32 arg1);
void playerLeave(void *arg0, s32 arg1);
void playerDraw(void *arg0, int arg1);
void playerUpdate(Player8003B800 *p);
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
