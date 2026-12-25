/* 0x800393D8-0x8003AA6C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_8001E430.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003B800.h"
#include "auto/text_80046AE8.h"
#include "dolphin/mtx.h"

extern char lbl_8017EBA8[];

typedef struct Fn3999CInfo { char pad0[0x30]; f32 f30; } Fn3999CInfo;
typedef struct Fn3999CMid { char pad0[0x38]; Fn3999CInfo *f38; } Fn3999CMid;
void moveInit(Chr *arg0, s32 unused1) {
    f32 z;
    arg0->moveFlags = 0;
    arg0->moveDir = 0;
    z = 0.0f;
    arg0->moveSpeed = z;
    arg0->moveAccel = z;
    arg0->speedY = z;
    arg0->accelY = z;
    arg0->jumpDir = 0;
    arg0->jumpSpeed = z;
    arg0->jumpAccel = z;
    arg0->damageDir = 0;
    arg0->damageSpeed = z;
    arg0->damageBrake = z;
    arg0->turnDir = 0;
    arg0->turnSpeed = z;
    arg0->unk1E4 = z;
    arg0->turnTime = 0;
    arg0->move[0] = z;
    arg0->move[1] = z;
    arg0->move[2] = z;
    arg0->unk1F8 = z;
    arg0->lastMove[0] = z;
    arg0->lastMove[1] = z;
    arg0->lastMove[2] = z;
    arg0->unk208 = z;
    arg0->turnDelta = 0;
}

typedef struct F3A254Tbl {
    char pad[0xC]; f32 c; char pad2[0x1C]; f32 x2c;
} F3A254Tbl;
void moveApply(Chr *arg0, s32 unused1) {
    modelMove(arg0->model, (f32 *)((s32) arg0 + 0x1EC));
    modelRotate(arg0->model, arg0->turnDelta);
}

void moveStoreDelta(Chr *arg0) {
    f32 v[3];
    f32 a;
    modelGetPos(arg0->model, v);
    arg0->lastMove[0] = v[0] - arg0->pos[0];
    arg0->lastMove[1] = v[1] - arg0->pos[1];
    arg0->lastMove[2] = v[2] - arg0->pos[2];
}

typedef struct { f32 x, y, z; } V3_394;

static inline void V3_394_sub(V3_394 *r, V3_394 *a, V3_394 *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }

/* Not `inline`: its constants are pooled here, before moveUpdatePos's. */
static f32 sqrtf_80039694(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

static inline void V3_394_copy(V3_394 *r, V3_394 *a) { r->x = a->x; r->y = a->y; r->z = a->z; }

static inline void V3_394_lerp(V3_394 *r, V3_394 *a, V3_394 *b, f32 t) {
    r->x = t * (b->x - a->x) + a->x;
    r->y = t * (b->y - a->y) + a->y;
    r->z = t * (b->z - a->z) + a->z;
}

static inline f32 (*modelGetJointMtx(Model *model, int joint))[4] {
    return model->joints[joint].jobj->mtx;
}

static inline void mtxGetPos(f32 (*mtx)[4], V3_394 *pos) {
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

/* World position of one of the model's joints. */
static inline void modelGetJointPos(Model *model, int joint, V3_394 *pos) {
    f32 (*mtx)[4] = modelGetJointMtx(model, joint);
    mtxGetPos(mtx, pos);
}

/* World height of a joint: the Y translation of its matrix at 0x44. */
static inline f32 jointGetPosY(HSD_JObj *jobj) { return ((f32 *) jobj->mtx)[7]; }

void moveUpdatePos(Chr *arg0, s32 arg1) {
    f32 d[3];
    f32 v[3];
    ModelJoint *joints;
    f32 a, b, c;
    f32 t;

    v[0] = *(f32 *)((char *)stageGetCenterMtx(0) + 0xC);
    v[1] = stageGetGroundY(0);
    v[2] = *(f32 *)((char *)stageGetCenterMtx(0) + 0x2C);
    modelGetPos(arg0->model, (f32 *)arg0->pos);
    arg0->modelAngle = modelGetAngle(arg0->model);
    arg0->angle = moveAngleToDir(arg0, arg0->modelAngle);
    V3_394_sub((V3_394 *)d, (V3_394 *)arg0->pos, (V3_394 *)v);
    arg0->centerAngle = ((mathAtan2(d[0], -d[2]) - arg0->modelAngle) << 16) >> 16;
    arg0->centerDist = PSVECMag((Vec *) d);
    joints = arg0->model->joints;
    a = jointGetPosY(joints[3].jobj);
    b = jointGetPosY(joints[20].jobj);
    c = jointGetPosY(joints[17].jobj);
    t = arg0->groundY;
    arg0->stateFlags &= ~0x40000;
    if (a > 4.0 + t && b > 4.0 + t && c > 4.0 + t) {
        arg0->stateFlags |= 0x40000;
    }
}

s32 moveAngleToDir(Chr *arg0, s32 arg1) {
    return ((arg1 + (s32) (182.04445f * arg0->model->joints[0].quat.w)) << 16) >> 16;
}

s32 moveDirToAngle(Chr *arg0, s32 arg1) {
    return ((arg1 - (s32) (182.04445f * arg0->model->joints[0].quat.w)) << 16) >> 16;
}

/* Heading of a vector in the ground plane. */
static inline s32 V3_394_yaw(V3_394 *v) { return mathAtan2(v->x, -v->z); }

/* Drops two points onto the ground plane. */
static inline void flattenPoints(f32 *a, f32 *b) {
    f32 ground = 0.0f;
    a[1] = ground;
    b[1] = ground;
}


void moveUpdateTarget(Chr *self, int unused) {
    f32 a[3];
    f32 b[3];
    f32 mid1[3];
    f32 mid0[3];
    f32 tgt[3];
    f32 pos[3];
    f32 d[3];
    Chr *arg0 = self;
    Chr *p;

    p = arg0->enemy;
    if (p != NULL && p->model == NULL) {
        p = NULL;
    }
    arg0->moveFlags &= ~3;
    arg0->turnDelta = 0;
    arg0->move[0] = 0.0f;
    arg0->move[1] = 0.0f;
    arg0->move[2] = 0.0f;
    pos[0] = *(f32 *)((u8 *)stageGetCenterMtx(0) + 0xC);
    pos[1] = stageGetGroundY(0);
    pos[2] = *(f32 *)((u8 *)stageGetCenterMtx(0) + 0x2C);
    if (p != NULL) {
        modelGetJointPos(p->model, 6, (V3_394 *)a);
        modelGetJointPos(p->model, 3, (V3_394 *)b);
        V3_394_lerp((V3_394 *)mid0, (V3_394 *)b, (V3_394 *)a, 0.5f);
        V3_394_copy((V3_394 *)tgt, (V3_394 *)p->pos);
    } else {
        V3_394_copy((V3_394 *)mid0, (V3_394 *)pos);
        V3_394_copy((V3_394 *)tgt, (V3_394 *)pos);
    }
    modelGetJointPos(arg0->model, 6, (V3_394 *)a);
    modelGetJointPos(arg0->model, 3, (V3_394 *)b);
    V3_394_lerp((V3_394 *)mid1, (V3_394 *)b, (V3_394 *)a, 0.5f);
    V3_394_sub((V3_394 *)d, (V3_394 *)arg0->pos, (V3_394 *)tgt);
    arg0->angleDiff = ((V3_394_yaw((V3_394 *)d) - arg0->modelAngle) << 16) >> 16;
    arg0->enemyPitch = mathAtan2(d[1], sqrtf_80039694(d[0] * d[0] + d[2] * d[2]));
    arg0->heightDiff = arg0->pos[1] - tgt[1];
    flattenPoints(mid0, mid1);
    arg0->enemyDist = PSVECDistance((Vec *) mid1, (Vec *) mid0);
}

/* Limits an angle to -lim..lim. */
static inline s32 clampAngle(s32 ang, s32 lim) {
    return (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
}

void moveUpdateTurn(Chr *p, s32 arg1) {
    s32 ang;
    s32 out;
    s32 lim;
    Chr *obj;

    ang = p->angleDiff;
    p->stateFlags &= 0xFFAFFBFF;
    out = 0;
    if (__abs(ang) > 0x4000) {
        p->stateFlags |= 0x400000;
    }
    ang = ((p->angleDiff - (s32) (182.04445f * ((Fn3999CMid *) p->model)->f38->f30)) << 16) >> 16;
    if (__abs(ang) > 0x3555) {
        p->stateFlags |= 0x400;
    }
    if (__abs(ang) > 0x5555) {
        p->stateFlags |= 0x100000;
    }
    obj = p->enemy;
    if (obj != NULL) {
        if (!(obj->moveSetFlags & 0x04000000)) {
            if (p->stateFlags & 0x20000) {
                lim = (p->rate * 0xB60) / 256;
                if (p->stateFlags & 0x08000000) {
                    if (__abs(ang) > p->turnDir || (p->moveFlags & 4)) {
                        ang = ((ang - 0x8000) << 16) >> 16;
                        out = (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
                    }
                } else {
                    if (__abs(ang) < p->turnDir || (p->moveFlags & 4)) {
                        out = clampAngle(ang, lim);
                    }
                }
            } else if (p->moveSetFlags & 0x02000000) {
                lim = (p->rate * 0x222) / 256;
                if (__abs(ang) <= 0x2AAA) {
                    out = (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
                } else if (__abs(ang) >= 0x5555) {
                    ang = ((ang - 0x8000) << 16) >> 16;
                    out = (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
                }
            } else if ((p->moveSetFlags & 0x08000000) && (obj->actionFlags & 0x02000000)) {
                lim = (p->rate * 0x5B0) / 256;
                if (__abs(ang) <= 0x2AAA) {
                    out = (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
                } else if (__abs(ang) >= 0x5555) {
                    ang = ((ang - 0x8000) << 16) >> 16;
                    out = (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
                }
            }
        }
        if (p->turnTime != 0) {
            p->turnTime -= p->rate;
            if (p->turnTime <= 0) {
                p->turnTime = 0;
                p->stateFlags &= ~0x20000;
            }
        }
        if (out != 0) {
            p->turnDelta = out;
            p->moveFlags |= 2;
        }
    }
}

static inline f32 tbl_sin(s32 angle) {
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

void moveUpdateJump(Chr *arg0) {
    f32 r;
    f32 a;
    f32 b;
    f32 d;
    s32 angle;

    d = arg0->pos[1] - arg0->groundY;
    a = arg0->speedY;
    b = arg0->accelY;
    r = 0.0f;
    if (!(d < 0.05) || !(d > -0.05) || b != 0.0f || a != 0.0f) {
        if (!(arg0->moveSetFlags & 0x2000) && (a != 0.0f || b != 0.0f)) {
            angle = arg0->jumpDir + (arg0->angle + arg0->turnDelta);
            arg0->move[0] += arg0->jumpSpeed * -tbl_sin(angle);
            arg0->move[2] += arg0->jumpSpeed * tbl_cos(angle);
            arg0->moveFlags |= 1;
            if (arg0->jumpSpeed > 0.0f) {
                arg0->jumpSpeed += arg0->jumpAccel;
                arg0->jumpSpeed = (arg0->jumpSpeed < -100.0) ? -100.0 : (arg0->jumpSpeed > 100.0) ? 100.0 : arg0->jumpSpeed;
                if (arg0->jumpSpeed < 0.0f) {
                    arg0->jumpSpeed = arg0->jumpAccel = 0.0f;
                }
            } else if (arg0->jumpSpeed > 0.0f) {
                arg0->jumpSpeed += arg0->jumpAccel;
                arg0->jumpSpeed = (arg0->jumpSpeed < -100.0) ? -100.0 : (arg0->jumpSpeed > 100.0) ? 100.0 : arg0->jumpSpeed;
                if (arg0->jumpSpeed > 0.0f) {
                    arg0->jumpSpeed = arg0->jumpAccel = 0.0f;
                }
            }
        }
        if (!(arg0->moveSetFlags & 0x800) && a <= 0.0f) {
            r = a;
            b *= arg0->rate;
            a += b / 256.0f;
            arg0->speedY = a;
        } else if (!(arg0->moveSetFlags & 0x1000) && a > 0.0f) {
            r = a;
            b *= arg0->rate;
            a += b / 256.0f;
            if (a > 100.0) {
                a = 100.0f;
            }
            arg0->speedY = a;
        }
        if (r != 0.0f) {
            arg0->move[1] += r;
            arg0->moveFlags |= 1;
        }
    }
}

void moveCheckLanding(Chr *arg0, s32 arg1) {
    union { f64 d[2]; f32 f[4]; } sp;
    f32 f2, f3, f4, f31;

    f2 = arg0->pos[1];
    f31 = arg0->groundY;
    f3 = arg0->speedY;
    f4 = arg0->accelY;
    arg0->stateFlags &= 0xFFFFFE7F;
    if (!((f2 - f31) < 0.05) || !((f2 - f31) > -0.05) || (0.0f != f4) || (0.0f != f3)) {
        arg0->stateFlags |= 0x80;
        if (((f2 + f3) - 0.0001f < f31) && !(arg0->actionFlags & 0x01000000)) {
            arg0->stateFlags &= 0xFFFFFF7F;
            arg0->effectFlags |= 0x80000;
            arg0->speedY = arg0->accelY = 0.0f;
            modelGetPos(arg0->model, sp.f);
            sp.f[1] = f31;
            modelSetPos(arg0->model, sp.f);
            modelShiftJoints(arg0->model);
            return;
        }
        if (f3 < 0.0f) {
            arg0->stateFlags |= 0x100;
        }
    }
}

void moveUpdateSpeed(Chr *arg0, s32 unused1) {
    f32 *p = (f32 *)arg0;
    f32 t = p[0x6D];
    s32 idx = arg0->angle + arg0->moveDir;
    if (t > 0.0f) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -sinTable[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * sinTable[(k + 0x1000) & 0x3FFF] + p[0x7D];
        arg0->moveFlags |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        p[0x6D] = (p[0x6D] < -100.0) ? -100.0 : (p[0x6D] > 100.0) ? 100.0 : p[0x6D];
        if (p[0x6D] < 0.0f) {
            p[0x6E] = 0.0f;
            p[0x6D] = 0.0f;
        }
    } else if (t < 0.0f) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -sinTable[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * sinTable[(k + 0x1000) & 0x3FFF] + p[0x7D];
        arg0->moveFlags |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        p[0x6D] = (p[0x6D] < -100.0) ? -100.0 : (p[0x6D] > 100.0) ? 100.0 : p[0x6D];
        if (p[0x6D] > 0.0f) {
            p[0x6E] = 0.0f;
            p[0x6D] = 0.0f;
        }
    }
    t = p[0x75];
    if (t > 0.0f) {
        p[0x7B] = t * -*(f32 *)((char *)sinTable + ((arg0->damageDir + 2) & 0xFFFC)) + p[0x7B];
        p[0x7D] = p[0x75] * sinTable[(((arg0->damageDir + 2) >> 2) + 0x1000) & 0x3FFF] + p[0x7D];
        arg0->moveFlags |= 1;
        p[0x75] = p[0x75] * p[0x76];
        p[0x75] = (p[0x75] < -100.0) ? -100.0 : (p[0x75] > 100.0) ? 100.0 : p[0x75];
    }
}

void moveSnapToEnemy(Chr *arg0) {
    f32 v[3];
    f32 w[4];
    f32 t[3];
    F3A254Tbl *p;
    s32 f;
    if (arg0->effectFlags & 0x60000) {
        arg0->effectFlags &= 0xFFFDFFFF;
        v[0] = ((F3A254Obj *) arg0->enemy->model)->c8 - ((F3A254Obj *) arg0->model)->c8;
        v[1] = ((F3A254Obj *) arg0->enemy->model)->a8 - ((F3A254Obj *) arg0->model)->a8;
        v[2] = ((F3A254Obj *) arg0->enemy->model)->b8 - ((F3A254Obj *) arg0->model)->b8;
        modelMove(arg0->model, v);
        modelShiftJoints(arg0->model);
    }
    f = arg0->effectFlags;
    if (f & 0x80) {
        p = (F3A254Tbl *)(((F3A254Obj *) arg0->enemy->model)->unk38->unk2C4 + 0x44);
        arg0->effectFlags = f & 0xFFFFFF7F;
        w[0] = p->c - ((F3A254Obj *) arg0->model)->c8;
        w[2] = p->x2c - ((F3A254Obj *) arg0->model)->b8;
        w[1] = 0.0f;
        modelMove(arg0->model, w);
        modelShiftJoints(arg0->model);
    }
}

/* Angle units to degrees: 360 / 65536. */
#define ANGLE_TO_DEG 0.0054931640625f
void movePrintPos(Chr *arg0, s32 unused) {
    dbgPrintf(lbl_8017EBA8, arg0->pos[0], arg0->pos[1], arg0->pos[2], ANGLE_TO_DEG * arg0->angle, ANGLE_TO_DEG * arg0->modelAngle);
    dbgPrintf(lbl_8017EBA8 + 0x2C, arg0->groundY, stageGetGroundY(0));
    dbgPrintf(lbl_8017EBA8 + 0x4C, ANGLE_TO_DEG * arg0->angleDiff, ANGLE_TO_DEG * arg0->enemyPitch, arg0->enemyDist, arg0->heightDiff);
    dbgPrintf(lbl_8017EBA8 + 0x70, ANGLE_TO_DEG * arg0->centerAngle, arg0->centerDist);
}

extern char lbl_801FE0D8;
void movePrintSpeed(Chr *a, s32 unused) {
    char *s = lbl_8017EBA8;
    dbgPrintf(&lbl_801FE0D8, a->moveFlags);
    dbgPrintf(s + 0x88, ANGLE_TO_DEG * a->moveDir, a->moveSpeed, a->moveAccel);
    dbgPrintf(s + 0xA8, ANGLE_TO_DEG * a->damageDir, a->damageSpeed, a->damageBrake);
    dbgPrintf(s + 0xC8, ANGLE_TO_DEG * a->jumpDir, a->jumpSpeed, a->jumpAccel);
    dbgPrintf(s + 0xE8, a->speedY, a->accelY);
    dbgPrintf(s + 0x100, ANGLE_TO_DEG * a->turnDir, ANGLE_TO_DEG * a->turnSpeed, a->turnTime);
    dbgPrintf(s + 0x11C, ANGLE_TO_DEG * a->turnDelta, a->move[0], a->move[1], a->move[2]);
}

void movePrintMtx(Chr *arg0, s32 unused) {
    extern char lbl_801FE0E0;
    extern char lbl_801FE0E4;
    extern char lbl_801FE0EC;
    extern char lbl_801FE0F4;
    char *s = lbl_8017EBA8;
    f32 *p;
    f32 tmp[6];
    dbgPrintf(&lbl_801FE0E0);
    p = arg0->model->mtx[0];
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0E4);
    p = arg0->model->poseMtx[0];
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0EC);
    p = arg0->model->joints[0].jobj->mtx[0];
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0F4);
    p = arg0->model->joints[3].jobj->mtx[0];
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
}

extern u16 lbl_8017ED08[8];
void inputResetConfig(s32 arg0) {
    u16 *s = lbl_8017ED08;
    u16 *d = (u16 *)&saveData;
    int j;
    for (j = 0; j < 8; j++) d[0x48A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x492 + j] = s[j];
    for (j = 0; j < 8; j++) d[0x49A + j] = s[j];
    for (j = 0; j < 8; j++) d[0x4A2 + j] = s[j];
}

u16 inputMapButtons(void *p, s32 arg1) {
    u16 *arg0 = p;
    u16 var_r0 = 0;
    if (dbgOptions[0] != 0) {
        if (arg1 & 0x80000) var_r0 |= 1;
        if (arg1 & 0x40000) var_r0 |= 2;
        if (arg1 & 0x10000) var_r0 |= 4;
        if (arg1 & 0x20000) var_r0 |= 8;
    } else {
        if (arg1 & 0x80002) var_r0 |= 1;
        if (arg1 & 0x40001) var_r0 |= 2;
        if (arg1 & 0x10008) var_r0 |= 4;
        if (arg1 & 0x20004) var_r0 |= 8;
        if (arg1 & 0x10) var_r0 |= arg0[6];
    }
    if (arg1 & 0x200) var_r0 |= arg0[0];
    if (arg1 & 0x100) var_r0 |= arg0[1];
    if (arg1 & 0x400) var_r0 |= arg0[2];
    if (arg1 & 0x800) var_r0 |= arg0[3];
    if (arg1 & 0x40) var_r0 |= arg0[4];
    if (arg1 & 0x20) var_r0 |= arg0[5];
    return var_r0;
}

void inputClear(Chr *arg0) {
    arg0->padPrev = 0;
    arg0->padHeld = 0;
    arg0->padPressed = 0;
    arg0->padNew = 0;
    arg0->padReleased = 0;
    arg0->padRecent = 0;
    arg0->padRepeat = 0;
    arg0->padHolding = 0;
}
