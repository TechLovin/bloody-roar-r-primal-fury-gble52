/* 0x80162114-0x80162874. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;

struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;
typedef struct Fl388 {
    u8 a:1;
    u8 b:1;
    u8 c:1;
    u8 d:1;
    u8 rest:4;
    u8 pad1[3];
    s32 x4;
    u8 x8;
    u8 x9;
    u8 padA[2];
    s32 xC;
} Fl388;

struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
typedef struct Q568 {
    u16 id;
    u8 idx;
    u8 b3;
    u8 pri;
    u8 pad5[3];
    struct Q568 *next;
    struct Q568 *prev;
    u8 pad10[8];
    Nd161 *list;
} Q568;
typedef struct L568 {
    struct L568 *next0;
    u8 pad4[9];
    u8 f;
} L568;
void fn_801615F4(void *, int, void *);
typedef struct Q170 {
    u16 id; u8 idx; u8 b3; u8 pri; u8 b5; u8 b6; u8 b7;
    struct Q170 *next; struct Q170 *prev;
    s32 x10, x14, x18, x1c, x20, x24, x28, x2c, x30;
} Q170;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
void fn_80154378(void *, s32);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801615F4(void *a, int b, void *c);
void fn_80161C7C(Nd161 *n);
void fn_80161DDC(Nd161 *n);
extern Fl161 lbl_801FC338[];
void fn_8016208C(Ty161 *t);
void fn_80162114(N163 *n, N163 *p) {
    extern N163 **lbl_801FFFE8;
    extern N163 **lbl_801FFFEC;
    u8 i = n->idx;
    n->prev = p;
    if (p != NULL) {
        n->next = p->next;
        p->next = n;
    } else {
        n->next = lbl_801FFFEC[i];
        lbl_801FFFEC[i] = n;
    }
    if (n->next != NULL) {
        n->next->prev = n;
        return;
    }
    lbl_801FFFE8[i] = n;
}

#pragma push
#pragma dont_inline on
Q170 *fn_80162170(s32 arg0, s32 id, s32 idx, s32 pri, Q170 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FC2E0[];
    extern u8 lbl_801FFFC8;
    extern Q170 **lbl_801FFFE8;
    extern Q170 **lbl_801FFFEC;
    Q170 *n;
    Q170 *p;
    Q170 *t;
    if ((u8)idx > lbl_801FFFC8) {
        fn_801615F4(lbl_801A7C68, 0xA8, lbl_801A7C74);
    }
    t = (Q170 *)fn_80154220(lbl_801FC2E0);
    n = t;
    if (t == NULL) {
        return NULL;
    }
    n->id = id;
    n->idx = idx;
    n->b3 = 0xFF;
    n->pri = pri;
    n->b5 = 0;
    n->b6 = 0xFF;
    n->b7 = 0xFF;
    n->x14 = 0;
    n->x10 = 0;
    n->x18 = 0;
    n->x1c = 0;
    n->x24 = 0;
    n->x20 = 0;
    n->x28 = 0;
    n->x2c = 0;
    n->x30 = 0;
    switch (arg0) {
    case 0:
        p = lbl_801FFFE8[n->idx];
        while (p != NULL && p->pri > n->pri) {
            p = p->prev;
        }
        fn_80162114((void *)n, (void *)p);
        break;
    case 1:
        p = lbl_801FFFEC[n->idx];
        while (p != NULL && p->pri < n->pri) {
            p = p->next;
        }
        if (p != NULL) {
            p = p->prev;
        } else {
            p = lbl_801FFFE8[n->idx];
        }
        fn_80162114((void *)n, (void *)p);
        break;
    case 2: {
        u8 i = n->idx;
        n->prev = ref;
        if (ref != NULL) {
            n->next = ref->next;
            ref->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    case 3: {
        Q170 *q = ref->prev;
        u8 i = n->idx;
        n->prev = q;
        if (q != NULL) {
            n->next = q->next;
            q->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    }
    return n;
}
#pragma pop

void fn_801623A4(s32 arg0, s32 arg1, s32 arg2) {
    fn_80162170(0, arg0, arg1, arg2, 0);
}

void fn_801623DC(s32 arg0, s32 arg1, s32 arg2) {
    fn_80162170(1, arg0, arg1, arg2, 0);
}

void fn_80162414(s32 arg0, void *arg1) {
    M2C_UNK fn_80162170(M2C_UNK, s32, u8, u8, void *);
    fn_80162170(2, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void fn_80162448(s32 arg0, void *arg1) {
    fn_80162170(3, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void fn_8016247C(N163 *n) {
    extern N163 *lbl_801FFFDC;
    extern N163 **lbl_801FFFE8;
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FC2E0[];
    extern void fn_80163310();
    extern void fn_80163238();
    extern int fn_80162C3C();
    if (!lbl_801FC338[0].a && n == lbl_801FFFDC) {
        lbl_801FC338[0].b = 1;
        return;
    }
    fn_80163310(n);
    fn_80163238(n);
    fn_8016208C((Ty161 *)n);
    if (n->pad != 0xFF) {
        fn_80162C3C(n);
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFFEC[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        lbl_801FFFE8[n->idx] = n->prev;
    }
    fn_80154378(lbl_801FC2E0, (s32)n);
}

void fn_80162568(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FFFC8;
    extern Q568 *lbl_801FFFDC;
    extern Q568 **lbl_801FFFE8;
    extern Q568 **lbl_801FFFEC;
    extern s32 lbl_801FFFFC;
    extern void fn_80161C7C(void *);
    extern void fn_80161DDC(void *);
    extern void fn_80162114(void *, void *);
#define FL ((Fl388 *)lbl_801FC338)
    s32 pad[2];
    L568 *head;
    L568 *p;
    L568 *nx;
    s32 old;
    s32 new_;
    s32 s;

    if (idx > lbl_801FFFC8) {
        fn_801615F4(lbl_801A7C68, 0x19F, lbl_801A7C74);
    }
    if (!FL->a && n == lbl_801FFFDC) {
        FL->d = 1;
        FL->x4 = arg0;
        FL->x8 = idx;
        FL->x9 = pri;
        FL->xC = (s32)ref;
        return;
    }
    p = (L568 *)n->list;
    head = NULL;
    while (p != NULL) {
        fn_80161DDC(p);
        nx = p->next0;
        p->next0 = head;
        head = p;
        p = nx;
    }
    n->list = NULL;
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFFEC[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        lbl_801FFFE8[n->idx] = n->prev;
    }
    n->idx = idx;
    n->pri = pri;
    switch (arg0) {
    case 0: {
        Q568 *q = lbl_801FFFE8[n->idx];
        while (q != NULL && q->pri > n->pri) {
            q = q->prev;
        }
        fn_80162114(n, q);
        break;
    }
    case 1: {
        Q568 *q = lbl_801FFFEC[n->idx];
        while (q != NULL && q->pri < n->pri) {
            q = q->next;
        }
        if (q != NULL) {
            q = q->prev;
        } else {
            q = lbl_801FFFE8[n->idx];
        }
        fn_80162114(n, q);
        break;
    }
    case 2: {
        u8 i = n->idx;
        n->prev = ref;
        if (ref != NULL) {
            n->next = ref->next;
            ref->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    case 3: {
        Q568 *r = ref->prev;
        u8 i = n->idx;
        n->prev = r;
        if (r != NULL) {
            n->next = r->next;
            r->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    }
    s = lbl_801FFFFC;
    new_ = (s == 0) ? 2 : s - 1;
    old = (new_ == 0) ? 2 : new_ - 1;
    p = head;
    while (p != NULL) {
        nx = p->next0;
        fn_80161C7C(p);
        if (((p->f >> 4) & 3) == old) {
            p->f = (p->f & ~0x30) | ((new_ << 4) & 0x30);
        }
        p = nx;
    }
#undef FL
}
