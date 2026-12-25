#ifndef AUTO_TEXT_8000D294_H
#define AUTO_TEXT_8000D294_H

#include "common.h"

s32 fileUpdate(); /* no parameter list: callers pass different arguments */
s32 fileReqTask(u32 *arg0, u32 arg1);
int fileReqGetCount(void);
s32 fileReqLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fileReqLoadAram(s32 arg0, s32 arg1);
void fileReqInit(s32 arg0);
void fileReqFreeAll(void);
void *fileReqNew(const char *arg1);
s32 fileReqFind(char *name);

#endif
