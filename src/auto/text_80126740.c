/* Functions from 0x80126740 to 0x80126784, found by decomp-toolkit. */
#include "common.h"

u32 fn_80126740(u32 arg0, u32 arg1) {
    if (arg1 & 1) {
        return (((((arg0 + 0xD) / 7) * 4) & ~7) + 0x1F) & ~0x1F;
    }
    return ((arg0 * 2) + 0x1F) & ~0x1F;
}
