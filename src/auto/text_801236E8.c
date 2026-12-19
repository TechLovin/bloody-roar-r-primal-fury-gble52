// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma pack(push, 1)
typedef struct Fn801236E8Obj {
    u8 pad0[0x34]; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x114 - 0xA9]; u64 flags;
    u8 pad11C[0x11F - 0x11C]; u8 unk11F;
    u8 pad120[0x1E0 - 0x120]; u8 unk1E0[0x38];
    u32 unk218;
    u8 pad21C[0x408 - 0x21C];
} Fn801236E8Obj;
#pragma pack(pop)
extern Fn801236E8Obj *lbl_801FFCE8;
u32 fn_80136468();
u16 fn_80135934(Fn801236E8Obj *);
void fn_8012C0D8(Fn801236E8Obj *, u32);
u32 fn_8012E768(void *);
void fn_801368B8(s32, u8);
void fn_801368F4(s32);

void fn_801236E8(s32 arg0) {
    Fn801236E8Obj *p = (Fn801236E8Obj *)((u8 *)lbl_801FFCE8 + arg0 * 0x408);
    if (fn_80136468() != 0 || p->unk34 != 0) {
        fn_8012C0D8(p, (u32)(0x1F80 - fn_80135934(p)) >> 31);
        if ((p->flags & 0x20) != 0) {
            p->flags &= ~0x20ULL;
            p->flags |= 0x10;
            fn_801368B8(arg0, p->unk11F);
        }
        if ((p->flags & 0x10000000090ULL) == 0x90) {
            p->flags &= ~0x90ULL;
            fn_801368F4(arg0);
            if ((p->flags & 0x200) != 0 && fn_8012E768(p->unk1E0) != 0) {
                p->flags &= ~0x200ULL;
            }
        }
    }
    if (p->unkA8 != 0) {
        p->unkA8 = 0;
        p->unk218 = 0x1FFF;
    }
}
