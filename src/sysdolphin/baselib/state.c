/* 0x8013C7DC-0x8013D2A0. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern s32 lbl_801FFE6C;
extern s32 lbl_801FFE70;
extern s32 lbl_801FFE74;
extern s32 lbl_801FFE78;
extern u8 lbl_801FFE7C;
extern s32 lbl_801FFE80;
extern u8 lbl_801FFE84;
extern s32 lbl_801FFE88;
extern u8 lbl_801FFE8C;
extern s32 lbl_801FFE90;
extern s32 lbl_801FFE94;
extern u8 lbl_801FFE98;
extern u8 lbl_801FFE99;
extern u8 lbl_801FFE9A;
extern u8 lbl_801FFE9B;
extern u8 lbl_801FFE9C;
extern u8 lbl_801FFE9D;
extern u8 lbl_801FFE9E;
typedef struct {
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
} S_8013D7D8;
void fn_8013D738(void);
s32 fn_8013D774(void);
s32 fn_8013D77C(void);
void fn_8013D7A8(void);
void fn_8013D7D8(S_8013D7D8 *);
void fn_8013DC68(void);
void fn_8013C9F4(s32, s32);
void fn_8013C7DC(s32);
extern void fn_8013D320(void *);
void fn_8013C7DC(s32 arg0) {
    extern u8 lbl_801A5990[];
    extern f32 lbl_801F9900[];
    extern s32 lbl_801FF080;
    extern void fn_8013D64C(s32);
    extern s32 fn_8014073C(void);
    extern s32 fn_8014074C(void);
    extern s32 fn_80140754(void);
    extern s32 fn_8014075C(void);
    extern u8 *fn_801407B0(s32);
    extern u8 *fn_80140764(s32);
    extern void fn_80140B18(u8 *, s32 *, f32);
    extern void fn_80153CE0(u8 *, u8 *, u8 *);
    u8 *g = lbl_801A5990;
    s32 spC;
    s32 a, b, i, n;
    u32 c;
    u8 *p;
    u8 *q;
    u8 v;
    a = arg0 & 3;
    if (a == 0) a = 1;
    b = arg0 & 0x6000;
    if (b == 0) b = a << 13;
    c = arg0 & 8;
    if (c != 0 || ((arg0 & 4) && (b & 0x4000))) {
        fn_8013D64C(2);
    } else {
        fn_8013D64C(1);
    }
    if (c != 0) {
        *(s32 *)(g + 0x20) = fn_80140754();
        fn_8013D320(g);
        n = fn_8014075C();
        for (i = 0; i < n; i++) {
            p = fn_801407B0(i);
            if (p != 0) {
                spC = *(s32 *)(p + 0x10);
                fn_80140B18(p, &spC, lbl_801F9900[4]);
            }
        }
    }
    if (arg0 & 4) {
        q = fn_80140764(0x100);
        if (q != 0 && (*(u16 *)(q + 8) & 4)) {
            fn_80153CE0((u8 *)lbl_801F9900, q + 0x10, g + 0x3c);
        } else {
            *(s32 *)(g + 0x3c) = lbl_801FF080;
        }
        *(s32 *)(g + 0x4c) = (a & 2) ? 1 : 0;
        *(s32 *)(g + 0x50) = fn_8014073C();
        fn_8013D320(g + 0x30);
        if (b & 0x4000) {
            *(s32 *)(g + 0x64) = 3;
            fn_8013D320(g + 0x90);
        } else {
            *(s32 *)(g + 0x64) = 2;
        }
        *(s32 *)(g + 0x80) = fn_8014074C();
        if (q != 0 && (*(u16 *)(q + 8) & 0x10)) {
            v = q[0x13];
        } else {
            v = 0;
        }
        if (*(s32 *)(g + 0x80) != 0) {
            g[0x74] = 1;
            g[0x73] = 0xff;
            g[0x6f] = v;
        } else {
            g[0x74] = 0;
            g[0x73] = v;
        }
        fn_8013D320(g + 0x60);
        return;
    }
    *(s32 *)(g + 0xdc) = (a & 2) ? 1 : 0;
    fn_8013D320(g + 0xc0);
    *(s32 *)(g + 0x10c) = (b & 0x4000) ? 1 : 0;
    fn_8013D320(g + 0xf0);
}

void fn_8013CD94(s32, s32, s32, s32);
u8 fn_8013CE34(s32, s32, s32);
void fn_8013CF40(s32, u8, s32, s32, u8);
u8 fn_8013CFE8(s32);
u8 fn_8013D03C(s32);
u8 fn_8013D090(s32, u8);
u8 fn_8013D108(s32);
u8 fn_8013D15C(s32);
void fn_8013C9F4(s32 arg0, s32 arg1_) {
    u8 *arg1 = (u8 *)arg1_;
    s32 r3;
    u8 r3b;
    s32 r4;
    if (arg1 != NULL) {
        fn_8013CFE8(arg1[0] & 1);
        fn_8013D03C(arg1[0] & 2);
        fn_8013D090(arg1[0] & 4, arg1[3]);
        fn_8013CD94(arg1[4], arg1[5], arg1[6], arg1[7]);
        fn_8013CE34(arg1[0] & 0x10, arg1[8], arg1[0] & 0x20);
        fn_8013D108(arg1[0] & 8);
        fn_8013CF40(arg1[9], arg1[1], arg1[10], arg1[11], arg1[2]);
        fn_8013D15C(arg1[0] & 0x40);
        return;
    }
    fn_8013CFE8(1);
    fn_8013D03C(0);
    fn_8013D090(0, 0);
    if (arg0 & 0x40000000) {
        r3 = 1;
    } else {
        r3 = 0;
    }
    fn_8013CD94(r3, 4, 5, 0xF);
    if (arg0 & 0x20000000) {
        r3b = 0;
    } else {
        r3b = 1;
    }
    if (arg0 & 0x08000000) {
        r4 = 7;
    } else {
        r4 = 3;
    }
    fn_8013CE34(1, r4, r3b);
    if ((u32)(arg0 & 0x20000000) == 0 && (u32)(arg0 & 0x40000000) != 0) {
        fn_8013D108(0);
        fn_8013CF40(4, 0, 0, 4, 0);
    } else {
        fn_8013D108(1);
        fn_8013CF40(7, 0, 0, 7, 0);
    }
    fn_8013D15C(0);
}

void fn_8013CB88(s32 arg0, s32 arg1) {
    S_8013D7D8 s;
    if (fn_8013D774() == 0) {
        s.f4 = 0;
        s.f8 = fn_8013D77C();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        fn_8013D7D8(&s);
    }
    fn_8013C9F4(arg0, arg1);
    fn_8013DC68();
    fn_8013D7A8();
    fn_8013D738();
    fn_8013C7DC(arg0);
}

void fn_8013CC18(s32 arg0) {
    S_8013D7D8 s;
    if (fn_8013D774() == 0) {
        s.f4 = 0;
        s.f8 = fn_8013D77C();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        fn_8013D7D8(&s);
    }
    fn_8013C9F4(arg0, 0);
    fn_8013DC68();
    fn_8013D7A8();
    fn_8013D738();
    fn_8013C7DC(arg0);
}

void fn_8013CC9C(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0) {
    extern struct { s32 a; s32 b; s32 c; u8 d; } lbl_801F9900;
    extern f64 lbl_80201AD0;
    lbl_801F9900.a = *arg0;
    lbl_801F9900.b = *arg1;
    lbl_801F9900.c = *arg2;
    lbl_801F9900.d = lbl_80201AD0 * farg0;
}

void fn_8013CCE0(f32 farg0) {
    extern f32 lbl_801F9900[];
    lbl_801F9900[4] = farg0;
}

void fn_8013CCF0(u8 arg0, s32 arg1) {
    extern void GXSetLineWidth(u8, s32);
    extern u8 lbl_801FFE58;
    extern s32 lbl_801FFE5C;
    if (lbl_801FFE58 != arg0 || lbl_801FFE5C != arg1) {
        GXSetLineWidth(arg0, arg1);
        lbl_801FFE58 = arg0;
        lbl_801FFE5C = arg1;
    }
}

void fn_8013CD54(s32 arg0) {
    extern void GXSetCullMode(s32);
    extern s32 lbl_801FFE68;
    if (lbl_801FFE68 != arg0) {
        GXSetCullMode(arg0);
        lbl_801FFE68 = arg0;
    }
}

void fn_8013CD94(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK GXSetBlendMode(s32, s32, s32, s32);
    extern s32 lbl_801FFE6C;
    extern s32 lbl_801FFE70;
    extern s32 lbl_801FFE74;
    extern s32 lbl_801FFE78;
    if (((s32) lbl_801FFE6C != arg0) || ((s32) lbl_801FFE70 != arg1) || ((s32) lbl_801FFE74 != arg2) || ((s32) lbl_801FFE78 != arg3)) {
        GXSetBlendMode(arg0, arg1, arg2, arg3);
        lbl_801FFE6C = arg0;
        lbl_801FFE70 = arg1;
        lbl_801FFE74 = arg2;
        lbl_801FFE78 = arg3;
    }
}

u8 fn_8013CE34(s32 arg0, s32 arg1, s32 arg2) {
    u8 GXSetZMode(u8, s32, u8);
    u8 var_r31;
    u8 var_r30;
    u8 var_r3;
    u8 var_r5;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (arg2 != 0) {
        var_r30 = 1;
    } else {
        var_r30 = 0;
    }
    var_r5 = var_r30;
    if (((u8) lbl_801FFE7C != var_r31) || ((s32) lbl_801FFE80 != arg1) || ((u8) lbl_801FFE84 != var_r30)) {
        var_r3 = GXSetZMode(var_r3, arg1, var_r5);
        lbl_801FFE7C = var_r31;
        lbl_801FFE80 = arg1;
        lbl_801FFE84 = var_r30;
    }
    return var_r3;
}

void fn_8013CEDC(u8 arg0, s32 arg1) {
    extern void GXSetPointSize(u8, s32);
    extern u8 lbl_801FFE60;
    extern s32 lbl_801FFE64;
    if (lbl_801FFE60 != arg0 || lbl_801FFE64 != arg1) {
        GXSetPointSize(arg0, arg1);
        lbl_801FFE60 = arg0;
        lbl_801FFE64 = arg1;
    }
}

void fn_8013CF40(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4) {
    M2C_UNK GXSetAlphaCompare(s32, u8, s32, s32, u8);
    extern s32 lbl_801FFE88;
    extern u8 lbl_801FFE8C;
    extern s32 lbl_801FFE90;
    extern s32 lbl_801FFE94;
    extern u8 lbl_801FFE98;
    if (((s32) lbl_801FFE88 != arg0) || ((u8) lbl_801FFE8C != arg1) || ((s32) lbl_801FFE90 != arg2) || ((s32) lbl_801FFE94 != arg3) || ((u8) lbl_801FFE98 != arg4)) {
        GXSetAlphaCompare(arg0, arg1, arg2, arg3, arg4);
        lbl_801FFE88 = arg0;
        lbl_801FFE8C = arg1;
        lbl_801FFE90 = arg2;
        lbl_801FFE94 = arg3;
        lbl_801FFE98 = arg4;
    }
}

u8 fn_8013CFE8(s32 arg0) {
    u8 GXSetColorUpdate();
    extern u8 lbl_801FFE99;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE99 != var_r31) {
        var_r3 = GXSetColorUpdate();
        lbl_801FFE99 = var_r31;
    }
    return var_r3;
}

u8 fn_8013D03C(s32 arg0) {
    u8 GXSetAlphaUpdate();
    extern u8 lbl_801FFE9A;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9A != var_r31) {
        var_r3 = GXSetAlphaUpdate();
        lbl_801FFE9A = var_r31;
    }
    return var_r3;
}

u8 fn_8013D090(s32 arg0, u8 arg1) {
    u8 GXSetDstAlpha(u8, u8);
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (((u8) lbl_801FFE9B != var_r31) || ((u8) lbl_801FFE9C != arg1)) {
        var_r3 = GXSetDstAlpha(var_r3, arg1);
        lbl_801FFE9B = var_r31;
        lbl_801FFE9C = arg1;
    }
    return var_r3;
}

u8 fn_8013D108(s32 arg0) {
    u8 GXSetZCompLoc();
    extern u8 lbl_801FFE9D;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9D != var_r31) {
        var_r3 = GXSetZCompLoc();
        lbl_801FFE9D = var_r31;
    }
    return var_r3;
}

u8 fn_8013D15C(s32 arg0) {
    u8 GXSetDither();
    extern u8 lbl_801FFE9E;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9E != var_r31) {
        var_r3 = GXSetDither();
        lbl_801FFE9E = var_r31;
    }
    return var_r3;
}

void fn_8013D1B0(void) {
    extern s8 lbl_801FFE58;
    extern s8 lbl_801FFE60;
    extern s32 lbl_801FFE68;
    lbl_801FFE58 = 0;
    lbl_801FFE60 = 0;
    lbl_801FFE68 = -1;
}

void fn_8013D1C8(void) {
    M2C_UNK fn_801472A8();
    fn_801472A8();
}

void fn_8013D1E8(void) {
    lbl_801FFE6C = -1;
    lbl_801FFE70 = -1;
    lbl_801FFE74 = -1;
    lbl_801FFE78 = -1;
    lbl_801FFE7C = 0xFF;
    lbl_801FFE80 = -1;
    lbl_801FFE84 = 0xFF;
    lbl_801FFE88 = -1;
    lbl_801FFE8C = 0;
    lbl_801FFE90 = -1;
    lbl_801FFE94 = -1;
    lbl_801FFE98 = 0;
    lbl_801FFE99 = 0xFF;
    lbl_801FFE9A = 0xFF;
    lbl_801FFE9B = 0xFF;
    lbl_801FFE9C = 0;
    lbl_801FFE9D = 0xFF;
    lbl_801FFE9E = 0xFF;
}

void fn_8013D240(s32 arg0) {
    extern struct { s32 mask; void (*fn)(void); } lbl_801A5AB0[];
    int i = 0;
    s32 m;
    while ((m = lbl_801A5AB0[i].mask) != 0) {
        if (arg0 & m) {
            lbl_801A5AB0[i].fn();
        }
        i++;
    }
}
