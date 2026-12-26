#ifndef AUTO_TEXT_8005AD58_H
#define AUTO_TEXT_8005AD58_H

#include "common.h"

s32 bootLoadTask(s32 *w, u32 arg1);
s32 bootRun(s32 arg0);
struct DemoTask;
s32 demoTask(struct DemoTask *p, u32 arg1);
s32 titleRun(s32 arg0);
s32 gameRun(s32 arg0);

#endif
