#ifndef SYSDOLPHIN_BASELIB_FOG_H
#define SYSDOLPHIN_BASELIB_FOG_H

#include "common.h"

void *HSD_FogLoadDesc(void *arg0);
void HSD_FogInit(void *a, void *b);
void *HSD_FogAdjLoadDesc(void *arg0);
void HSD_FogAdjInit(u8 *a, u8 *b);
s32 fn_80157338(void *arg0);
void FogUpdateFunc(u8 *p, u32 id, f32 *v);

#endif
