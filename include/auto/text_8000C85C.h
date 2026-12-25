#ifndef AUTO_TEXT_8000C85C_H
#define AUTO_TEXT_8000C85C_H

#include "common.h"

void aramFileSetArea(s32 arg0, s32 arg1);
void aramFileInit(s32 arg0);
s32 aramFileFreeByFlags(u32 arg0, u32 arg1);
s32 aramFileFree(u32 *arg0);
s32 aramFileLoad(s32 arg0, s32 arg1);
s32 aramFileSetCacheFlags(s32 arg0);
s32 aramFileCache(s32 a, s32 b, s32 c);
s32 aramFileAdd(const char *name, void *buf, s32 size, s32 flags);
void *aramFileNew(s32 arg0, const char *arg1);
char *aramFileFind(s32 name);
s32 aramFileIsFile(char *name);
u32 aramFileGetLength(char *name);
u32 aramFileRead(char *name, s32 dst);
s32 aramFileReadSize(s32 arg, s32 arg1, s32 arg2, s32 arg3);
void aramFileCompact(); /* no parameter list: callers pass different arguments */
void aramFileReport(s32 arg0);

#endif
