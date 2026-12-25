#ifndef SYSDOLPHIN_BASELIB_POBJ_H
#define SYSDOLPHIN_BASELIB_POBJ_H

#include "common.h"

void PObjUpdateFunc(void *arg0, s32 arg1, f32 *arg2);
void HSD_PObjAnimAll(void *arg0);
void *loadEnvelopeDesc(void **arg0);
void *loadShapeSetDesc(u16 *arg0);
s32 PObjLoad(u8 *arg0, u8 *arg1);
void **HSD_PObjLoadDesc(void **arg0);
void HSD_PObjRemoveAll(void *arg0);
void *HSD_PObjAlloc(void);
void pobjCountPolygons(s32 arg, s32* out0, s32* out1);
void HSD_ClearVtxDesc(void);
void HSD_PObjClearMtxMark(void *obj, u32 mark);
void PObjSetupMtx(void *arg0);

#endif
