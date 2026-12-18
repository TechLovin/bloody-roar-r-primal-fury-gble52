// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_80135784(u8 *p) {
    u32 f = *(u32 *)(p + 0x218);
    if (!(f & 1)) {
        return *(u16 *)(p + 0x23C);
    }
    *(u32 *)(p + 0x218) = f & ~1;
    return fn_801352FC(p, p + 0x21C, p[0x121], p[0x122]);
}
