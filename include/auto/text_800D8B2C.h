#ifndef AUTO_TEXT_800D8B2C_H
#define AUTO_TEXT_800D8B2C_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80010120.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8006BEF8.h"

u32 *fxStart(Script *script, s32 msg, s32 index, s32 *target, s32 chr, u32 *args);
s32 fxSendNone(s32 a, s32 b, s32 arg2);
s32 *fxSendJoint(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointValue(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendTwoJoints(s32 a, u8 *arg1, s32 *arg2);

/* Starts an effect with the arguments at args and returns the end of the arguments. */
extern u32 *(*fxStartFuncs[29])(); /* no parameter list: the functions have different ones */

u8 *fxSendPosDir(u8 *unused, u8 *a, u8 *b);
s32 *fxSendValues(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointValues(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointVec(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointNumber(s32 a, u8 *arg1, s32 *arg2);
u8 *fxSendJointAlpha(void *arg0, u8 *arg1, u8 *arg2);
u8 *fxStartSpark(s32 unused, s32 *arg0, s32 *arg1);
void *fxStartTrail(void *unused, Chr *arg0, u8 *arg1);
void *fxStartFlare(void *arg0, s32 arg1, void *arg2);
u8 *fxStartTrailMulti(Script *script, Chr *chr, s32 *arg2);
s32 *fxStartBolt(s32 unused, u8 *arg0, s32 *arg1);
s32 *fxStartBolts(s32 unused, u8 *arg0, s32 *arg1);
u8 *fxStartTrailBolt(Script *script, Chr *chr, s32 *arg2);
u8 *fxStartGeneratorAt(s32 a, s32 b, u8 *arg2);
u8 *fxSendPosDirAt(s32 d0, s32 d1, s32 *arg0);
void *fxStartTrailPart(void *unused, void *unused2, u8 *arg1);
s32 *fxSendEnemyJoint(s32 a, u8 *arg1, s32 *arg2);
u32 *fxStartGenerator(int unused, u8 *obj, u32 *args);
s32 *fxSendJointDir(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointFour(s32 a, u8 *arg1, s32 *arg2);
void *fxStartTrailParticle(void *unused, Chr *arg0, s32 *arg1);
s32 *fxSendJointThreeVec(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendJointDirThree(s32 a, u8 *arg1, s32 *arg2);
s32 *fxSendChildJoint(s32 a, s32 b, s32 *args);
char *fxSendChildValues(s32 a0, s32 a1, char *arg2);

#endif
