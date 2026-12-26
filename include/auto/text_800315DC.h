#ifndef AUTO_TEXT_800315DC_H
#define AUTO_TEXT_800315DC_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void hitSpeedUki(Chr *a, Chr *b);
void hitSpeedKoro(Chr *a, Chr *b);
void hitSpeedButt(Chr *a, Chr *b);
void hitSpeedTata(Chr *a, Chr *b);
s32 hitAddShape(Chr *arg0, s32 arg1, s32 arg2, f32 *arg3);
s32 hitAddShape2(Chr *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0);
s32 hitHasJoint(Chr *obj, s32 id);
void hitGetCenter(ColSet *set, f32 *center);
void chrDisableAttack(Chr *arg0);
void chrInitHit(Chr *arg0, s32 unused1);
void fn_80034204(Chr *arg0);
s32 hitUpdate(Chr *arg0_, s32 arg1);
void chrEnableCollision(Chr *arg0, s32 arg1);
f32 bodyFindOverlap(Chr *arg0, s32 unused1);
void bodyPushApart(Chr *a_, s32 arg1);
s32 wallPush(Chr *arg, f32 *v);
s32 wallPushRingOut(Chr *arg);
void wallUpdate(Chr *a_, s32 arg1);
void chrPrintHit(Chr *arg0, s32 unused);
void chrDrawCollision(); /* no parameter list: callers pass different arguments */
void lifeInit(Chr *arg0, s32 unused1);
s32 gaugeIsReady(Chr *arg0, s32 unused1);
s32 gaugeExists(Chr *arg0);

#endif
