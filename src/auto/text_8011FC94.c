// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
typedef struct LNode { struct LNode *next; u32 pad4; s32 id; } LNode;
typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 pad9[0xE64 - 9]; LNode *lists[2]; LNode *list2; u8 padE70[0xEDC - 0xE70]; u32 flagsEDC; u8 padEE0[0x1868 - 0xEE0]; } HEnt;
typedef struct HTab { u8 pad[0x1400]; HEnt ents[1]; } HTab;
extern HNode *lbl_801FFCB8;
extern HNode *lbl_801FFCBC;
extern HEnt *lbl_801FFCB4;
extern char lbl_801D3DD8[];
extern void fn_8012DB94(s32);
extern void fn_8011E9C0(HEnt *);

void fn_8011FC94(u32 arg0) {
    u32 k = arg0 & 0x7FFFFFFF;
    HNode *p;
    s32 h;
    u32 i;
    LNode *n;
    HEnt *q;
    HEnt *e;
    LNode *m;
    s32 off;
    char *tbl = lbl_801D3DD8;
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
        off = h * 0x1868;
        e = (HEnt *)(tbl + off + 0x1400);
        switch (*(u8 *)(tbl + off + 0x1408)) {
        case 1:
            if (e->prev != 0) e->prev->next = e->next;
            else lbl_801FFCBC = (HNode *)e->next;
            q = e;
            for (i = 0; i < 2; i++) {
                for (n = q->lists[0]; n != 0; n = n->next) fn_8012DB94(n->id);
                q = (HEnt *)((char *)q + 4);
            }
            for (m = *(LNode **)(tbl + off + 0x226C); m != 0; m = m->next) fn_8012DB94(m->id);
            fn_8011E9C0(e);
            break;
        case 2:
            if (e->prev != 0) e->prev->next = e->next;
            else lbl_801FFCB8 = (HNode *)e->next;
            break;
        }
        if (e->next != 0) e->next->prev = e->prev;
        e->state = 0;
        if (lbl_801FFCB4 != 0) lbl_801FFCB4->prev = e;
        e->next = lbl_801FFCB4;
        e->prev = 0;
        lbl_801FFCB4 = e;
        return;
    }
    e = (HEnt *)(tbl + (h & 0x7FFFFFFF) * 0x1868 + 0x1400);
    if (*(u8 *)((char *)e + 8) != 0) e->flagsEDC = 0;
}
