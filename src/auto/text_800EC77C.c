/* Functions from 0x800EC77C to 0x800F067C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u32 pad : 16;
    u32 a : 7;
    u32 mode : 3;
    u32 b : 2;
    u32 mode2 : 2;
    u32 c : 2;
} FileFlags;

void __prep_buffer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - (M2C_FIELD(arg0, s32 *, 0x14) & M2C_FIELD(arg0, s32 *, 0x28)));
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
}

void __kill_critical_regions(void) {

}

void __stdio_atexit(void) {

}

void fn_800EEEB0(s32 arg0) {
    extern s32 lbl_801FEF08;
    lbl_801FEF08 = arg0;
}

s32 fn_800EEEB8(void) {
    extern u32 lbl_801FEF08;
    lbl_801FEF08 = (lbl_801FEF08 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FEF08 >> 0x10U) & 0x7FFF;
}

s32 fn_800EF1BC(void) {
    return 0;
}

void fn_800EFBDC(void) {
    M2C_UNK fn_800EFD44();
    fn_800EFD44();
}

void fn_800EFEBC(void) {
    M2C_UNK fn_800EF3C4();
    fn_800EF3C4();
}

void fn_800F0114(void) {
    M2C_UNK fn_800EFEE4();
    fn_800EFEE4();
}

void fn_800F0304(void) {
    M2C_UNK fn_800F0344();
    fn_800F0344();
}

void fn_800F0324(void) {
    M2C_UNK fn_800F04D8();
    fn_800F04D8();
}

