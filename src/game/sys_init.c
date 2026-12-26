/* 0x80006680-0x80006718. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/sys_init.h"
#include "game/heap_task.h"
#include "game/sys_reset.h"
#include "dolphin/dvd.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "math.h"

Heap mainHeap;
static s32 sysHeapStart;

void sysInitOS(void) {
    OSInit();
    VIInit();
    DVDInit();
}

void mainReset(void) {
    sysReset();
}

void sysHeapInit(s32 size) {
    sysHeapStart = (s32) OSAllocFromArenaLo(size, 4);
    heapInit(&mainHeap, (HeapBlk *) sysHeapStart, size);
    OSGetArenaLo();
    OSGetArenaHi();
}
