/* Functions from 0x80134D28 to 0x80135034, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801F7148[][16];
extern u8 lbl_801F71C8[];
extern u8 lbl_801F0948[][16][0x86];
u16 fn_80134D28(u32 arg0, u8 arg1, u8 arg2) {
    u8 (*b)[16][0x86] = lbl_801F0948;
    if (arg1 != 0xFF) {
        if (arg2 != 0xFF) {
            if ((u8)arg0 < 0x40) {
                return ((b[arg2][arg1][((u8)arg0 & 0x1F) + 0xC0] << 7) | b[arg2][arg1][((u8)arg0 & 0x1F) + 0xE0]) & 0xFFFF;
            }
            if ((u8)arg0 < 0x46) {
                return b[arg2][arg1][(u8)arg0 + 0xC0] < 0x40 ? 0 : 0x3FFF;
            }
            if ((u8)arg0 >= 0x60 && (u8)arg0 < 0x66) {
                return 0;
            }
            if ((u8)(arg0 - 0x80) <= 1) {
                return ((b[arg2][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[arg2][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
            }
            if ((u8)(arg0 - 0x84) <= 1) {
                return ((b[arg2][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[arg2][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
            }
            return (b[arg2][arg1][(u8)arg0 + 0xC0] << 7) & 0xFF80;
        }
        if ((u8)arg0 < 0x40) {
            return ((lbl_801F0948[8][arg1][(arg0 & 0x1F) + 0xC0] << 7) | lbl_801F0948[8][arg1][(arg0 & 0x1F) + 0xE0]) & 0xFFFF;
        }
        if ((u8)arg0 < 0x46) {
            return b[8][arg1][(u8)arg0 + 0xC0] < 0x40 ? 0 : 0x3FFF;
        }
        if ((u8)arg0 >= 0x60 && (u8)arg0 < 0x66) {
            return 0;
        }
        if ((u8)(arg0 - 0x80) <= 1) {
            return ((b[8][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[8][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
        }
        if ((u8)(arg0 - 0x84) <= 1) {
            return ((b[8][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[8][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
        }
        return (b[8][arg1][(u8)arg0 + 0xC0] << 7) & 0xFF80;
    }
    return 0;
}

u8 *fn_80134FB4(u8 arg0, u8 arg1) {
    if (arg1 == 0xFF) {
        return &lbl_801F71C8[arg0];
    }
    return &lbl_801F7148[arg1][arg0];
}

void fn_80134FF0(u8 arg0, u8 arg1) {
    u8 *p;
    if (arg1 != 0xFF) {
        p = &lbl_801F7148[arg1][arg0];
    } else {
        p = &lbl_801F71C8[arg0];
    }
    *p = 2;
}

