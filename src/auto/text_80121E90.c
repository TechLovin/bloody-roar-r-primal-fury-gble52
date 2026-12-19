// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma pack(push, 4)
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
#pragma pack(pop)
typedef struct T1E90 { u8 pad[0x210]; u8 cnt; } T1E90;
extern T1E90 lbl_801E19D8;
extern E1E90 *lbl_801FFCE8;
extern u32 fn_80136468(u32);
extern void fn_8012CA0C(void *, s32);
extern s32 fn_8012CD74(void *, s32, s32);
extern void fn_8012DF70(void *);
extern void fn_801351EC(u8, u8, u8);

s32 fn_80121E90(u8 arg0, u8 arg1, u8 arg2) {
    u32 i = 0;
    u32 off = i * 0x408;
    E1E90 *e = lbl_801FFCE8;
    E1E90 *found;
    s32 res = -1;
    s32 prev;
    while (i < lbl_801E19D8.cnt) {
        if ((u32)(e->f4 + 0x10000) != 0xFFFF && e->b121 == arg1 && e->b122 == arg2) {
            u64 fl = e->flags;
            if ((fl & 0x10) != 0 && (fl & 0x100000008ULL) != 0x100000008ULL && fn_80136468(i) != 0) {
                found = e;
                e->w13c = (e->h130 << 16) + ((e->s132 << 16) / 100);
                e->b134 = e->h130;
                e->h130 = arg0 + ((u8)e->h130 - e->b133);
                e->b133 = arg0;
                e->s132 = 0;
                e->w140 = 0;
                e->flags |= 0x20000;
                fn_8012CA0C((u8 *)lbl_801FFCE8 + off, 0);
                if ((u32)(res + 0x10000) == 0xFFFF) {
                    e->ec = -1;
                    e->f0 = -1;
                    prev = e->f4;
                    res = fn_8012CD74((u8 *)lbl_801FFCE8 + off, 1, 0);
                } else {
                    ((E1E90 *)((u8 *)lbl_801FFCE8))[(u8)prev].ec = e->f4;
                    e->f0 = prev;
                    prev = e->f4;
                    fn_8012CD74((u8 *)lbl_801FFCE8 + off, 0, 0);
                }
            }
        }
        off += 0x408;
        i++;
        e++;
    }
    if ((u32)(res + 0x10000) != 0xFFFF) {
        fn_8012DF70(found);
        fn_801351EC(found->b121, found->b122, (u8)found->h130);
    }
    return res;
}
