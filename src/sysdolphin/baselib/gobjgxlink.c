/* 0x80162874-0x80163148. File name from an assert. */
#include "common.h"
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
typedef struct N8016 {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[0xA];
    struct N8016 *prev;
    struct N8016 *next;
    s32 x18;
    s32 x1C;
} N8016;
typedef struct N164 { u8 pad0[3]; u8 idx; u8 pad4; u8 prio; u8 pad6[0xE]; struct N164 *link; u32 pad18; s32 val; } N164;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
typedef struct N162 { u16 id; u8 pad; u8 idx; int a; int b; int c; struct N162 *next; struct N162 *prev; } N162;
extern u8 *gobjGXLinkHeads;
typedef struct N162C {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[10];
    struct N162C *next;
    struct N162C *prev;
} N162C;
void __assert(void *a, int b, void *c);
void GObj_GXReorder(void *arg0, s32 arg1) {
    extern u8 *gobjGXLinkTails;
    N162 *n = arg0;
    N162 *p = (N162 *)arg1;
    u8 i = n->idx;
    n->prev = p;
    if (p != 0) {
        n->next = p->next;
        p->next = n;
    } else {
        int off = i * 4;
        n->next = *(N162 **)(gobjGXLinkHeads + off);
        *(N162 **)(gobjGXLinkHeads + off) = n;
    }
    if (n->next != 0) {
        n->next->prev = n;
        return;
    }
    *(N162 **)(gobjGXLinkTails + n->idx * 4) = n;
}
/* Walks arg0's link back from gobjGXLinkHeads past the lower b5 values and returns the node to insert at. */
static inline N8016 *GObj_FindGXLinkSorted(N8016 *arg0) {
    extern u8 *gobjGXLinkTails;
    N8016 *n;
    for (n = ((N8016 **)gobjGXLinkHeads)[arg0->b3]; n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    if (n != NULL) {
        return n->next;
    }
    return ((N8016 **)gobjGXLinkTails)[arg0->b3];
}
void GObj_SetupGXLink(N164 *n, s32 val, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } HSD_GObjLibInitData;
    extern N164 **gobjGXLinkTails;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void __assert(void *, int, void *);
    extern void GObj_GXReorder(N164 *);
    N164 *p;
    s32 pad[2];
    if (idx > HSD_GObjLibInitData.b) {
        __assert(lbl_801A7CA0, 0xA7, lbl_801A7CB0);
    }
    n->val = val;
    n->idx = idx;
    n->prio = prio;
    p = gobjGXLinkTails[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    GObj_GXReorder(n);
}
void gobjSetupGXLinkFirst(N8016 *arg0, s32 arg1, u8 arg2, u8 arg3) {
    extern void GObj_GXReorder(void *, s32);
    extern void __assert(void *, int, void *);
    extern u8 HSD_GObjLibInitData;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    if (arg2 > (&HSD_GObjLibInitData)[1]) {
        __assert(lbl_801A7CA0, 0xCD, lbl_801A7CB0);
    }
    arg0->x1C = arg1;
    arg0->b3 = arg2;
    arg0->b5 = arg3;
    GObj_GXReorder(arg0, (s32)GObj_FindGXLinkSorted(arg0));
}
void gobjSetupGXLinkAfter(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void GObj_GXReorder(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    GObj_GXReorder(arg0, (s32)arg2);
}
void gobjSetupGXLinkBefore(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void GObj_GXReorder(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    GObj_GXReorder(arg0, (s32)arg2->next);
}
void GObj_SetupGXLinkMax(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void GObj_GXReorder(void *, s32);
    extern u8 HSD_GObjLibInitData;
    extern u8 *gobjGXLinkTails;
    N8016 *n;
    u8 lvl = (&HSD_GObjLibInitData)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    for (n = *(N8016 **)(gobjGXLinkTails + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    GObj_GXReorder(arg0, (s32)n);
}
void GObj_SetupGXLinkMaxSorted(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void GObj_GXReorder(void *, s32);
    extern u8 HSD_GObjLibInitData;
    u8 lvl = (&HSD_GObjLibInitData)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    GObj_GXReorder(arg0, (s32)GObj_FindGXLinkSorted(arg0));
}
void gobjSetupGXLinkMaxAfter(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void GObj_GXReorder(void *, s32);
    extern u8 HSD_GObjLibInitData;
    u8 lvl = (&HSD_GObjLibInitData)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    GObj_GXReorder(arg0, (s32)arg2);
}
void gobjSetupGXLinkMaxBefore(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void GObj_GXReorder(void *, s32);
    extern u8 HSD_GObjLibInitData;
    u8 lvl = (&HSD_GObjLibInitData)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    GObj_GXReorder(arg0, (s32)arg2->next);
}
void gobjRemoveGXLink(N8016 *arg0) {
    extern u8 *gobjGXLinkTails;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CDC[];
    if (arg0->b3 == 0xFF) {
        __assert(lbl_801A7CA0, 0x19F, lbl_801A7CDC);
    }
    if (arg0->next != NULL) {
        arg0->next->prev = arg0->prev;
    } else {
        ((N8016 **)gobjGXLinkHeads)[arg0->b3] = arg0->prev;
    }
    if (arg0->prev != NULL) {
        arg0->prev->next = arg0->next;
    } else {
        ((N8016 **)gobjGXLinkTails)[arg0->b3] = arg0->next;
    }
    arg0->b3 = 0xFF;
    arg0->b5 = 0;
    arg0->next = NULL;
    arg0->prev = NULL;
}
/* Walks arg0's link back from gobjGXLinkHeads and returns the first node whose b5 isn't lower, or NULL. */
static inline N8016 *GObj_FindGXLinkLast(N8016 *arg0) {
    N8016 *n;
    for (n = ((N8016 **)gobjGXLinkHeads)[arg0->b3]; n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    return n;
}
void gobjMoveGXLink(N164 *n, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } HSD_GObjLibInitData;
    extern N164 **gobjGXLinkTails;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void __assert(void *, int, void *);
    extern void GObj_GXReorder(N164 *);
    extern void gobjRemoveGXLink();
    N164 *p;
    s32 pad[2];
    if (idx > HSD_GObjLibInitData.b) {
        __assert(lbl_801A7CA0, 0x1F7, lbl_801A7CB0);
    }
    gobjRemoveGXLink(n);
    n->idx = idx;
    n->prio = prio;
    p = gobjGXLinkTails[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    GObj_GXReorder(n);
}
void gobjMoveGXLinkFirst(N8016 *arg0, u8 arg1, u8 arg2) {
    extern void GObj_GXReorder(void *, s32);
    extern void gobjRemoveGXLink(void *);
    extern void __assert(void *, int, void *);
    extern u8 HSD_GObjLibInitData;
    extern u8 *gobjGXLinkTails;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    N8016 *n;
    if (arg1 > (&HSD_GObjLibInitData)[1]) {
        __assert(lbl_801A7CA0, 0x217, lbl_801A7CB0);
    }
    gobjRemoveGXLink(arg0);
    arg0->b3 = arg1;
    arg0->b5 = arg2;
    n = GObj_FindGXLinkLast(arg0);
    GObj_GXReorder(arg0, (s32)(n != NULL ? n->next : ((N8016 **)gobjGXLinkTails)[arg0->b3]));
}
void gobjMoveGXLinkAfter(u8 *arg0, u8 *arg1) {
    extern int gobjRemoveGXLink();
    extern int GObj_GXReorder();
    u8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = arg1[3];
    gobjRemoveGXLink(arg0, arg1);
    arg0[3] = b;
    arg0[5] = a;
    GObj_GXReorder(arg0, arg1);
}
void gobjMoveGXLinkBefore(N8016 *arg0, N8016 *arg1) {
    extern void GObj_GXReorder(void *, s32);
    extern void gobjRemoveGXLink(void *);
    u8 b, a;
    s32 pad[4];
    a = arg1->b5;
    b = arg1->b3;
    gobjRemoveGXLink(arg0);
    arg0->b3 = b;
    arg0->b5 = a;
    GObj_GXReorder(arg0, (s32)arg1->next);
}
void gobjMoveGXLinkMax(N8016 *arg0, u8 arg1) {
    extern void GObj_GXReorder(void *, s32);
    extern void gobjRemoveGXLink(void *, u8);
    extern u8 HSD_GObjLibInitData;
    extern u8 *gobjGXLinkTails;
    N8016 *n;
    s32 pad[2];
    u8 b = (&HSD_GObjLibInitData)[1] + 1;
    gobjRemoveGXLink(arg0, arg1);
    arg0->b3 = b;
    arg0->b5 = arg1;
    for (n = *(N8016 **)(gobjGXLinkTails + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    GObj_GXReorder(arg0, (s32)n);
}
void gobjMoveGXLinkMaxFirst(N8016 *arg0, u8 arg1) {
    extern void GObj_GXReorder(void *, s32);
    extern void gobjRemoveGXLink(void *);
    extern u8 HSD_GObjLibInitData;
    extern u8 *gobjGXLinkTails;
    N8016 *n;
    u8 lvl = (&HSD_GObjLibInitData)[1] + 1;
    gobjRemoveGXLink(arg0);
    arg0->b3 = lvl;
    arg0->b5 = arg1;
    n = GObj_FindGXLinkLast(arg0);
    GObj_GXReorder(arg0, (s32)(n != NULL ? n->next : ((N8016 **)gobjGXLinkTails)[arg0->b3]));
}
void gobjMoveGXLinkMaxAfter(u8 *arg0, u8 *arg1) {
    extern M2C_UNK HSD_GObjLibInitData;
    extern int gobjRemoveGXLink();
    extern int GObj_GXReorder();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&HSD_GObjLibInitData, u8 *, 1) + 1;
    gobjRemoveGXLink(arg0, M2C_FIELD(&HSD_GObjLibInitData, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    GObj_GXReorder(arg0, arg1);
}
void gobjMoveGXLinkMaxBefore(u8 *arg0, u8 *arg1) {
    extern M2C_UNK HSD_GObjLibInitData;
    extern int gobjRemoveGXLink();
    extern int GObj_GXReorder();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&HSD_GObjLibInitData, u8 *, 1) + 1;
    gobjRemoveGXLink(arg0, M2C_FIELD(&HSD_GObjLibInitData, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    GObj_GXReorder(arg0, *(s32 *)(arg1 + 0x14));
}
extern N163 **gobjPLinkHeads;