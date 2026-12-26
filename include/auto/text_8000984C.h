#ifndef AUTO_TEXT_8000984C_H
#define AUTO_TEXT_8000984C_H

#include "common.h"
#include "dolphin/mtx.h"

/* One controller after padUpdate; padAll combines all of them. */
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

/* How a controller's state is turned into buttons, handed to sysdolphin. */
typedef struct PadConfig {
    /* 0x00 */ s32 repeatStart;
    /* 0x04 */ s32 repeatInterval;
    /* 0x08 */ u8 adcType;
    /* 0x09 */ u8 adcTh;
    /* 0x0C */ f32 adcAngle;
    /* 0x10 */ u8 stickType;
    /* 0x11 */ u8 stickShift;
    /* 0x12 */ s8 stickMax;
    /* 0x13 */ s8 stickMin;
    /* 0x14 */ s8 scaleStick;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 triggerShift;
    /* 0x1A */ u8 triggerMax;
    /* 0x1B */ u8 triggerMin;
    /* 0x1C */ u8 scaleTrigger;
    /* 0x1D */ u8 crossDir;
} PadConfig;

extern PadInput padAll;
extern PadInput padStates[4];
extern PadConfig padConfig;

void padInit(void);
void padRetraceCallback(s32 unused0);
void padSetDefaultConfig(PadConfig *arg0);
PadConfig *padSetConfig(); /* no parameter list: callers pass different arguments */
void padFlush(s32 unused0);
void padClear(void);
void padUpdate(void);
void dbgPrintPad(PadInput *pad);
void padRumbleSet(u8 arg0, s32 arg1);
void padRumbleStopAll(void);
void padRumblePlay(s32 a, s32 b, s32 unused2);

#endif
