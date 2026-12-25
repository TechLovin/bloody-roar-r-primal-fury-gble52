#ifndef AUTO_TEXT_80042844_H
#define AUTO_TEXT_80042844_H

#include "common.h"

void fightCamInit(s32 *p);
void fn_80042910(); /* no parameter list: callers pass different arguments */
void fightCamFindTargets(); /* no parameter list: callers pass different arguments */
void fightCamOrbit(s32 arg0, f32 farg0, f32 farg1);
void fightCamDolly(s32 arg0, f32 farg0, f32 farg1);
void fightCamInterp(f32 *out, f32 *a, f32 *b, s32 t0, s32 t1, s32 mode, s32 t);
void fightCamUpdateScript(char *p, s32 unused1);
s32 fightCamGetTargetPos(s32 *arg0, void *arg1, f32 *arg2);
void fightCamSetMode(void *arg0, s32 arg1);
void fightCamRun(s32 *p, s32 arg1);
void fightCamApply(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyZoom(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0);
void fightCamApplyAll(char *p, char *q);
void fightCamPrint(u8 *arg0, s32 unused1);
void fightCamShake(s32 arg0, s32 arg1);
s32 mirrorCamInit(void);
s32 camGetCObj(void);
s32 camGetAngleY(s32 unused);
f32 stageGetFighterDepth(); /* no parameter list: callers pass different arguments */

#endif
