/* 0x800C5380-0x800C8E70. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80017E34.h"
#include "auto/text_800C5380.h"
#include "auto/text_800C8E70.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/psdisp.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/dvd.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "math.h"
#include "stdio.h"
#include "string.h"

typedef struct V3C5500 { f32 x, y, z; } V3C5500;

static inline void cross_C5500(V3C5500 *a, V3C5500 *b, V3C5500 *o) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    o->x = x; o->y = y; o->z = z;
}


static inline f32 fabs_bits(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

/* one controller's state (padStates) */

/* free camera: angles in degrees, distance, eye and interest */
typedef struct DebugCam {
    u8 pad0[8];
    f32 pitch;
    f32 yaw;
    f32 dist;
    f32 eye[3];
    f32 interest[3];
} DebugCam;

#define PAD0 (padStates[0])

typedef union { u8 u8; u16 u16; u32 u32; s8 s8; f32 f32; } GXWGPipeF;




static inline s32 eobj_check3(HSD_JObj *o) {
    s32 r;
    if (o == NULL) {
        __assert("jobj.h", 0x232, "jobj");
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

extern s32 gobjGetRenderPass(s32);

typedef struct FileMenu {
    char names[24][24];
    s32 depth;
    s32 cursor;
    f32 y;
    s32 count;
    s32 selected;
    s32 mode;
    char path[0x78];
} FileMenu;

static inline void str_join(char *dst, char *a, char *b) {
    strcpy(dst, a);
    strcat(dst, b);
}

typedef struct JointViewer {
    Model *model;
    s32 control;
    s32 cursor;
    s32 joint;
    s32 kind;
    s32 y;
    f32 rot[4];
    f32 axis[4];
} JointViewer;


void vecFromPolarDeg(f32 *out, f32 x, f32 y) {
    s32 xi = (s32)(182.04445f * x);
    s32 yi = (s32)(182.04445f * y);
    s32 a = (xi + 2) >> 2;
    s32 b = (yi + 2) >> 2;
    f32 s = sinTable[a & 0x3FFF];
    out[0] = -s * sinTable[(b + 0x1000) & 0x3FFF];
    out[1] = sinTable[(a + 0x1000) & 0x3FFF];
    out[2] = s * sinTable[b & 0x3FFF];
}

void vecFromPolar(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    s32 b = (y + 2) >> 2;
    f32 s = sinTable[a & 0x3FFF];
    out[0] = -s * sinTable[(b + 0x1000) & 0x3FFF];
    out[1] = sinTable[(a + 0x1000) & 0x3FFF];
    out[2] = s * sinTable[b & 0x3FFF];
}

void vecFromPolarX(f32 *out, s32 x, s32 y) {
    s32 a = (x + 2) >> 2;
    f32 s = sinTable[a & 0x3FFF];
    s32 b;
    out[0] = sinTable[(a + 0x1000) & 0x3FFF];
    b = (y + 2) >> 2;
    out[1] = s * sinTable[b & 0x3FFF];
    out[2] = -s * sinTable[(b + 0x1000) & 0x3FFF];
}

/* not in the game, but its constants are; GUESS: name and code */
void vecFromAngleDeg(f32 *out, s32 angle) {
    out[1] = 0.0f;
    out[0] = cos(0.017453292f * angle);
}

void vec2Lerp(void *arg0, void *arg1, void *arg2, f32 farg0) {
    f32 temp_f3;

    temp_f3 = 1.0f - farg0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 0)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 0)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((farg0 * M2C_FIELD(arg1, f32 *, 4)) + (temp_f3 * M2C_FIELD(arg2, f32 *, 4)));
}

void mtxFromYAxis(f32 *out, f32 *in) {
    f32 y[3], x[3], z[3];
    f32 len;

    y[0] = in[0];
    y[1] = in[1];
    y[2] = in[2];
    if (fabs_bits(y[1]) > 0.9f) {
        x[0] = 1.0f;
        x[2] = x[1] = 0.0f;
    } else {
        x[0] = 0.0f;
        x[1] = 1.0f;
        x[2] = 0.0f;
    }
    cross_C5500((V3C5500 *)x, (V3C5500 *)y, (V3C5500 *)x);
    len = PSVECMag((Vec *) x);
    if (0.0f != len) {
        len = 1.0f / len;
        x[0] *= len;
        x[1] *= len;
        x[2] *= len;
    }
    cross_C5500((V3C5500 *)x, (V3C5500 *)y, (V3C5500 *)z);
    len = PSVECMag((Vec *) z);
    if (0.0f != len) {
        len = 1.0f / len;
        z[0] *= len;
        z[1] *= len;
        z[2] *= len;
    }
    out[0] = x[0];
    out[4] = x[1];
    out[8] = x[2];
    out[1] = y[0];
    out[5] = y[1];
    out[9] = y[2];
    out[2] = z[0];
    out[6] = z[1];
    out[10] = z[2];
}

void mtxFromYDir(f32 *arg0, f32 *arg1) {
    V3C5500 c, a, b;
    V3C5500 *pc = &c;
    f32 len;

    len = PSVECMag((Vec *) arg1);
    if (0.0f != len) {
        len = 1.0f / len;
        pc->x = arg1[0] * len;
        pc->y = arg1[1] * len;
        pc->z = arg1[2] * len;
    }
    if (fabs_bits(pc->y) > 0.9f) {
        a.x = 1.0f;
        a.z = a.y = 0.0f;
    } else {
        a.x = 0.0f;
        a.y = 1.0f;
        a.z = 0.0f;
    }
    cross_C5500(&a, pc, &a);
    len = PSVECMag((Vec *) &a);
    if (0.0f != len) {
        len = 1.0f / len;
        a.x *= len;
        a.y *= len;
        a.z *= len;
    }
    cross_C5500(&a, pc, &b);
    len = PSVECMag((Vec *) &b);
    if (0.0f != len) {
        len = 1.0f / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    arg0[0] = a.x;
    arg0[4] = a.y;
    arg0[8] = a.z;
    arg0[1] = pc->x;
    arg0[5] = pc->y;
    arg0[9] = pc->z;
    arg0[2] = b.x;
    arg0[6] = b.y;
    arg0[10] = b.z;
}

void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2) {
    V3C5500 a, b, c;
    f32 *pa = (f32 *)&a;
    V3C5500 *pb = &b;
    f32 len;
    pa[0] = arg2[0];
    pa[1] = arg2[1];
    pa[2] = arg2[2];
    if (fabs_bits(a.y) > 0.9f) {
        b.x = 1.0f;
        b.z = b.y = 0.0f;
    } else {
        b.x = 0.0f;
        b.y = 1.0f;
        b.z = 0.0f;
    }
    cross_C5500(pb, &a, pb);
    len = PSVECMag((Vec *) &b);
    if (0.0f != len) {
        len = 1.0f / len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
    }
    cross_C5500(pb, &a, &c);
    len = PSVECMag((Vec *) &c);
    if (0.0f != len) {
        len = 1.0f / len;
        c.x *= len;
        c.y *= len;
        c.z *= len;
    }
    if (arg1 == 0) {
        c.x = -c.x;
        c.y = -c.y;
        c.z = -c.z;
        arg0[0] = a.x;
        arg0[4] = a.y;
        arg0[8] = a.z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else if (arg1 == 1) {
        arg0[0] = b.x;
        arg0[4] = b.y;
        arg0[8] = b.z;
        arg0[1] = a.x;
        arg0[5] = a.y;
        arg0[9] = a.z;
        arg0[2] = c.x;
        arg0[6] = c.y;
        arg0[10] = c.z;
    } else {
        arg0[0] = c.x;
        arg0[4] = c.y;
        arg0[8] = c.z;
        arg0[1] = b.x;
        arg0[5] = b.y;
        arg0[9] = b.z;
        arg0[2] = a.x;
        arg0[6] = a.y;
        arg0[10] = a.z;
    }
}

s32 modelGetMappedJointMtx(void *arg0, Model *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32) arg1->joints[arg2].jobj->mtx;
}

s32 modelGetMappedPart(void *arg0, Model *arg1, s32 arg2) {
    s16 *p;
    if (*(u32 *)arg0 & 4) {
        p = *(s16 **)((char *)arg0 + 0x28);
    } else {
        p = *(s16 **)((char *)arg0 + 0x24);
    }
    if (arg2 < p[0]) {
        arg2 = p[arg2 + 1];
    }
    return (s32) arg1->joints[arg2].jobj;
}

void jobjSetupDirtyMtxWalk(HSD_JObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check3(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void modelAnimJoints(Model *model, s32 unused1);
void modelSetupMtx(Model *p) {
    s32 off, i;
    HSD_JObj *o;
    ModelJoint *s;
    modelAnimJoints(p, 0);
    if (pauseState.active == 0 || !(p->flags & 0x08000000)) {
        if (p->flags & 0x20) {
            HSD_JObjWalkTree(p->jobj, (HSD_JObjWalkTreeCallback) jobjSetupDirtyMtxWalk, NULL);
        } else if (p->flags & 0x10) {
            i = 0;
            off = 0;
            for (; i < p->count; i++) {
                o = ((ModelJoint *) ((char *) p->joints + off))->jobj;
                if (o != NULL) {
                    if (o != NULL) {
                        if (eobj_check3(o)) {
                            HSD_JObjSetupMatrixSub(o);
                        }
                    }
                }
                off += sizeof(ModelJoint);
            }
        }
    }
    if (p->joints != NULL) {
        s = p->joints;
        if (s->jobj != NULL) {
            PSMTXCopy(s->jobj->mtx, p->rootMtx);
        }
    }
}

void modelAnimJoints(Model *p, s32 arg1) {
    s32 off, i;
    ModelJoint *s;
    HSD_JObj *o;
    if (pauseState.active == 0 || !(p->flags & 0x08000000)) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            s = (ModelJoint *)((char *)p->joints + off);
            o = s->jobj;
            if (o != NULL) {
                if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                    s->flags &= ~0x1C0;
                    if (o != NULL) {
                        if (!eobj_check3(o)) {
                            HSD_JObjSetMtxDirtySub(o);
                        }
                    }
                }
            }
            off += sizeof(ModelJoint);
        }
    }
    if (pauseState.active == 0 || !(p->flags & 0x10000000)) {
        if (p->flags & 0x40) {
            HSD_JObjAnimAll(p->jobj);
        } else {
            jobjCheckDependAll(p->jobj);
        }
    }
}

s32 fxViewRun() {
    SysWork *g;
    u32 *cnt;
    s32 *res;
    s32 neg;

    fxInit();
    pauseInit(0);
    frameInit(0);
    frameLoopBegin();
    fxViewInit();
    g = &sysWork;
    res = &g->result;
    *res = 0;
    g->unk50 = 0;
    cnt = &g->padCount;
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                *res = neg;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        frameWait();
        *cnt = 0;
        padUpdate();
        if (pauseUpdate(&padAll) < 0) {
            taskSendAll(1);
            *res = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    fxViewFree();
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    fxExit();
    assetFreeByFlags(0xFF, 0x10000);
    return *res;
}

void fxViewInit(void) {
    fxViewControlInit();
    fxViewCamCreate();
    fxViewLightCreate();
    fxViewStageCreate();
    fxViewToolsCreate();
}

void fxViewFree(void) {
    HSD_GObj *p;
    HSD_GObj *q;
    s32 pad[6];
    while ((q = gobjPLinkHeads[0xA]) != 0) {
        HSD_GObjFree(q);
    }
    while ((p = gobjPLinkHeads[0xB]) != 0) {
        psSetCamera(0);
        p->obj_kind = 0xFF;
        HSD_GObjFree(p);
    }
    while ((q = gobjPLinkHeads[0xC]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = gobjPLinkHeads[0xD]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = gobjPLinkHeads[0xE]) != 0) {
        HSD_GObjFree(q);
    }
    while ((q = gobjPLinkHeads[0x10]) != 0) {
        HSD_GObjFree(q);
    }
}


/* model 1: six triangles on six joints */
static s16 fxViewModel1Pos[11][3] ATTRIBUTE_ALIGN(32) = {
    {-40, 20, 0}, {40, 20, 0}, {0, -80, 0}, {-40, 80, 0}, {40, 80, 0}, {0, -40, 0},
    {-20, 40, 0}, {20, 40, 0}, {0, -20, 0}, {-20, 20, 0}, {20, 20, 0},
};
static u8 fxViewModel1Colors[4][4] ATTRIBUTE_ALIGN(32) = {
    {255, 0, 0, 255}, {0, 255, 0, 255}, {0, 0, 255, 255}, {255, 0, 255, 255},
};
static HSD_Material fxViewModel1Material = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
static HSD_MObjDesc fxViewModel1MObj = {NULL, 2, NULL, &fxViewModel1Material, NULL, NULL};
static HSD_VtxDescList fxViewModel1Vtx[3] = {
    {9, 2, 1, 3, 4, 6, fxViewModel1Pos},
    {11, 2, 1, 5, 0, 4, fxViewModel1Colors},
    {255, 2, 0, 4, 0, 0, NULL},
};
static u8 fxViewModel1DList1[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 0, 0, 0, 1, 0};
static HSD_PObjDesc fxViewModel1PObj1 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList1, NULL};
static HSD_DObjDesc fxViewModel1DObj1 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj1};
static u8 fxViewModel1DList2[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 2, 1, 3, 1, 4, 1};
static HSD_PObjDesc fxViewModel1PObj2 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList2, NULL};
static HSD_DObjDesc fxViewModel1DObj2 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj2};
static u8 fxViewModel1DList3[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 5, 2, 6, 2, 7, 2};
static HSD_PObjDesc fxViewModel1PObj3 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList3, NULL};
static HSD_DObjDesc fxViewModel1DObj3 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj3};
static u8 fxViewModel1DList4[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 3, 9, 3, 10, 3};
static HSD_PObjDesc fxViewModel1PObj4 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList4, NULL};
static HSD_DObjDesc fxViewModel1DObj4 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj4};
static u8 fxViewModel1DList5[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 5, 2, 6, 2, 7, 2};
static HSD_PObjDesc fxViewModel1PObj5 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList5, NULL};
static HSD_DObjDesc fxViewModel1DObj5 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj5};
static u8 fxViewModel1DList6[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 8, 3, 9, 3, 10, 3};
static HSD_PObjDesc fxViewModel1PObj6 = {NULL, NULL, fxViewModel1Vtx, 0x8000, 1, fxViewModel1DList6, NULL};
static HSD_DObjDesc fxViewModel1DObj6 = {NULL, NULL, &fxViewModel1MObj, &fxViewModel1PObj6};
static HSD_Joint fxViewModel1Joint1 = {
    NULL, 0x10040000, &fxViewModel1Joint2, NULL, &fxViewModel1DObj1, {0, 0, 0}, {1, 1, 1}, {0, 6, 0}, NULL, NULL,
};
HSD_Joint fxViewModel1Joint2 = {
    NULL, 0x10040000, &fxViewModel1Joint3, NULL, &fxViewModel1DObj2, {0, 0, 0}, {1, 1, 1}, {0, -6.25f, 0}, NULL, NULL,
};
HSD_Joint fxViewModel1Joint3 = {
    NULL, 0x10040000, &fxViewModel1Joint4, &fxViewModel1Joint5, &fxViewModel1DObj3, {0, 0, 0}, {1, 1, 1}, {4, 2.5f, 0}, NULL, NULL,
};
HSD_Joint fxViewModel1Joint4 = {
    NULL, 0x40000, NULL, NULL, &fxViewModel1DObj4, {0, 0, 0}, {1, 1, 1}, {0, -3.5f, 0}, NULL, NULL,
};
HSD_Joint fxViewModel1Joint5 = {
    NULL, 0x10040000, &fxViewModel1Joint6, NULL, &fxViewModel1DObj5, {0, 0, 0}, {1, 1, 1}, {-4, 2.5f, 0}, NULL, NULL,
};
HSD_Joint fxViewModel1Joint6 = {
    NULL, 0x40000, NULL, NULL, &fxViewModel1DObj6, {0, 0, 0}, {1, 1, 1}, {0, -3.5f, 0}, NULL, NULL,
};

/* model 2: four triangles on four joints */
static f32 fxViewModel2Pos[9][3] ATTRIBUTE_ALIGN(32) = {
    {0, -2, 0}, {-3, 2, 0}, {3, 2, 0}, {0, -7, 0}, {-3, 8, 0}, {3, 8, 0}, {-0.25f, -7.5f, 0}, {-1, 0, 0}, {1, 0, 0},
};
static u8 fxViewModel2Colors[3][4] ATTRIBUTE_ALIGN(32) = {{0, 0, 255, 255}, {255, 0, 0, 255}, {0, 255, 0, 255}};
static HSD_Material fxViewModel2Material1 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
static HSD_MObjDesc fxViewModel2MObj1 = {NULL, 2, NULL, &fxViewModel2Material1, NULL, NULL};
static HSD_Material fxViewModel2Material2 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
static HSD_MObjDesc fxViewModel2MObj2 = {NULL, 2, NULL, &fxViewModel2Material2, NULL, NULL};
static HSD_Material fxViewModel2Material3 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
static HSD_MObjDesc fxViewModel2MObj3 = {NULL, 2, NULL, &fxViewModel2Material3, NULL, NULL};
static HSD_Material fxViewModel2Material4 = {{128, 128, 128, 255}, {179, 179, 179, 255}, {255, 255, 255, 255}, 1.0f, 50.0f};
static HSD_MObjDesc fxViewModel2MObj4 = {NULL, 2, NULL, &fxViewModel2Material4, NULL, NULL};
static HSD_VtxDescList fxViewModel2Vtx[3] = {
    {9, 3, 1, 4, 0, 12, fxViewModel2Pos},
    {11, 3, 1, 5, 0, 4, fxViewModel2Colors},
    {255, 2, 0, 4, 0, 0, NULL},
};
static u8 fxViewModel2DList1[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0};
static HSD_PObjDesc fxViewModel2PObj1 = {NULL, NULL, fxViewModel2Vtx, 0x8000, 1, fxViewModel2DList1, NULL};
static HSD_DObjDesc fxViewModel2DObj1 = {NULL, NULL, &fxViewModel2MObj1, &fxViewModel2PObj1};
static u8 fxViewModel2DList2[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 3, 0, 1, 0, 4, 0, 1, 0, 5, 0, 1};
static HSD_PObjDesc fxViewModel2PObj2 = {NULL, NULL, fxViewModel2Vtx, 0x8000, 1, fxViewModel2DList2, NULL};
static HSD_DObjDesc fxViewModel2DObj2 = {NULL, NULL, &fxViewModel2MObj2, &fxViewModel2PObj2};
static u8 fxViewModel2DList3[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 6, 0, 2, 0, 7, 0, 2, 0, 8, 0, 2};
static HSD_PObjDesc fxViewModel2PObj3 = {NULL, NULL, fxViewModel2Vtx, 0x8000, 1, fxViewModel2DList3, NULL};
static HSD_DObjDesc fxViewModel2DObj3 = {NULL, NULL, &fxViewModel2MObj3, &fxViewModel2PObj3};
static u8 fxViewModel2DList4[32] ATTRIBUTE_ALIGN(32) = {0x90, 0, 3, 0, 6, 0, 2, 0, 7, 0, 2, 0, 8, 0, 2};
static HSD_PObjDesc fxViewModel2PObj4 = {NULL, NULL, fxViewModel2Vtx, 0x8000, 1, fxViewModel2DList4, NULL};
static HSD_DObjDesc fxViewModel2DObj4 = {NULL, NULL, &fxViewModel2MObj4, &fxViewModel2PObj4};
static HSD_Joint fxViewModel2Joint1 = {
    NULL, 0x10040000, &fxViewModel2Joint2, NULL, &fxViewModel2DObj1, {0, 0, 0}, {1, 1, 1}, {0, 0, 0}, NULL, NULL,
};
HSD_Joint fxViewModel2Joint2 = {
    NULL, 0x10040000, &fxViewModel2Joint3, NULL, &fxViewModel2DObj2, {0, 0, 0}, {1, 1, 1}, {0, -10, 0}, NULL, NULL,
};
HSD_Joint fxViewModel2Joint3 = {
    NULL, 0x40000, NULL, &fxViewModel2Joint4, &fxViewModel2DObj3, {0, -0.0f, -0.523599f}, {1, 1, 1}, {-3.75f, 7.5f, 0}, NULL, NULL,
};
HSD_Joint fxViewModel2Joint4 = {
    NULL, 0x40000, NULL, NULL, &fxViewModel2DObj4, {-0.0f, -0.0f, 0.523599f}, {1, 1, 1}, {3.75f, 7.5f, 0}, NULL, NULL,
};

static HSD_WObjDesc fxViewCamEye = {NULL, {0, 0, 0}, NULL};
static HSD_WObjDesc fxViewCamInterest = {NULL, {0, 0, 0}, NULL};
static HSD_CObjPerspectiveDesc fxViewCamDesc = {
    NULL, 0, 1, {0, 640, 0, 480}, {0, 640, 0, 480}, &fxViewCamEye, &fxViewCamInterest, 0, NULL,
    0.1f, 32768.0f, 30.0f, 1.33f,
};

void fxViewCamCreate(void) {
    f32 v[3];
    HSD_GObj *o;
    char *p;
    HSD_CObj *r;
    o = GObj_Create(0xC, 0xB, 0);
    r = HSD_CObjLoadDesc((HSD_CObjDesc *) &fxViewCamDesc);
    gobjSetObj(o, gobjKindCObj, r);
    GObj_SetupGXLinkMax(o, fxViewCamGXProc, 0);
    p = (char *)heapAlloc((Blk **) mainHeap, 0x2C);
    memset(p, 0, 0x2C);
    GObj_InitUserData(o, 4, fxViewCamFree, p);
    fxViewAddControl(1, "CAMERA", o, fxViewCamUpdate, 0);
    o->gxlink_prios = 0x40107C00;
    *(f32 *)(p + 8) = 0.0f;
    *(f32 *)(p + 0xC) = 90.0f;
    *(f32 *)(p + 0x10) = 30.0f;
    v[0] = cos(0.017453292f * *(f32 *)(p + 8)) * cos(0.017453292f * *(f32 *)(p + 0xC));
    v[1] = sin(0.017453292f * *(f32 *)(p + 8));
    v[2] = cos(0.017453292f * *(f32 *)(p + 8)) * sin(0.017453292f * *(f32 *)(p + 0xC));
    PSVECScale((Vec *) v, (Vec *) v, *(f32 *)(p + 0x10));
    PSVECAdd((Vec *) (p + 0x20), (Vec *) v, (Vec *) (p + 0x14));
    HSD_CObjSetEyePosition(r, (Vec *) (p + 0x14));
    HSD_CObjSetInterest(r, (Vec *) (p + 0x20));
    GObj_SetupGXLink(GObj_Create(0xC, 0xB, 0), fxViewDrawTarget, 0xC, 0);
    psSetCamera(r);
}

void fxViewCamUpdate(HSD_GObj *gobj) {
    static s32 zoomOutPow = 4;
    static s32 zoomInPow = 4;
    static s32 yawLeftPow = 4;
    static s32 yawRightPow = 4;
    static s32 pitchUpPow = 4;
    static s32 pitchDownPow = 4;
    extern f64 pow(f32, f64);
    f32 v[3];
    f32 pad[5];
    f32 speed;
    HSD_CObj *cobj = gobj->hsd_obj;
    DebugCam *cam = HSD_GObjGetUserData(gobj);
    speed = 1.0f;
    if (PAD0.held & 0x100) {
        speed = -1.0f;
    }
    if (PAD0.held & 0x200) {
        speed *= 6.0f;
    }
    if (PAD0.analogL > 0.0f) {
        cam->dist += 2.0f * speed * pow(PAD0.analogL, (f64)zoomOutPow);
    }
    if (PAD0.analogR > 0.0f) {
        cam->dist -= 2.0f * speed * pow(PAD0.analogR, (f64)zoomInPow);
    }
    if (cam->dist > 1000.0) {
        cam->dist = 1000.0f;
    }
    if (cam->dist < 0.1) {
        cam->dist = 0.1f;
    }
    if (PAD0.stickX > 0.01f) {
        cam->yaw -= speed * __fabsf((f32)(2.0 * pow(PAD0.stickX, (f64)yawLeftPow)));
    }
    if (PAD0.stickX < -0.01f) {
        cam->yaw += speed * __fabsf((f32)(2.0 * pow(PAD0.stickX, (f64)yawRightPow)));
    }
    if (PAD0.stickY > 0.01f) {
        cam->pitch += speed * __fabsf((f32)(2.0 * pow(PAD0.stickY, (f64)pitchUpPow)));
    }
    if (PAD0.stickY < -0.01f) {
        cam->pitch -= speed * __fabsf((f32)(2.0 * pow(PAD0.stickY, (f64)pitchDownPow)));
    }
    if (cam->pitch < -180.0f) {
        cam->pitch += 360.0f;
    }
    if (cam->pitch > 180.0f) {
        cam->pitch -= 360.0f;
    }
    if (cam->yaw < -180.0f) {
        cam->yaw += 360.0f;
    }
    if (cam->yaw > 180.0f) {
        cam->yaw -= 360.0f;
    }
    if (PAD0.held & 0x100) {
        v[0] = cos(0.017453292f * cam->pitch) * cos(0.017453292f * (180.0f + cam->yaw));
        v[1] = sin(0.017453292f * (180.0f + cam->pitch));
        v[2] = cos(0.017453292f * cam->pitch) * sin(0.017453292f * (180.0f + cam->yaw));
        PSVECScale((Vec *) v, (Vec *) v, cam->dist);
        PSVECAdd((Vec *) cam->eye, (Vec *) v, (Vec *) cam->interest);
    } else {
        v[0] = cos(0.017453292f * cam->pitch) * cos(0.017453292f * cam->yaw);
        v[1] = sin(0.017453292f * cam->pitch);
        v[2] = cos(0.017453292f * cam->pitch) * sin(0.017453292f * cam->yaw);
        PSVECScale((Vec *) v, (Vec *) v, cam->dist);
        PSVECAdd((Vec *) cam->interest, (Vec *) v, (Vec *) cam->eye);
    }
    HSD_CObjSetEyePosition(cobj, (Vec *) cam->eye);
    HSD_CObjSetInterest(cobj, (Vec *) cam->interest);
    dbgMoveTo(0x14, 0x24);
}

void fxViewCamGXProc(HSD_GObj *gobj, u32 unused1) {
    HSD_CObj *temp_r31;
    s32 pad[2];

    temp_r31 = gobj->hsd_obj;
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(temp_r31) != 0) {
        gobjRunGXLinks(gobj, 7);
        HSD_CObjEndCurrent();
        parDraw(gobj);
    }
}

static GXColor fxViewTargetAmbient = { 0x40, 0x40, 0x40, 0xFF };

void fxViewDrawTarget(HSD_GObj *unused0, u32 unused1) {
    Mtx m;
    HSD_CObj *obj = HSD_CObjGetCurrent();
    HSD_WObj *p;
    f32 size = 4.0f;

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 1, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 1, 0, 2);
    GXSetChanAmbColor(4, fxViewTargetAmbient);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(1, 4, 6, 5);
    HSD_CObjGetViewingMtx(obj, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetLineWidth(0xC, 0);
    GXBegin(0xA8, 0, 6);
    p = obj->interest;
    GXPosition3f32(p->pos.x - size, p->pos.y, p->pos.z);
    GXColor4u8(255, 0, 0, 32);
    GXPosition3f32(p->pos.x + size, p->pos.y, p->pos.z);
    GXColor4u8(255, 0, 0, 255);
    GXPosition3f32(p->pos.x, p->pos.y - size, p->pos.z);
    GXColor4u8(0, 255, 0, 32);
    GXPosition3f32(p->pos.x, p->pos.y + size, p->pos.z);
    GXColor4u8(0, 255, 0, 255);
    GXPosition3f32(p->pos.x, p->pos.y, p->pos.z - size);
    GXColor4u8(0, 0, 255, 32);
    GXPosition3f32(p->pos.x, p->pos.y, p->pos.z + size);
    GXColor4u8(0, 0, 255, 255);
    GXSetPointSize(0xC, 0);
    GXBegin(0xB8, 0, 3);
    p = obj->interest;
    GXPosition3f32(p->pos.x + size, p->pos.y, p->pos.z);
    GXColor4u8(255, 160, 160, 255);
    GXPosition3f32(p->pos.x, p->pos.y + size, p->pos.z);
    GXColor4u8(160, 255, 160, 255);
    GXPosition3f32(p->pos.x, p->pos.y, p->pos.z + size);
    GXColor4u8(160, 160, 255, 255);
    HSD_StateInvalidate(-1);
}

void fxViewCamFree(void *data) {
    heapFree((Blk **) mainHeap, (Blk *) data);
}

static f32 fxViewLightShininess = 16.0f;
static HSD_WObjDesc fxViewLightPos = {NULL, {200, 200, 200}, NULL};
static HSD_WObjDesc fxViewLightInterest = {NULL, {0, 0, 0}, NULL};
static HSD_LObjDesc fxViewLightDesc = {
    NULL, NULL, 13, 0, {255, 255, 255, 255}, &fxViewLightPos, &fxViewLightInterest, (HSD_LightAttn *) &fxViewLightShininess,
};
static HSD_LObjDesc fxViewAmbientDesc = {NULL, &fxViewLightDesc, 0, 0, {40, 40, 40, 255}, NULL, NULL, NULL};

void fxViewLightCreate(void) {
    HSD_GObj *a;
    HSD_LObj *lobj;
    a = GObj_Create(0xD, 0xC, 0);
    lobj = HSD_LObjLoadDesc(&fxViewAmbientDesc);
    gobjSetObj(a, gobjKindLObj, lobj);
    GObj_SetupGXLink(a, HSD_GObj_LObjCallback, 0xA, 0);
    HSD_LObjSetCurrentAll(lobj);
}

void fxViewStageCreate(void) {
    fxViewGridCreate();
}

void fxViewGridCreate(void) {
    HSD_GObj *a = GObj_Create(0xE, 0xD, 0);
    GObj_SetupGXLink(a, fxViewGridDraw, 0xB, 0);
}

void fxViewGridDraw(HSD_GObj *unused0, u32 unused1) {
    f32 mtx[3][4];
    V3C5500 b, a;
    V3C5500 *pa = &a;
    V3C5500 *pb = &b;
    s32 i;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 1, 0);
    GXSetVtxAttrFmt(0, 0xB, 0, 1, 0);
    GXSetLineWidth(6, 0);
    GXBegin(0xA8, 0, 0x54);
    pa->x = pb->x = -50.0f;
    pa->y = pb->y = 0.0f;
    pa->z = pb->z = -50.0f;
    for (i = 0; i < 21; i++) {
        GXPosition3s8(pb->x, pb->y, pb->z);
        GXColor3u8(0x80, 0x80, 0x80);
        GXPosition3s8(100.0 + pb->x, pb->y, pb->z);
        GXColor3u8(0x80, 0x80, 0x80);
        GXPosition3s8(a.x, pa->y, pa->z);
        GXColor3u8(0x80, 0x80, 0x80);
        GXPosition3s8(a.x, pa->y, 100.0 + pa->z);
        GXColor3u8(0x80, 0x80, 0x80);
        pb->z += 5.0;
        pa->x += 5.0;
    }
    HSD_StateInvalidate(-1);
}

void fxViewToolsCreate(void) {
    fxViewFileCreate();
    fxViewLoadParticles();
    fxViewParticleCreate();
}

void fxViewFileCreate(void) {
    s32 fxViewFileUpdate();
    char *p = (char *) heapAlloc((Blk **) mainHeap, 0x2D0);
    fxViewAddControl(0, "EFFECT_VIEW", p, fxViewFileUpdate, fxViewFileFree);
    memset(p, 0, 0x2D0);
    strcpy(p + *(s32 *)(p + 0x240) * 0x18, "");
}

static char fxViewMenuNames[3][12] = {"MDL LOAD", "TXG LOAD", "PTCL LOAD"};
static void (*fxViewMenuFuncs[3])() = {fxViewModelMenu, fxViewTxgMenu, fxViewParticleMenu};

s32 fxViewFileUpdate(FileMenu *menu) {
    static s32 menuDownPow = 4;
    static s32 menuUpPow = 4;
    extern f64 pow(f64, f64);
    DVDDir dir;
    DVDDirEntry entry;
    char path[0x78];
    s32 color;
    s32 n;
    s32 i;
    s32 opened;

    if (menu->selected != 0) {
        fxViewMenuFuncs[menu->mode](menu);
        return;
    }
    dbgMoveTo(0x140, 0x30);
    dbgPrintfColor(0xFFFF00FF, "action: %s\n\n", fxViewMenuNames[menu->mode]);
    if (padStates->analogL > 0.0f) {
        menu->y += 10.0 * pow(padStates->analogL, menuDownPow);
    }
    if (padStates->analogR > 0.0f) {
        menu->y -= 10.0 * pow(padStates->analogR, menuUpPow);
    }
    dbgMoveTo(0x1E, (s32)menu->y);
    memset(path, 0, 0x78);
    for (i = 1; i <= menu->depth; i++) {
        str_join(path, path, menu->names[i]);
        str_join(path, path, "/");
    }
    dbgPrintf("p:/brc/brc/data/%s \n", path);
    opened = DVDOpenDir(path, &dir);
    if (!opened) {
        return opened;
    }
    color = menu->cursor == 0 ? 0xFF4040FF : -1;
    if (menu->depth != 0) {
        dbgPrintfColor(color, "<--> \n");
        if (menu->cursor == 0 && (padStates->repeat & 0x100)) {
            menu->depth--;
        }
        if (padStates->repeat & 0x200) {
            menu->depth--;
            menu->cursor = 0;
        }
    } else {
        dbgPrintfColor(color, "ROOT \n");
    }
    for (n = 1; DVDReadDir(&dir, &entry); n++) {
        color = n == menu->cursor ? 0xFF4040FF : -1;
        if (entry.isDir == 1) {
            dbgPrintfColor(color, "<%s> \n", entry.name);
            if (n == menu->cursor && (padStates->repeat & 0x100)) {
                menu->cursor = 0;
                menu->depth++;
                strcpy(menu->names[menu->depth], entry.name);
            }
        } else {
            dbgPrintfColor(color, " %s  \n", entry.name);
            if (n == menu->cursor && (padStates->repeat & 0x100)) {
                menu->selected = 1;
                str_join(menu->path, path, entry.name);
            }
        }
    }
    menu->count = n - 1;
    if (padStates->repeat & 8) {
        menu->cursor--;
    }
    if (padStates->repeat & 4) {
        menu->cursor++;
    }
    if (menu->cursor < 0) {
        menu->cursor = menu->count;
    }
    if (menu->cursor > menu->count) {
        menu->cursor = 0;
    }
    if (padStates->repeat & 1) {
        menu->mode--;
    }
    if (padStates->repeat & 2) {
        menu->mode++;
    }
    if (menu->mode < 0) {
        menu->mode = 2;
    }
    if (menu->mode > 2) {
        menu->mode = 0;
    }
    DVDCloseDir(&dir);
}

void fxViewFileFree(s32 arg0) {
    heapFree((Blk **) mainHeap, (Blk *) arg0);
}

static u8 fxViewUnused[0x98]; /* GUESS: nothing left in the game uses these bytes */
static Vec fxViewModelPosCm;
static Vec fxViewModelPos;
static s32 fxTestParam;

void fxViewModelMenu(u8 *arg0) {
    static s32 copies = 1;
    u32 *pad = &padStates[0].repeat;
    u32 flags = *pad;
    f32 *var;
    if (flags & 8) {
        fxTestParam -= 1;
    }
    if (flags & 4) {
        fxTestParam += 1;
    }
    switch (fxTestParam) {
    case 1:
        var = &fxViewModelPosCm.x;
        break;
    case 2:
        var = &fxViewModelPosCm.y;
        break;
    case 3:
        var = &fxViewModelPosCm.z;
        break;
    }
    switch (fxTestParam) {
    case 0:
        if (flags & 1) {
            copies -= 1;
        }
        if (flags & 2) {
            copies += 1;
        }
        if (copies < 1) {
            copies = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        if (flags & 1) {
            *var -= 0.1f;
        }
        if (*pad & 2) {
            *var += 0.1f;
        }
        *var += padStates[0].stickX;
        break;
    }
    dbgMoveTo(0x28, 0x24);
    dbgPrintf("MODEL CONTROL: %s \n", arg0 + 0x258);
    dbgPrintf("\n");
    dbgPrintf("  COPY NUM\n");
    dbgPrintf("    %d\n", copies);
    dbgPrintf("  POSITION\n");
    dbgPrintf("    X  LCM(%f)\n", fxViewModelPosCm.x);
    dbgPrintf("    Y  LCM(%f)\n", fxViewModelPosCm.y);
    dbgPrintf("    Z  LCM(%f)\n", fxViewModelPosCm.z);
    dbgPrintf("\n");
    dbgPrintf(" A:SET  B:BACK \n");
    dbgMoveTo(0x14, (fxTestParam + 6) * 0xC);
    dbgPrintf(">");
    if (*pad & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
        fxViewModelPos.x = 0.1 * fxViewModelPosCm.x;
        fxViewModelPos.y = 0.1 * fxViewModelPosCm.y;
        fxViewModelPos.z = 0.1 * fxViewModelPosCm.z;
        fxViewModelCreate((s32) arg0, copies, (f32 *) &fxViewModelPos);
    } else if (*pad & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

extern void fxViewModelUpdate();
void fxViewModelCreate(s32 arg0, s32 arg1, f32 *arg2) {
    Model *h;
    Model *o;
    s32 i;
    s32 *p;
    s32 j;
    f32 *v;
    u8 c;
    h = modelCreate((void *)(arg0 + 0x258), 0, 0);
    if (h == 0) return;
    if (modelAddChildren(h, arg1, 0) == 0) {
        modelFreeTree(h);
    }
    for (i = 0; i < arg1; i++) {
        o = modelGetChild(h, -1);
        o->flags |= 0x20000;
        o->flags &= ~1;
        o->gobj = GObj_Create(0xE, 0xD, 0);
        c = gobjKindJObj;
        gobjSetObj(o->gobj, c, o->jobj);
        GObj_SetupGXLink(o->gobj, fxViewModelDraw, 0xB, 0);
        p = (s32 *)heapAlloc((Blk **) mainHeap, 0x38);
        memset(p, 0, 0x38);
        p[0] = (s32)o;
        p[1] = fxViewAddControl(2, (void *)(arg0 + 0x258), p, fxViewModelUpdate, fxViewModelFree);
        o->flags |= 0x40;
        modelAddAnim(o, 0, 0);
        if (o->count != 0) {
            o->joints->flags |= 0x1E4;
            o->joints->flags &= ~0xA;
            v = o->joints->mtx[0];
            v[3] = arg2[0];
            v[7] = arg2[1];
            v[11] = arg2[2];
            for (j = 1; j < o->count; j++) {
                o->joints[j].flags |= 6;
            }
        }
    }
}

static char fxViewTsrNames[4][12] = {"trans", "scale", "quaternion", "rotation"};

void fxViewModelUpdate(JointViewer *arg0) {
    static s32 modelDownPow = 4;
    static s32 modelUpPow = 4;
    extern f64 pow(f64, f64);
    u32 *fl = &PAD0.repeat;
    s32 cnt;
    s32 *idx;
    ModelJoint *e;
    f32 *v;
    u32 *w;
    s32 cursor;

    if (*fl & 0x200) {
        fxViewRemoveControl((char *) arg0->control);
        *fl &= ~0x200;
        return;
    }
    if (PAD0.analogL > 0.0f) {
        arg0->y += 20.0 * pow(PAD0.analogL, modelDownPow);
    }
    if (PAD0.analogR > 0.0f) {
        arg0->y -= 20.0 * pow(PAD0.analogR, modelUpPow);
    }
    if (*fl & 8) {
        arg0->cursor--;
    }
    if (*fl & 4) {
        arg0->cursor++;
    }
    cursor = arg0->cursor;
    switch (cursor) {
    case 0:
        idx = &arg0->joint;
        break;
    case 1:
        idx = &arg0->kind;
        break;
    }
    if (cursor < 2) {
        if (*fl & 1) {
            (*idx)--;
        }
        if (*fl & 2) {
            (*idx)++;
        }
        if (*idx < 0) {
            *idx = 0;
        }
        arg0->joint %= arg0->model->count;
        arg0->kind %= 4;
    }
    if (arg0->model->count != 0) {
        e = &arg0->model->joints[arg0->joint];
        switch (arg0->kind) {
        case 0:
            v = &e->translate.x;
            break;
        case 1:
            v = &e->scale.x;
            break;
        case 2:
        case 3:
            v = arg0->rot;
            break;
        }
        if (arg0->cursor >= 2 && arg0->cursor <= 5) {
            switch (arg0->kind) {
            case 0:
            case 1:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 0.2f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 0.2f;
                }
                break;
            case 2:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 2.0f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 2.0f;
                }
                {
                    s32 a = ((s32)(182.04445f * v[0]) + 2) >> 2;
                    s32 b = ((s32)(182.04445f * v[1]) + 2) >> 2;
                    f32 sn = sinTable[a & 0x3FFF];
                    f32 x = sn * sinTable[b & 0x3FFF];
                    f32 y = sinTable[(a + 0x1000) & 0x3FFF];
                    f32 z = sn * sinTable[(b + 0x1000) & 0x3FFF];
                    arg0->axis[0] = x;
                    arg0->axis[1] = y;
                    arg0->axis[2] = z;
                }
                arg0->axis[3] = v[3];
                e->quat.x = arg0->axis[0];
                e->quat.y = arg0->axis[1];
                e->quat.z = arg0->axis[2];
            case 3:
                if (*fl & 1) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) -= 2.0f;
                }
                if (*fl & 2) {
                    *(f32 *)((u8 *)v + arg0->cursor * 4 - 8) += 2.0f;
                }
                e->rotate.x = 0.017453292f * arg0->rot[0];
                e->rotate.y = 0.017453292f * arg0->rot[1];
                e->rotate.z = 0.017453292f * arg0->rot[2];
                e->rotateW = 0.017453292f * arg0->rot[3];
                break;
            }
            if ((*fl & 2) || (*fl & 1)) {
                e->flags |= 0x1C0;
                e->flags &= ~2;
            } else {
                e->flags |= 2;
                e->flags &= ~0x1C0;
            }
        }
    }
    if (*fl & 0x100) {
        modelReqAnim(arg0->model, 0.0f);
    }
    if (pauseState.active != 0) {
        arg0->model->flags &= ~0x40;
    } else {
        arg0->model->flags |= 0x40;
    }
    modelUpdate(arg0->model);
    if (arg0->model->count == 0) {
        dbgMoveTo(0x28, arg0->y + 0x24);
        dbgPrintf("TSR NONE \n");
        return;
    }
    dbgMoveTo(0x14, arg0->y + (arg0->cursor + 3) * 0xC);
    dbgPrintf(">\n");
    dbgMoveTo(0x28, arg0->y + 0x24);
    dbgPrintf("TSR NO    %d \n", arg0->joint);
    dbgPrintf("TSR KIND  %s \n", fxViewTsrNames[arg0->kind]);
    dbgPrintf("   X  %f(%8f) \n", v[0], arg0->axis[0], e->rotate.x);
    dbgPrintf("   Y  %f(%8f) \n", v[1], arg0->axis[1], e->rotate.y);
    dbgPrintf("   Z  %f(%8f) \n", v[2], arg0->axis[1], e->rotate.z);
    dbgPrintf("   W  %f(%8f) \n", v[3], arg0->axis[2], e->rotateW);
    w = (u32 *) e->jobj;
    cnt = 6;
    dbgPrintf("-- TSR --\n");
    cnt++;
    dbgPrintf("model  %x \n", e->model);
    cnt++;
    dbgPrintf("jobj   %x \n", e->jobj);
    cnt++;
    dbgPrintf("joint  %x \n", e->joint);
    cnt++;
    dbgPrintf("dobj   %x \n", e->dobj);
    cnt++;
    if (w != NULL) {
        dbgPrintf("-- JOBJ -- %x \n", w);
        cnt++;
        dbgPrintf("next       %x \n", w[2]);
        cnt++;
        dbgPrintf("parent     %x \n", w[3]);
        cnt++;
        dbgPrintf("child      %x \n", w[4]);
        cnt++;
        dbgPrintf("rotate     %8f %8f %8f \n", ((f32 *)w)[7], ((f32 *)w)[8], ((f32 *)w)[9]);
        cnt++;
        dbgPrintf("scale      %8f %8f %8f \n", ((f32 *)w)[11], ((f32 *)w)[12], ((f32 *)w)[13]);
        cnt++;
        dbgPrintf("translate  %8f %8f %8f \n", ((f32 *)w)[14], ((f32 *)w)[15], ((f32 *)w)[16]);
        cnt++;
        dbgPrintf("aobj       %x \n", w[31]);
        cnt++;
        if (w[31] != 0) {
            dbgPrintf("-- JOBJ ");
            fxViewEditAObj((void *)w[31], (s32) &arg0->cursor, &cnt);
        }
    }
    w = (u32 *) e->dobj;
    while (w != NULL) {
        dbgPrintf("-- DOBJ -- \n");
        cnt++;
        dbgPrintf("next  %x \n", w[1]);
        cnt++;
        dbgPrintf("mobj  %x \n", w[2]);
        cnt++;
        dbgPrintf("pobj  %x \n", w[3]);
        cnt++;
        dbgPrintf("aobj  %x \n", w[4]);
        cnt++;
        dbgPrintf("flags %x \n", w[5]);
        cnt++;
        if (w[2] != 0) {
            dbgPrintf("-- DOBJ ");
            fxViewPrintMObj((void *)w[2], (s32) &arg0->cursor, &cnt);
        }
        w = (u32 *)w[1];
    }
}

void fxViewPrintMObj(u32 *p, s32 arg1, s32 *arg2) {
    dbgPrintf("-- MOBJ -- \n");
    *arg2 += 1;
    dbgPrintf("  rendermode %x \n", p[1]);
    *arg2 += 1;
    dbgPrintf("  tobj       %x \n", p[2]);
    *arg2 += 1;
    dbgPrintf("  mat        %x \n", p[3]);
    *arg2 += 1;
    dbgPrintf("  pe         %x \n", p[4]);
    *arg2 += 1;
    dbgPrintf("  aobj       %x \n", p[5]);
    *arg2 += 1;
    dbgPrintf("  tevdesc    %x \n", p[6]);
    *arg2 += 1;
    dbgPrintf("  texp       %x \n", p[7]);
    *arg2 += 1;
    if (p[2] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewPrintTObj((void *)p[2], arg1, arg2);
    }
    if (p[5] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewEditAObj((void *)p[5], arg1, arg2);
    }
    if (p[3] != 0) {
        dbgPrintf("-- MOBJ ");
        fxViewEditMaterial((void *)p[3], (s32 *) arg1, arg2);
    }
}

void fxViewEditAObj(void *a, s32 arg1, s32 *arg2) {
    u8 *arg0 = a;
    f32 *p;
    s32 d = *(s32 *)arg1 - *arg2;
    switch (d) {
    case 2:
        p = (f32 *)(arg0 + 4);
        break;
    case 3:
        p = (f32 *)(arg0 + 8);
        break;
    case 4:
        p = (f32 *)(arg0 + 0xC);
        break;
    case 5:
        p = (f32 *)(arg0 + 0x10);
        break;
    }
    switch (d) {
    case 2:
    case 3:
    case 4:
    case 5:
        *p += padStates[0].stickX;
        if (padStates[0].repeat & 2) {
            *p += 0.1f;
        }
        if (padStates[0].repeat & 1) {
            *p -= 0.1f;
        }
        break;
    }
    dbgPrintf("-- AOBJ -- \n");
    *arg2 += 1;
    dbgPrintf("    flags       %x \n", *(s32 *)arg0);
    *arg2 += 1;
    dbgPrintf("    frame       %f \n", *(f32 *)(arg0 + 4));
    *arg2 += 1;
    dbgPrintf("    startframe  %f \n", *(f32 *)(arg0 + 8));
    *arg2 += 1;
    dbgPrintf("    endframe    %f \n", *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    dbgPrintf("    rate        %f \n", *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
    dbgPrintf("    fobj        %x \n", *(s32 *)(arg0 + 0x14));
    *arg2 += 1;
    dbgPrintf("    jobj        %x \n", *(s32 *)(arg0 + 0x18));
    *arg2 += 1;
}

/*
 * GUESS: the next three functions are not in the game. The linker dropped them as unused, but
 * their strings are still in .data between those of fxViewEditAObj and fxViewPrintTObj. Only the
 * strings and their order are known; names, parameters and field offsets are stand-ins.
 */
void dumpTExpTevDesc(u32 *p, s32 *line) {
    dbgPrintf("-- TExpTevDesc -- \n");
    *line += 1;
    dbgPrintf("    desc  %x \n", p[0]);
    *line += 1;
    dbgPrintf("    tobj  %x \n", p[1]);
    *line += 1;
}

void dumpTevDesc(u32 *p, s32 *line) {
    dbgPrintf("-- TevDesc -- \n");
    *line += 1;
    dbgPrintf("    next   %x \n", p[0]);
    *line += 1;
    dbgPrintf("    flags  %x \n", p[1]);
    *line += 1;
    dbgPrintf("    stage  %d \n", p[2]);
    *line += 1;
    dbgPrintf("    coord  %d \n", p[3]);
    *line += 1;
    dbgPrintf("    map    %d \n", p[4]);
    *line += 1;
    dbgPrintf("    color  %d \n", p[5]);
    *line += 1;
}

void dumpTExp(u32 *p, s32 *line) {
    dbgPrintf("-- TExp -- \n");
    *line += 1;
    dbgPrintf("    type        %d \n", p[0]);
    *line += 1;
    dbgPrintf("    comm.type   %d \n", p[0]);
    *line += 1;
    dbgPrintf("    comm.next   %x \n", p[1]);
    *line += 1;
    dbgPrintf("    tev.type    %x \n", p[0]);
    *line += 1;
    dbgPrintf("    tev.next    %x \n", p[1]);
    *line += 1;
    dbgPrintf("    tev.c_ref   %d \n", p[2]);
    *line += 1;
    dbgPrintf("    tev.c_dst   %d \n", p[3]);
    *line += 1;
    dbgPrintf("    tev.c_op    %d \n", p[4]);
    *line += 1;
    dbgPrintf("    tev.c_clamp %d \n", p[5]);
    *line += 1;
    dbgPrintf("    tev.c_bias  %d \n", p[6]);
    *line += 1;
    dbgPrintf("    tev.c_scale %d \n", p[7]);
    *line += 1;
    dbgPrintf("    tev.a_ref   %d \n", p[8]);
    *line += 1;
    dbgPrintf("    tev.a_dst   %d \n", p[9]);
    *line += 1;
    dbgPrintf("    tev.a_op    %d \n", p[10]);
    *line += 1;
    dbgPrintf("    tev.a_clamp %d \n", p[11]);
    *line += 1;
    dbgPrintf("    tev.a_bias  %d \n", p[12]);
    *line += 1;
    dbgPrintf("    tev.a_scale %d \n", p[13]);
    *line += 1;
    dbgPrintf("    cnst.type   %d \n", p[0]);
    *line += 1;
    dbgPrintf("    cnst.next   %x \n", p[1]);
    *line += 1;
    dbgPrintf("    cnst.val    %x \n", p[2]);
    *line += 1;
    dbgPrintf("    cnst.comp   %d \n", p[3]);
    *line += 1;
    dbgPrintf("    cnst.ctype  %d \n", p[4]);
    *line += 1;
    dbgPrintf("    cnst.reg    %d \n", p[5]);
    *line += 1;
    dbgPrintf("    cnst.idx    %d \n", p[6]);
    *line += 1;
    dbgPrintf("    cnst.ref    %d \n", p[7]);
    *line += 1;
}

void fxViewPrintTObj(void *a, s32 arg1, s32 *arg2) {
    u32 *p = a;
    while (p != NULL) {
        dbgPrintf("-- TOBJ -- \n");
        *arg2 += 1;
        dbgPrintf("  *next        %x \n", p[2]);
        *arg2 += 1;
        dbgPrintf("  id           %x \n", p[3]);
        *arg2 += 1;
        dbgPrintf("  *aobj        %x \n", p[0x19]);
        *arg2 += 1;
        if (p[0x19] != 0) {
            dbgPrintf("-- TOBJ ");
            fxViewEditAObj((void *)p[0x19], arg1, arg2);
        }
        p = (u32 *)p[2];
    }
}

void fxViewEditMaterial(u8 *arg0, s32 *arg1, s32 *arg2) {
    switch (*arg1 - *arg2) {
    case 1:
        fxViewEditColor(arg0);
        break;
    case 2:
        fxViewEditColor(arg0 + 4);
        break;
    case 3:
        fxViewEditColor(arg0 + 8);
        break;
    case 4:
        if (padStates[0].repeat & 2) {
            *(f32 *)(arg0 + 0xC) += 0.01f;
        }
        if (padStates[0].repeat & 1) {
            *(f32 *)(arg0 + 0xC) -= 0.01f;
        }
        break;
    case 5:
        if (padStates[0].repeat & 2) {
            *(f32 *)(arg0 + 0x10) += 0.1f;
        }
        if (padStates[0].repeat & 1) {
            *(f32 *)(arg0 + 0x10) -= 0.1f;
        }
        break;
    }
    dbgPrintf("-- Material -- \n");
    *arg2 += 1;
    dbgPrintf("    ambient    %08x \n", *(s32 *)arg0);
    *arg2 += 1;
    dbgPrintf("    diffuse    %08x \n", *(s32 *)(arg0 + 4));
    *arg2 += 1;
    dbgPrintf("    specular   %08x \n", *(s32 *)(arg0 + 8));
    *arg2 += 1;
    dbgPrintf("    alpha      %08f \n", *(f32 *)(arg0 + 0xC));
    *arg2 += 1;
    dbgPrintf("    shininesst %08f \n", *(f32 *)(arg0 + 0x10));
    *arg2 += 1;
}

void fxViewEditColor(u8 *arg0) {
    f32 *p;

    p = &padStates[0].stickX;
    if (padStates[0].stickX > 0.4f) {
        arg0[0]++;
    }
    if (*p < -0.4f) {
        arg0[0]--;
    }
    p = &padStates[0].stickY;
    if (padStates[0].stickY > 0.4f) {
        arg0[1]++;
    }
    if (*p < -0.4f) {
        arg0[1]--;
    }
    p = &padStates[0].subStickX;
    if (padStates[0].subStickX > 0.4f) {
        arg0[2]++;
    }
    if (*p < -0.4f) {
        arg0[2]--;
    }
    p = &padStates[0].subStickY;
    if (padStates[0].subStickY > 0.4f) {
        arg0[3]++;
    }
    if (*p < -0.4f) {
        arg0[3]--;
    }
    if (padStates[0].repeat & 2) {
        *(s32 *)arg0 = -1;
    }
    if (padStates[0].repeat & 1) {
        *(s32 *)arg0 = 0;
    }
}

void fxViewModelDraw(HSD_GObj *gobj, u32 pass) {
    s32 gobjGetRenderPass(s32);
    s32 temp_r31;

    GXSetZMode(1, 1, 1);
    GXSetBlendMode(1, 4, 1, 0);
    temp_r31 = (s32) gobj->hsd_obj;
    HSD_JObjDispAll((HSD_JObj *) temp_r31, 0, gobjGetRenderPass(pass), 0);
    HSD_StateInvalidate(-1);
}

void fxViewModelFree(s32 *arg0) {
    modelFreeTree((Model *) *arg0);
    heapFree((Blk **) mainHeap, (Blk *) ((s32)arg0));
}

void fxViewTxgMenu(char *arg0) {
    dbgMoveTo(0x28, 0x24);
    dbgPrintf("TXG CONTROL: %s \n", arg0 + 0x258);
    dbgPrintf("\n");
    dbgPrintf("\n");
    dbgPrintf(" A:SET  B:BACK \n");
    if (padStates[0].repeat & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
        fxViewTxgCreate(arg0);
    } else if (padStates[0].repeat & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

int fxViewTxgCreate(char *arg0) {
    s32 r;
    s32 *p;
    r = txgLoad((s32)(arg0 + 0x258), 0);
    if (r != 0) {
        p = (s32 *)heapAlloc((Blk **) mainHeap, 0x2C);
        memset(p, 0, 0x2C);
        p[0] = r;
        p[1] = (s32) GObj_Create(0xA, 0xE, 0);
        GObj_SetupGXLink((HSD_GObj *) p[1], fn_800C89D8, 0xC, 0);
        p[2] = fxViewAddControl(2, arg0 + 0x258, p, fn_800C89D4, fxViewTxgFree);
    }
}

void fn_800C89D4(void) {

}

void fn_800C89D8(HSD_GObj *unused0, u32 unused1) {

}

void fxViewTxgFree(s32 arg0) {
    heapFree((Blk **) mainHeap, (Blk *) arg0);
}

void fxViewParticleMenu(char *arg0) {
    dbgMoveTo(0x1E, 0x24);
    dbgPrintf("PARTICLE CONTROL:%s \n", arg0 + 0x258);
    dbgPrintf("   A:SET / B:BACK \n");
    if (padStates[0].repeat & 0x200) {
        *(s32 *)(arg0 + 0x250) = 0;
    } else if (padStates[0].repeat & 0x100) {
        *(s32 *)(arg0 + 0x250) = 0;
    }
}

static char sCharBankNames[17][0x10] = {
    "chr/ali/2000", "chr/bak/2000", "chr/bus/2000", "chr/chr/2000", "chr/fan/2000", "chr/gad/2000",
    "chr/gan/2000", "chr/jen/2000", "chr/koh/2000", "chr/lon/2000", "chr/mar/2000", "chr/she/2000",
    "chr/stu/2000", "chr/uli/2000", "chr/ura/2000", "chr/xio/2000", "chr/yug/2000",
};

static inline s32 *getParticleBank(char *name) {
    u8 *o = assetLoad((s32)name, 4);
    if (o == NULL) {
        return NULL;
    }
    return *(s32 **)(o + 0x34);
}

void fxViewLoadParticles(void) {
    s32 *v;
    s32 i;

    v = getParticleBank("chr/cmn/2000");
    psInitDataBank(((u16 *)v[0])[1], (s32) v[0], v[1], v[2], 0);
    v = getParticleBank("chr/cmn/2005");
    psInitDataBank(((u16 *)v[0])[1], (s32) v[0], v[1], v[2], 0);
    for (i = 0; i < 16; i++) {
        v = getParticleBank(sCharBankNames[i]);
        if (v != NULL) {
            psInitDataBank(((u16 *)v[0])[1], (s32) v[0], v[1], v[2], 0);
        }
    }
}

/* From here to fxViewParticleCreate: not in the game, but their strings are; GUESS: names and code */
void mathTestUpdate(f32 *arg0);
void thunderTestUpdate(s32 *arg0);
void particleSetUpdate(s32 *arg0);
void particleMoveUpdate(f32 *arg0);

void mathTestCreate(void) {
    fxViewAddControl(0, "MATH_TEST", NULL, mathTestUpdate, NULL);
}

void mathTestUpdate(f32 *arg0) {
    dbgPrintf("ANG=%f   DIR=%f \n", arg0[0], arg0[1]);
    dbgPrintf("%f  %f  %f  \n", arg0[2], arg0[3], arg0[4]);
}

void cpuTestCreate(void) {
    fxViewAddControl(0, "CPU_TEST", NULL, NULL, NULL);
}

void thunderTestCreate(void) {
    fxViewAddControl(0, "SET THUNDER", NULL, thunderTestUpdate, NULL);
}

char fxViewCharFiles[34][32] = {
    "chr/ali/0000.dat",
    "chr/ali/0010.dat",
    "chr/bak/0000.dat",
    "chr/bak/0010.dat",
    "chr/bus/0000.dat",
    "chr/bus/0010.dat",
    "chr/chr/0000.dat",
    "chr/chr/0010.dat",
    "chr/cmn/0000.dat",
    "chr/cmn/0010.dat",
    "chr/gad/0000.dat",
    "chr/gad/0010.dat",
    "chr/gan/0000.dat",
    "chr/gan/0010.dat",
    "chr/jen/0000.dat",
    "chr/jen/0010.dat",
    "chr/koh/0000.dat",
    "chr/koh/0010.dat",
    "chr/lon/0000.dat",
    "chr/lon/0010.dat",
    "chr/mar/0000.dat",
    "chr/mar/0010.dat",
    "chr/she/0000.dat",
    "chr/she/0010.dat",
    "chr/stu/0000.dat",
    "chr/stu/0010.dat",
    "chr/uli/0000.dat",
    "chr/uli/0010.dat",
    "chr/ura/0000.dat",
    "chr/ura/0010.dat",
    "chr/xio/0000.dat",
    "chr/xio/0010.dat",
    "chr/yug/0000.dat",
    "chr/yug/0010.dat",
};

void thunderTestLoad(void) {
    assetLoad((s32) "chr/cmn/1100.txg", 0);
}

void boneThunderTestCreate(void) {
    fxViewAddControl(0, "BONE THUNDER", NULL, thunderTestUpdate, NULL);
    assetLoad((s32) "chr/cmn/1103.txg", 0);
}

void thunderTestUpdate(s32 *arg0) {
    dbgPrintf("X %d  Y %d \n", arg0[0], arg0[1]);
    dbgPrintf("RGB %x \n", arg0[2]);
    dbgPrintf("Z   %x \n", arg0[3]);
}

void particleSetCreate(void) {
    fxViewAddControl(0, "PARTICLE_SET", NULL, particleSetUpdate, NULL);
}

void particleSetUpdate(s32 *arg0) {
    dbgPrintf("BANK %d \n", arg0[0]);
    dbgPrintf("ID   %d \n", arg0[1]);
}

void particleMoveCreate(void) {
    fxViewAddControl(0, "PARTICLE_MOVE", NULL, particleMoveUpdate, NULL);
}

void particleMoveUpdate(f32 *arg0) {
    dbgPrintf("ANG  %f \n", arg0[0]);
    dbgPrintf("DIR  %f \n", arg0[1]);
    dbgPrintf("(%4.2f,%4.2f,%4.2f)\n", arg0[2], arg0[3], arg0[4]);
}

void fxViewParticleCreate(void) {
    void *p;
    HSD_GObj *h = GObj_Create(0x13, 0x10, 0);
    GObj_SetupGXLink(h, fxViewParticleDraw, 0xD, 0);
    p = (void *) heapAlloc((Blk **) mainHeap, 0x18);
    memset(p, 0, 0x18);
    fxViewAddControl(0, "PARTICLE_CTRL", p, fxViewParticleUpdate, fxViewParticleFree);
}

void fxViewParticleUpdate(s32 *arg0) {
    s32 *p;
    u32 *flags = &padStates[0].repeat;

    if (*flags & 8) {
        arg0[2]--;
    }
    if (*flags & 4) {
        arg0[2]++;
    }
    if (arg0[2] < 0) {
        arg0[2] = 2;
    }
    if (arg0[2] > 2) {
        arg0[2] = 0;
    }
    switch (arg0[2]) {
    case 0:
        p = &arg0[3];
        break;
    case 1:
        p = &arg0[4];
        break;
    case 2:
        p = &arg0[5];
        break;
    }
    if (*flags & 1) {
        *p -= 1;
    }
    if (*flags & 2) {
        *p += 1;
    }
    if (*p < 0) {
        *p = 0;
    }
    dbgMoveTo(0x14, (arg0[2] + 3) * 0xC);
    dbgPrintf(">\n");
    dbgMoveTo(0x28, 0x24);
    dbgPrintf("LINKNO %d \n", arg0[3]);
    dbgPrintf("BANK   %d \n", arg0[4]);
    dbgPrintf("ID     %d \n", arg0[5]);
    dbgPrintf("\n");
    dbgPrintf("ADD:   A - GENERATOR   B - PARTICLE \n");
    dbgPrintf("CLR:   L - GENERATOR   R - PARTICLE \n");
    if (*flags & 0x100) {
        psStartGenerator(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x200) {
        psStartParticle(arg0[3], arg0[4], arg0[5]);
    }
    if (*flags & 0x40) {
        psKillAllGenerators();
    }
    if (*flags & 0x20) {
        psKillAllParticles();
    }
}

void fxViewParticleDraw(HSD_GObj *unused0, u32 unused1) {
    psDispParticles(0xFFFF);
}

void fxViewParticleFree(s32 arg0) {
    heapFree((Blk **) mainHeap, (Blk *) arg0);
}

/* From here on: not in the game, but their strings are; GUESS: names and code */
void smpSahoCreate(void) {
    assetLoad((s32) "/saho/smp_saho", 0);
}

void texViewCreate(void) {
    assetLoad((s32) "/saho/tex_view", 0);
}

void appSrtTestUpdate(s32 *arg0);

void appSrtTestCreate(void) {
    fxViewAddControl(0, "psAppSRT_Proc", NULL, appSrtTestUpdate, NULL);
}

void appSrtTestUpdate(s32 *arg0) {
    f32 *v = (f32 *) (arg0 + 1);

    dbgPrintf("APPSRT NO %d \n", arg0[0]);
    dbgPrintf(" trans  (%f,%f,%f) \n", v[0], v[1], v[2]);
    dbgPrintf(" scale  (%f,%f,%f) \n", v[3], v[4], v[5]);
    dbgPrintf(" rotate (%f,%f,%f) \n", v[6], v[7], v[8]);
    dbgPrintf(" rot_deg(%f,%f,%f) \n", v[9], v[10], v[11]);
}
