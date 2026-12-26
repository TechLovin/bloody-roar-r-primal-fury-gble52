/* 0x80010120-0x80013358. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "game/d_put.h"
#include "game/eft_main.h"
#include "game/gl_tex.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/fog.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "dolphin/mtx.h"
#include <math.h>

typedef struct ModelList {
    /* 0x00 */ s16 count;
    /* 0x04 */ ModelLink head;
} ModelList;

static ModelList modelList;
static Mtx jobjShiftMtx;
ColList btlHitWork[8];
static s32 jobjFindIndex;
static s32 jobjFindWanted;
static HSD_JObj *jobjFindResult;
static s32 jobjFindDObjIndex;
static s32 jobjFindDObjWanted;
static HSD_DObj *jobjFindDObjResult;
static HSD_DObj *modelShowExceptObj;
static s32 modelShowMode;

/* jobj.h inlines */
static inline int jobjHasScale(HSD_JObj *jobj) {
    int has = 0;
    if (jobj != NULL && jobj->scl != NULL) {
        has = 1;
    }
    return has;
}

/* Links are { data, prev, next }; a list head holds 1 as its data. */
static inline void init_list(ModelLink *head) {
    head->data = (void *) 1;
    head->prev = head;
    head->next = head;
}

/* GUESS: the original starts this function, modelGetNth and modelGetChild at multiples of 32 */
#pragma function_align 32
void modelListInit(void) {
    modelList.count = 0;
    init_list(&modelList.head);
}
#pragma function_align 4

s32 modelGetCount(void) {
    return modelList.count;
}

#pragma function_align 32
Model *modelGetNth(s32 index) {
    Model *model;
    s32 i;
    ModelLink *link;
    if (index < 0) {
        return NULL;
    }
    if (index >= modelList.count) {
        return NULL;
    }
    link = modelList.head.next;
    i = 0;
    while ((u32) (model = link->data) != 1) {
        if (i == index) {
            return model;
        }
        link = link->next;
        i++;
    }
    return NULL;
}
#pragma function_align 4

void modelReport(s32 quiet) {
    ModelList *list = &modelList;
    ModelLink *link;
    if (quiet == 0) {
        link = list->head.next;
        while ((u32) link->data != 1) {
            link = link->next;
        }
    }
}

s32 ptrListCount(u32 **list) {
    u32 *p = *list;
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

static inline void raise_max(s32 *max, s32 value) {
    if (value > *max) {
        *max = value;
    }
}

/* Reads a slot table's count, if there is a table, and raises *max to it. */
static inline void read_slot_count(s16 *table, s32 *count, s32 *max) {
    if (table != NULL) {
        *count = *table;
    }
    raise_max(max, *count);
}

/* Entry idx's two slot tables, if the owner has any. */
static inline void get_slot_tables(ModelTables **tables, s32 idx, s16 **a, s16 **b) {
    if (tables != NULL) {
        ModelTables *e = tables[idx];
        *a = e->joints;
        *b = e->dobjs;
    }
}

/* Entry idx of a zero-terminated list (see ptrListCount for its length). */
static inline u32 *get_list_entry(u32 **list, s32 idx) {
    u32 *entries = *list;
    return &entries[idx];
}

static inline void insert_node(ModelLink *p, ModelLink *x, void *data) {
    p->next->prev = x;
    x->data = data;
    x->prev = p;
    x->next = p->next;
    p->next = x;
}

static inline void append_node(ModelLink *head, ModelLink *x, void *data) {
    insert_node(head->prev, x, data);
}

static inline void unlink_node(ModelLink *x) {
    ModelLink *p = x->prev;
    ModelLink *n = x->next;
    p->next = n;
    n->prev = p;
}

Model *modelCreate(void *name, s32 index, s32 flags) {
    ModelList *list = &modelList;
    Asset *asset;
    Model *model;
    HSD_JObj *jobj;
    s32 joints;
    s32 dobjs;
    ModelTables **tables;
    u32 *entry;
    s16 *jointTable;
    s16 *dobjTable;
    s32 count;

    asset = assetLoad(name, flags | 1);
    if (asset == NULL) {
        return NULL;
    }
    if (index >= ptrListCount((u32 **) asset->sceneData)) {
        return NULL;
    }
    entry = get_list_entry((u32 **) asset->sceneData, index);
    jobj = HSD_JObjLoadJoint(((ModelDesc *) *entry)->joint);
    tables = asset->jcv;
    jointTable = NULL;
    dobjTable = NULL;
    joints = -1;
    dobjs = -1;
    count = 0;
    get_slot_tables(tables, index, &jointTable, &dobjTable);
    read_slot_count(jointTable, &joints, &count);
    read_slot_count(dobjTable, &dobjs, &count);
    model = heapAlloc(&mainHeap, count * sizeof(ModelJoint) + sizeof(Model));
    if (model == NULL) {
        return NULL;
    }
    list->count += 1;
    append_node(&list->head, &model->link, model);
    init_list(&model->children);
    model->jointTable = jointTable;
    model->dobjTable = dobjTable;
    model->flags = 0;
    model->asset = asset;
    model->desc = (ModelDesc *) *entry;
    model->gobj = NULL;
    model->jobj = jobj;
    model->count = count;
    model->bones = NULL;
    model->boneHits[0] = NULL;
    model->boneHits[1] = NULL;
    model->shadows[0] = NULL;
    model->shadowIntensities[0] = -1;
    model->shadows[1] = NULL;
    model->shadowIntensities[1] = -1;
    PSMTXIdentity(model->unk3C);
    PSMTXIdentity(model->rootMtx);
    PSMTXIdentity(model->mtx);
    PSMTXIdentity(model->poseMtx);
    model->parentMtx = NULL;
    if (count != 0) {
        model->joints = (ModelJoint *) (model + 1);
        modelInitJoints(model, 0);
        modelHookJoints(model, 0);
    } else {
        model->joints = NULL;
    }
    return model;
}

void modelFree(Model *model) {
    modelHookJoints(model, 1);
    modelRemoveShadows(model);
    if (model->gobj != NULL) {
        HSD_GObjFree(model->gobj);
    } else {
        HSD_JObjRemoveAll(model->jobj);
    }
    modelList.count -= 1;
    unlink_node(&model->link);
    heapFree(&mainHeap, model);
}

void modelFreeTree(Model *model) {
    Model *child;
    ModelLink *link;
    s16 *cnt = &modelList.count;
    if (model != NULL) {
        if (model->flags & 0x10000) {
            link = model->children.next;
            while ((u32) (child = link->data) != 1) {
                modelHookJoints(child, 1);
                modelRemoveShadows(child);
                if (child->gobj != NULL) {
                    HSD_GObjFree(child->gobj);
                } else {
                    HSD_JObjRemoveAll(child->jobj);
                }
                (*cnt)--;
                unlink_node(&child->link);
                heapFree(&mainHeap, child);
                link = link->next;
            }
        }
        modelHookJoints(model, 1);
        modelRemoveShadows(model);
        if (model->gobj != NULL) {
            HSD_GObjFree(model->gobj);
        } else {
            HSD_JObjRemoveAll(model->jobj);
        }
        (*cnt)--;
        unlink_node(&model->link);
        heapFree(&mainHeap, model);
    }
}

/* Frees an object and, if it owns any, its children. */
static inline void free_with_children(Model *model) {
    ModelLink *link;
    Model *child;
    if (model != NULL) {
        if (model->flags & 0x10000) {
            link = model->children.next;
            while ((u32) (child = link->data) != 1) {
                modelFree(child);
                link = link->next;
            }
        }
        modelFree(model);
    }
}

void modelFreeAll(void) {
    Model *model;
    for (;;) {
        model = modelGetNth(0);
        if (model == NULL) {
            break;
        }
        free_with_children(model);
    }
}

s32 modelAddChildren(Model *model, s32 childCount, s32 unused2) {
    s32 count = 0;
    s32 i = 0;
    Asset *asset = model->asset;
    model->flags |= 0x10000;
    while (i < childCount) {
        Model *child = modelCreate(asset->name, 0, asset->flags);
        count++;
        i++;
        append_node(&model->children, &child->children, child);
    }
    return count;
}

#pragma function_align 32
Model *modelGetChild(Model *model, s32 index) {
    ModelLink *link;
    s32 i = 1;
    if (index == 0 && !(model->flags & 0x20000)) {
        return model;
    }
    link = model->children.next;
    while ((u32) link->data != 1) {
        Model *child = (Model *) (u32) link->data; /* needs the cast: without it the loop keeps data in r3 */
        if (index < 0) {
            if (!(child->flags & 0x20000)) {
                return child;
            }
        } else if (i == index) {
            if (child->flags & 0x20000) {
                return NULL;
            }
            return child;
        }
        link = link->next;
        i++;
    }
    return NULL;
}
#pragma function_align 4

void axisToMtxSRT(MtxPtr m, f32 *v, Vec *scale, Vec *pos, u32 unused) {
    f32 rot[3][4];
    f32 inv, a, b, e, t, s, c;
    s32 i;

    inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    m[0][0] = v[0] * inv;
    m[1][0] = v[1] * inv;
    m[2][0] = v[2] * inv;
    a = m[1][0] * m[1][0];
    b = m[2][0] * m[2][0];
    e = a + b;
    if (0.0f != e) {
        t = (1.0f - m[0][0]) / e;
        m[0][1] = -m[1][0];
        m[1][1] = b * t + m[0][0];
        m[2][1] = t * (-m[2][0] * m[1][0]);
        m[0][2] = -m[2][0];
        m[1][2] = t * (-m[2][0] * m[1][0]);
        m[2][2] = a * t + m[0][0];
        if (0.0f != v[3]) {
            i = ((s32)(182.04444885253906f * v[3]) + 2) >> 2;
            s = sinTable[i & 0x3FFF];
            c = sinTable[(i + 0x1000) & 0x3FFF];
            rot[0][0] = 1.0f;
            rot[0][1] = 0.0f;
            rot[0][2] = 0.0f;
            rot[1][0] = 0.0f;
            rot[1][1] = c;
            rot[1][2] = -s;
            rot[2][0] = 0.0f;
            rot[2][1] = s;
            rot[2][2] = c;
            PSMTXConcat(m, rot, m);
        }
    } else {
        i = ((s32)(182.04444885253906f * v[3]) + 2) >> 2;
        s = sinTable[i & 0x3FFF];
        c = sinTable[(i + 0x1000) & 0x3FFF];
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[1][1] = c;
        m[1][2] = -s;
        m[2][1] = s;
        m[2][2] = c;
    }
    if (scale != NULL) {
        m[0][0] *= scale->x;
        m[1][0] *= scale->x;
        m[2][0] *= scale->x;
        m[0][1] *= scale->y;
        m[1][1] *= scale->y;
        m[2][1] *= scale->y;
        m[0][2] *= scale->z;
        m[1][2] *= scale->z;
        m[2][2] *= scale->z;
    }
    m[0][3] = pos->x;
    m[1][3] = pos->y;
    m[2][3] = pos->z;
}

/* Copies a joint's pose to its JObj, unless the JObj keeps its own, and makes the matrix. */
void jointMakeMtx(HSD_JObj *jobj, ModelJoint *joint, MtxPtr mtx) {
    HSD_JObj *parent;
    if (!(joint->flags & 2)) {
        if (!(joint->flags & 4)) {
            axisToEuler(&joint->rotate, &joint->quat.x);
        }
        jobj->rotate.x = joint->rotate.x;
        jobj->rotate.y = joint->rotate.y;
        jobj->rotate.z = joint->rotate.z;
        jobj->scale.x = joint->scale.x;
        jobj->scale.y = joint->scale.y;
        jobj->scale.z = joint->scale.z;
        jobj->translate.x = joint->translate.x;
        jobj->translate.y = joint->translate.y;
        jobj->translate.z = joint->translate.z;
    }
    if (!(joint->flags & 6)) {
        parent = jobj->parent;
        axisToMtxSRT(mtx, &joint->quat.x, &jobj->scale, &jobj->translate, (u32) ((parent != NULL && parent->scl != NULL) ? parent->scl : NULL));
        return;
    }
    parent = jobj->parent;
    HSD_MtxSRT(mtx, &jobj->scale, (Vec *) &jobj->rotate, &jobj->translate, (parent != NULL && parent->scl != NULL) ? parent->scl : NULL);
}

/* The same as an inline. */
static inline void makeJointMtx(HSD_JObj *jobj, ModelJoint *joint, MtxPtr mtx) {
    Vec *scale;
    if (!(joint->flags & 2)) {
        if (!(joint->flags & 4)) {
            axisToEuler(&joint->rotate, &joint->quat.x);
        }
        jobj->rotate.x = joint->rotate.x;
        jobj->rotate.y = joint->rotate.y;
        jobj->rotate.z = joint->rotate.z;
        jobj->scale.x = joint->scale.x;
        jobj->scale.y = joint->scale.y;
        jobj->scale.z = joint->scale.z;
        jobj->translate.x = joint->translate.x;
        jobj->translate.y = joint->translate.y;
        jobj->translate.z = joint->translate.z;
    }
    if (!(joint->flags & 6)) {
        if (jobjHasScale(jobj->parent)) {
            scale = jobj->parent->scl;
        } else {
            scale = NULL;
        }
        axisToMtxSRT(mtx, &joint->quat.x, &jobj->scale, &jobj->translate, (u32) scale);
    } else {
        if (jobjHasScale(jobj->parent)) {
            scale = jobj->parent->scl;
        } else {
            scale = NULL;
        }
        HSD_MtxSRT(mtx, &jobj->scale, (Vec *) &jobj->rotate, &jobj->translate, scale);
    }
}

void jobjMakeMtx(HSD_JObj *self) {
    ModelJoint *joint;
    HSD_JObj *parent;
    if ((parent = self->parent) != NULL && HSD_JObjMtxIsDirty(parent)) {
        HSD_JObjSetupMatrixSub(parent);
    }
    if (self->flags & 0x8000) {
        joint = self->id;
        if (!(self->flags & 0x1000000) && self->parent != NULL && self->parent->scl != NULL) {
            if (self->scl == NULL) self->scl = HSD_VecAlloc();
            *self->scl = *self->parent->scl;
        } else if (self->scl != NULL) {
            HSD_VecFree(self->scl);
            self->scl = NULL;
        }
        joint->flags &= ~0x10;
        if (joint->flags & 8) {
            makeJointMtx(self, joint, joint->model->poseMtx);
            PSMTXConcat(joint->model->mtx, joint->model->poseMtx, self->mtx);
        } else {
            makeJointMtx(self, joint, self->mtx);
        }
        if (!(joint->flags & 2) && (joint->flags & 0x20)) {
            PSMTXConcat(joint->mtx, self->mtx, self->mtx);
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->mtx, self->mtx, self->mtx);
        } else if (joint->model->parentMtx != NULL) {
            PSMTXConcat(joint->model->parentMtx, self->mtx, self->mtx);
        }
        if (joint->flags & 2) {
            HSD_JObj *target;
            if (self->aobj != NULL && (target = self->aobj->hsd_obj) != NULL) {
                Vec pos;
                HSD_JObjSetupMatrix(target);
                PSMTXMultVec(target->mtx, &self->translate, &pos);
                self->mtx[0][3] = pos.x;
                self->mtx[1][3] = pos.y;
                self->mtx[2][3] = pos.z;
            }
        }
    } else {
        HSD_JObj *target;
        if (self->flags & 8) {
            if (self->parent != NULL && self->parent->scl != NULL) {
                if (self->scl == NULL) self->scl = HSD_VecAlloc();
                *self->scl = *self->parent->scl;
            } else if (self->scl != NULL) {
                HSD_VecFree(self->scl);
                self->scl = NULL;
            }
        } else {
            if (self->scl == NULL) self->scl = HSD_VecAlloc();
            if (self->parent != NULL && self->parent->scl != NULL) {
                self->scl->x = self->scale.x * self->parent->scl->x;
                self->scl->y = self->scale.y * self->parent->scl->y;
                self->scl->z = self->scale.z * self->parent->scl->z;
            } else {
                *self->scl = self->scale;
            }
        }
        if (self->flags & 0x20000) {
            HSD_MtxSRTQuat(self->mtx, &self->scale, &self->rotate, &self->translate, jobjHasScale(self->parent) ? self->parent->scl : NULL);
        } else {
            HSD_MtxSRT(self->mtx, &self->scale, (Vec *) &self->rotate, &self->translate, jobjHasScale(self->parent) ? self->parent->scl : NULL);
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->mtx, self->mtx, self->mtx);
        }
        if (self->aobj != NULL && (target = self->aobj->hsd_obj) != NULL) {
            Vec pos;
            HSD_JObjSetupMatrix(target);
            PSMTXMultVec(target->mtx, &self->translate, &pos);
            self->mtx[0][3] = pos.x;
            self->mtx[1][3] = pos.y;
            self->mtx[2][3] = pos.z;
        }
    }
}

void jobjFindJoint(HSD_JObj *o, void *unused1, s32 unused2) {
    HSD_DObj *n;
    HSD_DObj *first;
    s32 ok;
    HSD_JObjClearFlags(o, 0x600000);
    if (jobjFindWanted == jobjFindIndex) {
        jobjFindResult = o;
    }
    jobjFindIndex++;
    if (o->flags & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        first = o->u.dobj;
        if (first != NULL) {
            n = first;
            while (n != NULL) {
                if (jobjFindDObjWanted == jobjFindDObjIndex) {
                    jobjFindDObjResult = n;
                }
                jobjFindDObjIndex++;
                n = n->next;
            }
        }
    }
}

void modelInitJoints(Model *model, s32 unused) {
    s32 i;
    for (i = 0; i < model->count; i++) {
        HSD_Joint *desc;
        jointInit(&model->joints[i], 0);
        jobjFindWanted = model->jointTable[i + 1];
        jobjFindDObjWanted = model->dobjTable[i + 1];
        if (i >= *model->jointTable) jobjFindWanted = -1;
        if (i >= *model->dobjTable) jobjFindDObjWanted = -1;
        model->joints[i].model = model;
        if (jobjFindWanted >= 0 || jobjFindDObjWanted >= 0) {
            jobjFindIndex = 0;
            jobjFindDObjIndex = 0;
            jobjFindResult = NULL;
            jobjFindDObjResult = NULL;
            HSD_JObjWalkTree(model->jobj, jobjFindJoint, NULL);
            model->joints[i].jobj = jobjFindResult;
            model->joints[i].dobj = jobjFindDObjResult;
            if (jobjFindWanted >= 0) {
                desc = jobjFindResult->id;
                if (1.0f == desc->scale.x && 1.0f == desc->scale.y && 1.0f == desc->scale.z
                    && 0.0f == desc->position.x && 0.0f == desc->position.y && 0.0f == desc->position.z
                    && 0.0f == desc->rotation.x && 0.0f == desc->rotation.y && 0.0f == desc->rotation.z) {
                    PSMTXIdentity(model->joints[i].mtx);
                } else {
                    model->joints[i].flags |= 0x20;
                    HSD_MtxSRT(model->joints[i].mtx, &desc->scale, &desc->rotation, &desc->position, NULL);
                }
            }
        }
    }
    model->joints->flags |= 8;
}

void modelHookJoints(Model *model, s32 mode) {
    Mtx mtx;
    s32 i;
    PSMTXIdentity(mtx);
    for (i = 0; i < model->count; i++) {
        ModelJoint *joint = &model->joints[i];
        HSD_JObj *jobj = joint->jobj;
        if (jobj != NULL) {
            switch (mode) {
            case 0:
                HSD_JObjSetFlags(jobj, 0x10000 - 0x8000);
                joint->joint = jobj->id;
                jobj->id = joint;
                HSD_JOBJ_METHOD(jobj)->make_mtx = jobjMakeMtx;
                break;
            case 1:
                HSD_JObjClearFlags(jobj, 0x10000 - 0x8000);
                jobj->id = joint->joint;
                break;
            case 2:
                joint->flags |= 6;
                break;
            case 3:
                joint->flags &= ~6;
                break;
            }
        }
    }
}

/* jobj.h inline */
void modelAnimate(Model *model, s32 unused1) {
    s32 i;
    for (i = 0; i < model->count; i++) {
        ModelJoint *joint = &model->joints[i];
        HSD_JObj *jobj = joint->jobj;
        if (jobj != NULL) {
            if (!(joint->flags & 2) && (joint->flags & 0x1C0)) {
                joint->flags &= ~0x1C0;
                HSD_JObjSetMtxDirty(jobj);
            }
        }
    }
    if (model->flags & 0x40) {
        HSD_JObjAnimAll(model->jobj);
    } else {
        jobjCheckDependAll(model->jobj);
    }
}

void jobjUpdateMtx(HSD_JObj *o, void *unused1, s32 unused2) {
    HSD_JObjSetupMatrix(o);
}

void modelUpdate(Model *model) {
    s32 i;
    modelAnimate(model, 0);
    if (model->flags & 0x20) {
        HSD_JObjWalkTree(model->jobj, jobjUpdateMtx, NULL);
    } else if (model->flags & 0x10) {
        for (i = 0; i < model->count; i++) {
            HSD_JObj *jobj = model->joints[i].jobj;
            if (jobj != NULL) {
                HSD_JObjSetupMatrix(jobj);
            }
        }
    }
    if (model->joints != NULL && model->joints->jobj != NULL) {
        PSMTXCopy(model->joints->jobj->mtx, model->rootMtx);
    }
}

static inline void eowner_anim(Model *model) {
    if (model->flags & 0x40) {
        HSD_JObjAnimAll(model->jobj);
    } else {
        jobjCheckDependAll(model->jobj);
    }
}

static inline void eowner_set_mtx_dirty(Model *model) {
    s32 i;
    for (i = 0; i < model->count; i++) {
        HSD_JObj *o = model->joints[i].jobj;
        if (o != NULL) {
            HSD_JObj *jobj = o;
            HSD_JObjSetMtxDirty(jobj);
        }
    }
}

static inline void eowner_copy_mtx(Model *model) {
    if (model->joints != NULL && model->joints->jobj != NULL) {
        PSMTXCopy(model->joints->jobj->mtx, model->rootMtx);
    }
}

void modelUpdateAll(Model *model) {
    eowner_anim(model);
    eowner_set_mtx_dirty(model);
    HSD_JObjWalkTree(model->jobj, jobjUpdateMtx, NULL);
    eowner_copy_mtx(model);
}

/* The root's matrix from its pose, the model's place and the parent.
   A macro: as an inline it stays a call inside the inlines below. */
#define CONCAT_ROOT_MTX(owner, joint, jobj) \
    if ((joint)->flags & 8) { \
        PSMTXConcat((joint)->model->mtx, (joint)->model->poseMtx, (jobj)->mtx); \
    } \
    if ((jobj)->parent != NULL) { \
        PSMTXConcat((jobj)->parent->mtx, (jobj)->mtx, (jobj)->mtx); \
    } else if ((owner)->parentMtx != NULL) { \
        PSMTXConcat((owner)->parentMtx, (jobj)->mtx, (jobj)->mtx); \
    } \
    (joint)->flags |= 0x1D0

/* GUESS: an inline of its own, for the frame its result takes. */
static inline Model *jointGetModel(ModelJoint *joint) {
    return joint->model;
}

void modelUpdateRootMtx(Model *model, s32 keepPose) {
    ModelJoint *joint = model->joints;
    HSD_JObj *jobj = joint->jobj;

    if (keepPose == 0) {
        makeJointMtx(jobj, joint, jointGetModel(joint)->poseMtx);
    }
    CONCAT_ROOT_MTX(model, joint, jobj);
}

static inline void updateRootMtx(Model *model) {
    ModelJoint *joint = model->joints;
    HSD_JObj *jobj = joint->jobj;
    CONCAT_ROOT_MTX(model, joint, jobj);
}

static inline void setupJointMtx(Model *model, ModelJoint *joint, HSD_JObj *jobj) {
    if (!(joint->flags & 0x10)) {
        jointMakeMtx(jobj, joint, joint->model->poseMtx);
        CONCAT_ROOT_MTX(model, joint, jobj);
    }
}

static inline void setupRootMtx(Model *model) {
    ModelJoint *joint = model->joints;
    HSD_JObj *jobj = joint->jobj;
    if (!(joint->flags & 0x10)) {
        jointMakeMtx(jobj, joint, joint->model->poseMtx);
        CONCAT_ROOT_MTX(model, joint, jobj);
    }
}

/* A macro too: the functions below match only with some copies expanded in
   place, which take their registers in another order than an inline's. */
#define REMAKE_ROOT_MTX(model_) do { \
    ModelJoint *joint; \
    Model **owner; \
    HSD_JObj *jobj; \
    (model_)->joints->flags &= ~0x1D0; \
    joint = (model_)->joints; \
    owner = &joint->model; \
    jobj = joint->jobj; \
    jointMakeMtx(jobj, joint, (*owner)->poseMtx); \
    CONCAT_ROOT_MTX(model_, joint, jobj); \
} while (0)

static inline void remakeRootMtx(Model *model) {
    REMAKE_ROOT_MTX(model);
}

static inline f32 tbl_sin(s32 angle) {
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

void modelSetAngle(Model *model, int angle) {
    f32 x, y, z;
    HSD_JObj *root = model->joints->jobj;

    setupRootMtx(model);
    x = root->mtx[0][3];
    y = root->mtx[1][3];
    z = root->mtx[2][3];
    if (model->flags & 0x400) {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        model->mtx[0][0] = cs;
        model->mtx[0][1] = 0.0f;
        model->mtx[0][2] = sn;
        model->mtx[1][0] = 0.0f;
        model->mtx[1][1] = 1.0f;
        model->mtx[1][2] = 0.0f;
        model->mtx[2][0] = -sn;
        model->mtx[2][1] = 0.0f;
        model->mtx[2][2] = cs;
        { /* in place, not updateRootMtx: other registers */
            HSD_JObj *jobj;
            ModelJoint *joint = model->joints;
            jobj = joint->jobj;
            CONCAT_ROOT_MTX(model, joint, jobj);
        }
        model->mtx[0][3] += x - root->mtx[0][3];
        model->mtx[1][3] += y - root->mtx[1][3];
        model->mtx[2][3] += z - root->mtx[2][3];
        REMAKE_ROOT_MTX(model);
    } else {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        model->mtx[0][0] = 1.0f;
        model->mtx[0][1] = 0.0f;
        model->mtx[0][2] = 0.0f;
        model->mtx[1][0] = 0.0f;
        model->mtx[1][1] = cs;
        model->mtx[1][2] = -sn;
        model->mtx[2][0] = 0.0f;
        model->mtx[2][1] = sn;
        model->mtx[2][2] = cs;
        { /* in place, not updateRootMtx: other registers */
            ModelJoint *joint = model->joints;
            HSD_JObj *jobj = joint->jobj;
            CONCAT_ROOT_MTX(model, joint, jobj);
        }
        model->mtx[2][3] += x - root->mtx[0][3];
        model->mtx[0][3] += y - root->mtx[1][3];
        model->mtx[1][3] += z - root->mtx[2][3];
        REMAKE_ROOT_MTX(model);
    }
}

static inline void mtx_concat_rot_y(MtxPtr mtx, f32 sn, f32 cs) {
    Mtx rot;
    rot[0][0] = cs;
    rot[0][1] = 0.0f;
    rot[0][2] = sn;
    rot[0][3] = 0.0f;
    rot[1][0] = 0.0f;
    rot[1][1] = 1.0f;
    rot[1][2] = 0.0f;
    rot[1][3] = 0.0f;
    rot[2][0] = -sn;
    rot[2][1] = 0.0f;
    rot[2][2] = cs;
    rot[2][3] = 0.0f;
    PSMTXConcat(mtx, rot, mtx);
}

static inline void mtx_concat_rot_x(MtxPtr mtx, f32 sn, f32 cs) {
    Mtx rot;
    rot[0][0] = 1.0f;
    rot[0][1] = 0.0f;
    rot[0][2] = 0.0f;
    rot[0][3] = 0.0f;
    rot[1][0] = 0.0f;
    rot[1][1] = cs;
    rot[1][2] = -sn;
    rot[1][3] = 0.0f;
    rot[2][0] = 0.0f;
    rot[2][1] = sn;
    rot[2][2] = cs;
    rot[2][3] = 0.0f;
    PSMTXConcat(mtx, rot, mtx);
}

void modelRotate(Model *model, int angle) {
    f32 x, y, z;
    HSD_JObj *root = model->joints->jobj;

    setupRootMtx(model);
    x = root->mtx[0][3];
    y = root->mtx[1][3];
    z = root->mtx[2][3];
    if (model->flags & 0x400) {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        mtx_concat_rot_y(model->mtx, sn, cs);
        updateRootMtx(model);
        model->mtx[0][3] += x - root->mtx[0][3];
        model->mtx[1][3] += y - root->mtx[1][3];
        model->mtx[2][3] += z - root->mtx[2][3];
        REMAKE_ROOT_MTX(model);
    } else {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        mtx_concat_rot_x(model->mtx, sn, cs);
        { /* in place, not updateRootMtx: other registers */
            ModelJoint *joint = model->joints;
            HSD_JObj *jobj = joint->jobj;
            CONCAT_ROOT_MTX(model, joint, jobj);
        }
        model->mtx[2][3] += x - root->mtx[0][3];
        model->mtx[0][3] += y - root->mtx[1][3];
        model->mtx[1][3] += z - root->mtx[2][3];
        REMAKE_ROOT_MTX(model);
    }
}

void modelSetPos(Model *model, Vec *pos) {
    Vec v;
    if (model->flags & 0x400) {
        modelGetPos(model, &v);
        model->mtx[0][3] += pos->x - v.x;
        model->mtx[1][3] += pos->y - v.y;
        model->mtx[2][3] += pos->z - v.z;
        REMAKE_ROOT_MTX(model);
    } else {
        modelGetPos(model, &v);
        model->mtx[2][3] += pos->x - v.x;
        model->mtx[0][3] += pos->y - v.y;
        model->mtx[1][3] += pos->z - v.z;
        remakeRootMtx(model);
    }
}

void modelMove(Model *model, Vec *offset) {
    if (model->flags & 0x400) {
        model->mtx[0][3] += offset->x;
        model->mtx[1][3] += offset->y;
        model->mtx[2][3] += offset->z;
        REMAKE_ROOT_MTX(model);
    } else {
        model->mtx[2][3] += offset->x;
        model->mtx[0][3] += offset->y;
        model->mtx[1][3] += offset->z;
        remakeRootMtx(model);
    }
}

s32 modelGetAngle(Model *model) {
    ModelJoint *joint = model->joints;
    HSD_JObj *root = joint->jobj;
    setupJointMtx(model, joint, root);
    return mathAtan2(root->mtx[2][2], root->mtx[0][2]);
}

void modelGetPos(Model *model, Vec *pos) {
    ModelJoint *joint = model->joints;
    HSD_JObj *root = joint->jobj;
    setupJointMtx(model, joint, root);
    pos->x = root->mtx[0][3];
    pos->y = root->mtx[1][3];
    pos->z = root->mtx[2][3];
}

static inline void vecCopy3(Vec *dst, Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vecCopy4(Quaternion *dst, Quaternion *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

/* GUESS: an inline of its own, for the frame its result takes. */
static inline HSD_JObj *jointGetJObj(ModelJoint *joint) {
    return joint->jobj;
}

void modelCopyPose(Model *dst, Model *src, s32 count) {
    s32 i;
    PSMTXCopy(src->unk3C, dst->unk3C);
    PSMTXCopy(src->mtx, dst->mtx);
    PSMTXCopy(src->poseMtx, dst->poseMtx);
    for (i = 0; i < count; i++) {
        PSMTXCopy(jointGetJObj(&src->joints[i])->mtx, dst->joints[i].jobj->mtx);
        vecCopy3(&dst->joints[i].translate, &src->joints[i].translate);
        vecCopy3(&dst->joints[i].scale, &src->joints[i].scale);
        vecCopy3(&dst->joints[i].rotate, &src->joints[i].rotate);
        vecCopy4(&dst->joints[i].quat, &src->joints[i].quat);
    }
}

void jobjShiftPos(HSD_JObj *jobj, void *unused1, s32 unused2) {
    MtxPtr shift = jobjShiftMtx;
    if (jobjFindIndex < 0) {
        if (jobjFindResult == jobj) {
            jobjFindIndex = 1;
        }
        return;
    }
    jobj->mtx[0][3] += shift[0][3];
    jobj->mtx[1][3] += shift[1][3];
    jobj->mtx[2][3] += shift[2][3];
    jobjFindIndex++;
}

void modelShiftJoints(Model *model) {
    MtxPtr shift = jobjShiftMtx;
    if (model->joints != NULL && model->joints->jobj != NULL) {
        shift[0][3] = model->joints->jobj->mtx[0][3] - model->rootMtx[0][3];
        shift[1][3] = model->joints->jobj->mtx[1][3] - model->rootMtx[1][3];
        shift[2][3] = model->joints->jobj->mtx[2][3] - model->rootMtx[2][3];
        jobjFindIndex = -1;
        jobjFindResult = model->joints->jobj;
        HSD_JObjWalkTree(model->jobj, jobjShiftPos, NULL);
        PSMTXCopy(model->joints->jobj->mtx, model->rootMtx);
    }
}

static HSD_Chan const_chan = {
    NULL, 4, 0, { 0x80, 0x80, 0x80, 0x40 }, { 0xFF, 0xFF, 0xFF, 0xFF }, 0, 0, 0, 0, 2, 2, NULL,
};

static HSD_Chan light_chan = {
    NULL, 4, 0, { 0x80, 0x80, 0x80, 0x40 }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1, 0, 0, 0, 2, 2, NULL,
};

static HSD_TevDesc const_tev = {
    NULL, 1, 0, 0xFF, 0xFF, 4,
    0, 15, 15, 15, 10, 0, 0, 1, 0,
    0, 7, 7, 7, 5, 0, 0, 1, 0,
    0, 0, 0, 0, 0,
};

static HSD_PEDesc blend_pe = { 0x39, 0, 0, 0, 1, 4, 5, 15, 3, 7, 0, 7 };
static HSD_PEDesc blend_noz_pe = { 0x19, 0, 0, 0, 1, 4, 5, 15, 3, 7, 0, 7 };
static HSD_PEDesc add_pe = { 0x39, 0, 0, 0, 1, 4, 1, 15, 3, 7, 0, 7 };
static HSD_PEDesc add_noz_pe = { 0x19, 0, 0, 0, 1, 4, 1, 15, 3, 7, 0, 7 };

static inline u32 getJObj(HSD_GObj *gobj) {
    return (u32) gobj->hsd_obj;
}

void modelDrawFlat(HSD_GObj *gobj, u8 r, u8 g, u8 b, u8 a, s32 mode) {
    u32 jobj;
    s32 blend; /* GUESS: takes the 4 bytes of frame the original has */

    HSD_StateInitTev();
    HSD_SetupTevStageAll(&const_tev);
    HSD_StateSetNumTexGens();
    blend = mode & 0xF0;
    switch (blend) {
    case 0:
        HSD_SetupPEMode(0, &blend_pe);
        break;
    case 0x10:
        HSD_SetupPEMode(0, &blend_noz_pe);
        break;
    case 0x20:
        HSD_SetupPEMode(0, &add_pe);
        break;
    default:
    case 0x30:
        HSD_SetupPEMode(0, &add_noz_pe);
        break;
    }
    switch (mode & 0xF00) {
    case 0:
        const_chan.mat_color.r = r;
        const_chan.mat_color.g = g;
        const_chan.mat_color.b = b;
        const_chan.mat_color.a = a;
        HSD_SetupChannelAll(&const_chan);
        break;
    default:
    case 0x100:
        light_chan.light_mask = 1;
        light_chan.mat_color.r = r;
        light_chan.mat_color.g = g;
        light_chan.mat_color.b = b;
        light_chan.mat_color.a = a;
        HSD_SetupChannelAll(&light_chan);
        break;
    }
    jobj = getJObj(gobj);
    HSD_JObjDispAll((HSD_JObj *) jobj, 0, 5, 0x4000000);
}


static inline void dispJObj(HSD_GObj *gobj, u32 pass) {
    u32 jobj = (u32) gobj->hsd_obj;
    HSD_JObjDispAll((HSD_JObj *) jobj, 0, gobjGetRenderPass(pass), 0);
}

void modelDrawGroup(Model *grp, HSD_GObj *gobj, u32 pass) {
    s32 i;

    if (grp->flags & 0x1000) {
        if (pass == 2) {
            modelDrawFlat(gobj, 0x80, 0x80, 0x80, 0x80, 0x120);
        }
    } else if (pass == 2) {
        dispJObj(gobj, pass);
        for (i = 0; i < grp->count; i++) {
            if (grp->joints[i].flags & 0x10000) {
                HSD_JObjClearFlagsAll(grp->joints[i].jobj, 0x10);
            }
            if (grp->joints[i].flags & 0x20000) {
                HSD_JObjSetFlagsAll(grp->joints[i].jobj, 0x10);
            }
        }
        modelDrawFlat(gobj, 0x80, 0x80, 0x80, 0x20, 0x10);
    } else {
        dispJObj(gobj, pass);
    }
}

void modelGXProc(HSD_GObj *gobj, u32 pass) {
    Model *p;
    s32 v;
    s32 t;
    if ((p = gobj->user_data) != NULL) {
        if ((p->flags & 3) == 0) {
            if (p->flags & 0x80) {
                fogOff();
            } else {
                fogOn();
            }
            t = videoConfig.zList;
            v = t;
            if (t == 0) {
                if (p->flags & 0x100) {
                    v = 1;
                }
            }
            zlistSetMode(v, 0);
            goto tail;
        }
    } else {
tail:
        if (p->flags & 0x2000) {
            modelDrawGroup(p, gobj, pass);
            return;
        }
        if (p->flags & 0x800) {
            modelShowDObj(p, p->shadowDObj, 0);
            modelShowOtherDObjs(p, p->shadowDObj, 1);
        }
        if (p->flags & 0x1000) {
            if (pass == 2) {
                modelDrawFlat(gobj, 0x80, 0x80, 0x80, 0x80, 0x120);
            }
        } else {
            u32 t = (u32) gobj->hsd_obj;
            HSD_JObjDispAll((HSD_JObj *) t, 0, gobjGetRenderPass(pass), 0);
        }
    }
}

void modelFreeUserData(void *unused0) {

}

void modelSetGObjData(HSD_GObj *gobj, void *user_data) {
    GObj_InitUserData(gobj, 1, modelFreeUserData, user_data);
}

void modelShowDObj(Model *model, s32 idx, s32 mode) {
    s16 *cnt = model->jointTable;
    HSD_DObj *o;
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    o = model->joints[idx].dobj;
    switch (mode) {
    case 0: HSD_DObjSetFlags(o, 1); break;
    case 1: HSD_DObjClearFlags(o, 1); break;
    }
}

void jobjShowOtherDObjs(HSD_JObj *jobj, void *unused1, s32 unused2) {
    HSD_DObj *p = HSD_JObjGetDObj(jobj);
    while (p != NULL) {
        if (p == modelShowExceptObj) {
            p = HSD_DObjGetNext(p);
            continue;
        }
        switch (modelShowMode) {
        case 0: HSD_DObjSetFlags(p, 1); break;
        case 1: HSD_DObjClearFlags(p, 1); break;
        }
        p = HSD_DObjGetNext(p);
    }
}

void modelShowOtherDObjs(Model *model, s32 idx, s32 mode) {
    s16 *cnt = model->jointTable;
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    modelShowExceptObj = model->joints[idx].dobj;
    modelShowMode = mode;
    HSD_JObjWalkTree(model->jobj, jobjShowOtherDObjs, NULL);
}

/* GUESS: takes the scene, for the frame. */
static inline HSD_CObj *camLoadDesc(SceneData *scene) {
    HSD_CObj *cobj = HSD_CObjLoadDesc(scene->cameras[0]);
    HSD_CObjSetAspect(cobj, 1.27f);
    psSetCamera(cobj);
    return cobj;
}

HSD_CObj *camCreate(Model *model, s32 unused1) {
    void **cameras;
    Asset *asset;

    asset = model->asset;
    if (asset == NULL) {
        return NULL;
    }
    cameras = asset->sceneData->cameras;
    if (cameras == NULL) {
        return NULL;
    }
    return camLoadDesc(asset->sceneData);
}

HSD_CObj *camLoad(char *name, s32 flags) {
    void **cameras;
    Asset *asset;

    asset = assetLoad(name, flags | 1);
    if (asset == NULL) {
        return NULL;
    }
    cameras = asset->sceneData->cameras;
    if (cameras == NULL) {
        return NULL;
    }
    return camLoadDesc(asset->sceneData);
}

s32 fn_80013258(u32 unused0) {
    return 0;
}

s32 camFreeAll(void) {
    s32 n = 0;
    HSD_GObj *p;
    for (;;) {
        p = gobjFind(0);
        if (p == NULL) break;
        psSetCamera(0);
        p->obj_kind = 0xFF;
        HSD_GObjFree(p);
        n++;
    }
    return n;
}

void camGXProc(HSD_GObj *gobj, u32 unused1) {
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(gobj->hsd_obj) != 0) {
        gobjRunGXLinks(gobj, 7);
        zlistSetMode(videoConfig.zList, videoConfig.zSort);
        HSD_CObjEndCurrent();
        fn_800C9E48(gobj);
        parDraw(gobj);
        primRender(gobj);
        HSD_LObjDeleteCurrentAll(0);
        HSD_FogSet(0);
    }
}
