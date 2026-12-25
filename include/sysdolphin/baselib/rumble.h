#ifndef SYSDOLPHIN_BASELIB_RUMBLE_H
#define SYSDOLPHIN_BASELIB_RUMBLE_H

#include "common.h"

typedef struct QNode {
    struct QNode *next;
    s32 id;
    u8 pause;
    u8 priority;
    u8 status;
    u16 loop_count;
    u16 wait;
    s32 frame;
    s32 stack;
    s32 listp;
    s32 headp;
} QNode;
typedef struct QList {
    u32 pad0;
    u16 count;
    u16 pad6;
    QNode *head;
} QList;

void HSD_PadRumbleFree(QList *q, QNode *n);
void HSD_PadRumbleRemove(u8 arg0);
void HSD_PadRumbleRemoveAll(void);
s32 HSD_PadRumbleAdd(u8 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
void rumbleSetMax(s16 arg0);
void HSD_PadRumbleInterpret(void);
void HSD_PadRumbleInit(u16 arg0, s32 arg1);

#endif
