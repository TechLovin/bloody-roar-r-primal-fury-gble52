#ifndef AUTO_TEXT_80048C78_H
#define AUTO_TEXT_80048C78_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"

typedef struct {
    f32 x, y, z;
} ShardVec;
typedef struct {
    u32 flags;
    ShardVec pos;
    u8 pad10[0x24];
    ShardVec rot;
    u8 pad40[0x34];
    f32 mtx[3][4];
    u8 padA4[4];
    u8 *bone;
    u8 padAC[8];
} ShardPart;
typedef struct {
    u32 flags;
    u8 pad4[0x28];
    HSD_GObj *gobj;
    void *root;
    s32 num;
    ShardPart *parts;
} ShardModel;
typedef struct {
    u8 pad0[0x18];
    ShardModel *model;
    u8 pad1C[4];
    ShardModel *altModel;
    u8 pad24[4];
    s32 *shardModels[14];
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
s32 stageBreakCreate(char *arg0, s32 *arg1, f32 *arg2);

#endif
