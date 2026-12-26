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

/* Walks gobj's drawing list past the lower priorities and returns the node to insert after. */
static inline HSD_GObj *GObj_FindGXLinkSorted(HSD_GObj *gobj) {
    HSD_GObj *n;
    for (n = gobjGXLinkHeads[gobj->gx_link]; n != NULL && n->render_priority < gobj->render_priority; n = n->next_gx) {
    }
    if (n != NULL) {
        return n->prev_gx;
    }
    return gobjGXLinkTails[gobj->gx_link];
}

void GObj_SetupGXLink(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority) {
    HSD_GObj *p;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0xA7, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    gobj->render_cb = render_cb;
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    p = gobjGXLinkTails[gobj->gx_link];
    while (p != NULL && p->render_priority > gobj->render_priority) {
        p = p->prev_gx;
    }
    GObj_GXReorder(gobj, p);
}

void gobjSetupGXLinkFirst(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 gx_link, u8 priority) {
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0xCD, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    gobj->render_cb = render_cb;
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    GObj_GXReorder(gobj, GObj_FindGXLinkSorted(gobj));
}

void gobjSetupGXLinkAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    u8 t3, t5;
    t5 = ref->render_priority;
    t3 = ref->gx_link;
    gobj->render_cb = render_cb;
    gobj->gx_link = t3;
    gobj->render_priority = t5;
    GObj_GXReorder(gobj, ref);
}

void gobjSetupGXLinkBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    u8 t3, t5;
    t5 = ref->render_priority;
    t3 = ref->gx_link;
    gobj->render_cb = render_cb;
    gobj->gx_link = t3;
    gobj->render_priority = t5;
    GObj_GXReorder(gobj, ref->prev_gx);
}

void GObj_SetupGXLinkMax(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority) {
    HSD_GObj *n;
    u8 lvl = HSD_GObjLibInitData.gx_link_max;
    gobj->render_cb = render_cb;
    gobj->gx_link = lvl + 1;
    gobj->render_priority = priority;
    for (n = gobjGXLinkTails[gobj->gx_link]; n != NULL && n->render_priority > gobj->render_priority; n = n->prev_gx) {
    }
    GObj_GXReorder(gobj, n);
}

void GObj_SetupGXLinkMaxSorted(HSD_GObj *gobj, GObj_RenderFunc render_cb, u8 priority) {
    u8 lvl = HSD_GObjLibInitData.gx_link_max;
    gobj->render_cb = render_cb;
    gobj->gx_link = lvl + 1;
    gobj->render_priority = priority;
    GObj_GXReorder(gobj, GObj_FindGXLinkSorted(gobj));
}

void gobjSetupGXLinkMaxAfter(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    u8 lvl = HSD_GObjLibInitData.gx_link_max;
    u8 t5 = ref->render_priority;
    gobj->render_cb = render_cb;
    gobj->gx_link = lvl + 1;
    gobj->render_priority = t5;
    GObj_GXReorder(gobj, ref);
}

void gobjSetupGXLinkMaxBefore(HSD_GObj *gobj, GObj_RenderFunc render_cb, HSD_GObj *ref) {
    u8 lvl = HSD_GObjLibInitData.gx_link_max;
    u8 t5 = ref->render_priority;
    gobj->render_cb = render_cb;
    gobj->gx_link = lvl + 1;
    gobj->render_priority = t5;
    GObj_GXReorder(gobj, ref->prev_gx);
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

/* Returns the first node of gobj's drawing list whose priority isn't lower, or NULL. */
static inline HSD_GObj *GObj_FindGXLinkLast(HSD_GObj *gobj) {
    HSD_GObj *n;
    for (n = gobjGXLinkHeads[gobj->gx_link]; n != NULL && n->render_priority < gobj->render_priority; n = n->next_gx) {
    }
    return n;
}

/* The object after which gobj goes in its drawing list, searched from the end. */
static inline HSD_GObj *gobjFindGXLinkFromEnd(HSD_GObj *gobj) {
    HSD_GObj *p;
    for (p = gobjGXLinkTails[gobj->gx_link]; p != NULL && p->render_priority > gobj->render_priority; p = p->prev_gx) {
    }
    return p;
}

void gobjMoveGXLink(HSD_GObj *gobj, u8 gx_link, u8 priority) {
    HSD_GObj *p;
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0x1F7, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    gobjRemoveGXLink(gobj);
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    p = gobjFindGXLinkFromEnd(gobj);
    GObj_GXReorder(gobj, p);
}

void gobjMoveGXLinkFirst(HSD_GObj *gobj, u8 gx_link, u8 priority) {
    HSD_GObj *n;
    if (gx_link > HSD_GObjLibInitData.gx_link_max) {
        __assert("gobjgxlink.c", 0x217, "gx_link <= HSD_GObjLibInitData.gx_link_max");
    }
    gobjRemoveGXLink(gobj);
    gobj->gx_link = gx_link;
    gobj->render_priority = priority;
    n = GObj_FindGXLinkLast(gobj);
    GObj_GXReorder(gobj, (n != NULL ? n->prev_gx : gobjGXLinkTails[gobj->gx_link]));
}

void gobjMoveGXLinkAfter(HSD_GObj *gobj, HSD_GObj *ref) {
    u8 b;
    u8 a;
    u8 pad[16]; /* needs 16 more bytes of frame here; cause unknown */
    a = ref->render_priority;
    b = ref->gx_link;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = b;
    gobj->render_priority = a;
    GObj_GXReorder(gobj, ref);
}

void gobjMoveGXLinkBefore(HSD_GObj *gobj, HSD_GObj *ref) {
    u8 b, a;
    s32 pad[4]; /* needs 16 more bytes of frame here; cause unknown */
    a = ref->render_priority;
    b = ref->gx_link;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = b;
    gobj->render_priority = a;
    GObj_GXReorder(gobj, ref->prev_gx);
}

void gobjMoveGXLinkMax(HSD_GObj *gobj, u8 priority) {
    HSD_GObj *n;
    u8 b = HSD_GObjLibInitData.gx_link_max + 1;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = b;
    gobj->render_priority = priority;
    n = gobjFindGXLinkFromEnd(gobj);
    GObj_GXReorder(gobj, n);
}

void gobjMoveGXLinkMaxFirst(HSD_GObj *gobj, u8 priority) {
    HSD_GObj *n;
    u8 lvl = HSD_GObjLibInitData.gx_link_max + 1;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = lvl;
    gobj->render_priority = priority;
    n = GObj_FindGXLinkLast(gobj);
    GObj_GXReorder(gobj, (n != NULL ? n->prev_gx : gobjGXLinkTails[gobj->gx_link]));
}

void gobjMoveGXLinkMaxAfter(HSD_GObj *gobj, HSD_GObj *ref) {
    s8 b;
    u8 a;
    u8 pad[16]; /* needs 16 more bytes of frame here; cause unknown */
    a = ref->render_priority;
    b = HSD_GObjLibInitData.gx_link_max + 1;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = b;
    gobj->render_priority = a;
    GObj_GXReorder(gobj, ref);
}

void gobjMoveGXLinkMaxBefore(HSD_GObj *gobj, HSD_GObj *ref) {
    s8 b;
    u8 a;
    u8 pad[16]; /* needs 16 more bytes of frame here; cause unknown */
    a = ref->render_priority;
    b = HSD_GObjLibInitData.gx_link_max + 1;
    gobjRemoveGXLink(gobj);
    gobj->gx_link = b;
    gobj->render_priority = a;
    GObj_GXReorder(gobj, ref->prev_gx);
}
