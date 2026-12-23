// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent {
    u8 pad0[0xEC];
    u32 next;
    u32 pad_F0;
    u32 id;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
    u8 pad11C[0x122 - 0x11C];
    u8 b122;
    u8 pad123[0x20F - 0x123];
    u8 b20F;
    u8 pad210[0x408 - 0x210];
} Ent;
extern Ent *lbl_801FFCE8;
extern u32 fn_8012CE70(void);
extern void fn_8013452C(s32, u8, s32);

s32 fn_801240B4(s32 unused, s32 a, s32 b) {
    s32 ret = 0;
    u32 i = fn_8012CE70();
    while (i != -1) {
        s32 off = (u8)i * 0x408;
        u8 *e;
        if (i == *(u32 *)((u8 *)lbl_801FFCE8 + off + 0xF4)) {
            e = (u8 *)lbl_801FFCE8 + off;
            if (*(u64 *)(e + 0x114) & 2) {
                fn_8013452C(a, *(u8 *)(e + 0x20F), b);
            } else {
                fn_8013452C(a, *(u8 *)(e + 0x122), b);
            }
            ret = 1;
            i = *(u32 *)((u8 *)lbl_801FFCE8 + off + 0xEC);
        } else {
            return ret;
        }
    }
    return ret;
}
