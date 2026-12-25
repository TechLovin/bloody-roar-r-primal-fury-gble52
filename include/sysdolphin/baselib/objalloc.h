#ifndef SYSDOLPHIN_BASELIB_OBJALLOC_H
#define SYSDOLPHIN_BASELIB_OBJALLOC_H

#include "common.h"

/* A pool of objects of one size. It takes memory for one more object when it has none free. */
typedef struct HSD_ObjAllocData {
    /* 0x00 */ u32 num_limit_flag : 1;
    /* 0x00 */ u32 heap_limit_flag : 1;
    /* 0x04 */ void *freehead;
    /* 0x08 */ u32 used;
    /* 0x0C */ u32 free;
    /* 0x10 */ u32 peak;
    /* 0x14 */ u32 num_limit;
    /* 0x18 */ u32 heap_limit_size;
    /* 0x1C */ u32 heap_limit_num;
    /* 0x20 */ u32 size;
    /* 0x24 */ u32 align;
    /* 0x28 */ struct HSD_ObjAllocData *next;
} HSD_ObjAllocData;

void HSD_ObjSetHeap(s32 size, s32 top);
void objHeapGetInfo(s32 *size, s32 *top);
s32 objAllocGetTotal(void);
s32 objHeapGetFree(void);
s32 objAllocGetUsed(void);
s32 objAllocGetFree(void);
u32 HSD_ObjAllocAddFree(HSD_ObjAllocData *data, u32 count);
void *HSD_ObjAlloc(HSD_ObjAllocData *data);
void HSD_ObjFree(HSD_ObjAllocData *data, void *obj);
void HSD_ObjAllocInit(HSD_ObjAllocData *data, u32 size, u32 align);

#endif
