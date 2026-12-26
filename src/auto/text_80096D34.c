/* 0x80096D34-0x800A3C58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002E124.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_80096D34.h"
#include "auto/text_800B083C.h"
#include "auto/text_800B3848.h"
#include "auto/text_800BBB4C.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/hvqm_player.h"
#include "game/mc_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/video.h"
#include "sysdolphin/baselib/wobj.h"
#include "dolphin/card.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "stdio.h"
#include "string.h"


typedef struct {
    s32 state, flags, timer, fadeSpeed, alpha, flashTime;
    u8 pad18[0x10];
    u8 pos[0xC];
    f32 radius;
    u8 angle[8];
    f32 shrinkSpeed;
} S9D098;
static inline s16 Camera_GetFlagID(u32 flags) {
    return (flags & 0xFFFF00) >> 8;
}
typedef struct { s16 mode; s16 pad2; s16 no; u16 flags; f32 pitch; f32 yaw; f32 dist; u8 pad14[0xC]; HSD_CObj *cobj; } Fn96F38A;
typedef struct { s16 a; u8 b; u8 c; s16 d; s16 e; } P97E40;
typedef struct Node98 { u32 pad0; struct Node98 *next; } Node98;
typedef struct Out98 { u16 a, b, c, d; f32 f; u32 u0, u1; u32 count; Node98 **arr; } Out98;

static inline Node98 *Node98_GetNext(Node98 *node) {
    return node ? node->next : 0;
}

/* debug report, compiled out in this build: only the arguments are evaluated */
#define MODEL_REPORT (void)

typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

/* Descriptors for the debug cube (0x80189460) and the ground grid (0x8018968C). */
typedef struct { s8 x, y, z; } S8Vtx;
typedef struct { f32 x, y, z; } GridVtx;

static S8Vtx sCubePos[14] __attribute__((aligned(32))) = {
    { -100, 100, 100 }, { 100, 100, 100 }, { -100, -100, 100 }, { 100, -100, 100 }, { 100, -100, -100 },
    { 100, 100, 100 }, { 100, 100, -100 }, { -100, 100, 100 }, { -100, 100, -100 }, { -100, -100, 100 },
    { -100, -100, -100 }, { 100, -100, -100 }, { -100, 100, -100 }, { 100, 100, -100 }
};
static S8Vtx sCubeNrm[14] __attribute__((aligned(32))) = {
    { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 },
    { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 }, { 1, 0, 0 }, { -1, 0, 0 }
};
static u32 sCubeClr[14] __attribute__((aligned(32))) = {
    0xFF000080, 0xFF000080, 0xFF000080, 0xFF000080, 0x80000080, 0xFF000080, 0x80000080,
    0xFF000080, 0x80000080, 0xFF000080, 0x80000080, 0x80000080, 0x80000080, 0x80000080
};
static S8Vtx sSmallCubePos[14] __attribute__((aligned(32))) = {
    { -50, 50, 50 }, { 50, 50, 50 }, { -50, -50, 50 }, { 50, -50, 50 }, { 50, -50, -50 },
    { 50, 50, 50 }, { 50, 50, -50 }, { -50, 50, 50 }, { -50, 50, -50 }, { -50, -50, 50 },
    { -50, -50, -50 }, { 50, -50, -50 }, { -50, 50, -50 }, { 50, 50, -50 }
};
static u32 sSmallCubeClr[14] __attribute__((aligned(32))) = {
    0x00FF0080, 0x00FF0080, 0x00FF0080, 0x00FF0080, 0x00800080, 0x00FF0080, 0x00800080,
    0x00FF0080, 0x00800080, 0x00FF0080, 0x00800080, 0x00800080, 0x00800080, 0x00800080
};
static HSD_VtxDescList sCubeVtxDesc[4] = {
    { 9, 2, 1, 1, 0, 3, sCubePos },
    { 10, 2, 0, 1, 0, 3, sCubeNrm },
    { 11, 2, 1, 5, 0, 4, sCubeClr },
    { 0xFF, 2, 0, 4, 0, 0, NULL }
};
static HSD_Material sCubeMaterial = { { 0x80, 0x80, 0x80, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, 1.0f, 100.0f };
static HSD_PObjDesc sCubePObjDesc = { NULL, NULL, sCubeVtxDesc, 0x8000, 0, NULL, { NULL } };
static HSD_MObjDesc sCubeMObjDesc = { NULL, 2, NULL, &sCubeMaterial, NULL, NULL };
static HSD_DObjDesc sCubeDObjDesc = { NULL, NULL, &sCubeMObjDesc, &sCubePObjDesc };
static HSD_Joint sCubeJObjDesc = {
    NULL, 0x40000, NULL, NULL, &sCubeDObjDesc, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, NULL, NULL
};
static HSD_VtxDescList sGridVtxDesc[4] = {
    { 9, 3, 1, 4, 0, 12, NULL },
    { 10, 3, 0, 1, 0, 3, NULL },
    { 11, 3, 1, 5, 0, 4, NULL },
    { 0xFF, 2, 0, 4, 0, 0, NULL }
};
static HSD_Material sGridMaterial = { { 0x80, 0x80, 0x80, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, 0.5f, 50.0f };
static HSD_PObjDesc sGridPObjDesc = { NULL, NULL, sGridVtxDesc, 0, 0, NULL, { NULL } };
static HSD_MObjDesc sGridMObjDesc = { NULL, 0xC, NULL, &sGridMaterial, NULL, NULL };
static HSD_DObjDesc sGridDObjDesc = { NULL, NULL, &sGridMObjDesc, &sGridPObjDesc };
static HSD_Joint sGridJObjDesc = {
    NULL, 0x50080, NULL, NULL, &sGridDObjDesc, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, NULL, NULL
};

/* Two test models, the second with an animation; nothing uses them. Their geometry is game
   content, so the build takes it from the DOL (extract in config.yml). */
extern HSD_DObjDesc testModel1DObj1;
extern HSD_DObjDesc testModel1DObj2;
extern HSD_DObjDesc testModel1DObj3;
extern HSD_DObjDesc testModel1DObj4;
extern HSD_DObjDesc testModel1DObj5;
extern HSD_DObjDesc testModel1DObj6;
extern HSD_DObjDesc testModel2DObj1;
extern HSD_DObjDesc testModel2DObj5;
extern HSD_DObjDesc testModel2DObj6;
extern HSD_DObjDesc testModel2DObj7;
extern HSD_Joint testModel2JObj1;
extern HSD_Joint testModel2JObj2;
extern HSD_Joint testModel2JObj3;
extern HSD_Joint testModel2JObj4;
extern HSD_AnimJoint testModel2AnimJoint1;
extern HSD_AnimJoint testModel2AnimJoint2;
extern HSD_AnimJoint testModel2AnimJoint3;
extern HSD_AnimJoint testModel2AnimJoint4;

u8 testModel1Pos[0x1DA0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Pos.inc"
};
u8 testModel1Nrm[0xB4C] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Nrm.inc"
};
HSD_Material testModel1Mat0 = { { 0x14, 0x12, 0x14, 0xFF }, { 0x3B, 0x38, 0x38, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj0 = { NULL, 0xC, NULL, &testModel1Mat0, NULL, NULL };
HSD_Material testModel1Mat1 = { { 0x14, 0x12, 0x14, 0xFF }, { 0x3B, 0x38, 0x38, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj1 = { NULL, 0xC, NULL, &testModel1Mat1, NULL, NULL };
HSD_Material testModel1Mat2 = { { 0x14, 0x12, 0x14, 0xFF }, { 0x3B, 0x38, 0x38, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj2 = { NULL, 0xC, NULL, &testModel1Mat2, NULL, NULL };
HSD_Material testModel1Mat3 = { { 0x14, 0x12, 0x14, 0xFF }, { 0x3B, 0x38, 0x38, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj3 = { NULL, 0xC, NULL, &testModel1Mat3, NULL, NULL };
HSD_Material testModel1Mat4 = { { 0x14, 0x12, 0x14, 0xFF }, { 0x3B, 0x38, 0x38, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj4 = { NULL, 0xC, NULL, &testModel1Mat4, NULL, NULL };
HSD_Material testModel1Mat5 = { { 0x80, 0x08, 0x07, 0xFF }, { 0xB3, 0x0D, 0x0D, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj5 = { NULL, 0xC, NULL, &testModel1Mat5, NULL, NULL };
HSD_Material testModel1Mat6 = { { 0x80, 0x80, 0x5C, 0xFF }, { 0xB3, 0xB3, 0x96, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel1MObj6 = { NULL, 0xC, NULL, &testModel1Mat6, NULL, NULL };
HSD_VtxDescList testModel1Vtx[3] = {
    { 9, 3, 1, 3, 12, 6, testModel1Pos },
    { 10, 3, 0, 3, 14, 6, testModel1Nrm },
    { 0xFF, 2, 0, 4, 0, 0, NULL },
};
u8 testModel1Disp0[0x1160] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp0.inc"
};
HSD_PObjDesc testModel1PObj0 = { NULL, NULL, testModel1Vtx, 0x8000, 139, testModel1Disp0, { NULL } };
HSD_DObjDesc testModel1DObj0 = { NULL, &testModel1DObj1, &testModel1MObj6, &testModel1PObj0 };
u8 testModel1Disp1[0x240] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp1.inc"
};
HSD_PObjDesc testModel1PObj1 = { NULL, NULL, testModel1Vtx, 0x8000, 18, testModel1Disp1, { NULL } };
HSD_DObjDesc testModel1DObj1 = { NULL, &testModel1DObj2, &testModel1MObj5, &testModel1PObj1 };
u8 testModel1Disp2[0x3E0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp2.inc"
};
HSD_PObjDesc testModel1PObj2 = { NULL, NULL, testModel1Vtx, 0x8000, 31, testModel1Disp2, { NULL } };
HSD_DObjDesc testModel1DObj2 = { NULL, &testModel1DObj3, &testModel1MObj4, &testModel1PObj2 };
u8 testModel1Disp3[0x780] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp3.inc"
};
HSD_PObjDesc testModel1PObj3 = { NULL, NULL, testModel1Vtx, 0x8000, 60, testModel1Disp3, { NULL } };
HSD_DObjDesc testModel1DObj3 = { NULL, &testModel1DObj4, &testModel1MObj3, &testModel1PObj3 };
u8 testModel1Disp4[0xB40] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp4.inc"
};
HSD_PObjDesc testModel1PObj4 = { NULL, NULL, testModel1Vtx, 0x8000, 90, testModel1Disp4, { NULL } };
HSD_DObjDesc testModel1DObj4 = { NULL, &testModel1DObj5, &testModel1MObj2, &testModel1PObj4 };
u8 testModel1Disp5[0x920] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp5.inc"
};
HSD_PObjDesc testModel1PObj5 = { NULL, NULL, testModel1Vtx, 0x8000, 73, testModel1Disp5, { NULL } };
HSD_DObjDesc testModel1DObj5 = { NULL, &testModel1DObj6, &testModel1MObj1, &testModel1PObj5 };
u8 testModel1Disp6[0x5A0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel1Disp6.inc"
};
HSD_PObjDesc testModel1PObj6 = { NULL, NULL, testModel1Vtx, 0x8000, 45, testModel1Disp6, { NULL } };
HSD_DObjDesc testModel1DObj6 = { NULL, NULL, &testModel1MObj0, &testModel1PObj6 };
HSD_Joint testModel1JObj = {
    NULL, 0x10050080, NULL, NULL, &testModel1DObj0, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, -0.0f, 0.0f }, NULL, NULL
};
u8 testModel2Pos[0x1B20] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Pos.inc"
};
u8 testModel2Nrm[0x1548] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Nrm.inc"
};
HSD_Material testModel2Mat0 = { { 0x6D, 0xA4, 0xAA, 0xFF }, { 0x2E, 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 0.448485f, 50.0f };
HSD_MObjDesc testModel2MObj0 = { NULL, 0x6000000C, NULL, &testModel2Mat0, NULL, NULL };
HSD_Material testModel2Mat1 = { { 0x58, 0x5C, 0x00, 0xFF }, { 0xA9, 0xB9, 0x22, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 107.27273f };
HSD_MObjDesc testModel2MObj1 = { NULL, 0xC, NULL, &testModel2Mat1, NULL, NULL };
HSD_Material testModel2Mat2 = { { 0x80, 0x80, 0x5C, 0xFF }, { 0xB3, 0xB3, 0x8A, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 85.454544f };
HSD_MObjDesc testModel2MObj2 = { NULL, 0xC, NULL, &testModel2Mat2, NULL, NULL };
HSD_Material testModel2Mat3 = { { 0x80, 0x80, 0x80, 0xFF }, { 0xB3, 0xB3, 0xB3, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel2MObj3 = { NULL, 0xC, NULL, &testModel2Mat3, NULL, NULL };
HSD_Material testModel2Mat4 = { { 0x80, 0x80, 0x80, 0xFF }, { 0xB3, 0xB3, 0xB3, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1.0f, 50.0f };
HSD_MObjDesc testModel2MObj4 = { NULL, 0xC, NULL, &testModel2Mat4, NULL, NULL };
HSD_VtxDescList testModel2Vtx[3] = {
    { 9, 3, 1, 3, 12, 6, testModel2Pos },
    { 10, 3, 0, 3, 14, 6, testModel2Nrm },
    { 0xFF, 2, 0, 4, 0, 0, NULL },
};
u8 testModel2Disp0[0x1700] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp0.inc"
};
HSD_PObjDesc testModel2PObj0 = { NULL, NULL, testModel2Vtx, 0x8000, 184, testModel2Disp0, { NULL } };
HSD_DObjDesc testModel2DObj0 = { NULL, &testModel2DObj1, &testModel2MObj1, &testModel2PObj0 };
u8 testModel2Disp1[0x940] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp1.inc"
};
HSD_PObjDesc testModel2PObj1 = { NULL, NULL, testModel2Vtx, 0x8000, 74, testModel2Disp1, { NULL } };
HSD_DObjDesc testModel2DObj1 = { NULL, NULL, &testModel2MObj0, &testModel2PObj1 };
u8 testModel2Disp2[0x1C0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp2.inc"
};
HSD_PObjDesc testModel2PObj2 = { NULL, NULL, testModel2Vtx, 0x8000, 14, testModel2Disp2, { NULL } };
HSD_DObjDesc testModel2DObj2 = { NULL, NULL, &testModel2MObj3, &testModel2PObj2 };
u8 testModel2Disp3[0x1C0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp3.inc"
};
HSD_PObjDesc testModel2PObj3 = { NULL, NULL, testModel2Vtx, 0x8000, 14, testModel2Disp3, { NULL } };
HSD_DObjDesc testModel2DObj3 = { NULL, NULL, &testModel2MObj4, &testModel2PObj3 };
u8 testModel2Disp4[0xC0] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp4.inc"
};
HSD_PObjDesc testModel2PObj4 = { NULL, NULL, testModel2Vtx, 0x8000, 6, testModel2Disp4, { NULL } };
HSD_DObjDesc testModel2DObj4 = { NULL, &testModel2DObj5, &testModel2MObj2, &testModel2PObj4 };
u8 testModel2Disp5[0x100] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp5.inc"
};
HSD_PObjDesc testModel2PObj5 = { NULL, NULL, testModel2Vtx, 0x8000, 8, testModel2Disp5, { NULL } };
HSD_DObjDesc testModel2DObj5 = { NULL, &testModel2DObj6, &testModel2MObj2, &testModel2PObj5 };
u8 testModel2Disp6[0x80] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp6.inc"
};
HSD_PObjDesc testModel2PObj6 = { NULL, NULL, testModel2Vtx, 0x8000, 4, testModel2Disp6, { NULL } };
HSD_DObjDesc testModel2DObj6 = { NULL, &testModel2DObj7, &testModel2MObj2, &testModel2PObj6 };
u8 testModel2Disp7[0x80] ATTRIBUTE_ALIGN(32) = {
#include "assets/testModel2Disp7.inc"
};
HSD_PObjDesc testModel2PObj7 = { NULL, NULL, testModel2Vtx, 0x8000, 4, testModel2Disp7, { NULL } };
HSD_DObjDesc testModel2DObj7 = { NULL, NULL, &testModel2MObj2, &testModel2PObj7 };
HSD_Joint testModel2JObj0 = {
    NULL, 0x30000000, &testModel2JObj1, NULL, NULL, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, NULL, NULL
};
HSD_Joint testModel2JObj1 = {
    NULL, 0x100D0080, &testModel2JObj2, &testModel2JObj4, &testModel2DObj0, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, NULL, NULL
};
HSD_Joint testModel2JObj2 = {
    NULL, 0x50080, NULL, &testModel2JObj3, &testModel2DObj2, { 0.0f, 0.0f, -6.283185f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.418171f }, NULL, NULL
};
HSD_Joint testModel2JObj3 = {
    NULL, 0x50080, NULL, NULL, &testModel2DObj3, { 0.0f, 0.0f, -75.398224f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.749557f }, NULL, NULL
};
HSD_Joint testModel2JObj4 = {
    NULL, 0x50080, NULL, NULL, &testModel2DObj4, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 5.167203f, 0.0f }, NULL, NULL
};
u8 testModel2Track0[9] = { 0x02, 0x00, 0x00, 0xD0, 0x05, 0x03, 0x79, 0x9B, 0x00 };
HSD_FObjDesc testModel2FObj0 = { NULL, 9, 0.0f, 3, 0x2C, 0x88, testModel2Track0 };
HSD_AObjDesc testModel2AObj0 = { 0x20000000, 720.0f, &testModel2FObj0, NULL };
u8 testModel2Track1[23] = { 0x24, 0x00, 0x00, 0x50, 0x77, 0xD6, 0xBD, 0xCF, 0x05, 0xB5, 0xB4, 0x50, 0x77, 0xD6, 0xBD, 0x01, 0x9B, 0xB4, 0x50, 0x77, 0xD6, 0xBD, 0x00 };
HSD_FObjDesc testModel2FObj1 = { NULL, 23, 0.0f, 3, 0x28, 0x00, testModel2Track1 };
HSD_AObjDesc testModel2AObj1 = { 0x20000000, 720.0f, &testModel2FObj1, NULL };
HSD_AnimJoint testModel2AnimJoint0 = { &testModel2AnimJoint1, NULL, NULL, NULL, 0 };
HSD_AnimJoint testModel2AnimJoint1 = { &testModel2AnimJoint2, &testModel2AnimJoint4, NULL, NULL, 0 };
HSD_AnimJoint testModel2AnimJoint2 = { NULL, &testModel2AnimJoint3, &testModel2AObj0, NULL, 0 };
HSD_AnimJoint testModel2AnimJoint3 = { NULL, NULL, &testModel2AObj1, NULL, 0 };
HSD_AnimJoint testModel2AnimJoint4 = { NULL, NULL, NULL, NULL, 0 };

/* CARDStat (dolphin/card/CARDStat.h); card.h conflicts with the prototypes in this file */
typedef struct CardStat98 {
    /* 0x00 */ char fileName[0x20];
    /* 0x20 */ u32 length;
    /* 0x24 */ u32 time;
    /* 0x28 */ u8 gameName[4];
    /* 0x2C */ u8 company[2];
    /* 0x2E */ u8 bannerFormat;
    /* 0x30 */ u32 iconAddr;
    /* 0x34 */ u16 iconFormat;
    /* 0x36 */ u16 iconSpeed;
    /* 0x38 */ u32 commentAddr;
    /* 0x3C */ u32 offsetBanner;
    /* 0x40 */ u32 offsetBannerTlut;
    /* 0x44 */ u32 offsetIcon[8];
    /* 0x64 */ u32 offsetIconTlut;
    /* 0x68 */ u32 offsetData;
} CardStat98;

static s32 testFrameCount;
static s16 testCamCount;
static s16 testViewXBack;
static s16 testViewYBack;
static HSD_CObj *testCamMain; /* the camera the others copy their point of interest from */
static s32 testGridVtxUncached;
static s32 testCubeDList;
static u32 testCubeDListSize;
static s32 testGridDList;
static u32 testGridDListSize;
static GridVtx *testGridVtx;
static u8 *testGridNormals;
static s32 *testGridColors;
static u32 testPrimFrame;
static f32 testPrimScroll;
static u8 testPrimImage;
static u32 testTextFrame;
static f32 testTextUnused; /* only set to 0 */
static s32 testBoneFrame;
static u32 testBoneFlags;
static s32 testScreenFx;
static CardStat98 *testCardStats;
static void *testCardBuffer;
static u32 testRunMode;
static f32 testSavedRotY;
static s32 seqEditIndex;

static char sNewFileName[0x24];
static HSD_ObjAllocData testCamAllocData;
static HSD_ObjAllocData testMtxAllocData;
static HSD_ObjAllocData testJointAllocData;
static HSD_ObjAllocData testModelAllocData;
static u8 seqEditBuffer[0x1004];

static s16 testCamSel = 1;
static s16 testViewX = 0xA0;
static s16 testViewY = 0x78;
static f32 testCamWindowX = 160.0f;
static f32 testCamWindowY = 120.0f;
static f32 testPrimX = 320.0f;
static f32 testPrimY = 240.0f;
static u16 testPrimSize = 0x80;



static inline void GXPosition3f32_(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
    GXWGFifoF.f32 = z;
}

static inline void GXColor1u32_(u32 c) {
    GXWGFifoF.u32 = c;
}

typedef struct CardFileEntry { char name[0x20]; u32 size; u8 unk24[0x48]; } CardFileEntry;
/* Memory card debug menu: testCardTask runs it, testCardMenuDraw draws it. */
typedef struct CardMenu {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 pad4[8];
    /* 0x0C */ u32 result;
    /* 0x10 */ s32 mode;
    /* 0x14 */ u32 flags;
    /* 0x18 */ s32 sel;
    /* 0x1C */ u8 pad1C[8];
    /* 0x24 */ s32 chan;
    /* 0x28 */ s32 step;
    /* 0x2C */ s32 confirm;
    /* 0x30 */ u8 pad30[4];
    /* 0x34 */ s32 op;
    /* 0x38 */ u8 pad38[0xC];
    /* 0x44 */ s32 scrollY;
    /* 0x48 */ u8 pad48[0xC];
    /* 0x54 */ s32 timer;
    /* 0x58 */ u8 pad58[8];
    /* 0x60 */ s32 shortage;
    /* 0x64 */ s32 freeBytes;
    /* 0x68 */ s32 freeFiles;
    /* 0x6C */ s32 count; /* files found, or the banner/icon format of a new file */
    /* 0x70 */ s32 blocks;
    /* 0x74 */ u8 pad74[0x10];
    /* 0x84 */ char *newName;
    /* 0x88 */ CardStat98 *files;
} CardMenu;
typedef struct CalendarTime98 { s32 sec, min, hour, mday, mon, year, wday, yday, msec, usec; } CalendarTime98; /* OSCalendarTime */
/* Byte view for the code below that still uses raw offsets. */
typedef struct F9AA78 { u8 pad0[8]; s16 x; s16 y; u8 padC[4]; s32 cursor; u8 pad14[0x4C]; s32 flags; s32 player; s32 joint; s32 kind; u8 pad70[4]; f32 vec[4]; void *mtx; } F9AA78;
void testCamSelect(HSD_GObj *unused0) {
    if ((padAll.held & 0x10) && (padAll.pressed & 0x800)) {
        testCamSel += 1;
        if (testCamSel > testCamAddCount(0)) {
            testCamSel = 1;
        }
    }
}

/* not in the game, but its constant 50 is; GUESS: name and code */
void testCamReset(HSD_GObj *gobj) {
    Fn96F38A *cam = gobj->user_data;
    cam->pitch = cam->yaw = 0.0f;
    cam->dist = 50.0f;
}

void testCamApply(HSD_GObj *gobj) {
    void *temp_r31;
    HSD_CObj *temp_r30;
    HSD_WObj *temp_r29;
    s32 var_r31;
    f32 v[3];
    M2C_UNK sp34[12];
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 pad[7];

    temp_r31 = gobj->user_data;
    temp_r30 = gobj->hsd_obj;
    temp_r29 = HSD_CObjGetInterestWObj(M2C_FIELD(temp_r31, HSD_CObj **, 0x20));
    v[1] = 0.0f;
    v[0] = 0.0f;
    v[2] = M2C_FIELD(temp_r31, f32 *, 0x10);
    PSMTXRotRad((f32 (*)[4]) sp34, 0x78, M2C_FIELD(temp_r31, f32 *, 8));
    PSMTXMultVecSR((f32 (*)[4]) sp34, (Vec *) v, (Vec *) v);
    PSMTXRotRad((f32 (*)[4]) sp34, 0x79, M2C_FIELD(temp_r31, f32 *, 0xC));
    PSMTXMultVecSR((f32 (*)[4]) sp34, (Vec *) v, (Vec *) v);
    var_r31 = 0;
    sp30 = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp30 &= 0x7FFFFFFF;
    if (sp30 > 16777215.0f) {
        var_r31 |= 1;
    }
    sp2C = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp2C &= 0x7FFFFFFF;
    if (sp2C > 16777215.0f) {
        var_r31 |= 2;
    }
    sp28 = HSD_WObjGetPositionX(temp_r29);
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 > 16777215.0f) {
        var_r31 |= 4;
    }
    if (var_r31 != 0) {
        HSD_WObjSetPositionX(temp_r29, 0.0f);
        HSD_WObjSetPositionY(temp_r29, 0.0f);
        HSD_WObjSetPositionZ(temp_r29, 0.0f);
    } else {
        v[0] += HSD_WObjGetPositionX(temp_r29);
        v[1] += HSD_WObjGetPositionY(temp_r29);
        v[2] += HSD_WObjGetPositionZ(temp_r29);
    }
    HSD_CObjSetEyePosition(temp_r30, (Vec *) v);
}

/* Removes the +-0.1 dead zone of an analog axis and rescales the rest to -1..1. */
static inline f32 Pad_ApplyDeadZone(f32 v) {
    if (v > -0.1f && v < 0.1f) {
        return 0.0f;
    }
    return (v - 0.1f * ((v > 0.0f) ? 1 : -1)) / 0.9f;
}

void testCamInput(HSD_GObj *gobj, s32 arg1) {
    typedef struct { f32 x, y; } Stick;
    Fn96F38A *a = gobj->user_data;
    HSD_CObj *b = gobj->hsd_obj;
    Stick stick;
    Stick trigger;
    f32 v[3];
    f32 tmp[12];

    if (a->no == testCamSel) {
        a->flags &= ~1;
    } else {
        a->flags |= 1;
    }
    if (a->flags & 2) {
        HSD_WObjSetPositionX(b->interest, HSD_WObjGetPositionX(HSD_CObjGetInterestWObj(a->cobj)));
        HSD_WObjSetPositionY(b->interest, HSD_WObjGetPositionY(HSD_CObjGetInterestWObj(a->cobj)));
        HSD_WObjSetPositionZ(b->interest, HSD_WObjGetPositionZ(HSD_CObjGetInterestWObj(a->cobj)));
    }
    if (padAll.held & 0x10) {
        a->mode = 1;
    } else {
        a->mode = 0;
    }
    stick.x = HSD_PadCopyStatus[0].nml_subStickX;
    stick.y = HSD_PadCopyStatus[0].nml_subStickY;
    trigger.x = HSD_PadCopyStatus[0].nml_analogL;
    trigger.y = HSD_PadCopyStatus[0].nml_analogR;
    stick.x = Pad_ApplyDeadZone(stick.x);
    stick.y = Pad_ApplyDeadZone(stick.y);
    switch (a->mode) {
    default:
        a->mode = 0;
    case 0:
        switch (arg1) {
        case 1: stick.y *= -1.0f; break;
        case 2: stick.x *= -1.0f; break;
        }
        a->yaw += 0.05235987755982988 * stick.x;
        a->pitch -= 0.05235987755982988 * stick.y;
        if (a->pitch < -1.5533431f) a->pitch = -1.5533431f;
        if (a->pitch > 1.5533431f) a->pitch = 1.5533431f;
        a->dist -= 0.025f * (a->dist * (trigger.y - trigger.x));
        if (a->dist < 10.0f) a->dist = 10.0f;
        if (a->dist > 10000.0f) a->dist = 10000.0f;
        break;
    case 1:
        v[0] = stick.x;
        v[1] = stick.y;
        v[2] = trigger.x - trigger.y;
        PSMTXRotRad((f32 (*)[4]) tmp, 0x78, a->pitch);
        PSMTXMultVecSR((f32 (*)[4]) tmp, (Vec *) v, (Vec *) v);
        PSMTXRotRad((f32 (*)[4]) tmp, 0x79, a->yaw);
        PSMTXMultVecSR((f32 (*)[4]) tmp, (Vec *) v, (Vec *) v);
        wobjAddPositionX(b->interest, v[0]);
        wobjAddPositionY(b->interest, v[1]);
        wobjAddPositionZ(b->interest, v[2]);
        break;
    }
}

void testCamProcLeft(HSD_GObj *gobj) {
    testCamInput(gobj, 0);
    testCamApply(gobj);
}

void testCamProcRight(HSD_GObj *gobj) {
    testCamInput(gobj, 1);
    testCamApply(gobj);
}

void testCamProcOther(HSD_GObj *gobj) {
    testCamInput(gobj, 2);
    testCamApply(gobj);
}

void testCamProcBounce(HSD_GObj *gobj) {
    HSD_CObj *h = gobj->hsd_obj;
    s16 viewport[4] = { 0, 320, 0, 240 };
    u16 scissor[4] = { 0, 320, 0, 240 };
    s16 x, y;

    if (testViewXBack != 0) {
        testViewX -= 0x18;
        if (testViewX <= 0) {
            testViewX = 0;
            testViewXBack = 0;
        }
    } else {
        testViewX += 0x18;
        if (testViewX >= 0x1400) {
            testViewX -= testViewX - 0x1400;
            testViewXBack = 1;
        }
    }
    if (testViewYBack != 0) {
        testViewY -= 0x18;
        if (testViewY <= 0) {
            testViewY = 0;
            testViewYBack = 0;
        }
    } else {
        testViewY += 0x18;
        if (testViewY >= 0xF00) {
            testViewY -= testViewY - 0xF00;
            testViewYBack = 1;
        }
    }
    x = testViewX;
    y = testViewY;
    viewport[0] += x >> 4;
    viewport[1] += x >> 4;
    viewport[2] += y >> 4;
    viewport[3] += y >> 4;
    scissor[0] += x >> 4;
    scissor[1] += x >> 4;
    scissor[2] += y >> 4;
    scissor[3] += y >> 4;
    HSD_CObjSetViewport(h, (HSD_RectS16 *) viewport);
    HSD_CObjSetScissor(h, (HSD_RectU16 *) scissor);
    testCamInput(gobj, 0);
    testCamApply(gobj);
}

#pragma push
/* Moves the screen offset with a pad's analog stick, limited to one 320x240 screen. */
static inline void Pad_MoveScreenOffset(s32 port) {
    HSD_PadStatus *pad = &HSD_PadCopyStatus[port];
    f32 x = pad->nml_stickX;
    f32 y = pad->nml_stickY;
    s32 sign;

    if (x > -0.1f && x < 0.1f) {
        x = 0.0f;
    } else {
        sign = (x > 0.0f) ? 1 : -1;
        x = (x - 0.1f * sign) / 0.9f;
    }
    if (y > -0.1f && y < 0.1f) {
        y = 0.0f;
    } else {
        sign = (y > 0.0f) ? 1 : -1;
        y = (y - 0.1f * sign) / 0.9f;
    }
    testCamWindowX += 3.0f * x;
    if (testCamWindowX < 0.0f) {
        testCamWindowX = 0.0f;
    } else if (testCamWindowX > 320.0f) {
        testCamWindowX = 320.0f;
    }
    testCamWindowY -= 3.0f * y;
    if (testCamWindowY < 0.0f) {
        testCamWindowY = 0.0f;
    } else if (testCamWindowY > 240.0f) {
        testCamWindowY = 240.0f;
    }
}

void testCamProcWindow(HSD_GObj *gobj) {
    HSD_CObj *h = gobj->hsd_obj;
    s16 viewport[4] = { 0, 320, 0, 240 };
    u16 scissor[4] = { 0, 320, 0, 240 };

    Pad_MoveScreenOffset(0);
    viewport[0] += (s32)testCamWindowX;
    viewport[1] += (s32)testCamWindowX;
    viewport[2] += (s32)testCamWindowY;
    viewport[3] += (s32)testCamWindowY;
    scissor[0] += (s32)testCamWindowX;
    scissor[1] += (s32)testCamWindowX;
    scissor[2] += (s32)testCamWindowY;
    scissor[3] += (s32)testCamWindowY;
    HSD_CObjSetViewport(h, (HSD_RectS16 *) viewport);
    HSD_CObjSetScissor(h, (HSD_RectU16 *) scissor);
    testCamInput(gobj, 0);
    testCamApply(gobj);
}
#pragma pop

void testCamProcPause(HSD_GObj *gobj) {
    testCamInput(gobj, 0);
    if (pauseState.active != 0) {
        testCamApply(gobj);
    }
}

u16 testCamAddCount(s16 arg0) {
    if (arg0 != 0) {
        testCamCount += arg0;
    }
    return (u16) testCamCount;
}

void *testCamCreate(u64 arg0, u32 arg2) {
    HSD_WObjDesc a = { NULL, { 0.0f, 0.0f, 1.0f }, NULL };
    HSD_WObjDesc b = { NULL, { 0.0f, 0.0f, 0.0f }, NULL };
    HSD_CObjPerspectiveDesc c = {
        NULL, 0, PROJ_PERSPECTIVE, { 0, 640, 0, 480 }, { 0, 640, 0, 480 }, NULL, NULL, 0.0f, NULL, 0.1f, 32768.0f, 40.0f, 1.27f
    };
    HSD_GObj *h;
    u8 *e;
    HSD_CObj *r30;
    h = GObj_Create(0, 0, 0x80);
    r30 = objListLoadCObj((HSD_CObjDesc *) &c, &a, &b);
    gobjSetObj(h, gobjKindCObj, r30);
    if (testCamMain != NULL) {
        e = testCamCallback(5, h, (s32) testCamMain);
    } else {
        e = testCamCallback(5, h, (s32) r30);
    }
    if (arg2 & 0x80000000) {
        *(s16 *)(e + 4) = Camera_GetFlagID(arg2);
    } else {
        testCamCount++;
        *(s16 *)(e + 4) = testCamCount;
    }
    GObj_SetupGXLinkMax(h, testCamGXProc, 10);
    h->gxlink_prios = arg0;
    if (arg2 & 0x40000000) {
        *(u16 *)(e + 6) |= 2;
    }
    switch ((u8)arg2) {
    case 1:
        HSD_GObj_SetupProc(h, testCamProcRight, 0);
        break;
    case 2:
        HSD_GObj_SetupProc(h, testCamProcOther, 0);
        break;
    case 0x10: {
        s16 scissor[4] = { 0, 320, 0, 240 };
        s16 viewport[4] = { 0, 320, 0, 240 };
        HSD_CObjSetScissor(r30, (HSD_RectU16 *) scissor);
        HSD_CObjSetViewport(r30, (HSD_RectS16 *) viewport);
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    case 0x11: {
        s16 viewport[4] = { 320, 640, 0, 240 };
        s16 scissor[4] = { 320, 640, 0, 240 };
        HSD_CObjSetScissor(r30, (HSD_RectU16 *) scissor);
        HSD_CObjSetViewport(r30, (HSD_RectS16 *) viewport);
        HSD_GObj_SetupProc(h, testCamProcRight, 0);
        break;
    }
    case 0x12: {
        s16 viewport[4] = { 0, 320, 240, 480 };
        s16 scissor[4] = { 0, 320, 240, 480 };
        HSD_CObjSetScissor(r30, (HSD_RectU16 *) scissor);
        HSD_CObjSetViewport(r30, (HSD_RectS16 *) viewport);
        HSD_GObj_SetupProc(h, testCamProcOther, 0);
        break;
    }
    case 0x13: {
        s16 viewport[4] = { 320, 640, 240, 480 };
        s16 scissor[4] = { 320, 640, 240, 480 };
        HSD_CObjSetScissor(r30, (HSD_RectU16 *) scissor);
        HSD_CObjSetViewport(r30, (HSD_RectS16 *) viewport);
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    case 0x80:
        testCamMain = r30;
    case 0x81:
        HSD_GObj_SetupProc(h, testCamProcPause, 0);
        break;
    case 0xF0:
        HSD_GObj_SetupProc(h, testCamProcBounce, 0);
        break;
    case 0xF1:
        HSD_GObj_SetupProc(h, testCamProcWindow, 0);
        break;
    case 0:
        testCamMain = r30;
    default:
        HSD_GObj_SetupProc(h, testCamProcLeft, 0);
        break;
    }
    testCamApply(h);
    return (void *)h;
}

void testLightFreeData(void *data) {
    heapFree((Blk **) mainHeap, (Blk *) data);
}

HSD_GObj *testLightCreate(u8 arg0, u32 arg1) {
    HSD_WObjDesc sp64 = { NULL, { 100.0f, 100.0f, 100.0f }, NULL };
    f32 sp60 = 100.0f;
    HSD_LObjDesc sp44 = { NULL, NULL, 0xD, 0, { 0x80, 0x80, 0x80, 0xFF }, NULL, NULL, { NULL } };
    HSD_LObjDesc sp28 = { NULL, NULL, 0, 0, { 0x60, 0x60, 0x60, 0xFF }, NULL, NULL, { NULL } };
    HSD_GObj *h;
    HSD_LObj *lobj;
    P97E40 *pk;

    h = GObj_Create(0x6000, 10, 0x80);
    lightDescSet(&sp28, &sp44, NULL, NULL);
    lightDescSet(&sp44, NULL, &sp64, (HSD_LightAttn *) &sp60);
    lobj = objListLoadLObj(&sp28);
    gobjSetObj(h, gobjKindLObj, lobj);
    pk = (P97E40 *)heapAlloc((Blk **) mainHeap, 8);
    pk->b = arg1 >> 16;
    pk->a = 0;
    pk->d = 0;
    pk->e = 0;
    GObj_InitUserData(h, 5, testLightFreeData, pk);
    GObj_SetupGXLink(h, testLightGXProc, arg0, arg1 & 0xFF);
    HSD_LObjAddAnimAll(lobj, 0);
    HSD_LObjReqAnimAll(lobj, 0.0f);
    switch ((arg1 >> 8) & 0xFF) {
    case 1: {
        GXColor color = { 0x80, 0x00, 0x00, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    case 2: {
        GXColor color = { 0x00, 0x80, 0x00, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    case 3: {
        GXColor color = { 0x00, 0x00, 0x80, 0xFF };
        HSD_LObj *next = (lobj == NULL) ? NULL : lobj->next;
        HSD_LObjSetColor(next, color);
        break;
    }
    }
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    return h;
}

s32 lightCountList(void *arg0) {
    u32 *p = *(u32 **)((char *)arg0 + 8);
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

/* A light's NULL-terminated anim list. */
static inline HSD_LightAnim **getLightAnims(LightSetDesc *desc) {
    HSD_LightAnim **anims = desc->anims;
    return anims;
}

s32 testLightLoad(u8 arg0, s32 arg1, u32 arg2) {
    LightSetDesc **p;
    HSD_GObj *w;
    HSD_LObj *lobj;
    s32 i;
    HSD_LightAnim **anims;
    s32 count;
    s32 no;
    LightSetDesc **list;
    s32 n;
    Asset *h;
    P97E40 *pk;
    h = assetLoad(arg1, 1);
    if (h == NULL) {
        return 0;
    }
    w = NULL; /* needs w as the counter: another variable gets another register */
    p = list = h->sceneData->lights;
    while (*p != NULL) {
        p++;
        w = (HSD_GObj *) ((s32) w + 1);
    }
    n = (s32) w;
    for (i = 0; i < n; i++) {
        LightSetDesc *desc;
        w = GObj_Create(0x6000, 10, 0x80);
        lobj = objListLoadLObj(list[i]->desc);
        gobjSetObj(w, gobjKindLObj, lobj);
        pk = (P97E40 *)heapAlloc((Blk **) mainHeap, 8);
        pk->b = arg2 >> 16;
        pk->a = 0;
        pk->d = 0;
        pk->e = 0;
        GObj_InitUserData(w, 5, testLightFreeData, pk);
        GObj_SetupGXLink(w, testLightGXProc, arg0, 0x80);
        desc = list[i];
        no = 1;
        if (desc->anims != NULL) {
            anims = desc->anims;
            count = 0;
            while (*anims != NULL) {
                anims++;
                count++;
            }
            if (no - 1 < count) {
                HSD_LObjAddAnimAll(lobj, getLightAnims(desc)[no - 1]);
            }
            HSD_LObjReqAnimAll(lobj, 0.0f);
            HSD_GObj_SetupProc(w, gobjAnimAll, 0);
        } else {
            HSD_LObjAddAnimAll(lobj, 0);
            HSD_LObjReqAnimAll(lobj, 0.0f);
            HSD_GObj_SetupProc(w, fn_800B1104, 0);
        }
    }
    return n;
}

/* Sends the cube's vertex indices from i on: position, normal and colour share one index. */
static inline void cubeSendIndices(s32 i) {
    for (; i < 14; i++) {
        GXWGFifoF.u8 = i;
        GXWGFifoF.u8 = i;
        GXWGFifoF.u8 = i;
    }
}

void testCubeCallback(s32 arg0) {

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        testCubeDList = (s32) OSAllocFromHeap(__OSCurrHeap, 0xA0);
        DCInvalidateRange((void *)testCubeDList, 0xA0);
        GXBeginDisplayList((void *) testCubeDList, 0x80);
        GXBegin(0x98, 0, 14);
        cubeSendIndices(0);
        testCubeDListSize = GXEndDisplayList();
        DCFlushRange((void *)testCubeDList, 0xA0);
        sCubePObjDesc.n_display = testCubeDListSize >> 5;
        sCubePObjDesc.display = (void *)testCubeDList;
        break;
    case 6: case 7: case 8:
        GXCallDisplayList((void *) testCubeDList, testCubeDListSize);
        break;
    case 14: case 15:
        OSFreeToHeap(__OSCurrHeap, (void *) testCubeDList);
        break;
    }
}

void testGridSendLines(void) {
    s32 i, j;
    for (i = 0; i < 0x65; i++) {
        GXBegin(0xB0, 0, 0x65);
        for (j = 0; j < 0x65; j++) {
            GXWGFifoF.u16 = i * 0x65 + j;
            GXWGFifoF.u16 = i * 0x65 + j;
            GXWGFifoF.u16 = i * 0x65 + j;
        }
    }
    for (i = 0; i < 0x65; i++) {
        GXBegin(0xB0, 0, 0x65);
        for (j = 0; j < 0x65; j++) {
            GXWGFifoF.u16 = i + j * 0x65;
            GXWGFifoF.u16 = i + j * 0x65;
            GXWGFifoF.u16 = i + j * 0x65;
        }
    }
}

/* Uncached view of a cached address. */
static inline s32 gridGetUncached(GridVtx *vtx) {
    return (s32)vtx + 0x40000000;
}

void testGridCallback(s32 arg0, s32 arg1) {
    s32 j, i, k, n;

    switch (arg0) {
    case 0: case 1: case 2: case 4: case 5:
        testGridVtx = (GridVtx *)OSAllocFromHeap(__OSCurrHeap, 0x1DE2C);
        testGridNormals = (u8 *)OSAllocFromHeap(__OSCurrHeap, 0x778B);
        testGridColors = (s32 *)OSAllocFromHeap(__OSCurrHeap, 0x9F64);
        DCInvalidateRange(testGridVtx, 0x1DE2C);
        DCInvalidateRange(testGridNormals, 0x778B);
        DCInvalidateRange(testGridColors, 0x9F64);
        testGridVtxUncached = gridGetUncached(testGridVtx);
        n = 0;
        k = 0;
        for (i = 0; i < 0x65; i++) {
            for (j = 0; j < 0x65; j++) {
                testGridVtx[k].x = 100.0f * j + -5000.0f;
                testGridVtx[k].y = 0.0f;
                testGridVtx[k].z = -(100.0f * i - 5000.0f);
                testGridNormals[n] = 0;
                testGridNormals[n + 1] = 1;
                testGridNormals[n + 2] = 0;
                testGridColors[k] = arg1;
                n += 3;
                k++;
            }
        }
        sGridVtxDesc[0].vertex = testGridVtx;
        sGridVtxDesc[1].vertex = testGridNormals;
        sGridVtxDesc[2].vertex = testGridColors;
        DCFlushRange(testGridVtx, 0x1DE2C);
        DCFlushRange(testGridNormals, 0x778B);
        DCFlushRange(testGridColors, 0x9F64);
        testGridDList = (s32) OSAllocFromHeap(__OSCurrHeap, 0x4EEA0);
        DCInvalidateRange((void *)testGridDList, 0x4EEA0);
        GXBeginDisplayList((void *) testGridDList, 0x4EE80);
        testGridSendLines();
        testGridDListSize = GXEndDisplayList();
        DCFlushRange((void *)testGridDList, 0x4EEA0);
        sGridPObjDesc.n_display = testGridDListSize >> 5;
        sGridPObjDesc.display = (void *)testGridDList;
        break;
    case 6: case 7: case 8:
        GXCallDisplayList((void *) testGridDList, testGridDListSize);
        break;
    case 14: case 15:
        OSFreeToHeap(__OSCurrHeap, (void *) ((s32)testGridVtx));
        OSFreeToHeap(__OSCurrHeap, (void *) ((s32)testGridNormals));
        OSFreeToHeap(__OSCurrHeap, (void *) ((s32)testGridColors));
        OSFreeToHeap(__OSCurrHeap, (void *) testGridDList);
        break;
    }
}

/* Number of entries in the DObj list testModelCallback returns. */
static inline u32 list_getCount(u8 *list) {
    return *(u32 *)(list + 0x14);
}

/* Entry i of that list. */
static inline s32 *list_getDObj(u8 *list, u32 i) {
    return (*(s32 ***)(list + 0x18))[i];
}

/* Adds render flags to a material and recompiles its TEV setup. */
static inline void mobj_addFlags(u32 mobj, u32 flags) {
    HSD_MObjSetFlags(mobj, fn_8013DFC8(mobj) | flags);
    HSD_MObjCompileTev(mobj);
}

void testModelLoad(u8 arg0, s32 arg1, u32 arg2) {
    s32 sp20[2];
    s32 sp1C;
    u8 *list;
    u32 j;
    s32 *dobj;
    u32 mobj;
    s32 i;
    HSD_GObj *n29;
    s32 n28;
    u32 ***obj;
    u32 **arr;
    u8 *t;

    t = assetLoad(arg1, 1);
    if (t == 0) return;
    obj = *(u32 ****)(t + 0x28);
    arr = *obj;
    for (i = 0; i < ptrListCount((u32 **)obj); i++) {
        n28 = objListLoadJObj((HSD_Joint *) *arr[i]);
        n29 = GObj_Create(0x8000, 0x1E, 0x80);
        gobjSetObj(n29, gobjKindJObj, (void *) n28);
        if (arg2 == 0) {
            list = (u8 *)testModelCallback(5, n29);
            for (j = 0; j < list_getCount(list); j++) {
                dobj = list_getDObj(list, j);
                if (dobj != 0) {
                    mobj = dobj ? dobj[2] : 0;
                    if (mobj != 0) {
                        mobj_addFlags(mobj, 0x40000000);
                    }
                }
            }
        }
        GObj_SetupGXLink(n29, HSD_GObj_JObjCallback, arg0, 0x80);
        jobjCountPolygons(n28, sp20, &sp1C);
    }
}

void testModelInitData(u8 *arg0, Out98 *arg1) {
    Node98 *p;
    u32 n;
    u32 jobj;
    u32 i, cnt;
    arg1->b = 0;
    arg1->a = 0;
    arg1->d = 0;
    arg1->c = 0;
    arg1->f = 0.0f;
    arg1->u0 = 0;
    arg1->u1 = 0;
    if (arg0 != 0) {
        jobj = *(u32 *)(arg0 + 0x28);
    }
    if (jobj != 0) {
        jobjCountReset();
        jobjCountTree((HSD_JObj *) jobj, 0xFF);
        n = jobjCountGet(0);
        arg1->count = jobjCountGet(1);
        arg1->arr = OSAllocFromHeap(__OSCurrHeap, arg1->count * 4);
        DCInvalidateRange(arg1->arr, arg1->count * 4);
        for (cnt = i = 0; i < n; i++) {
            jobjCountReset();
            for (p = (Node98 *) (HSD_JObjGetDObj(jobjFindNth((Node800B *) jobj, i, 0))); p != 0; p = Node98_GetNext(p)) {
                if (cnt >= arg1->count) {
                    /* GUESS: a report that the list is full; without one, blt + b becomes a single bge */
                    MODEL_REPORT(i);
                    break;
                }
                arg1->arr[cnt] = p;
                cnt++;
            }
        }
    } else {
        arg1->count = 0;
        arg1->arr = 0;
    }
}

/* not in the game, but its strings and initial values are; GUESS: name and code */
void testTextPattern(HSD_GObj *gobj) {
    u32 buf[64] = { 0 };
    dbgPrintf("0123456789012345678901234567890123456789\n");
    dbgPrintf(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
    dbgPrintf("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
    dbgPrintf("                   9                    \n");
    dbgPrintf("     2             9               7    \n");
    dbgPrintf("0                                      0\n");
    gobj->user_data = buf;
    dbgSetCharSize(5.0f, 0.5f);
    dbgSetCharSize(0.01f, 1.0f);
}

u32 testColorsUnused1[16] = {
    0xFFFFFFFF, 0xFFFFFFE0, 0xFFFFFFC0, 0xFFFFFFA0, 0xFFFFFF80, 0xFFFFFF60, 0xFFFFFF40, 0xFFFFFF20,
    0xFFFFFF00, 0xFFFFFF20, 0xFFFFFF40, 0xFFFFFF60, 0xFFFFFF80, 0xFFFFFFA0, 0xFFFFFFC0, 0xFFFFFFE0
};
f32 testPrimUV[4][2] = { { 0.0f, 0.0f }, { 0.1f, 0.0f }, { 0.1f, 0.13f }, { 0.0f, 0.13f } };
u32 testColorsUnused2[16] = {
    0xFFFFFFFF, 0xFFFFFFE0, 0xFFFFFFC0, 0xFFFFFFA0, 0xFFFFFF80, 0xFFFFFF60, 0xFFFFFF40, 0xFFFFFF20,
    0xFFFFFF00, 0xFFFFFF20, 0xFFFFFF40, 0xFFFFFF60, 0xFFFFFF80, 0xFFFFFFA0, 0xFFFFFFC0, 0xFFFFFFE0
};

/* not in the game, but its strings are; GUESS: name and code */
void testTextCharset(void) {
    dbgPrintf("0123456789\n");
    dbgPrintf("!\"#$%&'()*+,-./:;<=>?@[\\]^_{|}~\n");
    dbgPrintf("ABCDEFGHIJKLMNOPQRSTUVWXYZ\n");
    dbgPrintf("abcdefghijklmnopqrstuvwxyz\n");
}

Vec testTextDiscPos = { 0.0f, 64.0f, 0.0f };

s32 testPrimTask(s32 *arg0, u32 arg1) {
    f32 w, h, x, y;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        *arg0 += 1;
        break;
    case 1:
        if (pauseState.active == 0) {
            testPrimFrame += 1;
        }
        {
            GridVtx start = { 0.0f, 0.0f, 0.0f };
            GridVtx end = { 0.0f, 64.0f, 0.0f };
            primAddLine((f32 *) &start, (f32 *) &end, 0xFF000040, 0xFFFF, 6, 0);
        }
        {
            GridVtx fan[5] = {
                { 0.0f, 16.0f, 32.0f }, { 32.0f, 16.0f, 0.0f },
                { 0.0f, 16.0f, -32.0f }, { -32.0f, 16.0f, 0.0f },
                { 0.0f, 16.0f, 32.0f }
            };
            u32 colors[5] = { 0xFF000040, 0x0000FFFF, 0xFF000040, 0x0000FFFF, 0xFF000040 };
            primAddLineStrip((f32 *) fan, colors, 5, 6, 0x200);
        }
        {
            GridVtx pos = { 0.0f, 16.0f, 0.0f };
            f32 size[2] = { 32.0f, 32.0f };
            f32 uv[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
            primAddSprite(1, (f32 *) &pos, size, -0x40, 0x10000000, testPrimImage << 8, NULL, 0x636, 0.0f);
            uv[0][1] += testPrimScroll;
            uv[1][1] += testPrimScroll;
            uv[2][1] += testPrimScroll;
            uv[3][1] += testPrimScroll;
            primAddSprite(0x71, (f32 *) &pos, size, -0xC0, 0x9010, (testPrimImage << 8) | 0x10000, uv[0], 0x236, 0.0f);
            uv[0][0] += testPrimScroll;
            uv[1][0] += testPrimScroll;
            uv[2][0] += testPrimScroll;
            uv[3][0] += testPrimScroll;
            pos.x = 64.0f;
            primAddSprite(0x31, (f32 *) &pos, size, -0xC0, 0x9010, (testPrimImage << 8) | 0x20000, uv[0], 0x236, 0.0f);
            pos.x = -64.0f;
            primAddSprite(9, (f32 *) &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(testPrimFrame * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, (f32 *) &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(testPrimFrame * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, (f32 *) &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(testPrimFrame * 8 % 360));
            pos.z += 64.0f;
            primAddSprite(9, (f32 *) &pos, size, -0xC0, 0x4000, 0, NULL, 0x236, (f32)(testPrimFrame * 8 % 360));
            pos.z = 0.0f;
            pos.x = 128.0f;
            primAddSprite(0x29, (f32 *) &pos, size, -0xC0, 0x9010, (testPrimImage << 8) | 0x50000, NULL, 0x236, (f32)(testPrimFrame * 8 % 360));
        }
        if (pauseState.active == 0) {
            testPrimScroll += 0.01f;
            if (testPrimScroll > 1.0f) {
                testPrimScroll = 0.0f;
            }
            if (testFrameCount % 60 == 0) {
                testPrimImage++;
            }
        }
        {
            GridVtx strip[10] = {
                { 0.0f, 0.0f, 0.0f }, { 0.0f, 16.0f, 0.0f },
                { 0.0f, 16.0f, 16.0f }, { 0.0f, 0.0f, 16.0f },
                { 0.0f, -16.0f, 16.0f }, { 0.0f, -16.0f, 0.0f },
                { 0.0f, -16.0f, -16.0f }, { 0.0f, 0.0f, -16.0f },
                { 0.0f, 16.0f, -16.0f }, { 0.0f, 16.0f, 0.0f }
            };
            u32 colors[10] = { 0xFFFFFFFF }; /* not used */
            f32 rot[4];
            f32 pos[3];
            f32 scale[2];
            pos[0] = rot[0] = pos[1] = rot[1] = 0.0f;
            pos[2] = -64.0f;
            rot[2] = 0.0f;
            rot[3] = (f32)(testPrimFrame % 360);
            scale[0] = 0.9f;
            scale[1] = 0.9f;
            primAddTriFan(strip, (void *) -0x80, scale, rot, pos, 10, 0x10000000, 0, 0x716);
        }
        {
            GridVtx boxMin = { -16.0f, -16.0f, -16.0f };
            GridVtx boxMax = { 16.0f, 16.0f, 16.0f };
            f32 mtx[3][4];
            PSMTXRotRad(mtx, 'y', 0.017453292f * (f32)(testPrimFrame * 8 % 360));
            mtx[0][3] = 0.0f;
            mtx[1][3] = -32.0f;
            mtx[2][3] = 32.0f;
            dbgDrawAxes(NULL, mtx, 1.0f);
            dbgDrawBox(0, mtx, (f32 *) &boxMin, (f32 *) &boxMax, -1, 0x1C0000);
        }
        {
            GridVtx centre = { 0.0f, 32.0f, 32.0f };
            dbgDrawCross(NULL, (f32 *) &centre, -0x80, 1.0f);
            dbgDrawCircle(0, (f32 *) &centre, -1, 16.0f);
        }
        w = testPrimSize / 640.0f;
        h = testPrimSize / 480.0f;
        x = testPrimX / 640.0f - w / 2.0f;
        y = testPrimY / 480.0f - h / 2.0f;
        testPrimUV[0][0] = x;
        testPrimUV[0][1] = y;
        testPrimUV[1][0] = x + w;
        testPrimUV[1][1] = y;
        testPrimUV[2][0] = x + w;
        testPrimUV[2][1] = y + h;
        testPrimUV[3][0] = x;
        testPrimUV[3][1] = y + h;
        spriteBeginCentered(0, 4);
        spriteCurFlagsOr(0x1000);
        spriteCurSetPos(testPrimX, testPrimY);
        spriteCurSetSize(testPrimSize, testPrimSize);
        spriteCurSetTexFlags(0x10);
        spriteCurSetUV(testPrimUV[0]);
        spriteCurClear();
        if (pauseState.active == 0) {
            testPrimX += 4.0f * padStates[0].stickX;
            testPrimY -= 4.0f * padStates[0].stickY;
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete();
        break;
    }
    return 0;
}

s32 testTextTask(s32 *arg0, u32 arg1) {
    extern void primAddDisc(void *, s32, f32 *, s32, s32, s32, s32, f32, f32);
    f32 sp10[2];

    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        testTextFrame = 0;
        testTextUnused = 0.0f;
        *arg0 += 1;
        break;
    case 1:
        if (pauseState.active == 0) {
            testTextFrame += 1;
        }
        textPutPos(0x10, 0x40);
        textPutSize(0x10, 0x10);
        textPutColor(-0x80);
        textPutStringPtr("START\n");
        textPutStringPtr("TEST\n");
        textPutScissor((testTextFrame % 640) - 0x80, testTextFrame % 640, 0xF0, 0x140);
        textPutSprite(0x4000, (testTextFrame % 640) - 0x88, 0xE8, -0x80, 0x90, 0x60, 0);
        textPutPushPos((testTextFrame % 640) - 0x80, 0x170 - (u8)testTextFrame);
        textPutStringPtr("PUSH\n");
        textPutStringPtr("012345689\n");
        textPutStringPtr("----\n");
        textPutScissor(0x140, 0x1C0, 0x12C, 0x17C);
        textPutSprite(0, 0x138, 0x124, 0x80, 0x90, 0x60, 0);
        textPutPushPos(0x140, 0x1AC - (u8)testTextFrame);
        textPutStringPtr("PUSH\n");
        textPutStringPtr("abcdefghi\n");
        textPutStringPtr("jklmnopqr\n");
        textPutStringPtr("stuvwxyz\n");
        textPutStringPtr("POP\n");
        textPutPopPos();
        textPutScissor(0, 0, 0, 0);
        textPutStringPtr("012345689\n");
        textPutStringPtr("----\n");
        textPutStringPtr("012345689\n");
        textPutStringPtr("POP\n");
        textPutPopPos();
        textPutScissor(0, 0x280, 0, 0x1E0);
        textPutStringPtr("TEST\n");
        textPutStringPtr("END\n");
        spriteBeginCentered(0x4000, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
        spriteBeginCentered(0x9010, 4);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetSize(0x2D0, 0x2D0);
        spriteCurSetZ(-0x2710);
        {
            f32 t = 75.0f;
            spriteCurSetRot(0x200, t);
        }
        spriteCurSetRot(0x800, (f32)(testTextFrame * 2));
        spriteCurClear();
        if (pauseState.active == 0) {
            testTextDiscPos.x += 0.4f * padStates[0].stickX;
            testTextDiscPos.z -= 0.4f * padStates[0].stickY;
        }
        sp10[0] = 0.9f;
        sp10[1] = 0.9f;
        primFlagsOr(1);
        primAddDisc(&testTextDiscPos, -1, sp10, 0x20, 0x10000000, 0, 0x700, 16.0f, 0.0f);
        primFlagsAnd(-2);
        if (padAll.held & 0x10) {
            if (padAll.pressed & 4) {
                HSD_VIData.current.vi.update_clr = 0;
            }
            if (padAll.pressed & 8) {
                HSD_VIData.current.vi.update_clr = 1;
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete();
        break;
    }
    return 0;
}

typedef struct { s32 state; s32 unk4; u32 unk8; Chr *chrA; Chr *chrB; s32 joint; s32 unk18, unk1C, unk20, unk24; } Work99AF8;

static inline HSD_JObj *JObj_GetChild(HSD_JObj *jobj) {
    return jobj == NULL ? NULL : jobj->child;
}

static inline HSD_JObj *getJointObj(ModelJoint *joints, s32 index) {
    return joints[index].jobj;
}

/* fields of the screen effect settings (testScreenFx): alpha in bits 8-15, mode in bits 4-7 */
static inline u8 getEffectAlpha(s32 settings) {
    return (settings >> 8) & 0xFF;
}

static inline u8 getEffectMode(s32 settings) {
    return settings & 0xF0;
}

static inline void setVec3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* angle of the joint markers: swings between -20 and 20 degrees */
static inline f32 getMarkerAngle(s32 time) {
    if (time % 80 >= 40) {
        return 60.0f - (f32)(time % 80);
    }
    return -20.0f + (f32)(time % 80);
}

static f32 testBoneUnused[2][4] = { { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } };
static u8 testBoneAlpha1 = 0xFF;
static u8 testBoneAlpha2 = 0xFF;

s32 testBoneTask(Work99AF8 *arg0, u32 arg1) {
    extern void primAddDisc(f32 *, u32 *, f32 *, u8, u32, s32, u16, f32, f32);

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->unk18 = 0;
        arg0->unk1C = 0;
        arg0->unk20 = 0;
        arg0->unk24 = 0;
        arg0->unk4 = 0;
        arg0->joint = 5;
        arg0->state++;
    case 1:
        if ((arg0->chrA = gameWork.chrs[0]) == NULL) {
            break;
        }
        arg0->unk8 = 2;
        if (arg0->chrA->forms[0].model != NULL) {
            if (arg0->chrA->forms[0].model->count != 0) {
                MODEL_REPORT("%d %x\n", arg0->chrA->forms[0].model->count, arg0->chrA->forms[0].model->joints);
            }
        } else {
            arg0->unk8--;
        }
        if (arg0->chrA->forms[1].model != NULL) {
            if (arg0->chrA->forms[1].model->count != 0) {
                MODEL_REPORT("%d %x\n", arg0->chrA->forms[1].model->count, arg0->chrA->forms[1].model->joints);
            }
        } else {
            arg0->unk8--;
        }
        if (arg0->unk8 < 2) {
            break;
        }
        if ((arg0->chrB = gameWork.chrs[1]) != NULL) {
            Model *model = arg0->chrA->forms[0].model;
            Model *otherModel = arg0->chrB->forms[0].model;
            BoneSlot *bone = &model->bones[6];
            ModelJoint *joint = &otherModel->joints[6];
            bone->target = joint->jobj;
            arg0->state++;
        }
        break;
    case 2: {
        Model *model;
        ModelJoint *joints;
        if ((model = arg0->chrA->model) == NULL) {
            break;
        }
        if ((padAll.held & 0x800) && (padAll.pressed & 0x200)) {
            arg0->unk4 ^= 1;
        }
        if (pauseState.active != 0 && arg0->unk4 != 0) {
            boneUpdate(model, arg0->chrA);
        }
        if (model->count == 0) {
            break;
        }
        if (padAll.repeat & 1) {
            arg0->joint--;
            if (arg0->joint < 0) {
                arg0->joint = model->count - 1;
            }
        } else if (padAll.repeat & 2) {
            arg0->joint++;
        }
        if (arg0->joint >= model->count) {
            arg0->joint = 0;
        }
        joints = model->joints;
        if (joints != NULL) {
            HSD_JObj *jobj;
            void *handMtx;
            if ((jobj = joints[arg0->joint].jobj) != NULL) {
                BoneSlot *bones = model->bones;
                void *mtx = jobjGetMtx(jobj);
                MtxPtr envelopeMtx = jobj->envelopemtx;
                dbgSetPos(0x10, 0xF0, 0);
                jobjGetMtx(JObj_GetChild(jobj));
                if (envelopeMtx != NULL && bones[arg0->joint].parent != 0) {
                    dbgDrawAxes(NULL, mtx, 1.0f);
                    if (padAll.pressed & 0x10) {
                        vec4Zero(bones[arg0->joint].vel);
                        vec4Zero(bones[arg0->joint].rot);
                    }
                    if (testBoneFlags & 1) {
                        s32 i;
                        f32 angle;
                        GridVtx pos;
                        f32 size[3];
                        u32 colors[18];
                        if (testBoneFrame & 0x200) {
                            colors[0] = 0xFFFF00FF;
                            angle = 0.0f;
                            for (i = 0; i < 17; i++) {
                                colors[i + 1] = 0;
                                if (angle >= 360.0f) {
                                    angle -= 360.0f;
                                }
                                angle += 22.5f;
                            }
                            for (i = 3; i < 21; i++) {
                                if (getJointObj(joints, i) != NULL) {
                                    mtxGetTrans(jobjGetMtx(getJointObj(joints, i)), &pos);
                                    primAddDisc(&pos.x, colors, NULL, 0x10, 0, 0, 0x226, 3.2f, angle);
                                }
                            }
                        }
                        size[0] = 1.0f;
                        size[1] = 0.9f;
                        colors[0] = 0xFFFFFFC0;
                        angle = 0.0f;
                        for (i = 0; i < 17; i++) {
                            colors[i + 1] = 0xFFFFFF00;
                            if (angle >= 360.0f) {
                                angle -= 360.0f;
                            }
                            angle += 22.5f;
                        }
                        if (testBoneFlags & 2) {
                            angle = getMarkerAngle(testBoneFrame);
                        } else {
                            angle = 0.0f;
                        }
                        for (i = 3; i < 21; i++) {
                            if (getJointObj(joints, i) != NULL) {
                                mtxGetTrans(jobjGetMtx(getJointObj(joints, i)), &pos);
                                primAddDisc(&pos.x, colors, size, 0x10, 0x10000000, 0, 0x616, 3.2f, angle);
                            }
                        }
                        if (arg0->chrB->model != NULL && arg0->chrB->model->count != 0) {
                            ModelJoint *other = arg0->chrB->model->joints;
                            if (other != NULL && other[arg0->joint].jobj != NULL && jobjGetMtx(other[arg0->joint].jobj) != NULL) {
                                colors[0] = testBoneAlpha1 | 0xFFFF0000;
                                angle = 0.0f;
                                for (i = 0; i < 17; i++) {
                                    colors[i + 1] = testBoneAlpha2;
                                    if (angle >= 360.0f) {
                                        angle -= 360.0f;
                                    }
                                    angle += 22.5f;
                                }
                                if (testBoneFlags & 2) {
                                    angle = getMarkerAngle(testBoneFrame);
                                } else {
                                    angle = 0.0f;
                                }
                                for (i = 3; i < 21; i++) {
                                    if (getJointObj(other, i) != NULL) {
                                        mtxGetTrans(jobjGetMtx(getJointObj(other, i)), &pos);
                                        primAddDisc(&pos.x, colors, size, 0x10, 0x20000000, 0, 0x626, 3.2f, angle);
                                    }
                                }
                            }
                        }
                    }
                    if ((padAll.held & 0x810) == 0x810) {
                        if ((testBoneFlags & 1) && (padAll.pressed & 0x400)) {
                            testBoneFlags ^= 2;
                        }
                        if (padAll.pressed & 0x400) {
                            testBoneFlags ^= 1;
                        }
                    }
                }
                dbgMoveTo(0x10, 0x178);
                dbgPrintf("%d:Bone %d\n", arg0->unk4, arg0->joint);
                dbgSetPos(0, 0, 1);
            } else {
                if (testScreenFx & 0x40000) {
                    s32 degrees;
                    GridVtx strip[10] = {
                            { 3.2f, 0.0f, 0.0f },
                            { 0.0f, 1.6f, 0.0f },
                            { 0.0f, 1.2f, 1.2f },
                            { 0.0f, 0.0f, 1.6f },
                            { 0.0f, -1.2f, 1.2f },
                            { 0.0f, -1.6f, 0.0f },
                            { 0.0f, -1.2f, -1.2f },
                            { 0.0f, 0.0f, -1.6f },
                            { 0.0f, 1.2f, -1.2f },
                            { 0.0f, 1.6f, 0.0f },
                    };
                    f32 rot[4];
                    f32 centre[3];
                    f32 scale[2];
                    HSD_JObj *leftHand;
                    HSD_JObj *rightHand;
                    scale[0] = 0.5f;
                    scale[1] = 0.5f;
                    primFlagsOr(1);
                    if ((leftHand = getJointObj(joints, 10)) != NULL) {
                        handMtx = jobjGetMtx(leftHand);
                        setVec3(rot, 1.0f, 0.0f, 0.0f);
                        mtxMultVecSR(rot, handMtx, rot);
                        axisToRot(rot, rot);
                        degrees = testBoneFrame * 8 % 360;
                        rot[3] = (f32)degrees;
                        mtxGetTrans(handMtx, centre);
                        primAddTriFan(strip, (void *) -1, scale, rot, centre, 10, 0x10000000, 0, 0x716);
                    }
                    if ((rightHand = getJointObj(joints, 14)) != NULL) {
                        handMtx = jobjGetMtx(rightHand);
                        setVec3(rot, 1.0f, 0.0f, 0.0f);
                        mtxMultVecSR(rot, handMtx, rot);
                        axisToRot(rot, rot);
                        degrees = testBoneFrame * 8 % 360;
                        rot[3] = (f32)degrees;
                        mtxGetTrans(handMtx, centre);
                        primAddTriFan(strip, (void *) -1, scale, rot, centre, 10, 0x10000000, 0, 0x716);
                    }
                    primFlagsAnd(-2);
                }
                if (padAll.pressed & 0x800) {
                    testScreenFx ^= 0x10000;
                    if (testScreenFx & 0x10000) {
                        testScreenFx ^= 0x40000;
                    }
                }
                if (testScreenFx & 0x10000) {
                    s32 blend;
                    s32 mode;
                    dbgSetPos(0x10, 0xF0, 0);
                    dbgMoveTo(0x10, 0x168);
                    dbgPrintf("Alpha %x %x\n", getEffectAlpha(testScreenFx), testScreenFx);
                    dbgSetPos(0, 0, 1);
                    spriteBegin(0, 3);
                    blend = testScreenFx & 0xF;
                    switch (blend) {
                    default:
                        testScreenFx &= ~0xF;
                    case 0:
                        spriteCurFlagsOr(6);
                        break;
                    case 1:
                        spriteCurFlagsOr(0x16);
                        break;
                    case 2:
                        spriteCurFlagsOr(0x26);
                        break;
                    case 3:
                        spriteCurFlagsOr(0x36);
                        break;
                    case 4:
                        spriteCurFlagsOr(0x46);
                        break;
                    case 5:
                        spriteCurFlagsOr(0x56);
                        break;
                    }
                    if (padAll.held & 0x100) {
                        if (padAll.pressed & 4) {
                            testScreenFx += 1;
                        } else if (padAll.pressed & 8) {
                            testScreenFx += 0x10;
                        }
                        if ((testScreenFx & 0xF0) > 0x80) {
                            testScreenFx &= ~0xF0;
                        }
                    } else {
                        u8 alpha = getEffectAlpha(testScreenFx);
                        testScreenFx &= ~0xFF00;
                        if (padAll.pressed & 4) {
                            alpha += 0x10;
                        } else if (padAll.pressed & 8) {
                            alpha -= 0x10;
                        }
                        testScreenFx |= alpha << 8;
                    }
                    spriteCurSetPos(0, 0);
                    spriteCurSetSize(0x280, 0x1E0);
                    spriteCurSetAlpha(getEffectAlpha(testScreenFx));
                    mode = getEffectMode(testScreenFx);
                    switch (mode) {
                    case 0:
                        spriteCurSetTexFlags(0x10);
                        break;
                    case 0x10:
                        spriteCurSetTexFlags(0x20);
                        break;
                    case 0x30:
                        spriteCurSetTexFlags(0x10);
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x40:
                        spriteCurSetTexFlags(0x20);
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x50:
                        spriteCurSetRGB(0, 0, 0);
                        break;
                    case 0x60:
                        spriteCurSetTexFlags(0x10);
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    case 0x70:
                        spriteCurSetTexFlags(0x20);
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    case 0x80:
                        spriteCurSetRGB(0x80, 0x80, 0x80);
                        break;
                    }
                    spriteCurClear();
                }
            }
        }
        if (pauseState.active == 0) {
            testBoneFrame++;
        }
        break;
    }
    case 0xF0:
        arg0->state = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

/* not in the game, but its initial values are; GUESS: name and code */
HSD_Fog *testFogLoad(void) {
    HSD_FogDesc desc = { 2, NULL, 10.0f, 5000.0f, { 0x80, 0x80, 0x80, 0xFF } };
    return HSD_FogLoadDesc(&desc);
}

s32 testFadeTask(s32 *p, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            p[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (p[0]) {
    case 0:
        p[1] = -1;
        p[0] = p[0] + 1;
        break;
    case 1:
        if ((padAll.held & 0x810) == 0x810 && (padAll.pressed & 0x100)) {
            p[1] = p[1] + 1;
            switch (p[1]) {
            default:
                p[1] = 0;
            case 0: case 1:
                fadeStart(0, 0x1438);
                fadeFromTo(1, 255.0f, 0.0f, 0.0f);
                fadeFromTo(2, 5.0f, 0.0f, 0.0f);
                break;
            case 2: case 3:
                fadeStart(0, 0x1438);
                fadeFromTo(1, 240.0f, 0.0f, 0.0f);
                fadeFromTo(2, 5.0f, 0.0f, 0.0f);
                break;
            case 4: case 5:
                fadeStart(0, 0x14B8);
                fadeFromTo(1, 255.0f, 0.0f, 0.0f);
                fadeFromTo(2, 5.0f, 0.0f, 0.0f);
                break;
            case 6: case 7:
                fadeStart(0, 0x1428);
                fadeFromTo(1, 255.0f, 0.0f, 0.0f);
                break;
            case 8: case 9:
                fadeStart(0, 0x1428);
                fadeFromTo(1, 240.0f, 0.0f, 0.0f);
                break;
            case 10: case 11:
                fadeStart(0, 0x14A8);
                fadeFromTo(1, 255.0f, 0.0f, 0.0f);
                break;
            }
            fadeFromTo(0, 0.0f, 255.0f, 60.0f);
            fadeFromTo(3, 1.0f, 1.1f, 30.0f);
            fadeSetLayer(2);
            fadeSetHold(0x78);
        }
        if (fadeGetDone() & 8) {
            if (!(fadeGetDone() & 1)) {
                switch (p[1]) {
                case 0: case 2: case 4: case 6: case 8: case 10:
                    fadeTo(3, 0.99f, 30.0f);
                    break;
                case 1: case 3: case 5: case 7: case 9:
                    break;
                }
            } else if (fadeGetHold() <= 0x3C) {
                fadeTo(3, 1.0f, 60.0f);
                fadeTo(0, 0.0f, 60.0f);
                fadeFlagsOr(0x800);
            }
        }
        break;
    case 0xF0:
        p[0] = 0xF1;
    case 0xF1:
        taskDelete(p);
        break;
    }
    return 0;
}

void testBoneMenuDraw(F9AA78 *p) {
    s32 i;
    s32 *pa = &p->player;
    s32 *pb = &p->joint;
    s32 *pc = &p->kind;
    s32 *pf = &p->flags;
    f32 *pq = p->vec;
    dbgSetPos(p->x, p->y, 0);
    dbgSetCharSize(9.0f, 12.0f);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf("BONE CONTROL\n");
    dbgPrintf("TSR FLAG %x\n", *pf & 1);
    for (i = 0; i < 7; i++) {
        if (i == p->cursor) {
            dbgPrintf("   >");
        } else {
            dbgPrintf("    ");
        }
        switch (i) {
        case 0:
            dbgPrintf("PLR     : %d\n", *pa);
            break;
        case 1:
            dbgPrintf("BONE_NO : %d\n", *pb);
            break;
        case 2:
            dbgPrintf("MODE    : ");
            switch (*pc) {
            case 0:
                dbgPrintf("ROTATE\n");
                break;
            case 1:
                dbgPrintf("TRANS\n");
                break;
            case 2:
                dbgPrintf("SCALE\n");
                break;
            }
            break;
        case 3:
            dbgPrintf("TSR   X : %4.4f\n", pq[0]);
            break;
        case 4:
            dbgPrintf("      Y : %4.4f\n", pq[1]);
            break;
        case 5:
            dbgPrintf("      Z : %4.4f\n", pq[2]);
            break;
        case 6:
            dbgPrintf("      W : %4.4f\n", pq[3]);
            break;
        }
    }
    if (p->mtx != NULL) {
        dbgDrawAxes(0, p->mtx, 1.5f);
    }
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgSetCharSize(12.0f, 12.0f);
    dbgSetPos(0, 0, 1);
}

/* One frame of the joint editor; returns whether it is open. */
static inline s32 JointEdit_Frame(F9AA78 *m, Model **model, s32 *player, s32 *joint, s32 *kind, s32 *flags, f32 *val) {
    ModelJoint *e;
    u32 open;
    s32 k;
    f32 pos[3];

    if (padAll.held & 0x10) {
        padToggleFlagOnPress((u32 *) m->pad14, 0x200, 1);
    }
    open = *(u32 *)m->pad14 & 1;
    if (open == 0) {
        return open;
    }
    if (gameWork.chrs[*player] != NULL && (*model = gameWork.chrs[*player]->model) != NULL) {
        if (*joint >= (*model)->count) {
            *joint = 0;
        }
        e = &(*model)->joints[*joint];
        *flags = e->flags;
        if (gameWork.fight != NULL && pauseState.active == 0) {
            if (padStates[0].pressed & 0x400) {
                *(s32 *)m->pad70 ^= 1;
            }
            if (gameWork.fight->camera != NULL) {
                if (((s32 *) gameWork.fight->camera)[1] != 0x10) {
                    sysWork.msgArgs[0] = 0;
                    sysWork.msgArgs[1] = 0x10;
                    taskSendAll(0x400);
                }
                testCamControl((s32) gameWork.fight->camera, 1);
                if (!(*(u32 *)m->pad70 & 1) && e->jobj != NULL) {
                    mtxGetTrans(jobjGetMtx(e->jobj), pos);
                    testCamSetTarget(gameWork.fight->camera, pos);
                }
            }
        }
        if ((*model)->count != 0) {
            padAdjustWrapV(&m->cursor, 1, 7);
            if (e->jobj != NULL) {
                m->mtx = jobjGetMtx(e->jobj);
            }
            switch (*kind) {
            case 0:
                if (!(padAll.held & 0x10)) {
                    axisToRot(val, (f32 *) &e->quat);
                } else {
                    val[0] = e->quat.x;
                    val[1] = e->quat.y;
                    val[2] = e->quat.z;
                    val[3] = e->quat.w;
                }
                break;
            case 1:
                val[0] = e->translate.x;
                val[1] = e->translate.y;
                val[2] = e->translate.z;
                val[3] = e->translateW;
                break;
            case 2:
                val[0] = e->scale.x;
                val[1] = e->scale.y;
                val[2] = e->scale.z;
                val[3] = e->scaleW;
                break;
            }
            k = *kind;
            switch (m->cursor) {
            case 0:
                padAdjustWrapH(player, 1, 2);
                m->x = *player * 0x140 + 0x10;
                break;
            case 1:
                padAdjustWrapH(joint, 1, (*model)->count);
                break;
            case 2:
                padAdjustWrapH(kind, 1, 3);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                switch (k) {
                case 0:
                    padAdjustClampHF(&m->vec[m->cursor - 3], 1.0f, 0.0f);
                    break;
                default:
                    padAdjustClampHF(&m->vec[m->cursor - 3], 0.1f, 0.0f);
                    break;
                }
                break;
            }
            switch (k) {
            case 0:
                if (!(padAll.held & 0x10)) {
                    rotToAxis((f32 *) &e->quat, val);
                } else {
                    e->quat.x = val[0];
                    e->quat.y = val[1];
                    e->quat.z = val[2];
                    e->quat.w = val[3];
                }
                break;
            case 1:
                e->translate.x = val[0];
                e->translate.y = val[1];
                e->translate.z = val[2];
                e->translateW = val[3];
                break;
            case 2:
                e->scale.x = val[0];
                e->scale.y = val[1];
                e->scale.z = val[2];
                e->scaleW = val[3];
                break;
            }
        }
        testMenuDraw((u8 *) m);
    }
    return 1;
}

/* One frame of the joint editor; returns whether it is open. */

s32 testBoneMenuTask(F9AA78 *m, u32 arg1) {
    Model *model;
    s32 *player = &m->player;
    s32 *joint = &m->joint;
    s32 *kind = &m->kind;
    s32 *flags = &m->flags;
    f32 *val = m->vec;

    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)m = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*(s32 *)m) {
    case 0:
        testMenuInit((s32 *) m, (void *)testBoneMenuDraw, 0, 0x108);
        *player = 0;
        *joint = 0;
        *kind = 0;
        *(s32 *)m->pad70 = 0;
        *(s32 *)m = *(s32 *)m + 1;
        break;
    case 1:
        JointEdit_Frame(m, &model, player, joint, kind, flags, val);
        break;
    case 0xF0:
        *(s32 *)m = 0xF1;
    case 0xF1:
        taskDelete(m);
        break;
    }
    return 0;
}

static s32 testCardBannerVtx[4][6] = {
    { 9, 1, 0, 1, 0, 0 },
    { 0xB, 1, 1, 5, 0, 0 },
    { 0xD, 1, 1, 0, 0x07000000, 0 },
    { 0xFF, 2, 0, 4, 0, 0 },
};
static s32 testCardIconVtx[4][6] = {
    { 9, 1, 0, 1, 0, 0 },
    { 0xB, 1, 1, 5, 0, 0 },
    { 0xD, 1, 1, 0, 0x07000000, 0 },
    { 0xFF, 2, 0, 4, 0, 0 },
};

s32 testCardDrawBanner(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    void GXInitTexObjCI(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32, f32, f32);
    f32 sp4C[12];
    u8 sp40[0xc];
    u8 sp20[0x20];
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r31;

    if (!(arg3[0x2E] & 3)) {
        return 1;
    }
    drawSetVtxDesc(testCardBannerVtx[0]);
    PSMTXIdentity((f32 (*)[4]) sp4C);
    GXSetNumTexGens(1);
    GXLoadTexMtxImm((f32 (*)[4]) sp4C, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXInvalidateTexAll();
    temp_r31 = arg2 + *(s32 *)(arg3 + 0x3C);
    if ((arg3[0x2E] & 3) == 1) {
        GXInitTlutObj((GXTlutObj *) sp40, (void *) (arg2 + *(s32 *)(arg3 + 0x40)), 2, 0x100);
        GXLoadTlut((GXTlutObj *) sp40, 0);
        GXInitTexObjCI(sp20, temp_r31, 0x60, 0x20, 9, 0, 0, 0, 0);
    } else {
        GXInitTexObj((GXTexObj *) sp20, (void *) temp_r31, 0x60, 0x20, 5, 0, 0, 0);
    }
    GXLoadTexObj((GXTexObj *) sp20, 0);
    GXInitTexObjLOD(sp20, 5, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    texSetTevMode(0);
    drawSetRenderMode(0x16, 0);
    temp_f2 = (f32) arg0;
    temp_f1 = (f32) arg1;
    sp4C[3] = temp_f2;
    sp4C[7] = temp_f1;
    sp4C[11] = -100.0f;
    GXLoadPosMtxImm(sp4C, 0, temp_f1, temp_f2);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    *(s8 *)0xCC008000 = -0x60;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x5F;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x5F;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0x80;
    *(s8 *)0xCC008000 = -0x60;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x80;
    return 0;
}

s32 testCardDrawIcon(s32 arg0, s32 arg1, s32 arg2, s32 arg3, CardStat98 *stat) {
    void GXInitTexObjCI(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32, f32, f32);
    f32 sp50[12];
    u8 sp44[0xc];
    u8 sp24[0x20];
    f32 temp_f1;
    f32 temp_f2;
    s32 image;
    u16 speed;
    s32 n;

    speed = stat->iconSpeed;
    for (n = 0; n < 8; n++) {
        if (!(speed & 3)) {
            break;
        }
        speed >>= 2;
    }
    if (arg2 >= n) {
        return 1;
    }
    drawSetVtxDesc(testCardIconVtx[0]);
    PSMTXIdentity((f32 (*)[4]) sp50);
    GXSetNumTexGens(1);
    GXLoadTexMtxImm((f32 (*)[4]) sp50, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXInvalidateTexAll();
    image = arg3 + stat->offsetIcon[arg2];
    if (((stat->iconFormat >> (arg2 * 2)) & 3) == 1) {
        GXInitTlutObj((GXTlutObj *) sp44, (void *) (arg3 + stat->offsetIconTlut), 2, 0x100);
        GXLoadTlut((GXTlutObj *) sp44, 0);
        GXInitTexObjCI(sp24, image, 0x20, 0x20, 9, 0, 0, 0, 0);
    } else {
        GXInitTexObj((GXTexObj *) sp24, (void *) image, 0x20, 0x20, 5, 0, 0, 0);
    }
    GXLoadTexObj((GXTexObj *) sp24, 0);
    GXInitTexObjLOD(sp24, 5, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    texSetTevMode(0);
    drawSetRenderMode(0x16, 0);
    temp_f2 = (f32) arg0;
    temp_f1 = (f32) arg1;
    sp50[3] = temp_f2;
    sp50[7] = temp_f1;
    sp50[11] = -100.0f;
    GXLoadPosMtxImm(sp50, 0, temp_f1, temp_f2);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    *(s8 *)0xCC008000 = -0x20;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x1F;
    *(s8 *)0xCC008000 = -0x20;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x1F;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0x80;
    *(u8 *)0xCC008000 = 0x80;
    *(s8 *)0xCC008000 = -0x20;
    *(u8 *)0xCC008000 = 0x1F;
    *(s32 *)0xCC008000 = -1;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0x80;
    return 0;
}

void testCardMenuDraw(void *arg0) {
    extern s32 mcIsAbsent(s32);
    u8 *p = arg0;
    s32 t, n;
    CardFileEntry *e;
    s32 i;

    dbgSetPos(*(s16 *)(p + 8), *(s16 *)(p + 0xA), 0);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf("MEMRY CARD : ");
    if (OSGetFontEncode() == 1) {
        dbgPrintf("JAPAN\n");
    } else {
        dbgPrintf("OVERSEAS\n");
    }
    dbgPrintf("SLOT CHECK %d : ", *(s32 *)(p + 0x24));
    if (mcIsAbsent(*(s32 *)(p + 0x24)) != 0) {
        dbgPrintf("ERROR\n");
    } else {
        dbgPrintf("OK\n");
    }
    dbgPrintf("MOUNT CHECK : ");
    if (mcIsUnmounted(*(s32 *)(p + 0x24)) != 0) {
        dbgPrintf("ERROR\n");
        return;
    }
    dbgPrintf("OK\n");
    if (*(s32 *)(p + 0x10) == -1) {
        t = *(s32 *)(p + 0x14);
        if (t & 1) {
            if (t & 2) {
                dbgPrintfColor(0xFF0000FF, "FORMAT...");
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf("OK\n");
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf("ERROR\n");
                    return;
                }
                dbgPrintf("\n");
                return;
            }
            dbgPrintf("FORMAT\n");
            if (*(s32 *)(p + 0x18) != 0) {
                dbgPrintf("\n[YES]  NO \n");
                return;
            }
            dbgPrintf("\n YES  [NO]\n");
            return;
        }
        dbgPrintfColor(0xFFFF00FF, "FORMAT\n");
        return;
    }
    dbgPrintf("MEMORYSIZE %d MBIT : SECTOR %d BYTE\n", mcGetMemSize(*(s32 *)(p + 0x24)), mcGetSectorSize(*(s32 *)(p + 0x24)));
    t = *(s32 *)(p + 0x14);
    if (t & 1) {
        switch (*(s32 *)(p + 0x10)) {
        case 0:
            dbgPrintf("FILE %d\n", *(s32 *)(p + 0x6C));
            dbgPrintf("FREE MEMORY %d BLOCKS(%d BYTE) : FILE %d\n", *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x28);
            e = *(CardFileEntry **)(p + 0x88);
            switch (n) {
            case 2:
                dbgMoveTo(0x20, *(s32 *)(p + 0x44));
                for (i = 0; i < *(s32 *)(p + 0x6C); i++) {
                    if (*(s32 *)(p + 0x18) == i) {
                        dbgPrintfColor(0xFFFF00FF, "%s : %d BLOCKS\n", e[i].name, e[i].size >> 13);
                    } else {
                        dbgPrintf("%s : %d BLOCKS\n", e[i].name, e[i].size >> 13);
                    }
                }
                return;
            case 3: {
                CardFileEntry *q = &e[*(s32 *)(p + 0x18)];
                dbgPrintfColor(0xFFFF00FF, "%s : %d BLOCKS\n", q->name, q->size >> 13);
                for (i = 0; i < 5; i++) {
                    switch (i) {
                    case 0:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, "USB LOAD\n");
                        else dbgPrintf("USB LOAD\n");
                        break;
                    case 1:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, "USB SAVE\n");
                        else dbgPrintf("USB SAVE\n");
                        break;
                    case 2:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, "DELETE\n");
                        else dbgPrintf("DELETE\n");
                        break;
                    case 3:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, "BANNER\n");
                        else dbgPrintf("BANNER\n");
                        break;
                    case 4:
                        if (*(s32 *)(p + 0x34) == i) dbgPrintfColor(0xFFFF00FF, "ICON\n");
                        else dbgPrintf("ICON\n");
                        break;
                    }
                }
                return;
            }
            case 4: {
                CardFileEntry *q = &e[*(s32 *)(p + 0x18)];
                dbgPrintfColor(0xFFFF00FF, "%s : %d BLOCKS\n", q->name, q->size >> 13);
                if (*(u32 *)(p + 0x14) & 2) {
                    switch (*(s32 *)(p + 0x34)) {
                    case 0: dbgPrintf("USB LOAD..."); break;
                    case 1: dbgPrintf("USB SAVE..."); break;
                    case 2: dbgPrintf("  DELETE..."); break;
                    case 3: dbgPrintf(" BANNER "); break;
                    case 4: dbgPrintf("  ICON  "); break;
                    }
                    if (*(u32 *)(p + 0xC) == 1) {
                        dbgPrintf("OK\n");
                        return;
                    }
                    if (*(u32 *)(p + 0xC) == 2) {
                        dbgPrintf("ERROR\n");
                        return;
                    }
                    dbgPrintf("\n");
                    return;
                }
                switch (*(s32 *)(p + 0x34)) {
                case 0: dbgPrintf("USB LOAD\n"); break;
                case 1: dbgPrintf("USB SAVE\n"); break;
                case 2: dbgPrintf("  DELETE\n"); break;
                case 3: dbgPrintf(" BANNER \n"); break;
                case 4: dbgPrintf("  ICON  \n"); break;
                }
                if (*(s32 *)(p + 0x2C) != 0) {
                    dbgPrintf("\n[YES]  NO \n");
                    return;
                }
                dbgPrintf("\n YES  [NO]\n");
                return;
            }
            }
            break;
        case 1:
            dbgPrintf("CREATE\n");
            dbgPrintf("FILENAME : %s\n", *(s32 *)(p + 0x84));
            dbgPrintf("FREE MEMORY %d BLOCKS(%d BYTE) : FILE %d\n", *(s32 *)(p + 0x64) / 8192, *(s32 *)(p + 0x64), *(s32 *)(p + 0x68));
            n = *(s32 *)(p + 0x6C);
            dbgPrintf("USE BLOCKS %d  BNR %x ICON %x BLOCK %d\n", *(s32 *)(p + 0x70) + 1, n & 3, (n >> 4) & 0xF, mcGetHeaderBlocks(n));
            if (*(u32 *)(p + 0x14) & 2) {
                dbgPrintfColor(0xFF0000FF, "SAVE...");
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf("OK\n");
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf("ERROR\n");
                    return;
                }
                if (*(u32 *)(p + 0xC) == 3) {
                    dbgPrintf("ERROR OVER BLOCK %d\n", *(s32 *)(p + 0x60));
                    return;
                }
                dbgPrintf("\n");
                return;
            } else {
                if (*(s32 *)(p + 0x18) != 0) {
                    dbgPrintf("\n[YES]  NO \n");
                    return;
                }
                dbgPrintf("\n YES  [NO]\n");
                return;
            }
            break;
        case 2:
            if (t & 2) {
                dbgPrintfColor(0xFF0000FF, "FORMAT...");
                if (*(u32 *)(p + 0xC) == 1) {
                    dbgPrintf("OK\n");
                    return;
                }
                if (*(u32 *)(p + 0xC) == 2) {
                    dbgPrintf("ERROR\n");
                    return;
                }
                dbgPrintf("\n");
                return;
            }
            dbgPrintf("FORMAT\n");
            if (*(s32 *)(p + 0x18) != 0) {
                dbgPrintf("\n[YES]  NO \n");
                return;
            }
            dbgPrintf("\n YES  [NO]\n");
            return;
        }
    } else {
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, "FILE\n");
                else dbgPrintf("FILE\n");
                break;
            case 1:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, "CREATE\n");
                else dbgPrintf("CREATE\n");
                break;
            case 2:
                if (*(s32 *)(p + 0x10) == i) dbgPrintfColor(0xFFFF00FF, "FORMAT\n");
                else dbgPrintf("FORMAT\n");
                break;
            }
        }
    }
}

static CardHeader testCardHeader = { "MEMORY CARD TEST", "FILE CREATE TEST", "Memory Card Create Test Sample Data" };

static inline void CardMenu_CloseChan(s32 chan) {

    if (mcIsUnmounted(chan) == 0) {
        mcUnmount(chan);
    }
}

static inline void CardMenu_SelectMode(CardMenu *m) {
    s32 chan = m->chan;

    if (padAdjustWrapH(&m->chan, 1, 2) != 0) {
        CardMenu_CloseChan(chan);
        m->mode = 0;
    } else {
        padAdjustWrapV(&m->mode, 1, 3);
    }
}

s32 testCardTask(CardMenu *m, u32 arg1) {
    extern s32 mcDelete(s32, char *);
    extern s32 mcWriteStat(s32);
    s32 size;
    CalendarTime98 td;
    s32 i;
    s32 n;
    s32 chan;

    if (arg1 != 0) {
        if (arg1 & 1) {
            m->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (m->state) {
    case 0:
        testMenuInit((s32 *) m, (void *)testCardMenuDraw, 0x10, 0x20);
        mcInit(1);
        m->newName = sNewFileName;
        mcProbeFailed(m->chan);
        m->state++;
        break;
    case 1:
        if (mcCheckRemoved(m->chan) != 0) {
            padAdjustWrapH(&m->chan, 1, 2);
            mcProbeFailed(m->chan);
        } else if (mcIsUnmounted(m->chan) != 0) {
            if (padAdjustWrapH(&m->chan, 1, 2) == 0) {
                n = mcMountMsg(m->chan);
                if (n == 0) {
                    mcCheckMsg(m->chan);
                } else if (n == 0x2F) {
                    m->mode = -1;
                } else {
                    mcUnmount(m->chan);
                    m->mode = 0;
                }
            }
        } else if (m->mode == -1) {
            if (m->flags & 1) {
                if (m->flags & 2) {
                    if (m->result != 0) {
                        if (--m->timer < 0) {
                            m->flags &= ~3;
                            mcUnmount(m->chan);
                            m->mode = 0;
                        }
                    } else if (--m->timer < 0) {
                        if (mcFormatMsg(m->chan) != 0) {
                            m->result = 2;
                        } else {
                            m->result = 1;
                        }
                        m->timer = 60;
                    }
                } else {
                    padAdjustWrapH(&m->sel, 1, 2);
                    if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                        if (m->sel != 0) {
                            m->timer = 60;
                        } else {
                            m->flags &= ~3;
                        }
                    } else {
                        padClearFlagOnPress(&m->flags, 0x200, 1);
                    }
                }
            } else {
                chan = m->chan;
                if (padAdjustWrapH(&m->chan, 1, 2) != 0) {
                    CardMenu_CloseChan(chan);
                    m->mode = 0;
                }
                if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                    m->result = 0;
                    m->sel = 0;
                    m->flags &= ~2;
                }
            }
        } else {
            if (mcGetMemSize(m->chan) == 0 || mcGetSectorSize(m->chan) != 0x2000 || mcGetEncoding(m->chan) == 0xFFFF) {
                mcCheckMsg(m->chan);
                mcUnmount(m->chan);
                break;
            }
            if (m->flags & 1) {
                switch (m->mode) {
                case 0:
                    if (mcGetFree(m->chan, (s32) &m->freeBytes, (s32) &m->freeFiles) != 0) {
                        if (testCardStats != NULL) {
                            heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardStats));
                            testCardStats = NULL;
                        }
                        m->flags &= ~3;
                        break;
                    }
                    switch (m->step) {
                    case 0:
                        testCardStats = (CardStat98 *)heapAlloc((Blk **) mainHeap, 0x6C00);
                        if (testCardStats == NULL) {
                            m->flags &= ~1;
                            break;
                        }
                        m->step++;
                    case 1:
                        m->count = 0;
                        for (i = 0; i < 256; i++) {
                            do {
                                n = CARDGetStatus(m->chan, i, (CARDStat *) &testCardStats[m->count]);
                            } while (n == -1);
                            if (n == 0) {
                                m->count++;
                            }
                        }
                        if (m->count == 0) {
                            heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardStats));
                            testCardStats = NULL;
                            m->flags &= ~1;
                            break;
                        }
                        m->files = testCardStats;
                        m->op = 0;
                        m->scrollY = 0x68;
                        m->step++;
                        break;
                    case 2:
                        padAdjustClampH(&m->scrollY, -4, 0);
                        padAdjustWrapV(&m->sel, 1, m->count);
                        if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                            m->step++;
                        } else if (padClearFlagOnPress(&m->flags, 0x200, 1) != 0) {
                            heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardStats));
                            testCardStats = NULL;
                        }
                        break;
                    case 3:
                        padAdjustWrapV(&m->op, 1, 5);
                        if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                            m->confirm = 0;
                            m->step++;
                        } else if (padClearFlagOnPress(&m->flags, 0x200, 2) != 0) {
                            m->step--;
                        }
                        break;
                    case 4:
                        if (m->flags & 2) {
                            if (m->result != 0) {
                                if (m->op > 2 && m->result == 1) {
                                    if (padClearFlagOnPress(&m->flags, 0x300, 2) != 0) {
                                        heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                        testCardBuffer = NULL;
                                        m->result = 0;
                                    } else if (m->op == 3) {
                                        if (testCardDrawBanner(0x80, 0xF0, (s32)testCardBuffer, (u8 *)&testCardStats[m->sel]) != 0) {
                                            heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                            testCardBuffer = NULL;
                                            m->flags &= ~2;
                                            m->result = 0;
                                        }
                                    } else {
                                        for (n = 0; testCardDrawIcon(n * 64 + 64, 0xF0, n, (s32)testCardBuffer, &testCardStats[m->sel]) == 0; n++) {
                                        }
                                    }
                                } else if (--m->timer < 0) {
                                    m->flags &= ~2;
                                    m->result = 0;
                                    m->sel = 0;
                                    m->step = 1;
                                }
                            } else if (--m->timer < 0) {
                                m->timer = 60;
                                switch (m->op) {
                                case 0:
                                    if (hostLoadFile(testCardStats[m->sel].fileName, &testCardBuffer, (u32 *) &size) != 0) {
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcOpenMsg(m->chan, testCardStats[m->sel].fileName, (size + 0x1FFF) / 0x2000) != 0) {
                                        m->result = 2;
                                        heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                        testCardBuffer = NULL;
                                        break;
                                    }
                                    if (mcWrite(m->chan, (s32) testCardBuffer, (size + 0x1FFF) / 0x2000, 0, 2) != 0) {
                                        m->result = 2;
                                    } else {
                                        m->result = 1;
                                    }
                                    heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                    testCardBuffer = NULL;
                                    mcClose(m->chan);
                                    break;
                                case 1:
                                    if (mcOpenMsg(m->chan, testCardStats[m->sel].fileName, testCardStats[m->sel].length / 0x2000) != 0) {
                                        m->result = 2;
                                        break;
                                    }
                                    testCardBuffer = (void *)heapAlloc((Blk **) mainHeap, testCardStats[m->sel].length);
                                    if (testCardBuffer == NULL) {
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcRead(m->chan, (s32) testCardBuffer, testCardStats[m->sel].length / 0x2000, 0, 2) != 0) {
                                        heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                        testCardBuffer = NULL;
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (hostSaveFile((u8 *) testCardStats[m->sel].fileName, NULL, 0, 0) == 0) {
                                        hostSaveFile(NULL, testCardBuffer, testCardStats[m->sel].length, 1);
                                        hostSaveFile(NULL, NULL, 0, 4);
                                        m->result = 1;
                                    } else {
                                        m->result = 2;
                                    }
                                    heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                    testCardBuffer = NULL;
                                    mcClose(m->chan);
                                    break;
                                case 2:
                                    if (mcDelete(m->chan, testCardStats[m->sel].fileName) == 0) {
                                        m->result = 1;
                                    } else {
                                        m->result = 2;
                                    }
                                    mcCheckMsg(m->chan);
                                    break;
                                case 3:
                                case 4:
                                    if (mcOpenMsg(m->chan, testCardStats[m->sel].fileName, testCardStats[m->sel].length / 0x2000) != 0) {
                                        m->result = 2;
                                        mcGetError(m->chan);
                                        break;
                                    }
                                    testCardBuffer = (void *)heapAlloc((Blk **) mainHeap, testCardStats[m->sel].length);
                                    if (testCardBuffer == NULL) {
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    if (mcRead(m->chan, (s32) testCardBuffer, testCardStats[m->sel].length / 0x2000, 0, 2) != 0) {
                                        heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                        testCardBuffer = NULL;
                                        mcClose(m->chan);
                                        m->result = 2;
                                        break;
                                    }
                                    mcClose(m->chan);
                                    m->result = 1;
                                    break;
                                }
                            }
                        } else {
                            padAdjustWrapH(&m->confirm, 1, 2);
                            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                                if (m->confirm != 0) {
                                    m->timer = 60;
                                } else {
                                    m->flags &= ~2;
                                    m->step--;
                                }
                            } else if (padClearFlagOnPress(&m->flags, 0x200, 2) != 0) {
                                m->step--;
                            }
                        }
                        break;
                    }
                    break;
                case 1:
                    if (mcGetFree(m->chan, (s32) &m->freeBytes, (s32) &m->freeFiles) == 0) {
                        if (m->flags & 2) {
                            if (m->result != 0) {
                                if (--m->timer < 0) {
                                    m->flags &= ~3;
                                }
                            } else if (--m->timer < 0) {
                                m->timer = 60;
                                if (mcCreateMsg(m->chan, sNewFileName, m->blocks + 1) != 0) {
                                    m->result = 2;
                                    break;
                                }
                                if (mcReadStat(m->chan) != 0) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                testCardBuffer = (void *)heapAlloc((Blk **) mainHeap, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                if (testCardBuffer == NULL) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                memset(testCardBuffer, 0, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                n = mcLoadIconsType((u8 *) &testCardHeader, m->count);
                                m->shortage = mcBuildHeader(m->chan, &testCardHeader, n, testCardBuffer, (m->blocks + 1) * mcGetSectorSize(m->chan));
                                mcFreeTextures();
                                if (m->shortage != 0) {
                                    heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                    testCardBuffer = NULL;
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->shortage = (m->shortage + 0x1FFF) / 0x2000;
                                    m->result = 3;
                                    break;
                                }
                                if (mcWrite(m->chan, (s32) testCardBuffer, m->blocks + 1, 0, 2) != 0) {
                                    heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                    testCardBuffer = NULL;
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                    break;
                                }
                                if (mcWriteStat(m->chan) != 0) {
                                    mcClose(m->chan);
                                    mcDelete(m->chan, sNewFileName);
                                    m->result = 2;
                                } else {
                                    mcClose(m->chan);
                                    m->result = 1;
                                }
                                heapFree((Blk **) mainHeap, (Blk *) ((s32)testCardBuffer));
                                testCardBuffer = NULL;
                            }
                        } else {
                            if (padAll.held & 0x400) {
                                padAdjustClampH(&m->blocks, 1, 0x20);
                            } else if (padAll.held & 0x800) {
                                n = m->count & 3;
                                m->count &= 0xFC;
                                if (padAll.repeat & 1) {
                                    n--;
                                } else if (padAll.repeat & 2) {
                                    n++;
                                }
                                n &= 3;
                                m->count |= n;
                                if (padAll.repeat & 8) {
                                    m->count -= 0x10;
                                } else if (padAll.repeat & 4) {
                                    m->count += 0x10;
                                }
                                if (m->count < 0) {
                                    m->count += 0x30;
                                } else if (m->count >= 0x30) {
                                    m->count -= 0x30;
                                }
                            } else {
                                padAdjustWrapH(&m->sel, 1, 2);
                            }
                            if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                                if (m->sel != 0 && m->freeFiles != 0 && m->freeBytes >= (m->blocks + 1) * 0x2000) {
                                    m->timer = 60;
                                } else {
                                    m->flags &= ~3;
                                }
                            } else {
                                padClearFlagOnPress(&m->flags, 0x200, 1);
                            }
                        }
                    } else {
                        m->flags &= ~1;
                    }
                    break;
                case 2:
                    if (m->flags & 2) {
                        if (m->result != 0) {
                            if (--m->timer < 0) {
                                m->flags &= ~3;
                            }
                        } else if (--m->timer < 0) {
                            if (mcFormatMsg(m->chan) != 0) {
                                m->result = 2;
                            } else {
                                m->result = 1;
                            }
                            m->timer = 60;
                        }
                    } else {
                        padAdjustWrapH(&m->sel, 1, 2);
                        if (padSetFlagOnPress(&m->flags, 0x100, 2) != 0) {
                            if (m->sel != 0) {
                                m->timer = 60;
                            } else {
                                m->flags &= ~3;
                            }
                        } else {
                            padClearFlagOnPress(&m->flags, 0x200, 1);
                        }
                    }
                    break;
                }
            } else {
                CardMenu_SelectMode(m);
                if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                    OSTicksToCalendarTime(OSGetTime(), (OSCalendarTime *) &td);
                    sprintf(sNewFileName, "%04d_%02d_%02d_%02d_%02d_%02d", td.year, td.mon + 1, td.mday, td.hour, td.min, td.sec);
                    m->result = 0;
                    m->sel = 0;
                    m->step = 0;
                    m->count = 0;
                    m->blocks = 0;
                    m->flags &= ~2;
                }
            }
        }
        testMenuDraw((u8 *) m);
        break;
    case 0xF0:
        CardMenu_CloseChan(0);
        CardMenu_CloseChan(1);
        m->state = 0xF1;
    case 0xF1:
        taskDelete(m);
        break;
    }
    return 0;
}

s32 hitMarkTask(S9D098 *arg0, u32 arg1) {
    extern void primAddDisc(void *, s32 *, void *, s32, s32, s32, f32, f32, s32);
    s32 buf[0x22];
    s32 i;
    s32 flags;
    s32 t;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->timer = 0x1C;
        arg0->fadeSpeed = 0x89;
        arg0->alpha = 0xF00;
        if (arg0->flags & 0x400) {
            arg0->shrinkSpeed = arg0->radius / 14.0f;
        }
        arg0->flashTime = 4;
        arg0->state++;
    case 1:
        flags = 0x600;
        switch (arg0->flags & 0xF) {
        case 0: flags |= 0x17; break;
        case 1: flags |= 0x27; break;
        case 2: flags |= 0x37; break;
        case 3: flags |= 0x47; break;
        case 4: flags |= 0x7; break;
        }
        switch (arg0->flags & 0xF0) {
        case 0x00:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 4) | 0xFFFFFF0F;
            break;
        case 0x10:
            buf[0] = 0;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 4) | 0xF;
            break;
        case 0x20:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 4) | 0xFFFFFF0F;
            break;
        case 0x30:
            buf[0] = 0xFF;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 4) | 0xF;
            break;
        case 0x80:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = ((arg0->alpha >> 8) * 0x11111100) | 0xFF;
            break;
        case 0x90:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = ((arg0->alpha >> 8) * 0x11111100) | 0xFF;
            break;
        case 0xA0:
            buf[0] = -0x100;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 8) * 0x11111100;
            break;
        case 0xB0:
            buf[0] = -1;
            for (i = 1; i < 0x22; i++) buf[i] = (arg0->alpha >> 8) * 0x11111100;
            break;
        }
        if (arg0->flags & 0x100) {
            primAddDisc(arg0->pos, buf, arg0->angle, 0x20, 0x20000000, 0, arg0->radius, 0.0f, flags);
        } else if (arg0->flags & 0x200) {
            primAddDisc(arg0->pos, buf, arg0->angle, 0x20, 0, 0, arg0->radius, 0.0f, flags);
        } else {
            primAddDisc(arg0->pos, buf, arg0->angle, 0x20, 0x10000000, 0, arg0->radius, 0.0f, flags);
        }
        if ((arg0->flags & 0x1000) && arg0->flashTime != 0) {
            spriteBeginCentered(0, 0);
            spriteCurFlagsOr(0x46);
            spriteCurSetPos(0x140, 0xF0);
            spriteCurSetSize(0x280, 0x1E0);
            spriteCurSetColor(0xFF);
            spriteCurClear();
        }
        if (pauseState.active == 0) {
            if (arg0->flashTime != 0) {
                arg0->flashTime--;
            }
            arg0->alpha -= arg0->fadeSpeed;
            t = arg0->timer - 1;
            arg0->timer = t;
            if (t <= 0) {
                arg0->state = 0xF0;
            } else if (arg0->timer < 0xE) {
                if (arg0->flags & 0x400) {
                    arg0->radius -= arg0->shrinkSpeed;
                } else {
                    arg0->radius *= 1.07f;
                }
            }
        } else {
            fn_8009E198(1);
        }
        break;
    case 0xF0:
        arg0->state = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

extern s32 hitMarkTask(S9D098 *, u32);
void *hitMarkCreate(s32 arg0, f32 *arg1, f32 *arg2, f32 farg0, f32 farg1, f32 farg2) {
    f32 *p = (f32 *)taskCreate(0xF, hitMarkTask, 0x48);
    if (arg1 != NULL && arg2 != NULL) {
        p[10] = 0.5f * (arg1[0] + arg2[0]);
        p[11] = 0.5f * (arg1[1] + arg2[1]);
        p[12] = 0.5f * (arg1[2] + arg2[2]);
    } else if (arg1 != NULL) {
        p[10] = arg1[0];
        p[11] = arg1[1];
        p[12] = arg1[2];
    } else {
        p[10] = arg2[0];
        p[11] = arg2[1];
        p[12] = arg2[2];
    }
    p[13] = farg0;
    p[14] = farg1;
    p[15] = farg2;
    ((s32 *)p)[0] = 0;
    ((s32 *)p)[1] = arg0;
    taskRun(p);
    return p;
}

s32 fn_8009E198(s32 unused0) {
    return 0;
}

s32 testMovieTask(s32 *arg0, u32 arg1) {
    void *r;

    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[6] = 0xC;
        arg0[0] = arg0[0] + 1;
    case 1:
        if (pauseState.active == 0) {
            if (hvqmGetState() == 5) {
                if (padAll.repeat & 0x40001) {
                    arg0[6] = arg0[6] - 1;
                } else if (padAll.repeat & 0x80002) {
                    arg0[6] = arg0[6] + 1;
                } else if (padAll.pressed & 0x100) {
                    if (movieGetInfo(arg0[6]) != 0) {
                        movieStart(arg0[6], 0);
                    }
                } else if (padAll.pressed & 0x400) {
                    sndRequest(0x203, arg0[6], 0, 0);
                    sndRequest(0x200, arg0[6], 0, 0);
                } else if (padAll.pressed & 0x800) {
                    bgmStop();
                }
            }
            if (arg0[6] < 0xC) {
                arg0[6] = 0xC;
            }
        }
        dbgSetPos(0x10, 0x168, 0);
        dbgPrintf("MOVIE NO : %d\n", arg0[6]);
        r = movieGetInfo(arg0[6]);
        if (r != 0) {
            dbgPrintf("NAME : %s\n", r);
        }
        dbgSetPos(0, 0, 1);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 testMenu(u32 *arg0) {
    s32 *st = &sysWork.result;
    u32 *cnt;
    s32 i;
    u32 tmp;

    switch (*st) {
    case 0:
        sysWork.menuResult = 0;
        testFrameCount = 0;
        pauseInit(0);
        frameInit(0);
        frameLoopBegin();
        drawInit(0x100, 0);
        testInitData();
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = &sysWork.padCount;
        *cnt = 0;
        testFrameWait();
        padUpdate();
        tmp = *arg0 & 0xFF;
        padAdjustWrapH((s32 *) &tmp, 1, 8);
        *arg0 = (*arg0 & ~0xFF) | tmp;
        dbgMoveTo(0x10, 0x10);
        dbgPrintf("SHIBA SELECT\n");
        dbgPrintf("    ");
        switch (*arg0 & 0xFF) {
        case 0: dbgPrintf("NORMAL TEST\n"); break;
        case 1: dbgPrintf("GAME TEST\n"); break;
        case 2: dbgPrintf("FACE EDIT\n"); break;
        case 3: dbgPrintf("SEQ EDIT\n"); break;
        case 4: dbgPrintf("TXG VIEWER\n"); break;
        case 5: dbgPrintf("MEMORY CARD\n"); break;
        case 6: dbgPrintf("MOVIE TEST\n"); break;
        case 7: dbgPrintf("EXIT\n"); break;
        }
        if (padClearFlagOnPress(arg0, 0x1000, 0) != 0) {
            *st = *st + 1;
        }
        taskRunLists(5, 0x19);
        HSD_GObj_RunProcs();
        taskRunLists(0, 5);
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            taskRunLists(5, 0x19);
            HSD_GObj_RunProcs();
            taskRunLists(0, 5);
            *cnt = *cnt - 1;
        }
        break;
    case 2:
        *st = *st + 1;
        break;
    case 3:
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        *arg0 &= ~0x200;
        sysWork.unk50 = 0;
        *st = 0;
        break;
    }
    return sysWork.menuResult;
}

static inline u32 SwapWordBytes(u8 *src) {
    u32 v = *(u32 *)src;
    return (v << 24) | ((v >> 16) & 0xFF00) | (v & 0xFF00) | ((v >> 16) & 0xFF);
}

/* One word of the byte swap test loops in testRun: read as bytes, then as a word. */
#define SWAP_BYTES(dst, src, n) \
    (dst)[n] = ((src)[(n) * 4 + 3] << 24) | ((src)[(n) * 4] << 16) | ((src)[(n) * 4 + 2] << 8) | (src)[(n) * 4 + 1]
#define SWAP_WORD(dst, src, n, v) \
    v = ((u32 *)(src))[n]; \
    (dst)[n] = ((v) << 24) | (((v) >> 16) & 0xFF00) | ((v) & 0xFF00) | (((v) >> 16) & 0xFF)

s32 testRun(s32 arg0) {
    u8 order[4] = { 0x10, 0x20, 0x30, 0x40 };
    char name[0x4C];
    s32 *st;
    SysWork *work;
    s32 *done;
    u8 *a;
    u8 *b;
    u8 *src;
    u32 *dst;
    u32 v;
    u32 start;
    u32 end;
    u32 time;
    s32 i;

    /* Byte swap speed test. Nothing uses the results: the reports were probably compiled out. */
    (void)SwapWordBytes(order);
    a = (u8 *)heapAlloc((Blk **) mainHeap, 0x64000);
    b = (u8 *)heapAlloc((Blk **) mainHeap, 0x64000);
    if (b != 0 && a != 0) {
        src = a;
        start = OSGetTick();
        dst = (u32 *)b;
        for (i = 0x19000; i > 0; i -= 8) {
            SWAP_BYTES(dst, src, 0);
            SWAP_BYTES(dst, src, 1);
            SWAP_BYTES(dst, src, 2);
            SWAP_BYTES(dst, src, 3);
            SWAP_BYTES(dst, src, 4);
            SWAP_BYTES(dst, src, 5);
            SWAP_BYTES(dst, src, 6);
            SWAP_BYTES(dst, src, 7);
            src += 0x20;
            dst += 8;
        }
        end = OSGetTick();
        time = end - start;
        src = a;
        start = OSGetTick();
        dst = (u32 *)b;
        for (i = 0x19000; i > 0; i -= 8) {
            SWAP_WORD(dst, src, 0, v);
            SWAP_WORD(dst, src, 1, v);
            SWAP_WORD(dst, src, 2, v);
            SWAP_WORD(dst, src, 3, v);
            SWAP_WORD(dst, src, 4, v);
            SWAP_WORD(dst, src, 5, v);
            SWAP_WORD(dst, src, 6, v);
            SWAP_WORD(dst, src, 7, v);
            src += 0x20;
            dst += 8;
        }
        end = OSGetTick();
        time = end - start;
    }
    if (a != 0) {
        heapFree((Blk **) mainHeap, (Blk *) ((s32)a));
    }
    if (b != 0) {
        heapFree((Blk **) mainHeap, (Blk *) ((s32)b));
    }
    sprintf(name, "\a\b\x1b\f\n\r\t\v");
    for (i = 0; i < 64; i++) {
        if (name[i] == 0) {
            break;
        }
    }
    testRunMode &= 0xFF;
    testRunMode |= 0x200;
    work = &sysWork;
    work->unk50 = 0;
    st = &work->result;
    *st = 0;
    hostInit();
    do {
        done = &work->menuResult;
        switch (testRunMode & 0x3FF) {
        default: testMenu(&testRunMode); break;
        case 0: testNormal(); break;
        case 1: testGame(); break;
        case 2: testFaceEdit(); break;
        case 3: testSeqEdit(); break;
        case 4: testTxgViewer(); break;
        case 5: testMemoryCard(); break;
        case 6: testMovie(); break;
        case 7:
            work->menuResult = 1;
            *st = -1;
            break;
        }
        testFrameCount++;
    } while (*st != -1 || *done != 1);
    *done = 0;
    hostExit();
    return *done;
}

static s32 testFirstInit = 1;

void testInitData(void) {
    if (testFirstInit != 0) {
        testCamCallback(0, 0, 0);
        testMtxCallback(0, 0);
        testJointCallback(0, 0);
        testModelCallback(0, 0);
        testFirstInit = 0;
    }
    objListClear();
}

void testZListProc(HSD_GObj *unused0) {
    if (padAll.held & 0x800) {
        if (padAll.pressed & 1) {
            zlistSetMode(1, 1);
        }
        if (padAll.pressed & 2) {
            zlistSetMode(0, 0);
        }
    }
}

void testDrawCross(f32 *p, u32 c0, u32 c1, f32 d) {
    void GXLoadPosMtxImm(void *, u32);
    f32 sp30[12];

    HSD_ClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    HSD_StateInitTev();
    HSD_SetupRenderMode(0x48000002);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp30);
    GXLoadPosMtxImm(sp30, 0);
    HSD_StateSetLineWidth(6, 5);
    GXBegin(0xA8, 0, 6);
    GXPosition3f32_(p[0] + d, p[1], p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0] - d, p[1], p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1] + d, p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1] - d, p[2]); GXColor1u32_(c0);
    GXPosition3f32_(p[0], p[1], p[2] + d); GXColor1u32_(c1);
    GXPosition3f32_(p[0], p[1], p[2] - d); GXColor1u32_(c1);
}

void testDrawInterest(HSD_GObj *gobj, u32 pass) {
    Vec pos;
    HSD_CObj *temp_r3;
    HSD_WObj *p;

    temp_r3 = HSD_CObjGetCurrent();
    if ((pass == 0U) && (temp_r3 != NULL) && ((p = HSD_CObjGetInterestWObj(temp_r3)) != NULL)) {
        HSD_WObjGetPosition(p, &pos);
        testDrawCross(&pos.x, -0x80, 0xFF000080, 1.0f);
    }
}

void testCamFreeData(void *data) {
    HSD_ObjFree(&testCamAllocData, data);
}

void testMtxFreeData(void *data) {
    HSD_ObjFree(&testMtxAllocData, data);
}

void testJointFreeData(void *data) {
    HSD_ObjFree(&testJointAllocData, data);
}

void testModelFreeData(void *data) {
    u32 *p = data;
    u32 v = *(u32 *)((u8 *)p + 0x18);
    if (v != 0U) {
        OSFreeToHeap(__OSCurrHeap, (void *) v);
    }
    HSD_ObjFree(&testModelAllocData, p);
}

void *testCamCallback(u8 arg0, HSD_GObj *arg1, s32 arg2) {
    u16 *var_r31;
    f32 z;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(&testCamAllocData, 0x24, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = HSD_ObjAlloc(&testCamAllocData);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = 0.0f;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = 50.0f;
            *(s32 *)(var_r31 + 16) = arg2;
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(&testCamAllocData);
        if (var_r31 != 0) {
            var_r31[3] = 0;
            var_r31[1] = 0;
            var_r31[0] = 0;
            z = 0.0f;
            *(f32 *)(var_r31 + 4) = z;
            *(f32 *)(var_r31 + 6) = z;
            *(f32 *)(var_r31 + 8) = 50.0f;
            *(s32 *)(var_r31 + 16) = arg2;
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 0, testCamFreeData, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *testMtxCallback(u8 arg0, HSD_GObj *arg1) {
    f32 *var_r31;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(&testMtxAllocData, 0x78, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = HSD_ObjAlloc(&testMtxAllocData);
        if (var_r31 != 0) {
            var_r31[0] = var_r31[1] = var_r31[2] = 0.0f;
            var_r31[3] = var_r31[4] = var_r31[5] = 0.0f;
            mtxIdentity(var_r31 + 6);
            mtxIdentity(var_r31 + 18);
        }
        break;
    case 5:
        var_r31 = HSD_ObjAlloc(&testMtxAllocData);
        if (var_r31 != 0) {
            var_r31[0] = var_r31[1] = var_r31[2] = 0.0f;
            var_r31[3] = var_r31[4] = var_r31[5] = 0.0f;
            mtxIdentity(var_r31 + 6);
            mtxIdentity(var_r31 + 18);
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 1, testMtxFreeData, var_r31);
            }
        }
        break;
    }
    return var_r31;
}

void *testJointCallback(u8 arg0, HSD_GObj *arg1) {
    u8 *var_r31;
    u16 *var_r30;
    s32 pad[2];
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(&testJointAllocData, 0x10, 4);
        var_r30 = 0;
        break;
    case 4:
        var_r30 = HSD_ObjAlloc(&testJointAllocData);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = arg1->hsd_obj;
            }
            if (var_r31 != 0) {
                jobjCountReset();
                jobjCountTree((HSD_JObj *) var_r31, 0xFF);
                var_r30[4] = (s16)jobjCountGet(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
        }
        break;
    case 5:
        var_r30 = HSD_ObjAlloc(&testJointAllocData);
        if (var_r30 != 0) {
            var_r30[1] = 0;
            var_r30[0] = 0;
            var_r30[3] = 0;
            var_r30[2] = 0;
            if (arg1 != 0) {
                var_r31 = arg1->hsd_obj;
            }
            if (var_r31 != 0) {
                jobjCountReset();
                jobjCountTree((HSD_JObj *) var_r31, 0xFF);
                var_r30[4] = (s16)jobjCountGet(0);
                *(u8 **)(var_r30 + 6) = var_r31;
            } else {
                *(u8 **)(var_r30 + 6) = 0;
            }
            if (arg1 != 0) {
                GObj_InitUserData(arg1, 2, testJointFreeData, var_r30);
            }
        }
        break;
    }
    return var_r30;
}

s32 testModelCallback(u8 arg0, HSD_GObj *arg1) {
    extern void testModelInitData(HSD_GObj *, s32);
    s32 var_r31;
    switch (arg0) {
    case 0:
        HSD_ObjAllocInit(&testModelAllocData, 0x1C, 4);
        var_r31 = 0;
        break;
    case 4:
        var_r31 = (s32) (HSD_ObjAlloc(&testModelAllocData));
        if (var_r31 != 0) {
            testModelInitData(arg1, var_r31);
        }
        break;
    case 5:
        var_r31 = (s32) (HSD_ObjAlloc(&testModelAllocData));
        if (var_r31 != 0) {
            testModelInitData(arg1, var_r31);
            if (arg1 != 0U) {
                GObj_InitUserData(arg1, 3, testModelFreeData, (void *) var_r31);
            }
        }
        break;
    }
    return var_r31;
}

s32 testNormal(void) {
    s32 *st = &sysWork.result;
    u32 *cnt;
    s32 i;
    s32 pad;

    switch (*st) {
    case 0:
        testFrameCount = 0;
        sysWork.menuResult = 0;
        drawInit(0x100, 0);
        mcRunStartup(0);
        fn_800C9A68();
        testNormalInit();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *st = *st + 1;
        testFrameStart();
        break;
    case 1:
        cnt = &sysWork.padCount;
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        if (padAll.held & 0x10) {
            if (padAll.pressed & 0x200) {
                mcStartLoad(0);
            } else if (padAll.pressed & 0x400) {
                mcStartSave(0);
            }
        }
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        testCubeCallback(0xE);
        testGridCallback(0xE, 0);
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        sysWork.menuResult = 1;
        break;
    }
    pad = 0;
    return sysWork.menuResult;
}

/* Load a texture file and register it under an id. */
static inline s32 loadTexFile(char *name, s32 id) {
    s32 tex = txgLoad((s32)name, 0x800);
    texIdAdd(tex, id);
    return tex;
}

static void testLoadTextures(void) {
    loadTexFile("cmn/0010.txg", 0x4000);
    loadTexFile("particle/rd61.txg", 0x9010);
    loadTexFile("particle/hal_sml.txg", 0x9011);
    loadTexFile("2d/default.txg", 0x9000);
    loadTexFile("2d/tes10.txg", 0x9001);
    loadTexFile("game/0100.txg", 0x9002);
}

void testNormalInit(void) {
    HSD_GObj *h;
    s32 flags;

    testCubeCallback(0);
    testGridCallback(0, 0xFF0080);
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    testCamSel = 1;
    testCamCount = 0;
    testCamCreate(0x100001, 0);
    testCamCreate(0x100002, 1);
    testCamCreate(0x100004, 2);
    testCamCreate(0x100008, 0);
    testCamCreate(0x100001, 0x10);
    flags = (testCamAddCount(0) << 8) & 0xFFFF00;
    testCamCreate(0x100002, flags | 0x80000000 | 0x11);
    testCamCreate(0x100004, flags | 0x80000000 | 0x12);
    testCamCreate(0x100008, flags | 0x80000000 | 0x13);
    testCamCreate(0x100001, 0xF0);
    flags = (testCamAddCount(0) << 8) & 0xFFFF00;
    testCamCreate(0x100001, flags | 0x80000000 | 0xF1);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    testLightCreate(0, 0x80);
    testLightCreate(1, 0x80);
    testLightCreate(2, 0x80);
    testLightCreate(3, 0x80);
    testLightLoad(0, (s32) "stg/001/0000.dat", 0x80);
    testModelLoad(0x14, (s32) "stg/001/0000.dat", 0);
    testLoadTextures();
    *taskCreate(0xF, testPrimTask, 8) = 0;
    *taskCreate(0xF, testTextTask, 8) = 0;
    *taskCreate(0xF, testFadeTask, 0x38) = 0;
}

s32 testGame(void) {
    static const GXColor clear = { 0, 0, 0, 0xFF };
    s32 pad[4];
    s32 *state = &sysWork.result;
    switch (*state) {
    case 0: {
        s32 t;
        drawInit(0x100, 0);
        optionData.roundTime = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *state = 0;
        gameWork.stage = dbgOptions[0x19];
        fightCreate(0);
        chrCreate(0, dbgOptions[0x27], dbgOptions[0x1B], dbgOptions[0x1F], dbgOptions[6], dbgOptions[0x23], 0);
        chrCreate(1, dbgOptions[0x28], dbgOptions[0x1C], dbgOptions[0x20], dbgOptions[7], dbgOptions[0x24], 0);
        chrCreate(2, dbgOptions[0x29], dbgOptions[0x1D], dbgOptions[0x21], dbgOptions[8], dbgOptions[0x25], 0);
        chrCreate(3, dbgOptions[0x2A], dbgOptions[0x1E], dbgOptions[0x22], dbgOptions[9], dbgOptions[0x26], 0);
        gameApplyOptions(&optionData);
        gameApplyDebugMenu((u8 *)dbgOptions);
        fn_800C9A68();
        testGameInit();
        testFrameCount = 0;
        sysWork.menuResult = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        t = *state;
        *state = t + 1;
        testFrameStart(t);
        break;
    }
    case 1: {
        u32 *cnt;
        frameWait();
        frameRender();
        *(cnt = &sysWork.padCount) = 0;
        fn_800BBB48(0);
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *state = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = (u8)HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(0);
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *state = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    }
    case -1: {
        s32 i;
        HSD_VIData.current.vi.clear_clr = clear;
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList((u8)i);
            i -= 1;
        } while (i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        sysWork.menuResult = 1;
        break;
    }
    }
    return sysWork.menuResult;
}

void testGameInit(void) {
    extern void testBoneMenuTask(void);
    extern void testBoneTask(void);
    s32 buf[6];
    HSD_GObj *h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, testBoneTask, 0x28);
    *p = 0;
    p = taskCreate(0xF, testFadeTask, 0x38);
    *p = 0;
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
}

s32 testTxgViewer(void) {
    s32 *st = &sysWork.result;
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        testFrameCount = 0;
        sysWork.menuResult = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0xF, testTxgTask, 0x38) = 0;
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = &sysWork.padCount;
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        fn_800A5C18();
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        sysWork.menuResult = 1;
        break;
    }
    return sysWork.menuResult;
}

s32 testMemoryCard(void) {
    extern void testCardTask(void);
    s32 *st = &sysWork.result;
    u32 *cnt;
    s32 i;

    switch (*st) {
    case 0:
        testFrameCount = 0;
        sysWork.menuResult = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0xF, testCardTask, 0xA8) = 0;
        testFrameStart();
        *st = *st + 1;
        break;
    case 1:
        cnt = &sysWork.padCount;
        *cnt = 0;
        testFrameWait();
        sysCheckReset();
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        sysWork.menuResult = 1;
        break;
    }
    return sysWork.menuResult;
}

s32 testMovie(void) {
    extern void OSCheckActiveThreads(void);
    s32 *st = &sysWork.result;
    s32 i;

    switch (*st) {
    case 0:
        testFrameCount = 0;
        sysWork.menuResult = 0;
        drawInit(0x100, 0);
        fn_800C9A68();
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        *taskCreate(0x13, testMovieTask, 0x38) = 0;
        testFrameStart();
        OSCheckActiveThreads();
        *st = *st + 1;
        break;
    case 1:
        frameWait();
        sysWork.padCount = 0;
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
        break;
    case -1:
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        sysWork.menuResult = 1;
        break;
    }
    return sysWork.menuResult;
}

typedef struct { f32 x, y, z, w; } QuatA0128;
static inline void quatCopy(QuatA0128 *dst, QuatA0128 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void faceEditDraw(u8 *arg0) {
    typedef struct Menu_800A0128 {
        u8 pad0[8];
        s16 x, y;
        u8 padC[4];
        s32 mode;
        u32 flags;
        s32 kind;
        s32 frame;
        s32 joint;
        u8 pad24[0x10];
        s32 unk34;
        s32 loadNo;
        u8 pad3C[0x18];
        s32 msgTime;
        u8 pad58[0xC];
        s32 moveTo;
        u8 pad68[0xC];
        f32 motTime, motFrame, speed, boneValue;
    } Menu_800A0128;
    Menu_800A0128 *m = (Menu_800A0128 *)arg0;
    u8 *o = (u8 *) gameWork.chrs[0]->model;
    u8 *e;
    s32 i;
    f32 v[4];

    dbgSetPos(m->x, m->y, 0);
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgPrintf("FACE EDIT\n\n");
    if (m->flags & 1) {
        switch (m->mode) {
        case 0:
            if (m->flags & 0x200) {
                dbgPrintf("EDIT : %d  MOVE %d\n", m->frame, m->moveTo);
                if (m->flags & 0x8000) {
                    dbgPrintf("MOVE %d <-> %d\n", m->moveTo, m->frame);
                } else if (m->flags & 0x4000) {
                    dbgPrintf("TMP SAVE\n");
                } else if (m->flags & 0x400) {
                    dbgPrintf("BUFF SAVE\n");
                } else if (m->flags & 0x1800) {
                    dbgPrintf("MOT PLAY : %f(%f)\n", m->motTime, m->motFrame);
                } else {
                    dbgPrintf("MOT FRAME : %f ", m->motFrame);
                    dbgPrintf("SPEED : %f\n", m->speed);
                }
                dbgPrintf("\n");
                dbgPrintf("R1 + Y : MOVE EXEC\n");
                dbgPrintf("   + A : MOVE NUM\n");
                dbgPrintf(" Z + Y : TMP SAVE\n");
                dbgPrintf("     Y : BUFF SAVE\n");
                dbgPrintf("     A : PLAY\n");
                dbgPrintf("     X : CONTINU PLAY\n");
            } else {
                if (m->kind == 0) {
                    dbgPrintf("BONE : %d(%f)\n", m->joint + 0x5A, 10.0f * m->boneValue);
                } else {
                    dbgPrintf("BONE : %d(%f)\n", m->joint + 0x5A, m->boneValue);
                }
                e = (u8 *) &((Model *) o)->joints[m->joint + 0x5A];
                if ((m->flags & 0x400) || m->msgTime != 0) {
                    dbgDrawAxes(0, jobjGetMtx(((ModelJoint *) e)->jobj), 1.5f);
                    if (m->msgTime != 0) {
                        m->msgTime--;
                    }
                }
                if (m->flags & 2) {
                    switch (m->kind) {
                    case 0:
                        dbgPrintf("ROTAT\n");
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 0x24));
                        axisToRot(&sysWork.workVec[0].x, (f32 *) (e + 0x24));
                        dbgPrintf("ROT X : %f\n", sysWork.workVec[0].x);
                        dbgPrintf("ROT Y : %f\n", sysWork.workVec[0].y);
                        dbgPrintf("ROT Z : %f\n", sysWork.workVec[0].w);
                        break;
                    case 1:
                        dbgPrintf("TRANS\n");
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 4));
                        break;
                    case 2:
                        dbgPrintf("SCALE\n");
                        quatCopy((QuatA0128 *)&v, (QuatA0128 *)(e + 0x14));
                        break;
                    }
                    if (m->kind == 0) {
                        dbgDrawAxes(0, jobjGetMtx(((ModelJoint *) e)->jobj), 1.5f);
                    } else {
                        dbgPrintf("X : %f\n", v[0]);
                        dbgPrintf("Y : %f\n", v[1]);
                        dbgPrintf("Z : %f\n", v[2]);
                    }
                } else {
                    for (i = 0; i < 3; i++) {
                        if (m->kind == i) {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        }
                        switch (i) {
                        case 0: dbgPrintf("ROTAT\n"); break;
                        case 1: dbgPrintf("TRANS\n"); break;
                        case 2: dbgPrintf("SCALE\n"); break;
                        }
                    }
                }
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                dbgPrintf("\n");
                if (m->flags & 2) {
                    dbgPrintf("    DSP ");
                } else {
                    dbgPrintf("X : DSP ");
                }
                if (m->flags & 0x400) {
                    dbgPrintf("LOCK\n");
                } else {
                    dbgPrintf("\n");
                }
                if (m->flags & 2) {
                    dbgPrintf("    XYZ ");
                } else {
                    dbgPrintf("Y : XYZ ");
                }
                if (m->flags & 0x800) {
                    dbgPrintf("LOCK\n");
                } else {
                    dbgPrintf("\n");
                }
            }
            break;
        case 1:
            dbgPrintf("LOAD : %d\n", m->loadNo);
            dbgPrintf("       ");
            if (m->flags & 2) {
                if (m->unk34 != 0) {
                    if (sysWork.frame & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("YES\n");
                    dbgPrintf("FILE LOAD\n");
                } else {
                    if (sysWork.frame & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("NO \n");
                }
            } else if (m->unk34 != 0) {
                if (sysWork.frame & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf("YES\n");
            } else {
                if (sysWork.frame & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf("NO\n");
            }
            break;
        case 2:
            dbgPrintf("SAVE : ");
            if (m->flags & 2) {
                if (m->unk34 != 0) {
                    if (sysWork.frame & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("YES\n");
                    dbgPrintf("FILE SAVE\n");
                } else {
                    if (sysWork.frame & 8) {
                        dbgSetColor(0xFF, 0, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("NO\n");
                }
            } else if (m->unk34 != 0) {
                if (sysWork.frame & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf("YES\n");
            } else {
                if (sysWork.frame & 8) {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                dbgPrintf("NO\n");
            }
            break;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (m->mode == i && (sysWork.frame & 8)) {
                dbgSetColor(0xFF, 0xFF, 0, 0xFF);
            } else {
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            switch (i) {
            case 0: dbgPrintf("EDIT\n"); break;
            case 1: dbgPrintf("LOAD\n"); break;
            case 2: dbgPrintf("SAVE\n"); break;
            case 3: dbgPrintf("EXIT\n"); break;
            }
        }
    }
    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    dbgSetPos(0, 0, 1);
}

/* Uses the work area by member; the byte view comes back after the function. */
void faceEditUpdate(void *arg0) {
    typedef struct {
        f32 rot[4];
        f32 pos[4];
        f32 scale[4];
    } JointPose;
    typedef struct {
        u8 pad0[0x10];
        s32 mode;
        u32 flags;
        s32 kind;
        s32 frame;
        s32 joint;
        u8 pad24[0x10];
        s32 unk34;
        s32 loadNo;
        u8 pad3C[0x18];
        s32 msgTime;
        u8 pad58[0xC];
        s32 moveTo;
        u8 pad68[0xC];
        f32 motTime, motFrame, speed, boneValue;
        JointPose *poses;
        JointPose *cur;
    } PoseEditor;
    PoseEditor *m = arg0;
    Chr *chr = gameWork.chrs[0];
    JointPose *poses = m->poses;
    u8 *obj = (u8 *) chr->model;
    JointPose tmp[13];
    JointPose *file;
    char path[0x100];
    JointPose *out;
    s32 costume;
    s32 both;
    int i, j;
    f32 left;

    switch (m->mode) {
    case 0:
        if (padToggleFlagOnPress(&m->flags, 0x40, 0x200) != 0) {
            m->msgTime = 0;
            m->flags &= ~0x3C00;
            if (!(m->flags & 0x200)) {
                for (i = 0; i < 13; i++) {
                    poseToJoint(&((Model *) obj)->joints[i + 0x5A], &m->cur[i]);
                }
            }
        }
        if (m->flags & 0x200) {
            if (!(padAll.held & 0xC10) && !(m->flags & 0xC400)) {
                if (padAdjustWrapH(&m->frame, 1, 0x10) != 0) {
                    m->motTime = 0.0f;
                }
            }
            if (!(padAll.held & 0x20)) {
                if (padToggleFlagOnPress(&m->flags, 0x400, 0x1000) != 0) {
                    m->motTime = 0.0f;
                }
            }
            if (m->flags & 0x8000) {
                if (m->msgTime == 0 && poses != NULL) {
                    for (i = 0; i < 13; i++) {
                        poseCopy(&tmp[i], &poses[i + m->moveTo * 13]);
                    }
                    for (i = 0; i < 13; i++) {
                        poseCopy(&poses[i + m->moveTo * 13], &poses[i + m->frame * 13]);
                    }
                    for (i = 0; i < 13; i++) {
                        poseCopy(&poses[i + m->frame * 13], &tmp[i]);
                    }
                }
                if (++m->msgTime > 20) {
                    m->flags &= ~0x8000;
                }
            } else if (m->flags & 0x4000) {
                if (m->msgTime == 0) {
                    for (i = 0; i < 13; i++) {
                        poseFromJoint(&m->cur[i], (u8 *) &((Model *) obj)->joints[i + 0x5A]);
                    }
                }
                if (++m->msgTime > 20) {
                    m->flags &= ~0x4000;
                }
            } else if (m->flags & 0x1C00) {
                if (m->flags & 0x400) {
                    if (m->msgTime == 0 && poses != NULL) {
                        for (i = 0; i < 13; i++) {
                            poses[i + m->frame * 13] = m->cur[i];
                        }
                    }
                    if (++m->msgTime > 20) {
                        m->flags &= ~0x400;
                    }
                } else if (m->motTime >= 0.0f) {
                    if (boneCountUp(&m->motTime, m->motFrame, m->speed) != 0) {
                        if (poses != NULL) {
                            for (i = 0; i < 13; i++) {
                                poseToJoint(&((Model *) obj)->joints[i + 0x5A], &poses[i + m->frame * 13]);
                            }
                        }
                        m->motTime = -1.0f;
                    } else {
                        left = m->motFrame - m->motTime;
                        if (poses != NULL) {
                            for (i = 0; i < 13; i++) {
                                poseBlendJoint((f32 *) (&((Model *) obj)->joints[i + 0x5A]), (f32 *) (&poses[i + m->frame * 13]), left);
                            }
                        }
                    }
                } else if (m->flags & 0x1000) {
                    m->frame++;
                    if (m->frame >= 16) {
                        m->frame = 0;
                    }
                    m->motTime = 0.0f;
                } else {
                    m->flags &= ~0x800;
                }
            } else if (padAll.held & 0x20) {
                if (padSetFlagOnPress(&m->flags, 0x800, 0x8000) != 0) {
                    m->msgTime = 0;
                }
                if (padAll.pressed & 0x100) {
                    m->moveTo = m->frame;
                }
            } else if (!(m->flags & 0x1000)) {
                if (padSetFlagOnPress(&m->flags, 0x100, 0x800) != 0) {
                    m->motTime = 0.0f;
                }
                if (padAll.held & 0x10) {
                    if (!(m->flags & 0x800)) {
                        if (padAll.repeat & 1) {
                            m->motFrame -= 1.0f;
                            if (m->motFrame <= 1.0f) {
                                m->motFrame = 1.0f;
                            }
                        } else if (padAll.repeat & 2) {
                            m->motFrame += 1.0f;
                        }
                        if (padAll.repeat & 8) {
                            m->speed += 0.1f;
                        } else if (padAll.repeat & 4) {
                            m->speed -= 0.1f;
                            if (m->speed <= 0.1f) {
                                m->speed = 0.1f;
                            }
                        }
                        if (padSetFlagOnPress(&m->flags, 0x800, 0x4000) != 0) {
                            m->msgTime = 0;
                        }
                    }
                } else if (padSetFlagOnPress(&m->flags, 0x800, 0x400) != 0) {
                    m->msgTime = 0;
                }
            }
            padClearFlagOnPress(&m->flags, 0x200, 1);
        } else {
            if (!(padAll.held & 0xC10)) {
                if (padAdjustWrapH(&m->joint, 1, 13) != 0) {
                    m->msgTime = 20;
                }
                both = 0;
            } else if (m->flags & 0x800) {
                both = 1;
            } else {
                both = 0;
            }
            if (m->flags & 2) {
                u8 *e = (u8 *) &((Model *) obj)->joints[m->joint + 0x5A];
                if (!(padAll.held & 0xC10)) {
                    if (padAll.repeat & 8) {
                        m->boneValue += 0.01f;
                    } else if (padAll.repeat & 4) {
                        m->boneValue -= 0.01f;
                    }
                    if (m->boneValue < 0.01f) {
                        m->boneValue = 0.01f;
                    }
                }
                switch (m->kind) {
                case 0:
                    axisToRot(&sysWork.workVec[0].x, (f32 *) (e + 0x24));
                    if (padAll.held & 0x400) {
                        if (padAll.held & 1) {
                            if (m->flags & 0x1000) {
                                if (padAll.repeat & 1) {
                                    sysWork.workVec[0].x += 10.0f * m->boneValue;
                                }
                                if (m->flags & 0x2000) {
                                    if (sysWork.workVec[0].x >= 0.1f) {
                                        if (testSavedRotY < 0.0f) {
                                            sysWork.workVec[0].y = 180.0f + testSavedRotY;
                                        } else {
                                            sysWork.workVec[0].y = testSavedRotY - 180.0f;
                                        }
                                        m->flags &= ~0x2000;
                                    }
                                }
                            } else {
                                if (padAll.repeat & 1) {
                                    sysWork.workVec[0].x -= 10.0f * m->boneValue;
                                }
                                if (sysWork.workVec[0].x < 0.0f) {
                                    testSavedRotY = sysWork.workVec[0].y;
                                    m->flags |= 0x3000;
                                    sysWork.workVec[0].x = 0.0f;
                                }
                            }
                        } else {
                            if (padAll.repeat & 2) {
                                sysWork.workVec[0].x += 10.0f * m->boneValue;
                            }
                            m->flags &= ~0x3000;
                        }
                        if (sysWork.workVec[0].x > 90.0f) {
                            sysWork.workVec[0].x = 90.0f;
                        }
                    }
                    if (padAll.held & 0x800) {
                        if (padAll.repeat & 1) {
                            sysWork.workVec[0].y -= 10.0f * m->boneValue;
                        } else if (padAll.repeat & 2) {
                            sysWork.workVec[0].y += 10.0f * m->boneValue;
                        }
                        if (sysWork.workVec[0].y <= -180.0f) {
                            sysWork.workVec[0].y += 360.0f;
                        }
                        if (sysWork.workVec[0].y > 180.0f) {
                            sysWork.workVec[0].y -= -360.0f;
                        }
                    }
                    if (padAll.held & 0x10) {
                        if (padAll.repeat & 1) {
                            sysWork.workVec[0].w -= 10.0f * m->boneValue;
                        } else if (padAll.repeat & 2) {
                            sysWork.workVec[0].w += 10.0f * m->boneValue;
                        }
                        if (sysWork.workVec[0].w <= -180.0f) {
                            sysWork.workVec[0].w += 360.0f;
                        }
                        if (sysWork.workVec[0].w > 180.0f) {
                            sysWork.workVec[0].w -= -360.0f;
                        }
                    }
                    rotToAxis((f32 *)(e + 0x24), &sysWork.workVec[0].x);
                    break;
                case 1:
                    if ((padAll.held & 0x400) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 4) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 4) += m->boneValue;
                        }
                    }
                    if ((padAll.held & 0x800) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 8) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 8) += m->boneValue;
                        }
                    }
                    if ((padAll.held & 0x10) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 0xC) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 0xC) += m->boneValue;
                        }
                    }
                    break;
                case 2:
                    if ((padAll.held & 0x400) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 0x14) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 0x14) += m->boneValue;
                        }
                    }
                    if ((padAll.held & 0x800) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 0x18) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 0x18) += m->boneValue;
                        }
                    }
                    if ((padAll.held & 0x10) || both != 0) {
                        if (padAll.repeat & 1) {
                            *(f32 *)(e + 0x1C) -= m->boneValue;
                        } else if (padAll.repeat & 2) {
                            *(f32 *)(e + 0x1C) += m->boneValue;
                        }
                    }
                    break;
                }
                padClearFlagOnPress(&m->flags, 0x200, 2);
            } else {
                padAdjustWrapV(&m->kind, 1, 3);
                padToggleFlagOnPress(&m->flags, 0x400, 0x400);
                padToggleFlagOnPress(&m->flags, 0x800, 0x800);
                padToggleFlagOnPress(&m->flags, 0x100, 2);
                padClearFlagOnPress(&m->flags, 0x200, 1);
            }
            for (i = 0; i < 13; i++) {
                poseFromJoint(&m->cur[i], (u8 *) &((Model *) obj)->joints[i + 0x5A]);
            }
        }
        break;
    case 1:
        if (m->flags & 2) {
            if (m->unk34 != 0) {
                if (chr->form != 0) {
                    costume = 10;
                } else {
                    costume = 0;
                }
                switch (chr->type) {
                case 0:
                case 5:
                default: sprintf(path, "edit/chr/cmn/face%01d%02d.bin", chr->body, costume); break;
                case 1: sprintf(path, "edit/chr/ali/face%01d%02d.bin", chr->body, costume); break;
                case 2: sprintf(path, "edit/chr/bak/face%01d%02d.bin", chr->body, costume); break;
                case 3: sprintf(path, "edit/chr/bus/face%01d%02d.bin", chr->body, costume); break;
                case 4: sprintf(path, "edit/chr/chr/face%01d%02d.bin", chr->body, costume); break;
                case 6: sprintf(path, "edit/chr/gad/face%01d%02d.bin", chr->body, costume); break;
                case 7: sprintf(path, "edit/chr/gan/face%01d%02d.bin", chr->body, costume); break;
                case 8: sprintf(path, "edit/chr/jen/face%01d%02d.bin", chr->body, costume); break;
                case 9: sprintf(path, "edit/chr/koh/face%01d%02d.bin", chr->body, costume); break;
                case 10: sprintf(path, "edit/chr/lon/face%01d%02d.bin", chr->body, costume); break;
                case 11: sprintf(path, "edit/chr/mar/face%01d%02d.bin", chr->body, costume); break;
                case 12: sprintf(path, "edit/chr/she/face%01d%02d.bin", chr->body, costume); break;
                case 13: sprintf(path, "edit/chr/stu/face%01d%02d.bin", chr->body, costume); break;
                case 14: sprintf(path, "edit/chr/uli/face%01d%02d.bin", chr->body, costume); break;
                case 15: sprintf(path, "edit/chr/ura/face%01d%02d.bin", chr->body, costume); break;
                case 16: sprintf(path, "edit/chr/xio/face%01d%02d.bin", chr->body, costume); break;
                case 17: sprintf(path, "edit/chr/yug/face%01d%02d.bin", chr->body, costume); break;
                }
                if (hostLoadFile(path, (void **)&file, NULL) == 0) {
                    for (j = 0; j < 16; j++) {
                        for (i = 0; i < 13; i++) {
                            poses[i + j * 13] = file[i + j * 13];
                        }
                    }
                    heapFree((Blk **) mainHeap, (Blk *) ((s32)file));
                }
            } else {
                m->flags &= ~1;
            }
            m->flags &= ~2;
        } else {
            padAdjustWrapH(&m->unk34, 1, 2);
            if (chr->form != 0) {
                m->loadNo = 10;
            } else {
                m->loadNo = 0;
            }
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            padClearFlagOnPress(&m->flags, 0x200, 1);
        }
        break;
    case 2:
        if (m->flags & 2) {
            if (m->unk34 != 0) {
                s32 costume;
                char *buf;
                char *line;
                if (chr->form != 0) {
                    costume = 10;
                } else {
                    costume = 0;
                }
                buf = (char *)heapAlloc((Blk **) mainHeap, 0xA000);
                line = (char *)heapAlloc((Blk **) mainHeap, 0x100);
                if (buf != NULL && line != NULL) {
                    switch (chr->type) {
                    case 0:
                    case 5:
                    default: sprintf(buf, "edit/chr/cmn/face%01d%02d.bin", chr->body, costume); break;
                    case 1: sprintf(buf, "edit/chr/ali/face%01d%02d.bin", chr->body, costume); break;
                    case 2: sprintf(buf, "edit/chr/bak/face%01d%02d.bin", chr->body, costume); break;
                    case 3: sprintf(buf, "edit/chr/bus/face%01d%02d.bin", chr->body, costume); break;
                    case 4: sprintf(buf, "edit/chr/chr/face%01d%02d.bin", chr->body, costume); break;
                    case 6: sprintf(buf, "edit/chr/gad/face%01d%02d.bin", chr->body, costume); break;
                    case 7: sprintf(buf, "edit/chr/gan/face%01d%02d.bin", chr->body, costume); break;
                    case 8: sprintf(buf, "edit/chr/jen/face%01d%02d.bin", chr->body, costume); break;
                    case 9: sprintf(buf, "edit/chr/koh/face%01d%02d.bin", chr->body, costume); break;
                    case 10: sprintf(buf, "edit/chr/lon/face%01d%02d.bin", chr->body, costume); break;
                    case 11: sprintf(buf, "edit/chr/mar/face%01d%02d.bin", chr->body, costume); break;
                    case 12: sprintf(buf, "edit/chr/she/face%01d%02d.bin", chr->body, costume); break;
                    case 13: sprintf(buf, "edit/chr/stu/face%01d%02d.bin", chr->body, costume); break;
                    case 14: sprintf(buf, "edit/chr/uli/face%01d%02d.bin", chr->body, costume); break;
                    case 15: sprintf(buf, "edit/chr/ura/face%01d%02d.bin", chr->body, costume); break;
                    case 16: sprintf(buf, "edit/chr/xio/face%01d%02d.bin", chr->body, costume); break;
                    case 17: sprintf(buf, "edit/chr/yug/face%01d%02d.bin", chr->body, costume); break;
                    }
                    if (hostSaveFile((u8 *) buf, NULL, 0, 0) == 0) {
                        out = (JointPose *)heapAlloc((Blk **) mainHeap, 0x2700);
                        for (j = 0; j < 16; j++) {
                            for (i = 0; i < 13; i++) {
                                out[i + j * 13] = poses[i + j * 13];
                            }
                        }
                        hostSaveFile(NULL, out, 0x2700, 1);
                        hostSaveFile(NULL, NULL, 0, 4);
                    }
                    switch (chr->type) {
                    case 0:
                    case 5:
                    default: sprintf(buf, "edit/chr/cmn/face%01d%02d.s", chr->body, costume); break;
                    case 1: sprintf(buf, "edit/chr/ali/face%01d%02d.s", chr->body, costume); break;
                    case 2: sprintf(buf, "edit/chr/bak/face%01d%02d.s", chr->body, costume); break;
                    case 3: sprintf(buf, "edit/chr/bus/face%01d%02d.s", chr->body, costume); break;
                    case 4: sprintf(buf, "edit/chr/chr/face%01d%02d.s", chr->body, costume); break;
                    case 6: sprintf(buf, "edit/chr/gad/face%01d%02d.s", chr->body, costume); break;
                    case 7: sprintf(buf, "edit/chr/gan/face%01d%02d.s", chr->body, costume); break;
                    case 8: sprintf(buf, "edit/chr/jen/face%01d%02d.s", chr->body, costume); break;
                    case 9: sprintf(buf, "edit/chr/koh/face%01d%02d.s", chr->body, costume); break;
                    case 10: sprintf(buf, "edit/chr/lon/face%01d%02d.s", chr->body, costume); break;
                    case 11: sprintf(buf, "edit/chr/mar/face%01d%02d.s", chr->body, costume); break;
                    case 12: sprintf(buf, "edit/chr/she/face%01d%02d.s", chr->body, costume); break;
                    case 13: sprintf(buf, "edit/chr/stu/face%01d%02d.s", chr->body, costume); break;
                    case 14: sprintf(buf, "edit/chr/uli/face%01d%02d.s", chr->body, costume); break;
                    case 15: sprintf(buf, "edit/chr/ura/face%01d%02d.s", chr->body, costume); break;
                    case 16: sprintf(buf, "edit/chr/xio/face%01d%02d.s", chr->body, costume); break;
                    case 17: sprintf(buf, "edit/chr/yug/face%01d%02d.s", chr->body, costume); break;
                    }
                    if (hostSaveFile((u8 *) buf, NULL, 0, 0) == 0) {
                        sprintf(buf, "FACE_%01d%02d:\015\n", chr->body, costume);
                        for (j = 0; j < 16; j++) {
                            sprintf(line, "\011/* buff no : %d */\015\n", j);
                            strcat(buf, line);
                            for (i = 0; i < 13; i++) {
                                sprintf(line, "\011face_rvec( %f,%f,%f,%f ); /* bone : %d */\015\n", i + 0x5A, poses[i + j * 13].rot[0], poses[i + j * 13].rot[1], poses[i + j * 13].rot[2], poses[i + j * 13].rot[3]);
                                strcat(buf, line);
                                sprintf(line, "\011face_tvec( %f,%f,%f,%f );\015\n", poses[i + j * 13].pos[0], poses[i + j * 13].pos[1], poses[i + j * 13].pos[2], poses[i + j * 13].pos[3]);
                                strcat(buf, line);
                                sprintf(line, "\011face_svec( %f,%f,%f,%f );\015\n", poses[i + j * 13].scale[0], poses[i + j * 13].scale[1], poses[i + j * 13].scale[2], poses[i + j * 13].scale[3]);
                                strcat(buf, line);
                            }
                        }
                        hostSaveFile(NULL, buf, strlen(buf), 1);
                        hostSaveFile(NULL, NULL, 0, 4);
                    }
                }
                if (buf != NULL) {
                    heapFree((Blk **) mainHeap, (Blk *) ((s32)buf));
                }
                if (line != NULL) {
                    heapFree((Blk **) mainHeap, (Blk *) ((s32)line));
                }
            } else {
                m->flags &= ~1;
            }
            m->flags &= ~2;
        } else {
            padAdjustWrapH(&m->unk34, 1, 2);
            padToggleFlagOnPress(&m->flags, 0x100, 2);
            padClearFlagOnPress(&m->flags, 0x200, 1);
        }
        break;
    default:
        m->mode = -1;
        break;
    }
}


#pragma push
#pragma inline_depth(0)
s32 faceEditTask(void *arg0, u32 arg1) {
    typedef struct {
        f32 rot[4];
        f32 pos[4];
        f32 scale[4];
    } JointPose;
    typedef struct {
        s32 state;
        u8 pad4[0xC];
        s32 mode;
        u32 flags;
        u8 pad18[0x1C];
        s32 unk34;
        s32 loadNo;
        s32 unk3C;
        s32 unk40;
        u8 pad44[0x20];
        s32 moveTo;
        u8 pad68[8];
        s32 unk70;
        f32 motTime, motFrame, speed, boneValue;
        JointPose *poses;
        JointPose *cur;
    } PoseEditor;
    PoseEditor *m = arg0;
    u8 *obj;
    u8 *data;
    int joint;
    u8 *initObj;
    int i;
    int frame;
    f32 pos[3];

    if (arg1 != 0) {
        if (arg1 & 1) {
            m->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (m->state) {
    case 0:
        if ((initObj = (u8 *) gameWork.chrs[0]->model) != NULL) {
            m->cur = (JointPose *)heapAlloc((Blk **) mainHeap, 0x270);
            m->moveTo = 0xF;
            m->motTime = 0.0f;
            m->motFrame = 30.0f;
            m->speed = 1.0f;
            m->boneValue = 0.01f;
            for (i = 0; i < 13; i++) {
                poseFromJoint(&m->cur[i], (u8 *) &((Model *) initObj)->joints[i + 0x5A]);
            }
            m->state++;
        }
        break;
    case 1:
        if ((obj = (u8 *) gameWork.chrs[0]->model) != NULL) {
            boneOptionsOr(1);
            if (m->flags & 0x100) {
                if (gameWork.fight != NULL && pauseState.active == 0) {
                    if (!(m->flags & 1) && (padStates[0].pressed & 0x400)) {
                        m->unk70 ^= 1;
                    }
                    if (gameWork.fight->camera != NULL) {
                        if (((s32 *) gameWork.fight->camera)[1] != 0x10) {
                            sysWork.msgArgs[0] = 0;
                            sysWork.msgArgs[1] = 0x10;
                            taskSendAll(0x400, &sysWork);
                        }
                        if (!(m->flags & 1)) {
                            testCamControl((s32) gameWork.fight->camera, 1);
                        } else {
                            testCamControl((s32) gameWork.fight->camera, 0x11);
                        }
                        if (!(m->unk70 & 1)) {
                            mtxGetTrans(jobjGetMtx(((Model *) obj)->joints[6].jobj), (void *)pos);
                            testCamSetTarget(gameWork.fight->camera, (void *)pos);
                        }
                    }
                }
                if (!(m->flags & 1)) {
                    testMenuDraw(arg0);
                    if (padAdjustWrapV(&m->mode, 1, 4) != 0) {
                        m->unk40 = 0;
                        m->unk3C = 0;
                        m->loadNo = 0;
                        m->unk34 = 0;
                        m->flags &= ~2;
                    }
                    if (padSetFlagOnPress(&m->flags, 0x100, 1) != 0) {
                        m->flags &= ~0x3C00;
                    }
                    if (padClearFlagOnPress(&m->flags, 0x200, 1) != 0) {
                        m->mode = -1;
                    }
                } else {
                    faceEditUpdate(arg0);
                    testMenuDraw(arg0);
                }
                if ((u32)m->mode == 0xFFFFFFFF) {
                    m->flags &= ~0x100;
                }
            } else if (padAll.held & 0x10) {
                if (padSetFlagOnPress(&m->flags, 0x800, 0x100) != 0) {
                    data = *(u8 **)(obj + 0x100);
                    m->poses = *(JointPose **)(data + 0x90);
                    if (m->poses == NULL) {
                        m->poses = (JointPose *)heapAlloc((Blk **) mainHeap, 0x2700);
                        for (frame = 0; frame < 16; frame++) {
                            for (joint = 0; joint < 13; joint++) {
                                poseFromJoint(&m->poses[frame * 13 + joint], (u8 *) &((Model *) obj)->joints[joint + 0x5A]);
                            }
                        }
                        m->unk70 = 0x100;
                        *(JointPose **)(data + 0x90) = m->poses;
                    } else {
                        m->unk70 = 0;
                    }
                    m->flags &= ~3;
                    m->mode = 0;
                }
                if (padAll.pressed & 0x400) {
                    if (m->flags & 0x100000) {
                        m->flags &= ~0x100000;
                        boneFlagsClear((Model *) obj, 1, 0x30000);
                    } else {
                        m->flags |= 0x100000;
                        boneFlagsOr((Model *) obj, 1, 0x30000);
                    }
                }
            }
            if (m->flags & 0x100000) {
                dbgPrintf("NO EYE0\n");
            }
        }
        break;
    case 0xF0:
        fileSelectFree();
        m->state = 0xF1;
    case 0xF1:
        if ((m->unk70 & 0x100) && m->poses != NULL) {
            heapFree((Blk **) mainHeap, (Blk *) ((s32)m->poses));
        }
        if (m->cur != NULL) {
            heapFree((Blk **) mainHeap, (Blk *) ((s32)m->cur));
        }
        taskDelete(arg0);
        break;
    }
    return 0;
}
#pragma pop

s32 testFaceEdit(void) {
    static const GXColor clear = { 0, 0, 0, 0xFF };
    s32 pad[4];
    SysWork *g = &sysWork;
    s32 *st = &g->result;
    u32 *cnt;
    s32 i, t;

    switch (*st) {
    case 0:
        drawInit(0x100, 0);
        optionData.roundTime = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *st = 0;
        gameWork.stage = dbgOptions[0x19];
        fightCreate(0);
        chrCreate(0, 0, dbgOptions[0x1B], dbgOptions[0x1F], dbgOptions[6], dbgOptions[0x23], 1);
        chrCreate(1, 0, dbgOptions[0x1C], dbgOptions[0x20], dbgOptions[7], dbgOptions[0x24], 1);
        gameApplyOptions(&optionData);
        gameApplyDebugMenu((u8 *) dbgOptions);
        fn_800C9A68();
        testFaceEditInit();
        testFrameCount = 0;
        g->menuResult = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        boneSetWind(0.0f, 0.0f, 0.0f);
        t = *st;
        *st = t + 1;
        testFrameStart(t);
        break;
    case 1:
        testFrameWait();
        sysCheckReset();
        frameRender();
        cnt = (u32 *) &g->padCount;
        *cnt = 0;
        fn_800BBB48(1);
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        HSD_VIData.current.vi.clear_clr = clear;
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        sysWork.menuResult = 1;
        break;
    }
    return sysWork.menuResult;
}

void testFaceEditInit(void) {
    extern void testBoneMenuTask(void);
    HSD_GObj *h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, faceEditTask, 0xA8);
    p[1] = 0;
    p[0] = 0;
    testMenuInit(p, (void *) ((s32)faceEditDraw), 8, 0xF0);
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
}

s32 seqEditTask(s32 *arg0, u32 arg1) {
    Chr *g = gameWork.chrs[0];
    St80026 *s = &editWork;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *arg0 = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (*arg0) {
    case 0:
        if (g != 0) {
            editOpen(seqEditBuffer, 0);
            *arg0 += 1;
        case 1:
            if (g != 0) {
                editCheckAction();
                editLeave(1);
                if (pauseState.active != 0) {
                    if (!(s->flags & 2)) {
                        if ((padAll.held & 0x900) == 0x900) {
                            if (padAll.pressed & 0x600) {
                                fn_80026594();
                            }
                        } else if (padAll.held & 0x800) {
                            if (s->flags & 0x81) {
                                if (padAll.pressed & 0x200) {
                                    editToggleFlags(0x10);
                                    editClearFlags(0x20);
                                } else if (padAll.pressed & 0x400) {
                                    editToggleFlags(0x20);
                                    editClearFlags(0x10);
                                }
                            }
                        } else if (padAll.held & 0x100) {
                            padAdjustWrapH(&seqEditIndex, 1, 0x100);
                            if (padAll.pressed & 0x200) {
                                editSelect(seqEditIndex);
                            } else if (padAll.pressed & 0x400) {
                                seqEditIndex = g->attack;
                                editSelect(seqEditIndex);
                            }
                        } else if (padAll.pressed & 0x200) {
                            *s->f524 = 0;
                        } else if (padAll.pressed & 0x400) {
                            editToggleFlags(0x80);
                        }
                    } else if ((s->flags & 0x80) && !(s->flags & 1) && (padAll.pressed & 0x800)) {
                        s->flags = s->flags & ~0x40;
                    }
                }
                dbgMoveTo(0x10, 0x40);
                dbgPrintf("ATK NO:%x(%x) ANM_NO:%x ", seqEditIndex, s->attack, s->action);
                if (s->flags & 0x10) {
                    dbgPrintf("EDIT OFF ");
                } else if (s->flags & 0x20) {
                    dbgPrintf("EDIT DSP ");
                } else if (s->flags & 1) {
                    dbgPrintf("EDIT ON ");
                }
                if (s->flags & 0x80) {
                    dbgPrintf("CAM ");
                }
                if (s->flags & 2) {
                    dbgPrintf("SAVE ");
                }
                if (s->flags & 8) {
                    dbgSetColor(0xFF, 0, 0, 0xFF);
                    dbgPrintf("NO FILE SAVE ");
                }
                dbgPrintf("\n");
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                dbgPrintf("PLR_P ATK NO:%x ANM_NO:%x \n", g->attack, g->action);
                editPrintText(0);
                dbgMoveTo(0x10, 0x18);
            }
        }
        break;
    case 0xF0:
        *arg0 = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 testSeqEdit(void) {
    static const GXColor clear = { 0, 0, 0, 0xFF };
    s32 pad[4];
    SysWork *g = &sysWork;
    s32 *st = &g->result;
    u32 *cnt;
    s32 i, t;

    switch (*st) {
    case 0:
        optionData.roundTime = 4;
        dbgRunGameMenu(0);
        dbgRunGameMenu(1);
        dbgRunPadMenu(0);
        *st = 0;
        drawInit(0x100, 0);
        gameWork.stage = dbgOptions[0x19];
        fightCreate(0);
        chrCreate(0, 0, dbgOptions[0x1B], dbgOptions[0x1F], dbgOptions[6], dbgOptions[0x23], 0);
        chrCreate(1, 0, dbgOptions[0x1C], dbgOptions[0x20], dbgOptions[7], dbgOptions[0x24], 0);
        gameApplyOptions(&optionData);
        gameApplyDebugMenu((u8 *) dbgOptions);
        fn_800C9A68();
        testSeqEditInit();
        testFrameCount = 0;
        g->menuResult = 0;
        pauseInit(1);
        frameInit(0);
        frameLoopBegin();
        boneSetWind(0.0f, 0.0f, 0.0f);
        t = *st;
        *st = t + 1;
        testFrameStart(t);
        break;
    case 1:
        testFrameWait();
        sysCheckReset();
        frameRender();
        cnt = (u32 *) &g->padCount;
        *cnt = 0;
        fn_800BBB48(1);
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            *st = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
        *cnt = HSD_PadGetRawQueueCount();
        while (*cnt != 0) {
            fn_800BBB48(1);
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                *st = -1;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        break;
    case -1:
        HSD_VIData.current.vi.clear_clr = clear;
        editClear(&HSD_VIData);
        taskSendAll(1);
        taskRunAll();
        frameLoopEnd();
        frameExit();
        pauseExit();
        drawExit();
        fn_800C9A6C();
        i = 0x31;
        do {
            gobjFreeList(i);
        } while (--i >= 0);
        modelFreeAll();
        assetFreeByFlags(0xFF, 0x10000);
        padSetConfig(0);
        sysWork.menuResult = 1;
        break;
    }
    return sysWork.menuResult;
}

void testSeqEditInit(void) {
    extern void testBoneMenuTask(void);
    HSD_GObj *h;
    s32 *p;
    h = GObj_Create(0x9000, 0x14, 0);
    HSD_GObj_SetupProc(h, testZListProc, 0);
    h = GObj_Create(0x9000, 0x14, 0x80);
    HSD_GObj_SetupProc(h, testCamSelect, 0);
    h = GObj_Create(0x8000, 0x1E, 0x80);
    GObj_SetupGXLink(h, testDrawInterest, 0x14, 0xFF);
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    p = taskCreate(0xF, testBoneMenuTask, 0xA8);
    *p = 0;
    p = taskCreate(0xF, seqEditTask, 0x38);
    *p = 0;
}
