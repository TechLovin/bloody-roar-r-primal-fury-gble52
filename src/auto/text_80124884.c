// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern char lbl_801E1618[0xC94];
extern u8 *lbl_801FFCE8;
extern s32 lbl_801FFCFC, lbl_801FFCF8, lbl_801FFCEC, lbl_801FFCE0, lbl_801FFCDC;
extern u8 lbl_801FFCE4, lbl_801FFCE5, lbl_801FFCC1;
extern u8 lbl_801FFCC4[8], lbl_801FFCD0[4], lbl_801FFCD8[4];
extern f32 lbl_80201938, lbl_80201910;
extern void *fn_80137DF8(s32, void *);
extern void *memset(void *, int, u32);
extern void fn_80135CA4(s32);
extern void fn_8012C878(void *, void *, void *);
extern void fn_8012C8E0(void);
extern void fn_8012D65C(void);
extern void fn_8012E048(void);
extern void fn_80136488(void *);
extern void fn_80124820();
void fn_80124884(s32 arg0, u32 arg1) {
    s32 off = 0;
    s32 size = arg1 * 0x408;
    u8 i;
    u32 n;
    s32 k;
    u8 *p;
    u8 j;
    u32 *q;

    lbl_801FFCFC = 0;
    lbl_801FFCF8 = 0;
    *(s32 *)(lbl_801E1618 + 0x3C0) = arg0;
    *(s32 *)(lbl_801E1618 + 0x200) = 0x1800;
    lbl_801FFCE5 = 0;
    lbl_801FFCE4 = 0;
    lbl_801FFCEC = 0;
    lbl_801FFCE8 = fn_80137DF8(size, lbl_801E1618);
    memset(lbl_801FFCE8, 0, size);
    i = 0;
    for (n = 0; n < arg1; n++) {
        *(s32 *)(lbl_801FFCE8 + off + 0xF4) = -1;
        *(s32 *)(lbl_801FFCE8 + off + 0x114) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x118) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x110) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x10C) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x121) = 0xFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x158) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x196) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x194) = 0x80;
        *(u8 *)(lbl_801FFCE8 + off + 0x195) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x184) = 0x400000;
        *(s32 *)(lbl_801FFCE8 + off + 0x174) = 0x400000;
        *(s32 *)(lbl_801FFCE8 + off + 0x188) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x178) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x1A4) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x1A8) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x1BC) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x1BD) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11C) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11E) = 0x17;
        *(u8 *)(lbl_801FFCE8 + off + 0x104) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x197) = 1;
        *(s32 *)(lbl_801FFCE8 + off + 0x1C4) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1C8) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1CA) = 0x7FFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x1D0) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1D4) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1D6) = 0x7FFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x140) = 100;
        *(u8 *)(lbl_801FFCE8 + off + 0x135) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11F) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 8) = i;
        *(u8 *)(lbl_801FFCE8 + off + 9) = 0xFF;
        *(u8 *)(lbl_801FFCE8 + off + 0x14) = i;
        *(u8 *)(lbl_801FFCE8 + off + 0x15) = 0xFF;
        *(u8 *)(lbl_801FFCE8 + off + 0x20) = i;
        *(u8 *)(lbl_801FFCE8 + off + 0x21) = 0xFF;
        off += 0x408;
        i++;
    }
    p = (u8 *)lbl_801E1618 + 0x5D4;
    for (k = 0; k < 2; k++) {
        s32 m;
        for (m = 0; m < 16; m++) {
            *(f32 *)(p + m * 0x30) = lbl_80201938;
            *(f32 *)(p + m * 0x30 + 0x14) = lbl_80201910;
            *(u8 *)(p + m * 0x30 + 0x2D) = 4;
        }
        p += 0x300;
    }
    lbl_801FFCE0 = 0;
    lbl_801FFCDC = 0;
    *(u8 *)(lbl_801E1618 + 0xBD1) = 1;
    *(u8 *)(lbl_801E1618 + 0xA51) = 0;
    *(u8 *)(lbl_801E1618 + 0xA81) = 0;
    *(u8 *)(lbl_801E1618 + 0xAB1) = 0;
    *(u8 *)(lbl_801E1618 + 0xAE1) = 0;
    *(u8 *)(lbl_801E1618 + 0xB11) = 0;
    *(u8 *)(lbl_801E1618 + 0xB41) = 0;
    *(u8 *)(lbl_801E1618 + 0xB71) = 0;
    *(u8 *)(lbl_801E1618 + 0xBA1) = 0;
    *(f32 *)(lbl_801E1618 + 0x9C4) = lbl_80201910;
    *(f32 *)(lbl_801E1618 + 0x9F4) = lbl_80201910;
    fn_80135CA4(0);
    *(s32 *)(lbl_801E1618 + 0xC24) = 0;
    lbl_801FFCD8[0] = 0xFF;
    *(s32 *)(lbl_801E1618 + 0xC44) = 0;
    lbl_801FFCD0[0] = 0xFF;
    lbl_801FFCC4[1] = 0;
    lbl_801FFCC4[0] = 0;
    *(s32 *)(lbl_801E1618 + 0xC28) = 0;
    lbl_801FFCD8[1] = 0xFF;
    *(s32 *)(lbl_801E1618 + 0xC48) = 0;
    lbl_801FFCD0[1] = 0xFF;
    lbl_801FFCC4[3] = 0;
    lbl_801FFCC4[2] = 0;
    *(s32 *)(lbl_801E1618 + 0xC2C) = 0;
    lbl_801FFCD8[2] = 0xFF;
    *(s32 *)(lbl_801E1618 + 0xC4C) = 0;
    lbl_801FFCD0[2] = 0xFF;
    lbl_801FFCC4[5] = 0;
    lbl_801FFCC4[4] = 0;
    *(s32 *)(lbl_801E1618 + 0xC30) = 0;
    lbl_801FFCD8[3] = 0xFF;
    *(s32 *)(lbl_801E1618 + 0xC50) = 0;
    lbl_801FFCD0[3] = 0xFF;
    lbl_801FFCC4[7] = 0;
    lbl_801FFCC4[6] = 0;
    fn_8012C878(lbl_801FFCD0, lbl_801FFCD8, lbl_801FFCC4);
    fn_8012C8E0();
    fn_8012D65C();
    for (k = 0xC54; k <= 0xC90; k += 4) {
        *(s32 *)(lbl_801E1618 + k) = 0;
    }
    fn_8012E048();
    q = (u32 *)(lbl_801E1618 + 0x240);
    for (j = 0; j < 0x20; j += 8) {
        q[0] = 0; q[1] = 0; q[2] = 0; q[3] = 0; q[4] = 0; q[5] = 0;
        q[6] = 0; q[7] = 0; q[8] = 0; q[9] = 0; q[10] = 0; q[11] = 0;
        q[12] = 0; q[13] = 0; q[14] = 0; q[15] = 0; q[16] = 0; q[17] = 0;
        q[18] = 0; q[19] = 0; q[20] = 0; q[21] = 0; q[22] = 0; q[23] = 0;
        q += 24;
    }
    lbl_801FFCC1 = 0;
    fn_80136488(fn_80124820);
}
extern char lbl_801E1618[0xC94];
extern u8 lbl_801FFCC4[8], lbl_801FFCD0[4], lbl_801FFCD8[4];
