/* 0x800876F8-0x80087A28. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80017E34.h"
#include "auto/text_8002E124.h"
#include "auto/text_80051E30.h"
#include "auto/text_8005A654.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_800876F8.h"
#include "auto/text_80087A28.h"
#include "auto/text_8008B190.h"
#include "game/d_put.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"
#include "string.h"

static u8 lbl_801AC8F0[24];

s32 menuTestRun() {
    SysWork *g;
    u32 *cnt;
    s32 *res;
    s32 neg;

    assetReport(0);
    fn_800C9A68();
    pauseInit(1);
    frameInit(0);
    frameLoopBegin();
    drawInit(0x100, 0);
    g = &sysWork;
    res = &g->result;
    *res = 0;
    g->unk50 = 0;
    menuTestOpen(9);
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
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    menuTestClose(9);
    modelFreeAll();
    assetFreeByFlags(0xFF, 0x10000);
    return *res;
}

void menuTestOpen(u32 item) {
    s32 h;
    switch (item) {
    case 0:
        memset(lbl_801AC8F0, 0, 0x12);
        break;
    case 1:
        drawTestCreate();
        break;
    case 2:
        versusTestInit();
        break;
    case 3:
        selectCreate(0);
        break;
    case 4:
        rankViewCreate(((u16)HSD_Rand() * 3) / 65536);
        break;
    case 5:
        nameEntryCreate(0, ((u16)HSD_Rand() * 4) / 65536);
        break;
    case 6:
        howToLoad(0);
        break;
    case 7:
        aramFileSetCacheFlags(0x2000);
        h = packOpen("fpack/game0003.fpk", 0);
        texIdSet(txgLoad((s32)"game/0160.txg", 0x800), 0x69);
        texIdSet(txgLoad((s32)"game/0120.txg", 0x800), 0x68);
        packClose(h);
        aramFileSetCacheFlags(0);
        padConfigCreate(0);
        break;
    case 8:
        sndTestCreate(0);
        break;
    case 9:
        if (padAll.held & 0x400) {
            messageTestCreate(1);
        } else if (padAll.held & 0x800) {
            messageTestCreate(0);
        } else {
            messageTestCreate(0);
        }
        break;
    }
}

void menuTestClose(s32 item) {
    switch (item) {
    case 0:
    case 1:
        break;
    case 2:
        versusTestExit();
        break;
    }
}
