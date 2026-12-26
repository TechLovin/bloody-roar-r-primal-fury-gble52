/* 0x80157890-0x80157B58. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/objalloc.h"

static HSD_ObjAllocData slistAllocData;
static HSD_ObjAllocData dlistAllocData;

void HSD_ListInitAllocData(void) {
    HSD_ObjAllocInit(&slistAllocData, 8, 4);
    HSD_ObjAllocInit(&dlistAllocData, 0xC, 4);
}

HSD_ObjAllocData *HSD_SListGetAllocData(void) {
    return &slistAllocData;
}

HSD_ObjAllocData *HSD_DListGetAllocData(void) {
    return &dlistAllocData;
}

HSD_SList *HSD_SListAlloc(void) {
    HSD_SList *list = HSD_ObjAlloc(&slistAllocData);
    if (list == NULL) {
        __assert("list.c", 0x4C, "list");
    }
    memset(list, 0, sizeof(HSD_SList));
    return list;
}

HSD_SList *HSD_SListAllocAndAppend(HSD_SList *next, void *data) {
    HSD_SList *list = HSD_SListAlloc();
    list->data = data;
    return HSD_SListAppendList(next, list);
}

HSD_SList *HSD_SListAllocAndPrepend(HSD_SList *prev, void *data) {
    HSD_SList *list = HSD_SListAlloc();
    list->data = data;
    return HSD_SListPrependList(prev, list);
}

HSD_SList *HSD_SListAppendList(HSD_SList *list, HSD_SList *next) {
    if (next == NULL) {
        __assert("list.c", 0xB3, "next");
    }
    if (list != NULL) {
        next->next = list->next;
        list->next = next;
        return list;
    }
    next->next = NULL;
    return next;
}

HSD_SList *HSD_SListPrependList(HSD_SList *list, HSD_SList *prev) {
    if (prev == NULL) {
        __assert("list.c", 0xCA, "prev");
    }
    prev->next = list;
    return prev;
}

HSD_SList *HSD_SListRemove(HSD_SList *list) {
    if (list != NULL) {
        HSD_SList *next = list->next;
        HSD_ObjFree(&slistAllocData, list);
        return next;
    }
    return NULL;
}
