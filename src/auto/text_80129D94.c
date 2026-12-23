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
#pragma scheduling off
void fn_80129D94(T129D94 *arg0, u32 *arg1, u8 arg2) {
    s32 temp;
    u32 shift = arg1[0] >> 16;
    arg0->d[arg2] = shift;
    fn_801361D4(&arg0->d[arg2]);
    temp = (s8)arg1[1] << 16;
    arg0->a[arg2] = (arg1[0] << 8) & 0xFF0000;
    arg0->c[arg2] = arg0->a[arg2] + temp;
    if (arg0->d[arg2] != 0) {
        arg0->b[arg2] = temp / (s32)shift;
    } else {
        arg0->b[arg2] = temp;
    }
    arg0->flags |= 0x2000;
}
#pragma scheduling reset
