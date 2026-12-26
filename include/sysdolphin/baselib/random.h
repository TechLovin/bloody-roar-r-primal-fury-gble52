#ifndef SYSDOLPHIN_BASELIB_RANDOM_H
#define SYSDOLPHIN_BASELIB_RANDOM_H

#include "common.h"

extern u32 frameRandSeed;
extern u32 renderRandSeed;
extern u32 *hsdRandSeedPtr;

s32 HSD_Rand(void);
f32 HSD_Randf(void);
s32 HSD_Randi(s32 range);

#endif
