/* 0x8006D608-0x80072544. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 fn_80159278();

#define VM_BASE (*(s32 *)(*(u8 **)((u8 *)a0 + 0x10) + 0x5C))

#define VM_SP (*(s32 **)(a1 + 0x5C))

#define VM_FLAG (*(s32 *)(a1 + 0x54))

extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
s32 fn_800083E8(s32 n);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern f32 *lbl_801FF46C;
extern void PSMTXIdentity(void *);
extern void PSMTXCopy(void *, void *);
s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void *memset(void *, int, unsigned long);
void fn_800083A0(void *arg0);
s32 fn_800083D4(void);
s32 fn_800083E8(s32 arg0);
s32 fn_80008468(s32 arg0, s32 arg1);
s32 fn_80008508(void *arg0);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
extern void PSMTXCopy(void *dst, void *src);
void PSMTXIdentity(void *);
void fn_8002A064(u8 *arg0, void *arg1, u32 *arg2);
extern s32 fn_800083E8(s32);
extern void *memset(void *, int, u32);
s32 sprintf(char *s, const char *fmt, ...);
extern u32 fn_80159278();
extern u32 fn_80159278();
void *fn_8006C658(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *fn_8006C6EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
void *fn_8006C828(s32 arg0, s32 arg1, s32 arg2);
void fn_8006CB08(void *arg0, s32 arg1);
void fn_8006CB4C(void);
void fn_8006CB50(void);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern char lbl_801857C8[];
extern void fn_8006CB4C();
extern void fn_8006CB50();
u32 *fn_8006D608(s32 *ctx, u8 *p2, u32 *p) {
    char buf[0x100];
    s32 off;
    s32 i;
    u32 w;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = 0;
        break;
    case 1:
        *(s32 *)(p2 + 0x58) = 0;
        p = 0;
        break;
    case 2:
        for (i = 1, off = 0x60; i < ctx[1]; i++) {
            *(s32 *)((u8 *)ctx[4] + off + 0x58) = 0;
            *(s32 *)((u8 *)ctx[4] + off + 4) = 0;
            off += 0x60;
        }
        p = 0;
        break;
    case 3:
        sprintf(buf, lbl_801857C8, ctx, p2, p);
        fn_8006CB08(ctx, (s32)buf);
        if (*(s32 *)((u8 *)ctx[4] + 0x30) > 0) {
            fn_8006CB4C(ctx, 0);
            fn_8006CB50(ctx, -1);
        }
        *(s32 *)1 = 0;
        p += 1;
        break;
    case 4:
        p += 1;
        fn_8006CB08(ctx, (s32)p);
        while (1) {
            w = *p;
            if ((w & 0xFF000000) == 0 || (w & 0xFF0000) == 0 || (w & 0xFF00) == 0 || (w & 0xFF) == 0) {
                break;
            }
            p += 1;
        }
        p += 1;
        break;
    case 5:
        fn_8006CB4C(ctx, 0);
        p += 1;
        break;
    case 6:
        fn_8006CB50(ctx, -1);
        p += 1;
        break;
    case 7:
        p += 1;
        *(u32 *)((u8 *)ctx[4] + 8) &= ~0x10;
        *(s32 *)((u8 *)ctx[4] + 0x5C) = ctx[8];
        break;
    case 8:
        memset((void *)ctx[5], 0, ctx[2] * 4);
        p += 1;
        break;
    }
    return p;
}

u32 *fn_8006D7D0(void *a, void *b, u32 *c) { return c; }

u32 *fn_8006E1B0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_80008508(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    s32 *t;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C6EC(*(s32 *)((u8 *)a0 + 0x20), *p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C658(*(s32 *)((u8 *)a0 + 0x20), *p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C828((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C780((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 4:
        t = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C828(*a, *b, *t);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 5:
        t = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8006C780(*a, *b, *t);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800083E8(*a);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_800083A0((void *)*a);
        break;
    case 8:
        p = fn_8006CC18(a0, a1, &a, p);
        r = *(s32 *)(*a + 0x18);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        r = *(s32 *)(*a + 0x34);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        r = *(s32 *)(*(u8 **)((u8 *)a0 + 0x10) + 0x34);
        p++;
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        r = *(s32 *)((u8 *)a0 + 0x10);
        p++;
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80008468(*a, *b);
        break;
    case 13:
        p++;
        fn_800083D4();
        break;
    case 14:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80008508(*a, *b);
        break;
    case 15:
        t = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80008544(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    return p;
}

u32 *fn_8006E5C0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    s32 *a;
    s32 *b;
    s32 t;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *b = *a;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *a;
        *a = *b;
        *b = t;
        break;
    case 3: {
        s32 *c;
        s32 v;
        p = fn_8006CC18(a0, a1, &a, p);
        v = *a;
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = v;
        break;
    }
    case 4: {
        s32 *d;
        p = fn_8006CC18(a0, a1, &a, p);
        t = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        *a = t;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    }
    }
    return p;
}

u32 *fn_8006E71C(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8002A064(void *, void *, u32 *);
    extern void fn_8006CB08(void *, char *);
    extern int sprintf(char *, char *, ...);
    extern u32 fn_80159278(void);
    extern char lbl_8018599C[];
    s32 *a;
    s32 *b;
    switch ((*p >> 16) & 0xFF) {
    case 0: {
        f64 buf[0x20];
        s32 v;
        p = fn_8006CC18(a0, a1, &a, p);
        v = *a;
        sprintf((char *)buf, lbl_8018599C, v, v);
        fn_8006CB08(a0, (char *)buf);
        break;
    }
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(f32 *)a = (f32)*b;
        break;
    case 2:
        fn_8002A064(a0, a1, p);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a & *b;
        break;
    case 4:
        fn_8002A064(a0, a1, p);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a &= ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        *a += 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        *a -= 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a += *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a -= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a *= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a /= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a <<= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a >>= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 13:
        fn_8002A064(a0, a1, p);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a &= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 14:
        fn_8002A064(a0, a1, p);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a |= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 15:
        fn_8002A064(a0, a1, p);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a ^= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 16:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 17:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a - *b;
        break;
    case 18:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = -*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 19:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = ((*b) << 16) >> 16;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 20: {
        s32 *t;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *a = (*a < *b) ? *b : ((*a > *t) ? *t : *a);
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 21: {
        s32 lo;
        s32 *t;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        lo = *b;
        *a = lo + (((*t - lo) * (u16)fn_80159278()) / 65536);
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    }
    return p;
}

u32 *fn_8006EDD4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, void *, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, void *, void *, u32 *);
    extern void fn_8006CB08(void *, char *);
    extern int sprintf(char *, char *, ...);
    extern u32 fn_80159278(void);
    extern char lbl_8018599C[];
    s8 *a;
    s8 *b;
    switch ((*p >> 16) & 0xFF) {
    case 0: {
        char buf[0x100];
        p = fn_8006CC18(a0, a1, &a, p);
        sprintf(buf, lbl_8018599C, *a, *a);
        fn_8006CB08(a0, buf);
        break;
    }
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(f32 *)a = (f32)*b;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a & *b;
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a &= ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        *a += 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        *a -= 1;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a += *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a -= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a *= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a /= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a <<= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a >>= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 13:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a &= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 14:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a |= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 15:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a ^= *b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 16:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = ~*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 17:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *a - *b;
        break;
    case 18:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = -*b;
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 19:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = ((*b << 16) >> 16);
        *(s32 *)(a1 + 0x54) = *a;
        break;
    case 20: {
        s32 x, y, v;
        s32 *st;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        x = *a;
        y = *b;
        st = *(s32 **)(a1 + 0x5C);
        if (x < y) {
            v = y;
        } else if (x > *st) {
            v = *st;
        } else {
            v = x;
        }
        *a = v;
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 21: {
        s8 x;
        s32 *st;
        s8 r;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        st = *(s32 **)(a1 + 0x5C);
        x = *b;
        r = x + (((*st - x) * (u16)fn_80159278()) / 65536);
        *a = r;
        *(s32 *)(a1 + 0x54) = *a;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    }
    case 22: {
        s32 *c;
        p = fn_8006CDC0(a0, a1, &c, &b, p);
        *c = *b;
        *(s32 *)(a1 + 0x54) = *c;
        break;
    }
    }
    return p;
}

u32 *fn_8006F51C(void *arg0, u8 *arg1, u32 *arg2) {
    extern int sprintf(char *, char *, ...);
    extern char lbl_8018599C[];
    u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    void fn_8006CB08(void *, char *);
    s32 *a;
    s32 *b;
    char buf[0x100];
    s32 n;
    s32 *spA;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, &a, arg2);
        n = sprintf(buf, lbl_8018599C, *(s16 *)a, *(s16 *)a);
        fn_8006CB08(arg0, buf);
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(f32 *)a = *(s16 *)b;
        break;
    case 2:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 3:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = *(s16 *)a & *(s16 *)b;
        break;
    case 4:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a & ~*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 5:
        arg2 = fn_8006CC18(arg0, arg1, &a, arg2);
        *(s16 *)a = *(s16 *)a + 1;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 6:
        arg2 = fn_8006CC18(arg0, arg1, &a, arg2);
        *(s16 *)a = *(s16 *)a - 1;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 7:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a + *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 8:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a -= *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 9:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a * *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 10:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a / *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 11:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a << *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 12:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a >> *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 13:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a & *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 14:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a | *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 15:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = *(s16 *)a ^ *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 16:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = ~*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 17:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s32 *)(arg1 + 0x54) = *(s16 *)a - *(s16 *)b;
        break;
    case 18:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = -*(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 19:
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        *(s16 *)a = (*(s16 *)b << 16) >> 16;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        break;
    case 20: {
        s32 lo, v, r;
        s32 *hi;
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        lo = *(s16 *)b;
        v = *(s16 *)a;
        hi = *(s32 **)(arg1 + 0x5C);
        if (v < lo) {
            r = lo;
        } else if (v > *hi) {
            r = *hi;
        } else {
            r = v;
        }
        *(s16 *)a = (s16)r;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        *(s32 *)(arg1 + 0x5C) += 4;
        break;
    }
    case 21: {
        s32 lo, r;
        s32 *hi;
        arg2 = fn_8006CDC0(arg0, arg1, &a, &b, arg2);
        hi = *(s32 **)(arg1 + 0x5C);
        lo = *(s16 *)b;
        r = lo + (((*hi - lo) * (u16)fn_80159278()) / 0x10000);
        *(s16 *)a = (s16)r;
        *(s32 *)(arg1 + 0x54) = *(s16 *)a;
        *(s32 *)(arg1 + 0x5C) += 4;
        break;
    }
    case 22:
        arg2 = fn_8006CDC0(arg0, arg1, &spA, &b, arg2);
        *spA = *(s16 *)b;
        *(s32 *)(arg1 + 0x54) = *spA;
        break;
    }
    return arg2;
}

u32 *fn_8006FBD8(void *a0, u8 *a1, u32 *a2) {
    extern u32 *fn_8006CC18(void *, void *, void *, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void fn_8006CB08(void *, char *);
    extern long long __div2i(long long, long long);
    extern long long __shl2i(long long, int);
    extern long long __shr2i(long long, int);
    extern char lbl_8018599C[];
    long long *a;
    long long *b;
    char buf[0x100];
    u32 pad;
    u32 *p = a2;
    switch ((*p >> 16) & 0xFF) {
    case 0: {
        u32 hi, lo;
        p = fn_8006CC18(a0, a1, &a, p);
        hi = ((u32 *)a)[0];
        lo = ((u32 *)a)[1];
        sprintf(buf, lbl_8018599C, hi, lo, hi, lo);
        fn_8006CB08(a0, buf);
        break;
    }
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(f32 *)a = (s32)*b;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        if (*a != 0) {
            *(s32 *)(a1 + 0x54) = 1;
        }
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        if ((*a & *b) != 0) {
            *(s32 *)(a1 + 0x54) = 1;
        }
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a & ~*b;
        if (*a != 0) {
            *(s32 *)(a1 + 0x54) = 1;
        }
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        *a = *a + 1;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        *a = *a - 1;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a + *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a - *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a * *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = __div2i(*a, *b);
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = __shl2i(*a, (s32)*b);
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = __shr2i(*a, (s32)*b);
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 13:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a & *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 14:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a | *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 15:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a ^ *b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 16:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = ~*b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 17:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = (s32)(*a - *b);
        break;
    case 18:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = -*b;
        *(s32 *)(a1 + 0x54) = (s32)*a;
        break;
    case 19:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        break;
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        break;
    case 22:
        break;
    }
    return p;
}

extern f32 lbl_80200B8C;
extern f64 lbl_80200B90, lbl_80200B98;

static inline f32 fsqrt_80200B8C(f32 d) {
    if (d > lbl_80200B8C) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200B90 * r * -(((f64) d * (r * r)) - lbl_80200B98);
        r = lbl_80200B90 * r * -(((f64) d * (r * r)) - lbl_80200B98);
        r = lbl_80200B90 * r * -(((f64) d * (r * r)) - lbl_80200B98);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

u32 *fn_800702D0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, void *, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, void *, void *, u32 *);
    extern int sprintf(char *, char *, ...);
    extern void fn_8006CB08(void *, char *);
    extern s32 fn_80006854(f32, f32);
    extern s32 fn_80159278();
    extern char lbl_801FE6A8;
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200B88, lbl_80200BA0, lbl_80200BA4;
    f32 *a;
    f32 *b;
    char buf[0x100];
    s32 *c;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        sprintf(buf, &lbl_801FE6A8, *a);
        fn_8006CB08(a0, buf);
        break;
    case 1: {
        s32 *ia;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        ia = (s32 *)a;
        *ia = (s32)*b;
        *(s32 *)(a1 + 0x54) = *ia;
        break;
    }
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a + *b;
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a - *b;
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a * *b;
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *a / *b;
        break;
    case 7: {
        f32 x, y, e;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        x = *a;
        y = *b;
        e = lbl_80200B88;
        if (x - y > e) {
            *(s32 *)(a1 + 0x54) = 1;
        } else if (y - x > e) {
            *(s32 *)(a1 + 0x54) = -1;
        } else {
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    }
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = -*b;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = fsqrt_80200B8C(*b);
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = fsqrt_80200B8C(lbl_80200BA0 / *b);
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *(f32 *)((char *)lbl_801FF46C + ((*(s32 *)b + 2) & 0xFFFC));
        break;
    case 12: {
        s32 t;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = (*(s32 *)b + 2) >> 2;
        *a = lbl_801FF46C[(t + 0x1000) & 0x3FFF];
        break;
    }
    case 13: {
        s32 t;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = (*(s32 *)b + 2) >> 2;
        *a = lbl_801FF46C[t & 0x3FFF] / lbl_801FF46C[(t + 0x1000) & 0x3FFF];
        break;
    }
    case 14: {
        f32 *q = *(f32 **)(a1 + 0x5c);
        p = fn_8006CDC0(a0, a1, &c, &b, p);
        *c = fn_80006854(*q, *b);
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    case 15: {
        f32 v;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        v = *a;
        if (v < *b) {
            v = *b;
        } else if (v > **(f32 **)(a1 + 0x5c)) {
            v = **(f32 **)(a1 + 0x5c);
        }
        *a = v;
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    case 16: {
        f32 *q = *(f32 **)(a1 + 0x5c);
        f32 lo;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        lo = *b;
        *a = lo + ((*q - lo) * (f32)fn_80159278()) / lbl_80200BA4;
        *(u8 **)(a1 + 0x5c) += 4;
        break;
    }
    }
    return p;
}

u32 *fn_80070894(void *a0_, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8006CB08(void *, char *);
    extern int sprintf(char *, char *, ...);
    extern char lbl_801FE6B0;
    void *a0 = a0_;
    s32 *a;
    s32 *b;
    char buf[0x100];
    char buf2[0x100];
    char buf3[0x10];
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        sprintf(buf, &lbl_801FE6B0, *a);
        fn_8006CB08(a0, buf);
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b;
        VM_FLAG = *a;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        VM_SP += 1;
        VM_FLAG = *a;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        *a -= 4;
        VM_FLAG = *a;
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a += *b;
        VM_FLAG = *a;
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a -= *b;
        VM_FLAG = *a;
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        VM_FLAG = *a - *b;
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = (s32)b;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = VM_BASE + *b;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *b - VM_BASE;
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        VM_SP -= 1;
        *VM_SP = (s32)a;
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        *a = *VM_SP++;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *a = *(s32 *)(VM_BASE + *p + *b * 4);
        p++;
        break;
    case 20:
        p = fn_8006CC18(a0, a1, &a, p);
        p = (u32 *)(VM_BASE + *a);
        break;
    case 21:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG == 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 22:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG != 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 23:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG > 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 24:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG >= 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 25:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG < 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 26:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG <= 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 27:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG < 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 28:
        p = fn_8006CC18(a0, a1, &a, p);
        if (VM_FLAG >= 0) p = (u32 *)(VM_BASE + *a); else p++;
        break;
    case 29: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        VM_SP -= 1;
        *VM_SP = (s32)r;
        p = (u32 *)(VM_BASE + *a);
        break;
    }
    case 30: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG == 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 31: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG != 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 32: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG > 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 33: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG >= 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 34: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG < 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 35: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG <= 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 36: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG < 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 37: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG >= 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    case 38: {
        u32 *r = fn_8006CC18(a0, a1, &a, p);
        p = r;
        if (VM_FLAG <= 0) { VM_SP -= 1; *VM_SP = (s32)r; p = (u32 *)(VM_BASE + *a); }
        break;
    }
    }
    return p;
}

u32 *fn_800711C8(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern char lbl_80185BF4[];
    s32 *a;
    s32 *b;
    char buf[0x100];
    s32 pad[6];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        sprintf(buf, lbl_80185BF4, a[0], a[1], a[2]);
        fn_8006CB08(a0, (s32)buf);
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        ((f32 *)a)[0] = (f32)b[0];
        ((f32 *)a)[4] = (f32)b[4];
        ((f32 *)a)[8] = (f32)b[8];
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        a[0] = b[0];
        a[4] = b[4];
        a[8] = b[8];
        break;
    case 3: {
        s32 **sp;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        sp = *(s32 ***)(a1 + 0x5C);
        a[0] = b[0] + sp[0][0];
        a[1] = b[1] + sp[0][1];
        a[2] = b[2] + sp[0][2];
        *(s32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 4: {
        s32 **sp;
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        sp = *(s32 ***)(a1 + 0x5C);
        a[0] = b[0] - sp[0][0];
        a[1] = b[1] - sp[0][1];
        a[2] = b[2] - sp[0][2];
        *(s32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 5: {
        s32 t0, t1, t2;
        p = fn_8006CC18(a0, a1, &a, p);
        t0 = a[0];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t0;
        t1 = a[1];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t1;
        t2 = a[2];
        *(s32 **)(a1 + 0x5C) -= 1;
        **(s32 **)(a1 + 0x5C) = t2;
        break;
    }
    case 6: {
        s32 t0, t1, t2;
        p = fn_8006CC18(a0, a1, &a, p);
        t0 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[2] = t0;
        t1 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[1] = t1;
        t2 = **(s32 **)(a1 + 0x5C);
        *(s32 **)(a1 + 0x5C) += 1;
        a[0] = t2;
        break;
    }
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    return p;
}

u32 *fn_8007153C(void *a, void *b, u32 *c) {
    u32 op = (*c >> 16) & 0xFF;
    if (op < 0x1c) {
    }
    return c;
}

u32 *fn_80072070(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, void **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, void **, void **, u32 *);
    extern char lbl_801857C8[];
    extern int sprintf(char *, char *, ...);
    extern void fn_8006CB08(void *, char *);
    extern void PSMTXInverse(void *, void *);
    extern void PSMTXTranspose(void *, void *);
    extern void PSMTXTrans(void *, f32, f32, f32);
    extern u32 __cvt_fp2unsigned(f32);
    char *f = lbl_801857C8;
    void *a;
    void *b;
    switch ((u8)(*p >> 16)) {
    case 0: {
        char buf[0x100];
        p = fn_8006CC18(a0, a1, &a, p);
        sprintf(buf, f + 0x4F4, ((f32 *)a)[0], ((f32 *)a)[1], ((f32 *)a)[2], ((f32 *)a)[3]);
        fn_8006CB08(a0, buf);
        sprintf(buf, f + 0x4F4, ((f32 *)a)[4], ((f32 *)a)[5], ((f32 *)a)[6], ((f32 *)a)[7]);
        fn_8006CB08(a0, buf);
        sprintf(buf, f + 0x4F4, ((f32 *)a)[8], ((f32 *)a)[9], ((f32 *)a)[10], ((f32 *)a)[11]);
        fn_8006CB08(a0, buf);
        break;
    }
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        PSMTXCopy(b, a);
        break;
    case 2: {
        void **t = *(void ***)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        PSMTXConcat(b, *t, a);
        *(void ***)(a1 + 0x5C) += 1;
        break;
    }
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        PSMTXTranspose(b, a);
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        PSMTXInverse(b, a);
        break;
    case 5: {
        f32 **t = *(f32 ***)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        if (a != b) {
            PSMTXCopy(b, a);
            PSMTXTrans(a, (*t)[0], (*t)[1], (*t)[2]);
        }
        *(f32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        PSMTXIdentity(a);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[0];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[1];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[2];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[3];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[4];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[5];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[6];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[7];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[8];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[9];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[10];
        *(f32 **)(a1 + 0x5C) -= 1;
        **(f32 **)(a1 + 0x5C) = ((f32 *)a)[11];
        break;
    case 8: {
        s32 i, j;
        p = fn_8006CC18(a0, a1, &a, p);
        for (i = 2; i >= 0; i--) {
            for (j = 3; j >= 0; j--) {
                ((f32 *)a)[i * 4 + j] = (f32)__cvt_fp2unsigned(**(f32 **)(a1 + 0x5C));
                *(f32 **)(a1 + 0x5C) += 1;
            }
        }
        break;
    }
    case 9: {
        f32 pad[5];
        f32 m[16];
        f32 **t = *(f32 ***)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        PSMTXIdentity(m);
        m[0] = (*t)[0];
        m[5] = (*t)[1];
        m[10] = (*t)[2];
        PSMTXConcat(b, m, a);
        *(f32 ***)(a1 + 0x5C) += 1;
        break;
    }
    case 10:
        break;
    }
    return p;
}

s32 fn_8007253C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}
