/* 0x80161C7C-0x80162114. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
typedef struct Obj161F10 {
    u8 pad[0xC];
    u8 unkC;
    u8 a : 1;
    u8 b : 1;
    u8 c : 2;
    u8 rest : 4;
    s32 x10;
    s32 x14;
} Obj161F10;
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
void fn_801615F4(void *, int, void *);
void fn_80154378(void *, s32);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801615F4(void *a, int b, void *c);
void fn_80161C7C(Nd161 *n) {
    extern Fl161 lbl_801FC338[];
    extern u8 lbl_801FFFC8;
    extern Nd161 *lbl_801FFFF0;
    extern s32 lbl_801FFFF4;
    extern Nd161 *lbl_801FFFF8;
    extern Nd161 **lbl_80200000;
    extern Nd161 **lbl_80200004;
    Nd161 *q;
    Ty161 *t;
    s32 slot;
    u8 lvl = n->lvl;
    Ty161 *type = n->type;
    s32 idx = type->idx;
    s32 w = lbl_801FFFC8 + 1;
    if (lbl_80200004[idx + lvl * w] != NULL) {
        for (t = type; t != NULL; t = t->parent) {
            for (q = t->head; q != NULL; q = q->next0) {
                if (q->lvl == lvl) {
                    Nd161 **e = &lbl_80200004[idx + lvl * w];
                    if (*e == q) {
                        *e = n;
                    }
                    goto found;
                }
            }
        }
    } else {
        lbl_80200004[idx + lvl * w] = n;
    }
    slot = idx + lvl * (lbl_801FFFC8 + 1);
    do {
        q = lbl_80200004[slot];
        if (q != NULL) {
            goto found;
        }
        slot--;
    } while (idx-- != 0);
    n->next = lbl_80200000[lvl];
    lbl_80200000[lvl] = n;
    n->prev = NULL;
    goto done;
found:
    n->next = q->next;
    q->next = n;
    n->prev = q;
done:
    if (n->next != NULL) {
        n->next->prev = n;
    }
    n->next0 = type->head;
    type->head = n;
    if (lbl_801FC338[0].a) {
        if (n->prev == lbl_801FFFF8 && n->next == lbl_801FFFF0 && lvl == lbl_801FFFF4) {
            lbl_801FFFF0 = n;
        }
    }
}

void fn_80161DDC(Nd161 *n) {
    extern u8 lbl_801FC338[];
    extern u8 lbl_801FFFC8;
    extern Nd161 *lbl_801FFFF0;
    extern Nd161 **lbl_80200000;
    extern Nd161 **lbl_80200004;
    s32 idx = n->type->idx;
    u8 lvl = n->lvl;
    if (((lbl_801FC338[0] >> 7) & 1) && n == lbl_801FFFF0) {
        lbl_801FFFF0 = n->next;
    }
    if (n == lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)]) {
        Nd161 *p = n->prev;
        if (p != NULL && p->type->idx == idx) {
            lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)] = p;
        } else {
            lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)] = NULL;
        }
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_80200000[lvl] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
}

void fn_80161EA0(Nd161 *n) {
    Ty161 *t = n->type;
    Nd161 *p;
    fn_80161DDC(n);
    if (t->head == n) {
        t->head = n->next0;
    } else {
        p = t->head;
        while (p->next0 != n) p = p->next0;
        p->next0 = n->next0;
    }
}

void *fn_80161F10(s32 arg0, s32 arg1, u8 arg2) {
    extern char lbl_801A7C30[];
    extern char lbl_801FC30C[];
    extern u8 lbl_801FF3C8;
    extern u8 lbl_801FFFC8;
    extern void fn_80161C7C(void *, int);
    s32 pad[2];
    char *file = lbl_801A7C30;
    Obj161F10 *p = (Obj161F10 *)fn_80154220(lbl_801FC30C);
    if (p == NULL) {
        fn_801615F4(file, 0x1F, &lbl_801FF3C8);
    }
    if (arg2 > (&lbl_801FFFC8)[2]) {
        fn_801615F4(file, 0xD8, file + 0xC);
    }
    p->unkC = arg2;
    p->b = 0;
    p->a = p->b;
    p->c = 3;
    p->x10 = arg0;
    p->x14 = arg1;
    fn_80161C7C(p, 3);
    return p;
}

extern Fl161 lbl_801FC338[];
extern u8 lbl_801FC30C[];
extern Nd161 *lbl_801FFFF8;
void fn_80161FDC(Nd161 *n) {
    Ty161 *t;
    Nd161 *p;
    if (!lbl_801FC338[0].a && n == lbl_801FFFF8) {
        lbl_801FC338[0].c = 1;
        return;
    }
    t = n->type;
    fn_80161DDC(n);
    p = t->head;
    if (p == n) {
        t->head = n->next0;
    } else {
        while (p->next0 != n) p = p->next0;
        p->next0 = n->next0;
    }
    fn_80154378(lbl_801FC30C, (s32)n);
}

#pragma push
#pragma dont_inline on
void fn_8016208C(Ty161 *t) {
    Nd161 *p = t->head;
    Nd161 *next;
    for (; p != NULL; p = next) {
        next = p->next0;
        if (!lbl_801FC338[0].a && p == lbl_801FFFF8) {
            lbl_801FC338[0].c = 1;
        } else {
            fn_80161EA0(p);
            fn_80154378(lbl_801FC30C, (s32)p);
        }
    }
}
#pragma pop
