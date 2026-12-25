/* 0x80159278-0x8015933C. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/random.h"

s32 HSD_Rand(void) {
    extern u32 *hsdRandSeedPtr;
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (u32) *hsdRandSeedPtr >> 0x10U;
}

f32 HSD_Randf(void) {
    extern u32 *hsdRandSeedPtr;
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (f32)((u32)*hsdRandSeedPtr >> 16) / 65536.0f;
}

s32 HSD_Randi(s32 arg0) {
    extern u32 *hsdRandSeedPtr;
    *hsdRandSeedPtr = (*hsdRandSeedPtr * 0x343FD) + 0x269EC3;
    return (arg0 * (s32)((u32)*hsdRandSeedPtr >> 16)) / 65536;
}
