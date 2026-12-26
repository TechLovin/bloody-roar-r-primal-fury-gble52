/* 0x8005AD58-0x8005C244. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8005AD58.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/os.h"

/* The start menu of a debug build. */
typedef struct DebugMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s16 sysMode;
    /* 0x26 */ s16 subMode;
    /* 0x28 */ s16 country;
    /* 0x2A */ s16 language;
    /* 0x2C */ s16 fileMode;
    /* 0x2E */ s16 debug;
} DebugMenu;
void F_SetMode(s32 mode);

static inline void setCountry(s32 country) {
    sysWork.country = country;
    optionsInit(&optionData);
    optionsApply(&optionData);
}

static inline void setLanguage(s32 language) {
    sysWork.language = language;
}

static inline void dispCalendarTime(void) {
    OSCalendarTime td;

    OSTicksToCalendarTime(OSGetTime(), &td);
    dbgPrintf("%4d/%2d/%2d(%d) %2d:%2d:%2d %3d%3d\n", td.year, td.mon + 1, td.mday, td.wday, td.hour, td.min, td.sec, td.msec, td.usec);
}

s32 dbgStartMenuItem(u8 *menuWork, u16 item) {
    DebugMenu *menu = (DebugMenu *)menuWork;
    s32 i;

    switch (item) {
    case 0x100:
        dbgPrintf("    START MENU\n\n");
        break;
    case 1:
        menuAdjustValue(&menu->sysMode, 0, 10, 1);
        sysWork.sysMode = menu->sysMode;
        break;
    case 0x101:
        dbgPrintf("SYS MODE  ");
        switch (menu->sysMode) {
        case 0: dbgPrintf("DEBUG\n"); break;
        case 1: dbgPrintf("START\n"); break;
        case 2: dbgPrintf("OPENING\n"); break;
        case 3: dbgPrintf("TITLE\n"); break;
        case 4: dbgPrintf("DEMO\n"); break;
        case 5: dbgPrintf("SELECT\n"); break;
        case 6: dbgPrintf("ARCADE\n"); break;
        case 7: dbgPrintf("ACTEST\n"); break;
        case 8: dbgPrintf("WATCH\n"); break;
        case 9: dbgPrintf("TEST\n"); break;
        case 10: dbgPrintf("EXIT\n"); break;
        }
        break;
    case 2:
        switch (menu->sysMode) {
        case 9:
            menuAdjustValue(&menu->subMode, 0, 10, 1);
            break;
        }
        break;
    case 0x102:
        dbgPrintf("SUB MODE  ");
        switch (menu->sysMode) {
        case 9:
            switch (menu->subMode) {
            case 0: dbgPrintf("OCHIAI\n"); break;
            case 1: dbgPrintf("SHIBA\n"); break;
            case 2: dbgPrintf("SAHO\n"); break;
            case 3: dbgPrintf("YAMA\n"); break;
            case 4: dbgPrintf("MATSU\n"); break;
            case 5: dbgPrintf("VIEWER\n"); break;
            case 6: dbgPrintf("MODEL\n"); break;
            case 7: dbgPrintf("MOTION\n"); break;
            case 8: dbgPrintf("TXG\n"); break;
            case 9: dbgPrintf("GAME\n"); break;
            case 10: dbgPrintf("ETC\n"); break;
            }
            break;
        default:
            dbgPrintf("--------\n");
            break;
        }
        dbgPrintf("\n");
        break;
    case 3:
        if (menuAdjustValue(&menu->country, 0, 3, 1)) {
            setCountry(menu->country);
        }
        break;
    case 0x103:
        dbgPrintf("COUNTRY   ");
        switch (menu->country) {
        case 0: dbgPrintf("JAPAN\n"); break;
        case 1: dbgPrintf("USA\n"); break;
        case 2: dbgPrintf("EURO\n"); break;
        case 3: dbgPrintf("ASIA\n"); break;
        }
        break;
    case 4:
        if (menuAdjustValue(&menu->language, 0, 1, 1)) {
            setLanguage(menu->language);
        }
        break;
    case 0x104:
        dbgPrintf("LANGUAGE  ");
        switch (menu->language) {
        case 0: dbgPrintf("JAPANESE\n"); break;
        case 1: dbgPrintf("ENGLISH\n"); break;
        }
        break;
    case 5:
        if (menuAdjustValue(&menu->fileMode, 0, 2, 1)) {
            fcacheClear();
            F_SetMode(menu->fileMode);
        }
        break;
    case 0x105:
        dbgPrintf("FILEMODE  ");
        switch (menu->fileMode) {
        case 0: dbgPrintf("PC READ\n"); break;
        case 1: dbgPrintf("DVD READ\n"); break;
        case 2: dbgPrintf("ROM READ\n"); break;
        }
        break;
    case 6:
        menuAdjustValue(&menu->debug, 0, 99, 1);
        dbgOptions.debug = menu->debug;
        break;
    case 0x106:
        dbgPrintf("DEBUG     %d\n", menu->debug);
        break;
    case 0x1FF:
        dbgPrintf("\n");
        dbgPrintMemory();
        dbgPrintf("MEMORY : %d %d\n", heapCountUsed(&mainHeap), heapCountFree(&mainHeap));
        dbgPrintf("TASK   : %d\n", taskGetCount());
        dbgPrintf("FCACHE : %d\n", fcacheGetCount());
        for (i = 0; i < 4; i++) {
            dbgPrintPad(&padStates[i]);
        }
        dispCalendarTime();
        break;
    default:
        return 1;
    }
    return 0;
}

s32 bootLoadTask(s32 *w, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            w[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (w[0]) {
    case 0:
        w[1] = 0;
        w[2] = 0;
        w[3] = 0;
        w[0]++;
    case 1:
        switch (w[3]) {
        case 0:
            if (packLoad("fpack/cmn0000.fpk", 2) >= 0) w[3]++;
            break;
        case 1:
            if (packLoad("fpack/game3000.fpk", 2) >= 0) w[3]++;
            break;
        case 2:
            if (packLoad("fpack/game3001.fpk", 2) >= 0) w[3]++;
            break;
        case 3:
            sndLoadCommonBanks(0, 0);
            txgLoad((s32)("cmn/0000"), 0x10800);
            mcLoadTexture("cmn/banner.tpl", 0);
            mcLoadTexture("cmn/icon.tpl", 1);
            packClose(-1);
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 2:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)("fpack/game0000.fpk"), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 3:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)("fpack/game0003.fpk"), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 4:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)("fpack/game0002.fpk"), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 5:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)("fpack/chr/cmn0000.fpk"), 0x200) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 6:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)("fpack/seq0000.fpk"), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            packOpen("fpack/seq0000.fpk", 4);
            w[3] = 0;
            w[0] = 0xB;
            break;
        }
        break;
    case 0xB:
        if (sysWork.msgTarget != 0) {
            w[0] = 0xC;
    case 0xC:
            if (w[2] > 0x78 && (padAll.pressed & 0x1100)) {
                w[0] = 0xF0;
            }
            if (w[2] > 0x168) {
                w[0] = 0xF0;
            }
        }
        break;
    case 0xF0:
        if (sysWork.msgTarget != 0) {
            sysWork.result = -1;
            w[0] = 0xF1;
    case 0xF1:
            bgmStop();
            bgmSetVolume(-1);
            taskDelete(w);
        }
        break;
    }
    if (w[0] < 0xF0) {
        textPutColor(-1);
        textPutFlagsOr(0x13);
        textPutPos(0x10, 0x48);
        textPutSize(0x20, 0x20);
        textPutString("BLOODY ROAR(R): PRIMAL FURY\n");
        textPutString("\n");
        textPutSize(0x16, 0x18);
        textPutString("(C) 2002 HUDSON SOFT / (C) EIGHTING 2002\n");
        textPutString("All rights reserved.\n");
        textPutString("Published and distributed by\n");
        textPutString("Activision Publishing, Inc. and its affiliates.\n");
        textPutString("Activision is a registered trademark of\n");
        textPutString("Activision, Inc. and its affiliates.\n");
        textPutString("All other trademarks and trade names are\n");
        textPutString("properties of their respective owners.\n");
        textPutString("\n");
        textPutSize(0x1C, 0x1C);
        textPutString("Licensed by Nintendo\n");
        textPutFlagsAnd(-4);
        textPutFlagsAnd(-0x31);
    }
    w[2]++;
    return 0;
}

s32 bootRun(s32 mode) {

    switch (mode) {
    case 1:
        break;
    case 0:
        sysWork.msgTarget = 0;
        *taskCreate(5, bootLoadTask, 0x14) = 0;
        sysWork.msgTarget = 1;
        break;
    }
    drawInit(0x100, 1);
    frameInit(0);
    frameLoopBegin();
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        sysWork.padCount = HSD_PadGetRawQueueCount();
        while (sysWork.padCount != 0) {
            padUpdate();
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            sysWork.padCount--;
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        sysWork.padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    drawExit();
    assetFreeByFlags(0xFF, 0x10000);
    return sysWork.result;
}

/* The fight between two computer players that is shown when nobody starts a game. */
typedef struct DemoTask {
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 time;
    /* 0xC */ s32 playTime; /* without pauses */
} DemoTask; /* size 0x10 */

s32 demoTask(DemoTask *p, u32 msg) {
    s32 s0, s1, s2;
    s32 t;
    if (msg != 0) {
        if (msg & 1) {
            p->state = 0xD;
            return 1;
        }
        return 0;
    }
    switch (p->state) {
    case 0: {
        s16 stages[7] = { 1, 2, 3, 4, 5, 6, 7 };
        s16 chrs[12] = { 1, 2, 3, 6, 8, 10, 11, 12, 16, 13, 14, 17 };
        gameWork.flags = 1;
        gameWork.mode = 1;
        gameWork.f14 = 3;
        gameWork.cpuLevel = 0xFF;
        s0 = stages[(u32)((u16)HSD_Rand() * 7) >> 16];
        HSD_Rand();
        s1 = chrs[(u32)((u16)HSD_Rand() * 12) >> 16];
        s2 = chrs[(u32)((u16)HSD_Rand() * 12) >> 16];
        t = ((u16)HSD_Rand() << 6) / 0x10000;
        if (t == 1 && (optionData.unlockedChrs & 4)) s1 = 7;
        if (t == 2 && (optionData.unlockedChrs & 8)) s1 = 4;
        if (t == 3 && (optionData.unlockedChrs & 1)) s1 = 9;
        if (t == 4 && (optionData.unlockedChrs & 2)) s1 = 0xF;
        if (t == 5 && (optionData.unlockedChrs & 0x10)) s1 = 5;
        t = ((u16)HSD_Rand() << 6) / 0x10000;
        if (t == 6 && (optionData.unlockedChrs & 4)) s2 = 7;
        if (t == 7 && (optionData.unlockedChrs & 8)) s2 = 4;
        if (t == 8 && (optionData.unlockedChrs & 1)) s2 = 9;
        if (t == 9 && (optionData.unlockedChrs & 2)) s2 = 0xF;
        if (t == 10 && (optionData.unlockedChrs & 0x10)) s2 = 5;
        while (s1 == s2) {
            s2 = chrs[(u32)((u16)HSD_Rand() * 12) >> 16];
        }
        gamePreload(s0, s1, 0, s2, 1, 2);
        fightCreate(0);
        gameWork.stage = s0;
        chrCreate(0, 0x10, s1, 0, 0, 0x4B, 0);
        chrCreate(1, 0x10, s2, 1, 0, 0x4B, 0);
        gameWork.chrs[0]->chrFlags |= 2;
        gameWork.chrs[1]->chrFlags |= 2;
        fadeFromTo(0, 255.0f, 0.0f, 60.0f);
        fadeFromTo(1, 0.0f, 0.0f, 0.0f);
        fadeStart(0, 4);
        p->time = 0;
        p->playTime = 0;
        p->state++;
    }
    case 1:
        p->time++;
        fadeGetDone();
        if (!(gameWork.flags & 0x81)) {
            p->playTime++;
            if (p->playTime > 0x1E && (padAll.pressed & 0x1000)) {
                sysWork.sysMode = 3;
                fadeFromTo(0, 0.0f, 255.0f, 6.0f);
                fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                fadeSetHold(0);
                fadeStart(0, 0);
                p->state = 0xB;
            }
        }
        break;
    case 0xB:
        if (fadeGetDone() & 1) {
            p->state++;
        }
        break;
    case 0xC:
        p->state++;
        taskSendAll(1);
        break;
    case 0xD:
        p->state++;
        break;
    case 0xE:
        p->state++;
        break;
    case 0xF:
        p->state++;
        break;
    case 0x10:
        p->state++;
        break;
    case 0x11:
        p->state = 0xF0;
        break;
    case 0xF0:
        p->state = 0xF1;
        break;
    case 0xF1:
        if (sysWork.sysMode != 3) {
            sysWork.sysMode = 1;
        }
        sysWork.result = -1;
        taskDelete(p);
        break;
    }
    return 0;
}

s32 titleRun(s32 mode) {
    s32 *p;

    dbgReportStats(0);
    fn_800C9A68();
    drawInit(0x100, 0);
    pauseInit(1);
    frameInit(0);
    frameLoopBegin();
    switch (mode) {
    case 0:
        titleCreate(0);
        break;
    case 1:
        p = taskCreate(5, demoTask, sizeof(DemoTask));
        *p = 0;
        rankViewCreate(0);
        break;
    }
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        if (movieGetState() == 0) {
            sysWork.padCount = HSD_PadGetRawQueueCount();
            while (sysWork.padCount != 0) {
                padUpdate();
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                sysWork.padCount--;
            }
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        sysWork.padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return sysWork.result;
}

s32 gameRun(s32 mode) {
    GSt *g;

    dbgReportStats(0);
    gameWork.flags = 1;
    if (mode >= 0) {
        gameWork.mode = mode;
    }
    g = &gameWork;
    g->f14 = 4;
    fn_800C9A68();
    drawInit(0x100, 0);
    if (g->mode == 4) {
        pauseInit(3);
    } else {
        pauseInit(2);
    }
    frameInit(0);
    frameLoopBegin();
    gameStartSelect(8, 1);
    sysWork.result = 0;
    sysWork.unk50 = 0;
    while (sysWork.result >= 0) {
        if (movieGetState() == 0) {
            sysWork.padCount = HSD_PadGetRawQueueCount();
            while (sysWork.padCount != 0) {
                padUpdate();
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                sysWork.padCount--;
            }
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        sysWork.padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    unlockRun(0);
    if (optionData.autoSave != 0) {
        mcRunSave(1);
    }
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return sysWork.result;
}
