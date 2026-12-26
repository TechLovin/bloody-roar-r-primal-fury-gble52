#ifndef AUTO_TEXT_8002A980_H
#define AUTO_TEXT_8002A980_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void hitEffectGuard(); /* no parameter list: callers pass different arguments */
void hitEffectCreate(Chr *chr, f32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void hitEffectSpark(Chr *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 unused4);
void fn_8002AFE0(Chr *unused0, f32 *unused1, s32 unused2, s32 unused3, s32 unused4);
void chrJointEffect(Chr *chr, s32 joint, s32 unused2, s32 unused3, s32 unused4);
void fn_8002B078(Chr *unused0);
void chrTrailColored(Chr *chr, s32 joint, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailClaw(Chr *chr, s32 joint, s32 arg2, s32 arg3, s32 arg4);
void chrTrailBolt(Chr *chr, s32 joint, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailPlain(Chr *chr, s32 joint, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailGlow(Chr *chr, s32 joint, s32 arg2, s32 arg3, s32 arg4, s32 unused5);
void chrTrailParticle(); /* no parameter list: callers pass different arguments */

#endif
