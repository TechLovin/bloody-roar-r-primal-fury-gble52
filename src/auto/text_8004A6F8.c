/* 0x8004A6F8-0x8004FA64. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#include <dolphin/gx.h>
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8004A6F8.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "game/ochi_put.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/video.h"
#include "stdio.h"
#include "string.h"


/* The menus. result goes to sysWork.menuResult at the end; pad is the controller that opened the
   menu, negative after a controller error. */
typedef struct PauseDebug {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 result;
    /* 0x24 */ s32 pad;
} PauseDebug; /* size 0x28 */

typedef struct ScreenMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 result;
    /* 0x24 */ s16 resolution;
    /* 0x26 */ s16 buffer;
    /* 0x28 */ s16 gamma;
    /* 0x2A */ s16 snapshot;
    /* 0x2C */ s16 zList;
    /* 0x2E */ s16 zSort;
} ScreenMenu; /* size 0x30 */

typedef struct GameMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 result;
    /* 0x24 */ s16 stage;
    /* 0x26 */ s16 stageTouch;
    /* 0x28 */ s16 gauge;
    /* 0x2A */ s16 effect;
    /* 0x2C */ s16 moji;
    /* 0x2E */ s16 shadow;
    /* 0x30 */ s16 light;
    /* 0x32 */ s16 cpu;
    /* 0x34 */ s16 fog;
    /* 0x36 */ s16 player; /* whose values the next three are */
    /* 0x38 */ s16 disp;
    /* 0x3A */ s16 mess;
    /* 0x3C */ s16 touch;
} GameMenu; /* size 0x40 */

typedef struct PauseMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 result;
    /* 0x28 */ s32 pad;
} PauseMenu; /* size 0x2C */

typedef struct TrainingMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 step;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 result;
    /* 0x28 */ s32 pad;
    /* 0x2C */ s16 action;
    /* 0x2E */ s16 allDisplay;
    /* 0x30 */ s16 block;
    /* 0x32 */ s16 inputDisplay;
    /* 0x34 */ s16 quickRecovery;
    /* 0x36 */ s16 airRecovery;
    /* 0x38 */ s16 counterHit;
    /* 0x3A */ s16 beastorize;
    /* 0x3C */ s16 evadeThrows;
    /* 0x3E */ s16 risingAttack;
    /* 0x40 */ s16 gaugeRecovery;
} TrainingMenu; /* size 0x44 */

/* The pages opened from the pause and training menus. */
typedef struct PausePadConfig {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 result;
    /* 0x08 */ s32 timer;
    /* 0x0C */ DbgMenu *menu;
} PausePadConfig;

typedef struct PauseQuit {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 result;
    /* 0x08 */ DbgMenu *menu;
    /* 0x0C */ PadInput *pad;
    /* 0x10 */ s16 sel;
} PauseQuit;

s32 pauseScreenOpen(DbgMenu *parent);
s32 pauseScreenTask(ScreenMenu *p, u32 msg);
s32 pauseGameOpen(DbgMenu *parent);
s32 pauseGameTask(GameMenu *p, u32 msg);
s32 pauseGameItem(GameMenu *p, u16 item);
s16 pauseDebugUpdate(void *work, PadInput *b);
s32 pauseDebugInit(void) {
    PauseDebug *p = (PauseDebug *) heapAlloc(&mainHeap, sizeof(PauseDebug));
    pauseState.update = (s32 (*)(void *, PadInput *)) pauseDebugUpdate;
    pauseState.data = p;
    p->step = 0;
    return 0;
}

s16 pauseDebugUpdate(void *work, PadInput *b) {
    PauseDebug *a = work;
    u32 t;
    switch (a->step) {
    case 0:
        a->result = 0;
        a->pad = -1;
        dbgMenuInit(&a->menu, (void *)pauseDebugItem, 6);
        a->menu.moveKind = 1;
        a->menu.arg = a;
        a->step++;
        break;
    case 1:
        if (pauseState.state == 0) {
            if ((b->pressed & 0x1000) || b->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                pauseState.state = 0xF;
                pauseState.step = 0;
                a->menu.cursor = 1;
                a->menu.state = 0;
                if (padStates[1].pressed & 0x1000) {
                    a->pad = 1;
                }
                if (padStates[0].pressed & 0x1000) {
                    a->pad = 0;
                }
                if (b->err < 0) {
                    a->pad = -1 - b->err;
                }
            }
            pauseState.active = pauseState.state ^ pauseState.step;
        } else if (pauseState.state > 0) {
            if (a->pad >= 0) {
                b->pressed = padStates[a->pad].pressed;
                b->repeat = padStates[a->pad].repeat;
                b->held = padStates[a->pad].held;
            }
            pauseState.step = 0;
            if (a->menu.state != 0xF8) {
                if (!(b->held & 0x60)) {
                    dbgMenuRun(&a->menu);
                }
                t = b->pressed & 0x1000;
                if (t != 0 && (b->held & 0x10)) {
                    sndRequest(0x300, 5, 0x7F00, 0);
                    a->step = 0xF0;
                } else if (a->menu.cursor == 1) {
                    if (t != 0) {
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState.state = -4;
                        pauseState.step = 0;
                        pauseState.active = 0xF;
                    } else {
                        if (b->repeat & 0x10) {
                            pauseState.step = 0xF;
                        }
                        pauseState.active = pauseState.state ^ pauseState.step;
                    }
                } else if (t != 0) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    a->menu.state = 0xF8;
                    switch (a->menu.cursor) {
                    case 2:
                        pauseScreenOpen(&a->menu);
                        break;
                    case 3:
                        pauseGameOpen(&a->menu);
                        break;
                    case 4:
                        heapReport(&mainHeap);
                        a->menu.state = 0;
                        break;
                    case 5:
                        taskReport();
                        assetReport(0);
                        modelReport(1);
                        a->menu.state = 0;
                        break;
                    case 6:
                        hsdDumpClassStat(0, 1, 1);
                        HSD_ObjAllocGetUsing(&gobjProcAllocData);
                        HSD_ObjAllocGetFreed(&gobjProcAllocData);
                        HSD_ObjAllocGetPeak(&gobjProcAllocData);
                        HSD_ObjDumpStat();
                        a->menu.state = 0;
                        break;
                    default:
                        a->menu.state = 0;
                        break;
                    }
                    pauseState.active = pauseState.state ^ pauseState.step;
                }
            }
        } else {
            if (pauseState.state < 0) {
                pauseState.state++;
            }
            pauseState.active = 0xF;
        }
        break;
    case 0xF0:
        a->step++;
    case 0xF1:
        a->step = -1;
        sysWork.menuResult = a->result;
        pauseState.update = NULL;
        pauseState.data = NULL;
        heapFree(&mainHeap, a);
        return -1;
    }
    return pauseState.active;
}

s32 pauseDebugItem(s32 unused0, u16 item) {
    switch (item) {
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 0x1FF:
        break;
    case 0x100: dbgPrintf("  DEBUG PAUSE\n"); break;
    case 0x101: dbgPrintf("CONTINUE\n"); break;
    case 0x102: dbgPrintf("SCREEN\n"); break;
    case 0x103: dbgPrintf("GAME\n"); break;
    case 0x104: dbgPrintf("MEMORY\n"); break;
    case 0x105: dbgPrintf("TASK\n"); break;
    case 0x106: dbgPrintf("GOBJ\n"); break;
    default:
        return 1;
    }
    return 0;
}

s32 pauseScreenOpen(DbgMenu *parent) {
    ScreenMenu *p = (ScreenMenu *) taskCreateFirst(0xA, pauseScreenTask, sizeof(ScreenMenu));
    p->step = 0;
    p->menu.parent = parent;
    return 0;
}

s32 pauseScreenTask(ScreenMenu *p, u32 msg) {
    DbgMenu *parent;
    if (msg != 0) {
        return 0;
    }
    switch (p->step) {
    case 0:
        p->result = 0;
        dbgMenuInit(&p->menu, (void *) ((s32)pauseScreenItem), 6);
        p->menu.moveKind = 1;
        p->menu.arg = p;
        p->resolution = videoConfig.resolution;
        p->buffer = videoConfig.buffer;
        p->gamma = videoConfig.gamma;
        p->zList = videoConfig.zList;
        p->zSort = videoConfig.zSort;
        p->snapshot = 0;
        p->step = p->step + 1;
        break;
    case 1:
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            p->step = 0xF0;
            p->result = 0;
        }
        dbgMenuRun(&p->menu);
        break;
    case 0xF0:
        p->step = p->step + 1;
    case 0xF1: {
        SysWork *g = (void *)&sysWork; /* needs the cast: without it 8 bytes more frame */
        p->step = -1;
        g->menuResult = p->result;
        g->msgTarget = g->msgTarget + 1;
        parent = p->menu.parent;
        if (parent != NULL) {
            parent->state = 0;
        }
        taskDelete(p);
        break;
    }
    }
    return 0;
}

s32 pauseScreenItem(void *menuArg, u32 itemNo) {
    static GXRenderModeObj *renderModes[] = {
        &GXNtsc240Ds,
        &GXNtsc240DsAa,
        &GXNtsc240Int,
        &GXNtsc240IntAa,
        &GXNtsc480IntDf,
        &GXNtsc480Int,
        &GXNtsc480IntAa,
        &GXNtsc480Prog,
        &GXNtsc480ProgAa,
    };
    static char *renderModeNames[] = {
        "NTSC_240_DS",
        "NTSC_240_DS_AA",
        "NTSC_240_INT",
        "NTSC_240_INT_AA",
        "NTSC_480_INT_DF",
        "NTSC_480_INT",
        "NTSC_480_INT_AA",
        "NTSC_480_PROG",
        "NTSC_480_PROG_AA",
    };
    static char *bufferNames[] = { "SINGLE BUFFER", "DOUBLE BUFFER", "TRIPLE BUFFER" };
    static char *gammaNames[] = { "1.0", "1.7", "2.2" };
    ScreenMenu *menu = menuArg;
    s16 *work = menuArg;
    u16 item = itemNo;

    switch (item) {
    case 0x100:
        dbgPrintf("  SCREEN MENU\n");
        break;
    case 0x1FF:
        break;
    case 1:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->resolution, 0, 8, 1)) {
            videoConfig.resolution = menu->resolution;
            HSD_VISetConfigure(renderModes[menu->resolution]);
        }
        break;
    case 0x101:
        dbgPrintf("RESOLUTION %s\n", renderModeNames[menu->resolution]);
        break;
    case 2:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->buffer, 0, 2, 1)) {
            videoConfig.buffer = menu->buffer;
        }
        break;
    case 0x102:
        dbgPrintf("BUFFER     %s\n", bufferNames[menu->buffer]);
        break;
    case 3:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->gamma, 0, 2, 1)) {
            videoConfig.gamma = menu->gamma;
            HSD_VIData.current.vi.gamma = menu->gamma;
        }
        break;
    case 0x103:
        dbgPrintf("GAMMA      %s\n", gammaNames[menu->gamma]);
        break;
    case 4:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->zList, 0, 1, 1)) {
            videoConfig.zList = menu->zList;
        }
        break;
    case 0x104:
        dbgPrintf("Z LIST     ");
        dbgPrintOnOff((s32)work, menu->zList);
        break;
    case 5:
        if (!(padAll.held & 0xF) && menuAdjustValue(&menu->zSort, 0, 1, 1)) {
            videoConfig.zSort = menu->zSort;
        }
        break;
    case 0x105:
        dbgPrintf("Z SORT     ");
        dbgPrintOnOff((s32)work, menu->zSort);
        break;
    case 6:
        if (!(padAll.held & 0xF)) {
            menuAdjustValue(&menu->snapshot, 0, 0xFF, 1);
        }
        break;
    case 0x106:
        dbgPrintf("SNAPSHOT   %d\n", menu->snapshot);
        break;
    default:
        return 1;
    }
    return 0;
}

void pauseGameLoad(GameMenu *p) {
    switch (p->player) {
    case 0:
        p->disp = dbgOptions.disp[0];
        p->mess = dbgOptions.mess[0];
        p->touch = dbgOptions.touch[0];
        break;
    case 1:
        p->disp = dbgOptions.disp[1];
        p->mess = dbgOptions.mess[1];
        p->touch = dbgOptions.touch[1];
        break;
    case 2:
        p->disp = dbgOptions.disp[2];
        p->mess = dbgOptions.mess[2];
        p->touch = dbgOptions.touch[2];
        break;
    case 3:
        p->disp = dbgOptions.disp[3];
        p->mess = dbgOptions.mess[3];
        p->touch = dbgOptions.touch[3];
        break;
    }
}

void pauseGameStore(GameMenu *p) {
    switch (p->player) {
    case 0:
        dbgOptions.disp[0] = p->disp;
        dbgOptions.mess[0] = p->mess;
        dbgOptions.touch[0] = p->touch;
        break;
    case 1:
        dbgOptions.disp[1] = p->disp;
        dbgOptions.mess[1] = p->mess;
        dbgOptions.touch[1] = p->touch;
        break;
    case 2:
        dbgOptions.disp[2] = p->disp;
        dbgOptions.mess[2] = p->mess;
        dbgOptions.touch[2] = p->touch;
        break;
    case 3:
        dbgOptions.disp[3] = p->disp;
        dbgOptions.mess[3] = p->mess;
        dbgOptions.touch[3] = p->touch;
        break;
    }
}

s32 pauseGameOpen(DbgMenu *parent) {
    GameMenu *p = (GameMenu *) taskCreateFirst(0xA, pauseGameTask, sizeof(GameMenu));
    p->step = 0;
    p->menu.parent = parent;
    return 0;
}

s32 pauseGameTask(GameMenu *p, u32 msg) {
    u32 *flags;
    DbgMenu *parent;
    if (msg != 0) {
        return 0;
    }
    switch (p->step) {
    case 0:
        p->result = 0;
        dbgMenuInit(&p->menu, (void *) ((s32)pauseGameItem), 0xD);
        p->menu.moveKind = 1;
        p->menu.arg = p;
        p->stage = dbgOptions.stageDisp;
        p->stageTouch = dbgOptions.stageTouch;
        flags = &dbgOptions.flags;
        p->gauge = (*flags & DBG_GAUGE) ? 1 : 0;
        p->effect = (*flags & DBG_EFFECT) ? 1 : 0;
        p->moji = (*flags & DBG_MOJI) ? 1 : 0;
        p->shadow = (*flags & DBG_SHADOW) ? 1 : 0;
        p->light = (*flags & DBG_LIGHT) ? 1 : 0;
        p->cpu = (*flags & DBG_CPU) ? 1 : 0;
        p->fog = (*flags & DBG_FOG) ? 1 : 0;
        p->player = 0;
        p->step = p->step + 1;
        break;
    case 1:
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            p->step = 0xF0;
            p->result = 0;
        }
        dbgMenuRun(&p->menu);
        break;
    case 0xF0:
        p->step = p->step + 1;
    case 0xF1: {
        SysWork *g = (void *)&sysWork; /* needs the cast: without it 8 bytes more frame */
        p->step = -1;
        g->menuResult = p->result;
        g->msgTarget = g->msgTarget + 1;
        parent = p->menu.parent;
        if (parent != NULL) {
            parent->state = 0;
        }
        taskDelete(p);
        break;
    }
    }
    return 0;
}

s32 pauseGameItem(GameMenu *p, u16 item) {
    pauseGameLoad(p);
    switch (item) {
    case 0x100:
        dbgPrintf("  GAME DISP\n");
        break;
    case 1:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->player, 0, 3, 1);
            pauseGameLoad(p);
        }
        break;
    case 0x101:
        dbgPrintf("PLAYER  %d\n", p->player);
        break;
    case 2:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->disp, 0, 3, 1);
            pauseGameStore(p);
        }
        break;
    case 0x102:
        dbgPrintf("DISP    ");
        switch (p->disp) {
        case 0: dbgPrintf("OFF\n"); break;
        case 1: dbgPrintf("MODEL\n"); break;
        case 2: dbgPrintf("PIVOT\n"); break;
        case 3: dbgPrintf("MODEL&PIVOT\n"); break;
        }
        break;
    case 3:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->mess, 0, 0xf, 1);
            pauseGameStore(p);
        }
        break;
    case 0x103:
        dbgPrintf("MESS    ");
        switch (p->mess) {
        case 0: dbgPrintf("-----\n"); break;
        case 1: dbgPrintf("GAME \n"); break;
        case 2: dbgPrintf("POS  \n"); break;
        case 3: dbgPrintf("PAD  \n"); break;
        case 4: dbgPrintf("MOVE \n"); break;
        case 5: dbgPrintf("SPATK\n"); break;
        case 6: dbgPrintf("COMBO\n"); break;
        case 7: dbgPrintf("FLAG \n"); break;
        case 8: dbgPrintf("ACT  \n"); break;
        case 9: dbgPrintf("ATK  \n"); break;
        case 10: dbgPrintf("LIFE \n"); break;
        case 11: dbgPrintf("HIT  \n"); break;
        case 12: dbgPrintf("CPU  \n"); break;
        case 13: dbgPrintf("MOT  \n"); break;
        case 14: dbgPrintf("ATK2 \n"); break;
        default: dbgPrintf("-----\n"); break;
        }
        break;
    case 4:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->touch, 0, 7, 1);
            pauseGameStore(p);
        }
        break;
    case 0x104:
        dbgPrintf("TOUCH   ");
        switch (p->touch) {
        case 0: dbgPrintf("(---)\n"); break;
        case 1: dbgPrintf("(--A)\n"); break;
        case 2: dbgPrintf("(-D-)\n"); break;
        case 3: dbgPrintf("(-DA)\n"); break;
        case 4: dbgPrintf("(B--)\n"); break;
        case 5: dbgPrintf("(B-A)\n"); break;
        case 6: dbgPrintf("(BD-)\n"); break;
        case 7: dbgPrintf("(BDA)\n"); break;
        }
        break;
    case 5:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->stage, 0, 3, 1);
            dbgOptions.stageDisp = p->stage;
        }
        break;
    case 0x105:
        dbgPrintf("STAGE   ");
        switch (p->stage) {
        case 0: dbgPrintf("OFF\n"); break;
        case 1: dbgPrintf("MODEL\n"); break;
        case 2: dbgPrintf("PIVOT\n"); break;
        case 3: dbgPrintf("MODEL&PIVOT\n"); break;
        }
        break;
    case 6:
        if (!(padAll.held & 0xf)) {
            menuAdjustValue(&p->stageTouch, 0, 7, 1);
            dbgOptions.stageTouch = p->stageTouch;
        }
        break;
    case 0x106:
        dbgPrintf("TOUCH   ");
        switch (p->stageTouch) {
        case 0: dbgPrintf("(---)\n"); break;
        case 1: dbgPrintf("(--R)\n"); break;
        case 2: dbgPrintf("(-W-)\n"); break;
        case 3: dbgPrintf("(-WR)\n"); break;
        case 4: dbgPrintf("(O--)\n"); break;
        case 5: dbgPrintf("(O-R)\n"); break;
        case 6: dbgPrintf("(OW-)\n"); break;
        case 7: dbgPrintf("(OWR)\n"); break;
        }
        break;
    case 7:
        if (menuAdjustValue(&p->gauge, 0, 1, 1)) {
            if (p->gauge != 0) dbgOptions.flags |= DBG_GAUGE; else dbgOptions.flags &= ~DBG_GAUGE;
        }
        break;
    case 0x107:
        dbgPrintf("GAUGE   ");
        dbgPrintOnOff((s32)p, p->gauge);
        break;
    case 8:
        if (menuAdjustValue(&p->effect, 0, 1, 1)) {
            if (p->effect != 0) dbgOptions.flags |= DBG_EFFECT; else dbgOptions.flags &= ~DBG_EFFECT;
        }
        break;
    case 0x108:
        dbgPrintf("EFFECT  ");
        dbgPrintOnOff((s32)p, p->effect);
        break;
    case 9:
        if (menuAdjustValue(&p->moji, 0, 1, 1)) {
            if (p->moji != 0) dbgOptions.flags |= DBG_MOJI; else dbgOptions.flags &= ~DBG_MOJI;
        }
        break;
    case 0x109:
        dbgPrintf("MOJI    ");
        dbgPrintOnOff((s32)p, p->moji);
        break;
    case 10:
        if (menuAdjustValue(&p->shadow, 0, 1, 1)) {
            if (p->shadow != 0) dbgOptions.flags |= DBG_SHADOW; else dbgOptions.flags &= ~DBG_SHADOW;
        }
        break;
    case 0x10a:
        dbgPrintf("SHADOW  ");
        dbgPrintOnOff((s32)p, p->shadow);
        break;
    case 11:
        if (menuAdjustValue(&p->light, 0, 1, 1)) {
            if (p->light != 0) dbgOptions.flags |= DBG_LIGHT; else dbgOptions.flags &= ~DBG_LIGHT;
            if (p->light != 0) lightShowAll(0); else lightHideAll(0);
        }
        break;
    case 0x10b:
        dbgPrintf("LIGHT   ");
        dbgPrintOnOff((s32)p, p->light);
        break;
    case 12:
        if (menuAdjustValue(&p->fog, 0, 1, 1)) {
            if (p->fog != 0) dbgOptions.flags |= DBG_FOG; else dbgOptions.flags &= ~DBG_FOG;
        }
        break;
    case 0x10c:
        dbgPrintf("FOG     ");
        dbgPrintOnOff((s32)p, p->fog);
        break;
    case 13:
        if (menuAdjustValue(&p->cpu, 0, 1, 1)) {
            if (p->cpu != 0) dbgOptions.flags |= DBG_CPU; else dbgOptions.flags &= ~DBG_CPU;
        }
        break;
    case 0x10d:
        dbgPrintf("CPU     ");
        dbgPrintOnOff((s32)p, p->cpu);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

s32 pausePadConfigTask(PausePadConfig *p, u32 msg) {
    if (msg != 0) {
        return 0;
    }
    if (p->timer != 0) {
        p->timer = p->timer - 1;
        return 0;
    }
    switch (p->state) {
    case 0:
        padConfigCreate(0);
        p->result = 0;
        p->state = 1;
        if (p->menu != NULL) {
            p->menu->state = 0xF8;
        }
        break;
    case 1:
        if (sysWork.menuResult == 1) {
            p->timer = 0x14;
            p->state = 0xF0;
        }
        break;
    case 0xF0:
        p->state = p->state + 1;
    case 0xF1:
        p->state = -1;
        if (p->menu != NULL) {
            p->menu->state = 0xF9;
        }
        sysWork.menuResult = p->result;
        taskDelete(p);
        break;
    }
    return 0;
}

s32 pauseQuitTask(PauseQuit *p, u32 msg) {
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    char buf[0x50];
    s32 size[2];
    s32 len;
    u32 col;
    if (msg != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->result = 0;
        p->sel = 1;
        p->state = 1;
        if (p->menu != NULL) {
            p->menu->state = 0xF8;
        }
        break;
    case 1:
        sprintf(buf, "YES   ");
        len = strlen(buf);
        textPutSprite(0, (s32)(textMeasureString(buf, 0x12, 0x12, 0, 0, (f32 *) size) - 9.0f), 0x58, 0xA0, (len + 1) * 0x12, 0x3A, 0);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutSize(0x12, 0x12);
        textPutPos(0x125, 0x60);
        textPutStringPtr((u32)"QUIT\n");
        col = 0xA0A0A0FF;
        if (p->sel == 0) {
            col = 0xFF8020FF;
        }
        textPutColor(col);
        textPutPos(0x113, 0x76);
        textPutStringPtr((u32)"YES   \n");
        col = 0xA0A0A0FF;
        if (p->sel != 0) {
            col = 0xFF8020FF;
        }
        textPutColor(col);
        textPutPos(0x113, 0x76);
        textPutStringPtr((u32)"    NO\n");
        textPutFlagsAnd(-3);
        if (p->pad->repeat & 0xC0003) {
            sndRequest(0x300, 8, 0x7F00, 0);
            p->sel ^= 1;
        }
        if (p->pad->pressed & 0x100) {
            p->result = p->sel;
            p->state = 0xF0;
        }
        if (p->pad->pressed & 0x200) {
            p->result = 2;
            p->state = 0xF0;
        }
        break;
    case 0xF0:
        if (p->result == 0) {
            sysWork.flags |= 0x20;
        }
        if (p->result == 0) {
            sndRequest(0x300, 6, 0x7F00, 0);
        } else {
            sndRequest(0x300, 5, 0x7F00, 0);
        }
        p->state++;
    case 0xF1:
        p->state = -1;
        if (p->menu != NULL) {
            p->menu->state = 0xF9;
        }
        sysWork.menuResult = p->result;
        taskDelete(p);
        break;
    }
    return 0;
}

s16 pauseMenuUpdate(PauseMenu *a, PadInput *b);
s32 pauseMenuInit(void) {
    PauseMenu *p = (PauseMenu *) heapAlloc(&mainHeap, sizeof(PauseMenu));
    pauseState.update = (s32 (*)(void *, PadInput *)) pauseMenuUpdate;
    pauseState.data = p;
    p->step = 0;
    return 0;
}

s16 pauseMenuUpdate(PauseMenu *a, PadInput *b) {
    DbgMenu *menu = &a->menu;

    switch (a->step) {
    case 0:
        a->result = 0;
        dbgMenuInit(menu, (void *) ((s32)pauseMenuItem), 3);
        a->menu.cursorKind = 0xFF;
        a->menu.moveKind = 0;
        a->menu.arg = a;
        a->step++;
        break;
    case 1:
        if (pauseState.state == 0) {
            if ((b->pressed & 0x1000) || b->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                padRumbleStopAll();
                pauseState.state = 0xF;
                pauseState.step = 0;
                a->menu.cursor = 1;
                a->menu.state = 0;
                bgmSetVolume(0);
                pauseState.padConfig = padSetConfig((PadConfig *) 1);
                if (padStates[1].pressed & 0x1000) {
                    a->pad = 1;
                }
                if (padStates[0].pressed & 0x1000) {
                    a->pad = 0;
                }
                if (b->err < 0) {
                    a->pad = -1 - b->err;
                }
            }
            pauseState.active = pauseState.state ^ pauseState.step;
        } else if (pauseState.state > 0) {
            if (a->pad >= 0) {
                b->pressed = padStates[a->pad].pressed;
                b->repeat = padStates[a->pad].repeat;
                b->held = padStates[a->pad].held;
            }
            pauseState.step = 0;
            if (a->menu.state == 0xF9) {
                a->menu.state = 0;
                if (a->menu.cursor == 3 && sysWork.menuResult == 0) {
                    fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 0);
                    bgmSetVolume(-1);
                    a->timer = 0;
                    a->step++;
                    break;
                }
            }
            if (a->menu.state != 0xF8) {
                if (!(b->held & 0x60)) {
                    dbgMenuRun(menu);
                }
                if ((b->pressed & 0x200) || (b->pressed & 0x1000)) {
                    goto decide;
                }
                if (a->menu.cursor == 1) {
                    if (b->pressed & 0x100) {
decide:
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState.state = -10;
                        pauseState.step = 0;
                        pauseState.active = 0xF;
                    } else {
                        pauseState.active = pauseState.state ^ pauseState.step;
                    }
                } else if (b->pressed & 0x100) {
                    PausePadConfig *config;
                    PauseQuit *quit;
                    a->menu.state = 0xF8;
                    switch (a->menu.cursor) {
                    case 2:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        config = (PausePadConfig *) taskCreate(10, pausePadConfigTask, sizeof(PausePadConfig));
                        config->state = 0;
                        config->timer = 0;
                        config->menu = &a->menu;
                        break;
                    case 3:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        quit = (PauseQuit *) taskCreate(10, pauseQuitTask, sizeof(PauseQuit));
                        quit->state = 0;
                        quit->pad = b;
                        quit->menu = &a->menu;
                        break;
                    default:
                        a->menu.state = 0;
                        break;
                    }
                    pauseState.active = pauseState.state ^ pauseState.step;
                }
            }
        } else {
            if (pauseState.state < 0) {
                pauseState.state++;
            }
            if (pauseState.state == 0) {
                bgmSetVolume(-1);
                padSetConfig(pauseState.padConfig);
            }
            pauseState.active = 0xF;
        }
        break;
    case 2:
        a->timer++;
        if (a->timer > 10) {
            a->step = 0xF0;
        }
        break;
    case 0xF0:
        a->step++;
    case 0xF1:
        a->step = -1;
        sysWork.menuResult = a->result;
        pauseState.update = NULL;
        pauseState.data = NULL;
        heapFree(&mainHeap, a);
        return -1;
    }
    return pauseState.active;
}

s32 pauseMenuItem(void *menu, u16 item) {
    void textPutSprite(s32, s32, s32, s32, s32, s32, s32); /* used differently here than in its header */
    char buf[0x58];
    s32 size[2];
    s32 id = item;
    s32 color;
    s32 x;
    s32 y;
    s32 row;
    s32 len;

    color = 0xA0A0A0FF;
    if (id == ((DbgMenu *) menu)->cursor + 0x100) {
        color = 0xFF8020FF;
    }
    row = id - 0x100;
    x = 0x11C;
    y = 0x60;
    if (row != 0) {
        x -= 0x50;
        y += row * 0x12 + 4;
    }
    textPutSize(0x12, 0x12);
    textPutColor(color);
    textPutPos(x, y);
    switch (id) {
    case 0x100:
        sprintf(buf, "CONTROLLER CONFIGURATION");
        len = strlen(buf);
        textPutSprite(0, (s32) (textMeasureString(buf, 0x12, 0x12, 0, 0, (f32 *) size) - 9.0f), y - 9, 0xA0, (len + 1) * 0x12, 0x5E, 0);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutStringPtr("PAUSE\n");
        textPutFlagsAnd(-3);
        break;
    case 0x101:
        textPutFlagsOr(2);
        textPutStringPtr("RESUME\n");
        textPutFlagsAnd(-3);
        break;
    case 0x102:
        textPutFlagsOr(2);
        textPutStringPtr("CONTROLLER CONFIGURATION\n");
        textPutFlagsAnd(-3);
        break;
    case 0x103:
        textPutFlagsOr(2);
        textPutStringPtr("QUIT\n");
        textPutFlagsAnd(-3);
        break;
    case 1:
    case 2:
    case 3:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

s16 trainingMenuUpdate(TrainingMenu *a0, PadInput *a1);
s32 trainingMenuItem(TrainingMenu *a, u16 item);
s32 trainingMenuInit(void) {
    TrainingMenu *p = (TrainingMenu *) heapAlloc(&mainHeap, sizeof(TrainingMenu));
    pauseState.update = (s32 (*)(void *, PadInput *)) trainingMenuUpdate;
    pauseState.data = p;
    p->step = 0;
    p->action = 0;
    p->allDisplay = 1;
    p->block = 0;
    p->inputDisplay = 1;
    p->quickRecovery = 0;
    p->airRecovery = 0;
    p->counterHit = 0;
    p->beastorize = 0;
    p->evadeThrows = 0;
    p->risingAttack = 0;
    p->gaugeRecovery = 0;
    return 0;
}

s16 trainingMenuUpdate(TrainingMenu *a0, PadInput *a1)
{
    DbgMenu *menu = &a0->menu;

    switch (a0->step) {
    case 0:
        a0->result = 0;
        dbgMenuInit(menu, (void *) ((s32)trainingMenuItem), 0xF);
        a0->menu.cursorKind = 0xFF;
        a0->menu.moveKind = 0;
        a0->menu.arg = a0;
        a0->step++;
        break;
    case 1:
        if (a0->action == 0xB || a0->action == 0xC) {
            if (gameWork.fight->flags & 0x01000000) {
                gameWork.fight->flags |= 0x800000;
            } else if (a0->inputDisplay != 0) {
                gameWork.fight->flags &= ~0x800000;
            } else {
                gameWork.fight->flags |= 0x800000;
            }
        } else if (a0->inputDisplay != 0) {
            gameWork.fight->flags &= ~0x800000;
        } else {
            gameWork.fight->flags |= 0x800000;
        }
        if (pauseState.state == 0) {
            if ((a1->pressed & 0x1000) || a1->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                padRumbleStopAll();
                pauseState.state = 0xF;
                pauseState.step = 0;
                a0->menu.cursor = 1;
                a0->menu.state = 0;
                bgmSetVolume(0);
                pauseState.padConfig = padSetConfig((PadConfig *) 1);
                if (padStates[1].pressed & 0x1000) {
                    a0->pad = 1;
                }
                if (padStates[0].pressed & 0x1000) {
                    a0->pad = 0;
                }
                if (a1->err < 0) {
                    a0->pad = -1 - a1->err;
                }
            }
            pauseState.active = pauseState.state ^ pauseState.step;
        } else if (pauseState.state > 0) {
            if (a0->pad >= 0) {
                a1->pressed = padStates[a0->pad].pressed;
                a1->repeat = padStates[a0->pad].repeat;
                a1->held = padStates[a0->pad].held;
            }
            pauseState.step = 0;
            if (a0->menu.state == 0xF9) {
                a0->menu.state = 0;
                if (a0->menu.cursor == 0xD) {
                    if (sysWork.menuResult == 1) {
                        pauseState.state = 0;
                        pauseState.step = 0;
                        pauseState.active = 0xF;
                        a0->timer = 0;
                        a0->step = 3;
                    }
                } else if (a0->menu.cursor == 0xF && sysWork.menuResult == 0) {
                    fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 0);
                    bgmSetVolume(-1);
                    a0->timer = 0;
                    a0->step++;
                    break;
                }
            }
            if (a0->menu.state != 0xF8) {
                if (!(a1->held & 0x60)) {
                    dbgMenuRun(menu);
                }
                if ((a1->pressed & 0x200) || (a1->pressed & 0x1000)) {
                    goto decide;
                }
                if (a0->menu.cursor == 1) {
                    if (a1->pressed & 0x100) {
decide:
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState.state = -10;
                        pauseState.step = 0;
                        pauseState.active = 0xF;
                        gameWork.fight->flags &= ~0x01800000;
                        sysWork.msgArgs[0] = 0;
                        sysWork.msgArgs[1] = a0->action + 0x11;
                        sysWork.msgArgs[2] = 0;
                        if (a0->block != 0) {
                            if (a0->block == 2) {
                                sysWork.msgArgs[2] |= 1;
                            }
                            sysWork.msgArgs[2] |= 2;
                        }
                        if (a0->quickRecovery != 0) {
                            sysWork.msgArgs[2] |= 4;
                        }
                        if (a0->airRecovery != 0) {
                            if (a0->airRecovery & 8) {
                                sysWork.msgArgs[2] |= 0x400;
                                sysWork.msgArgs[2] |= ((a0->airRecovery & 7) + 1) << 7;
                            } else {
                                sysWork.msgArgs[2] |= a0->airRecovery << 7;
                            }
                        }
                        if (a0->counterHit != 0) {
                            if (a0->counterHit == 2) {
                                sysWork.msgArgs[2] |= 0x20;
                            }
                            sysWork.msgArgs[2] |= 0x10;
                        }
                        if (a0->beastorize != 0) {
                            if (a0->beastorize == 2) {
                                sysWork.msgArgs[2] |= 0x10000;
                            }
                            sysWork.msgArgs[2] |= 8;
                        }
                        if (a0->evadeThrows != 0) {
                            sysWork.msgArgs[2] |= a0->evadeThrows << 11;
                        }
                        if (a0->risingAttack != 0) {
                            sysWork.msgArgs[2] |= 0x40;
                        }
                        if (a0->gaugeRecovery != 0) {
                            switch (a0->gaugeRecovery) {
                            case 1:
                                sysWork.msgArgs[2] |= 0x4000;
                                break;
                            case 2:
                                sysWork.msgArgs[2] |= 0x8000;
                                break;
                            case 3:
                                sysWork.msgArgs[2] |= 0xC000;
                                break;
                            }
                        }
                        if (a0->allDisplay != 0) {
                            gameWork.fight->flags &= ~0x400000;
                        } else {
                            gameWork.fight->flags |= 0x400000;
                        }
                        taskSendAll(0x8000);
                    } else {
                        pauseState.active = pauseState.state ^ pauseState.step;
                    }
                } else if (a1->pressed & 0x100) {
                    PausePadConfig *config;
                    PauseQuit *quit;
                    a0->menu.state = 0xF8;
                    switch (a0->menu.cursor) {
                    case 13:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                        fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                        fadeSetHold(0);
                        fadeStart(0, 0);
                        bgmSetVolume(-1);
                        a0->timer = 0;
                        a0->step++;
                        break;
                    case 14:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        config = (PausePadConfig *) taskCreate(10, pausePadConfigTask, sizeof(PausePadConfig));
                        config->state = 0;
                        config->timer = 0;
                        config->menu = &a0->menu;
                        break;
                    case 15:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        quit = (PauseQuit *) taskCreate(10, pauseQuitTask, sizeof(PauseQuit));
                        quit->state = 0;
                        quit->pad = a1;
                        quit->menu = &a0->menu;
                        break;
                    default:
                        a0->menu.state = 0;
                        break;
                    }
                    pauseState.active = pauseState.state ^ pauseState.step;
                }
            }
        } else {
            if (pauseState.state < 0) {
                pauseState.state++;
            }
            if (pauseState.state == 0) {
                bgmSetVolume(-1);
                padSetConfig(pauseState.padConfig);
            }
            pauseState.active = 0xF;
        }
        break;
    case 2:
        a0->timer++;
        if (a0->timer > 10) {
            if (a0->menu.cursor == 0xD) {
                a0->action = 0;
                a0->allDisplay = 1;
                a0->block = 0;
                a0->inputDisplay = 1;
                a0->quickRecovery = 0;
                a0->airRecovery = 0;
                a0->counterHit = 0;
                a0->beastorize = 0;
                a0->evadeThrows = 0;
                a0->risingAttack = 0;
                a0->gaugeRecovery = 0;
                pauseState.state = 0;
                pauseState.active = 0xF;
                taskSendAll(1);
                a0->step = 1;
            } else {
                a0->step = 0xF0;
            }
        }
        break;
    case 3:
        a0->timer++;
        if (a0->timer > 10) {
            gameWork.flags &= ~0x20;
            a0->action = 0;
            a0->allDisplay = 1;
            a0->block = 0;
            a0->inputDisplay = 1;
            a0->quickRecovery = 0;
            a0->airRecovery = 0;
            a0->counterHit = 0;
            a0->beastorize = 0;
            a0->evadeThrows = 0;
            a0->risingAttack = 0;
            a0->gaugeRecovery = 0;
            fadeFromTo(0, 0.0f, 255.0f, 10.0f);
            fadeFromTo(1, 0.0f, 0.0f, 0.0f);
            fadeSetHold(0);
            fadeStart(0, 0);
            bgmSetVolume(-1);
            taskSendAll(1);
            pauseState.state = 0;
            pauseState.active = 0xF;
            a0->step = 1;
        }
        break;
    case 0xF0:
        a0->step++;
    case 0xF1:
        a0->step = -1;
        sysWork.menuResult = a0->result;
        pauseState.update = NULL;
        pauseState.data = NULL;
        heapFree(&mainHeap, a0);
        return -1;
    }
    return pauseState.active;
}

/* Drawing steps shared by the items of trainingMenuItem's menu. */

/* "<" arrow: drawn wider for a few frames after the value was decreased */
#define DRAW_LEFT_ARROW(x)                      \
    if (selected && trainingArrowAnim < 0) {         \
        textPutX((x) - 18.0f);               \
        textPutSize(0x24, 0x12);                \
        if (sysWork.frame & 2) {      \
            textPutColor(-1);                    \
        }                                       \
        textPutStringPtr((u32)"<");        \
        textPutColor(color);                     \
        textPutSize(0x12, 0x12);                \
        trainingArrowAnim++;                         \
    } else {                                    \
        textPutX(x);                         \
        if (selected) {                         \
            textPutStringPtr((u32)"<");    \
        } else {                                \
            textPutStringPtr((u32)" ");    \
        }                                       \
    }

/* ">" arrow: drawn wider for a few frames after the value was increased */
#define DRAW_RIGHT_ARROW()                      \
    if (selected && trainingArrowAnim > 0) {         \
        textPutSize(0x24, 0x12);                \
        if (sysWork.frame & 2) {      \
            textPutColor(-1);                    \
        }                                       \
        textPutStringPtr((u32)">\n");        \
        textPutColor(color);                     \
        textPutSize(0x12, 0x12);                \
        trainingArrowAnim--;                         \
    } else if (selected) {                      \
        textPutStringPtr((u32)">\n");        \
    } else {                                    \
        textPutStringPtr((u32)" \n");        \
    }

/* moves to where the value text is centered between the arrows */
#define CENTER_VALUE(str, w)                                            \
    textMeasureString((char *)(str), (w), 0x12, 0, 0, size);                  \
    textPutX((144.0f - size[0]) / 2.0f + (18.0f + trainingValueX));

#define MOVE_TO_RIGHT_ARROW()                                   \
    textMeasureString(blank, 0x12, 0x12, 0, 0, size);                 \
    textPutX((f32)(s16)trainingValueX + size[0] - 18.0f);

#define DRAW_LABEL(x, w)                        \
    textPutSize((w), 0x12);                     \
    textPutColor(color);                         \
    textPutX(x);                             \
    textPutString(buf);

#define DRAW_CENTERED()                         \
    textPutFlagsOr(2);                             \
    textPutSize(0x12, 0x12);                    \
    textPutColor(color);                         \
    textPutString(buf);                           \
    textPutFlagsAnd(-3);

#define ADJUST(field, max)                      \
    dir = menuAdjustValueDir(&(field), 0, (max), 1);   \
    if (dir != 0) {                             \
        trainingArrowAnim = dir * 6;                 \
    }

/* texts of the values in the training menu */
static char *trainingActionNames[15] = {
    "      STAND", "      CROUCH", "       JUMP", "      EVADE", "      THROW",
    "      BLOCK", "   COM LEVEL  1", "   COM LEVEL  2", "   COM LEVEL  3",
    "   COM LEVEL  4", "   COM LEVEL  5", "RECORD & REPLAY INPUT",
    "RECORD & REPLAY INPUT on COUNTER", "  MANUAL CONTROL", "BLOCK AFTER TAKING DAMAGE",
};
static char *trainingOnOffNames[2] = { "OFF", "ON" };
static char *trainingBlockNames[3] = {
    "ON", "H.BLOCK OFF", "OFF",
};
static char *trainingCounterNames[3] = {
    "OFF", "1ST", "ALL",
};
static char *trainingAirNames[15] = {
    "OFF", "ALL", "EVERY 2ND", "EVERY 3RD", "EVERY 4TH", "EVERY 5TH", "EVERY 6TH",
    "EVERY 7TH", "ALL / ATTACK", "2ND / ATTACK", "3RD / ATTACK", "4TH / ATTACK",
    "5TH / ATTACK", "6TH / ATTACK", "7TH / ATTACK",
};
static char *trainingEvadeNames[6] = {
    "OFF", "ALL", "EVERY 2ND", "EVERY 3RD", "EVERY 4TH", "RANDOM",
};
static char *trainingGaugeNames[4] = {
    "OFF", "PLAYER", "COM", "PLAYER / COM",
};
static char *trainingBeastNames[3] = {
    "OFF", "BEAST", "HYPER",
};

static f32 trainingLabelWidth;
static f32 trainingValueX;
static s32 trainingArrowAnim;
static u16 trainingLastItem;

s32 trainingMenuItem(TrainingMenu *a, u16 item) {
    char buf[0x100];
    f32 size[2];
    s32 id = item;
    char *title = "RECORD & REPLAY INPUT on COUNTER";
    char *arrows = "                   ";
    char *label = "DAMAGE RECOVERY ";
    char *blank = "          ";
    DbgMenu *menu = &a->menu;
    u32 color;
    u32 altColor;
    s32 selected;
    s32 dir;
    s32 len;
    f32 x;

    if (id == a->menu.cursor + 0x100) {
        color = 0xFF8020FF;
        altColor = 0x402008FF;
        selected = 1;
    } else {
        color = 0xA0A0A0FF;
        altColor = 0x404040FF;
        selected = 0;
    }
    if (selected) {
        trainingMenuHelp(menu, a->action, 0);
    }
    if (item < 0x100 && trainingLastItem != item) {
        if (a->action >= 6 && a->action <= 10) {
            if (item == 3) {
                a->menu.cursor = 10;
            } else if (item == 9) {
                a->menu.cursor = 2;
            }
        }
        trainingLastItem = item;
        trainingArrowAnim = 0;
    }

    switch (id) {
    case 0x100:
        len = strlen(title);
        textPutSprite(0, textMeasureString(title, 0x12, 0x12, 0, 0, size) - 9.0f, 0x1B, 0xA0, (len + 1) * 0x12, 0x136, 0);
        strcpy(buf, label);
        strcat(buf, blank);
        trainingLabelWidth = textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        textMeasureString(label, 0x12, 0x12, 0, 0, size);
        trainingValueX = trainingLabelWidth + size[0];
        sprintf(buf, "TRAINING MENU\n");
        textPutPushPos(0, 0x24);
        textPutSize(0x12, 0x12);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutString(buf);
        textPutMoveY(4);
        textPutFlagsAnd(-3);
        break;
    case 1:
        break;
    case 0x101:
        sprintf(buf, "RESUME\n");
        DRAW_CENTERED();
        break;
    case 2:
        dir = menuAdjustValueDir(&a->action, 0, 14, 1);
        if (dir != 0) {
            s32 *stage;
            trainingArrowAnim = dir * 6;
            stage = &gameWork.chrs[0]->control;
            if (*stage != 0) {
                *stage = a->action + 0x11;
            } else {
                stage = &gameWork.chrs[1]->control;
                if (*stage != 0) {
                    *stage = a->action + 0x11;
                }
            }
        }
        break;
    case 0x102:
        sprintf(buf, "ACTION ");
        len = strlen(buf);
        strcat(buf, arrows);
        x = textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        DRAW_CENTERED();
        DRAW_LEFT_ARROW(x + len * 0x12);
        textPutX(18.0f + (x + len * 0x12));
        switch (a->action) {
        case 11:
            textPutSize(0xA, 0x12);
            textPutMoveX(-4);
            break;
        case 12:
            textPutSize(0xA, 0x12);
            textPutMoveX(-4);
            break;
        case 13:
            break;
        case 14:
            textPutSize(0xC, 0x12);
            textPutMoveX(-3);
            break;
        }
        textPutStringPtr((u32) trainingActionNames[a->action]);
        textPutSize(0x12, 0x12);
        textPutX(9.0f + ((f32)(s16)x + size[0] - 18.0f));
        DRAW_RIGHT_ARROW();
        break;
    case 3:
        ADJUST(a->quickRecovery, 1);
        break;
    case 0x103:
        sprintf(buf, "QUICK RECOVERY ");
        strlen(buf);
        strcat(buf, arrows);
        textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingOnOffNames[a->quickRecovery], 0x12);
        textPutStringPtr((u32) trainingOnOffNames[a->quickRecovery]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 4:
        ADJUST(a->airRecovery, 14);
        break;
    case 0x104:
        sprintf(buf, "AIR RECOVERY ");
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->airRecovery > 1) {
            CENTER_VALUE(trainingAirNames[a->airRecovery], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr((u32) trainingAirNames[a->airRecovery]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(trainingAirNames[a->airRecovery], 0x12);
            textPutStringPtr((u32) trainingAirNames[a->airRecovery]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 5:
        ADJUST(a->counterHit, 2);
        break;
    case 0x105:
        sprintf(buf, "COUNTER HIT ");
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingCounterNames[a->counterHit], 0x12);
        textPutStringPtr((u32) trainingCounterNames[a->counterHit]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 6:
        ADJUST(a->beastorize, 2);
        break;
    case 0x106:
        sprintf(buf, "BEASTORIZE ");
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingBeastNames[a->beastorize], 0x12);
        textPutStringPtr((u32) trainingBeastNames[a->beastorize]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 7:
        ADJUST(a->evadeThrows, 5);
        break;
    case 0x107:
        sprintf(buf, "EVADE THROWS ");
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->evadeThrows > 1) {
            CENTER_VALUE(trainingEvadeNames[a->evadeThrows], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr((u32) trainingEvadeNames[a->evadeThrows]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(trainingEvadeNames[a->evadeThrows], 0x12);
            textPutStringPtr((u32) trainingEvadeNames[a->evadeThrows]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 8:
        ADJUST(a->risingAttack, 1);
        break;
    case 0x108:
        sprintf(buf, "RISING ATTACK ");
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingOnOffNames[a->risingAttack], 0x12);
        textPutStringPtr((u32) trainingOnOffNames[a->risingAttack]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 9:
        ADJUST(a->gaugeRecovery, 3);
        break;
    case 0x109:
        sprintf(buf, "GAUGE RECOVERY ");
        strlen(buf);
        strlen(buf);
        strcat(buf, arrows);
        textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->gaugeRecovery == 3) {
            CENTER_VALUE(trainingGaugeNames[a->gaugeRecovery], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr((u32) trainingGaugeNames[a->gaugeRecovery]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(trainingGaugeNames[a->gaugeRecovery], 0x12);
            textPutStringPtr((u32) trainingGaugeNames[a->gaugeRecovery]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 10:
        ADJUST(a->block, 2);
        break;
    case 0x10A:
        sprintf(buf, "BLOCK ");
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->block == 1) {
            CENTER_VALUE(trainingBlockNames[a->block], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr((u32) trainingBlockNames[a->block]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(trainingBlockNames[a->block], 0x12);
            textPutStringPtr((u32) trainingBlockNames[a->block]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 11:
        ADJUST(a->allDisplay, 1);
        break;
    case 0x10B:
        sprintf(buf, "ALL DISPLAY ");
        strlen(buf);
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingOnOffNames[a->allDisplay], 0x12);
        textPutStringPtr((u32) trainingOnOffNames[a->allDisplay]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 12:
        ADJUST(a->inputDisplay, 1);
        break;
    case 0x10C:
        sprintf(buf, "INPUT DISPLAY ");
        strlen(buf);
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(trainingOnOffNames[a->inputDisplay], 0x12);
        textPutStringPtr((u32) trainingOnOffNames[a->inputDisplay]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 13:
        break;
    case 0x10D:
        sprintf(buf, "SELECT CHARACTERS AND STAGE\n");
        DRAW_CENTERED();
        break;
    case 14:
        break;
    case 0x10E:
        sprintf(buf, "CONTROLLER CONFIGURATION\n");
        DRAW_CENTERED();
        break;
    case 15:
        break;
    case 0x10F:
        sprintf(buf, "QUIT\n");
        DRAW_CENTERED();
        break;
    case 0x1FF:
        textPutPopPos();
        break;
    default:
        return 1;
    }
    return 0;
}

void trainingMenuHelp(DbgMenu *menu, s32 action, s32 unused2) {
    u32 color = 0xC0C0C0FF;
    char buf[512];

    buf[0] = 0;
    switch (menu->cursor) {
    case 0:
        break;
    case 1:
        strcat(buf, "Return to game.");
        break;
    case 2:
        switch (action) {
        case 0:
            strcat(buf, "Dummy will stand still.");
            break;
        case 1:
            strcat(buf, "Dummy will remain crouching.");
            break;
        case 2:
            strcat(buf, "Dummy will keep jumping straight up.");
            break;
        case 3:
            strcat(buf, "Dummy will evade all attacks except throws.");
            break;
        case 4:
            strcat(buf, "Dummy will only perform throws.");
            break;
        case 5:
            strcat(buf, "Dummy will block all attacks except throws.");
            break;
        case 6:
            strcat(buf, "Dummy will fight at skill level 1.");
            break;
        case 7:
            strcat(buf, "Dummy will fight at skill level 2.");
            break;
        case 8:
            strcat(buf, "Dummy will fight at skill level 3.");
            break;
        case 9:
            strcat(buf, "Dummy will fight at skill level 4.");
            break;
        case 10:
            strcat(buf, "Dummy will fight at skill level 5.");
            break;
        case 11:
            strcat(buf, "Program the dummy's actions.\n");
            strcat(buf, "Press down on the C Stick to start and stop recording.\n");
            strcat(buf, "Press down on the C Stick again to replay the recording.");
            break;
        case 12:
            strcat(buf, "Program the dummy's counterattack actions.\n");
            strcat(buf, "Press down on the C Stick to start and stop recording.\n");
            strcat(buf, "Press down on the C Stick again to replay the recording.");
            break;
        case 13:
            strcat(buf, "Control the dummy with a 2nd Controller.");
            break;
        case 14:
            strcat(buf, "Dummy will block attacks, except throws,\n");
            strcat(buf, "immediately after taking damage.");
            break;
        }
        break;
    case 3:
        strcat(buf, "Reduce the amount of time it takes to recover from a stun.");
        break;
    case 4:
        strcat(buf, "Set dummy to perform an air recovery\n");
        strcat(buf, "after a certain number of successful attacks.");
        break;
    case 5:
        strcat(buf, "Set dummy to take counterattack damage on hits.");
        break;
    case 6:
        strcat(buf, "Dummy will beastorize as soon as they are able.");
        break;
    case 7:
        strcat(buf, "Dummy will evade throws.");
        break;
    case 8:
        strcat(buf, "Dummy will perform rising attacks.");
        break;
    case 9:
        strcat(buf, "Set your beast gauge and/or the dummy's beast gauge to\n");
        strcat(buf, "fully recover immediately when they are empty.");
        break;
    case 10:
        strcat(buf, "Set dummy's blocking pattern.");
        break;
    case 11:
        strcat(buf, "Turn all training mode display on/off.");
        break;
    case 12:
        strcat(buf, "Turn input display on/off.");
        break;
    case 13:
        strcat(buf, "Select player and dummy characters, and training stage.");
        break;
    case 14:
        strcat(buf, "Change your controller configuration.");
        break;
    case 15:
        strcat(buf, "Return to main menu.");
        break;
    }
    textPutPushPos(0x20, 0x168);
    textPutSize(0x14, 0x14);
    textPutSprite(0, 0, 0x15C, 0xA0, 0x280, 0x5C, 0);
    textPutColor(color);
    textPutFlagsOr(0x13);
    textPutString(buf);
    textPutFlagsAnd(-0x14);
    textPutPopPos();
}
