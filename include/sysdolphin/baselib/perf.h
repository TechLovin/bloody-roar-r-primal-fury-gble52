#ifndef SYSDOLPHIN_BASELIB_PERF_H
#define SYSDOLPHIN_BASELIB_PERF_H

#include "common.h"

void HSD_PerfInitStat(void);
void HSD_PerfSetStartTime(void);
void HSD_PerfSetCPUTime(void);
void HSD_PerfSetDrawTime(void);
void HSD_PerfSetTotalTime(void);
void HSD_PerfCountEnvelopeBlending(int arg0);

#endif
