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

static Pool *fxViewControlPool;

void fxViewControlInit(void) {
    HSD_GObj *h;
    FxControlList *list;
    fxViewControlPool = (Pool *) poolCreate(0x20, sizeof(FxControl));
    h = GObj_Create(0xB, 0xA, 0);
    HSD_GObj_SetupProc(h, fxViewControlUpdate, 0);
    list = (FxControlList *) heapAlloc(&mainHeap, sizeof(FxControlList));
    GObj_InitUserData(h, 5, fxViewControlFree, list);
    list->flags = 0x80;
    list->head.item = LIST_END;
    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->cur = 0;
    list->count = 0;
}

void fxViewControlFree(void *data) {
    ListNode *n = ((FxControlList *) data)->head.next;
    ListNode *b;
    ListNode *a;
    FxControl *e;
    while ((e = n->item) != LIST_END) {
        a = e->link.prev;
        b = e->link.next;
        a->next = b;
        b->prev = a;
        if (e->free != NULL) {
            e->free(e->arg);
        }
        n = n->next;
    }
    heapFree(&mainHeap, fxViewControlPool);
    heapFree(&mainHeap, data);
}


static inline void linkItem(FxControlList *list, FxControl *item) {
    list->head.next->prev = &item->link;
    item->link.item = item;
    item->link.prev = &list->head;
    item->link.next = list->head.next;
    list->head.next = &item->link;
    list->count++;
}

/* Takes an object from its pool. */
static inline void *poolGet(Pool *pool) {
    void **obj = pool->free;
    void *data;
    if (obj == NULL) {
        data = NULL;
    } else {
        data = obj + 1;
        pool->free = *obj;
    }
    return data;
}

FxControl *fxViewAddControl(s32 flags, char *name, void *arg, FxControlFunc update, FxControlFunc free) {
    FxControl *item;
    FxControlList *list;
    ListNode *n;
    s32 count;
    HSD_GObj *gobj;
    if ((u32)strlen(name) >= 0x20) {
        return NULL;
    }
    gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return NULL;
    }
    list = HSD_GObjGetUserData(gobj);
    item = poolGet(fxViewControlPool);
    if (item == NULL) {
        return NULL;
    }
    memset(item, 0, sizeof(FxControl));
    item->flags = flags;
    strcpy(item->name, name);
    item->arg = arg;
    item->update = update;
    item->free = free;
    linkItem(list, item);
    count = 0;
    for (n = list->head.next; n->item != LIST_END; n = n->next) {
        if (strcmp(name, ((FxControl *) n->item)->name) == 0) {
            count++;
        }
    }
    if (count > 1) {
        sprintf(item->suffix, "%c%d%c", 0x28, count, 0x29);
    }
    return item;
}

static inline void freeItem(Pool *pool, void **item) {
    *--item = pool->free;
    pool->free = item;
}

static inline s32 removeItem(FxControl *item) {
    ListNode *a;
    ListNode *b;
    FxControlList *list;
    HSD_GObj *gobj = gobjFindInLink(0xB, 0xA);
    if (gobj == NULL) {
        return (s32) gobj;
    }
    list = gobj->user_data;
    a = item->link.prev;
    b = item->link.next;
    a->next = b;
    b->prev = a;
    if (item->free != NULL) {
        item->free(item->arg);
    }
    freeItem(fxViewControlPool, (void **) item);
    list->count--;
    return 1;
}

void fxViewRemoveControl(FxControl *item) {
    removeItem(item);
}

void fxViewControlUpdate(HSD_GObj *gobj) {
    FxControlList *list = HSD_GObjGetUserData(gobj);
    ListNode *n;
    FxControl *it;
    s32 i;
    if (list->count != 0) {
        if (padStates[0].held & 0x400) {
            if (padStates[0].repeat & 8) {
                i = 0;
                for (n = list->head.next; n->item != LIST_END; n = n->next) {
                    if (((FxControl *) n->item)->flags & 1) list->cur = i;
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
        for (n = list->head.next; n->item != LIST_END; n = n->next) {
            if (((FxControl *) n->item)->flags & 2) {
                ((FxControl *) n->item)->flags &= ~2;
                list->cur = i;
            }
            i++;
        }
        n = list->head.next;
        for (i = 0; i < list->cur; i++) n = n->next;
        it = n->item;
        dbgMoveTo(0x14, 0xC);
        dbgPrintf("control: %s%s\n", it->name, it->suffix);
        if (!(padStates[0].held & 0x400)) {
            it->update(it->arg);
        }
    }
}
