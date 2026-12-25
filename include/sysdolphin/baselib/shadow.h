#ifndef SYSDOLPHIN_BASELIB_SHADOW_H
#define SYSDOLPHIN_BASELIB_SHADOW_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/tobj.h"
#include "dolphin/mtx.h"

/* A shadow texture: the objects drawn into it, seen from the light. */
typedef struct HSD_Shadow {
    /* 0x00 */ HSD_SList *objects; /* the joints that cast it */
    /* 0x04 */ HSD_CObj *camera;
    /* 0x08 */ HSD_TObj *texture;
    /* 0x0C */ f32 scaleS;
    /* 0x10 */ f32 scaleT;
    /* 0x14 */ f32 transS;
    /* 0x18 */ f32 transT;
    /* 0x1C */ s32 active;
    /* 0x20 */ u8 intensity;
    /* 0x24 */ void *user_data;
} HSD_Shadow;

typedef struct HSD_ViewingRect {
    /* 0x00 */ Vec position;
    /* 0x0C */ Vec up;
    /* 0x18 */ Vec right;
    /* 0x24 */ Vec look_vec;
    /* 0x30 */ Vec look;
    /* 0x3C */ f32 distance;
    /* 0x40 */ f32 top;
    /* 0x44 */ f32 bottom;
    /* 0x48 */ f32 left;
    /* 0x4C */ f32 right_max;
    /* 0x50 */ s32 perspective;
} HSD_ViewingRect;

HSD_ObjAllocData *HSD_ShadowGetAllocData(void);
void HSD_ShadowInitAllocData(void);
HSD_Shadow *HSD_ShadowAlloc(void);
void HSD_ShadowRemove(HSD_Shadow *shadow);
void HSD_ShadowInit(HSD_Shadow *shadow);
void HSD_ShadowSetSize(HSD_Shadow *shadow, u16 width, u16 height);
void HSD_ShadowStartRender(HSD_Shadow *shadow);
void HSD_ShadowEndRender(HSD_Shadow *shadow);
void shadowSetupCamera(HSD_Shadow *shadow, HSD_LObj *lobj, f32 distance);
void HSD_ShadowSetActive(HSD_Shadow *shadow, s32 active);
void HSD_ShadowAddObject(HSD_Shadow *shadow, HSD_JObj *jobj);
void HSD_ShadowDeleteObject(HSD_Shadow *shadow, HSD_JObj *jobj);
void makeMatrix(HSD_Shadow *shadow);
void HSD_ViewingRectInit(HSD_ViewingRect *rect, Vec *position, Vec *interest, Vec *up, s32 perspective);

#endif
