/* 0x80096184-0x80096D34. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 lbl_801AD420[624];
extern s32 lbl_801FEB88;
extern u32 *lbl_801FF690;
u32 fn_80096184(void) {
    u32 *dst;
    u32 *nxt;
    u32 *src;
    u32 *mt;
    u32 *p;
    u32 prev, cur, y, t, mag;
    s32 n;

    mt = lbl_801AD420;
    dst = mt;
    nxt = mt + 2;
    src = mt + 397;
    if (lbl_801FEB88 < -1) {
        u32 v = 0x1105;
        lbl_801FEB88 = 0;
        mt[0] = v;
        p = mt + 1;
        n = 624;
        while (--n) {
            v *= 0x10DCD;
            *p++ = v;
        }
    }
    lbl_801FF690 = mt + 1;
    lbl_801FEB88 = 623;
    prev = mt[0];
    cur = mt[1];
    n = 228;
    while (--n) {
        mag = (cur & 1) ? 0x9908B0DF : 0;
        y = (prev & 0x80000000) | (cur & 0x7FFFFFFF);
        *dst++ = *src++ ^ (y >> 1) ^ mag;
        prev = cur;
        cur = *nxt++;
    }
    src = mt;
    n = 397;
    while (--n) {
        mag = (cur & 1) ? 0x9908B0DF : 0;
        y = (prev & 0x80000000) | (cur & 0x7FFFFFFF);
        *dst++ = *src++ ^ (y >> 1) ^ mag;
        prev = cur;
        cur = *nxt++;
    }
    t = mt[0];
    mag = (t & 1) ? 0x9908B0DF : 0;
    y = (prev & 0x80000000) | (t & 0x7FFFFFFF);
    *dst = *src ^ (y >> 1) ^ mag;
    y = t ^ (t >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    return y ^ (y >> 18);
}
