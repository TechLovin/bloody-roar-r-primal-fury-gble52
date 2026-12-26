#ifndef AUTO_TEXT_80010120_H
#define AUTO_TEXT_80010120_H

#include "common.h"
#include "auto/text_8000EBC4.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/shadow.h"
#include "dolphin/mtx.h"

struct BoneSlot;

/* A sphere, capsule or box that hangs on a joint and is tested against others. */
typedef struct ColShape {
    /* 0x00 */ u32 flags; /* 1 off, 2 no matrix, 4 sphere, 8 capsule, 0x10 and 0x20 box, 0x800 centred on the joint */
    /* 0x04 */ MtxPtr mtx;
    /* 0x08 */ s32 id; /* the joint's number */
    /* 0x0C */ MtxPtr mtx2; /* second joint of a capsule; its number in the shapes of an attack */
    /* 0x10 */ f32 pos[3]; /* result of a test: direction, or point on the ground; offset from the joint in the shapes of an attack */
    /* 0x1C */ f32 depth; /* how far the hit goes in, 0 without a hit */
    /* 0x20 */ f32 start[3]; /* centre, first end or smallest corner; last position of an attack */
    /* 0x2C */ f32 radius;
    /* 0x30 */ f32 end[3];
    /* 0x3C */ f32 blend; /* attacks between two joints: weight of the first */
} ColShape; /* 0x40 */

/* Shapes that are tested together, in a list of btlHitWork. */
typedef struct ColSet {
    /* 0x00 */ struct ColSet *self;
    /* 0x04 */ struct ColSet *prev;
    /* 0x08 */ struct ColSet *next;
    /* 0x0C */ struct ColSet *nextHit;
    /* 0x10 */ f32 unk10[4];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u32 unk2C; /* 0x40000000: also tested against itself */
    /* 0x30 */ s32 flags; /* what it is; a test names the kinds it wants and the ones it skips */
    /* 0x34 */ s32 count;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ ColShape *shapes;
} ColSet; /* 0x40 */

/* A list of sets and the sets hit by the last test. */
typedef struct ColList {
    /* 0x00 */ ColSet *end; /* 1 */
    /* 0x04 */ ColSet *last;
    /* 0x08 */ ColSet *first;
    /* 0x0C */ ColSet *hits;
    /* 0x10 */ s32 hitCount;
    /* 0x14 */ s32 count;
} ColList;

extern ColList btlHitWork[8];

/* A list link; the head of a list holds 1 as its data. */
typedef struct ModelLink {
    /* 0x0 */ void *data;
    /* 0x4 */ struct ModelLink *prev;
    /* 0x8 */ struct ModelLink *next;
} ModelLink;

/* One joint of a model. The motion writes the pose here; jobjMakeMtx turns it into the JObj's matrix. */
typedef struct ModelJoint {
    /* 0x00 */ u32 flags; /* 2: the JObj keeps its own pose, 4: rotate is current, 8: the root,
                             0x10: the matrix is current, 0x20: mtx is used, 0x1C0: changed */
    /* 0x04 */ Vec translate;
    /* 0x10 */ f32 translateW;
    /* 0x14 */ Vec scale;
    /* 0x20 */ f32 scaleW;
    /* 0x24 */ Quaternion quat; /* the direction of the x axis and the twist around it in degrees */
    /* 0x34 */ Vec rotate; /* the same as Euler angles */
    /* 0x40 */ f32 rotateW;
    /* 0x44 */ Mtx unk44;
    /* 0x74 */ Mtx mtx; /* the joint's own offset, before the pose */
    /* 0xA4 */ struct Model *model;
    /* 0xA8 */ HSD_JObj *jobj;
    /* 0xAC */ HSD_Joint *joint; /* the JObj's id, which points to this joint while the model has it */
    /* 0xB0 */ HSD_DObj *dobj;
} ModelJoint;

typedef struct Model {
    /* 0x000 */ u32 flags;
    /* 0x004 */ ModelLink link; /* in modelList */
    /* 0x010 */ ModelLink children; /* the head of the list, or a child's own link */
    /* 0x01C */ Asset *asset;
    /* 0x020 */ struct ModelDesc *desc; /* the asset's entry it was made from */
    /* 0x024 */ s16 *jointTable; /* the count, then the number of the JObj of each joint */
    /* 0x028 */ s16 *dobjTable; /* the same for the DObjs */
    /* 0x02C */ HSD_GObj *gobj;
    /* 0x030 */ HSD_JObj *jobj;
    /* 0x034 */ s32 count;
    /* 0x038 */ ModelJoint *joints;
    /* 0x03C */ Mtx unk3C;
    /* 0x06C */ Mtx rootMtx; /* the root JObj's matrix at the last update */
    /* 0x09C */ Mtx mtx; /* the place and direction of the model */
    /* 0x0CC */ Mtx poseMtx; /* the pose of the root joint */
    /* 0x0FC */ MtxPtr parentMtx;
    /* 0x100 */ struct BoneSlot *bones; /* what swings each joint, see text_800B3848.h */
    /* 0x104 */ ColSet *boneHits[2];
    /* 0x10C */ s32 shadowDObj; /* the joint whose DObj is drawn only in the shadow */
    /* 0x110 */ HSD_Shadow *shadows[2];
    /* 0x118 */ s32 shadowIntensities[2]; /* -1: from the light's color */
    /* 0x120, the joints */
} Model;

void modelListInit(void);
s32 modelGetCount(void);
Model *modelGetNth(s32 arg0);
void modelReport(s32 arg0);
s32 ptrListCount(u32 **arg0);
Model *modelCreate(void *name, s32 index, s32 flags);
void modelFree(Model *model);
void modelFreeTree(Model *model);
void modelFreeAll(void);
s32 modelAddChildren(); /* no parameter list: callers pass different arguments */
Model *modelGetChild(Model *model, s32 index);
void jointMakeMtx(HSD_JObj *jobj, ModelJoint *joint, MtxPtr mtx);
void modelInitJoints(Model *model, s32 unused);
void modelHookJoints(Model *model, s32 mode);
void modelUpdate(Model *model);
void modelUpdateAll(Model *model);
void modelUpdateRootMtx(Model *model, s32 keepPose);
void modelSetAngle(Model *model, int angle);
void modelRotate(Model *model, int angle);
void modelSetPos(Model *model, f32 *pos);
void modelMove(Model *model, f32 *offset);
s32 modelGetAngle(Model *model);
void modelGetPos(Model *model, f32 *pos);
void modelCopyPose(Model *dst, Model *src, s32 count);
void jobjShiftPos(HSD_JObj *jobj, void *unused1, s32 unused2);
void modelShiftJoints(Model *model);
void modelGXProc(HSD_GObj *gobj, u32 pass);
void modelFreeUserData(void *unused0);
void modelSetGObjData(HSD_GObj *arg0, void *arg1);
void modelShowDObj(Model *model, s32 idx, s32 mode);
void jobjShowOtherDObjs(HSD_JObj *jobj, void *unused1, s32 unused2);
void modelShowOtherDObjs(Model *model, s32 idx, s32 mode);
s32 camCreate(s32 arg0, s32 unused1);
s32 camLoad(s32 arg0, s32 arg1);
s32 fn_80013258(u32 unused0);
s32 camFreeAll(); /* no parameter list: callers pass different arguments */
void camGXProc(HSD_GObj *gobj, u32 unused1);

#endif
