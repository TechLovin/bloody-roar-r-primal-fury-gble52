#ifndef SYSDOLPHIN_BASELIB_DOBJ_H
#define SYSDOLPHIN_BASELIB_DOBJ_H

#include "common.h"

void HSD_DObjSetCurrent(s32 arg0);
void HSD_DObjSetFlags(void *arg0, s32 arg1);
void HSD_DObjClearFlags(void *arg0, s32 arg1);
void HSD_DObjAddAnimAll(void *a, void *b, void *c);
void HSD_DObjReqAnimAllByFlags(void *a, s32 arg1, f32 farg0);
void HSD_DObjAnimAll(void *arg0);
s32 DObjLoad(u8 *arg0, u8 *arg1);
void **HSD_DObjLoadDesc(void **arg0);
void HSD_DObjRemoveAll(void **arg0);
void *HSD_DObjAlloc(void);
void HSD_DObjResolveRefsAll(void **arg0, void **arg1);
void dobjCountPolygons(void *arg0, s32 *arg1, s32 *arg2);
void HSD_DObjDisp(void *arg, int a, int b, u32 c);
void DObjRelease(void *self);
void DObjAmnesia(u32 self);

#endif
