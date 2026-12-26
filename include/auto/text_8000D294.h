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
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ FileReq *req; /* the request it works on */
} FileReqWork;

s32 fileUpdate(s32 unused);
s32 fileReqTask(FileReqWork *work, u32 msg);
int fileReqGetCount(void);
s32 fileReqLoadSize(char *path, void *data, s32 offset, s32 size);
void *fileReqLoadAlloc(char *path);
void *fileReqLoadAllocEnd(char *path);
void *fileReqLoadOSAlloc(char *path);
s32 fileReqLoadAram(char *path, s32 cacheFlags);
void fileReqInit(s32 max);
s32 fileReqFree(struct FileReq *req);
void fileReqFreeAll(void);
FileReq *fileReqNew(const char *name);
FileReq *fileReqFind(char *name);

#endif
