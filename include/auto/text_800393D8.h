#ifndef AUTO_TEXT_800393D8_H
#define AUTO_TEXT_800393D8_H

#include "common.h"

typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *model; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *enemy; char pad3C[0xCC]; F3A254Obj *model; char pad10C[0x28]; s32 effectFlags;
} F3A254;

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
void moveSnapToEnemy(F3A254 *arg0);
void movePrintPos(void *arg0, s32 unused);
void movePrintSpeed(void *arg0, s32 unused);
void movePrintMtx(u8 *arg0, s32 unused);
void inputResetConfig(s32 arg0);
u16 inputMapButtons(void *p, s32 arg1);
void inputClear(void *arg0);

#endif
