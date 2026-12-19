// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Obj8012A180 {
    u8 pad0[0x114];
    u64 bits;
    u8 pad1[0x121 - 0x11C];
    u8 b121;
    u8 b122;
    u8 pad2[0x218 - 0x123];
    u32 flags;
} Obj8012A180;

extern void fn_80134504(u8, u8, s32);
extern void fn_80135034(s32, u8, s32, u8, s32, s32);
void fn_8012A180(void *arg0, s32 arg1, u32 *arg2, u64 mask, u32 flags) {
    u8 var_r6;
    s32 hi;
    s32 var_r7;
    u8 temp_r4;
    u64 cur = *(u64 *)((u8 *)arg0 + 0x114);

    if ((cur & mask) == 0) {
        *(u64 *)((u8 *)arg0 + 0x114) = cur | mask;
        var_r6 = 0;
    } else {
        var_r6 = (u8)arg2[1];
    }
    hi = (s32)(arg2[0] & 0xFFFF0000) / 100;
    if (hi < 0) {
        var_r7 = hi - (((s8)(arg2[1] >> 16) << 8) / 100);
    } else {
        var_r7 = hi + (((s8)(arg2[1] >> 16) << 8) / 100);
    }
    temp_r4 = (u8)(arg2[1] >> 8);
    fn_80135034(arg1, (u8)(arg2[0] >> 8), var_r7, var_r6, temp_r4 != 0, -(s32)temp_r4);
    if (flags & 0x80000000) {
        fn_80134504(*((u8 *)arg0 + 0x121), *((u8 *)arg0 + 0x122), flags);
        return;
    }
    *(u32 *)((u8 *)arg0 + 0x218) |= flags;
}