// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot6784 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3F];
    s32 p48;
    u8 pad4C[9];
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 pad5A[2];
    s32 next;
} Slot6784;
extern Slot6784 lbl_801E2730[64];
extern f32 lbl_80201944;
void fn_80137D80(void);
void fn_80137D48(void);
void fn_80136A48(s32, s32, s32, s32, f32, f32, f32, f32);
