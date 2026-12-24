/* 0x80042844-0x80046AE8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_8020070C;
extern f64 lbl_80200728;
extern f64 lbl_80200730;
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();

#define CG(o) M2C_FIELD(lbl_801A8C74, f32 *, o)

#define CGI(o) M2C_FIELD(lbl_801A8C74, u32 *, o)

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct { f32 x, y, z; } Vec_E1D48;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;

static inline void fn_80045ED8_norm(Vec_E1D48 *v) {
    f32 l = PSVECMag(v);
    if (0.0f != l) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

static inline void fn_80045ED8_cross(Vec_E1D48 *a, Vec_E1D48 *b, Vec_E1D48 *o) {
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

extern void fn_80045DDC(s32, s32);

#define F43(o) (*(f32 *)(p + (o)))

#define W43(o) (*(s32 *)(p + (o)))

typedef struct { f32 x, y, z; } V3_455E8;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;
extern f32 PSVECMag(void *);
extern f32 PSVECDistance(f32 *, f32 *);
s32 fn_800083E8(s32 n);
typedef struct Fn4463C {
    u32 flags;
    char pad04[0x34];
    f32 f38;
    char pad3C[0xC];
    s32 i48;
} Fn4463C;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;
extern f32 lbl_80200710;
extern f32 lbl_80200714;
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern f32 *lbl_801FF46C;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
s32 fn_80006854(f32 x, f32 y);
void fn_80006BA0(void *arg0);
void fn_80006BC8(void *arg0);
extern f32 *lbl_801FF46C;
void fn_80006CBC(f32 *out, s32 x, s32 y, f32 scale);
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
s32 fn_800083E8(s32 arg0);
s32 fn_80008924(const char *fmt, ...);
void fn_800132CC(u8 *arg0);
void PSMTXIdentity(void *);
extern s16 lbl_801AA188[];
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
extern f32 PSVECMag(void *);
extern f32 fn_80047458(s32);
s32 fn_8003D9D4(s32 a0, s32 arg1);
s32 fn_8003DCE0(s32 unused);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern f32 PSVECDistance(f32 *, f32 *);
void fn_80042844(s32 *p) {
    f32 *f = (f32 *)p;
    f32 f0, f1, f2, f3;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = -1;
    p[8] = -1;
    p[9] = 0;
    p[10] = 4;
    p[11] = 4;
    p[0x10] = 0;
    p[0x11] = 0;
    p[0x12] = 0;
    p[0x13] = 0;
    f3 = lbl_80200708;
    f[0xC] = f3;
    f[0xD] = f3;
    f[0xE] = f3;
    f[0xF] = f3;
    p[0x14] = 0;
    f2 = lbl_8020070C;
    f[0x15] = f2;
    f[0x16] = f2;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x25] = 0x438E;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x24] = 0;
    f[0x35] = f2;
    f[0x36] = f2;
    f[0x37] = f2;
    f[0x29] = f2;
    f1 = lbl_80200710;
    f[0x2A] = f1;
    f0 = lbl_80200714;
    f[0x2B] = f0;
    f[0x2C] = f2;
    f[0x2D] = f1;
    f[0x2E] = f2;
    f[0x26] = f2;
    f[0x27] = f2;
    f[0x28] = f3;
}

void fn_80042910(void) {

}

void PSVECSubtract(s32, void *, void *);
void PSVECNormalize(void *, void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
s32 fn_8003DCE0(s32);
s32 fn_8003D9D4(s32, s32);
void fn_80042914(s32 arg0) {
    s32 fn_8003DCE0(s32);
    s32 fn_8003D9D4(s32, s32);
    s32 *p;
    s32 i;
    *(s32 *)(arg0 + 0x7C) = fn_8003DCE0(0);
    p = (s32 *)arg0;
    for (i = 0; i < *(s32 *)(arg0 + 0x7C); i++) {
        p[0x21] = fn_8003D9D4(0, i + 1);
        p++;
    }
}

void fn_80042988(s32 arg0, void *arg1) {
    extern f32 lbl_8020070C;
    extern f64 lbl_80200718;
    extern f64 lbl_80200720;
    extern f64 lbl_80200728;
    extern f64 lbl_80200730;
    void PSVECSubtract(s32, void *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 a[3];
    f32 b[3];
    char q[12];
    char m[48];
    f32 d;
    f64 fa;
    PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), a);
    PSVECNormalize(a, a);
    fa = __fabs(a[1]);
    if (lbl_80200718 - fa < lbl_80200720) {
        d = a[1] * a[1] + a[2] * a[2];
        if (d > lbl_8020070C) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[0] = d;
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        d = a[0] * a[0] + a[2] * a[2];
        if (d > lbl_8020070C) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
            s = (f32) ((f64) d * r);
            d = s;
        }
        b[1] = d;
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    {
        volatile f32 s2;
        PSMTXRotAxisRad(m, a, -*(s32 *)(arg0 + 0x40));
    }
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, arg1);
}

void fn_80042B80(s32 arg0, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f lbl_80178B38;
    extern f32 lbl_80200708, lbl_8020070C, lbl_80200740, lbl_80200744, lbl_80200748, lbl_8020074C;
    f32 acosf(void);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECScale(void *, void *, f32);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    void PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 sp48[12];
    V3f sp3C;
    V3f sp30;
    V3f sp24 = lbl_80178B38;
    V3f sp18;
    f32 sp14[1];
    f32 b, a, c;
    if (lbl_8020070C != farg0 || lbl_8020070C != farg1) {
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), &sp3C);
        PSVECNormalize(&sp3C, &sp3C);
        PSVECDotProduct(&sp3C, &sp24);
        a = acosf();
        a = lbl_80200740 * a;
        b = lbl_80200744 * farg1;
        if (lbl_80200748 < a + b) b = lbl_80200748 - a;
        if (lbl_80200708 > a + b) b = lbl_80200708 - a;
        PSVECCrossProduct(&sp24, &sp3C, &sp30);
        PSVECNormalize(&sp30, &sp30);
        PSMTXRotAxisRad(sp48, &sp30, lbl_8020074C * b);
        PSMTXMultVec(sp48, &sp3C, &sp3C);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), &sp18);
        c = PSVECMag(&sp18);
        b = c;
        PSMTXRotAxisRad(sp48, &sp24, lbl_8020074C * (lbl_80200744 * farg0));
        PSMTXMultVec(sp48, &sp3C, &sp3C);
        PSVECScale(&sp3C, &sp3C, b);
        PSVECSubtract(arg0 + 0xB0, &sp3C, (void *)(arg0 + 0xA4));
    }
}

static inline f32 sqrt_80042DA8(f32 d) {
    extern f32 lbl_8020070C;
    extern f64 lbl_80200728;
    extern f64 lbl_80200730;
    if (d > lbl_8020070C) {
        volatile f32 s;
        f64 r = __frsqrte(d);
        r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
        r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
        r = lbl_80200728 * r * -(((f64) d * (r * r)) - lbl_80200730);
        s = (f32) ((f64) d * r);
        d = s;
    }
    return d;
}

void fn_80042D08(s32 arg0, f32 farg0, f32 farg1) {
    extern f32 lbl_80200708;
    extern f32 lbl_8020070C;
    extern f32 lbl_80200750;
    void PSVECSubtract(s32, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    void PSVECScale(void *, void *, f32, f32);
    f32 sp24[3];
    f32 sp18[3];
    f32 pad;
    if (lbl_8020070C != farg1) {
        f32 len;
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp24);
        PSVECNormalize(sp24, sp24);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp18);
        len = PSVECMag(sp18);
        PSVECScale(sp24, sp24, len * (lbl_80200708 - (lbl_80200750 * farg1)), lbl_80200750);
        PSVECSubtract(arg0 + 0xB0, sp24, (void *)(arg0 + 0xA4));
    }
}

void fn_80042DA8(s32 arg0, f32 farg0, f32 farg1) {
    extern f32 lbl_8020070C;
    extern f64 lbl_80200718;
    extern f64 lbl_80200720;
    extern f32 lbl_8020074C;
    extern f32 lbl_80200758;
    extern f32 lbl_8020075C;
    extern f32 lbl_80200760;
    extern f32 lbl_80200764;
    void PSVECSubtract(s32, void *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    void PSVECScale(void *, void *, f32);
    void PSVECAdd(void *, void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    void fn_80042988(s32, void *);
    f32 PSVECMag(void *);
    f32 tanf(f32);
    f32 spAC[3];
    f32 spA0[3];
    f32 sp90[4];
    f32 sp84[3];
    char m[48];
    f32 sp48[3];
    f32 b[3];
    f32 a[3];
    f32 sp24[3];
    f32 c;
    f32 k;
    f32 d;
    if (lbl_8020070C != farg0 || lbl_8020070C != farg1) {
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp90);
        PSVECNormalize(sp90, sp90);
        fn_80042988(arg0, sp84);
        PSVECCrossProduct(sp84, sp90, spAC);
        PSVECNormalize(spAC, spAC);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), a);
        PSVECNormalize(a, a);
        if (lbl_80200718 - __fabs(a[1]) < lbl_80200720) {
            d = a[1] * a[1] + a[2] * a[2];
            b[0] = sqrt_80042DA8(d);
            b[1] = a[1] * (-a[0] / b[0]);
            b[2] = a[2] * (-a[0] / b[0]);
        } else {
            d = a[0] * a[0] + a[2] * a[2];
            b[1] = sqrt_80042DA8(d);
            b[0] = a[0] * (-a[1] / b[1]);
            b[2] = a[2] * (-a[1] / b[1]);
        }
        PSMTXRotAxisRad(m, a, -*(s32 *)(arg0 + 0x40));
        PSMTXMultVecSR(m, b, sp48);
        PSVECNormalize(sp48, spA0);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp24);
        c = PSVECMag(sp24);
        k = c * tanf(lbl_8020074C * (lbl_80200764 * (f32) (*(s32 *)(arg0 + 0x94) / 2)) * lbl_80200758);
        k = lbl_8020075C * (lbl_80200760 * k);
        PSVECScale(spAC, spAC, k * -farg0);
        PSVECScale(spA0, spA0, k * farg1);
        PSVECAdd((void *)(arg0 + 0xB0), spAC, (void *)(arg0 + 0xB0));
        PSVECAdd((void *)(arg0 + 0xB0), spA0, (void *)(arg0 + 0xB0));
        PSVECAdd((void *)(arg0 + 0xA4), spAC, (void *)(arg0 + 0xA4));
        PSVECAdd((void *)(arg0 + 0xA4), spA0, (void *)(arg0 + 0xA4));
    }
}

typedef struct CamVec { f32 x, y, z; } CamVec;
typedef struct Camera430E8 {
    u32 flags;
    u8 pad4[0x3C];
    s32 roll;
    u8 pad44[0x50];
    s32 fov;
    u8 pad98[0xC];
    CamVec eye;
    CamVec at;
} Camera430E8;
typedef struct CamPad {
    u8 pad0[0xC];
    f32 stickX; f32 stickY;
    f32 triggerL; f32 triggerR;
    u8 pad1C[8];
    u32 buttons;
    u8 pad28[0x18];
} CamPad;

#define CAM_PADS ((CamPad *)lbl_801A8C74)

static inline void camGetDir(Camera430E8 *cam, CamVec *dir) {
    PSVECSubtract((s32)&cam->at, &cam->eye, dir);
    PSVECNormalize(dir, dir);
}

static inline f32 camGetDistance(Camera430E8 *cam) {
    CamVec d;
    PSVECSubtract((s32)&cam->at, &cam->eye, &d);
    return PSVECMag(&d);
}

static inline void camGetRight(Camera430E8 *cam, CamVec *right) {
    void PSVECCrossProduct(void *, void *, void *);
    CamVec up;
    CamVec dir;
    camGetDir(cam, &dir);
    fn_80042988((s32)cam, &up);
    PSVECCrossProduct(&up, &dir, right);
    PSVECNormalize(right, right);
}

/* Field of view in degrees. */
static inline f32 camGetFov(Camera430E8 *cam) {
    return 0.0054931640625f * (f32)(cam->fov / 2);
}

/* Height of the view at the point looked at. */
static inline f32 camGetViewHeight(Camera430E8 *cam) {
    f32 tanf(f32);
    f32 dist = camGetDistance(cam);
    return 2.0f * (dist * tanf(0.017453292f * camGetFov(cam) * 0.5f));
}

/* Move the eye towards the point looked at. */
static inline void camDolly(Camera430E8 *cam, f32 amount) {
    CamVec dir;
    if (0.0f != amount) {
        camGetDir(cam, &dir);
        PSVECScale(&dir, &dir, camGetDistance(cam) * (1.0f - 0.1f * amount));
        PSVECSubtract((s32)&cam->at, &dir, &cam->eye);
    }
}

/* Move the eye and the point looked at sideways and up. */
static inline void camPan(Camera430E8 *cam, f32 x, f32 y) {
    void PSVECAdd(void *, void *, void *);
    CamVec right;
    CamVec up;
    f32 scale;
    if (0.0f != x || 0.0f != y) {
        camGetRight(cam, &right);
        fn_80042988((s32)cam, &up);
        scale = 0.03f * camGetViewHeight(cam);
        PSVECScale(&right, &right, scale * -x);
        PSVECScale(&up, &up, scale * y);
        PSVECAdd(&cam->at, &right, &cam->at);
        PSVECAdd(&cam->at, &up, &cam->at);
        PSVECAdd(&cam->eye, &right, &cam->eye);
        PSVECAdd(&cam->eye, &up, &cam->eye);
    }
}

#pragma push
#pragma opt_common_subs off
void fn_800430E8(s32 arg0) {
    extern u8 lbl_801A8C74[];
    extern f32 lbl_80200708, lbl_8020070C, lbl_8020074C, lbl_80200750, lbl_80200754, lbl_80200758, lbl_8020075C, lbl_80200760, lbl_80200764;
    extern f64 lbl_80200728;
    void fn_80042988(s32, void *);
    void fn_80042B80(s32, f32, f32);
    f32 tanf(f32);
    void PSVECAdd(void *, void *, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECScale(void *, void *, f32);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 spC4[3], spB4[4], spA8[3], sp9C[3], sp8C[4], sp80[3], sp74[3], sp68[3], sp5C[3], sp50[3], sp44[3], sp38[3], sp2C[3], sp20[3];
    f32 pad[5];
    f32 a, d, b;
    f32 t;
    u32 flags;
    if (!(*(u32 *)arg0 & 0x20)) {
        t = CG(0x50);
        if (lbl_8020070C != t) {
            *(s32 *)(arg0 + 0x94) += (s32)(lbl_80200754 * (lbl_80200758 * -t)) * 2;
            if (*(s32 *)(arg0 + 0x94) < 0x444) {
                *(s32 *)(arg0 + 0x94) = 0x444;
            }
            if (*(s32 *)(arg0 + 0x94) > 0xE38E) {
                *(s32 *)(arg0 + 0x94) = 0xE38E;
            }
        }
    } else {
        fn_80042B80(arg0, CG(0x4C), CG(0x50));
        a = CG(0x58) - CG(0x54);
        if (lbl_8020070C != a) {
            PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), spC4);
            PSVECNormalize(spC4, spC4);
            PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp74);
            b = PSVECMag(sp74);
            PSVECScale(spC4, spC4, b * (lbl_80200708 - (lbl_80200750 * a)));
            PSVECSubtract(arg0 + 0xB0, spC4, (void *)(arg0 + 0xA4));
        }
        b = lbl_8020070C;
        d = b;
        flags = CGI(0x64);
        if (flags & 8) d += lbl_80200728;
        if (flags & 4) d -= lbl_80200728;
        if (flags & 1) b -= lbl_80200728;
        if (flags & 2) b += lbl_80200728;
        if ((lbl_8020070C != b) || (lbl_8020070C != d)) {
            PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp68);
            PSVECNormalize(sp68, sp68);
            fn_80042988(arg0, sp5C);
            PSVECCrossProduct(sp5C, sp68, spA8);
            PSVECNormalize(spA8, spA8);
            fn_80042988(arg0, spB4);
            PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp50);
            a = PSVECMag(sp50);
            t = (f32)(*(s32 *)(arg0 + 0x94) / 2);
            t = lbl_80200764 * t;
            t = lbl_8020074C * t;
            a = lbl_8020075C * (lbl_80200760 * (a * tanf(t * lbl_80200758)));
            PSVECScale(spA8, spA8, a * -b);
            PSVECScale(spB4, spB4, a * d);
            PSVECAdd((void *)(arg0 + 0xB0), spA8, (void *)(arg0 + 0xB0));
            PSVECAdd((void *)(arg0 + 0xB0), spB4, (void *)(arg0 + 0xB0));
            PSVECAdd((void *)(arg0 + 0xA4), spA8, (void *)(arg0 + 0xA4));
            PSVECAdd((void *)(arg0 + 0xA4), spB4, (void *)(arg0 + 0xA4));
        }
    }
    fn_80042B80(arg0, CG(0xC), CG(0x10));
    a = CG(0x18) - CG(0x14);
    if (lbl_8020070C != a) {
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp9C);
        PSVECNormalize(sp9C, sp9C);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp44);
        b = PSVECMag(sp44);
        PSVECScale(sp9C, sp9C, b * (lbl_80200708 - (lbl_80200750 * a)));
        PSVECSubtract(arg0 + 0xB0, sp9C, (void *)(arg0 + 0xA4));
    }
    d = lbl_8020070C;
    b = d;
    flags = CGI(0x24);
    if (flags & 8) b += lbl_80200728;
    if (flags & 4) b -= lbl_80200728;
    if (flags & 1) d -= lbl_80200728;
    if (flags & 2) d += lbl_80200728;
    if ((lbl_8020070C != d) || (lbl_8020070C != b)) {
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp38);
        PSVECNormalize(sp38, sp38);
        fn_80042988(arg0, sp2C);
        PSVECCrossProduct(sp2C, sp38, sp80);
        PSVECNormalize(sp80, sp80);
        fn_80042988(arg0, sp8C);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), sp20);
        a = PSVECMag(sp20);
        t = (f32)(*(s32 *)(arg0 + 0x94) / 2);
        t = lbl_80200764 * t;
        t = lbl_8020074C * t;
        a = lbl_8020075C * (lbl_80200760 * (a * tanf(t * lbl_80200758)));
        PSVECScale(sp80, sp80, a * -d);
        PSVECScale(sp8C, sp8C, a * b);
        PSVECAdd((void *)(arg0 + 0xB0), sp80, (void *)(arg0 + 0xB0));
        PSVECAdd((void *)(arg0 + 0xB0), sp8C, (void *)(arg0 + 0xB0));
        PSVECAdd((void *)(arg0 + 0xA4), sp80, (void *)(arg0 + 0xA4));
        PSVECAdd((void *)(arg0 + 0xA4), sp8C, (void *)(arg0 + 0xA4));
    }
}
#pragma pop

void fn_80043614(f32 *out, f32 *a, f32 *b, s32 t0, s32 t1, s32 mode, s32 t)
{
    f32 u;
    f32 delta[3];
    f32 mid[3];
    f32 v[3];
    f32 tmp[3];
    s32 half;
    s32 s;

    if (t < t0) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return;
    }
    if (t >= t1) {
        out[0] = b[0];
        out[1] = b[1];
        out[2] = b[2];
        return;
    }
    switch (mode) {
    case -6:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case -5:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case -4:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case -3:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case -2:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case -1:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    case 0:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        u = u * u;
        out[0] = u * (a[0] - b[0]) + b[0];
        out[1] = u * (a[1] - b[1]) + b[1];
        out[2] = u * (a[2] - b[2]) + b[2];
        return;
    default:
        break;
    }
    half = (t1 + t0) / 2;
    delta[0] = b[0] - a[0];
    delta[1] = b[1] - a[1];
    delta[2] = b[2] - a[2];
    delta[0] *= 0.5f;
    delta[1] *= 0.5f;
    delta[2] *= 0.5f;
    mid[0] = b[0] + a[0];
    mid[1] = b[1] + a[1];
    mid[2] = b[2] + a[2];
    mid[0] *= 0.5f;
    mid[1] *= 0.5f;
    mid[2] *= 0.5f;
    u = 1.0f / (f32)(mode * (((t1 - t0) / 2) * 2 - mode));
    v[0] = delta[0] * u;
    v[1] = delta[1] * u;
    v[2] = delta[2] * u;
    if (t < half) {
        s = (t - t0) * (t - t0);
        out[0] = v[0] * s;
        out[1] = v[1] * s;
        out[2] = v[2] * s;
        out[0] += a[0];
        out[1] += a[1];
        out[2] += a[2];
    } else if (t < t1 - mode) {
        tmp[0] = v[0] * (mode * 2);
        tmp[1] = v[1] * (mode * 2);
        tmp[2] = v[2] * (mode * 2);
        out[0] = tmp[0] * (t - half);
        out[1] = tmp[1] * (t - half);
        out[2] = tmp[2] * (t - half);
        out[0] += mid[0];
        out[1] += mid[1];
        out[2] += mid[2];
    } else if (t < t1) {
        s = -((t - t1) * (t - t1));
        out[0] = v[0] * s;
        out[1] = v[1] * s;
        out[2] = v[2] * s;
        out[0] += b[0];
        out[1] += b[1];
        out[2] += b[2];
    }
}

void fn_80043DB8(char *p) {
    extern void fn_80045ED8(void *, s32, s32, s32, s32);
    extern void fn_80043614(void *, void *, void *, s32, s32, s32, s32);
    extern void PSMTXMultVec(void *, void *, void *);
    extern f32 lbl_80200754;
    if (W43(0x50) & 0x100) {
        fn_80045ED8(p + 0x164, W43(0x24), W43(0x1c), W43(0x20), 1);
    } else {
        fn_80045ED8(p + 0x164, W43(0x24), W43(0x1c), W43(0x20), 0);
    }
    if (W43(0x50) & 1) {
        if (W43(0x50) & 0x800) {
            W43(0x50) &= ~0x800;
            fn_80006CBC((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x12c)), (s32)(lbl_80200754 * F43(0x128)), F43(0x130));
            if (W43(0x50) & 8) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xe0);
            } else {
                F43(0xe0) = F43(0x170) + F43(0x158);
                F43(0xe4) = F43(0x180) + F43(0x15c);
                F43(0xe8) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 4) {
            fn_80006CBC((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x114)), (s32)(lbl_80200754 * F43(0x110)), F43(0x118));
            if (W43(0x50) & 8) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xf8);
            } else {
                F43(0xf8) = F43(0x170) + F43(0x158);
                F43(0xfc) = F43(0x180) + F43(0x15c);
                F43(0x100) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 2) {
            fn_80043614(p + 0xa4, p + 0xe0, p + 0xf8, W43(0x5c), W43(0x64), W43(0x6c), W43(0x74));
            if (W43(0x74) < W43(0x64)) {
                W43(0x74) = W43(0x74) + 1;
            } else {
                W43(0x50) &= ~2;
            }
        } else if (W43(0x50) & 4) {
            F43(0xa4) = F43(0xf8);
            F43(0xa8) = F43(0xfc);
            F43(0xac) = F43(0x100);
        }
    }
    if (W43(0x50) & 0x10) {
        if (W43(0x50) & 0x1000) {
            W43(0x50) &= ~0x1000;
            fn_80006CBC((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x138)), (s32)(lbl_80200754 * F43(0x134)), F43(0x13c));
            if (W43(0x50) & 0x80) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xec);
            } else {
                F43(0xec) = F43(0x170) + F43(0x158);
                F43(0xf0) = F43(0x180) + F43(0x15c);
                F43(0xf4) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 0x40) {
            fn_80006CBC((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x120)), (s32)(lbl_80200754 * F43(0x11c)), F43(0x124));
            if (W43(0x50) & 0x80) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0x104);
            } else {
                F43(0x104) = F43(0x170) + F43(0x158);
                F43(0x108) = F43(0x180) + F43(0x15c);
                F43(0x10c) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 0x20) {
            fn_80043614(p + 0xb0, p + 0xec, p + 0x104, W43(0x60), W43(0x68), W43(0x70), W43(0x78));
            if (W43(0x78) < W43(0x68)) {
                W43(0x78) = W43(0x78) + 1;
            } else {
                W43(0x50) &= ~0x20;
            }
        } else if (W43(0x50) & 0x40) {
            F43(0xb0) = F43(0x104);
            F43(0xb4) = F43(0x108);
            F43(0xb8) = F43(0x10c);
        }
    }
}

void fn_80044180(char *p) {
    extern char jumptable_8017F3D0[];
    extern f32 lbl_80200708;
    extern f32 lbl_8020070C;
    extern f32 lbl_80200764;
    extern f32 lbl_80200768;
    extern s32 fn_80006BA0(void *);
    extern s32 fn_80006BC8(void *);
    extern void PSMTXTranspose(void *, void *);
    extern void PSMTXMultVecSR(void *, void *, void *);
    extern void fn_800AEDB8(void *, void *, f32);
    extern void fn_800AB7C4(f32 *, f32 *, s32, s32, s8, s32);
    char *s = jumptable_8017F3D0;
    f32 a[3];
    f32 b[3];
    f32 m2[12];
    f32 m[3];
    f32 n2[12];
    f32 n[3];
    s32 pad[1];
    f32 len, inv;
    s32 y, x;
    f32 *pa1 = (f32 *)(p + 0xe4), *pa2 = (f32 *)(p + 0xe8);
    f32 *pb1 = (f32 *)(p + 0xfc), *pb2 = (f32 *)(p + 0x100);
    fn_80008924(s + 0x1C, W43(0x1c), W43(0x20));
    fn_800AEDB8(0, p + 0x164, lbl_80200768);
    if (W43(0x50) & 1) {
        a[0] = F43(0xe0); a[1] = F43(0xe4); a[2] = F43(0xe8);
        b[0] = F43(0xf8); b[1] = F43(0xfc); b[2] = F43(0x100);
        fn_800AB7C4(a, b, -1, -1, 6, 0x17);
        a[0] = F43(0xe0); a[1] = *pa1; a[2] = *pa2;
        b[0] = F43(0x170); b[1] = F43(0x180); b[2] = F43(0x190);
        fn_800AB7C4(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        a[0] = F43(0xf8); a[1] = *pb1; a[2] = *pb2;
        b[0] = F43(0x170); b[1] = F43(0x180); b[2] = F43(0x190);
        fn_800AB7C4(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        fn_80008924(s + 0x28, -F43(0x110), -F43(0x114), lbl_80200710 * F43(0x118));
        m[0] = F43(0xa4) - F43(0x170);
        m[1] = F43(0xa8) - F43(0x180);
        m[2] = F43(0xac) - F43(0x190);
        len = PSVECMag(m);
        inv = PSVECMag(m);
        if (lbl_8020070C != inv) {
            inv = lbl_80200708 / inv;
            m[0] *= inv; m[1] *= inv; m[2] *= inv;
        }
        if (W43(0x50) & 8) {
            PSMTXTranspose(p + 0x164, m2);
            PSMTXMultVecSR(m2, m, m);
        }
        y = fn_80006BC8(m);
        x = fn_80006BA0(m);
        fn_80008924(s + 0x4C, -(lbl_80200764 * (f32)y), -(lbl_80200764 * (f32)x), lbl_80200710 * len, lbl_80200764);
    }
    if (W43(0x50) & 0x10) {
        a[0] = F43(0x104); a[1] = F43(0x108); a[2] = F43(0x10c);
        b[0] = F43(0x170); b[1] = F43(0x180); b[2] = F43(0x190);
        fn_800AB7C4(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        a[0] = F43(0xb0); a[1] = F43(0xb4); a[2] = F43(0xb8);
        b[0] = F43(0x170); b[1] = F43(0x180); b[2] = F43(0x190);
        fn_800AB7C4(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        fn_80008924(s + 0x70, -F43(0x11c), -F43(0x120), lbl_80200710 * F43(0x124));
        n[0] = F43(0xb0) - F43(0x170);
        n[1] = F43(0xb4) - F43(0x180);
        n[2] = F43(0xb8) - F43(0x190);
        len = PSVECMag(n);
        inv = PSVECMag(n);
        if (lbl_8020070C != inv) {
            inv = lbl_80200708 / inv;
            n[0] *= inv; n[1] *= inv; n[2] *= inv;
        }
        if (W43(0x50) & 8) {
            PSMTXTranspose(p + 0x164, n2);
            PSMTXMultVecSR(n2, n, n);
        }
        y = fn_80006BC8(n);
        x = fn_80006BA0(n);
        fn_80008924(s + 0x4C, -(lbl_80200764 * (f32)y), -(lbl_80200764 * (f32)x), lbl_80200710 * len, lbl_80200764);
    }
    fn_80008924(s + 0x94, W43(0));
    fn_80008924(s + 0xA0, lbl_80200764 * (f32)W43(0x94));
}

s32 fn_8004463C(Fn4463C *a, char *b, char *c) {
    extern void fn_800451C0(void *, s32);
    extern u32 HSD_Rand();
    extern f32 lbl_80200758;
    extern f32 lbl_80200760;
    extern f32 lbl_8020076C;
    extern f32 lbl_80200770;
    if (b == NULL) {
        return 0;
    }
    if (c == NULL) {
        return 0;
    }
    if (*(u32 *)(b + 0x124) & 0x80000000) {
        if (!(a->flags & 0x60000)) {
            a->flags ^= 0x800;
        }
        a->flags |= 0x40000;
    } else if (*(u32 *)(c + 0x124) & 0x80000000) {
        if (!(a->flags & 0x60000)) {
            a->flags ^= 0x800;
        }
        a->flags |= 0x20000;
    } else {
        a->flags &= 0xFFF9FFFF;
    }
    if (*(u32 *)(b + 0x120) & 0x04000000) {
        a->flags |= 0x10;
    }
    if (*(u32 *)(c + 0x120) & 0x04000000) {
        a->flags |= 0x10;
    }
    if (((*(u32 *)(b + 0x120) & 0x40000000) && (*(u32 *)(c + 0x120) & 0x100000)) ||
        ((*(u32 *)(c + 0x120) & 0x40000000) && (*(u32 *)(b + 0x120) & 0x100000))) {
        if (!(a->flags & 0x600) && lbl_80200708 == a->f38 && a->i48 == 0 && !(a->flags & 0x100)) {
            a->flags |= 0x110;
            if ((*(u32 *)(b + 0x124) & 0x40000) || (*(u32 *)(c + 0x124) & 0x40000)) {
                if ((HSD_Rand() >> 8) & 1) {
                    a->f38 = lbl_8020076C;
                } else {
                    a->f38 = lbl_80200770;
                }
            } else if ((HSD_Rand() >> 8) & 1) {
                a->f38 = lbl_80200758;
            } else {
                a->f38 = lbl_80200760;
            }
            a->i48 = 0x1555;
            if ((HSD_Rand() >> 8) & 1) {
                a->i48 *= 2;
            }
            if ((HSD_Rand() >> 8) & 1) {
                a->i48 *= -1;
            }
        }
    } else {
        if (a->flags & 0x100) {
            a->flags &= 0xFFFFFEFF;
            fn_800451C0(a, 0);
            a->f38 = lbl_80200708;
            a->i48 = 0;
        }
    }
    return 1;
}

s32 fn_80044850(s32 *arg0, void *arg1, f32 *arg2) {
    extern f32 lbl_8020070C;
    extern f32 lbl_80200710;
    extern f64 lbl_80200778;
    struct V { f32 x, y, z; };
    char *o = (char *)arg1;
    struct V *r = (struct V *)arg2;
    struct V v;
    f32 *m;
    r->x = lbl_8020070C;
    r->y = lbl_80200710;
    r->z = lbl_8020070C;
    if (o == 0) {
        return 0;
    }
    if (*(void **)(o + 0x108) == 0) {
        return 0;
    }
    if (*arg0 & 0x200000) {
        r->x = *(f32 *)(o + 0x17C);
        r->y = *(f32 *)(o + 0x180);
        r->z = *(f32 *)(o + 0x184);
        r->y = lbl_80200778 + *(f32 *)(o + 0x154);
        return 1;
    }
    r->y = lbl_80200778 + *(f32 *)(o + 0x154);
    m = (f32 *)(*(char **)(*(char **)(*(char **)(o + 0x108) + 0x38) + 0x2C4) + 0x44);
    v.x = m[3];
    v.y = m[7];
    v.z = m[11];
    if (*(u32 *)(o + 0x120) & 0x40100000) {
        *r = v;
        if (r->y < lbl_80200778 + *(f32 *)(o + 0x154)) {
            r->y = lbl_80200778 + *(f32 *)(o + 0x154);
        }
    } else if (*(u32 *)(o + 0x124) & 0x40000) {
        *r = v;
        if (r->y < lbl_80200778 + *(f32 *)(o + 0x154)) {
            r->y = lbl_80200778 + *(f32 *)(o + 0x154);
        }
    } else {
        r->x = *(f32 *)(o + 0x17C);
        r->y = *(f32 *)(o + 0x180);
        r->z = *(f32 *)(o + 0x184);
        r->y = lbl_80200778 + *(f32 *)(o + 0x154);
    }
    return 1;
}

void fn_800449CC(char *p) {
    extern f32 fn_80047458(s32);
    extern void PSMTXRotTrig(void *, s32, f32, f32);
    extern void PSMTXMultVec(void *, void *, void *);
    extern f32 PSVECMag(void *);
    extern s32 fn_8004463C(void *, void *, void *);
    extern s32 fn_80044850(void *, void *, f32 *);
    extern s16 lbl_801AA1F8[];
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200708, lbl_8020070C, lbl_80200714, lbl_80200758, lbl_80200780, lbl_80200784;
    extern f32 lbl_80200788, lbl_8020078C, lbl_802007A0, lbl_802007A4, lbl_802007B0, lbl_802007D0;
    extern f64 lbl_80200728, lbl_80200790, lbl_80200798, lbl_802007A8, lbl_802007B8, lbl_802007C0;
    extern f64 lbl_802007C8, lbl_802007D8, lbl_802007E0, lbl_802007E8, lbl_802007F0, lbl_802007F8, lbl_80200800;
    f32 mtx[12];
    f32 dir[3];
    f32 up[3];
    f32 d[3];
    f32 mid[3];
    f32 b[3];
    f32 a[3];
    char *o1 = *(char **)(p + 0x84);
    char *o2 = *(char **)(p + 0x88);
    f32 base = fn_80047458(0);
    s32 r1, r2;
    f32 len, ang, dy, ady, k, t, e1, e2;
    s32 idx;
    f32 *vp[2];
    vp[0] = mid;
    vp[1] = up;
    if (o1 != NULL && base < *(f32 *)(o1 + 0x154)) {
        base = *(f32 *)(o1 + 0x154);
    }
    if (o2 != NULL && base < *(f32 *)(o2 + 0x154)) {
        base = *(f32 *)(o2 + 0x154);
    }
    fn_8004463C(p, o1, o2);
    r1 = fn_80044850(p, o1, a);
    r2 = fn_80044850(p, o2, b);
    if (r1 == 0 && r2 == 0) {
        return;
    }
    if (a[1] >= base && b[1] >= base) {
    } else {
        if (a[1] < base) {
            a[1] = base;
        }
        if (b[1] < base) {
            b[1] = base;
        }
    }
    if (*(u32 *)p & 0x200) {
        mid[0] = lbl_80200780 * (a[0] - b[0]) + b[0];
        mid[1] = lbl_80200780 * (a[1] - b[1]) + b[1];
        mid[2] = lbl_80200780 * (a[2] - b[2]) + b[2];
    } else if (*(u32 *)p & 0x20000) {
        mid[0] = lbl_80200784 * (a[0] - b[0]) + b[0];
        mid[1] = lbl_80200784 * (a[1] - b[1]) + b[1];
        mid[2] = lbl_80200784 * (a[2] - b[2]) + b[2];
    } else if (*(u32 *)p & 0x400) {
        mid[0] = lbl_80200788 * (a[0] - b[0]) + b[0];
        mid[1] = lbl_80200788 * (a[1] - b[1]) + b[1];
        mid[2] = lbl_80200788 * (a[2] - b[2]) + b[2];
    } else if (*(u32 *)p & 0x40000) {
        mid[0] = lbl_8020078C * (a[0] - b[0]) + b[0];
        mid[1] = lbl_8020078C * (a[1] - b[1]) + b[1];
        mid[2] = lbl_8020078C * (a[2] - b[2]) + b[2];
    } else {
        mid[0] = lbl_80200758 * (a[0] - b[0]) + b[0];
        mid[1] = lbl_80200758 * (a[1] - b[1]) + b[1];
        mid[2] = lbl_80200758 * (a[2] - b[2]) + b[2];
    }
    *(f32 *)(p + 0xB0) = mid[0];
    *(f32 *)(p + 0xB4) = mid[1];
    *(f32 *)(p + 0xB8) = mid[2];
    up[0] = lbl_8020070C;
    up[1] = lbl_80200708;
    up[2] = lbl_8020070C;
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
    d[1] = lbl_8020070C;
    ang = PSVECMag(d);
    if (a[1] < b[1]) {
        dy = a[1] - base;
    } else {
        dy = b[1] - base;
    }
    ady = a[1] - b[1];
    if (ady < 0) {
        ady = -ady;
    }
    t = ady;
    k = dy;
    if (*(u32 *)p & 0x60000) {
        if (ang > lbl_80200790) {
            ang = lbl_80200714;
        }
        if (t > lbl_80200790) {
            t = lbl_80200714;
        }
    }
    if (k > lbl_80200790) {
        k = lbl_80200714;
    }
    if (ang < lbl_80200798 || (*(u32 *)p & 0x100)) {
        d[0] = a[0] - b[0];
        d[1] = a[1] - b[1];
        d[2] = a[2] - b[2];
        len = PSVECMag(d);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            d[0] *= len;
            d[1] *= len;
            d[2] *= len;
        }
        dir[0] = *(f32 *)(p + 0x98);
        dir[1] = *(f32 *)(p + 0x9C);
        dir[2] = *(f32 *)(p + 0xA0);
    } else {
        d[0] = a[0] - b[0];
        d[1] = a[1] - b[1];
        d[2] = a[2] - b[2];
        len = PSVECMag(d);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            d[0] *= len;
            d[1] *= len;
            d[2] *= len;
        }
        dir[0] = up[1] * d[2] - up[2] * d[1];
        dir[1] = up[2] * d[0] - up[0] * d[2];
        dir[2] = up[0] * d[1] - up[1] * d[0];
        len = PSVECMag(dir);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            dir[0] *= len;
            dir[1] *= len;
            dir[2] *= len;
        }
        if (*(f32 *)(p + 0x98) * dir[0] + *(f32 *)(p + 0x9C) * dir[1] + *(f32 *)(p + 0xA0) * dir[2] < lbl_802007A0) {
            *(u32 *)p ^= 0x40;
        }
    }
    *(f32 *)(p + 0x98) = dir[0];
    *(f32 *)(p + 0x9C) = dir[1];
    *(f32 *)(p + 0xA0) = dir[2];
    if (*(u32 *)p & 0x40) {
        dir[0] *= lbl_802007A4;
        dir[1] *= lbl_802007A4;
        dir[2] *= lbl_802007A4;
    }
    idx = *(s32 *)(p + 0x48);
    if (*(u32 *)p & 0x40200) {
        if (!(*(u32 *)p & 0x800)) {
            idx = 0x2AAA;
        } else {
            idx = 0x5555;
        }
    }
    if (*(u32 *)p & 0x20400) {
        if (!(*(u32 *)p & 0x800)) {
            idx = -0x2AAA;
        } else {
            idx = -0x5555;
        }
    }
    if (idx != 0) {
        s32 i = (idx + 2) >> 2;
        PSMTXRotTrig(mtx, 0x59, *(f32 *)((char *)lbl_801FF46C + ((i * 4) & 0xFFFC)),
                    *(f32 *)((char *)lbl_801FF46C + (((i + 0x1000) * 4) & 0xFFFC)));
        PSMTXMultVec(mtx, dir, dir);
    }
    if (lbl_801AA1F8[0] == 0) {
        if (*(s32 *)(p + 0x4C) != 0) {
            *(s32 *)(p + 0x48) += *(s32 *)(p + 0x4C);
        }
    }
    len = ang;
    if (ang < lbl_802007A8) {
        len = lbl_802007B0;
    }
    if (len < lbl_802007B8 + t) {
        len = lbl_802007B8 + t;
    }
    if (k > lbl_802007C0 && ang < lbl_802007C8) {
        len = lbl_802007D0 * len;
    }
    e1 = len;
    ang = lbl_802007D8 * (lbl_802007E0 - len);
    if (ang < lbl_80200708) {
        ang = lbl_80200708;
    }
    len = len * ang * *(f32 *)(p + 0x30);
    if (*(u32 *)p & 0x600) {
        len *= *(f32 *)(p + 0x34);
    }
    dir[0] *= len;
    dir[1] *= len;
    dir[2] *= len;
    *(f32 *)(p + 0xA4) = dir[0] + mid[0];
    *(f32 *)(p + 0xA8) = dir[1] + mid[1];
    *(f32 *)(p + 0xAC) = dir[2] + mid[2];
    if (*(u32 *)p & 0x60000) {
        e1 = e1 * lbl_802007E8;
    }
    if (e1 > lbl_802007A8) {
        e2 = e1 - lbl_802007A8;
        e1 = lbl_802007F0 * e2;
        e2 = lbl_802007F8 * e2;
        if (*(u32 *)p & 0x600) {
            e1 = e1 * lbl_80200728;
            e2 = e2 * lbl_80200728;
        }
        *(f32 *)(p + 0xA8) += e1;
        *(f32 *)(p + 0xB4) += e2;
    }
    if ((*(u32 *)p & 0x100000) && !(*(u32 *)p & 0x60000) && t > lbl_80200798) {
        *(f32 *)(p + 0xA8) += lbl_80200800 * (t - lbl_80200798);
    }
    *(f32 *)(p + 0xA8) = *(f32 *)(p + 0x38) * (*(f32 *)(p + 0xA8) - base) + base;
    *(f32 *)(p + 0xB4) = *(f32 *)(p + 0x3C) * (*(f32 *)(p + 0xB4) - base) + base;
}

void fn_800451C0(s32 *arg0, s32 arg1) {
    extern f32 lbl_80200708;
    extern f32 lbl_8020070C;
    extern f32 PSVECMag(void *);
    extern s32 fn_80044850(void *, s32, f32 *);
    f32 p1[3];
    f32 p2[3];
    f32 d[3];
    f32 up[3];
    f32 side[3];
    f32 e[3];
    f32 pad[2];
    f32 *pu = up;
    s32 r1, r2;
    s32 o2;
    s32 o1;
    f32 len;
    if (arg1 == 0) {
        arg0[0] &= ~8;
    }
    o1 = arg0[0x84 / 4];
    o2 = arg0[0x88 / 4];
    r1 = fn_80044850(arg0, o1, p1);
    r2 = fn_80044850(arg0, o2, p2);
    if (r1 != 0 || r2 != 0) {
        len = lbl_8020070C;
        pu[0] = len;
        pu[1] = lbl_80200708;
        pu[2] = len;
        d[0] = p1[0] - p2[0];
        d[1] = p1[1] - p2[1];
        d[2] = p1[2] - p2[2];
        len = PSVECMag(d);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            d[0] *= len;
            d[1] *= len;
            d[2] *= len;
        }
        side[0] = up[1] * d[2] - up[2] * d[1];
        side[1] = up[2] * d[0] - up[0] * d[2];
        side[2] = up[0] * d[1] - up[1] * d[0];
        len = PSVECMag(side);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            side[0] *= len;
            side[1] *= len;
            side[2] *= len;
        }
        *(f32 *)((char *)arg0 + 0x98) = side[0];
        *(f32 *)((char *)arg0 + 0x9C) = side[1];
        *(f32 *)((char *)arg0 + 0xA0) = side[2];
        e[0] = *(f32 *)((char *)arg0 + 0xA4) - *(f32 *)((char *)arg0 + 0xB0);
        e[1] = *(f32 *)((char *)arg0 + 0xA8) - *(f32 *)((char *)arg0 + 0xB4);
        e[2] = *(f32 *)((char *)arg0 + 0xAC) - *(f32 *)((char *)arg0 + 0xB8);
        len = PSVECMag(e);
        if (lbl_8020070C != len) {
            len = lbl_80200708 / len;
            e[0] *= len;
            e[1] *= len;
            e[2] *= len;
        }
        if (side[0] * e[0] + side[1] * e[1] + side[2] * e[2] >= lbl_8020070C) {
            arg0[0] &= ~0x40;
        } else {
            arg0[0] |= 0x40;
        }
        if (arg0[0] & 0x80) {
            arg0[0] &= ~0x40;
        }
    }
}

void fn_80045430(void *arg0, s32 arg1) {
    extern f32 lbl_80200708;
    f32 z;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    z = lbl_80200708;
    M2C_FIELD(arg0, f32 *, 0x34) = z;
    M2C_FIELD(arg0, f32 *, 0x30) = z;
    M2C_FIELD(arg0, f32 *, 0x38) = z;
    M2C_FIELD(arg0, f32 *, 0x3C) = z;
}

void fn_80045464(s32 *p, s32 arg1) {
    extern void fn_800430E8(void *, s32);
    extern void fn_80043DB8(void *, s32);
    extern void fn_80044180(void *, s32);
    extern void fn_800449CC(void *, s32);
    extern void fn_800451C0(void *, s32);
    extern u8 lbl_801A8C74[];
    extern s16 lbl_801AA188[];
    extern s16 lbl_801AA1F8[];
    if (lbl_801AA188[0] >= 3) {
        switch (p[1]) {
        case 2:
            fn_80044180(p, arg1);
            break;
        case 0:
        case 1:
        case 3:
            break;
        }
    }
    if (lbl_801AA188[0] != 0) {
        if (*(u32 *)(lbl_801A8C74 + 0x68) & 0x10) {
            p[0] ^= 0x20;
        }
        if (lbl_801AA1F8[0] == 0xF || (p[0] & 0x20)) {
            fn_800451C0(p, 1);
            fn_800430E8(p, arg1);
            return;
        }
    }
    if (lbl_801AA1F8[0] == 0) {
        if (p[2] == 0 || (p[0] & 0x80)) {
            p[2]++;
            switch (p[1]) {
            case 3:
                fn_800451C0(p, 0);
                break;
            case 0:
            case 1:
            case 2:
                break;
            }
            p[0] &= ~0x80;
        }
        switch (p[1]) {
        case 0:
            fn_800430E8(p, arg1);
            break;
        case 2:
            fn_80043DB8(p, arg1);
            break;
        case 3:
            fn_800449CC(p, arg1);
            break;
        }
    }
}

void fn_800455E8(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    extern f32 lbl_80200764;
    extern f64 lbl_80200808;
    extern f32 lbl_80200810;
    void HSD_CObjGetInterest(void *, V3_455E8 *);
    void HSD_CObjSetInterest(void *, V3_455E8 *);
    void HSD_CObjGetEyePosition(V3_455E8 *);
    void HSD_CObjSetEyePosition(void *, V3_455E8 *);
    f32 fn_801446C4(void *);
    void HSD_CObjSetRoll(void *, f32);
    f32 HSD_CObjGetFov(void *);
    void HSD_CObjSetFov(void *, f32);
    V3_455E8 b, a, d;
    register V3_455E8 *pd = &d;
    f32 t;

    HSD_CObjGetEyePosition(&a);
    pd->x = ((V3_455E8 *)arg1)->x - a.x;
    pd->y = ((V3_455E8 *)arg1)->y - a.y;
    pd->z = ((V3_455E8 *)arg1)->z - a.z;
    pd->x = pd->x * farg0;
    pd->y = pd->y * farg0;
    pd->z = pd->z * farg0;
    a.x = a.x + pd->x;
    a.y = a.y + pd->y;
    a.z = a.z + pd->z;
    HSD_CObjGetInterest(arg0, &b);
    pd->x = ((V3_455E8 *)arg2)->x - b.x;
    pd->y = ((V3_455E8 *)arg2)->y - b.y;
    pd->z = ((V3_455E8 *)arg2)->z - b.z;
    pd->y = pd->y * farg0;
    pd->x = pd->x * farg0;
    pd->z = pd->z * farg0;
    b.x = b.x + pd->x;
    b.y = b.y + pd->y;
    b.z = b.z + pd->z;
    if ((a.x == b.x) && (a.y == b.y) && (a.z == b.z)) {
        a.y = (f32) ((f64) a.y + lbl_80200808);
    }
    HSD_CObjSetEyePosition(arg0, &a);
    HSD_CObjSetInterest(arg0, &b);
    t = fn_801446C4(arg0);
    HSD_CObjSetRoll(arg0, (farg0 * ((lbl_80200810 * (f32) arg3) - t)) + t);
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, (farg0 * ((lbl_80200764 * (f32) (arg4 / 2)) - t)) + t);
}

void fn_80045814(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    extern f32 lbl_80200764;
    extern f64 lbl_802007C0;
    extern f64 lbl_80200808;
    extern f32 lbl_80200810;
    extern f64 lbl_80200818;
    extern f64 lbl_80200820;
    extern f32 lbl_80200828;
    extern f32 lbl_8020082C;
    extern f32 lbl_80200830;
    void HSD_CObjGetInterest(void *, V3_455E8 *);
    void HSD_CObjSetInterest(void *, V3_455E8 *);
    void HSD_CObjGetEyePosition(void *, V3_455E8 *);
    void HSD_CObjSetEyePosition(void *, V3_455E8 *);
    f32 fn_801446C4(void *);
    void HSD_CObjSetRoll(void *, f32);
    f32 HSD_CObjGetFov(void *);
    void HSD_CObjSetFov(void *, f32);
    V3_455E8 b, a;
    V3_455E8 *pd;
    f32 t;
    f32 dist;
    f32 r;
    s32 v;
    struct { V3_455E8 d; } dd;
    pd = &dd.d;

    HSD_CObjGetEyePosition(arg0, &a);
    pd->x = ((V3_455E8 *)arg1)->x - a.x;
    pd->y = ((V3_455E8 *)arg1)->y - a.y;
    pd->z = ((V3_455E8 *)arg1)->z - a.z;
    pd->x = pd->x * farg0;
    pd->y = pd->y * farg0;
    pd->z = pd->z * farg0;
    a.x = a.x + pd->x;
    a.y = a.y + pd->y;
    a.z = a.z + pd->z;
    HSD_CObjGetInterest(arg0, &b);
    pd->x = ((V3_455E8 *)arg2)->x - b.x;
    pd->y = ((V3_455E8 *)arg2)->y - b.y;
    pd->z = ((V3_455E8 *)arg2)->z - b.z;
    pd->x = pd->x * farg0;
    pd->y = pd->y * farg0;
    pd->z = pd->z * farg0;
    b.x = b.x + pd->x;
    b.y = b.y + pd->y;
    b.z = b.z + pd->z;
    if ((a.x == b.x) && (a.y == b.y) && (a.z == b.z)) {
        a.y = (f32) ((f64) a.y + lbl_80200808);
    }
    HSD_CObjSetEyePosition(arg0, &a);
    HSD_CObjSetInterest(arg0, &b);
    t = fn_801446C4(arg0);
    HSD_CObjSetRoll(arg0, (farg0 * ((lbl_80200810 * (f32) arg3) - t)) + t);
    dist = PSVECDistance((f32 *)arg1, (f32 *)arg2);
    if (dist > lbl_80200818) {
        v = 0x471C;
    } else {
        r = (f32) (((f64) dist - lbl_802007C0) / lbl_80200820);
        if (r < lbl_80200828) {
            r = lbl_80200828;
        }
        v = (s32) ((lbl_80200830 * r) + lbl_8020082C);
    }
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, (farg0 * ((lbl_80200764 * (f32) (v / 2)) - t)) + t);
}

extern f32 lbl_80200834;
void fn_800455E8(void *, void *, void *, s32, s32, f32);
void fn_80045814(void *, void *, void *, s32, s32, f32);
s32 HSD_CObjMtxIsDirty(void *);
void HSD_CObjSetupViewingMtx(void *);
void fn_80045AB4(char *p, char *q) {
    f32 f = *(f32 *)(p + 0x54);
    f32 s;
    if (*(u32 *)p & 0x10000) {
        f = lbl_80200708;
    }
    if (*(u32 *)p & 0x10) {
        *(u32 *)p &= ~0x10;
        f = lbl_80200708;
    }
    if (*(u32 *)p & 8) {
        fn_80045814(q, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    } else {
        fn_800455E8(q, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    }
    HSD_CObjMtxIsDirty(q);
    HSD_CObjSetupViewingMtx(q);
    if (*(s32 *)(p + 0x2C) == 0) {
        *(s32 *)(p + 0x2C) = *(s32 *)(p + 0x28);
        *(f32 *)(p + 0xD4) = *(f32 *)(p + 0xD4) * (s = lbl_80200834);
        *(f32 *)(p + 0xD8) = *(f32 *)(p + 0xD8) * s;
        *(f32 *)(p + 0xDC) = *(f32 *)(p + 0xDC) * s;
        *(f32 *)(q + 0x60) += *(f32 *)(p + 0xD4);
        *(f32 *)(q + 0x70) += *(f32 *)(p + 0xD8);
        *(f32 *)(q + 0x80) += *(f32 *)(p + 0xDC);
    } else {
        *(s32 *)(p + 0x2C) -= 1;
    }
}

extern char jumptable_8017F3D0[];
extern f32 lbl_80200764;
extern s32 fn_800468F4();
extern s32 fn_80046868();
extern f32 HSD_CObjGetFov();
extern void *HSD_CObjGetViewingMtxPtr();
extern void *HSD_CObjGetInvViewingMtxPtr();

#pragma push
#pragma opt_common_subs off
void fn_80045BDC(u8 *arg0) {
    char *s = jumptable_8017F3D0;
    if (arg0 != NULL) {
        s32 h;
        f32 f;
        f32 *p;
        fn_80008924(s + 0xAC, *(s32 *)(arg0 + 0), *(s32 *)(arg0 + 4), *(s32 *)(arg0 + 8), *(s32 *)(arg0 + 0x10), *(s32 *)(arg0 + 0x14), *(s32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x20));
        fn_80008924(s + 0xDC, *(s32 *)(arg0 + 0x50), *(f32 *)(arg0 + 0x58), *(f32 *)(arg0 + 0x54), lbl_80200764 * *(s32 *)(arg0 + 0x94), lbl_80200764 * fn_800468F4(0));
        fn_80008924(s + 0x110, *(f32 *)(arg0 + 0xA4), *(f32 *)(arg0 + 0xA8), *(f32 *)(arg0 + 0xAC));
        fn_80008924(s + 0x128, *(f32 *)(arg0 + 0xB0), *(f32 *)(arg0 + 0xB4), *(f32 *)(arg0 + 0xB8));
        h = fn_80046868(0);
        f = HSD_CObjGetFov();
        fn_80008924(s + 0x140);
        p = HSD_CObjGetViewingMtxPtr(h);
        fn_80008924(s + 0x14C, p[0], p[1], p[2], p[3]);
        fn_80008924(s + 0x14C, p[4], p[5], p[6], p[7]);
        fn_80008924(s + 0x14C, p[8], p[9], p[10], p[11]);
        fn_80008924(s + 0x168);
        p = HSD_CObjGetInvViewingMtxPtr(h);
        fn_80008924(s + 0x14C, p[0], p[1], p[2], p[3]);
        fn_80008924(s + 0x14C, p[4], p[5], p[6], p[7]);
        fn_80008924(s + 0x14C, p[8], p[9], p[10], p[11]);
        fn_80008924(s + 0x178, f);
    }
}
#pragma pop

void fn_80045DDC(s32 arg0, s32 arg1) {
    extern void fn_800083E8(s32);
    extern f32 lbl_8020070C;
    extern f64 lbl_80200838;
    s32 v = arg0;
    f32 z;
    f32 *p;
    M2C_FIELD(lbl_801A8D78, s32 *, 0x60) = 2;
    if (arg1 < 0) {
        M2C_FIELD(lbl_801A8D78, s32 *, 0x64) = 2;
        if (v >= 0x320) {
            v = 0x320;
        }
        z = lbl_8020070C;
        p = (f32 *)(lbl_801A8D78 + 0xF60);
        p[0] = z;
        p[1] = lbl_80200838 * (f32) (v / 48);
        p[2] = z;
    } else {
        M2C_FIELD(lbl_801A8D78, s32 *, 0x64) = 1;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF60) = lbl_80200838 * (f32) (arg0 / 3);
        z = lbl_8020070C;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF64) = z;
        M2C_FIELD(lbl_801A8D78, f32 *, 0xF68) = z;
    }
    fn_800083E8(0x400);
}

void fn_80045ED8(void *out, char *a, s32 ia, s32 ib, s32 flag) {
    extern f32 lbl_80200758;
    extern f32 lbl_802007A4;
    extern f32 lbl_80200840;
    extern void PSMTXIdentity(void *);
    extern f32 fn_80047458(s32);
    typedef struct { u8 pad[0xa8]; char *p; u8 pad2[8]; } E45;
    f32 *o = out;
    char *b;
    f32 *ma;
    f32 *mb;
    s32 ra = -1;
    s32 rb = -1;
    s32 scale = 0;
    Vec_E1D48 s;
    Vec_E1D48 t;
    Vec_E1D48 u;
    if (ia < 0 && ib < 0) {
        PSMTXIdentity(o);
        o[7] = fn_80047458(0);
        return;
    }
    b = *(char **)(a + 0x38);
    if (a != 0 && ia >= 0) {
        char *h = *(char **)(a + 0x108);
        s16 *cnt = *(s16 **)(h + 0x24);
        if (cnt == 0) {
            ia = -1;
        } else if (*cnt <= 0) {
            ia = -1;
        } else if (ia >= *cnt) {
            ia = -1;
        }
        ma = (f32 *)(((E45 *)*(char **)(h + 0x38))[ia].p + 0x44);
        ra = ia;
    }
    if (b != 0 && ib >= 0) {
        char *h = *(char **)(b + 0x108);
        s16 *cnt = *(s16 **)(h + 0x24);
        if (cnt == 0) {
            ib = -1;
        } else if (*cnt <= 0) {
            ib = -1;
        } else if (ib >= *cnt) {
            ib = -1;
        }
        mb = (f32 *)(((E45 *)*(char **)(h + 0x38))[ib].p + 0x44);
        rb = ib;
    }
    if (ra >= 0 && rb >= 0) {
        o[3] = lbl_80200758 * (ma[3] - mb[3]) + mb[3];
        o[7] = lbl_80200758 * (ma[7] - mb[7]) + mb[7];
        o[11] = lbl_80200758 * (ma[11] - mb[11]) + mb[11];
        s.x = mb[3] - ma[3];
        s.y = mb[7] - ma[7];
        s.z = mb[11] - ma[11];
        fn_80045ED8_norm(&s);
        u.x = 0.0f; u.y = 1.0f; u.z = 0.0f;
        fn_80045ED8_cross(&s, &u, &t);
        fn_80045ED8_norm(&t);
        fn_80045ED8_cross(&u, &t, &s);
        fn_80045ED8_norm(&s);
        o[0] = s.x; o[1] = u.x; o[2] = t.x;
        o[4] = s.y; o[5] = u.y; o[6] = t.y;
        o[8] = s.z; o[9] = u.z; o[10] = t.z;
        return;
    }
    if (ra >= 0) {
        if (flag == 0) {
            f32 *m = (f32 *)(*(char **)(*(char **)(*(char **)(a + 0x108) + 0x38) + 0xa8) + 0x44);
            o[0] = m[2]; o[1] = m[0]; o[2] = m[1]; o[3] = ma[3];
            o[4] = m[6]; o[5] = m[4]; o[6] = m[5]; o[7] = ma[7];
            o[8] = m[10]; o[9] = m[8]; o[10] = m[9]; o[11] = ma[11];
            if (**(u32 **)(a + 0x10c) & 4) {
                o[0] = o[0] * lbl_802007A4;
                o[4] = o[4] * lbl_802007A4;
                o[8] = o[8] * lbl_802007A4;
            }
            return;
        }
        o[0] = ma[2]; o[1] = ma[0]; o[2] = ma[1]; o[3] = ma[3];
        o[4] = ma[6]; o[5] = ma[4]; o[6] = ma[5]; o[7] = ma[7];
        o[8] = ma[10]; o[9] = ma[8]; o[10] = ma[9]; o[11] = ma[11];
        if (**(u32 **)(a + 0x10c) & 4) {
            scale = 1;
        }
    } else {
        if (flag == 0) {
            f32 *m = (f32 *)(*(char **)(*(char **)(*(char **)(b + 0x108) + 0x38) + 0xa8) + 0x44);
            o[0] = m[2]; o[1] = m[0]; o[2] = m[1]; o[3] = mb[3];
            o[4] = m[6]; o[5] = m[4]; o[6] = m[5]; o[7] = mb[7];
            o[8] = m[10]; o[9] = m[8]; o[10] = m[9]; o[11] = mb[11];
            if (**(u32 **)(b + 0x10c) & 4) {
                o[0] = o[0] * lbl_802007A4;
                o[4] = o[4] * lbl_802007A4;
                o[8] = o[8] * lbl_802007A4;
            }
            return;
        }
        o[0] = mb[2]; o[1] = mb[0]; o[2] = mb[1]; o[3] = mb[3];
        o[4] = mb[6]; o[5] = mb[4]; o[6] = mb[5]; o[7] = mb[7];
        o[8] = mb[10]; o[9] = mb[8]; o[10] = mb[9]; o[11] = mb[11];
        if (**(u32 **)(b + 0x10c) & 4) {
            scale = 1;
        }
    }
    if (flag != 0) {
        u.x = 0.0f; u.y = 1.0f; u.z = 0.0f;
        if (__fabs(o[4]) > lbl_80200840) {
            t.x = o[2]; t.y = o[6]; t.z = o[10];
            fn_80045ED8_cross(&u, &t, &s);
            fn_80045ED8_norm(&s);
            fn_80045ED8_cross(&s, &u, &t);
            fn_80045ED8_norm(&t);
        } else {
            s.x = o[0]; s.y = o[4]; s.z = o[8];
            fn_80045ED8_cross(&s, &u, &t);
            fn_80045ED8_norm(&t);
            fn_80045ED8_cross(&u, &t, &s);
            fn_80045ED8_norm(&s);
        }
        o[0] = s.x; o[1] = u.x; o[2] = t.x;
        o[4] = s.y; o[5] = u.y; o[6] = t.y;
        o[8] = s.z; o[9] = u.z; o[10] = t.z;
        if (scale != 0) {
            o[0] = o[0] * lbl_802007A4;
            o[4] = o[4] * lbl_802007A4;
            o[8] = o[8] * lbl_802007A4;
        }
    }
}

extern f32 lbl_8020070C;
extern f32 lbl_80200710;
extern f32 lbl_80200750;
extern f32 lbl_80200844;
extern f32 lbl_80200848;
extern f32 lbl_8020084C;
extern f32 lbl_80200850;
extern f32 lbl_80200854;
s32 HSD_CObjAlloc();
void HSD_CObjSetFlags(s32, s32);
void HSD_CObjSetProjectionType(s32, s32);
void HSD_CObjGetViewportf(s32, void *);
void HSD_CObjGetScissor(s32, void *);
void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
void HSD_CObjSetRoll(s32, f32);
void HSD_CObjSetNear(s32, f32);
void HSD_CObjSetFar(s32, f32);
void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
void HSD_CObjSetPerspective(s32, f32, f32);
s32 fn_80046740(void) {
    u8 sp24[12];
    u8 sp14[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, sp14);
    HSD_CObjGetScissor(o, sp24);
    HSD_CObjSetViewportfx4(o, lbl_8020070C, lbl_80200844, lbl_8020070C, lbl_80200848);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_8020070C;
    p[1] = lbl_80200710;
    p[2] = lbl_8020084C;
    HSD_CObjSetEyePosition(o, p);
    p[0] = lbl_8020070C;
    p[1] = lbl_80200710;
    p[2] = lbl_8020070C;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, lbl_8020070C);
    HSD_CObjSetNear(o, lbl_80200750);
    HSD_CObjSetFar(o, lbl_80200850);
    HSD_CObjSetOrtho(o, lbl_8020070C, lbl_80200848, lbl_8020070C, lbl_80200844);
    HSD_CObjSetPerspective(o, lbl_8020084C, lbl_80200854);
    return o;
}

static inline void fn_80046868_ini(u8 *n, s32 id) {
    extern u8 lbl_8020000B;
    extern void fn_800132CC(u8 *);
    void fn_801631CC(void *, u8, s32);
    void GObj_SetupGXLinkMax(void *, void *, s32);
    fn_801631CC(n, lbl_8020000B, id);
    GObj_SetupGXLinkMax(n, fn_800132CC, 0xA);
    *(s32 *)(n + 0x24) = 0x40100401;
    *(s32 *)(n + 0x20) = 0;
}

static inline u8 *fn_80046868_mk(s32 a, s32 b, s32 c) {
    extern s32 fn_80046740(void);
    void *GObj_Create(s32, s32, s32);
    u8 *n = GObj_Create(a, b, c);
    fn_80046868_ini(n, fn_80046740());
    return n;
}

static inline u8 *fn_80046868_get2(void) {
    void *fn_8016317C(s32);
    u8 *h = fn_8016317C(0);
    if (h == NULL) {
        h = fn_80046868_mk(0, 0, 0x80);
    }
    return h;
}

s32 fn_80046868() {
    f32 pad[4];
    return *(s32 *)(fn_80046868_get2() + 0x28);
}

s32 fn_800468F4(s32 unused) {
    extern s32 fn_80006854(f32, f32);
    void *HSD_CObjGetInvViewingMtxPtr(s32);
    void *fn_8016317C(s32);
    f32 pad[8];
    u8 *h = fn_8016317C(0);
    u8 *t;
    if (h == NULL) {
        h = fn_80046868_mk(0, 0, 0x80);
    }
    t = HSD_CObjGetInvViewingMtxPtr(*(s32 *)(h + 0x28));
    return -fn_80006854(*(f32 *)(t + 0x20), *(f32 *)(t + 0x28));
}

f32 fn_80046994(void *arg0) {
    extern s32 fn_80044850(void *, void *, f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLinkMax(void *, void *, s32);
    extern void *fn_8016317C(s32);
    extern void fn_801631CC(void *, u8, s32);
    extern void fn_800132CC(u8 *);
    extern u8 lbl_8020000B;
    f32 a[3];
    f32 b[3];
    f32 pad[12];
    char *r;
    char *t30;
    char *o1;
    char *o2;
    int r1, r2;
    s32 id;

    r = fn_8016317C(0);
    if (r == 0) {
        r = GObj_Create(0, 0, 0x80);
        id = fn_80046740();
        fn_801631CC(r, lbl_8020000B, id);
        GObj_SetupGXLinkMax(r, fn_800132CC, 10);
        *(int *)(r + 0x24) = 0x40100401;
        *(int *)(r + 0x20) = 0;
    }
    o1 = *(char **)((char *)arg0 + 0x84);
    t30 = *(char **)(r + 0x28);
    o2 = *(char **)((char *)arg0 + 0x88);
    r1 = fn_80044850(arg0, o1, a);
    r2 = fn_80044850(arg0, o2, b);
    if (r1 == 0 && r2 == 0) {
        f32 z = lbl_8020070C;
        f32 *p = a;
        char *m = t30 + 0x54;
        a[0] = z;
        a[1] = z;
        a[2] = z;
        PSMTXMultVec(m, p, p);
        return a[2];
    }
    r = t30 + 0x54;
    PSMTXMultVec(r, a, a);
    PSMTXMultVec(r, b, b);
    if (*(u32 *)(o1 + 0x124) & 0x80000000) return b[2];
    if (*(u32 *)(o2 + 0x124) & 0x80000000) return a[2];
    if (a[2] > b[2]) return a[2];
    return b[2];
}
