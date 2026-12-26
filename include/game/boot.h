#ifndef GAME_BOOT_H
#define GAME_BOOT_H

#include "common.h"

s32 bootLoadTask(s32 *w, u32 msg);
s32 bootRun(s32 mode);
struct DemoTask;
s32 demoTask(struct DemoTask *p, u32 msg);
s32 titleRun(s32 mode);
s32 gameRun(s32 mode);

#endif
