#ifndef GAME_GL_TEX_H
#define GAME_GL_TEX_H

#include "common.h"
#include "auto/text_80017E34.h"
#include "auto/text_80010120.h"

s32 texGetSize(u32 fmt, s32 w, s32 h);
void texPrintInfo(Txg *table, s32 no, s32 img, s32 pal, s32 unused4);
void texDrawPreview(Txg *table, s32 no, s32 img, s32 pal, s32 unused4);
void modelRemoveShadows(Model *model);

#endif
