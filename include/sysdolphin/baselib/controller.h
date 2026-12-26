#ifndef SYSDOLPHIN_BASELIB_CONTROLLER_H
#define SYSDOLPHIN_BASELIB_CONTROLLER_H

#include "common.h"
#include "sysdolphin/baselib/rumble.h"
#include "dolphin/pad.h"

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

/* What PADRead gives for the four controllers. */
typedef struct HSD_PadData {
    /* 0x00 */ PADStatus stat[4];
    /* 0x30 */ s32 motors; /* the result of PADRead: a bit for each controller with a motor */
} HSD_PadData;

typedef struct HSD_PadRumbleInfo {
    /* 0x00 */ u16 max_list;
    /* 0x04 */ HSD_PadRumbleListData *listdatap; /* the free ones */
} HSD_PadRumbleInfo;

/* The state of the library, with Melee's names. */
typedef struct PadLibData {
    /* 0x00 */ u8 qnum;
    /* 0x01 */ u8 qread;
    /* 0x02 */ u8 qwrite;
    /* 0x03 */ u8 qcount;
    /* 0x04 */ u8 qtype; /* what happens when the queue is full */
    /* 0x08 */ HSD_PadData *queue;
    /* 0x0C */ s32 repeat_start;
    /* 0x10 */ s32 repeat_interval;
    /* 0x14 */ u8 adc_type;
    /* 0x15 */ s8 adc_th;
    /* 0x18 */ f32 adc_angle;
    /* 0x1C */ u8 clamp_stickType;
    /* 0x1D */ u8 clamp_stickShift;
    /* 0x1E */ s8 clamp_stickMax;
    /* 0x1F */ s8 clamp_stickMin;
    /* 0x20 */ u8 clamp_analogLRShift;
    /* 0x21 */ u8 clamp_analogLRMax;
    /* 0x22 */ u8 clamp_analogLRMin;
    /* 0x23 */ u8 clamp_analogABShift;
    /* 0x24 */ u8 clamp_analogABMax;
    /* 0x25 */ u8 clamp_analogABMin;
    /* 0x26 */ s8 scale_stick;
    /* 0x27 */ u8 scale_analogLR;
    /* 0x28 */ u8 scale_analogAB;
    /* 0x29 */ u8 cross_dir;
    /* 0x2A */ u8 reset_switch_status;
    /* 0x2B */ u8 reset_switch;
    /* 0x2C */ HSD_PadRumbleInfo rumble_info;
} PadLibData;

extern PadLibData HSD_PadLibData;
extern HSD_PadStatus HSD_PadMasterStatus[4];
extern HSD_PadStatus HSD_PadCopyStatus[4];

u8 HSD_PadGetRawQueueCount(void);
void HSD_PadRenewRawStatus(); /* no parameter list: callers pass different arguments */
void HSD_PadFlushQueue(s32 arg0);
void HSD_PadRenewMasterStatus(void);
void HSD_PadRenewCopyStatus(void);
void HSD_PadInit(u8 arg0, HSD_PadData *arg1, u16 arg2, HSD_PadRumbleListData *arg3);

#endif
