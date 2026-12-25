#ifndef AUTO_TEXT_800CA500_H
#define AUTO_TEXT_800CA500_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

typedef struct FxScript {
    s32 regs[16];
    u32 *loopStart;
    s32 loopCount;
    s32 repeat;
    u8 pad4C[4];
    u32 *pc;
    u8 pad54[4];
    s32 cmp;
    s32 value;
    s32 wait;
    u32 *handler;
} FxScript;
typedef struct FxLink { u8 pad00[0x2C]; HSD_GObj *gobj; } FxLink;
typedef struct FxModel { s32 flags; FxLink *link; s32 tree; s32 unkC; } FxModel;
typedef struct FxList { s32 unk0; struct FxList *next; struct FxList *prev; } FxList;
typedef struct FxOwner {
    s32 flags;
    s32 state;
    s32 target;
    s32 targetNo;
    FxScript *scripts[8];
    s32 scriptCount;
    FxModel *models[8];
    s32 modelCount;
    FxList list58;
    FxList list64;
} FxOwner;

u8 *fxCreateModels(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
u8 *fxCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fxSetModel(FxOwner *obj, s32 arg1, u32 arg2);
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
