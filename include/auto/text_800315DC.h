#ifndef AUTO_TEXT_800315DC_H
#define AUTO_TEXT_800315DC_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"


void hitSpeedUki(Chr *a, Chr *b);
void hitSpeedKoro(Chr *a, Chr *b);
void hitSpeedButt(Chr *a, Chr *b);
void hitSpeedTata(Chr *a, Chr *b);
s32 hitAddShape(Chr *chr, s32 hitsStage, s32 jointId, f32 *sphere);
s32 hitAddShape2(Chr *chr, s32 hitsStage, s32 jointId, f32 *sphere, s32 jointId2, f32 blend);
s32 hitHasJoint(Chr *obj, s32 id);
void hitGetCenter(ColSet *set, f32 *center);
void chrDisableAttack(Chr *chr);
void chrInitHit(Chr *chr, s32 unused1);
void fn_80034204(Chr *chr);
s32 hitUpdate(Chr *chr, s32 unused1);
void chrEnableCollision(Chr *chr, s32 unused1);
f32 bodyFindOverlap(Chr *chr, s32 unused1);
void bodyPushApart(Chr *a_, s32 unused1);
s32 wallPush(Chr *arg, f32 *v);
s32 wallPushRingOut(Chr *arg);
void wallUpdate(Chr *a_, s32 unused1);
void chrPrintHit(Chr *chr, s32 unused);
void chrDrawCollision(Chr *chr, s32 unused1);
void lifeInit(Chr *chr, s32 mode);
s32 gaugeIsReady(Chr *chr, s32 unused1);
s32 gaugeExists(Chr *chr);

#endif
