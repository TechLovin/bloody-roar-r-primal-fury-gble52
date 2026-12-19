// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad0[4]; u16 id; u16 unk6; u8 pad1[0x1C - 8]; s32 unk1C; s32 unk20; s32 unk24; } E12F;
typedef struct { E12F* e; s32 unk4; s32 unk8; } T12F;
typedef struct { u16 id; u8 pad[0x54 - 2]; } R12F;
extern T12F lbl_801EF548[];
extern s16 lbl_801FFD88;
extern s32 fn_8011EEF4(s32, s32, R12F*, s32, s32, s32, u16);
extern void fn_80137D48(void);
extern void fn_80137D80(void);
