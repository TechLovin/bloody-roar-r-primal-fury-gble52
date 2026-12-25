#ifndef SYSDOLPHIN_BASELIB_SHADOW_H
#define SYSDOLPHIN_BASELIB_SHADOW_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct S8015818C_Rect { u32 img_ptr; u16 w; u16 h; } S8015818C_Rect;
typedef struct S8015818C_Inner { u8 pad[0x58]; S8015818C_Rect *imagedesc; } S8015818C_Inner;
typedef struct S8015818C_Node { struct S8015818C_Node *next; u32 data; } S8015818C_Node;
typedef struct S8015818C { S8015818C_Node *list; u32 camera; S8015818C_Inner *texture; u8 pad[0x14]; u8 intensity; } S8015818C;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct S801587CC {
    s32 a, b, c;
    V3 v0C;
    V3 v18;
    V3 v24;
    V3 v30;
    f32 f3C, f40, f44, f48, f4C;
    s32 f50;
} S801587CC;

HSD_ObjAllocData *HSD_ShadowGetAllocData(void);
void HSD_ShadowInitAllocData(void);
void *HSD_ShadowAlloc(void);
void HSD_ShadowInit(void *arg0);
void HSD_ShadowSetSize(void *arg0, u16 w, u16 h);
u32 HSD_ShadowStartRender(S8015818C *arg0);
void HSD_ShadowEndRender(void *arg0);
void shadowSetupCamera(s32 *arg0, void *arg1, f32 farg0);
void HSD_ShadowDeleteObject(void **arg0, void *arg1);
void makeMatrix(u8 *arg0);
void HSD_ViewingRectInit(S801587CC *arg0, S801587CC *arg1, s32 arg2, void *arg3, s32 arg4);

#endif
