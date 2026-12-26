#ifndef AUTO_TEXT_8000B850_H
#define AUTO_TEXT_8000B850_H

#include "common.h"

void fileInit(s32 mode);
void F_SetMode(s32 mode);
s32 fileGetMode(void);
s32 F_Load(s32 name, s32 dst);
s32 dvdFileLoad(s32 path, s32 addr);
s32 F_LoadSize(s32 name, s32 addr, s32 offset, s32 size);
s32 dvdFileLoadSize(s32 path, s32 addr, s32 offset, s32 size);
s32 fn_8000BB90(s32 unused0, s32 unused1, s32 unused2);
s32 fileLoadAlloc(s32 name);
s32 fileLoadAllocEnd(s32 path);
s32 fileLoadAudioAlloc(s32 name);
s32 F_IsFile(s32 name);
s32 dvdFileIsFile(s32 name);
s32 F_GetLength(s32 name);
u32 dvdFileGetLength(s32 name);
s32 osHeapGetCount(void);
s32 osHeapAlloc(s32 size);
void osHeapRelease(void *ptr);

#endif
