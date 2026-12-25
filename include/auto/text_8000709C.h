#ifndef AUTO_TEXT_8000709C_H
#define AUTO_TEXT_8000709C_H

#include "common.h"

typedef struct HeapBlk { struct HeapBlk *next; struct HeapBlk *prev; u32 size; s32 used; } HeapBlk;
typedef struct Heap { HeapBlk *cur; HeapBlk list; } Heap;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 func; s32 param; } AllocNode;
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
typedef struct Hdr { Blk *a; Blk *b; Blk *c; s32 d; s32 e; s32 f; } Hdr;

void frameLoopBegin(void);
void frameLoopEnd(void);
s32 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameDraw(void);
void frameInit(); /* no parameter list: callers pass different arguments */
void frameExit(void);
void fn_80007624(void);
void frameDrawScene(s32 arg0);
void frameDrawDebug(s32 arg0);
void heapInit(Hdr *arg0, Blk *arg1, s32 arg2);
void heapFree(Blk **arg0, Blk *arg1);
int heapAlloc(Blk **arg0, s32 arg1);
void *heapAllocEnd(Heap *heap, s32 size);
void *heapRealloc(void *arg0, void *arg1, int arg2);
u32 heapGetLargestFree(Heap *heap);
void heapReport(Heap *heap);
s32 heapCountFree(Heap *heap);
s32 heapCountUsed(Heap *heap);
void heapDrawMap(char *arg0, s32 arg1, s32 arg2);
s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2);
s32 heapGetBlockSize(void *arg0, s32 arg1);
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
s32 taskPoolCreate(s32 arg0, s32 arg1);
s32 *taskCreateFromPool(s32 arg0, s32 arg1, AllocNode **arg2);
void taskInit(void);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
void taskRun(); /* no parameter list: callers pass different arguments */
s32 taskReply(void);
s32 taskSendAll(); /* no parameter list: callers pass different arguments */
s32 taskSendAllMax(s32 arg0, s32 arg1);
s32 taskSend(s32 arg0, s32 unused1);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void taskDelete(); /* no parameter list: callers pass different arguments */
void *taskFind(u32 arg0);
int taskGetCount(void);
void taskReport(void);

#endif
