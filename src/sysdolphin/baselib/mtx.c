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
extern void HSD_MtxInverseConcat(void *, void *, void *);
void HSD_MtxInverseConcat(void *A, void *B, void *C) {
    extern f32 lbl_80201CF0;
    extern f32 lbl_80201CF4;
    extern void PSMTXCopy(void *, void *);
    f32 *a = A, *b = B, *c = C;
    f32 sp[12];
    f32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f23, f26, f27, f28, f30, f31;
    f32 r0, r1, r2, r3, r4, r5, r6, r7, r8, t0, t1, t2;
    f7 = a[6];
    f30 = a[1];
    f3 = a[4];
    f8 = f30 * f7;
    f27 = a[8];
    f1 = a[5];
    f10 = f3 * f30;
    f6 = a[0];
    f2 = a[2];
    f11 = f6 * f1;
    f4 = a[10];
    f5 = a[9];
    f0 = f2 * f3;
    f9 = f27 * f1;
    f23 = f6 * f5;
    f26 = ((((f4 * f11 + f27 * f8) + f5 * f0) - f2 * f9) - f4 * f10) - f7 * f23;
    if (lbl_80201CF0 != f26) {
        f12 = a[7];
        f28 = lbl_80201CF4 / f26;
        f13 = a[3];
        f31 = a[11];
        r0 = f28 * ((f1 * f4) - (f5 * f7));
        r1 = f28 * -((f30 * f4) - (f5 * f2));
        r2 = f28 * -((f3 * f4) - (f27 * f7));
        r3 = f28 * ((f6 * f4) - (f27 * f2));
        r4 = f28 * ((f3 * f5) - f9);
        r5 = f28 * -(f23 - (f27 * f30));
        r6 = f28 * -((f1 * f2) - f8);
        r7 = f28 * -((f6 * f7) - f0);
        r8 = f28 * (f11 - f10);
        t0 = -((r6 * f31) - ((-r0 * f13) - (r1 * f12)));
        t1 = -((r7 * f31) - ((-r2 * f13) - (r3 * f12)));
        t2 = -((r8 * f31) - ((-r4 * f13) - (r5 * f12)));
        if (a == c || b == c) {
            sp[0] = (r6 * b[8]) + ((r0 * b[0]) + (r1 * b[4]));
            sp[1] = (r6 * b[9]) + ((r0 * b[1]) + (r1 * b[5]));
            sp[2] = (r6 * b[10]) + ((r0 * b[2]) + (r1 * b[6]));
            sp[3] = t0 + ((r6 * b[11]) + ((r0 * b[3]) + (r1 * b[7])));
            sp[4] = (r7 * b[8]) + ((r2 * b[0]) + (r3 * b[4]));
            sp[5] = (r7 * b[9]) + ((r2 * b[1]) + (r3 * b[5]));
            sp[6] = (r7 * b[10]) + ((r2 * b[2]) + (r3 * b[6]));
            sp[7] = t1 + ((r7 * b[11]) + ((r2 * b[3]) + (r3 * b[7])));
            sp[8] = (r8 * b[8]) + ((r4 * b[0]) + (r5 * b[4]));
            sp[9] = (r8 * b[9]) + ((r4 * b[1]) + (r5 * b[5]));
            sp[10] = (r8 * b[10]) + ((r4 * b[2]) + (r5 * b[6]));
            sp[11] = t2 + ((r8 * b[11]) + ((r4 * b[3]) + (r5 * b[7])));
            PSMTXCopy(sp, c);
            return;
        }
        c[0] = (r6 * b[8]) + ((r0 * b[0]) + (r1 * b[4]));
        c[1] = (r6 * b[9]) + ((r0 * b[1]) + (r1 * b[5]));
        c[2] = (r6 * b[10]) + ((r0 * b[2]) + (r1 * b[6]));
        c[3] = t0 + ((r6 * b[11]) + ((r0 * b[3]) + (r1 * b[7])));
        c[4] = (r7 * b[8]) + ((r2 * b[0]) + (r3 * b[4]));
        c[5] = (r7 * b[9]) + ((r2 * b[1]) + (r3 * b[5]));
        c[6] = (r7 * b[10]) + ((r2 * b[2]) + (r3 * b[6]));
        c[7] = t1 + ((r7 * b[11]) + ((r2 * b[3]) + (r3 * b[7])));
        c[8] = (r8 * b[8]) + ((r4 * b[0]) + (r5 * b[4]));
        c[9] = (r8 * b[9]) + ((r4 * b[1]) + (r5 * b[5]));
        c[10] = (r8 * b[10]) + ((r4 * b[2]) + (r5 * b[6]));
        c[11] = t2 + ((r8 * b[11]) + ((r4 * b[3]) + (r5 * b[7])));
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

void HSD_MtxScaledAdd(f32 *a, f32 *b, f32 *c, f32 t) {
    c[0] = t * a[0] + b[0];
    c[5] = t * a[5] + b[5];
    c[1] = t * a[1] + b[1];
    c[2] = t * a[2] + b[2];
    c[3] = t * a[3] + b[3];
    *(c + 4) = t * *(a + 4) + b[4];
    c[7] = t * a[7] + b[7];
    c[6] = t * a[6] + b[6];
    *(c + 9) = t * a[9] + b[9];
    c[8] = t * a[8] + b[8];
    c[10] = t * a[10] + b[10];
    *(c + 11) = t * a[11] + b[11];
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
