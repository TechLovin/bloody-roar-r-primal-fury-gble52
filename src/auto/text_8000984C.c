/* 0x8000984C-0x8000B108. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_802001D0;
extern f64 lbl_802001D8;
extern f64 lbl_802001E0;
extern u8 lbl_8017B838[];
extern u8 lbl_801A8990[];
typedef struct Blk32 { s32 w[8]; } Blk32;
void HSD_PadInit(s32, void *, s32, void *);
void fn_80151E08(s32);
void fn_80009920(u8 *arg0);
void fn_80009A6C(void);
void OSGetResetCode(void);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern u32 lbl_801A8C34[];
extern char lbl_801A8760[];
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 fn_80008924(const char *, ...);
extern char lbl_801FD888;
extern char lbl_801FD890;
extern char lbl_801FD898;
extern char lbl_801FD88C;
extern char lbl_801FD868;
extern char lbl_801FD870;
extern char lbl_801FD878;
extern char lbl_801FD880;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void HSD_PadRumbleAdd();
void fn_8000A3D0(ObjA3 *);
void fn_8000A6B0(ObjA3 *);
void fn_8000A6E8(ObjA3 *);
void fn_8000A474(ObjA3 *);
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
void fn_800077F8();
s32 fn_80008924(const char *fmt, ...);
void fn_80008FE4(void);
void fn_8000984C(void) {
    HSD_PadInit(5, lbl_801A8990, 0xC, lbl_801A8990 + 0x104);
    fn_80151E08(3);
    *(Blk32 *)(lbl_801A8990 + 0x284) = *(Blk32 *)lbl_8017B838;
    fn_80009920((u8 *)1);
    fn_80009A6C();
    OSGetResetCode();
}

void fn_800098EC(void) {
    extern void HSD_PadRenewRawStatus(s32, void *);
    s32 v = *(s32 *)(lbl_801A8D78 + 0x30);
    *(s32 *)(lbl_801A8D78 + 0x30) = v + 1;
    HSD_PadRenewRawStatus(v, lbl_801A8D78);
}

extern u8 lbl_8017B838[];
extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801A8990[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
u8 *fn_80009974(u8 *arg0);
void fn_80009920(u8 *arg0);
void fn_80009A6C(void);
void fn_80009920(u8 *arg0) {
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF494 = arg0;
    fn_80009974(arg0);
}

extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
void fn_80009A6C(void);
u8 *fn_80009974(u8 *arg0) {
    u8 *prev = lbl_801FF490;
    if (arg0 == NULL) {
        arg0 = lbl_801FF494;
    }
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF490 = arg0;
    {
        s32 x = *(s32 *)(arg0 + 0);
        s32 y = *(s32 *)(arg0 + 4);
        *(s32 *)(lbl_801FB098 + 0xC) = x;
        *(s32 *)(lbl_801FB098 + 0x10) = y;
    }
    {
        f32 f = *(f32 *)(arg0 + 0xC);
        u8 c = arg0[8];
        u8 d = arg0[9];
        lbl_801FB098[0x14] = c;
        lbl_801FB098[0x15] = d;
        *(f32 *)(lbl_801FB098 + 0x18) = f;
    }
    {
        u8 a, b, c, d;
        d = arg0[0x13]; c = arg0[0x12]; b = arg0[0x11]; a = arg0[0x10];
        lbl_801FB098[0x1C] = a;
        lbl_801FB098[0x1D] = b;
        lbl_801FB098[0x1E] = c;
        lbl_801FB098[0x1F] = d;
    }
    lbl_801FB098[0x26] = arg0[0x14];
    {
        u8 a, b, c;
        c = arg0[0x1B]; b = arg0[0x1A]; a = arg0[0x19];
        lbl_801FB098[0x20] = a;
        lbl_801FB098[0x21] = b;
        lbl_801FB098[0x22] = c;
    }
    lbl_801FB098[0x27] = arg0[0x1C];
    lbl_801FB098[0x29] = arg0[0x1D];
    return prev;
}

void fn_80009A48() {
    M2C_UNK HSD_PadFlushQueue(M2C_UNK);
    HSD_PadFlushQueue(1);
}

extern f32 lbl_802001D0;
void fn_80009A6C(void) {
    s32 *p = (s32 *)lbl_801A8990;
    f32 f;
    p[0x2D0 / 4] = 0;
    p[0x2C8 / 4] = 0;
    p[0x2CC / 4] = 0;
    p[0x2C4 / 4] = 0;
    p[0x2C0 / 4] = 0;
    f = lbl_802001D0;
    ((f32 *)p)[0x2BC / 4] = f;
    ((f32 *)p)[0x2B8 / 4] = f;
    ((f32 *)p)[0x2AC / 4] = f;
    ((f32 *)p)[0x2A8 / 4] = f;
    ((f32 *)p)[0x2B4 / 4] = f;
    ((f32 *)p)[0x2B0 / 4] = f;
    p[0x320 / 4] = -1;
    p[0x318 / 4] = -1;
    p[0x314 / 4] = -1;
    p[0x310 / 4] = -1;
    p[0x308 / 4] = -1;
    p[0x30C / 4] = -1;
    p[0x304 / 4] = -1;
    p[0x300 / 4] = -1;
    p[0x2E4 / 4] = -1;
    ((f32 *)p)[0x2FC / 4] = f;
    ((f32 *)p)[0x2F8 / 4] = f;
    ((f32 *)p)[0x2EC / 4] = f;
    ((f32 *)p)[0x2E8 / 4] = f;
    ((f32 *)p)[0x2F4 / 4] = f;
    ((f32 *)p)[0x2F0 / 4] = f;
    p[0x360 / 4] = -1;
    p[0x358 / 4] = -1;
    p[0x354 / 4] = -1;
    p[0x350 / 4] = -1;
    p[0x348 / 4] = -1;
    p[0x34C / 4] = -1;
    p[0x344 / 4] = -1;
    p[0x340 / 4] = -1;
    p[0x324 / 4] = -1;
    ((f32 *)p)[0x33C / 4] = f;
    ((f32 *)p)[0x338 / 4] = f;
    ((f32 *)p)[0x32C / 4] = f;
    ((f32 *)p)[0x328 / 4] = f;
    ((f32 *)p)[0x334 / 4] = f;
    ((f32 *)p)[0x330 / 4] = f;
    p[0x3A0 / 4] = -1;
    p[0x398 / 4] = -1;
    p[0x394 / 4] = -1;
    p[0x390 / 4] = -1;
    p[0x388 / 4] = -1;
    p[0x38C / 4] = -1;
    p[0x384 / 4] = -1;
    p[0x380 / 4] = -1;
    p[0x364 / 4] = -1;
    ((f32 *)p)[0x37C / 4] = f;
    ((f32 *)p)[0x378 / 4] = f;
    ((f32 *)p)[0x36C / 4] = f;
    ((f32 *)p)[0x368 / 4] = f;
    ((f32 *)p)[0x374 / 4] = f;
    ((f32 *)p)[0x370 / 4] = f;
    p[0x3E0 / 4] = -1;
    p[0x3D8 / 4] = -1;
    p[0x3D4 / 4] = -1;
    p[0x3D0 / 4] = -1;
    p[0x3C8 / 4] = -1;
    p[0x3CC / 4] = -1;
    p[0x3C4 / 4] = -1;
    p[0x3C0 / 4] = -1;
    p[0x3A4 / 4] = -1;
    ((f32 *)p)[0x3BC / 4] = f;
    ((f32 *)p)[0x3B8 / 4] = f;
    ((f32 *)p)[0x3AC / 4] = f;
    ((f32 *)p)[0x3A8 / 4] = f;
    ((f32 *)p)[0x3B4 / 4] = f;
    ((f32 *)p)[0x3B0 / 4] = f;
}

extern f32 lbl_802001D0;
extern f64 lbl_802001D8;
extern f64 lbl_802001E0;
void fn_80009BA0(u8 *arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 atan2(f32, f32);
    extern f32 lbl_802001D0;
    extern f64 lbl_802001D8;
    extern f64 lbl_802001E0;
    extern f32 lbl_802001E8;
    extern f32 lbl_802001EC;
    extern f32 lbl_802001F0;
    extern f32 lbl_802001F4;
    extern f32 lbl_802001F8;
    extern f32 lbl_802001FC;
    extern f32 lbl_80200200;
    extern f64 lbl_80200208;
    extern f64 lbl_80200210;
    extern f64 lbl_80200218;
    extern f64 lbl_80200220;
    volatile f32 s;
    f32 ang, t, diff, len, sq;
    s32 old;
    sq = farg3 * farg3 + farg4 * farg4;
    if (sq > lbl_802001D0) {
        f64 r = __frsqrte(sq);
        r = lbl_802001D8 * r * -(((f64) sq * (r * r)) - lbl_802001E0);
        r = lbl_802001D8 * r * -(((f64) sq * (r * r)) - lbl_802001E0);
        r = lbl_802001D8 * r * -(((f64) sq * (r * r)) - lbl_802001E0);
        s = (f32) ((f64) sq * r);
        sq = s;
    }
    len = sq;
    if (lbl_802001D0 == farg3) {
        if (farg4 >= lbl_802001D0) {
            ang = lbl_802001E8;
        } else {
            ang = lbl_802001EC;
        }
    } else {
        ang = atan2(farg4, farg3);
    }
    old = *(s32 *)(arg0 + 0x30);
    t = lbl_802001F0 * farg2;
    *(s32 *)(arg0 + 0x30) = (s32) len;
    *(u32 *)(arg0 + 0x24) &= 0xFFF0FFFF;
    diff = len - (f32) old;
    if (len < lbl_802001F4) {
        *(u32 *)arg0 &= ~1;
        return;
    }
    if (diff < lbl_802001F8) {
        *(u32 *)arg0 &= ~1;
        return;
    }
    if (len > lbl_802001FC) {
        *(u32 *)arg0 |= 1;
    }
    if (diff > lbl_80200200) {
        *(u32 *)arg0 |= 1;
    }
    if (*(u32 *)arg0 & 1) {
        if (ang < lbl_80200208 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x40000;
        }
        if (ang >= lbl_80200208 - t && ang <= lbl_80200210 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x20000;
        }
        if (ang > lbl_80200210 - t && ang < lbl_80200218 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x80000;
        }
        if (ang >= lbl_80200218 - t && ang <= lbl_80200220 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x10000;
        }
        if (ang > lbl_80200220 - t) {
            *(u32 *)(arg0 + 0x24) |= 0x40000;
        }
    }
}

#pragma push
#pragma dont_inline on
void fn_80009DF8(void) {
    extern u8 lbl_801FB0CC[];
    extern u8 lbl_801FB1DC[];
    extern void fn_8008F900(s32, void *);
    extern void fn_80008FE4(void);
    extern void HSD_PadRenewMasterStatus(void);
    extern void HSD_PadRenewCopyStatus(void);
    extern s32 OSGetResetSwitchState(void);
    u8 i;
    u8 *e;
    u8 *g = lbl_801A8D78;
    u8 *in = lbl_801A8990;
    f32 z;
    s32 t = *(s32 *)(g + 0x34);
    *(s32 *)(g + 0x34) = t + 1;
    fn_8008F900(t, in);
    fn_80008FE4();
    HSD_PadRenewMasterStatus();
    HSD_PadRenewCopyStatus();
    *(s32 *)(in + 0x2D0) = 0;
    *(s32 *)(in + 0x2C8) = 0;
    *(s32 *)(in + 0x2CC) = 0;
    *(s32 *)(in + 0x2C4) = 0;
    e = in + 0x2E4;
    *(s32 *)(in + 0x2DC) = 0;
    z = lbl_802001D0;
    i = 0;
    do {
        s32 off = i * 0x44;
        *(s32 *)(e + 0x38) = (s8)lbl_801FB0CC[off + 0x42];
        if (*(s32 *)(e + 0x38) == 0) {
            u8 *s = lbl_801FB1DC + off;
            *(s32 *)(e + 0x20) = *(s32 *)(s + 0xC);
            *(s32 *)(e + 0x1C) = *(s32 *)(e + 0x24);
            *(s32 *)(e + 0x24) = *(s32 *)(s + 0x0);
            *(s32 *)(e + 0x28) = *(s32 *)(s + 0x8);
            *(s32 *)(e + 0x2C) = *(s32 *)(s + 0x10);
            *(f32 *)(e + 0x14) = *(f32 *)(s + 0x30);
            *(f32 *)(e + 0x18) = *(f32 *)(s + 0x34);
            *(f32 *)(e + 0x4) = *(f32 *)(s + 0x20);
            *(f32 *)(e + 0x8) = *(f32 *)(s + 0x24);
            *(f32 *)(e + 0xC) = *(f32 *)(s + 0x28);
            *(f32 *)(e + 0x10) = *(f32 *)(s + 0x2C);
            if (*(f32 *)(e + 0x14) > z) {
                *(u32 *)(e + 0x24) |= 0x40;
            }
            if (*(f32 *)(e + 0x18) > z) {
                *(u32 *)(e + 0x24) |= 0x20;
            }
            fn_80009BA0(e, (f32)(s8)lbl_801FB098[0x15], *(f32 *)(lbl_801FB098 + 0x18), (f32)(s8)s[0x18], (f32)(s8)s[0x19]);
            *(u32 *)(e + 0x28) = *(u32 *)(e + 0x24) & (*(u32 *)(e + 0x1C) ^ *(u32 *)(e + 0x24));
            *(u32 *)(e + 0x2C) = *(u32 *)(e + 0x1C) & (*(u32 *)(e + 0x1C) ^ *(u32 *)(e + 0x24));
            *(u32 *)(in + 0x2C4) |= *(u32 *)(e + 0x20);
            *(u32 *)(in + 0x2CC) |= *(u32 *)(e + 0x28);
            *(u32 *)(in + 0x2C8) |= *(u32 *)(e + 0x24);
            *(u32 *)(in + 0x2D0) |= *(u32 *)(e + 0x2C);
            if (*(s32 *)(e + 0x3C) >= 0) {
                if ((*(u32 *)(e + 0x24) & 0x1600) == 0x1600) {
                    *(s32 *)(e + 0x3C) = *(s32 *)(e + 0x3C) + 1;
                    if (*(s32 *)(e + 0x3C) > 0x1E) {
                        *(u32 *)(g + 0x1370) |= 0x10;
                    }
                } else {
                    *(s32 *)(e + 0x3C) = 0;
                }
            } else if (!(*(u32 *)(e + 0x24) & 0x1600)) {
                *(s32 *)(e + 0x3C) = 0;
            }
        } else {
            *(s32 *)(in + 0x2DC) = -1;
            *(s32 *)(e + 0x3C) = 0;
            *(s32 *)(e + 0x34) = 0;
            *(s32 *)(e + 0x30) = 0;
            *(s32 *)(e + 0x2C) = 0;
            *(s32 *)(e + 0x24) = 0;
            *(s32 *)(e + 0x28) = 0;
            *(s32 *)(e + 0x20) = 0;
            *(s32 *)(e + 0x1C) = 0;
            *(s32 *)(e + 0x0) = 0;
            *(f32 *)(e + 0x10) = z;
            *(f32 *)(e + 0xC) = z;
            *(f32 *)(e + 0x8) = z;
            *(f32 *)(e + 0x4) = z;
            *(f32 *)(e + 0x18) = z;
            *(f32 *)(e + 0x14) = z;
        }
        i++;
        e += 0x40;
    } while ((s32)i < 2);
    if (*(u32 *)(lbl_801A8D78 + 0x1370) & 8) {
        if (OSGetResetSwitchState() == 0) {
            *(u32 *)(lbl_801A8D78 + 0x1370) |= 0x10;
        }
    } else if (OSGetResetSwitchState() != 0) {
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 8;
    }
}
#pragma pop

extern char lbl_8017B818[];
extern void HSD_PadRumbleRemove();
void fn_8000A130(char *arg0) {
    char *s = lbl_8017B818;
    fn_80008924(s + 0x60, *(s32 *)(arg0 + 0x24), *(s32 *)(arg0 + 0x28), *(s32 *)(arg0 + 0x2C), *(s32 *)(arg0 + 0x20), *(s32 *)(arg0 + 0x38));
    fn_80008924(s + 0x78, *(f32 *)(arg0 + 4), *(f32 *)(arg0 + 8));
    fn_80008924(s + 0x78, *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    fn_80008924(s + 0x8C, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
}

void fn_8000A1C4(u8 arg0, s32 arg1) {
    switch (arg1) {
    case 3:
        HSD_PadRumbleAdd(arg0, 0, 0xA, 0, &lbl_801FD868);
        break;
    case 2:
    case 0:
        HSD_PadRumbleRemove(arg0);
        break;
    }
}

void fn_8000A224(void) {
    M2C_UNK HSD_PadRumbleRemoveAll();
    HSD_PadRumbleRemoveAll();
}

void fn_8000A244(s32 a, s32 b) {
    s32 u;
    if (lbl_801AA12C[a + 0x24] != 0) {
        switch (b) {
        case 0:
            HSD_PadRumbleAdd((u8)a, 0, u, 0, &lbl_801FD868);
            break;
        case 1:
            HSD_PadRumbleAdd((u8)a, 1, u, 0, &lbl_801FD870);
            break;
        case 2:
            HSD_PadRumbleAdd((u8)a, 2, u, 0, &lbl_801FD878);
            break;
        case 3:
            HSD_PadRumbleAdd((u8)a, 3, u, 0, &lbl_801FD880);
            break;
        }
    }
}

void fn_8000A300(void *arg0, s32 arg1, s8 arg2) {
    M2C_FIELD(arg0, s16 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s8 *, 6) = arg2;
    M2C_FIELD(arg0, s8 *, 7) = 1;
    M2C_FIELD(arg0, void **, 0x10) = arg0;
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

void fn_8000A33C(ObjA3 *o) {
    switch (o->f2) {
    case 0:
        o->f2 = o->f2 + 1;
    case 1:
        if (o->f3 == 0) {
            fn_8000A474(o);
            o->f8(o->f10, o->f7);
        }
        fn_8000A3D0(o);
        break;
    case 0xF0:
    case 0xF8:
        break;
    }
}

void fn_8000A3D0(ObjA3 *o) {
    s32 i;
    o->f8(o->f10, 0x100);
    for (i = 1; i <= o->f6; i++) {
        if (i == o->f7) {
            fn_8000A6B0(o);
        } else {
            fn_8000A6E8(o);
        }
        o->f8(o->f10, i + 0x100);
    }
    o->f8(o->f10, 0x1FF);
}

void fn_8000A474(ObjA3 *arg0) {
    u8 *o = (u8 *)arg0;
    u32 *in = lbl_801A8C34;
    if (*(u32 **)(o + 0x18) != 0) {
        in = *(u32 **)(o + 0x18);
    }
    if (in[9] & 0xFFF0FFF0) {
        return;
    }
    switch (o[5]) {
    case 0:
        if (in[8] & 0x20004) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10008) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 1:
        if (in[8] & 0x20000) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10000) {
            fn_8008F5E8(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 2:
        if (in[8] & 0x80002) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x40001) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    }
}

void fn_8000A6B0(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        fn_80008924(&lbl_801FD888);
        break;
    }
}

void fn_8000A6E8(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        fn_80008924(&lbl_801FD88C);
        break;
    }
}

s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r26;

    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFFF0FFF0) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r26 = lbl_801A8C34[9];
    } else {
        var_r26 = lbl_801A8C34[8];
    }
    if (var_r26 & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (var_r26 & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 fn_8000A864(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r30;

    var_r30 = 1;
    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFF90FFF0) {
        return 0;
    }
    if (lbl_801A8C34[9] & 0x40) {
        var_r30 = 0xA;
    }
    if (lbl_801A8C34[9] & 0x20) {
        var_r30 = 0x64;
    }
    if (lbl_801A8C34[8] & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += var_r30;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (lbl_801A8C34[8] & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= var_r30;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 fn_8000A9C4(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 var_r4;

    if (*arg0 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (lbl_801A8C34[9] & 0xFFF3FFFC) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r4 = lbl_801A8C34[9];
    } else {
        var_r4 = lbl_801A8C34[8];
    }
    if (var_r4 & 0x80002) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
        return 1;
    }
    if (var_r4 & 0x40001) {
        if (arg3 & 0xF) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
        return -1;
    }
    return 0;
}

void fn_8000AB10(s32 unused, s32 a) {
    switch (a) {
    case 0:
        fn_80008924(&lbl_801FD890);
        break;
    case 1:
        fn_80008924(&lbl_801FD898);
        break;
    }
}

void fn_8000AB60(void) {
    u8 *p = lbl_801A8D78;
    memset(p, 0, 0x1374);
    memset(p + 0x1374, 0, 0x40);
    PSMTXIdentity(p);
    *(s32 *)(p + 0x1360) = 0;
    *(s32 *)(p + 0x1364) = 1;
    *(s32 *)(p + 0x1368) = 1;
    *(s32 *)(p + 0x136C) = 0;
    *(s32 *)(p + 0x1370) = 0;
    *(s32 *)(p + 0x1374) = 4;
    *(s32 *)(p + 0x1378) = 1;
    *(s32 *)(p + 0x137C) = 0;
    *(s32 *)(p + 0x13A8) = 0;
    *(s32 *)(p + 0x13AC) = 0;
}

s16 fn_8000ABE8(s32 a) {
    s16 *p = lbl_801AA1F8;
    s16 *q;
    s16 *r;
    s32 t;
    if (p[2] < 0) {
        p[0] = 0;
        return 0;
    }
    t = p[3];
    if (t != 0) {
        q = p + 3;
        *q = t - 1;
        r = p + 1;
        p[0] = p[1];
        if (*q == 0) {
            p[0] = 0;
            *r = 0;
        }
    } else {
        p[0] = a;
    }
    return p[0];
}

void fn_8000AC5C(s32 arg0) {
    s16 *p = &lbl_801AA1F8[1];
    s16 v = arg0;
    *p = 8;
    lbl_801AA1F8[3] = v;
    if (lbl_801AA1F8[3] == 0) {
        lbl_801AA1F8[0] = 0;
        *p = 0;
    }
}

void fn_8000AC94(s32 arg0) {
    extern void fn_8004A6F8(void);
    extern void fn_8004C2D8(void);
    extern void fn_8004C984(void);
    extern s16 lbl_801AA188[];
    lbl_801AA1F8[0] = 0;
    lbl_801AA1F8[1] = 0;
    lbl_801AA1F8[2] = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 8) = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 0xC) = 0;
    lbl_801AA1F8[3] = 0;
    if (arg0 < 0) {
        lbl_801AA1F8[2] = -1;
    }
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (lbl_801AA188[0] != 0) {
            fn_8004A6F8();
        }
        break;
    case 2:
        fn_8004C2D8();
        break;
    case 3:
        fn_8004C984();
        break;
    }
}

void fn_8000AD30(void) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, u32);
    u32 *p = (u32 *)((char *)lbl_801AA1F8 + 0xC);
    if (*p != 0) {
        fn_800077F8(lbl_801A8760, *p);
    }
    *p = 0;
}

s32 fn_8008F05C(void);
s32 fn_8008F084(void);
s32 fn_8000AD80(void *arg) {
    extern char lbl_801FD8A0;
    u32 *a = arg;
    s16 *p = lbl_801AA1F8;
    s16 *r = &p[1];
    s16 *b = &p[2];
    s16 *q;
    s32 t;
    s32 (*f)(u32, void *);
    if (*b < 0) {
        p[0] = 0;
        return 0;
    }
    q = &p[3];
    t = *q;
    if (t) {
        *q = t - 1;
        p[0] = p[1];
        if (*q == 0) {
            p[0] = 0;
            p[1] = 0;
        }
        return p[0];
    }
    if (lbl_801AA12C[0xC] == 0) {
        return p[0];
    }
    f = *(s32 (**)(u32, void *))((char *)p + 8);
    if (f != 0) {
        return f(*(u32 *)((char *)p + 0xC), arg);
    }
    if (*r == 0) {
        if (a[10] & 0x1000) {
            fn_8008F5E8(0x300, 2, 0x7F00, 0);
            *b = 0;
            *r = 0xF;
            fn_8008F05C();
            *(u8 **)((char *)p + 0x10) = fn_80009974((u8 *)1);
        }
        p[0] = *r ^ *b;
    } else if (*r > 0) {
        *b = 0;
        if (!(a[9] & 0x60)) {
            fn_80008924(&lbl_801FD8A0);
        }
        if (a[10] & 0x1000) {
            fn_80009974(*(u8 **)((char *)p + 0x10));
            if (a[9] & 0x10) {
                fn_8008F5E8(0x300, 5, 0x7F00, 0);
                fn_8008F084();
                return -1;
            }
            fn_8008F5E8(0x300, 4, 0x7F00, 0);
            *b = 0;
            *r = -4;
            p[0] = 0xF;
            fn_8008F084();
        } else {
            if (a[8] & 0x10) {
                *b = 0xF;
            }
            p[0] = *r ^ *b;
        }
    } else {
        if (*r < 0) {
            *r = *r + 1;
        }
        p[0] = 0xF;
    }
    return p[0];
}

void fn_8000AFAC(void) {
    extern char GXNtsc480IntDf[];
    extern char lbl_801FC2E0[];
    extern struct { u8 pad[0x3C]; s32 f3c; } lbl_801AA0EC;
    extern s32 HSD_SetInitParameter(s32, ...);
    extern s32 *HSD_AllocateXFB(s32, void *);
    extern void *HSD_AllocateFifo(s32);
    extern void GXInit(void *, s32);
    extern void HSD_GXSetFifoObj(void);
    extern void HSD_InitComponent(void);
    extern void fn_8014EF50(s32, s32);
    extern void fn_801638BC(void *);
    extern void HSD_GObjInit(void *);
    extern void *HSD_ObjAllocAddFree(void *, s32);
    extern void *HSD_AObjGetAllocData(void);
    extern void *HSD_FObjGetAllocData(void);
    extern void *HSD_IDGetAllocData(void);
    extern void *HSD_SListGetAllocData(void);
    extern void *HSD_VecGetAllocData(void);
    extern void *HSD_MtxGetAllocData(void);
    extern void *HSD_RObjGetAllocData(void);
    extern void *HSD_RvalueObjGetAllocData(void);
    extern void *HSD_ShadowGetAllocData(void);
    u8 sp[4];
    char *p = GXNtsc480IntDf;
    HSD_SetInitParameter(0, 0x40000);
    HSD_SetInitParameter(1, 2);
    HSD_SetInitParameter(2, 2);
    HSD_SetInitParameter(3, 0x80000);
    HSD_SetInitParameter(4, p);
    lbl_801AA0EC.f3c = *HSD_AllocateXFB(2, p);
    GXInit(HSD_AllocateFifo(0x40000), 0x40000);
    HSD_GXSetFifoObj();
    HSD_InitComponent();
    fn_8014EF50(0, 0);
    fn_801638BC(sp);
    sp[0] = 0x3F;
    sp[2] = 3;
    HSD_GObjInit(sp);
    HSD_ObjAllocAddFree(lbl_801FC2E0, 0x226);
    HSD_ObjAllocAddFree(HSD_AObjGetAllocData(), 0x28A);
    HSD_ObjAllocAddFree(HSD_FObjGetAllocData(), 0xBB8);
    HSD_ObjAllocAddFree(HSD_IDGetAllocData(), 0x578);
    HSD_ObjAllocAddFree(HSD_SListGetAllocData(), 0xC1C);
    HSD_ObjAllocAddFree(HSD_VecGetAllocData(), 0x44C);
    HSD_ObjAllocAddFree(HSD_MtxGetAllocData(), 0x2BC);
    HSD_ObjAllocAddFree(HSD_RObjGetAllocData(), 0xFA);
    HSD_ObjAllocAddFree(HSD_RvalueObjGetAllocData(), 0xC8);
    HSD_ObjAllocAddFree(HSD_ShadowGetAllocData(), 0xA);
}
