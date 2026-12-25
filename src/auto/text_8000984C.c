/* 0x8000984C-0x8000B108. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "math.h"

extern f32 lbl_802001D0;
extern f64 lbl_802001D8;
extern f64 lbl_802001E0;
extern u8 lbl_8017B838[];
u8 lbl_801A8990[0x284];
u8 lbl_801A8C14[0x20];
u32 lbl_801A8C34[0x10];
typedef struct Blk32 { s32 w[8]; } Blk32;
void HSD_PadInit(s32, void *, s32, void *);
void rumbleSetMax(s32);
void padSetDefaultConfig(u8 *arg0);
void padClear(void);
void OSGetResetCode(void);
s32 sndRequest(s32, s32, s32, s32);
extern u32 lbl_801A8C34[];
extern char lbl_801A8760[];
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 dbgPrintf(const char *, ...);
extern char lbl_801FD888;
extern char lbl_801FD890;
extern char lbl_801FD898;
extern char lbl_801FD88C;
extern char lbl_801FD868;
extern char lbl_801FD870;
extern char lbl_801FD878;
extern char lbl_801FD880;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void HSD_PadRumbleAdd();
void dbgMenuDraw(ObjA3 *);
void dbgMenuPrintCursor(ObjA3 *);
void dbgMenuPrintBlank(ObjA3 *);
void dbgMenuMove(ObjA3 *);
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
void heapFree();
s32 dbgPrintf(const char *fmt, ...);
void dbgTextReset(void);
void padInit(void) {
    HSD_PadInit(5, lbl_801A8990, 0xC, lbl_801A8990 + 0x104);
    rumbleSetMax(3);
    *(Blk32 *)(lbl_801A8990 + 0x284) = *(Blk32 *)lbl_8017B838;
    padSetDefaultConfig((u8 *)1);
    padClear();
    OSGetResetCode();
}

void padRetraceCallback(void) {
    extern void HSD_PadRenewRawStatus(s32, void *);
    s32 v = *(s32 *)(lbl_801A8D78 + 0x30);
    *(s32 *)(lbl_801A8D78 + 0x30) = v + 1;
    HSD_PadRenewRawStatus(v, lbl_801A8D78);
}

extern u8 lbl_8017B838[];
extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801A8990[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
u8 *padSetConfig(u8 *arg0);
void padSetDefaultConfig(u8 *arg0);
void padClear(void);
void padSetDefaultConfig(u8 *arg0) {
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF494 = arg0;
    padSetConfig(arg0);
}

extern u8 lbl_8017B858[];
extern u8 lbl_801A8C14[];
extern u8 lbl_801FB098[];
extern u8 *lbl_801FF490;
extern u8 *lbl_801FF494;
void padClear(void);
u8 *padSetConfig(u8 *arg0) {
    u8 *prev = lbl_801FF490;
    if (arg0 == NULL) {
        arg0 = lbl_801FF494;
    }
    if (arg0 == (u8 *)1) {
        arg0 = lbl_8017B838;
    }
    if (arg0 == (u8 *)2) {
        arg0 = lbl_8017B858;
    }
    if (arg0 == (u8 *)3) {
        arg0 = lbl_801A8C14;
    }
    lbl_801FF490 = arg0;
    {
        s32 x = *(s32 *)(arg0 + 0);
        s32 y = *(s32 *)(arg0 + 4);
        *(s32 *)(lbl_801FB098 + 0xC) = x;
        *(s32 *)(lbl_801FB098 + 0x10) = y;
    }
    {
        f32 f = *(f32 *)(arg0 + 0xC);
        u8 c = arg0[8];
        u8 d = arg0[9];
        lbl_801FB098[0x14] = c;
        lbl_801FB098[0x15] = d;
        *(f32 *)(lbl_801FB098 + 0x18) = f;
    }
    {
        u8 a, b, c, d;
        d = arg0[0x13]; c = arg0[0x12]; b = arg0[0x11]; a = arg0[0x10];
        lbl_801FB098[0x1C] = a;
        lbl_801FB098[0x1D] = b;
        lbl_801FB098[0x1E] = c;
        lbl_801FB098[0x1F] = d;
    }
    lbl_801FB098[0x26] = arg0[0x14];
    {
        u8 a, b, c;
        c = arg0[0x1B]; b = arg0[0x1A]; a = arg0[0x19];
        lbl_801FB098[0x20] = a;
        lbl_801FB098[0x21] = b;
        lbl_801FB098[0x22] = c;
    }
    lbl_801FB098[0x27] = arg0[0x1C];
    lbl_801FB098[0x29] = arg0[0x1D];
    return prev;
}

void padFlush() {
    M2C_UNK HSD_PadFlushQueue(M2C_UNK);
    HSD_PadFlushQueue(1);
}

extern f32 lbl_802001D0;
void padClear(void) {
    s32 *p = (s32 *)lbl_801A8990;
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

extern f32 lbl_802001D0;
extern f64 lbl_802001D8;
extern f64 lbl_802001E0;
void padUpdateStickDir(u8 *arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 atan2(f32, f32);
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
typedef struct PadInput {
    u32 flags;
    f32 stickX;
    f32 stickY;
    f32 subStickX;
    f32 subStickY;
    f32 analogL;
    f32 analogR;
    u32 last;
    u32 repeat;
    u32 held;
    u32 pressed;
    u32 released;
    s32 stickLen;
    s32 unk34;
    s32 err;
    s32 resetTimer;
} PadInput;

PadInput lbl_801A8C74[4];

/* the buttons of all controllers together */
#define ALL_PADS ((PadInput *)lbl_801A8C34)
#define SYS_FLAGS (*(u32 *)(lbl_801A8D78 + 0x1370))

extern u8 lbl_801FB0CC[];
extern u8 lbl_801FB1DC[];

static inline void addButtons(u32 *all, u32 buttons) {
    *all |= buttons;
}

static inline void updateStick(PadInput *pad, s8 x, s8 y) {
    padUpdateStickDir((u8 *)pad, ((PadLib *)lbl_801FB098)->adc_th, ((PadLib *)lbl_801FB098)->adc_angle, x, y);
}

static inline u32 getPressed(u32 last, u32 held) {
    return held & (last ^ held);
}

static inline u32 getReleased(u32 held, u32 last) {
    return last & (last ^ held);
}

static inline s32 getPadError(u8 no) {
    return ((PadStatus *)lbl_801FB0CC)[no].err;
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
    extern void sndRequestRun(void);
    extern void dbgTextReset(void);
    extern void HSD_PadRenewMasterStatus(void);
    extern void HSD_PadRenewCopyStatus(void);
    extern s32 OSGetResetSwitchState(void);
    u8 *sys = lbl_801A8D78;
    PadInput *pad;
    PadStatus *status;
    s32 i;

    (*(s32 *)(sys + 0x34))++;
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
        pad = &lbl_801A8C74[i];
        pad->err = getPadError(i);
        if (pad->err == 0) {
            status = &((PadStatus *)lbl_801FB1DC)[(u8)i];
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
                        *(u32 *)(sys + 0x1370) |= 0x10;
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

extern char lbl_8017B818[];
extern void HSD_PadRumbleRemove();
void dbgPrintPad(char *arg0) {
    char *s = lbl_8017B818;
    dbgPrintf(s + 0x60, *(s32 *)(arg0 + 0x24), *(s32 *)(arg0 + 0x28), *(s32 *)(arg0 + 0x2C), *(s32 *)(arg0 + 0x20), *(s32 *)(arg0 + 0x38));
    dbgPrintf(s + 0x78, *(f32 *)(arg0 + 4), *(f32 *)(arg0 + 8));
    dbgPrintf(s + 0x78, *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    dbgPrintf(s + 0x8C, *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
}

void padRumbleSet(u8 arg0, s32 arg1) {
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
    M2C_UNK HSD_PadRumbleRemoveAll();
    HSD_PadRumbleRemoveAll();
}

void padRumblePlay(s32 a, s32 b) {
    s32 u;
    if (lbl_801AA12C[a + 0x24] != 0) {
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

void dbgMenuInit(void *arg0, s32 arg1, s8 arg2) {
    M2C_FIELD(arg0, s16 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    M2C_FIELD(arg0, s8 *, 6) = arg2;
    M2C_FIELD(arg0, s8 *, 7) = 1;
    M2C_FIELD(arg0, void **, 0x10) = arg0;
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

void dbgMenuRun(ObjA3 *o) {
    switch (o->f2) {
    case 0:
        o->f2 = o->f2 + 1;
    case 1:
        if (o->f3 == 0) {
            dbgMenuMove(o);
            o->f8(o->f10, o->f7);
        }
        dbgMenuDraw(o);
        break;
    case 0xF0:
    case 0xF8:
        break;
    }
}

void dbgMenuDraw(ObjA3 *o) {
    s32 i;
    o->f8(o->f10, 0x100);
    for (i = 1; i <= o->f6; i++) {
        if (i == o->f7) {
            dbgMenuPrintCursor(o);
        } else {
            dbgMenuPrintBlank(o);
        }
        o->f8(o->f10, i + 0x100);
    }
    o->f8(o->f10, 0x1FF);
}

void dbgMenuMove(ObjA3 *arg0) {
    u8 *o = (u8 *)arg0;
    u32 *in = lbl_801A8C34;
    u32 *pad;

    if ((pad = *(u32 **)(o + 0x18)) != NULL) {
        in = pad;
    }
    if (in[9] & 0xFFF0FFF0) {
        return;
    }
    switch (o[5]) {
    case 0:
        if (in[8] & 0x20004) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10008) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 1:
        if (in[8] & 0x20000) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x10000) {
            sndRequest(0x300, 7, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    case 2:
        if (in[8] & 0x80002) {
            sndRequest(0x300, 8, 0x7F00, 0);
            if (o[7] >= o[6]) {
                o[7] = 1;
            } else {
                o[7] = o[7] + 1;
            }
        }
        if (in[8] & 0x40001) {
            sndRequest(0x300, 8, 0x7F00, 0);
            if (o[7] == 1) {
                o[7] = o[6];
            } else {
                o[7] = o[7] - 1;
            }
        }
        break;
    }
}

void dbgMenuPrintCursor(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        dbgPrintf(&lbl_801FD888);
        break;
    }
}

void dbgMenuPrintBlank(ObjA3 *o) {
    switch (o->f4) {
    case 0:
        dbgPrintf(&lbl_801FD88C);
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
    if (lbl_801A8C34[9] & 0xFFF0FFF0) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r26 = lbl_801A8C34[9];
    } else {
        var_r26 = lbl_801A8C34[8];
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
    if (lbl_801A8C34[9] & 0xFF90FFF0) {
        return 0;
    }
    if (lbl_801A8C34[9] & 0x40) {
        var_r30 = 0xA;
    }
    if (lbl_801A8C34[9] & 0x20) {
        var_r30 = 0x64;
    }
    if (lbl_801A8C34[8] & 0x80002) {
        if (arg3 & 0xF) {
            sndRequest(0x300, 8, 0x7F00, 0);
        }
        *arg0 += var_r30;
        if (*arg0 > arg2) {
            *arg0 = arg1;
        }
    }
    if (lbl_801A8C34[8] & 0x40001) {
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
    if (lbl_801A8C34[9] & 0xFFF3FFFC) {
        return 0;
    }
    if (arg3 & 0xF0) {
        var_r4 = lbl_801A8C34[9];
    } else {
        var_r4 = lbl_801A8C34[8];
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
        dbgPrintf(&lbl_801FD890);
        break;
    case 1:
        dbgPrintf(&lbl_801FD898);
        break;
    }
}

void sysClearState(void) {
    u8 *p = lbl_801A8D78;
    memset(p, 0, 0x1374);
    memset(p + 0x1374, 0, 0x40);
    PSMTXIdentity(p);
    *(s32 *)(p + 0x1360) = 0;
    *(s32 *)(p + 0x1364) = 1;
    *(s32 *)(p + 0x1368) = 1;
    *(s32 *)(p + 0x136C) = 0;
    *(s32 *)(p + 0x1370) = 0;
    *(s32 *)(p + 0x1374) = 4;
    *(s32 *)(p + 0x1378) = 1;
    *(s32 *)(p + 0x137C) = 0;
    *(s32 *)(p + 0x13A8) = 0;
    *(s32 *)(p + 0x13AC) = 0;
}

s16 fn_8000ABE8(s32 a) {
    s16 *p = lbl_801AA1F8;
    if (lbl_801AA1F8[2] < 0) {
        *p = 0;
        return 0;
    }
    if (lbl_801AA1F8[3] != 0) {
        lbl_801AA1F8[3]--;
        *p = lbl_801AA1F8[1];
        if (lbl_801AA1F8[3] == 0) {
            *p = 0;
            lbl_801AA1F8[1] = 0;
        }
    } else {
        *p = a;
    }
    return *p;
}

void pauseHold(s32 arg0) {
    s16 *p = &lbl_801AA1F8[1];
    s16 v = arg0;
    *p = 8;
    lbl_801AA1F8[3] = v;
    if (lbl_801AA1F8[3] == 0) {
        lbl_801AA1F8[0] = 0;
        *p = 0;
    }
}

void pauseInit(s32 arg0) {
    extern void pauseDebugInit(void);
    extern void pauseMenuInit(void);
    extern void trainingMenuInit(void);
    extern s16 lbl_801AA188[];
    lbl_801AA1F8[0] = 0;
    lbl_801AA1F8[1] = 0;
    lbl_801AA1F8[2] = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 8) = 0;
    *(u32 *)((char *)lbl_801AA1F8 + 0xC) = 0;
    lbl_801AA1F8[3] = 0;
    if (arg0 < 0) {
        lbl_801AA1F8[2] = -1;
    }
    switch (arg0) {
    case 0:
        break;
    case 1:
        if (lbl_801AA188[0] != 0) {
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
    extern char lbl_801A8760[];
    extern void heapFree(void *, u32);
    u32 *p = (u32 *)((char *)lbl_801AA1F8 + 0xC);
    if (*p != 0) {
        heapFree(lbl_801A8760, *p);
    }
    *p = 0;
}

s32 bgmPause(void);
s32 bgmResume(void);
s32 pauseUpdate(void *arg) {
    extern char lbl_801FD8A0;
    u32 *a = arg;
    s16 *p = lbl_801AA1F8;

    if (lbl_801AA1F8[2] < 0) {
        *p = 0;
        return 0;
    }
    if (lbl_801AA1F8[3] != 0) {
        lbl_801AA1F8[3]--;
        *p = lbl_801AA1F8[1];
        if (lbl_801AA1F8[3] == 0) {
            *p = 0;
            lbl_801AA1F8[1] = 0;
        }
        return *p;
    }
    if (lbl_801AA12C[0xC] == 0) {
        return *p;
    }
    if (*(s32 (**)(u32, void *))&lbl_801AA1F8[4] != NULL) {
        return (*(s32 (**)(u32, void *))&lbl_801AA1F8[4])(*(u32 *)&lbl_801AA1F8[6], arg);
    }
    if (lbl_801AA1F8[1] == 0) {
        if (a[10] & 0x1000) {
            sndRequest(0x300, 2, 0x7F00, 0);
            lbl_801AA1F8[1] = 0xF;
            lbl_801AA1F8[2] = 0;
            bgmPause();
            *(u8 **)&p[8] = padSetConfig((u8 *)1);
        }
        *p = lbl_801AA1F8[1] ^ lbl_801AA1F8[2];
    } else if (lbl_801AA1F8[1] > 0) {
        lbl_801AA1F8[2] = 0;
        if (!(a[9] & 0x60)) {
            dbgPrintf(&lbl_801FD8A0);
        }
        if (a[10] & 0x1000) {
            padSetConfig(*(u8 **)&p[8]);
            if (a[9] & 0x10) {
                sndRequest(0x300, 5, 0x7F00, 0);
                bgmResume();
                return -1;
            }
            sndRequest(0x300, 4, 0x7F00, 0);
            lbl_801AA1F8[1] = -4;
            lbl_801AA1F8[2] = 0;
            *p = 0xF;
            bgmResume();
        } else {
            if (a[8] & 0x10) {
                lbl_801AA1F8[2] = 0xF;
            }
            *p = lbl_801AA1F8[1] ^ lbl_801AA1F8[2];
        }
    } else {
        if (lbl_801AA1F8[1] < 0) {
            lbl_801AA1F8[1]++;
        }
        *p = 0xF;
    }
    return *p;
}

void sysInitHSD(void) {
    extern char GXNtsc480IntDf[];
    extern char lbl_801FC2E0[];
    extern struct { u8 pad[0x3C]; s32 f3c; } lbl_801AA0EC;
    extern s32 HSD_SetInitParameter(s32, ...);
    extern s32 *HSD_AllocateXFB(s32, void *);
    extern void *HSD_AllocateFifo(s32);
    extern void GXInit(void *, s32);
    extern void HSD_GXSetFifoObj(void);
    extern void HSD_InitComponent(void);
    extern void zlistSetMode(s32, s32);
    extern void gobjGetInitDefaults(void *);
    extern void HSD_GObjInit(void *);
    extern void *HSD_ObjAllocAddFree(void *, s32);
    extern void *HSD_AObjGetAllocData(void);
    extern void *HSD_FObjGetAllocData(void);
    extern void *HSD_IDGetAllocData(void);
    extern void *HSD_SListGetAllocData(void);
    extern void *HSD_VecGetAllocData(void);
    extern void *HSD_MtxGetAllocData(void);
    extern void *HSD_RObjGetAllocData(void);
    extern void *HSD_RvalueObjGetAllocData(void);
    extern void *HSD_ShadowGetAllocData(void);
    u8 sp[4];
    char *p = GXNtsc480IntDf;
    HSD_SetInitParameter(0, 0x40000);
    HSD_SetInitParameter(1, 2);
    HSD_SetInitParameter(2, 2);
    HSD_SetInitParameter(3, 0x80000);
    HSD_SetInitParameter(4, p);
    lbl_801AA0EC.f3c = *HSD_AllocateXFB(2, p);
    GXInit(HSD_AllocateFifo(0x40000), 0x40000);
    HSD_GXSetFifoObj();
    HSD_InitComponent();
    zlistSetMode(0, 0);
    gobjGetInitDefaults(sp);
    sp[0] = 0x3F;
    sp[2] = 3;
    HSD_GObjInit(sp);
    HSD_ObjAllocAddFree(lbl_801FC2E0, 0x226);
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
