#ifndef SYSDOLPHIN_BASELIB_SHADOW_H
#define SYSDOLPHIN_BASELIB_SHADOW_H

#include "common.h"

void *HSD_ShadowGetAllocData(void);
void HSD_ShadowInitAllocData(void);
void *HSD_ShadowAlloc(void);
void HSD_ShadowInit(void *arg0);
void HSD_ShadowSetSize(void *arg0, u16 w, u16 h);
void HSD_ShadowEndRender(void *arg0);
void shadowSetupCamera(s32 *arg0, void *arg1, f32 farg0);
void HSD_ShadowDeleteObject(void **arg0, void *arg1);
void makeMatrix(u8 *arg0);

#endif
