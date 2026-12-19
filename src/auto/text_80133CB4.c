// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Fn133Sub { u8 pad[0x1c]; u8 unk_1C; } Fn133Sub;
typedef struct Fn133Obj {
    u8 pad0[8];
    Fn133Sub *unk_8;
    u8 pad1[4];
    u32 flags;
    u8 pad2[0x2c];
    s32 unk_3C;
    u8 pad3[4];
    u16 unk_44;
    u8 unk_46;
    u8 pad4;
    u16 unk_48;
    f32 unk_4C;
} Fn133Obj;
typedef struct Fn133Node {
    struct Fn133Node *next;
    f32 f[5];
    Fn133Obj *obj;
} Fn133Node;
typedef struct Fn133Entry {
    u8 pad[4];
    Fn133Node *head;
    Fn133Node *cur;
} Fn133Entry;
extern Fn133Entry lbl_801F0278[];
extern u8 lbl_801FFDEA;
extern f32 lbl_802019E0, lbl_80201A04, lbl_80201A1C, lbl_80201A20;
extern s32 fn_80123EB0(u16, s32, s32, u8, s32);
extern void fn_80133748(Fn133Obj *, f32, f32, f32, f32, f32);
