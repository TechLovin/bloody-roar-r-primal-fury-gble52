#ifndef SYSDOLPHIN_BASELIB_AOBJ_H
#define SYSDOLPHIN_BASELIB_AOBJ_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/fobj.h"

/* Plays the animation curves of one object. */
typedef struct HSD_AObj {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 curr_frame;
    /* 0x08 */ f32 rewind_frame;
    /* 0x0C */ f32 end_frame;
    /* 0x10 */ f32 framerate;
    /* 0x14 */ HSD_FObj *fobj;
    /* 0x18 */ void *hsd_obj;
} HSD_AObj;

typedef struct HSD_AObjDesc {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 end_frame;
    /* 0x08 */ HSD_FObjDesc *fobjdesc;
    /* 0x0C */ void *obj_id;
} HSD_AObjDesc;

/* A function for HSD_ForeachAnim; its real parameters depend on the argument type. */
typedef void (*HSD_ForeachAnimFunc)();

void HSD_AObjInitAllocData(void);
HSD_ObjAllocData *HSD_AObjGetAllocData(void);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjReqAnim(HSD_AObj *aobj, f32 frame);
void HSD_AObjInterpretAnim(HSD_AObj *aobj, void *obj, HSD_ObjUpdateFunc update_func);
f32 aobjFmod(f32 x, f32 m);
HSD_AObj *HSD_AObjLoadDesc(HSD_AObjDesc *desc);
void HSD_AObjRemove(HSD_AObj *aobj);
HSD_AObj *HSD_AObjAlloc(void);
void HSD_AObjFree(HSD_AObj *aobj);
void callbackForeachFunc(void *a, void *b, s32 c, HSD_ForeachAnimFunc fn, s32 idx, s32 args);
void HSD_ForeachAnim(void *obj, u32 type, s32 mask, HSD_ForeachAnimFunc func, u32 arg_type, ...);
void HSD_AObjSetRewindFrame(HSD_AObj *aobj, f32 frame);
void HSD_AObjSetEndFrame(HSD_AObj *aobj, f32 frame);

extern s32 aobjEndedCount;
extern s32 aobjRunningCount;

#endif
