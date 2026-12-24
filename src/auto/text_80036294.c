/* 0x80036294-0x80036D40. Original file name unknown; boundaries from constant pools. */
#include "common.h"

s32 fn_8008F5E8(s32, s32, s32, s32);
void fn_80036B58(char *, int);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
s32 fn_80008924(const char *fmt, ...);
void fn_8001B7A0(void *arg0, int arg1, int arg2);
extern s16 lbl_801AA12C[];
void fn_80036C2C(char *arg0, s32 arg1);
extern f32 lbl_80200628;
extern f32 lbl_8020062C;
extern f32 lbl_80200630;
void fn_80036294(u8 *arg0, s32 arg1) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    s32 cur;
    s32 v;
    s32 n;
    s32 m;
    cur = *(s32 *)(arg0 + 0x260);
    if (cur >= 0 && (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) == 0 || !(*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x3000))) {
        if (*(s32 *)(arg0 + 0x20) / 16 == 3) {
            v = (s32)((f32)cur + (f32)arg1);
        } else {
            n = *(s16 *)(arg0 + 0x144) + *(s16 *)(arg0 + 0x146);
            if (n > 1) {
                m = n - 1;
                if (m > 10) {
                    m = 10;
                }
                arg1 = (s32)((f32)arg1 * (lbl_8020062C * (f32)m + lbl_80200628));
            }
            if (*(s32 *)(arg0 + 0x240) * 100 / *(s32 *)(arg0 + 0x250) > 0x50) {
                v = (s32)(lbl_80200630 * (f32)arg1 + (f32)cur);
            } else {
                v = (s32)((f32)cur + (f32)arg1);
            }
            if (cur < 0x1E00 && v >= 0x1E00) {
                fn_8008F5E8(0x300, 0x12C, 0x7F00, 0);
                *(s32 *)(lbl_801A8D78 + 0x60) = 0;
                *(u8 **)(lbl_801A8D78 + 0x860) = arg0;
                *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), 5);
                *(s32 *)(lbl_801A8D78 + 0x54) = 0;
                *(s32 *)(lbl_801A8D78 + 0x58) = 0xF;
                fn_80008544(0x10, 0x800, 1);
            }
            if (*(s32 *)(arg0 + 0x260) < 0x3BFF && v >= 0x3BFF) {
                fn_8008F5E8(0x300, 0x12C, 0x7F00, 0);
                *(s32 *)(lbl_801A8D78 + 0x60) = 1;
                *(u8 **)(lbl_801A8D78 + 0x860) = arg0;
                *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), 5);
                *(s32 *)(lbl_801A8D78 + 0x54) = 0;
                *(s32 *)(lbl_801A8D78 + 0x58) = 0xF;
                fn_80008544(0x10, 0x800, 1);
            }
        }
        if (v > 0x3BFF) {
            v = 0x3BFF;
        }
        if (v < 0) {
            v = 0;
        }
        *(s32 *)(arg0 + 0x260) = v;
    }
}

/* fn_80036294's counterpart for negative amounts: no scaling, stops at -1 */
static inline void drainGauge(u8 *arg0, s32 arg1) {
    s32 cur = *(s32 *)(arg0 + 0x260);
    if (cur >= 0 && (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) == 0 || !(*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x3000))) {
        s32 v = (s32)((f32)cur + (f32)arg1);
        if ((s32)((f32)cur + (f32)arg1) < 0) {
            v = -1;
        }
        *(s32 *)(arg0 + 0x260) = v;
    }
}

static inline s32 clampMax(s32 value, s32 max) {
    s32 result = value;
    if (value > max) {
        result = max;
    }
    return result;
}

static inline s32 hasGauge(u8 *arg0) {
    if (*(s32 *)(arg0 + 0x260) < 0) {
        return 0;
    }
    return 1;
}

s32 fn_80036564(u8 *arg0, s32 arg1) {
    extern f32 lbl_80200640;
    extern f32 lbl_80200644;
    s32 ret = 0;

    if (*(s32 *)(arg0 + 0x240) >= 0 && !(*(u32 *)(arg0 + 0x128) & 0x810000)) {
        if (*(s32 *)(arg0 + 0x260) != -2) {
            if (*(s32 *)(arg0 + 0x20) / 16 != 3) {
                if (*(s32 *)(arg0 + 0x264) < 0) {
                    drainGauge(arg0, *(s32 *)(arg0 + 0x264));
                    *(s32 *)(arg0 + 0x264) = 0;
                } else if (*(s32 *)(arg0 + 0x264) > 0) {
                    fn_80036294(arg0, *(s32 *)(arg0 + 0x264));
                    *(s32 *)(arg0 + 0x264) = 0;
                }
                if (!(*(u32 *)(arg0 + 0x20) & 0xF0)) {
                    if (hasGauge(arg0) && !(*(u32 *)(arg0 + 0x134) & 0x8000)) {
                        fn_80036294(arg0, 1);
                    } else if (!(*(u32 *)(arg0 + 0x120) & 0x8000)) {
                        *(s32 *)(arg0 + 0x260) = 0;
                    }
                }
            } else if (*(s32 *)(lbl_801A8D78 + 0x44) != 9 || !(*(u32 *)(arg0 + 0x11C) & 2)) {
                if (!(*(u32 *)(arg0 + 0x120) & 0x1000000)) {
                    *(s32 *)(arg0 + 0x260) = *(s32 *)(arg0 + 0x260) - 0x15;
                    if (*(s32 *)(arg0 + 0x260) < 0) {
                        *(s32 *)(arg0 + 0x260) = -2;
                    }
                }
                if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x2000)) {
                    *(s32 *)(arg0 + 0x260) = *(s32 *)(arg0 + 0x260) + 0x15;
                }
            }
        }
        if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x23C)) {
            *(s32 *)(arg0 + 0x23C) = *(s32 *)(arg0 + 0x23C) + 1;
        }
        if ((*(u32 *)arg0 & 1) && !(*(u32 *)arg0 & 8)) {
            if ((*(u32 *)(arg0 + 0x20) & 0xF0) && !(*(u32 *)(arg0 + 0x120) & 0x10008000) && *(s32 *)(arg0 + 0x244) < *(s32 *)(arg0 + 0x240)) {
                *(s32 *)(arg0 + 0x24C) = *(s32 *)(arg0 + 0x24C) + *(s32 *)(arg0 + 0x248);
                if (*(s32 *)(arg0 + 0x24C) >= 0x100) {
                    *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x240) - *(s32 *)(arg0 + 0x24C) / 256;
                    if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x240)) {
                        *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x244);
                    }
                    *(s32 *)(arg0 + 0x24C) = (u8)*(s32 *)(arg0 + 0x24C);
                }
            }
            if (*(s32 *)(arg0 + 0x254) != 0) {
                s32 *debugOn = (s32 *)((u8 *)&lbl_801AAFF8 + 0x68C);
                if (*debugOn != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x80)) {
                    *(s32 *)(arg0 + 0x254) = (s32)(lbl_80200640 * (f32)*(s32 *)(arg0 + 0x254));
                }
                if (*debugOn != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x40)) {
                    *(s32 *)(arg0 + 0x254) = (s32)(lbl_80200644 * (f32)*(s32 *)(arg0 + 0x254));
                }
            }
            if (*(s32 *)(arg0 + 0x254) < 0) {
                fn_8001B7A0(arg0, 0, 5);
                *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x240) - *(s32 *)(arg0 + 0x254);
                *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x244) - (*(s32 *)(arg0 + 0x254) * 0x3C) / 100;
                if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x250)) {
                    *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x250);
                }
                if (*(s32 *)(arg0 + 0x240) > *(s32 *)(arg0 + 0x250)) {
                    *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x250);
                }
                *(s32 *)(arg0 + 0x25C) = -*(s32 *)(arg0 + 0x254);
                *(s32 *)(arg0 + 0x254) = 0;
            } else if (*(s32 *)(arg0 + 0x254) != 0) {
                s32 w = *(s32 *)(arg0 + 0x254) * 4 + 0x40;
                if (*(s32 *)(arg0 + 0x254) * 4 + 0x40 > 0xFF) {
                    w = 0xFF;
                }
                fn_8001B7A0(arg0, 0, w / 10 + 10);
                *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x240) + *(s32 *)(arg0 + 0x254);
                *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x244) + (*(s32 *)(arg0 + 0x254) * 0x3C) / 100;
                if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x250)) {
                    *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x250);
                }
                *(s32 *)(arg0 + 0x25C) = *(s32 *)(arg0 + 0x254);
                *(s32 *)(arg0 + 0x254) = 0;
            }
            if ((*(u32 *)(arg0 + 0x20) & 0xF0) && !(*(u32 *)(arg0 + 0x124) & 0x60000000) && !(*(u32 *)(arg0 + 0x120) & 0x10008000)) {
                *(s32 *)(arg0 + 0x25C) = 0;
                *(s32 *)(arg0 + 0x254) = 0;
            }
            if (*(u32 *)(arg0 + 0x11C) & 2) {
                if (*(s32 *)(arg0 + 0x240) > *(s32 *)(arg0 + 0x250)) {
                    *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x250);
                    *(s32 *)(arg0 + 0x23C) = *(s32 *)(arg0 + 0x250);
                    *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x250);
                }
                if (*(s32 *)(arg0 + 0x240) == *(s32 *)(arg0 + 0x250) && (*(u32 *)(arg0 + 0x124) & 0x10000000)) {
                    *(s32 *)(arg0 + 0x240) = 0;
                    *(s32 *)(arg0 + 0x23C) = 0;
                    *(s32 *)(arg0 + 0x244) = 0;
                }
            } else if (*(s32 *)(arg0 + 0x240) > *(s32 *)(arg0 + 0x250)) {
                fn_8001B7A0(arg0, 0, 0x78);
                ret = 1;
                *(u32 *)(arg0 + 0x124) |= 0x200000;
                *(u32 *)arg0 |= 0x10;
                *(s32 *)(arg0 + 0x240) = -1;
                *(s32 *)(arg0 + 0x244) = -1;
                *(s32 *)(arg0 + 0x23C) = -1;
                *(s32 *)(arg0 + 0x298) = -1;
            }
        }
    } else {
        *(s32 *)(arg0 + 0x254) = 0;
    }
    return ret;
}

void fn_80036B00(char *arg0) {
    s32 flags = *(s32 *)(arg0 + 0x134);
    if ((flags & 0x800) && !(*(s32 *)(arg0 + 0x20) & 0xF0) && !(flags & 0x8000)) {
        *(s32 *)(arg0 + 0x264) += (*(s32 *)(arg0 + 0x27C) * 0x3C) / 8;
        if (*(s32 *)(arg0 + 0x230) == 0x2D) {
            *(s32 *)(arg0 + 0x264) += 0x1E0;
        }
    }
}

void fn_80036B58(char *arg0, int arg1) {
    s32 v;
    s32 add;
    s32 f;
    if (*(s32 *)(arg0 + 0x240) < 0) return;
    if (*(s32 *)(arg0 + 0x128) & 0x810000) return;
    f = *(s32 *)arg0;
    if (!(f & 1)) return;
    if (f & 8) return;
    v = *(s32 *)(arg0 + 0x260);
    if (v == 0x3BFF) return;
    if (v < 0) v = 0x3BFF; else v = 0x3BFF - v;
    add = (v * 0x32) / 15359 + 0x1E;
    *(s32 *)(arg0 + 0x240) += add;
    *(s32 *)(arg0 + 0x244) += (add * 0x3C) / 100;
    if (*(s32 *)(arg0 + 0x244) > *(s32 *)(arg0 + 0x250)) {
        *(s32 *)(arg0 + 0x244) = *(s32 *)(arg0 + 0x250);
    }
    if (*(s32 *)(arg0 + 0x240) > *(s32 *)(arg0 + 0x250)) {
        *(s32 *)(arg0 + 0x240) = *(s32 *)(arg0 + 0x250);
    }
    *(s32 *)(arg0 + 0x260) = 0x3BFF;
}

void fn_80036C2C(char *arg0, s32 arg1) {
    if (*(s32 *)(arg0 + 0x240) >= 0 && !(*(s32 *)(arg0 + 0x128) & 0x810000)) {
        s32 f = *(s32 *)arg0;
        if ((f & 1) && !(f & 8)) {
            *(s32 *)(arg0 + 0x240) -= arg1;
            *(s32 *)(arg0 + 0x244) -= arg1;
            *(s32 *)(arg0 + 0x23C) -= arg1;
            if (*(s32 *)(arg0 + 0x240) < 0) *(s32 *)(arg0 + 0x240) = 0;
            if (*(s32 *)(arg0 + 0x244) < 0) *(s32 *)(arg0 + 0x244) = 0;
            if (*(s32 *)(arg0 + 0x23C) < 0) *(s32 *)(arg0 + 0x23C) = 0;
        }
    }
}

extern char lbl_8017E4F0[];
void fn_80036CB8(char *arg0, s32 unused) {
    char *s = lbl_8017E4F0;
    fn_80008924(s, *(s32 *)(arg0 + 0x23C), *(s32 *)(arg0 + 0x240), *(s32 *)(arg0 + 0x244), *(s32 *)(arg0 + 0x248), *(s32 *)(arg0 + 0x24C));
    s += 0x20;
    fn_80008924(s, *(s32 *)(arg0 + 0x250), *(s32 *)(arg0 + 0x254), *(s32 *)(arg0 + 0x258), *(s32 *)(arg0 + 0x25C));
    fn_80008924(lbl_8017E4F0 + 0x38, *(s32 *)(arg0 + 0x260), *(s32 *)(arg0 + 0x264));
}
