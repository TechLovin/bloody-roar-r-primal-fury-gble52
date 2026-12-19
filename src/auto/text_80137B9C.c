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
s32 fn_80137B9C(void) {
    S80137 *s = &lbl_801F78A0;
    s->fC = lbl_801A39A0;
    s->f10 = lbl_801FF028;
    s->f14 = 0;
    s->f18 = (u8 *)s + 0x60;
    s->f1C = 0x2000;
    s->f20 = 0;
    s->f24 = 0x10;
    s->f26 = 0x30;
    s->f28 = fn_80137A0C;
    s->f2C = fn_80137A1C;
    s->f30 = 0;
    s->f34 = 0;
    s->f4 = 0;
    fn_8010B7FC(fn_80137A1C, fn_80137A0C, 0x30, 0x10, 0x2000);
    fn_8010B8B4(s);
    lbl_801FFE38 = 0;
    fn_80137D48();
    while (lbl_801FFE38 == 0) {
    }
    fn_80137D80();
    return 1;
}
