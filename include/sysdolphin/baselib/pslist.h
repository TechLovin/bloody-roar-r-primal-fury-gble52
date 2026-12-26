#ifndef SYSDOLPHIN_BASELIB_PSLIST_H
#define SYSDOLPHIN_BASELIB_PSLIST_H

#include "common.h"
#include "sysdolphin/baselib/particle.h"

extern HSD_Particle *psParticleLists[16];

s32 psInitParticleList(s32 n);
void psFreeParticleList(void);
HSD_Particle *psAllocParticle(HSD_Particle *prev, s32 linkNo);
void psRemoveParticle(HSD_Particle *pp, HSD_Particle *parent);
HSD_Particle *psGetParticleList(s32 linkNo);
HSD_Particle *particleSort(s32 linkNo, HSD_Particle **first, HSD_Particle **second);

#endif
