// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Msg {
    u32 a;
    u32 b;
} Msg;

typedef struct Ch {
    u8 unk_0[0x121];
    u8 unk_121;
    u8 unk_122;
    u8 unk_123[0xE];
    u16 val;
    s8 unk_132;
} Ch;

u16 fn_801360B0(void);
s32 fn_8012DEF4(void *);
void fn_801351EC(u8, u8, u8);
void fn_80128DD0(void *, void *);
