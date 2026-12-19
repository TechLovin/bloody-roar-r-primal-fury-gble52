// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot632C {
    u32 id;
    u32 flags;
    u8 state;
    u8 used;
    u8 pad_a[2];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s16 f20;
    u8 pad22[6];
    s16 f28[16];
    s32 f48;
    s32 f4C;
    s32 f50;
    u8 f54;
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 f5B;
    s32 f5C;
} Slot632C;
extern Slot632C lbl_801E2730[64];
extern u8 lbl_801FFCE4;
extern u8 lbl_801FFCE5;
extern u32 lbl_801FFD04;
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80126740(s32, s32);
s32 fn_80126BE8(u32);
u8 fn_80136F40(s32);
