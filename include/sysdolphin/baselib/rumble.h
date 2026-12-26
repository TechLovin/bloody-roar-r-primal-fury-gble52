#ifndef SYSDOLPHIN_BASELIB_RUMBLE_H
#define SYSDOLPHIN_BASELIB_RUMBLE_H

#include "common.h"

/* One running rumble script, with Melee's names. The commands are 16 bits: the operation in the top three. */
typedef struct HSD_PadRumbleListData {
    /* 0x00 */ struct HSD_PadRumbleListData *next;
    /* 0x04 */ s32 id;
    /* 0x08 */ u8 pause;
    /* 0x09 */ u8 pri;
    /* 0x0A */ u8 status;
    /* 0x0C */ u16 loop_count;
    /* 0x0E */ u16 wait;
    /* 0x10 */ s32 frame; /* frames left; -1: for ever, -2: once */
    /* 0x14 */ u16 *stack; /* start of the loop */
    /* 0x18 */ u16 *listp; /* next command */
    /* 0x1C */ u16 *headp; /* first command */
} HSD_PadRumbleListData;

/* What rumbles on one controller. */
typedef struct HSD_RumbleData {
    /* 0x00 */ u8 last_status;
    /* 0x01 */ u8 status;
    /* 0x02 */ u8 direct_status;
    /* 0x04 */ u16 nb_list;
    /* 0x08 */ HSD_PadRumbleListData *listdatap;
} HSD_RumbleData;

void HSD_PadRumbleFree(HSD_RumbleData *q, HSD_PadRumbleListData *n);
void HSD_PadRumbleRemove(u8 pad);
void HSD_PadRumbleRemoveAll(void);
s32 HSD_PadRumbleAdd(u8 pad, s32 id, s32 frame, u8 pri, void *list);
void rumbleSetMax(u16 max);
void HSD_PadRumbleInterpret(void);
void HSD_PadRumbleInit(u16 maxList, HSD_PadRumbleListData *list);

#endif
