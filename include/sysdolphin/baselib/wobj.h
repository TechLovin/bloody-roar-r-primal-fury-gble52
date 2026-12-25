#ifndef SYSDOLPHIN_BASELIB_WOBJ_H
#define SYSDOLPHIN_BASELIB_WOBJ_H

#include "common.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/robj.h"

/* A point in the world: where a camera or a light is, or what it looks at. */
typedef struct HSD_WObj {
    /* 0x00 */ HSD_Obj parent;
    /* 0x08 */ u32 flags;
    /* 0x0C */ Vec pos;
    /* 0x18 */ HSD_AObj *aobj;
    /* 0x1C */ HSD_RObj *robj;
} HSD_WObj;

typedef struct HSD_WObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ Vec pos;
    /* 0x10 */ HSD_RObjDesc *robjdesc;
} HSD_WObjDesc;

typedef struct HSD_WObjAnim {
    /* 0x00 */ HSD_AObjDesc *aobjdesc;
    /* 0x04 */ HSD_RObjAnimJoint *robjanim;
} HSD_WObjAnim;

typedef struct HSD_WObjInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ s32 (*load)(HSD_WObj *wobj, HSD_WObjDesc *desc);
    /* 0x40 */ HSD_ObjUpdateFunc update;
} HSD_WObjInfo;

extern HSD_WObjInfo hsdWObj;

#define HSD_WOBJ_METHOD(o) ((HSD_WObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_WObjReqAnim(HSD_WObj *wobj, f32 frame);
void HSD_WObjAddAnim(HSD_WObj *wobj, HSD_WObjAnim *anim);
void HSD_WObjInterpretAnim(HSD_WObj *wobj);
void HSD_WObjInit(HSD_WObj *wobj, HSD_WObjDesc *desc);
HSD_WObj *HSD_WObjLoadDesc(HSD_WObjDesc *desc);
void HSD_WObjSetPosition(HSD_WObj *wobj, Vec *pos);
void HSD_WObjSetPositionX(HSD_WObj *wobj, f32 x);
void HSD_WObjSetPositionY(HSD_WObj *wobj, f32 y);
void HSD_WObjSetPositionZ(HSD_WObj *wobj, f32 z);
void HSD_WObjGetPosition(HSD_WObj *wobj, Vec *pos);
f32 HSD_WObjGetPositionX(HSD_WObj *wobj);
f32 HSD_WObjGetPositionY(HSD_WObj *wobj);
f32 HSD_WObjGetPositionZ(HSD_WObj *wobj);
void wobjAddPositionX(HSD_WObj *wobj, f32 x);
void wobjAddPositionY(HSD_WObj *wobj, f32 y);
void wobjAddPositionZ(HSD_WObj *wobj, f32 z);
HSD_WObj *HSD_WObjAlloc(void);
void WObjRelease(void *self);
void WObjAmnesia(HSD_ClassInfo *info);

static inline void HSD_WObjUnref(HSD_WObj *wobj) {
    if (wobj != NULL) {
        if (ref_DEC(wobj)) {
            hsdDelete(wobj);
        }
    }
}

#endif
