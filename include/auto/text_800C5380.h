#ifndef AUTO_TEXT_800C5380_H
#define AUTO_TEXT_800C5380_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80017E34.h"

/* joints that stand before their definition in the joint above them */
extern HSD_Joint fxViewModel1Joint2;
extern HSD_Joint fxViewModel1Joint3;
extern HSD_Joint fxViewModel1Joint4;
extern HSD_Joint fxViewModel1Joint5;
extern HSD_Joint fxViewModel1Joint6;
extern HSD_Joint fxViewModel2Joint2;
extern HSD_Joint fxViewModel2Joint3;
extern HSD_Joint fxViewModel2Joint4;


/* The effect viewer, a development tool. */

/* its file browser */
typedef struct FileMenu {
    /* 0x000 */ char names[24][24]; /* of the open directories */
    /* 0x240 */ s32 depth;
    /* 0x244 */ s32 cursor;
    /* 0x248 */ f32 y;
    /* 0x24C */ s32 count;
    /* 0x250 */ s32 selected; /* the menu of the file is open */
    /* 0x254 */ s32 mode; /* model, textures or particles */
    /* 0x258 */ char path[0x78];
} FileMenu; /* size: 0x2D0 */

/* free camera: angles in degrees */
typedef struct FxViewCam {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 pitch;
    /* 0x0C */ f32 yaw;
    /* 0x10 */ f32 dist;
    /* 0x14 */ Vec eye;
    /* 0x20 */ Vec interest;
} FxViewCam; /* size: 0x2C */

typedef struct JointViewer {
    /* 0x00 */ Model *model;
    /* 0x04 */ struct FxControl *control;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 joint;
    /* 0x10 */ s32 kind; /* index into fxViewTsrNames */
    /* 0x14 */ s32 y;
    /* 0x18 */ f32 rot[4];
    /* 0x28 */ f32 axis[4];
} JointViewer; /* size: 0x38 */

typedef struct TxgViewer {
    /* 0x00 */ Txg *txg;
    /* 0x04 */ HSD_GObj *gobj;
    /* 0x08 */ struct FxControl *control;
    /* 0x0C */ u8 padC[0x20];
} TxgViewer; /* size: 0x2C */

typedef struct ParticleViewer {
    /* 0x00 */ s32 unk0[2];
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 linkNo;
    /* 0x10 */ s32 bank;
    /* 0x14 */ s32 id;
} ParticleViewer; /* size: 0x18 */

void vecFromPolarDeg(Vec *out, f32 x, f32 y);
void vecFromPolar(Vec *out, s32 x, s32 y);
void vecFromPolarX(Vec *out, s32 x, s32 y);
void vec2Lerp(Vec *out, Vec *a, Vec *b, f32 t);
void mtxFromYAxis(MtxPtr out, Vec *in);
void mtxFromYDir(MtxPtr mtx, Vec *dir);
void mtxFromAxisDir(MtxPtr mtx, s32 axis, Vec *dir);
MtxPtr modelGetMappedJointMtx(Motion *motion, Model *model, s32 joint);
HSD_JObj *modelGetMappedPart(Motion *motion, Model *model, s32 joint);
void modelSetupMtx(Model *p);
s32 fxViewRun(s32 unused0);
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
void fxViewFileFree(void *ptr);
void fxViewModelMenu(FileMenu *menu);
void fxViewModelCreate(FileMenu *menu, s32 count, Vec *pos);
void fxViewPrintMObj(HSD_MObj *mobj, s32 *cursor, s32 *line);
void fxViewEditAObj(HSD_AObj *aobj, s32 *cursor, s32 *line);
void fxViewPrintTObj(HSD_TObj *first, s32 *cursor, s32 *line);
void fxViewEditMaterial(HSD_Material *mat, s32 *cursor, s32 *line);
void fxViewEditColor(u8 *color);
void fxViewModelDraw(HSD_GObj *gobj, u32 pass);
void fxViewModelFree(JointViewer *viewer);
void fxViewTxgMenu(FileMenu *menu);
void fn_800C89D4(void);
void fn_800C89D8(HSD_GObj *unused0, u32 unused1);
void fxViewTxgFree(void *ptr);
void fxViewParticleMenu(FileMenu *menu);
void fxViewLoadParticles(void);
void fxViewParticleCreate(void);
void fxViewParticleUpdate(ParticleViewer *viewer);
void fxViewParticleDraw(HSD_GObj *unused0, u32 pass);
void fxViewParticleFree(void *ptr);
s32 fxViewFileUpdate(FileMenu *menu);

#endif
