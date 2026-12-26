#ifndef AUTO_TEXT_800D8B2C_H
#define AUTO_TEXT_800D8B2C_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80010120.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8006BEF8.h"

/* arguments of the script commands */
typedef struct FxSparkArgs {
    /* 0x00 */ s32 path; /* index into fxSparkPaths; from 100 on with flag 0x40000 */
    /* 0x04 */ s32 look; /* index into boltImages, boltTexStarts and boltTexSpeeds */
    /* 0x08 */ s32 itemCount;
    /* 0x0C */ s32 maxPoints;
    /* 0x10 */ s32 fadeTime;
    /* 0x14 */ f32 maxSpeed;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 pointDist;
    /* 0x20 */ f32 jitter;
    /* 0x24 */ f32 alpha;
    /* 0x28 */ s32 interval; /* the rest only with kind 2 */
    /* 0x2C */ s32 life;
    /* 0x30 */ s32 stopMsg;
} FxSparkArgs; /* size 0x34 */

typedef struct FxTrailArgs {
    /* 0x00 */ s32 joint;
    /* 0x04 */ s32 flags;
    /* 0x08 */ s32 points;
    /* 0x0C */ s32 steps;
    /* 0x10 */ Vec pos;
    /* 0x1C */ u32 color; /* RGBA */
    /* 0x20 */ u32 edgeColor;
    /* 0x24 */ f32 width;
    /* 0x28 */ f32 taper;
    /* 0x2C */ s32 delay;
    /* 0x30 */ s32 life;
    /* 0x34 */ s32 fadeTime;
} FxTrailArgs; /* size 0x38 */

u32 *fxStart(Script *script, s32 msg, s32 index, Chr *target, Chr *chr, u32 *args);
s32 fxSendNone(s32 a, s32 b, s32 arg2);
s32 *fxSendJoint(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointValue(s32 a, Chr *chr, s32 *args);
s32 *fxSendTwoJoints(s32 a, Chr *chr, s32 *args);

/* Starts an effect with the arguments at args and returns the end of the arguments. */
extern u32 *(*fxStartFuncs[29])(); /* no parameter list: the functions have different ones */

s32 *fxSendPosDir(s32 unused, Chr *chr, s32 *args);
s32 *fxSendValues(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointValues(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointVec(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointNumber(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointAlpha(s32 unused, Chr *chr, s32 *args);
s32 *fxStartSpark(s32 unused, Chr *chr, s32 *args);
FxTrailArgs *fxStartTrail(s32 unused, Chr *chr, FxTrailArgs *args);
s32 *fxStartFlare(Script *script, s32 unused, s32 *args);
u8 *fxStartTrailMulti(Script *script, Chr *chr, s32 *arg2);
s32 *fxStartBolt(s32 unused, Chr *chr, s32 *args);
s32 *fxStartBolts(s32 unused, Chr *chr, s32 *arg1);
u8 *fxStartTrailBolt(Script *script, Chr *chr, s32 *arg2);
s32 *fxStartGeneratorAt(s32 unused, s32 unused2, s32 *args);
s32 *fxSendPosDirAt(s32 unused, s32 unused2, s32 *args);
FxTrailArgs *fxStartTrailPart(s32 unused, s32 unused2, FxTrailArgs *args);
s32 *fxSendEnemyJoint(s32 a, Chr *chr, s32 *args);
u32 *fxStartGenerator(int unused, Chr *chr, u32 *args);
s32 *fxSendJointDir(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointFour(s32 a, Chr *chr, s32 *args);
s32 *fxStartTrailParticle(s32 unused, Chr *chr, s32 *args);
s32 *fxSendJointThreeVec(s32 a, Chr *chr, s32 *args);
s32 *fxSendJointDirThree(s32 a, Chr *chr, s32 *args);
s32 *fxSendChildJoint(s32 a, s32 b, s32 *args);
s32 *fxSendChildValues(s32 unused, s32 unused2, s32 *args);

#endif
