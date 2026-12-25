#ifndef AUTO_TEXT_8001BE98_H
#define AUTO_TEXT_8001BE98_H

#include "common.h"

typedef struct Own8001C { u8 pad0[0x120]; u32 actionFlags; u8 pad124[0x10]; u32 effectFlags; } Own8001C;
typedef struct Chr8001C { u8 pad0[4]; s32 index; u8 pad8[0x30]; Own8001C *enemy; u8 pad3C[4]; struct { u8 pad[0x18]; u32 f18; u32 f1C; } *voices; u8 pad44[0xC8]; u32 *motion; u8 pad110[0x24]; u32 effectFlags; u8 pad138[4]; s32 attackActive; u8 pad140[0x12C]; s32 attackEnd; s32 attackDelay; s32 attackAfter; s32 attackDir; u8 pad27C[4]; s32 attackAngle; u8 pad284[0x590]; s32 attackVoiceTime; } Chr8001C;
typedef struct Ent8001BF44 {
    u32 chrState; u8 pad4[0x1C]; s32 form; u8 pad24[0xFC]; u32 actionFlags; u32 stateFlags; u32 moveSetFlags; u8 pad12C[8]; u32 effectFlags; u8 pad138[4]; s32 attackActive; s32 damageActive; u8 pad144[0x70]; f32 moveSpeed; f32 moveAccel; u8 pad1BC[0x60]; s32 action; s32 oldAction; u8 pad224[4]; s32 pendingAction; u8 pad22C[4]; s32 attack; u8 pad234[4]; s32 actionTime; u8 pad23C[0x2C]; s32 attackTime; s32 attackEnd; s32 attackDelay; s32 attackAfter; u8 pad278[0x14]; s32 reversalDelay; s32 reversalTime;
} Ent8001BF44;
typedef struct Obj8001C104 { char pad[0x110]; f32 a, b, c; char pad2[8]; u32 flags; } Obj8001C104;
typedef struct Anim8001BE98 {
    u8 pad0[0xC];
    f32 time;
    u8 pad10[0xC];
    struct Anim8001BE98 *end;
} Anim8001BE98;
typedef struct Chr8001C294 {
    u8 pad0[0x38];
    struct Chr8001C294 *enemy;
    u8 pad3C[0xD0];
    Anim8001BE98 *motion;
    f32 rateFrom;
    f32 rateTo;
    f32 rateScale;
    u8 pad11C[8];
    u32 stateFlags;
    u8 pad128[0x164];
    s32 reversalDelay;
    s32 reversalTime;
} Chr8001C294;

extern s32 chrAutoGuardCount;

void chrDecideAction(); /* no parameter list: callers pass different arguments */
s32 chrStartAction(Ent8001BF44 *o);
void chrClearMotionRate(void *arg0, s32 unused1);
void chrSetMotionRate(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1);
void chrSetMotionRateAdd(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1);
void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2);
s32 fn_8001C210(Chr8001C *o);
void chrSetReversalDelay(void *arg0, s32 arg1);
void chrSetReversalTime(void *arg0, s32 arg1);
void chrSyncMotionToEnemy(Chr8001C294 *chr, s32 arg1);
void chrSetRate(void *arg0, s32 arg1);
void chrUpdateTimers(u8 *p, s32 unused1);
void chrSetAttackPower(u8 *p, s32 mode, s32 a, s32 b);
void chrSetAttackAngle(Chr8001C *o, s32 a, s32 b);
void chrSetAttackTime(Chr8001C *o, s32 a, s32 b, s32 c);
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
