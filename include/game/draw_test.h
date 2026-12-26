#ifndef GAME_DRAW_TEST_H
#define GAME_DRAW_TEST_H

#include "common.h"
#include "game/script.h"

void drawTestCreate(void);
s32 drawTestTask(s32 *task, u32 msg);

 /* 0x14C */

s32 sndTestCreate(s32 unused);
s32 sndTestTask(s32 *task, u32 msg);
s32 messageTestCreate(s32 kind);
s32 messageTestUnlockTask(s32 *task, u32 msg);
s32 messageTestCardTask(s32 *task, u32 msg);

#endif
