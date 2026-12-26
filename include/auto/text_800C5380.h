#ifndef AUTO_TEXT_800C5380_H
#define AUTO_TEXT_800C5380_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "auto/text_80010120.h"
#include "auto/text_80016DE4.h"

/* joints that stand before their definition in the joint above them */
extern HSD_Joint fxViewModel1Joint2;
extern HSD_Joint fxViewModel1Joint3;
extern HSD_Joint fxViewModel1Joint4;
extern HSD_Joint fxViewModel1Joint5;
extern HSD_Joint fxViewModel1Joint6;
extern HSD_Joint fxViewModel2Joint2;
extern HSD_Joint fxViewModel2Joint3;
extern HSD_Joint fxViewModel2Joint4;

extern u32 parUserFuncs[];

void vecFromPolarDeg(f32 *out, f32 x, f32 y);
void vecFromPolar(f32 *out, s32 x, s32 y);
void vecFromPolarX(f32 *out, s32 x, s32 y);
void vec2Lerp(void *arg0, void *arg1, void *arg2, f32 farg0);
void mtxFromYAxis(f32 *out, f32 *in);
void mtxFromYDir(f32 *arg0, f32 *arg1);
void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2);
s32 modelGetMappedJointMtx(void *arg0, Model *arg1, s32 arg2);
s32 modelGetMappedPart(void *arg0, Model *arg1, s32 arg2);
void modelSetupMtx(Model *p);
s32 fxViewRun(void);
void fxViewInit(void);
void fxViewFree(void);
void fxViewCamCreate(void);
void fxViewCamUpdate(HSD_GObj *gobj);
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

#endif
