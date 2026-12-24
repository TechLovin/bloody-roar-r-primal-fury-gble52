/* 0x801522FC-0x80152BD8. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

extern f32 lbl_80201CB8;
extern f32 lbl_80201CBC;
extern f32 lbl_80201CC0;
extern f32 lbl_80201CC4;
extern f32 lbl_80201CC8;
extern f32 lbl_80201CCC;
extern f32 lbl_80201CD0;
f32 fn_8014E7E8(f32 d);
typedef struct SplineVec {
    f32 x;
    f32 y;
    f32 z;
} SplineVec;
typedef struct SplineData {
    u8 type;
    u8 pad1;
    s16 count;
    f32 tension;
    SplineVec *cv;
    f32 scale;
    f32 *knots;
    f32 (*coef)[5];
} SplineData;
extern f32 splGetHelmite(f32, f32, f32, f32, f32, f32);
f32 fn_8014E7E8(f32 d);
f32 splGetHelmite(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    extern f32 lbl_80201CB8;
    extern f32 lbl_80201CBC;
    extern f32 lbl_80201CC0;
    f32 a = farg0 * farg0;
    f32 b = farg1 * farg1;
    f32 c = b * farg0;
    f32 d = a * (b * farg1);
    f32 f = d - c;
    f32 g = lbl_80201CB8 * d * farg0;
    f32 e = lbl_80201CBC * b * a;
    return (farg5 * f) + ((farg4 * (farg1 + (f - c))) + ((farg2 * (lbl_80201CC0 + (g - e))) + (farg3 * (-g + e))));
}

static inline void splGetLinearPoint(SplineVec *out, SplineVec *cv, f32 u) {
    out->x = u * (cv[1].x - cv[0].x) + cv[0].x;
    out->y = u * (cv[1].y - cv[0].y) + cv[0].y;
    out->z = u * (cv[1].z - cv[0].z) + cv[0].z;
}

static inline void splGetBezierPoint(SplineVec *out, SplineVec *cv, f32 u) {
    f32 v = 1.0f - u;
    f32 u2 = u * u;
    f32 v2 = v * v;
    f32 c0 = v2 * v;
    f32 c1 = 3.0f * u * v2;
    f32 c2 = 3.0f * u2 * v;
    f32 c3 = u2 * u;

    out->x = c3 * cv[3].x + (c2 * cv[2].x + (c0 * cv[0].x + c1 * cv[1].x));
    out->y = c3 * cv[3].y + (c2 * cv[2].y + (c0 * cv[0].y + c1 * cv[1].y));
    out->z = c3 * cv[3].z + (c2 * cv[2].z + (c0 * cv[0].z + c1 * cv[1].z));
}

static inline void splGetBSplinePoint(SplineVec *out, SplineVec *cv, f32 u) {
    f32 v = 1.0f - u;
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 c0 = v * (v * ((1.0f / 6.0f) * v));
    f32 c1 = (1.0f / 6.0f) * (4.0f + (3.0f * u3 - 6.0f * u2));
    f32 c2 = (1.0f / 6.0f) * (3.0f * (u + (-u3 + u2)) + 1.0f);
    f32 c3 = (1.0f / 6.0f) * u3;

    out->x = c3 * cv[3].x + (c2 * cv[2].x + (c0 * cv[0].x + c1 * cv[1].x));
    out->y = c3 * cv[3].y + (c2 * cv[2].y + (c0 * cv[0].y + c1 * cv[1].y));
    out->z = c3 * cv[3].z + (c2 * cv[2].z + (c0 * cv[0].z + c1 * cv[1].z));
}

static inline void splGetCardinalPoint(SplineVec *out, SplineVec *cv, f32 u, f32 s) {
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 c0 = s * ((2.0f * u2 + -u3) - u);
    f32 c1 = 1.0f + ((2.0f - s) * u3 + (s - 3.0f) * u2);
    f32 c2 = s * u + ((s - 2.0f) * u3 + -(2.0f * s - 3.0f) * u2);
    f32 c3 = s * (u3 - u2);

    out->x = c3 * cv[3].x + (c2 * cv[2].x + (c0 * cv[0].x + c1 * cv[1].x));
    out->y = c3 * cv[3].y + (c2 * cv[2].y + (c0 * cv[0].y + c1 * cv[1].y));
    out->z = c3 * cv[3].z + (c2 * cv[2].z + (c0 * cv[0].z + c1 * cv[1].z));
}

void splGetSplinePoint(f32 *out, u8 *arg1, f32 t) {
    if (!(t < lbl_80201CD0)) {
        if (t > lbl_80201CC0) {
        } else if (t < lbl_80201CC0) {
            u8 type = arg1[0];
            f32 x = t * (f32)(*(s16 *)(arg1 + 2) - 1);
            s16 i = (s16)x;
            f32 f = x - (f32)(s16)x;
            f32 *p;
            switch (type) {
            case 0:
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                out[0] = f * (p[3] - p[0]) + p[0];
                out[1] = f * (p[4] - p[1]) + p[1];
                out[2] = f * (p[5] - p[2]) + p[2];
                break;
            case 1: {
                f32 a = lbl_80201CC0 - f;
                f32 f2 = f * f;
                f32 a2 = a * a;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0x24);
                c1 = lbl_80201CBC * f * a2;
                c0 = a2 * a;
                c2 = lbl_80201CBC * f2 * a;
                c3 = f2 * f;
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            case 2: {
                f32 f2 = f * f;
                f32 a = lbl_80201CC0 - f;
                f32 f3 = f2 * f;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                c0 = a * (a * (lbl_80201CC4 * a));
                c1 = lbl_80201CC4 * (lbl_80201CC8 + (lbl_80201CBC * f3 - lbl_80201CCC * f2));
                c3 = lbl_80201CC4 * f3;
                c2 = lbl_80201CC4 * (lbl_80201CBC * (f + (-f3 + f2)) + lbl_80201CC0);
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            case 3: {
                f32 s = *(f32 *)(arg1 + 4);
                f32 f2 = f * f;
                f32 f3 = f2 * f;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                c1 = lbl_80201CC0 + ((lbl_80201CB8 - s) * f3 + (s - lbl_80201CBC) * f2);
                c0 = s * ((lbl_80201CB8 * f2 + -f3) - f);
                c2 = s * f + ((s - lbl_80201CB8) * f3 + -(lbl_80201CB8 * s - lbl_80201CBC) * f2);
                c3 = s * (f3 - f2);
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            }
        } else {
            u8 type = arg1[0];
            s16 n = *(s16 *)(arg1 + 2) - 1;
            f32 *p;
            switch (type) {
            case 0:
                p = (f32 *)(*(u8 **)(arg1 + 8) + n * 0xC);
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            case 1:
                p = (f32 *)(*(u8 **)(arg1 + 8) + n * 0x24);
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            case 2: {
                f32 c2;
                p = (f32 *)(*(u8 **)(arg1 + 8) + (n * 0xC - 0xC));
                c2 = lbl_80201CC4 * (lbl_80201CBC * (lbl_80201CC0 + (-lbl_80201CC0 + lbl_80201CC0)) + lbl_80201CC0);
                out[0] = p[9] * lbl_80201CC4 + (p[6] * c2 + (p[0] * lbl_80201CD0 + p[3] * lbl_80201CC4));
                out[1] = p[10] * lbl_80201CC4 + (p[7] * c2 + (p[1] * lbl_80201CD0 + p[4] * lbl_80201CC4));
                out[2] = p[11] * lbl_80201CC4 + (p[8] * c2 + (p[2] * lbl_80201CD0 + p[5] * lbl_80201CC4));
                break;
            }
            case 3:
                p = (f32 *)(*(u8 **)(arg1 + 8) + (n * 0xC + 0xC));
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            }
        }
    }
}

static inline f32 splineSpeed80152800(f32 *p, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 v = p[4] + ((p[3] * t) + ((p[2] * t2) + ((p[0] * (t3 * t)) + (p[1] * t3))));
    if (v < 0.0f && v > -0.001f) {
        v = 0.0f;
    }
    return fn_8014E7E8(v);
}

static inline f32 splineLength80152800(f32 *p, f32 a, f32 b) {
    f32 step;
    f32 sum;
    f32 u;
    f32 fa;
    f32 fb;
    s32 j;
    step = (b - a) * 0.125f;
    u = a + step;
    sum = 0.0f;
    for (j = 2; j <= 8; j++) {
        if ((j & 1) == 0) {
            sum += 4.0f * splineSpeed80152800(p, u);
        } else {
            sum += 2.0f * splineSpeed80152800(p, u);
        }
        u += step;
    }
    fa = splineSpeed80152800(p, a);
    fb = splineSpeed80152800(p, b);
    return (step * (sum + fa + fb)) / 3.0f;
}

f32 splArcLengthGetParameter(SplineData *s, f32 x) {
    s32 i = 0;
    f32 lo = 0.0f;
    f32 hi = 1.0f;
    f32 t;
    f32 *k;

    if (x <= lo) {
        return lo;
    }
    if (x >= hi) {
        return hi;
    }
    k = s->knots;
    while (k[1] < x) {
        k++;
        i++;
    }
    switch (s->type) {
    case 0:
        t = (x - s->knots[i]) / (s->knots[i + 1] - s->knots[i]);
        break;
    case 1:
    case 2:
    case 3: {
        f32 rem = s->scale * (x - s->knots[i]);
        f32 d;
        while (d = lo - hi, (d < 0.0f ? -d : d) >= 0.0001f) {
            f32 len;
            t = (lo + hi) * 0.5f;
            len = splineLength80152800(s->coef[i], lo, t);
            if (rem < 0.0001f + len) {
                hi = t;
            } else {
                lo = t;
                rem -= len;
            }
        }
        break;
    }
    }
    return (t + (f32)i) / ((f32)s->count - 1.0f);
}

void splArcLengthPoint(s32 arg0, s32 arg1) {
    void splGetSplinePoint(s32, s32);
    void splArcLengthGetParameter(s32);
    s32 pad[2];
    splArcLengthGetParameter(arg1);
    splGetSplinePoint(arg0, arg1);
}
