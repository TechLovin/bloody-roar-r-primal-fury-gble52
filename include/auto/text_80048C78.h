#ifndef AUTO_TEXT_80048C78_H
#define AUTO_TEXT_80048C78_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80010120.h"
#include "auto/text_80046AE8.h"

typedef struct {
    f32 x, y, z;
} ShardVec;

s32 shardCreate(Stage *stage, StageChunk *chunk, s32 type);
s32 stageBreakCreate(Stage *stage, Model *model, f32 *pos);

#endif
