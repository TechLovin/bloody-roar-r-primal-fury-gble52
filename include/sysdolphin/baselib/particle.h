#ifndef SYSDOLPHIN_BASELIB_PARTICLE_H
#define SYSDOLPHIN_BASELIB_PARTICLE_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/jobj.h"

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
    void *userdata;
    s32 (*callback)(struct HSD_Particle *);
} HSD_Particle; /* size 0x98 */

/* A file with the generators of a particle bank. The pointers are offsets until psInitDataBankLocate. */
typedef struct PsCmdFile {
    /* 0x00 */ u16 version; /* 0, or 0x40 to 0x43 */
    /* 0x02 */ u16 bank; /* its number in the game */
    /* 0x04 */ union {
        struct {
            s32 count;
            HSD_psCmdList *lists[1];
        } all; /* version 0 */
        struct {
            s32 first; /* number of the first one */
            s32 count;
            HSD_psCmdList *lists[1];
        } part; /* the others */
    } u;
} PsCmdFile;

extern s32 (**psCallbackTable)(HSD_Particle *);
extern u16 psAppSRTPeak;
extern u16 psGeneratorPeak;
extern u16 psParticlePeak;
extern u16 psAppSRTCount;
extern u16 psGeneratorCount;
extern u16 psParticleCount;
extern HSD_JObj *psPointJObjs[8];

void psInitDataBankLoad(s32 arg0, PsCmdFile *file, s32 *arg2, s32 *arg3, s32 *arg4);
void psInitDataBankLocate(PsCmdFile *file, s32 *arg1, s32 *arg2);
void psInitDataBank(s32 arg0, PsCmdFile *file, s32 *tex, s32 *refs, s32 *forms);
void psInit(s32 n);
void psExit(void);
HSD_Particle *psStartParticleSub(HSD_Particle *prev, s32 linkNo, s32 bank, s32 id, s32 flag);
void psEmitParticle(s32 a0, s32 a1, s32 a2, s32 a3, u8 *cmdList, s32 a5, s32 a6, HSD_Generator *gp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f);
HSD_Particle *psStartParticle(s32 linkNo, s32 bank, s32 id);
void psKillParticle(HSD_Particle *pp);
void psKillAllParticles(void);
void psSetPointJObj(s32 idx, HSD_JObj *jobj);
void psSetTargetJObj(HSD_JObj *jobj, s32 idx);
void psClearTargetJObjs(void);
void psClearPointJObj(HSD_Particle *pp);

#endif
