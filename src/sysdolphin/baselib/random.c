/* 0x80159278-0x8015933C. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/random.h"

u32 frameRandSeed = 1;
u32 renderRandSeed = 0x8000;
u32 *hsdRandSeedPtr = &frameRandSeed;

s32 HSD_Rand(void) {
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (u32) *hsdRandSeedPtr >> 0x10U;
}

f32 HSD_Randf(void) {
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (f32)((u32)*hsdRandSeedPtr >> 16) / 65536.0f;
}

s32 HSD_Randi(s32 range) {
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (range * (s32)((u32)*hsdRandSeedPtr >> 16)) / 65536;
}
