#ifndef AUTO_TEXT_80013F24_H
#define AUTO_TEXT_80013F24_H

#include "common.h"

typedef struct ArSub { s32 w0; s32 w4; f32 f8; void *pC; f32 f10[4]; void *fn20; s32 n24; void *p28; s32 pad2C; } ArSub;
typedef struct ArEnt { u32 flags; u8 pad4[8]; void *pC; ArSub s[3]; } ArEnt;
typedef struct ArNode { u32 flags; s16 idx; u8 pad6[0x1A]; } ArNode;
typedef struct ArHdr { s16 pad0; s16 count; ArNode *nodes; } ArHdr;
typedef struct ArObj {
    u32 flags; ArEnt *ents; u8 *tbl; f32 time, timeStep, blendEnd, f18; ArHdr *hdr; s32 actNo;
    s16 *map24; s16 *map28; s32 count;
    f32 *mtx30; s32 *banks; s32 n38; u8 *model;
} ArObj;
typedef struct Fn14010Elem {
    s32 flags; void *joints; s32 unk8; f32 time; f32 timeStep; char pad14[8];
    s32 data; s32 actNo; s32 map; s32 mirrorMap; s32 jointCount;
    void *mtx; s32 *banks; s32 bankCount; void *model;
} Fn14010Elem;
typedef struct Fn14010Src { char pad0[0x24]; s16 *unk24; char pad28[0xC]; s32 unk34; s32 unk38; char pad3C[0x60]; s32 unk9C[1]; } Fn14010Src;
typedef struct Node24 { s32 a; struct Node24 *b; struct Node24 *c; s32 d; s32 e; s32 f; } Node24;
typedef struct { char pad0[4]; s16 a; s16 count; char pad8[8]; f32 *vals; } AnimTbl;
typedef struct { char pad0[4]; AnimTbl *tbl; } AnimInner;
typedef struct { char pad0[0x1c]; AnimInner *inner; } AnimObj;
typedef struct Obj80013F24 { u32 flags; f32 f[16]; } Obj80013F24;
typedef struct Obj14 {
    u32 flags;
    u8 pad4[8];
    f32 time;
    u8 pad10[8];
    f32 unk18;
    u8 pad1C[0x18];
    s32 *banks;
    s32 bankCount;
    u8 pad3C[4];
} Obj14;

void jointInit(Obj80013F24 *o);
Fn14010Elem *motCreate(Fn14010Src *arg0, s32 arg1, s32 arg2);
void motFree(s32 arg0);
void motSetBank(Obj14 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 motFindBank(Obj14 *arg0, s32 arg1);
s32 motStart(Obj14 *arg0, s32 arg1, f32 farg0);
s32 motApplyFlip(s32 *arg0);
s32 motFindBankOf(Obj14 *arg0, Obj14 *arg1, s32 arg2);
s32 motStartFrom(Obj14 *arg0, Obj14 *arg1, s32 arg2, f32 farg0);
void motCopy(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 motExists(s32 *arg0, s32 arg1);
u32 motBankGet(s32 *arg0, s32 arg1);
s32 motBindTracks(void *arg);
void motBeginBlend(ArObj *o, s32 unused);
s32 motUpdate(ArObj *o);
void motLerpKey(f32 *out, void *arg1, s32 idx, f32 t);
void fn_800160D0(void);
void motEvalTrack(void *arg0, f32 t, f32 t1, f32 t0);
s32 motTimeToKey(AnimObj *obj, s32 idx, f32 val);
f32 motKeyToTime(AnimObj *obj, s32 idx);
void motDebugPrint(void *arg0);
void motPrintFlags(u32 *p);
s32 motRelocate(u8 *arg0);
void colListInit(Node24 *p, int n);

#endif
