/* 0x80042844-0x80046AE8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80013F24.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_80046AE8.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"
#include "math.h"


static inline void fightCamGetTargetMtx_norm(Vec_E1D48 *v) {
    f32 l = PSVECMag((Vec *) v);
    if (0.0f != l) {
        l = 1.0f / l;
        v->x *= l;
        v->y *= l;
        v->z *= l;
    }
}

typedef struct { f32 x, y, z; } V3_455E8;
s32 fightCamInit(FightCam *cam, s32 unused1) {
    cam->flags = 0;
    cam->mode = 0;
    cam->step = 0;
    cam->unkC = 0;
    cam->no = 0;
    cam->unk14 = 0;
    cam->unk18 = 0;
    cam->joint = -1;
    cam->enemyJoint = -1;
    cam->chr = 0;
    cam->shakeDelay = 4;
    cam->shakeTimer = 4;
    cam->roll = 0;
    cam->unk44 = 0;
    cam->angle = 0;
    cam->angleSpeed = 0;
    cam->unk30 = 1.0f;
    cam->distScale = 1.0f;
    cam->eyeHeightScale = 1.0f;
    cam->atHeightScale = 1.0f;
    cam->moveFlags = 0;
    cam->moveRate = 0.0f;
    cam->moveSpeed = 0.0f;
    cam->targetCount = 0;
    cam->unk80 = 0;
    cam->fov = 0x438E;
    cam->targets[0] = 0;
    cam->targets[1] = 0;
    cam->targets[2] = 0;
    cam->targets[3] = 0;
    cam->shake.x = 0.0f;
    cam->shake.y = 0.0f;
    cam->shake.z = 0.0f;
    cam->eye.x = 0.0f;
    cam->eye.y = 10.0f;
    cam->eye.z = 50.0f;
    cam->at.x = 0.0f;
    cam->at.y = 10.0f;
    cam->at.z = 0.0f;
    cam->side.x = 0.0f;
    cam->side.y = 0.0f;
    cam->side.z = 1.0f;
    return (s32) cam;
}

void fn_80042910(void) {

}

void fightCamFindTargets(FightCam *cam) {
    s32 i;
    cam->targetCount = chrCount(0);
    for (i = 0; i < cam->targetCount; i++) {
        cam->targets[i] = (Chr *) chrFindOther(NULL, i + 1);
    }
}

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

void fightCamGetUp(FightCam *cam, void *arg1) {
    f32 a[3];
    f32 b[3];
    f32 q[3];
    f32 m[12];

    PSVECSubtract((Vec *) &cam->at, (Vec *) &cam->eye, (Vec *) a);
    PSVECNormalize((Vec *) a, (Vec *) a);
    if (1.0 - fabsf_80042988(a[1]) < 0.0001) {
        b[0] = sqrt_80042988(a[1] * a[1] + a[2] * a[2]);
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        b[1] = sqrt_80042988(a[0] * a[0] + a[2] * a[2]);
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad((f32 (*)[4]) m, (Vec *) a, -cam->roll);
    PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) b, (Vec *) q);
    PSVECNormalize((Vec *) q, arg1);
}

void fightCamOrbit(FightCam *cam, f32 farg0, f32 farg1) {
    typedef struct { f32 x, y, z; } V3f;
    f32 mtx[3][4];
    V3f dir;
    V3f axis;
    V3f up = { 0.0f, 1.0f, 0.0f };
    V3f diff;
    f32 sp14[1];
    f32 angle;
    f32 delta;
    f32 dist;

    if (0.0f != farg0 || 0.0f != farg1) {
        PSVECSubtract((Vec *) &cam->at, (Vec *) &cam->eye, (Vec *) &dir);
        PSVECNormalize((Vec *) &dir, (Vec *) &dir);
        angle = 57.29578f * acosf(PSVECDotProduct((Vec *) &dir, (Vec *) &up));
        delta = 4.0f * farg1;
        if (angle + delta > 179.0f) {
            delta = 179.0f - angle;
        }
        if (angle + delta < 1.0f) {
            delta = 1.0f - angle;
        }
        PSVECCrossProduct((Vec *) &up, (Vec *) &dir, (Vec *) &axis);
        PSVECNormalize((Vec *) &axis, (Vec *) &axis);
        PSMTXRotAxisRad(mtx, (Vec *) &axis, 0.01745329238474369f * delta);
        PSMTXMultVec(mtx, (Vec *) &dir, (Vec *) &dir);
        PSVECSubtract((Vec *) &cam->at, (Vec *) &cam->eye, (Vec *) &diff);
        dist = PSVECMag((Vec *) &diff);
        delta = dist;
        PSMTXRotAxisRad(mtx, (Vec *) &up, 0.01745329238474369f * (4.0f * farg0));
        PSMTXMultVec(mtx, (Vec *) &dir, (Vec *) &dir);
        PSVECScale((Vec *) &dir, (Vec *) &dir, delta);
        PSVECSubtract((Vec *) &cam->at, (Vec *) &dir, (Vec *) &cam->eye);
    }
}

void fightCamDolly(FightCam *cam, f32 farg0, f32 farg1) {
    f32 sp24[3];
    f32 sp18[3];
    f32 pad;
    if (0.0f != farg1) {
        f32 len;
        PSVECSubtract((Vec *) &cam->at, (Vec *) &cam->eye, (Vec *) sp24);
        PSVECNormalize((Vec *) sp24, (Vec *) sp24);
        PSVECSubtract((Vec *) &cam->at, (Vec *) &cam->eye, (Vec *) sp18);
        len = PSVECMag((Vec *) sp18);
        PSVECScale((Vec *) sp24, (Vec *) sp24, len * (1.0f - (0.1f * farg1)));
        PSVECSubtract((Vec *) &cam->at, (Vec *) sp24, (Vec *) &cam->eye);
    }
}

static inline void camGetDir(FightCam *cam, CamVec *dir) {
    PSVECSubtract((Vec *) ((s32)&cam->at), (Vec *) &cam->eye, (Vec *) dir);
    PSVECNormalize((Vec *) dir, (Vec *) dir);
}

static inline f32 camGetDistance(FightCam *cam) {
    CamVec d;
    PSVECSubtract((Vec *) ((s32)&cam->at), (Vec *) &cam->eye, (Vec *) &d);
    return PSVECMag((Vec *) &d);
}

static inline void camGetRight(FightCam *cam, CamVec *right) {
    CamVec up;
    CamVec dir;
    camGetDir(cam, &dir);
    fightCamGetUp(cam, &up);
    PSVECCrossProduct((Vec *) &up, (Vec *) &dir, (Vec *) right);
    PSVECNormalize((Vec *) right, (Vec *) right);
}

/* Field of view in radians. */
static inline f32 camGetFovRad(FightCam *cam) {
    return 0.017453292f * (0.0054931640625f * (f32)(cam->fov / 2));
}

static s32 camDegToAngle(f32 deg) {
    return (s32)(182.04444885253906f * deg);
}

/* Widen the field of view by deg degrees, within limits. */
static void camAddFov(FightCam *cam, f32 deg) {
    cam->fov += camDegToAngle(deg) * 2;
    if (cam->fov < 0x444) {
        cam->fov = 0x444;
    }
    if (cam->fov > 0xE38E) {
        cam->fov = 0xE38E;
    }
}

static void camZoom(FightCam *cam, f32 amount) {
    if (0.0f != amount) {
        camAddFov(cam, 0.5f * -amount);
    }
}

/* Move the eye and the point looked at sideways and up. */
void fightCamPan(FightCam *cam, f32 x, f32 y) {
    CamVec right;
    CamVec up;
    f32 dist;
    f32 scale;
    if (0.0f != x || 0.0f != y) {
        camGetRight(cam, &right);
        fightCamGetUp(cam, &up);
        dist = camGetDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(0.017453292f * (0.0054931640625f * (f32)(cam->fov / 2)) / 2.0f)));
        PSVECScale((Vec *) &right, (Vec *) &right, scale * -x);
        PSVECScale((Vec *) &up, (Vec *) &up, scale * y);
        PSVECAdd((Vec *) &cam->at, (Vec *) &right, (Vec *) &cam->at);
        PSVECAdd((Vec *) &cam->at, (Vec *) &up, (Vec *) &cam->at);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &right, (Vec *) &cam->eye);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &up, (Vec *) &cam->eye);
    }
}

/* Move the eye towards the point looked at. */
static inline void camDolly(FightCam *cam, f32 amount) {
    CamVec dir;
    f32 dist;
    if (0.0f != amount) {
        camGetDir(cam, &dir);
        dist = camGetDistance(cam);
        PSVECScale((Vec *) &dir, (Vec *) &dir, dist * (1.0f - 0.1f * amount));
        PSVECSubtract((Vec *) ((s32)&cam->at), (Vec *) &dir, (Vec *) &cam->eye);
    }
}

/* Move the eye and the point looked at sideways and up. */
static inline void camPan(FightCam *cam, f32 x, f32 y) {
    CamVec right;
    CamVec up;
    f32 dist;
    f32 scale;
    if (0.0f != x || 0.0f != y) {
        camGetRight(cam, &right);
        fightCamGetUp(cam, &up);
        dist = camGetDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(camGetFovRad(cam) / 2.0f)));
        PSVECScale((Vec *) &right, (Vec *) &right, scale * -x);
        PSVECScale((Vec *) &up, (Vec *) &up, scale * y);
        PSVECAdd((Vec *) &cam->at, (Vec *) &right, (Vec *) &cam->at);
        PSVECAdd((Vec *) &cam->at, (Vec *) &up, (Vec *) &cam->at);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &right, (Vec *) &cam->eye);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &up, (Vec *) &cam->eye);
    }
}

void fightCamDebugMove(FightCam *cam) {

    if (!(cam->flags & 0x20)) {
        camZoom(cam, padStates[1].subStickY);
    } else {
        f32 x, y;
        u32 buttons;
        fightCamOrbit(cam, padStates[1].subStickX, padStates[1].subStickY);
        camDolly(cam, padStates[1].analogR - padStates[1].analogL);
        y = x = 0.0f;
        buttons = padStates[1].held;
        if (buttons & 8) y += 0.5;
        if (buttons & 4) y -= 0.5;
        if (buttons & 1) x -= 0.5;
        if (buttons & 2) x += 0.5;
        camPan(cam, x, y);
    }
    {
        f32 x, y;
        u32 buttons;
        fightCamOrbit(cam, padStates[0].subStickX, padStates[0].subStickY);
        camDolly(cam, padStates[0].analogR - padStates[0].analogL);
        y = x = 0.0f;
        buttons = padStates[0].held;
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

void fightCamUpdateScript(FightCam *cam, s32 unused1) {
    if (cam->moveFlags & 0x100) {
        fightCamGetTargetMtx((f32 *) cam->mtx, cam->chr, cam->joint, cam->enemyJoint, 1);
    } else {
        fightCamGetTargetMtx((f32 *) cam->mtx, cam->chr, cam->joint, cam->enemyJoint, 0);
    }
    if (cam->moveFlags & 1) {
        if (cam->moveFlags & 0x800) {
            cam->moveFlags &= ~0x800;
            vecFromAnglesScaled(&cam->work.x, (s32)(182.04445f * cam->eyeFromAngle.y), (s32)(182.04445f * cam->eyeFromAngle.x), cam->eyeFromAngle.z);
            if (cam->moveFlags & 8) {
                PSMTXMultVec(cam->mtx, (Vec *) &cam->work, (Vec *) &cam->eyeFrom);
            } else {
                cam->eyeFrom.x = cam->mtx[0][3] + cam->work.x;
                cam->eyeFrom.y = cam->mtx[1][3] + cam->work.y;
                cam->eyeFrom.z = cam->mtx[2][3] + cam->work.z;
            }
        }
        if (cam->moveFlags & 4) {
            vecFromAnglesScaled(&cam->work.x, (s32)(182.04445f * cam->eyeToAngle.y), (s32)(182.04445f * cam->eyeToAngle.x), cam->eyeToAngle.z);
            if (cam->moveFlags & 8) {
                PSMTXMultVec(cam->mtx, (Vec *) &cam->work, (Vec *) &cam->eyeTo);
            } else {
                cam->eyeTo.x = cam->mtx[0][3] + cam->work.x;
                cam->eyeTo.y = cam->mtx[1][3] + cam->work.y;
                cam->eyeTo.z = cam->mtx[2][3] + cam->work.z;
            }
        }
        if (cam->moveFlags & 2) {
            fightCamInterp(&cam->eye.x, &cam->eyeFrom.x, &cam->eyeTo.x, cam->eyeBegin, cam->eyeEnd, cam->eyeCurve, cam->eyeTime);
            if (cam->eyeTime < cam->eyeEnd) {
                cam->eyeTime = cam->eyeTime + 1;
            } else {
                cam->moveFlags &= ~2;
            }
        } else if (cam->moveFlags & 4) {
            cam->eye.x = cam->eyeTo.x;
            cam->eye.y = cam->eyeTo.y;
            cam->eye.z = cam->eyeTo.z;
        }
    }
    if (cam->moveFlags & 0x10) {
        if (cam->moveFlags & 0x1000) {
            cam->moveFlags &= ~0x1000;
            vecFromAnglesScaled(&cam->work.x, (s32)(182.04445f * cam->atFromAngle.y), (s32)(182.04445f * cam->atFromAngle.x), cam->atFromAngle.z);
            if (cam->moveFlags & 0x80) {
                PSMTXMultVec(cam->mtx, (Vec *) &cam->work, (Vec *) &cam->atFrom);
            } else {
                cam->atFrom.x = cam->mtx[0][3] + cam->work.x;
                cam->atFrom.y = cam->mtx[1][3] + cam->work.y;
                cam->atFrom.z = cam->mtx[2][3] + cam->work.z;
            }
        }
        if (cam->moveFlags & 0x40) {
            vecFromAnglesScaled(&cam->work.x, (s32)(182.04445f * cam->atToAngle.y), (s32)(182.04445f * cam->atToAngle.x), cam->atToAngle.z);
            if (cam->moveFlags & 0x80) {
                PSMTXMultVec(cam->mtx, (Vec *) &cam->work, (Vec *) &cam->atTo);
            } else {
                cam->atTo.x = cam->mtx[0][3] + cam->work.x;
                cam->atTo.y = cam->mtx[1][3] + cam->work.y;
                cam->atTo.z = cam->mtx[2][3] + cam->work.z;
            }
        }
        if (cam->moveFlags & 0x20) {
            fightCamInterp(&cam->at.x, &cam->atFrom.x, &cam->atTo.x, cam->atBegin, cam->atEnd, cam->atCurve, cam->atTime);
            if (cam->atTime < cam->atEnd) {
                cam->atTime = cam->atTime + 1;
            } else {
                cam->moveFlags &= ~0x20;
            }
        } else if (cam->moveFlags & 0x40) {
            cam->at.x = cam->atTo.x;
            cam->at.y = cam->atTo.y;
            cam->at.z = cam->atTo.z;
        }
    }
}

/* Print the direction and distance of a point seen from the camera's matrix. */
static inline void camPrintDir(FightCam *cam, CamVec *v, char *fmt) {
    CamVec d;
    f32 inv[3][4];
    f32 len;
    s32 y, x;
    d.x = v->x - cam->mtx[0][3];
    d.y = v->y - cam->mtx[1][3];
    d.z = v->z - cam->mtx[2][3];
    len = PSVECMag((Vec *) &d);
    fightCamGetTargetMtx_norm(&d);
    if (cam->moveFlags & 8) {
        PSMTXTranspose(cam->mtx, inv);
        PSMTXMultVecSR(inv, (Vec *) &d, (Vec *) &d);
    }
    y = vecGetPitch(&d);
    x = vecGetYaw(&d);
    dbgPrintf(fmt, -(0.0054931640625f * y), -(0.0054931640625f * x), 10.0f * len);
}

void fightCamDebugDraw(FightCam *cam, s32 arg1) {
    f32 a[3];
    f32 b[3];
    dbgPrintf("BONE %d,%d\n", cam->joint, cam->enemyJoint);
    dbgDrawAxes(0, cam->mtx, 5.0f);
    if (cam->moveFlags & 1) {
        a[0] = ((f32 *)&cam->eyeFrom)[0]; a[1] = ((f32 *)&cam->eyeFrom)[1]; a[2] = ((f32 *)&cam->eyeFrom)[2];
        b[0] = ((f32 *)&cam->eyeTo)[0]; b[1] = ((f32 *)&cam->eyeTo)[1]; b[2] = ((f32 *)&cam->eyeTo)[2];
        primAddLine(a, b, -1, -1, 6, 0x17);
        a[0] = ((f32 *)&cam->eyeFrom)[0]; a[1] = ((f32 *)&cam->eyeFrom)[1]; a[2] = ((f32 *)&cam->eyeFrom)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        a[0] = ((f32 *)&cam->eyeTo)[0]; a[1] = ((f32 *)&cam->eyeTo)[1]; a[2] = ((f32 *)&cam->eyeTo)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808080FF, 0x808080FF, 6, 0x17);
        dbgPrintf("CAM ANG%4.2f DIR%4.2f DIST%4.2f\n", -cam->eyeToAngle.x, -cam->eyeToAngle.y, 10.0f * cam->eyeToAngle.z);
        camPrintDir(cam, &cam->eye, "    ANG%4.2f DIR%4.2f DIST%4.2f\n");
    }
    if (cam->moveFlags & 0x10) {
        a[0] = ((f32 *)&cam->atTo)[0]; a[1] = ((f32 *)&cam->atTo)[1]; a[2] = ((f32 *)&cam->atTo)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        a[0] = ((f32 *)&cam->at)[0]; a[1] = ((f32 *)&cam->at)[1]; a[2] = ((f32 *)&cam->at)[2];
        b[0] = cam->mtx[0][3]; b[1] = cam->mtx[1][3]; b[2] = cam->mtx[2][3];
        primAddLine(a, b, 0x808000FF, 0x808000FF, 6, 0x17);
        dbgPrintf("TAR ANG%4.2f DIR%4.2f DIST%4.2f\n", -cam->atToAngle.x, -cam->atToAngle.y, 10.0f * cam->atToAngle.z);
        camPrintDir(cam, &cam->at, "    ANG%4.2f DIR%4.2f DIST%4.2f\n");
    }
    dbgPrintf("FLAG %08x ", cam->flags);
    dbgPrintf("ANG%4.2f\n", 0.0054931640625f * cam->fov);
}

void fightCamReset(FightCam *cam, s32 arg1);
s32 fightCamCheckTargets(FightCam *cam, Chr *b, Chr *c) {
    if (b == NULL) {
        return 0;
    }
    if (c == NULL) {
        return 0;
    }
    if (b->stateFlags & 0x80000000) {
        if (!(cam->flags & 0x60000)) {
            cam->flags ^= 0x800;
        }
        cam->flags |= 0x40000;
    } else if (c->stateFlags & 0x80000000) {
        if (!(cam->flags & 0x60000)) {
            cam->flags ^= 0x800;
        }
        cam->flags |= 0x20000;
    } else {
        cam->flags &= 0xFFF9FFFF;
    }
    if (b->actionFlags & 0x04000000) {
        cam->flags |= 0x10;
    }
    if (c->actionFlags & 0x04000000) {
        cam->flags |= 0x10;
    }
    if (((b->actionFlags & 0x40000000) && (c->actionFlags & 0x100000)) ||
        ((c->actionFlags & 0x40000000) && (b->actionFlags & 0x100000))) {
        if (!(cam->flags & 0x600) && 1.0f == cam->eyeHeightScale && cam->angle == 0 && !(cam->flags & 0x100)) {
            cam->flags |= 0x110;
            if ((b->stateFlags & 0x40000) || (c->stateFlags & 0x40000)) {
                if ((HSD_Rand() >> 8) & 1) {
                    cam->eyeHeightScale = 0.8f;
                } else {
                    cam->eyeHeightScale = 1.25f;
                }
            } else if ((HSD_Rand() >> 8) & 1) {
                cam->eyeHeightScale = 0.5f;
            } else {
                cam->eyeHeightScale = 2.0f;
            }
            cam->angle = 0x1555;
            if ((HSD_Rand() >> 8) & 1) {
                cam->angle *= 2;
            }
            if ((HSD_Rand() >> 8) & 1) {
                cam->angle *= -1;
            }
        }
    } else {
        if (cam->flags & 0x100) {
            cam->flags &= 0xFFFFFEFF;
            fightCamReset(cam, 0);
            cam->eyeHeightScale = 1.0f;
            cam->angle = 0;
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
static inline char *camCharJoint(Chr *chr) {
    return (char *) chr->model->joints[3].jobj;
}

/* World position of a character's body joint. */
static inline void camCharPos(CamVec *out, Chr *chr) {
    char *joint = camCharJoint(chr);
    camJointPos(out, joint);
}

s32 fightCamGetTargetPos(FightCam *cam, Chr *chr, f32 *pos) {
    f32 v[3];
    camVecSet((CamVec *)pos, 0.0f, 10.0f, 0.0f);
    if (chr == NULL) {
        return 0;
    }
    if (chr->model == NULL) {
        return 0;
    }
    if (cam->flags & 0x200000) {
        camVecCopy((CamVec *)pos, (CamVec *)chr->pos);
        pos[1] = 10.0 + chr->groundY;
        return 1;
    }
    pos[1] = 10.0 + chr->groundY;
    camCharPos((CamVec *)v, chr);
    if (chr->actionFlags & 0x40100000) {
        camVecCopy((CamVec *)pos, (CamVec *)v);
        if (pos[1] < 10.0 + chr->groundY) {
            pos[1] = 10.0 + chr->groundY;
        }
    } else if (chr->stateFlags & 0x40000) {
        camVecCopy((CamVec *)pos, (CamVec *)v);
        if (pos[1] < 10.0 + chr->groundY) {
            pos[1] = 10.0 + chr->groundY;
        }
    } else {
        camVecCopy((CamVec *)pos, (CamVec *)chr->pos);
        pos[1] = 10.0 + chr->groundY;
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
    s32 i = (angle + 2) >> 2;
    PSMTXRotTrig((f32 (*)[4]) mtx, 'Y', sinTable[i & 0x3FFF], sinTable[(i + 0x1000) & 0x3FFF]);
}

static inline f32 camVecLength(CamVec *v) {
    f32 len = PSVECMag((Vec *) v);
    return len;
}

static inline f32 camVecDot(CamVec *a, CamVec *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 camAbs(f32 x) {
    return __fabsf(x);
}

void fightCamUpdate(FightCam *cam) {
    f64 eyeY;
    f32 a[3];
    f32 b[3];
    f32 mid[3];
    f32 d[3];
    f32 up[3];
    f32 dir[3];
    f32 mtx[12];
    Chr *o1 = cam->targets[0];
    Chr *o2 = cam->targets[1];
    f32 base = stageGetGroundY(0);
    s32 r1, r2;
    f32 dist, low, height;
    f32 len0, len, k;
    s32 angle;

    if (o1 != NULL && base < o1->groundY) {
        base = o1->groundY;
    }
    if (o2 != NULL && base < o2->groundY) {
        base = o2->groundY;
    }
    fightCamCheckTargets(cam, o1, o2);
    r1 = fightCamGetTargetPos(cam, o1, a);
    r2 = fightCamGetTargetPos(cam, o2, b);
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
        PSMTXMultVec((f32 (*)[4]) mtx, (Vec *) dir, (Vec *) dir);
    }
    if (pauseState.active == 0 && cam->angleSpeed != 0) {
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

void fightCamReset(FightCam *cam, s32 arg1) {
    f32 z, y, x;
    f32 a[3];
    f32 b[3];
    f32 d[3];
    f32 up[3];
    f32 side[3];
    f32 dir[3];
    Chr *o1;
    Chr *o2;
    s32 r1, r2;

    if (arg1 == 0) {
        cam->flags &= ~8;
    }
    o1 = cam->targets[0];
    o2 = cam->targets[1];
    r1 = fightCamGetTargetPos(cam, o1, a);
    r2 = fightCamGetTargetPos(cam, o2, b);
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

void fightCamSetMode(FightCam *cam, s32 mode) {
    f32 z;
    cam->step = 0;
    cam->mode = mode;
    cam->roll = 0;
    cam->unk44 = 0;
    cam->angle = 0;
    cam->angleSpeed = 0;
    z = 1.0f;
    cam->distScale = z;
    cam->unk30 = z;
    cam->eyeHeightScale = z;
    cam->atHeightScale = z;
}

void fightCamRun(FightCam *cam, s32 arg1) {
    extern void fightCamDebugMove(void *, s32);
    extern void fightCamUpdate(void *, s32);
    if (dbgOptions[0] >= 3) {
        switch (cam->mode) {
        case 2:
            fightCamDebugDraw(cam, arg1);
            break;
        case 0:
        case 1:
        case 3:
            break;
        }
    }
    if (dbgOptions[0] != 0) {
        if (padStates[1].pressed & 0x10) {
            cam->flags ^= 0x20;
        }
        if (pauseState.active == 0xF || (cam->flags & 0x20)) {
            fightCamReset(cam, 1);
            fightCamDebugMove(cam, arg1);
            return;
        }
    }
    if (pauseState.active == 0) {
        if (cam->step == 0 || (cam->flags & 0x80)) {
            cam->step++;
            switch (cam->mode) {
            case 3:
                fightCamReset(cam, 0);
                break;
            case 0:
            case 1:
            case 2:
                break;
            }
            cam->flags &= ~0x80;
        }
        switch (cam->mode) {
        case 0:
            fightCamDebugMove(cam, arg1);
            break;
        case 2:
            fightCamUpdateScript(cam, arg1);
            break;
        case 3:
            fightCamUpdate(cam, arg1);
            break;
        }
    }
}

void fightCamApply(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 t;
    V3_455E8 *dp;
    V3_455E8 b, a, d;

    dp = &d;
    HSD_CObjGetEyePosition(arg0, (Vec *) &a);
    dp->x = ((V3_455E8 *)arg1)->x - a.x;
    dp->y = ((V3_455E8 *)arg1)->y - a.y;
    dp->z = ((V3_455E8 *)arg1)->z - a.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    a.x += dp->x;
    a.y += dp->y;
    a.z += dp->z;
    HSD_CObjGetInterest(arg0, (Vec *) &b);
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
    HSD_CObjSetEyePosition(arg0, (Vec *) &a);
    HSD_CObjSetInterest(arg0, (Vec *) &b);
    t = HSD_CObjGetRoll(arg0);
    HSD_CObjSetRoll(arg0, farg0 * (9.58738019107841e-05f * arg3 - t) + t);
    t = HSD_CObjGetFov(arg0);
    HSD_CObjSetFov(arg0, farg0 * (0.0054931640625f * (arg4 / 2) - t) + t);
}

void fightCamApplyZoom(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 t;
    f32 dist;
    f32 r;
    V3_455E8 *dp;
    V3_455E8 b, a, d;

    dp = &d;
    HSD_CObjGetEyePosition(arg0, (Vec *) &a);
    dp->x = ((V3_455E8 *)arg1)->x - a.x;
    dp->y = ((V3_455E8 *)arg1)->y - a.y;
    dp->z = ((V3_455E8 *)arg1)->z - a.z;
    dp->x *= farg0;
    dp->y *= farg0;
    dp->z *= farg0;
    a.x += dp->x;
    a.y += dp->y;
    a.z += dp->z;
    HSD_CObjGetInterest(arg0, (Vec *) &b);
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
    HSD_CObjSetEyePosition(arg0, (Vec *) &a);
    HSD_CObjSetInterest(arg0, (Vec *) &b);
    t = HSD_CObjGetRoll(arg0);
    HSD_CObjSetRoll(arg0, farg0 * (9.58738019107841e-05f * arg3 - t) + t);
    dist = PSVECDistance((Vec *) arg1, (Vec *) arg2);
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

void fightCamApplyAll(FightCam *cam, HSD_CObj *cobj) {
    f32 f = cam->moveRate;
    f32 s;
    if (cam->flags & 0x10000) {
        f = 1.0f;
    }
    if (cam->flags & 0x10) {
        cam->flags &= ~0x10;
        f = 1.0f;
    }
    if (cam->flags & 8) {
        fightCamApplyZoom(cobj, &cam->eye, &cam->at, cam->roll, cam->fov, f);
    } else {
        fightCamApply(cobj, &cam->eye, &cam->at, cam->roll, cam->fov, f);
    }
    HSD_CObjMtxIsDirty(cobj);
    HSD_CObjSetupViewingMtx(cobj);
    if (cam->shakeTimer == 0) {
        cam->shakeTimer = cam->shakeDelay;
        cam->shake.x = cam->shake.x * (s = -0.8f);
        cam->shake.y = cam->shake.y * s;
        cam->shake.z = cam->shake.z * s;
        cobj->view_mtx[0][3] += cam->shake.x;
        cobj->view_mtx[1][3] += cam->shake.y;
        cobj->view_mtx[2][3] += cam->shake.z;
    } else {
        cam->shakeTimer -= 1;
    }
}


#pragma push
#pragma opt_common_subs off
void fightCamPrint(FightCam *cam, s32 unused1) {
    if (cam != NULL) {
        HSD_CObj *h;
        f32 f;
        f32 *p;
        dbgPrintf("FLAG%x mode%d step%d no%d camera%x bone%d,%d\n", cam->flags, cam->mode, cam->step, cam->no, cam->unk14, cam->joint, cam->enemyJoint);
        dbgPrintf("M_FLAG%x M_SPD%4.2f M_RATE%4.2f ANG%4.2f ROLL%4.2f\n", cam->moveFlags, cam->moveSpeed, cam->moveRate, 0.005493164f * cam->fov, 0.005493164f * camGetAngleY(0));
        dbgPrintf("POS%4.2f,%4.2f,%4.2f\n", cam->eye.x, cam->eye.y, cam->eye.z);
        dbgPrintf("TAR%4.2f,%4.2f,%4.2f\n", cam->at.x, cam->at.y, cam->at.z);
        h = camGetCObj(0);
        f = HSD_CObjGetFov(h);
        dbgPrintf("VIEW MTX\n");
        p = (f32 *) HSD_CObjGetViewingMtxPtr(h);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[4], p[5], p[6], p[7]);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[8], p[9], p[10], p[11]);
        dbgPrintf("INV VIEW MTX\n");
        p = (f32 *) HSD_CObjGetInvViewingMtxPtr(h);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[0], p[1], p[2], p[3]);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[4], p[5], p[6], p[7]);
        dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", p[8], p[9], p[10], p[11]);
        dbgPrintf("FOV %4.2f\n", f);
    }
}
#pragma pop

void fightCamShake(s32 arg0, s32 arg1) {
    s32 v = arg0;
    f32 *p;
    sysWork.msgArgs[0] = 2;
    if (arg1 < 0) {
        sysWork.msgArgs[1] = 2;
        if (v >= 0x320) {
            v = 0x320;
        }
        p = &sysWork.workVec[0].x;
        p[0] = 0.0f;
        p[1] = 0.1 * (f32) (v / 48);
        p[2] = 0.0f;
    } else {
        sysWork.msgArgs[1] = 1;
        sysWork.workVec[0].x = 0.1 * (f32) (arg0 / 3);
        sysWork.workVec[0].y = 0.0f;
        sysWork.workVec[0].z = 0.0f;
    }
    taskSendAll(0x400);
}

/* Joint index, or -1 when the model doesn't have that joint. */
static inline s32 camCheckJoint(Model *model, s32 idx) {
    s16 *count = model->jointTable;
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

static inline f32 *camJointMtx(ModelJoint *joint) {
    return joint->jobj->mtx[0];
}

static inline ModelJoint *camJointAt(ModelJoint *joint, s32 idx) {
    joint += idx;
    return joint;
}

static inline void camVecNormalize(CamVec *v) {
    f32 len = PSVECMag((Vec *) v);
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

void fightCamGetTargetMtx(f32 *out, Chr *a, s32 ia, s32 ib, s32 flag) {
    s32 ra = -1;
    s32 rb = -1;
    f32 *ma;
    f32 *mb;
    Chr *b;
    s32 flip = 0;
    f32 x[3];
    f32 y[3];
    f32 z[3];

    if (ia < 0 && ib < 0) {
        PSMTXIdentity((f32 (*)[4]) out);
        out[7] = stageGetGroundY(0);
        return;
    }
    b = a->enemy;
    if (a != NULL && ia >= 0) {
        ia = camCheckJoint(a->model, ia);
        ma = camJointAt(a->model->joints, ia)->jobj->mtx[0];
        ra = ia;
    }
    if (b != NULL && ib >= 0) {
        ib = camCheckJoint(b->model, ib);
        mb = camJointAt(b->model->joints, ib)->jobj->mtx[0];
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
            if (a->motion->flags & 4) {
                camFlipMtx(out);
            }
            return;
        }
        camCopyJointMtx(out, ma, ma);
        if (a->motion->flags & 4) {
            flip = 1;
        }
    } else {
        if (flag == 0) {
            camCopyJointMtx(out, camJointMtx(&b->model->joints[0]), mb);
            if (b->motion->flags & 4) {
                camFlipMtx(out);
            }
            return;
        }
        camCopyJointMtx(out, mb, mb);
        if (b->motion->flags & 4) {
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

HSD_CObj *mirrorCamInit(void) {
    HSD_RectU16 scissor;
    HSD_RectF32 viewport;
    Vec v;
    Vec *p;
    HSD_CObj *o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, &viewport);
    HSD_CObjGetScissor(o, &scissor);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = &v;
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 40.0f;
    HSD_CObjSetEyePosition(o, p);
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 0.0f;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 0.1f);
    HSD_CObjSetFar(o, 32768.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(o, 40.0f, 1.27f);
    return o;
}

static inline void camInitGObj(HSD_GObj *n, HSD_CObj *cobj) {
    gobjSetObj(n, gobjKindCObj, cobj);
    GObj_SetupGXLinkMax(n, camGXProc, 0xA);
    n->gxlink_prios = 0x40100401;
}

static inline HSD_GObj *camCreateGObj(s32 a, s32 b, s32 c) {
    HSD_GObj *n = GObj_Create(a, b, c);
    camInitGObj(n, mirrorCamInit());
    return n;
}

static inline HSD_GObj *camGetGObj(void) {
    HSD_GObj *h = gobjFind(0);
    if (h == NULL) {
        h = camCreateGObj(0, 0, 0x80);
    }
    return h;
}

HSD_CObj *camGetCObj() {
    f32 pad[2];
    return camGetGObj()->hsd_obj;
}

s32 camGetAngleY(s32 unused) {
    f32 pad[6];
    HSD_GObj *h = gobjFind(0);
    MtxPtr mtx;
    if (h == NULL) {
        h = camCreateGObj(0, 0, 0x80);
    }
    mtx = HSD_CObjGetInvViewingMtxPtr(h->hsd_obj);
    return -mathAtan2(mtx[2][0], mtx[2][2]);
}

f32 stageGetFighterDepth(FightCam *cam) {
    f32 a[3];
    f32 b[3];
    f32 pad[12];
    HSD_GObj *r;
    HSD_CObj *t30;
    Chr *o1;
    Chr *o2;
    int r1, r2;
    HSD_CObj *cobj;

    r = gobjFind(0);
    if (r == 0) {
        r = GObj_Create(0, 0, 0x80);
        cobj = mirrorCamInit();
        gobjSetObj(r, gobjKindCObj, cobj);
        GObj_SetupGXLinkMax(r, camGXProc, 10);
        r->gxlink_prios = 0x40100401;
    }
    o1 = cam->targets[0];
    t30 = r->hsd_obj;
    o2 = cam->targets[1];
    r1 = fightCamGetTargetPos(cam, o1, a);
    r2 = fightCamGetTargetPos(cam, o2, b);
    if (r1 == 0 && r2 == 0) {
        f32 z = 0.0f;
        f32 *p = a;
        MtxPtr m = t30->view_mtx;
        a[0] = z;
        a[1] = z;
        a[2] = z;
        PSMTXMultVec(m, (Vec *) p, (Vec *) p);
        return a[2];
    }
    r = (HSD_GObj *) t30->view_mtx;
    PSMTXMultVec((f32 (*)[4]) r, (Vec *) a, (Vec *) a);
    PSMTXMultVec((f32 (*)[4]) r, (Vec *) b, (Vec *) b);
    if (o1->stateFlags & 0x80000000) return b[2];
    if (o2->stateFlags & 0x80000000) return a[2];
    if (a[2] > b[2]) return a[2];
    return b[2];
}
