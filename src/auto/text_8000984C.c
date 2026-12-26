/* 0x8000984C-0x8000A300. Original file name unknown; boundaries from constant pools. */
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

u8 padQueue[0x284]; /* five states of the controllers, then the rumble library's nodes */
PadConfig padConfig;
PadInput padAll;

static PadConfig padConfigUnused = { 15, 2, 0, 40, 0.0f, 0, 1, 87, 15, 72, 1, 15, 0, 15, 1, 170, 40, 130, 3 };
static PadConfig padConfigGame = { 30, 4, 0, 40, 0.0f, 0, 1, 87, 15, 72, 1, 15, 0, 15, 1, 170, 40, 130, 3 };
static PadConfig padConfigMenu = { 15, 2, 0, 40, 0.61086524f, 0, 1, 87, 15, 72, 1, 15, 0, 15, 1, 170, 40, 130, 0 };

/* rumble commands: on, wait, end */
static u16 padRumbleLong[4] = { 0x6002, 0x2078, 0x6002, 0 };
static u16 padRumble4[4] = { 0x2004, 0x6002, 0, 0 };
static u16 padRumble8[4] = { 0x2008, 0x6002, 0, 0 };
static u16 padRumble10[4] = { 0x200A, 0x6002, 0, 0 };
static PadConfig *padConfigCur;
static PadConfig *padConfigDefault;

void padInit(void) {
    HSD_PadInit(5, (s32) padQueue, 0xC, (s32) (padQueue + 0x104));
    rumbleSetMax(3);
    padConfig = padConfigGame;
    padSetDefaultConfig((PadConfig *) 1);
    padClear();
    OSGetResetCode();
}

void padRetraceCallback(s32 unused0) {
    s32 v = sysWork.retraceCount;
    sysWork.retraceCount = v + 1;
    HSD_PadRenewRawStatus(v, &sysWork);
}

void padSetDefaultConfig(PadConfig *arg0) {
    if (arg0 == (PadConfig *) 1) {
        arg0 = &padConfigGame;
    }
    if (arg0 == (PadConfig *) 2) {
        arg0 = &padConfigMenu;
    }
    if (arg0 == (PadConfig *) 3) {
        arg0 = &padConfig;
    }
    padConfigDefault = arg0;
    padSetConfig(arg0);
}

PadConfig *padSetConfig(PadConfig *arg0) {
    PadConfig *prev = padConfigCur;
    if (arg0 == NULL) {
        arg0 = padConfigDefault;
    }
    if (arg0 == (PadConfig *) 1) {
        arg0 = &padConfigGame;
    }
    if (arg0 == (PadConfig *) 2) {
        arg0 = &padConfigMenu;
    }
    if (arg0 == (PadConfig *) 3) {
        arg0 = &padConfig;
    }
    padConfigCur = arg0;
    {
        s32 x = arg0->repeatStart;
        s32 y = arg0->repeatInterval;
        *(s32 *)(HSD_PadLibData + 0xC) = x;
        *(s32 *)(HSD_PadLibData + 0x10) = y;
    }
    {
        f32 f = arg0->adcAngle;
        u8 c = arg0->adcType;
        u8 d = arg0->adcTh;
        HSD_PadLibData[0x14] = c;
        HSD_PadLibData[0x15] = d;
        *(f32 *)(HSD_PadLibData + 0x18) = f;
    }
    {
        u8 a, b, c, d;
        d = arg0->stickMin; c = arg0->stickMax; b = arg0->stickShift; a = arg0->stickType;
        HSD_PadLibData[0x1C] = a;
        HSD_PadLibData[0x1D] = b;
        HSD_PadLibData[0x1E] = c;
        HSD_PadLibData[0x1F] = d;
    }
    HSD_PadLibData[0x26] = arg0->scaleStick;
    {
        u8 a, b, c;
        c = arg0->triggerMin; b = arg0->triggerMax; a = arg0->triggerShift;
        HSD_PadLibData[0x20] = a;
        HSD_PadLibData[0x21] = b;
        HSD_PadLibData[0x22] = c;
    }
    HSD_PadLibData[0x27] = arg0->scaleTrigger;
    HSD_PadLibData[0x29] = arg0->crossDir;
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
    return HSD_PadMasterStatus[no].err;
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
    HSD_PadStatus *status;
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
            status = &HSD_PadCopyStatus[(u8)i];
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
    dbgPrintf("%08x %08x %08x %08x %d\n", pad->held, pad->pressed, pad->released, pad->repeat, pad->err);
    dbgPrintf("(%+1.2f %+1.2f) ", pad->stickX, pad->stickY);
    dbgPrintf("(%+1.2f %+1.2f) ", pad->subStickX, pad->subStickY);
    dbgPrintf("%+1.2f %+1.2f\n", pad->analogL, pad->analogR);
}

void padRumbleSet(u8 arg0, s32 arg1) {
    extern void HSD_PadRumbleAdd(); /* used differently here than in its header */
    extern void HSD_PadRumbleRemove(); /* used differently here than in its header */
    switch (arg1) {
    case 3:
        HSD_PadRumbleAdd(arg0, 0, 0xA, 0, padRumbleLong);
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
            HSD_PadRumbleAdd((u8)a, 0, u, 0, padRumbleLong);
            break;
        case 1:
            HSD_PadRumbleAdd((u8)a, 1, u, 0, padRumble4);
            break;
        case 2:
            HSD_PadRumbleAdd((u8)a, 2, u, 0, padRumble8);
            break;
        case 3:
            HSD_PadRumbleAdd((u8)a, 3, u, 0, padRumble10);
            break;
        }
    }
}
