#ifndef SYSDOLPHIN_BASELIB_SPLINE_H
#define SYSDOLPHIN_BASELIB_SPLINE_H

#include "common.h"
#include "dolphin/mtx.h"

typedef struct HSD_Spline {
    /* 0x00 */ u8 type; /* 0 linear, 1 Bezier, 2 B-spline, 3 cardinal */
    /* 0x02 */ s16 numcv;
    /* 0x04 */ f32 tension;
    /* 0x08 */ Vec *cv;
    /* 0x0C */ f32 totalLength;
    /* 0x10 */ f32 *segLength;
    /* 0x14 */ f32 (*segPoly)[5];
} HSD_Spline;

f32 splGetHelmite(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void splArcLengthPoint(); /* no parameter list: callers pass different arguments */

#endif
