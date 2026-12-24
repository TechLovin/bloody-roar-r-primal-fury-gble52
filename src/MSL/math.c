/* MSL/math.c: 0x800F06AC-0x800F10D0. Metrowerks C library. */
#include "common.h"

extern float lbl_8017AB7C[];
extern float lbl_8017ADC8[];
extern float lbl_80201750[2];
extern float lbl_80201758, lbl_8020175C, lbl_80201760, lbl_80201764, lbl_80201768, lbl_8020176C, lbl_80201770, lbl_80201774, lbl_80201778, lbl_8020177C;

#pragma push
#pragma always_inline on
static inline int p_class(float x) {
    union { float f; int s; } u;
    u.f = x;
    switch (u.s & 0x7F800000) {
    case 0x7F800000: return (u.s & 0x7FFFFF) ? 1 : 2;
    case 0: return (u.s & 0x7FFFFF) ? 5 : 3;
    default: return 4;
    }
}
#pragma pop

#pragma push
#pragma always_inline on
static inline float log2_inline(float x, const float *tbl) {
    float b;
    struct Log2Coef { float a, b; } t;
    float r;
    float c;
    int e, i, m;
    float d;
    t = *(struct Log2Coef *)&lbl_80201758;
    m = *(int *)&x & 0x7FFFFF;
    e = (*(unsigned *)&x >> 23) - 0x80;
    i = (*(unsigned *)&x >> 16) & 0x7F;
    if ((*(int *)&x & 0xFFFF) != 0) {
        *(int *)&b = (*(int *)&x & 0x7F0000) | 0x3F800000;
        *(int *)&c = m | 0x3F800000;
        if (*(int *)&x & 0x8000) {
            i += 1;
            *(int *)&b += 0x10000;
        }
        d = c - b;
        d *= lbl_8017AB7C[i];
        r = d * d * (d * t.b + t.a);
        return 1.375f + (float)e + (tbl[i] + (d + (lbl_80201750[0] * d + (lbl_80201750[1] * d + r))));
    }
    return 1.375f + (float)e + tbl[i];
}

static inline float exp2_inline(float x, const float *tbl) {
    float scale;
    float f, r;
    *(int *)&scale = (int)x;
    f = x - (float)*(int *)&scale;
    if (*(int *)&scale > 0x80) return lbl_80201760;
    if (*(int *)&scale < -0x7F) return 0.0f;
    *(int *)&scale += 0x7F;
    *(int *)&scale <<= 23;
    r = f * (f * (f * (f * (f * (f * (f * (f * (f * tbl[0x224 / 4] + tbl[0x220 / 4]) + tbl[0x21C / 4]) + tbl[0x218 / 4]) + tbl[0x214 / 4]) + tbl[0x210 / 4]) + tbl[0x20C / 4]) + tbl[0x208 / 4]) + tbl[0x204 / 4]);
    return scale * (0.75f + (0.25f + r));
}
#pragma pop

extern f32 lbl_8017A8B4[];
extern f32 lbl_8017ADC8[];
extern f32 lbl_80201760;
extern f32 lbl_80201768;
extern f32 lbl_80201788;
extern f32 lbl_8020178C;
extern f32 lbl_80201790;
extern f32 lbl_80201794;
extern f32 __float_nan[4];
extern f32 __float_huge[4];
extern f64 lbl_80201738;
extern f64 lbl_80201740;
extern f64 lbl_80201748;
extern f32 __float_nan[];
extern f32 __float_huge[];
f64 fn_800F06AC(f64 x) {
    f64 g;
    f64 zero = lbl_80201738;
    if (x > zero) {
        g = __frsqrte(x);
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        return x * g;
    }
    if (zero == x) {
        return zero;
    }
    if (x != zero) {
        return __float_nan[0];
    }
    return __float_huge[0];
}

float powf(float x, float y) {
    const float *tbl = lbl_8017ADC8;
    if (x > 0.0f) {
        return exp2_inline(y * log2_inline(x, tbl), tbl);
    }
    if (x < 0.0f) {
        int n = (int)y;
        if (y - (float)(int)y) return lbl_80201764;
        if (n % 2) {
            return -exp2_inline(y * log2_inline(-x, tbl), tbl);
        }
        return exp2_inline(y * log2_inline(-x, tbl), tbl);
    }
    if (p_class(x) == 1) return x;
    switch (p_class(y)) {
    case 3:
        return 1.0f;
    case 1:
    case 2:
        return lbl_80201764;
    case 4:
    case 5:
        if (y < 0.0f) {
            if (-0.0f == x) return -lbl_80201760;
            return lbl_80201760;
        }
    }
    return 0.0f;
}

f32 expf(f32 x) {
    s32 pad;
    union { s32 i; f32 f; } u;
    f32 *c = lbl_8017ADC8;
    s32 i, k;
    f32 t, r;
    if (x > lbl_80201788) {
        return lbl_80201760;
    } else if (x < lbl_8020178C) {
        return lbl_80201768;
    } else {
        i = (s32)x;
        k = i + 0x58;
        u.i = (k + 0x27) << 23;
        t = x - (f32)i;
        r = t * (t * (t * (t * (t * (t * (t * (t * c[0x244 / 4] + c[0x240 / 4]) + c[0x23C / 4]) + c[0x238 / 4]) + c[0x234 / 4]) + c[0x230 / 4]) + c[0x22C / 4]) + c[0x228 / 4]);
        return lbl_8017A8B4[k] * (u.f * (lbl_80201790 + (lbl_80201794 + r)));
    }
}

extern f32 lbl_80201798, lbl_8020179C, lbl_802017A0, lbl_802017A4, lbl_802017A8;
extern f32 lbl_8017A6B0[], lbl_8017AB7C[];
extern f32 lbl_802017A0, lbl_802017A4, lbl_802017A8;
f32 logf(f32 x) {
    struct LogCoef { f32 a, b; };
    f32 lo, hi;
    struct LogCoef c;
    f32 r;
    s32 m;
    u32 bits;
    s32 e, idx;
    f32 d;
    switch (*(s32 *)&x & 0x7F800000) {
    default:
        c = *(struct LogCoef *)&lbl_80201798;
        bits = *(u32 *)&x;
        m = bits & 0x7FFFFF;
        e = (bits >> 23) - 0x7F;
        idx = (bits >> 16) & 0x7F;
        if ((bits & 0xFFFF) != 0) {
            *(u32 *)&lo = (bits & 0x7F0000) | 0x3F800000;
            *(u32 *)&hi = m | 0x3F800000;
            if (bits & 0x8000) {
                idx += 1;
                *(u32 *)&lo += 0x10000;
            }
            d = hi - lo;
            d *= lbl_8017AB7C[idx];
            r = d * d * (d * c.b + c.a);
            return 0.6931472f * (f32)e + lbl_8017A6B0[idx] + (d + r);
        }
        return 0.6931472f * (f32)e + lbl_8017A6B0[idx];
    case 0x7F800000:
        if (*(s32 *)&x & 0x7FFFFF) return x;
        if (*(s32 *)&x & 0x80000000) return lbl_802017A0;
        return lbl_802017A4;
    case 0:
        return -lbl_802017A4;
    }
}
