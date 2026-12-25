#ifndef SYSDOLPHIN_BASELIB_FOBJ_H
#define SYSDOLPHIN_BASELIB_FOBJ_H

#include "common.h"

extern char fobjAllocData[48];

void *HSD_FObjGetAllocData(void);
void HSD_FObjInitAllocData(void);
void HSD_FObjStopAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0);
void HSD_FObjInterpretAnim(void *arg0, s32 arg1, s32 arg2, f32 rate);
void HSD_FObjInterpretAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0);
void *HSD_FObjAlloc(void);

#endif
