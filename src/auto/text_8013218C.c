/* Functions from 0x8013218C to 0x80132318, found by decomp-toolkit. */
#include "common.h"
typedef struct Obj {
    u8 pad0[0xC];
    struct Obj *next;
    struct Obj *prev;
    u8 pad14[0xE8 - 0x14];
    u8 active;
    u8 padE9;
    u8 idx;
} Obj;

typedef struct Head {
    u8 pad[0x48];
    Obj *first;
    u8 pad2[0xBC - 0x4C];
} Head;
extern Head lbl_801EFB48[];

typedef struct Ent {
    u8 a;
    u8 pad1;
    u16 r;
    u16 g;
    u16 b;
    u8 *src;
} Ent;

typedef struct Buf {
    u8 pad0[0x52];
    u8 count;
    u8 pad53[5];
    Ent e[7];
} Buf;

void fn_8013218C(Obj *o) {
    if (o->active != 0) {
        if (o->prev != 0) {
            o->prev->next = o->next;
        } else {
            lbl_801EFB48[o->idx].first = o->next;
        }
        if (o->next != 0) {
            o->next->prev = o->prev;
        }
        o->active = 0;
    }
}
