#ifndef AUTO_TEXT_80007778_H
#define AUTO_TEXT_80007778_H

#include "common.h"

/* A block of a heap. Its data starts 0x20 bytes after its start. */
typedef struct HeapBlk {
    /* 0x00 */ struct HeapBlk *next;
    /* 0x04 */ struct HeapBlk *prev;
    /* 0x08 */ u32 size; /* with the 0x20 bytes */
    /* 0x0C */ s32 used;
} HeapBlk;

typedef struct Heap {
    /* 0x00 */ HeapBlk *cur; /* where heapAlloc starts to look */
    /* 0x04 */ HeapBlk list; /* the ring's start, not a block */
    /* 0x14 */ u32 size;
} Heap; /* size 0x18 */

/* Blocks of one size. A free one starts with a pointer to the next. */
typedef struct Pool {
    /* 0x00 */ void **free;
    /* 0x04 */ void **first;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 size;
} Pool;

/* GUESS: that these two are inlines of this header; six files have the same code. */
/* Takes an object from its pool. */
static inline void *poolGet(Pool *pool) {
    void **obj = pool->free;
    if (obj == NULL) {
        return NULL;
    }
    pool->free = *obj;
    return obj + 1;
}

/* Gives an object back to its pool. */
static inline void poolPut(Pool *pool, void *data) {
    void **obj = (void **) data - 1;
    *obj = pool->free;
    pool->free = obj;
}

/* What precedes a task's own data. taskLists has one without a function at the start of each list. */
typedef struct Task {
    /* 0x00 */ struct Task *next;
    /* 0x04 */ struct Task *prev;
    /* 0x08 */ s32 (*func)(void *data, u32 msg);
    /* 0x0C */ Pool *pool; /* where taskDelete returns it to, NULL for the heap */
} Task;

/* A node of a ring. The start of the ring has LIST_END as its item. */
typedef struct ListNode {
    /* 0x0 */ void *item;
    /* 0x4 */ struct ListNode *prev;
    /* 0x8 */ struct ListNode *next;
} ListNode;
#define LIST_END ((void *) 1)

void heapInit(Heap *heap, HeapBlk *blk, s32 size);
void heapFree(Heap *heap, void *ptr);
void *heapAlloc(Heap *heap, s32 size);
void *heapAllocEnd(Heap *heap, s32 size);
void *heapRealloc(Heap *heap, void *ptr, int size);
u32 heapGetLargestFree(Heap *heap);
void heapReport(Heap *heap);
s32 heapCountFree(Heap *heap);
s32 heapCountUsed(Heap *heap);
void heapDrawMap(Heap *heap, s32 x0, s32 y);
s32 fn_80007D6C(Heap *heap, void *ptr, s32 unused2);
s32 heapGetBlockSize(Heap *heap, void *ptr);
s32 *taskCreateFirst(s32 list, void *func, s32 size);
s32 *taskCreate(s32 list, void *func, s32 size);
Pool *poolCreate(s32 count, s32 blockSize);
Pool *taskPoolCreate(s32 count, s32 size);
void *taskCreateFromPool(s32 list, void *func, Pool *pool);
void taskInit(void);
void taskRunAll(void);
void taskRunLists(s32 first, s32 end);
void taskRun(void *data);
s32 taskReply(void);
s32 taskSendAll(u32 msg);
s32 taskSendAllMax(u32 msg, s32 maxReplies);
s32 taskSend(s32 data, u32 msg);
s32 taskSendList(s32 list, u32 msg, s32 maxReplies);
void taskDelete(void *data);
void *taskFind(void *func);
int taskGetCount(void);
void taskReport(void);

#endif
