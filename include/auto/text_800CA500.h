#ifndef AUTO_TEXT_800CA500_H
#define AUTO_TEXT_800CA500_H

#include "common.h"

u8 *fxCreateModels(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *fxCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void fxRunAnims(void *arg0);
s32 fxTask(u8 *arg0, u32 arg1);
u32 *fxGetTwoOperands(void *arg0, u32 ***o1, u32 **o2, u32 *p);
u32 *fxOpDebug(void *a, void *ctx, u32 *p);
u32 *fxOpInt(void *unused, u8 *a1, u32 *p);
u32 *fxOpShort(void *unused, u8 *a1, u32 *p);
u32 *fxOpChar(void *a0, u8 *a1, u32 *p);
u32 *fxOpFloat(void *unused, s32 *ctx, u32 *ip);
u32 *fxOpPointer(void *unused, void *ctx, u32 *p);
u32 *fxOpVec(void *unused, void *ctx, u32 *p);
u32 *fxOpMtx(void *unused, void *ctx, u32 *p);
u32 *fxOpPartAxis(u8 *arg0, u8 *arg1, u32 *arg2);
u32 *fxOpParticle(u8 *arg0, u8 *ctx, u32 *p);
u32 *fxOpHit(u8 *arg0, u8 *arg1, u32 *arg2);
void fxStart(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5);

#endif
