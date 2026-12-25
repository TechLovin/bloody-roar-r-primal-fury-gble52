/* 0x80042844-0x80046AE8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 lbl_8020070C;
extern f64 lbl_80200728;
extern f64 lbl_80200730;
extern f32 PSVECMag(void *);
extern u32 HSD_Rand();

#define CG(o) M2C_FIELD(padStates, f32 *, o)

#define CGI(o) M2C_FIELD(padStates, u32 *, o)

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct { f32 x, y, z; } Vec_E1D48;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;

static inline void fightCamGetTargetMtx_norm(Vec_E1D48 *v) {
    f32 l = PSVECMag(v);
    if (0.0f != l) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

static inline void fightCamGetTargetMtx_cross(Vec_E1D48 *a, Vec_E1D48 *b, Vec_E1D48 *o) {
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

extern void fightCamShake(s32, s32);

#define F43(o) (*(f32 *)(p + (o)))

#define W43(o) (*(s32 *)(p + (o)))

typedef struct { f32 x, y, z; } V3_455E8;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;
extern f32 PSVECMag(void *);
extern f32 PSVECDistance(f32 *, f32 *);
s32 taskSendAll(s32 n);
typedef struct Fn4463C {
    u32 flags;
    char pad04[0x34];
    f32 eyeHeightScale;
    char pad3C[0xC];
    s32 i48;
} Fn4463C;
extern f32 lbl_80200708;
extern f32 lbl_8020070C;
extern f32 lbl_80200710;
extern f32 lbl_80200714;
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern f32 *sinTable;
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern s16 pauseState[];
extern void PSMTXIdentity(void *);
s32 mathAtan2(f32 x, f32 y);
void vecGetYaw(void *arg0);
void vecGetPitch(void *arg0);
extern f32 *sinTable;
void vecFromAnglesScaled(f32 *out, s32 x, s32 y, f32 scale);
extern f32 *sinTable;
extern s16 dbgOptions[];
s32 taskSendAll(s32 arg0);
s32 dbgPrintf(const char *fmt, ...);
void camGXProc(u8 *arg0);
void PSMTXIdentity(void *);
extern s16 dbgOptions[];
extern u8 padStates[];
extern s32 taskSendAll(s32);
extern f32 PSVECMag(void *);
extern f32 stageGetGroundY(s32);
s32 chrFindOther(s32 a0, s32 arg1);
s32 chrCount(s32 unused);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern f32 PSVECDistance(f32 *, f32 *);
void fightCamInit(s32 *p) {
    f32 *f = (f32 *)p;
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
    f[0xC] = 1.0f;
    f[0xD] = 1.0f;
    f[0xE] = 1.0f;
    f[0xF] = 1.0f;
    p[0x14] = 0;
    f[0x15] = 0.0f;
    f[0x16] = 0.0f;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x25] = 0x438E;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x24] = 0;
    f[0x35] = 0.0f;
    f[0x36] = 0.0f;
    f[0x37] = 0.0f;
    f[0x29] = 0.0f;
    f[0x2A] = 10.0f;
    f[0x2B] = 50.0f;
    f[0x2C] = 0.0f;
    f[0x2D] = 10.0f;
    f[0x2E] = 0.0f;
    f[0x26] = 0.0f;
    f[0x27] = 0.0f;
    f[0x28] = 1.0f;
}

void fn_80042910(void) {

}

void PSVECSubtract(s32, void *, void *);
void PSVECNormalize(void *, void *);
f32 PSVECMag(void *);
void PSVECScale(void *, void *, f32);
s32 chrCount(s32);
s32 chrFindOther(s32, s32);
void fightCamFindTargets(s32 arg0) {
    s32 chrCount(s32);
    s32 chrFindOther(s32, s32);
    s32 *p;
    s32 i;
    *(s32 *)(arg0 + 0x7C) = chrCount(0);
    p = (s32 *)arg0;
    for (i = 0; i < *(s32 *)(arg0 + 0x7C); i++) {
        p[0x21] = chrFindOther(0, i + 1);
        p++;
    }
}

extern f32 __fabsf(f32);

static inline f32 fabsf_80042988(f32 x) {
    return __fabsf(x);
}

static inline f32 sqrt_80042988(f32 d) {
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

void fightCamGetUp(s32 arg0, void *arg1) {
    void PSVECSubtract(s32, void *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVecSR(void *, void *, void *);
    void PSVECNormalize(void *, void *);
    f32 a[3];
    f32 b[3];
    f32 q[3];
    f32 m[12];

    PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), a);
    PSVECNormalize(a, a);
    if (1.0 - fabsf_80042988(a[1]) < 0.0001) {
        b[0] = sqrt_80042988(a[1] * a[1] + a[2] * a[2]);
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        b[1] = sqrt_80042988(a[0] * a[0] + a[2] * a[2]);
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad(m, a, -*(s32 *)(arg0 + 0x40));
    PSMTXMultVecSR(m, b, q);
    PSVECNormalize(q, arg1);
}

void fightCamOrbit(s32 arg0, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    extern V3f fightCamUp;
    f32 acosf(f32);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECSubtract(s32, void *, void *);
    void PSVECScale(void *, void *, f32);
    void PSVECNormalize(void *, void *);
    f32 PSVECMag(void *);
    f32 PSVECDotProduct(void *, void *);
    void PSVECCrossProduct(void *, void *, void *);
    f32 mtx[3][4];
    V3f dir;
    V3f axis;
    V3f up = fightCamUp;
    V3f diff;
    f32 sp14[1];
    f32 angle;
    f32 delta;
    f32 dist;

    if (0.0f != farg0 || 0.0f != farg1) {
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), &dir);
        PSVECNormalize(&dir, &dir);
        angle = 57.29578f * acosf(PSVECDotProduct(&dir, &up));
        delta = 4.0f * farg1;
        if (angle + delta > 179.0f) {
            delta = 179.0f - angle;
        }
        if (angle + delta < 1.0f) {
            delta = 1.0f - angle;
        }
        PSVECCrossProduct(&up, &dir, &axis);
        PSVECNormalize(&axis, &axis);
        PSMTXRotAxisRad(mtx, &axis, 0.01745329238474369f * delta);
        PSMTXMultVec(mtx, &dir, &dir);
        PSVECSubtract(arg0 + 0xB0, (void *)(arg0 + 0xA4), &diff);
        dist = PSVECMag(&diff);
        delta = dist;
        PSMTXRotAxisRad(mtx, &up, 0.01745329238474369f * (4.0f * farg0));
        PSMTXMultVec(mtx, &dir, &dir);
        PSVECScale(&dir, &dir, delta);
        PSVECSubtract(arg0 + 0xB0, &dir, (void *)(arg0 + 0xA4));
    }
}

void fightCamDolly(s32 arg0, f32 farg0, f32 farg1) {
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
        PSVECScale(sp24, sp24, len * (1.0f - (0.1f * farg1)), 0.1f);
        PSVECSubtract(arg0 + 0xB0, sp24, (void *)(arg0 + 0xA4));
    }
}

typedef Vec_E1D48 CamVec;
typedef struct Camera430E8 {
    u32 flags;
    u8 pad4[0x2C];
    f32 unk30;
    f32 distScale;
    f32 eyeHeightScale;
    f32 atHeightScale;
    s32 roll;
    s32 unk44;
    s32 angle;
    s32 angleSpeed;
    u8 pad50[0x34];
    char *target1;
    char *target2;
    u8 pad8C[8];
    s32 fov;
    CamVec side;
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

#define CAM_PADS ((CamPad *)padStates)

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
    fightCamGetUp((s32)cam, &up);
    PSVECCrossProduct(&up, &dir, right);
    PSVECNormalize(right, right);
}

/* Field of view in radians. */
static inline f32 camGetFovRad(Camera430E8 *cam) {
    return 0.017453292f * (0.0054931640625f * (f32)(cam->fov / 2));
}

static s32 camDegToAngle(f32 deg) {
    return (s32)(182.04444885253906f * deg);
}

/* Widen the field of view by deg degrees, within limits. */
static void camAddFov(Camera430E8 *cam, f32 deg) {
    cam->fov += camDegToAngle(deg) * 2;
    if (cam->fov < 0x444) {
        cam->fov = 0x444;
    }
    if (cam->fov > 0xE38E) {
        cam->fov = 0xE38E;
    }
}

static void camZoom(Camera430E8 *cam, f32 amount) {
    if (0.0f != amount) {
        camAddFov(cam, 0.5f * -amount);
    }
}

/* Move the eye and the point looked at sideways and up. */
void fightCamPan(Camera430E8 *cam, f32 x, f32 y) {
    void PSVECAdd(void *, void *, void *);
    f32 tanf(f32);
    CamVec right;
    CamVec up;
    f32 dist;
    f32 scale;
    if (0.0f != x || 0.0f != y) {
        camGetRight(cam, &right);
        fightCamGetUp((s32)cam, &up);
        dist = camGetDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(0.017453292f * (0.0054931640625f * (f32)(cam->fov / 2)) / 2.0f)));
        PSVECScale(&right, &right, scale * -x);
        PSVECScale(&up, &up, scale * y);
        PSVECAdd(&cam->at, &right, &cam->at);
        PSVECAdd(&cam->at, &up, &cam->at);
        PSVECAdd(&cam->eye, &right, &cam->eye);
        PSVECAdd(&cam->eye, &up, &cam->eye);
    }
}

/* Move the eye towards the point looked at. */
static inline void camDolly(Camera430E8 *cam, f32 amount) {
    CamVec dir;
    f32 dist;
    if (0.0f != amount) {
        camGetDir(cam, &dir);
        dist = camGetDistance(cam);
        PSVECScale(&dir, &dir, dist * (1.0f - 0.1f * amount));
        PSVECSubtract((s32)&cam->at, &dir, &cam->eye);
    }
}

/* Move the eye and the point looked at sideways and up. */
static inline void camPan(Camera430E8 *cam, f32 x, f32 y) {
    void PSVECAdd(void *, void *, void *);
    f32 tanf(f32);
    CamVec right;
    CamVec up;
    f32 dist;
    f32 scale;
    if (0.0f != x || 0.0f != y) {
        camGetRight(cam, &right);
        fightCamGetUp((s32)cam, &up);
        dist = camGetDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(camGetFovRad(cam) / 2.0f)));
        PSVECScale(&right, &right, scale * -x);
        PSVECScale(&up, &up, scale * y);
        PSVECAdd(&cam->at, &right, &cam->at);
        PSVECAdd(&cam->at, &up, &cam->at);
        PSVECAdd(&cam->eye, &right, &cam->eye);
        PSVECAdd(&cam->eye, &up, &cam->eye);
    }
}

void fightCamDebugMove(Camera430E8 *cam) {
    void fightCamOrbit(s32, f32, f32);

    if (!(cam->flags & 0x20)) {
        camZoom(cam, CAM_PADS[1].stickY);
    } else {
        f32 x, y;
        u32 buttons;
        fightCamOrbit((s32)cam, CAM_PADS[1].stickX, CAM_PADS[1].stickY);
        camDolly(cam, CAM_PADS[1].triggerR - CAM_PADS[1].triggerL);
        y = x = 0.0f;
        buttons = CAM_PADS[1].buttons;
        if (buttons & 8) y += 0.5;
        if (buttons & 4) y -= 0.5;
        if (buttons & 1) x -= 0.5;
        if (buttons & 2) x += 0.5;
        camPan(cam, x, y);
    }
    {
        f32 x, y;
        u32 buttons;
        fightCamOrbit((s32)cam, CAM_PADS[0].stickX, CAM_PADS[0].stickY);
        camDolly(cam, CAM_PADS[0].triggerR - CAM_PADS[0].triggerL);
        y = x = 0.0f;
        buttons = CAM_PADS[0].buttons;
        if (buttons & 8) y += 0.5;
        if (buttons & 4) y -= 0.5;
        if (buttons & 1) x -= 0.5;
        if (buttons & 2) x += 0.5;
        camPan(cam, x, y);
    }
}
static inline void camVecSub(CamVec *out, CamVec *a, CamVec *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void camVecAdd(CamVec *out, CamVec *a, CamVec *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void camVecScale(CamVec *out, CamVec *a, f32 s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static inline void camVecScaleInt(CamVec *out, CamVec *a, s32 s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static inline void camVecLerp(CamVec *out, CamVec *a, CamVec *b, f32 u)
{
    out->x = u * (a->x - b->x) + b->x;
    out->y = u * (a->y - b->y) + b->y;
    out->z = u * (a->z - b->z) + b->z;
}

void fightCamInterp(f32 *out, f32 *a, f32 *b, s32 t0, s32 t1, s32 mode, s32 t)
{
    f32 u;
    f32 delta[3];
    f32 mid[3];
    f32 v[3];
    f32 tmp[3];
    s32 half;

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
    case 0:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -1:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -2:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -3:
        u = (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -4:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -5:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    case -6:
        u = 1.0 - (f32)(t1 - t) / (f32)(t1 - t0);
        u = u * u;
        u = u * u;
        u = u * u;
        camVecLerp((CamVec *)out, (CamVec *)a, (CamVec *)b, u);
        return;
    }
    half = (t1 + t0) / 2;
    camVecSub((CamVec *)delta, (CamVec *)b, (CamVec *)a);
    camVecScale((CamVec *)delta, (CamVec *)delta, 0.5f);
    camVecAdd((CamVec *)mid, (CamVec *)b, (CamVec *)a);
    camVecScale((CamVec *)mid, (CamVec *)mid, 0.5f);
    camVecScale((CamVec *)v, (CamVec *)delta, 1.0f / (f32)(mode * ((t1 - t0) / 2 * 2 - mode)));
    if (t < t0 + mode) {
        camVecScaleInt((CamVec *)out, (CamVec *)v, (t - t0) * (t - t0));
        camVecAdd((CamVec *)out, (CamVec *)out, (CamVec *)a);
    } else if (t < t1 - mode) {
        camVecScaleInt((CamVec *)tmp, (CamVec *)v, mode * 2);
        camVecScaleInt((CamVec *)out, (CamVec *)tmp, t - half);
        camVecAdd((CamVec *)out, (CamVec *)out, (CamVec *)mid);
    } else if (t < t1) {
        camVecScaleInt((CamVec *)out, (CamVec *)v, -((t - t1) * (t - t1)));
        camVecAdd((CamVec *)out, (CamVec *)out, (CamVec *)b);
    }
}

void fightCamUpdateScript(char *p) {
    extern void fightCamGetTargetMtx(void *, s32, s32, s32, s32);
    extern void fightCamInterp(void *, void *, void *, s32, s32, s32, s32);
    extern void PSMTXMultVec(void *, void *, void *);
    extern f32 lbl_80200754;
    if (W43(0x50) & 0x100) {
        fightCamGetTargetMtx(p + 0x164, W43(0x24), W43(0x1c), W43(0x20), 1);
    } else {
        fightCamGetTargetMtx(p + 0x164, W43(0x24), W43(0x1c), W43(0x20), 0);
    }
    if (W43(0x50) & 1) {
        if (W43(0x50) & 0x800) {
            W43(0x50) &= ~0x800;
            vecFromAnglesScaled((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x12c)), (s32)(lbl_80200754 * F43(0x128)), F43(0x130));
            if (W43(0x50) & 8) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xe0);
            } else {
                F43(0xe0) = F43(0x170) + F43(0x158);
                F43(0xe4) = F43(0x180) + F43(0x15c);
                F43(0xe8) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 4) {
            vecFromAnglesScaled((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x114)), (s32)(lbl_80200754 * F43(0x110)), F43(0x118));
            if (W43(0x50) & 8) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xf8);
            } else {
                F43(0xf8) = F43(0x170) + F43(0x158);
                F43(0xfc) = F43(0x180) + F43(0x15c);
                F43(0x100) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 2) {
            fightCamInterp(p + 0xa4, p + 0xe0, p + 0xf8, W43(0x5c), W43(0x64), W43(0x6c), W43(0x74));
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
            vecFromAnglesScaled((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x138)), (s32)(lbl_80200754 * F43(0x134)), F43(0x13c));
            if (W43(0x50) & 0x80) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0xec);
            } else {
                F43(0xec) = F43(0x170) + F43(0x158);
                F43(0xf0) = F43(0x180) + F43(0x15c);
                F43(0xf4) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 0x40) {
            vecFromAnglesScaled((f32 *)(p + 0x158), (s32)(lbl_80200754 * F43(0x120)), (s32)(lbl_80200754 * F43(0x11c)), F43(0x124));
            if (W43(0x50) & 0x80) {
                PSMTXMultVec(p + 0x164, p + 0x158, p + 0x104);
            } else {
                F43(0x104) = F43(0x170) + F43(0x158);
                F43(0x108) = F43(0x180) + F43(0x15c);
                F43(0x10c) = F43(0x190) + F43(0x160);
            }
        }
        if (W43(0x50) & 0x20) {
            fightCamInterp(p + 0xb0, p + 0xec, p + 0x104, W43(0x60), W43(0x68), W43(0x70), W43(0x78));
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

typedef struct CamDebug {
    s32 no;
    u8 pad4[0x18];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x2C];
    u32 flags;
    u8 pad54[0x40];
    s32 fov;
    u8 pad98[0xC];
    CamVec eye;
    CamVec at;
    u8 padBC[0x24];
    CamVec eyeStart;
    CamVec atStart;
    CamVec eyeEnd;
    CamVec atEnd;
    CamVec eyeAngle;
    CamVec atAngle;
    u8 pad128[0x3C];
    f32 mtx[3][4];
} CamDebug;

/* Print the direction and distance of a point seen from the camera's matrix. */
static inline void camPrintDir(CamDebug *cam, CamVec *v, char *fmt) {
    extern s32 vecGetYaw(void *);
    extern s32 vecGetPitch(void *);
    extern void PSMTXTranspose(void *, void *);
    extern void PSMTXMultVecSR(void *, void *, void *);
    CamVec d;
    f32 inv[3][4];
    f32 len;
    s32 y, x;
    d.x = v->x - cam->mtx[0][3];
    d.y = v->y - cam->mtx[1][3];
    d.z = v->z - cam->mtx[2][3];
    len = PSVECMag(&d);
    fightCamGetTargetMtx_norm(&d);
    if (cam->flags & 8) {
        PSMTXTranspose(cam->mtx, inv);
        PSMTXMultVecSR(inv, &d, &d);
    }
    y = vecGetPitch(&d);
    x = vecGetYaw(&d);
    dbgPrintf(fmt, -(0.0054931640625f * y), -(0.0054931640625f * x), 10.0f * len);
}

void fightCamDebugDraw(CamDebug *cam, s32 arg1) {
    extern char jumptable_8017F3D0[];
    extern void dbgDrawAxes(void *, void *, f32);
    extern void primAddLine(f32 *, f32 *, s32, s32, s8, s32);
    char *s = jumptable_8017F3D0;
    f32 a[3];
    f32 b[3];
    dbgPrintf(s + 0x1C, cam->unk1C, cam->unk20);
    dbgDrawAxes(0, cam->mtx, 5.0f);
    if (cam->flags & 1) {
        a[0] = ((f32 *)&cam->eyeStart)[0]; a[1] = ((f32 *)&cam->eyeStart)[1]; a[2] = ((f32 *)&cam->eyeStart)[2];
        b[0] = ((f32 *)&cam->eyeEnd)[0]; b[1] = ((f32 *)&cam->eyeEnd)[1]; b[2] = ((f32 *)&cam->eyeEnd)[2];
        primAddLine(a, b, -1, -1, 6, 0x17);
        a[0] = ((f32 *)&cam->eyeStart)[0]; a[1] = ((f32 *)&cam->eyeStart)[1]; a[2] = ((f32 *)&cam->eyeStart)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        a[0] = ((f32 *)&cam->eyeEnd)[0]; a[1] = ((f32 *)&cam->eyeEnd)[1]; a[2] = ((f32 *)&cam->eyeEnd)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        dbgPrintf(s + 0x28, -cam->eyeAngle.x, -cam->eyeAngle.y, 10.0f * cam->eyeAngle.z);
        camPrintDir(cam, &cam->eye, s + 0x4C);
    }
    if (cam->flags & 0x10) {
        a[0] = ((f32 *)&cam->atEnd)[0]; a[1] = ((f32 *)&cam->atEnd)[1]; a[2] = ((f32 *)&cam->atEnd)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        a[0] = ((f32 *)&cam->at)[0]; a[1] = ((f32 *)&cam->at)[1]; a[2] = ((f32 *)&cam->at)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        dbgPrintf(s + 0x70, -cam->atAngle.x, -cam->atAngle.y, 10.0f * cam->atAngle.z);
        camPrintDir(cam, &cam->at, s + 0x4C);
    }
    dbgPrintf(s + 0x94, cam->no);
    dbgPrintf(s + 0xA0, 0.0054931640625f * cam->fov);
}

s32 fightCamCheckTargets(Fn4463C *a, char *b, char *c) {
    extern void fightCamReset(void *, s32);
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
        if (!(a->flags & 0x600) && lbl_80200708 == a->eyeHeightScale && a->i48 == 0 && !(a->flags & 0x100)) {
            a->flags |= 0x110;
            if ((*(u32 *)(b + 0x124) & 0x40000) || (*(u32 *)(c + 0x124) & 0x40000)) {
                if ((HSD_Rand() >> 8) & 1) {
                    a->eyeHeightScale = 0.8f;
                } else {
                    a->eyeHeightScale = 1.25f;
                }
            } else if ((HSD_Rand() >> 8) & 1) {
                a->eyeHeightScale = 0.5f;
            } else {
                a->eyeHeightScale = 2.0f;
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
            fightCamReset(a, 0);
            a->eyeHeightScale = lbl_80200708;
            a->i48 = 0;
        }
    }
    return 1;
}

static inline void camVecSet(CamVec *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void camVecCopy(CamVec *out, CamVec *a) {
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* World position of a joint: the translation column of its matrix. */
static inline void camJointPos(CamVec *out, char *joint) {
    f32 *m = (f32 *)(joint + 0x44);
    out->x = m[3];
    out->y = m[7];
    out->z = m[11];
}

/* The character's body joint. */
static inline char *camCharJoint(char *chr) {
    return *(char **)(*(char **)(*(char **)(chr + 0x108) + 0x38) + 0x2C4);
}

/* World position of a character's body joint. */
static inline void camCharPos(CamVec *out, char *chr) {
    char *joint = camCharJoint(chr);
    camJointPos(out, joint);
}

s32 fightCamGetTargetPos(s32 *arg0, void *arg1, f32 *arg2) {
    char *o = (char *)arg1;
    f32 v[3];
    camVecSet((CamVec *)arg2, 0.0f, 10.0f, 0.0f);
    if (o == NULL) {
        return 0;
    }
    if (*(void **)(o + 0x108) == NULL) {
        return 0;
    }
    if (*arg0 & 0x200000) {
        camVecCopy((CamVec *)arg2, (CamVec *)(o + 0x17C));
        arg2[1] = 10.0 + *(f32 *)(o + 0x154);
        return 1;
    }
    arg2[1] = 10.0 + *(f32 *)(o + 0x154);
    camCharPos((CamVec *)v, o);
    if (*(u32 *)(o + 0x120) & 0x40100000) {
        camVecCopy((CamVec *)arg2, (CamVec *)v);
        if (arg2[1] < 10.0 + *(f32 *)(o + 0x154)) {
            arg2[1] = 10.0 + *(f32 *)(o + 0x154);
        }
    } else if (*(u32 *)(o + 0x124) & 0x40000) {
        camVecCopy((CamVec *)arg2, (CamVec *)v);
        if (arg2[1] < 10.0 + *(f32 *)(o + 0x154)) {
            arg2[1] = 10.0 + *(f32 *)(o + 0x154);
        }
    } else {
        camVecCopy((CamVec *)arg2, (CamVec *)(o + 0x17C));
        arg2[1] = 10.0 + *(f32 *)(o + 0x154);
    }
    return 1;
}

static inline void camVecCross(CamVec *out, CamVec *a, CamVec *b) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Rotation about the y axis; a full turn is 0x10000. */
static inline void camMtxRotY(f32 *mtx, s32 angle) {
    void PSMTXRotTrig(void *, s32, f32, f32);
    s32 i = (angle + 2) >> 2;
    PSMTXRotTrig(mtx, 'Y', sinTable[i & 0x3FFF], sinTable[(i + 0x1000) & 0x3FFF]);
}

static inline f32 camVecLength(CamVec *v) {
    f32 len = PSVECMag(v);
    return len;
}

static inline f32 camVecDot(CamVec *a, CamVec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 camAbs(f32 x) {
    return __fabsf(x);
}

void fightCamUpdate(Camera430E8 *cam) {
    void PSMTXMultVec(void *, void *, void *);
    f64 eyeY;
    f32 a[3];
    f32 b[3];
    f32 mid[3];
    f32 d[3];
    f32 up[3];
    f32 dir[3];
    f32 mtx[12];
    char *o1 = cam->target1;
    char *o2 = cam->target2;
    f32 base = stageGetGroundY(0);
    s32 r1, r2;
    f32 dist, low, height;
    f32 len0, len, k;
    s32 angle;

    if (o1 != NULL && base < *(f32 *)(o1 + 0x154)) {
        base = *(f32 *)(o1 + 0x154);
    }
    if (o2 != NULL && base < *(f32 *)(o2 + 0x154)) {
        base = *(f32 *)(o2 + 0x154);
    }
    fightCamCheckTargets((Fn4463C *)cam, o1, o2);
    r1 = fightCamGetTargetPos((s32 *)cam, o1, a);
    r2 = fightCamGetTargetPos((s32 *)cam, o2, b);
    if (r1 == 0 && r2 == 0) {
        return;
    }
    if (a[1] >= base || b[1] >= base) {
        if (a[1] < base) {
            a[1] = base;
        }
        if (b[1] < base) {
            b[1] = base;
        }
    }
    if (cam->flags & 0x200) {
        camVecLerp((CamVec *)mid, (CamVec *)a, (CamVec *)b, 0.7f);
    } else if (cam->flags & 0x20000) {
        camVecLerp((CamVec *)mid, (CamVec *)a, (CamVec *)b, 0.95f);
    } else if (cam->flags & 0x400) {
        camVecLerp((CamVec *)mid, (CamVec *)a, (CamVec *)b, 0.3f);
    } else if (cam->flags & 0x40000) {
        camVecLerp((CamVec *)mid, (CamVec *)a, (CamVec *)b, 0.05f);
    } else {
        camVecLerp((CamVec *)mid, (CamVec *)a, (CamVec *)b, 0.5f);
    }
    camVecCopy(&cam->at, (CamVec *)mid);
    camVecSet((CamVec *)up, 0.0f, 1.0f, 0.0f);
    camVecSub((CamVec *)d, (CamVec *)a, (CamVec *)b);
    d[1] = 0.0f;
    dist = camVecLength((CamVec *)d);
    low = a[1] < b[1] ? a[1] - base : b[1] - base;
    height = camAbs(a[1] - b[1]);
    if (cam->flags & 0x60000) {
        if (dist > 50.0) {
            dist = 50.0f;
        }
        if (height > 50.0) {
            height = 50.0f;
        }
    }
    if (low > 50.0) {
        low = 50.0f;
    }
    if (dist < 5.0 || (cam->flags & 0x100)) {
        camVecSub((CamVec *)d, (CamVec *)a, (CamVec *)b);
        fightCamGetTargetMtx_norm((CamVec *)d);
        camVecCopy((CamVec *)dir, &cam->side);
    } else {
        camVecSub((CamVec *)d, (CamVec *)a, (CamVec *)b);
        fightCamGetTargetMtx_norm((CamVec *)d);
        camVecCross((CamVec *)dir, (CamVec *)up, (CamVec *)d);
        fightCamGetTargetMtx_norm((CamVec *)dir);
        if (camVecDot(&cam->side, (CamVec *)dir) < 0.2f) {
            cam->flags ^= 0x40;
        }
    }
    camVecCopy(&cam->side, (CamVec *)dir);
    if (cam->flags & 0x40) {
        camVecScale((CamVec *)dir, (CamVec *)dir, -1.0f);
    }
    angle = cam->angle;
    if (cam->flags & 0x40200) {
        if (!(cam->flags & 0x800)) {
            angle = 0x2AAA;
        } else {
            angle = 0x5555;
        }
    }
    if (cam->flags & 0x20400) {
        if (!(cam->flags & 0x800)) {
            angle = -0x2AAA;
        } else {
            angle = -0x5555;
        }
    }
    if (angle != 0) {
        camMtxRotY(mtx, angle);
        PSMTXMultVec(mtx, dir, dir);
    }
    if (pauseState[0] == 0 && cam->angleSpeed != 0) {
        cam->angle += cam->angleSpeed;
    }
    len = dist;
    if (dist < 17.0) {
        len = 17.0f;
    }
    if (len < 8.0 + height) {
        len = 8.0 + height;
    }
    if (low > 15.0 && dist < 40.0) {
        len = 1.1f * len;
    }
    len0 = len;
    k = 1.6f / (120.0 - 17.0) * (120.0 - len);
    if (k < 1.0f) {
        k = 1.0f;
    }
    len *= k;
    len *= cam->unk30;
    if (cam->flags & 0x600) {
        len *= cam->distScale;
    }
    camVecScale((CamVec *)dir, (CamVec *)dir, len);
    camVecAdd(&cam->eye, (CamVec *)dir, (CamVec *)mid);
    if (cam->flags & 0x60000) {
        len0 *= 0.6;
    }
    if (len0 > 17.0) {
        f64 over = len0 - 17.0;
        f32 eyeUp = 0.65f * over;
        f32 atUp = 0.15f * over;
        if (cam->flags & 0x600) {
            eyeUp *= 0.5;
            atUp *= 0.5;
        }
        cam->eye.y += eyeUp;
        cam->at.y += atUp;
    }
    if ((cam->flags & 0x100000) && !(cam->flags & 0x60000) && height > 5.0) {
        height = 2.0 * (height - 5.0);
        cam->eye.y += height;
    }
    eyeY = cam->eyeHeightScale * (cam->eye.y - base) + base;
    cam->eye.y = eyeY;
    cam->at.y = cam->atHeightScale * (cam->at.y - base) + base;
}

void fightCamReset(Camera430E8 *cam, s32 arg1) {
    f32 z, y, x;
    f32 a[3];
    f32 b[3];
    f32 d[3];
    f32 up[3];
    f32 side[3];
    f32 dir[3];
    char *o1;
    char *o2;
    s32 r1, r2;

    if (arg1 == 0) {
        cam->flags &= ~8;
    }
    o1 = cam->target1;
    o2 = cam->target2;
    r1 = fightCamGetTargetPos((s32 *)cam, o1, a);
    r2 = fightCamGetTargetPos((s32 *)cam, o2, b);
    if (r1 != 0 || r2 != 0) {
        camVecSet((CamVec *)up, 0.0f, 1.0f, 0.0f);
        x = a[0];
        x -= b[0];
        y = a[1] - b[1];
        ((CamVec *)d)->x = x;
        ((CamVec *)d)->y = y;
        z = a[2] - b[2];
        ((CamVec *)d)->z = z;
        fightCamGetTargetMtx_norm((CamVec *)d);
        camVecCross((CamVec *)side, (CamVec *)up, (CamVec *)d);
        fightCamGetTargetMtx_norm((CamVec *)side);
        camVecCopy(&cam->side, (CamVec *)side);
        camVecSub((CamVec *)dir, &cam->eye, &cam->at);
        fightCamGetTargetMtx_norm((CamVec *)dir);
        if (camVecDot((CamVec *)side, (CamVec *)dir) >= 0.0f) {
            cam->flags &= ~0x40;
        } else {
            cam->flags |= 0x40;
        }
        if (cam->flags & 0x80) {
            cam->flags &= ~0x40;
        }
    }
}

void fightCamSetMode(void *arg0, s32 arg1) {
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

void fightCamRun(s32 *p, s32 arg1) {
    extern void fightCamDebugMove(void *, s32);
    extern void fightCamUpdateScript(void *, s32);
    extern void fightCamDebugDraw(void *, s32);
    extern void fightCamUpdate(void *, s32);
    extern void fightCamReset(void *, s32);
    extern u8 padStates[];
    extern s16 dbgOptions[];
    extern s16 pauseState[];
    if (dbgOptions[0] >= 3) {
        switch (p[1]) {
        case 2:
            fightCamDebugDraw(p, arg1);
            break;
        case 0:
        case 1:
        case 3:
            break;
        }
    }
    if (dbgOptions[0] != 0) {
        if (*(u32 *)(padStates + 0x68) & 0x10) {
            p[0] ^= 0x20;
        }
        if (pauseState[0] == 0xF || (p[0] & 0x20)) {
            fightCamReset(p, 1);
            fightCamDebugMove(p, arg1);
            return;
        }
    }
    if (pauseState[0] == 0) {
        if (p[2] == 0 || (p[0] & 0x80)) {
            p[2]++;
            switch (p[1]) {
            case 3:
                fightCamReset(p, 0);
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
            fightCamDebugMove(p, arg1);
            break;
        case 2:
            fightCamUpdateScript(p, arg1);
            break;
        case 3:
            fightCamUpdate(p, arg1);
            break;
        }
    }
}

void fightCamApply(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    void HSD_CObjGetInterest(void *, V3_455E8 *);
    void HSD_CObjSetInterest(void *, V3_455E8 *);
    void HSD_CObjGetEyePosition(void *, V3_455E8 *);
    void HSD_CObjSetEyePosition(void *, V3_455E8 *);
    f32 HSD_CObjGetRoll(void *);
    void HSD_CObjSetRoll(void *, f32);
    f32 HSD_CObjGetFov(void *);
    void HSD_CObjSetFov(void *, f32);
    f32 t;
    V3_455E8 *dp;
    V3_455E8 b, a, d;

    dp = &d;
    HSD_CObjGetEyePosition(arg0, &a);
    dp->x = ((V3_455E8 *)arg1)->x - a.x;
    dp->y = ((V3_455E8 *)arg1)->y - a.y;
    dp->z = ((V3_455E8 *)arg1)->z - a.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    a.x += dp->x;
    a.y += dp->y;
    a.z += dp->z;
    HSD_CObjGetInterest(arg0, &b);
    dp->x = ((V3_455E8 *)arg2)->x - b.x;
    dp->y = ((V3_455E8 *)arg2)->y - b.y;
    dp->z = ((V3_455E8 *)arg2)->z - b.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    b.x += dp->x;
    b.y += dp->y;
    b.z += dp->z;
    if (a.x == b.x && a.y == b.y && a.z == b.z) {
        a.y += 0.010000000149011612;
    }
    HSD_CObjSetEyePosition(arg0, &a);
    HSD_CObjSetInterest(arg0, &b);
    t = HSD_CObjGetRoll(arg0);
    HSD_CObjSetRoll(arg0, farg0 * (9.58738019107841e-05f * arg3 - t) + t);
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, farg0 * (0.0054931640625f * (arg4 / 2) - t) + t);
}

void fightCamApplyZoom(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    void HSD_CObjGetInterest(void *, V3_455E8 *);
    void HSD_CObjSetInterest(void *, V3_455E8 *);
    void HSD_CObjGetEyePosition(void *, V3_455E8 *);
    void HSD_CObjSetEyePosition(void *, V3_455E8 *);
    f32 HSD_CObjGetRoll(void *);
    void HSD_CObjSetRoll(void *, f32);
    f32 HSD_CObjGetFov(void *);
    void HSD_CObjSetFov(void *, f32);
    f32 t;
    f32 dist;
    f32 r;
    V3_455E8 *dp;
    V3_455E8 b, a, d;

    dp = &d;
    HSD_CObjGetEyePosition(arg0, &a);
    dp->x = ((V3_455E8 *)arg1)->x - a.x;
    dp->y = ((V3_455E8 *)arg1)->y - a.y;
    dp->z = ((V3_455E8 *)arg1)->z - a.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    a.x += dp->x;
    a.y += dp->y;
    a.z += dp->z;
    HSD_CObjGetInterest(arg0, &b);
    dp->x = ((V3_455E8 *)arg2)->x - b.x;
    dp->y = ((V3_455E8 *)arg2)->y - b.y;
    dp->z = ((V3_455E8 *)arg2)->z - b.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    b.x += dp->x;
    b.y += dp->y;
    b.z += dp->z;
    if (a.x == b.x && a.y == b.y && a.z == b.z) {
        a.y += 0.010000000149011612;
    }
    HSD_CObjSetEyePosition(arg0, &a);
    HSD_CObjSetInterest(arg0, &b);
    t = HSD_CObjGetRoll(arg0);
    HSD_CObjSetRoll(arg0, farg0 * (9.58738019107841e-05f * arg3 - t) + t);
    dist = PSVECDistance((f32 *)arg1, (f32 *)arg2);
    if (dist > 45.0) {
        arg4 = 0x471C;
    } else {
        r = (dist - 15.0) / 30.0;
        if (r < 0.0001f) {
            r = 0.0001f;
        }
        arg4 = 14564.0f * r + 3640.0f;
    }
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, farg0 * (0.0054931640625f * (arg4 / 2) - t) + t);
}

extern f32 lbl_80200834;
void fightCamApply(void *, void *, void *, s32, s32, f32);
void fightCamApplyZoom(void *, void *, void *, s32, s32, f32);
s32 HSD_CObjMtxIsDirty(void *);
void HSD_CObjSetupViewingMtx(void *);
void fightCamApplyAll(char *p, char *q) {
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
        fightCamApplyZoom(q, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    } else {
        fightCamApply(q, p + 0xA4, p + 0xB0, *(s32 *)(p + 0x40), *(s32 *)(p + 0x94), f);
    }
    HSD_CObjMtxIsDirty(q);
    HSD_CObjSetupViewingMtx(q);
    if (*(s32 *)(p + 0x2C) == 0) {
        *(s32 *)(p + 0x2C) = *(s32 *)(p + 0x28);
        *(f32 *)(p + 0xD4) = *(f32 *)(p + 0xD4) * (s = -0.8f);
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
extern s32 camGetAngleY();
extern s32 camGetCObj();
extern f32 HSD_CObjGetFov();
extern void *HSD_CObjGetViewingMtxPtr();
extern void *HSD_CObjGetInvViewingMtxPtr();

#pragma push
#pragma opt_common_subs off
void fightCamPrint(u8 *arg0) {
    char *s = jumptable_8017F3D0;
    if (arg0 != NULL) {
        s32 h;
        f32 f;
        f32 *p;
        dbgPrintf(s + 0xAC, *(s32 *)(arg0 + 0), *(s32 *)(arg0 + 4), *(s32 *)(arg0 + 8), *(s32 *)(arg0 + 0x10), *(s32 *)(arg0 + 0x14), *(s32 *)(arg0 + 0x1C), *(s32 *)(arg0 + 0x20));
        dbgPrintf(s + 0xDC, *(s32 *)(arg0 + 0x50), *(f32 *)(arg0 + 0x58), *(f32 *)(arg0 + 0x54), lbl_80200764 * *(s32 *)(arg0 + 0x94), lbl_80200764 * camGetAngleY(0));
        dbgPrintf(s + 0x110, *(f32 *)(arg0 + 0xA4), *(f32 *)(arg0 + 0xA8), *(f32 *)(arg0 + 0xAC));
        dbgPrintf(s + 0x128, *(f32 *)(arg0 + 0xB0), *(f32 *)(arg0 + 0xB4), *(f32 *)(arg0 + 0xB8));
        h = camGetCObj(0);
        f = HSD_CObjGetFov();
        dbgPrintf(s + 0x140);
        p = HSD_CObjGetViewingMtxPtr(h);
        dbgPrintf(s + 0x14C, p[0], p[1], p[2], p[3]);
        dbgPrintf(s + 0x14C, p[4], p[5], p[6], p[7]);
        dbgPrintf(s + 0x14C, p[8], p[9], p[10], p[11]);
        dbgPrintf(s + 0x168);
        p = HSD_CObjGetInvViewingMtxPtr(h);
        dbgPrintf(s + 0x14C, p[0], p[1], p[2], p[3]);
        dbgPrintf(s + 0x14C, p[4], p[5], p[6], p[7]);
        dbgPrintf(s + 0x14C, p[8], p[9], p[10], p[11]);
        dbgPrintf(s + 0x178, f);
    }
}
#pragma pop

void fightCamShake(s32 arg0, s32 arg1) {
    extern void taskSendAll(s32);
    extern f32 lbl_8020070C;
    extern f64 lbl_80200838;
    s32 v = arg0;
    f32 z;
    f32 *p;
    M2C_FIELD(sysWork, s32 *, 0x60) = 2;
    if (arg1 < 0) {
        M2C_FIELD(sysWork, s32 *, 0x64) = 2;
        if (v >= 0x320) {
            v = 0x320;
        }
        z = lbl_8020070C;
        p = (f32 *)(sysWork + 0xF60);
        p[0] = z;
        p[1] = 0.1 * (f32) (v / 48);
        p[2] = z;
    } else {
        M2C_FIELD(sysWork, s32 *, 0x64) = 1;
        M2C_FIELD(sysWork, f32 *, 0xF60) = 0.1 * (f32) (arg0 / 3);
        z = lbl_8020070C;
        M2C_FIELD(sysWork, f32 *, 0xF64) = z;
        M2C_FIELD(sysWork, f32 *, 0xF68) = z;
    }
    taskSendAll(0x400);
}

typedef struct CamJObj {
    u8 pad0[0x44];
    f32 mtx[12];
} CamJObj;
typedef struct CamJoint {
    u8 pad0[0xA8];
    CamJObj *jobj;
    u8 padAC[8];
} CamJoint;
typedef struct CamModel {
    u8 pad0[0x24];
    s16 *count;
    u8 pad28[0x10];
    CamJoint *joints;
} CamModel;
typedef struct CamTarget {
    u8 pad0[0x38];
    struct CamTarget *other;
    u8 pad3C[0xCC];
    CamModel *model;
    u32 *flags;
} CamTarget;

/* Joint index, or -1 when the model doesn't have that joint. */
static inline s32 camCheckJoint(CamModel *model, s32 idx) {
    s16 *count = model->count;
    if (count == NULL) {
        return -1;
    }
    if (*count <= 0) {
        return -1;
    }
    if (idx >= *count) {
        return -1;
    }
    return idx;
}

static inline f32 *camJointMtx(CamJoint *joint) {
    return joint->jobj->mtx;
}

static inline CamJoint *camJointAt(CamJoint *joint, s32 idx) {
    joint += idx;
    return joint;
}

static inline void camVecNormalize(CamVec *v) {
    f32 len = PSVECMag(v);
    if (0.0f != len) {
        camVecScale(v, v, 1.0f / len);
    }
}

/* Joint axes are stored y, z, x. */
static inline void camCopyJointMtx(f32 *out, f32 *m, f32 *pos) {
    out[0] = m[2]; out[1] = m[0]; out[2] = m[1]; out[3] = pos[3];
    out[4] = m[6]; out[5] = m[4]; out[6] = m[5]; out[7] = pos[7];
    out[8] = m[10]; out[9] = m[8]; out[10] = m[9]; out[11] = pos[11];
}

static inline void camFlipMtx(f32 *m) {
    m[0] *= -1.0f;
    m[4] *= -1.0f;
    m[8] *= -1.0f;
}

static inline void camSetMtxAxes(f32 *m, CamVec *x, CamVec *y, CamVec *z) {
    m[0] = x->x; m[1] = y->x; m[2] = z->x;
    m[4] = x->y; m[5] = y->y; m[6] = z->y;
    m[8] = x->z; m[9] = y->z; m[10] = z->z;
}

void fightCamGetTargetMtx(f32 *out, CamTarget *a, s32 ia, s32 ib, s32 flag) {
    s32 ra = -1;
    s32 rb = -1;
    f32 *ma;
    f32 *mb;
    CamTarget *b;
    s32 flip = 0;
    f32 x[3];
    f32 y[3];
    f32 z[3];

    if (ia < 0 && ib < 0) {
        PSMTXIdentity(out);
        out[7] = stageGetGroundY(0);
        return;
    }
    b = a->other;
    if (a != NULL && ia >= 0) {
        ia = camCheckJoint(a->model, ia);
        ma = camJointAt(a->model->joints, ia)->jobj->mtx;
        ra = ia;
    }
    if (b != NULL && ib >= 0) {
        ib = camCheckJoint(b->model, ib);
        mb = camJointAt(b->model->joints, ib)->jobj->mtx;
        rb = ib;
    }
    if (ra >= 0 && rb >= 0) {
        /* Halfway between the two joints, x axis along the line through them. */
        out[3] = 0.5f * (ma[3] - mb[3]) + mb[3];
        out[7] = 0.5f * (ma[7] - mb[7]) + mb[7];
        out[11] = 0.5f * (ma[11] - mb[11]) + mb[11];
        x[0] = mb[3] - ma[3];
        x[1] = mb[7] - ma[7];
        x[2] = mb[11] - ma[11];
        camVecNormalize((CamVec *)x);
        camVecSet((CamVec *)y, 0.0f, 1.0f, 0.0f);
        camVecCross((CamVec *)z, (CamVec *)x, (CamVec *)y);
        camVecNormalize((CamVec *)z);
        camVecCross((CamVec *)x, (CamVec *)y, (CamVec *)z);
        camVecNormalize((CamVec *)x);
        camSetMtxAxes(out, (CamVec *)x, (CamVec *)y, (CamVec *)z);
        return;
    }
    if (ra >= 0) {
        if (flag == 0) {
            camCopyJointMtx(out, camJointMtx(&a->model->joints[0]), ma);
            if (*a->flags & 4) {
                camFlipMtx(out);
            }
            return;
        }
        camCopyJointMtx(out, ma, ma);
        if (*a->flags & 4) {
            flip = 1;
        }
    } else {
        if (flag == 0) {
            camCopyJointMtx(out, camJointMtx(&b->model->joints[0]), mb);
            if (*b->flags & 4) {
                camFlipMtx(out);
            }
            return;
        }
        camCopyJointMtx(out, mb, mb);
        if (*b->flags & 4) {
            flip = 1;
        }
    }
    if (flag != 0) {
        /* Keep the matrix upright. */
        camVecSet((CamVec *)y, 0.0f, 1.0f, 0.0f);
        if (__fabsf(out[4]) > 0.9f) {
            z[0] = out[2];
            z[1] = out[6];
            z[2] = out[10];
            camVecCross((CamVec *)x, (CamVec *)y, (CamVec *)z);
            camVecNormalize((CamVec *)x);
            camVecCross((CamVec *)z, (CamVec *)x, (CamVec *)y);
            camVecNormalize((CamVec *)z);
        } else {
            x[0] = out[0];
            x[1] = out[4];
            x[2] = out[8];
            camVecCross((CamVec *)z, (CamVec *)x, (CamVec *)y);
            camVecNormalize((CamVec *)z);
            camVecCross((CamVec *)x, (CamVec *)y, (CamVec *)z);
            camVecNormalize((CamVec *)x);
        }
        camSetMtxAxes(out, (CamVec *)x, (CamVec *)y, (CamVec *)z);
        if (flip) {
            camFlipMtx(out);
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
s32 mirrorCamInit(void) {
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
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 40.0f;
    HSD_CObjSetEyePosition(o, p);
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 0.0f;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 0.1f);
    HSD_CObjSetFar(o, 32768.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(o, 40.0f, 1.27f);
    return o;
}

static inline void camInitGObj(u8 *n, s32 id) {
    extern u8 gobjKindCObj;
    extern void camGXProc(u8 *);
    void gobjSetObj(void *, u8, s32);
    void GObj_SetupGXLinkMax(void *, void *, s32);
    gobjSetObj(n, gobjKindCObj, id);
    GObj_SetupGXLinkMax(n, camGXProc, 0xA);
    *(s32 *)(n + 0x24) = 0x40100401;
    *(s32 *)(n + 0x20) = 0;
}

static inline u8 *camCreateGObj(s32 a, s32 b, s32 c) {
    extern s32 mirrorCamInit(void);
    void *GObj_Create(s32, s32, s32);
    u8 *n = GObj_Create(a, b, c);
    camInitGObj(n, mirrorCamInit());
    return n;
}

static inline u8 *camGetGObj(void) {
    void *gobjFind(s32);
    u8 *h = gobjFind(0);
    if (h == NULL) {
        h = camCreateGObj(0, 0, 0x80);
    }
    return h;
}

s32 camGetCObj() {
    f32 pad[4];
    return *(s32 *)(camGetGObj() + 0x28);
}

s32 camGetAngleY(s32 unused) {
    extern s32 mathAtan2(f32, f32);
    void *HSD_CObjGetInvViewingMtxPtr(s32);
    void *gobjFind(s32);
    f32 pad[8];
    u8 *h = gobjFind(0);
    u8 *t;
    if (h == NULL) {
        h = camCreateGObj(0, 0, 0x80);
    }
    t = HSD_CObjGetInvViewingMtxPtr(*(s32 *)(h + 0x28));
    return -mathAtan2(*(f32 *)(t + 0x20), *(f32 *)(t + 0x28));
}

f32 stageGetFighterDepth(void *arg0) {
    extern s32 fightCamGetTargetPos(void *, void *, f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLinkMax(void *, void *, s32);
    extern void *gobjFind(s32);
    extern void gobjSetObj(void *, u8, s32);
    extern void camGXProc(u8 *);
    extern u8 gobjKindCObj;
    f32 a[3];
    f32 b[3];
    f32 pad[12];
    char *r;
    char *t30;
    char *o1;
    char *o2;
    int r1, r2;
    s32 id;

    r = gobjFind(0);
    if (r == 0) {
        r = GObj_Create(0, 0, 0x80);
        id = mirrorCamInit();
        gobjSetObj(r, gobjKindCObj, id);
        GObj_SetupGXLinkMax(r, camGXProc, 10);
        *(int *)(r + 0x24) = 0x40100401;
        *(int *)(r + 0x20) = 0;
    }
    o1 = *(char **)((char *)arg0 + 0x84);
    t30 = *(char **)(r + 0x28);
    o2 = *(char **)((char *)arg0 + 0x88);
    r1 = fightCamGetTargetPos(arg0, o1, a);
    r2 = fightCamGetTargetPos(arg0, o2, b);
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
