#ifndef AUTO_TEXT_80163B40_H
#define AUTO_TEXT_80163B40_H

#include "common.h"

typedef struct { u8 r, g, b, a; } Col801643D8;
typedef struct { f32 t; u8 c[4]; } Key801643D8;

void DrawRectangle(u8 *arg0, f32 x, f32 y, f32 w, f32 h);
void perfGraphSetup(u8 arg0, f32 farg0, f32 farg1);
s32 perfGraphDrawString(s8 *str, Col801643D8 col, f32 x, f32 y);
void perfGraphDrawBar(Key801643D8 *p, f32 x0, f32 y0, f32 x1, f32 y1);
void perfGraphDrawScale(Col801643D8 col, f32 x0, f32 y0, f32 x1, f32 y1, f32 n);

#endif
