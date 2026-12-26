#ifndef AUTO_TEXT_800393D8_H
#define AUTO_TEXT_800393D8_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void moveInit(Chr *chr, s32 unused1);
void moveApply(Chr *chr, s32 unused1);
void moveStoreDelta(); /* no parameter list: callers pass different arguments */
void moveUpdatePos(Chr *chr, s32 unused1);
s32 moveAngleToDir(Chr *chr, s32 angle);
s32 moveDirToAngle(Chr *chr, s32 dir);
void moveUpdateTarget(Chr *self, int unused);
void moveUpdateTurn(Chr *arg0, s32 unused1);
void moveUpdateJump(); /* no parameter list: callers pass different arguments */
void moveCheckLanding(Chr *chr, s32 unused1);
void moveUpdateSpeed(Chr *chr, s32 unused1);
void moveSnapToEnemy(); /* no parameter list: one caller passes an extra argument */
void movePrintPos(Chr *chr, s32 unused);
void movePrintSpeed(Chr *arg0, s32 unused);
void movePrintMtx(Chr *chr, s32 unused);

#endif
