#ifndef SYSDOLPHIN_BASELIB_PSINTERPRET_H
#define SYSDOLPHIN_BASELIB_PSINTERPRET_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/particle.h"

void psKillGeneratorParticles(HSD_Generator *gp);
void psSetCallbackTable(s32 (**table)(HSD_Particle *));
void psSetUserFunc(HSD_Generator *gp, HSD_psUserFunc *userfunc);
HSD_Particle *psInterpretParticle(HSD_Particle *pp, HSD_Particle *prev);

#endif
