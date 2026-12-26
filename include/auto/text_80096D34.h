#ifndef AUTO_TEXT_80096D34_H
#define AUTO_TEXT_80096D34_H

#include "common.h"
#include "auto/text_8000EBC4.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"

void testCamSelect(HSD_GObj *unused0);
void testCamApply(HSD_GObj *gobj);
void testCamInput(HSD_GObj *gobj, s32 arg1);
u16 testCamAddCount(s16 arg0);
HSD_GObj *testLightCreate(u8 gx_link, u32 arg1);
s32 lightCountList(SceneData *scene);
s32 testLightLoad(u8 gx_link, s32 arg1, u32 arg2);
void testCubeCallback(s32 arg0);
void testGridCallback(s32 arg0, s32 arg1);
void testModelLoad(u8 gx_link, s32 arg1, u32 arg2);
s32 testPrimTask(s32 *arg0, u32 arg1);
s32 testTextTask(s32 *arg0, u32 arg1);
s32 testFadeTask(s32 *p, u32 arg1);
struct HitMark *hitMarkCreate(s32 arg0, f32 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2);
s32 fn_8009E198(s32 unused0);
s32 testMovieTask(s32 *arg0, u32 arg1);
s32 testMenu(u32 *arg0);
s32 testRun(s32 arg0);
void testInitData(void);
void testZListProc(HSD_GObj *unused0);
void testDrawCross(f32 *p, u32 c0, u32 c1, f32 d);
void testDrawInterest(HSD_GObj *gobj, u32 pass);
void testJointFreeData(void *data);
void testModelFreeData(void *data);
struct TestCam *testCamCallback(u8 arg0, HSD_GObj *gobj, HSD_CObj *cobj);
struct TestMtx *testMtxCallback(u8 arg0, HSD_GObj *gobj);
struct TestJoint *testJointCallback(u8 arg0, HSD_GObj *gobj);
struct TestModel *testModelCallback(u8 arg0, HSD_GObj *gobj);
s32 testNormal(void);
void testNormalInit(void);
s32 testGame(void);
void testGameInit(void);
s32 testTxgViewer(void);
s32 testMemoryCard(void);
s32 testMovie(void);
void faceEditDraw(u8 *arg0);
void faceEditUpdate(void *arg0);
s32 faceEditTask(void *menu, u32 arg1);
s32 testFaceEdit(void);
void testFaceEditInit(void);
s32 seqEditTask(s32 *arg0, u32 arg1);
s32 testSeqEdit(void);
void testSeqEditInit(void);

#endif
