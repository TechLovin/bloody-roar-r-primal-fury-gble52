#ifndef AUTO_TEXT_8002A980_H
#define AUTO_TEXT_8002A980_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void hitEffectGuard(Chr *chr, f32 *pos, s32 damageDir, s32 attackAngle, s32 unused4);
void hitEffectCreate(Chr *chr, f32 *hitPos, s32 damageDir, s32 attackAngle, s32 power);
void hitEffectSpark(Chr *self, f32 *hitPos, s32 damageDir, s32 attackAngle, s32 unused4);
void fn_8002AFE0(Chr *unused0, f32 *unused1, s32 unused2, s32 unused3, s32 unused4);
void chrJointEffect(Chr *chr, s32 joint, s32 unused2, s32 unused3, s32 unused4);
void fn_8002B078(Chr *unused0);
void chrTrailColored(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5);
void chrTrailClaw(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5);
void chrTrailBolt(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5);
void chrTrailPlain(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5);
void chrTrailGlow(Chr *chr, s32 joint, s32 delay, s32 life, s32 fadeTime, s32 unused5);
void chrTrailParticle(Chr *chr, s32 joint, s32 delay, s32 life, s32 unused4, s32 unused5);

#endif
