#ifndef AUTO_TEXT_80048C78_H
#define AUTO_TEXT_80048C78_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "auto/text_80010120.h"

typedef struct {
    f32 x, y, z;
} ShardVec;
typedef struct {
    u8 pad0[0x18];
    Model *model;
    u8 pad1C[4];
    Model *altModel;
    u8 pad24[4];
    Model *shardModels[14];
    s32 shardCount;
} ShardOwner;
typedef struct {
    s32 flags;
    u8 pad4[8];
    s16 partNo;
    u8 padE[8];
    s16 modelNo;
} ShardParam;

s32 shardCreate(ShardOwner *owner, ShardParam *param, s32 type);
s32 stageBreakCreate(char *arg0, Model *model, f32 *arg2);

#endif
