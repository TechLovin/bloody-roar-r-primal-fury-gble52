#ifndef SYSDOLPHIN_BASELIB_OBJALLOC_H
#define SYSDOLPHIN_BASELIB_OBJALLOC_H

#include "common.h"

void HSD_ObjSetHeap(s32 arg0, s32 arg1);
void objHeapGetInfo(s32 *arg0, s32 *arg1);
s32 objAllocGetTotal(void);
s32 objHeapGetFree(void);
s32 objAllocGetUsed(void);
s32 objAllocGetFree(void);
u32 HSD_ObjAllocAddFree(void *p, u32 count);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);

#endif
