// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct E1E90 {
    u8 pad0[0xEC];
    s32 ec;
    s32 f0;
    s32 f4;
    u8 pad1[0x114 - 0xF8];
    u64 flags;
    u8 pad2[0x121 - 0x11C];
    u8 b121;
    u8 b122;
    u8 pad3[0x130 - 0x123];
    u16 h130;
    s8 s132;
    u8 b133;
    u8 b134;
    u8 pad4[0x13C - 0x135];
    s32 w13c;
    s32 w140;
    u8 pad5[0x408 - 0x144];
} E1E90;
typedef struct T1E90 { u8 pad[0x210]; u8 cnt; } T1E90;
extern T1E90 lbl_801E19D8;
extern E1E90 *lbl_801FFCE8;
extern u32 fn_80136468(u32);
extern void fn_8012CA0C(void *, s32);
extern s32 fn_8012CD74(void *, s32, s32);
extern void fn_8012DF70(void *);
extern void fn_801351EC(u8, u8, u8);
