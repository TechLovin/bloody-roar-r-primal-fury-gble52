/* 0x801708F0-0x801710F0. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern s32 HSD_MemAlloc(s32);
extern char lbl_801A84F0[];
extern char lbl_801A8534[];
extern s32 psParticleLists[];
void __assert(void *, int, void *);
extern u16 psParticlePeak;
extern u16 psParticleCount;
extern void *psParticleFree;
s32 psGetParticleList(s32 arg0);
typedef struct PoolObj {
    struct PoolObj *next;
    s32 unk4;
    f32 unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    u8 unk30;
    u8 unk31;
    s16 unk32;
    u8 pad34[0x68];
    s32 unk9C;
    s16 unkA0;
    u8 unkA2;
} PoolObj;
void HSD_Free(void *);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_Free(void *);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
void __assert(void *a, int b, void *c);

extern void HSD_Free(void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
static u32 psListChanged[16];
static u32 lbl_801FCD88[16];
s32 psParticleLists[16];
extern void *psParticleFree;
s32 psInitParticleList(s32 n) {
    int i;
    s32 j;
    void **p;
    for (i = 0; i < 16; i++) {
        psParticleLists[i] = 0;
        psListChanged[i] = 0;
        lbl_801FCD88[i] = 0;
    }
    psParticleFree = NULL;
    for (j = n - 1; j >= 0; j--) {
        p = (void **)HSD_MemAlloc(0x98);
        memset(p, 0, 0x98);
        if (p == NULL) {
            return -1;
        }
        *p = psParticleFree;
        psParticleFree = p;
    }
    return j;
}

extern u32 psListChanged[];
extern void *psParticleFree;
void psFreeParticleList(void) {
    PoolObj *p;
    PoolObj *next;
    int i;

    for (p = psParticleFree; p != NULL; p = next) {
        next = p->next;
        HSD_Free(p);
    }
    psParticleFree = NULL;
    for (i = 0; i < 16; i++) {
        for (p = (PoolObj *)psParticleLists[i]; p != NULL; p = next) {
            next = p->next;
            HSD_Free(p);
        }
        psParticleLists[i] = 0;
        psListChanged[i] = 0;
        lbl_801FCD88[i] = 0;
    }
}

void **psAllocParticle(void **arg0, s32 arg1) {
    void **n;
    if (psParticleFree == NULL) {
        psParticleFree = (void *)HSD_MemAlloc(0x98);
        memset(psParticleFree, 0, 0x98);
    }
    n = psParticleFree;
    if (psParticleFree == NULL) {
        return NULL;
    }
    psParticleCount += 1;
    if (psParticleCount > psParticlePeak) {
        psParticlePeak = psParticleCount;
    }
    psParticleFree = *n;
    if (arg0 == NULL) {
        *n = (void *)psParticleLists[arg1];
        psParticleLists[arg1] = (s32)n;
    } else {
        *n = *arg0;
        *arg0 = n;
    }
    psListChanged[arg1] = 1;
    return n;
}

typedef struct HSD_Particle {
    struct HSD_Particle *next;
    u32 kind;
    u8 pad8[0x15];
    u8 linkNo;
} HSD_Particle;
typedef struct SortNode { struct SortNode *next; u32 flags; } SortNode;
typedef struct SortBucket { SortNode *head; SortNode **tail; } SortBucket;
typedef struct SortLists {
    s32 dirty[16];
    SortNode *tail[16];
    SortNode *head[16];
} SortLists;
void psRemoveParticle(HSD_Particle *pp, HSD_Particle *parent) {
    psListChanged[pp->linkNo] = 1;
    if (parent == NULL) {
        if ((HSD_Particle *)psParticleLists[pp->linkNo] != pp) {
            __assert("pslist.c", 0x8A, "activeParticle[pp->linkNo] == pp");
        }
        psParticleLists[pp->linkNo] = (s32)pp->next;
    } else {
        if (parent->next != pp) {
            __assert("pslist.c", 0x8D, "parent->next == pp");
        }
        parent->next = pp->next;
    }
    pp->next = psParticleFree;
    psParticleFree = pp;
    psParticleCount -= 1;
}

s32 psGetParticleList(s32 arg0) {
    s32 ok = 0;
    if (arg0 >= 0 && arg0 < 0x10) {
        ok = 1;
    }
    if (ok == 0) {
        __assert(lbl_801A84F0, 0x9A, lbl_801A8534);
    }
    return psParticleLists[arg0];
}

#pragma push
#pragma dont_inline on
SortNode *particleSort(s32 arg0, SortNode **arg1, SortNode **arg2) {
    SortLists *t = (SortLists *)psListChanged;
    SortBucket b[16];
    SortNode *cur;
    SortNode *nxt;
    SortNode *h0, *h1;
    SortNode **t0, **t1;
    SortNode *r;
    s32 i, k;
    SortBucket *p;
    cur = t->head[arg0];
    if (t->dirty[arg0] == 0) {
        if (cur == NULL) {
            *arg1 = NULL;
            *arg2 = NULL;
            return NULL;
        }
        if (cur->flags & 8) {
            *arg1 = cur;
        } else {
            *arg1 = NULL;
        }
        *arg2 = t->tail[arg0];
        return cur;
    }
    k = 0;
    t->dirty[arg0] = 0;
    if (cur == NULL) {
        t->tail[arg0] = NULL;
        *arg1 = NULL;
        *arg2 = NULL;
        return NULL;
    }
    memset(b, 0, sizeof(b));
    k = ((cur->flags >> 25) & 7) + ((cur->flags & 8) ? k : 1) * 8;
    b[k].head = cur;
    nxt = cur->next;
    while (nxt != NULL) {
        if ((cur->flags ^ nxt->flags) & 0x0E000008) {
            b[k].tail = (SortNode **)cur;
            k = ((nxt->flags >> 25) & 7) + ((nxt->flags & 8) ? 0 : 1) * 8;
            if (b[k].head == NULL) {
                b[k].head = nxt;
            } else {
                *(SortNode **)b[k].tail = nxt;
            }
        }
        cur = nxt;
        nxt = nxt->next;
    }
    b[k].tail = (SortNode **)cur;
    t0 = NULL; h0 = NULL; t1 = NULL; h1 = NULL;
    p = b;
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h0 == NULL) h0 = p->head; else *t0 = p->head;
            t0 = p->tail;
        }
    }
    p = &b[8];
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h1 == NULL) h1 = p->head; else *t1 = p->head;
            t1 = p->tail;
        }
    }
    r = NULL;
    if (t0 != NULL) {
        r = h0;
        *t0 = h1;
    }
    if (t1 != NULL) {
        if (r == NULL) r = h1;
        *t1 = NULL;
    }
    t->head[arg0] = r;
    t->tail[arg0] = h1;
    *arg1 = h0;
    *arg2 = h1;
    return r;
}
#pragma pop
