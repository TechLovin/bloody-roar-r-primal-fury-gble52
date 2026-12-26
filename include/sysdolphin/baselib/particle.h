#ifndef SYSDOLPHIN_BASELIB_PARTICLE_H
#define SYSDOLPHIN_BASELIB_PARTICLE_H

#include "common.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct Obj801657 {
    u8 pad0[4];
    u32 kind;
    u8 u8_;
    u8 texGroup;
    u8 poseNum;
    u8 palNum;
    s16 sizeCount;
    s16 primColCount;
    s16 envColCount;
    u8 primColR, primColG, primColB, primColA, envColR, envColG, envColB, envColA;
    u16 cmdWait;
    u8 pad1C;
    u8 linkNo;
    u16 idnum;
    u32 cmdList;
    s16 cmdPtr;
    s16 cmdMarkPtr;
    s16 pad28;
    s16 life;
    f32 vx, vy, vz, grav, fric, x, y, z, size, rotate;
    s16 u54;
    u8 u56, u57, u58, u59;
    s16 u5A, u5C, u5E;
    u8 pad60[4];
    f32 u64;
    s16 u68, u6A;
    u8 pad6C[8];
    s16 u74, u76, u78;
    u8 pad7A[2];
    u8 u7C, u7D, u7E, u7F;
    f32 u80x;
    f32 u84;
    void *gen;
    s32 u8C;
    s32 u90;
    s32 u94;
} Obj801657;
typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct Emitter { struct Emitter *next; u8 pad4[0x19]; u8 id; u8 pad1e[0x6A]; Own *own; void *x8c; } Emitter;

extern s32 psCallbackTable;
extern u16 psAppSRTPeak;
extern u16 psGeneratorPeak;
extern u16 psParticlePeak;
extern u16 psAppSRTCount;
extern u16 psGeneratorCount;
extern u16 psParticleCount;
extern HSD_JObj *psPointJObjs[8];

void psInitDataBankLoad(s32 arg0, u16 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
void psInitDataBankLocate(u8 *arg0, s32 *arg1, s32 *arg2);
void psInitDataBank(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void psInit(s32 n);
void psExit(void);
Obj801657 *psStartParticleSub(void **list, s32 linkNo, s32 bank, s32 id, s32 flag);
void psEmitParticle(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f);
Obj801657 *psStartParticle(s32 linkNo, s32 bank, s32 id);
void psKillParticle(Emitter *arg0);
void psKillAllParticles(void);
void psSetPointJObj(s32 idx, HSD_JObj *jobj);
void psSetTargetJObj(HSD_JObj *jobj, s32 idx);
void psClearTargetJObjs(void);
void psClearPointJObj(u8 *arg0);

#endif
