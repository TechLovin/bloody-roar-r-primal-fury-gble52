/* 0x8015A92C-0x8015B374. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/hash.h"
#include "sysdolphin/baselib/memory.h"
#include "dolphin/os.h"
#include "string.h"

typedef struct PoolHdr {
    /* 0x00 */ int size;
    /* 0x04 */ int used;
    /* 0x08 */ int free_cnt;
    /* 0x0C */ void **head;
    /* 0x10 */ struct PoolHdr *next;
} PoolHdr;

HSD_ClassInfo hsdClass = { { _hsdClassInfoInit } };

static void **classMemoryTable;
static s32 classMemoryTableSize;
static void *classInfoHash;

void ClassInfoInit(HSD_ClassInfo *info) {
    if (!(info->head.flags & 1)) {
        info->head.info_init();
    }
}

void hsdInitClassInfo(void *class_info, void *parent_info, char *library_name, char *class_name, int info_size, int obj_size) {
    HSD_ClassInfo *parent = parent_info;
    HSD_ClassInfo *info = class_info;
    info->head.flags = 1;
    info->head.library_name = library_name;
    info->head.class_name = class_name;
    info->head.obj_size = obj_size;
    info->head.info_size = info_size;
    info->head.parent = parent;
    info->head.child = NULL;
    info->head.next = NULL;
    info->head.nb_exist = 0;
    info->head.nb_peak = 0;
    if (parent != NULL) {
        if (!(parent->head.flags & 1)) {
            parent->head.info_init();
        }
        if (info->head.obj_size < parent->head.obj_size) {
            __assert("class.c", 0x5D, "class_info->head.obj_size >= parent_info->head.obj_size");
        }
        if (info->head.info_size < parent->head.info_size) {
            __assert("class.c", 0x5E, "class_info->head.info_size >= parent_info->head.info_size");
        }
        memcpy(&info->alloc, &parent->alloc, parent->head.info_size - sizeof(HSD_ClassInfoHead));
        info->head.next = parent->head.child;
        parent->head.child = info;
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

void *_hsdClassAlloc(HSD_ClassInfo *info) {
    void *piece = hsdAllocMemPiece(info->head.obj_size);

    if (piece != NULL) {
        info->head.nb_exist++;
        if (info->head.nb_exist > info->head.nb_peak) {
            info->head.nb_peak = info->head.nb_exist;
        }
    }
    return piece;
}

s32 _hsdClassInit(void *self) {
    return 0;
}

void _hsdClassRelease(void *self) {
}

void _hsdClassDestroy(void *self) {
    HSD_ClassInfo *info = ((HSD_Class *) self)->class_info;

    info->head.nb_exist--;
    hsdFreeMemPiece(self, info->head.obj_size);
}

void _hsdClassAmnesia(HSD_ClassInfo *info) {
    info->head.nb_exist = 0;
    info->head.nb_peak = 0;
    if (info == &hsdClass) {
        classMemoryTableSize = 0;
        classMemoryTable = NULL;
        classInfoHash = NULL;
    }
}

void _hsdClassInfoInit(void) {
    hsdInitClassInfo(&hsdClass, NULL, "sysdolphin_base_library", "hsd_class", sizeof(HSD_ClassInfo), sizeof(HSD_Class));
    hsdClass.alloc = _hsdClassAlloc;
    hsdClass.init = _hsdClassInit;
    hsdClass.release = _hsdClassRelease;
    hsdClass.destroy = _hsdClassDestroy;
    hsdClass.amnesia = _hsdClassAmnesia;
}

/* Hash table names used by a class registration function that the original linker stripped. */
char classInfoHashEntryName[] = "class_info";
char classInfoHashName[] = "info_hash";

static inline HSD_ClassInfo *hsdClassReady(HSD_ClassInfo *info) {
    if (!(info->head.flags & 1)) {
        info->head.info_init();
    }
    return info;
}

void *hsdNew(void *class_info) {
    extern void ClassInfoInit(HSD_ClassInfo *info); /* declared here: keeps the call below from being inlined */
    HSD_ClassInfo *info = class_info;
    void *arg = info;
    HSD_Class *obj;

    info = hsdClassReady(info);
    obj = info->alloc(arg);
    if (obj == NULL) {
        return NULL;
    }
    ClassInfoInit(info);
    memset(obj, 0, info->head.obj_size);
    obj->class_info = info;
    if (info->init(obj) < 0) {
        info->destroy(obj);
        return NULL;
    }
    return obj;
}

HSD_ClassInfo *hsdSearchClassInfo(char *class_name) {
    if (classInfoHash != NULL) {
        return (HSD_ClassInfo *) HSD_HashSearch(classInfoHash, class_name, NULL);
    }
    return NULL;
}

static inline void dumpClassInfo(HSD_ClassInfo *info, s32 level) {
    OSReport_PrintSpaces(level);
    OSReport("<class %s>\n", info->head.class_name);
    OSReport_PrintSpaces(level);
    OSReport("    info %d object %d nb_exist %d nb_peak %d\n", info->head.info_size, info->head.obj_size, info->head.nb_exist, info->head.nb_peak);
}

void hsdDumpClassStat(HSD_ClassInfo *info, s32 recursive, s32 level) {
    if (info == NULL) {
        hsdDumpClassStat(&hsdClass, 1, level);
        return;
    }
    if (info->head.flags & 1) {
        dumpClassInfo(info, level);
        if (recursive) {
            info = info->head.child;
            level += 2;
            while (info != NULL) {
                hsdDumpClassStat(info, 1, level);
                info = info->head.next;
            }
        }
    }
}
