// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct LN { struct LN *next; u8 pad[5]; u8 b9; u8 pad2[2]; u32 id; } LN;
extern LN *lbl_801FFCB8;
extern LN *lbl_801FFCBC;
extern u8 lbl_801D3DD8[];
void fn_80124394(s8, s32, u8, s32, s32);
