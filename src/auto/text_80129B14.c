// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#define RD32(p, o) ((p)[o] | ((p)[(o) + 1] << 8) | ((p)[(o) + 2] << 16) | ((p)[(o) + 3] << 24))
#define RD16(p, o) ((u16)((p)[o] | ((p)[(o) + 1] << 8)))

typedef struct { u8 a[4]; u8 b[4]; u8 e[2]; u8 f[2]; u8 c[4]; u8 d[4]; } Tbl80129;
#define RDB(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))

extern u8 *fn_80128AE4(u16);
extern s32 fn_8012E324(s32);
extern void fn_8012E5EC(void *);
extern u8 lbl_801A28FC[];
extern f32 lbl_80201954;
extern f32 lbl_80201958;
void fn_80129B14(u8 *arg0, u32 *arg1) {
    u8 *tbl;
    s32 a, b, c, d;
    u16 e, f, h;
    s32 idx;
    s32 v;

    tbl = fn_80128AE4((u16)(arg1[0] >> 8));
    if (tbl != NULL) {
        *(s16 *)(arg0 + 0x208) = (s8)arg1[1] << 8;
        v = *(s16 *)(arg0 + 0x208);
        if (v >= 0) {
            *(s16 *)(arg0 + 0x208) = v + (((s16)(s8)(arg1[1] >> 8) << 8) / 100);
        } else {
            *(s16 *)(arg0 + 0x208) = v - (((s16)(s8)(arg1[1] >> 8) << 8) / 100);
        }
        h = *(u16 *)(tbl + 8);
        a = RD32(tbl, 0);
        b = RD32(tbl, 4);
        e = (h >> 8) | (h << 8);
        h = *(u16 *)(tbl + 10);
        f = (h >> 8) | (h << 8);
        c = RD32(tbl, 12);
        d = RD32(tbl, 16);
        if (c + 0x80000000 != 0) {
            a += (s32)(lbl_80201954 * (f32)*(s32 *)(arg0 + 0x15C) * (f32)c);
        }
        if (d + 0x80000000 != 0) {
            b += (s32)(lbl_80201958 * (f32)*(u8 *)(arg0 + 0x133) * (f32)d);
        }
        *(u8 *)(arg0 + 0x1E0) = 1;
        *(u8 *)(arg0 + 0x206) = 0;
        *(s32 *)(arg0 + 0x1F4) = fn_8012E324(a);
        *(s32 *)(arg0 + 0x1F8) = fn_8012E324(b);
        idx = (s32)e >> 2;
        if ((u32)idx > 0x3FF) {
            idx = 0x3FF;
        }
        *(s16 *)(arg0 + 0x1FC) = 0xC1 - lbl_801A28FC[idx];
        *(s32 *)(arg0 + 0x200) = f;
        fn_8012E5EC(arg0 + 0x1E0);
        *(u32 *)(arg0 + 0x114) |= 0x200;
    }
}
