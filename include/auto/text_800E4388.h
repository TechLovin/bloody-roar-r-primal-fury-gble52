#ifndef AUTO_TEXT_800E4388_H
#define AUTO_TEXT_800E4388_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

typedef struct E59AC_Node { struct E59AC_Node *unk0; struct E59AC_Node *unk4; void *unk8; void *unkC; } E59AC_Node;
typedef struct E59AC {
    s32 unk0; s32 state; s32 unk8; E59AC_Node *unkC; E59AC_Node *unk10; HSD_GObj *gobj; s32 *owner; s32 targetNo;
    s32 pad20; s32 unk24; u8 pad28[0x1C]; s16 unk44; s16 unk46; s16 unk48; s16 unk4A; u8 pad4C[0x1C]; s32 unk68; u8 pad6C[4];
} E59AC;
typedef struct E4388 {
    s32 flags;
    s32 unk4;
    void *unk8;
    void *unkC;
    s32 unk10;
    u8 pad14[0xC];
    HSD_GObj *gobj;
    s32 *owner;
    s16 targetNo;
    u8 pad2A[0x16];
    s32 posMtx;
    s32 dirMtx;
    u8 pad48[0x30];
    s32 spreadMin;
    s32 spreadMax;
    f32 bendAngle;
    u8 pad84[8];
    s16 perShot;
    u8 pad8E[2];
} E4388;

/* the particles of a character's hits */
typedef struct ChrTrailParticle {
    s16 look; /* 0: flags 0x10008, else 0x20008 */
    s16 bank;
    s16 id;
    s16 genBank; /* 0: no generator */
    s16 genId;
} ChrTrailParticle;

extern GXColor chrTrailColors[18];
extern s16 *fxSparkPaths[22];
extern f32 fxSparkScales[18];
extern f32 fxSparkBeastScales[18];
extern f32 fxSparkJointScales[150];
extern char fxTrailTexNames[18][16];
extern s16 chrTrailPoints[18][2];
extern s16 chrTrailImages[18];
extern ChrTrailParticle chrTrailParticles[18];
extern ChrTrailParticle chrTrailBeastParticles[18];
extern Vec chrTrailHandPos[18][3];
extern Vec chrTrailFootPos[18][3];
extern Vec chrTrailColoredPos[18][3];

E4388 *fxBoltCreate(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, u32 arg4);
s32 fxBoltTask(u8 *p, u32 flags);
void fxBoltRemoveBranch(void *arg0);
void fxBoltUpdateBranch(void *arg0);
void fxBoltSetupGX(s32 arg0);
void fxBoltGXProc(HSD_GObj *gobj, u32 pass);
void fxBoltFree(void *data);
E59AC *fxSparkCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fxSparkGXProc(HSD_GObj *gobj, u32 pass);
void fxSparkFree(void *a);


#endif
