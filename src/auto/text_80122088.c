// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u16 id; u8 b2; u8 b3; s8 b4; u8 b5; s16 off; u8 b8; u8 pad[3]; } Ent80122088;

extern Ent80122088 *fn_80128BB4(u16, u16 *);
extern u8 fn_801352B8(s32, u8);
extern s32 fn_80121E90(s32, s32, u8);
extern s32 fn_80122474();
extern s32 fn_8012C568(u16, u8, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, u8, s32);
extern s32 fn_8012CD60(void *);
extern u8 *lbl_801FFCE8;
static inline u32 chk80122088(s32 nt, s32 a7, u8 p8) {
    u32 r;
    if (fn_801352B8(a7, p8) != 0) {
        r = fn_80121E90(nt & 0x7F, a7, p8);
        if (r != 0xFFFFFFFF) {
            return r;
        }
    }
    return 0xFFFFFFFF;
}
s32 fn_80122088(u16 a0, s16 a1, s32 a2, s32 a3, u32 a4, u8 a5, u8 a6, s32 a7, u8 p8, u8 pC, u16 p10, u16 p14, u8 p18, u8 p1C, s32 p20) {
    u16 cnt;
    Ent80122088 *e;
    s32 res = -1;
    s32 prev;
    e = fn_80128BB4(a0, &cnt);
    if (e != NULL) {
        for (; cnt != 0; e++, cnt--) {
            u16 flags = e->id;
            if (flags != 0xFFFF && e->b2 <= (a4 & 0x7F) && e->b3 >= (a4 & 0x7F)) {
                s32 t, nt, pan, v, kind;
                s16 n;
                s32 r;
                t = (a4 & 0x7F) + e->b4;
                if (t > 0x7F) nt = 0x7F;
                else if (t < 0) nt = 0;
                else nt = t;
                if (!(flags & 0xC000)) {
                    if (fn_801352B8(a7, p8) != 0 && (r = fn_80121E90(nt & 0x7F, a7, p8), (u32)(r + 0x10000) != 0xFFFF)) {
                    } else {
                        r = -1;
                    }
                    if ((u32)(r + 0x10000) != 0xFFFF) return r;
                }
                if (!(e->b8 & 0x80)) {
                    v = e->b8 - 0x40 + a6;
                    if (v < 0) pan = 0;
                    else if (v > 0x7F) pan = 0x7F;
                    else pan = v;
                } else {
                    pan = 0x80;
                }
                v = (a5 * e->b5) / 127;
                a1 += e->off;
                n = a1;
                if (n > 0xFF) n = 0xFF;
                else if (a1 < 0) n = 0;
                a1 = n;
                kind = e->id & 0xC000;
                if (kind == 0) {
                    if ((u32)(res + 0x10000) == 0xFFFF) {
                        r = fn_8012C568(e->id, (u8)a1, a2, a3, nt | (a4 & 0x80), (u8)v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        prev = r;
                        if ((u32)(r + 0x10000) != 0xFFFF) {
                            res = fn_8012CD60(lbl_801FFCE8 + (u8)prev * 0x408);
                        }
                    } else {
                        r = fn_8012C568(e->id, (u8)a1, a2, a3, nt | (a4 & 0x80), (u8)v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        if ((u32)(r + 0x10000) != 0xFFFF) {
                            *(s32 *)(lbl_801FFCE8 + (u8)prev * 0x408 + 0xEC) = r;
                            *(s32 *)(lbl_801FFCE8 + (u8)r * 0x408 + 0xF0) = prev;
                            prev = r;
                        }
                    }
                } else if (kind == 0x4000) {
                    if ((u32)(res + 0x10000) == 0xFFFF) {
                        r = fn_80122474(e->id, a1, a2, a3, nt | (a4 & 0x80), (u8)v, pan, a7, p8, pC, p10, p14, 0, p18, p1C);
                        prev = r;
                        if ((u32)(r + 0x10000) != 0xFFFF) {
                            res = fn_8012CD60(lbl_801FFCE8 + (u8)prev * 0x408);
                        }
                    } else {
                        r = fn_80122474(e->id, a1, a2, a3, nt | (a4 & 0x80), (u8)v, pan, a7, p8, pC, p10, p14, 0, p18, p1C);
                        if ((u32)(r + 0x10000) != 0xFFFF) {
                            *(s32 *)(lbl_801FFCE8 + (u8)prev * 0x408 + 0xEC) = r;
                            *(s32 *)(lbl_801FFCE8 + (u8)r * 0x408 + 0xF0) = prev;
                            prev = r;
                        }
                    }
                }
            }
        }
    }
    return res;
}
