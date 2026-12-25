#ifndef AUTO_TEXT_8003B800_H
#define AUTO_TEXT_8003B800_H

#include "common.h"
#include "auto/text_80010120.h"

/* A recognised part of a special attack's command, see spAtkUpdate. */
typedef struct CmdState {
    /* 0x0 */ s16 step;
    /* 0x2 */ s16 held;
    /* 0x4 */ s16 missed;
    /* 0x6 */ s16 total;
} CmdState;

/* The same for the commands of a combo, see cmdUpdate. */
typedef struct ComboState {
    /* 0x0 */ s16 pos;
    /* 0x2 */ s16 count;
    /* 0x4 */ s16 input;
    /* 0x6 */ s16 limit;
    /* 0x8 */ s16 value;
} ComboState;

/* The buttons of the last frames. */
typedef struct ChrInput {
    /* 0x00 */ u32 on[16]; /* frames each button is held */
    /* 0x40 */ u32 off[16]; /* frames since each button was pressed */
    /* 0x80 */ u32 idle;
    /* 0x84 */ u32 count; /* frames since inputResetGuard */
    /* 0x88 */ u16 buf[16]; /* ring of the last inputs */
    /* 0xA8 */ s16 head;
    /* 0xAA */ s16 tail;
    /* 0xAC */ s16 bufIdle;
} ChrInput;

/* What one form of a character uses: human, (unused), beast, hyper beast. */
typedef struct ChrForm {
    /* 0x00 */ u32 flags; /* chrSetForm adds them to formFlags */
    /* 0x04 */ Model *model;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ struct ArObj *motion;
    /* 0x10 */ struct F7Set *hitSetA;
    /* 0x14 */ struct F7Set *hitSetB;
    /* 0x18 */ struct F7Set *bodySet;
    /* 0x1C */ s32 recovery; /* chrSetForm: recoverRate is 0x100 divided by it */
    /* 0x20 */ s32 weight;
    /* 0x24 */ s32 motionRate;
    /* 0x28 */ s32 attackScale;
    /* 0x2C */ s32 damageScale;
} ChrForm;

/* A fighter. chrCreate makes it, in the memory of its script task. */
typedef struct Chr {
    /* 0x000 */ u32 chrState;
    /* 0x004 */ s32 index;
    /* 0x008 */ s32 step;
    /* 0x00C */ s32 mode;
    /* 0x010 */ s32 control;
    /* 0x014 */ s32 playerId;
    /* 0x018 */ s32 type;
    /* 0x01C */ s32 body;
    /* 0x020 */ s32 form;
    /* 0x024 */ s32 loseCount;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ struct GStPlayer *player;
    /* 0x030 */ u8 *script;
    /* 0x034 */ u8 *enemyScript;
    /* 0x038 */ struct Chr *enemy;
    /* 0x03C */ struct B87130_E *cpu;
    /* 0x040 */ s32 *voices; /* numbers of its sounds */
    /* 0x044 */ ChrForm forms[4];
    /* 0x104 */ ChrForm *curForm;
    /* 0x108 */ Model *model;
    /* 0x10C */ struct ArObj *motion;
    /* 0x110 */ f32 rateFrom;
    /* 0x114 */ f32 rateTo;
    /* 0x118 */ f32 rateScale;
    /* 0x11C */ u32 chrFlags;
    /* 0x120 */ u32 actionFlags;
    /* 0x124 */ u32 stateFlags;
    /* 0x128 */ u32 moveSetFlags;
    /* 0x12C */ u32 attackFlags;
    /* 0x130 */ u32 damageFlags;
    /* 0x134 */ u32 effectFlags;
    /* 0x138 */ u32 flags138;
    /* 0x13C */ s32 attackActive;
    /* 0x140 */ s32 damageActive;
    /* 0x144 */ s16 hitCount;
    /* 0x146 */ s16 addedHits;
    /* 0x148 */ struct F7Set *hitSetA;
    /* 0x14C */ struct F7Set *hitSetB;
    /* 0x150 */ struct F7Set *bodySet;
    /* 0x154 */ f32 groundY;
    /* 0x158 */ f32 wallPos[3]; /* beside the wall last touched */
    /* 0x164 */ u8 pad164[4];
    /* 0x168 */ f32 wallDir[3]; /* away from that wall */
    /* 0x174 */ u8 pad174[4];
    /* 0x178 */ s32 wallAngle; /* wallDir against the last movement */
    /* 0x17C */ f32 pos[3];
    /* 0x188 */ u8 pad188[4];
    /* 0x18C */ s32 angle;
    /* 0x190 */ s32 modelAngle;
    /* 0x194 */ s32 centerAngle;
    /* 0x198 */ f32 centerDist;
    /* 0x19C */ s32 angleDiff;
    /* 0x1A0 */ s32 enemyPitch;
    /* 0x1A4 */ f32 enemyDist;
    /* 0x1A8 */ f32 heightDiff;
    /* 0x1AC */ u32 moveFlags;
    /* 0x1B0 */ s32 moveDir;
    /* 0x1B4 */ f32 moveSpeed;
    /* 0x1B8 */ f32 moveAccel;
    /* 0x1BC */ f32 speedY;
    /* 0x1C0 */ f32 accelY;
    /* 0x1C4 */ s32 jumpDir;
    /* 0x1C8 */ f32 jumpSpeed;
    /* 0x1CC */ f32 jumpAccel;
    /* 0x1D0 */ s32 damageDir;
    /* 0x1D4 */ f32 damageSpeed;
    /* 0x1D8 */ f32 damageBrake;
    /* 0x1DC */ s32 turnDir;
    /* 0x1E0 */ f32 turnSpeed;
    /* 0x1E4 */ f32 unk1E4;
    /* 0x1E8 */ s32 turnTime;
    /* 0x1EC */ f32 move[3]; /* this frame's movement */
    /* 0x1F8 */ f32 unk1F8;
    /* 0x1FC */ f32 lastMove[3]; /* how far the model really moved */
    /* 0x208 */ f32 unk208;
    /* 0x20C */ s32 turnDelta;
    /* 0x210 */ u8 pad210[8];
    /* 0x218 */ s32 rate;
    /* 0x21C */ s32 action;
    /* 0x220 */ s32 oldAction;
    /* 0x224 */ s32 nextAction;
    /* 0x228 */ s32 pendingAction;
    /* 0x22C */ s32 throwAction;
    /* 0x230 */ s32 attack;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ s32 actionTime;
    /* 0x23C */ s32 shownDamage; /* follows fixedDamage by one a frame */
    /* 0x240 */ s32 damage;
    /* 0x244 */ s32 fixedDamage;
    /* 0x248 */ s32 recoverRate;
    /* 0x24C */ s32 recoverCount; /* a beast recovers one for each 0x100 */
    /* 0x250 */ s32 maxLife;
    /* 0x254 */ s32 pendingDamage;
    /* 0x258 */ s32 addedDamage;
    /* 0x25C */ s32 lastDamage;
    /* 0x260 */ s32 beast;
    /* 0x264 */ s32 pendingBeast;
    /* 0x268 */ s32 attackTime;
    /* 0x26C */ s32 attackEnd;
    /* 0x270 */ s32 attackDelay;
    /* 0x274 */ s32 attackAfter;
    /* 0x278 */ s32 attackDir;
    /* 0x27C */ s32 attackPower;
    /* 0x280 */ s32 attackAngle;
    /* 0x284 */ s32 attackStun;
    /* 0x288 */ s32 comboDecay;
    /* 0x28C */ s32 reversalDelay;
    /* 0x290 */ s32 reversalTime;
    /* 0x294 */ s32 guardTime;
    /* 0x298 */ s32 downTime;
    /* 0x29C */ s32 damageTime;
    /* 0x2A0 */ s32 ukemiTime;
    /* 0x2A4 */ s32 cancelTime;
    /* 0x2A8 */ s32 getTime;
    /* 0x2AC */ s32 leverTime;
    /* 0x2B0 */ s32 throwTime;
    /* 0x2B4 */ s32 etcTime;
    /* 0x2B8 */ s32 guardCount;
    /* 0x2BC */ ChrInput input;
    /* 0x36C */ u16 padPrev;
    /* 0x36E */ u16 padHeld;
    /* 0x370 */ u16 padPressed;
    /* 0x372 */ u16 padNew; /* padPressed before anything is taken out of it */
    /* 0x374 */ u16 padReleased;
    /* 0x376 */ u16 padRecent;
    /* 0x378 */ u16 padRepeat;
    /* 0x37A */ u16 padHolding;
    /* 0x37C */ CmdState cmdStates[48];
    /* 0x4FC */ struct CmdEntry *cmds;
    /* 0x500 */ u32 spAtkFlags;
    /* 0x504 */ s16 spAtkPriority;
    /* 0x506 */ s16 spAtkTime;
    /* 0x508 */ ComboState comboStates[64];
    /* 0x788 */ u32 *cmdScript;
    /* 0x78C */ u8 pad78C[4];
    /* 0x790 */ s16 comboPower;
    /* 0x792 */ s16 history[16];
    /* 0x7B2 */ s16 values[16];
    /* 0x7D2 */ s16 comboStep;
    /* 0x7D4 */ s16 comboCount;
    /* 0x7D6 */ s16 bufferedStep;
    /* 0x7D8 */ u32 throwFlags;
    /* 0x7DC */ s16 throwPriority;
    /* 0x7DE */ s16 throwInputTime;
    /* 0x7E0 */ f32 throwDist;
    /* 0x7E4 */ s16 throwIndex;
    /* 0x7E6 */ s16 caughtBy; /* throwPriority of the enemy whose throw hit */
    /* 0x7E8 */ u32 jpAtkFlags;
    /* 0x7EC */ s16 jpAtkPriority;
    /* 0x7EE */ s16 jpAtkTime;
    /* 0x7F0 */ f32 jpAtkDist;
    /* 0x7F4 */ s32 trailKind; /* -1: none */
    /* 0x7F8 */ s32 trailStart;
    /* 0x7FC */ s32 trailEnd;
    /* 0x800 */ s32 trailLength;
    /* 0x804 */ s32 voice;
    /* 0x808 */ s32 voiceTime;
    /* 0x80C */ s32 damageVoice;
    /* 0x810 */ s32 attackVoice;
    /* 0x814 */ s32 attackVoiceTime;
    /* 0x818 */ u32 formFlags;
    /* 0x81C */ s32 weight;
    /* 0x820 */ s32 motionRate;
    /* 0x824 */ s32 attackScale;
    /* 0x828 */ s32 damageScale;
} Chr; /* 0x82C */

typedef struct Player8003B800 { u16 flags; s16 f2; s16 index; s16 state; s32 f8; s32 color; s32 f10; s32 playTime; s32 stateTime; u8 pad1C[0x154]; } Player8003B800;

void playerLose(s32 arg0, s32 arg1);
void playerLeave(void *arg0, s32 arg1);
void playerDraw(void *arg0, int arg1);
void playerUpdate(Player8003B800 *p);
void chrInitWork(Chr *p, s16 *q, u8 *script, s32 unused3);
void *chrCreateForPlayer(s16 *arg0, s32 arg1);
void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void chrInitRound(Chr *p, s32 arg1);
void chrUpdateInput(); /* no parameter list: callers pass different arguments */
void chrUpdateAction(); /* no parameter list: callers pass different arguments */
void chrUpdateMotion(); /* no parameter list: callers pass different arguments */
void chrUpdateModel(Chr *p, s32 arg1);
void chrUpdateContact(); /* no parameter list: callers pass different arguments */
void fn_8003D618(); /* no parameter list: callers pass different arguments */

#endif
