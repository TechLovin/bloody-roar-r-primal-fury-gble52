// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    u8 pad[0x114];
    u32 flags;
    u8 pad2[0x174 - 0x118];
    u32 a[2];
    s32 b[2];
    u32 c[2];
    u32 d[2];
} T129D94;

extern void fn_801361D4(void *);
void fn_80129D94(u8 *arg0, u32 *arg1, u8 arg2) {
    s32 temp;
    u32 shift = arg1[0] >> 16;
    *(u32 *)(arg0 + arg2 * 4 + 0x18C) = shift;
    fn_801361D4(arg0 + arg2 * 4 + 0x18C);
    *(u32 *)(arg0 + arg2 * 4 + 0x174) = (arg1[0] << 8) & 0xFF0000;
    temp = (s8)arg1[1] << 16;
    *(u32 *)(arg0 + arg2 * 4 + 0x184) = *(u32 *)(arg0 + arg2 * 4 + 0x174) + temp;
    if (*(u32 *)(arg0 + arg2 * 4 + 0x18C) != 0) {
        *(s32 *)(arg0 + arg2 * 4 + 0x17C) = temp / (s32)shift;
    } else {
        *(s32 *)(arg0 + arg2 * 4 + 0x17C) = temp;
    }
    *(u32 *)(arg0 + 0x114) |= 0x2000;
}

