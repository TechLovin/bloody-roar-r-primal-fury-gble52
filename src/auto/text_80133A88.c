/* Functions from 0x80133A88 to 0x80133CB4, found by decomp-toolkit. */
#include "common.h"

typedef struct Node80133A88 {
    struct Node80133A88 *next;
    f32 time;
    void *obj;
} Node80133A88;

typedef struct {
    u32 key;
    u32 unk4;
    Node80133A88 *head;
} Key80133A88;

typedef struct {
    char pad0[0x50];
    Key80133A88 keys[0x29];
    char pad1[0x550 - 0x50 - 0x29 * 0xC];
    Node80133A88 nodes[1];
} Tbl80133A88;

typedef struct {
    char pad[0x40];
    u32 id;
} Obj80133A88;

typedef struct Node80133B88 {
    struct Node80133B88 *next;
    f32 key;
    f32 a, b, c, d;
    void *obj;
} Node80133B88;

typedef struct {
    u32 key;
    Node80133B88 *head;
    u32 pad;
} Slot80133B88;

typedef struct {
    u8 pad0[0x50];
    Slot80133B88 slots[0x20];
    Node80133B88 nodes[0x20];
} Tbl80133B88;

extern Tbl80133A88 lbl_801F0228;
extern u8 lbl_801FFDEA;
extern u8 lbl_801FFDEB;
extern u8 lbl_801FFDEC;

void fn_80133A88(Obj80133A88 *obj, f32 time) {
    Tbl80133A88 *t = &lbl_801F0228;
    Key80133A88 *p = t->keys;
    Node80133A88 *cur;
    Node80133A88 *prev;
    Node80133A88 *n;
    int cnt = lbl_801FFDEA;
    int i;
    for (i = 0; i < cnt; p++, i++) {
        if (obj->id == p->key) {
            break;
        }
    }
    if (i == cnt) {
        t->keys[i].unk4 = 0;
        t->keys[i].head = NULL;
        t->keys[i].key = obj->id;
        lbl_801FFDEA++;
    }
    cur = t->keys[i].head;
    prev = NULL;
    while (cur != NULL) {
        if (cur->time > time) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) {
        t->keys[i].head = &t->nodes[lbl_801FFDEC];
    } else {
        prev->next = &t->nodes[lbl_801FFDEC];
    }
    n = &t->nodes[lbl_801FFDEC];
    n->next = cur;
    n->obj = obj;
    t->nodes[lbl_801FFDEC++].time = time;
}

s32 fn_80133B88(Obj80133A88 *arg0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    Tbl80133B88 *t = (Tbl80133B88 *)&lbl_801F0228;
    int i;
    u8 cnt = lbl_801FFDEA;
    u8 j;
    Node80133B88 *n, *p, *h;
    Slot80133B88 *q = t->slots;
    for (i = 0; i < cnt; q++, i++) {
        if (arg0->id == q->key) break;
    }
    if (i == cnt) {
        if (cnt == 0x20) return 0;
        t->slots[i].head = 0;
        t->slots[i].pad = 0;
        t->slots[i].key = arg0->id;
        lbl_801FFDEA++;
    }
    j = lbl_801FFDEB;
    if (j == 0x20) return 0;
    h = t->slots[i].head;
    p = h;
    if (p != 0) {
        for (; (n = p->next) != 0; p = n) {
            if (p->key < f1) break;
        }
        t->nodes[j].next = n;
        p->next = &t->nodes[j];
    } else {
        t->nodes[j].next = h;
        t->slots[i].head = &t->nodes[j];
    }
    t->nodes[lbl_801FFDEB].obj = arg0;
    t->nodes[lbl_801FFDEB].d = f5;
    t->nodes[lbl_801FFDEB].a = f2;
    t->nodes[lbl_801FFDEB].b = f3;
    t->nodes[lbl_801FFDEB].c = f4;
    t->nodes[lbl_801FFDEB++].key = f1;
    return 1;
}

