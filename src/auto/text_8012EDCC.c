// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { s32 next; u16 id; u16 kind; s32 o8; s32 oC; s32 o10; s32 o14; s32 o18; s32 o1C; } Fn8012EDCCInfo;
typedef struct { Fn8012EDCCInfo *info; s32 unk4; u8 *unk8; } Fn8012EDCCEntry;
extern Fn8012EDCCEntry lbl_801EF548[];
extern s16 lbl_801FFD88;
extern u8 lbl_801FFCC0;
extern s32 fn_80136FA4(s32);
extern u32 fn_80127B2C(s32, s32);
extern s32 fn_801280C8(u16, u8 *, u16);
extern void fn_8012EC40(void *, s32, s32, s32);
extern void fn_80137140(void);
