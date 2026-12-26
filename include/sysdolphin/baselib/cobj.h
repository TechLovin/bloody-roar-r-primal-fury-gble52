
#ifndef SYSDOLPHIN_BASELIB_COBJ_H
#define SYSDOLPHIN_BASELIB_COBJ_H

#include "common.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/wobj.h"

#define COBJ_UPVEC 0x1               /* the up vector is given, not the roll */
#define COBJ_ROOT 0x2                /* the viewing matrix is set from outside */
#define COBJ_MTX_DIRTY 0x40000000    /* the viewing matrix is out of date */
#define COBJ_INVMTX_DIRTY 0x80000000 /* its inverse is out of date */

#define PROJ_PERSPECTIVE 1
#define PROJ_FRUSTUM 2
#define PROJ_ORTHO 3

/* Screen edges */
typedef struct HSD_RectF32 {
    /* 0x00 */ f32 left, right, top, bottom;
} HSD_RectF32;

typedef struct HSD_RectS16 {
    /* 0x0 */ s16 left, right, top, bottom;
} HSD_RectS16;

typedef struct HSD_RectU16 {
    /* 0x0 */ u16 left, right, top, bottom;
} HSD_RectU16;

typedef union HSD_CObjProjection {
    struct {
        f32 fov;
        f32 aspect;
    } perspective;
    struct {
        f32 top;
        f32 bottom;
        f32 left;
        f32 right;
    } frustum;
    struct {
        f32 top;
        f32 bottom;
        f32 left;
        f32 right;
    } ortho;
} HSD_CObjProjection;

/* A camera */
typedef struct HSD_CObj {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ u32 flags;
    /* 0x0C */ HSD_RectF32 viewport;
    /* 0x1C */ HSD_RectU16 scissor;
    /* 0x24 */ HSD_WObj *eyepos;
    /* 0x28 */ HSD_WObj *interest;
    /* 0x2C */ union {
        f32 roll;
        Vec up; /* with COBJ_UPVEC */
    } u;
    /* 0x38 */ f32 near;
    /* 0x3C */ f32 far;
    /* 0x40 */ HSD_CObjProjection projection_param;
    /* 0x50 */ u8 projection_type;
    /* 0x54 */ Mtx view_mtx;
    /* 0x84 */ HSD_AObj *aobj;
    /* 0x88 */ MtxPtr inv_view_mtx; /* made when first asked for */
} HSD_CObj;

typedef struct HSD_CObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 projection_type;
    /* 0x08 */ HSD_RectS16 viewport;
    /* 0x10 */ HSD_RectU16 scissor;
    /* 0x18 */ HSD_WObjDesc *eye_desc;
    /* 0x1C */ HSD_WObjDesc *interest_desc;
    /* 0x20 */ f32 roll;
    /* 0x24 */ Vec *vector;
    /* 0x28 */ f32 near;
    /* 0x2C */ f32 far;
    /* 0x30 */ HSD_CObjProjection projection_param;
} HSD_CObjDesc;

/* The same for PROJ_PERSPECTIVE, which stores only its own two values. */
typedef struct HSD_CObjPerspectiveDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 projection_type;
    /* 0x08 */ HSD_RectS16 viewport;
    /* 0x10 */ HSD_RectU16 scissor;
    /* 0x18 */ HSD_WObjDesc *eye_desc;
    /* 0x1C */ HSD_WObjDesc *interest_desc;
    /* 0x20 */ f32 roll;
    /* 0x24 */ Vec *vector;
    /* 0x28 */ f32 near;
    /* 0x2C */ f32 far;
    /* 0x30 */ f32 fov;
    /* 0x34 */ f32 aspect;
} HSD_CObjPerspectiveDesc;

/* The same for PROJ_ORTHO. C can only give a union's first member an initial value. */
typedef struct HSD_CObjOrthoDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 projection_type;
    /* 0x08 */ HSD_RectS16 viewport;
    /* 0x10 */ HSD_RectU16 scissor;
    /* 0x18 */ HSD_WObjDesc *eye_desc;
    /* 0x1C */ HSD_WObjDesc *interest_desc;
    /* 0x20 */ f32 roll;
    /* 0x24 */ Vec *vector;
    /* 0x28 */ f32 near;
    /* 0x2C */ f32 far;
    /* 0x30 */ f32 top;
    /* 0x34 */ f32 bottom;
    /* 0x38 */ f32 left;
    /* 0x3C */ f32 right;
} HSD_CObjOrthoDesc;

typedef struct HSD_CObjInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ s32 (*load)(HSD_CObj *cobj, HSD_CObjDesc *desc);
    /* 0x40 */ HSD_ObjUpdateFunc update;
} HSD_CObjInfo;

extern HSD_CObjInfo hsdCObj;

#define HSD_COBJ_METHOD(o) ((HSD_CObjInfo *) ((HSD_Class *) (o))->class_info)

void CObjUpdateFunc(void *obj, s32 type, HSD_ObjData *val);
s32 setupNormalCamera(HSD_CObj *cobj);
s32 setupTopHalfCamera(HSD_CObj *cobj);
s32 setupBottomHalfCamera(HSD_CObj *cobj);
void HSD_CObjSetupViewingMtx(HSD_CObj *cobj);
s32 HSD_CObjSetCurrent(HSD_CObj *cobj);
void HSD_CObjEndCurrent(void);
HSD_WObj *HSD_CObjGetInterestWObj(HSD_CObj *cobj);
void HSD_CObjGetInterest(HSD_CObj *cobj, Vec *interest);
void HSD_CObjSetInterest(HSD_CObj *cobj, Vec *interest);
void HSD_CObjGetEyePosition(HSD_CObj *cobj, Vec *position);
void HSD_CObjSetEyePosition(HSD_CObj *cobj, Vec *position);
void HSD_CObjGetEyeVector(HSD_CObj *cobj, Vec *eye);
f32 HSD_CObjGetEyeDistance(HSD_CObj *cobj);
void roll2upvec(HSD_CObj *cobj, Vec *up, f32 roll);
void HSD_CObjGetUpVector(HSD_CObj *cobj, Vec *up);
void HSD_CObjSetUpVector(HSD_CObj *cobj, Vec *up);
f32 cobjAtan2(f32 y, f32 x);
void HSD_CObjSetMtxDirty(HSD_CObj *cobj);
s32 HSD_CObjMtxIsDirty(HSD_CObj *cobj);
void HSD_CObjGetViewingMtx(HSD_CObj *cobj, Mtx mtx);
MtxPtr HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObj *cobj);
MtxPtr HSD_CObjGetViewingMtxPtr(HSD_CObj *cobj);
MtxPtr HSD_CObjGetInvViewingMtxPtr(HSD_CObj *cobj);
f32 HSD_CObjGetRoll(HSD_CObj *cobj);
void HSD_CObjSetRoll(HSD_CObj *cobj, f32 roll);
f32 HSD_CObjGetFov(HSD_CObj *cobj);
void HSD_CObjSetFov(HSD_CObj *cobj, f32 fov);
void HSD_CObjSetAspect(HSD_CObj *cobj, f32 aspect);
f32 HSD_CObjGetTop(HSD_CObj *cobj);
f32 HSD_CObjGetBottom(HSD_CObj *cobj);
f32 HSD_CObjGetLeft(HSD_CObj *cobj);
f32 HSD_CObjGetRight(HSD_CObj *cobj);
f32 HSD_CObjGetNear(HSD_CObj *cobj);
void HSD_CObjSetNear(HSD_CObj *cobj, f32 near);
f32 HSD_CObjGetFar(HSD_CObj *cobj);
void HSD_CObjSetFar(HSD_CObj *cobj, f32 far);
void HSD_CObjGetScissor(HSD_CObj *cobj, HSD_RectU16 *scissor);
void HSD_CObjSetScissor(HSD_CObj *cobj, HSD_RectU16 *scissor);
void HSD_CObjSetScissorx4(HSD_CObj *cobj, u16 left, u16 right, u16 top, u16 bottom);
void HSD_CObjGetViewportf(HSD_CObj *cobj, HSD_RectF32 *viewport);
void HSD_CObjSetViewport(HSD_CObj *cobj, HSD_RectS16 *viewport);
void HSD_CObjSetViewportfx4(HSD_CObj *cobj, f32 left, f32 right, f32 top, f32 bottom);
s32 HSD_CObjGetProjectionType(HSD_CObj *cobj);
void HSD_CObjSetProjectionType(HSD_CObj *cobj, s32 proj_type);
void HSD_CObjSetPerspective(HSD_CObj *cobj, f32 fov, f32 aspect);
void HSD_CObjSetFrustum(HSD_CObj *cobj, f32 top, f32 bottom, f32 left, f32 right);
void HSD_CObjSetOrtho(HSD_CObj *cobj, f32 top, f32 bottom, f32 left, f32 right);
void HSD_CObjSetFlags(HSD_CObj *cobj, u32 flags);
void HSD_CObjClearFlags(HSD_CObj *cobj, u32 flags);
HSD_CObj *HSD_CObjGetCurrent(void);
HSD_CObj *HSD_CObjAlloc(void);
HSD_CObj *HSD_CObjLoadDesc(HSD_CObjDesc *desc);
s32 CObjInit(void *self);
void CObjRelease(void *self);
void CObjAmnesia(HSD_ClassInfo *info);

static inline MtxPtr HSD_CObjGetViewingMtxPtrDirect(HSD_CObj *cobj) {
    return cobj->view_mtx;
}

#endif
