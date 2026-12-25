#ifndef AUTO_TEXT_800885B4_H
#define AUTO_TEXT_800885B4_H

#include "common.h"

/* A sprite, text or 3D panel of the menus and the fight display, a task made by obj2dCreate. */
typedef struct Obj2d {
    s32 state;
    u32 flags;
    u32 animFlags; /* running interpolations, one bit each */
    struct { u8 pad0[0x10]; struct { u8 pad0[0x5C]; s32 unk5C; } *unk10; } *script;
    s32 *cmdStart; /* the command list, cmd is the next one */
    s32 *cmd;
    s32 wait;
    s32 animDelay;
    s32 loopCount;
    s32 posTime;
    s32 colorTime;
    s32 rotXTime;
    s32 rotYTime;
    s32 rotZTime;
    s32 scaleTime;
    s32 sizeTime;
    s32 uvTime;
    s32 *handle;
    s32 drawFlags;
    s32 x;
    s32 destX;
    s32 y;
    s32 destY;
    s32 color;
    s32 destColor;
    s32 w;
    s32 destW;
    s32 h;
    s32 destH;
    s32 depth;
    s32 destDepth;
    f32 rotX;
    f32 destRotX;
    f32 rotY;
    f32 destRotY;
    f32 rotZ;
    f32 destRotZ;
    f32 uv[8];
    f32 destUv[8];
    s32 number;
    s32 digits;
    char *text;
    u16 texId;
    u8 padE2[2];
    s32 layer;
    u8 tex;
    u8 image;
    u8 palette;
    u8 texFlags;
    s32 z;
    f32 scale;
    f32 destScale;
    u16 primFlags;
    u8 padFA[2];
    f32 pos3d[3];
    f32 destPos3d[3];
    f32 size3d[2];
    f32 destSize3d[2];
    s32 primTex;
    s32 primImage;
    f32 values[4];
    f32 destValues[4];
} Obj2d; /* 0x14C */

s32 sndTestCreate(); /* no parameter list: callers pass different arguments */
s32 sndTestTask(s32 *arg0, u32 arg1);
s32 messageTestCreate(s32 arg0);
s32 messageTestUnlockTask(s32 *arg0, u32 arg1);
s32 messageTestCardTask(s32 *arg0, u32 arg1);
Obj2d *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 obj2dTask(s32 *arg0, u32 arg1);
void obj2dUpdate(Obj2d *arg0);
void obj2dDraw(void *p);

#endif
