#ifndef SYSDOLPHIN_BASELIB_DEBUG_H
#define SYSDOLPHIN_BASELIB_DEBUG_H

#include "common.h"

void dbgSaveContext(void);
void __assert(void *a, int b, void *c);
void HSD_Panic(void *a, s32 b, void *c);

/* The library's assert. It is an expression: written as an if, functions with it
   are inlined less deeply and their frames are smaller. The original took the
   file name from __FILE__, which holds a path here. */
#define HSD_ASSERT(file, line, cond) ((cond) ? (void) 0 : __assert(file, line, #cond))

#endif
