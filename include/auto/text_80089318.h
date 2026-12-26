#ifndef AUTO_TEXT_80089318_H
#define AUTO_TEXT_80089318_H

#include "common.h"
#include "dolphin/mtx.h"
#include "auto/text_8006BEF8.h"

/* A sprite, text or 3D panel of the menus and the fight display, a task made by obj2dCreate. */
typedef struct Obj2d {
    /* 0x000 */ s32 state;
    /* 0x004 */ u32 flags;
    /* 0x008 */ u32 animFlags; /* running interpolations, one bit each */
    /* 0x00C */ Script *script;
    /* 0x010 */ s32 *cmdStart; /* the command list, cmd is the next one */
    /* 0x014 */ s32 *cmd;
    /* 0x018 */ s32 wait;
    /* 0x01C */ s32 animDelay;
    /* 0x020 */ s32 loopCount;
    /* 0x024 */ s32 posTime;
    /* 0x028 */ s32 colorTime;
    /* 0x02C */ s32 rotXTime;
    /* 0x030 */ s32 rotYTime;
    /* 0x034 */ s32 rotZTime;
    /* 0x038 */ s32 scaleTime;
    /* 0x03C */ s32 sizeTime;
    /* 0x040 */ s32 uvTime;
    /* 0x044 */ s32 *handle;
    /* 0x048 */ s32 drawFlags;
    /* 0x04C */ s32 x;
    /* 0x050 */ s32 destX;
    /* 0x054 */ s32 y;
    /* 0x058 */ s32 destY;
    /* 0x05C */ s32 color;
    /* 0x060 */ s32 destColor;
    /* 0x064 */ s32 w;
    /* 0x068 */ s32 destW;
    /* 0x06C */ s32 h;
    /* 0x070 */ s32 destH;
    /* 0x074 */ s32 depth;
    /* 0x078 */ s32 destDepth;
    /* 0x07C */ f32 rotX;
    /* 0x080 */ f32 destRotX;
    /* 0x084 */ f32 rotY;
    /* 0x088 */ f32 destRotY;
    /* 0x08C */ f32 rotZ;
    /* 0x090 */ f32 destRotZ;
    /* 0x094 */ f32 uv[8];
    /* 0x0B4 */ f32 destUv[8];
    /* 0x0D4 */ s32 number;
    /* 0x0D8 */ s32 digits;
    /* 0x0DC */ char *text;
    /* 0x0E0 */ u16 texId;
    /* 0x0E2 */ u8 padE2[2];
    /* 0x0E4 */ s32 layer;
    /* 0x0E8 */ u8 tex;
    /* 0x0E9 */ u8 image;
    /* 0x0EA */ u8 palette;
    /* 0x0EB */ u8 texFlags;
    /* 0x0EC */ s32 z;
    /* 0x0F0 */ f32 scale;
    /* 0x0F4 */ f32 destScale;
    /* 0x0F8 */ u16 primFlags;
    /* 0x0FA */ u8 padFA[2];
    /* 0x0FC */ f32 pos3d[3];
    /* 0x108 */ Vec destPos3d;
    /* 0x114 */ f32 size3d[2];
    /* 0x11C */ f32 destSize3d[2];
    /* 0x124 */ s32 primTex;
    /* 0x128 */ s32 primImage;
    /* 0x12C */ f32 values[4];
    /* 0x13C */ f32 destValues[4];
} Obj2d;Obj2d *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 obj2dTask(s32 *task, u32 msg);
void obj2dUpdate(Obj2d *obj);
void obj2dDraw(void *p);

#endif
