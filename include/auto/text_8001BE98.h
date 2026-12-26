#ifndef AUTO_TEXT_8001BE98_H
#define AUTO_TEXT_8001BE98_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"



void chrDecideAction(Chr *chr, s32 unused1);
s32 chrStartAction(Chr *o);
void chrClearMotionRate(Chr *chr, s32 unused1);
void chrSetMotionRate(Chr *o, s32 arg1, f32 farg0, f32 farg1);
void chrSetMotionRateAdd(Chr *o, s32 arg1, f32 farg0, f32 farg1);
void fn_8001C1B8(Chr *chr, s32 arg1, s32 arg2);
s32 fn_8001C210(Chr *o);
void chrSetReversalDelay(Chr *chr, s32 arg1);
void chrSetReversalTime(Chr *chr, s32 arg1);
void chrSyncMotionToEnemy(Chr *chr, s32 arg1);
void chrSetRate(Chr *chr, s32 arg1);
void chrUpdateTimers(Chr *p, s32 unused1);
void chrSetAttackPower(Chr *p, s32 mode, s32 a, s32 b);
void chrSetAttackAngle(Chr *o, s32 a, s32 b);
void chrSetAttackTime(Chr *o, s32 a, s32 b, s32 c);
void chrClearTrail(Chr *chr);
void chrMakeTrail(Chr *a, s32 b, s32 c);
void chrPlayDamageVoice(Chr *arg0, s32 arg1, s32 arg2);
s32 fn_8001D07C(Chr *chr);
s32 fn_8001D0BC(Chr *chr);
s32 chrMapVoice(Chr *p, s32 arg1);
void chrPrintAction(Chr *chr, s32 unused);
void chrPrintAttack(Chr *chr, s32 unused);
void chrPrintTimers(Chr *chr, s32 unused);
s32 chrGetAttackFlagName(s32 arg0);
void chrPrintFlags(Chr *chr, s32 arg1);
void chrPrintCombo(Chr *arg0, s32 unused);
void chrUpdateLookTarget(Chr *arg0);
s32 chrTakeCommand(Chr *p);
s32 chrStartHyper(Chr *chr, int arg1);
void chrRequestForm(Chr *self, int arg);

#endif
