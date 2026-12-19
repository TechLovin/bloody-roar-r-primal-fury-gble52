// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 *lbl_801FFCE8;
extern void fn_8012C364(void *, u32);

static inline void push_8012A630(s32 r, u32 val) {
    u8 *p;
    if ((u32)(r + 0x10000) != 0xFFFF) {
        p = lbl_801FFCE8 + (u8)r * 0x408;
        if (p[0x3F0] < 4) {
            p[0x3F0]++;
            *(u32 *)(p + p[0x3F2] * 4 + 0x3F4) = val;
            p[0x3F2] = (p[0x3F2] + 1) & 3;
            if (p[0x68] != 0 && *(u32 *)(p + 0x58) != 0) {
                *(u32 *)(p + 0x38) = *(u32 *)(p + 0x64);
                *(u32 *)(p + 0x34) = *(u32 *)(p + 0x58);
                *(u32 *)(p + 0x58) = 0;
                fn_8012C364(p, *(u32 *)(p + 0x34));
            }
        }
    }
}

extern u32 lbl_801E226C[];
extern u8 lbl_801E19D8[];
extern u8 *lbl_801FFCE8;
extern void (*lbl_801FFCEC)(u32);
extern s32 fn_8012CE70(u32);
extern void fn_8012C364(void *, u32);
void fn_8012A630(u8 *arg0, u32 *arg1) {
    u32 w4 = arg1[1];
    u32 idx = (w4 >> 8) & 0x1F;
    u32 val;
    u32 w0;
    u8 *p;
    s32 r;
    if (idx < 0x10) {
        val = *(u32 *)(arg0 + idx * 4 + 0xAC);
    } else {
        val = (lbl_801E226C - 0x10)[idx];
    }
    w0 = arg1[0];
    if ((u8)(w0 >> 8) == 0) {
        u32 key = w0 >> 16;
        if (key != 0xFFFF) {
            u8 i = 0;
            s32 off = 0;
            for (; i < lbl_801E19D8[0x210]; i++, off += 0x408) {
                u8 *e = lbl_801FFCE8 + off;
                if (*(u32 *)(e + 0x34) != 0 && key == *(u16 *)(e + 0x102)) {
                    r = fn_8012CE70(*(u32 *)(*(u8 **)(e + 0xF8) + 8));
                    if ((u32)(r + 0x10000) != 0xFFFF) {
                        p = lbl_801FFCE8 + (u8)r * 0x408;
                        if (p[0x3F0] < 4) {
                            p[0x3F0]++;
                            *(u32 *)(p + p[0x3F2] * 4 + 0x3F4) = val;
                            p[0x3F2] = (p[0x3F2] + 1) & 3;
                            if (p[0x68] != 0 && *(u32 *)(p + 0x58) != 0) {
                                *(u32 *)(p + 0x38) = *(u32 *)(p + 0x64);
                                *(u32 *)(p + 0x34) = *(u32 *)(p + 0x58);
                                *(u32 *)(p + 0x58) = 0;
                                fn_8012C364(p, *(u32 *)(p + 0x34));
                            }
                        }
                    }
                }
            }
        } else if (lbl_801FFCEC != 0) {
            lbl_801FFCEC(*(u32 *)(*(u8 **)(arg0 + 0xF8) + 8));
        }
    } else {
        u32 i2 = w4 & 0x1F;
        u32 v2;
        if (i2 < 0x10) {
            v2 = *(u32 *)(arg0 + i2 * 4 + 0xAC);
        } else {
            v2 = (lbl_801E226C - 0x10)[i2];
        }
        r = fn_8012CE70(v2);
        if ((u32)(r + 0x10000) != 0xFFFF) {
            p = lbl_801FFCE8 + (u8)r * 0x408;
            if (p[0x3F0] < 4) {
                p[0x3F0]++;
                *(u32 *)(p + p[0x3F2] * 4 + 0x3F4) = val;
                p[0x3F2] = (p[0x3F2] + 1) & 3;
                if (p[0x68] != 0 && *(u32 *)(p + 0x58) != 0) {
                    *(u32 *)(p + 0x38) = *(u32 *)(p + 0x64);
                    *(u32 *)(p + 0x34) = *(u32 *)(p + 0x58);
                    *(u32 *)(p + 0x58) = 0;
                    fn_8012C364(p, *(u32 *)(p + 0x34));
                }
            }
        }
    }
}
