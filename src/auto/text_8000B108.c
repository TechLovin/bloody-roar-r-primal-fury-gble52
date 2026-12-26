/* 0x8000B108-0x8000B850. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80164754.h"
#include "stdarg.h"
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
static StatNode dbgMemGraph[3];
static u32 randState;

void dbgReportStats(s32 level) {
    s32 debug;
    s32 heapSize;
    s32 heapTop;

    debug = level;
    if (debug == 0) {
        debug = dbgOptions.debug;
    }
    if (debug != 0) {
        hsdDumpClassStat(0, 1, 1);
        objHeapGetInfo(&heapSize, &heapTop);
        objAllocGetTotal();
        objHeapGetFree();
        objAllocGetUsed();
        objAllocGetFree();
        HSD_ObjAllocGetUsing(&gobjAllocData);
        HSD_ObjAllocGetFreed(&gobjAllocData);
        HSD_ObjAllocGetPeak(&gobjAllocData);
        HSD_ObjDumpStat();
        dbgReportMemory();
        if (debug > 2) {
            heapReport(&mainHeap);
        }
        aramFileReport(0);
        packReport(0);
    }
    if (OSCheckHeap(HSD_GetHeap()) > 0) {
        heapCountUsed(&mainHeap);
        heapCountFree(&mainHeap);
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
    va_list ap;
    va_start(ap, fmt);
    *(s32 *)1 = 0;
}

/* Two StatNodes, a bar and its keys, filled in as words: with the struct's fields the second one's
   address gets another register. */
StatNode *dbgInitMemGraph(void) {
    GXColor color;
    f32 frac;
    f32 sum;
    u32 osHeapFree;
    s32 total;
    HSD_MemReport *mem;
    s32 *ip = (s32 *) dbgMemGraph;
    f32 *fp = (f32 *)dbgMemGraph;
    s32 *nodeCount;

    if (dbgOptions.debug <= 1) {
        return NULL;
    }
    mem = hsdGetMemReport();
    osHeapFree = OSCheckHeap(HSD_GetHeap());
    total = (mem->total + 0xFFFFF) >> 20;
    if (total == 0) {
        return NULL;
    }
    ip[1] = 1;
    ip[2] = total;
    color = memGraphColorSystem;
    ip[3] = *(s32 *)&color;
    ip[4] = -1;
    nodeCount = &ip[0x22];
    ip[0] = (s32)nodeCount;
    ip[0x23] = 2;
    frac = (mem->system + 0x80000) / 1048576.0f / total;
    sum = frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x24] = sum;
    ip[0x25] = *(s32 *)&color;
    frac = mem->xfb / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x26] = sum;
    ip[0x27] = *(s32 *) &memGraphColorXfb;
    frac = mem->gxfifo / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x28] = sum;
    ip[0x29] = *(s32 *) &memGraphColorFifo;
    frac = (mem->heap - osHeapFree) / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x2A] = sum;
    ip[0x2B] = *(s32 *) &memGraphColorHeap;
    fp[0x2C] = -1.0f;
    *nodeCount = 0;
    return dbgMemGraph;
}

void dbgPrintMemory(void) {
    HSD_MemReport *p;
    u32 total;
    s32 n;
    s32 blk;
    u32 v;
    if (dbgOptions.debug > 1) {
        p = hsdGetMemReport();
        total = OSCheckHeap(HSD_GetHeap());
        v = p->total >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("TOTAL     %5.5dKB\n", v);
        v = (p->system + 0x80000) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("SYSTEM    %5.5dKB\n", v);
        v = p->xfb >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("XFB       %5.5dKB\n", v);
        v = p->gxfifo >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("GXINFO    %5.5dKB\n", v);
        v = p->heap >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("HEAPTOTAL %5.5dKB (%d)\n", v, p->heap);
        v = (p->heap - total) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf("HEAPUSE   %5.5dKB (%d)\n", v, p->heap - total);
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
    HSD_MemReport *p;
    u32 total;
    if (dbgOptions.debug > 1) {
        p = hsdGetMemReport();
        total = OSCheckHeap(HSD_GetHeap());
        HEAP_REPORT(p->total >> 10);
        HEAP_REPORT((p->system + 0x80000) >> 10);
        HEAP_REPORT(p->xfb >> 10);
        HEAP_REPORT(p->gxfifo >> 10);
        HEAP_REPORT(p->heap >> 10, p->heap);
        HEAP_REPORT((p->heap - total) >> 10, p->heap - total);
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
    return (randState >> 0x10U) & 0x7FFF;
}

void randSeed(s32 seed) {
    s32 state;

    state = seed;
    if (state == 0) {
        state += 1;
    }
    randState = state;
    srand(state);
    *hsdRandSeedPtr = state;
}
