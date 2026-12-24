// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
typedef struct Fn8012F1E4Ent {
    u8 *p0;
    u32 w4, w8, wC, w10, w14, w18, w1C, w20, w24;
    u8 *p28;
    u8 *p2C, *p30, *p34, *p38, *p3C, *p40, *p44;
    u8 pad48[8];
    u8 b50;
    u8 pad51[0xBC - 0x51];
} Fn8012F1E4Ent;
extern Fn8012F1E4Ent lbl_801EFB48[];

typedef struct Fn8012F1E4Voice {
    u16 *p0;
    void *p4;
    u32 addr;
    u8 pad0C[0x18];
    u32 w24, w28, w2C, w30, w34;
    u8 pad38[0xAC];
    u8 bE4, bE5, bE6, bE7, bE8, bE9;
    u8 padEA[6];
} Fn8012F1E4Voice;

extern u8 lbl_801FFDFD;
extern u8 lbl_801FFDFC;
extern s32 lbl_801FFD90;
extern u32 lbl_801FFDB0;
extern u32 lbl_801FFDB8;
extern u32 lbl_801FFDBC;
extern u32 lbl_801FFDC0;
extern u8 *lbl_801FFDC4;
extern s32 fn_801375C0(void);
extern void *fn_80137DF8(u32);
extern void fn_800F7DF8();
extern void fn_8012F56C(void);
extern void fn_8012F5A4(s32, s32, s32);
extern void DCFlushRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
extern void DCInvalidateRange(void *, u32);
extern void *memset(void *, int, u32);
s32 fn_8012F1E4(u8 arg0, u8 arg1, u32 arg2) {
    s32 i;
    u32 addr;
    u32 t;
    s32 flag;
    s32 pad[3];
    lbl_801FFDFD = arg0;
    lbl_801FFDFC = arg1;
    lbl_801FFD90 = fn_801375C0();
    t = (u32)fn_80137DF8(0x800);
    lbl_801FFDB0 = t;
    if (t != 0) {
        t = (u32)fn_80137DF8(0x280);
        lbl_801FFDBC = t;
        if (t != 0) {
            memset((void *)lbl_801FFDBC, 0, 0x280);
            DCFlushRange((void *)lbl_801FFDBC, 0x280);
            t = (u32)fn_80137DF8(lbl_801FFDFD * 0xF0);
            lbl_801FFDC4 = (u8 *)t;
            if (t != 0) {
                t = (u32)fn_80137DF8(lbl_801FFDFD << 6);
                lbl_801FFDC0 = t;
                if (t != 0) {
                    DCInvalidateRange((void *)lbl_801FFDC0, lbl_801FFDFD << 6);
                    addr = lbl_801FFDC0;
                    for (i = 0; (u32)i < lbl_801FFDFD; i++) {
#define V (((Fn8012F1E4Voice *)lbl_801FFDC4)[i])
                        V.bE8 = 0;
                        V.bE9 = 0;
                        V.bE4 = 0xFF;
                        V.bE5 = 0xFF;
                        V.bE6 = 0xFF;
                        V.bE7 = 0xFF;
                        V.p0 = fn_80137DF8(0xBA);
                        memset(V.p0, 0, 0xBA);
                        V.p4 = fn_80137DF8(0x80);
                        V.p0[2] = (u32)V.p0 >> 16;
                        V.p0[3] = (u32)V.p0;
                        V.p0[0x27] = (u32)V.p4 >> 16;
                        V.p0[0x28] = (u32)V.p4;
                        V.p0[0x1C] = addr >> 16;
                        V.p0[0x1D] = addr;
                        V.addr = addr;
                        addr += 0x40;
                        fn_800F7DF8(V.p0, 0xBA);
                        V.w24 = 0;
                        V.w28 = 0;
                        V.w2C = 0;
                        V.w30 = 0;
                        V.w34 = 0;
#undef V
                    }
                    for (i = 0; (u32)i < lbl_801FFDFC; i++) {
#define e (&lbl_801EFB48[i])
                        e->b50 = 0;
                        t = (u32)fn_80137DF8(0x36);
                        e->p0 = (u8 *)t;
                        if (t == 0) return 0;
                        t = (u32)fn_80137DF8(0x3C00);
                        e->p28 = (u8 *)t;
                        if (t == 0) return 0;
                        memset(e->p28, 0, 0x3C00);
                        DCFlushRangeNoSync(e->p28, 0x3C00);
                        e->p2C = e->p28 + 0x780;
                        e->p30 = e->p2C + 0x780;
                        e->p34 = e->p30 + 0x780;
                        e->p38 = e->p34 + 0x780;
                        e->p3C = e->p38 + 0x780;
                        e->p40 = e->p3C + 0x780;
                        e->p44 = e->p40 + 0x780;
                        memset(e->p0, 0, 0x36);
                        e->w4 = e->w8 = e->wC = 0;
                        e->w10 = e->w14 = e->w18 = 0;
                        e->w1C = e->w20 = e->w24 = 0;
                        DCFlushRangeNoSync(e->p0, 0x36);
#undef e
                    }
                    if (arg2 != 0) {
                        flag = 1;
                    } else {
                        flag = 0;
                    }
                    fn_8012F5A4(0, 1, flag);
                    t = (u32)fn_80137DF8(0x100);
                    lbl_801FFDB8 = t;
                    if (t == 0) return 0;
                    fn_8012F56C();
                    return 1;
                }
            }
        }
    }
    return 0;
}
typedef struct E8012F1E4 { u32 p0; u32 p4; u32 p8; u8 pad[0x18]; u32 w24; u32 w28; u32 w2C; u32 w30; u32 w34; u8 pad2[0xAC]; u8 bE4, bE5, bE6, bE7, bE8, bE9; u8 pad3[6]; } E8012F1E4;
