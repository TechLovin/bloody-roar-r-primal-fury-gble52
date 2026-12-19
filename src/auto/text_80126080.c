// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot6080 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 mode;
    u8 padA[6];
    u32 f10;
    u8 pad14[0x34];
    u32 f48;
    u8 pad4C[0xF];
    u8 f5B;
    s32 next;
} Slot6080;
extern Slot6080 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
void fn_80136EB8(u32, u32, u32, u8, s32, s32);
void fn_801368A4(u32, u32);
