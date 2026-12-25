#ifndef SYSDOLPHIN_BASELIB_PSAPPSRT_H
#define SYSDOLPHIN_BASELIB_PSAPPSRT_H

#include "common.h"

typedef struct RcObj RcObj;
struct RcObj {
    RcObj *next;
    RcObj *unk4;
    u8 pad8[0x2A];
    u16 refs;
    u8 pad34[0x20];
    RcObj *appsrt;
    u8 pad58[0x34];
    RcObj *unk8C;
    u8 pad90[0xC];
    void (*dtor)(RcObj *);
};

s32 psInitAppSRT(s32 arg0, s32 arg1);
void psFreeAppSRT(void);
s32 psAddGeneratorAppSRT_begin(void *arg0, s32 arg1);
s32 psAttachParticleAppSRT(RcObj *arg0, RcObj *arg1);
s32 psAttachGeneratorAppSRT(RcObj *arg0, RcObj *arg1);
s32 psRemoveParticleAppSRT(RcObj *arg0);
s32 psRemoveGeneratorSRT(RcObj *arg0);

#endif
