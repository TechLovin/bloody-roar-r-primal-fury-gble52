#ifndef SYSDOLPHIN_BASELIB_FOBJ_H
#define SYSDOLPHIN_BASELIB_FOBJ_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"

/* Stores an animated value of the given type in an object. */
typedef void (*HSD_ObjUpdateFunc)(void *obj, s32 type, f32 *val);

typedef struct HSD_FObj {
    struct HSD_FObj *next;
    u8 *ad;
    u8 *ad_head;
    u32 length;
    u8 flags;
    u8 op;
    u8 op_intrp;
    u8 obj_type;
    u8 frac_value;
    u8 frac_slope;
    u16 nb_pack;
    s16 startframe;
    u16 fterm;
    f32 time;
    f32 p0;
    f32 p1;
    f32 d0;
    f32 d1;
} HSD_FObj;
typedef struct HSD_FObjDesc {
    struct HSD_FObjDesc *next;
    u32 length;
    f32 startframe;
    u8 obj_type;
    u8 frac_value;
    u8 frac_slope;
    u8 *ad;
} HSD_FObjDesc;

extern HSD_ObjAllocData fobjAllocData;

HSD_ObjAllocData *HSD_FObjGetAllocData(void);
void HSD_FObjInitAllocData(void);
void HSD_FObjRemoveAll(HSD_FObj *fobj);
void HSD_FObjReqAnimAll(HSD_FObj *fobj, f32 frame);
void HSD_FObjStopAnimAll(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate);
void HSD_FObjInterpretAnim(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate);
void HSD_FObjInterpretAnimAll(HSD_FObj *fobj, void *obj, HSD_ObjUpdateFunc update_func, f32 rate);
HSD_FObj *HSD_FObjLoadDesc(HSD_FObjDesc *desc);
HSD_FObj *HSD_FObjAlloc(void);

#endif
