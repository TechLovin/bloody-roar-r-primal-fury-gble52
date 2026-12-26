#ifndef AUTO_TEXT_800393D8_H
#define AUTO_TEXT_800393D8_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void moveInit(Chr *chr, s32 unused1);
void moveApply(Chr *chr, s32 unused1);
void moveStoreDelta(Chr *chr, s32 unused1);
void moveUpdatePos(Chr *chr, s32 unused1);
s32 moveAngleToDir(Chr *chr, s32 angle);
s32 moveDirToAngle(Chr *chr, s32 dir);
void moveUpdateTarget(Chr *self, int unused);
void moveUpdateTurn(Chr *arg0, s32 unused1);
void moveUpdateJump(Chr *chr, s32 unused1);
void moveCheckLanding(Chr *chr, s32 unused1);
void moveUpdateSpeed(Chr *chr, s32 unused1);
void moveSnapToEnemy(Chr *chr, s32 unused1);
void movePrintPos(Chr *chr, s32 unused);
void movePrintSpeed(Chr *arg0, s32 unused);
void movePrintMtx(Chr *chr, s32 unused);

#endif
