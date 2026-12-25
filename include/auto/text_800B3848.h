#ifndef AUTO_TEXT_800B3848_H
#define AUTO_TEXT_800B3848_H

#include "common.h"

void boneSetVec(char *arg0, s32 arg1, u32 arg2, f32 *arg3);
void boneSetInt(u8 *obj, s32 i, s32 k, s32 v);
void boneSetFloat(u8 *obj, s32 i, s32 k, f32 v);
void boneSetShort(u8 *obj, s32 i, s32 k, s16 v);
f32 vecGetRollDeg(void *arg0);
void vecFromRollDeg(f32 *out, f32 x);
void boneSetCommands(char *arg0, s32 arg1, s32 arg2, s32 arg3);
void bonePartEnable(s32 *arg0);
void boneSetOptions(s32 arg0);
void boneOptionsOr(s32 arg0);
void boneOptionsClear(s32 arg0);
void boneFlagsOr(void *arg0, s32 arg1, s32 arg2);
void boneFlagsClear(void *arg0, s32 arg1, s32 arg2);
void boneModeOr(void *arg0, s32 arg1, s32 arg2);
void boneModeClear(void *arg0, s32 arg1, s32 arg2);
void boneSetWind(f32 x, f32 y, f32 z);
void boneStartSwing(char *arg0, char *arg1, s32 arg2, s32 arg3);
void boneFindParents(u8 *obj);
u32 boneFindParent(s32 a0, u8 *a1);
s32 boneCountDown(f32 *a, f32 *b, f32 f);
void vecLerp(f32 *a, f32 *b, f32 *c, f32 t);
void vec4Lerp(f32 *a, f32 *b, f32 *c, f32 t);
void axisToRot(f32 *arg0, f32 *arg1);
void rotToAxis(f32 *out, f32 *in);
void axisToMtx(f32 *in, f32 *out);
void poseCopy(void *arg0, void *arg1);
void poseToJoint(void *arg0, void *arg1);
void poseFromJoint(void *arg0, void *arg1);
s32 boneCountUp(f32 *a, f32 f1, f32 f2);
void poseBlendJoint(f32 *o, f32 *s, f32 t);
void boneUpdate(char *arg0, char *arg1);
void boneAlloc(char *arg0);
void boneFree(u8 *arg0);
void boneSetFlag2(u8 *arg0);
void boneRequestReset(u8 *arg0);
void fn_800BBB48(s32 unused0);

#endif
