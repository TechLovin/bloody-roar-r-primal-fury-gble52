/* 0x8002A980-0x8002BAB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct F2B2E4V3 { f32 x, y, z; } F2B2E4V3;
typedef struct F2B2E4Tbl {
    F2B2E4V3 a;
    F2B2E4V3 b;
    F2B2E4V3 c;
} F2B2E4Tbl;
typedef struct F2B2E4Fx {
    u32 flags;
    char pad04[0x18];
    F2B2E4V3 p0;
    f32 f28;
    char pad2C[0x3C];
    F2B2E4V3 p1;
    f32 f74;
    char pad78[0x3C];
    F2B2E4V3 p2;
    f32 fc0;
    char padC4[0x42];
    s16 s106;
    s16 s108;
    char pad10A[0xA];
    s32 f114;
} F2B2E4Fx;
typedef struct F2B2E4Obj {
    char pad0[0x18];
    s32 cls;
    char pad1C[0xEC];
    s32 f108;
    s32 f10C;
} F2B2E4Obj;
void fn_8002B078();
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 txgLoad(s32, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void HSD_LObjSetPosition(void *, s32 *);
s32 lightCreatePoint(s32 arg0, s32 arg1);
s32 txgLoad(s32 arg0, s32 arg1);
extern void chrTrailColored();
extern void chrTrailClaw();
extern void chrTrailBolt();
extern void chrTrailPlain();
extern void chrTrailParticle();
extern void chrTrailGlow();
extern void chrJointEffect();
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void vecFromLatLong(f32 *out, s32 x, s32 y);

static inline void setVector(f32 *dst, f32 *x, f32 *y, f32 *z) {
    dst[0] = *x;
    dst[1] = *y;
    dst[2] = *z;
}

void hitEffectGuard(void *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern s32 lightCreatePoint();
    extern void *fightLightSet();
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern void HSD_LObjSetPosition();
    s32 r30;
    s32 r29;
    s32 zero;
    u8 *t;
    f32 one;
    f32 two;
    if (!(*(u32 *)(*(u8 **)((u8 *)arg0 + 0x38) + 0x128) & 0x40)) {
        *(f32 *)(lbl_801A8D78 + 0xF60) = arg1[0];
        *(f32 *)(lbl_801A8D78 + 0xF64) = arg1[1];
        *(f32 *)(lbl_801A8D78 + 0xF68) = arg1[2];
        vecFromLatLong((f32 *)(lbl_801A8D78 + 0xF70), arg3 - 0x4000, arg2 + 0x4000);
        *(f32 *)(lbl_801A8D78 + 0x460) = -60.0f;
        zero = 0;
        *(s32 *)(lbl_801A8D78 + 0x860) = zero;
        *(s32 *)(lbl_801A8D78 + 0x54) = zero;
        *(s32 *)(lbl_801A8D78 + 0x58) = 2;
        taskSendList(0x10, 0x800, 1);
        r30 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
        r29 = lightCreatePoint(0, 0);
        HSD_LObjSetPosition(r29, arg1);
        HSD_LObjSetDistAttn(r29, 3, 20.0f, 0.1f);
        t = fightLightSet(r30, r29, 0, 0);
        *(s32 *)(t + 0) = 1;
        *(s16 *)(t + 6) = zero;
        *(f32 *)(t + 8) = 1.0f;
        *(f32 *)(t + 0xC) = -0.05f;
        *(f32 *)(t + 0x1C) = one = 0.8f;
        *(f32 *)(t + 0x20) = 0.2f;
        *(f32 *)(t + 0x24) = one;
        *(f32 *)(t + 0x28) = 0.0f;
        *(f32 *)(t + 0x2C) = 0.0f;
        *(f32 *)(t + 0x30) = 0.0f;
    }
}

void hitEffectCreate(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 lightCreatePoint();
    extern void HSD_LObjSetPosition();
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern void *fightLightSet();
    extern void vecFromLatLong(f32 *out, s32 x, s32 y);
    extern u8 *psStartGenerator(s32, s32, s32);
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *scale;
    f32 *dirY;
    f32 *dirZ;
    f32 v;
    s32 st;
    u8 *t;
    s32 gobj;
    s32 lobj;
    if (!(*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x128) & 0x40)) {
        setVector((f32 *)(lbl_801A8D78 + 0xF60), arg1, y = &arg1[1], z = &arg1[2]);
        dir = (f32 *)(lbl_801A8D78 + 0xF70);
        vecFromLatLong(dir, arg3 - 0x4000, arg2 + 0x4000);
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x12C) & 0x20000) {
            *(f32 *)(lbl_801A8D78 + 0x460) = -56.0f;
            v = 1.2f * (f32)arg4;
            v = v < 20.0f ? 20.0f : (v > 34.0f ? 34.0f : v);
            *(s32 *)(lbl_801A8D78 + 0x60) = (s32)v;
            *(s32 *)(lbl_801A8D78 + 0x860) = 0;
            *(s32 *)(lbl_801A8D78 + 0x54) = 0;
            *(s32 *)(lbl_801A8D78 + 0x58) = 5;
            taskSendList(0x10, 0x800, 1);
        } else {
            *(f32 *)(lbl_801A8D78 + 0x460) = -(1.5f * (f32)arg4 + 10.0f);
            *(s32 *)(lbl_801A8D78 + 0x60) = arg4;
            *(s32 *)(lbl_801A8D78 + 0x860) = 0;
            *(s32 *)(lbl_801A8D78 + 0x54) = 0;
            *(s32 *)(lbl_801A8D78 + 0x58) = 0;
            taskSendList(0x10, 0x800, 1);
        }
        if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10) {
            st = *(s32 *)(*(u8 **)(arg0 + 0x38) + 0x7F4);
            if (lbl_801AA12C[0x1E] != 0 && (st == 0xC || st == 2 || st == 4)) {
                t = psStartGenerator(0, 0, 2);
                if (t != 0) {
                    scale = (f32 *)(lbl_801A8D78 + 0x460);
                    dirY = &dir[1];
                    dirZ = &dir[2];
                    *(f32 *)(t + 8) = *scale / 2.0f;
                    *(f32 *)(t + 8) *= 1.8f;
                    *(f32 *)(t + 0x24) = arg1[0];
                    *(f32 *)(t + 0x28) = *y;
                    *(f32 *)(t + 0x2C) = *z;
                    *(f32 *)(t + 0x30) = *dir;
                    *(f32 *)(t + 0x34) = *dirY;
                    *(f32 *)(t + 0x38) = *dirZ;
                    t = psStartGenerator(0, 0, 3);
                    *(f32 *)(t + 8) = *scale;
                    *(f32 *)(t + 8) *= 1.2f;
                    *(f32 *)(t + 0x24) = arg1[0];
                    *(f32 *)(t + 0x28) = *y;
                    *(f32 *)(t + 0x2C) = *z;
                    *(f32 *)(t + 0x30) = *dir;
                    *(f32 *)(t + 0x34) = *dirY;
                    *(f32 *)(t + 0x38) = *dirZ;
                }
            } else {
                t = psStartGenerator(0, 5, 0);
                if (t != 0) {
                    *(f32 *)(t + 8) = *(f32 *)(lbl_801A8D78 + 0x460);
                    *(f32 *)(t + 0x24) = arg1[0];
                    *(f32 *)(t + 0x28) = *y;
                    *(f32 *)(t + 0x2C) = *z;
                    *(f32 *)(t + 0x30) = dir[0];
                    *(f32 *)(t + 0x34) = dir[1];
                    *(f32 *)(t + 0x38) = dir[2];
                }
            }
        }
        gobj = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
        lobj = lightCreatePoint(0, 0);
        HSD_LObjSetPosition(lobj, arg1);
        HSD_LObjSetDistAttn(lobj, 3, 20.0f, 0.1f);
        t = fightLightSet(gobj, lobj, 0, 0);
        *(s32 *)t = 1;
        *(s16 *)(t + 6) = 0;
        *(f32 *)(t + 8) = 1.0f;
        *(f32 *)(t + 0xC) = -0.05f;
        *(f32 *)(t + 0x1C) = 1.0f;
        *(f32 *)(t + 0x20) = 0.4f;
        *(f32 *)(t + 0x24) = 0.2f;
        *(f32 *)(t + 0x28) = 0.0f;
        *(f32 *)(t + 0x2C) = 0.0f;
        *(f32 *)(t + 0x30) = 0.0f;
    }
}

void hitEffectSpark(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern void taskSendList();
    extern s32 lightCreatePoint();
    extern void *fightLightSet();
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern void HSD_LObjSetPosition();
    extern void vecFromLatLong(f32 *out, s32 x, s32 y);
    extern u8 *psStartGenerator(s32, s32, s32);
    f32 *y;
    f32 *z;
    f32 *dir;
    f32 *pos = arg1;
    u8 *self = arg0;
    u8 *t;
    s32 gobj;
    s32 lobj;
    if (!(*(u32 *)(*(u8 **)(self + 0x38) + 0x128) & 0x40)) {
        setVector((f32 *)(lbl_801A8D78 + 0xF60), pos, y = &pos[1], z = &pos[2]);
        dir = (f32 *)(lbl_801A8D78 + 0xF70);
        vecFromLatLong(dir, arg3 + 0x4000, arg2 + 0x4000);
        *(s32 *)(lbl_801A8D78 + 0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 1;
        if (*(u32 *)(*(u8 **)(self + 0x38) + 0x12C) & 0x20000) {
            *(s32 *)(lbl_801A8D78 + 0x58) = 6;
        }
        taskSendList(0x10, 0x800, 1);
        if (*(u32 *)(self + 0x120) & 0x80000000) {
            t = psStartGenerator(0, 5, 8);
            if (t != 0) {
                *(f32 *)(t + 0x24) = pos[0];
                *(f32 *)(t + 0x28) = *y;
                *(f32 *)(t + 0x2C) = *z;
                *(f32 *)(t + 0x30) = dir[0];
                *(f32 *)(t + 0x34) = dir[1];
                *(f32 *)(t + 0x38) = dir[2];
                t = *(u8 **)(t + 0x20);
                t[0] = 0xE1;
                t[1] = 1;
            }
        } else {
            gobj = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
            lobj = lightCreatePoint(0, 0);
            HSD_LObjSetPosition(lobj, pos);
            HSD_LObjSetDistAttn(lobj, 3, 20.0f, 0.1f);
            t = fightLightSet(gobj, lobj, 0, 0);
            *(s32 *)t = 1;
            *(s16 *)(t + 6) = 0;
            *(f32 *)(t + 8) = 1.0f;
            *(f32 *)(t + 0xC) = -0.05f;
            *(f32 *)(t + 0x1C) = 0.2f;
            *(f32 *)(t + 0x20) = 0.4f;
            *(f32 *)(t + 0x24) = 1.0f;
            *(f32 *)(t + 0x28) = 0.0f;
            *(f32 *)(t + 0x2C) = 0.0f;
            *(f32 *)(t + 0x30) = 0.0f;
        }
    }
}

void fn_8002AFE0(void) {

}

void chrJointEffect(u8 *arg0, s32 arg1) {
    s32 modelGetMappedJointMtx(void *, void *, s32);
    s32 pad[4];
    switch (arg1) {
    case 3: case 6: case 10: case 14: case 17: case 20:
        *(void **)(lbl_801A8D78 + 0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 3;
        taskSendList(0x10, 0x800, 1);
        break;
    case 4: case 5: case 7: case 8: case 9: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19:
        break;
    }
}

void fn_8002B078(void) {

}

void chrTrailColored(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8017E240[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019C1B0[];
    s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *fxTrailCreate(u8 *, s32, s32, s32, s32);
    u8 *fxTrailBoltCreate(s32, s32, u8 *, s32, s32, s32);
    u8 *r = fxTrailCreate(arg0, modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1), 9, 8, 5);
    if (r != NULL) {
        f32 *f;
        r[0x4C] = 0x8C;
        r[0x4D] = 0x50;
        r[0x4E] = 0xFF;
        r[0x4F] = 0x8C;
        r[0x50] = 0x6E;
        r[0x51] = 0x1E;
        r[0x52] = 0xD7;
        r[0x53] = 0;
        switch (arg1) {
        case 0xE:
        case 0xA:
            f = (f32 *)(lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24 + 0xC);
            *(f32 *)(r + 0x38) = f[0];
            *(f32 *)(r + 0x3C) = f[1];
            *(f32 *)(r + 0x40) = f[2];
            break;
        case 0x14:
        case 0x11:
            f = (f32 *)(lbl_8019C1B0 + *(s32 *)(arg0 + 0x18) * 0x24 + 0xC);
            *(f32 *)(r + 0x38) = f[0];
            *(f32 *)(r + 0x3C) = f[1];
            *(f32 *)(r + 0x40) = f[2];
            break;
        default:
            break;
        }
        *(f32 *)(r + 0x68) = 2.0f;
        *(f32 *)(r + 0x6C) = 0.0f;
        *(s16 *)(r + 0x5C) = (s16)arg2;
        *(s16 *)(r + 0x5E) = (s16)arg3;
        *(s32 *)(r + 0x74) = arg4;
    }
    r = fxTrailBoltCreate(9, txgLoad((s32)lbl_8017E240, 0), arg0, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *g;
        u8 *e;
        u8 **n;
        *(s32 *)(r + 0x18) = 0;
        *(f32 *)(r + 0x1C) = 0.5f;
        *(f32 *)(r + 0x20) = 0.0f;
        *(s16 *)(r + 0x3C) = (s16)arg2;
        *(s16 *)(r + 0x3E) = (s16)arg3;
        *(s32 *)(r + 0x44) = arg4;
        *(f32 *)(r + 0x4C) = 0.84f;
        *(f32 *)(r + 0x50) = 1.8f;
        *(f32 *)(r + 0x54) = 1.2f;
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x14:
        case 0x11:
            p = lbl_8019C1B0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        n = *(u8 ***)(r + 0x10);
        g = (f32 *)p;
        while ((e = *n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
            *(f32 *)(e + 0x14) = g[0];
            *(f32 *)(e + 0x18) = g[1];
            *(f32 *)(e + 0x1C) = g[2];
            g += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void chrTrailClaw(F2B2E4Obj *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 txgLoad(void *, s32);
    extern s32 modelGetMappedJointMtx(s32, s32, s32);
    extern F2B2E4Fx *fxTrailClawCreate(s32, void *, s32, s32, s32, s16);
    extern char lbl_8019B9AC[];
    extern s16 lbl_8019BACC[][2];
    extern F2B2E4Tbl lbl_8019BCA0[];
    extern F2B2E4Tbl lbl_8019BF28[];
    s32 h = txgLoad(lbl_8019B9AC + arg0->cls * 16, 0);
    s32 x = modelGetMappedJointMtx(arg0->f10C, arg0->f108, arg1);
    F2B2E4Fx *r;
    F2B2E4V3 *s;
    f32 k;
    switch (arg1) {
    case 0xE:
    case 0xA:
        r = fxTrailClawCreate(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][0]);
        if (r == 0) return;
        s = &lbl_8019BCA0[arg0->cls].a;
        r->p0.x = s->x; r->p0.y = s->y; r->p0.z = s->z;
        s = &lbl_8019BCA0[arg0->cls].b;
        r->p1.x = s->x; r->p1.y = s->y; r->p1.z = s->z;
        s = &lbl_8019BCA0[arg0->cls].c;
        r->p2.x = s->x; r->p2.y = s->y; r->p2.z = s->z;
        break;
    case 0x2D:
    case 0x33:
        r = fxTrailClawCreate(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][1]);
        if (r == 0) return;
        s = &lbl_8019BF28[arg0->cls].a;
        r->p0.x = s->x; r->p0.y = s->y; r->p0.z = s->z;
        s = &lbl_8019BF28[arg0->cls].b;
        r->p1.x = s->x; r->p1.y = s->y; r->p1.z = s->z;
        s = &lbl_8019BF28[arg0->cls].c;
        r->p2.x = s->x; r->p2.y = s->y; r->p2.z = s->z;
        break;
    default:
        break;
    }
    k = 2.2f;
    r->f28 = k;
    r->f74 = 2.4f;
    r->fc0 = k;
    r->flags |= 0x11;
    r->s106 = arg2;
    r->s108 = arg3;
    r->f114 = arg4;
}

void chrTrailBolt(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8017E240[];
    extern u8 lbl_8019BB14[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *fxTrailBoltCreate(s32, s32, u8 *, s32, s32, s32);
    u8 *r = fxTrailBoltCreate(9, txgLoad((s32)lbl_8017E240, 0), arg0, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s32 *)(r + 0x18) = ((s16 *)lbl_8019BB14)[*(s32 *)(arg0 + 0x18)];
        *(f32 *)(r + 0x1C) = 0.5f;
        *(f32 *)(r + 0x20) = 0.0f;
        *(s16 *)(r + 0x3C) = (s16)arg2;
        *(s16 *)(r + 0x3E) = (s16)arg3;
        *(s32 *)(r + 0x44) = arg4;
        *(f32 *)(r + 0x4C) = 0.64f;
        *(f32 *)(r + 0x50) = 2.0f;
        *(f32 *)(r + 0x54) = 1.2f;
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        n = *(u8 ***)(r + 0x10);
        f = (f32 *)p;
        while ((e = *n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
            *(f32 *)(e + 0x14) = f[0];
            *(f32 *)(e + 0x18) = f[1];
            *(f32 *)(e + 0x1C) = f[2];
            f += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void chrTrailPlain(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B120[];
    extern u8 lbl_8019BCA0[];
    s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *fxTrailCreate(u8 *, s32, s32, s32, s32);
    u8 *r = fxTrailCreate(arg0, modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1), 9, 0xC, 6);
    if (r != NULL) {
        u8 *p = lbl_8019B120 + *(s32 *)(arg0 + 0x18) * 4;
        f32 *f;
        r[0x4C] = p[0];
        r[0x4D] = p[1];
        r[0x4E] = p[2];
        r[0x4F] = p[3];
        p = lbl_8019B120 + *(s32 *)(arg0 + 0x18) * 4;
        r[0x50] = p[0];
        r[0x51] = p[1];
        r[0x52] = p[2];
        r[0x53] = p[3];
        f = (f32 *)(lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24 + 0xC);
        *(f32 *)(r + 0x38) = f[0];
        *(f32 *)(r + 0x3C) = f[1];
        *(f32 *)(r + 0x40) = f[2];
        r[0x53] = 0;
        *(f32 *)(r + 0x68) = 1.8f;
        *(f32 *)(r + 0x6C) = 0.0f;
        *(s16 *)(r + 0x5C) = (s16)arg2;
        *(s16 *)(r + 0x5E) = (s16)arg3;
        *(s32 *)(r + 0x74) = arg4;
    }
}

void chrTrailGlow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B9AC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    s32 modelGetMappedJointMtx(void *, void *, s32);
    u8 *fxTrailGlowCreate(u8 *, s32, s32, s32, s32);
    u8 *r = fxTrailGlowCreate(arg0, txgLoad((s32)(lbl_8019B9AC + *(s32 *)(arg0 + 0x18) * 0x10), 0), 1, 0xC, 5);
    if (r != NULL) {
        s32 id;
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s16 *)(r + 0x30) = (s16)arg2;
        *(s16 *)(r + 0x32) = (s16)arg3;
        *(s32 *)(r + 0x38) = arg4;
        *(f32 *)(r + 0x40) = 1.4f;
        *(f32 *)(r + 0x44) = 0.6f;
        id = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        n = *(u8 ***)(r + 0x10);
        f = (f32 *)p;
        while ((e = *n) != (u8 *)1) {
            *(s32 *)(e + 0x10) = id;
            *(f32 *)(e + 0x14) = f[0];
            *(f32 *)(e + 0x18) = f[1];
            *(f32 *)(e + 0x1C) = f[2];
            f += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void chrTrailParticle(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u8 lbl_8019BB38[];
    extern u8 lbl_8019BBEC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    s32 modelGetMappedJointMtx(s32, s32, s32);
    u8 *fxTrailParticleCreate(u8 *, s32, s32, s32);
    u8 *psStartGenerator(s32, s32, s32);
    s32 psAddGeneratorAppSRT_begin(u8 *, s32);
    s32 pad[2];
    s16 *e;
    u8 *r;
    u8 *p;
    if (*(u32 *)(arg0 + 0x818) & 8) {
        e = (s16 *)(lbl_8019BBEC + *(s32 *)(arg0 + 0x18) * 10);
    } else {
        e = (s16 *)(lbl_8019BB38 + *(s32 *)(arg0 + 0x18) * 10);
    }
    r = fxTrailParticleCreate(arg0, 0, e[1], e[2]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = modelGetMappedJointMtx(*(s32 *)(arg0 + 0x10C), *(s32 *)(arg0 + 0x108), arg1);
        if (e[0] == 0) {
            *(s32 *)r = 0x10008;
        } else {
            *(s32 *)r = 0x20008;
        }
        *(s32 *)(r + 0x48) = 5;
        *(s16 *)(r + 0x56) = arg2;
        *(s16 *)(r + 0x58) = arg3;
        *(f32 *)(r + 0x4C) = 1.4f;
        switch (arg1) {
        case 0xE:
        case 0xA:
            p = lbl_8019BCA0 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        case 0x2D:
        case 0x33:
            p = lbl_8019BF28 + *(s32 *)(arg0 + 0x18) * 0x24;
            break;
        default:
            p = lbl_8019BCA0;
            break;
        }
        *(f32 *)(r + 0x18) = *(f32 *)(p + 0xC);
        *(f32 *)(r + 0x1C) = *(f32 *)(p + 0x10);
        *(f32 *)(r + 0x20) = *(f32 *)(p + 0x14);
        {
            s16 a = e[3];
            if (a != 0) {
                u8 *q = psStartGenerator(0, a, e[4]);
                *(u8 **)(r + 0x5C) = q;
                if (q != NULL) {
                    *(s32 *)(r + 0x60) = psAddGeneratorAppSRT_begin(*(u8 **)(r + 0x5C), 0);
                    *(u32 *)r |= 0x40000;
                }
            }
        }
    }
}
