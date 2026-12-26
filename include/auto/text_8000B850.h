#ifndef AUTO_TEXT_8000B850_H
#define AUTO_TEXT_8000B850_H

#include "common.h"

void fileInit(s32 unused0);
s32 fileGetMode(void);
s32 F_Load(s32 arg0, s32 arg1);
s32 F_LoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 dvdFileLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8000BB90(s32 unused0, s32 unused1, s32 unused2);
s32 fileLoadAlloc(); /* no parameter list: callers pass different arguments */
s32 fileLoadAllocEnd(); /* no parameter list: callers pass different arguments */
s32 fileLoadAudioAlloc(s32 arg0);
s32 F_IsFile(s32 arg0);
s32 dvdFileIsFile(s32 arg0);
s32 F_GetLength(s32 arg0);
u32 dvdFileGetLength(s32 arg0);
s32 osHeapGetCount(void);
s32 osHeapAlloc(s32 arg0);
void osHeapRelease(void *arg0);

#endif
