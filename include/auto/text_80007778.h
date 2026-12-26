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

/* What precedes a task's own data. taskLists has one without a function at the start of each list. */
typedef struct Task {
    /* 0x00 */ struct Task *next;
    /* 0x04 */ struct Task *prev;
    /* 0x08 */ s32 (*func)(void *data, u32 msg);
    /* 0x0C */ void **pool; /* where taskDelete returns it to, NULL for the heap */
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
int heapAlloc(Heap *heap, s32 size);
void *heapAllocEnd(Heap *heap, s32 size);
void *heapRealloc(Heap *heap, void *ptr, int size);
u32 heapGetLargestFree(Heap *heap);
void heapReport(Heap *heap);
s32 heapCountFree(Heap *heap);
s32 heapCountUsed(Heap *heap);
void heapDrawMap(Heap *heap, s32 x, s32 y);
s32 fn_80007D6C(Heap *heap, void *ptr, s32 arg2);
s32 heapGetBlockSize(Heap *heap, s32 ptr);
s32 *taskCreateFirst(s32 list, void *func, s32 size);
s32 *taskCreate(s32 list, void *func, s32 size);
s32 taskPoolCreate(s32 count, s32 size);
void *taskCreateFromPool(s32 list, void *func, void **pool);
void taskInit(void);
void taskRunAll(void);
void taskRunLists(s32 first, s32 end);
void taskRun(); /* no parameter list: callers pass different arguments */
s32 taskReply(void);
s32 taskSendAll(); /* no parameter list: callers pass different arguments */
s32 taskSendAllMax(u32 msg, s32 maxReplies);
s32 taskSend(s32 data, u32 msg);
s32 taskSendList(s32 list, u32 msg, s32 maxReplies);
void taskDelete(); /* no parameter list: callers pass different arguments */
void *taskFind(void *func);
int taskGetCount(void);
void taskReport(void);

#endif
