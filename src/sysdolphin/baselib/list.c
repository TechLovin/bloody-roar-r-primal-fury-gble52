/* 0x80157890-0x80157B58. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
void HSD_ListInitAllocData(void) {
    extern char slistAllocData[];
    extern char dlistAllocData[];
    HSD_ObjAllocInit(slistAllocData, 8, 4);
    HSD_ObjAllocInit(dlistAllocData, 0xC, 4);
}

void *HSD_SListGetAllocData(void) {
    extern char slistAllocData[];
    return slistAllocData;
}

void *HSD_DListGetAllocData(void) {
    extern char dlistAllocData[];
    return dlistAllocData;
}

void *HSD_SListAlloc(void) {
    extern char slistAllocData[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    void *p = (void *)HSD_ObjAlloc(slistAllocData);
    if (p == 0) {
        __assert(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    return p;
}

int HSD_SListAllocAndAppend(void *arg0, int arg1) {
    ListNode80164 *list = HSD_SListAlloc();
    list->data = (u32 *)arg1;
    return HSD_SListAppendList(arg0, (int *)list);
}


ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *arg0, void *arg1) {
    extern char slistAllocData[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    s32 *p = (s32 *)HSD_ObjAlloc(slistAllocData);
    s32 *q;
    if (p == 0) {
        __assert(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = (s32)arg1;
    q = p;
    return (ListNode80164 *)HSD_SListPrependList((s32)arg0, q);
}

int HSD_SListAppendList(int *arg0, int *arg1) {
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F8;
    if (arg1 == 0) {
        __assert(&lbl_801FF2E8, 0xB3, &lbl_801FF2F8);
    }
    if (arg0 != 0) {
        *arg1 = *arg0;
        *arg0 = (int)arg1;
        return (int)arg0;
    }
    *arg1 = 0;
    return (int)arg1;
}

s32 *HSD_SListPrependList(s32 arg0, s32 *arg1) {
    extern M2C_UNK lbl_801FF2E8;
    extern M2C_UNK lbl_801FF300;
    if (arg1 == NULL) {
        __assert(&lbl_801FF2E8, 0xCA, &lbl_801FF300);
    }
    *arg1 = arg0;
    return arg1;
}

void *HSD_SListRemove(s32 *arg0) {
    extern char slistAllocData[];
    s32 v;
    if (arg0 != NULL) {
        v = *arg0;
        HSD_ObjFree(slistAllocData, (s32)arg0);
        return (void *) v;
    }
    return 0;
}
