#ifndef SYSDOLPHIN_BASELIB_JOBJ_H
#define SYSDOLPHIN_BASELIB_JOBJ_H

#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/object.h"

struct HSD_DObj;
struct HSD_RObj;
struct HSD_RObjDesc;
struct HSD_RObjAnimJoint;

/* A joint of a model. The flags tell what u holds: a spline (0x4000), particles (0x20) or else the shapes. */
typedef struct HSD_JObj {
    /* 0x00 */ HSD_Obj object;
    /* 0x08 */ struct HSD_JObj *next;
    /* 0x0C */ struct HSD_JObj *parent;
    /* 0x10 */ struct HSD_JObj *child;
    /* 0x14 */ u32 flags;
    /* 0x18 */ union {
        void *dobj;
        void *ptcl;
        struct HSD_Spline *spline;
    } u;
    /* 0x1C */ Quaternion rotate;
    /* 0x2C */ Vec scale;
    /* 0x38 */ Vec translate;
    /* 0x44 */ Mtx mtx;
    /* 0x74 */ Vec *scl;
    /* 0x78 */ MtxPtr envelopemtx;
    /* 0x7C */ HSD_AObj *aobj;
    /* 0x80 */ struct HSD_RObj *robj;
    /* 0x84 */ void *id;
} HSD_JObj;

/* The particles a joint emits. */
typedef struct HSD_PtclDesc {
    /* 0x00 */ struct HSD_PtclDesc *next;
    /* 0x04 */ u32 flags;
} HSD_PtclDesc;

typedef struct HSD_Joint {
    /* 0x00 */ char *class_name;
    /* 0x04 */ u32 flags;
    /* 0x08 */ struct HSD_Joint *child;
    /* 0x0C */ struct HSD_Joint *next;
    /* 0x10 */ union {
        void *dobjdesc;
        HSD_PtclDesc *ptcl;
        struct HSD_Spline *spline;
    } u;
    /* 0x14 */ Vec rotation;
    /* 0x20 */ Vec scale;
    /* 0x2C */ Vec position;
    /* 0x38 */ MtxPtr mtx;
    /* 0x3C */ struct HSD_RObjDesc *robjdesc;
} HSD_Joint;

typedef struct HSD_AnimJoint {
    /* 0x00 */ struct HSD_AnimJoint *child;
    /* 0x04 */ struct HSD_AnimJoint *next;
    /* 0x08 */ HSD_AObjDesc *aobjdesc;
    /* 0x0C */ struct HSD_RObjAnimJoint *robj_anim;
    /* 0x10 */ u32 flags;
} HSD_AnimJoint;

typedef struct HSD_MatAnimJoint {
    /* 0x00 */ struct HSD_MatAnimJoint *child;
    /* 0x04 */ struct HSD_MatAnimJoint *next;
    /* 0x08 */ void *matanim;
} HSD_MatAnimJoint;

typedef struct HSD_ShapeAnimJoint {
    /* 0x00 */ struct HSD_ShapeAnimJoint *child;
    /* 0x04 */ struct HSD_ShapeAnimJoint *next;
    /* 0x08 */ void *shapeanimdobj;
} HSD_ShapeAnimJoint;

typedef struct HSD_JObjInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ s32 (*load)(HSD_JObj *jobj, HSD_Joint *joint, HSD_JObj *parent);
    /* 0x40 */ void (*make_mtx)(HSD_JObj *jobj);
    /* 0x44 */ void (*make_pmtx)(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx);
    /* 0x48 */ void (*disp)(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx, s32 trsp_mask, u32 rendermode);
    /* 0x4C */ void (*release_child)(HSD_JObj *jobj);
    /* 0x50 */ HSD_ObjUpdateFunc update;
} HSD_JObjInfo;

#define HSD_JOBJ_METHOD(o) ((HSD_JObjInfo *) ((HSD_Class *) (o))->class_info)

/* type is 0 for the first joint, 1 for a first child and 2 for the others. */
typedef void (*HSD_JObjWalkTreeCallback)(HSD_JObj *jobj, void *arg, s32 type);
typedef struct HSD_Generator *(*HSD_JObjDPtclCallback)(s32 linkNo, s32 bank, s32 id, HSD_JObj *jobj);
typedef void (*HSD_JObjPtclTargetCallback)(HSD_JObj *jobj, s32 id);
typedef void (*HSD_JObjSoundCallback)(s32 id);

void HSD_JObjCheckDepend(HSD_JObj *jobj);
void jobjCheckDependAll(HSD_JObj *jobj);
void HSD_JObjWalkTree(HSD_JObj *jobj, HSD_JObjWalkTreeCallback cb, void *arg);
void HSD_JObjMakeMatrix(HSD_JObj *jobj);
void HSD_JObjReqAnimAll(HSD_JObj *jobj, f32 frame);
void HSD_JObjAddAnimAll(HSD_JObj *jobj, HSD_AnimJoint *an_joint, HSD_MatAnimJoint *mat_joint, HSD_ShapeAnimJoint *sh_joint);
void HSD_JObjAnimAll(HSD_JObj *jobj);
void HSD_JObjDispAll(HSD_JObj *jobj, MtxPtr vmtx, u32 flags, u32 rendermode);
HSD_JObj *HSD_JObjLoadJoint(HSD_Joint *joint);
void HSD_JObjUnref(HSD_JObj *jobj);
void HSD_JObjUnrefThis(HSD_JObj *jobj);
void HSD_JObjRemoveAll(HSD_JObj *jobj);
void *HSD_JObjGetDObj(HSD_JObj *jobj);
u32 HSD_JObjGetFlags(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, u32 flags);
void HSD_JObjSetFlagsAll(HSD_JObj *jobj, u32 flags);
void HSD_JObjClearFlags(HSD_JObj *jobj, u32 flags);
void HSD_JObjClearFlagsAll(HSD_JObj *jobj, u32 flags);
HSD_JObj *HSD_JObjAlloc(void);
void HSD_JObjSetCurrent(HSD_JObj *jobj);
HSD_JObj *HSD_JObjGetCurrent(void);
void resolveIKJoint2(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetDPtclCallback(HSD_JObjDPtclCallback cb);
void jobjSetSoundCallback(HSD_JObjSoundCallback cb);
void jobjSetPtclTargetCallback(HSD_JObjPtclTargetCallback cb);
s32 JObjInit(void *self);
void JObjReleaseChild(HSD_JObj *jobj);
void JObjRelease(void *self);
void JObjAmnesia(HSD_ClassInfo *info);

/* The original header had such functions: the assert names it. */
static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    BOOL result;
    HSD_ASSERT("jobj.h", 0x232, jobj);
    result = FALSE;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        result = TRUE;
    }
    return result;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj == NULL || !HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    HSD_JObjSetupMatrixSub(jobj);
}

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj != NULL && !HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void HSD_JObjRefThis(HSD_JObj *jobj) {
    if (jobj != NULL) {
        iref_INC(jobj);
    }
}

static inline HSD_JObj *HSD_JObjGetChild(HSD_JObj *jobj) {
    return jobj == NULL ? NULL : jobj->child;
}

static inline HSD_JObj *HSD_JObjGetNext(HSD_JObj *jobj) {
    return jobj == NULL ? NULL : jobj->next;
}

static inline HSD_JObj *HSD_JObjGetParent(HSD_JObj *jobj) {
    return jobj == NULL ? NULL : jobj->parent;
}

static inline void HSD_JObjSetTranslate(HSD_JObj *jobj, Vec *translate) {
    HSD_ASSERT("jobj.h", 0x392, jobj);
    jobj->translate = *translate;
    if (!(jobj->flags & 0x2000000)) {
        if (jobj != NULL) {
            if (!HSD_JObjMtxIsDirty(jobj)) {
                HSD_JObjSetMtxDirtySub(jobj);
            }
        }
    }
}

static inline struct HSD_RObj *HSD_JObjGetRObj(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert("jobj.h", 0x193, "jobj");
    }
    return jobj->robj;
}

static inline void HSD_JObjGetRotation(HSD_JObj *jobj, Quaternion *rotate) {
    HSD_ASSERT("jobj.h", 0x2B9, jobj);
    *rotate = jobj->rotate;
}

static inline void HSD_JObjGetScale(HSD_JObj *jobj, Vec *scale) {
    HSD_ASSERT("jobj.h", 0x335, jobj);
    *scale = jobj->scale;
}

static inline void HSD_JObjGetTranslation(HSD_JObj *jobj, Vec *translate) {
    HSD_ASSERT("jobj.h", 0x3D1, jobj);
    *translate = jobj->translate;
}

void jobjSetupDirtyMtx(HSD_JObj *o); /* in game/ochi_put.c, the first file that uses it: an inline that was not expanded */

static inline MtxPtr HSD_JObjGetMtxPtr(HSD_JObj *jobj) {
    if (jobj == NULL) { /* not HSD_ASSERT: it changes robj.c and ochi_put.c */
        __assert("jobj.h", 0x476, "jobj");
    }
    jobjSetupDirtyMtx(jobj);
    return jobj->mtx;
}

static inline void HSD_JObjAddRotationY(HSD_JObj *jobj, f32 y) {
    HSD_ASSERT("jobj.h", 0x40F, jobj);
    jobj->rotate.y += y;
    if (!(jobj->flags & 0x2000000)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline f32 HSD_JObjGetTranslationY(HSD_JObj *jobj) {
    HSD_ASSERT("jobj.h", 0x3EC, jobj);
    return jobj->translate.y;
}

static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, f32 y) {
    HSD_ASSERT("jobj.h", 0x3B1, jobj);
    jobj->translate.y = y;
    if (!(jobj->flags & 0x2000000)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

#endif
