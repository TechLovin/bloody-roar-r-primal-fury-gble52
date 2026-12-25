/* 0x80166074-0x80169FBC. File name from an assert. */
#include "common.h"

extern f32 atan2(f32, f32);
extern void HSD_JObjSetupMatrixSub(void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern f32 lbl_80201EF0;
extern f32 lbl_80201EF4;
extern f32 lbl_80201EF8;
extern f32 lbl_80201EFC;
extern f64 lbl_80201F00;
extern f64 lbl_80201F08;
extern f64 lbl_80201F10;
extern f64 lbl_80201F18;
extern void __assert(void *, int, void *);
typedef f32 Mtx[3][4];
typedef struct Vec {
    f32 x, y, z;
} Vec;
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct HSD_JObj {
    void *class_info;
    u16 ref_count;
    u16 ref_count_individual;
    struct HSD_JObj *next;
    struct HSD_JObj *parent;
    struct HSD_JObj *child;
    u32 flags;
    void *u;
    f32 rotate[4];
    Vec scale;
    Vec translate;
    Mtx mtx;
} HSD_JObj;

typedef struct HSD_psAppSRT {
    struct HSD_psAppSRT *next;
    struct HSD_Generator *gp;
    Vec translate;
    f32 rot[4];
    Vec scale;
    u8 status;
    u8 frame;
    u16 usedCount;
    Mtx mtx;
    Mtx mmtx;
    f32 size_x;
    f32 size_y;
    u8 pad9C[6];
    u8 billboard;
} HSD_psAppSRT;

struct HSD_Particle;

typedef struct HSD_psUserFunc {
    void (*create)(struct HSD_Particle *);
    void (*destroy)(struct HSD_Particle *);
    void (*setParam)(struct HSD_Particle *, u8, f32);
} HSD_psUserFunc;

typedef struct HSD_Generator {
    struct HSD_Generator *next;
    u32 kind;
    f32 random;
    f32 count;
    HSD_JObj *jobj;
    u16 genLife;
    u16 type;
    u8 bank;
    u8 linkNo;
    u8 texGroup;
    u8 pad1B;
    u16 idnum;
    u16 life;
    u8 *cmdList;
    Vec pos;
    Vec vel;
    f32 grav;
    f32 fric;
    f32 size;
    f32 radius;
    f32 angle;
    s32 numChild;
    HSD_psAppSRT *appsrt;
    HSD_psUserFunc *userfunc;
    u8 pad5C[4];
    f32 velZ; /* tornado: climb added every frame */
} HSD_Generator;

typedef struct HSD_Particle {
    struct HSD_Particle *next;
    u32 kind;
    u8 bank;
    u8 texGroup;
    u8 poseNum;
    u8 palNum;
    u16 sizeCount;
    u16 primColCount;
    u16 envColCount;
    GXColor primCol;
    GXColor envCol;
    u16 cmdWait;
    u8 loopCount;
    u8 linkNo;
    u16 idnum;
    u8 *cmdList;
    u16 cmdPtr;
    u16 cmdMarkPtr;
    u16 cmdLoopPtr;
    u16 life;
    Vec vel;
    f32 grav;
    f32 fric;
    Vec pos;
    f32 size;
    f32 rotate;
    u16 aCmpCount;
    u8 aCmpMode;
    u8 aCmpParam1;
    u8 aCmpParam2;
    u8 pJObjOfs;
    u16 matColCount;
    u16 ambColCount;
    u16 rotateCount;
    f32 sizeTarget;
    f32 rotateTarget;
    u16 primColRemain;
    u16 envColRemain;
    GXColor primColTarget;
    GXColor envColTarget;
    u16 matColRemain;
    u16 ambColRemain;
    u16 aCmpRemain;
    u8 aCmpParam1Target;
    u8 aCmpParam2Target;
    u8 matRGB;
    u8 matA;
    u8 ambRGB;
    u8 ambA;
    u8 matRGBTarget;
    u8 matATarget;
    u8 ambRGBTarget;
    u8 ambATarget;
    f32 trail;
    HSD_Generator *gen;
    HSD_psAppSRT *appsrt;
    f32 *userdata;
    s32 (*callback)(struct HSD_Particle *);
} HSD_Particle;

typedef struct HSD_psTexGroup {
    u32 num;
    s32 fmt;
    s32 tlutfmt;
    u32 width;
    u32 height;
    u32 palnum;
    void *texTable[1];
} HSD_psTexGroup;

extern HSD_JObj *psPointJObjs[8];
void __assert(void *, int, void *);
extern char lbl_801A838C[];
extern char lbl_801FF420;
s32 psGetParticleList(s32 arg0);
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_JObjUnref(void *arg0);
void HSD_JObjSetupMatrixSub(void *arg0);
extern void HSD_JObjSetupMatrixSub(void *);
f32 cos(f32);
f32 sin(f32);
extern void HSD_JObjSetupMatrixSub(void *);
f32 HSD_Randf(void);
void __assert(void *a, int b, void *c);

static inline E2 *psNextParticle(E2 *pp) {
    return pp->next;
}

void psKillGeneratorParticles(E2 *arg0) {
    extern E2 *psGetParticleList(u8);
    extern void psRemoveParticleAppSRT(void *);
    extern void psRemoveParticle(void *, void *);
    E2 *prev = NULL;
    E2 *cur;
    u16 key;
    u8 id = arg0->id;
    key = arg0->x1c;
    cur = psGetParticleList(id);
    while (cur != NULL) {
        E2 *next = psNextParticle(cur);
        if (cur->x1e == key && cur->own != NULL && cur->own == (Own *)arg0) {
            if (cur->own != NULL) {
                cur->own->cnt--;
            }
            if (cur->x8c != NULL) {
                psRemoveParticleAppSRT(cur);
            }
            if (cur->flags & 0x8000) {
                u32 no = (cur->flags >> 12) & 7;
                if (psPointJObjs[no] != NULL) {
                    HSD_JObjUnref(psPointJObjs[no]);
                    psPointJObjs[no] = NULL;
                }
            }
            psRemoveParticle(cur, prev);
            if (cur->own != NULL && cur->own->vt != NULL && cur->own->vt->cb != NULL) {
                cur->own->vt->cb(cur);
            }
        } else {
            prev = cur;
        }
        cur = next;
    }
}

void psSetCallbackTable(s32 arg0) {
    extern s32 psCallbackTable;
    psCallbackTable = arg0;
}

void psSetUserFunc(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x58) = arg1;
}

extern char lbl_801FF410[8];
extern char lbl_801FF418[8];
void HSD_JObjSetupMatrixSub(void *);
void psUpdateParticleJObj(void *arg0) {
    char *p = arg0;
    char *o;
    if (p != NULL && !(*(u32 *)(p + 4) & 0x800) && (*(u16 *)(p + 0x16) & 0x200) && (o = *(char **)(p + 0x10)) != NULL) {
        if (o != NULL) {
            u32 fl;
            s32 r;
            if (o == NULL) {
                __assert(lbl_801FF410, 0x232, lbl_801FF418);
            }
            fl = *(u32 *)(o + 0x14);
            r = (!(fl & 0x800000) && (fl & 0x40));
            if (r != 0) {
                HSD_JObjSetupMatrixSub(o);
            }
        }
        if ((*(u16 *)(p + 0x16) & 0x100) && *(char **)(p + 0x54) != NULL) {
            if (*(char **)(*(char **)(p + 0x54) + 4) == p) {
                *(f32 *)(*(char **)(p + 0x54) + 8) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
                *(f32 *)(*(char **)(p + 0x54) + 0xc) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
                *(f32 *)(*(char **)(p + 0x54) + 0x10) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
            }
        } else {
            *(f32 *)(p + 0x24) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
            *(f32 *)(p + 0x28) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
            *(f32 *)(p + 0x2c) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
        }
    }
}

extern double __frsqrte(double);

#define M_PI 3.141592653589793

static inline f32 ps_fabsf(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

static inline f32 sqrtf(f32 x) {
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

void psSpreadVelocity(HSD_Particle *pp, f32 angle) {
    f32 vx = pp->vel.x;
    f32 vy = pp->vel.y;
    f32 vz = pp->vel.z;
    f32 sx, cx, sy, cy;
    f32 theta, r;
    f32 rx, ry, t, speed, z;

    if (ps_fabsf(vz) < 1.17549435e-38f) {
        if (vy >= 0.0f) {
            rx = 1.5707964f;
        } else {
            rx = -1.5707964f;
        }
    } else {
        rx = atan2(vy, vz);
    }
    sx = sin(rx);
    cx = cos(rx);
    t = vy * sx + vz * cx;
    if (ps_fabsf(t) < 1.17549435e-38f) {
        if (vx >= 0.0f) {
            ry = 1.5707964f;
        } else {
            ry = -1.5707964f;
        }
    } else {
        ry = atan2(vx, t);
    }
    sy = sin(ry);
    cy = cos(ry);
    speed = sqrtf(vx * vx + vy * vy + vz * vz);
    vz = 2.0 * (M_PI * HSD_Randf());
    theta = angle;
    r = speed * sin(theta);
    angle = r * cos(vz);
    vz = r * sin(vz);
    z = speed * cos(theta);
    pp->vel.x = angle * cy + z * sy;
    pp->vel.y = cy * (z * sx) + (sy * (-angle * sx) + vz * cx);
    pp->vel.z = cy * (z * cx) + (sy * (-angle * cx) - vz * sx);
}


/* Bytes of the command list are gathered here to read a float. */
typedef union psFloatBuf {
    u8 b[4];
    f32 f;
} psFloatBuf;

extern psFloatBuf psReadBuffer;
extern s32 psCallbackTable;                    /* user callbacks */
extern s32 *lbl_801FC678[64];               /* reference numbers of each bank */
extern HSD_psTexGroup **psTexBanks[64];

extern f32 tanf(f32);
extern void *HSD_JObjAlloc(void);
extern void HSD_JObjSetMtxDirtySub(void *);
extern void HSD_MtxSRT(void *, void *, void *, void *, void *);
extern void *psStartParticleSub(void *, s32, s32, s32, s32);
extern void *psStartGenerator(s32, s32, s32);
extern void psSetPointJObj(s32, void *);
extern void psClearPointJObj(void *);
extern s32 psAttachParticleAppSRT(void *, void *);
extern s32 psAttachGeneratorAppSRT(void *, void *);
extern s32 psRemoveParticleAppSRT(void *);
extern void psRemoveParticle(void *, void *);

static inline f32 HSD_ClampFloat(f32 value, f32 min, f32 max) {
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }
    return value;
}

static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    BOOL result;
    if (jobj == NULL) {
        __assert(lbl_801FF410, 0x232, lbl_801FF418);
    }
    result = FALSE;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        result = TRUE;
    }
    return result;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

#define HSD_JObjSetMtxDirty(jobj)                        \
    if ((jobj) != NULL && !HSD_JObjMtxIsDirty(jobj)) {   \
        HSD_JObjSetMtxDirtySub(jobj);                    \
    }

#define JOBJ_ADDER(name, field, line) \
static inline void name(HSD_JObj *jobj, f32 value) { \
    if (jobj == NULL) { \
        __assert(lbl_801FF410, line, lbl_801FF418); \
    } \
    jobj->field += value; \
    if (!(jobj->flags & 0x02000000)) { \
        HSD_JObjSetMtxDirty(jobj); \
    } \
}

JOBJ_ADDER(HSD_JObjAddTranslationX, translate.x, 0x44C)
JOBJ_ADDER(HSD_JObjAddTranslationY, translate.y, 0x458)
JOBJ_ADDER(HSD_JObjAddTranslationZ, translate.z, 0x464)

typedef struct HSD_Obj {
    /* 0x00 */ void *class_info;
    /* 0x04 */ u16 ref_count;
} HSD_Obj;

static inline void ref_INC(void *o) {
    if (o != NULL) {
        ((HSD_Obj *) o)->ref_count++;
        if (((HSD_Obj *) o)->ref_count == 0xFFFF) {
            __assert("object.h", 0x5D, "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF");
        }
    }
}

static inline void psSetGeneratorJObj(HSD_Generator *gp, HSD_JObj *jobj) {
    if (gp != NULL) {
        gp->jobj = jobj;
        if (jobj != NULL) {
            ref_INC(jobj);
        }
    }
}

static inline u8 *psReadFloat(u8 *list) {
    psReadBuffer.b[0] = *list++;
    psReadBuffer.b[1] = *list++;
    psReadBuffer.b[2] = *list++;
    psReadBuffer.b[3] = *list++;
    return list;
}

static inline u8 *psReadFloatTo(u8 *list, f32 *value) {
    psReadBuffer.b[0] = *list++;
    psReadBuffer.b[1] = *list++;
    psReadBuffer.b[2] = *list++;
    psReadBuffer.b[3] = *list++;
    *value = psReadBuffer.f;
    return list;
}

/* A frame count takes one byte, or two when its top bit is set. */
static inline u8 *psReadCount(u8 *list, u16 *count) {
    *count = *list++;
    if (*count & 0x80) {
        *count = ((*count & 0x7F) << 8) + *list++;
    }
    return list;
}

/* Where a value is, t (16.16) of the way back from its target. */
static inline void psInterpolate(u8 *value, u8 cur, u8 target, s32 t) {
    *value = ((target << 16) + t * (cur - target)) >> 16;
}

#define psUpdatePrimCol(pp)                                                                 \
    if ((pp)->primColCount != 0) {                                                          \
        s32 t = ((pp)->primColRemain << 16) / (pp)->primColCount;                           \
        psInterpolate(&(pp)->primCol.r, (pp)->primCol.r, (pp)->primColTarget.r, t);         \
        psInterpolate(&(pp)->primCol.g, (pp)->primCol.g, (pp)->primColTarget.g, t);         \
        psInterpolate(&(pp)->primCol.b, (pp)->primCol.b, (pp)->primColTarget.b, t);         \
        psInterpolate(&(pp)->primCol.a, (pp)->primCol.a, (pp)->primColTarget.a, t);         \
    }

#define psUpdateEnvCol(pp)                                                                  \
    if ((pp)->envColCount != 0) {                                                           \
        s32 t = ((pp)->envColRemain << 16) / (pp)->envColCount;                             \
        psInterpolate(&(pp)->envCol.r, (pp)->envCol.r, (pp)->envColTarget.r, t);            \
        psInterpolate(&(pp)->envCol.g, (pp)->envCol.g, (pp)->envColTarget.g, t);            \
        psInterpolate(&(pp)->envCol.b, (pp)->envCol.b, (pp)->envColTarget.b, t);            \
        psInterpolate(&(pp)->envCol.a, (pp)->envCol.a, (pp)->envColTarget.a, t);            \
    }

#define psUpdateMatCol(pp)                                                                  \
    if ((pp)->matColCount != 0) {                                                           \
        s32 t = ((pp)->matColRemain << 16) / (pp)->matColCount;                             \
        psInterpolate(&(pp)->matRGB, (pp)->matRGB, (pp)->matRGBTarget, t);                  \
        psInterpolate(&(pp)->matA, (pp)->matA, (pp)->matATarget, t);                        \
    }

#define psUpdateAmbCol(pp)                                                                  \
    if ((pp)->ambColCount != 0) {                                                           \
        s32 t = ((pp)->ambColRemain << 16) / (pp)->ambColCount;                             \
        psInterpolate(&(pp)->ambRGB, (pp)->ambRGB, (pp)->ambRGBTarget, t);                  \
        psInterpolate(&(pp)->ambA, (pp)->ambA, (pp)->ambATarget, t);                        \
    }

#define psUpdateACmp(pp)                                                                    \
    if ((pp)->aCmpCount != 0) {                                                             \
        s32 t = ((pp)->aCmpRemain << 16) / (pp)->aCmpCount;                                 \
        psInterpolate(&(pp)->aCmpParam1, (pp)->aCmpParam1, (pp)->aCmpParam1Target, t);      \
        psInterpolate(&(pp)->aCmpParam2, (pp)->aCmpParam2, (pp)->aCmpParam2Target, t);      \
    }

/* The matrix of a joint's scale, rotation and translation. */
static inline void psMakeMtxSRT(Mtx mtx, Vec *scale, f32 *rot, Vec *translate) {
    HSD_MtxSRT(mtx, scale, rot, translate, NULL);
}

/* Moves one color channel, staying in range. */
#define psAddColor(color, d) (*(color) = HSD_ClampFloat(*(color) + (d), 0.0f, 255.0f))

/* Points the particle's velocity at a joint, keeping its speed. */
static inline void psTurnToJObj(HSD_Particle *pp, HSD_JObj *jobj) {
    f32 dx, dy, dz;
    f32 xx, yy, zz;
    f32 speed, dist;

    if (jobj == NULL) {
        return;
    }
    if (jobj != NULL && HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
    dx = jobj->mtx[0][3] - pp->pos.x;
    dy = jobj->mtx[1][3] - pp->pos.y;
    dz = jobj->mtx[2][3] - pp->pos.z;
    xx = pp->vel.x * pp->vel.x;
    yy = pp->vel.y * pp->vel.y;
    zz = pp->vel.z * pp->vel.z;
    speed = sqrtf(xx + yy + zz);
    dist = dx * dx + dy * dy + dz * dz;
    if (0.0f == dist) {
        return;
    }
    speed /= sqrtf(dist);
    pp->vel.x = dx * speed;
    pp->vel.y = dy * speed;
    pp->vel.z = dz * speed;
}

/* Takes the particle out of its joint's space. */
static inline void psLeaveJObj(HSD_Particle *pp) {
    if (pp->appsrt != NULL && pp->appsrt->billboard == 0) {
        psUpdateParticleJObj(pp->appsrt->gp);
        HSD_MtxSRT(pp->appsrt->mtx, &pp->appsrt->scale, pp->appsrt->rot, &pp->appsrt->translate, NULL);
        pp->pos.x = pp->appsrt->mtx[0][3] +
                    (pp->appsrt->mtx[0][0] * pp->pos.x + pp->appsrt->mtx[0][1] * pp->pos.y +
                     pp->appsrt->mtx[0][2] * pp->pos.z);
        pp->pos.y = pp->appsrt->mtx[1][3] +
                    (pp->appsrt->mtx[1][0] * pp->pos.x + pp->appsrt->mtx[1][1] * pp->pos.y +
                     pp->appsrt->mtx[1][2] * pp->pos.z);
        pp->pos.z = pp->appsrt->mtx[2][3] +
                    (pp->appsrt->mtx[2][0] * pp->pos.x + pp->appsrt->mtx[2][1] * pp->pos.y +
                     pp->appsrt->mtx[2][2] * pp->pos.z);
        psRemoveParticleAppSRT(pp);
    }
}

/* Turns on texturing if the particle's current texture exists. */
static inline void psCheckTexture(HSD_Particle *pp) {
    if (psTexBanks[pp->bank][pp->texGroup] != NULL &&
        psTexBanks[pp->bank][pp->texGroup]->texTable != NULL &&
        psTexBanks[pp->bank][pp->texGroup]->texTable[pp->poseNum] != NULL) {
        pp->kind |= 0x400;
    }
}

/* A generator made by a particle starts where the particle is, in its own joint's space. */
static inline void psSetGeneratorPos(HSD_Generator *gp, HSD_Particle *pp) {
    gp->pos.x = pp->pos.x;
    gp->pos.y = pp->pos.y;
    gp->pos.z = pp->pos.z;
    if (gp->appsrt != pp->appsrt) {
        if (pp->appsrt == NULL) {
            if (gp->appsrt != NULL) {
                psUpdateParticleJObj(gp);
                gp->pos.x -= gp->appsrt->translate.x;
                gp->pos.y -= gp->appsrt->translate.y;
                gp->pos.z -= gp->appsrt->translate.z;
            }
        } else {
            psUpdateParticleJObj(pp->appsrt->gp);
            if (gp->appsrt != NULL) {
                psUpdateParticleJObj(gp);
                gp->pos.x += pp->appsrt->translate.x - gp->appsrt->translate.x;
                gp->pos.y += pp->appsrt->translate.y - gp->appsrt->translate.y;
                gp->pos.z += pp->appsrt->translate.z - gp->appsrt->translate.z;
            } else {
                gp->pos.x += pp->appsrt->translate.x;
                gp->pos.y += pp->appsrt->translate.y;
                gp->pos.z += pp->appsrt->translate.z;
            }
        }
    }
}

/* Makes one of the point joints follow the particle. */
static inline void psFollowPointJObj(HSD_Particle *pp, s32 ofs) {
    s32 no = ofs + pp->pJObjOfs;
    pp->kind |= ((no & 7) << 12) | 0x8000;
}

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

HSD_Particle *psInterpretParticle(HSD_Particle *pp, HSD_Particle *prev);

extern f32 lbl_80201EF4;
s32 applyForceJObj(void *arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 dx, dy, dz, d, t;
    s32 flags;
    s32 r;
    if (arg1 == NULL || farg1 < lbl_80201EF4) {
        return 0;
    }
    if (arg1 != NULL) {
        if (arg1 == NULL) {
            __assert(lbl_801FF410, 0x232, lbl_801FF418);
        }
        flags = *(s32 *)((char *)arg1 + 0x14);
        r = (!(flags & 0x800000) && (flags & 0x40));
        if (r != 0) {
            HSD_JObjSetupMatrixSub(arg1);
        }
    }
    dx = *(f32 *)((char *)arg1 + 0x50) - *(f32 *)((char *)arg0 + 0x40);
    dy = *(f32 *)((char *)arg1 + 0x60) - *(f32 *)((char *)arg0 + 0x44);
    dz = *(f32 *)((char *)arg1 + 0x70) - *(f32 *)((char *)arg0 + 0x48);
    d = dz * dz + (dx * dx + dy * dy);
    if (d <= farg1 * farg1) {
        return 1;
    }
    if (lbl_80201EF4 == d) {
        return 0;
    }
    t = farg0 / d;
    *(f32 *)((char *)arg0 + 0x2C) += t * dx;
    *(f32 *)((char *)arg0 + 0x30) += t * dy;
    *(f32 *)((char *)arg0 + 0x34) += t * dz;
    return 0;
}

HSD_Particle *psInterpretParticle(HSD_Particle *pp, HSD_Particle *prev) {
    if (pp->kind & 0x800) {
        return pp->next;
    }

    if (pp->sizeCount != 0) {
        pp->size += (pp->sizeTarget - pp->size) / pp->sizeCount;
        pp->sizeCount--;
    }
    if (pp->primColCount != 0) {
        pp->primColRemain--;
        if (pp->primColRemain == 0) {
            pp->primColCount = 0;
            pp->primCol.r = pp->primColTarget.r;
            pp->primCol.g = pp->primColTarget.g;
            pp->primCol.b = pp->primColTarget.b;
            pp->primCol.a = pp->primColTarget.a;
        }
    }
    if (pp->envColCount != 0) {
        pp->envColRemain--;
        if (pp->envColRemain == 0) {
            pp->envColCount = 0;
            pp->envCol.r = pp->envColTarget.r;
            pp->envCol.g = pp->envColTarget.g;
            pp->envCol.b = pp->envColTarget.b;
            pp->envCol.a = pp->envColTarget.a;
        }
    }
    if (pp->matColCount != 0) {
        pp->matColRemain--;
        if (pp->matColRemain == 0) {
            pp->matColCount = 0;
            pp->matRGB = pp->matRGBTarget;
            pp->matA = pp->matATarget;
        }
    }
    if (pp->ambColCount != 0) {
        pp->ambColRemain--;
        if (pp->ambColRemain == 0) {
            pp->ambColCount = 0;
            pp->ambRGB = pp->ambRGBTarget;
            pp->ambA = pp->ambATarget;
        }
    }
    if (pp->aCmpCount != 0) {
        pp->aCmpRemain--;
        if (pp->aCmpRemain == 0) {
            pp->aCmpCount = 0;
            pp->aCmpParam1 = pp->aCmpParam1Target;
            pp->aCmpParam2 = pp->aCmpParam2Target;
        }
    }
    if (pp->rotateCount != 0) {
        pp->rotate += (pp->rotateTarget - pp->rotate) / pp->rotateCount;
        pp->rotateCount--;
    }

    if (pp->cmdWait != 0 && --pp->cmdWait == 0) {
        u8 *list = pp->cmdList + pp->cmdPtr;
        u16 wait;
        u8 cmd;
        u8 op;

        do {
            cmd = *list++;
            if (cmd < 0x80) {
                wait = cmd & 0x1F;
                if (cmd & 0x20) {
                    wait = (wait << 8) + *list++;
                }
                switch (cmd & 0xC0) {
                case 0:
                    break;
                case 0x40:
                    pp->poseNum = *list++;
                    psCheckTexture(pp);
                    break;
                }
            } else {
                wait = 0;
                op = cmd & 0xF8;
                if (op > 0x98) {
                    op = cmd & 0xF0;
                    if (op != 0xC0 && op != 0xD0) {
                        op = cmd;
                    }
                }
                switch (op) {
                case 0x80: /* set position */
                    if (cmd & 1) {
                        list = psReadFloat(list);
                        pp->pos.x = psReadBuffer.f;
                    }
                    if (cmd & 2) {
                        list = psReadFloat(list);
                        pp->pos.y = psReadBuffer.f;
                    }
                    if (cmd & 4) {
                        list = psReadFloat(list);
                        pp->pos.z = psReadBuffer.f;
                    }
                    break;
                case 0x88: /* move */
                    if (cmd & 1) {
                        list = psReadFloat(list);
                        pp->pos.x += psReadBuffer.f;
                    }
                    if (cmd & 2) {
                        list = psReadFloat(list);
                        pp->pos.y += psReadBuffer.f;
                    }
                    if (cmd & 4) {
                        list = psReadFloat(list);
                        pp->pos.z += psReadBuffer.f;
                    }
                    break;
                case 0x90: /* set velocity */
                    if (cmd & 1) {
                        list = psReadFloat(list);
                        pp->vel.x = psReadBuffer.f;
                    }
                    if (cmd & 2) {
                        list = psReadFloat(list);
                        pp->vel.y = psReadBuffer.f;
                    }
                    if (cmd & 4) {
                        list = psReadFloat(list);
                        pp->vel.z = psReadBuffer.f;
                    }
                    break;
                case 0x98: /* accelerate */
                    if (cmd & 1) {
                        list = psReadFloat(list);
                        pp->vel.x += psReadBuffer.f;
                    }
                    if (cmd & 2) {
                        list = psReadFloat(list);
                        pp->vel.y += psReadBuffer.f;
                    }
                    if (cmd & 4) {
                        list = psReadFloat(list);
                        pp->vel.z += psReadBuffer.f;
                    }
                    break;
                case 0xA0: /* size */
                    list = psReadCount(list, &pp->sizeCount);
                    list = psReadFloat(list);
                    pp->sizeTarget = psReadBuffer.f;
                    if (pp->sizeCount == 0) {
                        pp->size = pp->sizeTarget;
                    }
                    break;
                case 0xA1: /* texture off */
                    pp->kind &= ~0x400;
                    break;
                case 0xA2: /* gravity */
                    list = psReadFloat(list);
                    pp->grav = psReadBuffer.f;
                    if (0.0f == pp->grav) {
                        pp->kind &= ~1;
                    } else {
                        pp->kind |= 1;
                    }
                    break;
                case 0xA3: /* friction */
                    list = psReadFloat(list);
                    pp->fric = psReadBuffer.f;
                    if (1.0f == pp->fric) {
                        pp->kind &= ~2;
                    } else {
                        pp->kind |= 2;
                    }
                    break;
                case 0xA4: { /* new particle */
                    HSD_Particle *child;
                    s32 id = *list++ << 8;
                    id += *list++;
                    child = psStartParticleSub(pp, pp->linkNo, pp->bank, id, 0);
                    if (child != NULL) {
                        child->idnum = pp->idnum;
                        child->gen = pp->gen;
                        if (pp->gen != NULL) {
                            pp->gen->numChild++;
                        }
                        psAttachParticleAppSRT(child, pp->appsrt);
                        child->pos.x = pp->pos.x;
                        child->pos.y = pp->pos.y;
                        child->pos.z = pp->pos.z;
                        psInterpretParticle(child, pp);
                    }
                    break;
                }
                case 0xF1: { /* new particle, by reference number */
                    HSD_Particle *child;
                    s32 id = *list++ << 8;
                    id += *list++;
                    if (lbl_801FC678[pp->bank] != NULL) {
                        id = lbl_801FC678[pp->bank][id];
                    }
                    child = psStartParticleSub(pp, pp->linkNo, pp->bank, id, 0);
                    if (child != NULL) {
                        child->idnum = pp->idnum;
                        child->gen = pp->gen;
                        if (pp->gen != NULL) {
                            pp->gen->numChild++;
                        }
                        psAttachParticleAppSRT(child, pp->appsrt);
                        child->pos.x = pp->pos.x;
                        child->pos.y = pp->pos.y;
                        child->pos.z = pp->pos.z;
                        psInterpretParticle(child, pp);
                    }
                    break;
                }
                case 0xA5: { /* new generator */
                    HSD_Generator *gp;
                    s32 id = *list++ << 8;
                    id += *list++;
                    gp = psStartGenerator(pp->linkNo, pp->bank, id);
                    if (gp != NULL) {
                        gp->idnum = pp->idnum;
                        if (pp->gen != NULL) {
                            psSetGeneratorJObj(gp, pp->gen->jobj);
                        }
                        if (pp->appsrt != NULL) {
                            psAttachGeneratorAppSRT(gp, pp->appsrt);
                        }
                        psSetGeneratorPos(gp, pp);
                    }
                    break;
                }
                case 0xEF: { /* new generator with flags */
                    HSD_Generator *gp;
                    s32 flags;
                    s32 id = *list++ << 8;
                    id += *list++;
                    flags = *list++;
                    gp = psStartGenerator(pp->linkNo, pp->bank, id);
                    if (gp != NULL) {
                        gp->idnum = pp->idnum;
                        if (pp->gen != NULL) {
                            psSetGeneratorJObj(gp, pp->gen->jobj);
                        }
                        if (pp->appsrt != NULL) {
                            psAttachGeneratorAppSRT(gp, pp->appsrt);
                        }
                        gp->kind &= 0xF1FFFFFF;
                        gp->kind |= (flags & 7) << 25;
                        psSetGeneratorPos(gp, pp);
                    }
                    break;
                }
                case 0xF0: { /* new generator with flags, by reference number */
                    HSD_Generator *gp;
                    s32 flags;
                    s32 id = *list++ << 8;
                    id += *list++;
                    flags = *list++;
                    if (lbl_801FC678[pp->bank] != NULL) {
                        id = lbl_801FC678[pp->bank][id];
                    }
                    gp = psStartGenerator(pp->linkNo, pp->bank, id);
                    if (gp != NULL) {
                        gp->idnum = pp->idnum;
                        if (pp->gen != NULL) {
                            psSetGeneratorJObj(gp, pp->gen->jobj);
                        }
                        if (pp->appsrt != NULL) {
                            psAttachGeneratorAppSRT(gp, pp->appsrt);
                        }
                        gp->kind &= 0xF1FFFFFF;
                        gp->kind |= (flags & 7) << 25;
                        psSetGeneratorPos(gp, pp);
                    }
                    break;
                }
                case 0xA6: { /* random life */
                    s32 life, range;
                    life = *list++ << 8;
                    life += *list++;
                    range = *list++ << 8;
                    range += *list++;
                    pp->life = life + (s32) (range * HSD_Randf());
                    break;
                }
                case 0xA7: { /* die by chance */
                    s32 chance = *list++;
                    if (chance >= (s32) (100.0f * HSD_Randf())) {
                        pp->life = 1;
                        goto end;
                    }
                    break;
                }
                case 0xA8: { /* random move */
                    f32 range;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    pp->pos.x += 2.0f * range * HSD_Randf() - range;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    pp->pos.y += 2.0f * range * HSD_Randf() - range;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    pp->pos.z += 2.0f * range * HSD_Randf() - range;
                    break;
                }
                case 0xA9: /* random direction */
                    list = psReadFloat(list);
                    psSpreadVelocity(pp, psReadBuffer.f);
                    break;
                case 0xAA: { /* new particle, random kind */
                    HSD_Particle *child;
                    s32 range;
                    s32 id = *list++ << 8;
                    id += *list++;
                    range = *list++ << 8;
                    range += *list++;
                    id += (s32) (range * HSD_Randf());
                    if (lbl_801FC678[pp->bank] != NULL) {
                        id = lbl_801FC678[pp->bank][id];
                    }
                    child = psStartParticleSub(pp, pp->linkNo, pp->bank, id, 0);
                    if (child != NULL) {
                        child->pos.x = pp->pos.x;
                        child->pos.y = pp->pos.y;
                        child->pos.z = pp->pos.z;
                        child->idnum = pp->idnum;
                        child->gen = pp->gen;
                        if (pp->gen != NULL) {
                            pp->gen->numChild++;
                        }
                        if (pp->appsrt != NULL) {
                            psAttachParticleAppSRT(child, pp->appsrt);
                        }
                        psInterpretParticle(child, pp);
                    }
                    break;
                }
                case 0xAB: { /* scale velocity */
                    f32 scale;
                    list = psReadFloat(list);
                    scale = psReadBuffer.f;
                    pp->vel.x *= scale;
                    pp->vel.y *= scale;
                    pp->vel.z *= scale;
                    break;
                }
                case 0xAC: { /* random size */
                    f32 range;
                    list = psReadCount(list, &pp->sizeCount);
                    list = psReadFloat(list);
                    pp->sizeTarget = psReadBuffer.f;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    pp->sizeTarget += range * HSD_Randf();
                    if (pp->sizeCount == 0) {
                        pp->size = pp->sizeTarget;
                    }
                    break;
                }
                case 0xAD:
                    pp->kind |= 0x80;
                    break;
                case 0xAE:
                    pp->kind &= ~0x60;
                    break;
                case 0xAF:
                    pp->kind &= ~0x40;
                    pp->kind |= 0x20;
                    break;
                case 0xB0:
                    pp->kind &= ~0x20;
                    pp->kind |= 0x40;
                    break;
                case 0xB1:
                    pp->kind |= 0x60;
                    break;
                case 0xB2: /* leave the joint */
                    if (pp->appsrt != NULL && pp->appsrt->billboard == 0) {
                        psUpdateParticleJObj(pp->appsrt->gp);
                        psMakeMtxSRT(pp->appsrt->mtx, &pp->appsrt->scale, pp->appsrt->rot, &pp->appsrt->translate);
                        pp->pos.x = pp->appsrt->mtx[0][3] +
                                    (pp->appsrt->mtx[0][0] * pp->pos.x + pp->appsrt->mtx[0][1] * pp->pos.y +
                                     pp->appsrt->mtx[0][2] * pp->pos.z);
                        pp->pos.y = pp->appsrt->mtx[1][3] +
                                    (pp->appsrt->mtx[1][0] * pp->pos.x + pp->appsrt->mtx[1][1] * pp->pos.y +
                                     pp->appsrt->mtx[1][2] * pp->pos.z);
                        pp->pos.z = pp->appsrt->mtx[2][3] +
                                    (pp->appsrt->mtx[2][0] * pp->pos.x + pp->appsrt->mtx[2][1] * pp->pos.y +
                                     pp->appsrt->mtx[2][2] * pp->pos.z);
                        psRemoveParticleAppSRT(pp);
                    }
                    break;
                case 0xB3: /* alpha compare */
                    psUpdateACmp(pp);
                    list = psReadCount(list, &pp->aCmpCount);
                    pp->aCmpMode = *list++;
                    pp->aCmpParam1Target = *list++;
                    pp->aCmpParam2Target = *list++;
                    if (pp->aCmpCount == 0) {
                        pp->aCmpParam1 = pp->aCmpParam1Target;
                        pp->aCmpParam2 = pp->aCmpParam2Target;
                        pp->aCmpCount = pp->aCmpRemain = 0;
                    } else {
                        pp->aCmpRemain = pp->aCmpCount;
                    }
                    break;
                case 0xB4:
                    pp->kind |= 0x200;
                    break;
                case 0xB5:
                    pp->kind &= ~0x200;
                    break;
                case 0xB6: /* rotate */
                    list = psReadCount(list, &pp->rotateCount);
                    list = psReadFloat(list);
                    pp->rotateTarget += psReadBuffer.f;
                    if (pp->rotateCount == 0) {
                        pp->rotate = pp->rotateTarget;
                    }
                    break;
                case 0xB7: { /* turn towards a joint */
                    s32 no = *list++ + pp->pJObjOfs;
                    psTurnToJObj(pp, psPointJObjs[no]);
                    break;
                }
                case 0xB8: { /* pulled by a joint; dies when it gets there */
                    f32 force, radius;
                    s32 no = *list++ + pp->pJObjOfs;
                    list = psReadFloat(list);
                    force = psReadBuffer.f;
                    list = psReadFloat(list);
                    radius = psReadBuffer.f;
                    if (applyForceJObj(pp, psPointJObjs[no], force, radius)) {
                        pp->life = 1;
                        goto end;
                    }
                    break;
                }
                case 0xB9: { /* new particle with the same velocity */
                    HSD_Particle *child;
                    s32 id = *list++ << 8;
                    id += *list++;
                    child = psStartParticleSub(pp, pp->linkNo, pp->bank, id, 0);
                    if (child != NULL) {
                        child->pos.x = pp->pos.x;
                        child->pos.y = pp->pos.y;
                        child->pos.z = pp->pos.z;
                        child->vel.x = pp->vel.x;
                        child->vel.y = pp->vel.y;
                        child->vel.z = pp->vel.z;
                        child->idnum = pp->idnum;
                        child->gen = pp->gen;
                        if (pp->gen != NULL) {
                            pp->gen->numChild++;
                        }
                        if (pp->appsrt != NULL) {
                            psAttachParticleAppSRT(child, pp->appsrt);
                        }
                        psInterpretParticle(child, pp);
                    }
                    break;
                }
                case 0xF2: { /* the same, by reference number */
                    HSD_Particle *child;
                    s32 id = *list++ << 8;
                    id += *list++;
                    if (lbl_801FC678[pp->bank] != NULL) {
                        id = lbl_801FC678[pp->bank][id];
                    }
                    child = psStartParticleSub(pp, pp->linkNo, pp->bank, id, 0);
                    if (child != NULL) {
                        child->pos.x = pp->pos.x;
                        child->pos.y = pp->pos.y;
                        child->pos.z = pp->pos.z;
                        child->vel.x = pp->vel.x;
                        child->vel.y = pp->vel.y;
                        child->vel.z = pp->vel.z;
                        child->idnum = pp->idnum;
                        child->gen = pp->gen;
                        if (pp->gen != NULL) {
                            pp->gen->numChild++;
                        }
                        if (pp->appsrt != NULL) {
                            psAttachParticleAppSRT(child, pp->appsrt);
                        }
                        psInterpretParticle(child, pp);
                    }
                    break;
                }
                case 0xBA: { /* random primitive color */
                    f32 d;
                    psUpdatePrimCol(pp);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.r, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.g, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.b, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.a, d);
                    if (pp->primColCount == 0) {
                        pp->primCol = pp->primColTarget;
                    } else {
                        pp->primColRemain = pp->primColCount;
                    }
                    break;
                }
                case 0xBB: { /* random environment color */
                    f32 d;
                    psUpdateEnvCol(pp);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->envColTarget.r, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->envColTarget.g, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->envColTarget.b, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->envColTarget.a, d);
                    if (pp->envColCount == 0) {
                        pp->envCol = pp->envColTarget;
                    } else {
                        pp->envColRemain = pp->envColCount;
                    }
                    break;
                }
                case 0xBC: { /* random texture */
                    f32 range;
                    pp->poseNum = *list++;
                    range = *list++;
                    pp->poseNum = range * HSD_Randf() + pp->poseNum;
                    psCheckTexture(pp);
                    break;
                }
                case 0xBD: { /* set speed */
                    f32 speed, range;
                    f32 xx, yy, zz;
                    f32 len;
                    list = psReadFloat(list);
                    speed = psReadBuffer.f;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    speed += range * HSD_Randf();
                    xx = pp->vel.x * pp->vel.x;
                    yy = pp->vel.y * pp->vel.y;
                    zz = pp->vel.z * pp->vel.z;
                    len = sqrtf(xx + yy + zz);
                    if (len > 1e-10f) {
                        speed /= len;
                        pp->vel.x *= speed;
                        pp->vel.y *= speed;
                        pp->vel.z *= speed;
                    }
                    break;
                }
                case 0xBE: /* scale velocity by axis */
                    list = psReadFloat(list);
                    pp->vel.x *= psReadBuffer.f;
                    list = psReadFloat(list);
                    pp->vel.y *= psReadBuffer.f;
                    list = psReadFloat(list);
                    pp->vel.z *= psReadBuffer.f;
                    break;
                case 0xBF: /* a joint follows the particle */
                    psFollowPointJObj(pp, *list++);
                    break;
                case 0xC0: /* primitive color */
                    psUpdatePrimCol(pp);
                    list = psReadCount(list, &pp->primColCount);
                    pp->primColTarget = pp->primCol;
                    if (cmd & 1) {
                        pp->primColTarget.r = *list++;
                    }
                    if (cmd & 2) {
                        pp->primColTarget.g = *list++;
                    }
                    if (cmd & 4) {
                        pp->primColTarget.b = *list++;
                    }
                    if (cmd & 8) {
                        pp->primColTarget.a = *list++;
                    }
                    if (pp->primColCount == 0) {
                        pp->primCol = pp->primColTarget;
                        pp->primColRemain = 0;
                    } else {
                        pp->primColRemain = pp->primColCount;
                    }
                    break;
                case 0xD0: /* environment color */
                    psUpdateEnvCol(pp);
                    list = psReadCount(list, &pp->envColCount);
                    pp->envColTarget = pp->envCol;
                    if (cmd & 1) {
                        pp->envColTarget.r = *list++;
                    }
                    if (cmd & 2) {
                        pp->envColTarget.g = *list++;
                    }
                    if (cmd & 4) {
                        pp->envColTarget.b = *list++;
                    }
                    if (cmd & 8) {
                        pp->envColTarget.a = *list++;
                    }
                    if (pp->envColCount == 0) {
                        pp->envCol = pp->envColTarget;
                        pp->envColRemain = 0;
                    } else {
                        pp->envColRemain = pp->envColCount;
                    }
                    break;
                case 0xE0: { /* both colors, by the same random amounts */
                    f32 d;
                    psUpdatePrimCol(pp);
                    psUpdateEnvCol(pp);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.r, d);
                    psAddColor(&pp->envColTarget.r, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.g, d);
                    psAddColor(&pp->envColTarget.g, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.b, d);
                    psAddColor(&pp->envColTarget.b, d);
                    d = (s8) *list++ * 2 * HSD_Randf();
                    psAddColor(&pp->primColTarget.a, d);
                    psAddColor(&pp->envColTarget.a, d);
                    if (pp->primColCount == 0) {
                        pp->primCol = pp->primColTarget;
                    }
                    pp->primColRemain = pp->primColCount;
                    if (pp->envColCount == 0) {
                        pp->envCol = pp->envColTarget;
                    }
                    pp->envColRemain = pp->envColCount;
                    break;
                }
                case 0xE9: { /* chosen colors, by one random step */
                    s32 flags, steps;
                    f32 r, d;
                    psUpdatePrimCol(pp);
                    psUpdateEnvCol(pp);
                    flags = *list++;
                    steps = *list++;
                    if (steps != 0) {
                        r = (f32) (s32) ((steps + 1) * HSD_Randf()) / steps;
                    } else {
                        r = HSD_Randf();
                    }
                    if (flags & 1) {
                        d = r * ((s8) *list++ * 2);
                        if (flags & 0x10) {
                            psAddColor(&pp->primColTarget.r, d);
                        }
                        if (flags & 0x20) {
                            psAddColor(&pp->envColTarget.r, d);
                        }
                    }
                    if (flags & 2) {
                        d = r * ((s8) *list++ * 2);
                        if (flags & 0x10) {
                            psAddColor(&pp->primColTarget.g, d);
                        }
                        if (flags & 0x20) {
                            psAddColor(&pp->envColTarget.g, d);
                        }
                    }
                    if (flags & 4) {
                        d = r * ((s8) *list++ * 2);
                        if (flags & 0x10) {
                            psAddColor(&pp->primColTarget.b, d);
                        }
                        if (flags & 0x20) {
                            psAddColor(&pp->envColTarget.b, d);
                        }
                    }
                    if (flags & 8) {
                        r = *(s8 *) list++ * 2 * (f32) (s32) ((steps + 1) * HSD_Randf());
                        d = r / steps;
                        if (flags & 0x10) {
                            psAddColor(&pp->primColTarget.a, d);
                        }
                        if (flags & 0x20) {
                            psAddColor(&pp->envColTarget.a, d);
                        }
                    }
                    if (pp->primColCount == 0) {
                        pp->primCol = pp->primColTarget;
                    }
                    pp->primColRemain = pp->primColCount;
                    if (pp->envColCount == 0) {
                        pp->envCol = pp->envColTarget;
                    }
                    pp->envColRemain = pp->envColCount;
                    break;
                }
                case 0xE1: { /* user callback */
                    s32 no = *list++;
                    if (no == 0) {
                        pp->callback = NULL;
                    } else {
                        pp->callback = ((s32 (**)(HSD_Particle *)) psCallbackTable)[no - 1];
                    }
                    break;
                }
                case 0xEC: { /* user parameter */
                    f32 value;
                    s32 no = *list++;
                    list = psReadFloat(list);
                    value = psReadBuffer.f;
                    if (pp->gen->userfunc != NULL && pp->gen->userfunc->setParam != NULL) {
                        pp->gen->userfunc->setParam(pp, no, value);
                    } else if (pp->userdata != NULL) {
                        pp->userdata[no] = value;
                    }
                    break;
                }
                case 0xE2:
                    pp->kind |= 8;
                    break;
                case 0xE3: /* palette */
                    pp->palNum = *list++;
                    break;
                case 0xE4: /* flip S: off, on, toggle, random */
                    switch (*list++ & 3) {
                    case 0:
                        pp->kind &= ~0x40000;
                        break;
                    case 1:
                        pp->kind |= 0x40000;
                        break;
                    case 2:
                        pp->kind ^= 0x40000;
                        break;
                    case 3:
                        if (HSD_Randf() < 0.5f) {
                            pp->kind &= ~0x40000;
                        } else {
                            pp->kind |= 0x40000;
                        }
                        break;
                    }
                    break;
                case 0xE5: /* flip T */
                    switch (*list++ & 3) {
                    case 0:
                        pp->kind &= ~0x80000;
                        break;
                    case 1:
                        pp->kind |= 0x80000;
                        break;
                    case 2:
                        pp->kind ^= 0x80000;
                        break;
                    case 3:
                        if (HSD_Randf() < 0.5f) {
                            pp->kind &= ~0x80000;
                        } else {
                            pp->kind |= 0x80000;
                        }
                        break;
                    }
                    break;
                case 0xE6:
                    pp->kind |= 0x200000;
                    break;
                case 0xE7:
                    pp->kind &= ~0x200000;
                    break;
                case 0xE8: { /* trail; off when negative */
                    f32 trail;
                    list = psReadFloat(list);
                    trail = psReadBuffer.f;
                    if (trail < 0.0f) {
                        pp->kind &= ~0x100000;
                    } else {
                        pp->kind |= 0x100000;
                        pp->trail = trail;
                    }
                    break;
                }
                case 0xEA: { /* material color */
                    s32 flags;
                    psUpdateMatCol(pp);
                    list = psReadCount(list, &pp->matColCount);
                    flags = *list++;
                    pp->matRGBTarget = pp->matRGB;
                    if (flags & 1) {
                        pp->matRGBTarget = *list++;
                    }
                    if (flags & 8) {
                        pp->matATarget = *list++;
                    }
                    if (pp->matColCount == 0) {
                        pp->matRGB = pp->matRGBTarget;
                        pp->matColRemain = 0;
                    } else {
                        pp->matColRemain = pp->matColCount;
                    }
                    break;
                }
                case 0xEB: { /* ambient color */
                    s32 flags;
                    psUpdateAmbCol(pp);
                    list = psReadCount(list, &pp->ambColCount);
                    flags = *list++;
                    pp->ambRGBTarget = pp->ambRGB;
                    if (flags & 1) {
                        pp->ambRGBTarget = *list++;
                    }
                    if (flags & 8) {
                        pp->ambATarget = *list++;
                    }
                    if (pp->ambColCount == 0) {
                        pp->ambRGB = pp->ambRGBTarget;
                        pp->ambColRemain = 0;
                    } else {
                        pp->ambColRemain = pp->ambColCount;
                    }
                    break;
                }
                case 0xED: { /* random rotation */
                    f32 angle, range;
                    s32 steps;
                    list = psReadFloat(list);
                    angle = psReadBuffer.f;
                    list = psReadFloat(list);
                    range = psReadBuffer.f;
                    steps = *list++;
                    if (steps != 0) {
                        angle += range * (f32) (s32) ((steps + 1) * HSD_Randf()) / steps;
                    } else {
                        angle += range * HSD_Randf();
                    }
                    pp->rotateTarget += angle;
                    pp->rotate += angle;
                    break;
                }
                case 0xFA: /* loop */
                    pp->loopCount = *list++;
                    pp->cmdLoopPtr = list - pp->cmdList;
                    break;
                case 0xFB: /* end of loop */
                    if (--pp->loopCount != 0) {
                        list = pp->cmdList + pp->cmdLoopPtr;
                    }
                    break;
                case 0xFC: /* mark */
                    pp->cmdMarkPtr = list - pp->cmdList;
                    break;
                case 0xFD: /* jump to the mark */
                    list = pp->cmdList + pp->cmdMarkPtr;
                    break;
                case 0xFE: /* end */
                case 0xFF:
                    pp->life = 1;
                    goto end;
                }
            }
        } while (wait == 0);
    end:
        pp->cmdPtr = list - pp->cmdList;
        pp->cmdWait = wait;
    }

    if (--pp->life == 0) {
        HSD_Particle *next;
    remove:
        if (pp->gen != NULL && pp->gen->userfunc != NULL && pp->gen->userfunc->destroy != NULL) {
            pp->gen->userfunc->destroy(pp);
        }
        if (pp->gen != NULL) {
            pp->gen->numChild--;
        }
        next = pp->next;
        if (pp->appsrt != NULL && psRemoveParticleAppSRT(pp) == 0 && prev == NULL &&
            (HSD_Particle *) psGetParticleList(pp->linkNo) != next) {
            next = (HSD_Particle *) psGetParticleList(pp->linkNo);
        }
        psClearPointJObj(pp);
        psRemoveParticle(pp, prev);
        return next;
    }

    if (pp->kind & 4) { /* tornado */
        HSD_Generator *gen = pp->gen;
        f32 s1 = sin(pp->grav);
        f32 s2 = sin(pp->fric);
        f32 c1 = cos(pp->grav);
        f32 c2 = cos(pp->fric);
        f32 radius;
        f32 x, y, z;

        pp->vel.z += gen->velZ;
        radius = absf(gen->radius);
        radius += pp->vel.z * tanf(absf(gen->angle));
        radius *= pp->vel.y;
        pp->vel.x += gen->grav;
        x = radius * cos(pp->vel.x);
        y = radius * sin(pp->vel.x);
        z = pp->vel.z;
        pp->pos.x = gen->pos.x + (x * c2 + z * s2);
        pp->pos.y = gen->pos.y + (c2 * (z * s1) + (s2 * (-x * s1) + y * c1));
        pp->pos.z = gen->pos.z + (c2 * (z * c1) + (s2 * (-x * c1) - y * s1));
    } else {
        if (pp->kind & 1) {
            pp->vel.y -= pp->grav;
        }
        if (pp->kind & 2) {
            pp->vel.x *= pp->fric;
            pp->vel.y *= pp->fric;
            pp->vel.z *= pp->fric;
        }
        pp->pos.x += pp->vel.x;
        pp->pos.y += pp->vel.y;
        pp->pos.z += pp->vel.z;
    }

    if (pp->kind & 0x8000) {
        s32 no = (pp->kind & 0x7000) >> 12;
        if (psPointJObjs[no] == NULL) {
            HSD_JObj *jobj = HSD_JObjAlloc();
            if (jobj != NULL) {
                psSetPointJObj(no + 1, jobj);
                HSD_JObjUnref(jobj);
            }
        }
        if (psPointJObjs[no] != NULL) {
            HSD_JObjSetupMatrix(psPointJObjs[no]);
            HSD_JObjAddTranslationX(psPointJObjs[no], pp->pos.x - psPointJObjs[no]->mtx[0][3]);
            HSD_JObjAddTranslationY(psPointJObjs[no], pp->pos.y - psPointJObjs[no]->mtx[1][3]);
            HSD_JObjAddTranslationZ(psPointJObjs[no], pp->pos.z - psPointJObjs[no]->mtx[2][3]);
        }
    }

    if (pp->callback != NULL && pp->callback(pp) == -1) {
        goto remove;
    }
    return pp->next;
}

HSD_Particle *psInterpretParticle(HSD_Particle *pp, HSD_Particle *prev);

void psRunParticles(u32 arg0) {
    HSD_Particle *next;
    HSD_Particle *cur;
    HSD_Particle *prev;
    s32 i;
    s32 pad[4];
    for (i = 0; i < 16; i++, arg0 >>= 1) {
        if (!(arg0 & 0x10000)) {
            prev = NULL;
            cur = (HSD_Particle *)psGetParticleList(i);
            while (cur != NULL) {
                HSD_Particle *r;
                next = cur->next;
                r = psInterpretParticle(cur, prev);
                if (next != NULL) {
                    if (cur->next == next) {
                        prev = cur;
                    } else if (r != next) {
                        prev = r;
                        while (prev->next != next) {
                            if (prev == NULL) {
                                __assert(lbl_801A838C, 0x5A4, &lbl_801FF420);
                            }
                            prev = prev->next;
                        }
                    }
                }
                cur = next;
            }
        }
    }
}
