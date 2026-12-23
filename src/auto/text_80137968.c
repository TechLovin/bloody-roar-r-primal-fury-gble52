// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void (*lbl_801FFE20)(void);
extern u32 lbl_801FFE24;
extern u32 lbl_801FFE28;
extern s32 lbl_801FFE2C;
extern u32 lbl_801FFE30;
extern u32 lbl_801FFE34;
extern u8 lbl_801FFE44;
void fn_80109F4C(u32 arg0, u32 arg1);
static inline void h_80137968(u32 base, u32 sz) {
    lbl_801FFE44 = (lbl_801FFE44 + 1) % 4;
    fn_80109F4C(base + 0x80000000 + lbl_801FFE44 * sz, sz);
}
void fn_80137968(void) {
    extern void fn_80109F4C(s32, s32);
    lbl_801FFE44 = (lbl_801FFE44 + 1) % 4;
    fn_80109F4C(lbl_801FFE24 + 0x80000000 + lbl_801FFE44 * 0x280, 0x280);
    lbl_801FFE34 = OSGetTick();
    if (lbl_801FFE28 != 0) {
        if (lbl_801FFE30 == 0) {
            lbl_801FFE30 = 1;
            OSEnableInterrupts();
            lbl_801FFE20();
            OSDisableInterrupts();
            lbl_801FFE30 = 0;
        }
        return;
    }
    lbl_801FFE2C = 1;
}
#pragma scheduling reset
