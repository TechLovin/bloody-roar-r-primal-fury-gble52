// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct S80137 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    void *fC;
    s32 f10;
    s32 f14;
    void *f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    void *f28;
    void *f2C;
    s32 f30;
    s32 f34;
} S80137;

extern S80137 lbl_801F78A0;
extern u8 lbl_801A39A0[];
extern u16 lbl_801FF028;
extern u32 lbl_801FFE38;
extern u8 fn_80137A0C[];
extern u8 fn_80137A1C[];
void fn_8010B7FC(void *, void *, int, int, int);
void fn_8010B8B4(void *);
void fn_80137D48(void);
void fn_80137D80(void);
#pragma scheduling off
s32 fn_80137B9C(void) {
    void *unused;
    s32 pad[2];
    s32 size = 0x2000;
    s16 w = 0x10;
    s16 h = 0x30;
    void *cb = fn_80137A0C;
    lbl_801F78A0.fC = lbl_801A39A0;
    lbl_801F78A0.f10 = lbl_801FF028;
    lbl_801F78A0.f14 = 0;
    lbl_801F78A0.f18 = (u8 *)&lbl_801F78A0 + 0x60;
    lbl_801F78A0.f1C = size;
    lbl_801F78A0.f20 = 0;
    lbl_801F78A0.f24 = w;
    lbl_801F78A0.f26 = h;
    lbl_801F78A0.f28 = cb;
    lbl_801F78A0.f2C = fn_80137A1C;
    lbl_801F78A0.f30 = 0;
    lbl_801F78A0.f34 = 0;
    lbl_801F78A0.f4 = 0;
    fn_8010B7FC(unused, cb, h, w, size);
    fn_8010B8B4(&lbl_801F78A0);
    lbl_801FFE38 = 0;
    fn_80137D48();
    while (lbl_801FFE38 == 0) {
    }
    fn_80137D80();
    return 1;
}
#pragma scheduling reset
