/* 0x80164C90-0x80165028. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"
#include "auto/text_80164C90.h"

extern f32 perfLastStat[3];
extern f32 perfCurCPU;
extern f32 perfCurDraw;
extern f32 perfCurTotal;
extern f32 perfMaxCPU;
extern f32 perfMaxDraw;
extern f32 perfMaxTotal;
extern s32 perfMaxCPUHold;
extern s32 perfMaxDrawHold;
extern s32 perfMaxTotalHold;
extern f32 perfPeakCPU;
extern f32 perfPeakDraw;
extern f32 perfPeakTotal;
void perfUpdateMax(void) {
    perfCurCPU = perfLastStat[0];
    perfCurDraw = perfLastStat[1];
    perfCurTotal = perfLastStat[2];
    if (perfMaxCPU < perfLastStat[0] || perfMaxCPUHold-- < 0) {
        perfMaxCPU = perfLastStat[0];
        perfMaxCPUHold = 0x3C;
    }
    if (perfMaxDraw < perfLastStat[1] || perfMaxDrawHold-- < 0) {
        perfMaxDraw = perfLastStat[1];
        perfMaxDrawHold = 0x3C;
    }
    if (perfMaxTotal < perfLastStat[2] || perfMaxTotalHold-- < 0) {
        perfMaxTotal = perfLastStat[2];
        perfMaxTotalHold = 0x3C;
    }
    if (perfPeakCPU < perfLastStat[0]) {
        perfPeakCPU = perfLastStat[0];
    }
    if (perfPeakDraw < perfLastStat[1]) {
        perfPeakDraw = perfLastStat[1];
    }
    if (perfPeakTotal < perfLastStat[2]) {
        perfPeakTotal = perfLastStat[2];
    }
}

void perfSetGraph(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF3F0;
    extern s32 lbl_801FF3F4;
    extern s32 perfPeakOn;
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

void *perfGetGraph(void) {
    extern char lbl_801A8038[];
    extern char lbl_801A8090[];
    extern s32 lbl_801FF3F0;
    extern s32 lbl_801FF3F4;
    extern StatColor lbl_801FF3F8;
    extern StatColor lbl_801FF3FC;
    extern StatColor lbl_801FF400;
    extern StatColor lbl_801FF404;
    extern StatColor lbl_801FF408;
    extern StatColor lbl_801FF40C;
    extern s32 perfPeakOn;
    extern s32 sprintf(char *, char *, ...);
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
