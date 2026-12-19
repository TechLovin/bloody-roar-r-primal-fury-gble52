// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 fn_8012A3D0(u8 *, u32, u32);
extern void fn_8012A49C(u8 *, u32, u32, s16);

void fn_8012A500(u8 *arg0, u32 *arg1, u8 op) {
    u32 w0 = arg1[0];
    u32 w1 = arg1[1];
    s16 a = fn_8012A3D0(arg0, w0 >> 24, w1 & 0xFF);
    s32 b;
    s32 r;
    if (op == 4) {
        b = (s16)(w1 >> 8);
    } else {
        b = (s16)fn_8012A3D0(arg0, (w1 >> 8) & 0xFF, (w1 >> 16) & 0xFF);
    }
    switch (op) {
    case 4:
    case 0:
        r = a + (s16)b;
        break;
    case 1:
        r = a - (s16)b;
        break;
    case 2:
        r = a * (s16)b;
        break;
    case 3:
        r = (s16)b != 0 ? a / (s16)b : 0;
        break;
    }
    if (r < -0x8000) {
        r = -0x8000;
    } else if (r > 0x7FFF) {
        r = 0x7FFF;
    }
    fn_8012A49C(arg0, (w0 >> 8) & 0xFF, (w0 >> 16) & 0xFF, r);
}
