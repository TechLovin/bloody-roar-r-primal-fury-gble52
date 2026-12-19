/* Functions from 0x8011FEF4 to 0x80120190, found by decomp-toolkit. */
#include "common.h"
typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
extern HNode *lbl_801FFCB8;
extern HNode *lbl_801FFCBC;
extern char lbl_801D3DD8[];
extern char lbl_801D51D8[];
typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; } HEnt;

static inline s32 findHandle(u32 h) {
    u32 k = h & 0x7FFFFFFF;
    HNode *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    return -1;
}

void fn_8011FEF4(u32 arg0, s16 arg1) {
    char *tbl = lbl_801D3DD8;
    s32 h = findHandle(arg0);
    char *base;
    if (!(h & 0x80000000)) {
        base = tbl + h * 0x1868;
        *(s16 *)(base + 0x291A) = arg1;
        *(s16 *)(base + 0x2952) = arg1;
        *(s16 *)(base + 0x298A) = arg1;
        *(s16 *)(base + 0x29C2) = arg1;
        *(s16 *)(base + 0x29FA) = arg1;
        *(s16 *)(base + 0x2A32) = arg1;
        *(s16 *)(base + 0x2A6A) = arg1;
        *(s16 *)(base + 0x2AA2) = arg1;
        *(s16 *)(base + 0x2ADA) = arg1;
        *(s16 *)(base + 0x2B12) = arg1;
        *(s16 *)(base + 0x2B4A) = arg1;
        *(s16 *)(base + 0x2B82) = arg1;
        *(s16 *)(base + 0x2BBA) = arg1;
        *(s16 *)(base + 0x2BF2) = arg1;
        *(s16 *)(base + 0x2C2A) = arg1;
        *(s16 *)(base + 0x2C62) = arg1;
        return;
    }
    base = tbl + (h & 0x7FFFFFFF) * 0x1868;
    *(u8 *)(base + 0x22DA) |= 0x20;
    *(s16 *)(base + 0x22D8) = arg1;
}

void fn_8011FFD0(u32 arg0) {
    s32 h = findHandle(arg0);
    HEnt *e;
    HEnt *head;
    if (!(h & 0x80000000)) {
        e = (HEnt *)(lbl_801D51D8 + h * 0x1868);
        if (e->state != 2) return;
        if (e->prev != 0) e->prev->next = e->next;
        else lbl_801FFCB8 = (HNode *)e->next;
        if (e->next != 0) e->next->prev = e->prev;
        head = (HEnt *)lbl_801FFCBC;
        e->next = head;
        if (head != 0) ((HEnt *)lbl_801FFCBC)->prev = e;
        e->prev = 0;
        lbl_801FFCBC = (HNode *)e;
        e->state = 1;
        return;
    }
    lbl_801D51D8[(h & 0x7FFFFFFF) * 0x1868 + 0xEDA] &= ~8;
}

void fn_801200DC(u32 arg0, s32 arg1, s32 arg2) {
    char *tbl = lbl_801D3DD8;
    s32 h = findHandle(arg0);
    char *base;
    if ((u32)(h + 0x10000) == 0xFFFF) return;
    if (!(h & 0x80000000)) {
        base = tbl + h * 0x1868;
        *(s32 *)(base + 0x151C) = arg1;
        *(s32 *)(base + 0x1520) = arg2;
        return;
    }
    base = tbl + (h & 0x7FFFFFFF) * 0x1868;
    *(u8 *)(base + 0x22DA) |= 0x10;
    *(s32 *)(base + 0x22D0) = arg1;
    *(s32 *)(base + 0x22D4) = arg2;
}
