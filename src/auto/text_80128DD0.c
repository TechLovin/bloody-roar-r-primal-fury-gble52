// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma pack(push, 4)
typedef struct { u8 pad0[0x90]; u64 unk90; u64 unk98; u64 unkA0; u8 padA8[0x4C]; u32 unkF4; u8 padF8[0x1C]; u64 unk114; } Obj_80128DD0;
#pragma pack(pop)
typedef struct { u32 flags; u32 val; } Arg_80128DD0;

extern u64 lbl_801FFD60;
extern void fn_8012C1E4(void *);
extern void fn_8012C46C(void *, int);
extern u16 fn_801360B0(void);
extern void fn_801361D4(u32 *);
extern void fn_801361E4(u32 *, void *);
extern u32 fn_80136468(u8);
s32 fn_80128DD0(Obj_80128DD0 *obj, Arg_80128DD0 *arg) {
    u32 sp10;
    u32 isAbs;
    if ((sp10 = arg->val >> 16) != 0) {
        if ((arg->flags >> 8) & 1) {
            if ((obj->unk114 & 8) != 0) {
                if ((obj->unk114 & 0x10000000000ULL) == 0) {
                    return 0;
                }
                obj->unk114 |= 0x40000000000ULL;
            }
            obj->unk114 |= 4;
        } else {
            obj->unk114 &= ~4ULL;
        }
        if ((arg->flags >> 24) & 1) {
            if ((obj->unk114 & 0x20) == 0 && fn_80136468(obj->unkF4) == 0) {
                return 0;
            }
            obj->unk114 |= 0x40000;
        } else {
            obj->unk114 &= ~0x40000ULL;
        }
        if ((arg->flags >> 16) & 1) {
            sp10 = fn_801360B0() % sp10;
        }
        if (sp10 != 0xFFFF) {
            if ((isAbs = ((arg->val >> 8) & 1) != 0) != 0) {
                fn_801361D4(&sp10);
            } else {
                fn_801361E4(&sp10, obj);
            }
            if (isAbs) {
                if (arg->val & 1) {
                    obj->unk98 = obj->unk90 + sp10;
                } else {
                    obj->unk98 = lbl_801FFD60 + sp10;
                }
            } else if (arg->val & 1) {
                obj->unk98 = sp10;
            } else {
                obj->unk98 = obj->unkA0 + sp10;
            }
            if (obj->unk98 <= lbl_801FFD60) {
                obj->unkA0 = obj->unk98;
                obj->unk98 = 0;
            }
        } else {
            obj->unk98 = ~0ULL;
        }
        if (obj->unk98 != 0) {
            if (obj->unk98 != ~0ULL) {
                fn_8012C1E4(obj);
            }
            fn_8012C46C(obj, 1);
            return 1;
        }
    }
    return 0;
}
