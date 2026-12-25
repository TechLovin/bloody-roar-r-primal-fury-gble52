/* 0x80169FBC-0x8016C470. File name from an assert. */
#include "common.h"
#include <math.h>
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/generator.h"

extern f32 atan2(f32, f32);
extern void HSD_JObjSetupMatrixSub(void *);
extern char lbl_801FF42C;
extern char lbl_801FF434;
typedef Vec A2FC_V;
typedef struct { u8 p0[4]; void *owner; f32 f8, fC, f10; } A2FC_P;
typedef struct { u8 p0[0x14]; u32 flags; u8 p18[0x2C]; f32 f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70; } A2FC_B;
typedef struct { u8 p0[0x10]; A2FC_B *f10; u8 p14[2]; u16 f16; u8 p18[0xC]; f32 f24, f28, f2C, f30, f34, f38; u8 p3C[0x18]; A2FC_P *f54; u8 p58[8]; f32 f60, f64, f68; } A2FC_O;
extern void __assert(void *, int, void *);

static inline s32 flg2FC(A2FC_B *o) {
    s32 r;
    if (o == 0) {
        __assert(&lbl_801FF42C, 0x232, &lbl_801FF434);
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern s32 HSD_MemAlloc(s32);
typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
void __assert(void *, int, void *);
extern s16 lbl_80200056;
extern u16 lbl_8020005C;
extern void (*lbl_80200068)(void *, Mtx);
extern void (*lbl_8020006C)(void *);
extern RefObj *lbl_80200070;
extern s32 lbl_80200074;
extern void *lbl_80200078;
extern void *lbl_8020007C;
extern void *lbl_80200080;
typedef struct PoolObj {
    struct PoolObj *next;
    s32 unk4;
    f32 unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    u8 unk30;
    u8 unk31;
    s16 unk32;
    u8 pad34[0x68];
    s32 unk9C;
    s16 unkA0;
    u8 unkA2;
} PoolObj;
typedef struct RcObj RcObj;

struct RcObj {
    RcObj *next;
    RcObj *unk4;
    u8 pad8[0x2A];
    u16 refs;
    u8 pad34[0x20];
    RcObj *unk54;
    u8 pad58[0x34];
    RcObj *unk8C;
    u8 pad90[0xC];
    void (*dtor)(RcObj *);
};
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;
void HSD_Free(void *);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_Free(void *);
void HSD_JObjUnref(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetupMatrixSub(void *);
int HSD_SListAllocAndAppend(void *arg0, int arg1);
s32 HSD_SListRemove(s32 *arg0);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
f32 HSD_Randf(void);
void __assert(void *a, int b, void *c);

void psKillAllParticles(void);
void psKillGeneratorParticles(E2 *arg0);
void HSD_JObjSetupMatrixSub(void *);
extern f32 atan2(f32, f32);
u16 psGetNewIDNum(void) {
    extern u16 lbl_801FF428;
    lbl_801FF428 += 1;
    if ((u16) lbl_801FF428 < 0x100U) {
        lbl_801FF428 = 0x100;
    }
    return lbl_801FF428;
}

void psInitGenerators(s32 n) {
    s32 i;
    void **p;
    i = n - 1;
    lbl_8020007C = NULL;
    lbl_80200080 = NULL;
    while (i >= 0) {
        p = (void **)HSD_MemAlloc(0x94);
        memset(p, 0, 0x94);
        if (p == NULL) {
            return;
        }
        i--;
        *p = lbl_80200080;
        lbl_80200080 = p;
    }
    lbl_8020005C = 0;
    lbl_80200056 = 0;
    lbl_80200074 = 0;
    lbl_80200070 = 0;
    lbl_80200068 = 0;
    lbl_8020006C = 0;
    lbl_80200078 = 0;
}

extern void HSD_Free(void *);
extern void psKillAllParticles(void);
extern void psKillAllGenerators(void);
extern void psSetCamera(int);
extern void *psUnlinkGenerator(void *, void *);
void psFreeGenerators(void) {
    PoolObj *p;
    psKillAllParticles();
    psKillAllGenerators();
    p = lbl_80200080;
    while (p != NULL) {
        PoolObj *next = p->next;
        HSD_Free(p);
        p = next;
    }
    lbl_80200080 = NULL;
    psSetCamera(0);
}

s32 psRemoveGeneratorSRT(struct RcObj *);
void *psUnlinkGenerator(void *self, void *prev) {
    extern f32 lbl_80201F48;
    char *p = self;
    u32 f;
    void *t;
    if (*(u16 *)(p + 0x16) & 0x80) {
        psKillGeneratorParticles(self);
    }
    if (*(u32 *)(p + 0x50) != 0) {
        *(f32 *)(p + 8) = lbl_80201F48;
        *(u16 *)(p + 0x14) = 1;
        return p;
    }
    f = *(u16 *)(p + 0x16);
    if ((f & 0x200) && *(u32 *)(p + 0x10) != 0 && (f & 0x100)) {
        t = *(void **)(p + 0x54);
        if (t != 0 && *(void **)((char *)t + 4) == p && *(u16 *)((char *)t + 0x32) != 1) {
            *(f32 *)(p + 8) = lbl_80201F48;
            *(u16 *)(p + 0x14) = 1;
            return p;
        }
    }
    if (prev == 0) {
        lbl_8020007C = *(void **)p;
    } else {
        *(void **)prev = *(void **)p;
    }
    if (*(u32 *)(p + 0x54) != 0) {
        psRemoveGeneratorSRT(self);
    }
    *(void **)p = lbl_80200080;
    lbl_80200080 = p;
    lbl_8020005C -= 1;
    if (*(u32 *)(p + 0x10) != 0) {
        HSD_JObjUnref(*(void **)(p + 0x10));
        *(u32 *)(p + 0x10) = 0;
    }
    return prev;
}

void psKillGenerator(void *arg0) {
    void **p = lbl_8020007C;
    lbl_80200078 = NULL;
    while (p != NULL) {
        if ((void *)p == arg0) {
            lbl_80200078 = psUnlinkGenerator(arg0, lbl_80200078);
            if (lbl_80200078 != NULL) {
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
                return;
            }
            if (lbl_8020007C != NULL) {
                lbl_80200078 = lbl_8020007C;
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
            }
            return;
        }
        lbl_80200078 = p;
        p = *p;
    }
}

void psKillAllGenerators(void) {
    void **p = (void **)lbl_8020007C;
    while (p != NULL) {
        void **next = (void **)*p;
        psKillGenerator(p);
        p = next;
    }
    while ((u32)lbl_80200074 != 0) {
        lbl_80200074 = HSD_SListRemove((s32 *)lbl_80200074);
    }
}

void psUpdateGeneratorJObj(A2FC_O *o) {
    Mtx m;
    A2FC_V v;
    A2FC_V d;
    A2FC_B *b;
    if (o->f16 & 0x200) {
        if ((b = o->f10) != 0) {
            if (b != 0 && flg2FC(b)) {
                HSD_JObjSetupMatrixSub(b);
            }
            if ((o->f16 & 0x100) && o->f54 != 0) {
                if (o->f54->owner == o) {
                    o->f54->f8 = b->f50;
                    o->f54->fC = b->f60;
                    o->f54->f10 = b->f70;
                }
            } else {
                o->f24 = b->f50;
                o->f28 = b->f60;
                o->f2C = b->f70;
            }
            v.x = b->f44; v.y = b->f54; v.z = b->f64;
            PSVECNormalize(&v, &v);
            m[0][0] = v.x; m[1][0] = v.y; m[2][0] = v.z;
            v.x = b->f48; v.y = b->f58; v.z = b->f68;
            PSVECNormalize(&v, &v);
            m[0][1] = v.x; m[1][1] = v.y; m[2][1] = v.z;
            v.x = b->f4C; v.y = b->f5C; v.z = b->f6C;
            PSVECNormalize(&v, &v);
            m[0][2] = v.x; m[1][2] = v.y; m[2][2] = v.z;
            d.x = o->f30; d.y = o->f34; d.z = o->f38;
            o->f30 = m[0][0] * d.x + m[0][1] * d.y + m[0][2] * d.z;
            o->f34 = m[1][0] * d.x + m[1][1] * d.y + m[1][2] * d.z;
            o->f38 = m[2][0] * d.x + m[2][1] * d.y + m[2][2] * d.z;
            if ((o->f16 & 0xF) == 1) {
                d.x = o->f60; d.y = o->f64; d.z = o->f68;
                o->f60 = b->f44 * d.x + b->f48 * d.y + b->f4C * d.z;
                o->f64 = b->f54 * d.x + b->f58 * d.y + b->f5C * d.z;
                o->f68 = b->f64 * d.x + b->f68 * d.y + b->f6C * d.z;
            }
        }
    }
}

void *psAllocGenerator(void) {
    extern void *HSD_MemAlloc(int);
    extern u16 lbl_801FF428;
    void **n;
    void **q;
    if (lbl_80200080 == NULL) {
        lbl_80200080 = HSD_MemAlloc(0x94);
        memset(lbl_80200080, 0, 0x94);
    }
    n = (void **)lbl_80200080;
    if (lbl_80200080 == NULL) {
        return NULL;
    }
    lbl_8020005C += 1;
    if (lbl_8020005C > (u16)lbl_80200056) {
        lbl_80200056 = lbl_8020005C;
    }
    lbl_80200080 = *n;
    if (lbl_80200078 == NULL || (q = *(void ***)lbl_80200078) == NULL) {
        if (lbl_8020007C == NULL) {
            *n = NULL;
            lbl_8020007C = n;
        } else {
            *n = *(void **)lbl_8020007C;
            *(void ***)lbl_8020007C = n;
        }
    } else {
        *n = *q;
        **(void ****)lbl_80200078 = n;
    }
    lbl_801FF428 += 1;
    if (lbl_801FF428 < 0x100) {
        lbl_801FF428 = 0x100;
    }
    *(u16 *)((u8 *)n + 0x1c) = lbl_801FF428;
    *(u32 *)((u8 *)n + 0x54) = 0;
    *(u32 *)((u8 *)n + 0x58) = 0;
    return n;
}

extern f32 sin(f32);
extern f32 cos(f32);
extern void HSD_CObjGetUpVector(void *, void *);
extern void psEmitParticle(s32 linkNo, s32 bank, u32 kind, s32 texGroup, void *cmdList, s32 life, s32 a6, void *gp, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 size, f32 grav, f32 fric);
f32 psEmitParticles(void *arg)
{
    extern char lbl_801A83A0[];
    extern char lbl_801A83AC[];
    HSD_Generator *gp = arg;
    f32 len;
    Vec dir;
    f32 speed;
    Vec pos;
    Vec tmp;
    Vec vel;
    Mtx mtx;
    f32 rx = 0.0f;
    f32 ry = 0.0f;
    f32 ang;
    f32 step;
    f32 a;
    f32 r;
    f32 t;
    psJObj *jobj;

    if (gp->count < 1.0f) {
        return gp->count;
    }
    dir.x = gp->vx;
    dir.y = gp->vy;
    dir.z = gp->vz;
    speed = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    PSMTXIdentity(mtx);
    if ((gp->type & 0x200) && (jobj = gp->jobj) != NULL) {
        Mtx jmtx;
        PSMTXCopy(jobj->mtx, jmtx);
        if (!(gp->kind & 0x30000)) {
            vel.x = jmtx[0][0];
            vel.y = jmtx[1][0];
            vel.z = jmtx[2][0];
            PSVECNormalize(&vel, &vel);
            mtx[0][0] = vel.x;
            mtx[1][0] = vel.y;
            mtx[2][0] = vel.z;
            vel.x = jmtx[0][1];
            vel.y = jmtx[1][1];
            vel.z = jmtx[2][1];
            PSVECNormalize(&vel, &vel);
            mtx[0][1] = vel.x;
            mtx[1][1] = vel.y;
            mtx[2][1] = vel.z;
            vel.x = jmtx[0][2];
            vel.y = jmtx[1][2];
            vel.z = jmtx[2][2];
            PSVECNormalize(&vel, &vel);
            mtx[0][2] = vel.x;
            mtx[1][2] = vel.y;
            mtx[2][2] = vel.z;
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
        }
    }
    if (gp->kind & 0x10000) {
        Vec eye;
        Vec up;
        Vec right;
        if (lbl_80200070 == NULL) {
            __assert(lbl_801A83A0, 0x204, lbl_801A83AC);
        }
        eye.x = ((psCObj *)lbl_80200070)->eyepos->x - gp->x;
        eye.y = ((psCObj *)lbl_80200070)->eyepos->y - gp->y;
        eye.z = ((psCObj *)lbl_80200070)->eyepos->z - gp->z;
        PSVECNormalize(&eye, &eye);
        HSD_CObjGetUpVector(lbl_80200070, &up);
        PSVECNormalize(&up, &up);
        PSVECCrossProduct(&up, &eye, &right);
        PSVECCrossProduct(&eye, &right, &up);
        mtx[0][0] = right.x;
        mtx[1][0] = right.y;
        mtx[2][0] = right.z;
        mtx[0][1] = up.x;
        mtx[1][1] = up.y;
        mtx[2][1] = up.z;
        mtx[0][2] = eye.x;
        mtx[1][2] = eye.y;
        mtx[2][2] = eye.z;
    }
    if ((gp->type & 0xF) != 1 && speed > 1.1920929e-07f) {
        Vec n;
        Mtx rot;
        f32 sx, cx, sy, cy;
        f32 pitch, yaw, h;
        n.x = gp->vx;
        n.y = gp->vy;
        n.z = gp->vz;
        PSVECNormalize(&n, &n);
        if (gen_fabsf(n.z) < 1.17549435e-38f) {
            if (n.y >= 0.0f) {
                pitch = 1.5707964f;
            } else {
                pitch = -1.5707964f;
            }
        } else {
            pitch = atan2(n.y, n.z);
        }
        sx = sin(pitch);
        cx = cos(pitch);
        h = n.y * sx + n.z * cx;
        if (gen_fabsf(h) < 1.17549435e-38f) {
            if (n.x >= 0.0f) {
                yaw = 1.5707964f;
            } else {
                yaw = -1.5707964f;
            }
        } else {
            yaw = atan2(n.x, h);
        }
        sy = sin(yaw);
        cy = cos(yaw);
        rot[0][0] = cy;
        rot[0][1] = 0.0f;
        rot[0][2] = sy;
        rot[0][3] = 0.0f;
        rot[1][0] = -sx * sy;
        rot[1][1] = cx;
        rot[1][2] = sx * cy;
        rot[1][3] = 0.0f;
        rot[2][0] = -cx * sy;
        rot[2][1] = -sx;
        rot[2][2] = cx * cy;
        rot[2][3] = 0.0f;
        PSMTXConcat(mtx, rot, mtx);
    }
    if ((gp->type & 0xF) == 2) {
        f32 h;
        if (gen_fabsf(mtx[2][2]) < 1.17549435e-38f) {
            if (mtx[1][2] >= 0.0f) {
                rx = 1.5707964f;
            } else {
                rx = -1.5707964f;
            }
        } else {
            rx = atan2(mtx[1][2], mtx[2][2]);
        }
        h = mtx[1][2] * sin(rx) + mtx[2][2] * cos(rx);
        if (gen_fabsf(h) < 1.17549435e-38f) {
            if (mtx[0][2] >= 0.0f) {
                ry = 1.5707964f;
            } else {
                ry = -1.5707964f;
            }
        } else {
            ry = atan2(mtx[0][2], h);
        }
    }
    if (gp->angle < 0.0f) {
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
            ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count * HSD_Randf();
            step = (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count;
            break;
        case 6:
        case 7:
            ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count * HSD_Randf();
            step = (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) / (s32)gp->count;
            break;
        case 5:
        default:
            ang = 2.0 * (M_PI * HSD_Randf());
            step = 2.0 * M_PI / (s32)gp->count;
            break;
        }
    }
    while (gp->count >= 1.0f) {
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
        case 6:
        case 7:
            if (gp->radius < 0.0f) {
                r = -gp->radius;
                t = 1.0f;
            } else {
                t = HSD_Randf();
                if ((gp->type & 0xF) == 3 || (gp->type & 0xF) == 4) {
                    t = sqrtf(t);
                }
                r = t * gp->radius;
            }
            switch (gp->type & 0xF) {
            case 6:
                if (gp->angle < 0.0f) {
                    ang += step;
                    if (gen_fabsf(r) < 1.17549435e-38f) {
                        if (gp->aux.cone.height >= 0.0f) {
                            a = -gp->angle;
                        } else {
                            a = M_PI - gp->angle;
                        }
                    } else {
                        a = M_PI_2 - atan2(gp->aux.cone.height, r) - gp->angle;
                    }
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    if (gen_fabsf(r) < 1.17549435e-38f) {
                        if (gp->aux.cone.height >= 0.0f) {
                            a = gp->angle;
                        } else {
                            a = M_PI + gp->angle;
                        }
                    } else {
                        a = gp->angle + (M_PI_2 - atan2(gp->aux.cone.height, r));
                    }
                }
                break;
            case 7:
                if (gp->angle < 0.0f) {
                    ang += step;
                    a = M_PI_2 - gp->angle;
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    a = M_PI_2 + gp->angle;
                }
                break;
            default:
                if (gp->angle < 0.0f) {
                    ang += step;
                    a = t * -gp->angle;
                } else {
                    ang = gp->aux.cone.minAngle + (gp->aux.cone.maxAngle - gp->aux.cone.minAngle) * HSD_Randf();
                    a = t * gp->angle;
                }
                break;
            }
            pos.x = r * cos(ang);
            pos.y = r * sin(ang);
            if ((gp->type & 0xF) == 6 || (gp->type & 0xF) == 7) {
                pos.z = HSD_Randf();
                if ((gp->type & 0xF) == 6) {
                    pos.x *= 1.0f - pos.z;
                    pos.y *= 1.0f - pos.z;
                }
                pos.z *= gp->aux.cone.height;
            } else {
                pos.z = 0.0f;
            }
            r = speed * sin(a);
            vel.x = r * cos(ang);
            vel.y = r * sin(ang);
            vel.z = speed * cos(a);
            if ((gp->type & 0xF) == 3) {
                vel.x *= t;
                vel.y *= t;
                vel.z *= t;
            }
            PSMTXMultVec(mtx, &pos, &pos);
            pos.x += gp->x;
            pos.y += gp->y;
            pos.z += gp->z;
            PSMTXMultVec(mtx, &vel, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        case 1: {
            f32 frac = HSD_Randf();
            pos.x = frac * gp->aux.line.x2;
            pos.y = frac * gp->aux.line.y2;
            pos.z = frac * gp->aux.line.z2;
            PSMTXMultVec(mtx, &pos, &pos);
            pos.x += gp->x;
            pos.y += gp->y;
            pos.z += gp->z;
            PSMTXMultVec(mtx, &dir, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        case 2:
            if (gp->radius < 0.0f) {
                a = 1.0f;
            } else {
                a = HSD_Randf();
            }
            if (gp->angle < 0.0f) {
                ang += step;
            } else {
                ang = 2.0 * (M_PI * HSD_Randf());
            }
            gp->aux.disc.speed = speed;
            psEmitParticle(gp->linkNo, gp->bank, gp->kind | 4, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        0.0f, 0.0f, 0.0f, ang, a, 0.0f, gp->size, rx, ry);
            break;
        case 5: {
            f32 ratio;
            pos.x = HSD_Randf();
            pos.y = HSD_Randf();
            pos.z = HSD_Randf();
            switch (gp->aux.rect.flag) {
            case 0:
                break;
            case 1:
                pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                break;
            case 2:
                pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                break;
            case 3:
                if (HSD_Randf() > gp->aux.rect.x / (gp->aux.rect.x + gp->aux.rect.y)) {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 4:
                pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                break;
            case 5:
                if (HSD_Randf() > gp->aux.rect.x / (gp->aux.rect.x + gp->aux.rect.z)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 6:
                if (HSD_Randf() > gp->aux.rect.y / (gp->aux.rect.y + gp->aux.rect.z)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                }
                break;
            case 7: {
                f32 p = HSD_Randf();
                f32 scale = 1.0f / (gp->aux.rect.x * (gp->aux.rect.y + gp->aux.rect.z) + gp->aux.rect.y * gp->aux.rect.z);
                if (p < scale * (gp->aux.rect.x * gp->aux.rect.y)) {
                    pos.z = pos.z > 0.5f ? 1.0f : 0.0f;
                } else if (p > 1.0f - scale * (gp->aux.rect.x * gp->aux.rect.z)) {
                    pos.y = pos.y > 0.5f ? 1.0f : 0.0f;
                } else {
                    pos.x = pos.x > 0.5f ? 1.0f : 0.0f;
                }
                break;
            }
            }
            pos.x -= 0.5f;
            pos.y -= 0.5f;
            pos.z -= 0.5f;
            tmp.x = gp->aux.rect.mtx[0][0] * pos.x + gp->aux.rect.mtx[1][0] * pos.y + gp->aux.rect.mtx[2][0] * pos.z;
            tmp.y = gp->aux.rect.mtx[0][1] * pos.x + gp->aux.rect.mtx[1][1] * pos.y + gp->aux.rect.mtx[2][1] * pos.z;
            tmp.z = gp->aux.rect.mtx[0][2] * pos.x + gp->aux.rect.mtx[1][2] * pos.y + gp->aux.rect.mtx[2][2] * pos.z;
            PSMTXMultVec(mtx, &tmp, &pos);
            pos.x += gp->x;
            pos.y += gp->y;
            pos.z += gp->z;
            len = sqrtf(gp->aux.rect.mtx[2][0] * gp->aux.rect.mtx[2][0] + gp->aux.rect.mtx[2][1] * gp->aux.rect.mtx[2][1] + gp->aux.rect.mtx[2][2] * gp->aux.rect.mtx[2][2]);
            ratio = speed / len;
            vel.x = gp->aux.rect.mtx[2][0] * ratio;
            vel.y = gp->aux.rect.mtx[2][1] * ratio;
            vel.z = gp->aux.rect.mtx[2][2] * ratio;
            PSMTXMultVec(mtx, &vel, &vel);
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        case 8: {
            f32 lat, lon;
            f32 radius;
            if (0.0f == gp->aux.sphere.latRange) {
                lat = M_PI * sqrtf(HSD_Randf());
            } else {
                lat = gp->aux.sphere.latRange * sqrtf(HSD_Randf());
            }
            lon = 2.0 * (M_PI * HSD_Randf());
            radius = gp->radius;
            if (radius < 0.0f) {
                r = -radius;
            } else {
                r = radius * sqrtf(HSD_Randf());
            }
            vel.x = sin(lat) * cos(lon);
            vel.y = sin(lat) * sin(lon);
            vel.z = cos(lat);
            PSMTXMultVec(mtx, &vel, &pos);
            vel.x = pos.x * gp->aux.sphere.speed;
            vel.y = pos.y * gp->aux.sphere.speed;
            vel.z = pos.z * gp->aux.sphere.speed;
            if (gp->radius >= 0.0f && gp->aux.sphere.speed < 0.0f) {
                f32 ratio = r / gp->radius;
                vel.x *= ratio;
                vel.y *= ratio;
                vel.z *= ratio;
            }
            pos.x = r * pos.x + gp->x;
            pos.y = r * pos.y + gp->y;
            pos.z = r * pos.z + gp->z;
            psEmitParticle(gp->linkNo, gp->bank, gp->kind, gp->texGroup, gp->cmdList, gp->life, 0, gp,
                        pos.x, pos.y, pos.z, vel.x, vel.y, vel.z, gp->size, gp->grav, gp->fric);
            break;
        }
        default:
            if (lbl_80200068 != NULL) {
                lbl_80200068(gp, mtx);
            }
            break;
        }
        gp->count -= 1.0f;
    }
    return gp->count;
}

extern f32 HSD_Randf();
extern f32 psEmitParticles(void *);
extern f32 HSD_Randf(void);
void psRunGenerators(u32 mask) {
    HSD_Generator *gp;
    while ((u32)lbl_80200074 != 0) {
        HSD_Generator *child = *(HSD_Generator **)(lbl_80200074 + 4);
        psUpdateGeneratorJObj((A2FC_O *)child);
        lbl_80200074 = HSD_SListRemove((s32 *)lbl_80200074);
        if (child->jobj != NULL) {
            HSD_JObjUnref(child->jobj);
            child->jobj = NULL;
        }
    }
    gp = lbl_8020007C;
    lbl_80200078 = NULL;
    while (gp != NULL) {
        if (mask & (1 << (gp->linkNo + 0x10))) {
            lbl_80200078 = gp;
            gp = gp->next;
        } else if (gp->kind & 0x800) {
            lbl_80200078 = gp;
            gp = gp->next;
        } else {
            if (gp->type & 0x200) {
                void *jobj;
                if ((jobj = gp->jobj) != NULL) {
                    if (jobj != NULL && flg2FC(jobj)) {
                        HSD_JObjSetupMatrixSub(jobj);
                    }
                    if ((gp->type & 0x100) && gp->appsrt != NULL) {
                        if (gp->appsrt->gp == gp) {
                            gp->appsrt->x = ((psJObj *)gp->jobj)->mtx[0][3];
                            gp->appsrt->y = ((psJObj *)gp->jobj)->mtx[1][3];
                            gp->appsrt->z = ((psJObj *)gp->jobj)->mtx[2][3];
                        }
                    } else {
                        gp->x = ((psJObj *)gp->jobj)->mtx[0][3];
                        gp->y = ((psJObj *)gp->jobj)->mtx[1][3];
                        gp->z = ((psJObj *)gp->jobj)->mtx[2][3];
                    }
                }
            }
            if (gp->random < 0.0f) {
                gp->count -= gp->random;
            } else {
                gp->count += gp->random * HSD_Randf();
            }
            if (gp->count >= 1.0f) {
                gp->count = psEmitParticles(gp);
            }
            if (gp->genLife != 0 && --gp->genLife == 0) {
                lbl_80200078 = psUnlinkGenerator(gp, lbl_80200078);
                if (lbl_80200078 != NULL) {
                    gp = ((HSD_Generator *)lbl_80200078)->next;
                } else {
                    gp = lbl_8020007C;
                }
            } else {
                lbl_80200078 = gp;
                gp = gp->next;
            }
        }
    }
}

extern void *psStartGenerator();
extern void __assert(void *, int, void *);
void *psStartGeneratorJObj(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)psStartGenerator();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    return r;
}

void *psStartGenerator(s32 linkNo, s32 bank, s32 id) {
    extern s32 lbl_801FCA78[];
    extern HSD_psCmdList **lbl_801FCB78[];
    extern HSD_psTexGroup **lbl_801FC878[];
    extern void psAddGeneratorAppSRT_begin(void *, s32);
    HSD_Generator *gp;
    HSD_psTexGroup *group;
    f32 len;

    if (bank >= 0x40) return NULL;
    if (linkNo >= 8) return NULL;
    if (id >= lbl_801FCA78[bank]) return NULL;
    if (lbl_801FCB78[bank][id] == NULL) return NULL;
    gp = psAllocGenerator();
    if (gp != NULL) {
        gp->type = lbl_801FCB78[bank][id]->type;
        gp->bank = bank;
        gp->linkNo = linkNo;
        gp->kind = lbl_801FCB78[bank][id]->kind;
        gp->texGroup = lbl_801FCB78[bank][id]->texGroup;
        gp->life = lbl_801FCB78[bank][id]->life;
        gp->genLife = lbl_801FCB78[bank][id]->genLife;
        gp->x = gp->y = gp->z = 0.0f;
        gp->vx = lbl_801FCB78[bank][id]->vx;
        gp->vy = lbl_801FCB78[bank][id]->vy;
        gp->vz = lbl_801FCB78[bank][id]->vz;
        gp->grav = lbl_801FCB78[bank][id]->grav;
        gp->fric = lbl_801FCB78[bank][id]->fric;
        gp->size = lbl_801FCB78[bank][id]->size;
        gp->cmdList = lbl_801FCB78[bank][id]->cmdList;
        gp->radius = lbl_801FCB78[bank][id]->radius;
        gp->angle = lbl_801FCB78[bank][id]->angle;
        gp->random = lbl_801FCB78[bank][id]->random;
        if (gp->kind & 0x100) {
            if (gp->random < 0.0f) {
                gp->count = (1.0f + gp->random > 1.1920929e-07f) ? 1.0f : 0.0f;
            } else {
                gp->count = 1.0f - 1.1920929e-07f;
            }
        } else {
            if (gp->random < 0.0f) {
                gp->count = 0.0f;
            } else {
                gp->count = HSD_Randf();
            }
        }
        group = lbl_801FC878[bank][gp->texGroup];
        if (group != NULL && group->palnum != 0) {
            gp->kind |= 0x10;
        }
        gp->jobj = NULL;
        gp->numChild = 0;
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
            if (0.0f == lbl_801FCB78[bank][id]->param1 && 0.0f == lbl_801FCB78[bank][id]->param2) {
                gp->aux.cone.minAngle = 0.0f;
                gp->aux.cone.maxAngle = 6.2831855f;
            } else {
                gp->aux.cone.minAngle = lbl_801FCB78[bank][id]->param1;
                gp->aux.cone.maxAngle = lbl_801FCB78[bank][id]->param2;
            }
            break;
        case 1:
            gp->aux.line.x2 = lbl_801FCB78[bank][id]->param1;
            gp->aux.line.y2 = lbl_801FCB78[bank][id]->param2;
            gp->aux.line.z2 = lbl_801FCB78[bank][id]->param3;
            break;
        case 2:
            break;
        case 6:
        case 7:
            if (0.0f == lbl_801FCB78[bank][id]->param1 && 0.0f == lbl_801FCB78[bank][id]->param2) {
                gp->aux.cone.minAngle = 0.0f;
                gp->aux.cone.maxAngle = 6.2831855f;
            } else {
                gp->aux.cone.minAngle = lbl_801FCB78[bank][id]->param1;
                gp->aux.cone.maxAngle = lbl_801FCB78[bank][id]->param2;
            }
            gp->aux.cone.height = lbl_801FCB78[bank][id]->param3;
            break;
        case 5:
            gp->aux.rect.mtx[0][0] = gp->aux.rect.x = lbl_801FCB78[bank][id]->param1;
            gp->aux.rect.mtx[1][1] = gp->aux.rect.y = lbl_801FCB78[bank][id]->param2;
            gp->aux.rect.mtx[2][2] = gp->aux.rect.z = lbl_801FCB78[bank][id]->param3;
            gp->aux.rect.mtx[0][1] = gp->aux.rect.mtx[0][2] = gp->aux.rect.mtx[1][0] =
                gp->aux.rect.mtx[1][2] = gp->aux.rect.mtx[2][0] = gp->aux.rect.mtx[2][1] = 0.0f;
            gp->aux.rect.flag = 0;
            if (lbl_801FCB78[bank][id]->param1 < 0.0f) {
                gp->aux.rect.flag |= 1;
            }
            if (lbl_801FCB78[bank][id]->param2 < 0.0f) {
                gp->aux.rect.flag |= 2;
            }
            if (lbl_801FCB78[bank][id]->param3 < 0.0f) {
                gp->aux.rect.flag |= 4;
            }
            break;
        case 8:
            gp->aux.sphere.speed = sqrtf(gp->vx * gp->vx + gp->vy * gp->vy + gp->vz * gp->vz);
            len = sqrtf(gp->vx * gp->vx + gp->vz * gp->vz);
            if (len < 1.17549435e-38f) {
                if (gp->vy >= 0.0f) {
                    gp->aux.sphere.latMid = 1.5707964f;
                } else {
                    gp->aux.sphere.latMid = -1.5707964f;
                }
            } else {
                gp->aux.sphere.latMid = atan2(gp->vy, len);
            }
            if (gen_fabsf(gp->vx) < 1.17549435e-38f) {
                if (gp->vz >= 0.0f) {
                    gp->aux.sphere.lonMid = 1.5707964f;
                } else {
                    gp->aux.sphere.lonMid = -1.5707964f;
                }
            } else {
                gp->aux.sphere.lonMid = atan2(gp->vz, gp->vx);
            }
            gp->aux.sphere.latRange = lbl_801FCB78[bank][id]->param1;
            if (gp->aux.sphere.latRange < 0.0f) {
                gp->aux.sphere.latRange = -gp->aux.sphere.latRange;
                gp->aux.sphere.speed = -gp->aux.sphere.speed;
            }
            gp->aux.sphere.lonRange = lbl_801FCB78[bank][id]->param2;
            break;
        default:
            if (lbl_8020006C != NULL) {
                lbl_8020006C(gp);
            }
            break;
        }
        if (gp->kind & 0x20000) {
            gp->type |= 0x100;
            psAddGeneratorAppSRT_begin(gp, 0);
            if (gp->appsrt != NULL) {
                gp->appsrt->billboard = 1;
                gp->appsrt->gp = gp;
            }
        }
    }
    return gp;
}

extern void *psStartGenerator();
extern void __assert(void *, int, void *);
void *psStartGeneratorJObjDelayed(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)psStartGenerator();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    lbl_80200074 = HSD_SListAllocAndAppend((void *)lbl_80200074, (int)r);
    return r;
}

/* object.h reference counting */
#define HSD_OBJ_NOREF ((u16) -1)

typedef struct HSD_Obj HSD_Obj;

typedef struct HSD_ObjInfo {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void (*release)(HSD_Obj *);
    /* 0x34 */ void (*destroy)(HSD_Obj *);
} HSD_ObjInfo;

struct HSD_Obj {
    /* 0x00 */ HSD_ObjInfo *class_info;
    /* 0x04 */ u16 ref_count;
};

static inline BOOL ref_DEC(void *o) {
    BOOL ret;
    if ((ret = (((HSD_Obj *) o)->ref_count == HSD_OBJ_NOREF))) {
        return ret;
    }
    return ((HSD_Obj *) o)->ref_count-- == 0;
}

static inline void ref_INC(void *o) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    if (o != NULL) {
        ((HSD_Obj *) o)->ref_count++;
        if (((HSD_Obj *) o)->ref_count == HSD_OBJ_NOREF) {
            __assert(lbl_801A83FC, 0x5D, lbl_801A8408);
        }
    }
}

static inline void hsdDelete(void *o) {
    if (o != NULL) {
        ((HSD_Obj *) o)->class_info->release(o);
        ((HSD_Obj *) o)->class_info->destroy(o);
    }
}

static inline void HSD_CObjUnref(void *cobj) {
    if (cobj != NULL) {
        if (ref_DEC(cobj)) {
            hsdDelete(cobj);
        }
    }
}

void psSetCamera(int argi) {
    RefObj *cobj = (RefObj *)argi;

    if (lbl_80200070 != NULL) {
        HSD_CObjUnref(lbl_80200070);
    }
    if (cobj != NULL) {
        ref_INC(lbl_80200070);
    }
    lbl_80200070 = cobj;
}
