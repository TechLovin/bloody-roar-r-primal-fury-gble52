#ifndef AUTO_TEXT_800B083C_H
#define AUTO_TEXT_800B083C_H

#include "common.h"
#include "auto/text_80042844.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/lobj.h"

/* User data of a test camera; the view turns round the camera's point of interest. */
typedef struct TestCam {
    /* 0x00 */ s16 mode; /* 0: turn, 1: move */
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 no;
    /* 0x06 */ u16 flags; /* 1: not selected, 2: takes the point of interest from cobj */
    /* 0x08 */ f32 pitch;
    /* 0x0C */ f32 yaw;
    /* 0x10 */ f32 dist;
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ HSD_CObj *cobj;
} TestCam; /* size: 0x24 */

/* The start of every menu of the test programs. Each menu has its own struct, which names the fields it uses. */
typedef struct TestMenu {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s32 work[26];
    /* 0x74 */ f32 floats[4];
    /* 0x84 */ s32 work2[8];
    /* 0xA4 */ void (*draw)(); /* no parameter list: each menu takes its own struct */
} TestMenu; /* size: 0xA8 */

/* A recording of a pad's buttons as runs of equal values. */
typedef struct KeyRec {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 *data; /* repeat count << 16 | buttons; 0xFFFF ends it */
    /* 0x08 */ s32 size;
    /* 0x0C */ u16 count; /* of the current run */
    /* 0x0E */ u16 value;
    /* 0x10 */ s32 pos;
    /* 0x14 */ s32 total; /* frames recorded; the position when playing */
} KeyRec; /* size 0x18 */
/* A value that moves to its target. */
typedef struct FadeValue {
    /* 0x0 */ f32 time; /* frames left */
    /* 0x4 */ f32 step;
    /* 0x8 */ f32 target;
    /* 0xC */ f32 value;
} FadeValue;

typedef struct Fade {
    /* 0x00 */ s32 state;
    /* 0x04 */ s16 active;
    /* 0x06 */ u16 flags;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u8 done;
    /* 0x0B */ u8 layer;
    /* 0x0C */ u16 delay;
    /* 0x0E */ u16 hold;
    /* 0x10 */ FadeValue e[4];
} Fade;
typedef struct Vec2S {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Vec2S;
typedef struct TexTest {
    /* 0x00 */ s32 state;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u16 no;
    /* 0x0A */ s16 idx;
    /* 0x0C */ s16 pal;
    /* 0x0E */ s16 lod;
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 msg;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ Vec2S pos;
    /* 0x1C */ Vec2S uv;
    /* 0x20 */ Vec2S size;
    /* 0x24 */ Vec2S ofs;
    /* 0x28 */ f32 rot;
} TexTest;

void vecZero(f32 *v);
void vec4Zero(f32 *v);
void vec4SetUnitX(f32 *v);
void vec4SetUnitY(f32 *v);
void mtxIdentity(f32 *p);
void mtxGetAxis(MtxPtr m, u8 axis, Vec *out);
void vecClamp(f32 *src, f32 *dst, f32 lo, f32 hi);
void vecClampYZ(f32 *src, f32 *dst, f32 lo, f32 hi);
void vecTruncDecimals(Vec *v, s32 decimals, Vec *out);
void mtxGetTrans(MtxPtr m, Vec *out);
void mtxClearTrans(MtxPtr m);
void mtxSetTransVec(Vec *v, MtxPtr m);
void mtxSetTrans(MtxPtr m, f32 x, f32 y, f32 z);
void mtxCopyTrans(MtxPtr src, MtxPtr dst);
void mtxSwapAxes(void *src, void *dst);
f32 truncDecimals(u32 decimals, f32 value);
void mtxMultVec(f32 *out, MtxPtr m, f32 *v);
void mtxMultVecSR(); /* no parameter list: callers pass different arguments */
s32 vecNormalize(f32 *dst, f32 *src, u8 axis);
f32 vecGetYawDeg(Vec *v);
void vecDirToAngleDeg(f32 *angle, f32 *dir);
void vecAngleToDirDeg(f32 *out, f32 *in);
MtxPtr jobjGetMtx(HSD_JObj *jobj);
void fn_800B1104(HSD_GObj *unused0);
void gobjAnimAll(HSD_GObj *gobj);
void jobjCountReset(void);
s32 jobjCountGet(s32 kind);
HSD_JObj *jobjFindNth(HSD_JObj *jobj, u32 index, s32 unused2);
void jobjCountTree(HSD_JObj *jobj, s32 mode);
s32 gobjFreeList(u8 pLink);
s32 gobjFreeByClass(u16 classifier);
void strcatFlagNames(s32 dst, s32 *names, u32 flags);
void testMenuInit(TestMenu *p, void (*draw)(), s16 x, s16 y);
s32 padAdjustWrapV(s32 *value, s32 step, s32 count);
s32 padAdjustClampH(s32 *value, s32 step, s32 count);
s32 padAdjustWrapH(s32 *value, s32 step, s32 count);
s32 padAdjustClampHF(f32 *p, f32 a, f32 b);
s32 padSetFlagOnPress(u32 *p, u32 m, u32 v);
s32 padClearFlagOnPress(u32 *p, u32 m, u32 v);
s32 padToggleFlagOnPress(u32 *p, u32 m, u32 v);
s32 testMenuDraw(TestMenu *menu);
void fadeStart(s16 delay, u16 flags);
void fadeSetHold(s16 hold);
void fadeTo(u32 channel, f32 target, f32 time);
void fadeFromTo(u32 channel, f32 from, f32 target, f32 time);
void fadeSetLayer(u8 layer);
void fadeSetFlags(s16 flags);
void fadeFlagsOr(s16 flags);
void fadeFlagsAnd(s16 mask);
s32 fadeFlagsTest(u16 mask);
u8 fadeGetDone(void);
u16 fadeGetHold(void);
void fadeRun(void);
s32 fadeTask(Fade *obj, u32 msg);
void testCamSetTarget(FightCam *cam, f32 *pos);
void testCamControl(FightCam *camera, s32 flags);
s32 testTxgTask(TexTest *obj, u32 taskMsg);
void keyRecClear(KeyRec *rec);
void keyRecAlloc(KeyRec *rec, s32 size, u32 flags, s32 alloc);
void keyRecFlagsAnd(KeyRec *rec, s32 mask);
s32 keyRecWrite(KeyRec *rec, u16 val);
s32 keyRecFinish(KeyRec *rec);
s32 keyRecGetPercent(KeyRec *rec, s32 kind);
u32 keyRecRead(KeyRec *rec);
u32 inputMapMirror(Chr *s, Chr *chr, s32 buttons);
void testCamGXProc(HSD_GObj *gobj, u32 unused1);
void testLightGXProc(HSD_GObj *gobj, u32 pass);
void objListClear(void);
HSD_CObj *objListLoadCObj(HSD_CObjDesc *desc, HSD_WObjDesc *eye, HSD_WObjDesc *interest);
HSD_LObj *objListLoadLObj(HSD_LObjDesc *desc);
void lightDescSet(HSD_LObjDesc *desc, HSD_LObjDesc *next, HSD_WObjDesc *position, HSD_LightAttn *attn);
s32 objListLoadJObj(HSD_Joint *joint);
u8 testFrameWait(void);
void testFrameStart(); /* no parameter list: callers pass different arguments */

#endif
