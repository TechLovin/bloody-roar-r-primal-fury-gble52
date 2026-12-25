#ifndef _DOLPHIN_OSFASTCAST
#define _DOLPHIN_OSFASTCAST

#include "types.h"

/*
 * Quantisation register setup and conversions by paired-single loads, as in the SDK.
 * The operations have no C equivalent, so they are assembly here as well.
 */
#define OS_FASTCAST_S16 5

static inline void OSInitFastCast(void) {
#ifdef __MWERKS__
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
#endif
}

/* f1 is written by name: the callers keep it free, as they do r3 above */
static inline void OSs16tof32(register s16* in, register volatile f32* out) {
#ifdef __MWERKS__
    asm {
        psq_l f1, 0(in), 1, OS_FASTCAST_S16
        stfs f1, 0(out)
    }
#endif
}

#endif
