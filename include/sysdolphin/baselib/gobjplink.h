#ifndef SYSDOLPHIN_BASELIB_GOBJPLINK_H
#define SYSDOLPHIN_BASELIB_GOBJPLINK_H

#include "common.h"
#include "sysdolphin/baselib/gobjproc.h"

typedef struct Q568 {
    u16 id;
    u8 idx;
    u8 b3;
    u8 pri;
    u8 pad5[3];
    struct Q568 *next;
    struct Q568 *prev;
    u8 pad10[8];
    Nd161 *list;
} Q568;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;

extern char gobjAllocData[44];

s32 GObj_Create(s32 arg0, s32 arg1, s32 arg2);
void gobjCreateFirst(s32 arg0, s32 arg1, s32 arg2);
void gobjCreateAfter(s32 arg0, void *arg1);
void gobjCreateBefore(s32 arg0, void *arg1);
void HSD_GObjFree(N163 *n);
void gobjMovePLink(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref);

#endif
