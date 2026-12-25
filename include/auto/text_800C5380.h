#ifndef AUTO_TEXT_800C5380_H
#define AUTO_TEXT_800C5380_H

#include "common.h"

extern u32 parUserFuncs[];

void vecFromPolarDeg(f32 *out, f32 x, f32 y);
void vecFromPolar(f32 *out, s32 x, s32 y);
void vecFromPolarX(f32 *out, s32 x, s32 y);
void vec2Lerp(void *arg0, void *arg1, void *arg2, f32 farg0);
void mtxFromYAxis(f32 *out, f32 *in);
void mtxFromYDir(f32 *arg0, f32 *arg1);
void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2);
s32 fxViewRun(void);
void fxViewInit(void);
void fxViewFree(void);
void fxViewCamCreate(void);
void fxViewCamUpdate(u8 *arg0);
void fxViewCamGXProc(void *arg0);
void fxViewDrawTarget(void);
void fxViewCamFree(s32 arg0);
void fxViewLightCreate(void);
void fxViewStageCreate(void);
void fxViewGridCreate(void);
void fxViewGridDraw(void);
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
void fxViewModelDraw(void *arg0, s32 arg1);
void fxViewModelFree(s32 *arg0);
void fxViewTxgMenu(char *arg0);
void fn_800C89D4(void);
void fn_800C89D8(void);
void fxViewTxgFree(s32 arg0);
void fxViewParticleMenu(char *arg0);
void fxViewLoadParticles(void);
void fxViewParticleCreate(void);
void fxViewParticleUpdate(s32 *arg0);
void fxViewParticleDraw(void);
void fxViewParticleFree(s32 arg0);
void fxViewControlInit(void);
void fxViewControlFree(char *arg0);
s32 fxViewAddControl(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4);
void fxViewRemoveControl(char *arg0);

#endif
