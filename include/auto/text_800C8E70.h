#ifndef AUTO_TEXT_800C8E70_H
#define AUTO_TEXT_800C8E70_H

#include "common.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "auto/text_80007778.h"
#include "auto/text_80010120.h"
#include "auto/text_80016DE4.h"

typedef void (*FxControlFunc)(void *arg);

/* One control of the effect viewer: what the controller works on while it is chosen. */
typedef struct FxControl {
    /* 0x00 */ u32 flags; /* 1: chosen by X + up, 2: choose it at the next frame */
    /* 0x04 */ ListNode link;
    /* 0x10 */ char name[32];
    /* 0x30 */ char suffix[8]; /* number behind a name used more than once */
    /* 0x38 */ void *arg;
    /* 0x3C */ FxControlFunc update;
    /* 0x40 */ FxControlFunc free;
} FxControl; /* size: 0x44 */

typedef struct FxControlList {
    /* 0x00 */ u32 flags;
    /* 0x04 */ ListNode head;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 cur; /* place of the chosen one */
} FxControlList;

void fxViewControlUpdate(HSD_GObj *gobj);
void fxViewControlInit(void);
void fxViewControlFree(void *data);
FxControl *fxViewAddControl(s32 flags, char *title, void *arg, FxControlFunc update, FxControlFunc free);
void fxViewRemoveControl(FxControl *item);

#endif
