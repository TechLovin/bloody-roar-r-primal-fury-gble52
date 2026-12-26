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

static Task taskLists[30];
static s32 taskReplyCount;

void heapInit(Heap *heap, HeapBlk *blk, s32 size) {
    memset(blk, 0, size);
    heap->list.used = 1;
    heap->list.prev = blk;
    heap->list.next = blk;
    heap->list.size = 0;
    blk->used = 0;
    blk->prev = &heap->list;
    blk->next = &heap->list;
    blk->size = size;
    heap->size = size;
    heap->cur = blk;
}

void heapFree(Heap *heap, void *ptr) {
    HeapBlk *blk = (HeapBlk *) ptr - 2;
    HeapBlk *next = blk->next;
    HeapBlk *prev = blk->prev;
    HeapBlk *after = next->next;
    blk->used = 0;
    heap->cur = blk;
    if (prev->used == 0) {
        heap->cur = prev;
        prev->next = blk->next;
        prev->size += blk->size;
        next->prev = prev;
        blk = prev;
    }
    if (next->used == 0) {
        blk->next = next->next;
        blk->size += next->size;
        after->prev = blk;
    }
}

int heapAlloc(Heap *heap, s32 size) {
    HeapBlk *start = heap->cur;
    HeapBlk *blk = start;
    HeapBlk *rest;
    u32 avail;
    u32 want = (size + 0x1F) & ~0x1F;
    int ret;
    for (;;) {
        if (blk->used == 0) {
            avail = blk->size - 0x20;
            if (avail >= want) {
                avail -= want;
                if (avail >= 0x60) {
                    rest = (HeapBlk *) ((u8 *) blk + want + 0x20);
                    rest->used = 0;
                    rest->prev = blk;
                    rest->next = blk->next;
                    rest->size = avail;
                    blk->next->prev = rest;
                    blk->size = want + 0x20;
                    blk->next = rest;
                }
                blk->used = 1;
                heap->cur = blk->next;
                ret = (int) ((u8 *) blk + 0x20);
                break;
            }
        }
        blk = blk->next;
        if (blk == start) {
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

void *heapRealloc(Heap *heap, void *ptr, int size) {
    void *r;
    u32 aligned = (size + 0x1F) & ~0x1F;
    if (ptr == 0) {
        r = (void *) heapAlloc(heap, aligned);
    } else {
        heapFree(heap, ptr);
        r = (void *) heapAlloc(heap, aligned);
        if (ptr != r) {
            memcpy(r, ptr, aligned);
        }
    }
    return r;
}

/* GUESS: heapReport has this expanded twice, while the file was built without automatic inlining */
static inline u32 heapLargestFree(Heap *heap) {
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

u32 heapGetLargestFree(Heap *heap) {
    return heapLargestFree(heap);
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
    heapLargestFree(heap);
    heapLargestFree(heap);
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

void heapDrawMap(Heap *heap, s32 x0, s32 y) {
    char sp14[0x30];
    u32 unit;
    HeapBlk *n;
    char *base;
    u32 total;
    total = heap->size;
    base = (char *) heap->list.next;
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
    n = &heap->list;
    do {
        if (n->used == 0) {
            u32 w = n->size / unit;
            u32 x;
            GXBegin(0xA8, 0, 2);
            x = x0 + ((u32)((char *)n - base) / unit);
            *(volatile f32 *)0xCC008000 = (f32)x;
            *(volatile f32 *)0xCC008000 = (f32)y;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile f32 *)0xCC008000 = (f32)(w + x);
            *(volatile f32 *)0xCC008000 = (f32)y;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
        }
        n = n->next;
    } while (n != &heap->list);
}

s32 fn_80007D6C(Heap *heap, void *ptr, s32 arg2) {
    if (ptr == NULL) {
        return 0;
    }
    return fn_8000BB90(arg2, (s32) ptr, ((HeapBlk *) ptr - 2)->size - 0x20);
}

s32 heapGetBlockSize(Heap *heap, s32 ptr) {
    if ((u32) ptr == 0U) {
        return 0;
    }
    return ((HeapBlk *) ptr - 2)->size - 0x20;
}

void poolInit(Pool *pool, u32 count, s32 blockSize);
s32 poolCreate(s32 arg0, s32 arg1) {
    Pool *r = (Pool *)heapAlloc(&mainHeap, (((arg1 + 0x1F) & ~0x1F) + 4) * arg0 + 0x10);
    poolInit(r, arg0, arg1);
    return (s32)r;
}

void poolInit(Pool *pool, u32 count, s32 blockSize) {
    char *p;
    s32 size = (blockSize + 0x1F) & ~0x1F;
    s32 stride;
    s32 i;

    pool->size = size;
    pool->count = count;
    p = (char *)(pool + 1);
    pool->first = (void **)p;
    pool->free = pool->first;
    stride = size + 4;
    for (i = 0; i < count - 1; i++) {
        char *next = p + stride;
        *(char **)p = next;
        p = next;
    }
    *(void **)p = NULL;
}

s32 *taskCreateFirst(s32 list, void *func, s32 size) {
    Task *task = (Task *) heapAlloc(&mainHeap, size + sizeof(Task));
    Task *next;
    Task *head;
    if (task == NULL) {
        return NULL;
    }
    head = &taskLists[list];
    next = head->next;
    task->next = next;
    task->prev = head;
    next->prev = task;
    head->next = task;
    task->func = func;
    task->pool = NULL;
    return (s32 *) (task + 1);
}

s32 *taskCreate(s32 list, void *func, s32 size) {
    Task *task = (Task *) heapAlloc(&mainHeap, size + sizeof(Task));
    Task *tail;
    Task *next;
    if (task == NULL) {
        return NULL;
    }
    tail = taskLists[(list + 1) % 30].prev;
    next = tail->next;
    task->next = next;
    task->prev = tail;
    next->prev = task;
    tail->next = task;
    task->func = func;
    task->pool = NULL;
    return (s32 *) (task + 1);
}

s32 taskPoolCreate(s32 count, s32 size) {
    void poolCreate(s32, s32);
    poolCreate(count, size + sizeof(Task));
}

void *taskCreateFromPool(s32 list, void *func, void **pool) {
    Task *task;
    Task *tail;
    Task *next;
    void **head = *pool;
    if (head == NULL) {
        task = NULL;
    } else {
        task = (Task *) (head + 1);
        *pool = *head;
    }
    if (task == NULL) {
        return NULL;
    }
    tail = taskLists[(list + 1) % 30].prev;
    next = tail->next;
    task->next = next;
    task->prev = tail;
    next->prev = task;
    tail->next = task;
    task->func = func;
    task->pool = NULL;
    task->pool = pool;
    return (s32 *) (task + 1);
}

static inline void taskInsert(Task *prev, Task *task, Task *next) {
    task->next = prev->next;
    task->prev = prev;
    next->prev = task;
    prev->next = task;
    task->func = NULL;
    task->pool = NULL;
}

static inline void taskInitRing(Task *task) {
    task->next = task;
    task->prev = task;
    task->func = NULL;
    task->pool = NULL;
}

static inline void taskInitLists(void) {
    int i;
    Task *base = taskLists;
    Task *head;
    taskInitRing(base);
    for (i = 0; i < 29; i++) {
        head = base + i;
        taskInsert(head, base + i + 1, head->next);
    }
}

void taskInit(void) {
    taskReplyCount = 0;
    taskInitLists();
}

void taskRunAll(void) {
    Task *task = taskLists;
    Task *next;
    s32 pad[2];
    for (;;) {
        next = task->next;
        if (task->func != NULL) {
            task->func(task + 1, 0);
        }
        if (next == taskLists) break;
        task = next;
    }
}

void taskRunLists(s32 first, s32 end) {
    Task *task;
    Task *head = &taskLists[first];
    s32 i;
    s32 pad[2];
    for (i = first; i < end; i++) {
        task = head;
        for (;;) {
            task = task->next;
            if (task->func == NULL) break;
            task->func(task + 1, 0);
        }
        head++;
    }
}

void taskRun(void *data) {
    if (((Task *) data)[-1].func != NULL) {
        ((Task *) data)[-1].func(data, 0);
    }
}

s32 taskReply(void) {
    taskReplyCount += 1;
    return taskReplyCount;
}

s32 taskSendAll(u32 msg) {
    s32 r = -1;
    Task *next;
    Task *task = taskLists;
    s32 pad[2];
    taskReplyCount = 0;
    for (;;) {
        void *data;
        next = task->next;
        if (task->func != NULL) {
            data = task + 1;
            r = task->func(data, msg);
        }
        if (next == taskLists) break;
        task = next;
    }
    return r;
}

s32 taskSendAllMax(u32 msg, s32 maxReplies) {
    Task *task;
    Task *next;
    s32 r;
    s32 pad[2];
    r = -1;
    taskReplyCount = 0;
    task = taskLists;
    for (;;) {
        void *data;
        next = task->next;
        if (task->func != NULL) {
            data = task + 1;
            r = task->func(data, msg);
            if (maxReplies != 0 && taskReplyCount >= maxReplies) break;
        }
        if (next == taskLists) break;
        task = next;
    }
    return r;
}

s32 taskSend(s32 data, u32 msg) {
    s32 r = -1;
    if (((Task *) data)[-1].func != NULL) {
        r = ((Task *) data)[-1].func((void *) data, msg);
    }
    return r;
}

s32 taskSendList(s32 list, u32 msg, s32 maxReplies) {
    Task *task;
    s32 r;
    s32 pad[2];
    taskReplyCount = 0;
    task = &taskLists[list];
    r = -1;
    for (;;) {
        void *data;
        task = task->next;
        if (task->func == NULL) break;
        data = task + 1;
        r = task->func(data, msg);
        if (maxReplies != 0 && taskReplyCount >= maxReplies) break;
    }
    return r;
}

void taskDelete(void *data) {
    Task *task = (Task *) data - 1;
    void **pool;
    void **node;
    Task *prev;
    Task *next;
    next = task->next;
    prev = task->prev;
    prev->next = next;
    next->prev = prev;
    pool = ((Task *) data)[-1].pool;
    if (pool != NULL) {
        node = (void **) data - 5; /* a pooled task has the link to the next free one before it */
        *node = *pool;
        *pool = node;
    } else {
        heapFree(&mainHeap, task);
    }
}

void *taskFind(void *func) {
    Task *task = taskLists;
    for (;;) {
        task = task->next;
        if (task == taskLists) break;
        if (task->func == func) return task + 1;
    }
    return NULL;
}

int taskGetCount(void) {
    Task *task = taskLists;
    int n = 0;
    for (;;) {
        task = task->next;
        if (task == taskLists) break;
        if (task->func != NULL) n++;
    }
    return n;
}

void taskReportList(Task *head) {
    Task *task = head;
    int n = 0;
    for (;;) {
        task = task->next;
        if (task->func != NULL) {
            n++;
            continue;
        }
        if (task == head) break;
    }
}

void taskReport(void) {
    taskReportList(taskLists);
}
