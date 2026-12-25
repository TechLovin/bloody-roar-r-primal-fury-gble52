/* 0x8015A92C-0x8015B374. File name from an assert. */
#include "common.h"

typedef struct Cls8015B08C {
    void (*class_init)(void);
    u32 flags;
    u8 pad8[8];
    s16 obj_size;
    u8 pad12[0x16];
    void *(*alloc)(void *);
    s32 (*init)(void *);
    u8 pad30[4];
    void (*destroy)(void *);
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
typedef struct F8015 { void (**vt)(void); u32 flags; void *library_name; void *class_name; s16 obj_size; s16 info_size; struct F8015 *parent; struct F8015 *next; struct F8015 *child; int nb_exist; int nb_peak; } F8015;
void hsdFreeMemPiece(void *, int);
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void hsdFreeMemPiece(void *, int);
s32 HSD_MemAlloc(s32 arg0);
void _hsdClassInfoInit(void);

typedef struct HSD_ClassInfo {
    F8015 head;
    void *methods[5];
} HSD_ClassInfo;
HSD_ClassInfo hsdClass = { { (void (**)(void))_hsdClassInfoInit } };

void ClassInfoInit(void *arg0) {
    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
        M2C_FIELD(arg0, M2C_UNK (**)(), 0)();
    }
}

extern u8 lbl_801FF358;
extern void **classMemoryTable;
extern s32 classMemoryTableSize;
extern char lbl_801A7728[];
extern char lbl_801A765C[], lbl_801A7694[];
extern void *memcpy(void *, const void *, unsigned long);
void hsdInitClassInfo(void *arg0, void *arg1, void *a, void *b, int w, int h) {
    F8015 *parent = arg1;
    F8015 *self = arg0;
    self->flags = 1;
    self->library_name = a;
    self->class_name = b;
    self->obj_size = h;
    self->info_size = w;
    self->parent = parent;
    self->child = 0;
    self->next = 0;
    self->nb_exist = 0;
    self->nb_peak = 0;
    if (parent != 0) {
        if (!(parent->flags & 1)) {
            ((void (*)(void))parent->vt)();
        }
        if (self->obj_size < parent->obj_size) {
            __assert("class.c", 0x5D, "class_info->head.obj_size >= parent_info->head.obj_size");
        }
        if (self->info_size < parent->info_size) {
            __assert("class.c", 0x5E, "class_info->head.info_size >= parent_info->head.info_size");
        }
        memcpy((char *)self + 0x28, (char *)parent + 0x28, parent->info_size - 0x28);
        self->next = parent->child;
        parent->child = self;
    }
}

void OSReport_PrintSpaces(s32 n) {
    s32 i = 0;

    while (i < n) {
        OSReport(" ");
        i++;
    }
}

/* Strings of a memory piece dump function that the original linker stripped. */
char memPieceNullFmt[] = "entry %d <null>\n";
char memPieceNullRangeFmt[] = "entry %d - %d <null>\n";
char memPieceEntryFmt[] = "entry %d(%d)";
char memPieceStatFmt[] = "  nb_alloc %d nb_free %d\n";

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
        __assert("class.c", 0xAC, "idx >= 0");
    }
    if (arg0 >= classMemoryTableSize) {
        if (classMemoryTableSize == 0) {
            n = 0x20;
            while (arg0 >= n) {
                n *= 2;
            }
            sz = n * 4;
            classMemoryTable = (void **)HSD_MemAlloc(sz);
            if (classMemoryTable == NULL) {
                return NULL;
            }
            memset(classMemoryTable, 0, sz);
            classMemoryTableSize = n;
        } else {
            m = classMemoryTableSize * 2;
            while (arg0 >= m) {
                m *= 2;
            }
            p = (void *)HSD_MemAlloc(m * 4);
            if (p == NULL) {
                return NULL;
            }
            memcpy(p, classMemoryTable, classMemoryTableSize * 4);
            memset((char *)p + classMemoryTableSize * 4, 0, (m - classMemoryTableSize) * 4);
            old = classMemoryTableSize;
            tbl = classMemoryTable;
            classMemoryTableSize = m;
            classMemoryTable = p;
            i = (old * 4) & 0xFFFFFFE0;
            hsdFreeMemPiece(tbl, i);
            node = (u32 *)classMemoryTable[((u32)(i + 0x1F) >> 5) - 1];
            node[1] += 1;
        }
    }
    if (classMemoryTable[arg0] == NULL) {
        u32 *e = (u32 *)HSD_MemAlloc(0x14);
        if (e == NULL) {
            return NULL;
        }
        memset(e, 0, 0x14);
        e[0] = (arg0 + 1) << 5;
        classMemoryTable[arg0] = e;
        found = 0;
        for (i = arg0 - 1; i >= 0; i--) {
            if (classMemoryTable[i] != NULL) {
                found = 1;
                e[4] = ((u32 *)classMemoryTable[i])[4];
                ((u32 *)classMemoryTable[i])[4] = (u32)e;
                break;
            }
        }
        if (found == 0) {
            for (i = arg0 + 1; i < classMemoryTableSize; i++) {
                if (classMemoryTable[i] != NULL) {
                    e[4] = (u32)classMemoryTable[i];
                    break;
                }
            }
        }
    }
    return classMemoryTable[arg0];
}

/* Index of the entry for what is left of a new block after a piece of entry idx. */
static inline s32 restIndex(s32 idx) {
    idx = classMemoryTableSize - idx;
    return idx - 2;
}

void *hsdAllocMemPiece(int arg0) {
    int idx = (arg0 + 31) / 32 - 1;
    PoolHdr *a = (PoolHdr *)GetMemoryEntry(idx);
    PoolHdr *b;
    PoolHdr *c;
    void **q;
    void **e;
    if (a == 0) {
        return 0;
    }
    if (a->head != 0) {
        q = a->head;
        a->head = (void **)*q;
        a->free_cnt -= 1;
        return q;
    }
    for (b = a->next; b != 0; b = b->next) {
        if (b->head != 0) {
            c = (PoolHdr *)GetMemoryEntry((((b->size - a->size) + 31) / 32) - 1);
            if (c == 0) {
                return 0;
            }
            q = b->head;
            b->head = (void **)*b->head;
            b->free_cnt -= 1;
            b->used -= 1;
            e = (void **)((char *)q + a->size);
            *e = c->head;
            c->head = e;
            c->used += 1;
            c->free_cnt += 1;
            a->used += 1;
            return q;
        }
    }
    idx = restIndex(idx);
    if (idx >= 0) {
        c = (PoolHdr *)GetMemoryEntry(idx);
        if (c == 0) {
            return 0;
        }
    }
    q = (void **)HSD_MemAlloc(classMemoryTableSize << 5);
    if (q == 0) {
        return 0;
    }
    if (idx >= 0) {
        e = (void **)((char *)q + a->size);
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

extern void **classMemoryTable;
extern s32 classMemoryTableSize;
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

extern void **classMemoryTable;
extern s32 classMemoryTableSize;
extern s32 classInfoHash;
void _hsdClassAmnesia(void *arg0) {
    *(s32 *)((char *)arg0 + 0x20) = 0;
    *(s32 *)((char *)arg0 + 0x24) = 0;
    if ((char *)arg0 == ((char *)&hsdClass)) {
        classMemoryTableSize = 0;
        classMemoryTable = 0;
        classInfoHash = 0;
    }
}

void _hsdClassInfoInit(void) {
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void _hsdClassAlloc(void);
    void _hsdClassInit(void);
    void _hsdClassRelease(void);
    void _hsdClassDestroy(void *);
    hsdInitClassInfo(&hsdClass, 0, "sysdolphin_base_library", "hsd_class", 0x3C, 4);
    hsdClass.methods[0] = _hsdClassAlloc;
    hsdClass.methods[1] = _hsdClassInit;
    hsdClass.methods[2] = _hsdClassRelease;
    hsdClass.methods[3] = _hsdClassDestroy;
    hsdClass.methods[4] = _hsdClassAmnesia;
}

/* Hash table names used by a class registration function that the original linker stripped. */
char classInfoHashEntryName[] = "class_info";
char classInfoHashName[] = "info_hash";

static inline Cls8015B08C *hsdClassReady(Cls8015B08C *self) {
    if (!(self->flags & 1)) {
        self->class_init();
    }
    return self;
}

int hsdNew(void *info) {
    extern void ClassInfoInit(void *);
    Cls8015B08C *self = info;
    void *arg = self;
    void *obj;

    self = hsdClassReady(self);
    obj = self->alloc(arg);
    if (obj == NULL) {
        return 0;
    }
    ClassInfoInit(self);
    memset(obj, 0, self->obj_size);
    *(void **)obj = self;
    if (self->init(obj) < 0) {
        self->destroy(obj);
        return 0;
    }
    return (int)obj;
}

s32 hsdSearchClassInfo(s32 arg0) {
    extern s32 HSD_HashSearch(s32, s32, s32);
    if ((u32) classInfoHash != 0U) {
        return HSD_HashSearch(classInfoHash, arg0, 0);
    }
    return 0;
}

static inline void dumpClassInfo(F8015 *info, s32 level) {
    OSReport_PrintSpaces(level);
    OSReport("<class %s>\n", info->class_name);
    OSReport_PrintSpaces(level);
    OSReport("    info %d object %d nb_exist %d nb_peak %d\n", info->info_size, info->obj_size, info->nb_exist, info->nb_peak);
}

void hsdDumpClassStat(F8015 *n, s32 rec, s32 ind) {
    if (n == NULL) {
        hsdDumpClassStat(&hsdClass.head, 1, ind);
        return;
    }
    if (n->flags & 1) {
        dumpClassInfo(n, ind);
        if (rec) {
            n = n->child;
            ind += 2;
            while (n != NULL) {
                hsdDumpClassStat(n, 1, ind);
                n = n->next;
            }
        }
    }
}
