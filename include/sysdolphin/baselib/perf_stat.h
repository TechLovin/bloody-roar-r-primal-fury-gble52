#ifndef SYSDOLPHIN_BASELIB_PERF_STAT_H
#define SYSDOLPHIN_BASELIB_PERF_STAT_H

#include "common.h"
#include "sysdolphin/baselib/perf_graph.h"

void perfUpdateMax(void);
void perfSetGraph(s32 frames, s32 showText, s32 showPeak);
StatNode *perfGetGraph(void);

#endif
