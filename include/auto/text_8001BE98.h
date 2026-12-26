#ifndef AUTO_TEXT_8001BE98_H
#define AUTO_TEXT_8001BE98_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"



void chrDecideAction(Chr *chr, s32 unused1);
s32 chrStartAction(Chr *o, s32 unused1);
void chrClearMotionRate(Chr *chr, s32 unused1);
void chrSetMotionRate(Chr *o, s32 frames, f32 from, f32 to);
void chrSetMotionRateAdd(Chr *o, s32 frames, f32 from, f32 to);
void fn_8001C1B8(Chr *chr, s32 arg1, s32 arg2);
s32 fn_8001C210(Chr *o);
void chrSetReversalDelay(Chr *chr, s32 frames);
void chrSetReversalTime(Chr *chr, s32 frames);
void chrSyncMotionToEnemy(Chr *chr, s32 extraFrames);
void chrSetRate(Chr *chr, s32 forcedRate);
void chrUpdateTimers(Chr *p, s32 unused1);
void chrSetAttackPower(Chr *p, s32 mode, s32 a, s32 b);
void chrSetAttackAngle(Chr *o, s32 a, s32 b);
void chrSetAttackTime(Chr *o, s32 a, s32 b, s32 c);
void chrClearTrail(Chr *chr);
void chrMakeTrail(Chr *a, s32 b, s32 c);
void chrPlayDamageVoice(Chr *arg0, s32 stateFlags, s32 knockedOut);
s32 fn_8001D07C(Chr *chr);
s32 fn_8001D0BC(Chr *chr);
s32 chrMapVoice(Chr *p, s32 voice);
void chrPrintAction(Chr *chr, s32 unused);
void chrPrintAttack(Chr *chr, s32 unused);
void chrPrintTimers(Chr *chr, s32 unused);
char *chrGetAttackFlagName(s32 bit);
void chrPrintFlags(Chr *chr, s32 kind);
void chrPrintCombo(Chr *chr, s32 unused);
void chrUpdateLookTarget(Chr *arg0);
s32 chrTakeCommand(Chr *p);
s32 chrStartHyper(Chr *chr, int force);
void chrRequestForm(Chr *self, int arg);

#endif
