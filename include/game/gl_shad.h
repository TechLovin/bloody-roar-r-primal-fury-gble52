#ifndef GAME_GL_SHAD_H
#define GAME_GL_SHAD_H

#include "common.h"

typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;

void modelAddShadow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void modelUpdateShadows(u8 *arg0, s32 arg1);
ZSub *lightGetNth(s32 arg0);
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
