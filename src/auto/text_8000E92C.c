/* 0x8000E92C-0x8000EBC4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern u8 lbl_801A8D78[];
void discErrorBegin(void);
void discErrorEnd(void);
u32 discErrorCheck(s32 arg0) {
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

void discErrorDraw(void) {
    M2C_UNK drawSpritesAndText(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8016317C(M2C_UNK);
    drawSpritesAndText(fn_8016317C(0xB000), 2);
}

void discErrorBegin(void) {
    M2C_UNK HSD_VISetBlack(M2C_UNK);
    HSD_VISetBlack(0);
}

extern u8 lbl_8017BAC8[];
void discErrorPrint(s32 arg0, s32 arg1) {
    extern void textPutString(s32);
    extern void textPutSize(s32, s32);
    extern void textPutColor(s32);
    extern void textPutPos(s32, s32);
    extern void textPutFlagsAnd(s32);
    extern void textPutFlagsOr(s32);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern void fadeSetFlags(s32);
    u8 *base = lbl_8017BAC8;
    u8 *p;
    fadeSetFlags(1);
    switch (arg1) {
    case 1:
        break;
    case 0:
        textPutSprite(0, 0, 0, 0xFF, 0x280, 0x1E0, 0);
        break;
    }
    textPutPos(0x10, 0x96);
    textPutColor(-1);
    textPutFlagsOr(0x13);
    if (*(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
        textPutSize(0x18, 0x18);
        p = base + arg0 * 0x18;
        textPutString(*(s32 *)(p + 0x4D0));
        textPutString(*(s32 *)(p + 0x4D4));
        textPutString(*(s32 *)(p + 0x4D8));
        textPutString(*(s32 *)(p + 0x4DC));
        textPutString(*(s32 *)(p + 0x4E0));
        textPutString(*(s32 *)(p + 0x4E4));
    } else {
        textPutSize(0x18, 0x18);
        p = base + arg0 * 0x18;
        textPutString(*(s32 *)(p + 0x208));
        textPutString(*(s32 *)(p + 0x20C));
        textPutString(*(s32 *)(p + 0x210));
        textPutString(*(s32 *)(p + 0x214));
        textPutString(*(s32 *)(p + 0x218));
        textPutString(*(s32 *)(p + 0x21C));
    }
    textPutFlagsAnd(-4);
    textPutFlagsAnd(-0x31);
}

void discErrorEnd(void) {
    M2C_UNK textPutFlagsOr(M2C_UNK);
    textPutFlagsOr(0x80);
}
