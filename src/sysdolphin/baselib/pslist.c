/* 0x801708F0-0x801710F0. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/pslist.h"

static s32 psListChanged[16];
static HSD_Particle *psParticleTails[16];
HSD_Particle *psParticleLists[16];

static HSD_Particle *psParticleFree;

s32 psInitParticleList(s32 n) {
    int i;
    s32 j;
    HSD_Particle *p;
    for (i = 0; i < 16; i++) {
        psParticleLists[i] = NULL;
        psListChanged[i] = 0;
        psParticleTails[i] = NULL;
    }
    psParticleFree = NULL;
    for (j = n - 1; j >= 0; j--) {
        p = (HSD_Particle *) HSD_MemAlloc(sizeof(HSD_Particle));
        memset(p, 0, sizeof(HSD_Particle));
        if (p == NULL) {
            return -1;
        }
        p->next = psParticleFree;
        psParticleFree = p;
    }
    return j;
}

void psFreeParticleList(void) {
    HSD_Particle *p;
    HSD_Particle *next;
    int i;

    for (p = psParticleFree; p != NULL; p = next) {
        next = p->next;
        HSD_Free(p);
    }
    psParticleFree = NULL;
    for (i = 0; i < 16; i++) {
        for (p = psParticleLists[i]; p != NULL; p = next) {
            next = p->next;
            HSD_Free(p);
        }
        psParticleLists[i] = NULL;
        psListChanged[i] = 0;
        psParticleTails[i] = NULL;
    }
}

HSD_Particle *psAllocParticle(HSD_Particle *prev, s32 linkNo) {
    HSD_Particle *pp;
    if (psParticleFree == NULL) {
        psParticleFree = (HSD_Particle *) HSD_MemAlloc(sizeof(HSD_Particle));
        memset(psParticleFree, 0, sizeof(HSD_Particle));
    }
    pp = psParticleFree;
    if (psParticleFree == NULL) {
        return NULL;
    }
    psParticleCount += 1;
    if (psParticleCount > psParticlePeak) {
        psParticlePeak = psParticleCount;
    }
    psParticleFree = pp->next;
    if (prev == NULL) {
        pp->next = psParticleLists[linkNo];
        psParticleLists[linkNo] = pp;
    } else {
        pp->next = prev->next;
        prev->next = pp;
    }
    psListChanged[linkNo] = 1;
    return pp;
}

typedef struct SortBucket {
    /* 0x0 */ HSD_Particle *head;
    /* 0x4 */ HSD_Particle *tail;
} SortBucket;
void psRemoveParticle(HSD_Particle *pp, HSD_Particle *parent) {
    psListChanged[pp->linkNo] = 1;
    if (parent == NULL) {
        if (psParticleLists[pp->linkNo] != pp) {
            __assert("pslist.c", 0x8A, "activeParticle[pp->linkNo] == pp");
        }
        psParticleLists[pp->linkNo] = pp->next;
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

HSD_Particle *psGetParticleList(s32 linkNo) {
    s32 ok = 0;
    if (linkNo >= 0 && linkNo < 0x10) {
        ok = 1;
    }
    if (ok == 0) {
        __assert("pslist.c", 0x9A, "linkNo >= 0 && linkNo < PS_NUM_LINK");
    }
    return psParticleLists[linkNo];
}



/* bucket of a particle in particleSort: bits 25-27 of kind, those with bit 3 set first */
static inline int sortKey(HSD_Particle *pp) {
    return ((pp->kind >> 25) & 7) + ((pp->kind & 8) ? 0 : 1) * 8;
}

HSD_Particle *particleSort(s32 linkNo, HSD_Particle **first, HSD_Particle **second) {
    SortBucket b[16];
    HSD_Particle *cur;
    HSD_Particle *nxt;
    HSD_Particle *h0, *h1;
    HSD_Particle *tail0, *tail1;
    HSD_Particle *r;
    s32 i, k;
    SortBucket *p;
    cur = psParticleLists[linkNo];
    if (psListChanged[linkNo] == 0) {
        if (cur == NULL) {
            *first = NULL;
            *second = NULL;
            return NULL;
        }
        if (cur->kind & 8) {
            *first = cur;
        } else {
            *first = NULL;
        }
        *second = psParticleTails[linkNo];
        return cur;
    }
    psListChanged[linkNo] = 0;
    if (cur == NULL) {
        psParticleTails[linkNo] = NULL;
        *first = NULL;
        *second = NULL;
        return NULL;
    }
    memset(b, 0, sizeof(b));
    k = sortKey(cur);
    b[k].head = cur;
    nxt = cur->next;
    while (nxt != NULL) {
        if ((cur->kind ^ nxt->kind) & 0x0E000008) {
            b[k].tail = cur;
            k = sortKey(nxt);
            if (b[k].head == NULL) {
                b[k].head = nxt;
            } else {
                b[k].tail->next = nxt;
            }
        }
        cur = nxt;
        nxt = nxt->next;
    }
    b[k].tail = cur;
    tail0 = NULL; h0 = NULL; tail1 = NULL; h1 = NULL;
    p = b;
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h0 == NULL) h0 = p->head; else tail0->next = p->head;
            tail0 = p->tail;
        }
    }
    p = &b[8];
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h1 == NULL) h1 = p->head; else tail1->next = p->head;
            tail1 = p->tail;
        }
    }
    r = NULL;
    if (tail0 != NULL) {
        r = h0;
        tail0->next = h1;
    }
    if (tail1 != NULL) {
        if (r == NULL) r = h1;
        tail1->next = NULL;
    }
    psParticleLists[linkNo] = r;
    psParticleTails[linkNo] = h1;
    *first = h0;
    *second = h1;
    return r;
}

