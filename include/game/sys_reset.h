#ifndef GAME_SYS_RESET_H
#define GAME_SYS_RESET_H

#include "common.h"
#include "sysdolphin/baselib/perf_graph.h"

extern s32 osHeapBlockCount;

void dbgReportStats(s32 level);
void sysReset(void);
void sysCheckReset(void);
void dbgPanic(void *fmt, ...);
StatNode *dbgInitMemGraph(void);
void dbgPrintMemory(void);
void dbgReportMemory(void);
s32 randGet(void);
void randSeed(s32 seed);

#endif
