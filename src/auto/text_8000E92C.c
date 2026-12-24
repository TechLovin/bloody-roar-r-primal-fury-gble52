/* 0x8000E92C-0x8000EBC4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern u8 lbl_801A8D78[];
void fn_8000EA2C(void);
void fn_8000EBA0(void);
u32 fn_8000E92C(s32 arg0) {
    u32 *p = (u32 *)(lbl_801A8D78 + 0x1370);
    *p &= ~0xC1;
    switch (arg0) {
    case 2: *p |= 0x80; break;
    case 5: *(s32 *)(lbl_801A8D78 + 0x136C) = 0; *p |= 1; break;
    case 4: *(s32 *)(lbl_801A8D78 + 0x136C) = 1; *p |= 1; break;
    case 6: *(s32 *)(lbl_801A8D78 + 0x136C) = 2; *p |= 1; break;
    case 11: *(s32 *)(lbl_801A8D78 + 0x136C) = 3; *p |= 1; break;
    case -1: *(s32 *)(lbl_801A8D78 + 0x136C) = 4; *p |= 3; break;
    case 0: case 1: case 3: case 7: case 8: case 9: case 10: break;
    }
    return *p & 1;
}

void fn_8000E9FC(void) {
    M2C_UNK fn_800AA1E4(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8016317C(M2C_UNK);
    fn_800AA1E4(fn_8016317C(0xB000), 2);
}

void fn_8000EA2C(void) {
    M2C_UNK HSD_VISetBlack(M2C_UNK);
    HSD_VISetBlack(0);
}

extern u8 lbl_8017BAC8[];
void fn_8000EA50(s32 arg0, s32 arg1) {
    extern void fn_800A6BB0(s32);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s32, s32);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    extern void fn_800B1C18(s32);
    u8 *base = lbl_8017BAC8;
    u8 *p;
    fn_800B1C18(1);
    switch (arg1) {
    case 1:
        break;
    case 0:
        fn_800A83C0(0, 0, 0, 0xFF, 0x280, 0x1E0, 0);
        break;
    }
    fn_800A76F0(0x10, 0x96);
    fn_800A73DC(-1);
    fn_800A7B30(0x13);
    if (*(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
        fn_800A71CC(0x18, 0x18);
        p = base + arg0 * 0x18;
        fn_800A6BB0(*(s32 *)(p + 0x4D0));
        fn_800A6BB0(*(s32 *)(p + 0x4D4));
        fn_800A6BB0(*(s32 *)(p + 0x4D8));
        fn_800A6BB0(*(s32 *)(p + 0x4DC));
        fn_800A6BB0(*(s32 *)(p + 0x4E0));
        fn_800A6BB0(*(s32 *)(p + 0x4E4));
    } else {
        fn_800A71CC(0x18, 0x18);
        p = base + arg0 * 0x18;
        fn_800A6BB0(*(s32 *)(p + 0x208));
        fn_800A6BB0(*(s32 *)(p + 0x20C));
        fn_800A6BB0(*(s32 *)(p + 0x210));
        fn_800A6BB0(*(s32 *)(p + 0x214));
        fn_800A6BB0(*(s32 *)(p + 0x218));
        fn_800A6BB0(*(s32 *)(p + 0x21C));
    }
    fn_800A7A8C(-4);
    fn_800A7A8C(-0x31);
}

void fn_8000EBA0(void) {
    M2C_UNK fn_800A7B30(M2C_UNK);
    fn_800A7B30(0x80);
}
