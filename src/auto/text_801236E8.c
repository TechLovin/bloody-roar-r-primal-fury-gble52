// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Fn801236E8Obj {
    u8 pad0[0x34]; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x114 - 0xA9]; u64 flags;
    u8 pad11C[0x11F - 0x11C]; u8 unk11F;
    u8 pad120[0x1E0 - 0x120]; u8 unk1E0[0x38];
    u32 unk218;
} Fn801236E8Obj;
extern Fn801236E8Obj *lbl_801FFCE8;
u32 fn_80136468();
u16 fn_80135934(Fn801236E8Obj *);
void fn_8012C0D8(Fn801236E8Obj *, u32);
u32 fn_8012E768(void *);
void fn_801368B8(s32, u8);
void fn_801368F4(s32);
