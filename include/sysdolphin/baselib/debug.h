#ifndef SYSDOLPHIN_BASELIB_DEBUG_H
#define SYSDOLPHIN_BASELIB_DEBUG_H

#include "common.h"

void dbgSaveContext(void);
void __assert(void *a, int b, void *c);
void HSD_Panic(void *a, s32 b, void *c);

#endif
