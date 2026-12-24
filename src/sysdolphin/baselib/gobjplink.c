/* 0x80162114-0x80162874. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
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
void __assert(void *, int, void *);
typedef struct Q170 {
    u16 id; u8 idx; u8 b3; u8 pri; u8 b5; u8 b6; u8 b7;
    struct Q170 *next; struct Q170 *prev;
    s32 x10, x14, x18, x1c, x20, x24, x28, x2c, x30;
} Q170;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
void HSD_ObjFree(void *, s32);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void __assert(void *a, int b, void *c);
void HSD_GObjProc_QueueProc(Nd161 *n);
void HSD_GObjProc_UnqueueProc(Nd161 *n);
extern Fl161 lbl_801FC338[];
void HSD_GObjProc_RemoveAllProcs(Ty161 *t);
void GObj_PReorder(N163 *n, N163 *p) {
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

static inline Q170 *GObj_FindPLinkLast(Q170 *n) {
    extern Q170 **lbl_801FFFE8;
    Q170 *p = lbl_801FFFE8[n->idx];
    while (p != NULL && p->pri > n->pri) {
        p = p->prev;
    }
    return p;
}

static inline Q170 *GObj_FindPLinkFirst(Q170 *n) {
    extern Q170 **lbl_801FFFE8;
    extern Q170 **lbl_801FFFEC;
    Q170 *p = lbl_801FFFEC[n->idx];
    while (p != NULL && p->pri < n->pri) {
        p = p->next;
    }
    if (p != NULL) {
        return p->prev;
    }
    return lbl_801FFFE8[n->idx];
}

static inline void GObj_PLinkLast(Q170 *n) {
    extern Q170 **lbl_801FFFE8;
    Q170 *p = lbl_801FFFE8[n->idx];
    while (p != NULL && p->pri > n->pri) {
        p = p->prev;
    }
    GObj_PReorder((N163 *)n, (N163 *)p);
}

static inline void GObj_PLinkFirst(Q170 *n) {
    extern Q170 **lbl_801FFFE8;
    extern Q170 **lbl_801FFFEC;
    Q170 *p = lbl_801FFFEC[n->idx];
    while (p != NULL && p->pri < n->pri) {
        p = p->next;
    }
    if (p != NULL) {
        p = p->prev;
    } else {
        p = lbl_801FFFE8[n->idx];
    }
    GObj_PReorder((N163 *)n, (N163 *)p);
}

Q170 *CreateGObj(s32 arg0, s32 id, s32 idx, s32 pri, Q170 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FC2E0[];
    extern u8 lbl_801FFFC8;
    extern Q170 **lbl_801FFFE8;
    extern Q170 **lbl_801FFFEC;
    Q170 *n;
    Q170 *t;
    Q170 *p;
    if ((u8)idx > lbl_801FFFC8) {
        __assert(lbl_801A7C68, 0xA8, lbl_801A7C74);
    }
    t = n = HSD_ObjAlloc(lbl_801FC2E0);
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
        for (p = lbl_801FFFE8[n->idx]; p != NULL && p->pri > n->pri; p = p->prev) {
        }
#pragma dont_inline on
        GObj_PReorder((N163 *)t, (N163 *)p);
#pragma dont_inline reset
        break;
    case 1:
        GObj_PLinkFirst(t);
        break;
    case 2:
        GObj_PReorder((N163 *)n, (N163 *)ref);
        break;
    case 3:
        GObj_PReorder((N163 *)n, (N163 *)ref->prev);
        break;
    }
    return n;
}

void GObj_Create(s32 arg0, s32 arg1, s32 arg2) {
    CreateGObj(0, arg0, arg1, arg2, 0);
}

void fn_801623DC(s32 arg0, s32 arg1, s32 arg2) {
    CreateGObj(1, arg0, arg1, arg2, 0);
}

void fn_80162414(s32 arg0, void *arg1) {
    M2C_UNK CreateGObj(M2C_UNK, s32, u8, u8, void *);
    CreateGObj(2, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void fn_80162448(s32 arg0, void *arg1) {
    CreateGObj(3, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void HSD_GObjFree(N163 *n) {
    extern N163 *lbl_801FFFDC;
    extern N163 **lbl_801FFFE8;
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FC2E0[];
    extern void GObj_RemoveUserData();
    extern void fn_80163238();
    extern int fn_80162C3C();
    if (!lbl_801FC338[0].a && n == lbl_801FFFDC) {
        lbl_801FC338[0].b = 1;
        return;
    }
    GObj_RemoveUserData(n);
    fn_80163238(n);
    HSD_GObjProc_RemoveAllProcs((Ty161 *)n);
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
    HSD_ObjFree(lbl_801FC2E0, (s32)n);
}

void fn_80162568(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FFFC8;
    extern Q568 *lbl_801FFFDC;
    extern Q568 **lbl_801FFFE8;
    extern Q568 **lbl_801FFFEC;
    extern s32 lbl_801FFFFC;
    extern void HSD_GObjProc_QueueProc(void *);
    extern void HSD_GObjProc_UnqueueProc(void *);
    extern void GObj_PReorder(void *, void *);
#define FL ((Fl388 *)lbl_801FC338)
    s32 pad[2];
    L568 *head;
    L568 *p;
    L568 *nx;
    s32 old;
    s32 new_;
    s32 s;

    if (idx > lbl_801FFFC8) {
        __assert(lbl_801A7C68, 0x19F, lbl_801A7C74);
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
        HSD_GObjProc_UnqueueProc(p);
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
        GObj_PReorder(n, q);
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
        GObj_PReorder(n, q);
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
        HSD_GObjProc_QueueProc(p);
        if (((p->f >> 4) & 3) == old) {
            p->f = (p->f & ~0x30) | ((new_ << 4) & 0x30);
        }
        p = nx;
    }
#undef FL
}
