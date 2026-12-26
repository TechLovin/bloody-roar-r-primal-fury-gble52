#ifndef SYSDOLPHIN_BASELIB_DISPLAYFUNC_H
#define SYSDOLPHIN_BASELIB_DISPLAYFUNC_H

#include "common.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct HSD_Generator *(*HSD_JObjSPtclCallback)(s32 linkNo, s32 bank, s32 id, HSD_JObj *jobj);

void HSD_ZListInitAllocData(void);
void mkVBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx);
void mkHBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx);
void mkBillBoardMtx(HSD_JObj *jobj, Mtx mtx, Mtx pmtx);
void HSD_JObjMakePositionMtx(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx);
f32 dispSqrtf(f32 d);
MtxPtr _HSD_mkEnvelopeModelNodeMtx(HSD_JObj *jobj, Mtx mtx);
void HSD_JObjDispSub(HSD_JObj *jobj, Mtx vmtx, Mtx pmtx, s32 trsp_mask, u32 rendermode);
void _HSD_ZListSort(void);
void _HSD_ZListDisp(void);
void _HSD_ZListClear(void);
void zlistSetMode(s32 enabled, s32 sorted);
void HSD_JObjDisp(HSD_JObj *jobj, Mtx vmtx, u32 flags, u32 rendermode);
void HSD_JObjSetSPtclCallback(HSD_JObjSPtclCallback cb);

#endif
