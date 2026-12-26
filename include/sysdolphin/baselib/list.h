#ifndef SYSDOLPHIN_BASELIB_LIST_H
#define SYSDOLPHIN_BASELIB_LIST_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct HSD_SList {
    /* 0x00 */ struct HSD_SList *next;
    /* 0x04 */ void *data;
} HSD_SList;

void HSD_ListInitAllocData(void);
HSD_ObjAllocData *HSD_SListGetAllocData(void);
HSD_ObjAllocData *HSD_DListGetAllocData(void);
HSD_SList *HSD_SListAlloc(void);
HSD_SList *HSD_SListAllocAndAppend(HSD_SList *next, void *data);
HSD_SList *HSD_SListAllocAndPrepend(HSD_SList *prev, void *data);
HSD_SList *HSD_SListAppendList(HSD_SList *list, HSD_SList *next);
HSD_SList *HSD_SListPrependList(HSD_SList *list, HSD_SList *prev);
HSD_SList *HSD_SListRemove(HSD_SList *list);

#endif
