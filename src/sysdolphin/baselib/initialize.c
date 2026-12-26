/* 0x8014F034-0x8014F9A8. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/audio.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/shadow.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/gx.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"

static s32 hsdHeapStart;
static s32 hsdHeapEnd;
static s32 hsdRenderPass;
static s32 hsdFifoObj;
static s32 hsdPixelFormat;
static s32 hsdInitDone;
static s32 hsdInitWarned;
static s32 hsdInvalidateFlags;
static s32 hsdHeap = -1;
static GXRenderModeObj *iparamRmode = &GXNtsc480IntDf;
static s32 hsdZFormat = 2;
static s32 hsdFifoSize = 0x40000;
static s32 iparamXfbNum = 2;
static s32 hsdHeapMaxNum = 4;
static s32 hsdAudioHeapSize = 0x80000;

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;
extern void *__va_arg(va_list, int);

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))

#define va_arg(ap, t) (*((t *)__va_arg(ap, _var_arg_typeof(t))))

#define va_end(ap) ((void)0)

typedef struct HSD_MemReport {
    u32 total;
    u32 system;
    u32 xfb;
    u32 gxfifo;
    u32 heap;
} HSD_MemReport;
static u32 FrameBuffer[3];     /* lbl_801F9A68 */
static HSD_MemReport MemReport; /* lbl_801F9A74 */
void HSD_InitComponent(void) {
    HSD_VIStatus vi;
    s32 pad;
    static const GXColor black = { 0, 0, 0, 0 };

    HSD_OSInit();
    vi.rmode = *iparamRmode;
    vi.black = 1;
    vi.vf = 1;
    vi.gamma = 0;
    vi.clear_clr = black;
    vi.clear_z = 0xFFFFFF;
    vi.update_clr = 1;
    vi.update_alpha = 1;
    vi.update_z = 1;
    HSD_VIInit(&vi, (void *) FrameBuffer[0], (void *) FrameBuffer[1], (void *) FrameBuffer[2]);
    HSD_GXInit();
    HSD_DVDInit();
    HSD_IDSetup();
    VIWaitForRetrace();
    HSD_ObjInit();
    hsdInitDone = 1;
}

void HSD_GXSetFifoObj(s32 arg0) {
    MemReport.gxfifo = hsdFifoSize;
    hsdFifoObj = arg0;
}

void HSD_DVDInit(void) {

}

u32 *HSD_AllocateXFB(s32 arg0, void *arg1) {
    u32 lo;
    u32 hi;
    u32 size;
    s32 i;
    if (arg1 == NULL) {
        return NULL;
    }
    size = (u16)((((u16 *)arg1)[2] + 0xF) & ~0xF) * ((u16 *)arg1)[4] * 2;
    lo = ((u32) OSGetArenaLo() + 0x1F) & ~0x1F;
    hi = (u32) OSGetArenaHi() & ~0x1F;
    MemReport.xfb = size * arg0;
    if (lo == hi) {
        for (i = 0; i < arg0; i++) {
            FrameBuffer[i] = (u32) OSAllocFromHeap(__OSCurrHeap, size);
        }
    } else {
        for (i = 0; i < arg0; i++) {
            FrameBuffer[i] = lo;
            lo = (lo + size + 0x1F) & ~0x1F;
        }
        if (lo > hi) {
            HSD_Panic("initialize.c", 0x10A, "No memory space remains for XFB.\n");
        }
        OSSetArenaLo((void *) lo);
    }
    for (i = arg0; i < 3; i++) {
        FrameBuffer[i] = 0;
    }
    return FrameBuffer;
}

u32 HSD_AllocateFifo(s32 arg0) {
    u32 ret;
    u32 lo;
    u32 hi;
    lo = ((u32) OSGetArenaLo() + 0x1F) & ~0x1F;
    hi = (u32) OSGetArenaHi() & ~0x1F;
    if (lo == 0 && hi == 0) {
        ret = (u32) OSAllocFromHeap(__OSCurrHeap, arg0);
        if (ret == 0) {
            HSD_Panic("initialize.c", 0x128, "cannot allocate memory for gx fifo.\n");
        }
    } else {
        ret = lo;
        lo += arg0;
        if (lo > (u32) OSGetArenaHi()) {
            HSD_Panic("initialize.c", 0x12F, "no space remains for gx fifo.\n");
        }
        OSSetArenaLo((void *) lo);
    }
    return ret;
}

void HSD_GXInit(void) {
    static GXColor lightColor = { 0, 0, 0, 0 };
    u8 spC[0x40];
    s32 i;
    GXInitLightPos((GXLightObj *) spC, 1.0f, 0.0f, 0.0f);
    GXInitLightDir((GXLightObj *) spC, 1.0f, 0.0f, 0.0f);
    GXInitLightAttn((GXLightObj *) spC, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightColor((GXLightObj *) spC, lightColor);
    i = 0;
    do {
        GXLoadLightObjImm((GXLightObj *) spC, HSD_Index2LightID(i));
        i++;
    } while (i < 8);
    HSD_StateInvalidate(-1);
}

void HSD_OSInit(void) {
    s32 a, lo, b, hi;
    lo = (u32) OSGetArenaLo();
    hi = (u32) OSGetArenaHi();
    MemReport.total = OSGetPhysicalMemSize();
    MemReport.system = MemReport.total - (u32) OSGetArenaHi() + (u32) OSGetArenaLo() - MemReport.xfb - MemReport.gxfifo;
    a = (s32) OSInitAlloc((void *) lo, (void *) hi, hsdHeapMaxNum);
    OSSetArenaLo((void *) a);
    a = (a + 0x1F) & ~0x1F;
    b = hi & ~0x1F;
    hsdAudioHeap = OSCreateHeap((void *) a, (void *) (a + hsdAudioHeapSize));
    a += hsdAudioHeapSize;
    hsdHeapStart = a;
    hsdHeapEnd = b;
    hsdHeap = OSCreateHeap((void *) a, (void *) b);
    OSSetCurrentHeap(hsdHeap);
    MemReport.heap = b - a;
    HSD_ObjSetHeap(b - a, 0);
    OSSetArenaLo((void *) b);
}

void *HSD_GetHeap(void) {
    return (void *) hsdHeap;
}

void *hsdGetMemReport(void) {
    return &MemReport;
}

#pragma push
#pragma dont_inline off
s32 HSD_GetCurrentRenderPass(void) {
    return hsdRenderPass;
}
#pragma pop

void HSD_StartRender(s32 arg0) {
    GXRenderModeObj *rmode = &HSD_VIData.current.vi.rmode;
    hsdRenderPass = arg0;
    if (rmode->aa != 0) {
        GXSetPixelFmt(2, hsdZFormat);
    } else {
        GXSetPixelFmt(hsdPixelFormat, 0);
    }
    GXSetFieldMode(rmode->field_rendering, rmode->xfbHeight < rmode->viHeight);
    if (hsdInvalidateFlags != 0) {
        if (hsdInvalidateFlags & 1) {
            GXInvalidateVtxCache();
        }
        if (hsdInvalidateFlags & 2) {
            GXInvalidateTexAll();
        }
        hsdInvalidateFlags = 0;
    }
}

#pragma push
#pragma optimization_level 0
void hsdEndRender(void) {
    switch (hsdRenderPass) {
    case 3:
        break;
    }
}
#pragma pop

/* The next two are not in the game, but their strings are; GUESS: names and code */
char *HSD_GetLibraryName(void) {
    return "sysdolphin_base_library";
}

void HSD_SetPixelFormat(s32 pix_fmt, s32 z_fmt) {
    HSD_ASSERT("initialize.c", 0, pix_fmt != GX_PF_RGB565_Z16);
    hsdPixelFormat = pix_fmt;
    hsdZFormat = z_fmt;
}

void hsdInvalidateCache(s32 arg0) {
    hsdInvalidateFlags |= arg0;
}

void HSD_ObjInit(void) {
    HSD_ListInitAllocData();
    HSD_AObjInitAllocData();
    HSD_FObjInitAllocData();
    HSD_IDInitAllocData();
    HSD_VecInitAllocData();
    HSD_MtxInitAllocData();
    HSD_RObjInitAllocData();
    HSD_RenderInitAllocData();
    HSD_ShadowInitAllocData();
    HSD_ZListInitAllocData();
}

void HSD_ObjDumpStat(void) {
    struct {
        HSD_ObjAllocData *(*get)(void);
        char *name;
    } tbl[14] = {
        { HSD_AObjGetAllocData, "aobj" },
        { HSD_FObjGetAllocData, "fobj" },
        { HSD_IDGetAllocData, "id" },
        { HSD_SListGetAllocData, "slist" },
        { HSD_DListGetAllocData, "dlist" },
        { HSD_VecGetAllocData, "vec" },
        { HSD_MtxGetAllocData, "mtx" },
        { HSD_RObjGetAllocData, "robj" },
        { HSD_RvalueObjGetAllocData, "rval" },
        { HSD_ShadowGetAllocData, "shadow" },
        { HSD_RenderGetAllocData, "render" },
        { HSD_ChanGetAllocData, "chan" },
        { HSD_TevRegGetAllocData, "tevreg" },
        { NULL, NULL },
    };
    s32 i;

    for (i = 0; tbl[i].name != NULL; i++) {
        OSReport("objalloc: %s\tusing %d\tfreed %d\tpeak %d\n", tbl[i].name, HSD_ObjAllocGetUsing(tbl[i].get()),
                 HSD_ObjAllocGetFreed(tbl[i].get()), HSD_ObjAllocGetPeak(tbl[i].get()));
    }
}

s32 HSD_SetInitParameter(s32 kind, ...) {
    va_list args;
    s32 ret = 0;
    u32 v;
    if (hsdInitDone != 0) {
        if (hsdInitWarned == 0) {
            OSReport("init parameter should be set before invoking HSD_Init().\n");
            hsdInitWarned = 1;
        }
        return 0;
    }
    va_start(args, kind);
    switch (kind) {
    case 0:
        v = va_arg(args, u32);
        if (v != 0) { hsdFifoSize = v; ret = 1; }
        break;
    case 1:
        v = va_arg(args, u32);
        if (v != 0) { iparamXfbNum = v; ret = 1; }
        break;
    case 2:
        v = va_arg(args, u32);
        if (v != 0) { hsdHeapMaxNum = v; ret = 1; }
        break;
    case 3:
        v = va_arg(args, u32);
        if (v != 0) { hsdAudioHeapSize = v; ret = 1; }
        break;
    case 4:
        v = va_arg(args, u32);
        if (v != 0) { iparamRmode = (GXRenderModeObj *) v; ret = 1; }
        break;
    }
    va_end(args);
    return ret;
}
