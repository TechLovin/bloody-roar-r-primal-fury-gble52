/* 0x80152BD8-0x80153CE0. File name from an assert. */
#include "common.h"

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

extern f32 atan2(f32, f32);

static inline f32 atan2_801531F0(f32 y, f32 x) {
    if (0.0f == x) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return atan2(y, x);
}

extern f32 asinf(f32);

static inline f32 asin_801531F0(f32 x) {
    if (x >= 1.0f) {
        return 1.5707964f;
    }
    if (x <= -1.0f) {
        return -1.5707964f;
    }
    return asinf(x);
}

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSVECScale(void *, void *, f32);
extern f32 PSVECDotProduct(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
void __assert(void *, int, void *);
void HSD_ObjAllocInit(void *, int, int);

M2C_UNK PSMTXCopy(s32, s32);
void *HSD_MtxAlloc(void);
void HSD_ObjFree(void *, s32);
extern void HSD_MtxInverseTranspose(s32, void *);
void HSD_VecFree(s32);
void HSD_MtxFree(s32);
extern void PSMTXConcat(void *, void *, void *);
void HSD_MtxInverseConcat(f32 *m, f32 *b, f32 *o) {
    extern f32 lbl_80201CF0;
    extern f32 lbl_80201CF4;
    extern void PSMTXCopy(void *, void *);
    f32 tmp[12];
    f32 det;
    f32 m00, m01, m02, m03;
    f32 m10, m11, m12, m13;
    f32 m20, m21, m22, m23;

    det = m[10] * (m[0] * m[5]) + m[8] * (m[1] * m[6]) + m[9] * (m[2] * m[4])
        - m[2] * (m[8] * m[5]) - m[10] * (m[4] * m[1]) - m[6] * (m[0] * m[9]);
    if (lbl_80201CF0 != det) {
        det = lbl_80201CF4 / det;
        m00 = det * (m[5] * m[10] - m[9] * m[6]);
        m01 = det * -(m[1] * m[10] - m[9] * m[2]);
        m02 = det * (m[1] * m[6] - m[5] * m[2]);
        m10 = det * -(m[4] * m[10] - m[8] * m[6]);
        m11 = det * (m[0] * m[10] - m[8] * m[2]);
        m12 = det * -(m[0] * m[6] - m[4] * m[2]);
        m20 = det * (m[4] * m[9] - m[8] * m[5]);
        m21 = det * -(m[0] * m[9] - m[8] * m[1]);
        m22 = det * (m[0] * m[5] - m[4] * m[1]);
        m03 = -m00 * m[3] - m01 * m[7] - m02 * m[11];
        m13 = -m10 * m[3] - m11 * m[7] - m12 * m[11];
        m23 = -m20 * m[3] - m21 * m[7] - m22 * m[11];
        if (m == o || b == o) {
            tmp[0] = m00 * b[0] + m01 * b[4] + m02 * b[8];
            tmp[1] = m00 * b[1] + m01 * b[5] + m02 * b[9];
            tmp[2] = m00 * b[2] + m01 * b[6] + m02 * b[10];
            tmp[3] = m03 + (m00 * b[3] + m01 * b[7] + m02 * b[11]);
            tmp[4] = m10 * b[0] + m11 * b[4] + m12 * b[8];
            tmp[5] = m10 * b[1] + m11 * b[5] + m12 * b[9];
            tmp[6] = m10 * b[2] + m11 * b[6] + m12 * b[10];
            tmp[7] = m13 + (m10 * b[3] + m11 * b[7] + m12 * b[11]);
            tmp[8] = m20 * b[0] + m21 * b[4] + m22 * b[8];
            tmp[9] = m20 * b[1] + m21 * b[5] + m22 * b[9];
            tmp[10] = m20 * b[2] + m21 * b[6] + m22 * b[10];
            tmp[11] = m23 + (m20 * b[3] + m21 * b[7] + m22 * b[11]);
            PSMTXCopy(tmp, o);
        } else {
            o[0] = m00 * b[0] + m01 * b[4] + m02 * b[8];
            o[1] = m00 * b[1] + m01 * b[5] + m02 * b[9];
            o[2] = m00 * b[2] + m01 * b[6] + m02 * b[10];
            o[3] = m03 + (m00 * b[3] + m01 * b[7] + m02 * b[11]);
            o[4] = m10 * b[0] + m11 * b[4] + m12 * b[8];
            o[5] = m10 * b[1] + m11 * b[5] + m12 * b[9];
            o[6] = m10 * b[2] + m11 * b[6] + m12 * b[10];
            o[7] = m13 + (m10 * b[3] + m11 * b[7] + m12 * b[11]);
            o[8] = m20 * b[0] + m21 * b[4] + m22 * b[8];
            o[9] = m20 * b[1] + m21 * b[5] + m22 * b[9];
            o[10] = m20 * b[2] + m21 * b[6] + m22 * b[10];
            o[11] = m23 + (m20 * b[3] + m21 * b[7] + m22 * b[11]);
        }
    }
}

void HSD_MtxInverseTranspose(s32 arg0, void *arg1) {
    extern f32 lbl_80201CF0;
    extern f32 lbl_80201CF4;
    f32 sp10[12];
    f32 *m = (f32 *)arg0;
    f32 *o = (f32 *)arg1;
    f32 det;
    f32 inv;

    det = m[10] * (m[0] * m[5]) + m[8] * (m[1] * m[6]) + m[9] * (m[2] * m[4])
        - m[2] * (m[8] * m[5]) - m[10] * (m[4] * m[1]) - m[6] * (m[0] * m[9]);
    if (lbl_80201CF0 != det) {
        if (m == o) {
            PSMTXCopy(arg0, (s32)sp10);
            m = sp10;
        }
        inv = lbl_80201CF4 / det;
        o[0] = inv * (m[5] * m[10] - m[9] * m[6]);
        o[4] = inv * -(m[1] * m[10] - m[9] * m[2]);
        o[8] = inv * (m[1] * m[6] - m[5] * m[2]);
        o[1] = inv * -(m[4] * m[10] - m[8] * m[6]);
        o[5] = inv * (m[0] * m[10] - m[8] * m[2]);
        o[9] = inv * -(m[0] * m[6] - m[4] * m[2]);
        o[2] = inv * (m[4] * m[9] - m[8] * m[5]);
        o[6] = inv * -(m[0] * m[9] - m[8] * m[1]);
        o[10] = inv * (m[0] * m[5] - m[4] * m[1]);
        o[11] = o[7] = o[3] = lbl_80201CF0;
    }
}

void HSD_MtxGetRotation(f32 *m, f32 *out) {
    f32 cos(f32);
    f32 lx, ly, lz;
    lx = sqrt_80143A90(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);
    if (!(lx < 1.17549435e-38f)) {
        ly = sqrt_80143A90(m[1] * m[1] + m[5] * m[5] + m[9] * m[9]);
        if (!(ly < 1.17549435e-38f)) {
            lz = sqrt_80143A90(m[2] * m[2] + m[6] * m[6] + m[10] * m[10]);
            if (!(lz < 1.17549435e-38f)) {
                out[1] = asin_801531F0(-m[8] / lx);
                if (cos(out[1]) >= 1.17549435e-38f) {
                    out[0] = atan2_801531F0(m[9] / ly, m[10] / lz);
                    out[2] = atan2_801531F0(m[4], m[0]);
                } else {
                    out[0] = atan2_801531F0(m[1], m[5]);
                    out[2] = 0.0f;
                }
                return;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
}

void HSD_MtxGetTranslate(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

void HSD_MtxGetScale(f32 *arg0, f32 *arg1) {
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECScale(void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern f32 PSVECMag(void *);
    extern f32 PSVECDotProduct(void *, void *);
    extern void PSVECCrossProduct(void *, void *, void *);
    extern f64 lbl_80201D18;
    extern f64 lbl_80201D20;
    f32 e[3];
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 d[3];

    a[0] = arg0[0];
    a[1] = arg0[4];
    a[2] = arg0[8];
    arg1[0] = PSVECMag(a);
    PSVECNormalize(a, a);
    b[0] = arg0[1];
    b[1] = arg0[5];
    b[2] = arg0[9];
    PSVECDotProduct(a, b);
    PSVECScale(a, d);
    PSVECSubtract(b, d, b);
    arg1[1] = PSVECMag(b);
    PSVECNormalize(b, b);
    c[0] = arg0[2];
    c[1] = arg0[6];
    c[2] = arg0[10];
    PSVECDotProduct(b, c);
    PSVECScale(b, d);
    PSVECSubtract(c, d, c);
    PSVECDotProduct(a, c);
    PSVECScale(a, d);
    PSVECSubtract(c, d, c);
    arg1[2] = PSVECMag(c);
    PSVECNormalize(c, c);
    PSVECCrossProduct(b, c, d);
    if (PSVECDotProduct(a, d) < lbl_80201D18) {
        f64 s = lbl_80201D20;
        arg1[0] = arg1[0] * s;
        arg1[1] = arg1[1] * s;
        arg1[2] = arg1[2] * s;
    }
}

f32 cos(f32);
f32 sin(f32);
extern f32 lbl_80201CF0;
void HSD_MkRotationMtx(f32 *dst, f32 *ang) {
    f32 sx = sin(ang[0]);
    f32 cx = cos(ang[0]);
    f32 sy = sin(ang[1]);
    f32 cy = cos(ang[1]);
    f32 sz = sin(ang[2]);
    f32 cz = cos(ang[2]);
    f32 t = sx * sy;
    f32 u = cx * sy;
    f32 zero;
    dst[0] = cy * cz;
    dst[4] = cy * sz;
    dst[8] = -sy;
    dst[1] = cz * t - cx * sz;
    dst[5] = sz * t + cx * cz;
    dst[9] = sx * cy;
    dst[2] = cz * u + sx * sz;
    dst[6] = sz * u - sx * cz;
    dst[10] = cx * cy;
    zero = lbl_80201CF0;
    dst[3] = zero;
    dst[7] = zero;
    dst[11] = zero;
}

void HSD_MtxSRT(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    extern f32 cos(f32);
    extern f32 sin(f32);
    extern f64 lbl_80201D28;
    f32 *m = arg0;
    f32 *s = arg1;
    f32 *rot = arg2;
    f32 *t = arg3;
    f32 *k = arg4;
    f32 sx, sy, sz, ax, ay, az, bx, by, bz;
    f32 c0, s0, c1, s1, c2, s2;

    c0 = sin(rot[0]);
    s0 = cos(rot[0]);
    c1 = sin(rot[1]);
    s1 = cos(rot[1]);
    c2 = sin(rot[2]);
    s2 = cos(rot[2]);
    sx = s[0]; sy = s[1]; sz = s[2];
    ax = sx; ay = sy; az = sz;
    bx = ax; by = ay; bz = az;
    if (k != NULL) {
        f32 ix = lbl_80201D28 / k[0];
        f32 iy = lbl_80201D28 / k[1];
        f32 iz = lbl_80201D28 / k[2];
        by *= k[1] * ix;
        bz *= k[2] * ix;
        ax *= k[0] * iy;
        az *= k[2] * iy;
        sx *= k[0] * iz;
        sy *= k[1] * iz;
    }
    m[0] = s2 * (bx * s1);
    m[4] = c2 * (ax * s1);
    m[8] = -sx * c1;
    m[1] = by * ((s2 * (c0 * c1)) - (s0 * c2));
    m[5] = ay * ((c2 * (c0 * c1)) + (s0 * s2));
    m[9] = s1 * (sy * c0);
    m[2] = bz * ((s2 * (s0 * c1)) + (c0 * c2));
    m[6] = az * ((c2 * (s0 * c1)) - (c0 * s2));
    m[10] = s1 * (sz * s0);
    m[3] = t[0];
    m[7] = t[1];
    m[11] = t[2];
}

extern void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void PSMTXQuat(f32 m[3][4], void *q);
extern f64 lbl_80201D28;
void HSD_MtxSRTQuat(f32 *dst, f32 *scale, void *quat, f32 *trans, f32 *div) {
    f32 m[3][4];
    PSMTXScale((void *)dst, scale[0], scale[1], scale[2]);
    if (div != 0) {
        PSMTXScale(m, div[0], div[1], div[2]);
        PSMTXConcat(m, dst, dst);
    }
    PSMTXQuat(m, quat);
    PSMTXConcat(m, dst, dst);
    if (div != 0) {
        PSMTXScale(m, lbl_80201D28 / div[0], lbl_80201D28 / div[1], lbl_80201D28 / div[2]);
        PSMTXConcat(m, dst, dst);
    }
    PSMTXTrans(m, trans[0], trans[1], trans[2]);
    PSMTXConcat(m, dst, dst);
}

void HSD_MtxScaledAdd(f32 a[3][4], f32 b[3][4], f32 c[3][4], f32 t) {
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

void *HSD_VecAlloc(void) {
    void *HSD_ObjAlloc(void *);
    extern char lbl_801FB320[];
    extern M2C_UNK lbl_801FF230;
    extern M2C_UNK lbl_801FF238;
    void *p = HSD_ObjAlloc(lbl_801FB320);
    if (p == NULL) {
        __assert(&lbl_801FF230, 0x325, &lbl_801FF238);
    }
    return p;
}

void HSD_VecFree(s32 arg0) {
    void HSD_ObjFree(void *, s32);
    extern char lbl_801FB320[];
    if (arg0 != 0) {
        HSD_ObjFree(lbl_801FB320, arg0);
    }
}

void *HSD_MtxAlloc(void) {
    void *HSD_ObjAlloc(void *);
    extern char lbl_801FB34C[];
    extern M2C_UNK lbl_801FF230;
    extern M2C_UNK lbl_801FF23C;
    void *p = HSD_ObjAlloc(lbl_801FB34C);
    if (p == NULL) {
        __assert(&lbl_801FF230, 0x344, &lbl_801FF23C);
    }
    return p;
}

void HSD_MtxFree(s32 arg0) {
    void HSD_ObjFree(void *, s32);
    extern char lbl_801FB34C[];
    if (arg0 != 0) {
        HSD_ObjFree(lbl_801FB34C, arg0);
    }
}

void *HSD_VecGetAllocData(void) {
    extern char lbl_801FB320[];
    return lbl_801FB320;
}

void HSD_VecInitAllocData(void) {
    extern char lbl_801FB320[];
    HSD_ObjAllocInit(lbl_801FB320, 0xC, 4);
}

void *HSD_MtxGetAllocData(void) {
    extern char lbl_801FB34C[];
    return lbl_801FB34C;
}

void HSD_MtxInitAllocData(void) {
    extern char lbl_801FB34C[];
    void HSD_ObjAllocInit(void *, int, int);
    HSD_ObjAllocInit(lbl_801FB34C, 0x30, 4);
}
