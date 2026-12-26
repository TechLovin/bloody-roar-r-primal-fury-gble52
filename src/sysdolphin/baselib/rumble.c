/* 0x80151BBC-0x801522FC. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/rumble.h"
#include "dolphin/pad.h"

HSD_RumbleData padRumbleLists[4];

static HSD_RumbleData padRumbleListDefault = { 0, 0, 0, 0, NULL };

#pragma push
#pragma dont_inline on
void HSD_PadRumbleFree(HSD_RumbleData *q, HSD_PadRumbleListData *n) {
    HSD_PadRumbleInfo *pool = &HSD_PadLibData.rumble_info;
    HSD_PadRumbleListData **pp = &q->listdatap;
    while (*pp != n) {
        pp = &(*pp)->next;
    }
    *pp = n->next;
    q->nb_list--;
    n->next = pool->listdatap;
    pool->listdatap = n;
}
#pragma pop
void HSD_PadRumbleRemove(u8 arg0) {
    HSD_RumbleData *q = &padRumbleLists[arg0];
    HSD_PadRumbleInfo *pool;
    HSD_PadRumbleListData *next;
    HSD_PadRumbleListData *n;
    HSD_PadRumbleListData **pp;
    BOOL en = OSDisableInterrupts();
    n = q->listdatap;
    pool = &HSD_PadLibData.rumble_info;
    while (n != NULL) {
        next = n->next;
        pp = &q->listdatap;
        while (*pp != n) {
            pp = &(*pp)->next;
        }
        *pp = next;
        q->nb_list--;
        n->next = pool->listdatap;
        pool->listdatap = n;
        n = next;
    }
    OSRestoreInterrupts(en);
}
static inline void removeAllNodes(u8 no) {
    HSD_RumbleData *q = &padRumbleLists[no];
    BOOL en = OSDisableInterrupts();
    HSD_PadRumbleListData *n;
    HSD_PadRumbleListData *next;
    for (n = q->listdatap; n != NULL; n = next) {
        next = n->next;
        HSD_PadRumbleFree(q, n);
    }
    OSRestoreInterrupts(en);
}
#pragma push
#pragma dont_inline off
void HSD_PadRumbleRemoveAll(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        removeAllNodes(i);
    }
}
#pragma pop
static inline void insertNode(HSD_RumbleData *q, HSD_PadRumbleListData *n) {
    HSD_PadRumbleListData **pp = &q->listdatap;
    HSD_PadRumbleListData *cur;
    while ((cur = *pp) != NULL && cur->pri <= n->pri) {
        pp = &cur->next;
    }
    n->next = cur;
    *pp = n;
    q->nb_list++;
}
s32 HSD_PadRumbleAdd(u8 arg0, s32 id, s32 frame, u8 pri, void *list) {
    HSD_PadRumbleInfo *pool = &HSD_PadLibData.rumble_info;
    HSD_RumbleData *q = &padRumbleLists[arg0];
    s32 ret = 0;
    HSD_PadRumbleListData *n;
    BOOL en = OSDisableInterrupts();
    n = pool->listdatap;
    if (n != NULL && q->nb_list < pool->max_list) {
        pool->listdatap = n->next;
        n->id = id;
        n->pause = 0;
        n->pri = pri;
        n->status = 0;
        n->loop_count = 0;
        n->wait = 0;
        n->frame = frame;
        n->stack = NULL;
        n->headp = list;
        n->listp = list;
        insertNode(q, n);
        ret = 1;
    }
    OSRestoreInterrupts(en);
    return ret;
}
void rumbleSetMax(u16 arg0) {
    s32 en = OSDisableInterrupts();
    HSD_PadLibData.rumble_info.max_list = arg0;
    OSRestoreInterrupts(en);
}
s32 HSD_PadRumbleInterpret1(HSD_PadRumbleListData *s, u8 *out) {
    if (s->pause == 1) {
        return 0;
    }
    while (s->wait == 0) {
        switch ((*(u8 *) s->listp >> 5) & 7) {
        case 0:
            if (s->frame == -2) {
                return 1;
            }
            s->listp = s->headp;
            break;
        case 1:
            s->status = 2;
            s->wait = *s->listp & 0x1FFF;
            s->listp++;
            break;
        case 2:
            s->status = 1;
            s->wait = *s->listp & 0x1FFF;
            s->listp++;
            break;
        case 3:
            s->status = 0;
            s->wait = *s->listp & 0x1FFF;
            s->listp++;
            break;
        case 4:
            s->loop_count = *s->listp & 0x1FFF;
            s->listp++;
            s->stack = s->listp;
            break;
        case 5:
            if (--s->loop_count != 0) {
                s->listp = s->stack;
            } else {
                s->listp++;
            }
            break;
        }
    }
    *out = s->status;
    s->wait--;
    if (s->frame != -1 && s->frame != -2) {
        if (--s->frame == 0) {
            return 1;
        }
    }
    return 0;
}
void HSD_PadRumbleInterpret(void) {
    HSD_PadRumbleInfo *pool;
    HSD_RumbleData *e;
    HSD_PadRumbleListData *n;
    HSD_PadRumbleListData *next;
    HSD_PadRumbleListData **q;
    s32 i;
    s32 pad[2];
    e = padRumbleLists;
    pool = &HSD_PadLibData.rumble_info;
    for (i = 0; i < 4; i++, e++) {
        e->status = e->direct_status;
        for (n = e->listdatap; n != NULL; n = next) {
            next = n->next;
            if (HSD_PadRumbleInterpret1(n, &e->status) != 0) {
                q = &e->listdatap;
                while (*q != n) {
                    q = &(*q)->next;
                }
                *q = n->next;
                e->nb_list--;
                n->next = pool->listdatap;
                pool->listdatap = n;
            }
        }
        if (e->status != e->last_status) {
            switch (e->status) {
            case 0:
                PADControlMotor(i, 2);
                break;
            case 1:
                PADControlMotor(i, 0);
                break;
            case 2:
                PADControlMotor(i, 1);
                break;
            }
            e->last_status = e->status;
        }
    }
}
void HSD_PadRumbleInit(u16 arg0, HSD_PadRumbleListData *arg1) {
    HSD_PadRumbleInfo *pool = &HSD_PadLibData.rumble_info;
    int i;
    pool->max_list = arg0;
    pool->listdatap = arg1;
    if (arg0 != 0) {
        for (i = 0; i < arg0 - 1; i++) {
            pool->listdatap[i].next = &pool->listdatap[i + 1];
        }
        pool->listdatap[i].next = NULL;
    }
    for (i = 0; i < 4; i++) {
        padRumbleLists[i] = padRumbleListDefault;
    }
}
