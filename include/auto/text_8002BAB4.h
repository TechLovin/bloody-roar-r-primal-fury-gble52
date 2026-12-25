#ifndef AUTO_TEXT_8002BAB4_H
#define AUTO_TEXT_8002BAB4_H

#include "common.h"

void *hudCreate(s32 arg0, s32 arg1);
s32 hudTask(s32 *arg0, u32 arg1);
void hudUpdateLife(void *arg);
void hudUpdateBeast(void *arg);
void hudUpdateCombo(void *arg0);
void keyLogUpdate(u8 *arg0);
void keyLogPush(s32 *a, s32 v);
void keyLogDraw(u32 *arg0);
void attackLogUpdate(void *arg0);
void attackLogPush(s32 *a, s32 arg1);
void attackLogDraw(void *arg0);
void trainingInfoDraw(u8 *arg0);

#endif
