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

/* what the library works with */
struct {
    /* 0x000 */ HSD_PadData queue[5];
    /* 0x104 */ HSD_PadRumbleListData rumbles[12];
} padQueue;
PadConfig padConfig;
PadInput padAll;
PadInput padStates[4];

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
    HSD_PadInit(5, padQueue.queue, 12, padQueue.rumbles);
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
        HSD_PadLibData.repeat_start = x;
        HSD_PadLibData.repeat_interval = y;
    }
    {
        f32 f = arg0->adcAngle;
        u8 c = arg0->adcType;
        u8 d = arg0->adcTh;
        HSD_PadLibData.adc_type = c;
        HSD_PadLibData.adc_th = d;
        HSD_PadLibData.adc_angle = f;
    }
    {
        u8 a, b, c, d;
        d = arg0->stickMin; c = arg0->stickMax; b = arg0->stickShift; a = arg0->stickType;
        HSD_PadLibData.clamp_stickType = a;
        HSD_PadLibData.clamp_stickShift = b;
        HSD_PadLibData.clamp_stickMax = c;
        HSD_PadLibData.clamp_stickMin = d;
    }
    HSD_PadLibData.scale_stick = arg0->scaleStick;
    {
        u8 a, b, c;
        c = arg0->triggerMin; b = arg0->triggerMax; a = arg0->triggerShift;
        HSD_PadLibData.clamp_analogLRShift = a;
        HSD_PadLibData.clamp_analogLRMax = b;
        HSD_PadLibData.clamp_analogLRMin = c;
    }
    HSD_PadLibData.scale_analogLR = arg0->scaleTrigger;
    HSD_PadLibData.cross_dir = arg0->crossDir;
    return prev;
}

void padFlush(s32 unused0) {
    HSD_PadFlushQueue(1);
}

void padClear(void) {
    f32 f;
    padAll.released = 0;
    padAll.held = 0;
    padAll.pressed = 0;
    padAll.repeat = 0;
    padAll.last = 0;
    f = 0.0f;
    padAll.analogR = f;
    padAll.analogL = f;
    padAll.stickY = f;
    padAll.stickX = f;
    padAll.subStickY = f;
    padAll.subStickX = f;
    padStates[0].resetTimer = -1;
    padStates[0].unk34 = -1;
    padStates[0].stickLen = -1;
    padStates[0].released = -1;
    padStates[0].held = -1;
    padStates[0].pressed = -1;
    padStates[0].repeat = -1;
    padStates[0].last = -1;
    padStates[0].flags = -1;
    padStates[0].analogR = f;
    padStates[0].analogL = f;
    padStates[0].stickY = f;
    padStates[0].stickX = f;
    padStates[0].subStickY = f;
    padStates[0].subStickX = f;
    padStates[1].resetTimer = -1;
    padStates[1].unk34 = -1;
    padStates[1].stickLen = -1;
    padStates[1].released = -1;
    padStates[1].held = -1;
    padStates[1].pressed = -1;
    padStates[1].repeat = -1;
    padStates[1].last = -1;
    padStates[1].flags = -1;
    padStates[1].analogR = f;
    padStates[1].analogL = f;
    padStates[1].stickY = f;
    padStates[1].stickX = f;
    padStates[1].subStickY = f;
    padStates[1].subStickX = f;
    padStates[2].resetTimer = -1;
    padStates[2].unk34 = -1;
    padStates[2].stickLen = -1;
    padStates[2].released = -1;
    padStates[2].held = -1;
    padStates[2].pressed = -1;
    padStates[2].repeat = -1;
    padStates[2].last = -1;
    padStates[2].flags = -1;
    padStates[2].analogR = f;
    padStates[2].analogL = f;
    padStates[2].stickY = f;
    padStates[2].stickX = f;
    padStates[2].subStickY = f;
    padStates[2].subStickX = f;
    padStates[3].resetTimer = -1;
    padStates[3].unk34 = -1;
    padStates[3].stickLen = -1;
    padStates[3].released = -1;
    padStates[3].held = -1;
    padStates[3].pressed = -1;
    padStates[3].repeat = -1;
    padStates[3].last = -1;
    padStates[3].flags = -1;
    padStates[3].analogR = f;
    padStates[3].analogL = f;
    padStates[3].stickY = f;
    padStates[3].stickX = f;
    padStates[3].subStickY = f;
    padStates[3].subStickX = f;
}

void padUpdateStickDir(PadInput *pad, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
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
    diff = len - pad->stickLen;
    pad->stickLen = len;
    pad->held &= 0xFFF0FFFF;
    if (len < 15.0f) {
        pad->flags &= ~1;
        return;
    }
    if (diff < -2.5f) {
        pad->flags &= ~1;
        return;
    }
    if (len > 69.0f) {
        pad->flags |= 1;
    }
    if (diff > 5.0f) {
        pad->flags |= 1;
    }
    if (pad->flags & 1) {
        if (ang < -2.356194490192345 + t) {
            pad->held |= 0x40000;
        }
        if (ang >= -2.356194490192345 - t && ang <= -0.7853981633974483 + t) {
            pad->held |= 0x20000;
        }
        if (ang > -0.7853981633974483 - t && ang < 0.7853981633974483 + t) {
            pad->held |= 0x80000;
        }
        if (ang >= 0.7853981633974483 - t && ang <= 2.356194490192345 + t) {
            pad->held |= 0x10000;
        }
        if (ang > 2.356194490192345 - t) {
            pad->held |= 0x40000;
        }
    }
}


/* the buttons of all controllers together */
#define ALL_PADS (&padAll)
#define SYS_FLAGS (sysWork.flags)

static inline void addButtons(u32 *all, u32 buttons) {
    *all |= buttons;
}

static inline void updateStick(PadInput *pad, s8 x, s8 y) {
    padUpdateStickDir(pad, HSD_PadLibData.adc_th, HSD_PadLibData.adc_angle, x, y);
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
    s32 u;
    if (optionData.rumble[a] != 0) {
        switch (b) {
        case 0:
            HSD_PadRumbleAdd((u8)a, 0, (s32) u, 0, padRumbleLong);
            break;
        case 1:
            HSD_PadRumbleAdd((u8)a, (s32) 1, (s32) u, 0, padRumble4);
            break;
        case 2:
            HSD_PadRumbleAdd((u8)a, (s32) 2, (s32) u, 0, padRumble8);
            break;
        case 3:
            HSD_PadRumbleAdd((u8)a, (s32) 3, (s32) u, 0, padRumble10);
            break;
        }
    }
}
