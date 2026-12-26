#ifndef SYSDOLPHIN_BASELIB_PSLIST_H
#define SYSDOLPHIN_BASELIB_PSLIST_H

#include "common.h"

typedef struct HSD_ParticlePslist {
    struct HSD_ParticlePslist *next;
    u32 kind;
    u8 pad8[0x15];
    u8 linkNo;
} HSD_ParticlePslist;
typedef struct SortNode { struct SortNode *next; u32 flags; } SortNode;

extern s32 psParticleLists[16];

s32 psInitParticleList(s32 n);
void psFreeParticleList(void);
void **psAllocParticle(void **arg0, s32 arg1);
void psRemoveParticle(HSD_ParticlePslist *pp, HSD_ParticlePslist *parent);
s32 psGetParticleList(s32 arg0);
SortNode *particleSort(s32 arg0, SortNode **arg1, SortNode **arg2);

#endif
