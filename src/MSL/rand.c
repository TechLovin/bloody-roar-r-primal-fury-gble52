/* MSL/rand.c: 0x800EEEB0-0x800EEEDC. Metrowerks C library. */
#include "common.h"

static u32 next = 1;

void srand(s32 seed) {
    next = seed;
}

s32 rand(void) {
    next = next * 1103515245 + 12345;
    return (next >> 16) & 0x7FFF;
}
