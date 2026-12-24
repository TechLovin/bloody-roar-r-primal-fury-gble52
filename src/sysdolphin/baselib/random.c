/* 0x80159278-0x8015933C. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

u32 fn_80159278(void) {
    extern u32 *lbl_801FF340;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (u32) *lbl_801FF340 >> 0x10U;
}

f32 fn_801592A8(void) {
    extern u32 *lbl_801FF340;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (f32)((u32)*lbl_801FF340 >> 16) / 65536.0f;
}

s32 fn_80159300(s32 arg0) {
    extern u32 *lbl_801FF340;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (arg0 * (s32)((u32)*lbl_801FF340 >> 16)) / 65536;
}
