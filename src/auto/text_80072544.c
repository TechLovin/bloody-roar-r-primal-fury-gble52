/* 0x80072544-0x80076B40. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

s32 fn_8008ED30(void);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern u8 lbl_8020000A;
extern void fn_800135B4(void *, u32);
extern s32 fn_8001345C(void *, s32, s32);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern void *fn_8000F478(s32, s32);
typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;
extern void strcpy(void *, u32 *);
extern u32 fn_8000EEAC(u32 *);
extern char lbl_801A8760[];
extern int fn_80007870();
extern s32 fn_80008924(const char *, ...);
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
void *fn_8000790C(char *heap, s32 size);
void *fn_800079B4(void *arg0, void *arg1, int arg2);
u32 fn_80007A48(char *arg0);
void fn_80007A84(void *arg0);
s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2);
void fn_800087DC(s32 arg0, s32 arg1);
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
void fn_800088F4(u8 a, u8 b, u8 c, u8 d);
void fn_80008910(f32 a, f32 b);
s32 fn_80008924(const char *fmt, ...);
s32 fn_80008AA0(s32 arg0, const char *fmt, ...);
s32 fn_80008BFC(const char *fmt, f32 x, f32 y, ...);
s32 fn_80008D70(s32 arg0, const char *fmt, f32 x, f32 y, ...);
u8 *fn_80009974(u8 *arg0);
u8 *fn_80009974(u8 *arg0);
void fn_80009A48();
void fn_8000AC5C(s32 arg0);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
s32 fn_8008F05C(void);
s32 fn_8008F084(void);
s32 fn_8000AD80(void *arg);
void fn_8000B310(void *fmt, ...);
u32 fn_8000B8F8(s32 arg0, s32 arg1);
s32 fn_8000BB90(void);
s32 fn_8000BB98(s32 arg0);
s32 fn_8000BC78(s32 arg0);
s32 fn_8000BF08(s32 arg0);
extern s32 fn_8000BB98(s32);
extern void fn_800077F8(void *, s32);
s32 fn_8000CA2C(s32 arg0, s32 arg1);
s32 fn_8000CAD4(s32 arg0);
int fn_8000D724();
s32 fn_8000D9F0(s32 arg0, s32 arg1);
void fn_8000DBCC(void);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8000ED48(s32 arg0, u32 arg1, u32 arg2);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
u32 fn_8000EEAC(u32 *arg0);
s32 fn_8000F094(s32 arg0);
void *fn_8000F478(s32 arg0, s32 flags);
void fn_80012E54(void *arg0, u32 arg1);
s32 fn_800131E4(s32 arg0, s32 arg1);
s32 fn_80013258(void);
s32 fn_80013260(void);
void fn_800132CC(u8 *arg0);
s32 fn_8001345C(void *arg0, s32 arg1, s32 arg2);
s32 fn_80013564(void);
s32 fn_8001356C(void);
void fn_800135B4(void *arg0, u32 arg1);
void HSD_LObjSetPosition(void *, s32 *);
s32 fn_80013784(void);
void *fn_800137D8(void);
s32 fn_80013858(s32 arg0, s32 arg1);
s32 fn_80013904(void);
void *fn_80013A5C(s32 arg0, s32 arg1);
s32 fn_80013AC4(void);
s32 fn_80013ACC(void);
void fn_80013B24(u8 *arg0);
s32 fn_80013BE8(void *arg0);
s32 fn_80013C70(void *a0, s32 arg1);
void fn_80013E00(void *arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
void fn_8001AD70(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_8001ADD8(u8 *arg0, s32 arg1);

ZSub *fn_8001AE84(s32 arg0);
void fn_8001AF28(u8 *arg0, s32 arg1);
void fn_8001B524(char *arg0);
void fn_8001B55C(char *arg0);
void fn_8001B594(char *arg0, int arg1);
void fn_8001B5D8(char *arg0, int arg1);
void fn_8001B61C(void *arg0, s32 arg1);
void fn_8001B660(void *arg0, int arg1);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
void fn_80036F84(char *, int, int, int, int, char *);
extern void *memset(void *, int, u32);
void fn_80036D40(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void fn_80036F84(char *buf, int mode, int idx, int a, int b, char *name);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void *fn_8004A618(s32 arg0, u32 arg1, s32 arg2);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern void *fn_8000F478(s32, s32);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
u32 *fn_80072544(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fn_80007870(void *, s32);
    extern s32 fn_8000790C(void *, s32);
    extern s32 fn_80007A48(void *);
    extern s32 fn_800079B4(void *, s32, s32);
    extern void fn_800077F8(void *, s32);
    extern s32 fn_80007D6C(void *, s32, u32 *);
    extern void fn_80007A84(void *);
    s32 *a;
    s32 *b;
    s32 *sp;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80007870(lbl_801A8760, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000790C(lbl_801A8760, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80007870(lbl_801A8760, fn_80007A48(lbl_801A8760));
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800079B4(lbl_801A8760, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        if (*a != 0) {
            fn_800077F8(lbl_801A8760, *a);
        }
        break;
    case 5:
        sp = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        memcpy((void *)*a, (void *)*b, *sp);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 6:
        sp = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        memset((void *)*a, *b, *sp);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80007D6C(lbl_801A8760, *a, p);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;; p++) {
            if ((*p & 0xFF000000) == 0 || (*p & 0xFF0000) == 0 || (*p & 0xFF00) == 0 || (*p & 0xFF) == 0) {
                break;
            }
        }
        p++;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80007D6C(lbl_801A8760, *a, (u32 *)*b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        fn_80007A84(lbl_801A8760);
        p++;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *fn_80072814(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fn_8000B8F8(s32, s32);
    extern s32 fn_8000BB90(s32, s32, s32);
    extern s32 fn_8000BB98(s32);
    extern s32 fn_8000BC78(s32);
    extern s32 fn_8000BF08(s32);
    extern void fn_80036D40(s32, s32, s32, s32, s32, void *);
    extern void fn_80036F84(s32, s32, s32, s32, s32, s32);
    extern void fn_8000CA2C(s32, s32);
    extern s32 fn_8000CAD4(s32);
    extern s32 fn_8000E06C(s32, s32);
    extern s32 fn_8000E338(s32);
    extern s32 fn_8000D724(void);
    extern void fn_8000DBCC(void);
    extern s32 fn_8000D9F0(s32, s32);
    extern u8 lbl_801FE6B8;
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000B8F8((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000BB90((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 2:
        r = fn_8000BB98((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 3:
        r = fn_8000BC78((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        r = fn_8000BF08((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000B8F8(*b, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        q = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000BB90(*q, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000BB98(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 8:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000BC78(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000BF08(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        q = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80036D40(*a, *b, q[2], q[1], q[0], &lbl_801FE6B8);
        *(s32 *)(a1 + 0x5C) += 0xC;
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8000CA2C((s32)p, *a);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8000CA2C(*a, *b);
        break;
    case 13:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000CAD4(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 14:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000E06C((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 15:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000E06C(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 16:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000E338(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 17:
        q = *(s32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80036F84(*a, *b, q[2], q[1], q[0], 0);
        *(s32 *)(a1 + 0x5C) += 0xC;
        break;
    case 18:
        r = fn_8000D724();
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 19:
        fn_8000DBCC();
        p++;
        break;
    case 20:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000D9F0((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000D9F0(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

void *fn_80072DE0(u8 *arg0) {
    extern u8 lbl_80200008;
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    extern u8 lbl_8020000B;
    extern void fn_800132CC(u8 *);
    extern void fn_80013B24(u8 *);
    extern void fn_80012E54(void *, u32);
    extern void fn_800135B4(void *, u32);
    s32 t = arg0[6];
    if (t == lbl_8020000B) {
        return fn_800132CC;
    }
    if (t == lbl_80200008) {
        return fn_80013B24;
    }
    if (t == lbl_80200009) {
        return fn_80012E54;
    }
    if (t == lbl_8020000A) {
        return fn_800135B4;
    }
    return 0;
}

u32 *fn_80072E4C(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 GObj_Create(u16, u8, u8);
    extern s32 fn_801623DC(u16, u8, u8);
    extern s32 fn_80162448(u16, s32);
    extern s32 fn_80162414(u16, s32);
    extern void HSD_GObjFree(s32);
    extern void fn_801631CC(s32, u8, s32);
    extern s32 fn_80072DE0(s32, s32);
    extern void GObj_SetupGXLinkMax(s32, s32, u8);
    extern void GObj_SetupGXLinkMaxSorted(s32, s32, u8);
    extern void fn_80162BFC(s32, s32, s32);
    extern void fn_80162BBC(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, s32, u8, u8);
    extern void fn_80162990(s32, s32, u8, u8);
    extern void fn_80162A9C(s32, s32, s32);
    extern void fn_80162A64(s32, s32, s32);
    extern void fn_80162F40(s32, u8);
    extern void fn_80162FCC(s32, u8);
    extern void fn_801630DC(s32, s32);
    extern void fn_80163070(s32, s32);
    extern void fn_80162CF8(s32, u8, u8);
    extern void fn_80162DAC(s32, u8, u8);
    extern void fn_80162EDC(s32, s32);
    extern void fn_80162E78(s32, s32);
    extern void fn_80162C3C(s32);
    extern u8 lbl_80200008, lbl_80200009, lbl_8020000A, lbl_8020000B;
    s32 *a;
    s32 *b;
    s32 pad[4];
    s32 r;
    s32 t;
    s32 c;
    u32 w;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        r = GObj_Create(*a, (s16)(w >> 16), (s16)w);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        r = fn_801623DC(*a, (s16)(w >> 16), (s16)w);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80162448(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80162414(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        HSD_GObjFree(*a);
        break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_801631CC(*a, lbl_8020000B, *b);
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_801631CC(*a, lbl_80200008, *b);
        break;
    case 7:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_801631CC(*a, lbl_80200009, *b);
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_801631CC(*a, lbl_8020000A, *b);
        break;
    case 9:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        t = fn_80072DE0(*a, (s16)(w >> 16));
        GObj_SetupGXLinkMax(*a, t, w);
        p++;
        break;
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        t = fn_80072DE0(*a, (s16)(w >> 16));
        GObj_SetupGXLinkMaxSorted(*a, t, w);
        p++;
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = fn_80072DE0(*a, (s16)(*p >> 16));
        fn_80162BFC(*a, t, *b);
        p++;
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = fn_80072DE0(*a, (s16)(*p >> 16));
        fn_80162BBC(*a, t, *b);
        p++;
        break;
    case 13: {
        s32 link;
        c = (s8)(*p >> 8);
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        t = fn_80072DE0(*a, c);
        link = (w >> 16) & 0xFF;
        GObj_SetupGXLink(*a, t, link, w);
        p++;
        break;
    }
    case 14: {
        u32 link;
        u32 pri;
        c = (s8)(*p >> 8);
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        t = fn_80072DE0(*a, c);
        link = (w >> 16) & 0xFF;
        pri = w & 0xFF;
        fn_80162990(*a, t, link, pri);
        p++;
        break;
    }
    case 15:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = fn_80072DE0(*a, (s16)(*p >> 16));
        fn_80162A9C(*a, t, *b);
        break;
    case 16:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = fn_80072DE0(*a, (s16)(*p >> 16));
        fn_80162A64(*a, t, *b);
        break;
    case 17:
        c = (s8)(*p >> 8);
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80162F40(*a, c);
        break;
    case 18:
        c = (s8)(*p >> 8);
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80162FCC(*a, c);
        break;
    case 19:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_801630DC(*a, *b);
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80163070(*a, *b);
        break;
    case 21:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        fn_80162CF8(*a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 22:
        p = fn_8006CC18(a0, a1, &a, p);
        w = *p;
        fn_80162DAC(*a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 23:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80162EDC(*a, *b);
        break;
    case 24:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80162E78(*a, *b);
        break;
    case 25:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80162C3C(*a);
        break;
    case 26:
        p = fn_8006CC18(a0, a1, &a, p);
        *(u64 *)(*a + 0x20) = *(u64 *)p;
        p += 2;
        break;
    case 30:
        break;
    }
    return p;
}

u32 *fn_800734E4(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern u8 *fn_8000F478(u32 *, u32);
    extern s32 fn_8000ED48(u32 *, s32, s32);
    extern s32 fn_8000EDFC(s32, s32);
    extern s32 fn_8000EEAC(s32);
    extern s32 fn_8000F094(s32);
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        r = (s32)fn_8000F478(p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8000F478((u32 *)*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        fn_8000EDFC(0xFF, 0x10000);
        p++;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000ED48(p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_8000ED48((u32 *)*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000EEAC(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000EDFC(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000F094(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

typedef struct ModelJoint {
    u8 pad0[0xA8];
    u8 *jobj;
    u8 padAC[4];
    s32 unkB0;
} ModelJoint;

typedef struct Model {
    u8 pad0[0x1C];
    u8 *archive;
    u8 pad20[4];
    s16 *jointTable;
    u8 pad28[8];
    void *root;
    s32 jointCount;
    ModelJoint *joints;
} Model;

static inline s32 checkJointIndex(s16 *table, s32 index) {
    s32 result = index;
    if (table == NULL) {
        result = -1;
    } else if (*table <= 0) {
        result = -1;
    } else if (result >= *table) {
        result = -1;
    }
    return result;
}

static inline s32 getJointIndex(Model *model, s32 index) {
    s32 result = checkJointIndex(model->jointTable, index);
    return result;
}

u32 *fn_8007372C(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fn_80010210(void *, s32, s32);
    extern s32 fn_8000EEAC(s32);
    extern s32 fn_8000EDFC(s32, s32);
    extern void fn_80010494(u32);
    extern void fn_80011750(s32);
    extern void fn_80011974(s32, s32);
    extern void fn_80012B20(s32);
    extern void fn_8001295C(s32, s32, s32);
    extern void fn_800123B8(s32, s32 *);
    extern void fn_80011B38(s32, s32);
    extern void fn_80012874(s32, s32 *);
    extern s32 fn_800127A4(s32);
    extern void fn_800125D4(s32, s32 *);
    extern void fn_80011F5C(s32, s32);
    extern void HSD_JObjSetFlagsAll(void *, u32);
    extern void HSD_JObjClearFlagsAll(void *, u32);
    extern s32 fn_80013358(s32, s32, s32);
    extern s32 fn_80097E1C(s32);
    extern s32 fn_800139F8(s32, s32);
    extern s32 fn_80013174(s32, s32);
    extern void fn_80012F8C(s32, s32);
    extern void fn_800114F0(s32, s32);
    extern s32 fn_8001066C(s32, s32, s32);
    extern s32 fn_80010BAC(s32, s32);
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    s32 i;
    Model *model;
    u32 w = *p;
    switch ((w >> 16) & 0xFF) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80010210(p, *a, *b | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_80010210((void *)*a, *b, *q | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000EEAC((s32)((Model *)*a)->archive);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8000EDFC(*a | 1, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = fn_8006CC18(a0, a1, &a, p);
        if ((u32)*a != 0) {
            fn_80010494(*a);
        }
        break;
    case 5:
        p = fn_8006CC18(a0, a1, &a, p);
        switch ((s8)(w >> 8)) {
        case 0:
            fn_80011750(*a);
            break;
        case 1:
            fn_80011974(*a, 0);
            break;
        case 2:
            fn_80012B20(*a);
            break;
        }
        break;
    case 6:
        p = fn_8006CC18(a0, a1, &a, p);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001295C(*a, *b, (s16)(*p >> 16));
        p++;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800123B8(*a, b);
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80011B38(*a, *b);
        break;
    case 11:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80012874(*a, b);
        break;
    case 12:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        *b = fn_800127A4(*a);
        break;
    case 13:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800125D4(*a, b);
        break;
    case 14:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80011F5C(*a, *b);
        break;
    case 15:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        model = (Model *)*a;
        i = getJointIndex(model, *b);
        if (i >= 0) {
            r = (s32)&model->joints[i];
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            *(s32 *)(a1 + 0x4C) = 0;
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    case 16:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        model = (Model *)*a;
        i = getJointIndex(model, *b);
        if (i >= 0) {
            r = (s32)(model->joints[i].jobj + 0x44);
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            *(s32 *)(a1 + 0x4C) = 0;
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    case 17:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        model = (Model *)*a;
        i = getJointIndex(model, *b);
        if (i >= 0) {
            r = (s32)model->joints[i].jobj;
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            *(s32 *)(a1 + 0x4C) = 0;
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    case 18:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        model = (Model *)*a;
        i = getJointIndex(model, *b);
        if (i >= 0) {
            r = model->joints[i].unkB0;
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            *(s32 *)(a1 + 0x4C) = 0;
            *(s32 *)(a1 + 0x54) = 0;
        }
        break;
    case 19:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        HSD_JObjSetFlagsAll(((Model *)*a)->root, *b);
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        HSD_JObjClearFlagsAll(((Model *)*a)->root, *b);
        break;
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_80013358(*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 22:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80097E1C(*(s32 *)(((Model *)*a)->archive + 0x28));
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 23:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_800139F8(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 24:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80013174(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 25:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80012F8C(*a, *b);
        break;
    case 26:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_800114F0(*a, *b);
        break;
    case 27:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_8001066C(*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 28:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_80010BAC(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_80073F58(void *a, void *b, u32 *p) {
    return p;
}

u32 *fn_80074880(void *a, void *b, u32 *c) {
    return c;
}

u32 *fn_800757E0(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern void fn_8000AC94(s32, s32 *);
    extern void fn_8000AD30(void);
    extern s32 fn_8000AD80(s32, s32 *);
    extern void fn_8000AC5C(s32, s32 *);
    extern void fn_80009A48(s32, s32 *);
    extern s32 fn_80009974(s32, s32 *);
    s32 *a;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8000AC94(*a, a);
        break;
    case 1:
        fn_8000AD30();
        p += 1;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8000AD80(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8000AC5C(*a, a);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_80009A48(*a, a);
        break;
    case 11:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80009974(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *fn_80075920(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern void fn_8008E4C8(void);
    extern void fn_8008E5B0(void);
    extern void fn_8008E5C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
    extern s32 fn_8008F0AC(void);
    extern s32 fn_8008F4F0(u32 arg0);
    extern s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);
    s32 *a;
    s32 *b;
    s32 r;
    u32 *q;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8008F5E8(0x203, *a, 0, 0);
        fn_8008F5E8(0x200, *a, 0, 0);
        break;
    case 1: p += 1; fn_8008F00C(); break;
    case 2: p += 1; fn_8008F0AC(); break;
    case 3: p += 1; fn_8008F05C(); break;
    case 4: p += 1; fn_8008F084(); break;
    case 5:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8008F5E8(0x300, *a, 0x7f00, *b);
        break;
    case 6:
        p += 1;
        fn_8008F5E8(0x303, -1, 0x7f00, 0);
        break;
    case 7:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_8008F4F0(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 8:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8008ECA8(*a, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8008ECA8(*a, *b + 2, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8008F5E8(0x303, *a, 0x7f00, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p += 1;
        fn_8008E4C8();
        break;
    case 12:
        q = *(u32 **)(a1 + 0x5C);
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8008E5C0(*a, *b, q[1], q[0]);
        *(u32 **)(a1 + 0x5C) += 2;
        break;
    case 13: p += 1; fn_8008E5B0(); break;
    case 14: p += 1; fn_8008ED30(); break;
    }
    return p;
}

u32 *fn_80075BA4(void *arg0, void *arg1, u32 *arg2) {
    void fn_8000B310(void *, ...);
    void strcpy(void *, u32 *);
    extern u8 lbl_80185F9C[];
    u32 sp14[64];
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2++;
        strcpy(sp14, arg2);
        {
            s32 *p = (s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30);
            if (*p < 0) {
                fn_8000B310(lbl_80185F9C);
            } else {
                *p = *p + 1;
            }
        }
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2++;
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30) = 0;
        break;
    case 2:
        break;
    }
    return arg2;
}

extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
extern s32 fn_8001A3C4(s32, s32);
u32 *fn_80075C84(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, s32 **, s32 **, u32 *);
    s32 fn_8001A3C4(u32 *, s32);
    s32 *sp18;
    s32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, &sp18, arg2);
        r = fn_8001A3C4(arg2, *sp18 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        r = fn_8001A3C4((u32 *)*sp18, *sp14 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    }
    return arg2;
}

u32 *fn_80075D74(void *a0, void *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern char lbl_801FE6BC;
    extern char lbl_801FE6C0;
    extern char lbl_801FE6C4;
    extern char lbl_801FE6C8;
    s32 *c;
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        switch ((u8)(*p >> 8)) {
        case 0:
            fn_800087DC((s16)(p[1] >> 16), (s16)p[1]);
            p += 2;
            break;
        case 1:
            if ((u8)*p != 0) {
                fn_8000885C(0, 0, 1);
                p += 1;
            } else {
                fn_8000885C((s16)(p[1] >> 16), (s16)p[1], 0);
                p += 2;
            }
            break;
        }
        break;
    case 1:
        fn_800088F4(p[1] >> 24, p[1] >> 16, p[1] >> 8, p[1]);
        p += 2;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_80008910(*(f32 *)a, *(f32 *)b);
        break;
    case 3:
        switch ((u8)(*p >> 8)) {
        case 0:
            p += 1;
            fn_80008924((char *)p);
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008924(&lbl_801FE6BC, *c);
            break;
        case 2:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008924(&lbl_801FE6C0, *c);
            break;
        case 3:
            p = fn_8006CC18(a0, a1, &a, p);
            fn_80008924(&lbl_801FE6C4, *(f32 *)a);
            break;
        }
        break;
    case 4:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                u32 v = p[1];
                p += 2;
                fn_80008AA0(v, (char *)p);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008AA0(*p, &lbl_801FE6C8, *c);
            p++;
            break;
        case 2:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008AA0(*p, &lbl_801FE6C0, *c);
            p++;
            break;
        case 3:
            p = fn_8006CC18(a0, a1, &a, p);
            fn_80008AA0(*p, &lbl_801FE6C4, *(f32 *)a);
            p++;
            break;
        }
        break;
    case 5:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[1];
                f32 y = ((f32 *)p)[2];
                p += 3;
                fn_80008BFC((char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008BFC(&lbl_801FE6C8, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 2:
            p = fn_8006CC18(a0, a1, &c, p);
            fn_80008BFC(&lbl_801FE6C0, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 3:
            p = fn_8006CC18(a0, a1, &a, p);
            fn_80008BFC(&lbl_801FE6C4, ((f32 *)p)[0], ((f32 *)p)[1], *(f32 *)a);
            p += 2;
            break;
        }
        break;
    case 6:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[2];
                f32 y = ((f32 *)p)[3];
                s32 v = p[1];
                p += 4;
                fn_80008D70(v, (char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            {
                f32 x, y;
                p = fn_8006CC18(a0, a1, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                fn_80008D70(p[0], &lbl_801FE6C8, x, y, *c);
                p += 3;
            }
            break;
        case 2:
            {
                f32 x, y;
                p = fn_8006CC18(a0, a1, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                fn_80008D70(p[0], &lbl_801FE6C0, x, y, *c);
                p += 3;
            }
            break;
        case 3:
            {
                f32 x, y;
                p = fn_8006CC18(a0, a1, &a, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                fn_80008D70(p[0], &lbl_801FE6C4, x, y, *(f32 *)a);
                p += 3;
            }
            break;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    return p;
}

u32 *fn_800762AC(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    extern s32 fn_80013784();
    extern void *fn_800137D8();
    extern s32 fn_80013904();
    extern void *fn_8004A618();
    extern void *fn_8001AE84();
    extern s32 fn_80013ACC();
    extern s32 fn_80013AC4();
    extern s32 fn_8001356C();
    extern s32 fn_80013564();
    s32 *a;
    s32 *b;
    s32 r;
    s32 w;
    s32 h;
    s32 *t;
    f32 *o;
    f32 v[3];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CC18(a0, a1, &a, p);
        r = (s32)fn_80013A5C((s32)p, *a | 1);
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
    case 1:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_80013A5C(*a, *b | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = fn_8006CC18(a0, a1, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = fn_80013ACC();
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            r = fn_80013AC4(r);
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        }
        break;
    case 20:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = fn_8001345C(p, *a, *b | 1);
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
    case 21:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        r = fn_8001345C((void *)*a, *b, *t | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 22:
        p = fn_8006CC18(a0, a1, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = fn_8001356C();
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            r = fn_80013564(r);
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        }
        break;
    case 23:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        w = *a;
        h = fn_80013784(0, 0);
        r = (s32)fn_8004A618(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 24:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        w = *a;
        h = (s32)fn_800137D8(0, 0);
        r = (s32)fn_8004A618(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 25:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        w = *a;
        h = fn_80013858(0, 0);
        r = (s32)fn_8004A618(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 26:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        w = *a;
        h = fn_80013904(0, 0);
        r = (s32)fn_8004A618(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 27:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        w = *a;
        r = (s32)fn_8004A618(w, 0, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 28:
        p = fn_8006CC18(a0, a1, &a, p);
        o = (f32 *)*a;
        v[0] = 0.1 * o[4];
        v[1] = 0.1 * o[5];
        v[0] = 0.1 * o[6];
        HSD_LObjSetPosition(*(void **)((u8 *)o + 0x38), (s32 *)v);
        break;
    case 29:
        p = fn_8006CC18(a0, a1, &a, p);
        HSD_LObjSetDistAttn(*(s32 *)((u8 *)*a + 0x38), 3, (f32)(0.1 * ((f32 *)p)[0]), ((f32 *)p)[1]);
        p += 2;
        break;
    case 40:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001AD70((u8 *)*a, *b, (s16)(*p >> 16), (s16)*p);
        p++;
        break;
    case 41:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001ADD8((u8 *)*a, *b);
        break;
    case 42:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        r = (s32)fn_8001AE84(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 43:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8001B524((char *)*a);
        break;
    case 44:
        p = fn_8006CC18(a0, a1, &a, p);
        fn_8001B55C((char *)*a);
        break;
    case 45:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001B594((char *)*a, *b);
        break;
    case 46:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001B5D8((char *)*a, *b);
        break;
    case 47:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001B61C((void *)*a, *b);
        break;
    case 48:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001B660((void *)*a, *b);
        break;
    case 49:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        fn_8001AF28((u8 *)*a, *b);
        break;
    }
    return p;
}

u32 *fn_800768F8(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    u32 *fn_8006CDC0(void *, u8 *, u32 **, u32 **, u32 *);
    s32 fn_800131E4(u32, u32);
    s32 fn_80013258(u32);
    s32 fn_80013260(u32);
    u32 *sp18;
    u32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = fn_8006CC18(arg0, arg1, (void *)&sp18, arg2);
        r = fn_800131E4((u32)arg2, *sp18 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        r = fn_800131E4(*sp18, *sp14 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    case 2:
        arg2 = fn_8006CC18(arg0, arg1, (void *)&sp18, arg2);
        if (*sp18 == 0) {
            r = fn_80013260(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        } else {
            r = fn_80013258(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        }
        break;
    }
    return arg2;
}

u32 *fn_80076A38(void *a0, u8 *a1, u32 *p) {
    extern u32 *fn_8006CDC0(void *, void *, s32 **, void *, u32 *);
    extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
    extern s32 fn_80013C70(s32, s32, s32);
    extern s32 fn_80013BE8(s32);
    extern void fn_80013E00(s32, f32);
    s32 *a;
    s32 *b;
    f32 *c;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_8006CDC0(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = fn_80013C70(*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 1:
        p = fn_8006CC18(a0, a1, &a, p);
        r = fn_80013BE8(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = fn_8006CDC0(a0, a1, &a, &c, p);
        fn_80013E00(*a, *c);
        break;
    }
    return p;
}
