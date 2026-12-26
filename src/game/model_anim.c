/* 0x80013C70-0x80013F24. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/asset.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/model_anim.h"
#include "sysdolphin/baselib/aobj.h"

s32 modelAddAnim(Model *model, s32 index, s32 unused2) {
    s32 ret = 0;
    ModelDesc *d = model->desc;
    s32 n;
    if (d->anims != NULL) {
        n = 0;
        while (d->anims[n] != NULL) n++;
        if (n > index) {
            ret = 1;
            HSD_JObjAddAnimAll(model->jobj, d->anims[index],
                        d->matAnims != NULL ? d->matAnims[index] : NULL,
                        d->shapeAnims != NULL ? d->shapeAnims[index] : NULL);
        }
    } else if (d->matAnims != NULL) {
        n = 0;
        while (d->matAnims[n] != NULL) n++;
        if (n > index) {
            ret = 1;
            HSD_JObjAddAnimAll(model->jobj, NULL, d->matAnims[index],
                        d->shapeAnims != NULL ? d->shapeAnims[index] : NULL);
        }
    } else if (d->shapeAnims != NULL) {
        n = 0;
        while (d->shapeAnims[n] != NULL) n++;
        if (n > index) {
            ret = 1;
            HSD_JObjAddAnimAll(model->jobj, NULL, NULL, d->shapeAnims[index]);
        }
    }
    if (ret != 0) {
        HSD_JObjReqAnimAll(model->jobj, 0.0f);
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
    f32 longest[2];
    HSD_JObj *jobj;
    longest[0] = 0.0f;
    longest[1] = -1.0f;
    for (jobj = model->jobj; jobj != NULL; jobj = jobj->next) {
        HSD_ForeachAnim(jobj, 6, 0xFFFF, aobjFindLongest, 2, longest);
    }
    if (longest[1] < 0.0f) {
        *frame = 0.0f;
        *end = -1.0f;
        return -1;
    }
    *frame = longest[0];
    *end = longest[1];
    return 0;
}

s32 modelReqAnimAt(Model *model, f32 frame) {
    HSD_JObjReqAnimAll(model->jobj, frame);
    return 0;
}
