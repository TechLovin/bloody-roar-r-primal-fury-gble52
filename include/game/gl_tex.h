#ifndef GAME_GL_TEX_H
#define GAME_GL_TEX_H

#include "common.h"
#include "auto/text_80010120.h"

typedef struct GlTexImage {
    u32 num;
    u32 fmt;
    u32 tlut_fmt;
    u32 width;
    u32 height;
    u16 palnum;
    u16 palflag;
    void *data[1];
} GlTexImage;
typedef struct GlTexTable {
    u32 num;
    GlTexImage *image[1];
} GlTexTable;

s32 texGetSize(u32 fmt, s32 w, s32 h);
void texPrintInfo(GlTexTable *table, s32 no, s32 img, s32 pal, s32 arg4);
void texDrawPreview(GlTexTable *table, s32 no, s32 img, s32 pal, s32 arg4);
void modelRemoveShadows(Model *model);

#endif
