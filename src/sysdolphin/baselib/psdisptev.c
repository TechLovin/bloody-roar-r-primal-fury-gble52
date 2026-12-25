/* 0x8016FCF4-0x8017050C. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/psdisptev.h"
#include "dolphin/gx.h"

void psSetupTevCommon(void) {
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(1, 0, 0, 4);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevOrder(2, 0, 0, 4);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
}

void psSetupTevInvalidState(void) {
    extern s32 psTevState;
    psTevState = -1;
}

void psSetupTev(int *arg0) {
    extern s32 psTevState;
    if ((arg0[1] & 0x80100480) != psTevState) {
    psTevState = arg0[1] & 0x80100480;
    switch (psTevState) {
    case 0x80000080:
        arg0[1] &= ~0x80;
        psTevState &= ~0x80;
    case 0x80000000:
        GXSetNumTevStages(2); GXSetNumTexGens(0); GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevColorIn(0, 0xf, 6, 0xa, 0xf); GXSetTevAlphaIn(0, 3, 7, 7, 7);
        GXSetTevColorIn(1, 0xf, 2, 0, 0xf); GXSetTevAlphaIn(1, 7, 1, 0, 7);
        break;
    case 0x80:
        arg0[1] &= ~0x80;
        psTevState &= ~0x80;
    case 0:
        GXSetNumTevStages(1); GXSetNumTexGens(0); GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevColorIn(0, 2, 0xf, 0xf, 0xf); GXSetTevAlphaIn(0, 1, 7, 7, 7);
        break;
    case 0x80000480:
        GXSetNumTevStages(3); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 4, 2, 8, 0xf); GXSetTevAlphaIn(0, 2, 1, 4, 7);
        GXSetTevColorIn(1, 0xf, 6, 0, 0xf); GXSetTevAlphaIn(1, 7, 3, 0, 7);
        GXSetTevColorIn(2, 0xf, 0xa, 0, 0xf); GXSetTevAlphaIn(2, 0, 7, 7, 7);
        break;
    case 0x80000400:
        GXSetNumTevStages(2); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 0xf, 6, 0xa, 0xf); GXSetTevAlphaIn(0, 3, 7, 7, 7);
        GXSetTevColorIn(1, 0xf, 8, 0, 0xf); GXSetTevAlphaIn(1, 7, 4, 0, 7);
        break;
    case 0x400:
    case 0x480:
        GXSetNumTevStages(1); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 4, 2, 8, 0xf); GXSetTevAlphaIn(0, 2, 1, 4, 7);
        break;
    case 0x100400:
        GXSetNumTevStages(1); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        break;
    case 0x100480:
        GXSetNumTevStages(2); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 4, 2, 8, 0xf); GXSetTevAlphaIn(0, 2, 1, 4, 7);
        GXSetTevColorIn(1, 0, 0xf, 0xf, 0xf); GXSetTevAlphaIn(1, 7, 5, 0, 7);
        break;
    case 0x80100400:
        GXSetNumTevStages(2); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 0xf, 6, 0xa, 0xf); GXSetTevAlphaIn(0, 7, 3, 5, 7);
        GXSetTevColorIn(1, 0xf, 8, 0, 0xf); GXSetTevAlphaIn(1, 7, 4, 0, 7);
        break;
    case 0x80100480:
        GXSetNumTevStages(3); GXSetNumTexGens(1); GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 4, 2, 8, 0xf); GXSetTevAlphaIn(0, 2, 1, 4, 7);
        GXSetTevColorIn(1, 0xf, 6, 0, 0xf); GXSetTevAlphaIn(1, 7, 3, 0, 7);
        GXSetTevColorIn(2, 0xf, 0xa, 0, 0xf); GXSetTevAlphaIn(2, 7, 5, 0, 7);
        break;
    case 0x100080:
        arg0[1] &= ~0x80;
        psTevState &= ~0x80;
    case 0x100000:
        GXSetNumTevStages(1); GXSetNumTexGens(0); GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevColorIn(0, 0xa, 0xf, 0xf, 0xf); GXSetTevAlphaIn(0, 5, 7, 7, 7);
        break;
    case 0x80100080:
        arg0[1] &= ~0x80;
        psTevState &= ~0x80;
    case 0x80100000:
        GXSetNumTevStages(2); GXSetNumTexGens(0); GXSetTevOrder(0, 0xff, 0xff, 4);
        GXSetTevColorIn(0, 0xf, 6, 0xa, 0xf); GXSetTevAlphaIn(0, 7, 3, 5, 7);
        GXSetTevColorIn(1, 0xf, 2, 0, 0xf); GXSetTevAlphaIn(1, 7, 1, 0, 7);
        break;
    }
    }
}
