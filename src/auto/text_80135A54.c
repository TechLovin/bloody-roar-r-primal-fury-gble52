// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct S135 {
    u8 pad0[0x121];
    u8 u121;
    u8 u122;
    u8 pad1[0x218 - 0x123];
    s32 u218;
    u8 pad2[0x384 - 0x21C];
    u8 u384[0x20];
    u16 u3A4;
} S135;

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
