#ifndef AUTO_TEXT_800DB7BC_H
#define AUTO_TEXT_800DB7BC_H

#include "common.h"

void fxTrailSetupGX(s32 arg0, s32 *arg1);
void fxTrailGXProc(void *arg0, u32 arg1);
void fxTrailDrawTip(char *arg0, char *arg1, f32 farg0, f32 farg1);
void fxTrailFree(char *arg0);
void *fxTrailMultiCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fxTrailMultiAddPoint(char *arg0);
void fxTrailMultiSetupGX(s32 *arg0);
void fxTrailMultiGXProc(void *arg0, u32 arg1);
void fxTrailMultiFree(char *arg0);
s32 *fxTrailClawCreate(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 fxTrailClawTask(u8 *p, u32 flags);
void fxTrailClawFree(char *arg0);
void fxTrailGlowSetupGX(s32 arg0);
void fxTrailGlowGXProc(u8 *arg0, u32 arg1);
void fxTrailGlowFree(char *arg0);
u8 *fxTrailBoltCreate(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5);
void fxTrailBoltSetupGX(s32 *arg0);
void fxTrailBoltGXProc(u8 *arg0, u32 arg1);
void fxTrailBoltFree(char *arg0);
void *fxTrailParticleCreate(char *arg0, s32 arg1, s32 arg2, s32 arg3);
void fxTrailParticleAddGenerator(void *arg0);
void fxTrailParticleAddParticle(void *arg0);
void *fxFlareCreate(int arg0, int arg1, int arg2);
s32 fxFlareTask(u8 *obj, u32 arg1);
void fxFlareGXProc(void *arg0, u32 arg1);
f32 fxFlareGetVisible(char *arg0, f32 *arg1, char *arg2);
void fxFlareSetupGX(void);
void fxFlareDrawPart(s16 *arg0, f32 *arg1);
void fxFlareDrawPartRot(s16 *arg0, f32 *arg1, s32 arg2);
void fxFlareFree(char *arg0);
void *fxSpriteCreate(s32 a, s32 b, s32 c);
void fxSpriteSetupGX(s32 arg0);
void fxSpriteGXProc(void *arg0, u32 arg1);
void fxSpriteFree(s32 arg0);

#endif
