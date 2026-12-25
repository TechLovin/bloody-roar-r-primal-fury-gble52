#ifndef AUTO_TEXT_8001BE98_H
#define AUTO_TEXT_8001BE98_H

#include "common.h"

extern s32 chrAutoGuardCount;

void chrDecideAction(); /* no parameter list: callers pass different arguments */
void chrClearMotionRate(void *arg0, s32 unused1);
void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2);
void chrSetReversalDelay(void *arg0, s32 arg1);
void chrSetReversalTime(void *arg0, s32 arg1);
void chrSetRate(void *arg0, s32 arg1);
void chrUpdateTimers(u8 *p, s32 unused1);
void chrSetAttackPower(u8 *p, s32 mode, s32 a, s32 b);
void chrClearTrail(void *arg0);
void chrMakeTrail(u8 *a, s32 b, s32 c);
void chrPlayDamageVoice(void *arg0, s32 arg1, s32 arg2);
s32 fn_8001D07C(void *arg0);
s32 fn_8001D0BC(void *arg0);
s32 chrMapVoice(u8 *p, s32 arg1);
void chrPrintAction(char *arg0, s32 unused);
void chrPrintAttack(char *arg0, s32 unused);
void chrPrintTimers(char *arg0, s32 unused);
s32 chrGetAttackFlagName(s32 arg0);
void chrPrintFlags(u8 *arg0, s32 arg1);
void chrPrintCombo(void *arg0, s32 unused);
void chrUpdateLookTarget(void *arg0);
s32 chrTakeCommand(u8 *p);
s32 chrStartHyper(void *arg0, int arg1);
void chrRequestForm(char *self, int arg);

#endif
