#ifndef SYSDOLPHIN_BASELIB_GOBJGXLINK_H
#define SYSDOLPHIN_BASELIB_GOBJGXLINK_H

#include "common.h"

typedef struct N8016 {
    u8 pad0[3];
    u8 gx_link;
    u8 pad4;
    u8 render_priority;
    u8 pad6[0xA];
    struct N8016 *prev;
    struct N8016 *next;
    s32 proc;
    s32 render_cb;
} N8016;
typedef struct N164 { u8 pad0[3]; u8 idx; u8 pad4; u8 prio; u8 pad6[0xE]; struct N164 *link; u32 pad18; s32 val; } N164;

void GObj_GXReorder(void *arg0, s32 arg1);
void GObj_SetupGXLink(N164 *n, s32 val, u8 idx, u8 prio);
void gobjSetupGXLinkFirst(N8016 *arg0, s32 arg1, u8 arg2, u8 arg3);
void gobjSetupGXLinkAfter(N8016 *arg0, s32 arg1, N8016 *arg2);
void gobjSetupGXLinkBefore(N8016 *arg0, s32 arg1, N8016 *arg2);
void GObj_SetupGXLinkMax(N8016 *arg0, s32 arg1, u8 arg2);
void GObj_SetupGXLinkMaxSorted(N8016 *arg0, s32 arg1, u8 arg2);
void gobjSetupGXLinkMaxAfter(N8016 *arg0, s32 arg1, N8016 *arg2);
void gobjSetupGXLinkMaxBefore(N8016 *arg0, s32 arg1, N8016 *arg2);
void gobjRemoveGXLink(N8016 *arg0);
void gobjMoveGXLink(N164 *n, u8 idx, u8 prio);
void gobjMoveGXLinkFirst(N8016 *arg0, u8 arg1, u8 arg2);
void gobjMoveGXLinkAfter(u8 *arg0, u8 *arg1);
void gobjMoveGXLinkBefore(N8016 *arg0, N8016 *arg1);
void gobjMoveGXLinkMax(N8016 *arg0, u8 arg1);
void gobjMoveGXLinkMaxFirst(N8016 *arg0, u8 arg1);
void gobjMoveGXLinkMaxAfter(u8 *arg0, u8 *arg1);
void gobjMoveGXLinkMaxBefore(u8 *arg0, u8 *arg1);

#endif
