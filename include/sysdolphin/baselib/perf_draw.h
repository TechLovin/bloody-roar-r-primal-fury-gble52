#ifndef SYSDOLPHIN_BASELIB_PERF_DRAW_H
#define SYSDOLPHIN_BASELIB_PERF_DRAW_H

#include "common.h"
#include "dolphin/gx.h"

typedef struct StatBar {
    /* 0x0 */ s32 cnt;
    /* 0x4 */ GXColor col;
} StatBar;
typedef struct StatKey {
    /* 0x0 */ f32 t;
    /* 0x4 */ GXColor col;
} StatKey;
/* One thing perfGraphDraw draws */
typedef struct StatNode {
    /* 0x00 */ struct StatNode *next;
    /* 0x04 */ s32 type; /* 0 text, 1 bars, 2 keys */
    /* 0x08 */ union {
        char text[0x80];
        StatBar bar[16];
        StatKey key[16];
    } u;
} StatNode;

void DrawRectangle(GXColor color, f32 x, f32 y, f32 w, f32 h);
void perfGraphSetup(u8 lineWidth, f32 glyphW, f32 glyphH);
s32 perfGraphDrawString(s8 *str, GXColor col, f32 x, f32 y);
void perfGraphDrawBar(StatKey *p, f32 x0, f32 y0, f32 x1, f32 y1);
void perfGraphDrawScale(GXColor col, f32 x0, f32 y0, f32 x1, f32 y1, f32 n);

#endif
