// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
extern u16 lbl_801FFD7C;
extern u8 lbl_801EE588[];
void fn_8012CEC0(void *);
void fn_80136490(s32, s32, s32);

typedef struct Ent { u8 prev; u8 next; u16 state; } Ent;
typedef struct Link { u16 prev; u16 next; } Link;
typedef struct Tbl {
    u8 unk_0[0x8C0];
    Ent ent[64];
    u8 head[0x100];
    Link link[64];
} Tbl;

typedef struct Obj {
    u8 unk_0[0xF4];
    u32 id;
    u8 unk_F8[0x14];
    u8 slot;
    u8 unk_10D[3];
    u32 word;
} Obj;

void fn_8012CFA0(void *arg0, u8 arg1) {
    Tbl *t = (Tbl *) lbl_801EE588;
    u32 raw = M2C_FIELD(arg0, u32 *, 0xF4);
    u8 id = raw;
    Ent *e = &t->ent[id];
    u16 cur;
    u16 p;
    u8 nx;
    if (e->state == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x10C) == arg1) {
            return;
        }
        fn_8012CEC0(arg0);
    }
    e->state = 1;
    e->prev = 0xFF;
    nx = t->head[arg1];
    e->next = nx;
    if (nx != 0xFF) {
        t->ent[t->head[arg1]].prev = raw;
    } else if (lbl_801FFD7C != 0xFFFF) {
        if (arg1 >= lbl_801FFD7C) {
            cur = lbl_801FFD7C;
            while (cur != 0xFFFF && cur <= arg1) {
                p = cur;
                cur = t->link[cur].prev;
            }
            t->link[p].prev = arg1;
            t->link[arg1].next = p;
            t->link[arg1].prev = cur;
            if (cur != 0xFFFF) {
                t->link[cur].next = arg1;
            }
        } else {
            t->link[arg1].prev = lbl_801FFD7C;
            t->link[arg1].next = 0xFFFF;
            t->link[lbl_801FFD7C].next = arg1;
            lbl_801FFD7C = arg1;
        }
    } else {
        t->link[arg1].prev = 0xFFFF;
        t->link[arg1].next = 0xFFFF;
        lbl_801FFD7C = arg1;
    }
    t->head[arg1] = id;
    M2C_FIELD(arg0, u8 *, 0x10C) = arg1;
    fn_80136490(M2C_FIELD(arg0, u32 *, 0xF4) & 0xFF, (M2C_FIELD(arg0, u32 *, 0x110) >> 15 & 0xFFFFFF) | (arg1 << 24), M2C_FIELD(arg0, u32 *, 0xF4));
}
