// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_8013597C(u8 *p) {
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x80)) {
        return *(u16 *)(p + 0x338);
    }
    *(u32 *)(p + 0x218) = flags & ~0x80;
    return fn_801352FC(p, p + 0x318, p[0x121], p[0x122]);
}
