/* 0x80076B40-0x80077A1C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#define F8 ((w >> 8) & 0xFF)

typedef struct ScrMat {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[0x6C];
} ScrMat;

typedef struct ScrJoint {
    u8 pad0[0xA8];
    s32 unkA8;
    u8 padAC[8];
} ScrJoint;

typedef struct ScrModel {
    u8 pad0[0x38];
    ScrJoint *joints;
    u8 pad3C[0xC4];
    ScrMat *mats;
} ScrModel;

typedef struct ScrPlayer {
    u8 pad0[4];
    s32 index;
    u8 pad8[0x30];
    struct ScrPlayer *opponent;
    u8 pad3C[0xCC];
    ScrModel *model;
    u32 *unk10C;
    u8 pad110[0x34];
    s16 unk144;
    s16 unk146;
    u8 pad148[0xC];
    f32 unk154;
    u8 pad158[0x44];
    s32 unk19C;
    u8 pad1A0[0xA0];
    s32 unk240;
    s32 unk244;
    u8 pad248[8];
    s32 unk250;
    u8 pad254[8];
    s32 unk25C;
    s32 unk260;
} ScrPlayer;

typedef struct ScrOwner {
    u8 pad0[0x38];
    ScrPlayer *player;
} ScrOwner;

typedef struct ScrVm {
    u8 pad0[0x10];
    ScrOwner *owner;
} ScrVm;

typedef struct ScrThread {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[4];
    s32 result;
} ScrThread;

static inline f32 scrAbs(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
void fn_8001C7F0(u8 *p, s32 mode, s32 a, s32 b);
extern void fn_800B1C18(s16);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
u32 *fn_80076B40(u8 *a0, void *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_800BB9A0(void *);
    extern void fn_800BBA1C(void *);
    extern void fn_800B7428(void *, s32, s32, s32);
    extern void fn_800BB1A8(void *, s32);
    extern void fn_800B764C(void *);
    extern void fn_800BB47C(void *, void *, s32, u32);
    extern void fn_800B7180(s32);
    extern void fn_800B7188(s32);
    extern void fn_800B7198(s32);
    extern void fn_800B71A8(void *, s32, s32);
    extern void fn_800B71C4(void *, s32, s32);
    extern void fn_800B71E0(void *, s32, s32);
    extern void fn_800B71F8(void *, s32, s32);
    extern void fn_800BBAFC(void *);
    extern void fn_800BBAB0(void *);
    extern void fn_800B70B4(void *, s32, s32, s32);
    extern void fn_800B6E70(void *, s32, s32, f32);
    extern void fn_800B6CD4(void *, s32, s32, s32);
    extern void fn_800B6DFC(void *, s32, s32, s32);
    extern void fn_800B6EA8(void *, s32, s32, s32);
    extern void fn_800B6F9C(void *, s32, s32);
    s32 *a;
    s32 *b;
    f32 *bf;
    u32 w = *p;
    u32 f;
    u32 *q;
    u8 *e;
    u8 *t;
    s32 i;
    f32 *fp;
    u32 pad[21];
    switch ((u8)(w >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800BB9A0((void *)*a);
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800BBA1C((void *)*a);
        break;
    case 2:
        w = (u32)fn_8006CC18(a0, a1, &a, p);
        fn_800B7428((void *)*a, *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + ((u32 *)w)[1], ((u32 *)w)[0], 1);
        p = (u32 *)w + 2;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800BB1A8((void *)*a, *b);
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        if ((void *)*a != 0) {
            fn_800B764C((void *)*a);
        }
        break;
    case 8:
        q = p;
        f = F8;
        p = fn_8006CC18(a0, a1, &a, q);
        i = 0;
        if (f & 1) {
            i |= 0x10000;
        }
        if (f & 8) {
            i |= 0x80000;
        }
        fn_800BB47C((void *)*a, (u8 *)*a + 0x104, *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + p[0], i | 0x4000);
        p = p + 1;
        break;
    case 9:
        q = p;
        f = F8;
        p = fn_8006CC18(a0, a1, &a, q);
        i = 0x80000;
        if (f & 1) {
            i |= 0x10000;
        }
        if (f & 8) {
            i |= 0x80000;
        }
        fn_800BB47C((void *)*a, (u8 *)*a + 0x108, *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + p[0], i | 0x4000);
        p = p + 1;
        break;
    case 10:
        w = F8;
        if (w > 2) {
            p = fn_8006CC18(a0, a1, &a, p);
            e = (u8 *)*a;
        }
        switch (w) {
        case 0: fn_800B7180(p[1]); break;
        case 1: fn_800B7188(p[1]); break;
        case 2: fn_800B7198(p[1]); break;
        case 3: fn_800B71A8(e, p[0], p[1]); break;
        case 4: fn_800B71C4(e, p[0], p[1]); break;
        case 5: fn_800B71E0(e, p[0], p[1]); break;
        case 6: fn_800B71F8(e, p[0], p[1]); break;
        }
        p += 2;
        break;
    case 11:
        q = fn_8006CC18(a0, a1, &a, p);
        e = *(u8 **)((u8 *)*a + 0x100) + q[0] * 0x80;
        p = q + 2;
        *(s32 *)(e + 0x10) = *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + q[1];
        *(s16 *)(e + 0x68) = 0;
        *(f32 *)(e + 0x34) = -1.0f;
        *(f32 *)(e + 0x38) = 30.0f;
        *(f32 *)(e + 0x3c) = 1.0f;
        break;
    case 12:
        q = fn_8006CDC0(a0, a1, &a, (s32 **)&bf, p);
        p = q + 1;
        *(f32 *)(*(u8 **)((u8 *)*a + 0x100) + q[0] * 0x80 + 0x38) = *bf;
        break;
    case 13:
        q = fn_8006CDC0(a0, a1, &a, (s32 **)&bf, p);
        p = q + 1;
        *(f32 *)(*(u8 **)((u8 *)*a + 0x100) + q[0] * 0x80 + 0x3c) = *bf;
        break;
    case 14:
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 1;
        e = *(u8 **)((u8 *)*a + 0x100) + q[0] * 0x80;
        *(s16 *)(e + 0x66) = F8;
        *(f32 *)(e + 0x34) = 0.0f;
        break;
    case 18:
        q = fn_8006CC18(a0, a1, &a, p);
        t = *(u8 **)((u8 *)*a + 0x100);
        i = (s16)(q[0] >> 16) * 0x80;
        e = t + i;
        *(s16 *)(e + 0x5a) = 0;
        p = q + 3;
        *(s16 *)(e + 0x5c) = F8;
        *(s16 *)(e + 0x5e) = q[0];
        *(s16 *)(e + 0x60) = q[1] >> 16;
        *(s16 *)(e + 0x62) = q[1];
        *(f32 *)(e + 0x70) = *(f32 *)(q + 2);
        *(u32 *)(t + i) |= 0x400;
        break;
    case 19:
        q = fn_8006CC18(a0, a1, &a, p);
        f = (s16)F8;
        e = *(u8 **)((u8 *)*a + 0x100) + q[0] * 0x80;
        *(s32 *)(e + 0x7c) = *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + q[1];
        *(u32 *)(e + 4) &= 0xF7FFFFFF;
        if (f & 0x10) {
            *(u32 *)(e + 4) |= 0x1080000;
        } else {
            *(u32 *)(e + 4) |= 0x80000;
        }
        fp = *(f32 **)(e + 0x7c);
        i = 0;
        *(f32 *)(e + 0x24) = fp[0];
        *(f32 *)(e + 0x28) = fp[1];
        *(f32 *)(e + 0x2c) = fp[2];
        *(f32 *)(e + 0x30) = fp[3];
        while (*fp >= 0.0f) {
            fp += 4;
            i++;
        }
        *(s16 *)(e + 0x5e) = 0;
        *(s16 *)(e + 0x60) = 0;
        p = q + 2;
        *(s16 *)(e + 0x62) = 0;
        *(s16 *)(e + 0x64) = 0;
        *(s16 *)(e + 0x68) = f & 1;
        *(s16 *)(e + 0x6a) = i;
        break;
    case 20:
        w = F8;
        q = fn_8006CC18(a0, a1, &a, p);
        fn_800B70B4((void *)*a, q[0], *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + q[1], w);
        p = q + 2;
        break;
    case 21:
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 1;
        t = *(u8 **)((u8 *)*a + 0x100);
        *(u32 *)(t + (s16)(q[0] >> 16) * 0x80) |= 0x40;
        *(s16 *)(t + (s16)(q[0] >> 16) * 0x80 + 0x5a) = q[0];
        break;
    case 22:
        p = fn_8006CC18(a0, a1, &a, p);
        if ((u8)(*p >> 8) != 0) {
            fn_800BBAFC((void *)*a);
        } else {
            fn_800BBAB0((void *)*a);
        }
        break;
    case 23:
        q = fn_8006CC18(a0, a1, &a, p);
        p = q + 1;
        t = *(u8 **)((u8 *)*a + 0x100);
        *(u32 *)(t + (s16)(q[0] >> 16) * 0x80) |= 0x10;
        *(s16 *)(t + (s16)(q[0] >> 16) * 0x80 + 0x60) = q[0];
        break;
    case 40:
        w = F8;
        q = fn_8006CC18(a0, a1, &a, p);
        fn_800B6E70((void *)*a, q[0], w, *(f32 *)(q + 1));
        p = q + 2;
        break;
    case 41:
        w = F8;
        q = fn_8006CC18(a0, a1, &a, p);
        fn_800B6CD4((void *)*a, q[0], w, *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + q[1]);
        p = q + 2;
        break;
    case 42:
        w = F8;
        q = fn_8006CC18(a0, a1, &a, p);
        fn_800B6EA8((void *)*a, (s16)(q[0] >> 16), w, (s16)q[0]);
        p = q + 1;
        break;
    case 43:
        w = F8;
        q = fn_8006CC18(a0, a1, &a, p);
        fn_800B6DFC((void *)*a, q[0], w, *(s32 *)(*(u8 **)(a0 + 0x10) + 0x5c) + q[1]);
        p = q + 2;
        break;
    case 128:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800B6F9C((void *)*a, (s16)(*p >> 16), *p & 0xFFFF);
        p++;
        break;
    }
    return p;
}

u32 *fn_800773BC(u8 *arg0, u8 *arg1, u32 *arg2) {
    extern void fn_8001C7F0(void *, s8, s32, s32);
    extern u32 *fn_8006CC18(void *, f32 **, void *);
    extern u32 *fn_8006CDC0(void *, f32 **, s32 **, void *);
    extern f32 fn_800B0ED0(s32, s32 *);
    extern u8 *fn_800B10FC(s32, void *);
    extern void fn_800B1A68(s16, s16);
    extern void fn_800B1ACC(s16);
    extern void fn_800B1AE0(u8, f32, f32);
    extern void fn_800B1B6C(u8, f32, f32, f32);
    extern void fn_800B1C04(u8);
    extern void fn_800B1C18(s16);
    extern void fn_800B1C2C(s16);
    extern void fn_800B1C48(s16);
    extern s32 fn_800B1C64(s16);
    extern u8 fn_800B1C88(void);
    extern void fn_800B1CC0(void);
    extern s32 lbl_801FF5A0[];
    extern u32 *lbl_801FF5A8;
    extern f32 lbl_80200BF0, lbl_80200BF4, lbl_80200C08;
    extern f64 lbl_80200BF8, lbl_80200C00;
    u32 w;
    u8 *a;
    u8 *b;
    u32 *r = arg2;
    s32 pad[2];
    w = arg2[0];
    a = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    b = *(u8 **)(a + 0x38);
    switch ((w >> 16) & 0xFF) {
    case 0x0: r = arg2 + 3; break;
    case 0x1: r = arg2 + 2; break;
    case 0x20:
        if (a != NULL && b != NULL) {
            u8 *p = *(u8 **)(*(u8 **)(a + 0x108) + 0x100);
            u8 *q = *(u8 **)(*(u8 **)(b + 0x108) + 0x38);
            if (p != NULL && q != NULL) {
                u32 v = arg2[1];
                u8 *dst = p + (v >> 16) * 0x80;
                u8 *src = q + (v & 0xFFFF) * 0xB4;
                *(s32 *)(dst + 0x10) = *(s32 *)(src + 0xA8);
            }
        }
        r = arg2 + 2;
        break;
    case 0x40:
        r = arg2 + 1;
        *(s16 *)(b + 0x146) += (u16)w;
        break;
    case 0x80: {
        f32 *sp2C;
        s32 *sp30;
        r = fn_8006CDC0(arg1, &sp2C, &sp30, arg2);
        *sp2C = fn_800B0ED0(*sp30, sp30);
        *(s32 *)(arg1 + 0x54) = (s32)*sp2C;
        break;
    }
    case 0x81:
        if ((u8)w != 0) {
            *(s32 *)(arg1 + 0x54) = (**(u32 **)(b + 0x10C) & 4) ? 1 : 0;
        } else {
            *(s32 *)(arg1 + 0x54) = (**(u32 **)(a + 0x10C) & 4) ? 1 : 0;
        }
        r = arg2 + 1;
        break;
    case 0xA0:
        fn_800B1A68((s16)(arg2[1] >> 16), (s16)arg2[1]);
        r = arg2 + 2;
        break;
    case 0xA1:
        fn_800B1AE0((u8)w, *(f32 *)&arg2[1], *(f32 *)&arg2[2]);
        r = arg2 + 3;
        break;
    case 0xA2:
        fn_800B1B6C((u8)w, *(f32 *)&arg2[1], *(f32 *)&arg2[2], *(f32 *)&arg2[3]);
        r = arg2 + 4;
        break;
    case 0xA3: fn_800B1C04((u8)w); r = arg2 + 1; break;
    case 0xA4: fn_800B1C18((s16)w); r = arg2 + 1; break;
    case 0xA5: fn_800B1C2C((s16)w); r = arg2 + 1; break;
    case 0xA6: fn_800B1C48((s16)w); r = arg2 + 1; break;
    case 0xA7: fn_800B1CC0(); r = arg2 + 1; break;
    case 0xA8: fn_800B1ACC((s16)w); r = arg2 + 1; break;
    case 0xA9: {
        u8 t = fn_800B1C88();
        *(s32 *)(arg1 + 0x4C) = t;
        r = arg2 + 1;
        *(s32 *)(arg1 + 0x54) = t;
        break;
    }
    case 0xAA: fn_800B1C48(~(s16)w); r = arg2 + 1; break;
    case 0xAB:
        *(s32 *)(arg1 + 0x54) = fn_800B1C64((s16)w);
        r = arg2 + 1;
        break;
    case 0xC0:
        if ((u8)w != 0) {
            f32 f = lbl_80200BF0 * (f32) * (s32 *)(b + 0x19C);
            *(s32 *)(arg1 + 0x54) = (__fabs(f) > lbl_80200BF4) ? 1 : 0;
        } else {
            f32 f = lbl_80200BF0 * (f32) * (s32 *)(a + 0x19C);
            *(s32 *)(arg1 + 0x54) = (__fabs(f) > lbl_80200BF4) ? 1 : 0;
        }
        r = arg2 + 1;
        break;
    case 0xC1: {
        u8 *o;
        f32 f31;
        f32 *sp2C;
        f32 d3, d2;
        if (((w >> 8) & 0xFF) != 0) {
            o = *(u8 **)(b + 0x108);
            f31 = *(f32 *)(b + 0x154);
        } else {
            o = *(u8 **)(a + 0x108);
            f31 = *(f32 *)(a + 0x154);
        }
        r = fn_8006CC18(arg1, &sp2C, arg2);
        d3 = *(f32 *)(fn_800B10FC(*(s32 *)(*(u8 **)(o + 0x38) + 0x2C4), 0) + 0x1C) - f31;
        d2 = lbl_80200BF8 * *sp2C;
        if (d3 - d2 > lbl_80200C00) {
            *(s32 *)(arg1 + 0x54) = 1;
        } else if (d2 - d3 > lbl_80200C00) {
            *(s32 *)(arg1 + 0x54) = -1;
        } else {
            *(s32 *)(arg1 + 0x54) = 0;
        }
        break;
    }
    case 0xE0: {
        s8 v = (s8)w;
        u8 *o = (((w >> 8) & 0xFF) != 0) ? b : a;
        if (*(s32 *)(o + 0x244) < *(s32 *)(o + 0x240)) {
            if (v == 0) v = (((*(s32 *)(o + 0x260) * 4) + 0x3BFF) * 100) / 153590;
            *(s32 *)(o + 0x240) -= (*(s32 *)(o + 0x250) * v) / 100;
            if (*(s32 *)(o + 0x244) > *(s32 *)(o + 0x240)) *(s32 *)(o + 0x240) = *(s32 *)(o + 0x244);
        }
        r = arg2 + 1;
        break;
    }
    case 0xE1: {
        f32 f;
        s32 t;
        if ((s8)(w >> 8) != 0) f = (f32) * (s32 *)(b + 0x25C);
        else f = (f32) * (s32 *)(a + 0x25C);
        t = (s32)(f * lbl_80200C08);
        if (*(s16 *)(b + 0x144) + *(s16 *)(b + 0x146) < 2) {
            lbl_801FF5A0[*(s32 *)(a + 4)] = t;
        } else {
            lbl_801FF5A0[*(s32 *)(a + 4)] += t;
        }
        fn_8001C7F0(a, (s8)arg2[0], lbl_801FF5A0[*(s32 *)(a + 4)], lbl_801FF5A0[*(s32 *)(a + 4)]);
        r = arg2 + 1;
        break;
    }
    case 0xF0: r = arg2 + 1; break;
    case 0xF1: r = arg2 + 1; lbl_801FF5A8 = r; break;
    case 0xF2: lbl_801FF5A8 = NULL; r = arg2 + 1; break;
    default: r = arg2 + 1; break;
    }
    return r;
}
