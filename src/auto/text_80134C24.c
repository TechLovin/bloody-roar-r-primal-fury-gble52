// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_8017B0C0[];
extern u8 lbl_8017B148[];
extern u8 lbl_801F0A08[];
extern u8 lbl_801F4D08[];
void *memcpy(void *, const void *, unsigned long);
void fn_801351EC(u8, u8, u8);
void fn_80135274(u8, u8, u8);
void fn_80134C24(u8 a, u8 b, u32 c) {
    u8 *src = c ? lbl_8017B0C0 : lbl_8017B148;
    u8 *dst;
    int i;
    if (b != 0xFF) {
        dst = lbl_801F0A08 + b * 0x860 + a * 0x86;
    } else {
        dst = lbl_801F4D08 + a * 0x86;
    }
    if (c != 0) {
        memcpy(dst, src, 0x86);
    } else {
        for (i = 0; i < 0x86; i++) {
            if (src[i] != 0xFF) {
                dst[i] = src[i];
            }
        }
    }
    fn_801351EC(a, b, 0xFF);
    fn_80135274(a, b, 0);
}
