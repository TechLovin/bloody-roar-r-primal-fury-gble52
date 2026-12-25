#ifndef SYSDOLPHIN_BASELIB_WOBJ_H
#define SYSDOLPHIN_BASELIB_WOBJ_H

#include "common.h"

void HSD_WObjReqAnim(void *arg0, f32 farg0);
void HSD_WObjAddAnim(u32 *arg0, s32 *arg1);
void HSD_WObjInterpretAnim(void *arg0);
void **HSD_WObjLoadDesc(void **arg0);
void HSD_WObjSetPosition(void *arg0, s32 arg1_);
s32 HSD_WObjAlloc(void);
void WObjRelease(void *self);
void WObjAmnesia(u32 self);

#endif
