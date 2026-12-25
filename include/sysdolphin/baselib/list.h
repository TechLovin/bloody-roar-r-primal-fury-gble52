#ifndef SYSDOLPHIN_BASELIB_LIST_H
#define SYSDOLPHIN_BASELIB_LIST_H

#include "common.h"

typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;

void HSD_ListInitAllocData(void);
void *HSD_SListGetAllocData(void);
void *HSD_SListAlloc(void);
int HSD_SListAllocAndAppend(void *arg0, int arg1);
ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *arg0, void *arg1);
int HSD_SListAppendList(int *arg0, int *arg1);
s32 *HSD_SListPrependList(s32 arg0, s32 *arg1);
void *HSD_SListRemove(s32 *arg0);

#endif
