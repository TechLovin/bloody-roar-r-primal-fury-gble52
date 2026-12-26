/* 0x80162874-0x80163148. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"


void GObj_GXReorder(HSD_GObj *gobj, HSD_GObj *prev) {
    u8 i = gobj->gx_link;
    gobj->prev_gx = prev;
    if (prev != NULL) {
        gobj->next_gx = prev->next_gx;
        prev->next_gx = gobj;
    } else {
        gobj->next_gx = gobjGXLinkHeads[i];
        gobjGXLinkHeads[i] = gobj;
    }
    if (gobj->next_gx != NULL) {
        gobj->next_gx->prev_gx = gobj;
        return;
    }
    gobjGXLinkTails[gobj->gx_link] = gobj;
}

/* Returns the first node of gobj's drawing list whose priority isn't lower, or NULL. */
static inline HSD_GObj *GObj_FindGXLinkLast(HSD_GObj *gobj) {
    HSD_GObj *n;
    for (n = gobjGXLinkHeads[gobj->gx_link]; n != NULL && n->render_priority < gobj->render_priority; n = n->next_gx) {
    }
    return n;
}

/*
 * Puts gobj into the drawing list gx_link: 0 behind the objects of its priority, 1 before them, 2 after ref,
 * 3 before ref, like CreateGObj. GUESS: one inline for all eight functions, as with GObj_MoveGXLink below; the
 * cases a caller does not use leave no code, but their variables explain the frame of GObj_SetupGXLink.
 */
static inline void GObj_SetupLink(s32 where, HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority, HSD_GObj *ref) {
    HSD_GObj *p;

    gobj->render_cb = render_cb;
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    switch (where) {
    case 0:
        for (p = gobjGXLinkTails[gobj->gx_link]; p != NULL && p->render_priority > gobj->render_priority; p = p->prev_gx) {
        }
        GObj_GXReorder(gobj, p);
        break;
    case 1:
        p = GObj_FindGXLinkLast(gobj);
        if (p != NULL) {
            p = p->prev_gx;
        } else {
            p = gobjGXLinkTails[gobj->gx_link];
        }
        GObj_GXReorder(gobj, p);
        break;
    case 2:
        GObj_GXReorder(gobj, ref);
        break;
    case 3:
        GObj_GXReorder(gobj, ref->prev_gx);
        break;
    }
}

void GObj_SetupGXLink(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority) {
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0xA7, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    GObj_SetupLink(0, gobj, render_cb, gx_link, priority, NULL);
}

void gobjSetupGXLinkFirst(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority) {
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0xCD, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    GObj_SetupLink(1, gobj, render_cb, gx_link, priority, NULL);
}

void gobjSetupGXLinkAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    GObj_SetupLink(2, gobj, render_cb, ref->gx_link, ref->render_priority, ref);
}

void gobjSetupGXLinkBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    GObj_SetupLink(3, gobj, render_cb, ref->gx_link, ref->render_priority, ref);
}

void GObj_SetupGXLinkMax(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority) {
    GObj_SetupLink(0, gobj, render_cb, HSD_GObjLibInitData.gx_link_max + 1, priority, NULL);
}

void GObj_SetupGXLinkMaxSorted(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority) {
    GObj_SetupLink(1, gobj, render_cb, HSD_GObjLibInitData.gx_link_max + 1, priority, NULL);
}

void gobjSetupGXLinkMaxAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    GObj_SetupLink(2, gobj, render_cb, HSD_GObjLibInitData.gx_link_max + 1, ref->render_priority, ref);
}

void gobjSetupGXLinkMaxBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    GObj_SetupLink(3, gobj, render_cb, HSD_GObjLibInitData.gx_link_max + 1, ref->render_priority, ref);
}

void gobjRemoveGXLink(HSD_GObj *gobj) {
    if (gobj->gx_link == 0xFF) {
        __assert("gobjgxlink.c", 0x19F, "gobj->gx_link != HSD_GOBJ_GXLINK_NONE");
    }
    if (gobj->prev_gx != NULL) {
        gobj->prev_gx->next_gx = gobj->next_gx;
    } else {
        gobjGXLinkHeads[gobj->gx_link] = gobj->next_gx;
    }
    if (gobj->next_gx != NULL) {
        gobj->next_gx->prev_gx = gobj->prev_gx;
    } else {
        gobjGXLinkTails[gobj->gx_link] = gobj->prev_gx;
    }
    gobj->gx_link = 0xFF;
    gobj->render_priority = 0;
    gobj->prev_gx = NULL;
    gobj->next_gx = NULL;
}

/*
 * Moves gobj to the drawing list gx_link: 0 behind the objects of its priority, 1 before them, 2 after ref,
 * 3 before ref, like gobjMovePLink. GUESS: one inline for all eight functions; the cases a caller does not use
 * leave no code, but their variables explain the size of its frame.
 */
static inline void GObj_MoveGXLink(s32 where, HSD_GObj *gobj, u8 gx_link, u8 priority, HSD_GObj *ref) {
    HSD_GObj *p;

    gobjRemoveGXLink(gobj);
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    switch (where) {
    case 0:
        for (p = gobjGXLinkTails[gobj->gx_link]; p != NULL && p->render_priority > gobj->render_priority; p = p->prev_gx) {
        }
        GObj_GXReorder(gobj, p);
        break;
    case 1:
        p = GObj_FindGXLinkLast(gobj);
        if (p != NULL) {
            p = p->prev_gx;
        } else {
            p = gobjGXLinkTails[gobj->gx_link];
        }
        GObj_GXReorder(gobj, p);
        break;
    case 2:
        GObj_GXReorder(gobj, ref);
        break;
    case 3:
        GObj_GXReorder(gobj, ref->prev_gx);
        break;
    }
}

void gobjMoveGXLink(HSD_GObj *gobj, u8 gx_link, u8 priority) {
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0x1F7, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    GObj_MoveGXLink(0, gobj, gx_link, priority, NULL);
}

void gobjMoveGXLinkFirst(HSD_GObj *gobj, u8 gx_link, u8 priority) {
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0x217, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    GObj_MoveGXLink(1, gobj, gx_link, priority, NULL);
}

void gobjMoveGXLinkAfter(HSD_GObj *gobj, HSD_GObj *ref) {
    GObj_MoveGXLink(2, gobj, ref->gx_link, ref->render_priority, ref);
}

void gobjMoveGXLinkBefore(HSD_GObj *gobj, HSD_GObj *ref) {
    GObj_MoveGXLink(3, gobj, ref->gx_link, ref->render_priority, ref);
}

void gobjMoveGXLinkMax(HSD_GObj *gobj, u8 priority) {
    GObj_MoveGXLink(0, gobj, HSD_GObjLibInitData.gx_link_max + 1, priority, NULL);
}

void gobjMoveGXLinkMaxFirst(HSD_GObj *gobj, u8 priority) {
    GObj_MoveGXLink(1, gobj, HSD_GObjLibInitData.gx_link_max + 1, priority, NULL);
}

void gobjMoveGXLinkMaxAfter(HSD_GObj *gobj, HSD_GObj *ref) {
    GObj_MoveGXLink(2, gobj, HSD_GObjLibInitData.gx_link_max + 1, ref->render_priority, ref);
}

void gobjMoveGXLinkMaxBefore(HSD_GObj *gobj, HSD_GObj *ref) {
    GObj_MoveGXLink(3, gobj, HSD_GObjLibInitData.gx_link_max + 1, ref->render_priority, ref);
}
