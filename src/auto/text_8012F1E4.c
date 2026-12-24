// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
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
extern void fn_800F7DF8(void *);
extern void fn_8012F56C(void);
extern void fn_8012F5A4(s32, s32, s32);
extern void DCFlushRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
extern void DCInvalidateRange(void *, u32);
extern void *memset(void *, int, u32);
s32 fn_8012F1E4(u8 arg0, u8 arg1, u32 arg2) {
    u32 i;
    u32 addr;
    u32 n;
    u32 t;
    Fn8012F1E4Ent *e;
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
                    for (i = 0; i < lbl_801FFDFD; i++) {
#define O (i * 0xF0)
                        lbl_801FFDC4[O + 0xE8] = 0;
                        lbl_801FFDC4[O + 0xE9] = 0;
                        lbl_801FFDC4[O + 0xE4] = 0xFF;
                        lbl_801FFDC4[O + 0xE5] = 0xFF;
                        lbl_801FFDC4[O + 0xE6] = 0xFF;
                        lbl_801FFDC4[O + 0xE7] = 0xFF;
                        *(void **)(lbl_801FFDC4 + O) = fn_80137DF8(0xBA);
                        memset(*(void **)(lbl_801FFDC4 + O), 0, 0xBA);
                        *(void **)(lbl_801FFDC4 + (O + 4)) = fn_80137DF8(0x80);
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 4) = *(u32 *)(lbl_801FFDC4 + O) >> 16;
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 6) = *(u32 *)(lbl_801FFDC4 + O);
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 0x4E) = *(u32 *)(lbl_801FFDC4 + O + 4) >> 16;
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 0x50) = *(u32 *)(lbl_801FFDC4 + O + 4);
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 0x38) = addr >> 16;
                        *(u16 *)(*(u32 *)(lbl_801FFDC4 + O) + 0x3A) = addr;
                        *(u32 *)(lbl_801FFDC4 + (O + 8)) = addr;
                        addr += 0x40;
                        fn_800F7DF8(*(void **)(lbl_801FFDC4 + O));
                        *(u32 *)(lbl_801FFDC4 + (O + 0x24)) = 0;
                        *(u32 *)(lbl_801FFDC4 + (O + 0x28)) = 0;
                        *(u32 *)(lbl_801FFDC4 + (O + 0x2C)) = 0;
                        *(u32 *)(lbl_801FFDC4 + (O + 0x30)) = 0;
                        *(u32 *)(lbl_801FFDC4 + (O + 0x34)) = 0;
                    }
                    e = lbl_801EFB48;
                    for (n = 0; n < lbl_801FFDFC; n++, e++) {
                        u32 z = 0;
                        e->b50 = z;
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
                        e->wC = z;
                        e->w8 = z;
                        e->w4 = z;
                        e->w18 = z;
                        e->w14 = z;
                        e->w10 = z;
                        e->w24 = z;
                        e->w20 = z;
                        e->w1C = z;
                        DCFlushRangeNoSync(e->p0, 0x36);
                    }
                    fn_8012F5A4(0, 1, arg2 != 0);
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
