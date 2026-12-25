/* 0x800315DC-0x80036294. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036294.h"
#include "auto/text_8003B800.h"
#include "auto/text_80042844.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_80096D34.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "game/gl_shad.h"
#include "dolphin/mtx.h"

typedef struct HitTimer { u8 pad0[0x60]; s32 active; s32 time; s32 unk68; } HitTimer;

#define PLAYER_IS_DOWN(p) \
    (((*(u32 *)((p) + 0x120) & 0x30000) && !(*(u32 *)((p) + 0x120) & 0x08000000)) != 0)
#define PLAYER_IS_OPEN(p) \
    ((!(*(u32 *)((p) + 0x124) & 0x80) || (*(u32 *)((p) + 0x124) & 0x80000000)) != 0)
#define PLAYER_IS_INVINCIBLE(p) \
    ((*(u32 *)((p) + 0x120) & 0x40000) || ((PLAYER_IS_DOWN(p) && PLAYER_IS_OPEN(p)) != 0))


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

static inline void *getJointMtx(Model *model, s32 idx) {
    return model->joints[idx].jobj->mtx;
}

static inline f32 getHitBlend(F7Ent800315DC *e) {
    return e->blend;
}

static inline s16 *getJointTable(Model *model) {
    return model->jointTable;
}

static inline ModelJoint *getJoint(Model *model, s32 idx) {
    return &model->joints[idx];
}


static inline Model *getModel(Chr *obj) {
    return obj->model;
}

/* Quarter-wave table lookups; the angle is in table steps. */
static inline f32 Btl_Sin(s32 angle) {
    return sinTable[angle & 0x3FFF];
}

static inline f32 Btl_Cos(s32 angle) {
    return sinTable[(angle + 0x1000) & 0x3FFF];
}

/* The fighter fields that resolving a hit reads and writes. */

void hitSpeedUki(Chr *a, Chr *b) {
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

void hitSpeedKoro(Chr *a, Chr *b) {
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

void hitSpeedButt(Chr *a, Chr *b) {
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

void hitSpeedTata(Chr *a, Chr *b) {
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

s32 hitGetDirection(Chr *arg0, Chr *arg1) {
    s32 sum;
    s32 flags = arg1->damageFlags & 0xB0000000;
    s32 angle = arg1->modelAngle;

    if (arg0->attackAngle == 0) {
        sum = arg0->modelAngle + arg0->angleDiff;
    } else {
        sum = arg0->modelAngle + arg0->attackDir;
        if (arg1->stateFlags & 0x400000) {
            if (__abs(((angle - sum - 0x8000) << 16) >> 16) < 0x4000 && __abs(arg0->angleDiff) > 0x4000) {
                sum = arg0->modelAngle + arg0->angleDiff;
                flags |= 0x800000;
            }
        } else {
            if (__abs(((angle - sum - 0x8000) << 16) >> 16) > 0x4000 && __abs(arg0->angleDiff) > 0x4000) {
                sum = arg0->modelAngle + arg0->angleDiff;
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

s32 hitGetDamageScale(Chr *arg0, Chr *arg1) {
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

s32 hitIsPossible(Chr *arg0, Chr *arg1) {
    u32 a;
    u32 b;
    if (arg0->attackStun == 0) {
        return 0;
    }
    if (arg0->attackActive == -1) {
        return 0;
    }
    if (arg0->formFlags & 0x800000) {
        if (arg0->throwFlags & 0x8000) {
            return 0;
        }
        if ((arg1->actionFlags & 0x10008000) && arg1->actionTime <= arg1->rate) {
            return 0;
        }
    }
    if (arg1->damageActive == -1) {
        return 0;
    }
    if (arg1->moveSetFlags & 4) {
        return 0;
    }
    a = arg0->attackFlags;
    b = arg1->actionFlags;
    if ((a & 0x2000000) && (arg1->stateFlags & 0x80000000)) {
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

s32 hitAddShape(Chr *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    s32 i;
    s32 ret = -1;
    f32 *offset;
    f32 *pos;
    s16 *map;
    s16 *table;
    s32 joint;
    s32 idx;

    for (i = 0; i < 20; i++) {
        F7Ent800315DC *e = &((F7Set800315DC *) arg0->hitSetA)->ents[i];
        if (e->flags & 3) {
            Model *model = getModel(arg0);
            f32 v[3];

            if (arg0->motion->flags & 4) {
                arg3[2] *= -1.0f;
                map = arg0->motion->mirrorMap;
            } else {
                map = arg0->motion->map;
            }
            if (arg2 < map[0]) {
                joint = map[arg2 + 1];
            } else {
                joint = arg2;
            }
            table = model->jointTable;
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
                e->ptr = (u8 *)&sysWork;
                e->mtx2 = 0;
                offset = e->offset;
                offset[0] = arg3[0];
                offset[1] = arg3[1];
                offset[2] = arg3[2];
                v[0] = arg3[0];
                v[1] = arg3[1];
                v[2] = arg3[2];
                pos = e->pos;
                PSMTXMultVec(getJoint(model, idx)->jobj->mtx, (Vec *) v, (Vec *) pos);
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

s32 hitAddShape2(Chr *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4, f32 farg0) {
    F7Ent800315DC *e;
    s32 i;
    Model *model;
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
        e = &((F7Set800315DC *) arg0->hitSetA)->ents[i];
        if (e->flags & 3) {
            model = arg0->model;
            if (arg0->motion->flags & 4) {
                arg3[2] *= -1.0f;
                map = arg0->motion->mirrorMap;
            } else {
                map = arg0->motion->map;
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
            table = model->jointTable;
            idx = hitAddShape2_idx(table, joint);
            if (idx >= 0) {
                idx2 = hitAddShape2_idx(table, joint2);
                if (idx2 >= 0) {
                    if (arg1 != 0) {
                        e->flags = 0x1004;
                        e->ptr = (u8 *)&sysWork;
                        e->mtx2 = 0;
                        offset = e->offset;
                        offset[0] = arg3[0];
                        offset[1] = arg3[1];
                        offset[2] = arg3[2];
                        v[0] = arg3[0];
                        v[1] = arg3[1];
                        v[2] = arg3[2];
                        pos = e->pos;
                        PSMTXMultVec(getJoint(model, idx)->jobj->mtx, (Vec *) v, (Vec *) pos);
                        e->prevPos[0] = pos[0];
                        e->prevPos[1] = pos[1];
                        e->prevPos[2] = pos[2];
                        e->radius = arg3[3];
                        e->id = arg2;
                        ret = arg2;
                        break;
                    } else {
                        e->flags = 0x20000008;
                        e->ptr = (u8 *)&sysWork;
                        e->mtx2 = idx2;
                        offset = e->offset;
                        offset[0] = arg3[0];
                        offset[1] = arg3[1];
                        offset[2] = arg3[2];
                        v[0] = arg3[0];
                        v[1] = arg3[1];
                        v[2] = arg3[2];
                        PSMTXMultVec(getJoint(model, idx2)->jobj->mtx, (Vec *) v, (Vec *) w);
                        PSMTXMultVec(getJoint(model, idx)->jobj->mtx, (Vec *) v, (Vec *) v);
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

s32 hitHasJoint(Chr *obj, s32 id) {
    s32 i;
    for (i = 0; i < 20; i++) {
        F7Ent800315DC *e = &((F7Set800315DC *) obj->hitSetA)->ents[i];
        if ((e->flags & 3) == 0 && e->id == id) {
            return 1;
        }
    }
    return 0;
}

void hitUpdatePositions(Chr *arg0, s32 arg1) {
    F7Ent800315DC *e;
    f32 *py;
    f32 *pz;
    s32 i;
    Model *model;
    s16 *map;
    s32 idx;
    f32 v[3];
    f32 w[3];
    s32 joint;

    model = arg0->model;
    if (arg0->motion->flags & 4) {
        map = arg0->motion->mirrorMap;
    } else {
        map = arg0->motion->map;
    }
    for (i = 0; i < 20; i++) {
        e = &((F7Set800315DC *) arg0->hitSetA)->ents[i];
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
                    PSMTXMultVec(getJointMtx(model, e->mtx2), (Vec *) v, (Vec *) w);
                    PSMTXMultVec(getJointMtx(model, idx), (Vec *) v, (Vec *) v);
                    vec_lerpXYZ(&e->pos[0], py, pz, w, v, getHitBlend(e));
                } else {
                    PSMTXMultVec(getJointMtx(model, idx), (Vec *) v, (Vec *) e->pos);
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
        F7Ent800315DC *e = &((F7Set800315DC *)arg0)->ents[i];
        if ((e->flags & 3) == 0 && *(f32 *)((u8 *)e + 0x1C) > 0.0f) {
            arg1[0] += ((f32 *)e->ptr)[3];
            arg1[1] += ((f32 *)e->ptr)[7];
            arg1[2] += ((f32 *)e->ptr)[11];
            cnt += 1.0f;
        }
    }
    vec_scaleXYZ(arg1, y, z, 1.0f / cnt);
}

s32 hitTest(Chr *arg0, Chr *arg1, f32 *arg2) {
    u32 ret = PLAYER_IS_INVINCIBLE((u8 *) arg1);
    u32 m = arg0->attackFlags & 0x1000;
    F7Set800315DC *set;
    s32 i;
    f32 center[3];

    arg2[3] = 0.0f;
    if (ret != 0 && m == 0) {
        return 0;
    }
    for (i = 0; i < (set = (F7Set800315DC *) arg0->hitSetA)->count; i++) {
        F7Ent800315DC *e = &set->ents[i];
        if (e->flags & 3) {
            continue;
        }
        if (e->flags & 0x1000) {
            if (colTestShape((char *)set, i, 0x1000, 0, (LstHead *)&btlHitWork[1])) {
                ((HitTimer *)&sysWork)->active = 1;
                ((HitTimer *)&sysWork)->time = arg0->weight / 20;
                ((HitTimer *)&sysWork)->unk68 = 1;
                if (((HitTimer *)&sysWork)->time != 0) {
                    taskSendAll(0x200);
                }
            }
        } else if (e->radius < 0.0f) {
            if (!(arg1->stateFlags & 0x40080) && arg0->enemyDist < -e->radius) {
                arg2[0] = arg1->pos[0];
                arg2[1] = arg1->pos[1];
                arg2[2] = arg1->pos[2];
                return 4;
            }
        } else if (colTestSet(arg1->hitSetB, (s32)set, (s32 *)e)) {
            f32 *y = &arg2[1];
            f32 *z = &arg2[2];
            arg2[0] = 0.5f * (e->prevPos[0] - e->pos[0]) + e->pos[0];
            arg2[1] = 0.5f * (e->prevPos[1] - e->pos[1]) + e->pos[1];
            arg2[2] = 0.5f * (e->prevPos[2] - e->pos[2]) + e->pos[2];
            hitGetCenter((u8 *) arg1->hitSetB, center);
            arg2[0] = 0.5f * (arg2[0] - center[0]) + center[0];
            *y = 0.5f * (*y - center[1]) + center[1];
            *z = 0.5f * (*z - center[2]) + center[2];
            arg2[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}


s32 hitApply(Chr *a, Chr *b, s32 scale, u32 hit, f32 *hitPos) {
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
            damage = damage * b->forms[0].damageScale / 256;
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
            lifeRecover(a, damage / 3);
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

s32 hitApplyOffset(Chr *arg0, Chr *arg1, s32 arg2, s32 arg3, f32 *arg4) {
    s32 temp;
    f32 f;

    temp = arg0->attackStun * arg2 / 128;
    arg1->damageDir = ((arg0->modelAngle + arg0->angleDiff) << 16) >> 16;
    if (arg0->attackAngle == 0) {
        arg0->attackAngle = 0x4000;
    }
    arg0->damageFlags |= 0x40000000;
    arg0->attackActive = -1;
    chrRumble(arg0, 0, 0x1E);
    f = (f32)((temp << 7) + 0x500);
    arg1->damageSpeed = 0.1 * (100.0f * (f / 32768.0f));
    if (0.0f != arg1->damageSpeed) {
        arg1->damageBrake = 0.8125f;
    }
    if (0.0f != arg1->damageSpeed) {
        if (arg1->damageSpeed < 0.0f) {
            arg1->damageSpeed = 0.0f;
        }
        arg1->damageSpeed = (500.0f * arg1->damageSpeed) / (f32)arg1->weight;
        if (arg1->damageSpeed > 7.5) {
            arg1->damageSpeed = 7.5f;
        }
    }
    return arg3;
}

void chrDisableAttack(Chr *arg0) {
    colSetEnable(arg0->hitSetA, 2);
}

static inline s32 fn_pairTest(Chr *x, Chr *y) {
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

static inline f32 Btl_GetRootX(Chr *p) {
    return p->model->joints[3].jobj->mtx[0][3];
}

static inline f32 Btl_GetRootY(Chr *p) {
    return p->model->joints[3].jobj->mtx[1][3];
}

static inline f32 Btl_GetRootZ(Chr *p) {
    return p->model->joints[3].jobj->mtx[2][3];
}

static inline void BtlVec_Add(BtlVec *a, BtlVec *b, BtlVec *dst) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}


static inline f32 BtlVec_Length(BtlVec *v) {
    return PSVECMag((Vec *) v);
}

static inline f32 BtlVec_Dot(BtlVec *a, BtlVec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void BtlVec_Normalize(BtlVec *v) {
    f32 len = PSVECMag((Vec *) v);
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
static inline void *Btl_FindHits(Chr *p, s32 part, s32 mask) {
    p->bodySet->ents[part].flags &= ~1;
    return colTestShape((char *) p->bodySet, part, mask, 0, (LstHead *)&btlHitWork[1]);
}

/* Btl_FindHits, with the work area that holds the hit list as an argument. */
static inline void *Btl_FindWorkHits(Chr *p, s32 part, s32 mask, BtlHitWork *work) {
    LstHead *hits = &work->hits;

    p->bodySet->ents[part].flags &= ~1;
    return colTestShape((char *) p->bodySet, part, mask, 0, hits);
}

/* Sets the hit masks of both of the stage's hit sets. */
static inline void Btl_SetStageHitMasks(s32 a, s32 b) {
    FightWork **fight = &gameWork.fight;

    colSetChangeFlags((*fight)->stage->sets[0], a, 0x4000);
    colSetChangeFlags((*fight)->stage->sets[0], b, 0x8000);
    colSetChangeFlags((*fight)->stage->sets[1], a, 0x4000);
    colSetChangeFlags((*fight)->stage->sets[1], b, 0x8000);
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

static inline s32 fn_isPaired(Chr *x, Chr *y) {
    s32 paired = 1;
    if (!fn_pairTest(x, y)) {
        if (!fn_pairTest(y, x)) {
            paired = 0;
        }
    }
    return paired;
}

void chrInitHit(Chr *arg0, s32 unused1) {
    arg0->attackActive = -1;
    arg0->damageActive = 0;
    arg0->hitCount = 0;
    arg0->addedHits = 0;
    if (!(arg0->chrState & 4)) {
        arg0->hitSetB = NULL;
        arg0->bodySet = NULL;
    }
    arg0->groundY = stageGetGroundY(0);
    colSetEnable(arg0->hitSetA, 2);
}

void fn_80034204(Chr *arg0) {

}

#pragma push
#pragma dont_inline on
s32 hitUpdate(Chr *arg0, s32 arg1) {
    f32 sp20[4];
    f32 sp10[4];
    s32 var_r31;
    s32 var_r30;
    s32 var_r29;
    s32 var_r28;
    u32 var_r27;
    u32 var_r26;
    Chr *other;

    other = arg0->enemy;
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
    hitUpdatePositions(arg0, 0);
    hitUpdatePositions(other, 0);
    var_r27 = hitIsPossible(arg0, other);
    var_r26 = hitIsPossible(other, arg0);
    if (var_r27 != 0) {
        other->damageFlags = hitGetDirection(arg0, other);
        var_r29 = hitGetDamageScale(arg0, other);
        var_r31 = (arg0->attackPower * var_r29) / 128;
        var_r27 = hitTest(arg0, other, sp20);
    }
    if (var_r26 != 0) {
        arg0->damageFlags = hitGetDirection(other, arg0);
        var_r28 = hitGetDamageScale(other, arg0);
        var_r30 = (other->attackPower * var_r28) / 128;
        var_r26 = hitTest(other, arg0, sp10);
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
            hitApplyOffset(arg0, other, var_r29, var_r27, sp20);
            hitApplyOffset(other, arg0, var_r28, var_r26, sp10);
        }
    }
    if (var_r27 != 0) {
        hitApply(arg0, other, var_r29, var_r27, sp20);
    }
    if (var_r26 != 0) {
        hitApply(other, arg0, var_r28, var_r26, sp10);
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

void chrEnableCollision(Chr *arg0, s32 arg1) {
    colSetEnable(arg0->bodySet, 1);
    arg0->bodySet->ents[0].flags |= 1;
    arg0->bodySet->ents[1].flags |= 1;
    arg0->bodySet->ents[2].flags |= 1;
    arg0->bodySet->ents[3].flags |= 1;
    arg0->bodySet->ents[4].flags |= 1;
}

f32 bodyFindOverlap(Chr *arg0, s32 unused1) {
    s32 i;
    s32 flags = 0;
    f32 max = 0.0f;
    s32 type = arg0->index;
    if (type == 0) {
        flags = 0x200;
    }
    if (type == 1) {
        flags = 0x400;
    }
    for (i = 0; i < arg0->bodySet->count; i++) {
        if (colTestShape((char *) arg0->bodySet, i, 0x40, flags, (LstHead *)btlHitWork) != NULL) {
            f32 d;
            Chr *other;
            arg0->stateFlags |= 0x800000;
            other = arg0->enemy;
            other->stateFlags |= 0x800000;
            d = colFindDeepest((LstHead *)btlHitWork, other);
            if (max < d) {
                max = d;
            }
        }
    }
    return max;
}

void bodyPushApart(Chr *a, s32 arg1) {
    Chr *o;
    f32 dist;
    f32 total;
    f32 wo;
    f32 wa;
    f32 v[3];
    f32 u[3];
    f32 w[3];
    s32 i;

    o = a->enemy;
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
        for (i = 6; i < a->bodySet->count; i++) {
            a->bodySet->ents[i].flags &= ~1;
        }
        for (i = 6; i < o->bodySet->count; i++) {
            o->bodySet->ents[i].flags &= ~1;
        }
    } else {
        a->bodySet->ents[5].flags |= 1;
        o->bodySet->ents[5].flags |= 1;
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
            v[0] = a->model->joints[0].jobj->mtx[2][2];
            v[1] = 0.0f;
            v[2] = -a->model->joints[0].jobj->mtx[0][2];
            if (a->stateFlags & 0x400000) {
                wo *= -1.0f;
            }
            pushVec((BtlVec *)u, (BtlVec *)v, dist, wo, total);
            v[0] = o->model->joints[0].jobj->mtx[2][2];
            v[1] = 0.0f;
            v[2] = -o->model->joints[0].jobj->mtx[0][2];
            if (o->stateFlags & 0x400000) {
                wa *= -1.0f;
            }
            pushVec((BtlVec *)w, (BtlVec *)v, dist, wa, total);
        }
        modelMove(a->model, u);
        modelMove(o->model, w);
        modelShiftJoints(a->model);
        modelShiftJoints(o->model);
    }
}

s32 wallPush(Chr *p, f32 *v) {
    s32 blocked = 0;
    s32 grounded = 0;
    f32 *dir = v;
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
    if (!(p->actionFlags & 0x100000) && !(p->enemy->actionFlags & 0x40000000)) {
        if (p->actionFlags & 0x4000000) {
            blocked = 1;
        }
        if ((p->actionFlags & 0x8000) && (p->actionFlags & 0x800)) {
            blocked = 1;
        }
    } else if (!(p->moveSetFlags & 0x10000000)) {
        blocked = 1;
    }
    if (p->moveSetFlags & 0x100000) {
        return 0;
    }
    if (p->chrState & 0x8000) {
        Btl_SetStageHitMasks(3, 2);
    }
    if (p->chrState & 0x10000) {
        Btl_SetStageHitMasks(2, 3);
    }
    if (Btl_FindHits(p, 4, 2) != NULL) {
        colSumPush((LstHead *)&btlHitWork[1]);
        info = (BtlHitInfo *)&sysWork;
        if (!(Btl_Abs(info->hitDir.x) < BTL_VEC_EPSILON) || !(Btl_Abs(info->hitDir.z) < BTL_VEC_EPSILON)) {
            p->effectFlags |= 2;
        }
    }
    if (p->actionFlags & 0x11) {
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
        if (p->actionFlags & 0x80008000) {
            if (p->actionFlags & 0x4000000) {
                if ((p->chrState & 0x10) && (p->chrState & 0x4000)) {
                    sysWork.msgArg0 = 1;
                    sysWork.msgArg1 = 1000;
                    sysWork.msgArg2 = 3;
                    taskSendAll(0x200);
                } else {
                    sysWork.msgArg0 = 1;
                    sysWork.msgArg1 = p->weight / 20;
                    sysWork.msgArg2 = 2;
                    if (sysWork.msgArg1 < 5) {
                        sysWork.msgArg1 = 5;
                    }
                    taskSendAll(0x200);
                }
            } else if (p->actionFlags & 0x800) {
                len = PSVECMag((Vec *) p->lastMove);
                sysWork.msgArg0 = 1;
                sysWork.msgArg1 = 0.01f * (p->weight * len);
                sysWork.msgArg2 = 1;
                if (sysWork.msgArg1 != 0) {
                    taskSendAll(0x200);
                }
            } else {
                len = PSVECMag((Vec *) p->lastMove);
                sysWork.msgArg0 = 1;
                sysWork.msgArg1 = 0.01f * (p->weight * len);
                sysWork.msgArg2 = 0;
                if (sysWork.msgArg1 != 0) {
                    taskSendAll(0x200);
                }
            }
        }
    } else {
        p->effectFlags |= 4;
    }
    best = pushVec->z = pushVec->y = pushVec->x = 0.0f;
    if (p->actionFlags & 0x11) {
        part = 0;
        last = 1;
    } else {
        part = 1;
        last = 4;
    }
    for (; part < last; part++) {
        info = (BtlHitInfo *)&sysWork;
        hitDir = &info->hitDir;
        if (Btl_FindHits(p, part, 2) != NULL) {
            colSumPush((LstHead *)&btlHitWork[1]);
            info->hitDir.y = 0.0f;
            if (!(__fabs(hitDir->x) < BTL_VEC_EPSILON) || !(__fabs(info->hitDir.z) < BTL_VEC_EPSILON)) {
                len = PSVECMag((Vec *) hitDir);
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
        if ((p->effectFlags & 4) && blocked) {
            return 0;
        }
        p->effectFlags |= 1;
        BtlVec_Add((BtlVec *)dir, pushVec, (BtlVec *)dir);
        BtlVec_NormalizeTo((BtlVec *)dir, (BtlVec *)p->wallDir);
        p->wallPos[0] = ((BtlVec *)dir)->x;
        p->wallPos[1] = ((BtlVec *)dir)->y;
        p->wallPos[2] = ((BtlVec *)dir)->z;
        BtlVec_Scale((BtlVec *)p->wallDir, pushVec, -2.0f);
        BtlVec_Add((BtlVec *)p->wallPos, pushVec, (BtlVec *)p->wallPos);
        rootX = Btl_GetRootX(p);
        p->wallPos[0] += rootX;
        rootY = Btl_GetRootY(p);
        p->wallPos[1] += rootY;
        rootZ = Btl_GetRootZ(p);
        p->wallPos[2] += rootZ;
        if (!(Btl_Abs(p->lastMove[0]) < BTL_VEC_EPSILON) || !(Btl_Abs(p->lastMove[2]) < BTL_VEC_EPSILON)) {
            face.x = p->lastMove[0];
            face.y = 0.0f;
            face.z = p->lastMove[2];
            BtlVec_Normalize(&face);
            if (BtlVec_Dot(&face, (BtlVec *)p->wallDir) < -0.2f) {
                p->stateFlags |= 0x1000000;
            }
            p->wallAngle = ((vecGetYaw(p->wallDir) + 0x8000 - vecGetYaw(&face)) << 16) >> 16;
        }
        return 1;
    }
    p->effectFlags &= ~4;
    return 0;
}

s32 wallPushRingOut(Chr *p) {
    BtlHitInfo *info;
    BtlHitWork *work;
    BtlVec *hitDir;
    Chr *q;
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
        info = (BtlHitInfo *)&sysWork;
        hitDir = &info->hitDir;
        if (Btl_FindWorkHits(p, i, 4, work) == NULL) {
            continue;
        }
        colSumPush(&work->hits);
        hitFlags = info->hitFlags;
        if (!(p->chrState & 0x400000)) {
            if (*hitFlags & 4) {
                p->chrState |= 0x400000;
                p->chrState |= 0x800;
                switch (p->damageFlags & 0xC) {
                case 8:
                    p->pendingAction = 0x59;
                    break;
                case 4:
                    p->pendingAction = 0x58;
                    break;
                }
                q = p->enemy;
                idx = (((0x41 - q->hitCount) * 0x7400) / 64 + 2) >> 2;
                p->damageBrake = 0.9375f;
                p->damageSpeed = 0.0f;
                p->accelY = -0.048828125f;
                p->speedY = 1.015625 * -Btl_Cos(idx);
                p->jumpSpeed = 0.390625 * -Btl_Sin(idx);
                if ((q->form & 0xF0) && (q->attackFlags & 0x480000)) {
                    p->speedY = 320.0f * p->speedY / 256.0f;
                }
                p->speedY = (4800.0f * p->speedY) / (f32)(p->weight + 0xFA0);
                p->jumpSpeed = (4800.0f * p->jumpSpeed) / (f32)(p->weight + 0xFA0);
                sndRequest(0x300, 0x11B, 0x7F00, 5);
                sndRequest(0x300, 0x40B, 0x7F00, 1);
                sndRequest(0x303, 0x40B, 0x7F00, 0x3C);
            }
        } else if (!(p->stateFlags & 0x40000)) {
            p->chrState &= ~0x400000;
        }
        if (!(Btl_Abs(hitDir->x) < BTL_VEC_EPSILON) || !(Btl_Abs(info->hitDir.z) < BTL_VEC_EPSILON)) {
            info->hitDir.y = 0.0f;
            len = PSVECMag((Vec *) hitDir);
            if (best < len) {
                best = len;
                pushVec->x = hitDir->x;
                pushVec->y = hitDir->y;
                pushVec->z = hitDir->z;
            }
        }
    }
    if (0.0f != best) {
        p->effectFlags |= 1;
        BtlVec_Add(&dir, pushVec, &dir);
        BtlVec_NormalizeTo(&dir, (BtlVec *)p->wallDir);
        p->wallPos[0] = dir.x;
        p->wallPos[1] = dir.y;
        p->wallPos[2] = dir.z;
        BtlVec_Scale((BtlVec *)p->wallDir, pushVec, -2.0f);
        BtlVec_Add((BtlVec *)p->wallPos, pushVec, (BtlVec *)p->wallPos);
        p->wallPos[0] += Btl_GetRootX(p);
        p->wallPos[1] += Btl_GetRootY(p);
        p->wallPos[2] += Btl_GetRootZ(p);
        if (!(Btl_Abs(p->lastMove[0]) < BTL_VEC_EPSILON) || !(Btl_Abs(p->lastMove[2]) < BTL_VEC_EPSILON)) {
            face.x = p->lastMove[0];
            face.y = 0.0f;
            face.z = p->lastMove[2];
            BtlVec_Normalize(&face);
            if (BtlVec_Dot(&face, (BtlVec *)p->wallDir) < -0.2f) {
                p->stateFlags |= 0x1000000;
            }
            p->wallAngle = ((vecGetYaw(p->wallDir) + 0x8000 - vecGetYaw(&face)) << 16) >> 16;
        }
        modelMove(p->model, (f32 *) &dir);
        modelShiftJoints(p->model);
        return 1;
    }
    return 0;
}

void wallUpdate(Chr *a, s32 arg1) {
    f32 tmp[3];
    f32 v1[3];
    f32 v2[3];
    s32 r3;
    s32 r31;
    s32 r30;
    Chr *b;

    b = a->enemy;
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
                modelShiftJoints(a->model);
                modelMove(b->model, v1);
                modelShiftJoints(b->model);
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
                    modelShiftJoints(a->model);
                } else {
                    vec_scale(tmp, v2, 0.75f);
                    tmp[0] += v1[0];
                    tmp[1] += v1[1];
                    tmp[2] += v1[2];
                    modelMove(a->model, tmp);
                    modelShiftJoints(a->model);
                }
                if (b->actionFlags & 0x8000) {
                    modelMove(b->model, v2);
                    modelShiftJoints(b->model);
                } else {
                    vec_scale(tmp, v1, 0.75f);
                    tmp[0] += v2[0];
                    tmp[1] += v2[1];
                    tmp[2] += v2[2];
                    modelMove(b->model, tmp);
                    modelShiftJoints(b->model);
                }
            } else {
                if (r31 != 0) {
                    modelMove(a->model, v1);
                    modelShiftJoints(a->model);
                }
                if (r30 != 0) {
                    modelMove(b->model, v2);
                    modelShiftJoints(b->model);
                }
            }
        }
    }
}

extern char lbl_8017E4D8[];
void chrPrintHit(Chr *arg0, s32 unused) {
    dbgPrintf(lbl_8017E4D8, arg0->attackActive, arg0->damageActive, arg0->hitCount, arg0->addedHits);
}

void chrDrawCollision(Chr *arg0) {
    u8 sp70[0x30];
    u8 sp40[0x30];
    u8 sp10[0x30];
    s32 pad[1];
    s32 var_r31 = 0;
    s32 mode = arg0->index;

    if (mode == 0) var_r31 = dbgOptions[0xE];
    if (mode == 1) var_r31 = dbgOptions[0xF];
    if (mode == 2) var_r31 = dbgOptions[0x10];
    if (mode == 3) var_r31 = dbgOptions[0x11];
    if (mode == 0) {
        if (dbgOptions[0x18] & 1) {
            colListDraw(2, 0, 0x408080C8, (LstHead *)&btlHitWork[1]);
        }
        if (dbgOptions[0x18] & 2) {
            colListDraw(0x1000, 0, 0x808040C8, (LstHead *)&btlHitWork[1]);
        }
        if (dbgOptions[0x18] & 4) {
            colListDraw(4, 0, 0x808080C8, (LstHead *)&btlHitWork[1]);
        }
    }
    if (var_r31 != 0) {
        if (var_r31 & 1) {
            f32 a;
            if (hitIsPossible(arg0, arg0->enemy) != 0) {
                colSetDraw((LstEnt *) arg0->hitSetA, 0xFF4040C8);
            }
            mtxSwapAxes((arg0->model)->joints[0].jobj->mtx, sp70);
            dbgDrawTriangle(0, sp70, (void *)0xFF0000C8, 5.0f, 1.0f);
            a = (f32)(arg0->modelAngle + arg0->attackDir);
            a /= 182.04f;
            PSMTXRotRad((f32 (*)[4]) sp40, 0x79, 0.017453292f * truncDecimals(2, -a));
            PSMTXRotRad((f32 (*)[4]) sp10, 0x78, 0.017453292f * truncDecimals(2, (f32)(0x4000 - arg0->attackAngle) / 182.04f));
            PSMTXConcat((f32 (*)[4]) sp40, (f32 (*)[4]) sp10, (f32 (*)[4]) sp10);
            mtxCopyTrans(sp70, sp40);
            mtxCopyTrans(sp70, sp10);
            dbgDrawQuad(0, sp40, (void *)0xFF00C8, 6.0f, 0.01f);
            {
                f32 x = (f32)(0.1 * (f32)arg0->attackPower + 5.0);
                f32 y = (f32)(0.1 * (f32)arg0->attackStun + 5.0);
                dbgDrawTriangle(0, sp10, (void *)0xFF00C8, x, 1.0f);
                dbgDrawTriangle(0, sp10, (void *)0xFFC8, y, 0.5f);
            }
            dbgDrawDisc(0, sp70, 0x404040C8, 0x808080C8, 0.2f);
        }
        if (var_r31 & 2) {
            colSetDraw((LstEnt *) arg0->hitSetB, 0x4040FFC8);
        }
        if (var_r31 & 4) {
            colSetDraw((LstEnt *) arg0->bodySet, 0x40FF40C8);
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

void lifeInit(Chr *arg0, s32 unused1) {
    M2C_UNK lifeReset();
    arg0->recoverCount = 0;
    arg0->pendingDamage = 0;
    arg0->addedDamage = 0;
    arg0->lastDamage = 0;
    arg0->pendingBeast = 0;
    lifeReset();
}

s32 gaugeIsReady(Chr *arg0, s32 unused1) {
    return arg0->beast >= 0x1E00;
}

s32 gaugeExists(Chr *arg0) {
    if ((s32) arg0->beast < 0) {
        return 0;
    }
    return 1;
}
