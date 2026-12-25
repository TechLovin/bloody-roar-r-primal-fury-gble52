/* 0x801588A4-0x80159278. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

typedef struct BlobHdr {
    u32 size;
    u32 f4;
    u32 n8;
    u32 nC;
    u32 n10;
    u32 f14[3];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
} BlobHdr;
extern void OSReport(const char *, ...);
extern char lbl_801A73B0[];
typedef struct RelocFile {
    u32 size;
    u32 n4;
    u32 n8;
    u32 nC;
    u32 n10;
    u32 pad14[3];
    u32 p20;
    u32 *p24;
    u32 p28;
    u32 p2C;
    u32 p30;
    u32 pad34[2];
    u32 flags;
    u8 *base;
} RelocFile;
extern s32 HSD_MemAlloc(s32);
extern void *memcpy(void *, const void *, u32);
typedef struct PoolEnt { s32 id; s32 off; } PoolEnt;
typedef struct PoolA {
    u8 pad0[4];
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u8 pad14[0xC];
    s32 f20;
    u8 pad24[8];
    PoolEnt *f2C;
    s32 f30;
} PoolA;
typedef struct PoolB {
    u8 pad0[0xC];
    u32 fC;
    u8 pad10[0x10];
    s32 f20;
    u8 pad24[4];
    PoolEnt *f28;
    u8 pad2C[4];
    s32 f30;
} PoolB;
typedef struct Pool9100 {
    u8 pad0[0xC];
    u32 fC;
    u32 f10;
    u8 pad14[0xC];
    s32 f20;
    u8 pad24[4];
    PoolEnt *f28;
    PoolEnt *f2C;
    s32 f30;
    struct Pool9100 *next;
    s32 name;
} Pool9100;
extern s32 strcmp(s32, s32);

static inline s32 pool_name9100(Pool9100 *p, u32 i) {
    if (((s32)i < 0) || (p->f10 <= i)) {
        return 0;
    }
    return p->f30 + p->f2C[i].off;
}

static inline s32 pool_id9100(Pool9100 *p, s32 name) {
    u32 j;
    for (j = 0; j < p->fC; j++) {
        if (strcmp(p->f30 + p->f28[j].off, name) == 0) {
            return p->f20 + p->f28[j].id;
        }
    }
    return 0;
}

void HSD_Free(void *);
void HSD_Free(void *);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);

static inline void Locate(RelocFile *f) {
    u32 i;
    u32 *p;

    for (i = 0; i < f->n8; i++) {
        p = (u32 *)((u8 *)f->p20 + f->p24[i]);
        *p += f->p20;
    }
}

s32 HSD_ArchiveParse(RelocFile *f, u8 *data, u32 size) {
    u32 off;
    if (f == NULL) {
        return -1;
    }
    memset(f, 0, sizeof(RelocFile));
    f->flags |= 1;
    memcpy(f, data, 0x20);
    if (f->size != size) {
        OSReport(lbl_801A73B0);
        return -1;
    }
    off = 0x20;
    if (f->n4 != 0) {
        f->p20 = (u32)(data + off);
        off = f->n4 + off;
    }
    if (f->n8 != 0) {
        f->p24 = (u32 *)(data + off);
        off += f->n8 * 4;
    }
    if (f->nC != 0) {
        f->p28 = (u32)(data + off);
        off += f->nC * 8;
    }
    if (f->n10 != 0) {
        f->p2C = (u32)(data + off);
        off += f->n10 * 8;
    }
    if (off < f->size) {
        f->p30 = (u32)(data + off);
    }
    f->base = data;
    Locate(f);
    return 0;
}

s32 HSD_ArchiveGetPublicAddress(PoolB *arg0, s32 arg1) {
    s32 strcmp(s32, s32);
    u32 i;

    for (i = 0; i < arg0->fC; i++) {
        if (strcmp(arg0->f30 + arg0->f28[i].off, arg1) == 0) {
            return arg0->f20 + arg0->f28[i].id;
        }
    }
    return 0;
}

s32 HSD_ArchiveGetExtern(PoolA *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg0->f10 <= (u32) arg1)) {
        return 0;
    }
    return arg0->f30 + arg0->f2C[arg1].off;
}

void HSD_ArchiveLocateExtern(PoolA *arg0, s32 arg1, u32 arg2) {
    u32 offset = -1;
    u32 next;
    int i;

    for (i = 0; i < arg0->f10; i++) {
        if (strcmp(arg1, arg0->f30 + arg0->f2C[i].off) == 0) {
            offset = arg0->f2C[i].id;
            break;
        }
    }
    if (offset == -1) {
        return;
    }
    while (offset != -1 && offset < arg0->f4) {
        next = *(u32 *)(arg0->f20 + offset);
        *(u32 *)(arg0->f20 + offset) = arg2;
        offset = next;
    }
}

extern s32 DVDOpen(const char *, void *);
extern void DVDClose(void *);
extern u32 DVDReadPrio(void *, void *, u32, u32, u32);
void archiveFree(void *);
void *archiveLoadFile(const char *name) {
    u32 fi[15];
    char *lbl = lbl_801A73B0;
    RelocFile *h;
    u32 size, off;
    u32 length;

    OSReport(lbl + 0x44, name);
    if (!DVDOpen(name, fi)) {
        OSReport(lbl + 0x5C);
        return NULL;
    }
    h = (RelocFile *)HSD_MemAlloc(sizeof(RelocFile));
    if (h != NULL) {
        memset(h, 0, sizeof(RelocFile));
        if (DVDReadPrio(fi, h, 0x20, 0, 2) != 0x20) {
            OSReport(lbl + 0x70);
            goto fail;
        }
        length = fi[13];
        if (h->size != length) {
            OSReport(lbl + 0x9C);
            goto fail;
        }
        off = 0x20;
        size = h->n4;
        h->p20 = HSD_MemAlloc(ROUND_UP_32(size));
        if (h->p20 == 0) goto fail;
        h->base = NULL;
        if (DVDReadPrio(fi, (void *)h->p20, ROUND_UP_32(size), off, 2) < size) {
            OSReport(lbl + 0xE0);
            goto fail;
        }
        off += size;
        if (h->n8 != 0) {
            size = h->n8 * 4;
            h->p24 = (u32 *)HSD_MemAlloc(ROUND_UP_32(size));
            if (h->p24 == NULL) goto fail;
            if (DVDReadPrio(fi, h->p24, ROUND_UP_32(size), off, 2) < size) {
                OSReport(lbl + 0x110);
                goto fail;
            }
            off += size;
        }
        if (h->nC != 0) {
            size = h->nC * 8;
            h->p28 = HSD_MemAlloc(ROUND_UP_32(size));
            if (h->p28 == 0) goto fail;
            if (DVDReadPrio(fi, (void *)h->p28, ROUND_UP_32(size), off, 2) < size) {
                OSReport(lbl + 0x140);
                goto fail;
            }
            off += size;
        }
        if (h->n10 != 0) {
            size = h->n10 * 8;
            h->p2C = HSD_MemAlloc(ROUND_UP_32(size));
            if (h->p2C == 0) goto fail;
            if (DVDReadPrio(fi, (void *)h->p2C, ROUND_UP_32(size), off, 2) < size) {
                OSReport(lbl + 0x170);
                goto fail;
            }
            off += size;
        }
        size = h->size - off;
        if (size != 0) {
            h->p30 = HSD_MemAlloc(ROUND_UP_32(size));
            if (h->p30 == 0) goto fail;
            if (DVDReadPrio(fi, (void *)h->p30, ROUND_UP_32(size), off, 2) < size) {
                OSReport(lbl + 0x1A0);
                goto fail;
            }
        }
        size = strlen(name);
        h->pad34[1] = HSD_MemAlloc(size + 1);
        if (h->pad34[1] != 0) {
            memcpy((void *)h->pad34[1], name, size + 1);
            Locate(h);
            return h;
        }
    }
fail:
    DVDClose(fi);
    if (h != NULL) {
        archiveFree(h);
    }
    return NULL;
}

void archiveFree(void *arg0) {
    char *p = arg0;
    if (p != 0) {
        if (!(*(u32 *)(p + 0x3C) & 1)) {
            if (*(void **)(p + 0x20) != 0) HSD_Free(*(void **)(p + 0x20));
            if (*(void **)(p + 0x24) != 0) HSD_Free(*(void **)(p + 0x24));
            if (*(void **)(p + 0x28) != 0) HSD_Free(*(void **)(p + 0x28));
            if (*(void **)(p + 0x2C) != 0) HSD_Free(*(void **)(p + 0x2C));
            if (*(void **)(p + 0x30) != 0) HSD_Free(*(void **)(p + 0x30));
            if (*(void **)(p + 0x38) != 0) HSD_Free(*(void **)(p + 0x38));
        }
        HSD_Free(arg0);
    }
}

void archiveLoadDefault(void) {
    M2C_UNK archiveLoadFile();
    archiveLoadFile();
}

static char archiveExternName[0x400];
static char lbl_801FBA18[0x400];
void strcpy();
char *strchr(const char *, int);
typedef Pool9100 *(*CreateArchiveFn)(char *, void *);
void archiveLoadExterns(Pool9100 *arg0, Pool9100 *head, CreateArchiveFn create, void *ctx) {
    Pool9100 *n;
    char *c;
    u32 name;
    Pool9100 *cur;
    Pool9100 *prev;
    u32 i;

    if (head == NULL) {
        head = arg0;
    }
    if (create == NULL) {
        create = (CreateArchiveFn)archiveLoadDefault;
        ctx = head;
    }
    for (i = 0; i < arg0->f10; i++) {
        name = pool_name9100(arg0, i);
        if (name != 0) {
            strcpy(archiveExternName, name);
            c = strchr(archiveExternName, ':');
            if (c != NULL) {
                *c = 0;
            }
            prev = NULL;
            for (cur = head; cur != NULL; cur = cur->next) {
                if (strcmp(cur->name, (s32)archiveExternName) == 0) {
                    break;
                }
                prev = cur;
            }
            if (cur == NULL) {
                n = create(archiveExternName, ctx);
                if (n != NULL) {
                    n->next = NULL;
                    if (prev != NULL) {
                        prev->next = n;
                    }
                    archiveLoadExterns(n, head, create, ctx);
                }
            }
        }
    }
}

void archiveLinkExterns(Pool9100 *arg0, Pool9100 *arg1) {
    void HSD_ArchiveLocateExtern(void *, s32, s32);
    extern void strcpy();
    s32 res;
    char *c;
    u32 i;
    Pool9100 *cur;
    u32 name;

    if (arg1 == NULL) {
        arg1 = arg0;
    }
    for (; arg0 != NULL; arg0 = arg0->next) {
        for (i = 0; i < arg0->f10; i++) {
            name = pool_name9100(arg0, i);
            if (name != 0) {
                strcpy(lbl_801FBA18, name);
                c = strchr(lbl_801FBA18, ':');
                if (c != NULL) {
                    *c = 0;
                    c++;
                }
                for (cur = arg1; cur != NULL; cur = cur->next) {
                    if (strcmp(cur->name, (s32)lbl_801FBA18) == 0) {
                        if (c != NULL) {
                            res = pool_id9100(cur, (s32)c);
                        } else {
                            res = cur->f20;
                        }
                        HSD_ArchiveLocateExtern(arg0, name, res);
                    }
                }
            }
        }
    }
}
