// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_8013597C(void *arg0) {
    u32 v = *(u32 *)((u8 *)arg0 + 0x218);
    if (!(v & 0x80)) {
        return *(u16 *)((u8 *)arg0 + 0x338);
    }
    *(u32 *)((u8 *)arg0 + 0x218) = v & ~0x80;
    return fn_801352FC(arg0, (u8 *)arg0 + 0x318, *((u8 *)arg0 + 0x121), *((u8 *)arg0 + 0x122));
}
