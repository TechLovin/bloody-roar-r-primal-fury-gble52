/* 0x80161C7C-0x80162114. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/objalloc.h"

#define HSD_ASSERT(line, cond) ((cond) ? ((void)0) : __assert("gobjproc.c", line, #cond))

static inline HSD_GObjProc *GObjProcAlloc(void) {
    HSD_GObjProc *gproc = HSD_ObjAlloc(gobjProcAllocData);
    HSD_ASSERT(0x1F, gproc);
    return gproc;
}

void HSD_GObjProc_QueueProc(HSD_GObjProc *n) {
    HSD_GObjProc *q;
    HSD_GObj *t;
    u8 lvl = n->s_link;
    HSD_GObj *gobj = n->gobj;
    s32 idx = gobj->p_link;
    if (gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] != NULL) {
        for (t = gobj; t != NULL; t = t->prev) {
            for (q = t->proc; q != NULL; q = q->child) {
                if (q->s_link == lvl) {
                    if (gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] == q) {
                        gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] = n;
                    }
                    goto found;
                }
            }
        }
    } else {
        gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] = n;
    }
    while (idx-- != 0) {
        q = gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)];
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
    n->child = gobj->proc;
    gobj->proc = n;
    if (gobjRunState.flushing) {
        if (n->prev == gobjProcRunning && n->next == gobjProcNext && lvl == gobjProcPriority) {
            gobjProcNext = n;
        }
    }
}

void HSD_GObjProc_UnqueueProc(HSD_GObjProc *n) {
    s32 idx = n->gobj->p_link;
    u8 lvl = n->s_link;
    if (gobjRunState.flushing && n == gobjProcNext) {
        gobjProcNext = n->next;
    }
    if (n == gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)]) {
        HSD_GObjProc *p = n->prev;
        if (p != NULL && p->gobj->p_link == idx) {
            gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] = p;
        } else {
            gobjProcLinkTable[idx + lvl * (HSD_GObjLibInitData.p_link_max + 1)] = NULL;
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

void HSD_GObjProc_UnlinkProcFromGObj(HSD_GObjProc *n) {
    HSD_GObj *t = n->gobj;
    HSD_GObjProc *p;
    HSD_GObjProc_UnqueueProc(n);
    if (t->proc == n) {
        t->proc = n->child;
    } else {
        p = t->proc;
        while (p->child != n) p = p->child;
        p->child = n->child;
    }
}

HSD_GObjProc *HSD_GObj_SetupProc(HSD_GObj *gobj, void (*on_invoke)(HSD_GObj *gobj), u8 pri) {
    HSD_GObjProc *gproc = GObjProcAlloc();
    if (pri > HSD_GObjLibInitData.gproc_pri_max) {
        __assert("gobjproc.c", 0xD8, "pri <= HSD_GObjLibInitData.gproc_pri_max");
    }
    gproc->s_link = pri;
    gproc->flags_1 = gproc->flags_2 = 0;
    gproc->stamp = 3;
    gproc->gobj = gobj;
    gproc->on_invoke = on_invoke;
    HSD_GObjProc_QueueProc(gproc);
    return gproc;
}

void HSD_GObjProc_RemoveProc(HSD_GObjProc *n) {
    if (!gobjRunState.flushing && n == gobjProcRunning) {
        gobjRunState.remove_proc = 1;
        return;
    }
    HSD_GObjProc_UnlinkProcFromGObj(n);
    HSD_ObjFree(gobjProcAllocData, (s32)n);
}

#pragma push
#pragma dont_inline on
void HSD_GObjProc_RemoveAllProcs(HSD_GObj *t) {
    HSD_GObjProc *p = t->proc;
    HSD_GObjProc *next;
    for (; p != NULL; p = next) {
        next = p->child;
        if (!gobjRunState.flushing && p == gobjProcRunning) {
            gobjRunState.remove_proc = 1;
        } else {
            HSD_GObjProc_UnlinkProcFromGObj(p);
            HSD_ObjFree(gobjProcAllocData, (s32)p);
        }
    }
}
#pragma pop
