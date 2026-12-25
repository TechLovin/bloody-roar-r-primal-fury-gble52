#ifndef SYSDOLPHIN_BASELIB_PSLIST_H
#define SYSDOLPHIN_BASELIB_PSLIST_H

#include "common.h"

s32 psInitParticleList(s32 n);
void psFreeParticleList(void);
void **psAllocParticle(void **arg0, s32 arg1);
s32 psGetParticleList(s32 arg0);

#endif
