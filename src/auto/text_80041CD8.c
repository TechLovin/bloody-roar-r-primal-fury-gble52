/* 0x80041CD8-0x80042844. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline int fn_80042280_chk3(u8 *s, u8 *t, u8 *o);

static inline int fn_80042280_chk3(u8 *s, u8 *t, u8 *o) {
    int r = 0;
    if ((*(u32 *)(o + 0x124) & 0x80000) || *(f32 *)(s + 0x154) != *(f32 *)(t + 0x154)) {
        r = 1;
    } else if (*(u32 *)(o + 0x818) & 0x200) {
        r = 1;
    } else if (*(s32 *)(o + 0x2B0) > 0) {
                  u32 f;
        if ((*(u32 *)(o + 0x130) & 0x40000F) == 0x40000F) {
            r = 1;
        } else if (*(u16 *)(o + 0x370) & 0x270) {
            *(s32 *)(o + 0x2B0) = 0;
            f = *(u32 *)(o + 0x130);
            if (f & 0x400000) {
                if (f & 1) {
                    if (*(u16 *)(o + 0x36E) & 1) r = 1;
                } else if (f & 2) {
                    if (*(u16 *)(o + 0x36E) & 2) r = 1;
                } else if (f & 4) {
                    if (*(u16 *)(o + 0x36E) & 4) r = 1;
                } else if (f & 8) {
                    if (*(u16 *)(o + 0x36E) & 8) r = 1;
                } else {
                    if (!(*(u16 *)(o + 0x36E) & 0xF)) r = 1;
                }
            }
        }
    }
    return r;
}

void fn_800415A8(void *);
typedef struct { f32 x, y, z; } V3_39694;
extern f32 PSVECDistance(f32 *, f32 *);
s32 fn_80014540(s32 *arg0);
extern void fn_80042280(void *, s32);
void fn_800415A8(void *arg0);
extern f32 lbl_802006E8;
extern f32 PSVECDistance(f32 *, f32 *);
f32 fn_80041CD8(char *arg0, char *arg1) {
    f32 a[3], b[3], c[3];
    f32 pad[9];
    f32 *p;
    f32 d1, d2;
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg0 + 0x108) + 0x38) + 0x4E0) + 0x44);
    a[0] = p[3]; a[1] = p[7]; a[2] = p[11];
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg1 + 0x108) + 0x38) + 0x4E0) + 0x44);
    b[0] = p[3]; b[1] = p[7]; b[2] = p[11];
    p = (f32 *)(*(char **)(*(char **)(*(char **)(arg1 + 0x108) + 0x38) + 0x2C4) + 0x44);
    c[0] = p[3]; c[1] = p[7]; c[2] = p[11];
    a[1] = lbl_802006E8;
    b[1] = lbl_802006E8;
    c[1] = lbl_802006E8;
    d1 = PSVECDistance(a, b);
    d2 = PSVECDistance(a, c);
    if (d1 > d2) {
        return d2;
    }
    return d1;
}

extern f64 lbl_802006F8;
extern f64 lbl_80200700;
extern f32 lbl_802006EC, lbl_802006F0, lbl_802006F4;
s32 fn_80041DB0(void *self, void *other) {
    u8 *a = self;
    u8 *b = other;
    f32 d, e;
    V3_39694 p0, p1, p2, p3, p4, p5;
    if (*(s16 *)(a + 0x7DC) < 0) return 0;
    if (*(u32 *)(a + 0x7D8) == 0) return 0;
    if (*(s32 *)(a + 0x2A4) > 0) return 0;
    if (!(*(u16 *)(a + 0x370) & 0x200) && (*(u16 *)(a + 0x36E) & 0x200)) return 0;
    if (!(*(u32 *)(a + 0x124) & 0x80000) && (*(u32 *)(b + 0x124) & 0x80000)) return 0;
    if ((*(u32 *)(b + 0x120) & 0x10000000) && !(*(u32 *)(b + 0x124) & 0x40000) && !(*(u32 *)(b + 0x12C) & 0x8000)) return 0;
    if (*(u32 *)(a + 0x120) & 0x1040000) return 0;
    if (*(u32 *)(a + 0x120) & 0x400) return 0;
    if (*(u32 *)(a + 0x124) & 0x40) return 0;
    if (*(u32 *)(a + 0x7D8) & 0x100) {
        f64 t = lbl_802006F8 + *(f32 *)(a + 0x154);
        if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(a + 0x108) + 0x38) + 0x2C4) + 0x60) < t) return 0;
        if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(b + 0x108) + 0x38) + 0x2C4) + 0x60) < t) return 0;
        if (*(u32 *)(b + 0x818) & 0x2000000) d = lbl_802006EC;
        else if (*(u32 *)(b + 0x818) & 0x4000000) d = lbl_802006F0;
        else if (*(u32 *)(b + 0x818) & 0x8000000) d = lbl_802006F4;
        else d = lbl_802006E8;
        if (__fabs(*(f32 *)(a + 0x1A8)) > *(f32 *)(a + 0x7E0) + d) return 0;
        if (!(*(u32 *)(a + 0x124) & 0x80)) return 0;
        if (!(*(u32 *)(a + 0x120) & 0x1000)) return 0;
        if (*(u32 *)(a + 0x120) & 0x4000) return 0;
    }
    if (*(u32 *)(a + 0x7D8) & 0x80) {
        if (__fabs(*(f32 *)(a + 0x1A8)) > lbl_80200700) return 0;
        if (*(u32 *)(a + 0x120) & 0x1000) {
            if (*(u32 *)(a + 0x120) & 0x2800) return 0;
        } else if (*(u32 *)(a + 0x120) & 0x800) return 0;
    }
    if ((*(u32 *)(a + 0x120) & 0x80000000) && (*(u32 *)(a + 0x120) & 0x20000000)) return 0;
    if (!(*(u32 *)(a + 0x124) & 0x4000)) return 0;
    if (*(s32 *)(b + 0x2A8) != 0) return -1;
    if (*(u32 *)(b + 0x128) & 0x40000000) return -1;
    if ((!(*(u32 *)(b + 0x124) & 0x400000) || ((*(u32 *)(b + 0x120) & 0x80000000) && (*(u32 *)(b + 0x120) & 0x80000)))
        && (!(*(u32 *)(b + 0x120) & 0x80000000) || !(*(u32 *)(b + 0x12C) & 0x8000))
        && (*(u32 *)(b + 0x120) & 0x80000000) && *(s32 *)(b + 0x274) <= 0) return -1;
    d = fn_80041CD8((char *)a, (char *)b);
    if (*(u32 *)(b + 0x818) & 0x2000000) e = lbl_802006EC;
    else if (*(u32 *)(b + 0x818) & 0x4000000) e = lbl_802006F0;
    else if (*(u32 *)(b + 0x818) & 0x8000000) e = lbl_802006F4;
    else e = lbl_802006E8;
    if (d > *(f32 *)(a + 0x7E0) + e) return -1;
    if (*(s32 *)(a + 0x19C) < -0xAAA || *(s32 *)(a + 0x19C) > 0xAAA) return -1;
    if ((!(*(u32 *)(a + 0x7D8) & 0x1000) || (*(u32 *)(b + 0x124) & 0x400000)) && (!(*(u32 *)(a + 0x7D8) & 0x2000) || !(*(u32 *)(b + 0x124) & 0x400000))) return -1;
    if (*(u32 *)(a + 0x7D8) & 0x200) {
        if (*(u32 *)(b + 0x124) & 0x40000) return -1;
        if (*(u32 *)(b + 0x120) & 1) return 1;
    }
    if (*(u32 *)(a + 0x7D8) & 0x400) {
        if (*(u32 *)(b + 0x124) & 0x40000) return -1;
        if (*(u32 *)(b + 0x120) & 0x30) return 1;
    }
    if ((*(u32 *)(a + 0x7D8) & 0x800) && (*(u32 *)(b + 0x124) & 0x40000)) return 1;
    return -1;
}

void fn_80042280(void *self, s32 unused) {
    extern s32 fn_80014540(s32);
    extern s32 fn_800415A8(void *);
    extern s32 fn_80041DB0(void *, void *);
    extern s32 fn_80047FFC(s32);
    s32 ra, rb;
    u8 *b;
    u8 *a = self;
    b = *(u8 **)(a + 0x38);

    if (b != NULL && *(u32 *)(b + 0x108) != 0) {
        if (!(*(u32 *)a & 0x200) && !(*(u32 *)b & 0x200)) {
            *(u32 *)a |= 0x200;
            *(u32 *)b |= 0x200;
            if (fn_80047FFC(0) != 0) {
                if (!(*(u32 *)(a + 0x7D8) & 0x8000)) fn_800415A8(a);
                if (!(*(u32 *)(b + 0x7D8) & 0x8000)) fn_800415A8(b);
            }
            if (*(u32 *)(a + 0x7D8) & 0x8000) {
                *(u32 *)(a + 0x7D8) = 0;
                *(u32 *)(a + 0x134) |= 0x400000;
                *(u32 *)(b + 0x134) |= 0x800000;
                *(s16 *)(b + 0x7E6) = *(s16 *)(a + 0x7DC);
                fn_80014540(*(s32 *)(a + 0x10C));
                fn_80014540(*(s32 *)(b + 0x10C));
                return;
            }
            if (*(u32 *)(b + 0x7D8) & 0x8000) {
                *(u32 *)(b + 0x7D8) = 0;
                *(u32 *)(b + 0x134) |= 0x400000;
                *(u32 *)(a + 0x134) |= 0x800000;
                *(s16 *)(a + 0x7E6) = *(s16 *)(b + 0x7DC);
                fn_80014540(*(s32 *)(a + 0x10C));
                fn_80014540(*(s32 *)(b + 0x10C));
                return;
            }
            if (!(*(u32 *)(a + 0x128) & 0x10000)) {
                u32 fl = *(u32 *)(a + 0x120);
                if (!(fl & 0x40100000) && !(*(u32 *)(b + 0x120) & 0x40100000)) {
                    if (!(*(u32 *)(a + 0x124) & 0x6000000) && !(*(u32 *)(b + 0x124) & 0x6000000)) {
                        ra = fn_80041DB0(a, b);
                        rb = fn_80041DB0(b, a);
                        if ((ra | rb) != 0) {
                            if (ra == rb) {
                                if (*(u32 *)(a + 0x7D8) & 0x4000) *(u32 *)(a + 0x134) |= 0x600000;
                                if (*(u32 *)(b + 0x7D8) & 0x4000) *(u32 *)(b + 0x134) |= 0x600000;
                                *(u32 *)(a + 0x7D8) = 0;
                                *(u32 *)(b + 0x7D8) = 0;
                                return;
                            }
                            switch (ra) {
                            case 0:
                                break;
                            case -1:
                                if (*(u32 *)(a + 0x7D8) & 0x4000) *(u32 *)(a + 0x134) |= 0x600000;
                                *(u32 *)(a + 0x7D8) = 0;
                                break;
                            case 1:
                                if (*(u32 *)(a + 0x7D8) & 0x100000) *(u32 *)(a + 0x134) |= 0x100;
                                *(u32 *)(a + 0x134) |= 0x400000;
                                *(u32 *)(b + 0x134) |= 0x800000;
                                *(s16 *)(b + 0x7E6) = *(s16 *)(a + 0x7DC);
                                *(u32 *)(a + 0x7D8) = 0;
                                fn_80014540(*(s32 *)(a + 0x10C));
                                fn_80014540(*(s32 *)(b + 0x10C));
                                break;
                            }
                            switch (rb) {
                            case 0:
                                break;
                            case -1:
                                if (*(u32 *)(b + 0x7D8) & 0x4000) *(u32 *)(b + 0x134) |= 0x600000;
                                *(u32 *)(b + 0x7D8) = 0;
                                break;
                            case 1:
                                if (*(u32 *)(b + 0x7D8) & 0x100000) *(u32 *)(b + 0x134) |= 0x100;
                                *(u32 *)(b + 0x134) |= 0x400000;
                                *(u32 *)(a + 0x134) |= 0x800000;
                                *(s16 *)(a + 0x7E6) = *(s16 *)(b + 0x7DC);
                                *(u32 *)(b + 0x7D8) = 0;
                                fn_80014540(*(s32 *)(a + 0x10C));
                                fn_80014540(*(s32 *)(b + 0x10C));
                                break;
                            }
                        }
                    }
                    return;
                }
                if ((fl & 0x40000000) && (*(u32 *)(b + 0x120) & 0x100000)) {
                    if (fn_80042280_chk3(a, b, b)) {
                        *(s32 *)(b + 0x2AC) = 0;
                        *(s32 *)(b + 0x2B0) = 0;
                        *(u32 *)(a + 0x134) |= 0x4000000;
                        *(u32 *)(b + 0x134) |= 0x4000000;
                    }
                    return;
                }
                if ((*(u32 *)(b + 0x120) & 0x40000000) && (fl & 0x100000)) {
                    if (fn_80042280_chk3(a, b, a)) {
                        *(s32 *)(a + 0x2AC) = 0;
                        *(s32 *)(a + 0x2B0) = 0;
                        *(u32 *)(b + 0x134) |= 0x4000000;
                        *(u32 *)(a + 0x134) |= 0x4000000;
                    }
                }
            }
        }
    }
}
