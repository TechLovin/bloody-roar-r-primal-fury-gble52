#ifndef AUTO_TEXT_8000D294_H
#define AUTO_TEXT_8000D294_H

#include "common.h"
#include "auto/text_80007778.h"
#include "dolphin/dvd.h"

/* A file to load, or a question about one. */
typedef struct FileReq {
    /* 0x00 */ u32 flags; /* 1 to data, 2 heapAlloc, 4 heapAllocEnd, 8 osHeapAlloc, 0x20 to the ARAM, 0x40 does it exist,
                             0x80 its size, 0x100 finished, 0x200 disc error */
    /* 0x04 */ ListNode node;
    /* 0x10 */ void *data;
    /* 0x14 */ s32 wait; /* frames until it starts */
    /* 0x18 */ s32 offset;
    /* 0x1C */ u32 size; /* 0: the whole file; with 0x40: 1 if it exists */
    /* 0x20 */ u32 step;
    /* 0x24 */ s32 cacheFlags; /* of the ARAM entry */
    /* 0x28 */ DVDFileInfo file;
    /* 0x64 */ char name[0x40]; /* the last 63 characters of the path */
} FileReq; /* size 0xA4 */

/* The parameters of the task that loads the files. */
typedef struct FileReqWork {
    s32 unk0;
    s32 unk4;
    s32 size;
    s32 unkC;
    FileReq *req; /* the request it works on */
} FileReqWork;

s32 fileUpdate(); /* no parameter list: callers pass different arguments */
s32 fileReqTask(FileReqWork *work, u32 msg);
int fileReqGetCount(void);
s32 fileReqLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fileReqLoadAram(s32 arg0, s32 arg1);
void fileReqInit(s32 arg0);
void fileReqFreeAll(void);
FileReq *fileReqNew(const char *name);
FileReq *fileReqFind(char *name);

#endif
