// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80137A84(s32 arg0, s32 arg1, s32 *arg2) {
    u32 fn_80137DF8(s32);
    void *memset(void *, int, u32);
    void DCFlushRange(void *, u32);
    void AIRegisterDMACallback(void *, s32);
    void AIInitDMA(u32, s32);
    extern char fn_80137968[];
    extern s32 lbl_801E19D8[];
    extern s32 lbl_801FFE20;
    extern u32 lbl_801FFE24;
    extern s32 lbl_801FFE28;
    extern s32 lbl_801FFE2C;
    extern s32 lbl_801FFE30;
    extern u8 lbl_801FFE44;
    u32 temp_r3;

    temp_r3 = fn_80137DF8(0xA00);
    lbl_801FFE24 = temp_r3;
    if (temp_r3 != 0U) {
        memset((void *)lbl_801FFE24, 0, 0xA00);
        DCFlushRange((void *)lbl_801FFE24, 0xA00);
        lbl_801FFE20 = arg0;
        lbl_801FFE2C = 0;
        lbl_801FFE28 = 1;
        lbl_801FFE44 = 1;
        lbl_801FFE30 = 0;
        AIRegisterDMACallback(fn_80137968, lbl_801FFE28);
        AIInitDMA(lbl_801FFE24 + 0x80000000 + (lbl_801FFE44 * 0x280), 0x280);
        lbl_801E19D8[1] = 0x20;
        *arg2 = 0x7D00;
        return 1;
    }
    return 0;
}
