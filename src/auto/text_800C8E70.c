/* 0x800C8E70-0x800C9390. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80017E34.h"
#include "auto/text_800C8E70.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/psdisp.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/dvd.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "math.h"
#include "stdio.h"
#include "string.h"

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}


typedef struct C91Item { u32 flags; u8 pad4[0x34]; void *arg; void (*func)(void *); } C91Item;
typedef struct C91Node { C91Item *item; void *unk4; struct C91Node *next; } C91Node;
typedef struct C91List { u8 pad0[0xC]; C91Node *head; s32 count; s32 cur; } C91List;

s32 poolCreate(s32 arg0, s32 arg1);

static s32 **fxViewControlPool;

void fxViewControlInit(void) {
    s32 poolCreate(s32, s32);
    HSD_GObj *h;
    s32 *p;
    fxViewControlPool = (s32 **) poolCreate(0x20, 0x44);
    h = GObj_Create(0xB, 0xA, 0);
    HSD_GObj_SetupProc(h, fxViewControlUpdate, 0);
    p = (s32 *) heapAlloc((Blk **) mainHeap, 0x18);
    GObj_InitUserData(h, 5, fxViewControlFree, p);
    p[0] = 0x80;
    p[1] = 1;
    p[2] = (s32)(p + 1);
    p[3] = (s32)(p + 1);
    p[5] = 0;
    p[4] = 0;
}

void fxViewControlFree(void *data) {
    char *n = *(char **)((char *) data + 0xC);
    char *b;
    char *a;
    char *e;
    while ((e = *(char **)n) != (char *)1) {
        a = *(char **)(e + 8);
        b = *(char **)(e + 0xC);
        *(char **)(a + 8) = b;
        *(char **)(b + 4) = a;
        if (*(void **)(e + 0x40) != NULL) {
            (*(void (**)(s32))(e + 0x40))(*(s32 *)(e + 0x38));
        }
        n = *(char **)(n + 8);
    }
    heapFree((Blk **) mainHeap, (Blk *) ((s32) fxViewControlPool));
    heapFree((Blk **) mainHeap, (Blk *) data);
}


static inline void linkItem(s32 *list, char *item) {
    *(char **)(list[3] + 4) = item + 4;
    *(char **)(item + 4) = item;
    *(s32 **)(item + 8) = list + 1;
    *(s32 *)(item + 0xC) = list[3];
    list[3] = (s32)(item + 4);
    list[4]++;
}

s32 fxViewAddControl(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    char *name = arg1;
    char *item;
    s32 *list;
    C91Node *n;
    s32 count;
    HSD_GObj *gobj;
    s32 *head;
    s32 pad[2];
    if ((u32)strlen(name) >= 0x20) {
        return 0;
    }
    gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return 0;
    }
    list = gobj->user_data;
    head = *fxViewControlPool;
    if (head == NULL) {
        item = NULL;
    } else {
        item = (char *)(head + 1);
        *fxViewControlPool = (s32 *)*head;
    }
    if (item == NULL) {
        return 0;
    }
    memset(item, 0, 0x44);
    *(s32 *)item = arg0;
    strcpy(item + 0x10, name);
    *(void **)(item + 0x38) = arg2;
    *(void **)(item + 0x3C) = arg3;
    *(void **)(item + 0x40) = arg4;
    linkItem(list, item);
    count = 0;
    for (n = (C91Node *)list[3]; (u32)n->item != 1; n = n->next) {
        if (strcmp(name, (char *)n->item + 0x10) == 0) {
            count++;
        }
    }
    if (count > 1) {
        sprintf(item + 0x30, "%c%d%c", 0x28, count, 0x29);
    }
    return (s32)item;
}


static inline s32 removeItem(char *item) {
    char *a;
    char *b;
    s32 *list;
    HSD_GObj *gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return (s32) gobj;
    }
    list = gobj->user_data;
    a = *(char **)(item + 8);
    b = *(char **)(item + 0xC);
    *(char **)(a + 8) = b;
    *(char **)(b + 4) = a;
    if (*(void (**)(s32))(item + 0x40) != NULL) {
        (*(void (**)(s32))(item + 0x40))(*(s32 *)(item + 0x38));
    }
    fl_push(fxViewControlPool, (s32 *)item);
    list[4]--;
    return 1;
}

void fxViewRemoveControl(char *arg0) {
    removeItem(arg0);
}

void fxViewControlUpdate(HSD_GObj *gobj) {
    C91List *list = HSD_GObjGetUserData(gobj);
    C91Node *n;
    C91Item *it;
    s32 i;
    if (list->count != 0) {
        if (padStates[0].held & 0x400) {
            if (padStates[0].repeat & 8) {
                i = 0;
                for (n = list->head; (u32)n->item != 1; n = n->next) {
                    if (n->item->flags & 1) list->cur = i;
                    i++;
                }
            } else {
                if (padStates[0].repeat & 1) list->cur--;
                if (padStates[0].repeat & 2) list->cur++;
                if (list->cur < 0) list->cur = list->count - 1;
                if (list->cur >= list->count) list->cur = 0;
            }
        }
        i = 0;
        for (n = list->head; (u32)n->item != 1; n = n->next) {
            if (n->item->flags & 2) {
                n->item->flags &= ~2;
                list->cur = i;
            }
            i++;
        }
        n = list->head;
        for (i = 0; i < list->cur; i++) n = n->next;
        it = n->item;
        dbgMoveTo(0x14, 0xC);
        dbgPrintf("control: %s%s\n", (char *)it + 0x10, (char *)it + 0x30);
        if (!(padStates[0].held & 0x400)) {
            it->func(it->arg);
        }
    }
}
