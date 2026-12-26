/* 0x801507F8-0x80151BBC. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/rumble.h"
#include "dolphin/os.h"
#include "dolphin/pad.h"
#include "math.h"

PadLibData HSD_PadLibData;
HSD_PadStatus HSD_PadMasterStatus[4];
HSD_PadStatus HSD_PadCopyStatus[4];

u8 HSD_PadGetRawQueueCount(void) {
    s32 en;
    u8 v;
    s32 pad[2];
    en = OSDisableInterrupts();
    v = HSD_PadLibData.qcount;
    OSRestoreInterrupts(en);
    return v;
}

static const u32 padDirBits[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

void HSD_PadRenewRawStatus(void) {
    HSD_PadData cur;
    u8 spare[0x20];
    PadLibData *h = &HSD_PadLibData;
    HSD_PadData *prev;
    u32 flags;
    int i;
    HSD_PadRumbleInterpret();
    cur.motors = PADRead(cur.stat);
    prev = &h->queue[h->qwrite];
    if (h->qcount == h->qnum) {
        switch (h->qtype) {
        case 0: {
            HSD_PadData *n;
            h->qread = (h->qread + 1) % h->qnum;
            n = &h->queue[h->qread];
            if (h->qnum != 1) {
                n->stat[0].button = prev->stat[0].button | n->stat[0].button;
                n->stat[1].button = prev->stat[1].button | n->stat[1].button;
                n->stat[2].button = prev->stat[2].button | n->stat[2].button;
                n->stat[3].button = prev->stat[3].button | n->stat[3].button;
            } else {
                cur.stat[0].button = cur.stat[0].button | n->stat[0].button;
                cur.stat[1].button = cur.stat[1].button | n->stat[1].button;
                cur.stat[2].button = cur.stat[2].button | n->stat[2].button;
                cur.stat[3].button = cur.stat[3].button | n->stat[3].button;
            }
            break;
        }
        case 1:
            h->qread = (h->qread + 1) % h->qnum;
            break;
        case 2:
            goto skip;
        }
    } else {
        h->qcount = h->qcount + 1;
    }
    *prev = cur;
    h->qwrite = (h->qwrite + 1) % h->qnum;
skip:
    flags = 0;
    for (i = 0; i < 4; i++) {
        if (cur.stat[i].err == -1) {
            flags |= padDirBits[i];
        }
    }
    if (flags != 0) {
        PADReset(flags);
    }
    if (OSGetResetSwitchState() != 0) {
        h->reset_switch_status = 1;
    } else if (h->reset_switch_status != 0) {
        h->reset_switch = 1;
        h->reset_switch_status = 0;
    }
}

void HSD_PadFlushQueue(s32 arg0) {
    s32 en;
    s32 pad[4];
    PadLibData *p = &HSD_PadLibData;
    HSD_PadData *b;
    HSD_PadData *a;
    u8 v;
    en = OSDisableInterrupts();
    switch (arg0) {
    case 0:
        while (p->qcount > 1) {
            u8 old = p->qread;
            a = &p->queue[old];
            p->qread = (old + 1) % p->qnum;
            b = &p->queue[p->qread];
            b->stat[0].button = a->stat[0].button | b->stat[0].button;
            b->stat[1].button = a->stat[1].button | b->stat[1].button;
            b->stat[2].button = a->stat[2].button | b->stat[2].button;
            b->stat[3].button = a->stat[3].button | b->stat[3].button;
            p->qcount = p->qcount - 1;
        }
        break;
    case 1:
        p->qread = p->qwrite;
        p->qcount = 0;
        break;
    case 2:
        if (p->qcount > 1) {
            if (p->qwrite != 0) {
                v = p->qwrite - 1;
            } else {
                v = p->qnum - 1;
            }
            p->qread = v;
            p->qcount = 1;
        }
        break;
    }
    OSRestoreInterrupts(en);
}

void HSD_PadClampCheck1(u8 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 temp_r7;

    temp_r7 = *arg0;
    if (temp_r7 < arg2) {
        *arg0 = 0;
        return;
    }
    if (temp_r7 > arg3) {
        *arg0 = arg3;
    }
    if (arg1 == 1) {
        *arg0 -= arg2;
    }
}

static inline f32 rsqrt80150C68(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

void HSD_PadClampCheck3(s8 *x, s8 *y, u8 shift, s8 min, s8 max) {
    f32 r = rsqrt80150C68((f32)*x * (f32)*x + (f32)*y * (f32)*y);
    if (r < min) {
        *x = *y = 0;
        return;
    }
    if (r > max) {
        *x = (f32)*x * max / r;
        *y = (f32)*y * max / r;
        r = rsqrt80150C68((f32)*x * (f32)*x + (f32)*y * (f32)*y);
    }
    if (shift == 1 && r > 1e-10f) {
        *x = *x - (f32)*x * min / r;
        *y = *y - (f32)*y * min / r;
    }
}

static inline f32 sqrt_150(f32 d) {
    volatile f32 y[2];
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y[0] = (f32) ((f64) d * r);
        return y[0];
    }
    return d;
}

void HSD_PadADConvertCheck1(u32 *arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    PadLibData *g = &HSD_PadLibData;
    f32 len;
    f32 ang;
    f32 t;
    len = sqrt_150((f32) arg1 * (f32) arg1 + (f32) arg2 * (f32) arg2);
    if (0.0f == (f32) arg1) {
        if ((f32) arg2 >= 0.0f) {
            ang = 1.5707963705062866f;
        } else {
            ang = -1.5707963705062866f;
        }
    } else {
        ang = atan2((f32) arg2, (f32) arg1);
    }
    t = 0.5f * g->adc_angle;
    if (!(len < (f32) g->adc_th)) {
        if (ang < -2.356194490192345 + t) {
            *arg0 |= arg5;
        }
        if (ang >= -2.356194490192345 - t && ang <= -0.7853981633974483 + t) {
            *arg0 |= arg4;
        }
        if (ang > -0.7853981633974483 - t && ang < 0.7853981633974483 + t) {
            *arg0 |= arg6;
        }
        if (ang >= 0.7853981633974483 - t && ang <= 2.356194490192345 + t) {
            *arg0 |= arg3;
        }
        if (ang > 2.356194490192345 - t) {
            *arg0 |= arg5;
        }
    }
}

void HSD_PadCrossDir(HSD_PadStatus *mp) {
    switch (HSD_PadLibData.cross_dir) {
    case 0:
        break;
    case 1:
        if (mp->button & 0xC) {
            mp->button &= ~3;
        }
        break;
    case 2:
        if (mp->button & 3) {
            mp->button &= ~0xC;
        }
        break;
    case 3:
        if (mp->button & 0xC) {
            if (mp->button & 3) {
                if (mp->cross_dir == 1) {
                    mp->button &= ~3;
                } else {
                    mp->button &= ~0xC;
                }
            } else {
                mp->cross_dir = 1;
            }
        } else if (mp->button & 3) {
            mp->cross_dir = 2;
        }
        break;
    }
}

static inline void HSD_PadClamp(HSD_PadStatus *mp) {
    PadLibData *p = &HSD_PadLibData;
    switch (p->clamp_stickType) {
    case 0:
        HSD_PadClampCheck3(&mp->stickX, &mp->stickY, p->clamp_stickShift, p->clamp_stickMin, p->clamp_stickMax);
        HSD_PadClampCheck3(&mp->subStickX, &mp->subStickY, p->clamp_stickShift, p->clamp_stickMin, p->clamp_stickMax);
        break;
    default:
        break;
    }
    HSD_PadClampCheck1(&mp->analogL, p->clamp_analogLRShift, p->clamp_analogLRMin, p->clamp_analogLRMax);
    HSD_PadClampCheck1(&mp->analogR, p->clamp_analogLRShift, p->clamp_analogLRMin, p->clamp_analogLRMax);
    HSD_PadClampCheck1(&mp->analogA, p->clamp_analogABShift, p->clamp_analogABMin, p->clamp_analogABMax);
    HSD_PadClampCheck1(&mp->analogB, p->clamp_analogABShift, p->clamp_analogABMin, p->clamp_analogABMax);
}

static inline void HSD_PadADConvert(HSD_PadStatus *mp) {
    PadLibData *p = &HSD_PadLibData;
    switch (p->adc_type) {
    case 0:
        HSD_PadADConvertCheck1(&mp->button, mp->stickX, mp->stickY, 0x10000, 0x20000, 0x40000, 0x80000);
        HSD_PadADConvertCheck1(&mp->button, mp->subStickX, mp->subStickY, 0x100000, 0x200000, 0x400000, 0x800000);
        break;
    default:
        break;
    }
}

static inline void HSD_PadScale(HSD_PadStatus *mp) {
    PadLibData *p = &HSD_PadLibData;
    mp->nml_stickX = (f32)mp->stickX / p->scale_stick;
    mp->nml_stickY = (f32)mp->stickY / p->scale_stick;
    mp->nml_subStickX = (f32)mp->subStickX / p->scale_stick;
    mp->nml_subStickY = (f32)mp->subStickY / p->scale_stick;
    mp->nml_analogL = (f32)mp->analogL / p->scale_analogLR;
    mp->nml_analogR = (f32)mp->analogR / p->scale_analogLR;
    mp->nml_analogA = (f32)mp->analogA / p->scale_analogAB;
    mp->nml_analogB = (f32)mp->analogB / p->scale_analogAB;
}

#pragma push
#pragma inline_depth(1)
void HSD_PadRenewMasterStatus(void) {
    PadLibData *h = &HSD_PadLibData;
    HSD_PadStatus *slot = HSD_PadMasterStatus;
    PADStatus *src;
    s32 flags;
    int i;
    s32 en;
    s32 pad[2];
    en = OSDisableInterrupts();
    if (h->qcount != 0) {
        src = h->queue[h->qread].stat;
        flags = h->queue[h->qread].motors;
        h->qread = (h->qread + 1) % h->qnum;
        h->qcount--;
        for (i = 0; i < 4; i++, slot++, src++) {
            slot->last_button = slot->button;
            slot->err = src->err;
            slot->support_rumble = (flags & padDirBits[i]) ? 1 : 0;
            if (slot->err == 0) {
                slot->button = src->button;
                slot->stickX = src->stickX;
                slot->stickY = src->stickY;
                slot->subStickX = src->substickX;
                slot->subStickY = src->substickY;
                slot->analogL = src->triggerLeft;
                slot->analogR = src->triggerRight;
                slot->analogA = src->analogA;
                slot->analogB = src->analogB;
                HSD_PadClamp(slot);
                HSD_PadADConvert(slot);
                HSD_PadScale(slot);
                HSD_PadCrossDir(slot);
            } else if (slot->err == -3) {
                slot->err = 0;
            } else {
                slot->button = 0;
                slot->subStickY = 0; slot->subStickX = 0; slot->stickY = 0; slot->stickX = 0;
                slot->analogB = 0; slot->analogA = 0; slot->analogR = 0; slot->analogL = 0;
                slot->nml_subStickY = 0.0f; slot->nml_subStickX = 0.0f;
                slot->nml_stickY = 0.0f; slot->nml_stickX = 0.0f;
                slot->nml_analogB = 0.0f; slot->nml_analogA = 0.0f;
                slot->nml_analogR = 0.0f; slot->nml_analogL = 0.0f;
            }
            slot->trigger = slot->button & (slot->last_button ^ slot->button);
            slot->release = slot->last_button & (slot->last_button ^ slot->button);
            if ((slot->last_button ^ slot->button) != 0) {
                slot->repeat = slot->trigger;
                slot->repeat_count = h->repeat_start;
            } else if (--slot->repeat_count != 0) {
                slot->repeat = 0;
            } else {
                slot->repeat = slot->button;
                slot->repeat_count = h->repeat_interval;
            }
        }
    }
    OSRestoreInterrupts(en);
}

#pragma pop
void HSD_PadRenewCopyStatus(void) {
    PadLibData *base = &HSD_PadLibData;
    HSD_PadStatus *src = HSD_PadMasterStatus;
    HSD_PadStatus *dst = HSD_PadCopyStatus;
    int i;
    for (i = 0; i < 4; i++, src++, dst++) {
        dst->last_button = dst->button;
        dst->err = src->err;
        dst->support_rumble = src->support_rumble;
        if (dst->err == 0) {
            dst->button = src->button;
            dst->stickX = src->stickX;
            dst->stickY = src->stickY;
            dst->subStickX = src->subStickX;
            dst->subStickY = src->subStickY;
            dst->analogL = src->analogL;
            dst->analogR = src->analogR;
            dst->analogA = src->analogA;
            dst->analogB = src->analogB;
            dst->nml_stickX = src->nml_stickX;
            dst->nml_stickY = src->nml_stickY;
            dst->nml_subStickX = src->nml_subStickX;
            dst->nml_subStickY = src->nml_subStickY;
            dst->nml_analogL = src->nml_analogL;
            dst->nml_analogR = src->nml_analogR;
            dst->nml_analogA = src->nml_analogA;
            dst->nml_analogB = src->nml_analogB;
        } else {
            dst->button = 0;
            dst->subStickY = 0; dst->subStickX = 0; dst->stickY = 0; dst->stickX = 0;
            dst->analogB = 0; dst->analogA = 0; dst->analogR = 0; dst->analogL = 0;
            dst->nml_subStickY = 0.0f; dst->nml_subStickX = 0.0f;
            dst->nml_stickY = 0.0f; dst->nml_stickX = 0.0f;
            dst->nml_analogB = 0.0f; dst->nml_analogA = 0.0f;
            dst->nml_analogR = 0.0f; dst->nml_analogL = 0.0f;
        }
        dst->trigger = dst->button & (dst->last_button ^ dst->button);
        dst->release = dst->last_button & (dst->last_button ^ dst->button);
        if ((dst->last_button ^ dst->button) != 0) {
            dst->repeat = dst->trigger;
            dst->repeat_count = base->repeat_start;
        } else if (--dst->repeat_count != 0) {
            dst->repeat = 0;
        } else {
            dst->repeat = dst->button;
            dst->repeat_count = base->repeat_interval;
        }
    }
}

void HSD_PadInit(u8 arg0, HSD_PadData *arg1, u16 arg2, HSD_PadRumbleListData *arg3) {
    static HSD_PadStatus statusDefault = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };
    static PadLibData libDefault = {
        0, 0, 0, 0, 0, NULL, 45, 8, 0, 30, 0.0f, 0, 0, 127, 0, 0, 255, 0, 0, 255, 0, 127, 255, 255,
    };
    PadLibData *h = &HSD_PadLibData;
    int i;
    *h = libDefault;
    h->qnum = arg0;
    h->queue = arg1;
    HSD_PadRumbleInit(arg2, arg3);
    for (i = 0; i < 4; i++) {
        HSD_PadMasterStatus[i] = statusDefault;
        HSD_PadCopyStatus[i] = statusDefault;
    }
    PADInit();
}

#pragma push
#pragma dont_inline on
#pragma pop
#pragma push
#pragma dont_inline off
#pragma pop
