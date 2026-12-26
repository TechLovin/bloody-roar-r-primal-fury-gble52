/* 0x8000984C-0x8000B108. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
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

u8 padQueue[0x284];
u8 padConfig[0x20];
PadInput padAll;
typedef struct Blk32 { s32 w[8]; } Blk32;
void dbgMenuDraw(DbgMenu *);
void dbgMenuPrintCursor(DbgMenu *);
void dbgMenuPrintBlank(DbgMenu *);
void dbgMenuMove(DbgMenu *);

static char lbl_8017B818[32] = {
    0, 0, 0, 15, 0, 0, 0, 2, 0, 40, 0, 0, 0, 0, 0, 0, 0, 1, 87, 15, 72, 1, 15, 0, 15, 1, -86, 40,
    -126, 3, 0, 0,
};
static u8 lbl_8017B838[32] = {
    0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0x04, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x01, 0x57, 0x0F, 0x48, 0x01, 0x0F, 0x00, 0x0F, 0x01, 0xAA, 0x28, 0x82, 0x03, 0x00, 0x00,
};
static u8 lbl_8017B858[96] = {
    0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x02, 0x00, 0x28, 0x00, 0x00, 0x3F, 0x1C, 0x61, 0xAA,
    0x00, 0x01, 0x57, 0x0F, 0x48, 0x01, 0x0F, 0x00, 0x0F, 0x01, 0xAA, 0x28, 0x82, 0x00, 0x00, 0x00,
    0x25, 0x30, 0x38, 0x78, 0x20, 0x25, 0x30, 0x38, 0x78, 0x20, 0x25, 0x30, 0x38, 0x78, 0x20, 0x25,
    0x30, 0x38, 0x78, 0x20, 0x25, 0x64, 0x0A, 0x00, 0x28, 0x25, 0x2B, 0x31, 0x2E, 0x32, 0x66, 0x20,
    0x25, 0x2B, 0x31, 0x2E, 0x32, 0x66, 0x29, 0x20, 0x00, 0x00, 0x00, 0x00, 0x25, 0x2B, 0x31, 0x2E,
    0x32, 0x66, 0x20, 0x25, 0x2B, 0x31, 0x2E, 0x32, 0x66, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static char lbl_801FD868 = 96;
static char lbl_801FD870 = 32;
static char lbl_801FD878 = 32;
static char lbl_801FD880 = 32;
static u8 *padConfigCur;
static u8 *padConfigDefault;

void padInit(void) {
    HSD_PadInit(5, (s32) padQueue, 0xC, (s32) (padQueue + 0x104));
    rumbleSetMax(3);
    *(Blk32 *)(padQueue + 0x284) = *(Blk32 *)lbl_8017B838;
    padSetDefaultConfig((u8 *)1);
    padClear();
    OSGetResetCode();
}

void padRetraceCallback(s32 unused0) {
    s32 v = sysWork.retraceCount;
    sysWork.retraceCount = v + 1;
    HSD_PadRenewRawStatus(v, &sysWork);
}

void padSetDefaultConfig(u8 *arg0) {
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = padConfig;
    }
    padConfigDefault = arg0;
    padSetConfig(arg0);
}

u8 *padSetConfig(u8 *arg0) {
    u8 *prev = padConfigCur;
    if (arg0 == NULL) {
        arg0 = padConfigDefault;
    }
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = padConfig;
    }
    padConfigCur = arg0;
    {
        s32 x = *(s32 *)(arg0 + 0);
        s32 y = *(s32 *)(arg0 + 4);
        *(s32 *)(HSD_PadLibData + 0xC) = x;
        *(s32 *)(HSD_PadLibData + 0x10) = y;
    }
    {
        f32 f = *(f32 *)(arg0 + 0xC);
        u8 c = arg0[8];
        u8 d = arg0[9];
        HSD_PadLibData[0x14] = c;
        HSD_PadLibData[0x15] = d;
        *(f32 *)(HSD_PadLibData + 0x18) = f;
    }
    {
        u8 a, b, c, d;
        d = arg0[0x13]; c = arg0[0x12]; b = arg0[0x11]; a = arg0[0x10];
        HSD_PadLibData[0x1C] = a;
        HSD_PadLibData[0x1D] = b;
        HSD_PadLibData[0x1E] = c;
        HSD_PadLibData[0x1F] = d;
    }
    HSD_PadLibData[0x26] = arg0[0x14];
    {
        u8 a, b, c;
        c = arg0[0x1B]; b = arg0[0x1A]; a = arg0[0x19];
        HSD_PadLibData[0x20] = a;
        HSD_PadLibData[0x21] = b;
        HSD_PadLibData[0x22] = c;
    }
    HSD_PadLibData[0x27] = arg0[0x1C];
    HSD_PadLibData[0x29] = arg0[0x1D];
    return prev;
}

void padFlush() {
    HSD_PadFlushQueue(1);
}

void padClear(void) {
    s32 *p = (s32 *)padQueue;
    f32 f;
    p[0x2D0 / 4] = 0;
    p[0x2C8 / 4] = 0;
    p[0x2CC / 4] = 0;
    p[0x2C4 / 4] = 0;
    p[0x2C0 / 4] = 0;
    f = 0.0f;
    ((f32 *)p)[0x2BC / 4] = f;
    ((f32 *)p)[0x2B8 / 4] = f;
    ((f32 *)p)[0x2AC / 4] = f;
    ((f32 *)p)[0x2A8 / 4] = f;
    ((f32 *)p)[0x2B4 / 4] = f;
    ((f32 *)p)[0x2B0 / 4] = f;
    p[0x320 / 4] = -1;
    p[0x318 / 4] = -1;
    p[0x314 / 4] = -1;
    p[0x310 / 4] = -1;
    p[0x308 / 4] = -1;
    p[0x30C / 4] = -1;
    p[0x304 / 4] = -1;
    p[0x300 / 4] = -1;
    p[0x2E4 / 4] = -1;
    ((f32 *)p)[0x2FC / 4] = f;
    ((f32 *)p)[0x2F8 / 4] = f;
    ((f32 *)p)[0x2EC / 4] = f;
    ((f32 *)p)[0x2E8 / 4] = f;
    ((f32 *)p)[0x2F4 / 4] = f;
    ((f32 *)p)[0x2F0 / 4] = f;
    p[0x360 / 4] = -1;
    p[0x358 / 4] = -1;
    p[0x354 / 4] = -1;
    p[0x350 / 4] = -1;
    p[0x348 / 4] = -1;
    p[0x34C / 4] = -1;
    p[0x344 / 4] = -1;
    p[0x340 / 4] = -1;
    p[0x324 / 4] = -1;
    ((f32 *)p)[0x33C / 4] = f;
    ((f32 *)p)[0x338 / 4] = f;
    ((f32 *)p)[0x32C / 4] = f;
    ((f32 *)p)[0x328 / 4] = f;
    ((f32 *)p)[0x334 / 4] = f;
    ((f32 *)p)[0x330 / 4] = f;
    p[0x3A0 / 4] = -1;
    p[0x398 / 4] = -1;
    p[0x394 / 4] = -1;
    p[0x390 / 4] = -1;
    p[0x388 / 4] = -1;
    p[0x38C / 4] = -1;
    p[0x384 / 4] = -1;
    p[0x380 / 4] = -1;
    p[0x364 / 4] = -1;
    ((f32 *)p)[0x37C / 4] = f;
    ((f32 *)p)[0x378 / 4] = f;
    ((f32 *)p)[0x36C / 4] = f;
    ((f32 *)p)[0x368 / 4] = f;
    ((f32 *)p)[0x374 / 4] = f;
    ((f32 *)p)[0x370 / 4] = f;
    p[0x3E0 / 4] = -1;
    p[0x3D8 / 4] = -1;
    p[0x3D4 / 4] = -1;
    p[0x3D0 / 4] = -1;
    p[0x3C8 / 4] = -1;
    p[0x3CC / 4] = -1;
    p[0x3C4 / 4] = -1;
    p[0x3C0 / 4] = -1;
    p[0x3A4 / 4] = -1;
    ((f32 *)p)[0x3BC / 4] = f;
    ((f32 *)p)[0x3B8 / 4] = f;
    ((f32 *)p)[0x3AC / 4] = f;
    ((f32 *)p)[0x3A8 / 4] = f;
    ((f32 *)p)[0x3B4 / 4] = f;
    ((f32 *)p)[0x3B0 / 4] = f;
}

void padUpdateStickDir(u8 *arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 len, ang, t, diff;
    len = sqrtf(farg3 * farg3 + farg4 * farg4);
    if (0.0f == farg3) {
        if (farg4 >= 0.0f) {
            ang = 1.5707963705062866f;
        } else {
            ang = -1.5707963705062866f;
        }
    } else {
        ang = atan2(farg4, farg3);
    }
    t = 0.5f * farg2;
    diff = len - *(s32 *)(arg0 + 0x30);
    *(s32 *)(arg0 + 0x30) = len;
    *(u32 *)(arg0 + 0x24) &= 0xFFF0FFFF;
    if (len < 15.0f) {
        *(u32 *)arg0 &= ~1;
        return;
    }
    if (diff < -2.5f) {
        *(u32 *)arg0 &= ~1;
        return;
    }
    if (len > 69.0f) {
        *(u32 *)arg0 |= 1;
    }
    if (diff > 5.0f) {
        *(u32 *)arg0 |= 1;
    }
    if (*(u32 *)arg0 & 1) {
        if (ang < -2.356194490192345 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x40000;
        }
        if (ang >= -2.356194490192345 - t && ang <= -0.7853981633974483 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x20000;
        }
        if (ang > -0.7853981633974483 - t && ang < 0.7853981633974483 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x80000;
        }
        if (ang >= 0.7853981633974483 - t && ang <= 2.356194490192345 + t) {
            *(u32 *)(arg0 + 0x24) |= 0x10000;
        }
        if (ang > 2.356194490192345 - t) {
            *(u32 *)(arg0 + 0x24) |= 0x40000;
        }
    }
}

/* sysdolphin's state of one controller */
typedef struct PadStatus {
    u32 button;
    u32 last_button;
    u32 trigger;
    u32 repeat;
    u32 release;
    s32 repeat_count;
    s8 stickX;
    s8 stickY;
    s8 subStickX;
    s8 subStickY;
    u8 analogL;
    u8 analogR;
    u8 analogA;
    u8 analogB;
    f32 nml_stickX;
    f32 nml_stickY;
    f32 nml_subStickX;
    f32 nml_subStickY;
    f32 nml_analogL;
    f32 nml_analogR;
    f32 nml_analogA;
    f32 nml_analogB;
    u8 cross_dir;
    u8 support_rumble;
    s8 err;
} PadStatus;

typedef struct PadLib {
    u8 queue[0xC];
    s32 repeat_start;
    s32 repeat_interval;
    u8 adc_type;
    s8 adc_th;
    f32 adc_angle;
} PadLib;

/* the game's own state of one controller */

PadInput padStates[4];

/* the buttons of all controllers together */
#define ALL_PADS (&padAll)
#define SYS_FLAGS (sysWork.flags)

extern u8 HSD_PadMasterStatus[];
extern u8 HSD_PadCopyStatus[];

static inline void addButtons(u32 *all, u32 buttons) {
    *all |= buttons;
}

static inline void updateStick(PadInput *pad, s8 x, s8 y) {
    padUpdateStickDir((u8 *)pad, ((PadLib *)HSD_PadLibData)->adc_th, ((PadLib *)HSD_PadLibData)->adc_angle, x, y);
}

static inline u32 getPressed(u32 last, u32 held) {
    return held & (last ^ held);
}

static inline u32 getReleased(u32 held, u32 last) {
    return last & (last ^ held);
}

static inline s32 getPadError(u8 no) {
    return ((PadStatus *)HSD_PadMasterStatus)[no].err;
}

static inline void clearPad(PadInput *pad) {
    pad->resetTimer = 0;
    pad->unk34 = 0;
    pad->stickLen = 0;
    pad->released = 0;
    pad->held = 0;
    pad->pressed = 0;
    pad->repeat = 0;
    pad->last = 0;
    pad->flags = 0;
    pad->subStickY = 0.0f;
    pad->subStickX = 0.0f;
    pad->stickY = 0.0f;
    pad->stickX = 0.0f;
    pad->analogR = 0.0f;
    pad->analogL = 0.0f;
}

void padUpdate(void) {
    SysWork *sys = &sysWork;
    PadInput *pad;
    PadStatus *status;
    s32 i;

    (sys->frame)++;
    sndRequestRun();
    dbgTextReset();
    HSD_PadRenewMasterStatus();
    HSD_PadRenewCopyStatus();
    ALL_PADS->released = 0;
    ALL_PADS->held = 0;
    ALL_PADS->pressed = 0;
    ALL_PADS->repeat = 0;
    ALL_PADS->err = 0;
    for (i = 0; i < 2; i++) {
        pad = &padStates[i];
        pad->err = getPadError(i);
        if (pad->err == 0) {
            status = &((PadStatus *)HSD_PadCopyStatus)[(u8)i];
            pad->repeat = status->repeat;
            pad->last = pad->held;
            pad->held = status->button;
            pad->pressed = status->trigger;
            pad->released = status->release;
            pad->analogL = status->nml_analogL;
            pad->analogR = status->nml_analogR;
            pad->stickX = status->nml_stickX;
            pad->stickY = status->nml_stickY;
            pad->subStickX = status->nml_subStickX;
            pad->subStickY = status->nml_subStickY;
            if (pad->analogL > 0.0f) {
                pad->held |= 0x40;
            }
            if (pad->analogR > 0.0f) {
                pad->held |= 0x20;
            }
            updateStick(pad, status->stickX, status->stickY);
            pad->pressed = getPressed(pad->last, pad->held);
            pad->released = getReleased(pad->held, pad->last);
            addButtons(&ALL_PADS->repeat, pad->repeat);
            addButtons(&ALL_PADS->pressed, pad->pressed);
            addButtons(&ALL_PADS->held, pad->held);
            addButtons(&ALL_PADS->released, pad->released);
            if (pad->resetTimer >= 0) {
                if ((pad->held & 0x1600) == 0x1600) {
                    pad->resetTimer++;
                    if (pad->resetTimer > 30) {
                        sys->flags |= 0x10;
                    }
                } else {
                    pad->resetTimer = 0;
                }
            } else if (!(pad->held & 0x1600)) {
                pad->resetTimer = 0;
            }
        } else {
            ALL_PADS->err = -1;
            clearPad(pad);
        }
    }
    if (SYS_FLAGS & 8) {
        if (OSGetResetSwitchState() == 0) {
            SYS_FLAGS |= 0x10;
        }
    } else if (OSGetResetSwitchState() != 0) {
        SYS_FLAGS |= 8;
    }
}

void dbgPrintPad(PadInput *pad) {
    char *s = lbl_8017B818;
    dbgPrintf(s + 0x60, pad->held, pad->pressed, pad->released, pad->repeat, pad->err);
    dbgPrintf(s + 0x78, pad->stickX, pad->stickY);
    dbgPrintf(s + 0x78, pad->subStickX, pad->subStickY);
    dbgPrintf(s + 0x8C, pad->analogL, pad->analogR);
}

void padRumbleSet(u8 arg0, s32 arg1) {
    extern void HSD_PadRumbleAdd(); /* used differently here than in its header */
    extern void HSD_PadRumbleRemove(); /* used differently here than in its header */
    switch (arg1) {
    case 3:
        HSD_PadRumbleAdd(arg0, 0, 0xA, 0, &lbl_801FD868);
        break;
    case 2:
    case 0:
        HSD_PadRumbleRemove(arg0);
        break;
    }
}

void padRumbleStopAll(void) {
    HSD_PadRumbleRemoveAll();
}

void padRumblePlay(s32 a, s32 b, s32 unused2) {
    extern void HSD_PadRumbleAdd(); /* used differently here than in its header */
    s32 u;
    if (optionData.rumble[a] != 0) {
        switch (b) {
        case 0:
            HSD_PadRumbleAdd((u8)a, 0, u, 0, &lbl_801FD868);
            break;
        case 1:
            HSD_PadRumbleAdd((u8)a, 1, u, 0, &lbl_801FD870);
            break;
        case 2:
            HSD_PadRumbleAdd((u8)a, 2, u, 0, &lbl_801FD878);
            break;
        case 3:
            HSD_PadRumbleAdd((u8)a, 3, u, 0, &lbl_801FD880);
            break;
        }
    }
}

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
    s16 *p = pauseState;
    if (pauseState[2] < 0) {
        *p = 0;
        return 0;
    }
    if (pauseState[3] != 0) {
        pauseState[3]--;
        *p = pauseState[1];
        if (pauseState[3] == 0) {
            *p = 0;
            pauseState[1] = 0;
        }
    } else {
        *p = a;
    }
    return *p;
}

void pauseHold(s32 arg0) {
    s16 *p = &pauseState[1];
    s16 v = arg0;
    *p = 8;
    pauseState[3] = v;
    if (pauseState[3] == 0) {
        pauseState[0] = 0;
        *p = 0;
    }
}

void pauseInit(s32 arg0) {
    pauseState[0] = 0;
    pauseState[1] = 0;
    pauseState[2] = 0;
    *(u32 *)((char *)pauseState + 8) = 0;
    *(u32 *)((char *)pauseState + 0xC) = 0;
    pauseState[3] = 0;
    if (arg0 < 0) {
        pauseState[2] = -1;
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
    u32 *p = (u32 *)((char *)pauseState + 0xC);
    if (*p != 0) {
        heapFree((Blk **) mainHeap, (Blk *) *p);
    }
    *p = 0;
}

s32 pauseUpdate(PadInput *pad) {
    s16 *p = pauseState;

    if (pauseState[2] < 0) {
        *p = 0;
        return 0;
    }
    if (pauseState[3] != 0) {
        pauseState[3]--;
        *p = pauseState[1];
        if (pauseState[3] == 0) {
            *p = 0;
            pauseState[1] = 0;
        }
        return *p;
    }
    if (optionData.pauseOn == 0) {
        return *p;
    }
    if (*(s32 (**)(u32, void *))&pauseState[4] != NULL) {
        return (*(s32 (**)(u32, void *))&pauseState[4])(*(u32 *)&pauseState[6], pad);
    }
    if (pauseState[1] == 0) {
        if (pad->pressed & 0x1000) {
            sndRequest(0x300, 2, 0x7F00, 0);
            pauseState[1] = 0xF;
            pauseState[2] = 0;
            bgmPause();
            *(u8 **)&p[8] = padSetConfig((u8 *)1);
        }
        *p = pauseState[1] ^ pauseState[2];
    } else if (pauseState[1] > 0) {
        pauseState[2] = 0;
        if (!(pad->held & 0x60)) {
            dbgPrintf("PAUSE\n");
        }
        if (pad->pressed & 0x1000) {
            padSetConfig(*(u8 **)&p[8]);
            if (pad->held & 0x10) {
                sndRequest(0x300, 5, 0x7F00, 0);
                bgmResume();
                return -1;
            }
            sndRequest(0x300, 4, 0x7F00, 0);
            pauseState[1] = -4;
            pauseState[2] = 0;
            *p = 0xF;
            bgmResume();
        } else {
            if (pad->repeat & 0x10) {
                pauseState[2] = 0xF;
            }
            *p = pauseState[1] ^ pauseState[2];
        }
    } else {
        if (pauseState[1] < 0) {
            pauseState[1]++;
        }
        *p = 0xF;
    }
    return *p;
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
