#ifndef AUTO_TEXT_800C5380_H
#define AUTO_TEXT_800C5380_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80016DE4.h"

typedef struct EVt800C5380 { u8 pad[0x40]; void *f40; } EVt800C5380;
typedef struct EObj800C5380 { EVt800C5380 *vt; u8 pad4[0x10]; u32 flags; void *dobj; u8 pad1C[0x68]; void *id; } EObj800C5380;
typedef struct ESlot800C5380 { u32 flags; u8 pad4[0xA4]; EObj800C5380 *obj; void *link; } ESlot800C5380;
typedef struct EOwner800C5380 { u32 flags; u8 pad4[0x2C]; void *jobj; s32 count; ESlot800C5380 *slots; } EOwner800C5380;
struct EOwner800C5380;

extern u32 parUserFuncs[];

void vecFromPolarDeg(f32 *out, f32 x, f32 y);
void vecFromPolar(f32 *out, s32 x, s32 y);
void vecFromPolarX(f32 *out, s32 x, s32 y);
void vec2Lerp(void *arg0, void *arg1, void *arg2, f32 farg0);
void mtxFromYAxis(f32 *out, f32 *in);
void mtxFromYDir(f32 *arg0, f32 *arg1);
void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2);
s32 modelGetMappedJointMtx(void *arg0, F7Src *arg1, s32 arg2);
s32 modelGetMappedPart(void *arg0, F7Src *arg1, s32 arg2);
void modelSetupMtx(EOwner800C5380 *p);
s32 fxViewRun(void);
void fxViewInit(void);
void fxViewFree(void);
void fxViewCamCreate(void);
void fxViewCamUpdate(HSD_GObj *gobj);
void fxViewControlUpdate(HSD_GObj *gobj);
void fxViewCamGXProc(HSD_GObj *gobj, u32 unused1);
void fxViewDrawTarget(HSD_GObj *unused0, u32 unused1);
void fxViewCamFree(void *data);
void fxViewLightCreate(void);
void fxViewStageCreate(void);
void fxViewGridCreate(void);
void fxViewGridDraw(HSD_GObj *unused0, u32 unused1);
void fxViewToolsCreate(void);
void fxViewFileCreate(void);
void fxViewFileFree(s32 arg0);
void fxViewModelMenu(u8 *arg0);
void fxViewModelCreate(s32 arg0, s32 arg1, f32 *arg2);
void fxViewPrintMObj(u32 *p, s32 arg1, s32 *arg2);
void fxViewEditAObj(void *a, s32 arg1, s32 *arg2);
void fxViewPrintTObj(void *a, s32 arg1, s32 *arg2);
void fxViewEditMaterial(u8 *arg0, s32 *arg1, s32 *arg2);
void fxViewEditColor(u8 *arg0);
void fxViewModelDraw(HSD_GObj *gobj, u32 pass);
void fxViewModelFree(s32 *arg0);
void fxViewTxgMenu(char *arg0);
void fn_800C89D4(void);
void fn_800C89D8(HSD_GObj *unused0, u32 unused1);
void fxViewTxgFree(s32 arg0);
void fxViewParticleMenu(char *arg0);
void fxViewLoadParticles(void);
void fxViewParticleCreate(void);
void fxViewParticleUpdate(s32 *arg0);
void fxViewParticleDraw(HSD_GObj *unused0, u32 unused1);
void fxViewParticleFree(s32 arg0);
void fxViewControlInit(void);
void fxViewControlFree(void *data);
s32 fxViewAddControl(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4);
void fxViewRemoveControl(char *arg0);

#endif
