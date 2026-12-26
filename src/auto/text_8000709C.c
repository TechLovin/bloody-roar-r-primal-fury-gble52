/* 0x8000709C-0x80007778. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000E92C.h"
#include "auto/text_80164754.h"
#include "auto/text_80164C90.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/perf.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/gx.h"
#include "string.h"

static HSD_CObj *dbgScreenCObj;

void frameLoopBegin(void) {
    padFlush(0);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback((HSD_VIRetraceCallback) padRetraceCallback);
    hsdRandSeedPtr = &frameRandSeed;
}

void frameLoopEnd(void) {
    HSD_VISetBlack(1);
    HSD_VISetUserPostRetraceCallback(NULL);
}

s32 frameWait(void) {
    s32 HSD_PadGetRawQueueCount();
    u8 r;

    if (dbgOptions.debug != 0) {
        HSD_PerfSetTotalTime();
    }
    if (dbgOptions.debug != 0) {
        HSD_PerfInitStat();
    }
    do {
        r = HSD_PadGetRawQueueCount();
    } while (r == 0);
    if (dbgOptions.debug != 0) {
        HSD_PerfSetStartTime();
    }
    return r;
}

void frameRender(void) {
    s32 t = sysWork.renderCount;
    void fn_80007624();
    sysWork.renderCount = t + 1;
    fn_80007624(0, t, &sysWork);
    if (fn_80150484() != 0) {
        hsdRandSeedPtr = &renderRandSeed;
        if (HSD_VIData.current.vi.rmode.xfbHeight <= 0x108 || HSD_VIData.current.vi.rmode.aa == 0) {
            HSD_StartRender(0);
            frameDrawScene(0);
            hsdEndRender();
            if (dbgOptions.debug != 0) {
                HSD_PerfSetDrawTime();
            }
        } else {
            HSD_StartRender(1);
            frameDrawScene(0);
            hsdEndRender();
            viCopyEFB(1);
            HSD_StartRender(2);
            frameDrawScene(0);
            hsdEndRender();
            if (dbgOptions.debug != 0) {
                HSD_PerfSetDrawTime();
            }
        }
        taskRunLists(0x19, 0x1E);
        hsdRandSeedPtr = &frameRandSeed;
    }
    drawFrameReset();
}

void framePresent(void) {
    if (dbgOptions.debug != 0) {
        HSD_PerfSetCPUTime();
    }
    if (fn_80150484() != 0) {
        if (HSD_VIData.current.vi.rmode.xfbHeight <= 0x108 || HSD_VIData.current.vi.rmode.aa == 0) {
            viDrawDoneSingle();
            viCopyEFB(0);
            viWaitDrawDone();
            return;
        }
        viDrawDoneSingle();
        viCopyEFB(2);
        viWaitDrawDone();
    }
}

void frameDraw(void) {
    void fn_80007624();
    SysWork *p = &sysWork;
    p->renderCount++;
    if (dbgOptions.debug != 0) {
        HSD_PerfSetCPUTime();
    }
    fn_80007624(0);
    if (fn_80150484() != 0) {
        hsdRandSeedPtr = &renderRandSeed;
        if (HSD_VIData.current.vi.rmode.xfbHeight <= 0x108 || HSD_VIData.current.vi.rmode.aa == 0) {
            HSD_StartRender(0);
            frameDrawScene(0);
            hsdEndRender();
            if (dbgOptions.debug != 0) {
                HSD_PerfSetDrawTime();
            }
            taskRunLists(0x19, 0x1E);
            viDrawDoneSingle();
            viCopyEFB(0);
            viWaitDrawDone();
        } else {
            HSD_StartRender(1);
            frameDrawScene(0);
            hsdEndRender();
            viCopyEFB(1);
            HSD_StartRender(2);
            frameDrawScene(0);
            hsdEndRender();
            if (dbgOptions.debug != 0) {
                HSD_PerfSetDrawTime();
            }
            taskRunLists(0x19, 0x1E);
            viDrawDoneSingle();
            viCopyEFB(2);
            viWaitDrawDone();
        }
        hsdRandSeedPtr = &frameRandSeed;
    }
    drawFrameReset();
}

static inline Vec *setVec3(Vec *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline void createScreenCObj(void) {
    HSD_RectU16 scissor;
    HSD_RectF32 viewport;
    Vec v;
    Vec *p;
    HSD_CObj *o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 3);
    HSD_CObjGetViewportf(o, &viewport);
    HSD_CObjGetScissor(o, &scissor);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = setVec3(&v, 0.0f, 0.0f, 5000.0f);
    HSD_CObjSetEyePosition(o, p);
    HSD_CObjSetInterest(o, setVec3(p, 0.0f, 0.0f, 0.0f));
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 1.0f);
    HSD_CObjSetFar(o, 10000.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    dbgScreenCObj = o;
}

void frameInit(void) {

    createScreenCObj();
    perfSetGraph(2, 1, 0);
    perfGraphAdd((u32) &dbgInitMemGraph);
    perfGraphAdd((u32) &perfGetGraph);
    dbgTextInit(0, 0x100);
}

void frameExit(void) {
    HSD_CObj *cobj;

    dbgTextExit();
    perfGraphRemove((u32) &dbgInitMemGraph);
    perfGraphRemove((u32) &perfGetGraph);
    if ((cobj = dbgScreenCObj) != NULL) {
        if (ref_DEC(cobj)) {
            hsdDelete(cobj);
        }
    }
}

void fn_80007624() {

}

void frameDrawScene(s32 hideFlags) {
    if (sysWork.flags & 1) {
        discErrorDraw();
    } else {
        gobjRunCameras();
    }
    frameDrawDebug(hideFlags);
}

void frameDrawDebug(s32 hideFlags) {
    s32 hidden;

    hidden = hideFlags;
    if (!(dbgOptions.flags & DBG_CPU)) {
        hidden |= 3;
    }
    if (dbgOptions.debug == 0) {
        hidden |= 3;
    }
    if (dbgOptions.debug == 1) {
        hidden |= 2;
    }
    if (!(hidden & 1)) {
        HSD_CObjSetOrtho(dbgScreenCObj, -445.0f, 35.0f, -20.0f, 620.0f);
        HSD_CObjSetCurrent(dbgScreenCObj);
        perfUpdateMax();
        perfGraphDraw();
    }
    if (!(hidden & 2)) {
        HSD_CObjSetOrtho(dbgScreenCObj, 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(dbgScreenCObj);
        heapDrawMap(&mainHeap, 0x14, 0x1C6);
    }
    if (!(hidden & 4)) {
        HSD_CObjSetOrtho(dbgScreenCObj, 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(dbgScreenCObj);
        dbgTextDraw();
        HSD_CObjEndCurrent();
    }
}
