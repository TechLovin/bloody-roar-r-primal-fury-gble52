/* 0x8002FD08-0x800315DC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 fn_80159278();

#define GS ((s32 *)&lbl_801AAFF8)

s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
void fn_80041014();
extern u32 lbl_801A8C34[];
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA188[];
s32 fn_800083E8(s32 arg0);
void fn_8000AC5C(s32 arg0);
void fn_80021F70(s32 *a, s32 b);
void fn_80022048(s32 *a, s32 b);
extern s16 lbl_801AA188[];
extern void fn_800B1C18(s16);
s32 fn_800248B4(void);
void fn_80024AA0(void);
extern u8 lbl_801A8C74[];
void fn_80024BF0(u16 *arg0, s32 arg1);
extern s32 fn_800083E8(s32);
void fn_8002A8E4(void);
extern s32 fn_8003FFA8(s32);
s32 fn_8002FD08(s32 *arg0) {
    extern s32 fn_80030608(void *, s32);
    extern void fn_8002FEE0(void *, s32);
    s32 r = -1;
    switch (arg0[2]) {
    case 3:
    case 4:
        r = fn_80030608(arg0, 0);
        if (r >= 0) {
            return r;
        }
        break;
    case 5:
        fn_8002FEE0(arg0, 0);
        break;
    case 6:
        fn_80030608(arg0, 1);
        break;
    }
    return r;
}

s32 fn_8003FFA8(s32 arg0);
s32 fn_8003FFD4(void);
s32 fn_8003FFD4();
void fn_8002FD90(u32 *arg0, u8 *arg1) {
    fn_8003FFA8(0);
    if (*arg0 & 0x1800) {
        fn_8003FFA8(-1);
        return;
    }
    if (fn_8003FFD4(0) != 0) {
        fn_8003FFA8(-1);
        return;
    }
    if (*(u32 *)(arg1 + 0x124) & 8) {
        if (*(u32 *)(*(u8 **)(arg1 + 0x38) + 0x120) & 0x04000000) {
            fn_8003FFA8(1);
        }
        if ((*(u32 *)(arg1 + 0x124) & 0x40) && !(*(u32 *)(arg1 + 0x134) & 0x02000000) && *(s16 *)(arg1 + 0x7D6) < 0) {
            if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                fn_8003FFA8(0x101);
            } else {
                fn_8003FFA8(1);
            }
        }
        if (*(u32 *)(arg1 + 0x12C) & 0x2000) {
            if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                fn_8003FFA8(0x201);
            } else {
                fn_8003FFA8(1);
            }
            if ((*(u32 *)(arg1 + 0x124) & 0x40) && !(*(u32 *)(arg1 + 0x134) & 0x02000000) && *(s16 *)(arg1 + 0x7D6) < 0) {
                if (*(u32 *)(arg1 + 0x20) & 0xF0) {
                    fn_8003FFA8(0x301);
                } else {
                    fn_8003FFA8(1);
                }
            }
        }
    }
    fn_8003FFA8(-1);
}

extern f32 lbl_80200500, lbl_80200504, lbl_80200508, lbl_8020050C, lbl_80200510, lbl_80200514, lbl_80200518, lbl_8020051C, lbl_80200520, lbl_80200524;
void fn_8002FEE0(s32 *arg0) {
    extern void fn_8002A8E4();
    extern s32 fn_8003FF88();
    extern void fn_8003FD24(s32, s32);
    extern void fn_800B1A68(s16, u16);
    extern void fn_800B1B6C(u32, f32, f32, f32);
    extern void fn_8003FD04();
    extern void fn_8003FE3C();
    extern void fn_8003FF3C();
    extern void *fn_8003FFC8();
    extern void fn_800B1ACC(s16);
    s32 *s;
    u32 *p28;
    u32 *p29;
    p28 = *(u32 **)((u8 *)&lbl_801AAFF8 + 0x668);
    p29 = *(u32 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    s = (s32 *)fn_8003FFC8();
    switch ((u8)s[5]) {
    case 1:
        fn_800B1B6C(0, lbl_80200500, lbl_80200504, lbl_80200508);
        fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
        fn_800B1ACC(0);
        fn_800B1A68(0, 4);
        s[7] = s[3];
        s[6] = 0;
        fn_8003FD04(0);
        s[5] = s[5] + 1;
        break;
    case 2:
        s[6] = s[6] + 1;
        if (s[6] >= 10) {
            s32 t;
            fn_800B1C18(1);
            s[6] = 0;
            t = s[5];
            s[5] = t + 1;
            fn_8002A8E4(0, t);
            *(s32 *)(lbl_801A8D78 + 0x60) = 0x1A;
            fn_800083E8(0x1000);
        }
        break;
    case 3:
        if (!(p28[0] & 0x18) && !(p29[0] & 0x18) && !(p28[0x818 / 4] & 8) && !(p29[0x818 / 4] & 8)) {
            if (arg0[4] != 0) {
                arg0[4] = arg0[4] - 1;
                if (arg0[4] < -1) {
                    arg0[4] = -1;
                }
            }
        }
        if (s[6] == 0) {
            arg0[13] = 0x12;
            arg0[14] = -1;
            fn_800083E8(0x100);
            *(s32 *)(lbl_801A8D78 + 0x60) = 0;
            *(s32 *)(lbl_801A8D78 + 0x64) = 3;
            fn_800083E8(0x400);
            *(s32 *)(lbl_801A8D78 + 0x60) = 10;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x800;
            fn_800083E8(0x400);
            *(s32 *)(lbl_801A8D78 + 0x60) = 4;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x600;
            fn_800083E8(0x400);
            if (arg0[0] & 0x200) {
                *(s32 *)(lbl_801A8D78 + 0x64) = 0x8490;
            } else {
                *(s32 *)(lbl_801A8D78 + 0x64) = 0x8290;
            }
            *(s32 *)(lbl_801A8D78 + 0x60) = 3;
            fn_800083E8(0x400);
            *(s32 *)(lbl_801A8D78 + 0x60) = 8;
            *(f32 *)(lbl_801A8D78 + 0x460) = lbl_8020050C;
            fn_800083E8(0x400);
            arg0[13] = 0x13;
            arg0[14] = -1;
            fn_800083E8(0x100);
            fn_8003FD24(1, 0);
        }
        if (s[6] == 1) {
            fn_800B1C18(1);
        }
        if (s[7] == s[3]) {
            fn_800B1B6C(0, lbl_80200500, lbl_80200504, lbl_80200508);
            fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
            fn_800B1ACC(0);
            fn_800B1A68(0, 4);
            fn_8008F5E8(0x300, 0x127, 0x7F00, 0);
        }
        {
            s32 t = s[6];
            s[6] = t + 1;
            if (fn_8003FF88(-1, t) == 4 || s[6] > 0x2D) {
                s32 u;
                fn_800B1C18(1);
                s[6] = 0;
                u = s[5];
                s[5] = u + 1;
                fn_8002A8E4(0, u);
            }
        }
        break;
    case 4:
        if (!(p28[0] & 0x18) && !(p29[0] & 0x18) && !(p28[0x818 / 4] & 8) && !(p29[0x818 / 4] & 8)) {
            if (arg0[4] != 0) {
                arg0[4] = arg0[4] - 1;
                if (arg0[4] < -1) {
                    arg0[4] = -1;
                }
            }
        }
        if (s[6] == 0) {
            *(s32 *)(lbl_801A8D78 + 0x60) = 10;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x800;
            fn_800083E8(0x400);
            *(s32 *)(lbl_801A8D78 + 0x60) = 4;
            *(s32 *)(lbl_801A8D78 + 0x64) = 0x600;
            fn_800083E8(0x400);
            if (arg0[0] & 0x200) {
                *(s32 *)(lbl_801A8D78 + 0x64) = 0x8290;
            } else {
                *(s32 *)(lbl_801A8D78 + 0x64) = 0x8490;
            }
            *(s32 *)(lbl_801A8D78 + 0x60) = 3;
            fn_800083E8(0x400);
            *(s32 *)(lbl_801A8D78 + 0x60) = 8;
            *(f32 *)(lbl_801A8D78 + 0x460) = lbl_80200510;
            fn_800083E8(0x400);
            arg0[13] = 0x13;
            arg0[14] = -1;
            fn_800083E8(0x100);
            fn_8003FE3C(1, 0);
        }
        s[6] = s[6] + 1;
        if (s[6] <= 0x2D) {
            if (s[7] == s[3]) {
                switch (s[5] >> 8) {
                case 0:
                    fn_800B1B6C(0, lbl_80200500, lbl_80200504, lbl_80200508);
                    fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
                    fn_800B1ACC(0);
                    fn_800B1A68(0, 4);
                    break;
                case 1:
                    fn_800B1B6C(2, lbl_80200504, lbl_80200504, lbl_80200504);
                    fn_800B1B6C(3, lbl_80200514, lbl_80200514, lbl_80200504);
                    fn_800B1B6C(0, lbl_80200518, lbl_80200518, lbl_80200504);
                    fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
                    fn_800B1A68(0, 0x38);
                    break;
                case 2:
                    fn_800B1B6C(1, lbl_80200504, lbl_80200504, lbl_80200504);
                    fn_800B1A68(0, 0x200);
                    break;
                case 3:
                    fn_800B1B6C(2, lbl_80200504, lbl_80200508, lbl_8020051C);
                    fn_800B1B6C(3, lbl_80200520, lbl_80200520, lbl_80200504);
                    fn_800B1B6C(0, lbl_80200524, lbl_80200524, lbl_80200504);
                    fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
                    fn_800B1A68(0, 0x38);
                    break;
                case 4:
                    fn_800B1B6C(0, lbl_80200500, lbl_80200504, lbl_80200508);
                    fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
                    fn_800B1ACC(0);
                    fn_800B1A68(0, 4);
                    break;
                }
                s[6] = 0;
                s[5] = s[5] + 1;
                fn_8008F5E8(0x300, 0x128, 0x7F00, 0);
                fn_8000AC5C(0x1E);
            }
        } else {
            goto end;
        }
        break;
    case 5:
        if (s[6] < 5) {
            fn_8000AC5C(4);
        } else {
            fn_8000AC5C(2);
        }
        {
            s32 t = s[6];
            s[6] = t + 1;
            if (fn_8003FF88(-1, t) == 4 || s[6] > 0x2D) {
end:
                *(s32 *)(lbl_801A8D78 + 0x60) = 0x1A;
                fn_800083E8(0x1000);
                fn_800B1C18(1);
                fn_8003FF3C(0);
                fn_8003FD04(0);
                s[5] = 0;
                fn_8000AC5C(0);
                *(s32 *)(lbl_801A8D78 + 0x60) = 4;
                *(s32 *)(lbl_801A8D78 + 0x64) = 0x610;
                fn_800083E8(0x400);
                *(s32 *)(lbl_801A8D78 + 0x60) = 8;
                *(f32 *)(lbl_801A8D78 + 0x460) = lbl_8020050C;
                fn_800083E8(0x400);
            }
        }
        break;
    }
}

extern void fn_8003FD24(s32, s32);
extern s32 fn_8003FF88(s32);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
extern f32 lbl_80200500;
extern f32 lbl_80200504;
extern f32 lbl_80200508;
extern f32 lbl_80200514;
extern f32 lbl_80200518;
extern f32 lbl_8020051C;
extern f32 lbl_80200520;
extern f32 lbl_80200524;
s32 fn_80030608(s32 *p, s32 arg1) {
    extern s16 lbl_801AA188[];
    extern u8 lbl_801A8C74[];
    s32 var_r29;
    s32 *g, *h, *r27, *r26;
    s32 t;
    u32 t2;
    s32 st;
    var_r29 = -1;
    g = (s32 *)GS[0x668 / 4];
    h = (s32 *)GS[0x66C / 4];
    r27 = (s32 *)g[0x2C / 4];
    r26 = (s32 *)h[0x2C / 4];
    if (!(g[0] & 0x18) && !(h[0] & 0x18) && !(g[0x818 / 4] & 8) && !(h[0x818 / 4] & 8)) {
        t = p[4];
        if (t != 0) {
            p[4] = t - 1;
            if (p[4] < -1) {
                p[4] = -1;
            }
        }
    }
    if (lbl_801AA188[0] != 0) {
        if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x400000)) {
            fn_800B1B6C(2, lbl_80200504, lbl_80200504, lbl_80200504);
            fn_800B1B6C(3, lbl_80200514, lbl_80200514, lbl_80200504);
            fn_800B1B6C(0, lbl_80200518, lbl_80200518, lbl_80200504);
            fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
            fn_800B1A68(0, 0x38);
        }
        if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x800000)) {
            fn_800B1B6C(2, lbl_80200504, lbl_80200508, lbl_8020051C);
            fn_800B1B6C(3, lbl_80200520, lbl_80200520, lbl_80200504);
            fn_800B1B6C(0, lbl_80200524, lbl_80200524, lbl_80200504);
            fn_800B1B6C(1, lbl_80200500, lbl_80200500, lbl_80200504);
            fn_800B1A68(0, 0x38);
        }
        if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x100000)) {
            fn_800B1B6C(1, lbl_80200504, lbl_80200504, lbl_80200504);
            fn_800B1A68(0, 0x200);
        }
        if ((lbl_801A8C34[9] & 0x10) && (lbl_801A8C34[10] & 0x200000)) {
            fn_800B1C18(1);
        }
    }
    if (arg1 != 0) {
        if (p[4] == 0) {
            t = g[0];
            if (t & 1) {
                g[0] = t | 8;
            }
            if (g[0] & 1) {
                h[0] = h[0] | 8;
            }
        }
        return -1;
    }
    if (lbl_801AA188[0] > 2) {
        if (*(s32 *)(lbl_801A8C74 + 0x68) & 0x20) {
            fn_8003FD24(2, 0);
            fn_8003FF88(5);
        }
        if (*(s32 *)(lbl_801A8C74 + 0x68) & 0x40) {
            fn_8003FD24(-1, 0);
            fn_8003FF88(5);
        }
    }
    st = GS[4];
    if (st == 2 || (u32)(st - 5) <= 1U || st == 9) {
        t = p[0];
        if ((t & 0x20) && !(t & 0x40)) {
            r27[0x5C / 4] = r27[0x5C / 4] + 1;
            r27[0x58 / 4] = r27[0x58 / 4] + 1;
        }
        t = p[0];
        if ((t & 0x40) && !(t & 0x20)) {
            r26[0x5C / 4] = r26[0x5C / 4] + 1;
            r26[0x58 / 4] = r26[0x58 / 4] + 1;
        }
    }
    if ((g[0x12C / 4] & 1) || (h[0x12C / 4] & 1)) {
        g[0x12C / 4] &= ~1;
        h[0x12C / 4] &= ~1;
        fn_8003FF88(6);
    }
    if (p[4] == 0) {
        t = g[0];
        if (t & 1) {
            g[0] = t | 8;
        }
        t = h[0];
        if (t & 1) {
            h[0] = t | 8;
        }
        {
            f32 f2, f0;
            f2 = (f32)(g[0x250 / 4] - g[0x240 / 4]) / (f32)g[0x250 / 4];
            f0 = (f32)(h[0x250 / 4] - h[0x240 / 4]) / (f32)h[0x250 / 4];
            p[0] |= 0x800;
            if (f2 == f0) {
                p[0] |= 0x80;
            } else if (f2 > f0) {
                p[0] |= 0x200;
            } else {
                p[0] |= 0x400;
            }
        }
        var_r29 = 5;
    }
    t2 = g[0] & 0x10;
    if (t2 != 0 && (h[0] & 0x10)) {
        var_r29 = 5;
        p[0] &= ~0x800;
        p[0] |= 0x100;
    } else if (h[0] & 0x10) {
        var_r29 = 5;
        p[0] &= ~0x800;
        p[0] |= 0x200;
    } else if (t2 != 0) {
        var_r29 = 5;
        p[0] &= ~0x800;
        p[0] |= 0x400;
    }
    return var_r29;
}

s32 fn_80030AFC(u8 *arg0) {
    s32 fn_80159278();
    s32 pad[2];
    u8 *p1 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *p2 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    u8 *a = *(u8 **)(p1 + 0x2C);
    u8 *b = *(u8 **)(p2 + 0x2C);
    if (*(s32 *)(arg0 + 0x18) < 0) {
        s32 f = *(s32 *)arg0;
        if (f & 0x80000) {
            if (fn_80159278() & 0x100) {
                (*(s32 *)(p1 + 0x24))++;
            } else {
                (*(s32 *)(p2 + 0x24))++;
            }
        } else if (f & 0x40000) {
            if (*(s32 *)(a + 0x3C) != 0) {
                (*(s32 *)(p2 + 0x24))++;
            } else if (*(s32 *)(b + 0x3C) != 0) {
                (*(s32 *)(p1 + 0x24))++;
            } else if (*(u16 *)a & 4) {
                (*(s32 *)(p2 + 0x24))++;
            } else {
                (*(s32 *)(p1 + 0x24))++;
            }
        } else if (f & 0x20000) {
            (*(s32 *)(p2 + 0x24))++;
        } else {
            (*(s32 *)(p1 + 0x24))++;
        }
    } else {
        (*(s32 *)(p1 + 0x24))++;
        (*(s32 *)(p2 + 0x24))++;
    }
    return 0;
}

void fn_80030C34(s32 *arg0) {
    M2C_UNK fn_80041418(M2C_UNK, M2C_UNK);
    s32 temp_r3;
    s32 var_r4;

    temp_r3 = *arg0;
    if (temp_r3 & 0x30000) {
        var_r4 = 0;
        if ((temp_r3 & 0x10000) && (temp_r3 & 0x200)) {
            var_r4 = 1;
        }
        if ((temp_r3 & 0x20000) && (temp_r3 & 0x400)) {
            var_r4 = 1;
        }
        if (temp_r3 & 0x800) {
            if (var_r4 != 0) {
                fn_80041418(0xA, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x1000) {
            if (var_r4 != 0) {
                fn_80041418(0xA, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (temp_r3 & 0x2000) {
            if (var_r4 != 0) {
                fn_80041418(0xF, 0);
                return;
            }
            fn_80041418(-0xA, 0);
            return;
        }
        if (var_r4 != 0) {
            fn_80041418(0xA, 0);
            return;
        }
        fn_80041418(-0xA, 0);
    }
}

void fn_80030D3C(u8 *arg0, u8 *arg1) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    s32 n;
    s16 *p;
    s16 v;
    p = (s16 *)(g + *(s32 *)(arg1 + 4) * 0x170 + 0xA4);
    n = *(s32 *)(arg0 + 0x10);
    if (lbl_801AAFF8.f10 != 5 && lbl_801AAFF8.f10 != 8 && lbl_801AAFF8.f10 != 9) {
        return;
    }
    if (n < 0) {
        n = 0;
    }
    p[0x17] = *(s32 *)(arg1 + 0x240);
    v = p[0x17];
    if (v >= *(s32 *)(arg1 + 0x250) || v < 0) {
        p[0x17] = *(s32 *)(arg1 + 0x250) - 1;
    }
    if (n > 0xE10 || n < 0) {
        n = 0xE10;
    }
    p[0x17] = p[0x17] - *(s32 *)(arg1 + 0x250) * n / 3600 / 2;
    if (p[0x17] < 0) {
        p[0x17] = 0;
    }
    if (*(s32 *)(arg1 + 0x20) / 16 == 3 || (*(u32 *)(arg1 + 0x134) & 0x8000)) {
        p[0x18] = 0;
        p[0x19] = 0;
        return;
    }
    p[0x18] = *(s32 *)(arg1 + 0x20);
    p[0x19] = *(s32 *)(arg1 + 0x260);
}

s32 fn_80030E54(u32 *arg0, s32 arg1) {
    extern void fn_80030C34(u32 *, s32);
    s32 *a;
    s32 *b;
    u8 *g = (u8 *)&lbl_801AAFF8;
    a = *(s32 **)(g + 0x668);
    b = *(s32 **)(g + 0x66C);
    if (*arg0 & 0x200) {
        b[9] += 1;
        if (a[0x240 / 4] == 0) {
            *arg0 |= 0x2000;
        }
        if (b[0] & 0x20) {
            *arg0 |= 0x1000;
        }
    }
    if (*arg0 & 0x400) {
        a[9] += 1;
        if (b[0x240 / 4] == 0) {
            *arg0 |= 0x2000;
        }
        if (a[0] & 0x20) {
            *arg0 |= 0x1000;
        }
    }
    fn_80030C34(arg0, arg1);
    return 0;
}

extern void fn_80024AA0();
s32 fn_80030F18(u32 *arg0) {
    u8 *g = (u8 *)&lbl_801AAFF8;
    u8 *a = *(u8 **)(g + 0x668);
    u8 *b = *(u8 **)(g + 0x66C);
    if (*arg0 & 0x20) {
        s32 *p = *(s32 **)(a + 0x2C);
        p[0x58 / 4] = p[0x58 / 4] - p[0x5C / 4];
        p[0x5C / 4] = 0;
    }
    if (*arg0 & 0x40) {
        s32 *p = *(s32 **)(b + 0x2C);
        p[0x58 / 4] = p[0x58 / 4] - p[0x5C / 4];
        p[0x5C / 4] = 0;
    }
    fn_80024AA0(0);
    return 0;
}

s32 fn_80030FA0(s32 *arg0) {
    u8 *a = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *b = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    if (arg0[6] >= 0) {
        arg0[6] = arg0[6] + 1;
    }
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x70) = arg0[6];
    if (lbl_801AAFF8.f10 == 8 || lbl_801AAFF8.f10 == 9) {
        u8 *x = (u8 *)&lbl_801AAFF8 + 0xA4;
        u8 *y = (u8 *)&lbl_801AAFF8 + 0x214;
        if (arg0[6] >= 0) {
            *(s32 *)(x + 0x60) = *(s32 *)(a + 0x24);
            *(s32 *)(y + 0x60) = *(s32 *)(b + 0x24);
        }
    }
    if (arg0[6] < 0) {
        arg0[9] = 3;
    } else {
        arg0[9] = 2;
    }
    arg0[2] = 1;
    return 0;
}

void fn_80031044(s32 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4) {
    s32 temp_r3;

    if (lbl_801AAFF8.f10 != 7) {
        if (fn_800248B4() != 0) {
            *(s32 *)(arg1 + 0x58) = *(s32 *)(arg1 + 0x58) - *(s32 *)(arg1 + 0x5C);
        }
        *(s32 *)(arg1 + 0x5C) = 0;
        if (arg4 == 0) {
            *(s32 *)(arg1 + 0x3C) = *(s32 *)(arg1 + 0x3C) + 1;
            temp_r3 = *(s32 *)(arg1 + 0x3C);
            if (temp_r3 > *(s32 *)(arg1 + 0x38)) {
                *(s32 *)(arg1 + 0x38) = temp_r3;
            }
        } else {
            if (*(s32 *)(arg2 + 0x24) == 0) {
                *(s32 *)(arg1 + 0x50) = *(s32 *)(arg1 + 0x50) + 1;
            }
            *(s32 *)(arg1 + 0x44) = *(s32 *)(arg1 + 0x44) + 1;
            if (lbl_801AAFF8.f10 == 2 && *(s32 *)(arg3 + 0x18) == 7) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 2;
            }
            if ((lbl_801AAFF8.f10 == 2 || (u32)(lbl_801AAFF8.f10 - 5) <= 1U) && *(s32 *)(arg3 + 0x18) == 4) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 4;
            }
            if (lbl_801AAFF8.f10 == 2 && *(s32 *)(arg3 + 0x18) == 9) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 8;
            }
            if (lbl_801AAFF8.f10 == 5 && *(s32 *)(arg3 + 0x18) == 0xF) {
                *(s32 *)((u8 *)&lbl_801AAFF8 + 0x688) |= 0x10;
            }
        }
        {
            s32 temp_r5 = *(s32 *)(arg1 + 0x48);
            *(s32 *)(arg1 + 0x48) = temp_r5 + 1;
        }
        fn_80021F70((s32 *)arg1, arg4);
        fn_80024BF0((u16 *)arg1, 1);
        if (!(*arg0 & 0x40000)) {
            fn_800410A0(0);
            return;
        }
        fn_80041014(0);
    }
}

void fn_80031208(s32 a, u8 *arg1, s32 b, s32 arg3) {
    extern s32 fn_800248B4();
    extern void fn_8003C42C(u8 *, s32);
    extern void fn_800410A0(s32);
    extern void fn_80022048(u8 *, s32);
    s32 *st = &lbl_801AAFF8.f10;
    if (*st != 7) {
        if (fn_800248B4() != 0) {
            *(s32 *)(arg1 + 0x58) = *(s32 *)(arg1 + 0x58) - *(s32 *)(arg1 + 0x5C);
        }
        *(s32 *)(arg1 + 0x5C) = 0;
        if (arg3 == 0) {
            if (*st == 2) {
                fn_8003C42C(arg1, 0);
            }
            *(s32 *)(arg1 + 0x3C) = 0;
        } else if (*st == 2 || *st == 6 || *st == 9) {
            if (fn_800248B4() != 0) {
                fn_800410A0(0);
            } else {
                fn_8003C42C(arg1, 0);
            }
        }
        fn_80022048(arg1, arg3);
    }
}

s32 fn_800312F8(u8 *arg0) {
    extern void fn_80030D3C();
    extern void fn_80031044();
    extern void fn_80031208();
    s32 sp8[2];
    s32 flag;
    u8 *a = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
    u8 *b = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
    s32 ea = *(s32 *)(a + 0x2C);
    s32 eb = *(s32 *)(b + 0x2C);
    s32 av, bv, t;

    if (*(u32 *)arg0 & 0x200) {
        fn_80030D3C(arg0, a, 0);
    }
    if (*(u32 *)arg0 & 0x400) {
        fn_80030D3C(arg0, b, 0);
    }
    if (*(u32 *)arg0 & 0x40000) {
        flag = 0;
    } else {
        flag = 1;
    }
    av = *(s32 *)(a + 0x24);
    t = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58);
    if (av >= t && *(s32 *)(b + 0x24) >= t) {
        bv = *(s32 *)(b + 0x24);
        if (bv <= av) {
            if (av <= bv) {
                *(s32 *)(arg0 + 0x18) = -1;
                goto end;
            }
            goto second;
        }
        goto first;
    }
    if (*(s32 *)(b + 0x24) >= t) {
first:
        *(u32 *)arg0 |= 0x4000;
        if (*(u32 *)arg0 & 0x20) {
            fn_80031044(arg0, ea, a, b, flag);
        }
        if (*(u32 *)arg0 & 0x40) {
            fn_80031208(arg0, eb, b, flag);
        }
        *(s32 *)(arg0 + 8) = 9;
        return 1;
    }
    if (av >= t) {
second:
        *(u32 *)arg0 |= 0x8000;
        if (*(u32 *)arg0 & 0x40) {
            fn_80031044(arg0, eb, b, a, flag);
        }
        if (*(u32 *)arg0 & 0x20) {
            fn_80031208(arg0, ea, a, flag);
        }
        *(s32 *)(arg0 + 8) = 9;
        return 1;
    }
end:
    *(s32 *)(arg0 + 8) = 8;
    return 0;
}

extern void fn_80024AA0(s32);
extern void fn_8003C42C(s32, s32);
s32 fn_800314B0(s32 *arg0, s32 arg1) {
    s32 pad[2];
    s32 r;
    s32 a, b;
    r = 0;
    a = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x668) + 0x2C);
    b = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C) + 0x2C);
    if (lbl_801AAFF8.f10 == 7) {
        return 0;
    }
    if (lbl_801AAFF8.f10 == 2 && fn_800248B4() != 0) {
        return 0;
    }
    fn_80024AA0(0);
    if (!(*arg0 & 0x40000)) {
        switch (arg1) {
        case 0:
            if (*arg0 & 0x40) {
                if (lbl_801AAFF8.f10 != 2 && lbl_801AAFF8.f10 != 6 && lbl_801AAFF8.f10 != 9) {
                    fn_8003C42C(b, 0);
                }
                r = 1;
            }
            break;
        case 1:
            if (*arg0 & 0x20) {
                if (lbl_801AAFF8.f10 != 2 && lbl_801AAFF8.f10 != 6 && lbl_801AAFF8.f10 != 9) {
                    fn_8003C42C(a, 0);
                }
                r = 1;
            }
            break;
        }
    }
    if (*arg0 & 0x30000) {
        return r;
    }
    return 0;
}
