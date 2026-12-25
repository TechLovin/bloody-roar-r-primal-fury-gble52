#ifndef SYSDOLPHIN_BASELIB_TEXPDAG_H
#define SYSDOLPHIN_BASELIB_TEXPDAG_H

#include "common.h"

void order_dag(s32 n, u32 *a, u32 *b, void *c, s32 depth, s32 idx, s32 d, s32 e, u32 *path, s32 *best, s32 *out);
s32 HSD_TExpMakeDag(void *arg0, void *arg1);
void HSD_TExpSchedule(s32 n, u8 *grps, u8 **out, u8 *outb);
s32 SimplifyThis(s32 arg0);
s32 SimplifyByMerge(s32 param_1);
s32 HSD_TExpSimplify(s32 arg0);
s32 HSD_TExpSimplify2(s32 arg0);

#endif
