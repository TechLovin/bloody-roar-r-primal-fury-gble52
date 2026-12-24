/* 0x80013C70-0x80013F24. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u32 pad; u32 *a; u32 *b; u32 *c; } T80013C70;
typedef struct { u8 pad[0x20]; T80013C70 *t; u8 pad2[0xC]; s32 h; } S80013C70;
s32 fn_80013C70(void *a0, s32 arg1) {
    extern f32 lbl_80200298;
    s32 HSD_JObjAddAnimAll(s32, s32, s32, s32);
    s32 HSD_JObjReqAnimAll(s32, f32);
    S80013C70 *arg0 = a0;
    s32 ret = 0;
    T80013C70 *d = arg0->t;
    s32 n;
    s32 pad[2];
    if (d->a != NULL) {
        n = 0;
        while (d->a[n] != 0) n++;
        if (n > arg1) {
            ret = 1;
            HSD_JObjAddAnimAll(arg0->h, d->a[arg1],
                        d->b != NULL ? d->b[arg1] : 0,
                        d->c != NULL ? d->c[arg1] : 0);
        }
    } else if (d->b != NULL) {
        n = 0;
        while (d->b[n] != 0) n++;
        if (n > arg1) {
            ret = 1;
            HSD_JObjAddAnimAll(arg0->h, 0, d->b[arg1],
                        d->c != NULL ? d->c[arg1] : 0);
        }
    } else if (d->c != NULL) {
        n = 0;
        while (d->c[n] != 0) n++;
        if (n > arg1) {
            ret = 1;
            HSD_JObjAddAnimAll(arg0->h, 0, 0, d->c[arg1]);
        }
    }
    if (ret != 0) {
        HSD_JObjReqAnimAll(arg0->h, lbl_80200298);
    }
    return ret;
}

void fn_80013E00(void *arg0) {
    M2C_UNK HSD_JObjReqAnimAll(s32);
    HSD_JObjReqAnimAll(M2C_FIELD(arg0, s32 *, 0x30));
}

extern f32 lbl_80200298;
extern f32 lbl_8020029C;
s32 HSD_ForeachAnim(void *, s32, s32, void *, s32, f32 *, ...);
void fn_80013E24(f32 *arg0, f32 *arg1) {
    if (arg0[3] > arg1[1]) {
        arg1[0] = arg0[1];
        arg1[1] = arg0[3];
    }
}

void fn_80013E24(f32 *arg0, f32 *arg1);
s32 fn_80013E48(void *arg0, f32 *arg1, f32 *arg2) {
    f32 sp[2];
    void *p;
    sp[0] = lbl_80200298;
    sp[1] = lbl_8020029C;
    for (p = *(void **)((char *)arg0 + 0x30); p != NULL; p = *(void **)((char *)p + 8)) {
        HSD_ForeachAnim(p, 6, 0xFFFF, fn_80013E24, 2, sp);
    }
    if (sp[1] < lbl_80200298) {
        *arg1 = lbl_80200298;
        *arg2 = lbl_8020029C;
        return -1;
    }
    *arg1 = sp[0];
    *arg2 = sp[1];
    return 0;
}

s32 fn_80013EFC(void *arg0, f32 arg1) {
    HSD_JObjReqAnimAll(M2C_FIELD(arg0, s32 *, 0x30));
    return 0;
}
