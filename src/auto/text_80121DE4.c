// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
void fn_80135274(u8, u8, u8);

void fn_80121DE4(u8 *e) {
    u64 f = *(u64 *)(e + 0x114);
    if (!(f & 0x20000)) {
        if (e[0x135] == 1) {
            if (!(f & 0x1000)) {
                *(s32 *)(e + 0x140) = 0;
            } else {
                *(s32 *)(e + 0x140) = *(s32 *)(e + 0x138);
            }
        } else {
            *(s32 *)(e + 0x140) = *(s32 *)(e + 0x138);
        }
        *(s32 *)(e + 0x13C) = e[0x134] << 16;
    }
    if (e[0x121] != 0xFF) {
        fn_80135274(e[0x121], e[0x122], 1);
    }
}
