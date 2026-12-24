// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void DCFlushRange(void *, u32);
extern s32 ARGetBaseAddress(void);
extern u32 ARGetSize(void);
extern u16 *fn_80137DF8(s32);
extern void fn_80137E20(void *);
extern void fn_80137204(void *, s32, s32, s32, s32, s32);
extern void fn_80137660(void);
extern u32 lbl_801FFE00;
extern s32 lbl_801FFE04;
extern volatile u8 lbl_801FFE0C;
extern volatile u8 lbl_801FFE0D;
void fn_801373AC(s32 arg0) {
    u16 *buf;
    s32 base;
    int i;
    base = ARGetBaseAddress();
    buf = fn_80137DF8(0x500);
    for (i = 0; i < 0x280; i++) {
        buf[i] = 0;
    }
    DCFlushRange(buf, 0x500);
    lbl_801FFE0D = 0;
    lbl_801FFE0C = 0;
    fn_80137204(buf, base, 0x500, 0, 0, 0);
    while (lbl_801FFE0D != 0) {
    }
    fn_80137E20(buf);
    lbl_801FFE00 = base + arg0;
    if (lbl_801FFE00 > ARGetSize()) {
        lbl_801FFE00 = ARGetSize();
    }
    lbl_801FFE04 = base + 0x500;
    fn_80137660();
}
