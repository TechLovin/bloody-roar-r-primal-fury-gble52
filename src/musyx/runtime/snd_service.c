/* musyx/runtime/snd_service.c: 0x801360B0-0x80136234. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

u16 sndRand(void) {
    extern u32 lbl_801FF010;
    lbl_801FF010 *= 0xA8351D63;
    return (u16) ((u32) lbl_801FF010 >> 6U);
}

extern s16 lbl_801A3188[];
s16 sndSin(s32 arg0) {
    s16 *tbl = lbl_801A3188;
    u32 t = arg0 & 0xFFF;
    if (t < 0x400) {
        return tbl[t];
    }
    if (t < 0x800) {
        return tbl[0x3FF - (t & 0x3FF)];
    }
    if (t < 0xC00) {
        return -tbl[t & 0x3FF];
    }
    return -tbl[0x3FF - (t & 0x3FF)];
}

void *sndBSearch(void *key, void *base, s32 n, s32 size, s32 (*cmp)(void *, void *)) {
    s32 mid, hi, lo, r;
    char *p;
    if (n != 0) {
        lo = 1;
        hi = n;
        do {
            mid = (lo + hi) >> 1;
            p = (char *)base + size * (mid - 1);
            r = cmp(key, p);
            if (r == 0) {
                return p;
            }
            if (r < 0) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        } while (lo <= hi);
    }
    return 0;
}

void sndConvertMs(s32 *arg0) {
    *arg0 <<= 8;
}

void sndConvertTicks(u32 *arg0, s32 arg1) {
    u32 synthGetTicksPerSecond(s32);
    *arg0 = (u32) (((u32) (*arg0 << 0x10) / synthGetTicksPerSecond(arg1)) * 0x3E8) >> 5U;
}

u32 sndConvert2Ms(u32 arg0) {
    return arg0 >> 8U;
}
