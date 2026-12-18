/* Functions from 0x8012CD60 to 0x8012CFA0, found by decomp-toolkit. */
#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 key;
    s32 val;
} Node;

extern u32 lbl_801FFD70;
extern Node *lbl_801FFD74;
extern Node *lbl_801FFD78;
extern u16 lbl_801FFD7C;
extern u8 lbl_801EE588[];

typedef struct Ent {
    u8 prev;
    u8 next;
    u16 state;
} Ent;

typedef struct Link {
    u16 prev;
    u16 next;
} Link;

typedef struct Tbl {
    u8 unk_0[0x8C0];
    Ent ent[64];
    u8 head[0x100];
    Link link[64];
} Tbl;

s32 fn_8012CD60(void *arg0) {
    M2C_FIELD(arg0, void **, 0xFC) = (void *) M2C_FIELD(arg0, void **, 0xF8);
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8);
}

s32 fn_8012CD74(void *arg0, u32 flag) {
    register unsigned long id;
    register Node *cur;
    register Node *prev;
    Node *n;
    do { id = lbl_801FFD70++; } while (id == -1);
    prev = NULL;
    cur = lbl_801FFD74;
    while (cur != NULL) {
        if (cur->key > id) {
            break;
        }
        if (cur->key == id) {
            do { id = lbl_801FFD70++; } while (id == -1);
        }
        prev = cur;
        cur = cur->next;
    }
    if ((n = lbl_801FFD78) == NULL) {
        return -1;
    }
    if ((lbl_801FFD78 = lbl_801FFD78->next) != NULL) {
        lbl_801FFD78->prev = NULL;
    }
    if (prev == NULL) {
        lbl_801FFD74 = n;
    } else {
        prev->next = n;
    }
    n->prev = prev;
    n->next = cur;
    if (cur != NULL) {
        cur->prev = n;
    }
    n->key = id;
    n->val = M2C_FIELD(arg0, s32 *, (u32)0xF4);
    M2C_FIELD(arg0, Node **, 0xFC) = flag ? n : NULL;
    M2C_FIELD(arg0, Node **, 0xF8) = n;
    if (flag) {
        return id;
    }
    return M2C_FIELD(arg0, s32 *, 0xF4);
}

s32 fn_8012CE70(u32 key) {
    Node *n;
    if (key != -1) {
        n = lbl_801FFD74;
        while (n != NULL) {
            if (n->key == key) {
                goto found;
            }
            if (key < n->key) {
                break;
            }
            n = n->next;
        }
        n = NULL;
found:
        if (n != NULL) {
            return n->val;
        }
    }
    return -1;
}

void fn_8012CEC0(void *arg0) {
    Tbl *t = (Tbl *) lbl_801EE588;
    Ent *e = &t->ent[M2C_FIELD(arg0, u32 *, 0xF4) & 0xFF];
    Link *l;
    if (e->state != 1) {
        return;
    }
    if (e->prev != 0xFF) {
        t->ent[e->prev].next = e->next;
    } else {
        t->head[M2C_FIELD(arg0, u8 *, 0x10C)] = e->next;
    }
    if (e->next != 0xFF) {
        t->ent[e->next].prev = e->prev;
    } else if (e->prev == 0xFF) {
        l = &t->link[M2C_FIELD(arg0, u8 *, 0x10C)];
        if (l->next != 0xFFFF) {
            t->link[l->next].prev = l->prev;
        } else {
            lbl_801FFD7C = l->prev;
        }
        if (l->prev != 0xFFFF) {
            t->link[l->prev].next = l->next;
        }
    }
    e->state = 0;
}

