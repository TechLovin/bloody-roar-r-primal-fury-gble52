/* 0x80142A5C-0x801458F8. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/video.h"
#include "sysdolphin/baselib/wobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "math.h"

void CObjInfoInit(void);

HSD_CObjInfo hsdCObj = { CObjInfoInit };

static HSD_ClassInfo *cobjDefaultClass;
static HSD_CObj *cobjCurrent;

/* not in the game, but its constants are; GUESS: name and code */
f32 cobjHalfAngle(f32 fov, f32 roll) {
    return 0.5 * roll + 0.5f * (0.017453292f * fov);
}

void CObjUpdateFunc(void *obj, s32 type, HSD_ObjData *val) {
    HSD_CObj *cobj = obj;
    Vec v;

    if (cobj != NULL) {
        switch (type) {
        case 1:
            HSD_CObjGetEyePosition(cobj, &v);
            v.x = val->fv;
            HSD_CObjSetEyePosition(cobj, &v);
            break;
        case 2:
            HSD_CObjGetEyePosition(cobj, &v);
            v.y = val->fv;
            HSD_CObjSetEyePosition(cobj, &v);
            break;
        case 3:
            HSD_CObjGetEyePosition(cobj, &v);
            v.z = val->fv;
            HSD_CObjSetEyePosition(cobj, &v);
            break;
        case 5:
            HSD_CObjGetInterest(cobj, &v);
            v.x = val->fv;
            HSD_CObjSetInterest(cobj, &v);
            break;
        case 6: /* sets x again: a mistake in the original */
            HSD_CObjGetInterest(cobj, &v);
            v.x = val->fv;
            HSD_CObjSetInterest(cobj, &v);
            break;
        case 7:
            HSD_CObjGetInterest(cobj, &v);
            v.x = val->fv;
            HSD_CObjSetInterest(cobj, &v);
            break;
        case 9:
            HSD_CObjSetRoll(cobj, val->fv);
            break;
        case 10:
            HSD_CObjSetFov(cobj, val->fv);
            break;
        case 11:
            HSD_CObjSetNear(cobj, val->fv);
            break;
        case 12:
            HSD_CObjSetFar(cobj, val->fv);
            break;
        }
    }
}

s32 makeProjectionMtx(HSD_CObj *cobj, Mtx44 mtx) {
    s32 type;

    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        type = GX_PERSPECTIVE;
        C_MTXPerspective(mtx, cobj->projection_param.perspective.fov, cobj->projection_param.perspective.aspect, cobj->near, cobj->far);
        break;
    case PROJ_FRUSTUM:
        type = GX_PERSPECTIVE;
        C_MTXFrustum(mtx, cobj->projection_param.frustum.top, cobj->projection_param.frustum.bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case PROJ_ORTHO:
        type = GX_ORTHOGRAPHIC;
        C_MTXOrtho(mtx, cobj->projection_param.ortho.top, cobj->projection_param.ortho.bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    return type;
}

s32 setupNormalCamera(HSD_CObj *cobj) {
    GXRenderModeObj *rmode = &HSD_VIData.current.vi.rmode;
    Mtx44 mtx;
    f32 sx, sy, top, left, w;

    sx = (f32) rmode->fbWidth / (f32) rmode->viWidth;
    sy = (f32) rmode->efbHeight / (f32) rmode->viHeight;
    {
        f32 h, right, bottom;
        left = cobj->viewport.left * sx;
        top = cobj->viewport.top * sy;
        right = cobj->viewport.right * sx;
        bottom = cobj->viewport.bottom * sy;
        w = right - left;
        h = bottom - top;
        if (rmode->field_rendering != 0) {
            GXSetViewportJitter(left, top, w, h, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(left, top, w, h, 0.0f, 1.0f);
        }
    }
    {
        f32 h, right, bottom;
        left = (f32) cobj->scissor.left * sx;
        top = (f32) cobj->scissor.top * sy;
        right = (f32) cobj->scissor.right * sx;
        bottom = (f32) cobj->scissor.bottom * sy;
        w = right - left;
        h = bottom - top;
        GXSetScissor(left, top, w, h);
    }
    GXSetProjection(mtx, makeProjectionMtx(cobj, mtx));
    return 1;
}

/* the part of the picture in the first pass of an antialiased frame */
s32 setupTopHalfCamera(HSD_CObj *cobj) {
    Mtx44 mtx;
    s32 type;
    f32 top, left, w, right, bottom, h, t, scale;
    GXRenderModeObj *rmode = &HSD_VIData.current.vi.rmode;

    if (cobj->viewport.top >= (f32) rmode->efbHeight) {
        return 0;
    }
    left = cobj->viewport.left;
    right = cobj->viewport.right;
    top = cobj->viewport.top;
    bottom = (cobj->viewport.bottom < (f32) rmode->efbHeight) ? cobj->viewport.bottom : (f32) rmode->efbHeight;
    w = right - left;
    h = bottom - top;
    GXSetScissor(left, top, w, h);
    top = cobj->viewport.top;
    left = cobj->viewport.left;
    right = cobj->viewport.right;
    bottom = (cobj->viewport.bottom < (f32) rmode->efbHeight) ? cobj->viewport.bottom : (f32) rmode->efbHeight;
    w = right - left;
    h = bottom - top;
    t = h / (cobj->viewport.bottom - top);
    GXSetViewport(left, top, w, h, 0.0f, 1.0f);
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        type = GX_PERSPECTIVE;
        top = cobj->near * tanf(0.01745329238474369 * (0.5 * cobj->projection_param.perspective.fov));
        right = cobj->projection_param.perspective.aspect;
        scale = 1.0f - 2.0f * t;
        bottom = top * scale;
        right = top * right;
        C_MTXFrustum(mtx, top, bottom, -right, right, cobj->near, cobj->far);
        break;
    case PROJ_FRUSTUM:
        type = GX_PERSPECTIVE;
        top = cobj->projection_param.frustum.top;
        C_MTXFrustum(mtx, top, top - t * (top - cobj->projection_param.frustum.bottom), cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case PROJ_ORTHO:
        type = GX_ORTHOGRAPHIC;
        top = cobj->projection_param.ortho.top;
        C_MTXOrtho(mtx, top, top - t * (top - cobj->projection_param.ortho.bottom), cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    GXSetProjection(mtx, type);
    return 1;
}

/* the part in the second pass, which starts eight lines before the end of the first */
s32 setupBottomHalfCamera(HSD_CObj *cobj) {
    Mtx44 mtx;
    s32 type;
    f32 top, left, w, right, bottom, h, t, scale;
    GXRenderModeObj *rmode = &HSD_VIData.current.vi.rmode;
    u32 start = rmode->efbHeight - 8;

    if (cobj->viewport.bottom < (f32) start) {
        return 0;
    }
    left = cobj->scissor.left;
    right = cobj->scissor.right;
    top = ((cobj->scissor.top > start) ? cobj->scissor.top : start) - start;
    bottom = cobj->scissor.bottom - start;
    w = right - left;
    h = bottom - top;
    GXSetScissor(left, top, w, h);
    left = cobj->viewport.left;
    right = cobj->viewport.right;
    top = ((cobj->viewport.top > (f32) start) ? cobj->viewport.top : (f32) start) - (f32) start;
    bottom = cobj->viewport.bottom - (f32) start;
    w = right - left;
    h = bottom - top;
    t = h / (cobj->viewport.bottom - cobj->viewport.top);
    GXSetViewport(left, top, w, h, 0.0f, 1.0f);
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        type = GX_PERSPECTIVE;
        top = cobj->near * tanf(0.01745329238474369 * (0.5 * cobj->projection_param.perspective.fov));
        right = cobj->projection_param.perspective.aspect;
        scale = -1.0f + 2.0f * t;
        bottom = top * scale;
        right = top * right;
        C_MTXFrustum(mtx, bottom, -top, -right, right, cobj->near, cobj->far);
        break;
    case PROJ_FRUSTUM:
        type = GX_PERSPECTIVE;
        bottom = cobj->projection_param.frustum.bottom;
        C_MTXFrustum(mtx, t * (cobj->projection_param.frustum.top - bottom) + bottom, bottom, cobj->projection_param.frustum.left, cobj->projection_param.frustum.right, cobj->near, cobj->far);
        break;
    case PROJ_ORTHO:
        type = GX_ORTHOGRAPHIC;
        bottom = cobj->projection_param.ortho.bottom;
        C_MTXOrtho(mtx, t * (cobj->projection_param.ortho.top - bottom) + bottom, bottom, cobj->projection_param.ortho.left, cobj->projection_param.ortho.right, cobj->near, cobj->far);
        break;
    }
    GXSetProjection(mtx, type);
    return 1;
}

static inline void wobjClearDirty(HSD_WObj *wobj) {
    wobj->flags &= ~2;
}

static inline BOOL wobjIsDirty(HSD_WObj *wobj) {
    return wobj != NULL && (wobj->flags & 2);
}

/* its own copy is not in the game */
static inline u32 HSD_CObjGetFlags(HSD_CObj *cobj) {
    return cobj->flags;
}

void HSD_CObjSetupViewingMtx(HSD_CObj *cobj) {
    Vec eye;
    Vec up;
    Vec interest;

    if (!(cobj->flags & COBJ_ROOT) && HSD_CObjMtxIsDirty(cobj) != 0) {
        HSD_CObjGetEyePosition(cobj, &eye);
        HSD_CObjGetUpVector(cobj, &up);
        HSD_CObjGetInterest(cobj, &interest);
        C_MTXLookAt(cobj->view_mtx, &eye, &up, &interest);
        wobjClearDirty(cobj->eyepos);
        wobjClearDirty(cobj->interest);
        HSD_CObjClearFlags(cobj, COBJ_MTX_DIRTY);
        HSD_CObjSetFlags(cobj, COBJ_INVMTX_DIRTY);
    }
}

static inline s32 setupOffscreenCamera(HSD_CObj *cobj) {
    Mtx44 mtx;
    s32 type;

    GXSetViewport(cobj->viewport.left, cobj->viewport.top, cobj->viewport.right - cobj->viewport.left, cobj->viewport.bottom - cobj->viewport.top, 0.0f, 1.0f);
    GXSetScissor(cobj->scissor.left, cobj->scissor.top, cobj->scissor.right - cobj->scissor.left, cobj->scissor.bottom - cobj->scissor.top);
    type = makeProjectionMtx(cobj, mtx);
    GXSetProjection(mtx, type);
    return 1;
}

s32 HSD_CObjSetCurrent(HSD_CObj *cobj) {
    s32 r;
    s32 pass;

    if (cobj == NULL) {
        return 0;
    }
    pass = HSD_GetCurrentRenderPass();
    _HSD_ZListClear();
    cobjCurrent = cobj;
    switch (pass) {
    case 3:
        r = setupOffscreenCamera(cobj);
        break;
    case 0:
        r = setupNormalCamera(cobj);
        break;
    case 1:
        r = setupTopHalfCamera(cobj);
        break;
    case 2:
        r = setupBottomHalfCamera(cobj);
        break;
    default:
        HSD_Panic("cobj.c", 0x274, "unkown type of render pass.\n");
        return 0;
    }
    if (r == 0) {
        return 0;
    }
    HSD_CObjSetupViewingMtx(cobj);
    return 1;
}

void HSD_CObjEndCurrent(void) {
    _HSD_ZListSort();
    _HSD_ZListDisp();
}

HSD_WObj *HSD_CObjGetInterestWObj(HSD_CObj *cobj) {
    HSD_ASSERT("cobj.c", 0x299, cobj);
    return cobj->interest;
}

/* its own copy is not in the game */
static inline HSD_WObj *HSD_CObjGetEyePositionWObj(HSD_CObj *cobj) {
    HSD_ASSERT("cobj.c", 0x2B1, cobj);
    return cobj->eyepos;
}

void HSD_CObjGetInterest(HSD_CObj *cobj, Vec *interest) {
    HSD_ASSERT("cobj.c", 0x2C9, cobj);
    HSD_WObjGetPosition(HSD_CObjGetInterestWObj(cobj), interest);
}

void HSD_CObjSetInterest(HSD_CObj *cobj, Vec *interest) {
    HSD_ASSERT("cobj.c", 0x2D5, cobj);
    HSD_WObjSetPosition(HSD_CObjGetInterestWObj(cobj), interest);
}

void HSD_CObjGetEyePosition(HSD_CObj *cobj, Vec *position) {
    HSD_ASSERT("cobj.c", 0x2E1, cobj);
    HSD_WObjGetPosition(HSD_CObjGetEyePositionWObj(cobj), position);
}

void HSD_CObjSetEyePosition(HSD_CObj *cobj, Vec *position) {
    HSD_ASSERT("cobj.c", 0x2ED, cobj);
    HSD_WObjSetPosition(HSD_CObjGetEyePositionWObj(cobj), position);
}

void HSD_CObjGetEyeVector(HSD_CObj *cobj, Vec *eye) {
    Vec position;
    Vec interest;

    if (cobj != NULL) {
        HSD_ASSERT("cobj.c", 0x302, cobj->eyepos);
        HSD_ASSERT("cobj.c", 0x303, cobj->interest);
        HSD_CObjGetEyePosition(cobj, &position);
        HSD_CObjGetInterest(cobj, &interest);
        PSVECSubtract(&interest, &position, eye);
        PSVECNormalize(eye, eye);
    }
}

f32 HSD_CObjGetEyeDistance(HSD_CObj *cobj) {
    Vec position;
    Vec interest;
    Vec look;

    if (cobj == NULL) {
        return 0.0f;
    }
    HSD_ASSERT("cobj.c", 0x319, cobj->eyepos);
    HSD_ASSERT("cobj.c", 0x31A, cobj->interest);
    HSD_CObjGetEyePosition(cobj, &position);
    HSD_CObjGetInterest(cobj, &interest);
    PSVECSubtract(&interest, &position, &look);
    return PSVECMag(&look);
}

/* not in the game, but its constants are; GUESS: name and code */
f32 cobjVerticalRoll(f32 y) {
    if (y >= 0.0f) {
        return 1.5707964f;
    }
    return -1.5707964f;
}

void roll2upvec(HSD_CObj *cobj, Vec *up, f32 roll) {
    Vec eye;
    Vec v;
    Vec rotated;
    Mtx mtx;

    HSD_CObjGetEyeVector(cobj, &eye);
    if (1.0 - fabsf(eye.y) < 0.0001) {
        v.x = sqrtf(eye.y * eye.y + eye.z * eye.z);
        v.y = eye.y * (-eye.x / v.x);
        v.z = eye.z * (-eye.x / v.x);
    } else {
        v.y = sqrtf(eye.x * eye.x + eye.z * eye.z);
        v.x = eye.x * (-eye.y / v.y);
        v.z = eye.z * (-eye.y / v.y);
    }
    PSMTXRotAxisRad(mtx, &eye, -roll);
    PSMTXMultVecSR(mtx, &v, &rotated);
    PSVECNormalize(&rotated, up);
}

static inline f32 upvec2roll(HSD_CObj *cobj, Vec *up) {
    static Vec origin = { 0.0f, 0.0f, 0.0f };
    static Vec y_axis = { 0.0f, 1.0f, 0.0f };
    Vec v;
    Vec eye;
    Mtx mtx;

    HSD_CObjGetEyeVector(cobj, &eye);
    C_MTXLookAt(mtx, &origin, &y_axis, &eye);
    PSMTXMultVecSR(mtx, up, &v);
    return cobjAtan2(-v.x, v.y);
}

void HSD_CObjGetUpVector(HSD_CObj *cobj, Vec *up) {
    if (cobj != NULL) {
        if (cobj->flags & COBJ_UPVEC) {
            *up = cobj->u.up;
            return;
        }
        roll2upvec(cobj, up, cobj->u.roll);
    }
}

void HSD_CObjSetUpVector(HSD_CObj *cobj, Vec *up) {
    if (cobj != NULL) {
        if (cobj->flags & COBJ_UPVEC) {
            if (cobj->u.up.x != up->x || cobj->u.up.y != up->y || cobj->u.up.z != up->z) {
                HSD_CObjSetMtxDirty(cobj);
            }
            cobj->u.up = *up;
            return;
        }
        HSD_CObjSetRoll(cobj, upvec2roll(cobj, up));
    }
}

f32 cobjAtan2(f32 y, f32 x) {
    if (0.0f == x) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return atan2(y, x);
}

void HSD_CObjSetMtxDirty(HSD_CObj *cobj) {
    cobj->flags |= COBJ_MTX_DIRTY | COBJ_INVMTX_DIRTY;
}

s32 HSD_CObjMtxIsDirty(HSD_CObj *cobj) {
    return (HSD_CObjGetFlags(cobj) & COBJ_MTX_DIRTY) || wobjIsDirty(cobj->eyepos) || wobjIsDirty(cobj->interest);
}

void HSD_CObjGetViewingMtx(HSD_CObj *cobj, Mtx mtx) {
    PSMTXCopy(HSD_CObjGetViewingMtxPtr(cobj), mtx);
}

MtxPtr HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObj *cobj) {
    if (cobj->flags & COBJ_INVMTX_DIRTY) {
        if (cobj->inv_view_mtx == NULL) {
            cobj->inv_view_mtx = HSD_MtxAlloc();
        }
        PSMTXInverse(cobj->view_mtx, cobj->inv_view_mtx);
        HSD_CObjClearFlags(cobj, COBJ_INVMTX_DIRTY);
    }
    return cobj->inv_view_mtx;
}

MtxPtr HSD_CObjGetViewingMtxPtr(HSD_CObj *cobj) {
    HSD_CObjSetupViewingMtx(cobj);
    return cobj->view_mtx;
}

MtxPtr HSD_CObjGetInvViewingMtxPtr(HSD_CObj *cobj) {
    HSD_CObjSetupViewingMtx(cobj);
    return HSD_CObjGetInvViewingMtxPtrDirect(cobj);
}

f32 HSD_CObjGetRoll(HSD_CObj *cobj) {
    Vec up;

    if (cobj == NULL) {
        return 0.0f;
    }
    if (cobj->flags & COBJ_UPVEC) {
        HSD_CObjGetUpVector(cobj, &up);
        return upvec2roll(cobj, &up);
    }
    return cobj->u.roll;
}

void HSD_CObjSetRoll(HSD_CObj *cobj, f32 roll) {
    Vec up;

    if (cobj != NULL) {
        if (cobj->flags & COBJ_UPVEC) {
            roll2upvec(cobj, &up, roll);
            HSD_CObjSetUpVector(cobj, &up);
        } else {
            if (cobj->u.roll != roll) {
                HSD_CObjSetMtxDirty(cobj);
            }
            cobj->u.roll = roll;
        }
    }
}

f32 HSD_CObjGetFov(HSD_CObj *cobj) {
    if (cobj == NULL || cobj->projection_type != PROJ_PERSPECTIVE) {
        return 0.0f;
    }
    return cobj->projection_param.perspective.fov;
}

void HSD_CObjSetFov(HSD_CObj *cobj, f32 fov) {
    if (cobj == NULL || cobj->projection_type != PROJ_PERSPECTIVE) {
        return;
    }
    cobj->projection_param.perspective.fov = fov;
}

void HSD_CObjSetAspect(HSD_CObj *cobj, f32 aspect) {
    if (cobj == NULL || cobj->projection_type != PROJ_PERSPECTIVE) {
        return;
    }
    cobj->projection_param.perspective.aspect = aspect;
}

f32 HSD_CObjGetTop(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        return cobj->near * tanf(0.5f * (0.017453292f * cobj->projection_param.perspective.fov));
    case PROJ_FRUSTUM:
        return cobj->projection_param.frustum.top;
    case PROJ_ORTHO:
        return cobj->projection_param.ortho.top;
    default:
        return 0.0f;
    }
}

f32 HSD_CObjGetBottom(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        return -cobj->near * tanf(0.5f * (0.017453292f * cobj->projection_param.perspective.fov));
    case PROJ_FRUSTUM:
        return cobj->projection_param.frustum.bottom;
    case PROJ_ORTHO:
        return cobj->projection_param.ortho.bottom;
    default:
        return 0.0f;
    }
}

f32 HSD_CObjGetLeft(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        return cobj->projection_param.perspective.aspect * (-cobj->near * tanf(0.5f * (0.017453292f * cobj->projection_param.perspective.fov)));
    case PROJ_FRUSTUM:
        return cobj->projection_param.frustum.left;
    case PROJ_ORTHO:
        return cobj->projection_param.ortho.left;
    default:
        return 0.0f;
    }
}

f32 HSD_CObjGetRight(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    switch (cobj->projection_type) {
    case PROJ_PERSPECTIVE:
        return cobj->projection_param.perspective.aspect * (cobj->near * tanf(0.5f * (0.017453292f * cobj->projection_param.perspective.fov)));
    case PROJ_FRUSTUM:
        return cobj->projection_param.frustum.right;
    case PROJ_ORTHO:
        return cobj->projection_param.ortho.right;
    default:
        return 0.0f;
    }
}

f32 HSD_CObjGetNear(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    return cobj->near;
}

void HSD_CObjSetNear(HSD_CObj *cobj, f32 near) {
    if (cobj != NULL) {
        cobj->near = near;
    }
}

f32 HSD_CObjGetFar(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return 0.0f;
    }
    return cobj->far;
}

void HSD_CObjSetFar(HSD_CObj *cobj, f32 far) {
    if (cobj != NULL) {
        cobj->far = far;
    }
}

void HSD_CObjGetScissor(HSD_CObj *cobj, HSD_RectU16 *scissor) {
    if (cobj != NULL) {
        *scissor = cobj->scissor;
    }
}

void HSD_CObjSetScissor(HSD_CObj *cobj, HSD_RectU16 *scissor) {
    if (cobj != NULL) {
        cobj->scissor = *scissor;
    }
}

void HSD_CObjSetScissorx4(HSD_CObj *cobj, u16 left, u16 right, u16 top, u16 bottom) {
    if (cobj != NULL) {
        cobj->scissor.left = left;
        cobj->scissor.right = right;
        cobj->scissor.top = top;
        cobj->scissor.bottom = bottom;
    }
}

void HSD_CObjGetViewportf(HSD_CObj *cobj, HSD_RectF32 *viewport) {
    if (cobj != NULL) {
        *viewport = cobj->viewport;
    }
}

void HSD_CObjSetViewport(HSD_CObj *cobj, HSD_RectS16 *viewport) {
    if (cobj != NULL) {
        cobj->viewport.left = viewport->left;
        cobj->viewport.right = viewport->right;
        cobj->viewport.top = viewport->top;
        cobj->viewport.bottom = viewport->bottom;
    }
}

void HSD_CObjSetViewportfx4(HSD_CObj *cobj, f32 left, f32 right, f32 top, f32 bottom) {
    if (cobj != NULL) {
        cobj->viewport.left = left;
        cobj->viewport.right = right;
        cobj->viewport.top = top;
        cobj->viewport.bottom = bottom;
    }
}

s32 HSD_CObjGetProjectionType(HSD_CObj *cobj) {
    if (cobj == NULL) {
        return PROJ_PERSPECTIVE;
    }
    return cobj->projection_type;
}

void HSD_CObjSetProjectionType(HSD_CObj *cobj, s32 proj_type) {
    if (cobj != NULL) {
        cobj->projection_type = proj_type;
    }
}

void HSD_CObjSetPerspective(HSD_CObj *cobj, f32 fov, f32 aspect) {
    if (cobj != NULL) {
        cobj->projection_type = PROJ_PERSPECTIVE;
        cobj->projection_param.perspective.fov = fov;
        cobj->projection_param.perspective.aspect = aspect;
    }
}

void HSD_CObjSetFrustum(HSD_CObj *cobj, f32 top, f32 bottom, f32 left, f32 right) {
    if (cobj != NULL) {
        cobj->projection_type = PROJ_FRUSTUM;
        cobj->projection_param.frustum.top = top;
        cobj->projection_param.frustum.bottom = bottom;
        cobj->projection_param.frustum.left = left;
        cobj->projection_param.frustum.right = right;
    }
}

void HSD_CObjSetOrtho(HSD_CObj *cobj, f32 top, f32 bottom, f32 left, f32 right) {
    if (cobj != NULL) {
        cobj->projection_type = PROJ_ORTHO;
        cobj->projection_param.ortho.top = top;
        cobj->projection_param.ortho.bottom = bottom;
        cobj->projection_param.ortho.left = left;
        cobj->projection_param.ortho.right = right;
    }
}

void HSD_CObjSetFlags(HSD_CObj *cobj, u32 flags) {
    if (cobj != NULL) {
        cobj->flags |= flags;
    }
}

void HSD_CObjClearFlags(HSD_CObj *cobj, u32 flags) {
    if (cobj != NULL) {
        cobj->flags &= ~flags;
    }
}

HSD_CObj *HSD_CObjGetCurrent(void) {
    return cobjCurrent;
}

/* not in the game, but its assert string is; GUESS: the line number */
void HSD_CObjSetDefaultClass(HSD_CObjInfo *info) {
    if (info != NULL) {
        HSD_ASSERT("cobj.c", 0x72C, hsdIsDescendantOf(info, &hsdCObj));
    }
    cobjDefaultClass = HSD_CLASS_INFO(info);
}

HSD_CObj *HSD_CObjAlloc(void) {
    HSD_CObj *cobj = hsdNew(cobjDefaultClass ? cobjDefaultClass : HSD_CLASS_INFO(&hsdCObj));
    HSD_ASSERT("cobj.c", 0x739, cobj);
    return cobj;
}

static inline void cobjSetFlagsAll(HSD_CObj *cobj, u32 flags) {
    if (cobj != NULL) {
        cobj->flags = (cobj->flags & (COBJ_MTX_DIRTY | COBJ_INVMTX_DIRTY)) | flags;
    }
}

s32 CObjLoad(HSD_CObj *cobj, HSD_CObjDesc *desc) {
    static Vec default_up = { 0.0f, 1.0f, 0.0f };

    cobj->flags = desc->flags;
    cobjSetFlagsAll(cobj, desc->flags);
    HSD_CObjSetViewport(cobj, &desc->viewport);
    HSD_CObjSetScissor(cobj, &desc->scissor);
    HSD_WObjInit(cobj->eyepos, desc->eye_desc);
    HSD_WObjInit(cobj->interest, desc->interest_desc);
    HSD_CObjSetNear(cobj, desc->near);
    HSD_CObjSetFar(cobj, desc->far);
    if (desc->flags & COBJ_UPVEC) {
        if (desc->vector != NULL) {
            HSD_CObjSetUpVector(cobj, desc->vector);
        } else {
            HSD_CObjSetUpVector(cobj, &default_up);
        }
    } else {
        HSD_CObjSetRoll(cobj, desc->roll);
    }
    switch (desc->projection_type) {
    case PROJ_PERSPECTIVE:
        HSD_CObjSetPerspective(cobj, desc->projection_param.perspective.fov, desc->projection_param.perspective.aspect);
        break;
    case PROJ_ORTHO:
        HSD_CObjSetOrtho(cobj, desc->projection_param.ortho.top, desc->projection_param.ortho.bottom, desc->projection_param.ortho.left, desc->projection_param.ortho.right);
        break;
    case PROJ_FRUSTUM:
        HSD_CObjSetFrustum(cobj, desc->projection_param.frustum.top, desc->projection_param.frustum.bottom, desc->projection_param.frustum.left, desc->projection_param.frustum.right);
        break;
    default:
        HSD_ASSERT("cobj.c", 0x767, 0);
        break;
    }
    return 0;
}

HSD_CObj *HSD_CObjLoadDesc(HSD_CObjDesc *desc) {
    HSD_CObj *cobj;
    HSD_ClassInfo *info;

    if (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            cobj = HSD_CObjAlloc();
        } else {
            cobj = hsdNew(info);
            HSD_ASSERT("cobj.c", 0x78E, cobj);
        }
        HSD_COBJ_METHOD(cobj)->load(cobj, desc);
        return cobj;
    }
    return NULL;
}

s32 CObjInit(void *self) {
    HSD_CObj *cobj = self;
    s32 r = HSD_PARENT_INFO(&hsdCObj)->init(self);

    if (r < 0) {
        return r;
    }
    HSD_CObjSetFlags(cobj, COBJ_MTX_DIRTY | COBJ_INVMTX_DIRTY);
    cobj->eyepos = HSD_WObjAlloc();
    cobj->interest = HSD_WObjAlloc();
    return 0;
}

void CObjRelease(void *self) {
    HSD_CObj *cobj = self;

    HSD_AObjRemove(cobj->aobj);
    HSD_WObjUnref(HSD_CObjGetEyePositionWObj(cobj));
    HSD_WObjUnref(HSD_CObjGetInterestWObj(cobj));
    if (cobj->inv_view_mtx != NULL) {
        HSD_MtxFree(cobj->inv_view_mtx);
    }
    HSD_PARENT_INFO(&hsdCObj)->release(self);
}

void CObjAmnesia(HSD_ClassInfo *info) {
    if (info == cobjDefaultClass) {
        cobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(&hsdCObj)) {
        cobjCurrent = NULL;
    }
    HSD_PARENT_INFO(&hsdCObj)->amnesia(info);
}

void CObjInfoInit(void) {
    hsdInitClassInfo(&hsdCObj, &hsdObj, "sysdolphin_base_library", "hsd_cobj", sizeof(HSD_CObjInfo), sizeof(HSD_CObj));
    HSD_CLASS_INFO(&hsdCObj)->init = CObjInit;
    HSD_CLASS_INFO(&hsdCObj)->release = CObjRelease;
    HSD_CLASS_INFO(&hsdCObj)->amnesia = CObjAmnesia;
    hsdCObj.load = CObjLoad;
    hsdCObj.update = CObjUpdateFunc;
}
