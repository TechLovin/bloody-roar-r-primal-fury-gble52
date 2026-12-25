#ifndef DOLPHIN_MCC_FIO_H
#define DOLPHIN_MCC_FIO_H

#include <dolphin/types.h>

s32 FIOInit(s32 arg0, s32 arg1, s32 arg2);
void FIOExit(void);
s32 FIOQuery(void);
s32 FIOFopen(char *arg0, u32 arg1);
s32 FIOFclose(s32 arg0);
s32 FIOFread(s32 arg0, void *arg1, u32 arg2);
s32 FIOFwrite(s32 arg0, u32 arg1, u32 arg2);
s32 FIOFstat(s32 arg0, void *arg1);
s32 FIOFindFirst(char *arg0, void *arg1);
s32 FIOFindNext(void *arg0);
s32 FIOGetAsyncBufferSize(void);
s32 FIOFwriteAsync(s32 arg0, u32 arg1, u32 arg2);
s32 FIOCheckAsyncDone(s32 *arg0);

#endif
