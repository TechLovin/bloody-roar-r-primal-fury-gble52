#ifndef SYSDOLPHIN_BASELIB_TEXPDAG_H
#define SYSDOLPHIN_BASELIB_TEXPDAG_H

#include "common.h"
#include "sysdolphin/baselib/texp.h"

/* A stage with the stages it takes its inputs from. */
typedef struct HSD_TExpDag {
    /* 0x00 */ HSD_TETev *tev;
    /* 0x04 */ u8 idx;
    /* 0x05 */ u8 nb_dep;
    /* 0x06 */ u8 nb_ref;
    /* 0x08 */ struct HSD_TExpDag *depend[8];
} HSD_TExpDag;

void order_dag(s32 num, u32 *dep_mtx, u32 *full_dep_mtx, HSD_TExpDag *list, s32 depth, s32 idx, s32 done_set, s32 ready_set, s32 *order, s32 *min, s32 *min_order);
s32 HSD_TExpMakeDag(HSD_TExp *root, HSD_TExpDag *list);
void HSD_TExpSchedule(s32 num, HSD_TExpDag *list, HSD_TExp **result, HSD_TExpRes *resource);
s32 SimplifyThis(HSD_TExp *texp);
s32 SimplifyByMerge(HSD_TExp *texp);
s32 HSD_TExpSimplify(HSD_TExp *texp);
s32 HSD_TExpSimplify2(HSD_TExp *texp);

#endif
