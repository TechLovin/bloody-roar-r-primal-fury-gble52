#ifndef GAME_D_PUT_H
#define GAME_D_PUT_H

#include "common.h"
#include "dolphin/mtx.h"
#include "auto/text_80017E34.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/pobj.h"

/* The free columns at the sides of a character. */
typedef struct EffGlyphWidth {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 right;
} EffGlyphWidth;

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
    /* 0x08 */ Vec pos;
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
    /* 0x08 */ Vec pos;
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
    /* 0x08 */ Vec pos;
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

void drawInit(u16 numTextures, s32 flags);
void drawFrameReset(void);
void drawExit(void);
void drawSetVtxDesc(HSD_VtxDescList *p);
void texSetTevYuv(void);
void texSetIndirect(s32 shift);
void texLoad(Txg *file, s32 texFlags, u32 texIdx, u32 image, u32 palette);
TxgEntry *texIdGetTexture(u16 id, u32 idx);
void *drawScreenCopy(s32 op);
void texSetTevMode(s32 mode);
void drawSetRenderMode(u32 renderMode, s32 tevChange);
void texIdTableInit(struct SpriteWork *p, u16 n);
void texIdTableFree(struct SpriteWork *p);
void texInitColors(struct FontTable *p);
s32 texIdAdd(Txg *txg, u16 id);
s32 texIdSet(Txg *txg, s32 id);
Txg *texIdFind(u16 id);
void fn_800A5C18(void);
Sprite *spriteAlloc(u32 layer, u32 noInit);
void spriteClearLayer(u32 layer);
void spriteClearLayers(void);
void spriteBegin(u16 id, s32 layer);
void spriteBeginCentered(u16 id, s32 layer);
void spriteCurSetTex(u8 a, u8 b, u8 c);
void spriteCurSetFlags(s32 a);
void spriteCurFlagsAnd(s32 a);
void spriteCurFlagsOr(s32 a);
void spriteCurSetTexFlags(s8 texFlags);
void spriteCurSetPos(s16 x, s16 y);
void spriteCurSetZ(s16 z);
void spriteCurSetSize(s16 w, s16 h);
void spriteCurSetColor(s32 color);
void spriteCurSetRGB(u8 r, u8 g, u8 b);
void spriteCurSetAlpha(u8 alpha);
void spriteCurSetScale(f32 scale);
void spriteCurSetRotZ(f32 angle);
void spriteCurSetRot(f32 angle, s32 axis);
void spriteCurSetUV(f32 *uv);
void spriteCurClear(void);
void spriteDraw(Sprite *obj, HSD_CObj *cobj);
void textInit(void);
void textExit(void);
void textReset(void);
void textDefineFont(u8 font, Txg *tex, u32 layout, EffGlyphWidth *widths);
void textFlagsAnd(u32 mask);
void textFlagsOr(u32 flags);
void textSetFont(u8 font);
void textPutEnd(void);
void textPutStringPtr(char *text);
void textPutString(const char *text);
void textPutNumber(s32 value, s32 format);
void textPutSizeDepth(u8 width, u8 height, s8 depth);
void textPutSize(u8 width, u8 height);
void textPutDepth(u8 depth);
void textPutFontDef(s8 font, Txg *tex, u32 layout, EffGlyphWidth *widths);
void textPutColor(u32 color);
void textPutRGB(u8 r, u8 g, u8 b);
void textPutAlpha(u8 alpha);
void textPutFont(u8 font);
void textPutFontTex(u8 texIdx, u8 image, u8 palette);
void textPutPos(s16 x, s16 y);
void textPutX(s16 x);
void textPutMoveX(s32 dx);
void textPutMoveY(u8 dy);
void textPutRenderMode(u8 mode);
void textPutFlags(u32 flags);
void textPutFlagsAnd(u32 mask);
void textPutFlagsOr(u32 flags);
void textPutCamViewport(s16 left, s16 right, s16 top, s16 bottom);
void textPutCamPos(u32 camNo, s16 x, s16 y);
void textPutCamFlags(u32 camNo, u32 flags);
void textPutCamFlagsOr(u32 camNo, u32 flags);
void textPutCamFlagsAnd(u32 camNo, u32 mask);
void textPutViewport(s16 left, s16 right, s16 top, s16 bottom);
void textPutScissor(s16 left, s16 right, s16 top, s16 bottom);
void textPutPushPos(s16 x, s16 y);
void textPutPopPos(void);
void textPutSprite(u16 id, s16 x, s16 y, u32 color, s16 w, s16 h, u32 image);
f32 textMeasureString(char *str, s8 sx, s8 sy, u32 flags, u8 font, f32 *out);
void drawSpritesAndText(HSD_GObj *gobj, u32 pass);
void textCreate(s32 bufSize);
void drawCamSetFlags(HSD_GObj *gobj, s32 camNo, s32 flags);
void drawCamFlagsOr(HSD_GObj *gobj, s32 camNo, s32 flags);
void drawCamFlagsAnd(HSD_GObj *gobj, s32 camNo, s32 mask);
void drawCamSetPos(HSD_GObj *gobj, s32 camNo, s16 x, s16 y);
void drawCamSetViewport(HSD_GObj *gobj, s16 left, s16 right, s16 top, s16 bottom);
void drawSetViewport(s16 left, s16 right, s16 top, s16 bottom);
void drawSetScissor(s16 left, s16 right, s16 top, s16 bottom);
HSD_GObj *drawCamCreate(s32 camNo);
void spriteListReset(void);
void spriteListFree(void *data);
Sprite *spriteListAdd(u32 noInit);
void spriteListBegin(s16 id);
void spriteListBeginCentered(s16 id);
s32 camSetupScaled(HSD_CObj *cobj);
void spriteListGXProc(HSD_GObj *gobj, u32 pass);
void spriteListCreate(s32 gx_link, s32 priority, u32 pass, s32 camNo);
void spriteListEnd(void);
void primReset(void);
void primFree(void *data);
void primClear(void);
s32 primFlagsOr(s32 flags);
s32 primFlagsAnd(s32 mask);
void *primAlloc(u8 type);
void primAppend(void *prim);
u32 primAddLine(Vec *start, Vec *end, s32 color0, s32 color1, u8 lineWidth, u16 flags);
u32 primAddLineStrip(f32 *verts, u32 *colors, u16 count, u8 type, u16 flags);
PrimSprite *primAddSprite(u16 kind, Vec *pos, f32 *size, s32 color, u32 tex, s32 image, f32 *uv, f32 angle, u16 flags);
u32 primAddTriStrip(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 image, u16 flags);
u32 primAddTriFan(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 image, u16 flags);
u32 primAddCircle(Vec *pos, s32 color, f32 radius, u8 count, u8 lineWidth, u16 flags);
u32 primAddDisc(Vec *pos, u32 *colors, f32 *uv, f32 radius, f32 angle, u8 count, u32 tex, s32 image, u16 flags);
void primDrawLineStrip(PrimLineStrip *strip, MtxPtr mtx, u8 prev);
void primDrawSprite(PrimSprite *obj, MtxPtr mtx, u8 prev);
void primDrawTriStrip(PrimMesh *mesh, MtxPtr mtx, u8 unused2);
void primDrawTriFan(PrimMesh *mesh, MtxPtr mtx, u8 unused2);
void primDrawCircle(PrimCircle *circle, MtxPtr mtx, u8 prev);
void primDrawDisc(PrimDisc *disc, MtxPtr mtx, u8 unused2);
void primGXProc(HSD_GObj *gobj, u32 pass);
void primInit(u32 usePass);
void primRender(HSD_GObj *gobj);
void dbgDrawLine(s32 unused, Vec *start, Vec *end, s32 color);
void dbgDrawAxes(void *unused, MtxPtr mtx, f32 length);
void dbgDrawCross(void *unused, Vec *pos, s32 arg, f32 r);
void dbgDrawBox(s32 unused, void *m, Vec *a, Vec *b, u32 color, u32 flags);
void dbgDrawCircle(s32 unused, Vec *pos, s32 color, f32 radius);
void dbgDrawQuad(s32 unused, void *m, void *colors, f32 a, f32 b);
void dbgDrawTriangle(s32 unused, void *m, void *colors, f32 a, f32 b);
void dbgDrawDisc(s32 unused0, MtxPtr m, u32 centerColor, u32 rimColor, f32 yOffset);
void textRomSetFlags(s32 flags);
void romFontLoad(s32 expand);
void fn_800AFCDC(void);
s32 romFontFree(void);
void textRomSetup(u8 *image, s32 tevMode);
void textRomSetTexture(u32 image, s32 tevMode);
f32 textMeasureRomString(u8 *str, u8 sx, u8 sy, u32 flags, f32 *extent);

#endif
