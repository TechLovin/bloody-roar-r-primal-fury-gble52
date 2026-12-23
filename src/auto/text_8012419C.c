// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 fn_8012CE70();
extern void fn_80134AFC(s32, u8, s32);
extern u8 *lbl_801FFCE8;
typedef struct S8012419C {
    u8 pad0[0xEC];
    u32 unkEC;
    u8 padF0[4];
    u32 unkF4;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
    u8 pad11C[0x122 - 0x11C];
    u8 b122;
    u8 pad123[0x20F - 0x123];
    u8 b20F;
    u8 pad210[0x408 - 0x210];
} S8012419C;
s32 fn_8012419C(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret = 0;
    u32 v = fn_8012CE70();
    while (v + 0x10000 != 0xFFFF) {
        u8 i = v;
        if (v == *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xF4)) {
            u8 *p = lbl_801FFCE8 + i * 0x408;
            if ((*(u64 *)(p + 0x114) & 2LL) != 0) {
                fn_80134AFC(arg1, *(u8 *)(p + 0x20F), arg2);
            } else {
                fn_80134AFC(arg1, *(u8 *)(p + 0x122), arg2);
            }
            ret = 1;
            v = *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xEC);
        } else {
            return ret;
        }
    }
    return ret;
}
