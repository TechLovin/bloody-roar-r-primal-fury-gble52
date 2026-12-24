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
extern s32 fn_8001A3C4(s32, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void HSD_LObjSetPosition(void *, s32 *);
s32 fn_80013858(s32 arg0, s32 arg1);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern void fn_8002B07C();
extern void fn_8002B2E4();
extern void fn_8002B50C();
extern void fn_8002B688();
extern void fn_8002B90C();
extern void fn_8002B7C0();
extern void fn_8002AFE4();
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_800C5320(f32 *out, s32 x, s32 y);
void fn_8002A980(void *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern f32 lbl_80200448;
    extern f32 lbl_8020044C;
    extern f32 lbl_80200450;
    extern f32 lbl_80200454;
    extern f32 lbl_80200458;
    extern f32 lbl_8020045C;
    extern f32 lbl_80200460;
    extern f32 lbl_80200464;
    extern s32 fn_80013858();
    extern void *fn_8004A618();
    extern void HSD_LObjSetDistAttn();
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
        fn_800C5320((f32 *)(lbl_801A8D78 + 0xF70), arg3 - 0x4000, arg2 + 0x4000);
        *(f32 *)(lbl_801A8D78 + 0x460) = lbl_80200448;
        zero = 0;
        *(s32 *)(lbl_801A8D78 + 0x860) = zero;
        *(s32 *)(lbl_801A8D78 + 0x54) = zero;
        *(s32 *)(lbl_801A8D78 + 0x58) = 2;
        fn_80008544(0x10, 0x800, 1);
        r30 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
        r29 = fn_80013858(0, 0);
        HSD_LObjSetPosition(r29, arg1);
        HSD_LObjSetDistAttn(r29, 3, lbl_8020044C, lbl_80200450);
        t = fn_8004A618(r30, r29, 0, 0);
        *(s32 *)(t + 0) = 1;
        *(s16 *)(t + 6) = zero;
        *(f32 *)(t + 8) = lbl_80200454;
        *(f32 *)(t + 0xC) = lbl_80200458;
        one = lbl_8020045C;
        *(f32 *)(t + 0x1C) = one;
        *(f32 *)(t + 0x20) = lbl_80200460;
        *(f32 *)(t + 0x24) = one;
        two = lbl_80200464;
        *(f32 *)(t + 0x28) = two;
        *(f32 *)(t + 0x2C) = two;
        *(f32 *)(t + 0x30) = two;
    }
}

void fn_8002AAB8(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA12C[];
    extern s16 lbl_801AA188[];
    extern s32 fn_80013858(s32, s32);
    extern void HSD_LObjSetPosition(void *);
    extern void HSD_LObjSetDistAttn(s32, s32, f32, f32);
    extern u8 *fn_8004A618(s32, s32, s32, s32);
    extern void fn_800C5320(f32 *, s32, s32);
    extern u8 *fn_8016BC70(s32, s32, s32);
    extern f32 lbl_8020044C, lbl_80200450, lbl_80200454, lbl_80200458, lbl_80200460, lbl_80200464;
    extern f32 lbl_80200468, lbl_8020046C, lbl_80200470, lbl_80200474, lbl_80200478, lbl_8020047C;
    extern f32 lbl_80200480, lbl_80200484;
    f32 *p1, *p2;
    f32 *q, *q1, *q2;
    u8 *o;
    u8 *t;
    s32 st;
    s32 h;
    s32 id;
    f32 v;
    f32 *r;
    u8 *g;
    if (!(*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x128) & 0x40)) {
        g = lbl_801A8D78;
        *(f32 *)(g + 0xF60) = arg1[0];
        q = (f32 *)(g + 0xF70);
        p1 = arg1 + 1;
        *(f32 *)(g + 0xF64) = arg1[1];
        p2 = arg1 + 2;
        *(f32 *)(g + 0xF68) = arg1[2];
        fn_800C5320(q, arg3 - 0x4000, arg2 + 0x4000);
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x12C) & 0x20000) {
            *(f32 *)(g + 0x460) = lbl_80200468;
            v = lbl_8020046C * (f32)arg4;
            v = v < lbl_8020044C ? lbl_8020044C : (v > lbl_80200470 ? lbl_80200470 : v);
            *(s32 *)(lbl_801A8D78 + 0x60) = (s32)v;
            *(s32 *)(lbl_801A8D78 + 0x860) = 0;
            *(s32 *)(lbl_801A8D78 + 0x54) = 0;
            *(s32 *)(lbl_801A8D78 + 0x58) = 5;
            fn_80008544(0x10, 0x800, 1);
        } else {
            *(f32 *)(g + 0x460) = -(lbl_80200478 * (f32)arg4 + lbl_80200474);
            *(s32 *)(g + 0x60) = arg4;
            *(s32 *)(g + 0x860) = 0;
            *(s32 *)(g + 0x54) = 0;
            *(s32 *)(g + 0x58) = 0;
            fn_80008544(0x10, 0x800, 1);
        }
        if (*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10) {
            st = *(s32 *)(*(u8 **)(arg0 + 0x38) + 0x7F4);
            if (lbl_801AA12C[0x1E] != 0 && (st == 0xC || st == 2 || st == 4)) {
                o = fn_8016BC70(0, 0, 2);
                if (o != 0) {
                    r = (f32 *)(lbl_801A8D78 + 0x460);
                    q1 = q + 1;
                    q2 = q + 2;
                    *(f32 *)(o + 8) = *r * lbl_8020047C;
                    *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_80200480;
                    *(f32 *)(o + 0x24) = arg1[0];
                    *(f32 *)(o + 0x28) = *p1;
                    *(f32 *)(o + 0x2C) = *p2;
                    *(f32 *)(o + 0x30) = *q;
                    *(f32 *)(o + 0x34) = *q1;
                    *(f32 *)(o + 0x38) = *q2;
                    o = fn_8016BC70(0, 0, 3);
                    *(f32 *)(o + 8) = *r;
                    *(f32 *)(o + 8) = *(f32 *)(o + 8) * lbl_8020046C;
                    *(f32 *)(o + 0x24) = arg1[0];
                    *(f32 *)(o + 0x28) = *p1;
                    *(f32 *)(o + 0x2C) = *p2;
                    *(f32 *)(o + 0x30) = *q;
                    *(f32 *)(o + 0x34) = *q1;
                    *(f32 *)(o + 0x38) = *q2;
                }
            } else {
                o = fn_8016BC70(0, 5, 0);
                if (o != 0) {
                    *(f32 *)(o + 8) = *(f32 *)(lbl_801A8D78 + 0x460);
                    *(f32 *)(o + 0x24) = arg1[0];
                    *(f32 *)(o + 0x28) = *p1;
                    *(f32 *)(o + 0x2C) = *p2;
                    *(f32 *)(o + 0x30) = q[0];
                    *(f32 *)(o + 0x34) = q[1];
                    *(f32 *)(o + 0x38) = q[2];
                }
            }
        }
        id = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
        h = fn_80013858(0, 0);
        HSD_LObjSetPosition(arg1);
        HSD_LObjSetDistAttn(h, 3, lbl_8020044C, lbl_80200450);
        t = fn_8004A618(id, h, 0, 0);
        *(s32 *)t = 1;
        *(s16 *)(t + 6) = 0;
        *(f32 *)(t + 8) = lbl_80200454;
        *(f32 *)(t + 0xC) = lbl_80200458;
        *(f32 *)(t + 0x1C) = lbl_80200454;
        *(f32 *)(t + 0x20) = lbl_80200484;
        *(f32 *)(t + 0x24) = lbl_80200460;
        *(f32 *)(t + 0x28) = lbl_80200464;
        *(f32 *)(t + 0x2C) = lbl_80200464;
        *(f32 *)(t + 0x30) = lbl_80200464;
    }
}

void fn_8002AE2C(u8 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    extern f32 lbl_8020044C;
    extern f32 lbl_80200450;
    extern f32 lbl_80200454;
    extern f32 lbl_80200458;
    extern f32 lbl_80200460;
    extern f32 lbl_80200464;
    extern f32 lbl_80200484;
    extern void fn_80008544();
    extern s32 fn_80013858();
    extern void *fn_8004A618();
    extern void HSD_LObjSetDistAttn();
    extern void HSD_LObjSetPosition();
    extern void fn_800C5320(f32 *out, s32 x, s32 y);
    extern u8 *fn_8016BC70(s32, s32, s32);
    s32 r26;
    f32 *t2;
    f32 *p;
    f32 *a1;
    f32 *a2;
    u8 *t;
    s32 r27;
    if (!(*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x128) & 0x40)) {
        a1 = arg1 + 1;
        a2 = arg1 + 2;
        *(f32 *)(lbl_801A8D78 + 0xF60) = arg1[0];
        *(f32 *)(lbl_801A8D78 + 0xF64) = *a1;
        *(f32 *)(lbl_801A8D78 + 0xF68) = *a2;
        p = (f32 *)(lbl_801A8D78 + 0xF70);
        fn_800C5320(p, arg3 + 0x4000, arg2 + 0x4000);
        *(s32 *)(lbl_801A8D78 + (short)0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 1;
        if (*(u32 *)(*(u8 **)(arg0 + 0x38) + 0x12C) & 0x20000) {
            *(s32 *)(lbl_801A8D78 + 0x58) = 6;
        }
        fn_80008544(0x10, 0x800, 1);
        if (*(u32 *)(arg0 + 0x120) & 0x80000000) {
            t = fn_8016BC70(0, 5, 8);
            if (t != 0) {
                *(f32 *)(t + 0x24) = arg1[0];
                *(f32 *)(t + 0x28) = *a1;
                *(f32 *)(t + 0x2C) = *a2;
                *(f32 *)(t + 0x30) = p[0];
                *(f32 *)(t + 0x34) = p[1];
                *(f32 *)(t + 0x38) = p[2];
                t = *(u8 **)(t + 0x20);
                t[0] = 0xE1;
                t[1] = 1;
            }
        } else {
            r26 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x664);
            r27 = fn_80013858(0, 0);
            HSD_LObjSetPosition(r27, arg1);
            HSD_LObjSetDistAttn(r27, 3, lbl_8020044C, lbl_80200450);
            t2 = fn_8004A618(r26, r27, 0, 0);
            *(s32 *)t2 = 1;
            *(s16 *)((u8 *)t2 + 6) = 0;
            t2[2] = lbl_80200454;
            t2[3] = lbl_80200458;
            t2[7] = lbl_80200460;
            t2[8] = lbl_80200484;
            t2[9] = lbl_80200454;
            t2[10] = lbl_80200464;
            t2[11] = lbl_80200464;
            t2[12] = lbl_80200464;
        }
    }
}

void fn_8002AFE0(void) {

}

void fn_8002AFE4(u8 *arg0, s32 arg1) {
    s32 fn_800C5B7C(void *, void *, s32);
    s32 pad[4];
    switch (arg1) {
    case 3: case 6: case 10: case 14: case 17: case 20:
        *(void **)(lbl_801A8D78 + 0x860) = 0;
        *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *(s32 *)(lbl_801A8D78 + 0x58) = 3;
        fn_80008544(0x10, 0x800, 1);
        break;
    case 4: case 5: case 7: case 8: case 9: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19:
        break;
    }
}

void fn_8002B078(void) {

}

void fn_8002B07C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8017E240[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019C1B0[];
    extern f32 lbl_80200464;
    extern f32 lbl_8020046C;
    extern f32 lbl_8020047C;
    extern f32 lbl_80200480;
    extern f32 lbl_80200490;
    extern f32 lbl_80200494;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DB7BC(u8 *, s32, s32, s32, s32);
    u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);
    u8 *r = fn_800DB7BC(arg0, fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1), 9, 8, 5);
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
        *(f32 *)(r + 0x68) = lbl_80200490;
        *(f32 *)(r + 0x6C) = lbl_80200464;
        *(s16 *)(r + 0x5C) = (s16)arg2;
        *(s16 *)(r + 0x5E) = (s16)arg3;
        *(s32 *)(r + 0x74) = arg4;
    }
    r = fn_800E0F10(9, fn_8001A3C4((s32)lbl_8017E240, 0), arg0, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *g;
        u8 *e;
        u8 **n;
        *(s32 *)(r + 0x18) = 0;
        *(f32 *)(r + 0x1C) = lbl_8020047C;
        *(f32 *)(r + 0x20) = lbl_80200464;
        *(s16 *)(r + 0x3C) = (s16)arg2;
        *(s16 *)(r + 0x3E) = (s16)arg3;
        *(s32 *)(r + 0x44) = arg4;
        *(f32 *)(r + 0x4C) = lbl_80200494;
        *(f32 *)(r + 0x50) = lbl_80200480;
        *(f32 *)(r + 0x54) = lbl_8020046C;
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
            *(s32 *)(e + 0x10) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
            *(f32 *)(e + 0x14) = g[0];
            *(f32 *)(e + 0x18) = g[1];
            *(f32 *)(e + 0x1C) = g[2];
            g += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void fn_8002B2E4(F2B2E4Obj *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 fn_8001A3C4(void *, s32);
    extern s32 fn_800C5B7C(s32, s32, s32);
    extern F2B2E4Fx *fn_800DE850(s32, void *, s32, s32, s32, s16);
    extern char lbl_8019B9AC[];
    extern s16 lbl_8019BACC[][2];
    extern F2B2E4Tbl lbl_8019BCA0[];
    extern F2B2E4Tbl lbl_8019BF28[];
    extern f32 lbl_80200498;
    extern f32 lbl_8020049C;
    s32 h = fn_8001A3C4(lbl_8019B9AC + arg0->cls * 16, 0);
    s32 x = fn_800C5B7C(arg0->f10C, arg0->f108, arg1);
    F2B2E4Fx *r;
    F2B2E4V3 *s;
    f32 k;
    switch (arg1) {
    case 0xE:
    case 0xA:
        r = fn_800DE850(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][0]);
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
        r = fn_800DE850(h, arg0, x, 3, 8, lbl_8019BACC[arg0->cls][1]);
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
    k = lbl_80200498;
    r->f28 = k;
    r->f74 = lbl_8020049C;
    r->fc0 = k;
    r->flags |= 0x11;
    r->s106 = arg2;
    r->s108 = arg3;
    r->f114 = arg4;
}

void fn_8002B50C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8017E240[];
    extern u8 lbl_8019BB14[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_80200464;
    extern f32 lbl_8020046C;
    extern f32 lbl_8020047C;
    extern f32 lbl_80200490;
    extern f32 lbl_802004A0;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800E0F10(s32, s32, u8 *, s32, s32, s32);
    u8 *r = fn_800E0F10(9, fn_8001A3C4((s32)lbl_8017E240, 0), arg0, 3, 0x10, 2);
    if (r != NULL) {
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s32 *)(r + 0x18) = ((s16 *)lbl_8019BB14)[*(s32 *)(arg0 + 0x18)];
        *(f32 *)(r + 0x1C) = lbl_8020047C;
        *(f32 *)(r + 0x20) = lbl_80200464;
        *(s16 *)(r + 0x3C) = (s16)arg2;
        *(s16 *)(r + 0x3E) = (s16)arg3;
        *(s32 *)(r + 0x44) = arg4;
        *(f32 *)(r + 0x4C) = lbl_802004A0;
        *(f32 *)(r + 0x50) = lbl_80200490;
        *(f32 *)(r + 0x54) = lbl_8020046C;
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
            *(s32 *)(e + 0x10) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
            *(f32 *)(e + 0x14) = f[0];
            *(f32 *)(e + 0x18) = f[1];
            *(f32 *)(e + 0x1C) = f[2];
            f += 3;
            n = *(u8 ***)((u8 *)n + 8);
        }
    }
}

void fn_8002B688(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B120[];
    extern u8 lbl_8019BCA0[];
    extern f32 lbl_80200464;
    extern f32 lbl_80200480;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DB7BC(u8 *, s32, s32, s32, s32);
    u8 *r = fn_800DB7BC(arg0, fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1), 9, 0xC, 6);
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
        *(f32 *)(r + 0x68) = lbl_80200480;
        *(f32 *)(r + 0x6C) = lbl_80200464;
        *(s16 *)(r + 0x5C) = (s16)arg2;
        *(s16 *)(r + 0x5E) = (s16)arg3;
        *(s32 *)(r + 0x74) = arg4;
    }
}

void fn_8002B7C0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 lbl_8019B9AC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_802004A4;
    extern f32 lbl_802004A8;
    s32 fn_800C5B7C(void *, void *, s32);
    u8 *fn_800DFEB0(u8 *, s32, s32, s32, s32);
    u8 *r = fn_800DFEB0(arg0, fn_8001A3C4((s32)(lbl_8019B9AC + *(s32 *)(arg0 + 0x18) * 0x10), 0), 1, 0xC, 5);
    if (r != NULL) {
        s32 id;
        u8 *p;
        f32 *f;
        u8 *e;
        u8 **n;
        *(s16 *)(r + 0x30) = (s16)arg2;
        *(s16 *)(r + 0x32) = (s16)arg3;
        *(s32 *)(r + 0x38) = arg4;
        *(f32 *)(r + 0x40) = lbl_802004A4;
        *(f32 *)(r + 0x44) = lbl_802004A8;
        id = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), arg1);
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

void fn_8002B90C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u8 lbl_8019BB38[];
    extern u8 lbl_8019BBEC[];
    extern u8 lbl_8019BCA0[];
    extern u8 lbl_8019BF28[];
    extern f32 lbl_802004A4;
    s32 fn_800C5B7C(s32, s32, s32);
    u8 *fn_800E2374(u8 *, s32, s32, s32);
    u8 *fn_8016BC70(s32, s32, s32);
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
    r = fn_800E2374(arg0, 0, e[1], e[2]);
    if (r != NULL) {
        *(s32 *)(r + 0x14) = fn_800C5B7C(*(s32 *)(arg0 + 0x10C), *(s32 *)(arg0 + 0x108), arg1);
        if (e[0] == 0) {
            *(s32 *)r = 0x10008;
        } else {
            *(s32 *)r = 0x20008;
        }
        *(s32 *)(r + 0x48) = 5;
        *(s16 *)(r + 0x56) = arg2;
        *(s16 *)(r + 0x58) = arg3;
        *(f32 *)(r + 0x4C) = lbl_802004A4;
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
                u8 *q = fn_8016BC70(0, a, e[4]);
                *(u8 **)(r + 0x5C) = q;
                if (q != NULL) {
                    *(s32 *)(r + 0x60) = psAddGeneratorAppSRT_begin(*(u8 **)(r + 0x5C), 0);
                    *(u32 *)r |= 0x40000;
                }
            }
        }
    }
}
