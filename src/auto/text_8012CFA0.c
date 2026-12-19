// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
extern u16 lbl_801FFD7C;
extern u8 lbl_801EE588[];
void fn_8012CEC0(void *);
void fn_80136490(s32, s32, s32);

typedef struct Ent { u8 prev; u8 next; u16 state; } Ent;
typedef struct Link { u16 prev; u16 next; } Link;
typedef struct Tbl {
    u8 unk_0[0x8C0];
    Ent ent[64];
    u8 head[0x100];
    Link link[64];
} Tbl;
