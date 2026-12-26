/* 0x80007778-0x800086DC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000E92C.h"
#include "auto/text_80164754.h"
#include "auto/text_80164C90.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/perf.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/gx.h"
#include "string.h"

typedef struct Fn7BB0Node { struct Fn7BB0Node *next; s32 unk4; u32 size; s32 used; } Fn7BB0Node;
typedef struct Pool { void **head; void **first; s32 count; s32 size; } Pool;
typedef struct Node { struct Node *next; int unk4; u32 func; } Node;
typedef struct DbgMenu8000709C {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*func)(void *, s32);
    u8 padC[4];
    void *f10;
} DbgMenu8000709C;

static AllocNode taskLists[30];
static s32 taskReplyCount;

void heapInit(Hdr *arg0, Blk *arg1, s32 arg2) {
    memset(arg1, 0, arg2);
    arg0->e = 1;
    arg0->c = arg1;
    arg0->b = arg1;
    arg0->d = 0;
    arg1->c = 0;
    arg1->b = (Blk *)&arg0->b;
    arg1->a = (Blk *)&arg0->b;
    arg1->size = arg2;
    arg0->f = arg2;
    arg0->a = arg1;
}

void heapFree(arg0, arg1)
Blk **arg0;
Blk *arg1;
{
    Blk *blk = arg1 - 2;
    Blk *p = blk->a;
    Blk *next = blk->b;
    Blk *pa = p->a;
    blk->c = 0;
    *arg0 = blk;
    if (next->c == 0) {
        *arg0 = next;
        next->a = blk->a;
        next->size += blk->size;
        p->b = next;
        blk = next;
    }
    if (p->c == 0) {
        blk->a = p->a;
        blk->size += p->size;
        pa->b = blk;
    }
}

int heapAlloc(arg0, arg1)
Blk **arg0;
s32 arg1;
{
    Blk *start = *arg0;
    Blk *b = start;
    Blk *n;
    u32 avail;
    u32 want = (arg1 + 0x1F) & ~0x1F;
    int ret;
    for (;;) {
        if (b->c == 0) {
            avail = b->size - 0x20;
            if (avail >= want) {
                avail -= want;
                if (avail >= 0x60) {
                    n = (Blk *)((u8 *)b + want + 0x20);
                    n->c = 0;
                    n->b = b;
                    n->a = b->a;
                    n->size = avail;
                    b->a->b = n;
                    b->size = want + 0x20;
                    b->a = n;
                }
                b->c = 1;
                *arg0 = b->a;
                ret = (int)((u8 *)b + 0x20);
                break;
            }
        }
        b = b->a;
        if (b == start) {
            ret = 0;
            break;
        }
    }
    return ret;
}

void *heapAllocEnd(Heap *heap, s32 size) {
    HeapBlk *nb;
    HeapBlk *cur;
    u32 bestSize;
    HeapBlk *best;
    u32 asz;

    asz = (size + 0x1F) & ~0x1F;
    cur = &heap->list;
    bestSize = 0;
    best = NULL;
    do {
        if (cur->used == 0 && bestSize < cur->size) {
            bestSize = cur->size;
            best = cur;
        }
        cur = cur->next;
    } while (cur != &heap->list);
    if (best == NULL || bestSize < asz + 0x40) {
        return NULL;
    }
    nb = (HeapBlk *)((char *)best + bestSize - asz - 0x20);
    nb->used = 1;
    nb->prev = best;
    nb->next = best->next;
    nb->size = asz + 0x20;
    best->next->prev = nb;
    best->size = bestSize - asz - 0x20;
    best->next = nb;
    return (char *)nb + 0x20;
}

void *heapRealloc(void *arg0, void *arg1, int arg2) {
    void *r;
    u32 sz = (arg2 + 0x1F) & ~0x1F;
    if (arg1 == 0) {
        r = (void *) heapAlloc(arg0, sz);
    } else {
        heapFree(arg0, arg1);
        r = (void *) heapAlloc(arg0, sz);
        if (arg1 != r) {
            memcpy(r, arg1, sz);
        }
    }
    return r;
}

u32 heapGetLargestFree(Heap *heap) {
    HeapBlk *blk = &heap->list;
    u32 best = 0;
    do {
        if (blk->used == 0) {
            u32 size = blk->size - 0x40;
            if (best < size) {
                best = size;
            }
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return best;
}

void heapReport(Heap *heap) {
    s32 freeCount = 0;
    s32 usedCount = 0;
    HeapBlk *blk = &heap->list;
    HeapBlk *next;
    do {
        next = blk->next;
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            break;
        }
        blk = next;
    } while (blk != &heap->list);
    heapGetLargestFree(heap);
    heapGetLargestFree(heap);
}

s32 heapCountFree(Heap *heap) {
    s32 freeCount = 0;
    s32 usedCount = 0;
    HeapBlk *blk = &heap->list;
    do {
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            *(s32 *)1 = 0;
            break;
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return freeCount;
}

s32 heapCountUsed(Heap *heap) {
    s32 usedCount = 0;
    s32 freeCount = 0;
    HeapBlk *blk = &heap->list;
    do {
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            *(s32 *)1 = 0;
            break;
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return usedCount;
}

void heapDrawMap(char *arg0, s32 arg1, s32 arg2) {
    char sp14[0x30];
    u32 unit;
    Fn7BB0Node *n;
    char *base;
    u32 total;
    total = *(u32 *)(arg0 + 0x14);
    base = *(char **)(arg0 + 4);
    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp14);
    GXLoadPosMtxImm((f32 (*)[4]) sp14, 0);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    HSD_StateSetLineWidth(0x10, 5);
    HSD_StateSetPointSize(0x20, 5);
    unit = total / 600;
    n = (Fn7BB0Node *)(arg0 + 4);
    do {
        if (n->used == 0) {
            u32 w = n->size / unit;
            u32 x;
            GXBegin(0xA8, 0, 2);
            x = arg1 + ((u32)((char *)n - base) / unit);
            *(volatile f32 *)0xCC008000 = (f32)x;
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile f32 *)0xCC008000 = (f32)(w + x);
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
        }
        n = n->next;
    } while (n != (Fn7BB0Node *)(arg0 + 4));
}

s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2) {

    if (arg1 == NULL) {
        return 0;
    }
    return fn_8000BB90(arg2, (s32) arg1, M2C_FIELD(arg1, s32 *, -0x18) - 0x20);
}

s32 heapGetBlockSize(void *arg0, s32 arg1) {
    if ((u32)arg1 == 0U) {
        return 0;
    }
    return *(s32 *)(arg1 - 0x18) - 0x20;
}

void poolInit(Pool *arg0, u32 arg1, s32 arg2);
s32 poolCreate(s32 arg0, s32 arg1) {
    Pool *r = (Pool *)heapAlloc((Blk **) mainHeap, (((arg1 + 0x1F) & ~0x1F) + 4) * arg0 + 0x10);
    poolInit(r, arg0, arg1);
    return (s32)r;
}

void poolInit(Pool *arg0, u32 arg1, s32 arg2) {
    char *p;
    s32 size = (arg2 + 0x1F) & ~0x1F;
    s32 stride;
    s32 i;

    arg0->size = size;
    arg0->count = arg1;
    p = (char *)(arg0 + 1);
    arg0->first = (void **)p;
    arg0->head = arg0->first;
    stride = size + 4;
    for (i = 0; i < arg1 - 1; i++) {
        char *next = p + stride;
        *(char **)p = next;
        p = next;
    }
    *(void **)p = NULL;
}

s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)heapAlloc((Blk **) mainHeap, arg2 + 0x10);
    AllocNode *next;
    AllocNode *head;
    if (n == NULL) {
        return NULL;
    }
    head = (AllocNode *)&taskLists + arg0;
    next = head->next;
    n->next = next;
    n->prev = head;
    next->prev = n;
    head->next = n;
    n->func = (s32)arg1;
    n->param = 0;
    return (s32 *)(n + 1);
}

s32 *taskCreate(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)heapAlloc((Blk **) mainHeap, arg2 + 0x10);
    AllocNode *tail;
    AllocNode *next;
    AllocNode *base;
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&taskLists;
    tail = base[(arg0 + 1) % 30].prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->func = (s32)arg1;
    n->param = 0;
    return (s32 *)(n + 1);
}

s32 taskPoolCreate(s32 arg0, s32 arg1) {
    void poolCreate(s32, s32);
    poolCreate(arg0, arg1 + 0x10);
}

s32 *taskCreateFromPool(s32 arg0, s32 arg1, AllocNode **arg2) {
    AllocNode *n;
    AllocNode *tail;
    AllocNode *next;
    AllocNode *head = *arg2;
    AllocNode *base;
    if (head == NULL) {
        n = NULL;
    } else {
        n = (AllocNode *)((char *)head + 4);
        *arg2 = *(AllocNode **)head;
    }
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&taskLists;
    tail = (base + (arg0 + 1) % 30)->prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->func = arg1;
    n->param = 0;
    n->param = (s32)arg2;
    return (s32 *)(n + 1);
}

static inline void LinkNode(AllocNode *prev, AllocNode *n, AllocNode *next) {
    n->next = prev->next;
    n->prev = prev;
    next->prev = n;
    prev->next = n;
    n->func = 0;
    n->param = 0;
}

static inline void InitNode(AllocNode *n) {
    n->next = n;
    n->prev = n;
    n->func = 0;
    n->param = 0;
}

static inline void InitNodeLists(void) {
    int i;
    AllocNode *base = taskLists;
    AllocNode *head;
    InitNode(base);
    for (i = 0; i < 29; i++) {
        head = base + i;
        LinkNode(head, base + i + 1, head->next);
    }
}

void taskInit(void) {
    taskReplyCount = 0;
    InitNodeLists();
}

void taskRunAll(void) {
    Node *p = (Node *)&taskLists;
    Node *next;
    s32 pad[2];
    for (;;) {
        next = p->next;
        if (((DbgMenu8000709C *)p)->func != NULL) {
            ((DbgMenu8000709C *)p)->func((char *)p + 0x10, 0);
        }
        if (next == (Node *)&taskLists) break;
        p = next;
    }
}

void taskRunLists(s32 a, s32 b) {
    Node *q;
    Node *p = (Node *)((char *)&taskLists + a * 16);
    s32 i;
    s32 pad[2];
    for (i = a; i < b; i++) {
        q = p;
        for (;;) {
            q = q->next;
            if (((DbgMenu8000709C *)q)->func == NULL) break;
            ((DbgMenu8000709C *)q)->func((char *)q + 0x10, 0);
        }
        p = (Node *)((char *)p + 0x10);
    }
}

void taskRun(void *arg0) {
    if (*(void (**)(void *, s32))((char *)arg0 - 8) != NULL) {
        (*(void (**)(void *, s32))((char *)arg0 - 8))(arg0, 0);
    }
}

s32 taskReply(void) {
    taskReplyCount += 1;
    return taskReplyCount;
}

s32 taskSendAll(s32 arg0) {
    s32 r = -1;
    Node *next;
    Node *p = (Node *)&taskLists;
    s32 pad[2];
    taskReplyCount = 0;
    for (;;) {
        void *o;
        next = p->next;
        if (((DbgMenu8000709C *)p)->func != NULL) {
            o = (char *)p + 0x10;
            r = ((s32 (*)(void *, s32))((DbgMenu8000709C *)p)->func)(o, arg0);
        }
        if (next == (Node *)&taskLists) break;
        p = next;
    }
    return r;
}

s32 taskSendAllMax(s32 arg0, s32 arg1) {
    Node *p;
    Node *next;
    s32 r;
    s32 pad[2];
    r = -1;
    taskReplyCount = 0;
    p = (Node *)&taskLists;
    for (;;) {
        void *o;
        next = p->next;
        if (((DbgMenu8000709C *)p)->func != NULL) {
            o = (char *)p + 0x10;
            r = ((s32 (*)(void *, s32))((DbgMenu8000709C *)p)->func)(o, arg0);
            if (arg1 != 0 && taskReplyCount >= arg1) break;
        }
        if (next == (Node *)&taskLists) break;
        p = next;
    }
    return r;
}

s32 taskSend(s32 arg0, s32 unused1) {
    s32 r = -1;
    if (((s32 (**)(void *))arg0)[-2] != NULL) {
        r = ((s32 (**)(void *))arg0)[-2]((void *) arg0);
    }
    return r;
}

s32 taskSendList(s32 arg0, s32 arg1, s32 arg2) {
    Node *p;
    s32 r;
    s32 pad[2];
    taskReplyCount = 0;
    p = (Node *)((char *)&taskLists + arg0 * 16);
    r = -1;
    for (;;) {
        void *o;
        p = p->next;
        if (((DbgMenu8000709C *)p)->func == NULL) break;
        o = (char *)p + 0x10;
        r = ((s32 (*)(void *, s32))((DbgMenu8000709C *)p)->func)(o, arg1);
        if (arg2 != 0 && taskReplyCount >= arg2) break;
    }
    return r;
}

void taskDelete(arg0)
void *arg0;
{
    char *p = (char *)arg0 - 0x10;
    void **owner;
    void **node;
    void **prev;
    void **next;
    next = *(void ***)p;
    prev = *(void ***)(p + 4);
    *prev = next;
    next[1] = prev;
    owner = ((void ***)arg0)[-1];
    if (owner != 0) {
        node = (void **)arg0 - 5;
        *node = *owner;
        *owner = node;
    } else {
        heapFree((Blk **) mainHeap, (Blk *) p);
    }
}

void *taskFind(u32 arg0) {
    Node *p = (Node *)&taskLists;
    for (;;) {
        p = p->next;
        if (p == (Node *)&taskLists) break;
        if (p->func == arg0) return (char *)p + 0x10;
    }
    return NULL;
}

int taskGetCount(void) {
    Node *p = (Node *)&taskLists;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p == (Node *)&taskLists) break;
        if (p->func != 0) n++;
    }
    return n;
}

void taskReportList(Node *head) {
    Node *p = head;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p->func != 0) {
            n++;
            continue;
        }
        if (p == head) break;
    }
}

#pragma push
#pragma dont_inline on
void taskReport(void) {
    taskReportList((Node *)&taskLists);
}
#pragma pop
