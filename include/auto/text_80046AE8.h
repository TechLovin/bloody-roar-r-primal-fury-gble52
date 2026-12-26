#ifndef AUTO_TEXT_80046AE8_H
#define AUTO_TEXT_80046AE8_H

#include "common.h"
#include "auto/text_80010120.h"

/* A wall of a stage, which can break. */
typedef struct StageChunk {
    /* 0x00 */ u32 flags; /* 1 shaking, 2 does not shake, 4 breaks at the first hit, 8 takes no damage, 0x10 in models[4],
                             0x20 with a shadow, 0x200 breaks its group, 0x400 to be broken */
    /* 0x04 */ s16 group; /* walls with the same number break together */
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 maxDamage;
    /* 0x0A */ s16 damage; /* -1: broken */
    /* 0x0C */ s16 jointWhole; /* these three are joints of the model, -1 for none */
    /* 0x0E */ s16 jointCracked;
    /* 0x10 */ s16 jointBroken;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 shardModel; /* index of the stage's shardModels, -1 for none */
    /* 0x18 */ s16 soundA; /* alone: one sound for each kind of hit; with soundB: always this one */
    /* 0x1A */ s16 soundB; /* alone: the first of three sounds */
    /* 0x1C */ s16 jointIntact; /* shown until the wall breaks */
    /* 0x1E */ s16 jointRubble; /* shown afterwards */
    /* 0x20 */ s16 breakTime;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ f32 shakeX;
    /* 0x28 */ f32 shakeY;
    /* 0x2C */ f32 shakeZ;
    /* 0x30 */ s32 unk30;
} StageChunk; /* size 0x34 */

typedef struct StageLine {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} StageLine; /* size 0x10 */

/* The stage of a fight. Its script allocates it. */
typedef struct Stage {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ struct ScrTask *script;
    /* 0x10 */ Model *models[6]; /* 1: the pieces of the breaking floor (GUESS), 2 and 4: the walls */
    /* 0x28 */ Model *shardModels[4];
    /* 0x38 */ s32 wallCount;
    /* 0x3C */ StageLine *walls;
    /* 0x40 */ s32 chunkCount;
    /* 0x44 */ StageChunk *chunks;
    /* 0x48 */ ColSet *sets[3]; /* 0: the floor, 1: one shape for each of the chunks */
    /* 0x54 */ s32 shakeDelay;
    /* 0x58 */ s32 shakeTimer;
    /* 0x5C */ s32 breakCount; /* the floor breaks once this reaches 2000 */
    /* 0x60 */ s32 shardCount; /* running shard tasks */
    /* 0x64 */ s32 unk64;
    /* 0x68 */ f32 groundY;
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70[3];
    /* 0x7C */ Mtx centerMtx;
    /* 0xAC */ f32 animFrame; /* of models[0] */
} Stage;

void stageInit(Stage *stage, s32 unused1);
void stageFree(Stage *stage);
void stageSetWalls(Stage *stage, s32 mode);
void stageShake(s32 power);
void fn_800470B0(s32 weight, s32 unused1);
f32 stageGetGroundY(s32 unused);
MtxPtr stageGetCenterMtx(s32 unused0);
s32 stageFindGround(f32 *pos, f32 *groundY, s32 getFlags);
void stagePlayWallSound(StageChunk *chunk, s32 kind);
void stageDamageWalls(Stage *stage, s32 a, s32 mode);
void stageUpdateWalls(Stage *stage, s32 unused1);
s32 fn_80047FB8(Stage *stage, s32 amount);
s32 fn_80047FFC(s32 unused0);
void fn_80048058(s32 unused0, s32 unused1);
s32 stageCheckBehindFlag(Model *model, s32 joint);
s32 stageCheckBehind(Model *model, s32 joint);
s32 stageCheckAngleFlag(Model *model, s32 joint, s32 maxAngle);
s32 stageCheckAngle(Model *model, s32 joint, s32 maxAngle);
s32 stageCheckDir(Model *model, s32 joint, s32 angle, s32 maxAngle);
void stageCheckValues(Stage *stage, s32 unused1);

#endif
