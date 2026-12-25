#ifndef AUTO_TEXT_80013F24_H
#define AUTO_TEXT_80013F24_H

#include "common.h"
#include "auto/text_80010120.h"

/* The keys of one value of a joint, in a motion's data. */
typedef struct MotKeys {
    /* 0x00 */ u32 flags; /* 1 position, 2 scale, 0x1C rotation; 0x02000000: a key is four halves of floats */
    /* 0x04 */ s16 joint; /* number of the joint in the motion; below 0 for the list of the frames */
    /* 0x06 */ s16 count;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ f32 *times;
    /* 0x14 */ u16 *values;
    /* 0x18 */ u8 pad18[8];
} MotKeys;

typedef struct MotData {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 count;
    /* 0x4 */ MotKeys *keys;
    /* 0x8 */ f32 start; /* the change from the motion before ends here */
    /* 0xC */ f32 end;
} MotData;

/* A motion file. */
typedef struct MotBank {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ u16 relocated;
    /* 0x4 */ s16 first; /* number of the first motion */
    /* 0x6 */ s16 count;
    /* 0x8 */ MotData **motions;
} MotBank;

/* The position, the scale or the rotation of a joint while a motion plays. */
typedef struct MotValue {
    /* 0x00 */ u32 flags; /* 1 had keys in the motion before, 2 changes over from it */
    /* 0x04 */ s32 key;
    /* 0x08 */ f32 time;
    /* 0x0C */ MotKeys *keys;
    /* 0x10 */ f32 value[4];
    /* 0x20 */ void (*interpolate)(f32 *out, MotKeys *keys, s32 key, f32 time);
    /* 0x24 */ s32 keySize;
    /* 0x28 */ f32 *out; /* in the model's joint */
    /* 0x2C */ u8 pad2C[4];
} MotValue;

typedef struct MotTrack {
    /* 0x00 */ u32 flags; /* 1 the root, 0x70 and 0x700: axis the mirrored motion turns round;
                             0x1000 up: scale and adjust are used; the top 8 bits: group of joints */
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 adjust;
    /* 0x0C */ ModelJoint *joint;
    /* 0x10 */ MotValue values[3]; /* position, scale, rotation */
} MotTrack; /* 0xA0 */

/* A motion that moves a model. */
typedef struct Motion {
    /* 0x00 */ u32 flags; /* 1 stopped, 2 at the end, 4 mirrored, 8 loops, 0x40 changes over from the motion before,
                             0x100: only the groups of joints in the top 8 bits */
    /* 0x04 */ MotTrack *tracks;
    /* 0x08 */ ModelJoint *joints;
    /* 0x0C */ f32 time;
    /* 0x10 */ f32 timeStep;
    /* 0x14 */ f32 blendEnd;
    /* 0x18 */ f32 blendStart;
    /* 0x1C */ MotData *data;
    /* 0x20 */ s32 actNo;
    /* 0x24 */ s16 *map; /* the count, then the model's joint for each joint of the motion */
    /* 0x28 */ s16 *mirrorMap;
    /* 0x2C */ s32 jointCount;
    /* 0x30 */ MtxPtr mtx;
    /* 0x34 */ MotBank **banks;
    /* 0x38 */ s32 bankCount;
    /* 0x3C */ Model *model;
} Motion; /* 0x40 */

void jointInit(); /* no parameter list: modelInitJoints passes an argument it ignores */
Motion *motCreate(Model *model, s32 count, s32 bankCount);
void motFree(Motion *motions);
void motSetBank(Motion *motions, s32 count, s32 index, MotBank *bank);
s32 motFindBank(Motion *motion, s32 actNo);
s32 motStart(Motion *motion, s32 actNo, f32 blendEnd);
s32 motApplyFlip(Motion *motion);
s32 motFindBankOf(Motion *motion, Motion *owner, s32 actNo);
s32 motStartFrom(Motion *motion, Motion *owner, s32 actNo, f32 blendEnd);
void motCopy(Motion *dst, Motion *src, s32 count, s32 unused3, s32 jointCount);
s32 motExists(Motion *motion, s32 actNo);
MotData *motBankGet(MotBank *bank, s32 actNo);
s32 motBindTracks(Motion *a);
void motBeginBlend(Motion *o, s32 unused);
s32 motUpdate(Motion *o);
void motLerpKey(f32 *out, MotKeys *keys, s32 idx, f32 t);
void fn_800160D0(f32 *unused0, MotKeys *unused1, s32 unused2, f32 unused3);
void motEvalTrack(MotValue *a, f32 t, f32 t1, f32 t0);
s32 motTimeToKey(Motion *motion, f32 val);
f32 motKeyToTime(Motion *motion, s32 idx);
void motDebugPrint(Motion *motion);
void motPrintFlags(Motion *motion);
s32 motRelocate(MotBank *bank);
void colListInit(ColList *list, int n);

#endif
