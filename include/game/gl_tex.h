#ifndef GAME_GL_TEX_H
#define GAME_GL_TEX_H

#include "common.h"
#include "game/col_test.h"
#include "game/model.h"

s32 texGetSize(u32 fmt, s32 w, s32 h);
void texPrintInfo(Txg *table, s32 no, s32 img, s32 pal, s32 unused4);
void texDrawPreview(Txg *table, s32 no, s32 img, s32 pal, s32 unused4);
void modelRemoveShadows(Model *model);

#endif
