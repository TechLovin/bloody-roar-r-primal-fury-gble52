#ifndef SYSDOLPHIN_BASELIB_CLASS_H
#define SYSDOLPHIN_BASELIB_CLASS_H

#include "common.h"

typedef struct F8015 { void (**vt)(void); u32 flags; void *library_name; void *class_name; s16 obj_size; s16 info_size; struct F8015 *parent; struct F8015 *next; struct F8015 *child; int nb_exist; int nb_peak; } F8015;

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
void hsdDumpClassStat(F8015 *n, s32 rec, s32 ind);

#endif
