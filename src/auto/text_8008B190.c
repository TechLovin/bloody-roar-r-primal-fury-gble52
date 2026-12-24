/* 0x8008B190-0x8008DFB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
extern f32 lbl_801FEA2C;
extern f32 lbl_801FEA30;
extern f32 lbl_801FEA34;
extern f32 lbl_801FEA38;
extern f32 lbl_801FEA3C;
extern f32 lbl_80200DB0;
extern f32 lbl_80200DF4;
extern f32 lbl_80200E44;
extern f32 lbl_80200E50;
extern f32 lbl_80200E54;
extern char lbl_8018863C[];
extern char lbl_801885FC[];
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
void fn_800ABDBC(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
extern void fn_800A6050(s32);
extern f32 PSVECMag(void *);
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifoF.f32 = x; GXWGFifoF.f32 = y; GXWGFifoF.f32 = z; \
    GXWGFifoF.u8 = r; GXWGFifoF.u8 = g; GXWGFifoF.u8 = b; GXWGFifoF.u8 = a;
void GXBegin(u32, u32, u16);
void fn_8008B5F0(void);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern u8 lbl_80188450[];
extern f32 lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0, lbl_801FE9B4, lbl_801FE9B8, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4, lbl_801FE9C8;
extern f32 lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4, lbl_801FE9D8, lbl_801FE9DC, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8, lbl_801FE9EC;
extern f32 lbl_80200E48, lbl_80200E4C;
extern f32 lbl_80200DC0, lbl_80200DE0, lbl_80200DE8, lbl_80200E24, lbl_80200E38, lbl_80200E3C, lbl_80200E40, lbl_80200E44;
extern s32 fn_800A5AC4(s32, s32);
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
void fn_8008B22C(void);
void fn_8008C364(void);
s32 *fn_80007F88(s32, void *, s32);
extern s32 fn_80008924(const char *, ...);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800085D0();
void fn_800087DC(s32 arg0, s32 arg1);
s32 fn_80008924(const char *fmt, ...);
extern void fn_800077F8(void *, s32);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fn_800132CC(u8 *arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern u8 lbl_801A8C74[];
extern void *memset(void *, int, u32);
extern f32 PSVECMag(void *);
void PSVECSubtract(s32, void *, void *);
void PSVECNormalize(void *, void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
extern f32 HSD_CObjGetFov();
s32 HSD_CObjAlloc();
void HSD_CObjSetFlags(s32, s32);
void HSD_CObjSetProjectionType(s32, s32);
void HSD_CObjGetViewportf(s32, void *);
void HSD_CObjGetScissor(s32, void *);
void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
void HSD_CObjSetRoll(s32, f32);
void HSD_CObjSetNear(s32, f32);
void HSD_CObjSetFar(s32, f32);
void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
void HSD_CObjSetPerspective(s32, f32, f32);
extern u8 lbl_8020000B;
void fn_800132CC(u8 *);
extern s32 fn_8001A3C4(s32, s32);
void fn_8008B190(void);
void fn_8008B204(void);
void fn_8008B190(void) {
    extern void *fn_8001A3C4(void *, s32);
    extern u8 lbl_80188450[];
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450, 0x800), 0x6A);
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450 + 0x10, 0x800), 0x6B);
    fn_800A5AC4((s32)fn_8001A3C4(lbl_80188450 + 0x20, 0x800), 0x69);
    fn_8008B5F0();
    fn_8008C364();
    fn_8008B22C();
}

void fn_8008B204(void) {
    M2C_UNK fn_8008C304();
    M2C_UNK fn_8008C608();
    M2C_UNK fn_8008B5EC();
    fn_8008C304();
    fn_8008C608();
    fn_8008B5EC();
}

void fn_8008B22C(void) {
    s32 *fn_80007F88(s32, void *, s32);
    void *memset(void *, s32, s32);
    extern char fn_8008B284[];
    s32 *temp_r3;

    temp_r3 = fn_80007F88(0xF, fn_8008B284, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

s32 fn_8008B284(s32 *arg0, u32 arg1) {
    extern s32 lbl_801FF608;
    extern u8 lbl_80188450[];
    extern void fn_80008924(const char *, ...);
    extern void fn_800085D0(void);
    extern void fn_8008C63C(void);
    extern void fn_8008C918(void);
    extern void fn_8008CBF4(void);
    extern void fn_8008CDA8(void);
    extern void fn_8008CF5C(void);
    extern void fn_8008D110(void);
    extern void fn_8008D2C4(s32);
    extern void fn_8008D594(s32);
    extern void fn_8008D870(s32);
    extern void fn_8008D910(s32);
    extern void fn_8008D9BC(s32);
    extern void fn_8008DA5C(s32);
    extern void fn_8008DB0C(void);
    extern void fn_8008DBD8(s32);
    char *s = (char *)lbl_80188450;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        *arg0 = 2;
        break;
    case 2:
        if (lbl_801A8C34[10] & 0x10) {
            lbl_801FF608 = (lbl_801FF608 >= 10) ? 0 : lbl_801FF608 + 1;
        }
        switch (lbl_801FF608) {
        case 0: fn_80008924(s + 0x30); break;
        case 2: fn_80008924(s + 0x40); break;
        case 3: fn_80008924(s + 0x54); break;
        case 4: fn_80008924(s + 0x64); break;
        case 5: fn_80008924(s + 0x74); break;
        case 6: fn_80008924(s + 0x88); break;
        case 7: fn_80008924(s + 0x9C); break;
        case 8: fn_80008924(s + 0xB0); break;
        case 9: fn_80008924(s + 0xC4); break;
        case 10: fn_80008924(s + 0xD4); break;
        }
        switch (lbl_801FF608) {
        case 0: fn_8008C63C(); break;
        case 2: fn_8008C918(); break;
        case 3: fn_8008CBF4(); break;
        case 5: fn_8008CDA8(); break;
        case 6: fn_8008CF5C(); break;
        case 8: fn_8008D110(); break;
        case 9: break;
        }
        switch (lbl_801FF608) {
        case 0:
            fn_8008D2C4(0);
            fn_8008DBD8(0);
            break;
        case 1:
            fn_8008D594(0);
            fn_8008DBD8(0);
            break;
        case 2:
            fn_8008D2C4(1);
            fn_8008D594(1);
            fn_8008DBD8(0);
            break;
        case 3:
            fn_8008D2C4(0);
            fn_8008D9BC(0);
            fn_8008D870(0);
            fn_8008DBD8(0);
            break;
        case 4:
            fn_8008D594(0);
            fn_8008DA5C(0);
            fn_8008D910(0);
            fn_8008DBD8(0);
            break;
        case 5:
            fn_8008D2C4(1);
            fn_8008D594(1);
            fn_8008D870(1);
            fn_8008D910(1);
            fn_8008DBD8(0);
            break;
        case 6:
            fn_8008D2C4(0);
            fn_8008D9BC(0);
            fn_8008D870(0);
            fn_8008DBD8(0);
            break;
        case 7:
            fn_8008D594(0);
            fn_8008DA5C(0);
            fn_8008D910(0);
            fn_8008DBD8(0);
            break;
        case 8:
            fn_8008D2C4(1);
            fn_8008D594(1);
            fn_8008D9BC(1);
            fn_8008DA5C(1);
            fn_8008D870(1);
            fn_8008D910(1);
            fn_8008DBD8(0);
            break;
        case 9:
            fn_8008D870(1);
            fn_8008D910(1);
            fn_8008DB0C();
            fn_8008DBD8(0);
            break;
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        *arg0 = -1;
        fn_800085D0();
        break;
    }
    return 0;
}

void fn_8008B5EC(void) {

}

void fn_8008B5F0(void) {
    extern u8 lbl_8020000B;
    extern f32 lbl_80200DB0;
    extern char lbl_801A8760[];
    extern void fn_800132CC(u8 *);
    extern void fn_8008B824();
    extern void fn_8008C338();
    extern s32 fn_8008B6FC(void);
    void *GObj_Create(s32, s32, s32);
    void fn_801631CC(void *, u8, s32);
    void GObj_SetupGXLinkMax(void *, void *, s32);
    void HSD_GObj_SetupProc(void *, void *, s32);
    void *fn_80007870(void *, s32);
    void GObj_InitUserData(void *, s32, void *, void *);
    void HSD_CObjGetInterest(s32, f32 *);
    void HSD_CObjGetEyePosition(s32, f32 *);
    f32 fn_801446C4(s32);
    f32 HSD_CObjGetFov(s32);
    u8 *n = GObj_Create(0, 0, 0x80);
    s32 o = fn_8008B6FC();
    f32 *p;
    fn_801631CC(n, lbl_8020000B, o);
    GObj_SetupGXLinkMax(n, fn_800132CC, 0xA);
    *(s32 *)(n + 0x24) = 0x40100001;
    *(s32 *)(n + 0x20) = 0;
    HSD_GObj_SetupProc(n, fn_8008B824, 0);
    p = fn_80007870(lbl_801A8760, 0x2C);
    memset(p, 0, 0x2C);
    HSD_CObjGetInterest(o, p + 5);
    HSD_CObjGetEyePosition(o, p + 2);
    p[9] = HSD_CObjGetFov(o);
    p[10] = fn_801446C4(o);
    p[8] = lbl_80200DB0;
    GObj_InitUserData(n, 0, fn_8008C338, p);
}

s32 fn_8008B6FC(void) {
    extern f32 lbl_80200DB0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DB8;
    extern f32 lbl_80200DBC;
    extern f32 lbl_80200DC0;
    extern f32 lbl_80200DC4;
    extern f32 lbl_80200DC8;
    extern f32 lbl_80200DCC;
    u8 sp24[12];
    u8 sp14[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, sp14);
    HSD_CObjGetScissor(o, sp24);
    HSD_CObjSetViewportfx4(o, lbl_80200DB4, lbl_80200DB8, lbl_80200DB4, lbl_80200DBC);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_80200DB4;
    p[1] = lbl_80200DC0;
    p[2] = lbl_80200DC4;
    HSD_CObjSetEyePosition(o, p);
    p[0] = lbl_80200DB4;
    p[1] = lbl_80200DC0;
    p[2] = lbl_80200DB4;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, lbl_80200DB4);
    HSD_CObjSetNear(o, lbl_80200DB0);
    HSD_CObjSetFar(o, lbl_80200DC8);
    HSD_CObjSetOrtho(o, lbl_80200DB4, lbl_80200DBC, lbl_80200DB4, lbl_80200DB8);
    HSD_CObjSetPerspective(o, lbl_80200DC0, lbl_80200DCC);
    return o;
}

void fn_8008B824(void *arg0) {
    extern void fn_8008BA28(int, void *, f32, f32);
    extern void fn_8008BB8C(int, void *, f32, f32);
    extern void fn_8008BC9C(int, void *, f32, f32);
    extern void fn_8008C154(int, void *);
    extern u8 lbl_80188450[];
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801FE9A0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DD0;
    extern f32 lbl_80200DD4;
    extern f32 lbl_80200DD8;
    char *p = *(char **)((char *)arg0 + 0x2C);
    int a = *(int *)((char *)arg0 + 0x28);
    u8 *s = lbl_80188450;
    s16 v;
    int x;
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 1) {
        v = *(s16 *)(p + 4);
        x = (0 >= v) ? (0) : (v - 1);
        *(s16 *)(p + 4) = x;
    }
    if (*(u32 *)(lbl_801A8C74 + 0x28) & 2) {
        v = *(s16 *)(p + 4);
        if (3 <= v) x = 3; else x = v + 1;
        *(s16 *)(p + 4) = x;
    }
    switch (*(s16 *)(p + 4)) {
    case 0:
        fn_8008BA28(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 1:
        fn_8008BB8C(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 2:
        fn_8008BC9C(a, p, *(f32 *)(lbl_801A8C74 + 0xC), *(f32 *)(lbl_801A8C74 + 0x10));
        break;
    case 3:
        if (lbl_80200DB4 != *(f32 *)(lbl_801A8C74 + 0xC) || lbl_80200DB4 != *(f32 *)(lbl_801A8C74 + 0x10)) {
            f32 z = lbl_80200DB4;
            f32 y = lbl_80200DD0;
            *(f32 *)(p + 0xC) = y;
            *(f32 *)(p + 8) = z;
            *(f32 *)(p + 0x10) = lbl_80200DD4;
            *(f32 *)(p + 0x18) = y;
            *(f32 *)(p + 0x14) = z;
            *(f32 *)(p + 0x1C) = z;
            *(f32 *)(p + 0x24) = lbl_80200DD8;
            *(f32 *)(p + 0x28) = z;
        }
        break;
    }
    fn_8008C154(a, p);
    fn_800087DC(0x30, 0x20);
    switch (*(s16 *)(p + 4)) {
    case 0: fn_80008924((char *)s + 0x160); return;
    case 1: fn_80008924((char *)s + 0x170); return;
    case 2: fn_80008924((char *)s + 0x180); return;
    case 3: fn_80008924((char *)&lbl_801FE9A0); return;
    }
}

void fn_8008BA28(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80179D20;
    extern f32 lbl_80200DB4, lbl_80200DDC, lbl_80200DE0, lbl_80200DE4, lbl_80200DE8, lbl_80200DEC;
    void fn_8008C0D4(s32, void *);
    f32 fn_8008C11C(s32);
    f32 acosf(f32);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(s32, void *, s32);
    void PSVECScale(void *, void *, f32);
    void PSVECNormalize(void *, void *);
    f32 PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    V3f sp60;
    V3f sp54;
    V3f sp48 = lbl_80179D20;
    f32 sp18[12];
    f32 b, a;
    if (lbl_80200DB4 != farg0 || lbl_80200DB4 != farg1) {
        fn_8008C0D4(arg1, &sp60);
        a = lbl_80200DDC * acosf(PSVECDotProduct(&sp60, &sp48));
        b = lbl_80200DE0 * farg1;
        if (a + b > lbl_80200DE4) b = lbl_80200DE4 - a;
        if (a + b < lbl_80200DE8) b = lbl_80200DE8 - a;
        PSVECCrossProduct(&sp48, &sp60, &sp54);
        PSVECNormalize(&sp54, &sp54);
        PSMTXRotAxisRad(sp18, &sp54, lbl_80200DEC * b);
        PSMTXMultVec(sp18, &sp60, &sp60);
        b = fn_8008C11C(arg1);
        PSMTXRotAxisRad(sp18, &sp48, lbl_80200DEC * (lbl_80200DE0 * farg0));
        PSMTXMultVec(sp18, &sp60, &sp60);
        PSVECScale(&sp60, &sp60, b);
        PSVECSubtract(arg1 + 0x14, &sp60, arg1 + 8);
    }
}

extern f32 lbl_80200DB4;
extern f64 lbl_80200E10;
extern f64 lbl_80200E18;
void fn_8008BB8C(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DEC;
    extern f32 lbl_80200DF0;
    extern f32 lbl_80200DF4;
    extern f32 lbl_80200DF8;
    char sp24[12];
    char sp18[12];
    void fn_8008BEE4(s32, void *);
    void fn_8008BD1C(s32, void *);
    f32 fn_8008C11C(s32);
    f32 tanf(f32, f32);
    void PSVECAdd(void *, void *, void *);
    void PSVECScale(void *, void *, f32);
    if (lbl_80200DB4 != farg0 || lbl_80200DB4 != farg1) {
        f32 len, b;
        fn_8008BEE4(arg1, sp24);
        fn_8008BD1C(arg1, sp18);
        len = fn_8008C11C(arg1);
        b = lbl_80200DF0 * (lbl_80200DF4 * (len * tanf(lbl_80200DEC * *(f32 *)(arg1 + 0x24) * lbl_80200DF8, lbl_80200DEC)));
        PSVECScale(sp24, sp24, b * -farg0);
        PSVECScale(sp18, sp18, b * farg1);
        PSVECAdd((void *)(arg1 + 0x14), sp24, (void *)(arg1 + 0x14));
        PSVECAdd((void *)(arg1 + 0x14), sp18, (void *)(arg1 + 0x14));
        PSVECAdd((void *)(arg1 + 8), sp24, (void *)(arg1 + 8));
        PSVECAdd((void *)(arg1 + 8), sp18, (void *)(arg1 + 8));
    }
}

void fn_8008BC9C(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    extern f32 lbl_80200DB0;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    char sp18[12];
    void fn_8008C0D4(s32, void *);
    f32 fn_8008C11C(s32);
    void PSVECSubtract(s32, void *, s32);
    void PSVECScale(void *, void *, f32, f32);
    if (lbl_80200DB4 != farg1) {
        f32 len;
        fn_8008C0D4(arg1, sp18);
        len = fn_8008C11C(arg1);
        PSVECScale(sp18, sp18, len * (lbl_80200DE8 - (lbl_80200DB0 * farg1)), lbl_80200DB0);
        PSVECSubtract(arg1 + 0x14, sp18, arg1 + 8);
    }
}

void fn_8008BD1C(s32 arg0, void *arg1) {
    extern f32 lbl_80200DB4;
    extern f64 lbl_80200E00;
    extern f64 lbl_80200E08;
    extern f64 lbl_80200E10;
    extern f64 lbl_80200E18;
    void fn_8008C0D4(s32, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 a[3];
    f32 b[3];
    char q[12];
    char m[48];
    f32 d;
    fn_8008C0D4(arg0, a);
    if (lbl_80200E00 - __fabs(a[1]) < lbl_80200E08) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            volatile f32 s2;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad(m, a, -*(f32 *)(arg0 + 0x28));
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, arg1);
}

void fn_8008BEE4(s32 arg0, void *arg1) {
    extern f64 lbl_80200E00;
    extern f64 lbl_80200E08;
    void fn_8008C0D4(s32, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 d;
    char v1[12];
    char v0[12];
    char m[48];
    char q[12];
    f32 b[3];
    f32 a[3];
    volatile f32 pad;
    fn_8008C0D4(arg0, v0);
    fn_8008C0D4(arg0, a);
    if (lbl_80200E00 - __fabs(a[1]) < lbl_80200E08) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_80200DB4) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            r = lbl_80200E10 * r * -(((f64) d * (r * r)) - lbl_80200E18);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad(m, a, -*(f32 *)(arg0 + 0x28));
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, v1);
    PSVECCrossProduct(v1, v0, arg1);
    PSVECNormalize(arg1, arg1);
}

void fn_8008C0D4(s32 arg0, s32 arg1) {
    M2C_UNK PSVECSubtract(s32, s32, s32, s32);
    M2C_UNK PSVECNormalize(s32, s32);
    PSVECSubtract(arg0 + 0x14, arg0 + 8, arg1, arg0);
    PSVECNormalize(arg1, arg1);
}

void fn_8008C11C(s32 arg0) {
    void PSVECSubtract(s32, s32, void *);
    void PSVECMag(void *);
    char spC[8];
    PSVECSubtract(arg0 + 0x14, arg0 + 8, spC);
    PSVECMag(spC);
}

void HSD_CObjGetEyePosition(s32, f32 *);
void HSD_CObjGetInterest(s32, f32 *);
f32 fn_801446C4(s32);
f32 HSD_CObjGetFov(s32);
void HSD_CObjSetFov(s32, f32);
void fn_8008C154(s32 o, f32 *p) {
    f32 v;
    f32 *dp;
    f32 b[3];
    f32 a[3];
    f32 d[3];

    dp = d;
    HSD_CObjGetEyePosition(o, a);
    dp[0] = p[2] - a[0];
    dp[1] = p[3] - a[1];
    dp[2] = p[4] - a[2];
    dp[0] = p[8] * dp[0];
    dp[1] *= p[8];
    dp[2] *= p[8];
    a[0] += dp[0];
    a[1] += dp[1];
    a[2] += dp[2];
    HSD_CObjSetEyePosition(o, a);
    HSD_CObjGetInterest(o, b);
    dp[0] = p[5] - b[0];
    dp[1] = p[6] - b[1];
    dp[2] = p[7] - b[2];
    dp[0] = p[8] * dp[0];
    dp[1] *= p[8];
    dp[2] *= p[8];
    b[0] += dp[0];
    b[1] += dp[1];
    b[2] += dp[2];
    HSD_CObjSetInterest(o, b);
    v = fn_801446C4(o);
    HSD_CObjSetRoll(o, p[8] * (p[10] - v) + v);
    v = HSD_CObjGetFov(o);
    HSD_CObjSetFov(o, p[8] * (p[9] - v) + v);
}

void *fn_8008C304(void) {
    extern void **lbl_801FFFEC;
    while (*lbl_801FFFEC != 0) {
        HSD_GObjFree();
    }
    return *lbl_801FFFEC;
}

void fn_8008C338(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_8008C364(void) {
    s32 GObj_Create(s32, s32, s32);
    void GObj_SetupGXLink(s32, void *, s32, s32);
    void HSD_GObj_SetupProc(s32, void *, s32);
    extern char fn_8008C3C8[];
    extern char fn_8008C3CC[];
    s32 temp = GObj_Create(0xA000, 0x28, 0x80);
    GObj_SetupGXLink(temp, fn_8008C3CC, 0x1E, 0x80);
    HSD_GObj_SetupProc(temp, fn_8008C3C8, 0);
}

void fn_8008C3C8(void) {

}

void fn_8008C3CC(void) {
    extern s32 lbl_801FF608;
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DC0;
    extern f32 lbl_80200E20;
    extern f32 lbl_80200E24;
    extern f32 lbl_80200E28;
    extern void HSD_StateSetZMode(s32, s32, s32);
    u8 sp14[0x30];
    s32 pad[3];
    s32 i;
    f32 lim, nlim, x;
    if (lbl_801FF608 > 10) {
        HSD_StateInitDirect(0, 2);
        HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
        GXLoadPosMtxImm(sp14, 0);
        HSD_StateSetLineWidth(0xC, 5);
        GXBegin(0xA8, 0, 6);
        PV_80091CEC(lbl_80200E20, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200E24, lbl_80200DB4, lbl_80200DB4, 0xFF, 0, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E20, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200E24, lbl_80200DB4, 0, 0xFF, 0, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E20, 0, 0, 0xFF, 0xFF)
        PV_80091CEC(lbl_80200DB4, lbl_80200DB4, lbl_80200E24, 0, 0, 0xFF, 0xFF)
        HSD_StateInitDirect(0, 2);
        HSD_StateSetZMode(1, 3, 1);
        HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (void *)sp14);
        GXLoadPosMtxImm(sp14, 0);
        HSD_StateSetLineWidth(6, 5);
        GXBegin(0xA8, 0, 0x54);
        lim = lbl_80200E28;
        nlim = -lim;
        for (i = -10; i < 11; i++) {
            x = lbl_80200DC0 * (f32)i;
            PV_80091CEC(x, lbl_80200DB4, nlim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(x, lbl_80200DB4, lim, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(nlim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
            PV_80091CEC(lim, lbl_80200DB4, x, 0x7F, 0x7F, 0x7F, 0xFF)
        }
    }
}

void *fn_8008C608(void) {
    extern struct { u8 pad[0xA0]; void *unkA0; } *lbl_801FFFEC;
    while (lbl_801FFFEC->unkA0 != 0) {
        HSD_GObjFree();
    }
    return lbl_801FFFEC->unkA0;
}

void fn_8008C63C(void) {
    char *s = (char *)lbl_80188450;
    if (lbl_801A8C34[9] & 0x40) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9BC += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9BC -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9C0 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9C0 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9C4 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9C4 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x800) {
            lbl_801FE9C8 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x400) {
            lbl_801FE9C8 -= lbl_80200DE8;
        }
    } else if (lbl_801A8C34[9] & 0x20) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9B4 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9B4 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9B8 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9B8 -= lbl_80200DE8;
        }
    } else {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9A8 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9A8 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9AC += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9AC -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9B0 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9B0 -= lbl_80200DE8;
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9AC = lbl_80200DC0;
        lbl_801FE9A8 = lbl_80200E38;
        lbl_801FE9B0 = lbl_80200E3C;
        lbl_801FE9B4 = lbl_80200E40;
        lbl_801FE9B8 = lbl_80200DE0;
        lbl_801FE9BC = lbl_80200E44;
        lbl_801FE9C0 = lbl_80200E24;
        lbl_801FE9C4 = lbl_80200DC0;
        lbl_801FE9C8 = lbl_80200DE8;
    }
    fn_80008924(s + 0x190, lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0);
    fn_80008924(s + 0x1AC, lbl_801FE9B4, lbl_801FE9B8);
    fn_80008924(s + 0x1C0, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4);
    fn_80008924(s + 0x1DC, lbl_801FE9C8);
}

void fn_8008C918(void) {
    char *s = (char *)lbl_80188450;
    if (lbl_801A8C34[9] & 0x40) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9E0 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9E0 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9E4 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9E4 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9E8 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9E8 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x800) {
            lbl_801FE9EC += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x400) {
            lbl_801FE9EC -= lbl_80200DE8;
        }
    } else if (lbl_801A8C34[9] & 0x20) {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9D8 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9D8 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9DC += (short)lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9DC -= lbl_80200DE8;
        }
    } else {
        if (lbl_801A8C34[10] & 0x80000) {
            lbl_801FE9CC += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x40000) {
            lbl_801FE9CC -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x10000) {
            lbl_801FE9D0 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x20000) {
            lbl_801FE9D0 -= lbl_80200DE8;
        }
        if (lbl_801A8C34[10] & 0x100) {
            lbl_801FE9D4 += lbl_80200DE8;
        } else if (lbl_801A8C34[10] & 0x200) {
            lbl_801FE9D4 -= lbl_80200DE8;
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9D0 = lbl_80200E44;
        lbl_801FE9CC = lbl_80200E48;
        lbl_801FE9D4 = lbl_80200E4C;
        lbl_801FE9D8 = lbl_80200E40;
        lbl_801FE9DC = lbl_80200DE0;
        lbl_801FE9E0 = lbl_80200E44;
        lbl_801FE9E4 = lbl_80200E24;
        lbl_801FE9E8 = lbl_80200DC0;
        lbl_801FE9EC = lbl_80200DE8;
    }
    fn_80008924(s + 0x190, lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4);
    fn_80008924(s + 0x1AC, lbl_801FE9D8, lbl_801FE9DC);
    fn_80008924(s + 0x1C0, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8);
    fn_80008924(s + 0x1DC, lbl_801FE9EC);
}

void fn_8008CBF4(void) {
    extern void fn_80008924(const char *, ...);
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_80200DB0, lbl_80200DF4, lbl_80200E20, lbl_80200E44, lbl_80200E50;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9FC += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9FC -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA00 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA00 -= lbl_80200DB0;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FE9F0 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FE9F0 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FE9F4 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FE9F4 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FE9F8 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FE9F8 -= lbl_80200DB0;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FE9F0 = lbl_80200E20;
        lbl_801FE9F4 = lbl_801FE9FC = lbl_80200E44;
        lbl_801FE9F8 = lbl_80200E50;
        lbl_801FEA00 = lbl_80200DF4;
    }
    fn_80008924(lbl_8018863C, lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8);
    fn_80008924(lbl_801885FC, lbl_801FE9FC, lbl_801FEA00);
}

void fn_8008CDA8(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB0, lbl_80200DF4, lbl_80200E44, lbl_80200E50, lbl_80200E54;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA10 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA10 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA14 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA14 -= lbl_80200DB0;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA04 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA04 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA08 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA08 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA0C += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA0C -= lbl_80200DB0;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA04 = lbl_80200E54;
        lbl_801FEA10 = lbl_801FEA08 = lbl_80200E44;
        lbl_801FEA0C = lbl_80200E50;
        lbl_801FEA14 = lbl_80200DF4;
    }
    fn_80008924(lbl_8018863C, lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C);
    fn_80008924(lbl_801885FC, lbl_801FEA10, lbl_801FEA14);
}

void fn_8008CF5C(void) {
    extern u32 lbl_801A8C34[];
    extern char lbl_801885FC[], lbl_8018863C[];
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_80200DB0, lbl_80200DF4, lbl_80200E44, lbl_80200E50, lbl_80200E20;
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA24 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA24 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA28 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA28 -= lbl_80200DB0;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA18 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA18 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA1C += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA1C -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA20 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA20 -= lbl_80200DB0;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA18 = lbl_80200E20;
        lbl_801FEA1C = lbl_801FEA24 = lbl_80200E44;
        lbl_801FEA20 = lbl_80200E50;
        lbl_801FEA28 = lbl_80200DF4;
    }
    fn_80008924(lbl_8018863C, lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20);
    fn_80008924(lbl_801885FC, lbl_801FEA24, lbl_801FEA28);
}

void fn_8008D110(void) {
    if (!(lbl_801A8C34[9] & 0x40)) {
        if (lbl_801A8C34[9] & 0x20) {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA38 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA38 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA3C += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA3C -= lbl_80200DB0;
            }
        } else {
            if (lbl_801A8C34[10] & 0x80000) {
                lbl_801FEA2C += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x40000) {
                lbl_801FEA2C -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x10000) {
                lbl_801FEA30 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x20000) {
                lbl_801FEA30 -= lbl_80200DB0;
            }
            if (lbl_801A8C34[10] & 0x100) {
                lbl_801FEA34 += lbl_80200DB0;
            } else if (lbl_801A8C34[10] & 0x200) {
                lbl_801FEA34 -= lbl_80200DB0;
            }
        }
    }
    if (lbl_801A8C34[10] & 0x1000) {
        lbl_801FEA2C = lbl_80200E54;
        lbl_801FEA30 = lbl_801FEA38 = lbl_80200E44;
        lbl_801FEA34 = lbl_80200E50;
        lbl_801FEA3C = lbl_80200DF4;
    }
    fn_80008924(lbl_8018863C, lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34);
    fn_80008924(lbl_801885FC, lbl_801FEA38, lbl_801FEA3C);
}

extern f32 lbl_801FE9A8, lbl_801FE9AC, lbl_801FE9B0, lbl_801FE9B4, lbl_801FE9B8, lbl_801FE9BC, lbl_801FE9C0, lbl_801FE9C4, lbl_801FE9C8;
extern f32 lbl_801FE9CC, lbl_801FE9D0, lbl_801FE9D4, lbl_801FE9D8, lbl_801FE9DC, lbl_801FE9E0, lbl_801FE9E4, lbl_801FE9E8, lbl_801FE9EC;
extern f32 lbl_80200DB4, lbl_80200DC0, lbl_80200E58, lbl_80200E5C, lbl_80200E60;
void fn_8008D2C4(s32 arg0) {
    f32 pos[18][3];
    f32 dy[18];
    f32 a[3];
    f32 b[3];
    f32 e0, e1;
    f32 sx, sy, sz, sw;
    f32 x, y, z;
    s32 i;

    if (arg0 != 0) {
        x = lbl_801FE9CC; y = lbl_801FE9D0; z = lbl_801FE9D4;
        e0 = lbl_801FE9D8; e1 = lbl_801FE9DC;
        sx = lbl_801FE9E0; sy = lbl_801FE9E4; sz = lbl_801FE9E8; sw = lbl_801FE9EC;
    } else {
        x = lbl_801FE9A8; y = lbl_801FE9AC; z = lbl_801FE9B0;
        e0 = lbl_801FE9B4; e1 = lbl_801FE9B8;
        sx = lbl_801FE9BC; sy = lbl_801FE9C0; sz = lbl_801FE9C4; sw = lbl_801FE9C8;
    }
    for (i = 0; i < 18; i++) {
        s32 k;
        pos[i][0] = sx * *(f32 *)((char *)lbl_801FF46C + (((s32)(lbl_80200E58 * (lbl_80200E5C * (f32)i - lbl_80200DC0))) + 2 & 0xFFFC));
        pos[i][1] = sy * *(f32 *)((char *)lbl_801FF46C + (((s32)(lbl_80200E58 * (lbl_80200E60 + lbl_80200E5C * (f32)i))) + 2 & 0xFFFC));
        k = (s32)(lbl_80200E58 * (lbl_80200E5C * (f32)i)) + 2;
        pos[i][2] = sz * lbl_801FF46C[((k >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * lbl_801FF46C[((k >> 2) + 0x1000) & 0x3FFF];
    }
    a[0] = e0;
    a[1] = e1;
    for (i = 0; i < 18; i++) {
        b[0] = x + pos[i][0];
        b[1] = (y + pos[i][1]) - dy[i];
        b[2] = z + pos[i][2];
        fn_800ABDBC(0x61, b, a, i == 0 ? -1 : 0x808080FF, 0x6A, 0, 0, 0x214, lbl_80200DB4);
    }
}

void fn_8008D594(s32 arg0) {
    f32 pos[18][3];
    f32 dy[18];
    f32 a[2];
    f32 b[3];
    f32 e0, e1;
    f32 sx, sy, sz, sw;
    f32 x, y, z;
    s32 i;

    if (arg0 != 0) {
        x = lbl_801FE9CC; y = lbl_801FE9D0; z = lbl_801FE9D4;
        e0 = -lbl_801FE9D8; e1 = lbl_801FE9DC;
        sx = lbl_801FE9E0; sy = lbl_801FE9E4; sz = lbl_801FE9E8; sw = lbl_801FE9EC;
    } else {
        x = lbl_801FE9A8; y = lbl_801FE9AC; z = lbl_801FE9B0;
        e0 = -lbl_801FE9B4; e1 = lbl_801FE9B8;
        sx = lbl_801FE9BC; sy = lbl_801FE9C0; sz = lbl_801FE9C4; sw = lbl_801FE9C8;
    }
    for (i = 0; i < 18; i++) {
        s32 k;
        pos[i][0] = sx * *(f32 *)((char *)lbl_801FF46C + (((s32)(lbl_80200E58 * (lbl_80200E5C * (f32)i - lbl_80200DC0))) + 2 & 0xFFFC));
        pos[i][1] = sy * *(f32 *)((char *)lbl_801FF46C + (((s32)(lbl_80200E58 * (lbl_80200E60 + lbl_80200E5C * (f32)i))) + 2 & 0xFFFC));
        k = (s32)(lbl_80200E58 * (lbl_80200E5C * (f32)i)) + 2;
        pos[i][2] = sz * lbl_801FF46C[((k >> 2) + 0x1000) & 0x3FFF];
        dy[i] = sw * lbl_801FF46C[((k >> 2) + 0x1000) & 0x3FFF];
    }
    a[0] = e0;
    a[1] = e1;
    for (i = 0; i < 18; i++) {
        b[0] = -(x + pos[i][0]);
        b[1] = (y + pos[i][1]) - dy[i];
        b[2] = z + pos[i][2];
        fn_800ABDBC(0x61, b, a, i == 0 ? -1 : 0x808080FF, 0x6A, 0, 0, 0x214, lbl_80200DB4);
    }
}

void fn_8008D870(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x10000, 0, 0x214, lbl_80200DB4);
}

void fn_8008D910(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FE9F0, lbl_801FE9F4, lbl_801FE9F8, lbl_801FE9FC, lbl_801FEA00;
    extern f32 lbl_801FEA04, lbl_801FEA08, lbl_801FEA0C, lbl_801FEA10, lbl_801FEA14;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA04;
        a[1] = lbl_801FEA08;
        a[2] = lbl_801FEA0C;
        b[0] = lbl_801FEA10;
        b[1] = lbl_801FEA14;
    } else {
        a[0] = -lbl_801FE9F0;
        a[1] = lbl_801FE9F4;
        a[2] = lbl_801FE9F8;
        b[0] = lbl_801FE9FC;
        b[1] = lbl_801FEA00;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x11010, 0, 0x214, lbl_80200DB4);
}

void fn_8008D9BC(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = lbl_801FEA24;
        b[1] = lbl_801FEA28;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void fn_8008DA5C(s32 arg0) {
    extern void fn_800ABDBC(s32, f32 *, f32 *, s32, s32, s32, s32, s32, f32);
    extern f32 lbl_801FEA18, lbl_801FEA1C, lbl_801FEA20, lbl_801FEA24, lbl_801FEA28;
    extern f32 lbl_801FEA2C, lbl_801FEA30, lbl_801FEA34, lbl_801FEA38, lbl_801FEA3C;
    extern f32 lbl_80200DB4;
    f32 b[2];
    f32 a[3];
    if (arg0 != 0) {
        a[0] = -lbl_801FEA2C;
        a[1] = lbl_801FEA30;
        a[2] = lbl_801FEA34;
        b[0] = -lbl_801FEA38;
        b[1] = lbl_801FEA3C;
    } else {
        a[0] = -lbl_801FEA18;
        a[1] = lbl_801FEA1C;
        a[2] = lbl_801FEA20;
        b[0] = -lbl_801FEA24;
        b[1] = lbl_801FEA28;
    }
    fn_800ABDBC(0x61, a, b, -1, 0x6A, 0x30000, 0, 0x214, lbl_80200DB4);
}

void fn_8008DB0C(void) {
    extern f32 lbl_80200DB4;
    extern f32 lbl_80200DE8;
    void fn_800A5F34(s16 arg0, s32 arg1);
    void fn_800A5FDC(s32 a);
    void fn_800A6050(s32 arg0);
    void fn_800A60AC(f32 farg0);
    void fn_800A60C0(f32 farg0);
    fn_800A5F34(0x6B, 7);
    fn_800A5F90(1, 0, 0);
    fn_800A600C(0x140, 0xA0);
    fn_800A6038(0x280, 0xF0);
    fn_800A6050(-1);
    fn_800A60AC(lbl_80200DE8);
    fn_800A60C0(lbl_80200DB4);
    fn_800A5FDC(0x4000);
    fn_800A6218();
    fn_800A5F34(0x6B, 6);
    fn_800A5F90(4, 0, 0);
    fn_800A600C(0x140, 0xA0);
    fn_800A6038(0x140, 0xC0);
    fn_800A6050(-1);
    fn_800A60AC(lbl_80200DE8);
    fn_800A60C0(lbl_80200DB4);
    fn_800A5FDC(0x4000);
    fn_800A6218();
}

typedef struct Work80188450 {
    u8 pad0[0x204];
    f32 unk204[4];
    f32 unk214[4];
} Work80188450;

typedef struct TitleWork {
    u8 pad0[0x204];
    f32 rot[2][4];
} TitleWork;

void fn_8008DBD8(s32 arg0) {
    extern f32 lbl_80200DB4, lbl_80200DE8, lbl_80200E68;
    void fn_800A5ED8(s32, s32);
    void fn_800A5F34(s16 arg0, s32 arg1);
    void fn_800A5F90(s8 a, s8 b, s8 c);
    void fn_800A5FDC(s32 a);
    void fn_800A600C(s16 arg0, s16 arg1);
    void fn_800A6038(s16 arg0, s16 arg1);
    void fn_800A6218(void);
    void fn_800A60AC(f32 farg0);
    void fn_800A60C0(f32 farg0);
    void fn_800A6050(s32);
    Work80188450 *work = (Work80188450 *)lbl_80188450;
    f32 *angle;
    s32 j;
    s32 i;
    s32 a[4][2] = {{3, 0}, {3, 1}, {2, 0}, {1, 0}};
    s32 b[4][2] = {{0x200, 0x200}, {0x200, 0x200}, {0x1A0, 0x1A0}, {0x160, 0x180}};
    work->unk204[0] += 0.1f;
    work->unk204[1] -= 0.1f;
    work->unk204[2] += 0.1f;
    work->unk214[0] += 0.2f;
    work->unk214[1] -= 0.2f;
    work->unk214[2] += 0.2f;
    for (i = 0; i < 4; i++) {
        angle = &work->unk204[i];
        fn_800A5F34(0x69, 3);
        fn_800A5F90((u8)a[i][0], (u8)a[i][1], 0);
        fn_800A600C(0xA0, 0x78);
        fn_800A6038((s16)b[i][0], (s16)b[i][0]);
        fn_800A6050(0xFF000080);
        fn_800A60AC(lbl_80200DE8);
        fn_800A60C0(*angle);
        fn_800A5FDC(0x4000);
        fn_800A6218();
    }
    for (j = 0; j < 4; j++) {
        angle = &work->unk214[j];
        fn_800A5F34(0x69, 4);
        fn_800A5F90((u8)a[j][0], (u8)a[j][1], 0);
        fn_800A600C(0x280, 0x1E0);
        fn_800A6038((s16)b[j][0], (s16)b[j][0]);
        fn_800A6050(0x808080);
        fn_800A60AC(lbl_80200E68);
        fn_800A60C0(*angle);
        fn_800A5FDC(0x4000);
        fn_800A6218();
    }
    if (arg0 == 0) return;
    if (arg0 == 1) {
        fn_800A5ED8(0x6A, 5);
        fn_800A5F90(2, 0, 0);
        fn_800A600C(0x140, 0);
        fn_800A6038(0x140, 0x1E0);
        fn_800A6050(-1);
        fn_800A60AC(lbl_80200DE8);
        fn_800A60C0(lbl_80200DB4);
        fn_800A5FDC(0x4000);
        fn_800A6218();
    } else if (arg0 == 2) {
        fn_800A5ED8(0x6A, 5);
        fn_800A5F90(2, 0, 0);
        fn_800A600C(0x140, 0);
        fn_800A6038(-0x140, 0x1E0);
        fn_800A6050(-1);
        fn_800A60AC(lbl_80200DE8);
        fn_800A60C0(lbl_80200DB4);
        fn_800A5FDC(0x4000);
        fn_800A6218();
    } else if (arg0 == 3) {
        fn_800A5ED8(0x6A, 5);
        fn_800A5F90(2, 0, 0);
        fn_800A600C(0x140, 0);
        fn_800A6038(0x140, 0x1E0);
        fn_800A6050(-1);
        fn_800A60AC(lbl_80200DE8);
        fn_800A60C0(lbl_80200DB4);
        fn_800A5FDC(0x4000);
        fn_800A6218();
        fn_800A5ED8(0x6A, 5);
        fn_800A5F90(2, 0, 0);
        fn_800A600C(0x140, 0);
        fn_800A6038(-0x140, 0x1E0);
        fn_800A6050(-1);
        fn_800A60AC(lbl_80200DE8);
        fn_800A60C0(lbl_80200DB4);
        fn_800A5FDC(0x4000);
        fn_800A6218();
    }
}
