#ifndef AUTO_TEXT_80042844_H
#define AUTO_TEXT_80042844_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"

typedef struct { f32 x, y, z; } Vec_E1D48;
typedef Vec_E1D48 CamVec;
typedef struct Camera430E8 {
    u32 flags;
    u8 pad4[0x2C];
    f32 unk30;
    f32 distScale;
    f32 eyeHeightScale;
    f32 atHeightScale;
    s32 roll;
    s32 unk44;
    s32 angle;
    s32 angleSpeed;
    u8 pad50[0x34];
    char *target1;
    char *target2;
    u8 pad8C[8];
    s32 fov;
    CamVec side;
    CamVec eye;
    CamVec at;
} Camera430E8;
typedef struct CamJObj {
    u8 pad0[0x44];
    f32 mtx[12];
} CamJObj;
typedef struct CamJoint {
    u8 pad0[0xA8];
    CamJObj *jobj;
    u8 padAC[8];
} CamJoint;
typedef struct CamModel {
    u8 pad0[0x24];
    s16 *count;
    u8 pad28[0x10];
    CamJoint *joints;
} CamModel;
typedef struct CamTarget {
    u8 pad0[0x38];
    struct CamTarget *other;
    u8 pad3C[0xCC];
    CamModel *model;
    u32 *flags;
} CamTarget;

void fightCamInit(s32 *p);
void fn_80042910(); /* no parameter list: callers pass different arguments */
void fightCamFindTargets(); /* no parameter list: callers pass different arguments */
void fightCamOrbit(s32 arg0, f32 farg0, f32 farg1);
void fightCamDolly(s32 arg0, f32 farg0, f32 farg1);
void fightCamPan(Camera430E8 *cam, f32 x, f32 y);
void fightCamInterp(f32 *out, f32 *a, f32 *b, s32 t0, s32 t1, s32 mode, s32 t);
void fightCamUpdateScript(char *p, s32 unused1);
s32 fightCamGetTargetPos(s32 *arg0, void *arg1, f32 *arg2);
void fightCamSetMode(void *arg0, s32 arg1);
void fightCamRun(s32 *p, s32 arg1);
void fightCamApply(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyZoom(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyAll(char *p, HSD_CObj *cobj);
void fightCamPrint(u8 *arg0, s32 unused1);
void fightCamShake(s32 arg0, s32 arg1);
void fightCamGetTargetMtx(f32 *out, CamTarget *a, s32 ia, s32 ib, s32 flag);
HSD_CObj *mirrorCamInit(void);
HSD_CObj *camGetCObj(); /* no parameter list: callers pass an argument it ignores */
s32 camGetAngleY(s32 unused);
f32 stageGetFighterDepth(); /* no parameter list: callers pass different arguments */

#endif
