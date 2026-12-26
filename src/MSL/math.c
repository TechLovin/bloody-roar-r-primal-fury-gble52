/* MSL/math.c: 0x800F06AC-0x800F0F64. Metrowerks C library. */
#include "common.h"

#include "MSL/float_tables.h"

extern f32 __float_nan[];
extern f32 __float_huge[];

f64 powSqrt(f64 x) {
    f64 g;
    f64 zero = 0.0;
    if (x > zero) {
        g = __frsqrte(x);
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
        g = 0.5 * g * (3.0 - x * (g * g));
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

static inline int p_class(float x) {
    union { float f; int s; } u;
    u.f = x;
    switch (u.s & 0x7F800000) {
    case 0x7F800000: return (u.s & 0x7FFFFF) ? 1 : 2;
    case 0: return (u.s & 0x7FFFFF) ? 5 : 3;
    default: return 4;
    }
}

static inline float log2_inline(float x, const struct PowTables *tbl) {
    float b;
    static const float k[2] = { 0.41015625f, 0.03253879f }; /* log2(e) - 1 in two parts */
    float t[2] = { -0.7213516f, 0.4808933f };
    float r;
    float c;
    int e, i, m;
    float d;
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
        d *= recipTable[i];
        r = d * d * (d * t[1] + t[0]);
        return 1.375f + (float)e + (tbl->log2[i] + (d + (k[0] * d + (k[1] * d + r))));
    }
    return 1.375f + (float)e + tbl->log2[i];
}

static const union { u32 u; f32 f; } inf = { 0x7F800000 }, nan = { 0x7FFFFFFF };

static inline float exp2_inline(float x, const struct PowTables *tbl) {
    float scale;
    float f, r;
    *(int *)&scale = (int)x;
    f = x - (float)*(int *)&scale;
    if (*(int *)&scale > 0x80) return inf.f;
    if (*(int *)&scale < -0x7F) return 0.0f;
    *(int *)&scale += 0x7F;
    *(int *)&scale <<= 23;
    r = f * (f * (f * (f * (f * (f * (f * (f * (f * tbl->exp2[8] + tbl->exp2[7]) + tbl->exp2[6]) + tbl->exp2[5]) + tbl->exp2[4]) + tbl->exp2[3]) + tbl->exp2[2]) + tbl->exp2[1]) + tbl->exp2[0]);
    return scale * (0.75f + (0.25f + r));
}

float powf(float x, float y) {
    const struct PowTables *tbl = &powTables;
    if (x > 0.0f) {
        return exp2_inline(y * log2_inline(x, tbl), tbl);
    }
    if (x < 0.0f) {
        int n = (int)y;
        if (y - (float)(int)y) return nan.f;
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
        return nan.f;
    case 4:
    case 5:
        if (y < 0.0f) {
            if (-0.0f == x) return -inf.f;
            return inf.f;
        }
    }
    return 0.0f;
}

f32 expf(f32 x) {
    union { s32 i; f32 f; } u;
    const struct PowTables *c = &powTables;
    s32 i, k;
    f32 t, r;
    if (x > 88.72284f) {
        return inf.f;
    } else if (x < -87.33655f) {
        return 0.0f;
    } else {
        i = (s32)x;
        k = i + 0x58;
        u.i = (k + 0x27) << 23;
        t = x - (f32)i;
        r = t * (t * (t * (t * (t * (t * (t * (t * c->exp[7] + c->exp[6]) + c->exp[5]) + c->exp[4]) + c->exp[3]) + c->exp[2]) + c->exp[1]) + c->exp[0]);
        return expTable[k] * (u.f * (0.9921875f + (0.0078125009f + r)));
    }
}

