/* 0x80006680-0x8000709C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline f32 sqrt_80006BC8(f32 d) {
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    volatile f32 y;
    if (d > lbl_80200120) {
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * (lbl_80200130 - ((f64) d * (r * r)));
        r = lbl_80200128 * r * (lbl_80200130 - ((f64) d * (r * r)));
        r = lbl_80200128 * r * (lbl_80200130 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

extern s16 *lbl_801FF468;
extern f32 lbl_80200110, lbl_80200120, lbl_80200124;

static inline s32 atan_idx(f32 r) {
    f32 t = lbl_80200110 * r;
    if (t > lbl_80200120) {
        return (s32)(lbl_80200124 + t);
    }
    return (s32)(t - lbl_80200124);
}

static inline s32 atan_tbl(f32 r) {
    return ((u16 *)lbl_801FF468)[atan_idx(r)];
}

extern f32 sin(f32);
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int fn_80007870();
void fn_80006680(void) {
    M2C_UNK OSInit();
    M2C_UNK VIInit();
    M2C_UNK DVDInit();
    OSInit();
    VIInit();
    DVDInit();
}

void fn_800066A8(void) {
    M2C_UNK fn_8000B22C();
    fn_8000B22C();
}

void fn_800066C8(s32 arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF460;
    extern s32 OSAllocFromArenaLo(s32, s32);
    extern void fn_80007778(void *, s32, s32);
    extern void OSGetArenaLo(void);
    extern void OSGetArenaHi(void);
    lbl_801FF460 = OSAllocFromArenaLo(arg0, 4);
    fn_80007778(lbl_801A8760, lbl_801FF460, arg0);
    OSGetArenaLo();
    OSGetArenaHi();
}

void fn_80006718(void) {
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32);
    extern f32 atan(f32);
    extern f32 sin(f32);
    extern f32 *lbl_801FF46C;
    extern s16 *lbl_801FF468;
    extern f32 lbl_80200100, lbl_80200104, lbl_80200108, lbl_8020010C, lbl_80200110;
    int i;
    f32 e, d, c, b, a;
    lbl_801FF46C = fn_80007870(lbl_801A8760, 0x10000);
    lbl_801FF468 = fn_80007870(lbl_801A8760, 0x1002);
    a = lbl_80200100; b = lbl_80200104; c = lbl_80200108;
    for (i = 0; i < 0x4000; i++) {
        lbl_801FF46C[i] = sin(a * ((b * (f32)i) / c));
    }
    d = lbl_8020010C; e = lbl_80200110;
    for (i = 0; i < 0x800; i++) {
        lbl_801FF468[i] = (s16)(d * atan((f32)i / e));
    }
    lbl_801FF468[0x800] = 0x2000;
}

s32 fn_80006854(f32 x, f32 y) {
    if (x >= lbl_80200120) {
        if (y >= lbl_80200120) {
            if (x >= y) {
                if (lbl_80200120 == x) return 0;
                return 0x4000 - atan_tbl(y / x);
            }
            if (lbl_80200120 == y) return 0x4000;
            return atan_tbl(x / y);
        } else {
            f32 ny = -y;
            if (x >= ny) {
                if (lbl_80200120 == x) return 0;
                return atan_tbl(ny / x) + 0x4000;
            }
            return 0x8000 - atan_tbl(x / ny);
        }
    }
    if (y >= lbl_80200120) {
        if (lbl_80200120 == y) return -0x4000;
        {
            f32 nx = -x;
            if (nx >= y) {
                return atan_tbl(y / nx) - 0x4000;
            }
            return -atan_tbl(nx / y);
        }
    }
    if (x <= y) {
        return -0x4000 - atan_tbl(y / x);
    }
    return atan_tbl(x / y) - 0x8000;
}

void fn_80006BA0(void *arg0) {
    M2C_UNK fn_80006854(f32, f32);
    fn_80006854(M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0));
}

void fn_80006BC8(void *arg0) {
    extern s32 fn_80006854(f32, f32);
    f32 x = M2C_FIELD(arg0, f32 *, 0);
    f32 z = M2C_FIELD(arg0, f32 *, 8);
    f32 a = x * x;
    f32 b = z * z;
    fn_80006854(M2C_FIELD(arg0, f32 *, 4), sqrt_80006BC8(a + b));
}

void fn_80006C5C(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[b & 0x3FFF];
    out[2] = lbl_801FF46C[a & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
}

extern f32 *lbl_801FF46C;
extern f32 lbl_80200120, lbl_80200138, lbl_8020013C;
void fn_80006CBC(f32 *out, s32 x, s32 y, f32 scale) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    out[0] = lbl_801FF46C[(a + 0x1000) & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[b & 0x3FFF];
    out[2] = lbl_801FF46C[a & 0x3FFF] * lbl_801FF46C[(b + 0x1000) & 0x3FFF];
    out[0] *= scale;
    out[1] *= scale;
    out[2] *= scale;
}

void fn_80006D40(f32 *v, f32 *w, f32 k) {
    extern f32 lbl_80200120, lbl_80200138, lbl_8020013C;
    f32 *py = v + 1;
    f32 *pz = v + 2;
    f32 dot = w[1] * v[1] + w[0] * v[0] + w[2] * v[2];
    f32 t;
    if (dot >= lbl_80200120) {
        return;
    }
    t = dot * lbl_80200138;
    v[0] += w[0] * t;
    v[1] += w[1] * t;
    v[2] += w[2] * t;
    v[0] *= (k = lbl_8020013C - k);
    *py *= k;
    *pz *= k;
}

void fn_80006DDC(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_80200100;
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    extern f32 lbl_80200144;
    f32 d;
    arg0[2] = lbl_80200144 * (f32) fn_80006854(arg1[1], arg1[0]);
    d = arg1[1] * arg1[1];
    d += arg1[0] * arg1[0];
    if (d > lbl_80200120) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[1] = lbl_80200144 * (f32) fn_80006854(-arg1[2], d);
    arg0[0] = lbl_80200100 * arg1[3];
}

void fn_80006EF4(f32 *arg0, f32 *arg1) {
    extern s32 fn_80006854(f32, f32);
    extern f32 lbl_80200120;
    extern f64 lbl_80200128;
    extern f64 lbl_80200130;
    extern f32 lbl_80200140;
    f32 y = arg1[1];
    f32 d;
    arg0[1] = lbl_80200140 * (f32) fn_80006854(arg1[2], y);
    d = y * y + arg1[2] * arg1[2];
    if (d > lbl_80200120) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        r = lbl_80200128 * r * -(((f64) d * (r * r)) - lbl_80200130);
        s = (f32) ((f64) d * r);
        d = s;
    }
    arg0[0] = lbl_80200140 * (f32) fn_80006854(d, arg1[0]);
    arg0[2] = lbl_80200120;
    arg0[3] = arg1[3];
}

extern f32 *lbl_801FF46C;
extern f32 lbl_80200148;
void fn_8000700C(f32 *out, f32 *in) {
    f32 *tbl = lbl_801FF46C;
    s32 a = ((s32)(lbl_80200148 * in[0]) + 2) >> 2;
    s32 b = ((s32)(lbl_80200148 * in[1]) + 2) >> 2;
    f32 c = tbl[a & 0x3FFF];
    f32 d = tbl[(a + 0x1000) & 0x3FFF];
    f32 e = tbl[(b + 0x1000) & 0x3FFF];
    f32 f = tbl[b & 0x3FFF];
    out[0] = d;
    out[1] = c * e;
    out[2] = c * f;
    out[3] = in[3];
}
