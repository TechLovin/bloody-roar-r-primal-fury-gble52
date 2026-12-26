#ifndef AUTO_TEXT_800E4388_H
#define AUTO_TEXT_800E4388_H

#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_80010120.h"
#include "auto/text_80017E34.h"
#include "auto/text_8003CC08.h"
#include "sysdolphin/baselib/gobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"

/* Lightning: starts bolts at a point, which grow, branch and fade. */
typedef struct FxBoltParam {
    /* 0x00 */ s16 maxPoints;
    /* 0x02 */ s16 count;
    /* 0x04 */ s32 step; /* most points added in a frame */
    /* 0x08 */ f32 width; /* half of it */
    /* 0x0C */ f32 length; /* of a piece */
    /* 0x10 */ f32 branchRate;
} FxBoltParam;

typedef struct FxBolt {
    /* 0x00 */ u32 flags; /* 1, 2: test and write depth, 0x10000: position set, 0x20000: follows posMtx, 0x80000: pos given,
                             0x100000: follows dirMtx, 0x400000: upwards, 0x800000: no new bolts */
    /* 0x04 */ ListNode list; /* of FxBoltBranch */
    /* 0x10 */ Txg *tex;
    /* 0x14 */ s32 image;
    /* 0x18 */ f32 texStart;
    /* 0x1C */ f32 texSpeed; /* always 0 */
    /* 0x20 */ HSD_GObj *gobj;
    /* 0x24 */ Chr *owner;
    /* 0x28 */ s16 targetNo; /* this message to this number stops it */
    /* 0x2A */ s16 stopMsg;
    /* 0x2C */ FxBoltParam param;
    /* 0x40 */ MtxPtr posMtx;
    /* 0x44 */ MtxPtr dirMtx;
    /* 0x48 */ Vec posOffset;
    /* 0x54 */ Vec dirOffset;
    /* 0x60 */ Vec pos;
    /* 0x6C */ Vec dir;
    /* 0x78 */ s32 spreadMin;
    /* 0x7C */ s32 spreadMax;
    /* 0x80 */ f32 bendAngle;
    /* 0x84 */ s16 shots;
    /* 0x86 */ s16 interval;
    /* 0x88 */ s16 timer;
    /* 0x8A */ s16 fadeTime;
    /* 0x8C */ s16 perShot;
} FxBolt; /* size 0x90 */

/* Sparks that run along a row of joints. */
typedef struct FxSpark {
    /* 0x00 */ u32 flags; /* 4: does not end with the owner's model, 0x10000: restarts, 0x20000: always drawn, 0x40000: even steps */
    /* 0x04 */ s32 state;
    /* 0x08 */ ListNode list; /* of FxSparkItem */
    /* 0x14 */ HSD_GObj *gobj;
    /* 0x18 */ Chr *owner;
    /* 0x1C */ s32 targetNo;
    /* 0x20 */ Model *ownerModel;
    /* 0x24 */ Txg *tex;
    /* 0x28 */ s32 image;
    /* 0x2C */ f32 texStart;
    /* 0x30 */ f32 texSpeed; /* always 0 */
    /* 0x34 */ void *buf; /* of the arrays below and those of the items */
    /* 0x38 */ MtxPtr *mtxs; /* these three have one element per joint */
    /* 0x3C */ f32 *radii;
    /* 0x40 */ f32 *lengths; /* to the next joint; 0: not measured in this frame */
    /* 0x44 */ s16 jointCount;
    /* 0x46 */ s16 itemCount;
    /* 0x48 */ s16 maxPoints;
    /* 0x4A */ s16 fadeTime;
    /* 0x4C */ s16 *path; /* its number of joints, then the joints */
    /* 0x50 */ f32 maxSpeed;
    /* 0x54 */ f32 width; /* half of it */
    /* 0x58 */ f32 pointDist;
    /* 0x5C */ f32 jitter;
    /* 0x60 */ f32 alpha;
    /* 0x64 */ s16 interval;
    /* 0x66 */ s16 timer;
    /* 0x68 */ u32 life; /* 0: no limit */
    /* 0x6C */ u32 stopMsg;
} FxSpark; /* size 0x70 */

/* the particles of a character's hits */
typedef struct ChrTrailParticle {
    /* 0x0 */ s16 look; /* 0: flags 0x10008, else 0x20008 */
    /* 0x2 */ s16 bank;
    /* 0x4 */ s16 id;
    /* 0x6 */ s16 genBank; /* 0: no generator */
    /* 0x8 */ s16 genId;
} ChrTrailParticle;

extern GXColor chrTrailColors[18];
extern s16 *fxSparkPaths[22];
extern f32 fxSparkScales[18];
extern f32 fxSparkBeastScales[18];
extern f32 fxSparkJointScales[150];
extern char fxTrailTexNames[18][16];
extern s16 chrTrailPoints[18][2];
extern s16 chrTrailImages[18];
extern ChrTrailParticle chrTrailParticles[18];
extern ChrTrailParticle chrTrailBeastParticles[18];
extern Vec chrTrailHandPos[18][3];
extern Vec chrTrailFootPos[18][3];
extern Vec chrTrailColoredPos[18][3];

FxBolt *fxBoltCreate(s32 flags, Chr *owner, Txg *tex, MtxPtr posMtx, MtxPtr dirMtx);
s32 fxBoltTask(FxBolt *fx, u32 msg);
struct FxBoltBranch;
void fxBoltRemoveBranch(struct FxBoltBranch *bolt);
void fxBoltUpdateBranch(void *branch);
void fxBoltSetupGX(s32 flags);
void fxBoltGXProc(HSD_GObj *gobj, u32 pass);
void fxBoltFree(void *data);
FxSpark *fxSparkCreate(Chr *owner, Txg *tex, s32 jointCount, s32 itemCount, s32 maxPoints);
void fxSparkGXProc(HSD_GObj *gobj, u32 pass);
void fxSparkFree(void *data);


#endif
