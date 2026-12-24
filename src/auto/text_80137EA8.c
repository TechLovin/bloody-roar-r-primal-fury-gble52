// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad[0x1C4]; u8 flag; u8 pad2[3]; f32 a, b, c, d, e, f; } Obj80137EA8;

extern void fn_8013840C(f32, f32, f32, f32, f32, f32);
s32 fn_80137EA8(u8 *p) {
    f32 *q;
    p[0x1C4] = 1;
    q = (f32 *)(p + 0x1C8);
    fn_8013840C(q[0], q[2], q[1], q[3], q[4], q[5]);
    p[0x1C4] = 0;
    return 1;
}
