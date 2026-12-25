#ifndef AUTO_TEXT_800315DC_H
#define AUTO_TEXT_800315DC_H

#include "common.h"

s32 hitAddShape(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3);
s32 hitAddShape2(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0);
void hitGetCenter(u8 *arg0, f32 *arg1);
void chrDisableAttack(void *arg0);
void chrInitHit(void *arg0, s32 unused1);
void fn_80034204(void *arg0);
s32 hitUpdate(void *arg0_, s32 arg1);
void chrEnableCollision(u8 *arg0, s32 arg1);
f32 bodyFindOverlap(char *arg0, s32 unused1);
void bodyPushApart(void *a_, s32 arg1);
s32 wallPush(void *arg, f32 *v);
s32 wallPushRingOut(void *arg);
void wallUpdate(void *a_, s32 arg1);
void chrPrintHit(char *arg0, s32 unused);
void chrDrawCollision(); /* no parameter list: callers pass different arguments */
void lifeInit(void *arg0, s32 unused1);
s32 gaugeIsReady(void *arg0, s32 unused1);
s32 gaugeExists(void *arg0);

#endif
