/* 0x800E8D34-0x800E9068. Original file name unknown; start from the alignment of its small data, GUESS: which functions are in it. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000E92C.h"
#include "auto/text_80022F58.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800E7A18.h"
#include "auto/text_800E8D34.h"
#include "game/d_put.h"
#include "game/exhvqm4read.h"
#include "game/hvqm_player.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/ai.h"
#include "dolphin/dtk.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "string.h"

typedef struct MovieMenu {
    /* 0x00 */ DbgMenu menu;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 result;
    /* 0x24 */ s16 id;
} MovieMenu;
s32 movieMenuUpdate(MovieMenu *menu, u32 msg);

s32 movieMenuRun(s32 unused0) {
    MovieMenu s;

    s.state = 0;
    drawInit(0x100, 0);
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
            sysWork.padCount = sysWork.padCount - 1;
        }
        frameWait();
        fileUpdate(0);
        sysWork.padCount = 0;
        padUpdate();
        movieMenuUpdate(&s, 0);
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    drawExit();
    return sysWork.result;
}


s32 movieMenuProc(MovieMenu *arg0, u16 arg1);

s32 movieMenuUpdate(MovieMenu *menu, u32 msg) {
    if (msg != 0) {
        return 0;
    }
    switch (menu->state) {
    case 0:
        menu->result = 0;
        bgmStop();
        dbgMenuInit(&menu->menu, (void *) movieMenuProc, 1);
        menu->id = 0;
        menu->state = menu->state + 1;
        break;
    case 1:
        if (padAll.pressed & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            menu->state = 0xF0;
            menu->result = 0;
        }
        dbgMenuRun(&menu->menu);
        break;
    case 0xF0:
        menu->state = -1;
        sysWork.menuResult = menu->result;
        sysWork.result = -1;
        break;
    }
    return 0;
}

#pragma push
#pragma inline_depth(1000)
#pragma opt_strength_reduction on
#pragma auto_inline on
s32 movieMenuProc(MovieMenu *arg0, u16 arg1) {
    s32 pad[2];
    switch (arg1) {
    case 0x100:
        dbgPrintf("    MOVIE MENU\n\n");
        break;
    case 0x1FF:
        break;
    case 1:
        menuAdjustValue(&arg0->id, 0, 0x63, 1);
        if (padAll.pressed & 0x100) {
            moviePlay(arg0->id, 0, 1);
        }
        if (padAll.pressed & 0x400) {
            sndRequest(0x203, arg0->id, 0, 0);
            sndRequest(0x200, arg0->id, 0, 0);
        }
        if (padAll.pressed & 0x800) {
            bgmStop();
        }
        break;
    case 0x101:
        dbgPrintf("NO %d\n", arg0->id);
        break;
    default:
        return 1;
    }
    return 0;
}
#pragma pop
