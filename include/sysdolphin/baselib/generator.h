#ifndef SYSDOLPHIN_GENERATOR_H
#define SYSDOLPHIN_GENERATOR_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/psappsrt.h"

typedef struct HSD_psTexGroup {
    /* 0x00 */ u32 num;
    /* 0x04 */ s32 fmt;
    /* 0x08 */ s32 tlutfmt;
    /* 0x0C */ u32 width;
    /* 0x10 */ u32 height;
    /* 0x14 */ u16 palnum; /* number of palettes; 0: one for each image */
    /* 0x16 */ u16 palflag; /* 1: one palette for all */
    /* 0x18 */ void *texTable[1];
} HSD_psTexGroup;

typedef struct HSD_psFormGroup {
    /* 0x0 */ u32 num;
    /* 0x4 */ u32 *formTable[1];
} HSD_psFormGroup;

struct HSD_Particle;

typedef struct HSD_psUserFunc {
    /* 0x0 */ s32 (*create)(struct HSD_Particle *);
    /* 0x4 */ s32 (*destroy)(struct HSD_Particle *);
    /* 0x8 */ s32 (*setParam)(struct HSD_Particle *, u8, f32);
} HSD_psUserFunc;

/* A generator as stored in a particle bank. */
typedef struct HSD_psCmdList {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 texGroup;
    /* 0x04 */ u16 genLife;
    /* 0x06 */ u16 life;
    /* 0x08 */ u32 kind;
    /* 0x0C */ f32 grav;
    /* 0x10 */ f32 fric;
    /* 0x14 */ f32 vx, vy, vz;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 random;
    /* 0x2C */ f32 size;
    /* 0x30 */ f32 param1;
    /* 0x34 */ f32 param2;
    /* 0x38 */ f32 param3;
    /* 0x3C */ u8 cmdList[1];
} HSD_psCmdList;

/* The particle banks (particle.c). */
extern s32 *psRefBanks[64];
extern HSD_psTexGroup **psTexBanks[64];
extern HSD_psFormGroup **psFormBanks[64];
extern s32 psCmdCounts[64];
extern HSD_psCmdList **psCmdBanks[64];

typedef struct HSD_Generator {
    /* 0x00 */ struct HSD_Generator *next;
    /* 0x04 */ u32 kind;
    /* 0x08 */ f32 random;
    /* 0x0C */ f32 count;
    /* 0x10 */ HSD_JObj *jobj;
    /* 0x14 */ u16 genLife;
    /* 0x16 */ u16 type;
    /* 0x18 */ u8 bank;
    /* 0x19 */ u8 linkNo;
    /* 0x1A */ u8 texGroup;
    /* 0x1B */ u8 pad1B;
    /* 0x1C */ u16 idnum;
    /* 0x1E */ u16 life;
    /* 0x20 */ u8 *cmdList;
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec vel;
    /* 0x3C */ f32 grav;
    /* 0x40 */ f32 fric;
    /* 0x44 */ f32 size;
    /* 0x48 */ f32 radius;
    /* 0x4C */ f32 angle;
    /* 0x50 */ u32 numChild;
    /* 0x54 */ HSD_psAppSRT *appsrt;
    /* 0x58 */ HSD_psUserFunc *userfunc;
    /* 0x5C */ u8 pad5C[4];
    /* 0x60 */ union {
        struct {
            f32 minAngle;
            f32 maxAngle;
            f32 height;
        } cone;
        struct {
            f32 x2, y2, z2;
        } line;
        struct {
            f32 speed;
        } disc;
        struct {
            f32 velZ; /* climb added every frame */
        } tornado;
        struct {
            f32 x, y, z;
            f32 mtx[3][3];
            u16 flag;
        } rect;
        struct {
            f32 speed;
            f32 latMid;
            f32 latRange;
            f32 lonMid;
            f32 lonRange;
        } sphere;
    } aux;
} HSD_Generator;

extern HSD_Generator *psGenerators;

static inline f32 gen_fabsf(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

u16 psGetNewIDNum(void);
void psInitGenerators(s32 n);
void psFreeGenerators(void);
HSD_Generator *psUnlinkGenerator(HSD_Generator *gp, HSD_Generator *prev);
void psKillGenerator(HSD_Generator *gp);
void psKillAllGenerators(void);
f32 psEmitParticles(HSD_Generator *gp);
HSD_Generator *psStartGeneratorJObj(s32 a, s32 b, s32 c, HSD_JObj *jobj);
HSD_Generator *psStartGeneratorJObjDelayed(s32 a, s32 b, s32 c, HSD_JObj *jobj);
void psSetCamera(HSD_CObj *cobj);

HSD_Generator *psStartGenerator(s32 linkNo, s32 bank, s32 id);

#endif
