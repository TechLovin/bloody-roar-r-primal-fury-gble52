// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Fn133Sub { u8 pad[0x1c]; u8 unk_1C; } Fn133Sub;
typedef struct Fn133Obj {
    u8 pad0[8];
    Fn133Sub *unk_8;
    u8 pad1[4];
    u32 flags;
    u8 pad2[0x28];
    s32 unk_3C;
    u8 pad3[4];
    u16 unk_44;
    u8 unk_46;
    u8 pad4;
    u16 unk_48;
    f32 unk_4C;
} Fn133Obj;
typedef struct Fn133Node {
    struct Fn133Node *next;
    f32 f[5];
    Fn133Obj *obj;
} Fn133Node;
typedef struct Fn133Entry {
    u8 pad[4];
    Fn133Node *head;
    Fn133Node *cur;
} Fn133Entry;
extern Fn133Entry lbl_801F0278[];
extern u8 lbl_801FFDEA;
extern f32 lbl_802019E0, lbl_80201A04, lbl_80201A1C, lbl_80201A20;
extern s32 fn_80123EB0(u16, s32, s32, u8, s32);
extern void fn_80133748(Fn133Obj *, f32, f32, f32, f32, f32);

#pragma peephole off
void fn_80133CB4(void) {
    Fn133Entry *e = lbl_801F0278;
    s32 i;
    f32 a, b, c, d;
    b = lbl_802019E0;
    a = lbl_80201A04;
    c = lbl_80201A20;
    d = lbl_80201A1C;
    for (i = 0; i < lbl_801FFDEA; e++, i++) {
        Fn133Node *n;
        for (n = e->head; n != NULL; n = n->next) {
            Fn133Obj *o;
            u32 r;
            if (e->cur != NULL) {
                f32 diff = n->f[0] - e->cur->f[0];
                if (diff <= d) continue;
                if (diff <= c) {
                    if (++n->obj->unk_48 < 0x14) continue;
                } else {
                    n->obj->unk_48 = 0;
                }
            }
            o = n->obj;
            if (o->unk_8 != NULL && o->unk_8->unk_1C == 0xFF) goto blk;
            {
                u8 v;
                if (o->unk_8 != NULL) v = o->unk_8->unk_1C;
                else v = o->unk_46;
                r = fn_80123EB0(o->unk_44, 0x7F, 0x40, v, (o->flags & 0x10) != 0);
                o->unk_3C = r;
            }
            if (r + 0x10000 == 0xFFFF) {
blk:
                if (!(o->flags & 2)) {
                    o->flags |= 0x40000;
                    o->flags &= ~0x20000;
                }
            } else {
                if (!(o->flags & 0x20)) {
                    o->flags |= 0x100000;
                    o->unk_4C = b;
                } else {
                    o->unk_4C = a;
                }
                fn_80133748(o, n->f[0], n->f[1], n->f[2], n->f[3], n->f[4]);
                o->flags &= ~0x20000;
                if (e->cur != NULL) e->cur = e->cur->next;
            }
        }
    }
}
#pragma peephole reset
