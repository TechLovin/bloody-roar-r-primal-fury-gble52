#ifndef SYSDOLPHIN_BASELIB_DISPLAYFUNC_H
#define SYSDOLPHIN_BASELIB_DISPLAYFUNC_H

#include "common.h"

void HSD_ZListInitAllocData(void);
void mkVBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void mkHBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void mkBillBoardMtx(void *arg0, f32 *arg1, f32 *arg2);
void HSD_JObjMakePositionMtx(u8 *arg0, f32 *arg1, f32 *arg2);
f32 dispSqrtf(f32 d);
void *_HSD_mkEnvelopeModelNodeMtx(char *a, void *b);
s32 zlist_sort(s32 arg0, s32 arg1, s32 arg2);
void _HSD_ZListSort(void);
void _HSD_ZListDisp(void);
void _HSD_ZListClear(void);
void zlistSetMode(s32 arg0, s32 arg1);
void HSD_JObjSetSPtclCallback(s32 arg0);

#endif
