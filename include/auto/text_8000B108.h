#ifndef AUTO_TEXT_8000B108_H
#define AUTO_TEXT_8000B108_H

#include "common.h"
#include "auto/text_80164754.h"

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
