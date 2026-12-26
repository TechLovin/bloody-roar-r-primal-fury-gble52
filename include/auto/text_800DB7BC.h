#ifndef AUTO_TEXT_800DB7BC_H
#define AUTO_TEXT_800DB7BC_H

#include "common.h"
#include "auto/text_80017E34.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

/*
 * Trails: bands of light behind a joint. Each trail keeps its last positions in a ring buffer.
 * Common flags: 1, 2: test and write depth, 4: no owner, 8: ends with the owner's attack.
 * States: 0: waits for delay, 1 (glow and bolt: 2): runs, 0xEF, 0xF0: fades, 0xF1: ends.
 */

/* One band. */
typedef struct FxTrail {
    /* 0x00 */ u32 flags;           /* 0x80: message 0x3F3 hides it, 0x10000: hidden, 0x20000: one color, 0x80000: stands upright */
    /* 0x04 */ s32 state;
    /* 0x08 */ Chr *owner;
    /* 0x0C */ struct Model *ownerModel;
    /* 0x10 */ HSD_GObj *gobj;
    /* 0x14 */ Vec cur;
    /* 0x20 */ Vec prev;
    /* 0x2C */ s32 curHidden;       /* result of fxTestDepth with flag 0x40000 */
    /* 0x30 */ s32 prevHidden;
    /* 0x34 */ MtxPtr mtx;          /* of the joint */
    /* 0x38 */ Vec pos;             /* offset from the joint */
    /* 0x44 */ Vec *points;
    /* 0x48 */ s32 *hidden;         /* one per point: not drawn */
    /* 0x4C */ GXColor color;       /* of the middle */
    /* 0x50 */ GXColor edgeColor;
    /* 0x54 */ s16 max;
    /* 0x56 */ s16 count;
    /* 0x58 */ s16 head;
    /* 0x5A */ s16 steps;           /* points added per frame */
    /* 0x5C */ s16 delay;
    /* 0x5E */ s16 life;
    /* 0x60 */ s32 *stop;           /* fades when it points to a value other than 0 */
    /* 0x64 */ s32 stopFlag;        /* default target of stop */
    /* 0x68 */ f32 width;
    /* 0x6C */ f32 taper;           /* width of the oldest point, as a part of width */
    /* 0x70 */ f32 alpha;
    /* 0x74 */ s32 fadeTime;
} FxTrail; /* size: 0x78 */

/* A surface between several trails. */
typedef struct FxTrailMultiItem {
    /* 0x00 */ struct FxTrailMulti *effect;
    /* 0x04 */ MtxPtr mtx;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec cur;
    /* 0x20 */ Vec prev;
    /* 0x2C */ Vec *points;
    /* 0x30 */ GXColor color;
} FxTrailMultiItem; /* size: 0x34 */

typedef struct FxTrailMulti {
    /* 0x00 */ u32 flags;           /* 0x10000: shows the screen behind it */
    /* 0x04 */ s32 state;
    /* 0x08 */ Chr *owner;
    /* 0x0C */ struct Model *ownerModel;
    /* 0x10 */ HSD_GObj *gobj;
    /* 0x14 */ FxTrailMultiItem *items;
    /* 0x18 */ s16 count;
    /* 0x1A */ s16 maxPoints;
    /* 0x1C */ s16 pointCount;
    /* 0x1E */ s16 head;
    /* 0x20 */ s16 steps;
    /* 0x22 */ s16 center;          /* item that the others close up to with age */
    /* 0x24 */ s16 delay;
    /* 0x26 */ s16 life;
    /* 0x28 */ u32 stopMsg;
    /* 0x2C */ f32 taper;
    /* 0x30 */ f32 alpha;
    /* 0x34 */ s32 fadeTime;
} FxTrailMulti; /* size: 0x38 */

/* Up to three claw marks. */
typedef struct FxTrailClawItem {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 length;          /* from pos to the tip */
    /* 0x10 */ s16 count;
    /* 0x12 */ s16 head;
    /* 0x14 */ Vec cur;
    /* 0x20 */ Vec tipCur;
    /* 0x2C */ Vec prev;
    /* 0x38 */ Vec tipPrev;
    /* 0x44 */ Vec *points;
    /* 0x48 */ Vec *tipPoints;
} FxTrailClawItem; /* size: 0x4C */

typedef struct FxTrailClaw {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s32 state;
    /* 0x008 */ Txg *tex;
    /* 0x00C */ Chr *owner;
    /* 0x010 */ struct Model *ownerModel;
    /* 0x014 */ HSD_GObj *gobj;
    /* 0x018 */ MtxPtr mtx;
    /* 0x01C */ FxTrailClawItem items[3];
    /* 0x100 */ s16 count;
    /* 0x102 */ s16 max;
    /* 0x104 */ s16 steps;
    /* 0x106 */ s16 delay;
    /* 0x108 */ s16 life;
    /* 0x10C */ s32 *stop;
    /* 0x110 */ s32 stopFlag;
    /* 0x114 */ s32 fadeTime;
    /* 0x118 */ f32 alpha;
} FxTrailClaw; /* size: 0x11C */

/* The trails of a glow or bolt effect are in a list; item is 1 in the list's head. */
typedef struct FxTrailNode {
    /* 0x00 */ struct FxTrailItem *item;
    /* 0x04 */ struct FxTrailNode *prev;
    /* 0x08 */ struct FxTrailNode *next;
} FxTrailNode;

typedef struct FxTrailItem {
    /* 0x00 */ FxTrailNode node;
    /* 0x0C */ void *effect;
    /* 0x10 */ MtxPtr mtx;
    /* 0x14 */ Vec pos;
    /* 0x20 */ Vec cur;
    /* 0x2C */ Vec prev;
    /* 0x38 */ Vec *points;
    /* 0x3C */ s16 count;
    /* 0x3E */ s16 head;
} FxTrailItem; /* size: 0x40, followed by its points */

typedef struct FxTrailGlow {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ FxTrailNode list;
    /* 0x14 */ Txg *tex;
    /* 0x18 */ Chr *owner;
    /* 0x1C */ s32 targetNo;
    /* 0x20 */ struct Model *ownerModel;
    /* 0x24 */ HSD_GObj *gobj;
    /* 0x28 */ FxTrailItem *items;
    /* 0x2C */ s16 max;
    /* 0x2E */ s16 steps;
    /* 0x30 */ s16 delay;
    /* 0x32 */ s16 life;
    /* 0x34 */ u32 stopMsg;
    /* 0x38 */ s32 fadeTime;
    /* 0x3C */ f32 alpha;
    /* 0x40 */ f32 width;
    /* 0x44 */ f32 taper;
} FxTrailGlow; /* size: 0x48 */

/* A jagged line, like lightning. */
typedef struct FxTrailBolt {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 state;
    /* 0x08 */ FxTrailNode list;
    /* 0x14 */ Txg *tex;
    /* 0x18 */ s32 image;           /* number of the texture */
    /* 0x1C */ f32 texStart;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ Chr *owner;
    /* 0x28 */ s32 targetNo;
    /* 0x2C */ struct Model *ownerModel;
    /* 0x30 */ HSD_GObj *gobj;
    /* 0x34 */ FxTrailItem *items;
    /* 0x38 */ s16 max;
    /* 0x3A */ s16 steps;
    /* 0x3C */ s16 delay;
    /* 0x3E */ s16 life;
    /* 0x40 */ u32 stopMsg;
    /* 0x44 */ s32 fadeTime;
    /* 0x48 */ f32 alpha;
    /* 0x4C */ f32 width;
    /* 0x50 */ f32 segLength;       /* longest piece of the line */
    /* 0x54 */ f32 jitter;          /* farthest a point is moved to the side */
} FxTrailBolt; /* size: 0x58 */

/* Particles along the way of a joint. */
typedef struct FxTrailParticle {
    /* 0x00 */ u32 flags;           /* 0x10000: particles, else generators, 0x40000: moves generator */
    /* 0x04 */ s32 state;
    /* 0x08 */ Chr *owner;
    /* 0x0C */ s32 targetNo;
    /* 0x10 */ struct Model *ownerModel;
    /* 0x14 */ MtxPtr mtx;
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec cur;
    /* 0x30 */ Vec prev;
    /* 0x3C */ f32 last[3];         /* where the last particle was made */
    /* 0x48 */ u32 steps;           /* of the curve, per frame */
    /* 0x4C */ f32 spacing;
    /* 0x50 */ s16 linkNo;
    /* 0x52 */ s16 bank;
    /* 0x54 */ s16 id;
    /* 0x56 */ s16 delay;
    /* 0x58 */ s16 life;
    /* 0x5A */ s16 stopMsg;
    /* 0x5C */ struct HSD_Generator *gen;  /* follows the joint with flag 0x40000 */
    /* 0x60 */ struct HSD_psAppSRT *genSRT;
} FxTrailParticle; /* size: 0x64 */

/* a picture of a lens flare */
typedef struct FxFlarePart {
    /* 0x00 */ ListNode node;
    /* 0x0C */ struct FxFlare *owner;
    /* 0x10 */ GXTexObj texObj;
    /* 0x30 */ s16 image;
    /* 0x32 */ s16 size;
    /* 0x34 */ f32 dist; /* place on the line from the center of the screen to the light: 1 is the light */
    /* 0x38 */ GXColor color;
} FxFlarePart; /* size: 0x3C */

typedef struct FxFlare {
    /* 0x00 */ u32 flags; /* 0x10000 hidden, 0x20000 and 0x40000 at a position, 0x80000 at a matrix */
    /* 0x04 */ s32 state;
    /* 0x08 */ ListNode list;
    /* 0x14 */ Txg *tex;
    /* 0x18 */ HSD_GObj *gobj;
    /* 0x1C */ FxFlarePart *parts;
    /* 0x20 */ s32 count;
    /* 0x24 */ union { Vec v; MtxPtr mtx; } pos;
    /* 0x30 */ Vec screenPos;
    /* 0x3C */ f32 radius; /* of the light: fxFlareGetVisible looks around it for what covers it */
} FxFlare; /* size: 0x40 */

/* a picture that faces the camera */
typedef struct FxSprite {
    /* 0x00 */ u32 flags; /* 1 depth test, 2 depth write, 0x10000 and 0x20000 mirrored */
    /* 0x04 */ s32 unk4;
    /* 0x08 */ HSD_GObj *gobj;
    /* 0x0C */ Txg *tex;
    /* 0x10 */ MtxPtr mtx;
    /* 0x14 */ f32 size;
    /* 0x18 */ f32 alpha;
} FxSprite; /* size: 0x1C */

FxTrail *fxTrailCreate(Chr *owner, MtxPtr mtx, s32 flags, s32 points, s32 steps);
void fxTrailSetupGX(HSD_CObj *cobj, s32 *flagsPtr);
void fxTrailGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailDrawTip(HSD_CObj *cobj, FxTrail *trail, f32 alpha, f32 edgeAlpha);
void fxTrailFree(void *data);
FxTrailMulti *fxTrailMultiCreate(Chr *owner, s32 flags, s32 count, s32 center, s32 points, s32 steps);
void fxTrailMultiAddPoint(FxTrailMultiItem *item);
void fxTrailMultiSetupGX(s32 *flagsPtr);
void fxTrailMultiGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailMultiFree(void *data);
FxTrailClaw *fxTrailClawCreate(Txg *txg, Chr *owner, MtxPtr mtx, s32 count, s32 points, s32 steps);
s32 fxTrailClawTask(FxTrailClaw *o, u32 flags);
void fxTrailClawFree(void *data);
FxTrailGlow *fxTrailGlowCreate(Chr *owner, Txg *txg, s32 count, s32 points, s32 steps);
void fxTrailGlowSetupGX(s32 flags);
void fxTrailGlowGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailGlowFree(void *data);
FxTrailBolt *fxTrailBoltCreate(s32 flags, Txg *txg, Chr *owner, s32 count, s32 points, s32 steps);
void fxTrailBoltSetupGX(s32 *flagsPtr);
void fxTrailBoltGXProc(HSD_GObj *gobj, u32 pass);
void fxTrailBoltFree(void *data);
FxTrailParticle *fxTrailParticleCreate(Chr *owner, s32 linkNo, s32 bank, s32 id);
void fxTrailParticleAddGenerator(FxTrailParticle *s);
void fxTrailParticleAddParticle(FxTrailParticle *s);
FxFlare *fxFlareCreate(Txg *tex, int flags, int count);
s32 fxFlareTask(FxFlare *flare, u32 msg);
void fxFlareGXProc(HSD_GObj *gobj, u32 pass);
f32 fxFlareGetVisible(FxFlare *flare, Vec *pos, HSD_CObj *cobj);
void fxFlareSetupGX(void);
void fxFlareDrawPart(FxFlarePart *part, Vec *pos);
void fxFlareDrawPartRot(FxFlarePart *part, Vec *pos, s32 angle);
void fxFlareFree(void *data);
FxSprite *fxSpriteCreate(s32 flags, Txg *tex, MtxPtr mtx);
void fxSpriteSetupGX(s32 flags);
void fxSpriteGXProc(HSD_GObj *gobj, u32 pass);
void fxSpriteFree(void *data);
void fxTrailDraw(HSD_CObj *cobj, FxTrail *strip);
void fxTrailDrawSingle(HSD_CObj *cobj, FxTrail *strip);
void fxTrailMultiDraw(FxTrailMulti *o);
void fxTrailMultiDrawScreen(FxTrailMulti *o);
void fxTrailGlowDraw(FxTrailGlow *a, FxTrailItem *b, Vec *up);
void fxTrailBoltDraw(FxTrailBolt *obj, FxTrailItem *trail, Vec *dir);

#endif
