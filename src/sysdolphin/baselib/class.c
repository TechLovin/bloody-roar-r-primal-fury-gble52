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
void hsdFreeMemPiece(void *, int);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
extern s32 HSD_MemAlloc(s32);
void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
typedef struct F8015 { void (**vt)(void); u32 flags; void *p8; void *pC; s16 s10; s16 s12; struct F8015 *parent; struct F8015 *next; struct F8015 *c1C; int i20; int i24; } F8015;
extern char lbl_801A7620[];
void hsdFreeMemPiece(void *, int);
extern char lbl_801A7620[];
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void hsdFreeMemPiece(void *, int);
extern char lbl_801A7620[];
extern char lbl_801A7620[];
s32 HSD_MemAlloc(s32 arg0);
void ClassInfoInit(void *arg0) {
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
void hsdInitClassInfo(void *arg0, void *arg1, void *a, void *b, int w, int h) {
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
            __assert(&lbl_801FF358, 0x5D, lbl_801A765C);
        }
        if (self->s12 < parent->s12) {
            __assert(&lbl_801FF358, 0x5E, lbl_801A7694);
        }
        memcpy((char *)self + 0x28, (char *)parent + 0x28, parent->s12 - 0x28);
        self->next = parent->c1C;
        parent->c1C = self;
    }
}

void OSReport_PrintSpaces(s32 n) {
    extern void OSReport(const char *, ...);
    extern char lbl_801FF360;
    s32 i;
    for (i = 0; i < n; i++) {
        OSReport(&lbl_801FF360);
    }
}

char *GetMemoryEntry(s32 arg0) {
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
        __assert(&lbl_801FF358, 0xAC, lbl_801A7728);
    }
    if (arg0 >= lbl_801FFFAC) {
        if (lbl_801FFFAC == 0) {
            n = 0x20;
            while (arg0 >= n) {
                n *= 2;
            }
            sz = n * 4;
            lbl_801FFFA8 = (void **)HSD_MemAlloc(sz);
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
            p = (void *)HSD_MemAlloc(m * 4);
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
            hsdFreeMemPiece(tbl, i);
            node = (u32 *)lbl_801FFFA8[((u32)(i + 0x1F) >> 5) - 1];
            node[1] += 1;
        }
    }
    if (lbl_801FFFA8[arg0] == NULL) {
        u32 *e = (u32 *)HSD_MemAlloc(0x14);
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

void *hsdAllocMemPiece(int arg0) {
    int idx = (arg0 + 31) / 32 - 1;
    PoolHdr *a = (PoolHdr *)GetMemoryEntry(idx);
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
            PoolHdr *t = (PoolHdr *)GetMemoryEntry((((b->size - a->size) + 31) / 32) - 1);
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
        c = (PoolHdr *)GetMemoryEntry(idx);
        if (c == 0) {
            return 0;
        }
    }
    q = (void **)HSD_MemAlloc(lbl_801FFFAC << 5);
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

void hsdFreeMemPiece(void *arg0, int arg1) {
    int *p;
    if (arg0 != 0) {
        p = (int *)GetMemoryEntry((arg1 + 31) / 32 - 1);
        *(int *)arg0 = p[3];
        p[3] = (int)arg0;
        p[2] = p[2] + 1;
    }
}

void *_hsdClassAlloc(S5AF0C *arg0) {
    void *piece = hsdAllocMemPiece(arg0->id);

    if (piece != NULL) {
        arg0->cur++;
        if (arg0->cur > arg0->max) {
            arg0->max = arg0->cur;
        }
    }
    return piece;
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
s32 _hsdClassInit(void) {
    return 0;
}

void _hsdClassRelease(void) {

}

void _hsdClassDestroy(void **arg0) {
    char *p;
    char *q;
    s16 sz;
    extern char *GetMemoryEntry(s32);
    p = (char *)arg0[0];
    *(s32 *)(p + 0x20) -= 1;
    sz = *(s16 *)(p + 0x10);
    if (arg0 != 0) {
        q = GetMemoryEntry(((sz + 0x1F) / 32) - 1);
        arg0[0] = *(void **)(q + 0xC);
        *(void **)(q + 0xC) = arg0;
        *(s32 *)(q + 8) += 1;
    }
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern s32 lbl_801FFFB0;
void _hsdClassAmnesia(void *arg0) {
    *(s32 *)((char *)arg0 + 0x20) = 0;
    *(s32 *)((char *)arg0 + 0x24) = 0;
    if ((char *)arg0 == lbl_801A7620) {
        lbl_801FFFAC = 0;
        lbl_801FFFA8 = 0;
        lbl_801FFFB0 = 0;
    }
}

void _hsdClassInfoInit(void) {
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void _hsdClassAlloc(void);
    void _hsdClassInit(void);
    void _hsdClassRelease(void);
    void _hsdClassDestroy(void *);
    hsdInitClassInfo(lbl_801A7620, 0, lbl_801A7620 + 0x114, lbl_801A7620 + 0x12C, 0x3C, 4);
    *(void **)(lbl_801A7620 + 0x28) = _hsdClassAlloc;
    *(void **)(lbl_801A7620 + 0x2C) = _hsdClassInit;
    *(void **)(lbl_801A7620 + 0x30) = _hsdClassRelease;
    *(void **)(lbl_801A7620 + 0x34) = _hsdClassDestroy;
    *(void **)(lbl_801A7620 + 0x38) = _hsdClassAmnesia;
}

static inline void *hsdClassAlloc(Cls8015B08C *self) {
    void *obj = self;
    if (!(self->f4 & 1)) {
        self->f0();
    }
    obj = self->f28(obj);
    return obj;
}

static inline BOOL hsdClassInit(Cls8015B08C *self, void *obj) {
    extern void ClassInfoInit(void *);
    ClassInfoInit(self);
    memset(obj, 0, self->f10);
    *(void **)obj = self;
    return self->f2C(obj);
}

int hsdNew(void *info) {
    extern void ClassInfoInit(void *);
    Cls8015B08C *self = info;
    void *obj = hsdClassAlloc(self);
    if (obj == NULL) {
        return 0;
    }
    ClassInfoInit(self);
    memset(obj, 0, self->f10);
    *(void **)obj = self;
    if (self->f2C(obj) < 0) {
        self->f34(obj);
        return 0;
    }
    return (int)obj;
}

s32 hsdSearchClassInfo(s32 arg0) {
    extern s32 HSD_HashSearch(s32, s32, s32);
    if ((u32) lbl_801FFFB0 != 0U) {
        return HSD_HashSearch(lbl_801FFFB0, arg0, 0);
    }
    return 0;
}

void hsdDumpClassStat(F8015 *n, s32 rec, s32 ind);

static inline void hsdDumpClassStat_a(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    F8015 *c;
    if (n == NULL) {
        hsdDumpClassStat((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        OSReport_PrintSpaces(ind);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        OSReport_PrintSpaces(ind);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                hsdDumpClassStat(c, 1, ind + 2);
            }
        }
    }
}

void hsdDumpClassStat(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    extern char lbl_801FF360;
    F8015 *c;
    s32 i;
    if (n == NULL) {
        hsdDumpClassStat_a((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                hsdDumpClassStat_a(c, 1, ind + 2);
            }
        }
    }
}
