/* 0x8000A300-0x8000B108. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8004A6F8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/rumble.h"
#include "sysdolphin/baselib/shadow.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "math.h"
#include "string.h"

void dbgMenuDraw(DbgMenu *);
void dbgMenuPrintCursor(DbgMenu *);
void dbgMenuPrintBlank(DbgMenu *);
void dbgMenuMove(DbgMenu *);

void dbgMenuInit(DbgMenu *menu, void *drawItem, s8 itemCount) {
    menu->unk0 = 0;
    menu->state = 0;
    menu->locked = 0;
    menu->cursorKind = 0;
    menu->moveKind = 0;
    menu->drawItem = drawItem;
    menu->itemCount = itemCount;
    menu->cursor = 1;
    menu->arg = menu;
    menu->unk14 = 0;
    menu->unk16 = 0;
    menu->pad = NULL;
}

void dbgMenuRun(DbgMenu *o) {
    switch (o->state) {
    case 0:
        o->state = o->state + 1;
    case 1:
        if (o->locked == 0) {
            dbgMenuMove(o);
            o->drawItem(o->arg, o->cursor);
        }
        dbgMenuDraw(o);
        break;
    case 0xF0:
    case 0xF8:
        break;
    }
}

void dbgMenuDraw(DbgMenu *o) {
    s32 i;
    o->drawItem(o->arg, 0x100);
    for (i = 1; i <= o->itemCount; i++) {
        if (i == o->cursor) {
            dbgMenuPrintCursor(o);
        } else {
            dbgMenuPrintBlank(o);
        }
        o->drawItem(o->arg, i + 0x100);
    }
    o->drawItem(o->arg, 0x1FF);
}

void dbgMenuMove(DbgMenu *o) {
    PadInput *in = &padAll;

    if (o->pad != NULL) {
        in = o->pad;
    }
    if (in->held & 0xFFF0FFF0) {
        return;
    }
    switch (o->moveKind) {
    case 0:
        if (in->repeat & 0x20004) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o->cursor >= o->itemCount) {
                o->cursor = 1;
            } else {
                o->cursor = o->cursor + 1;
            }
        }
        if (in->repeat & 0x10008) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o->cursor == 1) {
                o->cursor = o->itemCount;
            } else {
                o->cursor = o->cursor - 1;
            }
        }
        break;
    case 1:
        if (in->repeat & 0x20000) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o->cursor >= o->itemCount) {
                o->cursor = 1;
            } else {
                o->cursor = o->cursor + 1;
            }
        }
        if (in->repeat & 0x10000) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o->cursor == 1) {
                o->cursor = o->itemCount;
            } else {
                o->cursor = o->cursor - 1;
            }
        }
        break;
    case 2:
        if (in->repeat & 0x80002) {
            sndRequest(0x300, 8, 0x7F00, 0);
            if (o->cursor >= o->itemCount) {
                o->cursor = 1;
            } else {
                o->cursor = o->cursor + 1;
            }
        }
        if (in->repeat & 0x40001) {
            sndRequest(0x300, 8, 0x7F00, 0);
            if (o->cursor == 1) {
                o->cursor = o->itemCount;
            } else {
                o->cursor = o->cursor - 1;
            }
        }
        break;
    }
}

void dbgMenuPrintCursor(DbgMenu *o) {
    switch (o->cursorKind) {
    case 0:
        dbgPrintf("> ");
        break;
    }
}

void dbgMenuPrintBlank(DbgMenu *o) {
    switch (o->cursorKind) {
    case 0:
        dbgPrintf("  ");
        break;
    }
}

s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r26;

    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (padAll.held & 0xFFF0FFF0) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r26 = padAll.held;
    } else {
        var_r26 = padAll.repeat;
    }
    if (var_r26 & 0x80002) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (var_r26 & 0x40001) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 menuAdjustNumber(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r31;
    s32 var_r30;

    var_r30 = 1;
    temp_r31 = *arg0;
    if (temp_r31 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (padAll.held & 0xFF90FFF0) {
        return 0;
    }
    if (padAll.held & 0x40) {
        var_r30 = 0xA;
    }
    if (padAll.held & 0x20) {
        var_r30 = 0x64;
    }
    if (padAll.repeat & 0x80002) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 += var_r30;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (padAll.repeat & 0x40001) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= var_r30;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
    }
    if (temp_r31 == *arg0) {
        return 0;
    }
    return 1;
}

s32 menuAdjustValueDir(s16 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 var_r4;

    if (*arg0 < arg1) {
        *arg0 = arg1;
    }
    if (*arg0 > arg2) {
        *arg0 = arg2;
    }
    if (padAll.held & 0xFFF3FFFC) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r4 = padAll.held;
    } else {
        var_r4 = padAll.repeat;
    }
    if (var_r4 & 0x80002) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 += 1;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
        return 1;
    }
    if (var_r4 & 0x40001) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 -= 1;
        if (*arg0 < arg1) {
            *arg0 = arg2;
        }
        return -1;
    }
    return 0;
}

void dbgPrintOnOff(s32 unused, s32 a) {
    switch (a) {
    case 0:
        dbgPrintf("Off\n");
        break;
    case 1:
        dbgPrintf("On \n");
        break;
    }
}

void sysClearState(void) {
    SysWork *p = &sysWork;
    memset(p, 0, sizeof(SysWork));
    /* videoConfig, which follows sysWork */
    memset((u8 *)(p + 1), 0, 0x40);
    PSMTXIdentity(p->identityMtx);
    p->unk1360 = 0;
    p->country = 1;
    p->language = 1;
    p->discError = 0;
    p->flags = 0;
    *(s32 *)((u8 *)(p + 1)) = 4;
    *(s32 *)((u8 *)(p + 1) + 0x4) = 1;
    *(s32 *)((u8 *)(p + 1) + 0x8) = 0;
    *(s32 *)((u8 *)(p + 1) + 0x34) = 0;
    *(s32 *)((u8 *)(p + 1) + 0x38) = 0;
}

s16 fn_8000ABE8(s32 a) {
    s16 *p = &pauseState.active;
    if (pauseState.step < 0) {
        *p = 0;
        return 0;
    }
    if (pauseState.hold != 0) {
        pauseState.hold--;
        *p = pauseState.state;
        if (pauseState.hold == 0) {
            *p = 0;
            pauseState.state = 0;
        }
    } else {
        *p = a;
    }
    return *p;
}

void pauseHold(s32 arg0) {
    s16 *p = &pauseState.state;
    s16 v = arg0;
    *p = 8;
    pauseState.hold = v;
    if (pauseState.hold == 0) {
        pauseState.active = 0;
        *p = 0;
    }
}

void pauseInit(s32 arg0) {
    pauseState.active = 0;
    pauseState.state = 0;
    pauseState.step = 0;
    pauseState.update = NULL;
    pauseState.data = NULL;
    pauseState.hold = 0;
    if (arg0 < 0) {
        pauseState.step = -1;
    }
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (dbgOptions[0] != 0) {
            pauseDebugInit();
        }
        break;
    case 2:
        pauseMenuInit();
        break;
    case 3:
        trainingMenuInit();
        break;
    }
}

void pauseExit(void) {
    if (pauseState.data != NULL) {
        heapFree((Blk **) mainHeap, (Blk *) pauseState.data);
    }
    pauseState.data = NULL;
}

s32 pauseUpdate(PadInput *pad) {
    PauseState *q = &pauseState;

    if (pauseState.step < 0) {
        q->active = 0;
        return 0;
    }
    if (pauseState.hold != 0) {
        pauseState.hold--;
        q->active = pauseState.state;
        if (pauseState.hold == 0) {
            q->active = 0;
            pauseState.state = 0;
        }
        return q->active;
    }
    if (optionData.pauseOn == 0) {
        return q->active;
    }
    if (pauseState.update != NULL) {
        return pauseState.update(pauseState.data, pad);
    }
    if (pauseState.state == 0) {
        if (pad->pressed & 0x1000) {
            sndRequest(0x300, 2, 0x7F00, 0);
            pauseState.state = 0xF;
            pauseState.step = 0;
            bgmPause();
            q->padConfig = padSetConfig((PadConfig *) 1);
        }
        q->active = pauseState.state ^ pauseState.step;
    } else if (pauseState.state > 0) {
        pauseState.step = 0;
        if (!(pad->held & 0x60)) {
            dbgPrintf("PAUSE\n");
        }
        if (pad->pressed & 0x1000) {
            padSetConfig(q->padConfig);
            if (pad->held & 0x10) {
                sndRequest(0x300, 5, 0x7F00, 0);
                bgmResume();
                return -1;
            }
            sndRequest(0x300, 4, 0x7F00, 0);
            pauseState.state = -4;
            pauseState.step = 0;
            q->active = 0xF;
            bgmResume();
        } else {
            if (pad->repeat & 0x10) {
                pauseState.step = 0xF;
            }
            q->active = pauseState.state ^ pauseState.step;
        }
    } else {
        if (pauseState.state < 0) {
            pauseState.state++;
        }
        q->active = 0xF;
    }
    return q->active;
}

void sysInitHSD(void) {
    extern void GXInit(void *, s32);
    u8 sp[4];
    GXRenderModeObj *p = &GXNtsc480IntDf;
    HSD_SetInitParameter(0, 0x40000);
    HSD_SetInitParameter(1, 2);
    HSD_SetInitParameter(2, 2);
    HSD_SetInitParameter(3, 0x80000);
    HSD_SetInitParameter(4, p);
    *(s32 *)(videoConfig + 0x3C) = *HSD_AllocateXFB(2, p);
    GXInit((void *) HSD_AllocateFifo(0x40000), 0x40000);
    HSD_GXSetFifoObj();
    HSD_InitComponent();
    zlistSetMode(0, 0);
    gobjGetInitDefaults((HSD_GObjLibInitDataType *) sp);
    sp[0] = 0x3F;
    sp[2] = 3;
    HSD_GObjInit((HSD_GObjLibInitDataType *) sp);
    HSD_ObjAllocAddFree(&gobjAllocData, 0x226);
    HSD_ObjAllocAddFree(HSD_AObjGetAllocData(), 0x28A);
    HSD_ObjAllocAddFree(HSD_FObjGetAllocData(), 0xBB8);
    HSD_ObjAllocAddFree(HSD_IDGetAllocData(), 0x578);
    HSD_ObjAllocAddFree(HSD_SListGetAllocData(), 0xC1C);
    HSD_ObjAllocAddFree(HSD_VecGetAllocData(), 0x44C);
    HSD_ObjAllocAddFree(HSD_MtxGetAllocData(), 0x2BC);
    HSD_ObjAllocAddFree(HSD_RObjGetAllocData(), 0xFA);
    HSD_ObjAllocAddFree(HSD_RvalueObjGetAllocData(), 0xC8);
    HSD_ObjAllocAddFree(HSD_ShadowGetAllocData(), 0xA);
}

PauseState pauseState;
s16 dbgOptions[56];
Options optionData;
u8 videoConfig[0x40];
SysWork sysWork;
