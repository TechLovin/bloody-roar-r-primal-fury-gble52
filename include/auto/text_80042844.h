#ifndef AUTO_TEXT_80042844_H
#define AUTO_TEXT_80042844_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "auto/text_80010120.h"
#include "auto/text_8003CC08.h"

typedef struct { f32 x, y, z; } Vec_E1D48;
typedef Vec_E1D48 CamVec;
/* The camera of a fight: mode 2 follows a script, mode 3 the fighters. Angles are 0x10000 for a full turn. */
typedef struct FightCam {
    /* 0x000 */ u32 flags; /* 8: field of view by distance, 0x10: cut, 0x20: moved with pads, 0x40: side turned, 0x80: restart */
    /* 0x004 */ s32 mode;
    /* 0x008 */ s32 step;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 no;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 joint; /* of the fighter, -1 for none */
    /* 0x020 */ s32 enemyJoint; /* of the opponent */
    /* 0x024 */ Chr *chr;
    /* 0x028 */ s32 shakeDelay;
    /* 0x02C */ s32 shakeTimer;
    /* 0x030 */ f32 unk30; /* also multiplies the distance */
    /* 0x034 */ f32 distScale;
    /* 0x038 */ f32 eyeHeightScale;
    /* 0x03C */ f32 atHeightScale;
    /* 0x040 */ s32 roll;
    /* 0x044 */ s32 unk44;
    /* 0x048 */ s32 angle;
    /* 0x04C */ s32 angleSpeed;
    /* 0x050 */ u32 moveFlags; /* 1 eye, 2 it moves, 4 it has an end, 8 turned with the joint, 0x800 set the start;
                                 the same for the target: 0x10 to 0x80, 0x1000; 0x100: matrix kept upright */
    /* 0x054 */ f32 moveRate; /* part of the way to the new position made in a frame */
    /* 0x058 */ f32 moveSpeed;
    /* 0x05C */ s32 eyeBegin; /* times */
    /* 0x060 */ s32 atBegin;
    /* 0x064 */ s32 eyeEnd;
    /* 0x068 */ s32 atEnd;
    /* 0x06C */ s32 eyeCurve; /* mode of fightCamInterp */
    /* 0x070 */ s32 atCurve;
    /* 0x074 */ s32 eyeTime;
    /* 0x078 */ s32 atTime;
    /* 0x07C */ s32 targetCount;
    /* 0x080 */ s32 unk80;
    /* 0x084 */ Chr *targets[4];
    /* 0x094 */ s32 fov;
    /* 0x098 */ CamVec side;
    /* 0x0A4 */ CamVec eye;
    /* 0x0B0 */ CamVec at;
    /* 0x0BC */ CamVec unkBC[2];
    /* 0x0D4 */ CamVec shake;
    /* 0x0E0 */ CamVec eyeFrom;
    /* 0x0EC */ CamVec atFrom;
    /* 0x0F8 */ CamVec eyeTo;
    /* 0x104 */ CamVec atTo;
    /* 0x110 */ CamVec eyeToAngle; /* pitch and yaw in degrees, distance */
    /* 0x11C */ CamVec atToAngle;
    /* 0x128 */ CamVec eyeFromAngle;
    /* 0x134 */ CamVec atFromAngle;
    /* 0x140 */ CamVec unk140[2];
    /* 0x158 */ CamVec work;
    /* 0x164 */ Mtx mtx; /* of the joints */
} FightCam;

s32 fightCamInit(FightCam *cam, s32 unused1);
void fn_80042910(); /* no parameter list: callers pass different arguments */
void fightCamFindTargets(); /* no parameter list: callers pass different arguments */
void fightCamOrbit(FightCam *cam, f32 farg0, f32 farg1);
void fightCamDolly(FightCam *cam, f32 farg0, f32 farg1);
void fightCamPan(FightCam *cam, f32 x, f32 y);
void fightCamInterp(f32 *out, f32 *a, f32 *b, s32 t0, s32 t1, s32 mode, s32 t);
void fightCamUpdateScript(FightCam *cam, s32 unused1);
s32 fightCamGetTargetPos(FightCam *cam, Chr *chr, f32 *pos);
void fightCamSetMode(FightCam *cam, s32 mode);
void fightCamRun(FightCam *cam, s32 arg1);
void fightCamApply(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyZoom(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyAll(FightCam *cam, HSD_CObj *cobj);
void fightCamPrint(FightCam *cam, s32 unused1);
void fightCamShake(s32 arg0, s32 arg1);
void fightCamGetTargetMtx(f32 *out, Chr *a, s32 ia, s32 ib, s32 flag);
HSD_CObj *mirrorCamInit(void);
HSD_CObj *camGetCObj(); /* no parameter list: callers pass an argument it ignores */
s32 camGetAngleY(s32 unused);
f32 stageGetFighterDepth(); /* no parameter list: callers pass different arguments */

#endif
