#ifndef AUTO_TEXT_8000984C_H
#define AUTO_TEXT_8000984C_H

#include "common.h"
#include "dolphin/mtx.h"

/* One controller after padUpdate; padAll combines all of them. */
typedef struct PadInput {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 stickX;
    /* 0x08 */ f32 stickY;
    /* 0x0C */ f32 subStickX;
    /* 0x10 */ f32 subStickY;
    /* 0x14 */ f32 analogL;
    /* 0x18 */ f32 analogR;
    /* 0x1C */ u32 last;
    /* 0x20 */ u32 repeat;
    /* 0x24 */ u32 held;
    /* 0x28 */ u32 pressed;
    /* 0x2C */ u32 released;
    /* 0x30 */ s32 stickLen;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 err;
    /* 0x3C */ s32 resetTimer;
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
