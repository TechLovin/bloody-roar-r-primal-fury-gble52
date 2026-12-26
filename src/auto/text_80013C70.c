/* 0x80013C70-0x80013F24. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80013C70.h"
#include "sysdolphin/baselib/aobj.h"

typedef struct { u32 pad; u32 *a; u32 *b; u32 *c; } T80013C70;
typedef struct { u8 pad[0x20]; T80013C70 *t; u8 pad2[0xC]; s32 h; } S80013C70;
s32 modelAddAnim(void *a0, s32 arg1) {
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
        HSD_JObjReqAnimAll(arg0->h, 0.0f);
    }
    return ret;
}

void modelReqAnim(Model *model, f32 frame) {
    HSD_JObjReqAnimAll(model->jobj, frame);
}

/* longest[0]: current frame, longest[1]: end frame */
void aobjFindLongest(HSD_AObj *aobj, f32 *longest) {
    if (aobj->end_frame > longest[1]) {
        longest[0] = aobj->curr_frame;
        longest[1] = aobj->end_frame;
    }
}

s32 modelGetAnimFrame(Model *model, f32 *frame, f32 *end) {
    f32 sp[2];
    HSD_JObj *jobj;
    sp[0] = 0.0f;
    sp[1] = -1.0f;
    for (jobj = model->jobj; jobj != NULL; jobj = jobj->next) {
        HSD_ForeachAnim(jobj, 6, 0xFFFF, aobjFindLongest, 2, sp);
    }
    if (sp[1] < 0.0f) {
        *frame = 0.0f;
        *end = -1.0f;
        return -1;
    }
    *frame = sp[0];
    *end = sp[1];
    return 0;
}

s32 modelReqAnimAt(Model *model, f32 frame) {
    HSD_JObjReqAnimAll(model->jobj, frame);
    return 0;
}
