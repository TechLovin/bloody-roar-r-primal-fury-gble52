#ifndef SYSDOLPHIN_BASELIB_ROBJ_H
#define SYSDOLPHIN_BASELIB_ROBJ_H

#include "common.h"

typedef struct N801546C0 {
    struct N801546C0 *next;
    int flags;
    void *u;
    void *unkC;
    int unk10;
    int unk14;
    void *aobj;
} N801546C0;

void HSD_RObjInitAllocData(void);
void *HSD_RObjGetAllocData(void);
void *HSD_RvalueObjGetAllocData(void);
s32 fn_801544DC(void *arg0);
void HSD_RObjSetFlags(void *arg0, s32 arg1);
void fn_8015450C(void *arg0, s32 arg1);
void *HSD_RObjGetByType(void *arg0, u32 arg1, u32 arg2);
void RObjUpdateFunc(void *arg0, s32 arg1, f32 *arg2);
void HSD_RObjAnimAll(void *arg0);
void HSD_RObjReqAnimAllByFlags(N801546C0 *p, u32 arg1, f32 farg0);
void HSD_RObjReqAnimAll(void *arg0, f32 farg0);
void HSD_RObjAddAnimAll(N801546C0 *a, N801546C0 *b);
s32 HSD_RObjGetGlobalPosition(void *arg0, s32 id, void *arg2);
void HSD_RObjUpdateAll(); /* no parameter list: callers pass different arguments */
void HSD_RObjResolveRefsAll(u32 arg0, s32 arg1);
u32 HSD_RObjLoadDesc(s32 a0);
void HSD_RObjRemoveAll(u32 arg0);
void *HSD_RObjAlloc(void);
void HSD_RObjFree(s32 arg0);
void HSD_RvalueRemoveAll(void **arg0);
void expLoadDesc(void **arg0, void **arg1);
void bcexpLoadDesc(void *arg0, void *arg1);

#endif
