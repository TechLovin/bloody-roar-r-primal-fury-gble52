/* 0x80164C90-0x80165028. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"
#include "auto/text_80164C90.h"
#include "sysdolphin/baselib/perf.h"
#include "stdio.h"


static char lbl_801A8038[85] = "\\c00ff00%2.3f \\cffffff%2.3f \\c00ffff%2.3f  \\c00ff00%2.3f \\cffffff%2.3f \\c00ffff%2.3f";
static char lbl_801A8090[42] = "\\c00ff00%2.3f \\cffffff%2.3f \\c00ffff%2.3f";
static s32 lbl_801FF3F0 = 4;
static s32 lbl_801FF3F4 = 1;
static f32 perfCurCPU;
static f32 perfCurDraw;
static f32 perfCurTotal;
static f32 perfMaxCPU;
static f32 perfMaxDraw;
static f32 perfMaxTotal;
static s32 perfMaxCPUHold;
static s32 perfMaxDrawHold;
static s32 perfMaxTotalHold;
static f32 perfPeakCPU;
static f32 perfPeakDraw;
static f32 perfPeakTotal;
static s32 perfPeakOn;

void perfUpdateMax(void) {
    perfCurCPU = perfLastStat.cpu_time;
    perfCurDraw = perfLastStat.draw_time;
    perfCurTotal = perfLastStat.total_time;
    if (perfMaxCPU < perfLastStat.cpu_time || perfMaxCPUHold-- < 0) {
        perfMaxCPU = perfLastStat.cpu_time;
        perfMaxCPUHold = 0x3C;
    }
    if (perfMaxDraw < perfLastStat.draw_time || perfMaxDrawHold-- < 0) {
        perfMaxDraw = perfLastStat.draw_time;
        perfMaxDrawHold = 0x3C;
    }
    if (perfMaxTotal < perfLastStat.total_time || perfMaxTotalHold-- < 0) {
        perfMaxTotal = perfLastStat.total_time;
        perfMaxTotalHold = 0x3C;
    }
    if (perfPeakCPU < perfLastStat.cpu_time) {
        perfPeakCPU = perfLastStat.cpu_time;
    }
    if (perfPeakDraw < perfLastStat.draw_time) {
        perfPeakDraw = perfLastStat.draw_time;
    }
    if (perfPeakTotal < perfLastStat.total_time) {
        perfPeakTotal = perfLastStat.total_time;
    }
}

void perfSetGraph(s32 arg0, s32 arg1, s32 arg2) {
    lbl_801FF3F0 = arg0;
    lbl_801FF3F4 = arg1;
    if (((s32) perfPeakOn == 0) && (arg2 != 0)) {
        perfPeakCPU = 0.0f;
        perfPeakDraw = 0.0f;
        perfPeakTotal = 0.0f;
    }
    perfPeakOn = arg2;
}

typedef struct StatColor { u8 r, g, b, a; } StatColor;
typedef struct StatBar { s32 cnt; StatColor col; } StatBar;
typedef struct StatKey { f32 t; StatColor col; } StatKey;
/* Display list node read by perfGraphDraw: type 0 = text, 1 = bars, 2 = keys */
typedef struct StatNode {
    struct StatNode *next;
    s32 type;
    union {
        char text[0x80];
        StatBar bar[16];
        StatKey key[16];
    } u;
} StatNode;

StatNode perfGraphItems[6];

static StatColor lbl_801FF3F8 = { 255, 255, 255, 255 };
static StatColor lbl_801FF3FC = { 255, 0, 0, 255 };
static StatColor lbl_801FF400 = { 0, 255, 0, 255 };
static StatColor lbl_801FF404 = { 0, 255, 255, 255 };
static StatColor lbl_801FF408 = { 0, 128, 128, 255 };
static StatColor lbl_801FF40C = { 192, 192, 0, 255 };

void *perfGetGraph(void) {
    s32 n = 0;

    if (lbl_801FF3F0 != 0) {
        s32 cnt = lbl_801FF3F0;
        s32 k = 0;

        perfGraphItems[0].type = 1;
        perfGraphItems[0].u.bar[k].cnt = 1;
        perfGraphItems[0].u.bar[k].col = lbl_801FF400;
        k++;
        if (cnt > 1) {
            perfGraphItems[0].u.bar[k].cnt = (cnt - 1 > 3) ? 3 : cnt - 1;
            perfGraphItems[0].u.bar[k].col = lbl_801FF40C;
            k++;
        }
        if (cnt > 4) {
            perfGraphItems[0].u.bar[k].cnt = cnt - 4;
            perfGraphItems[0].u.bar[k].col = lbl_801FF3FC;
            k++;
        }
        perfGraphItems[0].u.bar[k].cnt = -1;
        perfGraphItems[0].next = &perfGraphItems[1];

        perfGraphItems[1].type = 2;
        perfGraphItems[1].u.key[0].t = perfCurTotal / (f32)cnt;
        perfGraphItems[1].u.key[0].col = lbl_801FF404;
        perfGraphItems[1].u.key[1].t = (f32)(s32)(0.9999f + perfCurTotal) / (f32)cnt;
        perfGraphItems[1].u.key[1].col = lbl_801FF408;
        perfGraphItems[1].u.key[2].t = -1.0f;
        perfGraphItems[1].next = &perfGraphItems[2];

        perfGraphItems[2].type = 2;
        perfGraphItems[2].u.key[0].t = perfCurDraw / (f32)cnt;
        perfGraphItems[2].u.key[0].col = lbl_801FF3F8;
        perfGraphItems[2].u.key[1].t = -1.0f;
        perfGraphItems[2].next = &perfGraphItems[3];

        perfGraphItems[3].type = 2;
        perfGraphItems[3].u.key[0].t = perfCurCPU / (f32)cnt;
        perfGraphItems[3].u.key[0].col = lbl_801FF400;
        perfGraphItems[3].u.key[1].t = -1.0f;
        perfGraphItems[3].next = &perfGraphItems[4];
        n = 4;
    }
    if (lbl_801FF3F4 != 0) {
        perfGraphItems[n].type = 0;
        sprintf(perfGraphItems[n].u.text, lbl_801A8038, perfCurCPU, perfCurDraw, perfCurTotal, perfMaxCPU, perfMaxDraw, perfMaxTotal);
        perfGraphItems[n].next = &perfGraphItems[n + 1];
        n++;
        if (perfPeakOn != 0) {
            perfGraphItems[n].type = 0;
            sprintf(perfGraphItems[n].u.text, lbl_801A8090, perfPeakCPU, perfPeakDraw, perfPeakTotal);
            perfGraphItems[n].next = &perfGraphItems[n + 1];
            n++;
        }
    }
    if (n == 0) {
        return NULL;
    }
    perfGraphItems[n - 1].next = NULL;
    return perfGraphItems;
}
