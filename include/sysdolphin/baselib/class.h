#ifndef SYSDOLPHIN_BASELIB_CLASS_H
#define SYSDOLPHIN_BASELIB_CLASS_H

#include "common.h"

void hsdInitClassInfo(void *arg0, void *arg1, void *a, void *b, int w, int h);
char *GetMemoryEntry(s32 arg0);
void *hsdAllocMemPiece(int arg0);
void hsdFreeMemPiece(void *arg0, int arg1);
s32 _hsdClassInit(void);
void _hsdClassRelease(void);
void _hsdClassDestroy(void **arg0);
void _hsdClassInfoInit(void);
int hsdNew(); /* no parameter list: callers pass different arguments */
u32 hsdSearchClassInfo(s32 arg0);

#endif
