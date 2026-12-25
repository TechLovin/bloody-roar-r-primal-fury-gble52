#ifndef SYSDOLPHIN_BASELIB_DISPLAYFUNC_H
#define SYSDOLPHIN_BASELIB_DISPLAYFUNC_H

#include "common.h"

typedef struct Obj58 { void **vt; struct Obj58 *next; u8 pad[0xC]; u32 flags; struct Obj58 *child; } Obj58;
typedef struct N8014EF5C {
    struct N8014EF5C *next;
    u32 w;
} N8014EF5C;
typedef struct O8014EF5C {
    u8 pad[0x14];
    u32 flags;
    N8014EF5C *list;
} O8014EF5C;

void HSD_ZListInitAllocData(void);
void mkVBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void mkHBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void mkBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void HSD_JObjMakePositionMtx(u8 *arg0, f32 *arg1, f32 *arg2);
f32 dispSqrtf(f32 d);
void *_HSD_mkEnvelopeModelNodeMtx(char *a, void *b);
void HSD_JObjDispSub(Obj58 *arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4);
s32 zlist_sort(s32 arg0, s32 arg1, s32 arg2);
void _HSD_ZListSort(void);
void _HSD_ZListDisp(void);
void _HSD_ZListClear(void);
void zlistSetMode(s32 arg0, s32 arg1);
void HSD_JObjDisp(O8014EF5C *o, char *vmtx, int mask, int rendermode);
void HSD_JObjSetSPtclCallback(s32 arg0);

#endif
