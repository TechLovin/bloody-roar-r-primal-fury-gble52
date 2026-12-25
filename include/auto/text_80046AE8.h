#ifndef AUTO_TEXT_80046AE8_H
#define AUTO_TEXT_80046AE8_H

#include "common.h"

typedef struct ArE { u32 flags; s16 group; s16 pad6; s16 maxDamage; s16 damage; u8 padC[0xA]; s16 f16; s16 f18; u8 pad1A[6]; s16 breakTime; u8 pad22[2]; f32 shakeX, shakeY, shakeZ; u32 pad30; } ArE;
typedef struct ArT { u8 pad[0x3C]; f32 *shapes; } ArT;
typedef struct ArO { u32 flags; u8 pad4[0x3C]; s32 count; ArE *ents; u8 pad48[4]; ArT *hitSetB; } ArO;
typedef struct Ent48BA8 { u32 flags; s32 unk4; s32 unk8; s32 unkC; } Ent48BA8;
typedef struct Obj48BA8 { u8 pad[0x38]; s32 count38; Ent48BA8 *ents3C; s32 count40; ArE *ents44; } Obj48BA8;
typedef struct { u32 flags; char pad4[0xA4]; char *obj; char padAC[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;

void stageInit(s32 *p, s32 unused1);
void stageFree(u32 *p);
void stageSetWalls(u8 *obj, s32 mode);
void stageShake(s32 arg0);
void fn_800470B0(s32 arg0, s32 unused1);
f32 stageGetGroundY(s32 unused);
f32 *stageGetCenterMtx(s32 unused0);
s32 stageFindGround(f32 *arg0, f32 *arg1, s32 arg2);
void stagePlayWallSound(void *arg0, s32 arg1);
void stageDamageWalls(ArO *o, s32 a, s32 mode);
void stageUpdateWalls(u8 *o, s32 arg1);
s32 fn_80047FB8(s32 *p, s32 arg1);
s32 fn_80047FFC(s32 unused0);
void fn_80048058(s32 unused0, s32 unused1);
s32 stageCheckBehindFlag(Fn48764Ctx *arg0, s32 arg1);
s32 stageCheckBehind(Fn48764Ctx *arg0, s32 arg1);
s32 stageCheckAngleFlag(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 stageCheckAngle(Fn48764Ctx *arg0, s32 arg1, s32 arg2);
s32 stageCheckDir(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3);
void stageCheckValues(Obj48BA8 *obj);

#endif
