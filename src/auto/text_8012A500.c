// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 fn_8012A3D0(u8 *, u32, u32);
extern void fn_8012A49C(u8 *, u32, u32, s16);

void fn_8012A500(u8 *arg0, u32 *arg1, u8 op) {
    s32 r;
    s16 a = fn_8012A3D0(arg0, arg1[0] >> 24, arg1[1] & 0xFF);
    s16 b;
    if (op == 4) {
        b = arg1[1] >> 8;
    } else {
        b = fn_8012A3D0(arg0, (arg1[1] >> 8) & 0xFF, (arg1[1] >> 16) & 0xFF);
    }
    switch (op) {
    case 4:
    case 0:
        r = a + b;
        break;
    case 1:
        r = a - b;
        break;
    case 2:
        r = a * b;
        break;
    case 3:
        r = b != 0 ? a / b : 0;
        break;
    }
    if (r < -0x8000) {
        r = -0x8000;
    } else if (r > 0x7FFF) {
        r = 0x7FFF;
    }
    fn_8012A49C(arg0, (arg1[0] >> 8) & 0xFF, (arg1[0] >> 16) & 0xFF, r);
}
static inline s16 clamp16(s32 r) {
    if (r < -0x8000) return -0x8000;
    if (r > 0x7FFF) return 0x7FFF;
    return r;
}
