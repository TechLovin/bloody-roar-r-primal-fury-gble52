// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u16 fn_801352FC(void *, u8, u8);
u16 fn_80135A54(void *arg0) {
    s32 temp_r4;

    temp_r4 = *(s32 *)((u8 *)arg0 + 0x218);
    if (!(temp_r4 & 0x400)) {
        return *(u16 *)((u8 *)arg0 + 0x3A4);
    }
    *(s32 *)((u8 *)arg0 + 0x218) = temp_r4 & 0xFFFFFBFF;
    return fn_801352FC((u8 *)arg0 + 0x384, *(u8 *)((u8 *)arg0 + 0x121), *(u8 *)((u8 *)arg0 + 0x122));
}
