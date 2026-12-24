// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct fn_8012F5A4_Ent {
    void *p0;
    s32 f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void *p28;
    s32 pad2c;
    void *p30;
    s32 pad34, pad38;
    void *p3c;
    s32 f40, f44, f48, f4c;
    u8 f50, f51, f52, pad53;
    s32 f54;
    u8 pad58[0xAC - 0x58];
    s32 fac, fb0, fb4, fb8;
} fn_8012F5A4_Ent;
extern fn_8012F5A4_Ent lbl_801EFB48[];
extern void *memset(void*, int, unsigned long);
extern void DCFlushRangeNoSync(void*, u32);
static inline void fn_8012F5A4_clr(void **p, u32 n) {
    memset(*p, 0, n);
    DCFlushRangeNoSync(*p, n);
}
#pragma peephole reset
#pragma scheduling on
void fn_8012F5A4(u8 arg0, s8 arg1, s32 arg2) {
    fn_8012F5A4_Ent *e;
    void **p;
    void **q;
    s32 pad[2];
    fn_8012F5A4_clr(&lbl_801EFB48[arg0].p28, 0x3C00);
    e = &lbl_801EFB48[arg0];
    memset(e->p0, 0, 0x36);
    e->fc = 0;
    e->f8 = 0;
    e->f4 = 0;
    e->f18 = 0;
    e->f14 = 0;
    e->f10 = 0;
    e->f24 = 0;
    e->f20 = 0;
    e->f1c = 0;
    DCFlushRangeNoSync(e->p0, 0x36);
    p = &e->p30;
    memset(*p, 0, 0x780);
    DCFlushRangeNoSync(*p, 0x780);
    q = &e->p3c;
    memset(*q, 0, 0x780);
    DCFlushRangeNoSync(*q, 0x780);
    e->f48 = 0;
    e->f4c = 0;
    e->f50 = 1;
    e->f51 = arg1;
    e->f52 = 0;
    e->f54 = arg2;
    e->fb0 = 0;
    e->fac = 0;
}
#pragma scheduling reset
#pragma peephole off
