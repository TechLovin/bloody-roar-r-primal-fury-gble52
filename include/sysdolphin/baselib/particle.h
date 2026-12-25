#ifndef SYSDOLPHIN_BASELIB_PARTICLE_H
#define SYSDOLPHIN_BASELIB_PARTICLE_H

#include "common.h"

extern s32 psCallbackTable;
extern u16 psParticlePeak;
extern u16 psParticleCount;

void psInitDataBankLoad(s32 arg0, u16 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
void psInitDataBankLocate(u8 *arg0, s32 *arg1, s32 *arg2);
void psInitDataBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void psInit(s32 n);
void psExit(void);
void psEmitParticle(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f);
void psKillAllParticles(void);
void psClearTargetJObjs(void);
void psClearPointJObj(u8 *arg0);

#endif
