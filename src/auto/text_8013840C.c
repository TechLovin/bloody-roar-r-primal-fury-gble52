// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern f32 lbl_80201A58;
extern f32 lbl_80201A5C;
extern f32 lbl_80201A60;
extern f32 lbl_80201A64;
extern f32 lbl_80201A70;
extern f32 lbl_80201A74;
extern f32 lbl_80201A80;
extern void fn_80137E20(s32);
extern s32 fn_80137F40(void *, f32, f32, f32, f32, f32, f32);
s32 fn_8013840C(u8 *p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    u8 i;
    f32 t;
    if (a < lbl_80201A58 || a > lbl_80201A5C || b < lbl_80201A60 || b > lbl_80201A64
        || c < lbl_80201A58 || c > lbl_80201A5C || f < lbl_80201A58 || f > lbl_80201A5C
        || d < lbl_80201A58 || d > lbl_80201A5C || e < lbl_80201A58 || e > lbl_80201A80) {
        return 0;
    }
    *(f32 *)(p + 0x168) = a;
    *(f32 *)(p + 0x19C) = c;
    *(f32 *)(p + 0x1A8) = f;
    *(f32 *)(p + 0x1A0) = d;
    if (*(f32 *)(p + 0x1A0) < lbl_80201A70) {
        *(f32 *)(p + 0x1A0) = lbl_80201A70;
    }
    t = lbl_80201A74 * *(f32 *)(p + 0x1A0);
    *(f32 *)(p + 0x1A0) = lbl_80201A5C - (lbl_80201A70 + t);
    for (i = 0; i < 9; i++) {
        fn_80137E20(*(s32 *)(p + i * 0x14 + 0xC));
    }
    for (i = 0; i < 9; i++) {
        fn_80137E20(*(s32 *)(p + i * 0x14 + 0xC0));
    }
    if (*(s32 *)(p + 0x1A4) != 0) {
        for (i = 0; i < 3; i++) {
            fn_80137E20(*(s32 *)(p + i * 4 + 0x1AC));
        }
    }
    return fn_80137F40(p, a, b, c, d, e, f);
}
