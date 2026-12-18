// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_80135AE4(u8 *p) {
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x1000)) {
        return *(u16 *)(p + 0x3EC);
    }
    *(u32 *)(p + 0x218) = flags & ~0x1000;
    return fn_801352FC(p, p + 0x3CC, p[0x121], p[0x122]);
}
