#ifndef SYSDOLPHIN_BASELIB_PARTICLE_H
#define SYSDOLPHIN_BASELIB_PARTICLE_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct HSD_Particle {
    /* 0x00 */ struct HSD_Particle *next;
    /* 0x04 */ u32 kind;
    /* 0x08 */ u8 bank;
    /* 0x09 */ u8 texGroup;
    /* 0x0A */ u8 poseNum;
    /* 0x0B */ u8 palNum;
    /* 0x0C */ u16 sizeCount;
    /* 0x0E */ u16 primColCount;
    /* 0x10 */ u16 envColCount;
    /* 0x12 */ GXColor primCol;
    /* 0x16 */ GXColor envCol;
    /* 0x1A */ u16 cmdWait;
    /* 0x1C */ u8 loopCount;
    /* 0x1D */ u8 linkNo;
    /* 0x1E */ u16 idnum;
    /* 0x20 */ u8 *cmdList;
    /* 0x24 */ u16 cmdPtr;
    /* 0x26 */ u16 cmdMarkPtr;
    /* 0x28 */ u16 cmdLoopPtr;
    /* 0x2A */ u16 life;
    /* 0x2C */ Vec vel;
    /* 0x38 */ f32 grav;
    /* 0x3C */ f32 fric;
    /* 0x40 */ Vec pos;
    /* 0x4C */ f32 size;
    /* 0x50 */ f32 rotate;
    /* 0x54 */ u16 aCmpCount;
    /* 0x56 */ u8 aCmpMode;
    /* 0x57 */ u8 aCmpParam1;
    /* 0x58 */ u8 aCmpParam2;
    /* 0x59 */ u8 pJObjOfs;
    /* 0x5A */ u16 matColCount;
    /* 0x5C */ u16 ambColCount;
    /* 0x5E */ u16 rotateCount;
    /* 0x60 */ f32 sizeTarget;
    /* 0x64 */ f32 rotateTarget;
    /* 0x68 */ u16 primColRemain;
    /* 0x6A */ u16 envColRemain;
    /* 0x6C */ GXColor primColTarget;
    /* 0x70 */ GXColor envColTarget;
    /* 0x74 */ u16 matColRemain;
    /* 0x76 */ u16 ambColRemain;
    /* 0x78 */ u16 aCmpRemain;
    /* 0x7A */ u8 aCmpParam1Target;
    /* 0x7B */ u8 aCmpParam2Target;
    /* 0x7C */ u8 matRGB;
    /* 0x7D */ u8 matA;
    /* 0x7E */ u8 ambRGB;
    /* 0x7F */ u8 ambA;
    /* 0x80 */ u8 matRGBTarget;
    /* 0x81 */ u8 matATarget;
    /* 0x82 */ u8 ambRGBTarget;
    /* 0x83 */ u8 ambATarget;
    /* 0x84 */ f32 trail;
    /* 0x88 */ HSD_Generator *gen;
    /* 0x8C */ HSD_psAppSRT *appsrt;
    /* 0x90 */ void *userdata;
    /* 0x94 */ s32 (*callback)(struct HSD_Particle *);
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
