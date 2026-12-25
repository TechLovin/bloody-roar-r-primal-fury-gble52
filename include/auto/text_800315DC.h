#ifndef AUTO_TEXT_800315DC_H
#define AUTO_TEXT_800315DC_H

#include "common.h"

typedef struct F7Ent800315DC {
    u32 flags;
    void *ptr;
    s32 id;
    s32 mtx2;
    f32 offset[3]; /* relative to the joint */
    f32 depth;
    f32 prevPos[3];
    f32 radius;
    f32 pos[3];
    f32 blend;
} F7Ent800315DC;
typedef struct F7Set800315DC { char pad[0x34]; s32 count; char *tbl; F7Ent800315DC *ents; } F7Set800315DC;
typedef struct Fighter {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u32 form;
    /* 0x024 */ u8 pad24[0x4C];
    /* 0x070 */ s32 damageScale0;
    /* 0x074 */ u8 pad74[0xA8];
    /* 0x11C */ u32 chrFlags;
    /* 0x120 */ u32 actionFlags;
    /* 0x124 */ u32 stateFlags;
    /* 0x128 */ u32 moveSetFlags;
    /* 0x12C */ u32 attackFlags;
    /* 0x130 */ u32 damageFlags;
    /* 0x134 */ u32 effectFlags;
    /* 0x138 */ u8 pad138[4];
    /* 0x13C */ s32 attackActive;
    /* 0x140 */ s32 damageActive;
    /* 0x144 */ s16 hitCount;
    /* 0x146 */ s16 addedHits;
    /* 0x148 */ F7Set800315DC *hitSet;
    /* 0x14C */ u8 pad14C[0x44];
    /* 0x190 */ s32 modelAngle;
    /* 0x194 */ u8 pad194[8];
    /* 0x19C */ s32 angleDiff;
    /* 0x1A0 */ u8 pad1A0[4];
    /* 0x1A4 */ f32 enemyDist;
    /* 0x1A8 */ u8 pad1A8[0x14];
    /* 0x1BC */ f32 speedY;
    /* 0x1C0 */ f32 accelY;
    /* 0x1C4 */ u8 pad1C4[4];
    /* 0x1C8 */ f32 jumpSpeed;
    /* 0x1CC */ u8 pad1CC[4];
    /* 0x1D0 */ s32 damageDir;
    /* 0x1D4 */ f32 damageSpeed;
    /* 0x1D8 */ f32 damageBrake;
    /* 0x1DC */ u8 pad1DC[0x78];
    /* 0x254 */ s32 pendingDamage;
    /* 0x258 */ u8 pad258[0xC];
    /* 0x264 */ s32 pendingBeast;
    /* 0x268 */ u8 pad268[0x10];
    /* 0x278 */ s32 attackDir;
    /* 0x27C */ s32 attackPower;
    /* 0x280 */ s32 attackAngle;
    /* 0x284 */ s32 attackStun;
    /* 0x288 */ s32 comboDecay;
    /* 0x28C */ u8 pad28C[8];
    /* 0x294 */ s32 guardTime;
    /* 0x298 */ s32 downTime;
    /* 0x29C */ s32 damageTime;
    /* 0x2A0 */ s32 ukemiTime;
    /* 0x2A4 */ u8 pad2A4[0xCA];
    /* 0x36E */ u16 padHeld;
    /* 0x370 */ u8 pad370[0x4A8];
    /* 0x818 */ u32 formFlags;
    /* 0x81C */ s32 weight;
    /* 0x820 */ u8 pad820[4];
    /* 0x824 */ s32 attackScale;
    /* 0x828 */ s32 damageScale;
} Fighter;

void hitSpeedUki(Fighter *a, Fighter *b);
void hitSpeedKoro(Fighter *a, Fighter *b);
void hitSpeedButt(Fighter *a, Fighter *b);
void hitSpeedTata(Fighter *a, Fighter *b);
s32 hitAddShape(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3);
s32 hitAddShape2(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0);
s32 hitHasJoint(Fighter *obj, s32 id);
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
