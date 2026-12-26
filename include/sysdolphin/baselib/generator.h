#ifndef SYSDOLPHIN_GENERATOR_H
#define SYSDOLPHIN_GENERATOR_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/particle.h"

typedef struct HSD_psTexGroup {
    u32 num;
    s32 fmt;
    s32 tlutfmt;
    u32 width;
    u32 height;
    u16 unk14;
    u16 palnum;
    void *texTable[1];
} HSD_psTexGroup;

typedef struct HSD_psFormGroup {
    u32 num;
    u32 *formTable[1];
} HSD_psFormGroup;

typedef struct HSD_psAppSRT {
    struct HSD_psAppSRT *next;
    struct HSD_Generator *gp;
    Vec translate;
    f32 rot[4];
    Vec scale;
    u8 status;
    u8 frame;
    u16 usedCount;
    Mtx mtx;
    Mtx mmtx;
    f32 size_x;
    f32 size_y;
    u8 pad9C[6];
    u8 billboard;
} HSD_psAppSRT;

struct HSD_Particle;

typedef struct HSD_psUserFunc {
    void (*create)(struct HSD_Particle *);
    void (*destroy)(struct HSD_Particle *);
    void (*setParam)(struct HSD_Particle *, u8, f32);
} HSD_psUserFunc;

/* A generator as stored in a particle bank. */
typedef struct HSD_psCmdList {
    u16 type;
    u16 texGroup;
    u16 genLife;
    u16 life;
    u32 kind;
    f32 grav;
    f32 fric;
    f32 vx, vy, vz;
    f32 radius;
    f32 angle;
    f32 random;
    f32 size;
    f32 param1;
    f32 param2;
    f32 param3;
    u8 cmdList[1];
} HSD_psCmdList;

/* The particle banks (particle.c). */
extern s32 *psRefBanks[64];
extern HSD_psTexGroup **psTexBanks[64];
extern HSD_psFormGroup **psFormBanks[64];
extern s32 psCmdCounts[64];
extern HSD_psCmdList **psCmdBanks[64];

extern void *psGenerators;

typedef struct HSD_Generator {
    struct HSD_Generator *next;
    u32 kind;
    f32 random;
    f32 count;
    void *jobj;
    u16 genLife;
    u16 type;
    u8 bank;
    u8 linkNo;
    u8 texGroup;
    u8 pad1B;
    u16 idnum;
    u16 life;
    u8 *cmdList;
    Vec pos;
    Vec vel;
    f32 grav;
    f32 fric;
    f32 size;
    f32 radius;
    f32 angle;
    s32 numChild;
    HSD_psAppSRT *appsrt;
    HSD_psUserFunc *userfunc;
    u8 pad5C[4];
    union {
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

/* The parts of the joint objects the particle code reads. */
typedef struct psJObj {
    u8 pad0[0x44];
    f32 mtx[3][4];
} psJObj;

static inline f32 gen_fabsf(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

u16 psGetNewIDNum(void);
void psInitGenerators(s32 n);
void psFreeGenerators(void);
void *psUnlinkGenerator(void *self, void *prev);
void psKillGenerator(void *arg0);
void psKillAllGenerators(void);
f32 psEmitParticles(void *arg);
void *psStartGeneratorJObj(s32 a, s32 b, s32 c, HSD_JObj *jobj);
void *psStartGeneratorJObjDelayed(s32 a, s32 b, s32 c, HSD_JObj *jobj);
void psSetCamera(HSD_CObj *cobj);

HSD_Generator *psStartGenerator(s32 linkNo, s32 bank, s32 id);

#endif
