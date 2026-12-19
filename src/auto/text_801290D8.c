// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma pack(push, 4)
typedef struct { u8 pad0[0x34]; s32 unk34; s32 unk38; u8 pad3C[0x6E]; u16 unkAA; u8 padAC[0x48]; u32 unkF4; u8 padF8[0x1C]; u64 unk114; } Obj_801290D8;
#pragma pack(pop)
typedef struct { u32 flags; u32 val; } Arg_801290D8;
typedef struct { u32 : 7; u32 f7 : 1; u32 : 7; u32 f15 : 1; u32 : 7; u32 f23 : 1; u32 : 8; u32 val; } Flags_801290D8;
u16 fn_801360B0(void);
u32 fn_80136468(u8);

void fn_801290D8(Obj_801290D8 *obj, Arg_801290D8 *arg) {
    u16 t;
    u32 flags;
    if (obj->unkAA == 0) {
        if ((arg->flags >> 16) & 1) {
            obj->unkAA = fn_801360B0() % (s32)(arg->val >> 16);
        } else {
            obj->unkAA = arg->val >> 16;
        }
        if (obj->unkAA != 0xFFFF) {
            obj->unkAA++;
            goto dec;
        }
    } else if (obj->unkAA != 0xFFFF) {
dec:
        t = obj->unkAA - 1;
        obj->unkAA = t;
        if (t == 0) {
            return;
        }
    }
    flags = arg->flags;
    if (((flags >> 8) & 1) && (obj->unk114 & 0x10000000008ULL) == 8) {
        obj->unkAA = 0;
        return;
    }
    if (((flags >> 24) & 1) && (obj->unk114 & 0x20) == 0 && fn_80136468(obj->unkF4) == 0) {
        obj->unkAA = 0;
        return;
    }
    obj->unk38 = obj->unk34 + ((arg->val & 0xFFFF) << 3);
}
