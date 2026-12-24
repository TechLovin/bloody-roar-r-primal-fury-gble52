// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#define RD32(p, o) ((p)[o] | ((p)[(o) + 1] << 8) | ((p)[(o) + 2] << 16) | ((p)[(o) + 3] << 24))

extern u8 *fn_80128AE4(u16);
extern void fn_801366F4(u8, void *, u8);
extern f32 lbl_801A2CFC[];
extern f32 lbl_80201950;
extern f32 lbl_80201954;
extern f32 lbl_80201958;
void fn_801298BC(u8 *arg0, u32 *arg1) {
    u8 *tbl;
    u16 buf[6];
    u16 h;
    s32 c, d;
    s32 pad[2];

    tbl = fn_80128AE4((u16)(arg1[0] >> 8));
    if (tbl != NULL) {
        if ((arg1[0] >> 24) == 0) {
            h = *(u16 *)(tbl + 0);
            buf[0] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 2);
            buf[1] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 4);
            buf[2] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 6);
            buf[3] = (h >> 8) | (h << 8);
            fn_801366F4(*(u32 *)(arg0 + 0xF4), buf, 0);
        } else {
            u16 e;
            f32 t;
            h = *(u16 *)(tbl + 8);
            e = (h >> 8) | (h << 8);
            t = lbl_801A2CFC[(e >> 5) & 0x7FF];
            *(s32 *)&buf[0] = RD32(tbl, 0);
            *(s32 *)&buf[2] = RD32(tbl, 4);
            buf[4] = (s16)(lbl_80201950 * t);
            h = *(u16 *)(tbl + 10);
            buf[5] = (h >> 8) | (h << 8);
            c = RD32(tbl, 12);
            d = RD32(tbl, 16);
            if (c + 0x80000000 != 0) {
                *(s32 *)&buf[0] += (s32)(lbl_80201954 * (f32)*(u32 *)(arg0 + 0x15C) * (f32)c);
            }
            if (d + 0x80000000 != 0) {
                *(s32 *)&buf[2] += (s32)(lbl_80201958 * (f32)*(u8 *)(arg0 + 0x133) * (f32)d);
            }
            fn_801366F4(*(u32 *)(arg0 + 0xF4), buf, 1);
        }
        *(u32 *)(arg0 + 0x118) |= 0x100;
    }
}
