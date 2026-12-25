#ifndef AUTO_TEXT_800393D8_H
#define AUTO_TEXT_800393D8_H

#include "common.h"

void moveInit(u8 *arg0, s32 unused1);
void moveApply(s32 arg0, s32 unused1);
void moveStoreDelta(); /* no parameter list: callers pass different arguments */
void moveUpdatePos(char *arg0, s32 arg1);
s32 moveAngleToDir(void *arg0, s32 arg1);
s32 moveDirToAngle(void *arg0, s32 arg1);
void moveUpdateTarget(void *self, int unused);
void moveUpdateTurn(void *arg0, s32 arg1);
void moveUpdateJump(); /* no parameter list: callers pass different arguments */
void moveCheckLanding(u8 *arg0, s32 arg1);
void moveUpdateSpeed(void *arg0, s32 unused1);
void movePrintPos(void *arg0, s32 unused);
void movePrintSpeed(void *arg0, s32 unused);
void movePrintMtx(u8 *arg0, s32 unused);
void inputResetConfig(s32 arg0);
u16 inputMapButtons(void *p, s32 arg1);
void inputClear(void *arg0);

#endif
