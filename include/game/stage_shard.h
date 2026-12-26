#ifndef GAME_STAGE_SHARD_H
#define GAME_STAGE_SHARD_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "game/model.h"
#include "game/stage.h"

s32 shardCreate(Stage *stage, StageChunk *chunk, s32 type);
s32 stageBreakCreate(Stage *stage, Model *model, Vec *pos);

#endif
