// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_801E19D8[];
extern u8 lbl_801FFCC0;
extern u8 lbl_801FFCF0;
void fn_80121B38(void);
void fn_80124884(s32, u8);
void fn_80125560(void);
void fn_80128CEC(s32, s32);
void fn_8012E9D0(void);
void fn_8013426C(void);
s32 fn_80136394();
s32 fn_8013429C(u8 arg0, s8 arg1, s8 arg2, u8 arg3, s32 arg4, s32 arg5) {
    s32 sp20;
    s32 r;
    u8 t;
    s32 pad[3];

    lbl_801FFCC0 = 0;
    if (arg0 <= 0x40) {
        lbl_801E19D8[0x210] = arg0;
    } else {
        lbl_801E19D8[0x210] = 0x40;
    }
    if (arg3 <= 8) {
        lbl_801E19D8[0x213] = arg3;
    } else {
        lbl_801E19D8[0x213] = 8;
    }
    lbl_801E19D8[0x211] = arg1;
    lbl_801E19D8[0x212] = arg2;
    sp20 = 0x7D00;
    r = fn_80136394(&sp20, lbl_801E19D8[0x210], lbl_801E19D8[0x213], arg4);
    if (r == 0) {
        t = lbl_801E19D8[0x210];
        fn_8012E9D0();
        fn_80128CEC(0, arg5);
        fn_80121B38();
        lbl_801FFCF0 = 0;
        fn_80124884(0x7D00, t);
        fn_80125560();
        fn_8013426C();
        lbl_801FFCC0 = 1;
        r = 0;
    }
    return r;
}
