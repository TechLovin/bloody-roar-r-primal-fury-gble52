// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

s32 fn_80121E90(s32, s32, s32);
s32 fn_80122088(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 fn_80122474(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32);
u8 *fn_80128C44();
s32 fn_8012C568(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32);
u8 fn_801352B8(s32, s32);
s32 fn_80123EB0(s32 unused, u8 arg1, u8 arg2, s32 arg3, s32 arg4) {
    s32 var_r27 = -1;
    u8 *p = fn_80128C44();
    if (p != NULL) {
        u16 h;
        u8 b4;
        s32 flags;
        u8 b9;
        if (arg1 == 0xFF) {
            arg1 = p[6];
        }
        if (arg2 == 0xFF) {
            arg2 = p[7];
        }
        var_r27 = p[5];
        b9 = p[9];
        b4 = p[4];
        flags = p[8] | 0x80;
        h = *(u16 *)(p + 2);
        if (var_r27 > 0xFF) {
            var_r27 = 0xFF;
        }
        var_r27 = (u8)var_r27;
        switch (h & 0xC000) {
        case 0:
            if (fn_801352B8(0xFF, 0xFF)) {
                s32 t = fn_80121E90(flags & 0x7F, 0xFF, 0xFF);
                if ((u32)(t + 0x10000) != 0xFFFF) {
                    return t;
                }
            }
            return fn_8012C568(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, 1, b9, arg3, arg4);
        case 0x4000:
            return fn_80122474(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, 1, b9, arg3, arg4);
        case 0x8000:
            return fn_80122088(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, b9, arg3, arg4);
        default:
            var_r27 = -1;
            break;
        }
    }
    return var_r27;
}
