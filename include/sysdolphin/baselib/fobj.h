#ifndef SYSDOLPHIN_BASELIB_FOBJ_H
#define SYSDOLPHIN_BASELIB_FOBJ_H

#include "common.h"

typedef struct Node145A40 {
    struct Node145A40 *next;
    s32 ad;
    s32 ad_head;
    u8 pad[4];
    u8 flags;
    u8 op;
    u8 op_intrp;
    u8 pad2[3];
    s16 nb_pack;
    s16 startframe;
    s16 fterm;
    f32 time;
    f32 p0;
    f32 p1;
    f32 d0;
    f32 d1;
} Node145A40;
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

extern char fobjAllocData[48];

void *HSD_FObjGetAllocData(void);
void HSD_FObjInitAllocData(void);
void HSD_FObjRemoveAll(HSD_FObj *fobj);
void HSD_FObjReqAnimAll(Node145A40 *p, f32 arg);
void HSD_FObjStopAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0);
void HSD_FObjInterpretAnim(void *arg0, s32 arg1, s32 arg2, f32 rate);
void HSD_FObjInterpretAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0);
HSD_FObj *HSD_FObjLoadDesc(HSD_FObjDesc *desc);
void *HSD_FObjAlloc(void);

#endif
