/* 0x80163148-0x80163294. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjobject.h"

extern char lbl_801A7D08[];
extern char lbl_801A7D18[];

HSD_GObj *gobjFindInLink(u16 classifier, u8 p_link) {
    HSD_GObj *gobj = gobjPLinkHeads[p_link];
    while (gobj != NULL) {
        if (gobj->classifier == classifier) {
            break;
        }
        gobj = gobj->next;
    }
    return gobj;
}

HSD_GObj *gobjFind(u16 classifier) {
    s32 i;
    HSD_GObj *gobj;
    for (i = 0; i <= (s32)HSD_GObjLibInitData.p_link_max; i++) {
        gobj = gobjPLinkHeads[(u8)i];
        while (gobj != NULL) {
            if (gobj->classifier == classifier) {
                return gobj;
            }
            gobj = gobj->next;
        }
    }
    return gobj;
}

void gobjSetObj(HSD_GObj *gobj, u8 kind, void *obj) {
    if (gobj->obj_kind != 0xFF) {
        __assert(lbl_801A7D08, 0x2A, lbl_801A7D18);
    }
    gobj->obj_kind = kind;
    gobj->hsd_obj = obj;
}

void gobjFreeObj(HSD_GObj *gobj) {
    u8 kind = gobj->obj_kind;
    if (kind != 0xFF) {
        gobjRemoveFuncs[kind](gobj->hsd_obj);
        gobj->obj_kind = 0xFF;
        gobj->hsd_obj = NULL;
    }
}
