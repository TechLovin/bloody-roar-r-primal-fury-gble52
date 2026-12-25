#ifndef AUTO_TEXT_800B3848_H
#define AUTO_TEXT_800B3848_H

#include "common.h"

typedef struct { u32 flags; s16 a; s16 b; f32 c; f32 d; } SrcEnt;
typedef struct B8288Ent { u8 pad0[0xA8]; s32 jobj; u8 padAC[0xB4 - 0xAC]; } B8288Ent;
typedef struct B6F9C_Obj { u8 pad0[4]; u32 flags; } B6F9C_Obj;
typedef struct B6F9C_Node { u8 pad0[0xC]; struct B6F9C_Node *next; u8 pad10[0x70]; B6F9C_Obj *obj; } B6F9C_Node;
typedef struct B6F9C_Ent { u8 pad0[0xA8]; B6F9C_Node *node; u8 padAC[8]; } B6F9C_Ent;
typedef struct B6F9C_Ctx { u8 pad0[0x34]; s32 count; B6F9C_Ent *ents; } B6F9C_Ctx;
typedef struct G16800B3848 {
    struct G16800B3848 *self;
    struct G16800B3848 *owner;
    struct G16800B3848 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16800B3848;
typedef struct BoneSlot {
    u32 mode;
    u32 flags;
    s32 commands;
    s32 swing;
    u32 target;
    f32 pos[4];
    f32 vel[4];
    f32 rot[4];
    f32 f44[3];
    s32 parent;
    f32 f54;
    s16 f58;
    s16 f5A;
    s16 h5C[8];
    f32 f6C[4];
    s32 w7C[1];
    u8 pad80[0x80 - 0x80];
} BoneSlot;
typedef struct BoneModel {
    u8 pad0[0x34];
    s32 count;
    B8288Ent *ents;
    u8 pad3C[0xC4];
    BoneSlot *slots;
    G16800B3848 *hits[2];
} BoneModel;

void boneSetVec(char *arg0, s32 arg1, u32 arg2, f32 *arg3);
void boneSetInt(u8 *obj, s32 i, s32 k, s32 v);
void boneSetFloat(u8 *obj, s32 i, s32 k, f32 v);
void boneSetShort(u8 *obj, s32 i, s32 k, s16 v);
f32 vecGetRollDeg(void *arg0);
void vecFromRollDeg(f32 *out, f32 x);
s32 boneClearRObj(B6F9C_Ctx *arg0, s32 arg1, s32 arg2);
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
s32 boneCreateShapes(BoneModel *model, G16800B3848 **out, SrcEnt *src, u32 flags);
void boneAlloc(char *arg0);
void boneFree(u8 *arg0);
void boneSetFlag2(u8 *arg0);
void boneRequestReset(u8 *arg0);
void fn_800BBB48(s32 unused0);

#endif
