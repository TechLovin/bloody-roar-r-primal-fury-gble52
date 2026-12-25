#ifndef GAME_GL_SHAD_H
#define GAME_GL_SHAD_H

#include "common.h"

void modelAddShadow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void modelUpdateShadows(u8 *arg0, s32 arg1);
void modelSetShadowActive(u8 *arg0, s32 arg1);
void shadowSetFrustum(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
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
