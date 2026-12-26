#ifndef AUTO_TEXT_80096D34_H
#define AUTO_TEXT_80096D34_H

#include "common.h"
#include "auto/text_8000EBC4.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"

void testCamSelect(HSD_GObj *unused0);
void testCamApply(HSD_GObj *gobj);
void testCamInput(HSD_GObj *gobj, s32 flip);
u16 testCamAddCount(s16 delta);
HSD_GObj *testLightCreate(u8 gx_link, u32 params);
s32 lightCountList(SceneData *scene);
s32 testLightLoad(u8 gx_link, char *name, u32 params);
void testCubeCallback(s32 op);
void testGridCallback(s32 op, s32 color);
void testModelLoad(u8 gx_link, char *name, u32 keepFlags);
s32 testPrimTask(s32 *state, u32 msg);
s32 testTextTask(s32 *state, u32 msg);
s32 testFadeTask(s32 *p, u32 msg);
struct HitMark *hitMarkCreate(s32 flags, Vec *pos1, Vec *pos2, f32 radius, f32 scaleU, f32 scaleV);
s32 fn_8009E198(s32 unused0);
s32 testMovieTask(s32 *work, u32 msg);
s32 testMenu(u32 *runMode);
s32 testRun(s32 unused0);
void testInitData(void);
void testZListProc(HSD_GObj *unused0);
void testDrawCross(Vec *p, u32 c0, u32 c1, f32 d);
void testDrawInterest(HSD_GObj *gobj, u32 pass);
void testJointFreeData(void *data);
void testModelFreeData(void *data);
struct TestCam *testCamCallback(u8 op, HSD_GObj *gobj, HSD_CObj *cobj);
struct TestMtx *testMtxCallback(u8 op, HSD_GObj *gobj);
struct TestJoint *testJointCallback(u8 op, HSD_GObj *gobj);
struct TestModel *testModelCallback(u8 op, HSD_GObj *gobj);
s32 testNormal(void);
void testNormalInit(void);
s32 testGame(void);
void testGameInit(void);
s32 testTxgViewer(void);
s32 testMemoryCard(void);
s32 testMovie(void);
void faceEditDraw(u8 *menu);
void faceEditUpdate(void *menu);
s32 faceEditTask(void *menu, u32 msg);
s32 testFaceEdit(void);
void testFaceEditInit(void);
s32 seqEditTask(s32 *state, u32 msg);
s32 testSeqEdit(void);
void testSeqEditInit(void);

#endif
