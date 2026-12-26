#ifndef SYSDOLPHIN_BASELIB_CONTROLLER_H
#define SYSDOLPHIN_BASELIB_CONTROLLER_H

#include "common.h"

/* The state of a controller, as in Melee. */
typedef struct HSD_PadStatus {
    /* 0x00 */ u32 button;
    /* 0x04 */ u32 last_button;
    /* 0x08 */ u32 trigger;
    /* 0x0C */ u32 repeat;
    /* 0x10 */ u32 release;
    /* 0x14 */ s32 repeat_count;
    /* 0x18 */ s8 stickX;
    /* 0x19 */ s8 stickY;
    /* 0x1A */ s8 subStickX;
    /* 0x1B */ s8 subStickY;
    /* 0x1C */ u8 analogL;
    /* 0x1D */ u8 analogR;
    /* 0x1E */ u8 analogA;
    /* 0x1F */ u8 analogB;
    /* 0x20 */ f32 nml_stickX;
    /* 0x24 */ f32 nml_stickY;
    /* 0x28 */ f32 nml_subStickX;
    /* 0x2C */ f32 nml_subStickY;
    /* 0x30 */ f32 nml_analogL;
    /* 0x34 */ f32 nml_analogR;
    /* 0x38 */ f32 nml_analogA;
    /* 0x3C */ f32 nml_analogB;
    /* 0x40 */ u8 cross_dir;
    /* 0x41 */ u8 support_rumble;
    /* 0x42 */ s8 err;
} HSD_PadStatus;

extern u8 HSD_PadLibData[0x34];
extern HSD_PadStatus HSD_PadMasterStatus[4];
extern HSD_PadStatus HSD_PadCopyStatus[4];

u8 HSD_PadGetRawQueueCount(void);
void HSD_PadRenewRawStatus(); /* no parameter list: callers pass different arguments */
void HSD_PadFlushQueue(s32 arg0);
void HSD_PadRenewMasterStatus(void);
void HSD_PadRenewCopyStatus(void);
void HSD_PadInit(u8 arg0, s32 arg1, u16 arg2, s32 arg3);

#endif
