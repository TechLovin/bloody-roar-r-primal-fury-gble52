/* 0x80161C7C-0x80162114. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
typedef struct Obj161F10 {
    u8 pad[0xC];
    u8 s_link;
    u8 a : 1;
    u8 b : 1;
    u8 c : 2;
    u8 rest : 4;
    s32 gobj;
    s32 on_invoke;
} Obj161F10;
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
void __assert(void *, int, void *);
void HSD_ObjFree(void *, s32);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void __assert(void *a, int b, void *c);

#define HSD_ASSERT(line, cond) ((cond) ? ((void)0) : __assert("gobjproc.c", line, #cond))

static inline Obj161F10 *GObjProcAlloc(void) {
    extern u8 gobjProcAllocData[];
    Obj161F10 *gproc = HSD_ObjAlloc(gobjProcAllocData);
    HSD_ASSERT(0x1F, gproc);
    return gproc;
}

void HSD_GObjProc_QueueProc(Nd161 *n) {
    extern Fl161 gobjRunState[];
    extern u8 HSD_GObjLibInitData;
    extern Nd161 *gobjProcNext;
    extern s32 gobjProcPriority;
    extern Nd161 *gobjProcRunning;
    extern Nd161 **gobjProcHeads;
    extern Nd161 **gobjProcLinkTable;
    Nd161 *q;
    Ty161 *t;
    u8 lvl = n->lvl;
    Ty161 *type = n->type;
    s32 idx = type->idx;
    if (gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] != NULL) {
        for (t = type; t != NULL; t = t->parent) {
            for (q = t->head; q != NULL; q = q->next0) {
                if (q->lvl == lvl) {
                    if (gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] == q) {
                        gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] = n;
                    }
                    goto found;
                }
            }
        }
    } else {
        gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] = n;
    }
    while (idx-- != 0) {
        q = gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)];
        if (q != NULL) {
            goto found;
        }
    }
    n->next = gobjProcHeads[lvl];
    gobjProcHeads[lvl] = n;
    n->prev = NULL;
    goto done;
found:
    n->next = q->next;
    q->next = n;
    n->prev = q;
done:
    if (n->next != NULL) {
        n->next->prev = n;
    }
    n->next0 = type->head;
    type->head = n;
    if (gobjRunState[0].a) {
        if (n->prev == gobjProcRunning && n->next == gobjProcNext && lvl == gobjProcPriority) {
            gobjProcNext = n;
        }
    }
}

void HSD_GObjProc_UnqueueProc(Nd161 *n) {
    extern u8 gobjRunState[];
    extern u8 HSD_GObjLibInitData;
    extern Nd161 *gobjProcNext;
    extern Nd161 **gobjProcHeads;
    extern Nd161 **gobjProcLinkTable;
    s32 idx = n->type->idx;
    u8 lvl = n->lvl;
    if (((gobjRunState[0] >> 7) & 1) && n == gobjProcNext) {
        gobjProcNext = n->next;
    }
    if (n == gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)]) {
        Nd161 *p = n->prev;
        if (p != NULL && p->type->idx == idx) {
            gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] = p;
        } else {
            gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData + 1)] = NULL;
        }
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        gobjProcHeads[lvl] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
}

void HSD_GObjProc_UnlinkProcFromGObj(Nd161 *n) {
    Ty161 *t = n->type;
    Nd161 *p;
    HSD_GObjProc_UnqueueProc(n);
    if (t->head == n) {
        t->head = n->next0;
    } else {
        p = t->head;
        while (p->next0 != n) p = p->next0;
        p->next0 = n->next0;
    }
}

void *HSD_GObj_SetupProc(s32 arg0, s32 arg1, u8 pri) {
    extern u8 HSD_GObjLibInitData;
    Obj161F10 *gproc = GObjProcAlloc();
    if (pri > (&HSD_GObjLibInitData)[2]) {
        __assert("gobjproc.c", 0xD8, "pri <= HSD_GObjLibInitData.gproc_pri_max");
    }
    gproc->s_link = pri;
    gproc->a = gproc->b = 0;
    gproc->c = 3;
    gproc->gobj = arg0;
    gproc->on_invoke = arg1;
    HSD_GObjProc_QueueProc((Nd161 *)gproc);
    return gproc;
}

extern Fl161 gobjRunState[];
extern u8 gobjProcAllocData[];
extern Nd161 *gobjProcRunning;
void HSD_GObjProc_RemoveProc(Nd161 *n) {
    if (!gobjRunState[0].a && n == gobjProcRunning) {
        gobjRunState[0].c = 1;
        return;
    }
    HSD_GObjProc_UnlinkProcFromGObj(n);
    HSD_ObjFree(gobjProcAllocData, (s32)n);
}

#pragma push
#pragma dont_inline on
void HSD_GObjProc_RemoveAllProcs(Ty161 *t) {
    Nd161 *p = t->head;
    Nd161 *next;
    for (; p != NULL; p = next) {
        next = p->next0;
        if (!gobjRunState[0].a && p == gobjProcRunning) {
            gobjRunState[0].c = 1;
        } else {
            HSD_GObjProc_UnlinkProcFromGObj(p);
            HSD_ObjFree(gobjProcAllocData, (s32)p);
        }
    }
}
#pragma pop
