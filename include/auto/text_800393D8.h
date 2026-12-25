#ifndef AUTO_TEXT_800393D8_H
#define AUTO_TEXT_800393D8_H

#include "common.h"
#include "auto/text_8003B800.h"

typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;

void moveInit(Chr *arg0, s32 unused1);
void moveApply(Chr *arg0, s32 unused1);
void moveStoreDelta(); /* no parameter list: callers pass different arguments */
void moveUpdatePos(Chr *arg0, s32 arg1);
s32 moveAngleToDir(Chr *arg0, s32 arg1);
s32 moveDirToAngle(Chr *arg0, s32 arg1);
void moveUpdateTarget(Chr *self, int unused);
void moveUpdateTurn(Chr *arg0, s32 arg1);
void moveUpdateJump(); /* no parameter list: callers pass different arguments */
void moveCheckLanding(Chr *arg0, s32 arg1);
void moveUpdateSpeed(Chr *arg0, s32 unused1);
void moveSnapToEnemy(Chr *arg0);
void movePrintPos(Chr *arg0, s32 unused);
void movePrintSpeed(Chr *arg0, s32 unused);
void movePrintMtx(Chr *arg0, s32 unused);
void inputResetConfig(s32 arg0);
u16 inputMapButtons(void *p, s32 arg1);
void inputClear(Chr *arg0);

#endif
