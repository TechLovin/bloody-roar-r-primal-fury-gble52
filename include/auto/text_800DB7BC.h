#ifndef AUTO_TEXT_800DB7BC_H
#define AUTO_TEXT_800DB7BC_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_8003B800.h"

typedef struct E0 {
    u32 flags; s32 state; s32 unk8; struct E1 *unkC; struct E1 *unk10;
    s32 unk14; Chr *owner; s32 targetNo; s32 ownerModel; HSD_GObj *gobj; void *items;
    s16 max; s16 steps; s32 pad30[2]; s32 fadeTime; f32 alpha;
} E0;
typedef struct E1 {
    struct E1 *self; void *unk4; struct E1 *unk8; E0 *effect; s32 pad[10]; void *points;
} E1;
typedef struct E7BC {
    s32 flags; s32 state; Chr *owner; s32 ownerModel; HSD_GObj *gobj;
    u8 pad14[0x20]; s32 mtx; u8 pad38[0xC]; s32 points; s32 ids;
    u8 pad4C[8]; s16 max; u8 pad56[4]; s16 steps; u8 pad5C[4];
    void *stop; u8 pad64[8]; f32 taper; f32 alpha; s32 fadeTime;
} E7BC;

E7BC *fxTrailCreate(Chr *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fxTrailSetupGX(HSD_CObj *cobj, s32 *arg1);
void fxTrailGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailDrawTip(HSD_CObj *cobj, char *arg1, f32 farg0, f32 farg1);
void fxTrailFree(void *data);
void *fxTrailMultiCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fxTrailMultiAddPoint(char *arg0);
void fxTrailMultiSetupGX(s32 *arg0);
void fxTrailMultiGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailMultiFree(void *data);
s32 *fxTrailClawCreate(s32 arg0, Chr *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 fxTrailClawTask(u8 *p, u32 flags);
void fxTrailClawFree(void *data);
E0 *fxTrailGlowCreate(Chr *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fxTrailGlowSetupGX(s32 arg0);
void fxTrailGlowGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailGlowFree(void *data);
u8 *fxTrailBoltCreate(s32 arg0, s32 arg1, Chr *arg2, s32 arg3, s32 arg4, s32 arg5);
void fxTrailBoltSetupGX(s32 *arg0);
void fxTrailBoltGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailBoltFree(void *data);
void *fxTrailParticleCreate(Chr *arg0, s32 arg1, s32 arg2, s32 arg3);
void fxTrailParticleAddGenerator(void *arg0);
void fxTrailParticleAddParticle(void *arg0);
void *fxFlareCreate(int arg0, int arg1, int arg2);
s32 fxFlareTask(u8 *obj, u32 arg1);
void fxFlareGXProc(HSD_GObj *gobj, u32 pass);
f32 fxFlareGetVisible(char *arg0, f32 *arg1, HSD_CObj *cobj);
void fxFlareSetupGX(void);
void fxFlareDrawPart(s16 *arg0, f32 *arg1);
void fxFlareDrawPartRot(s16 *arg0, f32 *arg1, s32 arg2);
void fxFlareFree(void *data);
void *fxSpriteCreate(s32 a, s32 b, s32 c);
void fxSpriteSetupGX(s32 arg0);
void fxSpriteGXProc(HSD_GObj *gobj, u32 pass);
void fxSpriteFree(void *data);

#endif
