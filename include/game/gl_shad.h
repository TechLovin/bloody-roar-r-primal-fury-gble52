#ifndef GAME_GL_SHAD_H
#define GAME_GL_SHAD_H

#include "common.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/shadow.h"

void modelAddShadow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void modelUpdateShadows(u8 *arg0, s32 arg1);
HSD_LObj *lightGetNth(s32 arg0);
void modelSetShadowActive(u8 *arg0, s32 arg1);
void shadowSetFrustum(HSD_Shadow *shadow, f32 top, f32 bottom, f32 left, f32 right);
void modelEnableShadow(char *arg0);
void modelDisableShadow(char *arg0);
void modelEnableJointShadow(char *arg0, int arg1);
void modelDisableJointShadow(char *arg0, int arg1);
void modelEnablePartShadow(void *arg0, s32 arg1);
void modelDisablePartShadow(void *arg0, int arg1);
void chrClearState(int *p, s32 unused1);
void chrRumble(void *arg0, int arg1, int arg2);
void chrUpdateInputTimers(void *arg0, int unused);
void chrClearStatusFlags(void *arg0, s32 arg1);
s32 chrCheckGround(); /* no parameter list: callers pass different arguments */
s32 chrCheckRingOut(void *arg0, s32 arg1);
void chrUpdateEnemyFlags(void *arg0, s32 arg1);

#endif
