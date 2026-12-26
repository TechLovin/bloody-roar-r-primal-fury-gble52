#ifndef AUTO_TEXT_800CA500_H
#define AUTO_TEXT_800CA500_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80007778.h"
#include "auto/text_80010120.h"
#include "auto/text_8003CC08.h"

/* A thread of an effect. An operand below 0x1C is the word of that number in here, so a script reaches all fields. */
typedef struct FxScript {
    /* 0x00 */ s32 regs[16];
    /* 0x40 */ u32 *loopStart;
    /* 0x44 */ s32 loopCount;
    /* 0x48 */ s32 repeat;
    /* 0x4C */ u32 *msgPc; /* where it goes on when the message msg comes */
    /* 0x50 */ u32 *pc;
    /* 0x54 */ struct FxOwner *owner;
    /* 0x58 */ s32 cmp;
    /* 0x5C */ s32 value;
    /* 0x60 */ s32 wait; /* frames */
    /* 0x64 */ u32 *handler; /* runs in every frame */
    /* 0x68 */ s32 msg;
    /* 0x6C */ u32 *endPc; /* runs when the effect ends */
} FxScript; /* size: 0x70 */

typedef struct FxModel {
    /* 0x00 */ s32 flags; /* 1: copy the materials of source at the end, 2: its pixel settings */
    /* 0x04 */ Model *model;
    /* 0x08 */ Model *source;
    /* 0x0C */ ColShape *hit;
} FxModel; /* size: 0x10 */

/* An effect that a script controls. */
typedef struct FxOwner {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ Chr *target;
    /* 0x0C */ s32 targetNo;
    /* 0x10 */ FxScript *scripts[8];
    /* 0x30 */ s32 scriptCount;
    /* 0x34 */ FxModel *models[8];
    /* 0x54 */ s32 modelCount;
    /* 0x58 */ ListNode anims;
    /* 0x64 */ ListNode sharedMats;
} FxOwner; /* size: 0x70 */

FxOwner *fxCreateModels(Model *source, u32 *script, s32 scriptCount, s32 modelCount, s32 listNo);
FxOwner *fxCreate(u32 *script, s32 scriptCount, s32 modelCount, s32 listNo);
s32 fxSetModel(FxOwner *obj, Model *source, u32 index);
void fxRunAnims(ListNode *list);
s32 fxTask(FxOwner *obj, u32 msg);
u32 *fxGetTwoOperands(FxScript *script, u32 ***o1, u32 **o2, u32 *p);
u32 *fxOpDebug(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpInt(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpShort(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpChar(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpFloat(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpPointer(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpVec(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpMtx(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpPartAxis(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpParticle(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpHit(FxOwner *obj, FxScript *script, u32 *p);

#endif
