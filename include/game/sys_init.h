#ifndef GAME_SYS_INIT_H
#define GAME_SYS_INIT_H

#include "common.h"
#include "game/heap_task.h"

extern Heap mainHeap;
extern f32 *sinTable;

void sysInitOS(void);
void mainReset(void);
void sysHeapInit(s32 size);

#endif
