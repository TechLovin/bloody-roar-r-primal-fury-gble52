/* 0x8000B108-0x8000B850. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000E92C.h"
#include "auto/text_8008FAB4.h"
#include "auto/text_800E7A18.h"
#include "sysdolphin/baselib/audio.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "stdlib.h"
#include "string.h"

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

/* 574 lines at 50 Hz; GUESS: name. Nothing in the game uses it. */
GXRenderModeObj rmodePal574 = {
    VI_TVMODE_PAL_INT, 640, 480, 574, 40, 0, 640, 574, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};
/* 480 lines at 50 Hz, in the middle of the screen; GUESS: name. Nothing in the game uses it. */
GXRenderModeObj rmodePal480 = {
    VI_TVMODE_PAL_INT, 640, 480, 480, 40, 47, 640, 480, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};
static GXColor memGraphColorSystem = { 0xFF, 0xFF, 0xFF, 0xFF };
static GXColor memGraphColorXfb = { 0x60, 0x60, 0x60, 0xFF };
static GXColor memGraphColorFifo = { 0xFF, 0, 0, 0xFF };
static GXColor memGraphColorHeap = { 0, 0xFF, 0, 0xFF };
static s32 dbgMemGraph[102];
static u32 randState;

void dbgReportStats(s32 arg0) {
    extern int OSCheckHeap(void);
    s32 var_r30;
    char sp10[4];
    char spC[4];

    var_r30 = arg0;
    if (var_r30 == 0) {
        var_r30 = dbgOptions[0];
    }
    if (var_r30 != 0) {
        hsdDumpClassStat(0, 1, 1);
        objHeapGetInfo((s32 *) sp10, (s32 *) spC);
        objAllocGetTotal();
        objHeapGetFree();
        objAllocGetUsed();
        objAllocGetFree();
        HSD_ObjAllocGetUsing(&gobjAllocData);
        HSD_ObjAllocGetFreed(&gobjAllocData);
        HSD_ObjAllocGetPeak(&gobjAllocData);
        HSD_ObjDumpStat();
        dbgReportMemory();
        if (var_r30 > 2) {
            heapReport((Heap *) mainHeap);
        }
        aramFileReport(0);
        packReport(0);
    }
    HSD_GetHeap();
    if (OSCheckHeap() > 0) {
        heapCountUsed((Heap *) ((s32)mainHeap));
        heapCountFree((Heap *) mainHeap);
    }
    taskGetCount();
}

void sysReset(void) {
    padRumbleStopAll();
    HSD_VISetUserPreRetraceCallback(NULL);
    HSD_VISetUserPostRetraceCallback(NULL);
    HSD_VISetBlack(1);
    frameDraw();
    frameWait();
    frameDraw();
    frameWait();
    OSResetSystem(0, 1, 0);
loop_1:
    goto loop_1;
}

void sysCheckReset(void) {
    u32 flags = sysWork.flags;
    if ((flags & 0x10) && !(flags & 4)) {
        audioStopAllSounds();
        bgmStop();
        if (fileReqGetCount() == 0 && OSGetResetSwitchState() == 0) {
            padRumbleStopAll();
            HSD_VISetUserPreRetraceCallback(NULL);
            HSD_VISetUserPostRetraceCallback(NULL);
            HSD_VISetBlack(1);
            frameDraw();
            frameWait();
            frameDraw();
            frameWait();
            OSResetSystem(0, 1, 0);
            while (1) {
            }
        }
    }
}

void dbgPanic(void *fmt, ...) {
    VaList ap;
    va_start_(ap, fmt);
    *(s32 *)1 = 0;
}

void *dbgInitMemGraph(void) {
    extern u32 OSCheckHeap();
    GXColor sp8;
    f32 frac;
    f32 sum;
    u32 osHeapFree;
    s32 total;
    u32 *mem;
    s32 *ip = dbgMemGraph;
    f32 *fp = (f32 *)dbgMemGraph;
    s32 *p88;

    if (dbgOptions[0] <= 1) {
        return 0;
    }
    mem = hsdGetMemReport();
    HSD_GetHeap();
    osHeapFree = OSCheckHeap();
    total = (u32)(mem[0] + 0xFFFFF) >> 20;
    if (total == 0) {
        return 0;
    }
    ip[1] = 1;
    ip[2] = total;
    sp8 = memGraphColorSystem;
    ip[3] = *(s32 *)&sp8;
    ip[4] = -1;
    p88 = &ip[0x22];
    ip[0] = (s32)p88;
    ip[0x23] = 2;
    frac = (f32)(mem[1] + 0x80000) / 1048576.0f / total;
    sum = frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x24] = sum;
    ip[0x25] = *(s32 *)&sp8;
    frac = (f32)mem[2] / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x26] = sum;
    ip[0x27] = *(s32 *) &memGraphColorXfb;
    frac = (f32)mem[3] / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x28] = sum;
    ip[0x29] = *(s32 *) &memGraphColorFifo;
    frac = (f32)(mem[4] - osHeapFree) / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x2A] = sum;
    ip[0x2B] = *(s32 *) &memGraphColorHeap;
    fp[0x2C] = -1.0f;
    *p88 = 0;
    return ip;
}

void dbgPrintMemory(void) {
    extern u32 OSCheckHeap(void);
    u32 *p;
    u32 total;
    s32 n;
    s32 blk;
    u32 v;
    if (dbgOptions[0] > 1) {
        p = hsdGetMemReport();
        HSD_GetHeap();
        total = OSCheckHeap();
        v = p[0] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("TOTAL     %5.5dKB\n", v);
        v = (p[1] + 0x80000) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("SYSTEM    %5.5dKB\n", v);
        v = p[2] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("XFB       %5.5dKB\n", v);
        v = p[3] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("GXINFO    %5.5dKB\n", v);
        v = p[4] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("HEAPTOTAL %5.5dKB (%d)\n", v, p[4]);
        v = (p[4] - total) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("HEAPUSE   %5.5dKB (%d)\n", v, p[4] - total);
        v = total >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("HEAPFREE  %5.5dKB (%d)\n", v, total);
        n = 1;
        for (;;) {
            blk = (s32) OSAllocFromHeap(__OSCurrHeap, n << 17);
            if (blk == 0) break;
            OSFreeToHeap(__OSCurrHeap, (void *) blk);
            n++;
        }
        dbgPrintf("HEAPMAX   %5.5dKB (%d)\n", n << 7, n << 17);
        dbgPrintf("F_SystemAlloc (%d)\n", osHeapGetCount());
    }
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define HEAP_REPORT (void)

void dbgReportMemory(void) {
    extern u32 OSCheckHeap(void);
    u32 *p;
    u32 total;
    if (dbgOptions[0] > 1) {
        p = hsdGetMemReport();
        HSD_GetHeap();
        total = OSCheckHeap();
        HEAP_REPORT(p[0] >> 10);
        HEAP_REPORT((p[1] + 0x80000) >> 10);
        HEAP_REPORT(p[2] >> 10);
        HEAP_REPORT(p[3] >> 10);
        HEAP_REPORT(p[4] >> 10, p[4]);
        HEAP_REPORT((p[4] - total) >> 10, p[4] - total);
        HEAP_REPORT(total >> 10);
        HEAP_REPORT(osHeapGetCount());
    }
}

/* not in the game, but its string is; GUESS: name and code */
void dbgPrintTime(s32 hours, s32 minutes, s32 seconds) {
    dbgPrintf("TIME:%5.5d:%2.2d:%2.2d", hours, minutes, seconds);
}

s32 randGet(void) {
    randState = (randState * 0x41C64E6D) + 0x3039;
    return ((u32) randState >> 0x10U) & 0x7FFF;
}

void randSeed(s32 arg0) {
    s32 var_r31;

    var_r31 = arg0;
    if (var_r31 == 0) {
        var_r31 += 1;
    }
    randState = var_r31;
    srand(var_r31);
    *(s32 *)hsdRandSeedPtr = var_r31;
}
