/* 0x800393D8-0x8003AA6C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct Fn3999CTgt { char pad0[0x120]; s32 actionFlags; char pad124[0x4]; s32 moveSetFlags; } Fn3999CTgt;
typedef struct Fn3999CInfo { char pad0[0x30]; f32 f30; } Fn3999CInfo;
typedef struct Fn3999CMid { char pad0[0x38]; Fn3999CInfo *f38; } Fn3999CMid;
typedef struct Fn3999C {
    char pad0[0x38]; Fn3999CTgt *enemy; char pad3C[0xCC];
    Fn3999CMid *model; char pad10C[0x18]; s32 stateFlags; s32 moveSetFlags; char pad12C[0x70];
    s32 angleDiff; char pad1A0[0xC]; s32 moveFlags; char pad1B0[0x2C]; s32 turnDir; char pad1E0[8];
    s32 turnTime; char pad1EC[0x20]; s32 turnDelta; char pad210[8]; s32 rate;
} Fn3999C;
extern f32 PSVECMag(void *);
extern f32 PSVECDistance(f32 *, f32 *);
extern u16 inputMapButtons(void *, s32);
extern f32 *sinTable;
extern s32 dbgPrintf(const char *, ...);
s32 mathAtan2(f32 x, f32 y);
extern f32 *sinTable;
extern f32 *sinTable;
extern s16 dbgOptions[];
s32 dbgPrintf(const char *fmt, ...);
void modelRotate(s32 arg0, s32 arg1);
extern void modelGetPos(void *, f32 *);
void modelSetPos(u8 *o, f32 *arg1);
void modelMove(u8 *arg0, f32 *arg1);
s32 modelGetAngle(void *arg0);
void modelGetPos(void *arg0, f32 *arg1);
void modelShiftJoints(char *arg0);
extern void inputClear(void *);
extern u8 saveData[];
extern u8 saveData[];
extern s16 dbgOptions[];
void moveInit(u8 *arg0) {
    f32 z;
    *(s32 *)(arg0 + 0x1AC) = 0;
    *(s32 *)(arg0 + 0x1B0) = 0;
    z = 0.0f;
    *(f32 *)(arg0 + 0x1B4) = z;
    *(f32 *)(arg0 + 0x1B8) = z;
    *(f32 *)(arg0 + 0x1BC) = z;
    *(f32 *)(arg0 + 0x1C0) = z;
    *(s32 *)(arg0 + 0x1C4) = 0;
    *(f32 *)(arg0 + 0x1C8) = z;
    *(f32 *)(arg0 + 0x1CC) = z;
    *(s32 *)(arg0 + 0x1D0) = 0;
    *(f32 *)(arg0 + 0x1D4) = z;
    *(f32 *)(arg0 + 0x1D8) = z;
    *(s32 *)(arg0 + 0x1DC) = 0;
    *(f32 *)(arg0 + 0x1E0) = z;
    *(f32 *)(arg0 + 0x1E4) = z;
    *(s32 *)(arg0 + 0x1E8) = 0;
    *(f32 *)(arg0 + 0x1EC) = z;
    *(f32 *)(arg0 + 0x1F0) = z;
    *(f32 *)(arg0 + 0x1F4) = z;
    *(f32 *)(arg0 + 0x1F8) = z;
    *(f32 *)(arg0 + 0x1FC) = z;
    *(f32 *)(arg0 + 0x200) = z;
    *(f32 *)(arg0 + 0x204) = z;
    *(f32 *)(arg0 + 0x208) = z;
    *(s32 *)(arg0 + 0x20C) = 0;
}

typedef struct F3A254Tbl {
    char pad[0xC]; f32 c; char pad2[0x1C]; f32 x2c;
} F3A254Tbl;
typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *model; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *enemy; char pad3C[0xCC]; F3A254Obj *model; char pad10C[0x28]; s32 effectFlags;
} F3A254;
void moveApply(s32 arg0) {
    modelMove(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x1EC));
    modelRotate(*(s32 *)(arg0 + 0x108), *(s32 *)(arg0 + 0x20C));
}

void moveStoreDelta(void *arg0) {
    f32 v[3];
    f32 a;
    modelGetPos(*(void **)((char *)arg0 + 0x108), v);
    *(f32 *)((char *)arg0 + 0x1FC) = v[0] - *(f32 *)((char *)arg0 + 0x17C);
    *(f32 *)((char *)arg0 + 0x200) = v[1] - *(f32 *)((char *)arg0 + 0x180);
    *(f32 *)((char *)arg0 + 0x204) = v[2] - *(f32 *)((char *)arg0 + 0x184);
}

extern s32 moveAngleToDir(void *, s32);
extern void *stageGetCenterMtx(void);
extern f32 PSVECMag(void *);
extern f64 lbl_80200678;
extern f32 stageGetGroundY(s32);
extern void *stageGetCenterMtx();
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

typedef struct JObj39694 {
    u8 pad0[0x44];
    f32 mtx[3][4];
} JObj39694;

typedef struct Part39694 {
    u8 pad0[0xA8];
    JObj39694 *jobj;
    u8 padAC[8];
} Part39694;

typedef struct Model39694 {
    u8 pad0[0x38];
    Part39694 *parts;
} Model39694;

static inline f32 (*modelGetJointMtx(Model39694 *model, int joint))[4] {
    return model->parts[joint].jobj->mtx;
}

static inline void mtxGetPos(f32 (*mtx)[4], V3_394 *pos) {
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

/* World position of one of the model's joints. */
static inline void modelGetJointPos(Model39694 *model, int joint, V3_394 *pos) {
    f32 (*mtx)[4] = modelGetJointMtx(model, joint);
    mtxGetPos(mtx, pos);
}

/* World height of a joint: the Y translation of its matrix at 0x44. */
static inline f32 jointGetPosY(char *joint) { return ((f32 *)(joint + 0x44))[7]; }

void moveUpdatePos(char *arg0, s32 arg1) {
    f32 d[3];
    f32 v[3];
    char *p;
    f32 a, b, c;
    f32 t;

    v[0] = *(f32 *)((char *)stageGetCenterMtx(0) + 0xC);
    v[1] = stageGetGroundY(0);
    v[2] = *(f32 *)((char *)stageGetCenterMtx(0) + 0x2C);
    modelGetPos(*(void **)(arg0 + 0x108), (f32 *)(arg0 + 0x17C));
    *(s32 *)(arg0 + 0x190) = modelGetAngle(*(void **)(arg0 + 0x108));
    *(s32 *)(arg0 + 0x18C) = moveAngleToDir(arg0, *(s32 *)(arg0 + 0x190));
    V3_394_sub((V3_394 *)d, (V3_394 *)(arg0 + 0x17C), (V3_394 *)v);
    *(s32 *)(arg0 + 0x194) = ((mathAtan2(d[0], -d[2]) - *(s32 *)(arg0 + 0x190)) << 16) >> 16;
    *(f32 *)(arg0 + 0x198) = PSVECMag(d);
    p = *(char **)(*(char **)(arg0 + 0x108) + 0x38);
    a = jointGetPosY(*(char **)(p + 0x2C4));
    b = jointGetPosY(*(char **)(p + 0xEB8));
    c = jointGetPosY(*(char **)(p + 0xC9C));
    t = *(f32 *)(arg0 + 0x154);
    *(u32 *)(arg0 + 0x124) &= ~0x40000;
    if (a > 4.0 + t && b > 4.0 + t && c > 4.0 + t) {
        *(u32 *)(arg0 + 0x124) |= 0x40000;
    }
}

extern f32 lbl_80200680;
s32 moveAngleToDir(void *arg0, s32 arg1) {
    return ((arg1 + (s32) (182.04445f * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30))) << 16) >> 16;
}

s32 moveDirToAngle(void *arg0, s32 arg1) {
    return ((arg1 - (s32) (182.04445f * *(f32 *)((char *)*(void **)((char *)*(void **)((char *)arg0 + 0x108) + 0x38) + 0x30))) << 16) >> 16;
}

/* Heading of a vector in the ground plane. */
static inline s32 V3_394_yaw(V3_394 *v) { return mathAtan2(v->x, -v->z); }

/* Drops two points onto the ground plane. */
static inline void flattenPoints(f32 *a, f32 *b) {
    f32 ground = 0.0f;
    a[1] = ground;
    b[1] = ground;
}

/* The character's opponent, or NULL when it has no model. */
static inline u8 *getOpponent(u8 *chr) {
    u8 *p = *(u8 **)(chr + 0x38);
    if (p != NULL && *(u32 *)(p + 0x108) == 0) {
        p = NULL;
    }
    return p;
}

extern f32 lbl_80200684;
void moveUpdateTarget(void *self, int unused) {
    f32 a[3];
    f32 b[3];
    f32 mid1[3];
    f32 mid0[3];
    f32 tgt[3];
    f32 pos[3];
    f32 d[3];
    u8 *arg0 = self;
    u8 *p;

    p = *(u8 **)(arg0 + 0x38);
    if (p != NULL && *(u32 *)(p + 0x108) == 0) {
        p = NULL;
    }
    *(u32 *)(arg0 + 0x1AC) &= ~3;
    *(u32 *)(arg0 + 0x20C) = 0;
    *(f32 *)(arg0 + 0x1EC) = 0.0f;
    *(f32 *)(arg0 + 0x1F0) = 0.0f;
    *(f32 *)(arg0 + 0x1F4) = 0.0f;
    pos[0] = *(f32 *)((u8 *)stageGetCenterMtx(0) + 0xC);
    pos[1] = stageGetGroundY(0);
    pos[2] = *(f32 *)((u8 *)stageGetCenterMtx(0) + 0x2C);
    if (p != NULL) {
        modelGetJointPos(*(Model39694 **)(p + 0x108), 6, (V3_394 *)a);
        modelGetJointPos(*(Model39694 **)(p + 0x108), 3, (V3_394 *)b);
        V3_394_lerp((V3_394 *)mid0, (V3_394 *)b, (V3_394 *)a, 0.5f);
        V3_394_copy((V3_394 *)tgt, (V3_394 *)(p + 0x17C));
    } else {
        V3_394_copy((V3_394 *)mid0, (V3_394 *)pos);
        V3_394_copy((V3_394 *)tgt, (V3_394 *)pos);
    }
    modelGetJointPos(*(Model39694 **)(arg0 + 0x108), 6, (V3_394 *)a);
    modelGetJointPos(*(Model39694 **)(arg0 + 0x108), 3, (V3_394 *)b);
    V3_394_lerp((V3_394 *)mid1, (V3_394 *)b, (V3_394 *)a, 0.5f);
    V3_394_sub((V3_394 *)d, (V3_394 *)(arg0 + 0x17C), (V3_394 *)tgt);
    *(s32 *)(arg0 + 0x19C) = ((V3_394_yaw((V3_394 *)d) - *(s32 *)(arg0 + 0x190)) << 16) >> 16;
    *(s32 *)(arg0 + 0x1A0) = mathAtan2(d[1], sqrtf_80039694(d[0] * d[0] + d[2] * d[2]));
    *(f32 *)(arg0 + 0x1A8) = *(f32 *)(arg0 + 0x180) - tgt[1];
    flattenPoints(mid0, mid1);
    *(f32 *)(arg0 + 0x1A4) = PSVECDistance(mid1, mid0);
}

/* Limits an angle to -lim..lim. */
static inline s32 clampAngle(s32 ang, s32 lim) {
    return (ang < -lim) ? -lim : ((ang > lim) ? lim : ang);
}

void moveUpdateTurn(void *arg0, s32 arg1) {
    Fn3999C *p = arg0;
    extern f32 lbl_80200680;
    s32 ang;
    s32 out;
    s32 lim;
    Fn3999CTgt *obj;

    ang = p->angleDiff;
    p->stateFlags &= 0xFFAFFBFF;
    out = 0;
    if (__abs(ang) > 0x4000) {
        p->stateFlags |= 0x400000;
    }
    ang = ((p->angleDiff - (s32) (182.04445f * p->model->f38->f30)) << 16) >> 16;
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

void moveUpdateJump(void *arg0) {
    f32 *p = (f32 *)arg0;
    s32 *q = (s32 *)arg0;
    f32 r;
    f32 a;
    f32 b;
    f32 d;
    s32 angle;

    d = p[0x60] - p[0x55];
    a = p[0x6F];
    b = p[0x70];
    r = 0.0f;
    if (!(d < 0.05) || !(d > -0.05) || b != 0.0f || a != 0.0f) {
        if (!(q[0x4A] & 0x2000) && (a != 0.0f || b != 0.0f)) {
            angle = q[0x71] + (q[0x63] + q[0x83]);
            p[0x7B] += p[0x72] * -tbl_sin(angle);
            p[0x7D] += p[0x72] * tbl_cos(angle);
            q[0x6B] |= 1;
            if (p[0x72] > 0.0f) {
                p[0x72] += p[0x73];
                p[0x72] = (p[0x72] < -100.0) ? -100.0 : (p[0x72] > 100.0) ? 100.0 : p[0x72];
                if (p[0x72] < 0.0f) {
                    p[0x72] = p[0x73] = 0.0f;
                }
            } else if (p[0x72] > 0.0f) {
                p[0x72] += p[0x73];
                p[0x72] = (p[0x72] < -100.0) ? -100.0 : (p[0x72] > 100.0) ? 100.0 : p[0x72];
                if (p[0x72] > 0.0f) {
                    p[0x72] = p[0x73] = 0.0f;
                }
            }
        }
        if (!(q[0x4A] & 0x800) && a <= 0.0f) {
            r = a;
            b *= q[0x86];
            a += b / 256.0f;
            p[0x6F] = a;
        } else if (!(q[0x4A] & 0x1000) && a > 0.0f) {
            r = a;
            b *= q[0x86];
            a += b / 256.0f;
            if (a > 100.0) {
                a = 100.0f;
            }
            p[0x6F] = a;
        }
        if (r != 0.0f) {
            p[0x7C] += r;
            q[0x6B] |= 1;
        }
    }
}

void moveCheckLanding(u8 *arg0, s32 arg1) {
    extern void modelSetPos(void *, f32 *);
    extern f32 lbl_80200660;
    extern f64 lbl_80200688;
    extern f64 lbl_80200690;
    extern f32 lbl_802006B8;
    union { f64 d[2]; f32 f[4]; } sp;
    f32 f2, f3, f4, f31;

    f2 = *(f32 *)(arg0 + 0x180);
    f31 = *(f32 *)(arg0 + 0x154);
    f3 = *(f32 *)(arg0 + 0x1BC);
    f4 = *(f32 *)(arg0 + 0x1C0);
    *(s32 *)(arg0 + 0x124) &= 0xFFFFFE7F;
    if (!((f2 - f31) < 0.05) || !((f2 - f31) > -0.05) || (0.0f != f4) || (0.0f != f3)) {
        *(s32 *)(arg0 + 0x124) |= 0x80;
        if (((f2 + f3) - 0.0001f < f31) && !(*(s32 *)(arg0 + 0x120) & 0x01000000)) {
            *(s32 *)(arg0 + 0x124) &= 0xFFFFFF7F;
            *(s32 *)(arg0 + 0x134) |= 0x80000;
            *(f32 *)(arg0 + 0x1BC) = *(f32 *)(arg0 + 0x1C0) = 0.0f;
            modelGetPos(*(void **)(arg0 + 0x108), sp.f);
            sp.f[1] = f31;
            modelSetPos(*(void **)(arg0 + 0x108), sp.f);
            modelShiftJoints(*(char **)(arg0 + 0x108));
            return;
        }
        if (f3 < 0.0f) {
            *(s32 *)(arg0 + 0x124) |= 0x100;
        }
    }
}

void moveUpdateSpeed(void *arg0) {
    f32 *p = (f32 *)arg0;
    s32 *q = (s32 *)arg0;
    f32 t = p[0x6D];
    s32 idx = q[0x63] + q[0x6C];
    if (t > 0.0f) {
        s32 k = (idx + 2) >> 2;
        p[0x7B] = t * -sinTable[k & 0x3FFF] + p[0x7B];
        p[0x7D] = p[0x6D] * sinTable[(k + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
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
        q[0x6B] |= 1;
        p[0x6D] = p[0x6D] + p[0x6E];
        p[0x6D] = (p[0x6D] < -100.0) ? -100.0 : (p[0x6D] > 100.0) ? 100.0 : p[0x6D];
        if (p[0x6D] > 0.0f) {
            p[0x6E] = 0.0f;
            p[0x6D] = 0.0f;
        }
    }
    t = p[0x75];
    if (t > 0.0f) {
        p[0x7B] = t * -*(f32 *)((char *)sinTable + ((q[0x74] + 2) & 0xFFFC)) + p[0x7B];
        p[0x7D] = p[0x75] * sinTable[(((q[0x74] + 2) >> 2) + 0x1000) & 0x3FFF] + p[0x7D];
        q[0x6B] |= 1;
        p[0x75] = p[0x75] * p[0x76];
        p[0x75] = (p[0x75] < -100.0) ? -100.0 : (p[0x75] > 100.0) ? 100.0 : p[0x75];
    }
}

void moveSnapToEnemy(F3A254 *arg0) {
    extern void modelMove(void *, f32 *);
    extern f32 lbl_80200660;
    f32 v[3];
    f32 w[4];
    f32 t[3];
    F3A254Tbl *p;
    s32 f;
    if (arg0->effectFlags & 0x60000) {
        arg0->effectFlags &= 0xFFFDFFFF;
        v[0] = arg0->enemy->model->c8 - arg0->model->c8;
        v[1] = arg0->enemy->model->a8 - arg0->model->a8;
        v[2] = arg0->enemy->model->b8 - arg0->model->b8;
        modelMove(arg0->model, v);
        modelShiftJoints((char *)arg0->model);
    }
    f = arg0->effectFlags;
    if (f & 0x80) {
        p = (F3A254Tbl *)(arg0->enemy->model->unk38->unk2C4 + 0x44);
        arg0->effectFlags = f & 0xFFFFFF7F;
        w[0] = p->c - arg0->model->c8;
        w[2] = p->x2c - arg0->model->b8;
        w[1] = 0.0f;
        modelMove(arg0->model, w);
        modelShiftJoints((char *)arg0->model);
    }
}

extern char lbl_8017EBA8[];
/* Angle units to degrees: 360 / 65536. */
#define ANGLE_TO_DEG 0.0054931640625f
void movePrintPos(void *arg0, s32 unused) {
    dbgPrintf(lbl_8017EBA8, *(f32 *)((char *)arg0 + 0x17C), *(f32 *)((char *)arg0 + 0x180), *(f32 *)((char *)arg0 + 0x184), ANGLE_TO_DEG * *(s32 *)((char *)arg0 + 0x18C), ANGLE_TO_DEG * *(s32 *)((char *)arg0 + 0x190));
    dbgPrintf(lbl_8017EBA8 + 0x2C, *(f32 *)((char *)arg0 + 0x154), stageGetGroundY(0));
    dbgPrintf(lbl_8017EBA8 + 0x4C, ANGLE_TO_DEG * *(s32 *)((char *)arg0 + 0x19C), ANGLE_TO_DEG * *(s32 *)((char *)arg0 + 0x1A0), *(f32 *)((char *)arg0 + 0x1A4), *(f32 *)((char *)arg0 + 0x1A8));
    dbgPrintf(lbl_8017EBA8 + 0x70, ANGLE_TO_DEG * *(s32 *)((char *)arg0 + 0x194), *(f32 *)((char *)arg0 + 0x198));
}

extern char lbl_801FE0D8;
void movePrintSpeed(void *arg0, s32 unused) {
    char *a = (char *)arg0;
    char *s = lbl_8017EBA8;
    dbgPrintf(&lbl_801FE0D8, *(s32 *)(a + 0x1AC));
    dbgPrintf(s + 0x88, ANGLE_TO_DEG * *(s32 *)(a + 0x1B0), *(f32 *)(a + 0x1B4), *(f32 *)(a + 0x1B8));
    dbgPrintf(s + 0xA8, ANGLE_TO_DEG * *(s32 *)(a + 0x1D0), *(f32 *)(a + 0x1D4), *(f32 *)(a + 0x1D8));
    dbgPrintf(s + 0xC8, ANGLE_TO_DEG * *(s32 *)(a + 0x1C4), *(f32 *)(a + 0x1C8), *(f32 *)(a + 0x1CC));
    dbgPrintf(s + 0xE8, *(f32 *)(a + 0x1BC), *(f32 *)(a + 0x1C0));
    dbgPrintf(s + 0x100, ANGLE_TO_DEG * *(s32 *)(a + 0x1DC), ANGLE_TO_DEG * *(f32 *)(a + 0x1E0), *(s32 *)(a + 0x1E8));
    dbgPrintf(s + 0x11C, ANGLE_TO_DEG * *(s32 *)(a + 0x20C), *(f32 *)(a + 0x1EC), *(f32 *)(a + 0x1F0), *(f32 *)(a + 0x1F4));
}

void movePrintMtx(u8 *arg0, s32 unused) {
    extern char lbl_8017EBA8[];
    extern char lbl_801FE0E0, lbl_801FE0E4, lbl_801FE0EC, lbl_801FE0F4;
    char *s = lbl_8017EBA8;
    f32 *p;
    f32 tmp[6];
    dbgPrintf(&lbl_801FE0E0);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0x9C);
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0E4);
    p = (f32 *)(*(u8 **)(arg0 + 0x108) + 0xCC);
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0EC);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0xA8) + 0x44);
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    dbgPrintf(&lbl_801FE0F4);
    p = (f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0x108) + 0x38) + 0x2C4) + 0x44);
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
    p += 4;
    dbgPrintf(s + 0x140, p[0], p[1], p[2], p[3]);
}

extern u16 lbl_8017ED08[8];
void inputResetConfig(s32 arg0) {
    u16 *s = lbl_8017ED08;
    u16 *d = (u16 *)saveData;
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

void inputClear(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x36C) = 0;
    M2C_FIELD(arg0, s16 *, 0x36E) = 0;
    M2C_FIELD(arg0, s16 *, 0x370) = 0;
    M2C_FIELD(arg0, s16 *, 0x372) = 0;
    M2C_FIELD(arg0, s16 *, 0x374) = 0;
    M2C_FIELD(arg0, s16 *, 0x376) = 0;
    M2C_FIELD(arg0, s16 *, 0x378) = 0;
    M2C_FIELD(arg0, s16 *, 0x37A) = 0;
}
