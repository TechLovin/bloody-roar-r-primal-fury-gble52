/* 0x8007C6D4-0x800813F0. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct ArE { u32 flags; s16 f4; s16 pad6; s16 f8; s16 fA; u8 padC[0xA]; s16 f16; s16 f18; u8 pad1A[6]; s16 f20; u8 pad22[2]; f32 f24, f28, f2C; u32 pad30; } ArE;
typedef struct ArT { u8 pad[0x3C]; f32 *p3C; } ArT;
typedef struct ArO { u32 flags; u8 pad4[0x3C]; s32 count; ArE *ents; u8 pad48[4]; ArT *t4C; } ArO;
extern f32 PSVECDistance(f32 *, f32 *);
typedef struct { char pad[0xA8]; char *obj; char pad2[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
void fn_80006CBC(f32 *out, s32 x, s32 y, f32 scale);
void fn_80027FCC(void *arg0, void *arg1, f32 *arg2);
void fn_80028448(u8 *arg0, s32 arg1, f32 *arg2);
void fn_800288C4(u8 *arg0, void *arg1, u32 *arg2);
void fn_80028DA4(u8 *arg0, void *arg1, u32 *arg2);
extern s32 fn_8003FFA8(s32);
s32 fn_8003FFA8(s32 arg0);
extern void fn_8003FD24(s32, s32);
extern s32 fn_8003FF88(s32);
void fn_8003E358(s32 *arg0, s32 arg1);
void fn_8003E4A0();
s32 fn_8003E648(s32 arg0);
s32 fn_8003F524(void);
void fn_8003FC80(s32 arg0);
void fn_8003FCF4(s32 arg0);
void fn_8003FD04(s32 arg0);
void fn_8003FD14(s32 arg0);
void fn_8003FD24(s32 arg0, s32 arg1);
void fn_8003FE3C(s32 arg0, s32 arg1);
void fn_8003FF2C(s32 arg0);
void fn_8003FF3C(void);
s32 fn_8003FF88(s32 arg0);
s32 fn_8003FFA8(s32 arg0);
extern f32 PSVECDistance(f32 *, f32 *);
void fn_80042844(s32 *p);
void fn_80042910(void);
void fn_80042914(s32 arg0);
void fn_80045430(void *arg0, s32 arg1);
void fn_80045464(s32 *p, s32 arg1);
void fn_80045AB4(char *p, char *q);
extern s32 fn_80046868();
void fn_80045BDC(u8 *arg0);
void fn_80045ED8(void *out, char *a, s32 ia, s32 ib, s32 flag);
s32 fn_80046868();
void fn_80046AE8(s32 *p);
void fn_80046BA8(u32 *p);
void fn_80046D0C(u8 *obj, s32 mode);
void fn_8004775C(ArO *o, s32 a, s32 mode);
void fn_80047BEC(u8 *o, s32 arg1);
void fn_80047FB8(s32 *p, s32 arg1);
void fn_80048058(void);
s32 fn_8004805C(Fn48764Ctx *arg0, s32 arg1);
s32 fn_80048168(Fn48764Ctx *arg0, s32 arg1);
s32 fn_80048284(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 fn_800484EC(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 fn_80048764(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_80048BA8(void *arg0);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
u32 *fn_8007C6D4(void *a, void *b, u32 *c) {
    return c;
}

u32 *fn_8007D468(void *a0, char *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fn_80042844();
    extern void fn_80042910();
    extern void fn_80042914();
    extern void fn_80045430();
    extern void fn_80045464();
    extern void fn_80045AB4();
    extern void fn_80045BDC();
    extern void fn_80006CBC(f32 *, s32, s32, f32);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void fn_80045ED8(void *, s32, s32, s32, s32);
    extern void fn_80027FCC(void *, void *, u32 *);
    extern void fn_80028448(void *, void *, u32 *);
    extern void fn_800288C4(void *, void *, u32 *);
    extern void fn_80028DA4(void *, void *, u32 *);
    extern s32 fn_80046868();
    extern f32 lbl_80200C80;
    extern f64 lbl_80200C48;
    s32 *a;
    s32 *b;
    f32 v1[4];
    f32 v2[5];
    f32 pad[3];
    f32 *w1 = v1;
    f32 *w2 = v2;
    s32 r;
    char *e;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80042844(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80042910(*a);
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80045430(*a, *b);
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80042914(*a, *b);
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80045464(*a, *b);
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80045AB4(*a, *b);
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80045BDC(*a, *b);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        e = (char *)*a;
        fn_80006CBC((f32 *)(e + 0x158), (s32)(lbl_80200C80 * *(f32 *)(e + 0x114)), (s32)(lbl_80200C80 * *(f32 *)(e + 0x110)), *(f32 *)(e + 0x118));
        if (*(s32 *)(e + 0x50) & 8) {
            PSMTXMultVec(e + 0x164, e + 0x158, e + 0x158);
        } else {
            *(f32 *)(e + 0x158) = *(f32 *)(e + 0x170) + *(f32 *)(e + 0x158);
            *(f32 *)(e + 0x15c) = *(f32 *)(e + 0x180) + *(f32 *)(e + 0x15c);
            *(f32 *)(e + 0x160) = *(f32 *)(e + 0x190) + *(f32 *)(e + 0x160);
        }
        break;
    case 8:
        p = fn_8006CC18(a0, a1, &a, p);
        e = (char *)*a;
        fn_80006CBC((f32 *)(e + 0x158), (s32)(lbl_80200C80 * *(f32 *)(e + 0x120)), (s32)(lbl_80200C80 * *(f32 *)(e + 0x11c)), *(f32 *)(e + 0x124));
        if (*(s32 *)(e + 0x50) & 0x80) {
            PSMTXMultVec(e + 0x164, e + 0x158, e + 0x158);
        } else {
            *(f32 *)(e + 0x158) = *(f32 *)(e + 0x170) + *(f32 *)(e + 0x158);
            *(f32 *)(e + 0x15c) = *(f32 *)(e + 0x180) + *(f32 *)(e + 0x15c);
            *(f32 *)(e + 0x160) = *(f32 *)(e + 0x190) + *(f32 *)(e + 0x160);
        }
        break;
    case 9:
        e = *(char **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        {
            f32 x = *b;
            f32 y = *(s32 *)e;
            f32 z = *(f32 *)(e + 4);
            w1[0] = x;
            w1[1] = y;
            w1[2] = z;
        }
        *(s32 *)(a1 + 0x5C) += 8;
        break;
    case 10:
        e = *(char **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        {
            f32 x = *b;
            f32 y = *(s32 *)e;
            f32 z = *(f32 *)(e + 4);
            w2[0] = x;
            w2[1] = y;
            w2[2] = z;
        }
        *(s32 *)(a1 + 0x5C) += 8;
        break;
    case 11: {
        u32 *q = fn_8006CDC0(a0, a1, &a, &b, p);
        e = (char *)*a;
        *(s32 *)(e + 0x24) = *b;
        *(s32 *)(e + 0x1C) = (s16)(*q >> 16);
        *(s32 *)(e + 0x20) = (s16)*q;
        if (*(s32 *)(e + 0x50) & 0x100) {
            fn_80045ED8(e + 0x164, *(s32 *)(e + 0x24), *(s32 *)(e + 0x1C), *(s32 *)(e + 0x20), 1);
        } else {
            fn_80045ED8(e + 0x164, *(s32 *)(e + 0x24), *(s32 *)(e + 0x1C), *(s32 *)(e + 0x20), 0);
        }
        p = q + 1;
        break;
    }
    case 12: {
        f32 *d;
        fn_80027FCC(a0, a1, p);
        d = (f32 *)fn_8006CC18(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x110) = -d[0];
        *(f32 *)(e + 0x114) = -d[1];
        *(f32 *)(e + 0x118) = lbl_80200C48 * d[2];
        break;
    }
    case 13: {
        f32 *d;
        fn_80028448(a0, a1, p);
        d = (f32 *)fn_8006CC18(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x11C) = -d[0];
        *(f32 *)(e + 0x120) = -d[1];
        *(f32 *)(e + 0x124) = lbl_80200C48 * d[2];
        break;
    }
    case 14: {
        u32 *q;
        fn_800288C4(a0, a1, p);
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 2;
        e = (char *)*a;
        *(s32 *)(e + 0x5C) = (s16)(q[0] >> 16);
        *(s32 *)(e + 0x64) = (s16)q[0];
        *(s32 *)(e + 0x6C) = (s16)(q[1] >> 16);
        *(s32 *)(e + 0x74) = (s16)q[1];
        break;
    }
    case 15: {
        u32 *q;
        fn_80028DA4(a0, a1, p);
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 2;
        e = (char *)*a;
        *(s32 *)(e + 0x60) = (s16)(q[0] >> 16);
        *(s32 *)(e + 0x68) = (s16)q[0];
        *(s32 *)(e + 0x70) = (s16)(q[1] >> 16);
        *(s32 *)(e + 0x78) = (s16)q[1];
        break;
    }
    case 16: {
        u32 *q = fn_8006CC18(a0, a1, &a, p);
        e = (char *)*a;
        if (*(u32 *)(e + 0x50) & *q) {
            p = 0;
        } else {
            p = q + 1;
        }
        break;
    }
    case 17: {
        f32 *d;
        fn_80027FCC(a0, a1, p);
        d = (f32 *)fn_8006CC18(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x128) = -d[0];
        *(f32 *)(e + 0x12C) = -d[1];
        *(f32 *)(e + 0x130) = lbl_80200C48 * d[2];
        break;
    }
    case 18: {
        f32 *d;
        fn_80028448(a0, a1, p);
        d = (f32 *)fn_8006CC18(a0, a1, &a, p);
        p = (u32 *)(d + 3);
        e = (char *)*a;
        *(f32 *)(e + 0x134) = -d[0];
        *(f32 *)(e + 0x138) = -d[1];
        *(f32 *)(e + 0x13C) = lbl_80200C48 * d[2];
        break;
    }
    case 19:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80046868(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_8007DBE8(void *a0, u8 *a1, u32 *p) {
    typedef struct E7D_El { u8 p0[0xA8]; f32 *x; u8 p1[8]; } E7D_El;
    typedef struct E7D_Ob { u8 p0[0x38]; E7D_El *e; } E7D_Ob;
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_80046AE8(s32, s32);
    extern void fn_80046BA8(s32);
    extern void fn_80047BEC(s32, s32);
    extern void fn_80048BA8(s32, s32);
    extern void fn_80048058(s32, s32);
    extern void fn_8004775C(s32, s32, s32);
    extern void fn_80046D0C(s32, s32);
    extern s32 fn_80047FB8(s32, s32);
    extern s32 fn_8004805C(s32, s32);
    extern s32 fn_80048168(s32, s32);
    extern s32 fn_80048284(s32, s32, s32);
    extern s32 fn_800484EC(s32, s32, s32);
    extern s32 fn_80048764(s32, s32, s32, s32);
    s32 *a;
    s32 *b;
    f32 pad3;
    f32 v[3];
    f32 w[3];
    f32 pad[8];
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80046AE8(*a, *b);
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80046BA8(*a);
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80047BEC(*a, *b);
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80048BA8(*a, *b);
        break;
    case 4: {
        u32 n = (u8)(*p >> 8);
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80048058(*a, n);
        break;
    }
    case 5: {
        s32 *q;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        fn_8004775C(*a, *b, *q);
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    }
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80046D0C(*a, *b);
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80047FB8(*a, *b);
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8004805C(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80048168(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80048284(*a, *b, (s16)(*p >> 16));
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800484EC(*a, *b, (s16)(*p >> 16));
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 13:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80048764(*a, *b, (s16)(*p >> 16), (s16)*p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 14: {
        f32 best;
        f32 d;
        u8 *n;
        u8 *bestObj;
        u8 *c;
        E7D_Ob *o;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        n = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30);
        o = (E7D_Ob *)*a;
        w[0] = o->e[*b].x[0x50 / 4];
        w[1] = o->e[*b].x[0x60 / 4];
        w[2] = o->e[*b].x[0x70 / 4];
        best = 1000.0f;
        bestObj = 0;
        c = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
        if (c != 0) {
            d = PSVECDistance(w, (f32 *)(c + 0x17C));
            if (best > d) {
                best = d;
                bestObj = c;
            }
        }
        c = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
        if (c != 0) {
            d = PSVECDistance(w, (f32 *)(c + 0x17C));
            if (best > d) {
                best = d;
                bestObj = c;
            }
        }
        if (n != 0) {
            v[0] = *(f32 *)(n + 0xB0);
            v[1] = 0.0f;
            v[2] = *(f32 *)(n + 0xB8);
            d = PSVECDistance(w, v);
            d += 30.0;
            if (best > d) {
                best = d;
                bestObj = 0;
            }
        }
        *(f32 *)(a1 + 0x4C) = best;
        *(u8 **)(a1 + 0x54) = bestObj;
        break;
    }
    }
    return p;
}

u32 *fn_8007E084(void *a, void *b, u32 *c) { return c; }

extern s32 fn_8003F524();
u32 *fn_800811F4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8003E358((s32 *)*a, *b);
        break;
    case 1:
        p += 1;
        fn_8003E4A0(0);
        break;
    case 2:
        p += 1;
        fn_8003FC80(0);
        break;
    case 3:
        p += 1;
        fn_8003FCF4(0);
        break;
    case 4:
        p += 1;
        fn_8003FD04(0);
        break;
    case 5:
        p += 1;
        fn_8003FD14(0);
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8003FD24(*a, 0);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8003FE3C(*a, 0);
        break;
    case 8:
        p += 1;
        fn_8003FF2C(0);
        break;
    case 9:
        {
            extern void fn_8003FF3C();
            p += 1;
            fn_8003FF3C(0);
        }
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003FF88(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003FFA8(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003F524(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 13:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8003E648(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}
