/* 0x80153CE0-0x80153EAC. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
void fn_80153CE0(u8 *a, u8 *b, u8 *c) {
    c[0] = (u32)(a[0] * b[0]) / 255;
    c[1] = (u32)(a[1] * b[1]) / 255;
    c[2] = (u32)(a[2] * b[2]) / 255;
    c[3] = (u32)(a[3] * b[3]) / 255;
}

s32 fn_80153D4C(u32 arg0) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (arg0 & (1 << i)) {
            count++;
        }
    }
    return count;
}

s32 fn_80153E0C(u32 arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF240;
    extern M2C_UNK lbl_801FF248;
    switch (arg0) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 6;
    case 3: return 9;
    case 4: return 12;
    case 5: return 15;
    case 6: return 18;
    case 7: return 21;
    case 8: return 24;
    case 9: return 27;
    }
    fn_801615F4(&lbl_801FF240, 0x84, &lbl_801FF248);
    return 0;
}
