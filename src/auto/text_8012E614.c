// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_801A28FC[];
extern f32 lbl_802019A8;
extern u32 __cvt_fp2unsigned(f32, f32, f32);
s32 fn_8012E614(u8 *p, u32 arg1) {
    f32 f;
    switch (p[0]) {
    case 0:
        p[1] = 4;
        *(u32 *)(p + 4) = arg1;
        if (arg1 == 0) {
            *(u32 *)(p + 4) = 1;
            *(s32 *)(p + 0x10) = 0;
            return 1;
        }
        *(s32 *)(p + 0x10) = -(*(u32 *)(p + 8) / arg1);
        break;
    case 1:
        if (p[0x26] == 0 && p[1] == 1) {
            *(s32 *)(p + 0xC) = (0xC1 - lbl_801A28FC[*(s32 *)(p + 8) >> 0x15]) << 0x10;
        }
        f = lbl_802019A8 * (f32)*(s32 *)(p + 0xC);
        *(u32 *)(p + 4) = __cvt_fp2unsigned(f * (f32)arg1, f, lbl_802019A8) >> 0xC;
        p[1] = 4;
        if (*(u32 *)(p + 4) == 0) {
            *(u32 *)(p + 4) = 1;
            *(u32 *)(p + 8) = 0;
            *(s32 *)(p + 0xC) = 0;
            *(s32 *)(p + 0x10) = 0;
            return 1;
        }
        *(s32 *)(p + 0x10) = -(*(u32 *)(p + 0xC) / *(u32 *)(p + 4));
        break;
    }
    return 0;
}
