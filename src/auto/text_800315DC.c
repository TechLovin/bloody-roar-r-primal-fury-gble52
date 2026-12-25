/* 0x800315DC-0x80036294. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct HitTimer { u8 pad0[0x60]; s32 active; s32 time; s32 unk68; } HitTimer;

#define PLAYER_IS_DOWN(p) \
    (((*(u32 *)((p) + 0x120) & 0x30000) && !(*(u32 *)((p) + 0x120) & 0x08000000)) != 0)
#define PLAYER_IS_OPEN(p) \
    ((!(*(u32 *)((p) + 0x124) & 0x80) || (*(u32 *)((p) + 0x124) & 0x80000000)) != 0)
#define PLAYER_IS_INVINCIBLE(p) \
    ((*(u32 *)((p) + 0x120) & 0x40000) || ((PLAYER_IS_DOWN(p) && PLAYER_IS_OPEN(p)) != 0))

static inline void vec_blendXYZ(f32 *x, f32 *y, f32 *z, f32 *from, f32 t) {
    *x = t * (*x - from[0]) + from[0];
    *y = t * (*y - from[1]) + from[1];
    *z = t * (*z - from[2]) + from[2];
}

static inline void vec_scaleXYZ(f32 *x, f32 *y, f32 *z, f32 scale) {
    *x = *x * scale;
    *y = *y * scale;
    *z = *z * scale;
}

static inline void vec_copy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline void vec_lerpXYZ(f32 *x, f32 *y, f32 *z, f32 *from, f32 *to, f32 t) {
    *x = t * (to[0] - from[0]) + from[0];
    *y = t * (to[1] - from[1]) + from[1];
    *z = t * (to[2] - from[2]) + from[2];
}

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct BtlObj { u8 pad0[0x38]; struct BtlObj *other; u8 pad3C[0xE4]; u32 actionFlags; u32 stateFlags; u8 pad128[4]; u32 attackFlags; s32 damageFlags; u8 pad134[0x10]; s16 hitCount; s16 addedHits; u8 pad148[0x134]; s32 attackPower; } BtlObj;
extern void fightCamShake(s32, s32);
extern void *hitMarkCreate(s32, f32 *, f32 *, f32, f32, f32);

static inline s32 hitAddShape2_idx(s16 *p, s32 i) {
    s32 r;
    if (p == NULL) {
        r = -1;
    } else if (*p <= 0) {
        r = -1;
    } else if (i >= *p) {
        r = -1;
    } else {
        r = i;
    }
    return r;
}

static inline void *getJointMtx(u8 *model, s32 idx) {
    return *(u8 **)(*(u8 **)(model + 0x38) + idx * 0xB4 + 0xA8) + 0x44;
}

extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern s32 colTestSet(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
void chrDisableAttack(void *);
typedef struct F7Ent {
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
} F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
typedef struct F7JObj { u8 pad0[0x44]; f32 mtx[12]; } F7JObj;
typedef struct F7Joint { u8 pad0[0xA8]; F7JObj *jobj; u8 padAC[8]; } F7Joint;
typedef struct { char pad[0x12C]; u32 attackFlags; } Unk31AF4A;
typedef struct { char pad0[0x120]; u32 actionFlags; u32 stateFlags; char pad1[0x8]; u32 damageFlags; char pad2[0x138]; s32 attackEnd; s32 attackDelay; } Unk31AF4B;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
extern char btlHitWork[];
typedef struct GStStage { u8 pad0[0x48]; struct F7Set *sets[2]; } GStStage;
typedef struct GStRoom { u8 pad0[0x2C]; GStStage *stage; } GStRoom;
typedef struct GStPlayer { u8 pad0[0x2E]; s16 keptDamage; s16 keptForm; s16 keptBeast; u8 pad34[0x13C]; } GStPlayer;
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; u8 pad58[0x4C]; GStPlayer players[4]; GStRoom *room; u8 pad668[0x24]; s32 debugOn; } GSt;
extern GSt gameWork;
extern f32 *sinTable;
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern s16 optionData[];
void vecGetYaw(void *arg0);
extern f32 *sinTable;
extern f32 *sinTable;
extern s16 dbgOptions[];
s32 taskSendAll(s32 arg0);
s32 dbgPrintf(const char *fmt, ...);
void modelMove(u8 *arg0, f32 *arg1);
void modelShiftJoints(char *arg0);
void colSetEnable(s32 a0, s32 arg1);
void colSetChangeFlags(F7Set *a, s32 mode, s32 mask);
void colSetDraw(LstEnt *p0, s32 arg1);
void colListDraw(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3);
f32 colFindDeepest(LstHead *arg0, void *arg1);
f32 colSumPush(LstHead *arg0);
void *colTestShape(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4);
s32 colTestSet(void *list_, s32 arg1, s32 *a2);
void chrRumble(void *arg0, int arg1, int arg2);
extern s32 hitHasJoint();
extern s16 optionData[];
extern s16 dbgOptions[];
extern s32 taskSendAll(s32);

static inline F7Ent *getHitEnt(u8 *obj, s32 i) {
    return &(*(F7Set **)(obj + 0x148))->ents[i];
}

static inline f32 getHitBlend(F7Ent *e) {
    return e->blend;
}

static inline s16 *getJointTable(u8 *model) {
    return *(s16 **)(model + 0x24);
}

static inline F7Joint *getJoint(u8 *model, s32 idx) {
    return &(*(F7Joint **)(model + 0x38))[idx];
}

extern void PSMTXMultVec(void *, f32 *, f32 *);

static inline u8 *getModel(u8 *obj) {
    return *(u8 **)(obj + 0x108);
}

/* Quarter-wave table lookups; the angle is in table steps. */
static inline f32 Btl_Sin(s32 angle) {
    return sinTable[angle & 0x3FFF];
}

static inline f32 Btl_Cos(s32 angle) {
    return sinTable[(angle + 0x1000) & 0x3FFF];
}

/* The fighter fields that resolving a hit reads and writes. */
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
    /* 0x148 */ F7Set *hitSet;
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

void hitSpeedUki(Fighter *a, Fighter *b) {
    s32 angle = __abs(a->attackAngle);
    angle &= 0xFFFF;
    angle = angle * 6 / 8 + 0x2000;
    angle = angle * (0x41 - a->hitCount) / 64;
    b->damageBrake = 0.9375f;
    b->damageSpeed = 0.0f;
    b->accelY = -0.048828125f;
    b->speedY = 1.015625 * -sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
    b->jumpSpeed = 0.390625 * -sinTable[((angle + 2) >> 2) & 0x3FFF];
    if ((a->form & 0xF0) && (a->attackFlags & 0x480000)) {
        b->speedY = 320.0f * b->speedY / 256.0f;
    }
    b->speedY = (4800.0f * b->speedY) / (f32)(b->weight + 0xFA0);
    b->jumpSpeed = (4800.0f * b->jumpSpeed) / (f32)(b->weight + 0xFA0);
}

void hitSpeedKoro(Fighter *a, Fighter *b) {
    s32 idx;
    s32 angle = __abs(a->attackAngle);
    angle &= 0xFFFF;
    idx = angle / 2 + 0x4000;
    idx = idx * (0x41 - a->hitCount) / 64;
    b->damageBrake = 0.9375f;
    b->damageSpeed = 0.0f;
    b->accelY = -0.048828125f;
    idx = (idx + 2) >> 2;
    b->speedY = 0.625 * -sinTable[(idx + 0x1000) & 0x3FFF];
    b->speedY = (4800.0f * b->speedY) / (f32)(b->weight + 0xFA0);
    b->jumpSpeed = 0.0f;
}

void hitSpeedButt(Fighter *a, Fighter *b) {
    s32 angle = __abs(a->attackAngle);
    angle &= 0xFFFF;
    angle /= 4;
    angle += 0x3000;
    b->damageBrake = 0.9375f;
    b->damageSpeed = 0.0f;
    b->accelY = -0.048828125f;
    b->speedY = 1.25 * -sinTable[(u16)(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
    b->jumpSpeed = 2.5 * -sinTable[(u16)((angle + 2) >> 2) & 0x3FFF];
    if (a->form & 0xF0) {
        b->jumpSpeed = b->jumpSpeed - 2.5;
    }
    b->speedY = (4800.0f * b->speedY) / (f32)(b->weight + 0xFA0);
    b->jumpSpeed = (4800.0f * b->jumpSpeed) / (f32)(b->weight + 0xFA0);
}

void hitSpeedTata(Fighter *a, Fighter *b) {
    u32 idx;
    s32 angle = __abs(a->attackAngle);
    angle &= 0xFFFF;
    angle /= 4;
    b->damageBrake = 0.9375f;
    b->damageSpeed = 0.0f;
    b->accelY = -0.048828125f;
    idx = (angle + 2) >> 2;
    b->speedY = 1.25 * -sinTable[(idx + 0x1000) & 0x3FFF];
    b->jumpSpeed = 1.25 * -sinTable[idx & 0x3FFF];
    b->speedY = (4800.0f * b->speedY) / (f32)(b->weight + 0xFA0);
    b->jumpSpeed = (4800.0f * b->jumpSpeed) / (f32)(b->weight + 0xFA0);
}

s32 hitGetDirection(void *arg0, void *arg1) {
    s32 flags = *(s32 *)((u8 *)arg1 + 0x130) & 0xB0000000;
    s32 angle = *(s32 *)((u8 *)arg1 + 0x190);
    s32 sum;

    if (*(s32 *)((u8 *)arg0 + 0x280) == 0) {
        sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x19C);
    } else {
        sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x278);
        if (*(s32 *)((u8 *)arg1 + 0x124) & 0x400000) {
            if (__abs(((angle - sum - 0x8000) << 16) >> 16) < 0x4000 && __abs(*(s32 *)((u8 *)arg0 + 0x19C)) > 0x4000) {
                sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x19C);
                flags |= 0x800000;
            }
        } else {
            if (__abs(((angle - sum - 0x8000) << 16) >> 16) > 0x4000 && __abs(*(s32 *)((u8 *)arg0 + 0x19C)) > 0x4000) {
                sum = *(s32 *)((u8 *)arg0 + 0x190) + *(s32 *)((u8 *)arg0 + 0x19C);
            }
        }
    }
    angle = ((angle - sum - 0x8000) << 16) >> 16;
    if (angle < 0) {
        flags |= 4;
    } else {
        flags |= 8;
    }
    if (__abs(angle) < 0x1555) {
        flags |= 1;
    } else if (__abs(angle) > 0x4E38) {
        flags |= 2;
    }
    return flags;
}

s32 hitGetDamageScale(Unk31AF4A *arg0, Unk31AF4B *arg1) {
    u32 temp_r5 = arg1->damageFlags;
    s32 var_r6 = 0x80;
    u32 temp_r3;
    u32 temp_r7 = arg0->attackFlags;
    if ((temp_r5 & 0x20000000) || (!(arg1->stateFlags & 0x20000000) && (temp_r5 & 0x10000000))) {
        var_r6 = 0x99;
        arg1->damageFlags |= 0x08000000;
    }
    if (arg1->actionFlags & 0x80000000) {
        if (arg1->attackDelay != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->damageFlags |= 0x08000000;
        } else if (arg1->attackEnd != 0) {
            var_r6 = (var_r6 * 0x99) / 128;
            arg1->damageFlags |= 0x08000000;
        } else {
            var_r6 = (var_r6 << 7) / 128;
        }
    }
    temp_r3 = arg1->actionFlags;
    if ((temp_r3 & 0x20) && (temp_r7 & 0x40) && !(temp_r3 & 0x10)) {
        return (var_r6 << 8) / 128;
    }
    if (arg1->damageFlags & 2) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 & 8) {
        return (var_r6 * 0x99) / 128;
    }
    if (temp_r3 == 0x402) {
        return (var_r6 * 0x99) / 128;
    }
    return var_r6;
}

s32 hitIsPossible(u8 *arg0, u8 *arg1) {
    u32 a;
    u32 b;
    if (*(s32 *)(arg0 + 0x284) == 0) {
        return 0;
    }
    if (*(s32 *)(arg0 + 0x13C) == -1) {
        return 0;
    }
    if (*(u32 *)(arg0 + 0x818) & 0x800000) {
        if (*(u32 *)(arg0 + 0x7D8) & 0x8000) {
            return 0;
        }
        if ((*(u32 *)(arg1 + 0x120) & 0x10008000) && *(s32 *)(arg1 + 0x238) <= *(s32 *)(arg1 + 0x218)) {
            return 0;
        }
    }
    if (*(s32 *)(arg1 + 0x140) == -1) {
        return 0;
    }
    if (*(u32 *)(arg1 + 0x128) & 4) {
        return 0;
    }
    a = *(u32 *)(arg0 + 0x12C);
    b = *(u32 *)(arg1 + 0x120);
    if ((a & 0x2000000) && (*(u32 *)(arg1 + 0x124) & 0x80000000)) {
        return 0;
    }
    if (a & 0x80) {
        if ((b & 0x20) && !(b & 0x10)) {
            return 0;
        }
    } else if (a & 0x40) {
        if (b & 0x4000) {
            return 0;
        }
    } else if (a & 0x100) {
        if (b & 0x10) {
            return 0;
        }
        if (b & 0x20) {
            return 0;
        }
    }
    return 1;
}

s32 hitAddShape(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    s32 i;
    s32 ret = -1;
    f32 *offset;
    f32 *pos;
    s16 *map;
    s16 *table;
    s32 joint;
    s32 idx;

    for (i = 0; i < 20; i++) {
        F7Ent *e = &(*(F7Set **)(arg0 + 0x148))->ents[i];
        if (e->flags & 3) {
            u8 *model = getModel(arg0);
            f32 v[3];

            if (**(u32 **)(arg0 + 0x10C) & 4) {
                arg3[2] *= -1.0f;
                map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x28);
            } else {
                map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x24);
            }
            if (arg2 < map[0]) {
                joint = map[arg2 + 1];
            } else {
                joint = arg2;
            }
            table = *(s16 **)(model + 0x24);
            if (table == NULL) {
                idx = -1;
            } else if (*table <= 0) {
                idx = -1;
            } else if (joint >= *table) {
                idx = -1;
            } else {
                idx = joint;
            }
            if (idx >= 0) {
                if (arg1 != 0) {
                    e->flags = 0x1004;
                } else {
                    e->flags = 8;
                }
                e->ptr = sysWork;
                e->mtx2 = 0;
                offset = e->offset;
                offset[0] = arg3[0];
                offset[1] = arg3[1];
                offset[2] = arg3[2];
                v[0] = arg3[0];
                v[1] = arg3[1];
                v[2] = arg3[2];
                pos = e->pos;
                PSMTXMultVec(getJoint(model, idx)->jobj->mtx, v, pos);
                e->prevPos[0] = pos[0];
                e->prevPos[1] = pos[1];
                e->prevPos[2] = pos[2];
                e->radius = arg3[3];
                e->id = arg2;
                ret = arg2;
                break;
            }
        }
    }
    return ret;
}

s32 hitAddShape2(u8 *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0) {
    F7Ent *e;
    s32 i;
    u8 *model;
    s32 ret = -1;
    f32 *offset;
    f32 *pos;
    s16 *map;
    s16 *table;
    s32 joint;
    s32 joint2;
    s32 idx;
    s32 idx2;
    f32 v[4];
    f32 w[4];

    for (i = 0; i < 20; i++) {
        e = &(*(F7Set **)(arg0 + 0x148))->ents[i];
        if (e->flags & 3) {
            model = *(u8 **)(arg0 + 0x108);
            if (**(u32 **)(arg0 + 0x10C) & 4) {
                arg3[2] *= -1.0f;
                map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x28);
            } else {
                map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x24);
            }
            if (arg2 < map[0]) {
                joint = map[arg2 + 1];
            } else {
                joint = arg2;
            }
            if (arg4 < map[0]) {
                joint2 = map[arg4 + 1];
            } else {
                joint2 = arg4;
            }
            table = *(s16 **)(model + 0x24);
            idx = hitAddShape2_idx(table, joint);
            if (idx >= 0) {
                idx2 = hitAddShape2_idx(table, joint2);
                if (idx2 >= 0) {
                    if (arg1 != 0) {
                        e->flags = 0x1004;
                        e->ptr = sysWork;
                        e->mtx2 = 0;
                        offset = e->offset;
                        offset[0] = arg3[0];
                        offset[1] = arg3[1];
                        offset[2] = arg3[2];
                        v[0] = arg3[0];
                        v[1] = arg3[1];
                        v[2] = arg3[2];
                        pos = e->pos;
                        PSMTXMultVec(getJoint(model, idx)->jobj->mtx, v, pos);
                        e->prevPos[0] = pos[0];
                        e->prevPos[1] = pos[1];
                        e->prevPos[2] = pos[2];
                        e->radius = arg3[3];
                        e->id = arg2;
                        ret = arg2;
                        break;
                    } else {
                        e->flags = 0x20000008;
                        e->ptr = sysWork;
                        e->mtx2 = idx2;
                        offset = e->offset;
                        offset[0] = arg3[0];
                        offset[1] = arg3[1];
                        offset[2] = arg3[2];
                        v[0] = arg3[0];
                        v[1] = arg3[1];
                        v[2] = arg3[2];
                        PSMTXMultVec(getJoint(model, idx2)->jobj->mtx, v, w);
                        PSMTXMultVec(getJoint(model, idx)->jobj->mtx, v, v);
                        e->pos[0] = farg0 * (v[0] - w[0]) + w[0];
                        e->pos[1] = farg0 * (v[1] - w[1]) + w[1];
                        e->pos[2] = farg0 * (v[2] - w[2]) + w[2];
                        e->prevPos[0] = e->pos[0];
                        e->prevPos[1] = e->pos[1];
                        e->prevPos[2] = e->pos[2];
                        e->blend = farg0;
                        e->radius = arg3[3];
                        e->id = arg2;
                        ret = arg2;
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

s32 hitHasJoint(Fighter *obj, s32 id) {
    s32 i;
    for (i = 0; i < 20; i++) {
        F7Ent *e = &obj->hitSet->ents[i];
        if ((e->flags & 3) == 0 && e->id == id) {
            return 1;
        }
    }
    return 0;
}

void hitUpdatePositions(u8 *arg0, s32 arg1) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    F7Ent *e;
    f32 *py;
    f32 *pz;
    s32 i;
    u8 *model;
    s16 *map;
    s32 idx;
    f32 v[3];
    f32 w[3];
    s32 joint;

    model = *(u8 **)(arg0 + 0x108);
    if (**(u32 **)(arg0 + 0x10C) & 4) {
        map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x28);
    } else {
        map = *(s16 **)(*(u8 **)(arg0 + 0x10C) + 0x24);
    }
    for (i = 0; i < 20; i++) {
        e = &(*(F7Set **)(arg0 + 0x148))->ents[i];
        if (!(e->flags & 3)) {
            s32 id = e->id;
            if (id < map[0]) {
                joint = map[id + 1];
            } else {
                joint = id;
            }
            idx = hitAddShape2_idx(getJointTable(model), joint);
            if (idx >= 0) {
                py = &e->pos[1];
                pz = &e->pos[2];
                vec_copy(e->prevPos, e->pos);
                vec_copy(v, e->offset);
                if (e->flags & 0x20000000) {
                    PSMTXMultVec(getJointMtx(model, e->mtx2), v, w);
                    PSMTXMultVec(getJointMtx(model, idx), v, v);
                    vec_lerpXYZ(&e->pos[0], py, pz, w, v, getHitBlend(e));
                } else {
                    PSMTXMultVec(getJointMtx(model, idx), v, e->pos);
                }
            }
        }
    }
}

void hitGetCenter(u8 *arg0, f32 *arg1) {
    f32 *y = &arg1[1];
    f32 *z = &arg1[2];
    f32 cnt = 0.0f;
    s32 i;
    arg1[0] = 0.0f;
    arg1[1] = 0.0f;
    arg1[2] = 0.0f;
    for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
        F7Ent *e = &((F7Set *)arg0)->ents[i];
        if ((e->flags & 3) == 0 && *(f32 *)((u8 *)e + 0x1C) > 0.0f) {
            arg1[0] += ((f32 *)e->ptr)[3];
            arg1[1] += ((f32 *)e->ptr)[7];
            arg1[2] += ((f32 *)e->ptr)[11];
            cnt += 1.0f;
        }
    }
    vec_scaleXYZ(arg1, y, z, 1.0f / cnt);
}

s32 hitTest(u8 *arg0, u8 *arg1, f32 *arg2) {
    u32 ret = PLAYER_IS_INVINCIBLE(arg1);
    u32 m = *(u32 *)(arg0 + 0x12C) & 0x1000;
    F7Set *set;
    s32 i;
    f32 center[3];

    arg2[3] = 0.0f;
    if (ret != 0 && m == 0) {
        return 0;
    }
    for (i = 0; i < (set = *(F7Set **)(arg0 + 0x148))->count; i++) {
        F7Ent *e = &set->ents[i];
        if (e->flags & 3) {
            continue;
        }
        if (e->flags & 0x1000) {
            if (colTestShape((char *)set, i, 0x1000, 0, (LstHead *)(btlHitWork + 0x18))) {
                ((HitTimer *)sysWork)->active = 1;
                ((HitTimer *)sysWork)->time = *(s32 *)(arg0 + 0x81C) / 20;
                ((HitTimer *)sysWork)->unk68 = 1;
                if (((HitTimer *)sysWork)->time != 0) {
                    taskSendAll(0x200);
                }
            }
        } else if (e->radius < 0.0f) {
            if (!(*(u32 *)(arg1 + 0x124) & 0x40080) && *(f32 *)(arg0 + 0x1A4) < -e->radius) {
                arg2[0] = *(f32 *)(arg1 + 0x17C);
                arg2[1] = *(f32 *)(arg1 + 0x180);
                arg2[2] = *(f32 *)(arg1 + 0x184);
                return 4;
            }
        } else if (colTestSet(*(void **)(arg1 + 0x14C), (s32)set, (s32 *)e)) {
            f32 *y = &arg2[1];
            f32 *z = &arg2[2];
            arg2[0] = 0.5f * (e->prevPos[0] - e->pos[0]) + e->pos[0];
            arg2[1] = 0.5f * (e->prevPos[1] - e->pos[1]) + e->pos[1];
            arg2[2] = 0.5f * (e->prevPos[2] - e->pos[2]) + e->pos[2];
            hitGetCenter(*(u8 **)(arg1 + 0x14C), center);
            arg2[0] = 0.5f * (arg2[0] - center[0]) + center[0];
            *y = 0.5f * (*y - center[1]) + center[1];
            *z = 0.5f * (*z - center[2]) + center[2];
            arg2[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}

extern void lifeRecover(char *, s32);
extern void hitEffectGuard(void *, f32 *, s32, s32, s32);
extern void hitEffectCreate(void *, f32 *, s32, s32, s32);
extern void hitEffectSpark(void *, f32 *, s32, s32, s32);
extern void fn_8002AFE0(void *, f32 *, s32, s32, s32);

s32 hitApply(Fighter *a, Fighter *b, s32 scale, u32 hit, f32 *hitPos) {
    s32 damage;
    s32 power;
    u32 guard;
    u32 attack;
    u32 result;
    u32 react;
    s32 launch = 0;
    s32 ret;

    if (a->formFlags & 0x4000) {
        launch = 1;
    }
    react = b->damageFlags;
    attack = a->attackFlags;
    if ((a->formFlags & 0x100000) && (attack & 0x480000)) {
        attack &= ~0x400000;
        attack |= 0x80000;
        launch = 1;
    }
    if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x400)) {
        attack |= 0x200020;
    }
    if ((hit & 0xF) == 4) {
        a->attackPower = a->attackPower * (3000.0 - a->enemyDist) / 2000.0;
        if (a->attackPower >= 20) {
            attack |= 0x1000000;
        }
    }
    damage = a->attackPower * scale / 128;
    power = a->attackStun * scale / 128;
    if (a->formFlags & 0x800000) {
        if (a->attackActive == 0 || a->attackActive == -2) {
            a->attackActive = -2;
        }
        if (a->hitCount > 0) {
            damage = damage / 4;
        } else {
            damage = damage * 3 / 4;
        }
    } else {
        a->attackActive = -1;
    }
    if (a->formFlags & 0x1000) {
        power *= 2;
    }
    if ((a->formFlags & 0x2000) && (b->actionFlags & 0x800)) {
        power *= 2;
    }
    if (a->formFlags & 0x400000) {
        if (hitHasJoint(a, 0x10) || hitHasJoint(a, 0x11) || hitHasJoint(a, 0x13) || hitHasJoint(a, 0x14)) {
            damage = damage * 7 / 4;
        }
    }
    if (attack & 0x40) {
        react |= 0x10000;
    } else if (attack & 0x100) {
        react |= 0x40000;
    } else if (attack & 0x80) {
        react |= 0x20000;
    }
    result = 0;
    guard = 0;
    if (!(attack & 0x4000) && (b->stateFlags & 1)) {
        if (attack & 0x40) {
            if (b->stateFlags & 0x80) {
                if (!(b->stateFlags & 0x40000000)) {
                    guard = 0x42000000;
                }
            } else if (b->actionFlags & 0x10) {
                guard = 0x42000000;
            } else if (!(b->actionFlags & 0x20)) {
                if ((b->actionFlags & 1) && (attack & 0x80)) {
                    guard = 0x42000000;
                } else if ((b->actionFlags & 0x800000) && (b->padHeld & 8)) {
                    guard = 0x42000000;
                    b->actionFlags &= ~1;
                    b->actionFlags |= 0x10;
                }
            }
        } else if (attack & 0x80) {
            if (b->stateFlags & 0x80) {
                if (!(b->stateFlags & 0x40000000)) {
                    guard = 0x42000000;
                }
            } else if (!(b->actionFlags & 0x20)) {
                if (b->actionFlags & 1) {
                    guard = 0x42000000;
                } else if ((b->actionFlags & 0x800000) && !(b->padHeld & 8)) {
                    guard = 0x42000000;
                    b->actionFlags &= ~0x10;
                    b->actionFlags |= 1;
                }
            }
        } else if (attack & 0x100) {
            if (b->stateFlags & 0x80) {
                if (!(b->stateFlags & 0x40000000)) {
                    guard = 0x42000000;
                }
            } else if (!(b->actionFlags & 0x20)) {
                if (b->actionFlags & 1) {
                    guard = 0x42000000;
                } else if ((b->actionFlags & 0x800000) && !(b->padHeld & 8)) {
                    guard = 0x42000000;
                    b->actionFlags &= ~0x10;
                    b->actionFlags |= 1;
                }
            }
        }
        if ((b->stateFlags & 2) && (guard & 0x2000000)) {
            guard |= 4;
        }
        if ((b->formFlags & 0x8000) && !(guard & 4)) {
            attack &= ~0x20000;
        }
    }
    if ((attack & 0x20000) && !(guard & 4)) {
        if (!(guard & 0x2000000)) {
            react |= 0x80080;
        } else {
            react |= 0x100000;
            damage /= 2;
        }
        guard &= ~0x42000000;
    }
    if (guard == 0) {
        if (b->stateFlags & 0x20000000) {
            if (a->hitCount < 0xFF) {
                a->hitCount++;
            }
        } else {
            a->hitCount = 1;
        }
        if (a->hitCount > 1) {
            s32 decay = a->comboDecay;
            if (decay > 80) {
                decay = 80;
            }
            if (decay < 0) {
                decay = 0;
            }
            power = power * (100 - decay) / 100;
            damage = damage * (100 - decay) / 100;
            a->comboDecay += power;
        } else {
            a->comboDecay = a->attackPower;
        }
        b->damageSpeed = 0.1 * (100.0f * ((f32)(power * 0x60 + 0x800) / 32768.0f));
        guard = 0x24000000;
        damage = damage * a->attackScale / 256;
        if (a->formFlags & 0x10000) {
            damage = damage * b->damageScale0 / 256;
        } else {
            damage = damage * b->damageScale / 256;
        }
        if ((b->stateFlags & 0x20000000) && ((b->actionFlags & 0x100) || (react & 0x80000000))) {
            damage /= 2;
        } else if (!(b->actionFlags & 0x800) && (b->actionFlags & 0x8030000) && !(a->attackFlags & 0x1000)) {
            damage = damage * 3 / 4;
        }
        if (power < 1) {
            power = 1;
        }
        if (damage < 1) {
            damage = 1;
        }
        fightCamShake(power * 3 / 4, 4);
        b->pendingDamage = damage;
        if (a->formFlags & 0x80000) {
            lifeRecover((char *)a, damage / 3);
        }
        b->damageTime = power + 6;
        react &= ~0x70;
        if (b->damageTime < 16) {
            b->damageTime = 16;
        }
        b->ukemiTime = (b->damageTime - 5) << 8;
        if (b->damageTime > 26) {
            b->damageTime -= 26;
            react |= 0x40;
        } else if (b->damageTime > 21) {
            b->damageTime -= 21;
            react |= 0x20;
        } else {
            b->damageTime -= 16;
            react |= 0x10;
        }
        if (!(b->actionFlags & 0x800) && (b->actionFlags & 0x8030000)) {
            react |= 0x200080;
        } else if ((b->actionFlags & 0x800) || (b->stateFlags & 0x40000)) {
            react &= ~0x100000;
            if (attack & 0x80000) {
                if (b->actionFlags & 0x80) {
                    react |= 0x80880;
                } else {
                    react |= 0x80180;
                }
            } else if (attack & 0x4000000) {
                react |= 0x84080;
            } else if (attack & 0x1000000) {
                react |= 0x82080;
            } else if (attack & 0x200000) {
                react |= 0x80480;
            } else if (attack & 0x100000) {
                react |= 0x80880;
            } else if (attack & 0x400000) {
                react |= 0x80880;
            } else {
                react |= 0x80880;
            }
        } else if ((b->actionFlags & 0x100) || (react & 0x80000000) || launch != 0) {
            b->speedY = 0.0f;
            b->accelY = 0.0f;
            if (attack & 0x80000) {
                react |= 0x80180;
            } else if (attack & 0x400000) {
                react |= 0x80880;
            } else if (attack & 0x200000) {
                react |= 0x80480;
            } else if (attack & 0x1000000) {
                react |= 0x82080;
            } else if (attack & 0x4000000) {
                react |= 0x84080;
            } else if (attack & 0x100000) {
                react |= 0x80880;
            }
        } else {
            b->speedY = 0.0f;
            b->accelY = 0.0f;
            if (attack & 0x80000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        if (react & 0x80000) {
                            react |= 0x180;
                        } else {
                            react |= 0x80880;
                        }
                    }
                } else if (react & 0x8000000) {
                    react |= 0x180;
                } else if (react & 0x80000) {
                    react |= 0x180;
                } else {
                    react |= 0x80880;
                }
            } else if (attack & 0x400000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x880;
                    }
                } else if (react & 0x8000000) {
                    if (react & 0x80000) {
                        react |= 0x180;
                    } else {
                        react |= 0x80880;
                    }
                } else {
                    react |= 0x880;
                }
            } else if (attack & 0x200000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x480;
                    }
                } else if (react & 0x8000000) {
                    react |= 0x80480;
                } else {
                    react |= 0x480;
                }
            } else if (attack & 0x1000000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x2080;
                    }
                } else if (react & 0x8000000) {
                    react |= 0x82080;
                } else {
                    react |= 0x2080;
                }
            } else if (attack & 0x4000000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x4080;
                    }
                } else if (react & 0x8000000) {
                    react |= 0x84080;
                } else {
                    react |= 0x4080;
                }
            } else if (attack & 0x100000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x280;
                    }
                } else if (react & 0x8000000) {
                    react |= 0x280;
                } else {
                    react |= 0x280;
                }
            } else if (attack & 0x800000) {
                if (attack & 0x10000) {
                    if (react & 0x8000000) {
                        react |= 0x1080;
                    }
                } else if (react & 0x8000000) {
                    react |= 0x1080;
                } else {
                    react |= 0x1080;
                }
            } else if ((attack & 0x1000) && (b->actionFlags & 0x30000) && !(b->stateFlags & 0x80)) {
                react |= 0x200080;
            }
        }
        if (react & 0x100000) {
            react &= ~0x86D80;
        }
        b->damageDir = ((a->modelAngle + a->angleDiff) << 16) >> 16;
        if ((react & 0x80080) == 0x80080) {
            if (a->attackAngle == 0) {
                a->attackAngle = 0x4000;
            } else {
                b->damageDir = ((a->modelAngle + a->attackDir) << 16) >> 16;
            }
        }
        if (b->downTime >= 0) {
            if (react & 0x200000) {
                b->downTime /= 2;
            } else {
                b->downTime += power << 8;
                if (b->downTime > 0x12C00) {
                    b->downTime = 0x12C00;
                }
            }
        }
        if (!(a->form & 0xF0) && !(a->effectFlags & 0x8000)) {
            a->pendingBeast += a->attackPower * 60 / 2;
        }
        if (!(b->form & 0xF0)) {
            b->pendingBeast += b->pendingDamage * 60 / 3;
        } else {
            b->pendingBeast -= b->pendingDamage * 120;
        }
        ret = 3;
        if (react & 0x100000) {
            hitEffectGuard(b, hitPos, b->damageDir, a->attackAngle, power);
        } else {
            hitEffectCreate(b, hitPos, b->damageDir, a->attackAngle, power);
        }
        result |= 8;
    } else {
        b->damageDir = ((a->modelAngle + a->angleDiff) << 16) >> 16;
        if (a->attackAngle == 0) {
            a->attackAngle = 0x4000;
        }
        if (b->stateFlags & 0x40000000) {
            if (a->hitCount < 0xFF) {
                a->hitCount++;
            }
        } else {
            a->hitCount = 1;
        }
        b->damageSpeed = 0.1 * (100.0f * ((f32)(power * 0x60 + 0x800) / 32768.0f));
        if (attack & 0x20000) {
            fightCamShake(power * 3 / 2, 4);
        }
        if (a->form & 0xF0) {
            if (a->formFlags & 0x20000) {
                b->pendingDamage = -damage * 5 / 10;
            } else {
                b->pendingDamage = -damage / 10;
            }
        }
        if (guard & 4) {
            b->guardTime = power * 4 / 4 + 9;
            chrRumble(b, 0, b->guardTime / 2 + 5);
            if (b->guardTime < 13) {
                b->guardTime = 13;
            } else if (b->guardTime > 120) {
                b->guardTime = 120;
            }
            b->guardTime -= 12;
        } else {
            b->guardTime = power / 2 + 5;
            chrRumble(b, 0, b->guardTime / 2 + 5);
            if (b->guardTime < 10) {
                b->guardTime = 10;
            } else if (b->guardTime > 24) {
                b->guardTime = 24;
            }
            b->guardTime -= 2;
        }
        b->ukemiTime = 0;
        if (!(b->form & 0xF0)) {
            b->pendingBeast += a->attackPower * 60 / 8;
        } else {
            b->pendingBeast -= a->attackPower * 60 / 8;
        }
        if (b->actionFlags & 0x800) {
            b->speedY = 0.205078125f;
            b->accelY = -0.068359375f;
            b->speedY = 1000.0f * b->speedY / (f32)b->weight;
            if (a->form & 0xF0) {
                b->speedY = 3.0f * b->speedY / 2.0f;
            }
        }
        ret = 2;
        react &= ~0x70;
        if (power > 25) {
            react |= 0x40;
        } else if (power > 20) {
            react |= 0x20;
        } else {
            react |= 0x10;
        }
        if (react & 0x80000) {
            fn_8002AFE0(b, hitPos, b->damageDir, a->attackAngle, power);
        } else {
            hitEffectSpark(b, hitPos, b->damageDir, a->attackAngle, power);
        }
        result |= 0x20;
    }
    if (0.0f != b->damageSpeed) {
        b->damageBrake = 0.8125f;
    }
    if ((react & 0x100) || ((react & 0x800) && (react & 0x80000))) {
        hitSpeedUki(a, b);
    } else if ((react & 0x2000) && (react & 0x80000)) {
        hitSpeedKoro(a, b);
    } else if ((react & 0x400) && (react & 0x80000)) {
        hitSpeedButt(a, b);
    } else if ((react & 0x4000) && (react & 0x80000)) {
        hitSpeedTata(a, b);
    }
    if (b->chrFlags & 4) {
        b->damageSpeed *= 0.5f;
        b->jumpSpeed *= 0.5f;
    }
    if (0.0f != b->damageSpeed) {
        if (b->damageSpeed < 0.0f) {
            b->damageSpeed = 0.0f;
        }
        b->damageSpeed = 500.0f * b->damageSpeed / (f32)b->weight;
        if (b->damageSpeed > 7.5) {
            b->damageSpeed = 7.5f;
        }
    }
    if ((attack & 0x20000000) && (guard & 0x4000000)) {
        react |= 0x8000;
        b->damageSpeed = 0.0f;
    }
    if (a->attackAngle < -0xB6 && a->attackAngle > -0x7F49 && (guard & 0x4000000)) {
        b->jumpSpeed *= -1.0f;
    }
    b->damageFlags = react;
    b->stateFlags = (b->stateFlags & ~0x6000000) | guard;
    a->stateFlags |= result;
    return ret;
}

s32 hitApplyOffset(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 *arg4) {
    s32 temp;
    f32 f;

    temp = *(s32 *)(arg0 + 0x284) * arg2 / 128;
    *(s32 *)(arg1 + 0x1D0) = ((*(s32 *)(arg0 + 0x190) + *(s32 *)(arg0 + 0x19C)) << 16) >> 16;
    if (*(s32 *)(arg0 + 0x280) == 0) {
        *(s32 *)(arg0 + 0x280) = 0x4000;
    }
    *(s32 *)(arg0 + 0x130) |= 0x40000000;
    *(s32 *)(arg0 + 0x13C) = -1;
    chrRumble(arg0, 0, 0x1E);
    f = (f32)((temp << 7) + 0x500);
    *(f32 *)(arg1 + 0x1D4) = 0.1 * (100.0f * (f / 32768.0f));
    if (0.0f != *(f32 *)(arg1 + 0x1D4)) {
        *(f32 *)(arg1 + 0x1D8) = 0.8125f;
    }
    if (0.0f != *(f32 *)(arg1 + 0x1D4)) {
        if (*(f32 *)(arg1 + 0x1D4) < 0.0f) {
            *(f32 *)(arg1 + 0x1D4) = 0.0f;
        }
        *(f32 *)(arg1 + 0x1D4) = (500.0f * *(f32 *)(arg1 + 0x1D4)) / (f32)*(s32 *)(arg1 + 0x81C);
        if (*(f32 *)(arg1 + 0x1D4) > 7.5) {
            *(f32 *)(arg1 + 0x1D4) = 7.5f;
        }
    }
    return arg3;
}

void chrDisableAttack(void *arg0) {
    M2C_UNK colSetEnable(s32, M2C_UNK);
    colSetEnable(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

extern s32 wallPush(void *, f32 *);
extern s32 wallPushRingOut(void *);

#define F32_(p, o) (*(f32 *)((u8 *)(p) + (o)))

#define U32_(p, o) (*(u32 *)((u8 *)(p) + (o)))

typedef struct BtlObjC {
    u32 chrState;
    u8 pad4[0x34];
    struct BtlObjC *other;
    u8 pad3C[0xCC];
    u8 *model;
    u8 pad10C[0x14];
    u32 actionFlags;
    u32 stateFlags;
    u8 pad128[0xC];
    u32 effectFlags;
    u8 pad138[0x6C];
    f32 enemyDist;
  } BtlObjC;

static inline s32 fn_pairTest(BtlObjC *x, BtlObjC *y) {
    return (x->actionFlags & 0x40000000) && (y->actionFlags & 0x100000);
}

static inline void vec_scale(f32 *dst, f32 *src, f32 scale) {
    dst[0] = src[0] * scale;
    dst[1] = src[1] * scale;
    dst[2] = src[2] * scale;
}

typedef struct BtlVec {
    f32 x, y, z;
} BtlVec;

static inline void BtlVec_Scale(BtlVec *src, BtlVec *dst, f32 scale) {
    dst->x = src->x * scale;
    dst->y = src->y * scale;
    dst->z = src->z * scale;
}

/* Shorter components count as zero. The original's constant is this double, not 0.001f. */
#define BTL_VEC_EPSILON (0.01f / 10.0)

static inline f64 Btl_Abs(f64 x) {
    return __fabs(x);
}

/* btlHitWork */
typedef struct BtlHitWork {
    u8 pad0[0x18];
    LstHead hits;
} BtlHitWork;

/* sysWork */
typedef struct BtlHitInfo {
    u8 pad0[0x60];
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[0x864 - 0x6C];
    u32 *hitFlags;
    u8 pad868[0xF60 - 0x868];
    BtlVec hitDir;
} BtlHitInfo;

static inline f32 Btl_GetRootX(u8 *p) {
    return (*(f32 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4))[0x14];
}

static inline f32 Btl_GetRootY(u8 *p) {
    return (*(f32 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4))[0x18];
}

static inline f32 Btl_GetRootZ(u8 *p) {
    return (*(f32 **)(*(u8 **)(*(u8 **)(p + 0x108) + 0x38) + 0x2C4))[0x1C];
}

static inline BtlHitInfo *Btl_GetHitInfo(void) {
    return (BtlHitInfo *)sysWork;
}

static inline LstHead *Btl_GetHits(void) {
    return &((BtlHitWork *)btlHitWork)->hits;
}

static inline void BtlVec_Add(BtlVec *a, BtlVec *b, BtlVec *dst) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void BtlVec_Set(BtlVec *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 BtlVec_Length(BtlVec *v) {
    return PSVECMag(v);
}

static inline f32 BtlVec_Dot(BtlVec *a, BtlVec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void BtlVec_Normalize(BtlVec *v) {
    f32 len = PSVECMag(v);
    if (0.0f != len) {
        BtlVec_Scale(v, v, 1.0f / len);
    }
}

static inline void BtlVec_NormalizeTo(BtlVec *src, BtlVec *dst) {
    f32 len = BtlVec_Length(src);
    if (0.0f != len) {
        BtlVec_Scale(src, dst, 1.0f / len);
    }
}

/* Clears a body part's hit flag and looks its hits up again. */
static inline void *Btl_FindHits(u8 *p, s32 part, s32 mask) {
    *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C) + (part << 6)) &= ~1;
    return colTestShape(*(char **)(p + 0x150), part, mask, 0, (LstHead *)(btlHitWork + 0x18));
}

/* Btl_FindHits, with the work area that holds the hit list as an argument. */
static inline void *Btl_FindWorkHits(u8 *p, s32 part, s32 mask, BtlHitWork *work) {
    LstHead *hits = &work->hits;

    *(u32 *)(*(u8 **)(*(u8 **)(p + 0x150) + 0x3C) + (part << 6)) &= ~1;
    return colTestShape(*(char **)(p + 0x150), part, mask, 0, hits);
}

/* Sets the hit masks of both of the stage's hit sets. */
static inline void Btl_SetStageHitMasks(s32 a, s32 b) {
    GStRoom **room = &gameWork.room;

    colSetChangeFlags((*room)->stage->sets[0], a, 0x4000);
    colSetChangeFlags((*room)->stage->sets[0], b, 0x8000);
    colSetChangeFlags((*room)->stage->sets[1], a, 0x4000);
    colSetChangeFlags((*room)->stage->sets[1], b, 0x8000);
}

/* The part of a push distance that one of the two fighters takes. */
static inline f32 pushShare(f64 dist, f32 weight, f32 total) {
    return dist * (weight / total);
}

static inline void pushVec(BtlVec *dst, BtlVec *dir, f64 dist, f32 weight, f32 total) {
    dst->x = dir->x * pushShare(dist, weight, total);
    dst->y = dir->y * pushShare(dist, weight, total);
    dst->z = dir->z * pushShare(dist, weight, total);
}

static inline s32 fn_isPaired(BtlObjC *x, BtlObjC *y) {
    s32 paired = 1;
    if (!fn_pairTest(x, y)) {
        if (!fn_pairTest(y, x)) {
            paired = 0;
        }
    }
    return paired;
}

typedef struct BtlObjD {
    u8 pad0[0x38];
    struct BtlObjD *other;
    u8 pad3C[0xCC];
    u8 *model;
    u8 pad10C[0x14];
    u32 actionFlags;
    u32 stateFlags;
    u32 moveSetFlags;
    u8 pad12C[0x24];
    u8 *bodySet;
    u8 pad154[0x28];
    f32 pos[3];
    u8 pad188[0x694];
    s32 weight;
} BtlObjD;
void chrInitHit(void *arg0) {
    f32 stageGetGroundY(M2C_UNK);
    M2C_FIELD(arg0, s32 *, 0x13C) = -1;
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
    M2C_FIELD(arg0, s16 *, 0x144) = 0;
    M2C_FIELD(arg0, s16 *, 0x146) = 0;
    if (!(M2C_FIELD(arg0, s32 *, 0) & 4)) {
        M2C_FIELD(arg0, s32 *, 0x14C) = 0;
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
    }
    M2C_FIELD(arg0, f32 *, 0x154) = stageGetGroundY(0);
    colSetEnable(M2C_FIELD(arg0, s32 *, 0x148), 2);
}

void fn_80034204(void *arg0) {

}

#pragma push
#pragma dont_inline on
s32 hitUpdate(void *arg0_, s32 arg1) {
    f32 sp20[4];
    f32 sp10[4];
    s32 var_r31;
    s32 var_r30;
    s32 var_r29;
    s32 var_r28;
    u32 var_r27;
    u32 var_r26;
    BtlObj *other;
    BtlObj *arg0 = arg0_;

    other = arg0->other;
    if (arg0->actionFlags & 0x10000000) {
        arg0->stateFlags |= 0x40000000;
    }
    if (other->actionFlags & 0x10000000) {
        other->stateFlags |= 0x40000000;
    }
    if (arg0->actionFlags & 0x800000) {
        arg0->stateFlags |= 0x2002;
    }
    if (other->actionFlags & 0x800000) {
        other->stateFlags |= 0x2002;
    }
    hitUpdatePositions((u8 *)arg0, 0);
    hitUpdatePositions((u8 *)other, 0);
    var_r27 = hitIsPossible((u8 *)arg0, (u8 *)other);
    var_r26 = hitIsPossible((u8 *)other, (u8 *)arg0);
    if (var_r27 != 0) {
        other->damageFlags = hitGetDirection(arg0, other);
        var_r29 = hitGetDamageScale((void *)arg0, (void *)other);
        var_r31 = (arg0->attackPower * var_r29) / 128;
        var_r27 = hitTest((u8 *)arg0, (u8 *)other, sp20);
    }
    if (var_r26 != 0) {
        arg0->damageFlags = hitGetDirection(other, arg0);
        var_r28 = hitGetDamageScale((void *)other, (void *)arg0);
        var_r30 = (other->attackPower * var_r28) / 128;
        var_r26 = hitTest((u8 *)other, (u8 *)arg0, sp10);
    }
    if (var_r27 != 0 && var_r26 != 0) {
        if (arg0->attackFlags & 0x20000) {
            if (other->attackFlags & 0x20000) {
                var_r26 = 0;
                var_r27 = 0;
            } else {
                var_r26 = 0;
            }
        } else if (other->attackFlags & 0x20000) {
            var_r27 = 0;
        } else {
            var_r26 = 0;
            var_r27 = 0;
        }
        if (var_r27 == 0 && var_r26 == 0) {
            var_r31 = ((var_r31 + var_r30) * 3) / 4;
            if (var_r31 < 0x19) {
                var_r31 = 0x19;
            }
            fightCamShake(var_r31, 4);
            hitMarkCreate(0x1000, sp20, sp10, 0.1 * (f32)(var_r31 * 2), 1.05f, 1.05f);
            hitMarkCreate(0x413, sp20, sp10, 0.1 * (f32)(var_r31 >> 1), 0.9f, 0.9f);
            hitMarkCreate(0x181, sp20, sp10, 0.1 * (f32)var_r31, 0.9f, 0.9f);
            hitApplyOffset((u8 *)arg0, (u8 *)other, var_r29, var_r27, sp20);
            hitApplyOffset((u8 *)other, (u8 *)arg0, var_r28, var_r26, sp10);
        }
    }
    if (var_r27 != 0) {
        hitApply((void *)arg0, (void *)other, var_r29, var_r27, sp20);
    }
    if (var_r26 != 0) {
        hitApply((void *)other, (void *)arg0, var_r28, var_r26, sp10);
    }
    if (!(arg0->actionFlags & 0x48000)) {
        if (!(arg0->stateFlags & 0x04000000)) {
            arg0->stateFlags &= 0xDFFFFFFF;
        }
    }
    if (!(arg0->actionFlags & 0x10000000)) {
        if (!(arg0->stateFlags & 0x02000000)) {
            arg0->stateFlags &= 0xBFFFDFFF;
        }
    }
    if (!(other->actionFlags & 0x48000)) {
        if (!(other->stateFlags & 0x04000000)) {
            other->stateFlags &= 0xDFFFFFFF;
        }
    }
    if (!(other->actionFlags & 0x10000000)) {
        if (!(other->stateFlags & 0x02000000)) {
            other->stateFlags &= 0xBFFFDFFF;
        }
    }
    if (!(arg0->stateFlags & 0x60000000)) {
        other->hitCount = 0;
        other->addedHits = 0;
    }
    if (!(other->stateFlags & 0x60000000)) {
        arg0->hitCount = 0;
        arg0->addedHits = 0;
    }
    return 1;
}
#pragma pop

void chrEnableCollision(u8 *arg0, s32 arg1) {
    colSetEnable(*(s32 *)(arg0 + 0x150), 1);
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x40) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x80) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0xC0) |= 1;
    *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x150) + 0x3C) + 0x100) |= 1;
}

f32 bodyFindOverlap(char *arg0) {
    extern char btlHitWork[];
    s32 i;
    s32 flags = 0;
    f32 max = 0.0f;
    s32 type = *(s32 *)(arg0 + 4);
    if (type == 0) {
        flags = 0x200;
    }
    if (type == 1) {
        flags = 0x400;
    }
    for (i = 0; i < *(s32 *)(*(char **)(arg0 + 0x150) + 0x34); i++) {
        if (colTestShape(*(char **)(arg0 + 0x150), i, 0x40, flags, (LstHead *)btlHitWork) != NULL) {
            f32 d;
            char *other;
            *(u32 *)(arg0 + 0x124) |= 0x800000;
            other = *(char **)(arg0 + 0x38);
            *(u32 *)(other + 0x124) |= 0x800000;
            d = colFindDeepest((LstHead *)btlHitWork, other);
            if (max < d) {
                max = d;
            }
        }
    }
    return max;
}

void bodyPushApart(void *a_, s32 arg1) {
    extern f32 bodyFindOverlap(void *, s32);
    extern void modelMove(void *, f32 *);
    extern void modelShiftJoints(char *);
    BtlObjD *o;
    BtlObjD *a = a_;
    f32 dist;
    f32 total;
    f32 wo;
    f32 wa;
    f32 v[3];
    f32 u[3];
    f32 w[3];
    s32 i;

    o = a->other;
    if (o == 0) {
        return;
    }
    a->stateFlags &= 0xFF7FFFFF;
    o->stateFlags &= 0xFF7FFFFF;
    if ((a->moveSetFlags & 0x200000) || (o->moveSetFlags & 0x200000)) {
        return;
    }
    if ((a->moveSetFlags & 2) || (o->moveSetFlags & 2)) {
        return;
    }
    if (((a->actionFlags & 0x30000) && !(a->actionFlags & 0x8000000))
        || ((o->actionFlags & 0x30000) && !(o->actionFlags & 0x8000000))) {
        for (i = 6; i < *(s32 *)(a->bodySet + 0x34); i++) {
            U32_(*(u8 **)(a->bodySet + 0x3C), i * 0x40) &= ~1;
        }
        for (i = 6; i < *(s32 *)(o->bodySet + 0x34); i++) {
            U32_(*(u8 **)(o->bodySet + 0x3C), i * 0x40) &= ~1;
        }
    } else {
        U32_(*(u8 **)(a->bodySet + 0x3C), 0x140) |= 1;
        U32_(*(u8 **)(o->bodySet + 0x3C), 0x140) |= 1;
    }
    wo = wa = 0.0f;
    if ((a->stateFlags & 0x8000) || (o->stateFlags & 0x8000)) {
        if (a->stateFlags & 0x8000) {
            wa = 1.0f;
        }
        if (o->stateFlags & 0x8000) {
            wo = 1.0f;
        }
    } else {
        wa = a->weight;
        wo = o->weight;
    }
    total = wo + wa;
    dist = bodyFindOverlap(a, 0);
    if (dist > 0.0f) {
        v[0] = a->pos[0] - o->pos[0];
        v[1] = a->pos[1] - o->pos[1];
        v[2] = a->pos[2] - o->pos[2];
        if (((a->actionFlags & 0x80000) || (o->actionFlags & 0x80000))
            && (0.0f != v[0] || 0.0f != v[2])) {
            v[1] = 0.0f;
            BtlVec_Normalize((BtlVec *)v);
            pushVec((BtlVec *)u, (BtlVec *)v, dist, wo, total);
            pushVec((BtlVec *)w, (BtlVec *)v, -dist, wa, total);
        } else {
            v[0] = F32_(*(u8 **)(*(u8 **)(a->model + 0x38) + 0xA8), 0x6C);
            v[1] = 0.0f;
            v[2] = -F32_(*(u8 **)(*(u8 **)(a->model + 0x38) + 0xA8), 0x4C);
            if (a->stateFlags & 0x400000) {
                wo *= -1.0f;
            }
            pushVec((BtlVec *)u, (BtlVec *)v, dist, wo, total);
            v[0] = F32_(*(u8 **)(*(u8 **)(o->model + 0x38) + 0xA8), 0x6C);
            v[1] = 0.0f;
            v[2] = -F32_(*(u8 **)(*(u8 **)(o->model + 0x38) + 0xA8), 0x4C);
            if (o->stateFlags & 0x400000) {
                wa *= -1.0f;
            }
            pushVec((BtlVec *)w, (BtlVec *)v, dist, wa, total);
        }
        modelMove(a->model, u);
        modelMove(o->model, w);
        modelShiftJoints((char *)a->model);
        modelShiftJoints((char *)o->model);
    }
}

s32 wallPush(void *arg, f32 *v) {
    extern s32 vecGetYaw(void *);
    s32 blocked = 0;
    s32 grounded = 0;
    f32 *dir = v;
    u8 *p = arg;
    BtlVec face;
    f32 rootX;
    f32 rootY;
    f32 rootZ;
    BtlVec push;
    BtlVec *pushVec = &push;
    f32 best;
    f32 len;
    BtlHitInfo *info;
    BtlVec *hitDir;
    s32 part;
    s32 last;
    s32 i;
    s32 end;

    if (p == NULL) {
        return 0;
    }
    if (!(*(u32 *)(p + 0x120) & 0x100000) && !(*(u32 *)(*(u8 **)(p + 0x38) + 0x120) & 0x40000000)) {
        if (*(u32 *)(p + 0x120) & 0x4000000) {
            blocked = 1;
        }
        if ((*(u32 *)(p + 0x120) & 0x8000) && (*(u32 *)(p + 0x120) & 0x800)) {
            blocked = 1;
        }
    } else if (!(*(u32 *)(p + 0x128) & 0x10000000)) {
        blocked = 1;
    }
    if (*(u32 *)(p + 0x128) & 0x100000) {
        return 0;
    }
    if (*(u32 *)p & 0x8000) {
        Btl_SetStageHitMasks(3, 2);
    }
    if (*(u32 *)p & 0x10000) {
        Btl_SetStageHitMasks(2, 3);
    }
    if (Btl_FindHits(p, 4, 2) != NULL) {
        colSumPush((LstHead *)(btlHitWork + 0x18));
        info = (BtlHitInfo *)sysWork;
        if (!(Btl_Abs(info->hitDir.x) < BTL_VEC_EPSILON) || !(Btl_Abs(info->hitDir.z) < BTL_VEC_EPSILON)) {
            *(u32 *)(p + 0x134) |= 2;
        }
    }
    if (*(u32 *)(p + 0x120) & 0x11) {
        i = 0;
        end = 1;
    } else {
        i = 1;
        end = 4;
    }
    for (; i < end; i++) {
        if (Btl_FindHits(p, i, 0x1000) != NULL) {
            grounded = 1;
            break;
        }
    }
    if (grounded) {
        if (*(u32 *)(p + 0x120) & 0x80008000) {
            if (*(u32 *)(p + 0x120) & 0x4000000) {
                if ((*(u32 *)p & 0x10) && (*(u32 *)p & 0x4000)) {
                    *(s32 *)(sysWork + 0x60) = 1;
                    *(s32 *)(sysWork + 0x64) = 1000;
                    *(s32 *)(sysWork + 0x68) = 3;
                    taskSendAll(0x200);
                } else {
                    *(s32 *)(sysWork + 0x60) = 1;
                    *(s32 *)(sysWork + 0x64) = *(s32 *)(p + 0x81C) / 20;
                    *(s32 *)(sysWork + 0x68) = 2;
                    if (*(s32 *)(sysWork + 0x64) < 5) {
                        *(s32 *)(sysWork + 0x64) = 5;
                    }
                    taskSendAll(0x200);
                }
            } else if (*(u32 *)(p + 0x120) & 0x800) {
                len = PSVECMag(p + 0x1FC);
                *(s32 *)(sysWork + 0x60) = 1;
                *(s32 *)(sysWork + 0x64) = 0.01f * (*(s32 *)(p + 0x81C) * len);
                *(s32 *)(sysWork + 0x68) = 1;
                if (*(s32 *)(sysWork + 0x64) != 0) {
                    taskSendAll(0x200);
                }
            } else {
                len = PSVECMag(p + 0x1FC);
                *(s32 *)(sysWork + 0x60) = 1;
                *(s32 *)(sysWork + 0x64) = 0.01f * (*(s32 *)(p + 0x81C) * len);
                *(s32 *)(sysWork + 0x68) = 0;
                if (*(s32 *)(sysWork + 0x64) != 0) {
                    taskSendAll(0x200);
                }
            }
        }
    } else {
        *(u32 *)(p + 0x134) |= 4;
    }
    best = pushVec->z = pushVec->y = pushVec->x = 0.0f;
    if (*(u32 *)(p + 0x120) & 0x11) {
        part = 0;
        last = 1;
    } else {
        part = 1;
        last = 4;
    }
    for (; part < last; part++) {
        info = (BtlHitInfo *)sysWork;
        hitDir = &info->hitDir;
        if (Btl_FindHits(p, part, 2) != NULL) {
            colSumPush((LstHead *)(btlHitWork + 0x18));
            info->hitDir.y = 0.0f;
            if (!(__fabs(hitDir->x) < BTL_VEC_EPSILON) || !(__fabs(info->hitDir.z) < BTL_VEC_EPSILON)) {
                len = PSVECMag(hitDir);
                if (best < len) {
                    best = len;
                    pushVec->x = hitDir->x;
                    pushVec->y = hitDir->y;
                    pushVec->z = hitDir->z;
                }
            }
        }
    }
    if (0.0f != best) {
        if ((*(u32 *)(p + 0x134) & 4) && blocked) {
            return 0;
        }
        *(u32 *)(p + 0x134) |= 1;
        BtlVec_Add((BtlVec *)dir, pushVec, (BtlVec *)dir);
        BtlVec_NormalizeTo((BtlVec *)dir, (BtlVec *)(p + 0x168));
        *(f32 *)(p + 0x158) = ((BtlVec *)dir)->x;
        *(f32 *)(p + 0x15C) = ((BtlVec *)dir)->y;
        *(f32 *)(p + 0x160) = ((BtlVec *)dir)->z;
        BtlVec_Scale((BtlVec *)(p + 0x168), pushVec, -2.0f);
        BtlVec_Add((BtlVec *)(p + 0x158), pushVec, (BtlVec *)(p + 0x158));
        rootX = Btl_GetRootX(p);
        *(f32 *)(p + 0x158) += rootX;
        rootY = Btl_GetRootY(p);
        *(f32 *)(p + 0x15C) += rootY;
        rootZ = Btl_GetRootZ(p);
        *(f32 *)(p + 0x160) += rootZ;
        if (!(Btl_Abs(*(f32 *)(p + 0x1FC)) < BTL_VEC_EPSILON) || !(Btl_Abs(*(f32 *)(p + 0x204)) < BTL_VEC_EPSILON)) {
            face.x = *(f32 *)(p + 0x1FC);
            face.y = 0.0f;
            face.z = *(f32 *)(p + 0x204);
            BtlVec_Normalize(&face);
            if (BtlVec_Dot(&face, (BtlVec *)(p + 0x168)) < -0.2f) {
                *(u32 *)(p + 0x124) |= 0x1000000;
            }
            *(s32 *)(p + 0x178) = ((vecGetYaw(p + 0x168) + 0x8000 - vecGetYaw(&face)) << 16) >> 16;
        }
        return 1;
    }
    *(u32 *)(p + 0x134) &= ~4;
    return 0;
}

s32 wallPushRingOut(void *arg) {
    extern s32 vecGetYaw(void *);
    extern void modelMove(void *, void *);
    extern void modelShiftJoints(void *);
    u8 *p = arg;
    BtlHitInfo *info;
    BtlHitWork *work;
    BtlVec *hitDir;
    u8 *q;
    u32 *hitFlags;
    BtlVec dir;
    BtlVec face;
    BtlVec push;
    BtlVec *pushVec = &push;
    f32 best;
    f32 len;
    s32 idx;
    s32 i;

    if (p == NULL) {
        return 0;
    }
    best = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    pushVec->x = 0.0f;
    pushVec->y = 0.0f;
    pushVec->z = 0.0f;
    work = (BtlHitWork *)btlHitWork;
    for (i = 0; i < 1; i++) {
        info = (BtlHitInfo *)sysWork;
        hitDir = &info->hitDir;
        if (Btl_FindWorkHits(p, i, 4, work) == NULL) {
            continue;
        }
        colSumPush(&work->hits);
        hitFlags = info->hitFlags;
        if (!(*(u32 *)p & 0x400000)) {
            if (*hitFlags & 4) {
                *(u32 *)p |= 0x400000;
                *(u32 *)p |= 0x800;
                switch (*(u32 *)(p + 0x130) & 0xC) {
                case 8:
                    *(s32 *)(p + 0x228) = 0x59;
                    break;
                case 4:
                    *(s32 *)(p + 0x228) = 0x58;
                    break;
                }
                q = *(u8 **)(p + 0x38);
                idx = (((0x41 - *(s16 *)(q + 0x144)) * 0x7400) / 64 + 2) >> 2;
                *(f32 *)(p + 0x1D8) = 0.9375f;
                *(f32 *)(p + 0x1D4) = 0.0f;
                *(f32 *)(p + 0x1C0) = -0.048828125f;
                *(f32 *)(p + 0x1BC) = 1.015625 * -Btl_Cos(idx);
                *(f32 *)(p + 0x1C8) = 0.390625 * -Btl_Sin(idx);
                if ((*(u32 *)(q + 0x20) & 0xF0) && (*(u32 *)(q + 0x12C) & 0x480000)) {
                    *(f32 *)(p + 0x1BC) = 320.0f * *(f32 *)(p + 0x1BC) / 256.0f;
                }
                *(f32 *)(p + 0x1BC) = (4800.0f * *(f32 *)(p + 0x1BC)) / (f32)(*(s32 *)(p + 0x81C) + 0xFA0);
                *(f32 *)(p + 0x1C8) = (4800.0f * *(f32 *)(p + 0x1C8)) / (f32)(*(s32 *)(p + 0x81C) + 0xFA0);
                sndRequest(0x300, 0x11B, 0x7F00, 5);
                sndRequest(0x300, 0x40B, 0x7F00, 1);
                sndRequest(0x303, 0x40B, 0x7F00, 0x3C);
            }
        } else if (!(*(u32 *)(p + 0x124) & 0x40000)) {
            *(u32 *)p &= ~0x400000;
        }
        if (!(Btl_Abs(hitDir->x) < BTL_VEC_EPSILON) || !(Btl_Abs(info->hitDir.z) < BTL_VEC_EPSILON)) {
            info->hitDir.y = 0.0f;
            len = PSVECMag(hitDir);
            if (best < len) {
                best = len;
                pushVec->x = hitDir->x;
                pushVec->y = hitDir->y;
                pushVec->z = hitDir->z;
            }
        }
    }
    if (0.0f != best) {
        *(u32 *)(p + 0x134) |= 1;
        BtlVec_Add(&dir, pushVec, &dir);
        BtlVec_NormalizeTo(&dir, (BtlVec *)(p + 0x168));
        *(f32 *)(p + 0x158) = dir.x;
        *(f32 *)(p + 0x15C) = dir.y;
        *(f32 *)(p + 0x160) = dir.z;
        BtlVec_Scale((BtlVec *)(p + 0x168), pushVec, -2.0f);
        BtlVec_Add((BtlVec *)(p + 0x158), pushVec, (BtlVec *)(p + 0x158));
        *(f32 *)(p + 0x158) += Btl_GetRootX(p);
        *(f32 *)(p + 0x15C) += Btl_GetRootY(p);
        *(f32 *)(p + 0x160) += Btl_GetRootZ(p);
        if (!(Btl_Abs(*(f32 *)(p + 0x1FC)) < BTL_VEC_EPSILON) || !(Btl_Abs(*(f32 *)(p + 0x204)) < BTL_VEC_EPSILON)) {
            face.x = *(f32 *)(p + 0x1FC);
            face.y = 0.0f;
            face.z = *(f32 *)(p + 0x204);
            BtlVec_Normalize(&face);
            if (BtlVec_Dot(&face, (BtlVec *)(p + 0x168)) < -0.2f) {
                *(u32 *)(p + 0x124) |= 0x1000000;
            }
            *(s32 *)(p + 0x178) = ((vecGetYaw(p + 0x168) + 0x8000 - vecGetYaw(&face)) << 16) >> 16;
        }
        modelMove(*(void **)(p + 0x108), &dir);
        modelShiftJoints(*(void **)(p + 0x108));
        return 1;
    }
    return 0;
}

void wallUpdate(void *a_, s32 arg1) {
    f32 tmp[3];
    f32 v1[3];
    f32 v2[3];
    s32 r3;
    s32 r31;
    s32 r30;
    BtlObjC *b;
    BtlObjC *a = a_;

    b = a->other;
    a->stateFlags &= ~0x1000000;
    a->effectFlags &= ~7;
    b->stateFlags &= ~0x1000000;
    b->effectFlags &= ~7;
    if (*(u32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 0x2C) != 0) {
        r31 = 0;
        r30 = 0;
        v1[0] = 0.0f;
        v1[1] = 0.0f;
        v1[2] = 0.0f;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        v2[2] = 0.0f;
        if (a->stateFlags & 0x80000) {
            wallPushRingOut(a);
        } else {
            r31 = wallPush(a, v1);
        }
        if (b->stateFlags & 0x80000) {
            wallPushRingOut(b);
        } else {
            r30 = wallPush(b, v2);
        }
        if (r31 != 0 || r30 != 0) {
            if (fn_isPaired(a, b)) {
                v1[0] += v2[0];
                v1[1] += v2[1];
                v1[2] += v2[2];
                modelMove(a->model, v1);
                modelShiftJoints((char *)a->model);
                modelMove(b->model, v1);
                modelShiftJoints((char *)b->model);
                return;
            }
            r3 = 0;
            if (a->enemyDist < 20.0) {
                if (r31 != 0) {
                    r3 = 1;
                    if (!(a->actionFlags & 0x8000) && !(a->stateFlags & 0x800000)) {
                        r3 = 0;
                    }
                    if (r3 != 0 && (a->chrState & 0x8000) && (b->chrState & 0x10000)) {
                        r3 = 0;
                    }
                }
                if (r30 != 0) {
                    r3 = 1;
                    if (!(b->actionFlags & 0x8000) && !(b->stateFlags & 0x800000)) {
                        r3 = 0;
                    }
                    if (r3 != 0 && (b->chrState & 0x8000) && (a->chrState & 0x10000)) {
                        r3 = 0;
                    }
                }
            }
            if (r3 != 0) {
                if (r31 == 0) {
                    v1[0] = 0.0f;
                    v1[1] = 0.0f;
                    v1[2] = 0.0f;
                }
                if (r30 == 0) {
                    v2[0] = 0.0f;
                    v2[1] = 0.0f;
                    v2[2] = 0.0f;
                }
                if (a->actionFlags & 0x8000) {
                    modelMove(a->model, v1);
                    modelShiftJoints((char *)a->model);
                } else {
                    vec_scale(tmp, v2, 0.75f);
                    tmp[0] += v1[0];
                    tmp[1] += v1[1];
                    tmp[2] += v1[2];
                    modelMove(a->model, tmp);
                    modelShiftJoints((char *)a->model);
                }
                if (b->actionFlags & 0x8000) {
                    modelMove(b->model, v2);
                    modelShiftJoints((char *)b->model);
                } else {
                    vec_scale(tmp, v1, 0.75f);
                    tmp[0] += v2[0];
                    tmp[1] += v2[1];
                    tmp[2] += v2[2];
                    modelMove(b->model, tmp);
                    modelShiftJoints((char *)b->model);
                }
            } else {
                if (r31 != 0) {
                    modelMove(a->model, v1);
                    modelShiftJoints((char *)a->model);
                }
                if (r30 != 0) {
                    modelMove(b->model, v2);
                    modelShiftJoints((char *)b->model);
                }
            }
        }
    }
}

extern char lbl_8017E4D8[];
void chrPrintHit(char *arg0, s32 unused) {
    dbgPrintf(lbl_8017E4D8, *(s32 *)(arg0 + 0x13C), *(s32 *)(arg0 + 0x140), *(s16 *)(arg0 + 0x144), *(s16 *)(arg0 + 0x146));
}

void chrDrawCollision(u8 *arg0) {
    extern void PSMTXRotRad(void *, s32, f32);
    extern void PSMTXConcat(void *, void *, void *);
    extern void dbgDrawQuad(s32, void *, void *, f32, f32);
    extern void dbgDrawTriangle(s32, void *, void *, f32, f32);
    extern void dbgDrawDisc(s32, void *, s32, s32, f32);
    extern void mtxCopyTrans(void *, void *);
    extern void mtxSwapAxes(void *, void *);
    extern f32 truncDecimals(u32, f32);
    u8 sp70[0x30];
    u8 sp40[0x30];
    u8 sp10[0x30];
    s32 pad[1];
    s32 var_r31 = 0;
    s32 mode = *(s32 *)(arg0 + 4);

    if (mode == 0) var_r31 = dbgOptions[0xE];
    if (mode == 1) var_r31 = dbgOptions[0xF];
    if (mode == 2) var_r31 = dbgOptions[0x10];
    if (mode == 3) var_r31 = dbgOptions[0x11];
    if (mode == 0) {
        if (dbgOptions[0x18] & 1) {
            colListDraw(2, 0, 0x408080C8, (LstHead *)(btlHitWork + 0x18));
        }
        if (dbgOptions[0x18] & 2) {
            colListDraw(0x1000, 0, 0x808040C8, (LstHead *)(btlHitWork + 0x18));
        }
        if (dbgOptions[0x18] & 4) {
            colListDraw(4, 0, 0x808080C8, (LstHead *)(btlHitWork + 0x18));
        }
    }
    if (var_r31 != 0) {
        if (var_r31 & 1) {
            f32 a;
            if (hitIsPossible(arg0, *(u8 **)(arg0 + 0x38)) != 0) {
                colSetDraw(*(LstEnt **)(arg0 + 0x148), 0xFF4040C8);
            }
            mtxSwapAxes(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0xA8) + 0x44, sp70);
            dbgDrawTriangle(0, sp70, (void *)0xFF0000C8, 5.0f, 1.0f);
            a = (f32)(*(s32 *)(arg0 + 0x190) + *(s32 *)(arg0 + 0x278));
            a /= 182.04f;
            PSMTXRotRad(sp40, 0x79, 0.017453292f * truncDecimals(2, -a));
            PSMTXRotRad(sp10, 0x78, 0.017453292f * truncDecimals(2, (f32)(0x4000 - *(s32 *)(arg0 + 0x280)) / 182.04f));
            PSMTXConcat(sp40, sp10, sp10);
            mtxCopyTrans(sp70, sp40);
            mtxCopyTrans(sp70, sp10);
            dbgDrawQuad(0, sp40, (void *)0xFF00C8, 6.0f, 0.01f);
            {
                f32 x = (f32)(0.1 * (f32)*(s32 *)(arg0 + 0x27C) + 5.0);
                f32 y = (f32)(0.1 * (f32)*(s32 *)(arg0 + 0x284) + 5.0);
                dbgDrawTriangle(0, sp10, (void *)0xFF00C8, x, 1.0f);
                dbgDrawTriangle(0, sp10, (void *)0xFFC8, y, 0.5f);
            }
            dbgDrawDisc(0, sp70, 0x404040C8, 0x808080C8, 0.2f);
        }
        if (var_r31 & 2) {
            colSetDraw(*(LstEnt **)(arg0 + 0x14C), 0x4040FFC8);
        }
        if (var_r31 & 4) {
            colSetDraw(*(LstEnt **)(arg0 + 0x150), 0x40FF40C8);
        }
    }
}

void lifeReset(u8 *p, s32 mode) {
    s32 mul;
    s16 v;
    u32 t;
    *(s32 *)(p + 0x248) = 10;
    mul = *(s32 *)(p + 0x28);
    switch (mode) {
    case 0:
        *(s32 *)(p + 0x260) = 0x1E00;
        if (gameWork.mode == 4) {
            *(s32 *)(p + 0x260) = 0x3BFF;
        }
    case 1:
    case 2:
        *(s32 *)(p + 0x240) = 0;
        *(s32 *)(p + 0x23C) = 0;
        *(s32 *)(p + 0x244) = 0;
        v = gameWork.players[*(s32 *)(p + 4)].keptDamage;
        if (v != 0) {
            *(s32 *)(p + 0x240) = v;
            *(s32 *)(p + 0x23C) = v;
            *(s32 *)(p + 0x244) = v;
            gameWork.players[*(s32 *)(p + 4)].keptDamage = 0;
        }
        if (gameWork.mode == 8 || gameWork.mode == 9) {
            *(s32 *)(p + 0x20) = gameWork.players[*(s32 *)(p + 4)].keptForm;
            *(s32 *)(p + 0x260) = gameWork.players[*(s32 *)(p + 4)].keptBeast;
            gameWork.players[*(s32 *)(p + 4)].keptForm = 0;
            gameWork.players[*(s32 *)(p + 4)].keptBeast = 0x1E00;
        }
        *(s32 *)(p + 0x250) = *(s32 *)(p + 0x250) * mul / 100;
        if (*(s32 *)(p + 0x260) == -1) {
            *(s32 *)(p + 0x260) = 0;
        }
        break;
    case 3:
        *(s32 *)(p + 0x250) = *(s32 *)(p + 0x250) * mul / 100;
        t = *(u32 *)(p + 0x250);
        *(u32 *)(p + 0x240) = t;
        *(u32 *)(p + 0x23C) = t;
        *(u32 *)(p + 0x244) = t;
        if (*(s32 *)(p + 0x260) != -2) {
            *(s32 *)(p + 0x260) = 0x1E00;
        }
        *(u32 *)(p + 0x124) |= 0x200000;
        break;
    }
    if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x800)) {
        *(s32 *)(p + 0x260) = -2;
    }
    if (gameWork.debugOn != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x3000)) {
        *(s32 *)(p + 0x260) = 0x3BFF;
    }
}

void lifeInit(void *arg0) {
    M2C_UNK lifeReset();
    M2C_FIELD(arg0, s32 *, 0x24C) = 0;
    M2C_FIELD(arg0, s32 *, 0x254) = 0;
    M2C_FIELD(arg0, s32 *, 0x258) = 0;
    M2C_FIELD(arg0, s32 *, 0x25C) = 0;
    M2C_FIELD(arg0, s32 *, 0x264) = 0;
    lifeReset();
}

s32 gaugeIsReady(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x260) >= 0x1E00;
}

s32 gaugeExists(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x260) < 0) {
        return 0;
    }
    return 1;
}
