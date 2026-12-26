#ifndef GAME_BONE_H
#define GAME_BONE_H

#include "common.h"
#include "game/model.h"
#include "game/player.h"
#include "game/chr.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/robj.h"

/* The pose of a joint as the face editor saves it. */
/* one frame of a face animation: the pose of one joint */
typedef struct JointPose {
    /* 0x00 */ Quaternion quat;
    /* 0x10 */ Quaternion translate; /* w: ModelJoint.translateW */
    /* 0x20 */ Quaternion scale;
} JointPose; /* size 0x30 */

/* One hit shape of a bone in the script data; joint -1 ends the list. */
typedef struct BoneShapeDef {
    /* 0x0 */ u32 flags; /* the lowest byte is the kind */
    /* 0x4 */ s16 joint;
    /* 0x6 */ s16 joint2; /* the other end, with flag 0x100 */
    /* 0x8 */ f32 radius; /* hundredths */
    /* 0xC */ f32 length; /* tenths */
} BoneShapeDef;

/* How a bone swings: the block given to boneStartSwing. */
typedef struct BoneSwing {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 gravity; /* down, up with mode 2 */
    /* 0x08 */ f32 inertia; /* how much the bone lags behind its joint */
    /* 0x0C */ f32 stiffness; /* pull back to the rest direction */
    /* 0x10 */ f32 wind; /* how much boneSetWind moves it; the limit of the speed with flags 0x1000000 and 0x2000000 */
    /* 0x14 */ f32 scale;
    /* 0x18 */ s16 swing;
    /* 0x1A */ s16 pitchMax;
    /* 0x1C */ s16 yawMin;
    /* 0x1E */ s16 yawMax;
    /* 0x20 */ s16 parent;
    /* 0x22 */ s16 refs; /* two bone indices, one per byte */
    /* 0x24 */ f32 rotPitch;
    /* 0x28 */ f32 rotYaw;
} BoneSwing;
typedef struct BoneSlot {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u32 flags;
    /* 0x08 */ s32 commands;
    /* 0x0C */ BoneSwing *swing;
    /* 0x10 */ void *target;
    /* 0x14 */ f32 pos[4];
    /* 0x24 */ f32 vel[4];
    /* 0x34 */ f32 rot[4];
    /* 0x44 */ f32 prevPos[3];
    /* 0x50 */ HSD_JObj *parent;
    /* 0x54 */ f32 restYaw; /* the limits of the swing are relative to it */
    /* 0x58 */ s16 wind;
    /* 0x5A */ s16 state; /* meaning depends on the command */
    /* 0x5C */ s16 shortVals[8];
    /* 0x6C */ f32 floatVals[4];
    /* 0x7C */ s32 intVals[1];
} BoneSlot;

void boneSetVec(Model *model, s32 idx, u32 kind, f32 *rot);
void boneSetInt(Model *model, s32 i, s32 k, s32 v);
void boneSetFloat(Model *model, s32 i, s32 k, f32 v);
void boneSetShort(Model *model, s32 i, s32 k, s16 v);
f32 vecGetRollDeg(Quaternion *q);
void vecFromRollDeg(f32 *out, f32 x);
s32 boneClearRObj(Model *model, s32 idx, s32 flags);
void boneSetCommands(Model *model, s32 idx, s32 commands, s32 options);
void bonePartEnable(ModelJoint *joint);
void boneSetOptions(s32 options);
void boneOptionsOr(s32 options);
void boneOptionsClear(s32 options);
void boneFlagsOr(Model *model, s32 idx, s32 flags);
void boneFlagsClear(Model *model, s32 idx, s32 flags);
void boneModeOr(Model *model, s32 idx, s32 mode);
void boneModeClear(Model *model, s32 idx, s32 mode);
void boneSetWind(f32 x, f32 y, f32 z);
void boneStartSwing(Model *model, BoneSwing *swing, s32 idx, s32 enable);
void boneFindParents(Model *model);
HSD_JObj *boneFindParent(HSD_JObj *jobj, BoneSlot *slot);
s32 boneCountDown(f32 *a, f32 *b, f32 f);
void vecLerp(f32 *a, f32 *b, f32 *c, f32 t);
void vec4Lerp(f32 *a, f32 *b, f32 *c, f32 t);
void axisToRot(f32 *rot, f32 *axis);
void rotToAxis(f32 *out, f32 *in);
void axisToMtx(f32 *in, MtxPtr out);
void poseCopy(JointPose *dst, JointPose *src);
void poseToJoint(ModelJoint *joint, JointPose *pose);
void poseFromJoint(JointPose *pose, ModelJoint *joint);
s32 boneCountUp(f32 *a, f32 f1, f32 f2);
void poseBlendJoint(f32 *o, f32 *s, f32 t);
void boneUpdate(Model *model, Chr *chr);
s32 boneCreateShapes(Model *model, ColSet **out, BoneShapeDef *src, u32 flags);
void boneAlloc(Model *model);
void boneFree(Model *model);
void boneSetFlag2(Model *model);
void boneRequestReset(Model *model);
void fn_800BBB48(s32 unused0);

#endif
