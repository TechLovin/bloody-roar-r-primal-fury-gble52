// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad[0x1C4]; u8 flag; u8 pad2[3]; f32 a, b, c, d, e, f; } Obj80137EA8;

extern void fn_8013840C(f32, f32, f32, f32, f32, f32);
s32 fn_80137EA8(u8 *p) {
    u8 *q = p;
    q[0x1C4] = 1;
    fn_8013840C(*(f32 *)(q + 0x1C8), *(f32 *)(q + 0x1D0), *(f32 *)(q + 0x1CC), *(f32 *)(q + 0x1D4), *(f32 *)(q + 0x1D8), *(f32 *)(q + 0x1DC));
    q[0x1C4] = 0;
    return 1;
}
