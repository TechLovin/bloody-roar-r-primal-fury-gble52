#ifndef SYSDOLPHIN_BASELIB_PSINTERPRET_H
#define SYSDOLPHIN_BASELIB_PSINTERPRET_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/particle.h"

typedef struct HSD_Particle {
    struct HSD_Particle *next;
    u32 kind;
    u8 bank;
    u8 texGroup;
    u8 poseNum;
    u8 palNum;
    u16 sizeCount;
    u16 primColCount;
    u16 envColCount;
    GXColor primCol;
    GXColor envCol;
    u16 cmdWait;
    u8 loopCount;
    u8 linkNo;
    u16 idnum;
    u8 *cmdList;
    u16 cmdPtr;
    u16 cmdMarkPtr;
    u16 cmdLoopPtr;
    u16 life;
    Vec vel;
    f32 grav;
    f32 fric;
    Vec pos;
    f32 size;
    f32 rotate;
    u16 aCmpCount;
    u8 aCmpMode;
    u8 aCmpParam1;
    u8 aCmpParam2;
    u8 pJObjOfs;
    u16 matColCount;
    u16 ambColCount;
    u16 rotateCount;
    f32 sizeTarget;
    f32 rotateTarget;
    u16 primColRemain;
    u16 envColRemain;
    GXColor primColTarget;
    GXColor envColTarget;
    u16 matColRemain;
    u16 ambColRemain;
    u16 aCmpRemain;
    u8 aCmpParam1Target;
    u8 aCmpParam2Target;
    u8 matRGB;
    u8 matA;
    u8 ambRGB;
    u8 ambA;
    u8 matRGBTarget;
    u8 matATarget;
    u8 ambRGBTarget;
    u8 ambATarget;
    f32 trail;
    HSD_Generator *gen;
    HSD_psAppSRT *appsrt;
    f32 *userdata;
    s32 (*callback)(struct HSD_Particle *);
} HSD_Particle;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;

void psKillGeneratorParticles(E2 *arg0);
void psSetCallbackTable(s32 arg0);
void psSetUserFunc(void *arg0, s32 arg1);
HSD_Particle *psInterpretParticle(HSD_Particle *pp, HSD_Particle *prev);

#endif
