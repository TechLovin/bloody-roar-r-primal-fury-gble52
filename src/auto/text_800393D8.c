/* 0x800393D8-0x8003A81C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_80010120.h"
#include "auto/text_8001E430.h"
#include "auto/text_800393D8.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80046AE8.h"
#include "dolphin/mtx.h"

void moveInit(Chr *chr, s32 unused1) {
    f32 z;
    chr->moveFlags = 0;
    chr->moveDir = 0;
    z = 0.0f;
    chr->moveSpeed = z;
    chr->moveAccel = z;
    chr->speedY = z;
    chr->accelY = z;
    chr->jumpDir = 0;
    chr->jumpSpeed = z;
    chr->jumpAccel = z;
    chr->damageDir = 0;
    chr->damageSpeed = z;
    chr->damageBrake = z;
    chr->turnDir = 0;
    chr->turnSpeed = z;
    chr->unk1E4 = z;
    chr->turnTime = 0;
    chr->move.x = z;
    chr->move.y = z;
    chr->move.z = z;
    chr->unk1F8 = z;
    chr->lastMove.x = z;
    chr->lastMove.y = z;
    chr->lastMove.z = z;
    chr->unk208 = z;
    chr->turnDelta = 0;
}

void moveApply(Chr *chr, s32 unused1) {
    modelMove(chr->model, &chr->move);
    modelRotate(chr->model, chr->turnDelta);
}

void moveStoreDelta(Chr *chr, s32 unused1) {
    Vec v;
    modelGetPos(chr->model, &v);
    chr->lastMove.x = v.x - chr->pos[0];
    chr->lastMove.y = v.y - chr->pos[1];
    chr->lastMove.z = v.z - chr->pos[2];
}

static inline void V3_394_sub(Vec *r, Vec *a, Vec *b) { r->x = a->x - b->x; r->y = a->y - b->y; r->z = a->z - b->z; }

/* Not `inline`: its constants are pooled here, before moveUpdatePos's. */
static f32 sqrtf_80039694(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = x * guess;
        return y;
    }
    return x;
}

static inline void V3_394_copy(Vec *r, Vec *a) { r->x = a->x; r->y = a->y; r->z = a->z; }

static inline void V3_394_lerp(Vec *r, Vec *a, Vec *b, f32 t) {
    r->x = t * (b->x - a->x) + a->x;
    r->y = t * (b->y - a->y) + a->y;
    r->z = t * (b->z - a->z) + a->z;
}

static inline f32 (*modelGetJointMtx(Model *model, int joint))[4] {
    return model->joints[joint].jobj->mtx;
}

static inline void mtxGetPos(f32 (*mtx)[4], Vec *pos) {
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

/* World position of one of the model's joints. */
static inline void modelGetJointPos(Model *model, int joint, Vec *pos) {
    f32 (*mtx)[4] = modelGetJointMtx(model, joint);
    mtxGetPos(mtx, pos);
}

/* World height of a joint: the Y translation of its matrix at 0x44. */
static inline f32 jointGetPosY(HSD_JObj *jobj) { return jobj->mtx[1][3]; }

void moveUpdatePos(Chr *chr, s32 unused1) {
    Vec d;
    f32 v[3];
    ModelJoint *joints;
    f32 a, b, c;
    f32 t;

    v[0] = stageGetCenterMtx(0)[0][3];
    v[1] = stageGetGroundY(0);
    v[2] = stageGetCenterMtx(0)[2][3];
    modelGetPos(chr->model, (Vec *) chr->pos);
    chr->modelAngle = modelGetAngle(chr->model);
    chr->angle = moveAngleToDir(chr, chr->modelAngle);
    V3_394_sub(&d, (Vec *)chr->pos, (Vec *)v);
    chr->centerAngle = ((mathAtan2(d.x, -d.z) - chr->modelAngle) << 16) >> 16;
    chr->centerDist = PSVECMag(&d);
    joints = chr->model->joints;
    a = jointGetPosY(joints[3].jobj);
    b = jointGetPosY(joints[20].jobj);
    c = jointGetPosY(joints[17].jobj);
    t = chr->groundY;
    chr->stateFlags &= ~0x40000;
    if (a > 4.0 + t && b > 4.0 + t && c > 4.0 + t) {
        chr->stateFlags |= 0x40000;
    }
}

s32 moveAngleToDir(Chr *chr, s32 angle) {
    return ((angle + (s32) (182.04445f * chr->model->joints[0].quat.w)) << 16) >> 16;
}

s32 moveDirToAngle(Chr *chr, s32 dir) {
    return ((dir - (s32) (182.04445f * chr->model->joints[0].quat.w)) << 16) >> 16;
}

/* Heading of a vector in the ground plane. */
static inline s32 V3_394_yaw(Vec *v) { return mathAtan2(v->x, -v->z); }

/* Drops two points onto the ground plane. */
static inline void flattenPoints(Vec *a, f32 *b) {
    f32 ground = 0.0f;
    a->y = ground;
    b[1] = ground;
}

void moveUpdateTarget(Chr *self, int unused) {
    f32 a[3];
    f32 b[3];
    f32 mid1[3];
    Vec mid0;
    f32 tgt[3];
    f32 pos[3];
    f32 d[3];
    Chr *chr = self;
    Chr *p;

    p = chr->enemy;
    if (p != NULL && p->model == NULL) {
        p = NULL;
    }
    chr->moveFlags &= ~3;
    chr->turnDelta = 0;
    chr->move.x = 0.0f;
    chr->move.y = 0.0f;
    chr->move.z = 0.0f;
    pos[0] = stageGetCenterMtx(0)[0][3];
    pos[1] = stageGetGroundY(0);
    pos[2] = stageGetCenterMtx(0)[2][3];
    if (p != NULL) {
        modelGetJointPos(p->model, 6, (Vec *)a);
        modelGetJointPos(p->model, 3, (Vec *)b);
        V3_394_lerp(&mid0, (Vec *)b, (Vec *)a, 0.5f);
        V3_394_copy((Vec *)tgt, (Vec *)p->pos);
    } else {
        V3_394_copy(&mid0, (Vec *)pos);
        V3_394_copy((Vec *)tgt, (Vec *)pos);
    }
    modelGetJointPos(chr->model, 6, (Vec *)a);
    modelGetJointPos(chr->model, 3, (Vec *)b);
    V3_394_lerp((Vec *)mid1, (Vec *)b, (Vec *)a, 0.5f);
    V3_394_sub((Vec *)d, (Vec *)chr->pos, (Vec *)tgt);
    chr->angleDiff = ((V3_394_yaw((Vec *)d) - chr->modelAngle) << 16) >> 16;
    chr->enemyPitch = mathAtan2(d[1], sqrtf_80039694(d[0] * d[0] + d[2] * d[2]));
    chr->heightDiff = chr->pos[1] - tgt[1];
    flattenPoints(&mid0, mid1);
    chr->enemyDist = PSVECDistance((Vec *) mid1, &mid0);
}

/* Limits an angle to -lim..lim. */
static inline s32 clampAngle(s32 ang, s32 lim) {
    return (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
}

void moveUpdateTurn(Chr *p, s32 unused1) {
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
    ang = ((p->angleDiff - (s32) (182.04445f * p->model->joints->quat.w)) << 16) >> 16;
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

void moveUpdateJump(Chr *chr, s32 unused1) {
    f32 r;
    f32 a;
    f32 b;
    f32 d;
    s32 angle;

    d = chr->pos[1] - chr->groundY;
    a = chr->speedY;
    b = chr->accelY;
    r = 0.0f;
    if (!(d < 0.05) || !(d > -0.05) || b != 0.0f || a != 0.0f) {
        if (!(chr->moveSetFlags & 0x2000) && (a != 0.0f || b != 0.0f)) {
            angle = chr->jumpDir + (chr->angle + chr->turnDelta);
            chr->move.x += chr->jumpSpeed * -sinTable[((angle + 2) >> 2) & 0x3FFF];
            chr->move.z += chr->jumpSpeed * sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
            chr->moveFlags |= 1;
            if (chr->jumpSpeed > 0.0f) {
                chr->jumpSpeed += chr->jumpAccel;
                chr->jumpSpeed = (chr->jumpSpeed < -100.0) ? -100.0 : (chr->jumpSpeed > 100.0) ? 100.0 : chr->jumpSpeed;
                if (chr->jumpSpeed < 0.0f) {
                    chr->jumpSpeed = chr->jumpAccel = 0.0f;
                }
            } else if (chr->jumpSpeed > 0.0f) {
                chr->jumpSpeed += chr->jumpAccel;
                chr->jumpSpeed = (chr->jumpSpeed < -100.0) ? -100.0 : (chr->jumpSpeed > 100.0) ? 100.0 : chr->jumpSpeed;
                if (chr->jumpSpeed > 0.0f) {
                    chr->jumpSpeed = chr->jumpAccel = 0.0f;
                }
            }
        }
        if (!(chr->moveSetFlags & 0x800) && a <= 0.0f) {
            r = a;
            b *= chr->rate;
            a += b / 256.0f;
            chr->speedY = a;
        } else if (!(chr->moveSetFlags & 0x1000) && a > 0.0f) {
            r = a;
            b *= chr->rate;
            a += b / 256.0f;
            if (a > 100.0) {
                a = 100.0f;
            }
            chr->speedY = a;
        }
        if (r != 0.0f) {
            chr->move.y += r;
            chr->moveFlags |= 1;
        }
    }
}

void moveCheckLanding(Chr *chr, s32 unused1) {
    union { f64 d[2]; f32 f[4]; } sp;
    f32 y, speedY, accelY, groundY;

    y = chr->pos[1];
    groundY = chr->groundY;
    speedY = chr->speedY;
    accelY = chr->accelY;
    chr->stateFlags &= 0xFFFFFE7F;
    if (!((y - groundY) < 0.05) || !((y - groundY) > -0.05) || (0.0f != accelY) || (0.0f != speedY)) {
        chr->stateFlags |= 0x80;
        if (((y + speedY) - 0.0001f < groundY) && !(chr->actionFlags & 0x01000000)) {
            chr->stateFlags &= 0xFFFFFF7F;
            chr->effectFlags |= 0x80000;
            chr->speedY = chr->accelY = 0.0f;
            modelGetPos(chr->model, (Vec *) sp.f);
            sp.f[1] = groundY;
            modelSetPos(chr->model, (Vec *) sp.f);
            modelShiftJoints(chr->model);
            return;
        }
        if (speedY < 0.0f) {
            chr->stateFlags |= 0x100;
        }
    }
}

void moveUpdateSpeed(Chr *chr, s32 unused1) {
    f32 t = chr->moveSpeed;
    s32 idx = chr->angle + chr->moveDir;
    if (t > 0.0f) {
        s32 k = (idx + 2) >> 2;
        chr->move.x += t * -sinTable[k & 0x3FFF];
        chr->move.z += chr->moveSpeed * sinTable[(k + 0x1000) & 0x3FFF];
        chr->moveFlags |= 1;
        chr->moveSpeed += chr->moveAccel;
        chr->moveSpeed = (chr->moveSpeed < -100.0) ? -100.0 : (chr->moveSpeed > 100.0) ? 100.0 : chr->moveSpeed;
        if (chr->moveSpeed < 0.0f) {
            chr->moveAccel = 0.0f;
            chr->moveSpeed = 0.0f;
        }
    } else if (t < 0.0f) {
        s32 k = (idx + 2) >> 2;
        chr->move.x += t * -sinTable[k & 0x3FFF];
        chr->move.z += chr->moveSpeed * sinTable[(k + 0x1000) & 0x3FFF];
        chr->moveFlags |= 1;
        chr->moveSpeed += chr->moveAccel;
        chr->moveSpeed = (chr->moveSpeed < -100.0) ? -100.0 : (chr->moveSpeed > 100.0) ? 100.0 : chr->moveSpeed;
        if (chr->moveSpeed > 0.0f) {
            chr->moveAccel = 0.0f;
            chr->moveSpeed = 0.0f;
        }
    }
    t = chr->damageSpeed;
    if (t > 0.0f) {
        chr->move.x += t * -sinTable[((chr->damageDir + 2) >> 2) & 0x3FFF];
        chr->move.z += chr->damageSpeed * sinTable[(((chr->damageDir + 2) >> 2) + 0x1000) & 0x3FFF];
        chr->moveFlags |= 1;
        chr->damageSpeed *= chr->damageBrake;
        chr->damageSpeed = (chr->damageSpeed < -100.0) ? -100.0 : (chr->damageSpeed > 100.0) ? 100.0 : chr->damageSpeed;
    }
}

void moveSnapToEnemy(Chr *chr, s32 unused1) {
    Vec v;
    f32 w[4];
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    MtxPtr mtx;
    s32 f;
    if (chr->effectFlags & 0x60000) {
        chr->effectFlags &= 0xFFFDFFFF;
        v.x = chr->enemy->model->mtx[2][3] - chr->model->mtx[2][3];
        v.y = chr->enemy->model->mtx[0][3] - chr->model->mtx[0][3];
        v.z = chr->enemy->model->mtx[1][3] - chr->model->mtx[1][3];
        modelMove(chr->model, &v);
        modelShiftJoints(chr->model);
    }
    f = chr->effectFlags;
    if (f & 0x80) {
        mtx = chr->enemy->model->joints[3].jobj->mtx;
        chr->effectFlags = f & 0xFFFFFF7F;
        w[0] = mtx[0][3] - chr->model->mtx[2][3];
        w[2] = mtx[2][3] - chr->model->mtx[1][3];
        w[1] = 0.0f;
        modelMove(chr->model, (Vec *) w);
        modelShiftJoints(chr->model);
    }
}

/* Angle units to degrees: 360 / 65536. */
#define ANGLE_TO_DEG 0.0054931640625f
void movePrintPos(Chr *chr, s32 unused) {
    dbgPrintf("POS(%4.2f,%4.2f,%4.2f)DIR(%4.2f)ROT(%4.2f)\n", chr->pos[0], chr->pos[1], chr->pos[2], ANGLE_TO_DEG * chr->angle, ANGLE_TO_DEG * chr->modelAngle);
    dbgPrintf("FLOOR(%4.2f)RINGFLOOR(%4.2f)\n", chr->groundY, stageGetGroundY(0));
    dbgPrintf("TDIR(%4.2f,%4.2f)DIST(%4.2f,%4.2f)\n", ANGLE_TO_DEG * chr->angleDiff, ANGLE_TO_DEG * chr->enemyPitch, chr->enemyDist, chr->heightDiff);
    dbgPrintf("CDIR(%4.2f)DIST(%4.2f)\n", ANGLE_TO_DEG * chr->centerAngle, chr->centerDist);
}

void movePrintSpeed(Chr *a, s32 unused) {
    dbgPrintf("FLAG%x\n", a->moveFlags);
    dbgPrintf("M(DIR%4.2f,SPD%4.2f,ACL%4.2f)\n", ANGLE_TO_DEG * a->moveDir, a->moveSpeed, a->moveAccel);
    dbgPrintf("D(DIR%4.2f,SPD%4.2f,ACL%4.2f)\n", ANGLE_TO_DEG * a->damageDir, a->damageSpeed, a->damageBrake);
    dbgPrintf("J(DIR%4.2f,SPD%4.2f,ACL%4.2f)\n", ANGLE_TO_DEG * a->jumpDir, a->jumpSpeed, a->jumpAccel);
    dbgPrintf("Y(SPD%4.2f,ACL%4.2f)\n", a->speedY, a->accelY);
    dbgPrintf("R(DIR%4.2f,SPD%4.2f,CNT%x)\n", ANGLE_TO_DEG * a->turnDir, ANGLE_TO_DEG * a->turnSpeed, a->turnTime);
    dbgPrintf("ROLL%4.2f MOVE%4.2f,%4.2f,%4.2f\n", ANGLE_TO_DEG * a->turnDelta, a->move.x, a->move.y, a->move.z);
}

void movePrintMtx(Chr *chr, s32 unused) {
    f32 *p;
    f32 tmp[6];
    dbgPrintf("LM\n");
    p = chr->model->mtx[0];
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    dbgPrintf("TSR_LM\n");
    p = chr->model->poseMtx[0];
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    dbgPrintf("J_MOVE\n");
    p = chr->model->joints[0].jobj->mtx[0];
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    dbgPrintf("J_HIP\n");
    p = chr->model->joints[3].jobj->mtx[0];
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
}
