/* 0x80152BD8-0x80153CE0. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "dolphin/mtx.h"
#include "math.h"

Mtx hsdIdentityMtx = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
};

static HSD_ObjAllocData vecAllocData;
static HSD_ObjAllocData mtxAllocData;

static inline f32 sqrt_80143A90(f32 d) {
    volatile f32 y;
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

static inline f32 atan2_801531F0(f32 y, f32 x) {
    if (0.0f == x) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return atan2(y, x);
}

static inline f32 asin_801531F0(f32 x) {
    if (x >= 1.0f) {
        return 1.5707964f;
    }
    if (x <= -1.0f) {
        return -1.5707964f;
    }
    return asinf(x);
}

void HSD_MtxInverseConcat(Mtx m, Mtx b, Mtx o) {
    Mtx tmp;
    f32 det;
    f32 m00, m01, m02, m03;
    f32 m10, m11, m12, m13;
    f32 m20, m21, m22, m23;

    det = m[2][2] * (m[0][0] * m[1][1]) + m[2][0] * (m[0][1] * m[1][2]) + m[2][1] * (m[0][2] * m[1][0])
        - m[0][2] * (m[2][0] * m[1][1]) - m[2][2] * (m[1][0] * m[0][1]) - m[1][2] * (m[0][0] * m[2][1]);
    if (0.0f != det) {
        det = 1.0f / det;
        m00 = det * (m[1][1] * m[2][2] - m[2][1] * m[1][2]);
        m01 = det * -(m[0][1] * m[2][2] - m[2][1] * m[0][2]);
        m02 = det * (m[0][1] * m[1][2] - m[1][1] * m[0][2]);
        m10 = det * -(m[1][0] * m[2][2] - m[2][0] * m[1][2]);
        m11 = det * (m[0][0] * m[2][2] - m[2][0] * m[0][2]);
        m12 = det * -(m[0][0] * m[1][2] - m[1][0] * m[0][2]);
        m20 = det * (m[1][0] * m[2][1] - m[2][0] * m[1][1]);
        m21 = det * -(m[0][0] * m[2][1] - m[2][0] * m[0][1]);
        m22 = det * (m[0][0] * m[1][1] - m[1][0] * m[0][1]);
        m03 = -m00 * m[0][3] - m01 * m[1][3] - m02 * m[2][3];
        m13 = -m10 * m[0][3] - m11 * m[1][3] - m12 * m[2][3];
        m23 = -m20 * m[0][3] - m21 * m[1][3] - m22 * m[2][3];
        if (m == o || b == o) {
            tmp[0][0] = m00 * b[0][0] + m01 * b[1][0] + m02 * b[2][0];
            tmp[0][1] = m00 * b[0][1] + m01 * b[1][1] + m02 * b[2][1];
            tmp[0][2] = m00 * b[0][2] + m01 * b[1][2] + m02 * b[2][2];
            tmp[0][3] = m03 + (m00 * b[0][3] + m01 * b[1][3] + m02 * b[2][3]);
            tmp[1][0] = m10 * b[0][0] + m11 * b[1][0] + m12 * b[2][0];
            tmp[1][1] = m10 * b[0][1] + m11 * b[1][1] + m12 * b[2][1];
            tmp[1][2] = m10 * b[0][2] + m11 * b[1][2] + m12 * b[2][2];
            tmp[1][3] = m13 + (m10 * b[0][3] + m11 * b[1][3] + m12 * b[2][3]);
            tmp[2][0] = m20 * b[0][0] + m21 * b[1][0] + m22 * b[2][0];
            tmp[2][1] = m20 * b[0][1] + m21 * b[1][1] + m22 * b[2][1];
            tmp[2][2] = m20 * b[0][2] + m21 * b[1][2] + m22 * b[2][2];
            tmp[2][3] = m23 + (m20 * b[0][3] + m21 * b[1][3] + m22 * b[2][3]);
            PSMTXCopy(tmp, o);
        } else {
            o[0][0] = m00 * b[0][0] + m01 * b[1][0] + m02 * b[2][0];
            o[0][1] = m00 * b[0][1] + m01 * b[1][1] + m02 * b[2][1];
            o[0][2] = m00 * b[0][2] + m01 * b[1][2] + m02 * b[2][2];
            o[0][3] = m03 + (m00 * b[0][3] + m01 * b[1][3] + m02 * b[2][3]);
            o[1][0] = m10 * b[0][0] + m11 * b[1][0] + m12 * b[2][0];
            o[1][1] = m10 * b[0][1] + m11 * b[1][1] + m12 * b[2][1];
            o[1][2] = m10 * b[0][2] + m11 * b[1][2] + m12 * b[2][2];
            o[1][3] = m13 + (m10 * b[0][3] + m11 * b[1][3] + m12 * b[2][3]);
            o[2][0] = m20 * b[0][0] + m21 * b[1][0] + m22 * b[2][0];
            o[2][1] = m20 * b[0][1] + m21 * b[1][1] + m22 * b[2][1];
            o[2][2] = m20 * b[0][2] + m21 * b[1][2] + m22 * b[2][2];
            o[2][3] = m23 + (m20 * b[0][3] + m21 * b[1][3] + m22 * b[2][3]);
        }
    }
}

void HSD_MtxInverseTranspose(Mtx m, Mtx o) {
    Mtx tmp;
    f32 det;
    f32 inv;

    det = m[2][2] * (m[0][0] * m[1][1]) + m[2][0] * (m[0][1] * m[1][2]) + m[2][1] * (m[0][2] * m[1][0])
        - m[0][2] * (m[2][0] * m[1][1]) - m[2][2] * (m[1][0] * m[0][1]) - m[1][2] * (m[0][0] * m[2][1]);
    if (0.0f != det) {
        if (m == o) {
            PSMTXCopy(m, tmp);
            m = tmp;
        }
        inv = 1.0f / det;
        o[0][0] = inv * (m[1][1] * m[2][2] - m[2][1] * m[1][2]);
        o[1][0] = inv * -(m[0][1] * m[2][2] - m[2][1] * m[0][2]);
        o[2][0] = inv * (m[0][1] * m[1][2] - m[1][1] * m[0][2]);
        o[0][1] = inv * -(m[1][0] * m[2][2] - m[2][0] * m[1][2]);
        o[1][1] = inv * (m[0][0] * m[2][2] - m[2][0] * m[0][2]);
        o[2][1] = inv * -(m[0][0] * m[1][2] - m[1][0] * m[0][2]);
        o[0][2] = inv * (m[1][0] * m[2][1] - m[2][0] * m[1][1]);
        o[1][2] = inv * -(m[0][0] * m[2][1] - m[2][0] * m[0][1]);
        o[2][2] = inv * (m[0][0] * m[1][1] - m[1][0] * m[0][1]);
        o[2][3] = o[1][3] = o[0][3] = 0.0f;
    }
}

void HSD_MtxGetRotation(Mtx m, Vec *out) {
    f32 lx, ly, lz;
    lx = sqrt_80143A90(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
    if (!(lx < 1.17549435e-38f)) {
        ly = sqrt_80143A90(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
        if (!(ly < 1.17549435e-38f)) {
            lz = sqrt_80143A90(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]);
            if (!(lz < 1.17549435e-38f)) {
                out->y = asin_801531F0(-m[2][0] / lx);
                if (cos(out->y) >= 1.17549435e-38f) {
                    out->x = atan2_801531F0(m[2][1] / ly, m[2][2] / lz);
                    out->z = atan2_801531F0(m[1][0], m[0][0]);
                } else {
                    out->x = atan2_801531F0(m[0][1], m[1][1]);
                    out->z = 0.0f;
                }
                return;
            }
        }
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

void HSD_MtxGetTranslate(Mtx m, Vec *out) {
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

void HSD_MtxGetScale(Mtx m, Vec *out) {
    Vec e;
    Vec a;
    Vec b;
    Vec c;
    Vec d;

    a.x = m[0][0];
    a.y = m[1][0];
    a.z = m[2][0];
    out->x = PSVECMag(&a);
    PSVECNormalize(&a, &a);
    b.x = m[0][1];
    b.y = m[1][1];
    b.z = m[2][1];
    PSVECScale(&a, &d, PSVECDotProduct(&a, &b));
    PSVECSubtract(&b, &d, &b);
    out->y = PSVECMag(&b);
    PSVECNormalize(&b, &b);
    c.x = m[0][2];
    c.y = m[1][2];
    c.z = m[2][2];
    PSVECScale(&b, &d, PSVECDotProduct(&b, &c));
    PSVECSubtract(&c, &d, &c);
    PSVECScale(&a, &d, PSVECDotProduct(&a, &c));
    PSVECSubtract(&c, &d, &c);
    out->z = PSVECMag(&c);
    PSVECNormalize(&c, &c);
    PSVECCrossProduct(&b, &c, &d);
    if (PSVECDotProduct(&a, &d) < 0.0) {
        out->x *= -1.0;
        out->y *= -1.0;
        out->z *= -1.0;
    }
}

void HSD_MkRotationMtx(Mtx dst, Vec *ang) {
    f32 sx = sin(ang->x);
    f32 cx = cos(ang->x);
    f32 sy = sin(ang->y);
    f32 cy = cos(ang->y);
    f32 sz = sin(ang->z);
    f32 cz = cos(ang->z);

    dst[0][0] = cy * cz;
    dst[1][0] = cy * sz;
    dst[2][0] = -sy;
    dst[0][1] = cz * (sx * sy) - cx * sz;
    dst[1][1] = sz * (sx * sy) + cx * cz;
    dst[2][1] = sx * cy;
    dst[0][2] = cz * (cx * sy) + sx * sz;
    dst[1][2] = sz * (cx * sy) - sx * cz;
    dst[2][2] = cx * cy;
    dst[2][3] = dst[1][3] = dst[0][3] = 0.0f;
}

void HSD_MtxSRT(Mtx m, Vec *s, Vec *rot, Vec *t, Vec *k) {
    f32 bx, by, bz, ax, ay, az, sx, sy, sz;
    f32 c0, s0, c1, s1, c2, s2;

    c0 = sin(rot->x);
    s0 = cos(rot->x);
    c1 = sin(rot->y);
    s1 = cos(rot->y);
    c2 = sin(rot->z);
    s2 = cos(rot->z);
    bx = ax = sx = s->x;
    by = ay = sy = s->y;
    bz = az = sz = s->z;
    if (k != NULL) {
        f32 ix = 1.0 / k->x;
        f32 iy = 1.0 / k->y;
        f32 iz = 1.0 / k->z;
        by *= k->y * ix;
        bz *= k->z * ix;
        ax *= k->x * iy;
        az *= k->z * iy;
        sx *= k->x * iz;
        sy *= k->y * iz;
    }
    m[0][0] = s2 * (bx * s1);
    m[1][0] = c2 * (ax * s1);
    m[2][0] = -sx * c1;
    m[0][1] = by * ((s2 * (c0 * c1)) - (s0 * c2));
    m[1][1] = ay * ((c2 * (c0 * c1)) + (s0 * s2));
    m[2][1] = s1 * (sy * c0);
    m[0][2] = bz * ((s2 * (s0 * c1)) + (c0 * c2));
    m[1][2] = az * ((c2 * (s0 * c1)) - (c0 * s2));
    m[2][2] = s1 * (sz * s0);
    m[0][3] = t->x;
    m[1][3] = t->y;
    m[2][3] = t->z;
}

void HSD_MtxSRTQuat(Mtx dst, Vec *scale, Quaternion *quat, Vec *trans, Vec *div) {
    Mtx m;
    PSMTXScale(dst, scale->x, scale->y, scale->z);
    if (div != NULL) {
        PSMTXScale(m, div->x, div->y, div->z);
        PSMTXConcat(m, dst, dst);
    }
    PSMTXQuat(m, quat);
    PSMTXConcat(m, dst, dst);
    if (div != NULL) {
        PSMTXScale(m, 1.0 / div->x, 1.0 / div->y, 1.0 / div->z);
        PSMTXConcat(m, dst, dst);
    }
    PSMTXTrans(m, trans->x, trans->y, trans->z);
    PSMTXConcat(m, dst, dst);
}

void HSD_MtxScaledAdd(Mtx a, Mtx b, Mtx c, f32 t) {
    f32 *src = a[0];
    f32 *add = b[0];
    f32 *dst = c[0];

    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
    *dst++ = t * *src++ + *add++;
}

Vec *HSD_VecAlloc(void) {
    void *p = HSD_ObjAlloc(&vecAllocData);
    if (p == NULL) {
        __assert("mtx.c", 0x325, "vec");
    }
    return p;
}

void HSD_VecFree(Vec *vec) {
    if (vec != NULL) {
        HSD_ObjFree(&vecAllocData, vec);
    }
}

MtxPtr HSD_MtxAlloc(void) {
    void *p = HSD_ObjAlloc(&mtxAllocData);
    if (p == NULL) {
        __assert("mtx.c", 0x344, "mtx");
    }
    return p;
}

void HSD_MtxFree(MtxPtr mtx) {
    if (mtx != NULL) {
        HSD_ObjFree(&mtxAllocData, mtx);
    }
}

HSD_ObjAllocData *HSD_VecGetAllocData(void) {
    return &vecAllocData;
}

void HSD_VecInitAllocData(void) {
    HSD_ObjAllocInit(&vecAllocData, sizeof(Vec), 4);
}

HSD_ObjAllocData *HSD_MtxGetAllocData(void) {
    return &mtxAllocData;
}

void HSD_MtxInitAllocData(void) {
    HSD_ObjAllocInit(&mtxAllocData, sizeof(Mtx), 4);
}
