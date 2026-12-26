#ifndef AUTO_TEXT_8000B850_H
#define AUTO_TEXT_8000B850_H

#include "common.h"

void fileInit(s32 mode);
void F_SetMode(s32 mode);
s32 fileGetMode(void);
s32 F_Load(char *name, void *dst);
s32 dvdFileLoad(char *path, void *dst);
s32 F_LoadSize(char *name, void *dst, s32 offset, s32 size);
s32 dvdFileLoadSize(char *path, void *dst, s32 offset, s32 size);
s32 fn_8000BB90(s32 unused0, s32 unused1, s32 unused2);
void *fileLoadAlloc(char *path);
void *fileLoadAllocEnd(char *path);
void *fileLoadOSAlloc(char *path);
void *fileLoadAudioAlloc(char *path);
s32 F_IsFile(char *name);
s32 dvdFileIsFile(char *name);
s32 F_GetLength(char *name);
u32 dvdFileGetLength(char *name);
s32 osHeapGetCount(void);
void *osHeapAlloc(s32 size);
void osHeapRelease(void *ptr);

#endif
