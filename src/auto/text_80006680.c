/* 0x80006680-0x80006718. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000B108.h"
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
