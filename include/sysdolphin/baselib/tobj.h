#ifndef SYSDOLPHIN_BASELIB_TOBJ_H
#define SYSDOLPHIN_BASELIB_TOBJ_H

#include "common.h"

void HSD_TObjAddAnimAll(s32 arg0, s32 arg1);
void HSD_TObjReqAnimAllByFlags(s32 a, s32 b, f32 farg0);
void HSD_TObjAnimAll(void *arg0);
void **HSD_TObjLoadDesc(void **arg0);
s32 HSD_TlutLoadDesc(void *arg0);
s32 HSD_TObjTevLoadDesc(void *arg0);
u32 *_HSD_TObjGetCurrentByType(u32 *arg0, u32 arg1);
void MakeColorGenTExp(int a1, char *obj, int *out1, int *out2, int a5, int flag);
void TObjMakeTExp(char *obj, int a1, int mask, int *out1, int *out2, int a5);
s32 HSD_TexCoordID2TexGenSrc(u32 arg0);
s32 HSD_Index2TexCoord(u32 arg0);
s32 HSD_Index2TexMtx(u32 arg0);
s32 HSD_Index2TexMap(u32 arg0);
void HSD_TObjRemoveAll(void *arg0);
void *HSD_TObjAlloc(void);
void HSD_TObjFree(void **arg0);
s32 HSD_TlutAlloc(void);
void HSD_TlutRemove(u32 arg0);
s32 HSD_TObjTevAlloc(void);
s32 HSD_ImageDescAlloc(void);
void HSD_ImageDescFree(void *a);
void TObjRelease(void *self);
void TObjAmnesia(void *self);
void TObjInfoInit(void);

#endif
