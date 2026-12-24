/* 0x8015A92C-0x8015B374. File name from an assert. */
#include "common.h"

typedef struct Cls8015B08C {
    void (*f0)(void);
    u32 f4;
    u8 pad8[8];
    s16 f10;
    u8 pad12[0x16];
    void *(*f28)(void *);
    s32 (*f2C)(void *);
    u8 pad30[4];
    void (*f34)(void *);
} Cls8015B08C;
typedef struct PoolHdr {
    int size;
    int used;
    int free_cnt;
    void **head;
    struct PoolHdr *next;
} PoolHdr;
typedef struct S5AF0C { u8 pad[0x10]; s16 id; u8 pad2[0xE]; u32 cur; u32 max; } S5AF0C;
extern s32 *tbl;
void fn_8015AEB4(void *, int);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
extern s32 fn_80157BD0(s32);
void fn_801615F4(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
typedef struct F8015 { void (**vt)(void); u32 flags; void *p8; void *pC; s16 s10; s16 s12; struct F8015 *parent; struct F8015 *next; struct F8015 *c1C; int i20; int i24; } F8015;
extern char lbl_801A7620[];
void fn_8015AEB4(void *, int);
extern char lbl_801A7620[];
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8015AEB4(void *, int);
extern char lbl_801A7620[];
extern char lbl_801A7620[];
s32 fn_80157BD0(s32 arg0);
void fn_8015A92C(void *arg0) {
    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
        M2C_FIELD(arg0, M2C_UNK (**)(), 0)();
    }
}

extern u8 lbl_801FF358;
extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern char lbl_801A7728[];
extern char lbl_801A765C[], lbl_801A7694[];
extern void *memcpy(void *, const void *, unsigned long);
void fn_8015A960(void *arg0, void *arg1, void *a, void *b, int w, int h) {
    F8015 *parent = arg1;
    F8015 *self = arg0;
    self->flags = 1;
    self->p8 = a;
    self->pC = b;
    self->s10 = h;
    self->s12 = w;
    self->parent = parent;
    self->c1C = 0;
    self->next = 0;
    self->i20 = 0;
    self->i24 = 0;
    if (parent != 0) {
        if (!(parent->flags & 1)) {
            ((void (*)(void))parent->vt)();
        }
        if (self->s10 < parent->s10) {
            fn_801615F4(&lbl_801FF358, 0x5D, lbl_801A765C);
        }
        if (self->s12 < parent->s12) {
            fn_801615F4(&lbl_801FF358, 0x5E, lbl_801A7694);
        }
        memcpy((char *)self + 0x28, (char *)parent + 0x28, parent->s12 - 0x28);
        self->next = parent->c1C;
        parent->c1C = self;
    }
}

void fn_8015AA50(s32 n) {
    extern void OSReport(const char *, ...);
    extern char lbl_801FF360;
    s32 i;
    for (i = 0; i < n; i++) {
        OSReport(&lbl_801FF360);
    }
}

char *fn_8015AAA0(s32 arg0) {
    s32 sz;
    void *p;
    u32 *node;
    void **tbl;
    s32 found;
    s32 i;
    s32 old;
    s32 n;
    s32 m;
    if (arg0 < 0) {
        fn_801615F4(&lbl_801FF358, 0xAC, lbl_801A7728);
    }
    if (arg0 >= lbl_801FFFAC) {
        if (lbl_801FFFAC == 0) {
            n = 0x20;
            while (arg0 >= n) {
                n *= 2;
            }
            sz = n * 4;
            lbl_801FFFA8 = (void **)fn_80157BD0(sz);
            if (lbl_801FFFA8 == NULL) {
                return NULL;
            }
            memset(lbl_801FFFA8, 0, sz);
            lbl_801FFFAC = n;
        } else {
            m = lbl_801FFFAC * 2;
            while (arg0 >= m) {
                m *= 2;
            }
            p = (void *)fn_80157BD0(m * 4);
            if (p == NULL) {
                return NULL;
            }
            memcpy(p, lbl_801FFFA8, lbl_801FFFAC * 4);
            memset((char *)p + lbl_801FFFAC * 4, 0, (m - lbl_801FFFAC) * 4);
            old = lbl_801FFFAC;
            tbl = lbl_801FFFA8;
            lbl_801FFFAC = m;
            lbl_801FFFA8 = p;
            i = (old * 4) & 0xFFFFFFE0;
            fn_8015AEB4(tbl, i);
            node = (u32 *)lbl_801FFFA8[((u32)(i + 0x1F) >> 5) - 1];
            node[1] += 1;
        }
    }
    if (lbl_801FFFA8[arg0] == NULL) {
        u32 *e = (u32 *)fn_80157BD0(0x14);
        if (e == NULL) {
            return NULL;
        }
        memset(e, 0, 0x14);
        e[0] = (arg0 + 1) << 5;
        lbl_801FFFA8[arg0] = e;
        found = 0;
        for (i = arg0 - 1; i >= 0; i--) {
            if (lbl_801FFFA8[i] != NULL) {
                found = 1;
                e[4] = ((u32 *)lbl_801FFFA8[i])[4];
                ((u32 *)lbl_801FFFA8[i])[4] = (u32)e;
                break;
            }
        }
        if (found == 0) {
            for (i = arg0 + 1; i < lbl_801FFFAC; i++) {
                if (lbl_801FFFA8[i] != NULL) {
                    e[4] = (u32)lbl_801FFFA8[i];
                    break;
                }
            }
        }
    }
    return lbl_801FFFA8[arg0];
}

void *fn_8015ACF0(int arg0) {
    int idx = (arg0 + 31) / 32 - 1;
    PoolHdr *a = (PoolHdr *)fn_8015AAA0(idx);
    PoolHdr *b;
    PoolHdr *c;
    void **q;
    if (a == 0) {
        return 0;
    }
    if (a->head != 0) {
        void **p = a->head;
        a->head = (void **)*p;
        a->free_cnt -= 1;
        return p;
    }
    for (b = a->next; b != 0; b = b->next) {
        if (b->head != 0) {
            PoolHdr *t = (PoolHdr *)fn_8015AAA0((((b->size - a->size) + 31) / 32) - 1);
            void **e;
            void **blk;
            if (t == 0) {
                return 0;
            }
            blk = b->head;
            b->head = (void **)*b->head;
            b->free_cnt -= 1;
            b->used -= 1;
            e = (void **)((char *)blk + a->size);
            *e = t->head;
            t->head = e;
            t->used += 1;
            t->free_cnt += 1;
            a->used += 1;
            return blk;
        }
    }
    idx = lbl_801FFFAC - idx - 2;
    if (idx >= 0) {
        c = (PoolHdr *)fn_8015AAA0(idx);
        if (c == 0) {
            return 0;
        }
    }
    q = (void **)fn_80157BD0(lbl_801FFFAC << 5);
    if (q == 0) {
        return 0;
    }
    if (idx >= 0) {
        void **e = (void **)((char *)q + a->size);
        *e = c->head;
        c->head = e;
        c->used += 1;
        c->free_cnt += 1;
    }
    a->used += 1;
    return q;
}

void fn_8015AEB4(void *arg0, int arg1) {
    int *p;
    if (arg0 != 0) {
        p = (int *)fn_8015AAA0((arg1 + 31) / 32 - 1);
        *(int *)arg0 = p[3];
        p[3] = (int)arg0;
        p[2] = p[2] + 1;
    }
}

void fn_8015AF0C(S5AF0C *arg0) {
    extern s32 fn_8015ACF0(s32);
    if ((u32)fn_8015ACF0(arg0->id) != 0) {
        arg0->cur = arg0->cur + 1;
        if (arg0->cur <= arg0->max) {
        } else {
            arg0->max = arg0->cur;
        }
    }
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
s32 fn_8015AF64(void) {
    return 0;
}

void fn_8015AF6C(void) {

}

void fn_8015AF70(void **arg0) {
    char *p;
    char *q;
    s16 sz;
    extern char *fn_8015AAA0(s32);
    p = (char *)arg0[0];
    *(s32 *)(p + 0x20) -= 1;
    sz = *(s16 *)(p + 0x10);
    if (arg0 != 0) {
        q = fn_8015AAA0(((sz + 0x1F) / 32) - 1);
        arg0[0] = *(void **)(q + 0xC);
        *(void **)(q + 0xC) = arg0;
        *(s32 *)(q + 8) += 1;
    }
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern s32 lbl_801FFFB0;
void fn_8015AFDC(void *arg0) {
    *(s32 *)((char *)arg0 + 0x20) = 0;
    *(s32 *)((char *)arg0 + 0x24) = 0;
    if ((char *)arg0 == lbl_801A7620) {
        lbl_801FFFAC = 0;
        lbl_801FFFA8 = 0;
        lbl_801FFFB0 = 0;
    }
}

void fn_8015B008(void) {
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_8015AF0C(void);
    void fn_8015AF64(void);
    void fn_8015AF6C(void);
    void fn_8015AF70(void *);
    fn_8015A960(lbl_801A7620, 0, lbl_801A7620 + 0x114, lbl_801A7620 + 0x12C, 0x3C, 4);
    *(void **)(lbl_801A7620 + 0x28) = fn_8015AF0C;
    *(void **)(lbl_801A7620 + 0x2C) = fn_8015AF64;
    *(void **)(lbl_801A7620 + 0x30) = fn_8015AF6C;
    *(void **)(lbl_801A7620 + 0x34) = fn_8015AF70;
    *(void **)(lbl_801A7620 + 0x38) = fn_8015AFDC;
}

int fn_8015B08C(Cls8015B08C *self) {
    extern void fn_8015A92C(void *);
    void *obj;
    if (!(self->f4 & 1)) {
        self->f0();
    }
    obj = (void *)((char *)self + 0);
    obj = self->f28(obj);
    if (obj == NULL) {
        return 0;
    }
    fn_8015A92C(self);
    memset(obj, 0, self->f10);
    *(void **)obj = self;
    if (self->f2C(obj) < 0) {
        self->f34(obj);
        return 0;
    }
    return (int)obj;
}

s32 fn_8015B148(s32 arg0) {
    extern s32 fn_8015B474(s32, s32, s32);
    if ((u32) lbl_801FFFB0 != 0U) {
        return fn_8015B474(lbl_801FFFB0, arg0, 0);
    }
    return 0;
}

void fn_8015B188(F8015 *n, s32 rec, s32 ind);

static inline void fn_8015B188_a(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    F8015 *c;
    if (n == NULL) {
        fn_8015B188((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        fn_8015AA50(ind);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        fn_8015AA50(ind);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                fn_8015B188(c, 1, ind + 2);
            }
        }
    }
}

void fn_8015B188(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    extern char lbl_801FF360;
    F8015 *c;
    s32 i;
    if (n == NULL) {
        fn_8015B188_a((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                fn_8015B188_a(c, 1, ind + 2);
            }
        }
    }
}
