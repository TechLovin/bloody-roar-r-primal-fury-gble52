/* 0x80162114-0x80162874. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/objalloc.h"

static inline s32 GObj_PrevProcStamp(s32 stamp) {
    return (stamp == 0) ? 2 : stamp - 1;
}

void GObj_PReorder(HSD_GObj *gobj, HSD_GObj *prev) {
    u8 i = gobj->p_link;
    gobj->prev = prev;
    if (prev != NULL) {
        gobj->next = prev->next;
        prev->next = gobj;
    } else {
        gobj->next = gobjPLinkHeads[i];
        gobjPLinkHeads[i] = gobj;
    }
    if (gobj->next != NULL) {
        gobj->next->prev = gobj;
        return;
    }
    gobjPLinkTails[i] = gobj;
}

static inline HSD_GObj *GObj_Alloc(void) {
    HSD_GObj *gobj = HSD_ObjAlloc(gobjAllocData);
    return gobj;
}

static inline void GObj_PLinkLast(HSD_GObj *gobj) {
    HSD_GObj *p = gobjPLinkTails[gobj->p_link];
    while (p != NULL && p->p_priority > gobj->p_priority) {
        p = p->prev;
    }
    GObj_PReorder(gobj, p);
}

static inline void GObj_PLinkFirst(HSD_GObj *gobj) {
    HSD_GObj *p = gobjPLinkHeads[gobj->p_link];
    while (p != NULL && p->p_priority < gobj->p_priority) {
        p = p->next;
    }
    if (p != NULL) {
        p = p->prev;
    } else {
        p = gobjPLinkTails[gobj->p_link];
    }
    GObj_PReorder(gobj, p);
}

HSD_GObj *CreateGObj(s32 where, u16 classifier, u8 p_link, u8 priority, HSD_GObj *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    HSD_GObj *n;
    HSD_GObj *gobj;
    if (p_link > HSD_GObjLibInitData.p_link_max) {
        __assert(lbl_801A7C68, 0xA8, lbl_801A7C74);
    }
    gobj = n = GObj_Alloc();
    if (gobj == NULL) {
        return NULL;
    }
    n->classifier = classifier;
    n->p_link = p_link;
    n->gx_link = 0xFF;
    n->p_priority = priority;
    n->render_priority = 0;
    n->obj_kind = 0xFF;
    n->user_data_kind = 0xFF;
    n->prev_gx = NULL;
    n->next_gx = NULL;
    n->proc = NULL;
    n->render_cb = NULL;
    n->gxlink_prios = 0;
    n->hsd_obj = NULL;
    n->user_data = NULL;
    n->user_data_remove_func = NULL;
    switch (where) {
    case 0:
        GObj_PLinkLast(n);
        break;
    case 1:
        GObj_PLinkFirst(n);
        break;
    case 2:
        GObj_PReorder(n, ref);
        break;
    case 3:
        GObj_PReorder(n, ref->prev);
        break;
    }
    return n;
}

HSD_GObj *GObj_Create(u16 classifier, u8 p_link, u8 priority) {
    return CreateGObj(0, classifier, p_link, priority, NULL);
}

HSD_GObj *gobjCreateFirst(u16 classifier, u8 p_link, u8 priority) {
    return CreateGObj(1, classifier, p_link, priority, NULL);
}

HSD_GObj *gobjCreateAfter(u16 classifier, HSD_GObj *ref) {
    return CreateGObj(2, classifier, ref->p_link, ref->p_priority, ref);
}

HSD_GObj *gobjCreateBefore(u16 classifier, HSD_GObj *ref) {
    return CreateGObj(3, classifier, ref->p_link, ref->p_priority, ref);
}

void HSD_GObjFree(HSD_GObj *gobj) {
    if (!gobjRunState.flushing && gobj == gobjProcCurrent) {
        gobjRunState.free_gobj = 1;
        return;
    }
    GObj_RemoveUserData(gobj);
    gobjFreeObj(gobj);
    HSD_GObjProc_RemoveAllProcs(gobj);
    if (gobj->gx_link != 0xFF) {
        gobjRemoveGXLink(gobj);
    }
    if (gobj->prev != NULL) {
        gobj->prev->next = gobj->next;
    } else {
        gobjPLinkHeads[gobj->p_link] = gobj->next;
    }
    if (gobj->next != NULL) {
        gobj->next->prev = gobj->prev;
    } else {
        gobjPLinkTails[gobj->p_link] = gobj->prev;
    }
    HSD_ObjFree(gobjAllocData, (s32)gobj);
}

void gobjMovePLink(s32 where, HSD_GObj *gobj, u8 p_link, u8 priority, HSD_GObj *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    HSD_GObjProc *head;
    HSD_GObjProc *p;
    HSD_GObjProc *nx;
    s32 old;
    s32 new_;

    if (p_link > HSD_GObjLibInitData.p_link_max) {
        __assert(lbl_801A7C68, 0x19F, lbl_801A7C74);
    }
    if (!gobjRunState.flushing && gobj == gobjProcCurrent) {
        gobjRunState.move_gobj = 1;
        gobjRunState.where = where;
        gobjRunState.p_link = p_link;
        gobjRunState.p_prio = priority;
        gobjRunState.ref = ref;
        return;
    }
    p = gobj->proc;
    head = NULL;
    while (p != NULL) {
        HSD_GObjProc_UnqueueProc(p);
        nx = p->child;
        p->child = head;
        head = p;
        p = nx;
    }
    gobj->proc = NULL;
    if (gobj->prev != NULL) {
        gobj->prev->next = gobj->next;
    } else {
        gobjPLinkHeads[gobj->p_link] = gobj->next;
    }
    if (gobj->next != NULL) {
        gobj->next->prev = gobj->prev;
    } else {
        gobjPLinkTails[gobj->p_link] = gobj->prev;
    }
    gobj->p_link = p_link;
    gobj->p_priority = priority;
    switch (where) {
    case 0:
        GObj_PLinkLast(gobj);
        break;
    case 1:
        GObj_PLinkFirst(gobj);
        break;
    case 2:
        GObj_PReorder(gobj, ref);
        break;
    case 3:
        GObj_PReorder(gobj, ref->prev);
        break;
    }
    new_ = GObj_PrevProcStamp(gobjProcStamp);
    old = GObj_PrevProcStamp(new_);
    p = head;
    while (p != NULL) {
        nx = p->child;
        HSD_GObjProc_QueueProc(p);
        if (p->stamp == old) {
            p->stamp = new_;
        }
        p = nx;
    }
}
