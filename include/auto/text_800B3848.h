#ifndef AUTO_TEXT_800B3848_H
#define AUTO_TEXT_800B3848_H

#include "common.h"
#include "auto/text_80010120.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/robj.h"

/* The pose of a joint as the face editor saves it. */
/* one frame of a face animation: the pose of one joint */
typedef struct JointPose {
    /* 0x00 */ Quaternion quat;
    /* 0x10 */ Quaternion translate; /* w: ModelJoint.translateW */
    /* 0x20 */ Quaternion scale;
} JointPose; /* size 0x30 */

typedef struct { u32 flags; s16 a; s16 b; f32 c; f32 d; } SrcEnt;
/* How a bone swings: the block given to boneStartSwing. */
typedef struct BoneSwing {
    u32 flags;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 scale;
    s16 swing;
    s16 pitchMax;
    s16 yawMin;
    s16 yawMax;
    s16 parent;
    s16 refs; /* two bone indices, one per byte */
    f32 rotPitch;
    f32 rotYaw;
} BoneSwing;
typedef struct BoneSlot {
    u32 mode;
    u32 flags;
    s32 commands;
    BoneSwing *swing;
    void *target;
    f32 pos[4];
    f32 vel[4];
    f32 rot[4];
    f32 prevPos[3];
    HSD_JObj *parent;
    f32 f54;
    s16 wind;
    s16 f5A;
    s16 h5C[8];
    f32 f6C[4];
    s32 w7C[1];
} BoneSlot;

void boneSetVec(Model *model, s32 arg1, u32 arg2, f32 *arg3);
void boneSetInt(Model *model, s32 i, s32 k, s32 v);
void boneSetFloat(Model *model, s32 i, s32 k, f32 v);
void boneSetShort(Model *model, s32 i, s32 k, s16 v);
f32 vecGetRollDeg(Quaternion *q);
void vecFromRollDeg(f32 *out, f32 x);
s32 boneClearRObj(Model *model, s32 arg1, s32 arg2);
void boneSetCommands(Model *model, s32 arg1, s32 arg2, s32 arg3);
void bonePartEnable(ModelJoint *joint);
void boneSetOptions(s32 arg0);
void boneOptionsOr(s32 arg0);
void boneOptionsClear(s32 arg0);
void boneFlagsOr(Model *model, s32 arg1, s32 arg2);
void boneFlagsClear(Model *model, s32 arg1, s32 arg2);
void boneModeOr(Model *model, s32 arg1, s32 arg2);
void boneModeClear(Model *model, s32 arg1, s32 arg2);
void boneSetWind(f32 x, f32 y, f32 z);
void boneStartSwing(Model *model, BoneSwing *swing, s32 arg2, s32 arg3);
void boneFindParents(Model *model);
HSD_JObj *boneFindParent(HSD_JObj *jobj, BoneSlot *slot);
s32 boneCountDown(f32 *a, f32 *b, f32 f);
void vecLerp(f32 *a, f32 *b, f32 *c, f32 t);
void vec4Lerp(f32 *a, f32 *b, f32 *c, f32 t);
void axisToRot(f32 *arg0, f32 *arg1);
void rotToAxis(f32 *out, f32 *in);
void axisToMtx(f32 *in, MtxPtr m);
void poseCopy(JointPose *dst, JointPose *src);
void poseToJoint(ModelJoint *joint, JointPose *pose);
void poseFromJoint(JointPose *pose, ModelJoint *joint);
s32 boneCountUp(f32 *a, f32 f1, f32 f2);
void poseBlendJoint(f32 *o, f32 *s, f32 t);
void boneUpdate(Model *model, Chr *arg1);
s32 boneCreateShapes(Model *model, ColSet **out, SrcEnt *src, u32 flags);
void boneAlloc(Model *model);
void boneFree(Model *model);
void boneSetFlag2(Model *model);
void boneRequestReset(Model *model);
void fn_800BBB48(s32 unused0);

#endif
