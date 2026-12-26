#ifndef SYSDOLPHIN_BASELIB_DOBJ_H
#define SYSDOLPHIN_BASELIB_DOBJ_H

#include "common.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/mobj.h"
#include "sysdolphin/baselib/pobj.h"

/* A shape of a joint: polygons and their material. */
typedef struct HSD_DObj {
    /* 0x00 */ HSD_Class parent;
    /* 0x04 */ struct HSD_DObj *next;
    /* 0x08 */ HSD_MObj *mobj;
    /* 0x0C */ HSD_PObj *pobj;
    /* 0x10 */ HSD_AObj *aobj;
    /* 0x14 */ u32 flags;
} HSD_DObj;

typedef struct HSD_DObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_DObjDesc *next;
    /* 0x08 */ HSD_MObjDesc *mobjdesc;
    /* 0x0C */ HSD_PObjDesc *pobjdesc;
} HSD_DObjDesc;

typedef struct HSD_ShapeAnimDObj {
    /* 0x00 */ struct HSD_ShapeAnimDObj *next;
    /* 0x04 */ HSD_ShapeAnim *shapeanim;
} HSD_ShapeAnimDObj;

typedef struct HSD_DObjInfo {
    /* 0x00 */ HSD_ClassInfo parent;
    /* 0x3C */ void (*disp)(HSD_DObj *dobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
    /* 0x40 */ s32 (*load)(HSD_DObj *dobj, HSD_DObjDesc *desc);
    /* 0x44 */ HSD_ObjUpdateFunc update;
} HSD_DObjInfo;

#define HSD_DOBJ_METHOD(o) ((HSD_DObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_DObjSetCurrent(HSD_DObj *dobj);
void HSD_DObjSetFlags(HSD_DObj *dobj, u32 flags);
void HSD_DObjClearFlags(HSD_DObj *dobj, u32 flags);
void HSD_DObjAddAnimAll(HSD_DObj *dobj, HSD_MatAnim *matanim, HSD_ShapeAnimDObj *shapeanim);
void HSD_DObjReqAnimAllByFlags(HSD_DObj *dobj, u32 flags, f32 frame);
void HSD_DObjAnimAll(HSD_DObj *dobj);
s32 DObjLoad(HSD_DObj *dobj, HSD_DObjDesc *desc);
HSD_DObj *HSD_DObjLoadDesc(HSD_DObjDesc *desc);
void HSD_DObjRemoveAll(HSD_DObj *dobj);
HSD_DObj *HSD_DObjAlloc(void);
void HSD_DObjResolveRefsAll(HSD_DObj *dobj, HSD_DObjDesc *desc);
void dobjCountPolygons(HSD_DObj *dobj, s32 *polygons, s32 *vertices);
void HSD_DObjDisp(HSD_DObj *dobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
void DObjRelease(void *self);
void DObjAmnesia(HSD_ClassInfo *info);

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : NULL;
}

static inline HSD_MObj *HSD_DObjGetMObj(HSD_DObj *dobj) {
    return dobj ? dobj->mobj : NULL;
}

#endif
