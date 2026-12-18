// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_80135814(u8 *arg0) {
    u32 flags = *(u32 *)(arg0 + 0x218);
    if (!(flags & 4)) {
        return *(u16 *)(arg0 + 0x284);
    }
    *(u32 *)(arg0 + 0x218) = flags & ~4;
    return fn_801352FC(arg0, arg0 + 0x264, arg0[0x121], arg0[0x122]);
}
