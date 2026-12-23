// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u16 id; s8 b2; u8 b3; s16 off; s16 pad; } Ent80122474;
extern Ent80122474 *fn_80128B44();
extern u8 fn_801352B8(s32, u8);
extern s32 fn_80121E90(s32, s32, u8);
extern s32 fn_80122088(u16, s16, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, s32);
extern s32 fn_8012C568(u16, u8, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, u8, s32);
s32 fn_80122474(s32 a0, s16 a1, s32 a2, s32 a3, u32 a4, s32 a5, u32 a6, s32 a7, u8 p8, u8 pC, u16 p10, u16 p14, u32 p18, u8 p1C, u8 p20, s32 p24) {
    u8 *tbl = (u8 *)fn_80128B44();
    if (tbl != 0) {
        u32 off = (a4 & 0x7F) << 3;
        if (*(u16 *)(tbl + off) != 0xFFFF) {
            u8 *e = tbl + off;
            u16 flags = *(u16 *)e;
            s32 kind = flags & 0xC000;
            if (kind != 0x4000) {
                s32 v;
                s32 t;
                s32 idx;
                s16 n;
                if (!(e[3] & 0x80)) {
                    v = (s32)(tbl + (a4 & 0xFF) * 8)[3] - 0x40 + (a6 & 0xFF);
                    if (v < 0) a6 = 0;
                    else if (v > 0x7F) a6 = 0x7F;
                    else a6 = v & 0xFF;
                } else {
                    a6 = 0x80;
                }
                idx = (a4 & 0x7F) + (s8)e[2];
                if (idx > 0x7F) t = 0x7F;
                else if (idx < 0) t = 0;
                else t = idx;
                a1 += *(s16 *)(e + 4);
                n = a1;
                if (n > 0xFF) n = 0xFF;
                else if (a1 < 0) n = 0;
                a1 = n;
                if (kind == 0) {
                    if (p18 != 0) {
                        s32 r;
                        if (fn_801352B8(a7, p8) != 0 && (r = fn_80121E90(t & 0x7F, a7, p8), r != -1)) {
                        } else {
                            r = -1;
                        }
                        if (r != -1) return r;
                    }
                    return fn_8012C568(*(u16 *)e, (u8)a1, a2, a3, t | (a4 & 0x80), a5, a6, a7, p8, pC, p10, p14, (u8)p18, p1C, p20, p24);
                }
                if (p18 != 0) {
                    return fn_80122088(flags, a1, a2, a3, t | (a4 & 0x80), a5, a6, a7, p8, pC, p10, p14, p1C, p20, p24);
                }
            }
        }
    }
    return -1;
}
