// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void *fn_8013613C(void *key, void *base, s32 n, s32 size, s32 (*cmp)(void *, void *)) {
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
