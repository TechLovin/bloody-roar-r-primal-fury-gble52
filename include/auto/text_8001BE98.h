#ifndef AUTO_TEXT_8001BE98_H
#define AUTO_TEXT_8001BE98_H

#include "common.h"
#include "auto/text_8003B800.h"

typedef struct Obj8001C104 { char pad[0x110]; f32 a, b, c; char pad2[8]; u32 flags; } Obj8001C104;
typedef struct Anim8001BE98 {
    u8 pad0[0xC];
    f32 time;
    u8 pad10[0xC];
    struct Anim8001BE98 *end;
} Anim8001BE98;

extern s32 chrAutoGuardCount;

void chrDecideAction(); /* no parameter list: callers pass different arguments */
s32 chrStartAction(Chr *o);
void chrClearMotionRate(Chr *arg0, s32 unused1);
void chrSetMotionRate(Chr *o, s32 arg1, f32 farg0, f32 farg1);
void chrSetMotionRateAdd(Chr *o, s32 arg1, f32 farg0, f32 farg1);
void fn_8001C1B8(Chr *arg0, s32 arg1, s32 arg2);
s32 fn_8001C210(Chr *o);
void chrSetReversalDelay(Chr *arg0, s32 arg1);
void chrSetReversalTime(Chr *arg0, s32 arg1);
void chrSyncMotionToEnemy(Chr *chr, s32 arg1);
void chrSetRate(Chr *arg0, s32 arg1);
void chrUpdateTimers(Chr *p, s32 unused1);
void chrSetAttackPower(Chr *p, s32 mode, s32 a, s32 b);
void chrSetAttackAngle(Chr *o, s32 a, s32 b);
void chrSetAttackTime(Chr *o, s32 a, s32 b, s32 c);
void chrClearTrail(Chr *arg0);
void chrMakeTrail(Chr *a, s32 b, s32 c);
void chrPlayDamageVoice(Chr *arg0, s32 arg1, s32 arg2);
s32 fn_8001D07C(Chr *arg0);
s32 fn_8001D0BC(Chr *arg0);
s32 chrMapVoice(Chr *p, s32 arg1);
void chrPrintAction(Chr *arg0, s32 unused);
void chrPrintAttack(Chr *arg0, s32 unused);
void chrPrintTimers(Chr *arg0, s32 unused);
s32 chrGetAttackFlagName(s32 arg0);
void chrPrintFlags(Chr *arg0, s32 arg1);
void chrPrintCombo(Chr *arg0, s32 unused);
void chrUpdateLookTarget(Chr *arg0);
s32 chrTakeCommand(Chr *p);
s32 chrStartHyper(Chr *arg0, int arg1);
void chrRequestForm(Chr *self, int arg);

#endif
