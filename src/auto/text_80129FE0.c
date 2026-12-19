// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Msg {
    u32 a;
    u32 b;
} Msg;

typedef struct Ch {
    u8 unk_0[0x121];
    u8 unk_121;
    u8 unk_122;
    u8 unk_123[0xD];
    u16 val;
    s8 unk_132;
} Ch;

u16 fn_801360B0(void);
s32 fn_8012DEF4(void *);
void fn_801351EC(u8, u8, u8);
void fn_80128DD0(void *, void *);

void fn_80129FE0(Ch *arg0, Msg *arg1) {
    s32 x;
    u8 t;
    u8 lo, hi;
    if (((arg1->b >> 8) & 0xFF) == 0) {
        hi = arg1->a >> 24;
        lo = arg1->a >> 8;
        if (lo > (u8) (arg1->a >> 24)) {
            t = lo;
            lo = hi;
            hi = t;
        }
    } else {
        s32 v;
        s32 c = arg0->val + (arg1->a >> 24);
        s32 a = arg0->val - ((arg1->a >> 8) & 0xFF);
        if (a < 0) {
            v = 0;
        } else if (a > 0x7F) {
            v = 0x7F;
        } else {
            v = a;
        }
        lo = v;
        if (c < 0) {
            v = 0;
        } else if (c > 0x7F) {
            v = 0x7F;
        } else {
            v = c;
        }
        hi = v;
    }
    if ((u8) arg1->b != 0) {
        x = (fn_801360B0() % 201) - 100;
    } else {
        x = (arg1->a >> 16) & 0xFF;
    }
    arg1->a = (u8) x << 16 | 0x19 | (lo + fn_801360B0() % (hi - lo + 1)) << 8;
    arg1->b = 0;
    arg0->val = (arg1->a >> 8) & 0x7F;
    arg0->unk_132 = arg1->a >> 16;
    if ((u32) fn_8012DEF4(arg0) != 0) {
        fn_801351EC(arg0->unk_121, arg0->unk_122, arg0->val);
    }
    arg1->a = 4;
    fn_80128DD0(arg0, arg1);
}
