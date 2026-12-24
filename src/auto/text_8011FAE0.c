// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
typedef struct LNode { struct LNode *next; u32 pad4; s32 id; } LNode;
typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 pad9[0xE64 - 9]; LNode *lists[2]; LNode *list2; u8 padE70[0xEDA - 0xE70]; u8 flagsEDA; } HEnt;
extern HNode *lbl_801FFCB8;
extern HNode *lbl_801FFCBC;
extern char lbl_801D51D8[];
extern void fn_8012DB94(s32);
extern void fn_8011E9C0(HEnt *);

void fn_8011FAE0(u32 arg0) {
    u32 k = arg0 & 0x7FFFFFFF;
    HNode *p;
    s32 h;
    u32 i;
    LNode *n;
    HEnt *q;
    HEnt *e;
    LNode *m;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == k) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == k) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    h = -1;
found:
    if ((u32)(h + 0x10000) == 0xFFFF) return;
    if (!(h & 0x80000000)) {
        e = (HEnt *)(lbl_801D51D8 + h * 0x1868);
        if (e->state != 1) return;
        if (e->prev != 0) e->prev->next = e->next;
        else lbl_801FFCBC = (HNode *)e->next;
        if (e->next != 0) e->next->prev = e->prev;
        if ((e->next = (HEnt *)lbl_801FFCB8) != 0) ((HEnt *)lbl_801FFCB8)->prev = e;
        e->prev = (HEnt *)(i = 0);
        q = e;
        lbl_801FFCB8 = (HNode *)e;
        e->state = 2;
        for (; i < 2; i++) {
            for (n = *(LNode **)((char *)q + 0xE64); n != 0; n = n->next) fn_8012DB94(n->id);
            q = (HEnt *)((char *)q + 4);
        }
        for (m = e->list2; m != 0; m = m->next) fn_8012DB94(m->id);
        fn_8011E9C0(e);
        return;
    }
    e = (HEnt *)(lbl_801D51D8 + (h & 0x7FFFFFFF) * 0x1868);
    if (e->state != 0) e->flagsEDA |= 8;
}
