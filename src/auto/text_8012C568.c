// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot Slot;
struct Slot {
    u8 p00[0x34];
    u8 *unk34;
    u8 *unk38;
    Slot *unk3C;
    Slot *unk40;
    u8 p44[8];
    s32 unk4C;
    u8 p50[0x3C];
    u8 unk8C;
    u8 unk8D;
    u8 p8E[0x0A];
    s32 unk98;
    s32 unk9C;
    u8 pA0[0x4C];
    s32 unkEC;
    s32 unkF0;
    u32 unkF4;
    u8 pF8[8];
    s16 unk100;
    s16 unk102;
    u8 p104[4];
    s32 unk108;
    u8 p10C[2];
    s16 unk10E;
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 p11C;
    u8 unk11D;
    u8 p11E[0x12];
    s16 unk130;
    u8 unk132;
    u8 unk133;
    u8 p134[0xD8];
    u8 unk20C;
    u8 unk20D;
    u8 unk20E;
    u8 unk20F;
    u8 unk210;
    u8 unk211;
    u8 unk212;
    u8 unk213;
    u8 unk214;
    u8 p215[0x1DB];
    u8 unk3F0;
    u8 unk3F1;
    u8 unk3F2;
};
extern u8 *fn_80128908();
extern u16 fn_80124EB0(u8, u8);
extern void fn_8012C288(Slot *, int);
extern void fn_8012CA0C(Slot *);
extern s32 fn_8012CD74(Slot *, u8);
extern void fn_8012CFA0(Slot *, u8);
extern u32 fn_8012D130(u8, s32, s16, u8);
extern void fn_8012D578(Slot *);
extern void fn_80134C24(u8, int, int);
extern void fn_80134FF0(u8, int);
extern u32 fn_80136468(u8);
extern void fn_801366CC(u8);
extern Slot *lbl_801FFCE8;
extern Slot *lbl_801FFD54;

s32 fn_8012C568(s16 arg0, u8 arg1, s32 arg2, s16 arg3, u8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg_sp8, u8 arg_spC, u16 arg_sp10, u16 arg_sp14, u8 arg_sp18, u8 arg_sp1C, u8 arg_sp20, u32 arg_sp24) {
    u8 *base;
    s32 flag;
    u32 id;
    Slot *s;
    s32 r;
    base = fn_80128908();
    if (base != 0) {
        flag = arg4 & 0x80;
        if (flag == 0) {
            u16 t = fn_80124EB0(arg_sp8, arg7);
            if (t != 0xFFFF) arg1 = (u8)t;
        }
        id = fn_8012D130(arg1, arg2, arg3, flag ? 1 : 0);
        if (id + 0x10000 != 0xFFFF) {
            s = (Slot *)((u8 *)lbl_801FFCE8 + id * 0x408);
            fn_8012CA0C(s);
            if (s->unk4C != 2) {
                if (s->unk4C == 0) {
                    if (s->unk40 == 0) lbl_801FFD54 = s->unk3C;
                    else s->unk40->unk3C = s->unk3C;
                    if (s->unk3C != 0) s->unk3C->unk40 = s->unk40;
                }
                fn_8012C288(s, 1);
                s->unk4C = 2;
            }
            s->unk118 = (s->unk118 & 0x10) | 2;
            s->unk114 = s->unk114 & 0;
            if (fn_80136468(id)) s->unk118 |= 1;
            s->unk9C = 0;
            s->unk98 = 0;
            if (flag != 0) {
                s->unk11D = 1;
                arg4 &= 0x7F;
                fn_80134C24(id, 0xFF, 1);
                fn_80134FF0(id, 0xFF);
                s->unk20E = id;
                s->unk20F = 0xFF;
                s->unk210 = 0;
            } else {
                s->unk11D = 0;
                s->unk20E = arg7;
                s->unk20F = arg_sp8;
                s->unk210 = arg_spC;
            }
            s->unk102 = arg0;
            s->unk100 = arg3;
            s->unk110 = 0x75300000;
            s->unk10E = 0x400;
            s->unk34 = base;
            s->unk38 = base + arg_sp10 * 8;
            s->unk133 = arg4;
            s->unk130 = arg4;
            s->unk132 = 0;
            s->unk20C = arg5;
            s->unk20D = arg6;
            s->unk211 = arg_sp14;
            s->unk8C = 0;
            s->unk8D = 0;
            s->unkEC = -1;
            s->unkF0 = -1;
            s->unk108 = -1;
            s->unk212 = arg_sp1C;
            s->unk213 = arg_sp20;
            s->unk214 = (arg_sp24 == 0);
            s->unk3F2 = 0;
            s->unk3F1 = 0;
            s->unk3F0 = 0;
            s->unkF4 = id | ((arg4 << 8) & 0xFF00) | (arg0 << 16);
            fn_8012CFA0(s, arg1);
            r = fn_8012CD74(s, arg_sp18);
            if (r + 0x10000 != 0xFFFF) {
                if (s->unk4C != 0) {
                    fn_8012C288(s, 0);
                    s->unk3C = lbl_801FFD54;
                    if (lbl_801FFD54 != 0) lbl_801FFD54->unk40 = s;
                    s->unk40 = 0;
                    lbl_801FFD54 = s;
                    s->unk4C = 0;
                }
                return r;
            }
            if (fn_80136468(id)) fn_801366CC(id);
            fn_8012D578(s);
        }
    }
    return -1;
}
