/* 0x8000E92C-0x8000EBC4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000E92C.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/video.h"
#include "sysdolphin/baselib/gobjobject.h"

extern u8 sysWork[];
u32 discErrorCheck(s32 arg0) {
    u32 *p = (u32 *)(sysWork + 0x1370);
    *p &= ~0xC1;
    switch (arg0) {
    case 2: *p |= 0x80; break;
    case 5: *(s32 *)(sysWork + 0x136C) = 0; *p |= 1; break;
    case 4: *(s32 *)(sysWork + 0x136C) = 1; *p |= 1; break;
    case 6: *(s32 *)(sysWork + 0x136C) = 2; *p |= 1; break;
    case 11: *(s32 *)(sysWork + 0x136C) = 3; *p |= 1; break;
    case -1: *(s32 *)(sysWork + 0x136C) = 4; *p |= 3; break;
    case 0: case 1: case 3: case 7: case 8: case 9: case 10: break;
    }
    return *p & 1;
}

void discErrorDraw(void) {
    drawSpritesAndText((char *) gobjFind(0xB000), 2);
}

void discErrorBegin(void) {
    HSD_VISetBlack(0);
}

extern u8 lbl_8017BAC8[];
void discErrorPrint(s32 arg0, s32 arg1) {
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
    if (*(s32 *)(sysWork + 0x1364) == 0) {
        textPutSize(0x18, 0x18);
        p = base + arg0 * 0x18;
        textPutString((const char *) (*(s32 *)(p + 0x4D0)));
        textPutString((const char *) (*(s32 *)(p + 0x4D4)));
        textPutString((const char *) (*(s32 *)(p + 0x4D8)));
        textPutString((const char *) (*(s32 *)(p + 0x4DC)));
        textPutString((const char *) (*(s32 *)(p + 0x4E0)));
        textPutString((const char *) (*(s32 *)(p + 0x4E4)));
    } else {
        textPutSize(0x18, 0x18);
        p = base + arg0 * 0x18;
        textPutString((const char *) (*(s32 *)(p + 0x208)));
        textPutString((const char *) (*(s32 *)(p + 0x20C)));
        textPutString((const char *) (*(s32 *)(p + 0x210)));
        textPutString((const char *) (*(s32 *)(p + 0x214)));
        textPutString((const char *) (*(s32 *)(p + 0x218)));
        textPutString((const char *) (*(s32 *)(p + 0x21C)));
    }
    textPutFlagsAnd(-4);
    textPutFlagsAnd(-0x31);
}

void discErrorEnd(void) {
    textPutFlagsOr(0x80);
}
