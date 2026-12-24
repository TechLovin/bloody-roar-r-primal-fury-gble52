/* 0x80157890-0x80157B58. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
extern int HSD_SListAppendList(int *arg0, int *arg1);
void __assert(void *, int, void *);
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *, void *);
void HSD_ObjAllocInit(void *, int, int);
void HSD_ObjFree(void *, s32);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);
void HSD_ListInitAllocData(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FB5BC[];
    void HSD_ObjAllocInit(void *, int, int);
    HSD_ObjAllocInit(lbl_801FB590, 8, 4);
    HSD_ObjAllocInit(lbl_801FB5BC, 0xC, 4);
}

void *HSD_SListGetAllocData(void) {
    extern char lbl_801FB590[];
    return lbl_801FB590;
}

void *HSD_DListGetAllocData(void) {
    extern char lbl_801FB5BC[];
    return lbl_801FB5BC;
}

void *HSD_SListAlloc(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    void *p = (void *)HSD_ObjAlloc(lbl_801FB590);
    if (p == 0) {
        __assert(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    return p;
}

int HSD_SListAllocAndAppend(void *arg0, int arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    int *p = (int *)HSD_ObjAlloc(lbl_801FB590);
    if (p == 0) {
        __assert(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = arg1;
    return HSD_SListAppendList(p ? arg0 : arg0, p);
}

s32 *HSD_SListPrependList(s32 arg0, s32 *arg1);

ListNode80164 *HSD_SListAllocAndPrepend(ListNode80164 *arg0, void *arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    s32 *p = (s32 *)HSD_ObjAlloc(lbl_801FB590);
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

s32 HSD_SListRemove(s32 *arg0) {
    extern char lbl_801FB590[];
    void HSD_ObjFree(void *, s32);
    s32 v;
    if (arg0 != NULL) {
        v = *arg0;
        HSD_ObjFree(lbl_801FB590, (s32)arg0);
        return v;
    }
    return 0;
}
