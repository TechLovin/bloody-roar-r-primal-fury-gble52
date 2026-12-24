// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern f32 lbl_801A2378[];
extern f32 lbl_801A2578[];
typedef struct { u32 cnt; char pad[0x400]; } H8012E234;
extern H8012E234 lbl_801E19D8;
extern f32 lbl_80201988;
void __cvt_fp2unsigned(u32, f32, f32);
void fn_8012E234(u8 arg0, u32 arg1) {
    u8 hi;
    f32 f;
    f32 t;
    if (arg1 == 0xFFFFFFFF) {
        arg1 = 0x40005622;
    }
    hi = arg1 >> 24;
    if (arg0 != hi) {
        f32 s;
        if (hi < arg0) {
            s = lbl_801A2378[arg0 - hi];
        } else {
            s = lbl_801A2578[hi - arg0];
        }
        f = (f32)(arg1 & 0xFFFFFF) * s;
    } else {
        f = (f32)(arg1 & 0xFFFFFF);
    }
    t = lbl_80201988 * f;
    __cvt_fp2unsigned(lbl_801E19D8.cnt, t / (f32)lbl_801E19D8.cnt, t);
}
