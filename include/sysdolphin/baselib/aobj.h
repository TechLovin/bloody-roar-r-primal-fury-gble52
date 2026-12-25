#ifndef SYSDOLPHIN_BASELIB_AOBJ_H
#define SYSDOLPHIN_BASELIB_AOBJ_H

#include "common.h"

typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;

void HSD_AObjInitAllocData(void);
void *HSD_AObjGetAllocData(void);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjReqAnim(void *arg0, f32 farg0);
void HSD_AObjInterpretAnim(s32 arg0, void *arg1, s32 arg2);
f32 aobjFmod(f32 x, f32 m);
s32 HSD_AObjLoadDesc(s32 a0);
void HSD_AObjRemove(Obj8013F8EC *arg0);
void *HSD_AObjAlloc(void);
void HSD_AObjFree(s32 arg0);
void callbackForeachFunc(void *a, void *b, s32 c, s32 fn, s32 idx, s32 args);
void HSD_ForeachAnim(void *obj, u32 type, s32 mask, s32 func, u32 arg_type, ...);
void HSD_AObjSetRewindFrame(void *arg0, f32 farg0);
void HSD_AObjSetEndFrame(void *arg0, f32 farg0);

#endif
