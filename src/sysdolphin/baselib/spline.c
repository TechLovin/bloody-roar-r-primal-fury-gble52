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

static inline void splGetControlPoint(SplineVec *out, SplineVec *cv) {
    *out = *cv;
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

    out->x = cv[3].x * c3 + (cv[2].x * c2 + (cv[0].x * c0 + cv[1].x * c1));
    out->y = cv[3].y * c3 + (cv[2].y * c2 + (cv[0].y * c0 + cv[1].y * c1));
    out->z = cv[3].z * c3 + (cv[2].z * c2 + (cv[0].z * c0 + cv[1].z * c1));
}

static inline void splGetBSplinePoint(SplineVec *out, SplineVec *cv, f32 u) {
    f32 u2 = u * u;
    f32 v = 1.0f - u;
    f32 u3 = u2 * u;
    f32 c0 = v * (v * ((1.0f / 6.0f) * v));
    f32 c1 = (1.0f / 6.0f) * (4.0f + (3.0f * u3 - 6.0f * u2));
    f32 c2 = (1.0f / 6.0f) * (3.0f * (u + (-u3 + u2)) + 1.0f);
    f32 c3 = (1.0f / 6.0f) * u3;

    out->x = cv[3].x * c3 + (cv[2].x * c2 + (cv[0].x * c0 + cv[1].x * c1));
    out->y = cv[3].y * c3 + (cv[2].y * c2 + (cv[0].y * c0 + cv[1].y * c1));
    out->z = cv[3].z * c3 + (cv[2].z * c2 + (cv[0].z * c0 + cv[1].z * c1));
}

static inline void splGetCardinalPoint(SplineVec *out, SplineVec *cv, f32 u, f32 s) {
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 c0 = s * ((-u3 + 2.0f * u2) - u);
    f32 c1 = 1.0f + ((2.0f - s) * u3 + (s - 3.0f) * u2);
    f32 c2 = s * u + ((s - 2.0f) * u3 + -(2.0f * s - 3.0f) * u2);
    f32 c3 = s * (u3 - u2);

    out->x = cv[3].x * c3 + (cv[2].x * c2 + (cv[0].x * c0 + cv[1].x * c1));
    out->y = cv[3].y * c3 + (cv[2].y * c2 + (cv[0].y * c0 + cv[1].y * c1));
    out->z = cv[3].z * c3 + (cv[2].z * c2 + (cv[0].z * c0 + cv[1].z * c1));
}

void splGetSplinePoint(SplineVec *out, SplineData *spline, f32 t) {
    s16 n;
    f32 u;
    f32 x;
    SplineVec *cv;

    if (t < 0.0f || t > 1.0f) {
        return;
    }
    if (t < 1.0f) {
        x = t * (spline->count - 1);
        n = x;
        u = x - (s16)x;
        switch (spline->type) {
        case 0:
            cv = &spline->cv[n];
            splGetLinearPoint(out, cv, u);
            break;
        case 1:
            cv = &spline->cv[n * 3];
            splGetBezierPoint(out, cv, u);
            break;
        case 2:
            cv = &spline->cv[n];
            splGetBSplinePoint(out, cv, u);
            break;
        case 3:
            cv = &spline->cv[n];
            splGetCardinalPoint(out, cv, u, spline->tension);
            break;
        }
    } else {
        n = spline->count - 1;
        switch (spline->type) {
        case 0:
            cv = &spline->cv[n];
            *out = *cv;
            break;
        case 1:
            cv = &spline->cv[n * 3];
            *out = *cv;
            break;
        case 2:
            cv = &spline->cv[n] - 1;
            splGetBSplinePoint(out, cv, 1.0f);
            break;
        case 3:
            cv = &spline->cv[n] + 1;
            *out = *cv;
            break;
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
