// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { s32 next; u16 id; u16 kind; s32 o8; s32 oC; s32 o10; s32 o14; s32 o18; s32 o1C; } Fn8012EDCCInfo;
typedef struct { Fn8012EDCCInfo *info; s32 unk4; u8 *unk8; } Fn8012EDCCEntry;
extern Fn8012EDCCEntry lbl_801EF548[];
extern s16 lbl_801FFD88;
extern u8 lbl_801FFCC0;
extern s32 fn_80136FA4(s32);
extern u32 fn_80127B2C(s32, s32);
extern s32 fn_801280C8(u16, u8 *, u16);
extern void fn_8012EC40(void *, s32, s32, s32);
extern void fn_80137140(void);

s32 fn_8012EDCC(u8 *a0, u16 a1, s32 arg2, s32 a3, s32 a4) {
    Fn8012EDCCInfo *p;
    u8 *arg0 = a0;
    u16 arg1 = a1;
    s32 arg3 = a3;
    s32 arg4 = a4;
    Fn8012EDCCEntry *tbl = lbl_801EF548;
    if (lbl_801FFCC0 != 0 && lbl_801FFD88 < 0x80) {
        p = (Fn8012EDCCInfo *)arg0;
        while ((u32)p->next != 0xFFFFFFFF) {
            if (p->id == arg1) {
                u8 *q;
                u16 *t;
                s32 n = lbl_801FFD88;
                tbl[n].info = p;
                tbl[n].unk8 = arg0;
                tbl[n].unk4 = arg3;
                q = arg0 + p->oC;
                if (fn_80127B2C(arg3, fn_80136FA4(arg2)) != 0) {
                    fn_8012EC40(q, arg3, 1, 0);
                }
                fn_8012EC40(arg0 + p->o8, arg4, 0, 0);
                fn_8012EC40(arg0 + p->o10, arg4, 4, 0);
                fn_8012EC40(arg0 + p->o14, arg4, 2, 0);
                fn_8012EC40(arg0 + p->o18, arg4, 3, 0);
                if (p->kind == 1) {
                    t = (u16 *)(arg0 + p->o1C);
                    fn_801280C8(arg1, (u8 *)(t + 2), t[0]);
                }
                fn_80137140();
                ++lbl_801FFD88;
                return 1;
            }
            p = (Fn8012EDCCInfo *)(arg0 + p->next);
        }
    }
    return 0;
}
