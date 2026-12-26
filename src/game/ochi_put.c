/* 0x800915B8-0x80096184. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80013C70.h"
#include "auto/text_80013F24.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8008B190.h"
#include "auto/text_80096184.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "game/gl_tex.h"
#include "game/ochi_put.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/ai.h"
#include "dolphin/dvd.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "math.h"
#include "string.h"

static s32 viewModelGrid[4]; /* the last one is not used */
static s32 viewPad;
static s32 viewTObjCount;
static s32 viewTObjWanted;
static HSD_TObj *viewTObjFound;

static inline void vecScale_80092294(f32 *v, f32 s) {
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

static f32 put_vtx[4][2] = { { -5.0f, 10.0f }, { 5.0f, 10.0f }, { 5.0f, 0.0f }, { -5.0f, 0.0f } };
static f32 put_tex[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
static u8 put_dlist[0x30] = { 0x80, 0x00, 0x04, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03 };
static GXColor viewTevColor = {255, 255, 255, 255};
#define PV_80091CEC(x, y, z, r, g, b, a) \
    GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; \
    GXWGFifo.u8 = r; GXWGFifo.u8 = g; GXWGFifo.u8 = b; GXWGFifo.u8 = a;

static inline void GXPosition3f32_(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor4u8_(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

static inline s32 eobj_check4(HSD_JObj *o) {
    s32 r;
    if (o == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void eobj_setTranslate(HSD_JObj *o, Vec *translate) {
    if (o == NULL) {
        __assert("jobj.h", 0x392, "jobj");
    }
    o->translate = *translate;
    if (!(o->flags & 0x2000000)) {
        if (o != NULL) {
            if (!eobj_check4(o)) {
                HSD_JObjSetMtxDirtySub(o);
            }
        }
    }
}

/* A model of the model viewer. */
typedef struct ViewModel {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 speedY;
    /* 0x20 */ u8 pad20[8];
    /* 0x28 */ f32 turnSpeed;
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ Model *model;
    /* 0x34 */ Motion *motions; /* four, played one over the other */
} ViewModel;

void viewDrawTexture(HSD_TObj *obj) {
    f32 vmtx[3][4];
    char tlut[12];
    char tex[0x20];
    f32 tmtx[3][4];

    put_vtx[0][0] = (f32)obj->imagedesc->width / 20.0f;
    put_vtx[0][1] = (f32)obj->imagedesc->height / 10.0f;
    put_vtx[1][0] = -((f32)obj->imagedesc->width / 20.0f);
    put_vtx[1][1] = (f32)obj->imagedesc->height / 10.0f;
    put_vtx[2][0] = -((f32)obj->imagedesc->width / 20.0f);
    put_vtx[2][1] = 0.0f;
    put_vtx[3][0] = (f32)obj->imagedesc->width / 20.0f;
    put_vtx[3][1] = 0.0f;
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), vmtx);
    GXLoadPosMtxImm(vmtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetArray(9, put_vtx, 8);
    GXSetArray(0xD, put_tex, 8);
    GXSetVtxDesc(9, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetZCompLoc(0);
    GXSetColorUpdate(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetTevColorIn(0, 0xF, 2, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 6, 4, 7);
    GXSetTevColor(1, viewTevColor);
    GXSetZMode(1, 7, 0);
    PSMTXIdentity(tmtx);
    GXLoadTexMtxImm(tmtx, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    switch (obj->imagedesc->format) {
    case 8: case 9:
        GXInitTlutObj((GXTlutObj *) tlut, obj->tlut->lut, obj->tlut->fmt, obj->tlut->n_entries);
        GXLoadTlut((GXTlutObj *) tlut, obj->tlut->tlut_name);
        GXInitTexObjCI((GXTexObj *) tex, obj->imagedesc->img_ptr, obj->imagedesc->width, obj->imagedesc->height, obj->imagedesc->format, 0, 0, 0, 0);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj((GXTexObj *) tex, obj->imagedesc->img_ptr, obj->imagedesc->width, obj->imagedesc->height, obj->imagedesc->format, 0, 0, 0);
        break;
    default:
        __assert("ochi_put.c", 0x77, "0");
        break;
    }
    GXLoadTexObj((GXTexObj *) tex, 0);
    GXCallDisplayList(put_dlist, 0x20);
    HSD_StateInvalidate(-1);
}

void viewDrawJoint(HSD_JObj *p) {
    u8 sp14[0x30];
    s32 sp8[1];
    f32 x, y, z;

    sp8[0] = 0;
    HSD_StateInitDirect(0, 2);
    HSD_StateSetLineWidth(6, 5);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp14);
    GXLoadPosMtxImm((f32 (*)[4]) sp14, 0);
    GXBegin(0xA8, 0, 2);
    z = p->mtx[2][3];
    y = p->mtx[1][3];
    x = p->mtx[0][3];
    PV_80091CEC(x, y, z, 0x40, 0x40, 0x40, 0xFF)
    PV_80091CEC(x, 0.0f, z, 0x40, 0x40, 0x40, 0xFF)
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp14);
    if (p != NULL) {
        if (eobj_check4(p)) {
            HSD_JObjSetupMatrixSub(p);
        }
    }
    PSMTXConcat((f32 (*)[4]) sp14, p->mtx, (f32 (*)[4]) sp14);
    GXLoadPosMtxImm((f32 (*)[4]) sp14, 0);
    GXBegin(0xA8, 0, 6);
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(5.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 5.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 5.0f, 0, 0, 0xFF, 0xFF)
}

void viewDrawCross(f32 *p, u8 r, u8 g, u8 b, u8 a) {
    f32 d = 1.0f;
    u8 sp30[0x30];
    HSD_StateInitDirect(0, 2);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp30);
    GXLoadPosMtxImm((f32 (*)[4]) sp30, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    GXPosition3f32_(p[0] + d, p[1], p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0] - d, p[1], p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1] + d, p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1] - d, p[2]);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1], p[2] + d);
    GXColor4u8_(r, g, b, a);
    GXPosition3f32_(p[0], p[1], p[2] - d);
    GXColor4u8_(r, g, b, a);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32_(p[0], p[1], p[2]);
    GXColor4u8_(0x40, 0x40, 0x40, 0xFF);
    GXPosition3f32_(p[0], 0.0f, p[2]);
    GXColor4u8_(0x40, 0x40, 0x40, 0xFF);
}

void viewDrawAxes(void) {
    u8 sp8[0x30];
    HSD_StateInitDirect(0, 2);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp8);
    GXLoadPosMtxImm((f32 (*)[4]) sp8, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(5.0f, 0.0f, 0.0f, 0xFF, 0, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 5.0f, 0.0f, 0, 0xFF, 0, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 0.0f, 0, 0, 0xFF, 0xFF)
    PV_80091CEC(0.0f, 0.0f, 5.0f, 0, 0, 0xFF, 0xFF)
}

void viewDrawGrid(void) {
    f32 lim = 200.0f;
    u8 sp8[0x30];
    s32 i;
    HSD_StateInitDirect(0, 2);
    HSD_StateSetZMode(1, 3, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp8);
    GXLoadPosMtxImm((f32 (*)[4]) sp8, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 0xA4);
    for (i = -20; i < 21; i++) {
        f32 x = 10.0 * i;
        GXPosition3f32_(x, 0.0f, -lim);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(x, 0.0f, lim);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(-lim, 0.0f, x);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
        GXPosition3f32_(lim, 0.0f, x);
        GXColor4u8_(0x40, 0x40, 0x40, 0x40);
    }
}

static inline f32 fabsf_80091F30(f32 x) {
    return __fabsf(x);
}

static inline f32 sqrt_80091F30(f32 d) {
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

void viewCamGetUp(DebugCam *cam, Vec *up) {
    f32 a[3];
    f32 b[3];
    f32 q[3];
    f32 m[12];

    PSVECSubtract(&cam->interest, &cam->eye, (Vec *) a);
    PSVECNormalize((Vec *) a, (Vec *) a);
    if (1.0 - fabsf_80091F30(a[1]) < 0.0001) {
        b[0] = sqrt_80091F30(a[1] * a[1] + a[2] * a[2]);
        b[1] = a[1] * (-a[0] / b[0]);
        b[2] = a[2] * (-a[0] / b[0]);
    } else {
        b[1] = sqrt_80091F30(a[0] * a[0] + a[2] * a[2]);
        b[0] = a[0] * (-a[1] / b[1]);
        b[2] = a[2] * (-a[1] / b[1]);
    }
    PSMTXRotAxisRad((f32 (*)[4]) m, (Vec *) a, -cam->roll);
    PSMTXMultVecSR((f32 (*)[4]) m, (Vec *) b, (Vec *) q);
    PSVECNormalize((Vec *) q, up);
}

void viewCamOrbit(DebugCam *cam, f32 farg0, f32 farg1) {
        f32 mtx[3][4];
    Vec dir;
    Vec axis;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec diff;
    f32 sp14[1];
    f32 angle;
    f32 delta;
    f32 dist;

    if (0.0f != farg0 || 0.0f != farg1) {
        PSVECSubtract(&cam->interest, &cam->eye, (Vec *) &dir);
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
        PSVECSubtract(&cam->interest, &cam->eye, (Vec *) &diff);
        dist = PSVECMag((Vec *) &diff);
        delta = dist;
        PSMTXRotAxisRad(mtx, (Vec *) &up, 0.01745329238474369f * (4.0f * farg0));
        PSMTXMultVec(mtx, (Vec *) &dir, (Vec *) &dir);
        PSVECScale((Vec *) &dir, (Vec *) &dir, delta);
        PSVECSubtract(&cam->interest, (Vec *) &dir, &cam->eye);
    }
}

void viewCamApply(HSD_CObj *cobj, DebugCam *cam) {
    f32 t;
    f32 *dp;
    f32 b[3];
    f32 a[3];
    f32 d[3];

    dp = d;
    HSD_CObjGetEyePosition(cobj, (Vec *) a);
    dp[0] = cam->eye.x - a[0];
    dp[1] = cam->eye.y - a[1];
    dp[2] = cam->eye.z - a[2];
    vecScale_80092294(dp, cam->speed);
    a[0] += dp[0];
    a[1] += dp[1];
    a[2] += dp[2];
    HSD_CObjSetEyePosition(cobj, (Vec *) a);
    HSD_CObjGetInterest(cobj, (Vec *) b);
    dp[0] = cam->interest.x - b[0];
    dp[1] = cam->interest.y - b[1];
    dp[2] = cam->interest.z - b[2];
    vecScale_80092294(dp, cam->speed);
    b[0] += dp[0];
    b[1] += dp[1];
    b[2] += dp[2];
    HSD_CObjSetInterest(cobj, (Vec *) b);
    t = HSD_CObjGetRoll(cobj);
    HSD_CObjSetRoll(cobj, cam->speed * (cam->roll - t) + t);
    t = HSD_CObjGetFov(cobj);
    HSD_CObjSetFov(cobj, cam->speed * (cam->fov - t) + t);
}

static inline f32 debugCam_getDistance(DebugCam *cam) {
    Vec d;
    PSVECSubtract((Vec *) &cam->interest, (Vec *) &cam->eye, (Vec *) &d);
    return PSVECMag((Vec *) &d);
}

static inline void debugCam_getDir(DebugCam *cam, Vec *dir) {
    PSVECSubtract((Vec *) &cam->interest, (Vec *) &cam->eye, (Vec *) dir);
    PSVECNormalize((Vec *) dir, (Vec *) dir);
}

static inline void debugCam_getRight(DebugCam *cam, Vec *right) {
    Vec up;
    Vec dir;
    debugCam_getDir(cam, &dir);
    viewCamGetUp(cam, &up);
    PSVECCrossProduct((Vec *) &up, (Vec *) &dir, (Vec *) right);
    PSVECNormalize((Vec *) right, (Vec *) right);
}

/* Move the eye towards or away from the interest. */
static void debugCam_dolly(DebugCam *cam, f32 amount) {
    Vec dir;
    f32 dist;
    if (0.0f != amount) {
        debugCam_getDir(cam, &dir);
        dist = debugCam_getDistance(cam);
        PSVECScale((Vec *) &dir, (Vec *) &dir, dist * (1.0f - 0.1f * amount));
        PSVECSubtract((Vec *) &cam->interest, (Vec *) &dir, (Vec *) &cam->eye);
    }
}

/* Widen the field of view by deg degrees, within limits. */
static inline void debugCam_addFov(DebugCam *cam, f32 deg) {
    cam->fov += deg;
    if (cam->fov < 3.0f) cam->fov = 3.0f;
    if (cam->fov > 160.0f) cam->fov = 160.0f;
}

static void debugCam_zoom(DebugCam *cam, f32 amount) {
    if (0.0f != amount) {
        debugCam_addFov(cam, 0.5f * -amount);
    }
}

/* Field of view in radians. */
static inline f32 debugCam_getFovRad(DebugCam *cam) {
    return 0.01745329238474369f * cam->fov;
}

/* Move the eye and the interest parallel to the screen. */
static inline void debugCam_track(DebugCam *cam, f32 dx, f32 dy) {
    Vec right;
    Vec up;
    f32 dist;
    f32 scale;
    if (0.0f != dx || 0.0f != dy) {
        debugCam_getRight(cam, &right);
        viewCamGetUp(cam, &up);
        dist = debugCam_getDistance(cam);
        scale = 0.03f * (2.0f * (dist * tanf(debugCam_getFovRad(cam) / 2.0f)));
        PSVECScale((Vec *) &right, (Vec *) &right, scale * -dx);
        PSVECScale((Vec *) &up, (Vec *) &up, scale * dy);
        PSVECAdd((Vec *) &cam->interest, (Vec *) &right, (Vec *) &cam->interest);
        PSVECAdd((Vec *) &cam->interest, (Vec *) &up, (Vec *) &cam->interest);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &right, (Vec *) &cam->eye);
        PSVECAdd((Vec *) &cam->eye, (Vec *) &up, (Vec *) &cam->eye);
    }
}

static inline void debugCam_roll(DebugCam *cam, f32 amount) {
    if (0.0f != amount) {
        cam->roll += 0.02617993950843811f * -amount;
    }
}

/* Heading as a binary angle (0x10000 = full turn). */
static inline s32 debugCam_getHeading(HSD_CObj *cobj) {
    MtxPtr mtx = HSD_CObjGetInvViewingMtxPtr(cobj);
    return -mathAtan2(mtx[2][0], mtx[2][2]);
}

void viewCamUpdate(HSD_GObj *gobj) {
    DebugCam *cam;
    HSD_CObj *cobj;
#define STICK_X (padStates[0].subStickX)
#define STICK_Y (padStates[0].subStickY)
    cam = gobj->user_data;
    cobj = gobj->hsd_obj;
    if (viewPad != -1 && viewPad >= -1 && viewPad < 4) {
        if (padStates[0].pressed & 1) cam->mode--;
        if (padStates[0].pressed & 2) cam->mode++;
        if (cam->mode < 0) cam->mode = 6;
        if (cam->mode > 6) cam->mode = 0;
    }
    switch (cam->mode) {
    case 0:
        break;
    case 1:
        viewCamOrbit(cam, STICK_X, STICK_Y);
        debugCam_dolly(cam, padStates[0].analogR - padStates[0].analogL);
        break;
    case 2:
        debugCam_track(cam, STICK_X, STICK_Y);
        break;
    case 3:
        debugCam_dolly(cam, STICK_Y);
        break;
    case 4:
        debugCam_zoom(cam, STICK_Y);
        break;
    case 5:
        debugCam_roll(cam, STICK_X);
        break;
    case 6:
        if (0.0f != STICK_X || 0.0f != STICK_Y) {
            cam->eye.x = 0.0f;
            cam->eye.y = 10.0f;
            cam->eye.z = 40.0f;
            cam->interest.x = 0.0f;
            cam->interest.y = 10.0f;
            cam->interest.z = 0.0f;
            cam->fov = 40.0f;
            cam->roll = 0.0f;
        }
        break;
    }
    viewCamApply(cobj, cam);
    switch (cam->mode) {
    case 0: break;
    case 1: dbgPrintf("<CAMERA> Orbit\n"); break;
    case 2: dbgPrintf("<CAMERA> Tracking\n"); break;
    case 3: dbgPrintf("<CAMERA> Dolly\n"); break;
    case 4: dbgPrintf("<CAMERA> Zoom\n"); break;
    case 5: dbgPrintf("<CAMERA> Roll\n"); break;
    case 6: dbgPrintf("<CAMERA> Reset\n"); break;
    }
    if (cam->mode != 0) {
        Vec eyeVec;
        Vec axisY = { 0.0f, 1.0f, 0.0f };
        Vec v;
        Vec axisX = { -1.0f, 0.0f, 0.0f };
        f32 fov;
        f32 roll;
        f32 angY;
        f32 angX;
        f32 heading;
        HSD_CObjGetEyeVector(cobj, &eyeVec);
        angY = 57.295780181884766f * acosf(PSVECDotProduct((Vec *) &eyeVec, (Vec *) &axisY)) - 90.0f;
        PSVECCrossProduct((Vec *) &axisY, (Vec *) &eyeVec, (Vec *) &v);
        PSVECNormalize((Vec *) &v, (Vec *) &v);
        angX = acosf(PSVECDotProduct((Vec *) &v, (Vec *) &axisX));
        HSD_CObjGetEyePosition(cobj, &v);
        dbgPrintf("Eye");
        dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v.x, v.y, v.z);
        HSD_CObjGetInterest(cobj, &v);
        dbgPrintf("Int");
        dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v.x, v.y, v.z);
        fov = HSD_CObjGetFov(cobj);
        roll = HSD_CObjGetRoll(cobj);
        dbgPrintf("fov%4.2f roll%4.2f\n", fov, 57.295780181884766f * roll);
        heading = 0.0054931640625f * debugCam_getHeading(cobj);
        dbgPrintf("Ang(Y%4.2f,X%4.2f)\n", angY, heading);
    }
}

void viewCamFreeData(void *data) {
    heapFree(&mainHeap, data);
}

static inline void setupCameraGObj(HSD_GObj *obj, u8 kind, HSD_CObj *cobj) {
    gobjSetObj(obj, kind, cobj);
    GObj_SetupGXLinkMax(obj, camGXProc, 0xA);
    obj->gxlink_prios = 0x40100401;
}

static inline HSD_CObj *createDebugCObj(void) {
    HSD_RectU16 scissor;
    HSD_RectF32 viewport;
    Vec v;
    Vec *p;
    HSD_CObj *cobj;

    cobj = HSD_CObjAlloc();
    HSD_CObjSetFlags(cobj, 0);
    HSD_CObjSetProjectionType(cobj, 1);
    HSD_CObjGetViewportf(cobj, &viewport);
    HSD_CObjGetScissor(cobj, &scissor);
    HSD_CObjSetViewportfx4(cobj, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(cobj, 0, 0x280, 0, 0x1E0);
    p = &v;
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 40.0f;
    HSD_CObjSetEyePosition(cobj, p);
    p->x = 0.0f;
    p->y = 10.0f;
    p->z = 0.0f;
    HSD_CObjSetInterest(cobj, p);
    HSD_CObjSetRoll(cobj, 0.0f);
    HSD_CObjSetNear(cobj, 0.1f);
    HSD_CObjSetFar(cobj, 32768.0f);
    HSD_CObjSetOrtho(cobj, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(cobj, 25.0f, 1.27f);
    return cobj;
}

void viewCamCreate(void) {
    HSD_CObj *cobj;
    DebugCam *cam;
    HSD_GObj *obj;

    obj = GObj_Create(0, 0, 0x80);
    cobj = createDebugCObj();
    setupCameraGObj(obj, gobjKindCObj, cobj);
    HSD_GObj_SetupProc(obj, viewCamUpdate, 0);
    cam = (DebugCam *) (heapAlloc(&mainHeap, sizeof(DebugCam)));
    GObj_InitUserData(obj, 0, viewCamFreeData, cam);
    cam->unk0 = 0;
    cam->mode = 0;
    HSD_CObjGetEyePosition(cobj, (Vec *) &cam->eye.x);
    HSD_CObjGetInterest(cobj, (Vec *) &cam->interest.x);
    cam->fov = HSD_CObjGetFov(cobj);
    cam->roll = HSD_CObjGetRoll(cobj);
    cam->speed = 0.1f;
}

void viewCamFree(void) {
    HSD_GObj *gobj = gobjFind(0);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
}

static f32 viewLightShininess = 16.0f;
HSD_WObjDesc viewLightPos = { NULL, { 0.57f, 0.57f, 0.57f }, NULL };
HSD_LObjDesc viewLightDesc = { NULL, NULL, 0xD, 0, { 255, 255, 255, 255 }, &viewLightPos, NULL, &viewLightShininess };
HSD_LObjDesc viewAmbientDesc = { NULL, &viewLightDesc, 0, 0, { 255, 0, 0, 255 }, NULL, NULL, NULL };

void viewLightCreate(void *arg0, s32 unused1, s32 unused2) {
    s32 pad;
    HSD_GObj *h2;
    HSD_GObj *h;
    s32 i;
    HSD_LObj *lobj;
    HSD_LObj *def;
    if (arg0 != 0) {
        for (i = 0;; i++) {
            lobj = lightLoad(arg0, i, 0);
            if (lobj == NULL) break;
            h = GObj_Create(0x6000, 10, 0x80);
            gobjSetObj(h, gobjKindLObj, lobj);
            GObj_SetupGXLink(h, lightGXProc, 0, 0x80);
        }
    } else {
        h2 = GObj_Create(0x6000, 10, 0x80);
        def = HSD_LObjLoadDesc(&viewAmbientDesc);
        gobjSetObj(h2, gobjKindLObj, def);
        GObj_SetupGXLink(h2, lightGXProc, 0, 0x80);
    }
}

void viewLightFree(void) {
    lightFreeAll();
}

void viewModelFreeData(void *data) {
    if (((ViewModel *) data)->motions != NULL) {
        heapFree(&mainHeap, ((ViewModel *) data)->motions);
    }
    heapFree(&mainHeap, data);
}

void viewModelUpdate(HSD_GObj *gobj) {
    HSD_JObj *a = gobj->hsd_obj;
    ViewModel *b = gobj->user_data;
    f32 f, x;
    s32 k[2];
    if (pauseState.active == 0) {
        f = b->turnSpeed;
        if (a == NULL) {
            __assert("jobj.h", 0x40F, "jobj");
        }
        a->rotate.y = a->rotate.y + f;
        if (!(a->flags & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4(a)) {
                    HSD_JObjSetMtxDirtySub(a);
                }
            }
        }
        b->speedY += -0.025;
        if (a == NULL) {
            __assert("jobj.h", 0x3EC, "jobj");
        }
        x = b->speedY + a->translate.y;
        f = x;
        if (x < 0.0f) {
            f = f - b->speedY;
            b->speedY *= -1.0f;
        }
        if (a == NULL) {
            __assert("jobj.h", 0x3B1, "jobj");
        }
        a->translate.y = f;
        if (!(a->flags & 0x2000000)) {
            if (a != NULL) {
                if (!eobj_check4(a)) {
                    HSD_JObjSetMtxDirtySub(a);
                }
            }
        }
        if (b->motions != NULL) {
            motUpdate(&b->motions[0]);
            motUpdate(&b->motions[1]);
            motUpdate(&b->motions[2]);
            motUpdate(&b->motions[3]);
        }
        modelUpdate(b->model);
    }
    if (b->motions != NULL) {
        /* needs the flags read as words: with b->motions[1].flags the address is reused for the call */
        if (((u32 *)b->motions)[0] & 0x10) motDebugPrint(&b->motions[0]);
        if (((u32 *)b->motions)[1 * sizeof(Motion) / 4] & 0x10) motDebugPrint(&b->motions[1]);
        if (((u32 *)b->motions)[2 * sizeof(Motion) / 4] & 0x10) motDebugPrint(&b->motions[2]);
        if (((u32 *)b->motions)[3 * sizeof(Motion) / 4] & 0x10) motDebugPrint(&b->motions[3]);
    }
}

void viewModelLoad(void *arg0, s32 arg1, s32 arg2) {
    Vec pos;
    char name[0x100];
    s32 i, end;
    s32 *grid = viewModelGrid;
    if (arg1 < 0) {
        i = 0;
        end = 1000;
    } else {
        i = arg1;
        end = arg1 + 1;
    }
    for (; i < end; i++) {
        Model *obj = modelCreate(arg0, i, 0x800);
        HSD_JObj *p;
        HSD_GObj *r;
        ViewModel *w;
        u32 *q;
        s32 *gy;
        s32 *gz;
        s32 x;
        if (obj == NULL) break;
        p = obj->jobj;
        obj->flags |= 0x20;
        obj->gobj = GObj_Create(0x8000, 0x1E, 0x80);
        r = obj->gobj;
        gobjSetObj(r, gobjKindJObj, p);
        GObj_SetupGXLink(r, HSD_GObj_JObjCallback, 0x14, 0x80);
        HSD_GObj_SetupProc(r, viewModelUpdate, 0);
        switch (arg2) {
        case 1:
            break;
        case 0:
            if (modelAddAnim(obj, 0, 0) != 0) {
                obj->flags |= 0x40;
                modelHookJoints(obj, 2);
            }
            break;
        }
        w = (ViewModel *)heapAlloc(&mainHeap, 0x38);
        GObj_InitUserData(r, 1, viewModelFreeData, w);
        w->model = obj;
        w->motions = NULL;
        w->motions = motCreate(obj, 4, 4);
        gy = &grid[1];
        gz = &grid[2];
        switch (arg2) {
        case 0: {
            char *c;
            strcpy(name, arg0);
            c = strchr(name, '.');
            if (*c == '.') *c = 0;
            strcat(name, ".");
            strcat(name, "mot");
            q = (u32 *)assetLoad((s32)name, 0x800);
            if (q != NULL) motSetBank(w->motions, 4, 0, (MotBank *)((Asset *) q)->motion);
            break;
        }
        case 1:
            assetMakePath(name, 3, dbgOptions.viewMotionType, 0, 0, ".mot");
            q = (u32 *)assetLoad((s32)name, 0x800);
            if (q != NULL) motSetBank(w->motions, 4, 0, (MotBank *)((Asset *) q)->motion);
            q = (u32 *)assetLoad((s32)"chr/cmn/0000.mot", 0x800);
            if (q != NULL) motSetBank(w->motions, 4, 1, (MotBank *)((Asset *) q)->motion);
            break;
        }
        x = grid[0];
        pos.x = 2.0f * (20.0f * x) / 4.0f;
        pos.y = 4.0f * *gy;
        pos.z = 2.0f * (20.0f * *gz) / 4.0f;
        grid[0] = x >= 4 ? 0 : x + 1;
        if (grid[0] == 0) {
            *gz = *gz >= 4 ? 0 : *gz + 1;
        }
        if (grid[0] == 0 && *gz == 0) (*gy)++;
        eobj_setTranslate(p, &pos);
        w->speedY = 0.0f;
        w->turnSpeed = 0.010181088f * HSD_Randf() + 0.002908882f;
        w->turnSpeed = 0.0f;
    }
}

void viewLoad(void) {
    u8 sp8[0x100];

    viewModelGrid[0] = 0;
    viewModelGrid[1] = 0;
    viewModelGrid[2] = 0;
    switch (viewPad) {
    case 0:
        assetMakePath((char *) sp8, dbgOptions.viewDir, dbgOptions.viewType, dbgOptions.viewBody, dbgOptions.viewNo, ".dat");
        viewModelLoad(sp8, -1, 0);
        viewLightCreate(sp8, -1, 0);
        break;
    case 1:
        assetMakePath((char *) sp8, dbgOptions.viewDir, dbgOptions.viewType, dbgOptions.viewBody, dbgOptions.viewNo, ".dat");
        viewModelLoad(sp8, -1, 1);
        viewLightCreate(sp8, -1, 0);
        break;
    case 2:
        assetMakePath((char *) sp8, 1, dbgOptions.type[0], dbgOptions.body[0], 0, ".dat");
        viewModelLoad(sp8, -1, 0);
        viewLightCreate(sp8, -1, 0);
        assetMakePath((char *) sp8, 1, dbgOptions.type[1], dbgOptions.body[1], 0, ".dat");
        viewModelLoad(sp8, -1, 0);
        assetMakePath((char *) sp8, 1, dbgOptions.type[2], dbgOptions.body[2], 0, ".dat");
        viewModelLoad(sp8, -1, 0);
        assetMakePath((char *) sp8, 1, dbgOptions.type[3], dbgOptions.body[3], 0, ".dat");
        viewModelLoad(sp8, -1, 0);
        break;
    case -1:
        break;
    }
}

void viewPartSet(ModelJoint *joint, s32 arg1, f32 *arg2) {
    if (joint != NULL && joint->jobj != NULL) {
        switch (arg1) {
        case 0:
            joint->translate.x = arg2[0];
            joint->translate.y = arg2[1];
            joint->translate.z = arg2[2];
            joint->translateW = arg2[3];
            break;
        case 1:
            joint->scale.x = arg2[0];
            joint->scale.y = arg2[1];
            joint->scale.z = arg2[2];
            joint->scaleW = arg2[3];
            break;
        case 2: {
            f32 s = 0.01745329238474369f;
            joint->rotate.x = s * arg2[0];
            joint->rotate.y = s * arg2[1];
            joint->rotate.z = s * arg2[2];
            break;
        }
        }
        joint->flags |= 0x1C0;
        joint->flags |= 5;
    }
}

static inline void *eobj_getRObj(HSD_JObj *o) {
    if (o == NULL) {
        __assert("jobj.h", 0x193, "jobj");
    }
    return o->robj;
}

static inline void eobj_getRotation(HSD_JObj *o, Quaternion *rotate) {
    if (o == NULL) {
        __assert("jobj.h", 0x2B9, "jobj");
    }
    *rotate = o->rotate;
}

static inline void eobj_getScale(HSD_JObj *o, Vec *scale) {
    if (o == NULL) {
        __assert("jobj.h", 0x335, "jobj");
    }
    *scale = o->scale;
}

static inline void eobj_getTranslate(HSD_JObj *o, Vec *translate) {
    if (o == NULL) {
        __assert("jobj.h", 0x3D1, "jobj");
    }
    *translate = o->translate;
}

static inline f32 (*eobj_getMtx(HSD_JObj *o))[4] {
    if (o == NULL) {
        __assert("jobj.h", 0x476, "jobj");
    }
    jobjSetupDirtyMtx(o);
    return o->mtx;
}

static inline void setCameraTargetJObj(HSD_JObj *o) {
    DebugCam *cam = HSD_GObjGetUserData(gobjFind(0));
    f32 (*mtx)[4] = eobj_getMtx(o);
    cam->interest.x = mtx[0][3];
    cam->interest.y = mtx[1][3];
    cam->interest.z = mtx[2][3];
}

static inline void setCameraTarget(DebugCam *cam, f32 (*mtx)[4]) {
    cam->interest.x = mtx[0][3];
    cam->interest.y = mtx[1][3];
    cam->interest.z = mtx[2][3];
}

static inline void printVec(f32 *v) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", v[0], v[1], v[2]);
}

static inline void printQuat(f32 *q) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", q[0], q[1], q[2], q[3]);
}

static inline void printMtx(f32 (*mtx)[4]) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[0][0], mtx[0][1], mtx[0][2], mtx[0][3]);
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[1][0], mtx[1][1], mtx[1][2], mtx[1][3]);
    dbgPrintf("(%4.2f,%4.2f,%4.2f,%4.2f)\n", mtx[2][0], mtx[2][1], mtx[2][2], mtx[2][3]);
}

/* Prints an angle vector in degrees */
static inline void printRotation(f32 *v) {
    dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", 57.295776f * v[0], 57.295776f * v[1], 57.295776f * v[2]);
}

/* Reads the translation, scale or rotation (in degrees) of a slot; viewPartSet writes it back */
static inline void getSlotValue(ModelJoint *slot, s32 mode, f32 *value) {
    if (slot != NULL && slot->jobj != NULL) {
        switch (mode) {
        case 0:
            value[0] = slot->translate.x;
            value[1] = slot->translate.y;
            value[2] = slot->translate.z;
            value[3] = slot->translateW;
            break;
        case 1:
            value[0] = slot->scale.x;
            value[1] = slot->scale.y;
            value[2] = slot->scale.z;
            value[3] = slot->scaleW;
            break;
        case 2:
            value[0] = 57.295776f * slot->rotate.x;
            value[1] = 57.295776f * slot->rotate.y;
            value[2] = 57.295776f * slot->rotate.z;
            break;
        }
    }
}

static inline void adjustModelSlot(ViewMenu *menu, Model *model, f32 *value, f32 *step, s32 axis) {
    if (menu->bone >= 0) {
        if (padAll.pressed & 0x100) {
            model->joints[menu->bone].flags ^= 5;
        }
        if (padAll.pressed & 0x200) {
            model->joints[menu->bone].flags ^= 2;
        }
        if (padAll.repeat & 0x80000) {
            value[axis] += step[menu->axis];
            viewPartSet(&model->joints[menu->bone], menu->axis, value);
        }
        if (padAll.repeat & 0x40000) {
            value[axis] -= step[menu->axis];
            viewPartSet(&model->joints[menu->bone], menu->axis, value);
        }
    }
}

s32 viewMenuModel(ViewMenu *menu, u16 arg1) {
    Model *model;
    HSD_JObj *jobj;
    f32 value[4];
    f32 step[4] = { 0.1f, 0.05f, 1.0f, 0.01f };
    ModelJoint *slot;
    DebugCam *cam;
    s32 item;

    if (modelGetCount() == 0) {
        menu->modelNo = 0;
        menu->bone = -1;
        return 0;
    }
    if (menu->modelNo >= modelGetCount()) {
        menu->modelNo = 0;
    }
    model = modelGetNth(menu->modelNo);
    if (model->count <= 0) {
        menu->bone = -1;
    } else if (menu->bone < 0) {
        menu->bone = 0;
    }
    if (menu->bone >= 0) {
        jobj = model->joints[menu->bone].jobj;
    }
    if (menu->bone >= 0) {
        getSlotValue(&model->joints[menu->bone], menu->axis, value);
    }
    item = arg1;
    switch (item) {
    case 0x100:
        dbgPrintf("<MODEL MENU>\n");
        break;
    case 1:
        if (!(padAll.held & 0xF)) {
            if (menuAdjustValue(&menu->modelNo, 0, modelGetCount() - 1, 1) != 0) {
                Model *next = modelGetNth(menu->modelNo);
                if (next->count <= 0) {
                    menu->bone = -1;
                } else if (menu->bone >= next->count) {
                    menu->bone = 0;
                }
                if (menu->bone >= 0) {
                    jobj = next->joints[menu->bone].jobj;
                } else {
                    jobj = NULL;
                }
                if (jobj != NULL) {
                    cam = HSD_GObjGetUserData(gobjFind(0));
                    setCameraTarget(cam, eobj_getMtx(jobj));
                }
            }
            switch (viewPad) {
            case -1:
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                if (padAll.repeat & 0x800) {
                    char name[0x100];
                    assetMakePath(name, 1, dbgOptions.type[2], dbgOptions.body[2], 0, ".dat");
                    viewModelLoad(name, -1, 0);
                }
                if (padAll.repeat & 0x400) {
                    char name[0x100];
                    assetMakePath(name, 1, dbgOptions.type[3], dbgOptions.body[3], 0, ".dat");
                    viewModelLoad(name, -1, 0);
                }
                if (padAll.repeat & 0x200) {
                    modelFreeTree(modelGetNth(0));
                }
                break;
            }
        }
        break;
    case 0x101:
        dbgPrintf("MODEL    %d/%d\n", menu->modelNo, modelGetCount());
        break;
    case 2:
        if (!(padAll.held & 0xF)) {
            if (menu->bone >= 0 && menuAdjustValue(&menu->bone, 0, (s32)(s16)(model->count - 1), 1) != 0) {
                if (menu->bone >= 0) {
                    jobj = model->joints[menu->bone].jobj;
                }
                if (jobj != NULL) {
                    setCameraTargetJObj(jobj);
                }
            }
            if (padAll.pressed & 0x100) {
                menu->lockCam ^= 1;
            }
            if (padAll.pressed & 0x800) {
                if (jobj != NULL) {
                    if (jobj->flags & 0x10) {
                        HSD_JObjClearFlagsAll((HSD_JObj *) jobj, 0x10);
                    } else {
                        HSD_JObjSetFlagsAll((HSD_JObj *) jobj, 0x10);
                    }
                }
            }
            if (padAll.pressed & 0x400) {
                if (jobj != NULL) {
                    slot = &model->joints[menu->bone];
                    if (slot->dobj != NULL) {
                        slot->dobj->flags ^= 1;
                    }
                }
            }
        }
        break;
    case 0x102: {
        s16 bone = menu->bone;
        if (bone >= 0) {
            dbgPrintf("BONE     %d/%d(%x) ", bone, model->count, jobj);
        } else {
            dbgPrintf("BONE     %d ", bone);
        }
        if (menu->lockCam != 0) {
            dbgPrintf("LOCK ");
        }
        dbgPrintf("A:LOCK Y:JOBJ X:DOBJ\n");
        break;
    }
    case 3:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->axis, 0, 2, 1);
            if (padAll.pressed & 0x100) {
                model->joints[menu->bone].flags ^= 5;
            }
        }
        break;
    case 0x103:
        dbgPrintf("TSR      ");
        switch (menu->axis) {
        case 0: dbgPrintf("TRANS\n"); break;
        case 1: dbgPrintf("SCALE\n"); break;
        case 2: dbgPrintf("ROTATE\n"); break;
        case 3: dbgPrintf("QUAT\n"); break;
        }
        break;
    case 4:
        adjustModelSlot(menu, model, value, step, 0);
        break;
    case 0x104:
        dbgPrintf("X %4.2f\n", value[0]);
        break;
    case 5:
        adjustModelSlot(menu, model, value, step, 1);
        break;
    case 0x105:
        dbgPrintf("Y %4.2f\n", value[1]);
        break;
    case 6:
        adjustModelSlot(menu, model, value, step, 2);
        break;
    case 0x106:
        dbgPrintf("Z %4.2f\n", value[2]);
        break;
    case 7:
        adjustModelSlot(menu, model, value, step, 3);
        break;
    case 0x107:
        dbgPrintf("W %4.2f\n", value[3]);
        break;
    case 0x1FF:
        menu->target = NULL;
        if (menu->jobj != NULL) {
            menu->jobj = NULL;
        }
        dbgPrintf("\n");
        if (menu->bone >= 0) {
            HSD_JObj *obj;
            slot = &model->joints[menu->bone];
            obj = slot->jobj;
            if (slot->jobj != NULL) {
                Vec rot;
                Quaternion quat;
                Vec v;
                f32 pos[3];
                s32 angle;
                HSD_Joint *joint = slot->joint;
                dbgPrintf("JOBJ%x DOBJ%x ROBJ%x\n", obj, HSD_JObjGetDObj(obj), eobj_getRObj(obj));
                dbgPrintf("ID%x FLAG%x\n", obj->id, HSD_JObjGetFlags(obj));
                eobj_getTranslate(obj, &v);
                dbgPrintf("T");
                printVec(&v.x);
                eobj_getScale(obj, &v);
                dbgPrintf("S");
                printVec(&v.x);
                eobj_getRotation(obj, &quat);
                dbgPrintf("R");
                rot.x = 57.295776f * quat.x;
                rot.y = 57.295776f * quat.y;
                rot.z = 57.295776f * quat.z;
                dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", rot.x, rot.y, rot.z);
                dbgPrintf("MTX\n");
                printMtx(eobj_getMtx(obj));
                dbgPrintf("JOINT%x\n", joint);
                dbgPrintf("T");
                printVec(&joint->position.x);
                dbgPrintf("S");
                printVec(&joint->scale.x);
                dbgPrintf("R");
                printRotation(&joint->rotation.x);
                dbgPrintf("TSR%x FLAG%x DOBJ%x\n", &model->joints[menu->bone], model->joints[menu->bone].flags, model->joints[menu->bone].dobj);
                dbgPrintf("T");
                printVec(&model->joints[menu->bone].translate.x);
                dbgPrintf("S");
                printVec(&model->joints[menu->bone].scale.x);
                dbgPrintf("R");
                printRotation(&model->joints[menu->bone].rotate.x);
                dbgPrintf("Q");
                printQuat(&model->joints[menu->bone].quat.x);
                dbgPrintf("BASEM\n");
                printMtx(model->joints[menu->bone].mtx);
                modelGetPos(model, pos);
                angle = modelGetAngle(model);
                dbgPrintf("POS");
                printVec(pos);
                dbgPrintf("ROLL(%4.2f)\n", 0.0054931640625f * (f32)angle);
                menu->jobj = obj;
                menu->target = obj;
            } else {
                HSD_DObj *dobj = slot->dobj;
                dbgPrintf("TSR%x FLAG%x DOBJ%x\n", slot, slot->flags, dobj);
            }
        }
        break;
    default:
        return 1;
    }
    return 0;
}

void jobjSetupDirtyMtx(HSD_JObj *o) {
    if (o == NULL || !eobj_check4(o)) {
        return;
    }
    HSD_JObjSetupMatrixSub(o);
}

void viewCountTObj(HSD_JObj *o) {
    s32 ok;
    HSD_DObj *dobj;
    if (o->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->u.dobj != NULL) {
            for (dobj = o->u.dobj; dobj != NULL; dobj = dobj->next) {
                HSD_MObj *mobj = dobj->mobj;
                if (mobj != NULL && mobj->tobj != NULL) {
                    HSD_TObj *tobj = mobj->tobj;
                    while (tobj != NULL) {
                        viewTObjCount++;
                        tobj = tobj->next;
                    }
                }
            }
        }
    }
}

void viewFindTObj(HSD_JObj *o) {
    s32 ok;
    HSD_DObj *dobj;
    if (o->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        if (o->u.dobj != NULL) {
            for (dobj = o->u.dobj; dobj != NULL; dobj = dobj->next) {
                HSD_MObj *mobj = dobj->mobj;
                if (mobj != NULL && mobj->tobj != NULL) {
                    HSD_TObj *tobj = mobj->tobj;
                    while (tobj != NULL) {
                        if (viewTObjCount == viewTObjWanted) {
                            viewTObjFound = tobj;
                        }
                        viewTObjCount++;
                        tobj = tobj->next;
                    }
                }
            }
        }
    }
}

void viewMenuFree(void *data) {
    heapFree(&mainHeap, data);
}

#pragma push
#pragma dont_inline on
#pragma opt_propagation off
void viewMenuUpdate(HSD_GObj *gobj) {
    f32 sp24[3];
    f32 sp18[3];
    f32 sp0c[3];
    ViewMenu *menu;
    Model *model;
    s32 n;
    u32 *in;

    menu = gobj->user_data;
    if (dbgOptions.debug != 0) {
        switch (viewPad) {
        case 0:
        case 1:
        case 2:
            if (padStates[0].pressed & 8) {
                menu->page = menu->page - 1;
            }
            if (padStates[0].pressed & 4) {
                menu->page = menu->page + 1;
            }
            if (menu->page < 0) {
                menu->page = 5;
            }
            if (menu->page > 5) {
                menu->page = 0;
            }
            break;
        case -1:
        case 3:
            break;
        }
    }
    switch (menu->page) {
    case 1:
        dbgMenuRun(&menu->menus[0]);
        break;
    case 2:
        dbgMenuRun(&menu->menus[1]);
        break;
    case 3:
        dbgMenuRun(&menu->menus[2]);
        break;
    case 4:
        dbgMenuRun(&menu->menus[3]);
        break;
    case 5:
        if (modelGetCount() == 0) {
            menu->modelNo = 0;
            menu->bone = -1;
        } else {
            if (menu->modelNo >= modelGetCount()) {
                menu->modelNo = 0;
            }
            model = modelGetNth(menu->modelNo);
            if (model->count != 0) {
                sp24[2] = 0.0f;
                sp24[1] = 0.0f;
                sp24[0] = 0.0f;
                in = &padAll.held;
                if (*in & 0x10000) {
                    sp24[2] = -0.5f;
                    modelMove(model, sp24);
                }
                if (*in & 0x20000) {
                    sp24[2] = 0.5f;
                    modelMove(model, sp24);
                }
                if (*in & 0x40000) {
                    sp24[0] = -0.5f;
                    modelMove(model, sp24);
                }
                if (*in & 0x80000) {
                    sp24[0] = 0.5f;
                    modelMove(model, sp24);
                }
                if (*in & 0x40) {
                    modelRotate(model, 0x38E);
                }
                if (*in & 0x20) {
                    modelRotate(model, -0x38E);
                }
                modelGetPos(model, sp18);
                n = modelGetAngle(model);
                dbgPrintf("<FREE MOVE>\n");
                dbgPrintf("POS");
                dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", sp18[0], sp18[1], sp18[2]);
                dbgPrintf("ROLL(%4.2f)\n", 0.0054931640625f * (f32)n);
            }
        }
        break;
    }
    if (menu->target != 0 && menu->lockCam != 0) {
        HSD_GObj *t = gobjFind(0);
        HSD_JObj *q = menu->target;
        DebugCam *r = t->user_data;
        if (!q) {
            __assert("jobj.h", 0x476, "jobj");
        }
        jobjSetupDirtyMtx(q);
        r->interest.x = q->mtx[0][3];
        r->interest.y = q->mtx[1][3];
        r->interest.z = q->mtx[2][3];
    }
}
#pragma pop

void viewMenuCreate(void) {
    HSD_GObj *h = GObj_Create(0x9000, 0x14, 0x80);
    ViewMenu *p;

    HSD_GObj_SetupProc(h, viewMenuUpdate, 0);
    GObj_SetupGXLink(h, viewMenuDraw, 0x1E, 0x80);
    p = (ViewMenu *) heapAlloc(&mainHeap, sizeof(ViewMenu));
    GObj_InitUserData(h, 0, viewMenuFree, p);
    p->unkA8 = 0;
    p->page = 0;
    switch (viewPad) {
    case 3:
        p->page = 4;
        break;
    case 2:
    case 1:
    case 0:
        break;
    }
    p->target = NULL;
    p->jobj = NULL;
    dbgMenuInit(&p->menus[0], viewMenuModel, 6);
    p->menus[0].moveKind = 1;
    p->menus[0].arg = p;
    dbgMenuInit(&p->menus[1], viewMenuMotion, 6);
    p->menus[1].moveKind = 1;
    p->menus[1].arg = p;
    dbgMenuInit(&p->menus[2], viewMenuTexture, 1);
    p->menus[2].moveKind = 1;
    p->menus[2].arg = p;
    dbgMenuInit(&p->menus[3], viewMenuTxg, 4);
    p->menus[3].moveKind = 1;
    p->menus[3].arg = p;
    p->modelNo = 0;
    p->bone = -1;
    p->axis = 0;
    p->lockCam = 0;
    p->motionNo = 0;
    p->loop = 1;
    p->reverse = 0;
    p->move = 0;
    p->debug = 1;
    p->speed = 0x64;
    p->tobj = NULL;
    p->textureNo = 0;
    p->textures = NULL;
    p->txgNo = 0;
    p->group = 0;
    p->image = 0;
    p->palette = 0;
}

void viewMenuDraw(HSD_GObj *gobj, u32 pass) {
    ViewMenu *menu;
    f32 sp[3];
    s32 pad;
    if (pass == 0) {
        menu = gobj->user_data;
        if (viewPad != -1 && viewPad >= -1 && viewPad < 4) {
            HSD_CObjGetInterest(gobjFind(0)->hsd_obj, (Vec *) sp);
            viewDrawCross(sp, 0x80, 0x80, 0x80, 0x80);
            if (menu->target != NULL) {
                viewDrawJoint(menu->target);
            }
            if (dbgOptions.stageDisp & 2) {
                viewDrawGrid();
                viewDrawAxes();
            }
            if (menu->page == 3 && menu->target != NULL && menu->tobj != NULL) {
                viewDrawTexture(menu->tobj);
            }
            if (menu->page == 4 && menu->textures != NULL) {
                texDrawPreview(menu->textures, menu->group, menu->image, menu->palette, 0);
            }
        }
    }
}

s32 viewMenuMotion(ViewMenu *menu, u16 arg1) {
    s32 pad[20];
    Model *o;
    Motion *f;
    ViewModel *q;
    u32 fl;
    u32 *in;
    s32 key;
    if (modelGetCount() == 0) {
        *&menu->modelNo = 0;
        menu->bone = -1;
        return 0;
    }
    if (*&menu->modelNo >= modelGetCount()) {
        return 0;
    }
    o = modelGetNth(*&menu->modelNo);
    if (o->count < 0) {
        menu->bone = -1;
    } else if (menu->bone < 0) {
        menu->bone = 0;
    }
    key = arg1;
    if (!(arg1 & 0x100)) {
        in = &padAll.pressed;
        if (in[0] & 0x100) {
            q = o->gobj->user_data;
            f = q->motions;
            if (f != NULL) {
                fl = 0;
                if (menu->loop != 0) fl |= 8;
                if (menu->reverse != 0) fl |= 4;
                if (menu->move != 0) fl |= 0x20;
                if (menu->debug != 0) fl |= 0x10;
                f->flags &= ~0x3D;
                q->motions->flags |= fl;
                q->motions->flags |= 0x40;
                motStart(q->motions, menu->motionNo, 0.0f);
            }
        }
        if (in[0] & 0x200) {
            ((ViewModel *) o->gobj->user_data)->motions->flags ^= 1;
        }
    }
    switch (key) {
    case 0x100:
        dbgPrintf("<MOTION MENU> (model%d)\n", *&menu->modelNo);
        break;
    case 1:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->motionNo, 0, 0x999, 1);
        }
        break;
    case 0x101:
        dbgPrintf("MOT NO    %03x\n", menu->motionNo);
        break;
    case 2:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->loop, 0, 1, 1) != 0) {
            ViewModel *q2 = o->gobj->user_data;
            if (q2->motions != NULL) {
                Motion *f2 = q2->motions;
                fl = 0;
                if (menu->loop != 0) fl |= 8;
                if (menu->reverse != 0) fl |= 4;
                if (menu->move != 0) fl |= 0x20;
                if (menu->debug != 0) fl |= 0x10;
                f2->flags &= ~0x3C;
                q2->motions->flags |= fl;
            }
        }
        break;
    case 0x102:
        dbgPrintf("MOT LOOP  %3d\n", menu->loop);
        break;
    case 3:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->reverse, 0, 1, 1) != 0) {
            q = o->gobj->user_data;
            f = q->motions;
            if (f != NULL) {
                fl = 0;
                if (menu->loop != 0) fl |= 8;
                if (menu->reverse != 0) fl |= 4;
                if (menu->move != 0) fl |= 0x20;
                if (menu->debug != 0) fl |= 0x10;
                f->flags &= ~0x3C;
                q->motions->flags |= fl;
                motBindTracks(q->motions);
            }
        }
        break;
    case 0x103:
        dbgPrintf("MOT REV   %3d\n", menu->reverse);
        break;
    case 4:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->move, 0, 1, 1) != 0) {
            q = o->gobj->user_data;
            f = q->motions;
            if (f != NULL) {
                fl = 0;
                if (menu->loop != 0) fl |= 8;
                if (menu->reverse != 0) fl |= 4;
                if (menu->move != 0) fl |= 0x20;
                if (menu->debug != 0) fl |= 0x10;
                f->flags &= ~0x3C;
                q->motions->flags |= fl;
                motBindTracks(q->motions);
            }
        }
        break;
    case 0x104:
        dbgPrintf("MOT MOVE  %3d\n", menu->move);
        break;
    case 5:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->debug, 0, 1, 1) != 0) {
            ViewModel *q2 = o->gobj->user_data;
            if (q2->motions != NULL) {
                Motion *f2 = q2->motions;
                fl = 0;
                if (menu->loop != 0) fl |= 8;
                if (menu->reverse != 0) fl |= 4;
                if (menu->move != 0) fl |= 0x20;
                if (menu->debug != 0) fl |= 0x10;
                f2->flags &= ~0x3C;
                q2->motions->flags |= fl;
            }
        }
        break;
    case 0x105:
        dbgPrintf("MOT DEBUG %3d\n", menu->debug);
        break;
    case 6:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->speed, -0x3e7, 0x3e7, 1) != 0) {
            q = o->gobj->user_data;
            if (q->motions != NULL) {
                q->motions->timeStep = ((1.0f / 60.0f) * (f32)menu->speed) / 100.0f;
            }
        }
        break;
    case 0x106:
        dbgPrintf("MOT SPEED %3d\n", menu->speed);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

static inline s32 viewCountTObjs(Model *model) {
    HSD_JObj *jobj = model->jobj;
    if (jobj == 0) {
        return 0;
    }
    viewTObjCount = 0;
    HSD_JObjWalkTree(jobj, (HSD_JObjWalkTreeCallback) viewCountTObj, NULL);
    return viewTObjCount;
}

static inline HSD_TObj *viewGetTObj(Model *model, s32 index) {
    HSD_JObj *jobj = model->jobj;
    if (jobj == 0) {
        return 0;
    }
    viewTObjWanted = index;
    viewTObjCount = 0;
    viewTObjFound = 0;
    HSD_JObjWalkTree(jobj, (HSD_JObjWalkTreeCallback) viewFindTObj, NULL);
    return viewTObjFound;
}

s32 viewMenuTexture(ViewMenu *menu, u16 arg1) {
    Model *model;
    s32 n;
    s32 sz;
    if (modelGetCount() == 0) {
        menu->modelNo = 0;
        menu->bone = -1;
        return 0;
    }
    if (menu->modelNo >= modelGetCount()) {
        return 0;
    }
    model = modelGetNth(menu->modelNo);
    if (model->count < 0) {
        menu->bone = -1;
    } else if (menu->bone < 0) {
        menu->bone = 0;
    }
    n = viewCountTObjs(model);
    switch (arg1) {
    case 0x100:
        dbgPrintf("<TEXTURE MENU> (model%d)\n", menu->modelNo);
        break;
    case 1:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->textureNo, 0, n - 1, 1);
            menu->tobj = viewGetTObj(model, menu->textureNo);
        }
        break;
    case 0x101:
        dbgPrintf("TEXTURE NO    %d/%d\n", menu->textureNo, n);
        break;
    case 0x1FF:
        if (menu->tobj == NULL) {
            break;
        }
        sz = texGetSize(menu->tobj->imagedesc->format, menu->tobj->imagedesc->width, menu->tobj->imagedesc->height);
        dbgPrintf("\n");
        dbgPrintf("TOBJ%x object%x next%x id%x\n", menu->tobj, menu->tobj->parent, menu->tobj->next, menu->tobj->id);
        dbgPrintf("R(%4.2f,%4.2f,%4.2f)\n", 57.295776f * menu->tobj->rotate.x, 57.295776f * menu->tobj->rotate.y, 57.295776f * menu->tobj->rotate.z);
        dbgPrintf("S(%4.2f,%4.2f,%4.2f)\n", menu->tobj->scale.x, menu->tobj->scale.y, menu->tobj->scale.z);
        dbgPrintf("T(%4.2f,%4.2f,%4.2f)\n", menu->tobj->translate.x, menu->tobj->translate.y, menu->tobj->translate.z);
        dbgPrintf("wrqp%x,%x\n", menu->tobj->wrap_s, menu->tobj->wrap_t);
        dbgPrintf("repeat%x,%x\n", menu->tobj->repeat_s, menu->tobj->repeat_t);
        dbgPrintf("flag%x blending%4.2f\n", menu->tobj->flags, menu->tobj->blending);
        dbgPrintf("imagedesc %x\n", menu->tobj->imagedesc);
        if (menu->tobj->imagedesc != NULL) {
            dbgPrintf("  image_ptr %x\n", menu->tobj->imagedesc->img_ptr);
            dbgPrintf("  size      %3dKB(%d)\n", (sz + 1) / 1024, sz);
            dbgPrintf("  width     %d\n", menu->tobj->imagedesc->width);
            dbgPrintf("  height    %d\n", menu->tobj->imagedesc->height);
            dbgPrintf("  format    ");
            switch (menu->tobj->imagedesc->format) {
            case 8: dbgPrintf("GX_TF_C4    \n"); break;
            case 9: dbgPrintf("GX_TF_C8    \n"); break;
            case 10: dbgPrintf("GX_TF_C14X2 \n"); break;
            case 0: dbgPrintf("GX_TF_I4    \n"); break;
            case 1: dbgPrintf("GX_TF_I8    \n"); break;
            case 2: dbgPrintf("GX_TF_IA4   \n"); break;
            case 3: dbgPrintf("GX_TF_IA8   \n"); break;
            case 4: dbgPrintf("GX_TF_RGB565\n"); break;
            case 5: dbgPrintf("GX_TF_RGB5A3\n"); break;
            case 6: dbgPrintf("GX_TF_RGBA8 \n"); break;
            case 14: dbgPrintf("GX_TF_CMPR  \n"); break;
            default: dbgPrintf("%x\n", menu->tobj->imagedesc->format); break;
            }
            dbgPrintf("  mipmap    %x\n", menu->tobj->imagedesc->mipmap);
            dbgPrintf("  minLOD    %x\n", menu->tobj->imagedesc->minLOD);
            dbgPrintf("  maxLOD    %x\n", menu->tobj->imagedesc->maxLOD);
        }
        dbgPrintf("tlut %x\n", menu->tobj->tlut);
        if (menu->tobj->tlut != NULL) {
            dbgPrintf("  lut       %x\n", menu->tobj->tlut->lut);
            dbgPrintf("  fmt       ");
            switch (menu->tobj->tlut->fmt) {
            case 0: dbgPrintf("GX_TL_IA8   \n"); break;
            case 1: dbgPrintf("GX_TL_RGB565\n"); break;
            case 2: dbgPrintf("GX_TL_RGB5A3\n"); break;
            default: dbgPrintf("%x\n", menu->tobj->tlut->fmt); break;
            }
            dbgPrintf("  tlut_name %x\n", menu->tobj->tlut->tlut_name);
            dbgPrintf("  n_entries %x\n", menu->tobj->tlut->n_entries);
        }
        break;
    default:
        return 1;
    }
    return 0;
}
s32 viewMenuTxg(ViewMenu *menu, u16 cmd) {
    s32 n;
    menu->textures = NULL;
    n = assetGetCount(8, 0);
    if (n == 0) {
        return 0;
    }
    if (menu->txgNo >= n) {
        menu->txgNo = 0;
        menu->group = 0;
        menu->image = 0;
        menu->palette = 0;
    }
    menu->textures = (Txg *) assetGetNth(8, 0, menu->txgNo)->textures;
    switch (cmd) {
    case 0x100:
        dbgPrintf("<TXG MENU>\n");
        break;
    case 1:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->txgNo, 0, n - 1, 1);
            menu->textures = (Txg *) assetGetNth(8, 0, menu->txgNo)->textures;
            menu->group = 0;
            menu->image = 0;
            menu->palette = 0;
        }
        break;
    case 0x101:
        dbgPrintf("TXG   NO    %d/%d\n", menu->txgNo, n);
        break;
    case 2:
        if (!(padAll.held & 0xF)) {
            if (menuAdjustValue(&menu->group, 0, menu->textures->count - 1, 1) != 0) {
                menu->image = 0;
            }
        }
        break;
    case 0x102:
        dbgPrintf("GROUP NO    %d/%d\n", menu->group, menu->textures->count);
        break;
    case 3:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->image, 0, menu->textures->entries[menu->group]->count - 1, 1);
        }
        break;
    case 0x103:
        dbgPrintf("TEX   NO    %d/%d\n", menu->image, menu->textures->entries[menu->group]->count);
        break;
    case 4:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->palette, 0, 0x3E7, 1);
        }
        break;
    case 0x104:
        dbgPrintf("TLUT  NO    %d\n", menu->palette);
        break;
    case 0x1FF:
        texPrintInfo(menu->textures, menu->group, menu->image, menu->palette, 0);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 viewRun(s32 arg0) {
    extern void viewCamCreate(void);
    char path[0x100];
    HSD_GObj *gobj;

    viewPad = arg0;
    viewSpeedTest(0);
    switch (viewPad) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        assetMakePath(path, dbgOptions.viewDir, dbgOptions.viewType, dbgOptions.viewBody, dbgOptions.viewNo, ".txg");
        txgLoad((s32)path, 0x800);
        break;
    }
    viewCamCreate();
    viewMenuCreate();
    viewLoad();
    assetReport(0);
    fn_800C9A68();
    drawInit(0x100, 0);
    pauseInit(1);
    frameInit(0);
    frameLoopBegin();
    fadeFromTo(0, 255.0f, 0.0f, 30.0f);
    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
    fadeStart(0, 4);
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = HSD_PadGetRawQueueCount();
        while (sysWork.padCount != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                sysWork.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            sysWork.padCount--;
        }
        frameWait();
        fileUpdate(0);
        sysWork.padCount = 0;
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            taskSendAll(1);
            sysWork.result = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    modelFreeAll();
    gobj = gobjFind(0x9000);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
    lightFreeAll();
    gobj = gobjFind(0);
    if (gobj != NULL) {
        HSD_GObjFree(gobj);
    }
    assetFreeByFlags(0xFF, 0x10000);
    return sysWork.result;
}

s32 fightTestRun(u32 arg0) {

    viewPad = -1;
    fn_800C9A68();
    drawInit(0x100, 0);
    if (!(arg0 & 1)) {
        pauseInit(1);
    } else {
        pauseInit(2);
    }
    frameInit(0);
    frameLoopBegin();
    gamePreload(dbgOptions.stage, dbgOptions.type[0], dbgOptions.body[0], dbgOptions.type[1], dbgOptions.body[1], 2);
    gameWork.stage = dbgOptions.stage;
    fightCreate(0);
    chrCreate(0, dbgOptions.cpu[0], dbgOptions.type[0], dbgOptions.body[0], dbgOptions.chrFlags[0], dbgOptions.life[0], 0);
    chrCreate(1, dbgOptions.cpu[1], dbgOptions.type[1], dbgOptions.body[1], dbgOptions.chrFlags[1], dbgOptions.life[1], 0);
    gameApplyOptions(&optionData);
    gameApplyDebugMenu(&dbgOptions);
    if (!(arg0 & 0x10)) {
        sysWork.result = 0;
        sysWork.unk50 = 0;
        while (sysWork.result >= 0) {
            sysWork.padCount = HSD_PadGetRawQueueCount();
            while (sysWork.padCount != 0) {
                padUpdate();
                if (pauseUpdate(&padAll) < 0) {
                    taskSendAll(1);
                    sysWork.result = -1;
                }
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                sysWork.padCount--;
            }
            frameWait();
            fileUpdate(0);
            frameRender();
            sysWork.padCount = 0;
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                sysWork.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            framePresent();
            taskSendAll(8);
        }
    } else {
        sysWork.result = 0;
        sysWork.unk50 = 0;
        while (sysWork.result >= 0) {
            sysWork.padCount = HSD_PadGetRawQueueCount();
            while (sysWork.padCount != 0) {
                padUpdate();
                if (pauseUpdate(&padAll) < 0) {
                    taskSendAll(1);
                    sysWork.result = -1;
                }
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                sysWork.padCount--;
            }
            frameWait();
            fileUpdate(0);
            sysWork.padCount = 0;
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                sysWork.result = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            taskSendAll(8);
            frameDraw();
        }
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return sysWork.result;
}
