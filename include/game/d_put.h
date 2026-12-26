#ifndef GAME_D_PUT_H
#define GAME_D_PUT_H

#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/pobj.h"

/* A sprite of the current frame, in a list per layer (spriteAlloc) or in a task's own list (spriteListAdd). */
typedef struct Sprite {
    /* 0x00 */ struct Sprite *next;
    /* 0x04 */ u16 flags; /* low byte: render mode; 0x100 centred, 0xE00 rotated, 0x1000 has uv, 0x2000 uv is copied */
    /* 0x06 */ u8 unk6; /* spriteDraw skips it if not 0 */
    /* 0x07 */ u8 texFlags;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 z;
    /* 0x0E */ u16 id;
    /* 0x10 */ s16 w;
    /* 0x12 */ s16 h;
    /* 0x14 */ u32 color;
    /* 0x18 */ f32 *uv; /* s and t of the four corners */
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 idx;
    /* 0x1E */ u8 image;
    /* 0x1F */ u8 palette;
    /* 0x20 */ f32 scale;
    /* 0x24 */ f32 rx;
    /* 0x28 */ f32 ry;
    /* 0x2C */ f32 rz;
} Sprite; /* 0x30 */

/* The primitives of a frame (primAlloc), one struct per type. All begin like Prim. In the flags, the low byte is the
 * render mode, 0x100 means one color for all (the pointer to the colors is the color), 0x200 that the arrays are copied
 * and 0x400 that the screen is the texture. */
typedef struct Prim {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type; /* PRIM_, 0: not drawn */
    /* 0x07 */ u8 texFlags;
} Prim;

#define PRIM_LINE 1
#define PRIM_LINE_STRIP 2
#define PRIM_SPRITE 3
#define PRIM_TRI_STRIP 4
#define PRIM_TRI_FAN 5
#define PRIM_CIRCLE 6
#define PRIM_DISC 7

typedef struct PrimLine {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 lineWidth;
    /* 0x08 */ f32 start[3];
    /* 0x14 */ f32 end[3];
    /* 0x20 */ u32 color0;
    /* 0x24 */ u32 color1;
} PrimLine; /* size: 0x28 */

typedef struct PrimLineStrip {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 lineWidth;
    /* 0x08 */ f32 *verts;
    /* 0x0C */ u32 *colors;
    /* 0x10 */ u16 count;
} PrimLineStrip; /* size: 0x14 */

typedef struct PrimSprite {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 texFlags;
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ f32 size[2];
    /* 0x1C */ s32 color;
    /* 0x20 */ f32 *uv;
    /* 0x24 */ u16 kind; /* 1: centred, 0xE: axis of angle, 0x10: has uv, 0xE0: axes that do not face the camera */
    /* 0x26 */ u16 tex;
    /* 0x28 */ s32 image; /* 0xGGIIPP: group, image and palette of the texture file */
    /* 0x2C */ f32 angle; /* degrees */
} PrimSprite; /* size: 0x30 */

/* A triangle strip or fan. */
typedef struct PrimMesh {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 texFlags;
    /* 0x08 */ f32 *pos;
    /* 0x0C */ u32 *colors;
    /* 0x10 */ f32 *uv;
    /* 0x14 */ u16 count;
    /* 0x16 */ u16 tex;
    /* 0x18 */ s32 image;
    /* 0x1C */ f32 *rot;
    /* 0x20 */ f32 *trans;
} PrimMesh; /* size: 0x24 */

typedef struct PrimCircle {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 lineWidth;
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ u32 color;
    /* 0x18 */ f32 radius;
    /* 0x1C */ u8 count; /* corners */
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ s16 unk1E;
} PrimCircle; /* size: 0x20 */

typedef struct PrimDisc {
    /* 0x00 */ struct Prim *next;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u8 type;
    /* 0x07 */ u8 texFlags;
    /* 0x08 */ f32 pos[3];
    /* 0x14 */ u32 *colors; /* the centre's first */
    /* 0x18 */ f32 *uv;
    /* 0x1C */ f32 radius;
    /* 0x20 */ f32 angle; /* of the first corner, degrees */
    /* 0x24 */ u8 count; /* corners */
    /* 0x26 */ u16 tex;
    /* 0x28 */ s32 image;
} PrimDisc; /* size: 0x2C */

/* User data of a sprite list: a task's own sprites, drawn with the text cameras. */
typedef struct SpriteList {
    /* 0x00 */ s32 camNo; /* DrawCam.no of the camera that draws it, -1 all */
    /* 0x04 */ u32 flags; /* 1: drawn, spriteListProc deletes it */
    /* 0x08 */ u32 pass;
    /* 0x0C */ Sprite *head;
    /* 0x10 */ Sprite *tail;
} SpriteList;

/* User data of a text camera; the names are GUESSes. */
typedef struct DrawCam {
    /* 0x0 */ s32 flags;
    /* 0x4 */ s32 no;
    /* 0x8 */ s16 x;
    /* 0xA */ s16 y;
} DrawCam;

struct SpriteWork;
struct FontTable;

void drawInit(u16 numTextures, s32 arg1);
void drawFrameReset(void);
void drawExit(void);
void drawSetVtxDesc(HSD_VtxDescList *p);
void texSetTevYuv(void);
void texSetIndirect(s32 arg0);
void texLoad(u32 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4);
s32 texIdGetTexture(u16 arg0, u32 arg1);
s32 drawScreenCopy(s32 arg0);
void texSetTevMode(s32 arg0);
void drawSetRenderMode(u32 arg, s32 arg1);
void texIdTableInit(struct SpriteWork *p, u16 n);
void texIdTableFree(struct SpriteWork *p);
void texInitColors(struct FontTable *p);
s32 texIdAdd(u32 arg0, u16 arg1);
s32 texIdSet(s32 arg0, s32 arg1);
s32 texIdFind(u16 arg0);
void fn_800A5C18(void);
Sprite *spriteAlloc(u32 arg0, u32 arg1);
void spriteClearLayer(u32 arg0);
void spriteClearLayers(void);
void spriteBegin(u16 arg0, s32 arg1);
void spriteBeginCentered(u16 arg0, s32 arg1);
void spriteCurSetTex(u8 a, u8 b, u8 c);
void spriteCurSetFlags(s32 a);
void spriteCurFlagsAnd(s32 a);
void spriteCurFlagsOr(s32 a);
void spriteCurSetTexFlags(s8 arg0);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetZ(s16 arg0);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurSetColor(s32 arg0);
void spriteCurSetRGB(u8 arg0, u8 arg1, u8 arg2);
void spriteCurSetAlpha(u8 arg0);
void spriteCurSetScale(f32 farg0);
void spriteCurSetRotZ(f32 farg0);
void spriteCurSetRot(f32 farg0, s32 arg0);
void spriteCurSetUV(f32 *arg0);
void spriteCurClear(void);
void spriteDraw(Sprite *obj, HSD_CObj *cobj);
void textInit(void);
void textExit(void);
void textReset(void);
void textDefineFont(u8 arg0, s32 arg1, u32 arg2, s32 arg3);
void textFlagsAnd(u32 arg0);
void textFlagsOr(u32 arg0);
void textSetFont(u8 arg0);
void textPutEnd(void);
void textPutStringPtr(); /* no parameter list: callers pass different arguments */
void textPutString(const char *arg0);
void textPutNumber(s32 arg0, s32 arg1);
void textPutSizeDepth(u8 arg0, u8 arg1, s8 arg2);
void textPutSize(u8 arg0, u8 arg1);
void textPutDepth(u8 arg0);
void textPutFontDef(s8 arg0, u32 arg1, u32 arg2, u32 arg3);
void textPutColor(u32 arg0);
void textPutRGB(u8 arg0, u8 arg1, u8 arg2);
void textPutAlpha(u8 arg0);
void textPutFont(u8 arg0);
void textPutFontTex(u8 arg0, u8 arg1, u8 arg2);
void textPutPos(s16 arg0, s16 arg1);
void textPutX(s16 arg0);
void textPutMoveX(s32 arg0);
void textPutMoveY(u8 arg0);
void textPutRenderMode(u8 arg0);
void textPutFlags(u32 arg0);
void textPutFlagsAnd(u32 arg0);
void textPutFlagsOr(u32 arg0);
void textPutCamViewport(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void textPutCamPos(u32 arg0, s16 arg1, s16 arg2);
void textPutCamFlags(u32 arg0, u32 arg1);
void textPutCamFlagsOr(u32 arg0, u32 arg1);
void textPutCamFlagsAnd(u32 arg0, u32 arg1);
void textPutViewport(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void textPutScissor(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void textPutPushPos(s16 arg0, s16 arg1);
void textPutPopPos(void);
void textPutSprite(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6);
f32 textMeasureString(char *str, s8 sx, s8 sy, u32 flags, u8 font, f32 *out);
void drawSpritesAndText(HSD_GObj *gobj, u32 pass);
void textCreate(s32 arg0);
void drawCamSetFlags(HSD_GObj *gobj, s32 arg1, s32 arg2);
void drawCamFlagsOr(HSD_GObj *gobj, s32 arg1, s32 arg2);
void drawCamFlagsAnd(HSD_GObj *gobj, s32 arg1, s32 arg2);
void drawCamSetPos(HSD_GObj *gobj, s32 arg1, s16 arg2, s16 arg3);
void drawCamSetViewport(HSD_GObj *gobj, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void drawSetViewport(s16 left, s16 right, s16 top, s16 bottom);
void drawSetScissor(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
HSD_GObj *drawCamCreate(s32 arg0);
void spriteListReset(void);
void spriteListFree(void *data);
Sprite *spriteListAdd(u32 arg0);
void spriteListBegin(s16 arg0);
void spriteListBeginCentered(s16 arg0);
s32 camSetupScaled(HSD_CObj *cobj);
void spriteListGXProc(HSD_GObj *gobj, u32 pass);
void spriteListCreate(s32 gx_link, s32 priority, u32 arg2, s32 arg3);
void spriteListEnd(void);
void primReset(void);
void primFree(void *data);
void primClear(void);
s32 primFlagsOr(s32 arg0);
s32 primFlagsAnd(s32 arg0);
void *primAlloc(u8 type);
void primAppend(void *arg0);
u32 primAddLine(f32 *p, f32 *q, s32 arg2, s32 arg3, u8 arg4, u16 arg5);
u32 primAddLineStrip(f32 *verts, u32 *colors, u16 count, u8 type, u16 flags);
PrimSprite *primAddSprite(u16 arg0, f32 *p, f32 *q, s32 arg3, u32 arg4, s32 arg5, f32 *arg6, f32 angle, u16 arg7);
u32 primAddTriStrip(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 arg7, u16 flags);
u32 primAddTriFan(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 arg7, u16 flags);
u32 primAddCircle(f32 *p, s32 arg1, f32 a, u8 arg2, u8 arg3, u16 arg4);
u32 primAddDisc(f32 *pos, u32 *colors, f32 *uv, f32 radius, f32 angle, u8 count, u32 arg4, s32 arg5, u16 flags);
void primDrawLineStrip(PrimLineStrip *strip, MtxPtr mtx, u8 prev);
void primDrawSprite(PrimSprite *obj, MtxPtr mtx, u8 prev);
void primDrawCircle(PrimCircle *circle, MtxPtr mtx, u8 prev);
void primGXProc(HSD_GObj *gobj, u32 pass);
void primInit(u32 arg0);
void primRender(HSD_GObj *gobj);
void dbgDrawLine(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3);
void dbgDrawAxes(void *arg0, MtxPtr mtx, f32 farg0);
void dbgDrawCross(void *unused, f32 *pos, s32 arg, f32 r);
void dbgDrawBox(s32 arg1, void *m, f32 *a, f32 *b, u32 arg4, u32 flags);
void dbgDrawCircle(s32 unused, f32 *p, s32 arg2, f32 a);
void dbgDrawQuad(s32 unused, void *m, void *colors, f32 a, f32 b);
void dbgDrawTriangle(s32 unused, void *m, void *colors, f32 a, f32 b);
void dbgDrawDisc(s32 a0, void *a1, s32 a2, s32 a3, f32 off);
void textRomSetFlags(s32 arg0);
void romFontLoad(s32 arg0);
void fn_800AFCDC(void);
s32 romFontFree(void);
void textRomSetup(u8 *image, s32 arg1);
void textRomSetTexture(u32 image, s32 arg1);
f32 textMeasureRomString(u8 *arg0, u8 sx, u8 sy, u32 arg3, f32 *arg4);

#endif
