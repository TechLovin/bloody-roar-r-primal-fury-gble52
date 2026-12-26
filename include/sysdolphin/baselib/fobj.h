#ifndef SYSDOLPHIN_BASELIB_FOBJ_H
#define SYSDOLPHIN_BASELIB_FOBJ_H

#include "common.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/objalloc.h"

/* An animated value, read as its type says. */
typedef union HSD_ObjData {
    f32 fv;
    s32 iv;
    Vec p;
} HSD_ObjData;

/* Stores an animated value of the given type in an object. */
typedef void (*HSD_ObjUpdateFunc)(void *obj, s32 type, HSD_ObjData *val);

typedef struct HSD_FObj {
    /* 0x00 */ struct HSD_FObj *next;
    /* 0x04 */ u8 *ad;
    /* 0x08 */ u8 *ad_head;
    /* 0x0C */ u32 length;
    /* 0x10 */ u8 flags;
    /* 0x11 */ u8 op;
    /* 0x12 */ u8 op_intrp;
    /* 0x13 */ u8 obj_type;
    /* 0x14 */ u8 frac_value;
    /* 0x15 */ u8 frac_slope;
    /* 0x16 */ u16 nb_pack;
    /* 0x18 */ s16 startframe;
    /* 0x1A */ u16 fterm;
    /* 0x1C */ f32 time;
    /* 0x20 */ f32 p0;
    /* 0x24 */ f32 p1;
    /* 0x28 */ f32 d0;
    /* 0x2C */ f32 d1;
} HSD_FObj;
typedef struct HSD_FObjDesc {
    /* 0x00 */ struct HSD_FObjDesc *next;
    /* 0x04 */ u32 length;
    /* 0x08 */ f32 startframe;
    /* 0x0C */ u8 obj_type;
    /* 0x0D */ u8 frac_value;
    /* 0x0E */ u8 frac_slope;
    /* 0x10 */ u8 *ad;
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
