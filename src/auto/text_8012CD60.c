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
    u32 id;
    Node *cur;
    Node *prev;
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
    n = lbl_801FFD78;
    if (n == NULL) {
        return -1;
    }
    if ((lbl_801FFD78 = n->next) != NULL) {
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
    n->val = M2C_FIELD(arg0, s32 *, 0xF4);
    M2C_FIELD(arg0, Node **, 0xFC) = flag ? n : NULL;
    M2C_FIELD(arg0, Node **, 0xF8) = n;
    if (flag != 0) {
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
            if (n->key > key) {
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
    u8 *e = lbl_801EE588 + ((M2C_FIELD(arg0, u32 *, 0xF4) & 0xFF) << 2);
    u8 *p = e + 0x8C0;
    u8 *base = lbl_801EE588;
    if (*(u16 *)(e + 0x8C2) != 1) {
        return;
    }
    if (p[0] != 0xFF) {
        base[p[0] * 4 + 0x8C1] = p[1];
    } else {
        base[M2C_FIELD(arg0, u8 *, 0x10C) + 0x9C0] = p[1];
    }
    if (p[1] != 0xFF) {
        base[p[1] * 4 + 0x8C0] = p[0];
    } else if (p[0] == 0xFF) {
        u8 *q = base + (M2C_FIELD(arg0, u8 *, 0x10C) << 2);
        u16 *r = (u16 *)(q + 0xAC0);
        if (*(u16 *)(q + 0xAC2) != 0xFFFF) {
            *(u16 *)(base + *(u16 *)(q + 0xAC2) * 4 + 0xAC0) = r[0];
        } else {
            lbl_801FFD7C = r[0];
        }
        if (r[0] != 0xFFFF) {
            *(u16 *)(base + r[0] * 4 + 0xAC2) = r[1];
        }
    }
    *(u16 *)(p + 2) = 0;
}

