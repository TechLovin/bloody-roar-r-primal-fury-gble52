/* 0x801588A4-0x80159278. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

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
typedef struct NodeFB0 { u8 pad0[0x34]; struct NodeFB0 *next; s32 name; } NodeFB0;
typedef NodeFB0 *(*CreateFB0)(char *, void *);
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
s32 HSD_ArchiveParse(RelocFile *f, u8 *data, u32 size) {
    u32 off;
    u32 i;
    u32 idx;
    if (f == NULL) {
        return -1;
    }
    memset(f, 0, 0x44);
    f->flags |= 1;
    memcpy(f, data, 0x20);
    if (f->size != size) {
        OSReport(lbl_801A73B0);
        return -1;
    }
    off = 0x20;
    if (f->n4 != 0) {
        f->p20 = (u32)(data + 0x20);
        off = f->n4 + 0x20;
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
    for (i = idx = 0; i < f->n8; i++, idx += 4) {
        u32 b = f->p20;
        unsigned short e = *(u32 *)((u8 *)f->p24 + idx);
        u32 *p = (u32 *)(b + e);
        *p += b;
    }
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

static inline u32 *pool_data(PoolA *p, u32 offset) {
    return (u32 *)(p->f20 + offset);
}

static inline u32 pool_extern_id(PoolA *p, u32 i) {
    return p->f2C[i].id;
}

void HSD_ArchiveLocateExtern(PoolA *arg0, s32 arg1, u32 arg2) {
    s32 strcmp(s32, s32);
    u32 offset = -1;
    u32 i;
    u32 *p;

    for (i = 0; i < arg0->f10; i++) {
        if (strcmp(arg1, pool_symbol(arg0, arg0->f2C[i].off)) == 0) {
            offset = arg0->f2C[i].id;
            break;
        }
    }
    if (offset == -1) {
        return;
    }
    while (offset != -1 && offset < arg0->f4) {
        p = (u32 *)(arg0->f20 + offset);
        offset = *p;
        *p = arg2;
    }
}

extern s32 DVDOpen(const char *, void *);
extern void DVDClose(void *);
extern u32 DVDReadPrio(void *, void *, u32, u32, u32);
void fn_80158EF0(void *);
void *fn_80158BB4(const char *name) {
    u32 fi[15];
    char *lbl = (char *)lbl_801A73B0;
    BlobHdr *h;
    u32 len, a, off;
    u32 i;
    s32 pad;
    OSReport(lbl + 0x44, name);
    if (!DVDOpen(name, fi)) {
        OSReport(lbl + 0x5C);
        return 0;
    }
    h = (BlobHdr *)HSD_MemAlloc(0x44);
    if (h) {
        memset(h, 0, 0x44);
        if (DVDReadPrio(fi, h, 0x20, 0, 2) != 0x20) {
            OSReport(lbl + 0x70);
            goto fail;
        }
        if (h->size != fi[13]) {
            OSReport(lbl + 0x9C);
            goto fail;
        }
        len = h->f4;
        a = (len + 0x1F) & ~0x1F;
        h->f20 = HSD_MemAlloc(a);
        if (h->f20) {
            h->f40 = 0;
            if (DVDReadPrio(fi, (void *)h->f20, a, 0x20, 2) < len) {
                OSReport(lbl + 0xE0);
                goto fail;
            }
            off = len + 0x20;
            if (h->n8) {
                len = h->n8 * 4;
                a = (len + 0x1F) & ~0x1F;
                h->f24 = HSD_MemAlloc(a);
                if (!h->f24) goto fail;
                if (DVDReadPrio(fi, (void *)h->f24, a, off, 2) < len) {
                    OSReport(lbl + 0x110);
                    goto fail;
                }
                off += len;
            }
            if (h->nC) {
                len = h->nC * 8;
                a = (len + 0x1F) & ~0x1F;
                h->f28 = HSD_MemAlloc(a);
                if (!h->f28) goto fail;
                if (DVDReadPrio(fi, (void *)h->f28, a, off, 2) < len) {
                    OSReport(lbl + 0x140);
                    goto fail;
                }
                off += len;
            }
            if (h->n10) {
                len = h->n10 * 8;
                a = (len + 0x1F) & ~0x1F;
                h->f2C = HSD_MemAlloc(a);
                if (!h->f2C) goto fail;
                if (DVDReadPrio(fi, (void *)h->f2C, a, off, 2) < len) {
                    OSReport(lbl + 0x170);
                    goto fail;
                }
                off += len;
            }
            len = h->size - off;
            if (len) {
                a = (len + 0x1F) & ~0x1F;
                h->f30 = HSD_MemAlloc(a);
                if (!h->f30) goto fail;
                if (DVDReadPrio(fi, (void *)h->f30, a, off, 2) < len) {
                    OSReport(lbl + 0x1A0);
                    goto fail;
                }
            }
            len = strlen(name);
            h->f38 = HSD_MemAlloc(len + 1);
            if (h->f38) {
                memcpy((void *)h->f38, name, len + 1);
                for (i = 0; i < h->n8; i++) {
                    u32 base = h->f20;
                    u32 o = ((u32 *)h->f24)[i];
                    *(u32 *)(base + o) = *(u32 *)(base + o) + base;
                }
                return h;
            }
        }
    }
fail:
    DVDClose(fi);
    if (h) fn_80158EF0(h);
    return 0;
}

void fn_80158EF0(void *arg0) {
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

void fn_80158F90(void) {
    M2C_UNK fn_80158BB4();
    fn_80158BB4();
}

extern u8 lbl_801FB618[];
void strcpy(void *);
char *strchr(const char *, int);
void fn_80158FB0(PoolA *arg0, NodeFB0 *head, CreateFB0 create, void *ctx) {
    NodeFB0 *n;
    char *c;
    u32 name;
    NodeFB0 *prev;
    NodeFB0 *cur;
    char *buf = (char *)lbl_801FB618;
    u32 i;

    if (head == NULL) {
        head = (NodeFB0 *)arg0;
    }
    if (create == NULL) {
        create = (CreateFB0)fn_80158F90;
        ctx = head;
    }
    for (i = 0; i < arg0->f10; i++) {
        if (((s32)i < 0) || (arg0->f10 <= i)) {
            name = 0;
        } else {
            name = arg0->f30 + arg0->f2C[i].off;
        }
        if (name != 0) {
            strcpy(buf);
            c = strchr(buf, 0x3A);
            if (c != NULL) {
                *c = 0;
            }
            prev = NULL;
            for (cur = head; cur != NULL; cur = cur->next) {
                if (strcmp(cur->name, (s32)buf) == 0) {
                    break;
                }
                prev = cur;
            }
            if (cur == NULL) {
                n = create(buf, ctx);
                if (n != NULL) {
                    n->next = NULL;
                    if (prev != NULL) {
                        prev->next = n;
                    }
                    fn_80158FB0(arg0, head, create, ctx);
                }
            }
        }
    }
}

void fn_80159100(Pool9100 *arg0, Pool9100 *arg1) {
    void HSD_ArchiveLocateExtern(void *, s32, s32);
    extern void strcpy();
    s32 res;
    char *c;
    u32 i;
    Pool9100 *cur;
    char *base = (char *)lbl_801FB618;
    u32 name;

    if (arg1 == NULL) {
        arg1 = arg0;
    }
    for (; arg0 != NULL; arg0 = arg0->next) {
        for (i = 0; i < arg0->f10; i++) {
            name = pool_name9100(arg0, i);
            if (name != 0) {
                strcpy(base + 0x400, name);
                c = strchr(base + 0x400, 0x3A);
                if (c != NULL) {
                    *c = 0;
                    c++;
                }
                for (cur = arg1; cur != NULL; cur = cur->next) {
                    if (strcmp(cur->name, (s32)(base + 0x400)) == 0) {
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
