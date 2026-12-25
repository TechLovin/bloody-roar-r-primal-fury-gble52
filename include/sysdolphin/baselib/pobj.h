#ifndef SYSDOLPHIN_BASELIB_POBJ_H
#define SYSDOLPHIN_BASELIB_POBJ_H

#include "common.h"

typedef struct N8014683C {
    s32 unk0;
    struct N8014683C *next;
    s32 pad[4];
    void *aobj;
} N8014683C;
typedef struct M8014683C {
    struct M8014683C *next;
    s32 aobjdesc;
} M8014683C;
typedef struct S146 {
    u8 pad0[4];
    struct S146 *next;
    u8 pad8[4];
    u16 flags;
    u8 padE[6];
    u32 res;
} S146;

void HSD_PObjAddAnimAll(N8014683C *a, M8014683C *b);
void HSD_PObjReqAnimAllByFlags(N8014683C *arg0, u32 arg1, f32 farg0);
void PObjUpdateFunc(void *arg0, s32 arg1, f32 *arg2);
void HSD_PObjAnimAll(void *arg0);
void *loadEnvelopeDesc(void **arg0);
void *loadShapeSetDesc(u16 *arg0);
s32 PObjLoad(u8 *arg0, u8 *arg1);
void **HSD_PObjLoadDesc(void **arg0);
void HSD_PObjRemoveAll(void *arg0);
void *HSD_PObjAlloc(void);
void HSD_PObjResolveRefsAll(S146 *arg0, S146 *arg1);
void pobjCountPolygons(s32 arg, s32* out0, s32* out1);
void HSD_ClearVtxDesc(void);
void HSD_PObjClearMtxMark(void *obj, u32 mark);
void PObjSetupMtx(void *arg0);

#endif
