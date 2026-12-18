/* Functions from 0x8011ED8C to 0x8011EEF4, found by decomp-toolkit. */
#include "common.h"
typedef struct N { struct N *next; struct N *prev; u32 u8_; u32 id; } N;
typedef struct H { char pad[0xE6C]; N *head; } H;
extern H *lbl_801FFCA0;
extern N *lbl_801FFCA4;
extern u32 lbl_801FFCB0;
extern N *lbl_801FFCB8;
extern N *lbl_801FFCBC;
extern char lbl_801D51D8[];

void fn_8011ED8C(N *n) {
    N *h;
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        lbl_801FFCA0->head = n->next;
    }
    h = lbl_801FFCA4;
    n->next = h;
    if (h != 0) {
        lbl_801FFCA4->prev = n;
    }
    n->prev = 0;
    lbl_801FFCA4 = n;
}

u32 fn_8011EDEC(s32 arg0) {
    u32 id;
    u32 cur;
    N *b;
    N *a;
    N *p;
    do {
        a = lbl_801FFCBC;
        b = lbl_801FFCB8;
        cur = lbl_801FFCB0;
        p = a;
        lbl_801FFCB0 = cur + 1;
        id = cur;
        lbl_801FFCB0 &= 0x7FFFFFFF;
        for (; p != 0; p = p->next) {
            if (p->id == id) { id = -1; break; }
        }
        for (p = b; p != 0; p = p->next) {
            if (p->id == id) { id = -1; break; }
        }
    } while (id == -1);
    *(u32 *)(lbl_801D51D8 + arg0 * 0x1868 + 0xC) = id;
    return id;
}

s32 fn_8011EE88(u32 arg0) {
    N *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == (arg0 & 0x7FFFFFFF)) return *((u8 *)p + 9) | (arg0 & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == (arg0 & 0x7FFFFFFF)) return *((u8 *)p + 9) | (arg0 & 0x80000000);
    }
    return -1;
}

