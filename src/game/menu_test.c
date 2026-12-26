/* 0x800876F8-0x80087A28. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/frame.h"
#include "game/heap_task.h"
#include "game/pad_input.h"
#include "game/dbg_menu.h"
#include "game/aram_file.h"
#include "game/pack.h"
#include "game/asset.h"
#include "game/model.h"
#include "game/col_test.h"
#include "game/name_entry.h"
#include "game/select.h"
#include "game/how_to.h"
#include "game/title.h"
#include "game/rank_view.h"
#include "game/menu_test.h"
#include "game/draw_test.h"
#include "game/versus_test.h"
#include "game/d_put.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"
#include "string.h"

static u8 lbl_801AC8F0[24];

s32 menuTestRun(s32 unused0) {
    SysWork *g;
    u32 *cnt;
    s32 *res;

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
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
                taskSendAll(1);
                *res = -1;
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
        texIdSet(txgLoad("game/0160.txg", 0x800), 0x69);
        texIdSet(txgLoad("game/0120.txg", 0x800), 0x68);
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
