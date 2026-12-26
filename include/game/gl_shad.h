#ifndef GAME_GL_SHAD_H
#define GAME_GL_SHAD_H

#include "common.h"
#include "auto/text_80010120.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/shadow.h"

void modelAddShadow(Model *model, HSD_LObj *lobj, s32 index, s32 unused3);
void modelUpdateShadows(Model *model, s32 unused1);
HSD_LObj *lightGetNth(s32 index, s32 unused1);
void modelSetShadowActive(Model *model, s32 active);
void shadowSetFrustum(HSD_Shadow *shadow, f32 top, f32 bottom, f32 left, f32 right);
void modelEnableShadow(Model *model);
void modelDisableShadow(Model *model);
void modelEnableJointShadow(Model *model, int index);
void modelDisableJointShadow(Model *model, int index);
void modelEnablePartShadow(Model *model, int index);
void modelDisablePartShadow(Model *model, int index);
void chrClearState(Chr *p, s32 unused1);
void chrRumble(Chr *chr, int pattern, int duration);
void chrUpdateInputTimers(Chr *arg0, int unused);
void chrClearStatusFlags(Chr *chr, s32 unused1);
s32 chrCheckGround(); /* no parameter list: callers pass different arguments */
s32 chrCheckRingOut(Chr *arg0, s32 unused1);
void chrUpdateEnemyFlags(Chr *arg0, s32 unused1);

#endif
