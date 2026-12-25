#ifndef AUTO_TEXT_8002A980_H
#define AUTO_TEXT_8002A980_H

#include "common.h"

typedef struct F2B2E4Obj {
    char pad0[0x18];
    s32 cls;
    char pad1C[0xEC];
    s32 model;
    s32 motion;
} F2B2E4Obj;

void hitEffectGuard(); /* no parameter list: callers pass different arguments */
void hitEffectCreate(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void hitEffectSpark(void *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 unused4);
void fn_8002AFE0(void *unused0, f32 *unused1, s32 unused2, s32 unused3, s32 unused4);
void chrJointEffect(); /* no parameter list: callers pass different arguments */
void fn_8002B078(void *unused0);
void chrTrailColored(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailClaw(F2B2E4Obj *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void chrTrailBolt(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailPlain(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailGlow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailParticle(); /* no parameter list: callers pass different arguments */

#endif
