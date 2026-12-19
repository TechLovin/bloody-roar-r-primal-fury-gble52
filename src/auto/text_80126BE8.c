// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot126BE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x13];
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 pad55[7];
    s32 next;
} Slot126BE8;
extern Slot126BE8 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_8012D98C(u8);
