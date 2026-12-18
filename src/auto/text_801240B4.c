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

s32 fn_801240B4(s32 a, s32 b) {
    s32 ret = 0;
    u32 i = fn_8012CE70();
    while (i != -1) {
        Ent *e = &lbl_801FFCE8[(u8)i];
        if (i != e->id) break;
        if (e->flags & 2) {
            fn_8013452C(a, e->b20F, b);
        } else {
            fn_8013452C(a, e->b122, b);
        }
        ret = 1;
        i = e->next;
    }
    return ret;
}
