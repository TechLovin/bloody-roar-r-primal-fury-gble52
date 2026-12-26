/* 0x800CA500-0x800D8B2C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013C70.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_800315DC.h"
#include "auto/text_8003CC08.h"
#include "auto/text_80042844.h"
#include "auto/text_800C5380.h"
#include "auto/text_800CA500.h"
#include "auto/text_800DB7BC.h"
#include "game/eft_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/particle.h"
#include "sysdolphin/baselib/psappsrt.h"
#include "sysdolphin/baselib/psinterpret.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "string.h"
#include "sysdolphin/baselib/random.h"
#include "auto/text_800E4388.h"

static inline s32 *fl_pop(s32 **head) {
    s32 *n = *head;
    s32 *r;
    if (n == 0) {
        r = 0;
    } else {
        r = n + 1;
        *head = (s32 *)*n;
    }
    return r;
}

static inline void fl_push(s32 **head, s32 *n) {
    *--n = (s32)*head;
    *head = n;
}


static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}


static inline void push_free(s32 **head, s32 *n) {
    *--n = (s32) *head;
    *head = n;
}

/* state of one effect script; names are a GUESS from fxOpFlow */
/* material shared by several objects; remembers the materials it replaced (0xA4 bytes) */
typedef struct FxSharedMat {
    /* 0x00 */ HSD_Material mat;
    /* 0x14 */ HSD_Material **slots[16];
    /* 0x54 */ HSD_Material *saved[16];
    /* 0x94 */ s32 count;
    /* 0x98 */ ListNode node;
} FxSharedMat;

static inline void fx_release_trees(Model **trees, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        trees[i]->flags &= 0xFFFDFFFF;
        trees[i]->flags |= 1;
    }
}

/* give an entry back to its pool: the free-list link sits in the word before it */
static inline void fx_pool_free(s32 **head, void *entry) {
    s32 *n = entry;
    *--n = (s32)*head;
    *head = n;
}


typedef u32 *(*FxOp)(FxOwner *, FxScript *, u32 *);

/* what an operand of the matrix ops (fxOpMtx) points at: a matrix register, or floats in place */
typedef union FxMtxArg { f32 (*mtx)[4]; f32 f[4]; } FxMtxArg;

static inline void fx_mtx_put_col(f32 (*dst)[4], s32 col, f32 *src) {
    dst[0][col] = src[0];
    dst[1][col] = src[1];
    dst[2][col] = src[2];
}

static inline void fx_mtx_get_col(f32 (*src)[4], s32 col, f32 *dst) {
    dst[0] = src[0][col];
    dst[1] = src[1][col];
    dst[2] = src[2][col];
}

static inline void fx_mtx_move_col(f32 (*dst)[4], s32 dstCol, f32 (*src)[4], s32 srcCol) {
    dst[0][dstCol] = src[0][srcCol];
    dst[1][dstCol] = src[1][srcCol];
    dst[2][dstCol] = src[2][srcCol];
}


/* sine table lookup, 182.04445f = 65536 / 360 */
#define FX_SIN(angle) (sinTable[(((angle) + 2) >> 2) & 0x3FFF])
#define FX_COS(angle) (sinTable[((((angle) + 2) >> 2) + 0x1000) & 0x3FFF])

static inline void fx_mtx_rot(f32 deg, f32 (*m)[4], char axis) {
    s32 angle = 182.04445f * deg;
    PSMTXRotTrig(m, axis, FX_SIN(angle), FX_COS(angle));
}

u32 *fxOpFlow(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpCreate(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpModel(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpPart(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpAnim(FxOwner *obj, FxScript *script, u32 *p);
u32 *fxOpCamera(FxOwner *obj, FxScript *script, u32 *p);

/* position, scale and rotation of a part before a script moves it */
static f32 fxPartDefault[4][4] = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    {1.0f, 1.0f, 1.0f, 0.0f},
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
/* the opcodes, by the top byte of an instruction */
static FxOp fxScriptOps[18] = {
    fxOpFlow, fxOpDebug, fxOpCreate, fxOpInt,
    fxOpShort, fxOpChar, fxOpFloat, fxOpPointer,
    fxOpVec, fxOpMtx, fxOpModel, fxOpPart,
    fxOpPartAxis, fxOpAnim, fxOpParticle, fxOpHit,
    fxOpCamera,
};

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

FxOwner *fxCreateModels(Model *source, u32 *script, s32 scriptCount, s32 modelCount, s32 listNo) {
    Model *trees[8];
    FxOwner *obj;
    s32 i;
    s32 j;
    void **list;

    if (scriptCount > 8) return 0;
    if (modelCount > 8) return 0;
    for (i = 0; i < modelCount; i++) {
        if ((trees[i] = modelGetChild(source, -1)) == 0) {
            for (i--; i >= 0; i--) {
                trees[i]->flags &= 0xFFFDFFFF;
                trees[i]->flags |= 1;
            }
            return 0;
        }
        trees[i]->flags &= 0x10001;
        trees[i]->flags |= 0x20000;
        trees[i]->flags &= ~1;
    }
    list = fxTaskPool;
    obj = (void *) taskCreateFromPool(listNo, fxTask, list);
    if (obj == 0) {
        fx_release_trees(trees, modelCount);
        return 0;
    }
    memset(obj, 0, 0x70);
    for (i = 0; i < scriptCount + 1; i++) {
        if ((obj->scripts[i] = (FxScript *)fl_pop(fxScriptPool)) == 0) goto fail;
        memset(obj->scripts[i], 0, 0x70);
        obj->scripts[i]->owner = obj;
        obj->scriptCount++;
    }
    obj->scripts[0]->pc = script;
    for (i = 0; i < modelCount; i++) {
        if ((obj->models[i] = (FxModel *)fl_pop(fxModelPool)) == 0) goto fail;
        obj->modelCount++;
        obj->models[i]->flags = 1;
        obj->models[i]->model = trees[i];
        obj->models[i]->source = source;
        obj->models[i]->hit = NULL;
        for (j = 0; j < trees[0]->count; j++) {
            memcpy(&trees[i]->joints[j].translate, fxPartDefault, sizeof(fxPartDefault));
            PSMTXIdentity(trees[i]->joints[j].mtx);
        }
    }
    obj->flags = 0;
    obj->state = 0;
    obj->anims.item = LIST_END;
    obj->anims.prev = &obj->anims;
    obj->anims.next = &obj->anims;
    obj->sharedMats.item = LIST_END;
    obj->sharedMats.prev = &obj->sharedMats;
    obj->sharedMats.next = &obj->sharedMats;
    return obj;
fail:
    for (i = 0; i < obj->scriptCount; i++) {
        fl_push(fxScriptPool, (s32 *)obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        fl_push(fxModelPool, (s32 *)obj->models[i]);
    }
    fx_release_trees(trees, modelCount);
    taskDelete(obj);
    return 0;
}

FxOwner *fxCreate(u32 *script, s32 scriptCount, s32 modelCount, s32 listNo) {
    s32 i;
    FxOwner *obj;

    if (scriptCount > 8) return 0;
    if (modelCount > 8) return 0;
    obj = (void *) taskCreateFromPool(listNo, fxTask, fxTaskPool);
    if (obj == 0) return 0;
    memset(obj, 0, 0x70);
    for (i = 0; i < scriptCount + 1; i++) {
        if ((obj->scripts[i] = (FxScript *)fl_pop(fxScriptPool)) == 0) goto fail;
        memset(obj->scripts[i], 0, 0x70);
        obj->scripts[i]->owner = obj;
        obj->scriptCount++;
    }
    obj->scripts[0]->pc = script;
    for (i = 0; i < modelCount; i++) {
        if ((obj->models[i] = (FxModel *)fl_pop(fxModelPool)) == 0) goto fail;
        obj->modelCount++;
        obj->models[i]->flags = 0;
        obj->models[i]->hit = NULL;
    }
    obj->flags = 0;
    obj->state = 0;
    obj->anims.item = LIST_END;
    obj->anims.prev = &obj->anims;
    obj->anims.next = &obj->anims;
    obj->sharedMats.item = LIST_END;
    obj->sharedMats.prev = &obj->sharedMats;
    obj->sharedMats.next = &obj->sharedMats;
    return obj;
fail:
    for (i = 0; i < obj->scriptCount; i++) {
        fl_push(fxScriptPool, (s32 *)obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        fl_push(fxModelPool, (s32 *)obj->models[i]);
    }
    taskDelete(obj);
    return 0;
}

s32 fxSetModel(FxOwner *obj, Model *source, u32 index) {
    Model *tree;
    s32 i;

    if (index >= obj->modelCount) {
        return 0;
    }
    tree = modelGetChild(source, -1);
    if (tree != 0) {
        obj->models[index]->flags = 1;
        obj->models[index]->model = tree;
        obj->models[index]->source = source;
        for (i = 0; i < tree->count; i++) {
            memcpy(&tree->joints[i].translate, fxPartDefault, sizeof(fxPartDefault));
            PSMTXIdentity(tree->joints[i].mtx);
        }
        tree->flags &= 0x10001;
        tree->flags |= 0x20000;
        tree->flags &= ~1;
        return 1;
    }
    for (i = 0; i < obj->scriptCount; i++) {
        fx_pool_free(fxScriptPool, obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        if (obj->models[i]->flags != 0) {
            obj->models[i]->model->flags &= 0xFFFDFFFF;
            obj->models[i]->model->flags |= 1;
        }
        fx_pool_free(fxModelPool, obj->models[i]);
    }
    taskDelete(obj);
    return 0;
}

void fxCopyMaterials(FxOwner *obj) {
    s32 i;
    s32 j;
    for (i = 0; i < obj->modelCount; i++) {
        if (obj->models[i] != 0) {
            s32 flags = obj->models[i]->flags;
            if (flags & 3) {
                for (j = obj->models[i]->source->count - 1; j >= 0; j--) {
                    HSD_DObj *src = obj->models[i]->source->joints[j].dobj;
                    HSD_DObj *dst = obj->models[i]->model->joints[j].dobj;
                    HSD_DObj *d;
                    if (flags & 1) {
                        for (d = dst; d != 0; d = d->next) {
                            memcpy(d->mobj->mat, src->mobj->mat, sizeof(HSD_Material));
                        }
                    }
                    if (flags & 2) {
                        for (d = dst; d != 0; d = d->next) {
                            memcpy(d->mobj->pe, src->mobj->pe, 0xC);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < obj->modelCount; i++) {
        if (obj->models[i] != 0) {
            if (obj->models[i]->model->gobj->gx_link != 0xFF) {
                gobjRemoveGXLink(obj->models[i]->model->gobj);
            }
            obj->models[i]->model->flags &= 0xFFFDFFFF;
            obj->models[i]->model->flags |= 1;
        }
    }
}

void fxFree(FxOwner *obj) {
    ListNode *node;
    ColShape *hit;
    s32 i;
    s32 j;

    node = obj->anims.next;
    while (node->item != LIST_END) {
        push_free(fxAnimPool, node->item);
        node = node->next;
    }
    for (i = 0; i < obj->scriptCount; i++) {
        push_free(fxScriptPool, (s32 *) obj->scripts[i]);
    }
    for (j = 0; j < obj->modelCount; j++) {
        push_free(fxModelPool, (s32 *) obj->models[j]);
        hit = obj->models[j]->hit;
        if (hit != NULL) {
            push_free(fxHitPool, (s32 *) hit);
        }
    }
    taskDelete(obj);
}

typedef struct FxColor {
    /* 0x00 */ f32 r, g, b, a;
} FxColor;

/* per-frame animations of an effect, one struct per entry type */
/* what they begin with */
typedef struct FxAnim {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
} FxAnim;
typedef struct FxAnimVec {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ Vec vel;
    /* 0x1C */ Vec *target;
    /* 0x20 */ s32 time;
} FxAnimVec;
typedef struct FxAnimInt {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ s32 vel;
    /* 0x14 */ s32 *target;
    /* 0x18 */ s32 time;
} FxAnimInt;
typedef struct FxAnimFloat {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ f32 vel;
    /* 0x14 */ f32 *target;
    /* 0x18 */ s32 time;
} FxAnimFloat;
typedef struct FxAnimIntAccel {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ s32 vel;
    /* 0x14 */ s32 accel;
    /* 0x18 */ s32 *target;
    /* 0x1C */ s32 time;
} FxAnimIntAccel;
typedef struct FxAnimFloatAccel {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ f32 vel;
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 *target;
    /* 0x1C */ s32 time;
} FxAnimFloatAccel;
typedef struct FxAnimVecAccel {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ Vec vel;
    /* 0x1C */ Vec accel;
    /* 0x28 */ Vec *target;
    /* 0x2C */ s32 time;
} FxAnimVecAccel;
typedef struct FxAnimColor {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ FxColor cur;
    /* 0x20 */ FxColor vel;
    /* 0x30 */ u8 *target;
    /* 0x34 */ s32 time;
} FxAnimColor;
typedef struct FxAnimCircle {
    /* 0x00 */ s16 type; /* 0x04 */ ListNode node; /* 0x10 */ f32 center[3]; /* 0x1C */ f32 radius; /* 0x20 */ s32 angle; /* 0x24 */ s32 speed; /* 0x28 */ s32 accel; /* 0x2C */ f32 (*target)[4]; /* 0x30 */ s32 time;
} FxAnimCircle;
typedef struct FxAnimPos {
    /* 0x00 */ s16 type;
    /* 0x04 */ ListNode node;
    /* 0x10 */ Vec vel;
    /* 0x1C */ Vec accel;
    /* 0x28 */ f32 (*target)[4];
    /* 0x2C */ s32 time;
} FxAnimPos;
typedef struct FxAnimBounce {
    /* 0x00 */ s16 type; /* 0x04 */ ListNode node; /* 0x10 */ FxScript *script; /* 0x14 */ u32 *pc; /* 0x18 */ f32 offset; /* 0x1C */ f32 floor; /* 0x20 */ f32 gravity; /* 0x24 */ f32 bounce;
    /* 0x28 */ Vec vel; /* 0x34 */ Vec accel; /* 0x40 */ f32 (*target)[4]; /* 0x44 */ s32 time;
} FxAnimBounce;

static inline void fx_vec_add(Vec *dst, Vec *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline void fx_color_add(FxColor *dst, FxColor *src) {
    dst->r += src->r;
    dst->g += src->g;
    dst->b += src->b;
    dst->a += src->a;
}

static inline void fx_mtx_add_pos(f32 (*m)[4], Vec *v) {
    m[0][3] += v->x;
    m[1][3] += v->y;
    m[2][3] += v->z;
}

/* unlink a finished entry from its list and give it back to the free list */
static inline void release_entry(FxAnim *e) {
    ListNode *prev = e->node.prev;
    ListNode *next = e->node.next;
    s32 **head;
    prev->next = next;
    next->prev = prev;
    head = fxAnimPool;
    push_free(head, (s32 *)e);
}

void fxRunAnims(ListNode *list) {
    FxAnim *e;
    ListNode *node;
    for (node = list->next; (e = node->item) != LIST_END; node = node->next) {
        switch (e->type) {
        case 0: {
            FxAnimVec *a = (FxAnimVec *)e;
            fx_vec_add(a->target, &a->vel);
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 1: {
            FxAnimInt *a = (FxAnimInt *)e;
            *a->target += a->vel;
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 2: {
            FxAnimFloat *a = (FxAnimFloat *)e;
            *a->target += a->vel;
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 3: {
            FxAnimIntAccel *a = (FxAnimIntAccel *)e;
            *a->target += a->vel;
            a->vel += a->accel;
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 4: {
            FxAnimFloatAccel *a = (FxAnimFloatAccel *)e;
            *a->target += a->vel;
            a->vel += a->accel;
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 5: {
            FxAnimVecAccel *a = (FxAnimVecAccel *)e;
            fx_vec_add(a->target, &a->vel);
            fx_vec_add(&a->vel, &a->accel);
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 6: {
            FxAnimColor *a = (FxAnimColor *)e;
            u8 *color;
            fx_color_add(&a->cur, &a->vel);
            color = a->target;
            color[0] = (s32)a->cur.r;
            color[1] = (s32)a->cur.g;
            color[2] = (s32)a->cur.b;
            color[3] = (s32)a->cur.a;
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 7: {
            FxAnimCircle *a = (FxAnimCircle *)e;
            a->angle += a->speed;
            a->speed += a->accel;
            a->target[0][3] = a->radius * sinTable[(((a->angle + 2) >> 2) + 0x1000) & 0x3FFF] + a->center[0];
            a->target[2][3] = a->radius * sinTable[((a->angle + 2) >> 2) & 0x3FFF] + a->center[2];
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 8: {
            FxAnimPos *a = (FxAnimPos *)e;
            fx_mtx_add_pos(a->target, &a->vel);
            fx_vec_add(&a->vel, &a->accel);
            if (--a->time == 0) release_entry(e);
            break;
        }
        case 9: {
            FxAnimBounce *a = (FxAnimBounce *)e;
            f32 *y;
            fx_mtx_add_pos(a->target, &a->vel);
            fx_vec_add(&a->vel, &a->accel);
            a->vel.y -= a->gravity;
            y = &a->target[1][3];
            if (*y - a->offset < a->floor) {
                u32 *pc;
                *y = a->floor + a->offset;
                if (a->vel.y < 0.0f) {
                    a->vel.y *= -a->bounce;
                }
                if ((pc = a->pc) != NULL) {
                    while ((pc = fxScriptOps[*pc >> 24](a->script->owner, a->script, pc)) != NULL) {
                    }
                }
            }
            if (--a->time == 0) release_entry(e);
            break;
        }
        }
    }
}

s32 fxTask(FxOwner *obj, u32 msg) {
    FxScript *script;
    u32 *pc;
    s32 i;

    if (msg != 0) {
        if (msg & 1) {
            obj->state = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            s32 *g = &sysWork.msg;
            if (*g == 0x3E9 && !(obj->flags & 2)) {
                obj->state = 0xF0;
                return 1;
            }
            if (sysWork.msgTarget == obj->targetNo) {
                for (i = 0; i < obj->scriptCount; i++) {
                    script = obj->scripts[i];
                    if (*g == script->msg) {
                        script->pc = script->msgPc;
                        script->msg = 0;
                        script->wait = 0;
                        taskReply();
                    }
                }
            }
        }
        return 0;
    }
    switch (obj->state) {
    case 0:
        obj->state = 1;
    case 1:
        if (pauseState.active == 0) {
            fxRunAnims(&obj->anims);
        }
        for (i = 0; i < obj->scriptCount; i++) {
            script = obj->scripts[i];
            if (pauseState.active == 0) {
                if (script->wait == 0 || (script->wait >= 0 && (script->wait--, script->wait == 0))) {
                    if ((pc = script->pc) != NULL) {
                        while (1) {
                            pc = fxScriptOps[*pc >> 24](obj, script, pc);
                            if (pc == NULL) break;
                            script->pc = pc;
                        }
                    }
                }
            }
            if ((pc = script->handler) != NULL) {
                while ((pc = fxScriptOps[*pc >> 24](obj, script, pc)) != NULL) {
                }
            }
        }
        if (obj->state == 1) break;
    case 0xF0:
        if (!(obj->flags & 1)) {
            fxCopyMaterials(obj);
        }
    case 0xF1:
        for (i = 0; i < obj->scriptCount; i++) {
            script = obj->scripts[i];
            if ((pc = script->endPc) != NULL) {
                while ((pc = fxScriptOps[*pc >> 24](obj, script, pc)) != NULL) {
                }
            }
        }
        fxFree(obj);
        break;
    }
    return 0;
}

void fxGetGlobal(s32 c, s32 *out) {
    switch (c) {
    case 0x1D: *out = (s32)(u8 *)&sysWork; break;
    case 0x1E: *out = (s32)padStates; break;
    case 0x1F: *out = (s32)&padAll; break;
    case 0x20: *out = (s32)&videoConfig; break;
    case 0x21: *out = (s32)&optionData; break;
    case 0x22: *out = (s32)&dbgOptions; break;
    case 0x23: *out = (s32) &pauseState; break;
    case 0x24: *out = (s32)&gameWork; break;
    }
}

u32 *fxGetOperand(s32 *regs, s32 **out, u32 *p) {
    u32 op = *p & 0xFF;
    if ((s32)op < 0x1C) {
        *out = (s32 *)((u8 *)regs + op * 4);
        p += 1;
    } else if ((s32)op < 0x25) {
        fxGetGlobal(op, (s32 *)out);
        p += 1;
    } else if ((s32)op == 0x26) {
        *out = (s32 *)(p + 1);
        p += 2;
    } else if ((s32)op == 0x27) {
        u32 r = p[2];
        if (r < 0x1C) {
            s32 off = p[1];
            p += 3;
            *out = (s32 *)(off + regs[r]);
        } else if (r < 0x25) {
            s32 off;
            fxGetGlobal(r, (s32 *)out);
            off = p[1];
            p += 3;
            *(s32 *)out = off + *(s32 *)out;
        } else {
            u32 *q = p;
            p = fxGetOperand(regs, out, p + 2);
            *(s32 *)out = q[1] + **out;
        }
    } else if ((s32)op == 0x28) {
        sysWork.msgFloats[200] = 0.1 * *(f32 *)(p + 1);
        p += 2;
        *out = (s32 *) &sysWork.msgFloats[200];
    }
    return p;
}

u32 *fxGetTwoOperands(FxScript *script, u32 ***o1, u32 **o2, u32 *p) {
    s32 t = (*p >> 8) & 0xFF;
    int op = t;
    if (t < 0x1C) {
        *(s32 **)o1 = &script->regs[op];
        op = (u8)*p;
    } else if (op < 0x25) {
        fxGetGlobal(op, (s32 *)o1);
        op = (u8)*p;
    } else if (op == 0x26) {
        *(s32 **)o1 = (s32 *)(p + 1);
        p += 2;
        op = *p >> 24;
    } else if (op == 0x27) {
        if (p[2] < 0x1C) {
            *(s32 *)o1 = p[1] + script->regs[p[2]];
            p += 3;
        } else if (p[2] < 0x25) {
            fxGetGlobal(p[2], (s32 *)o1);
            *(s32 *)o1 = p[1] + *(s32 *)o1;
            p += 3;
        } else {
            u32 *q = p;
            p = fxGetOperand(script->regs, (s32 **)o1, p + 2);
            *(s32 *)o1 = q[1] + **(s32 **)o1;
        }
        op = *p >> 24;
    } else if (op == 0x28) {
        sysWork.msgFloats[200] = 0.1 * *(f32 *)(p + 1);
        p += 2;
        *(s32 **)o1 = (s32 *) &sysWork.msgFloats[200];
        op = *p >> 24;
    }
    if (op < 0x1C) {
        *(s32 **)o2 = &script->regs[op];
        p += 1;
    } else if (op < 0x25) {
        fxGetGlobal(op, (s32 *)o2);
        p += 1;
    } else if (op == 0x26) {
        *(s32 **)o2 = (s32 *)(p + 1);
        p += 2;
    } else if (op == 0x27) {
        if (p[2] < 0x1C) {
            *(s32 *)o2 = p[1] + script->regs[p[2]];
            p += 3;
        } else if (p[2] < 0x25) {
            fxGetGlobal(p[2], (s32 *)o2);
            *(s32 *)o2 = p[1] + *(s32 *)o2;
            p += 3;
        } else {
            u32 *q = p;
            p = fxGetOperand(script->regs, (s32 **)o2, p + 2);
            *(s32 *)o2 = q[1] + **(s32 **)o2;
        }
    } else if (op == 0x28) {
        sysWork.msgFloats[201] = 0.1 * *(f32 *)(p + 1);
        p += 2;
        *(s32 **)o2 = (s32 *) &sysWork.msgFloats[201];
    }
    return p;
}

u32 *fxOpFlow(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *x;
    s32 *y;
    u32 *r;
    u32 *q;
    s32 i, n, cnt, v, k;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        obj->state = 0xF0;
        for (i = 0; i < obj->scriptCount; i++) {
            obj->scripts[i]->pc = NULL;
            obj->scripts[i]->handler = NULL;
            obj->scripts[i]->loopStart = NULL;
        }
        p = NULL;
        break;
    case 1:
        script->pc = NULL;
        script->handler = NULL;
        script->loopStart = NULL;
        for (i = cnt = 0; i < obj->scriptCount; i++) {
            if (obj->scripts[i]->pc != NULL) {
                cnt++;
            }
        }
        if (cnt == 0) {
            obj->state = 0xF0;
        }
        p = NULL;
        break;
    case 2:
        p = NULL;
        break;
    case 3:
        script->pc = p + 1;
        p = NULL;
        break;
    case 4:
        script->pc = fxGetOperand(script->regs, &x, p);
        p = NULL;
        script->wait = *x;
        break;
    case 5:
        script->pc = p + 2;
        script->wait = p[1];
        p = NULL;
        break;
    case 6:
        script->loopStart = p;
        r = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        n = *r;
        p = r + 1;
        if (script->loopCount == 0) {
            script->loopCount = *x;
        }
        cnt = *y;
        if (cnt != 0) {
            for (i = n; i > 0; i--) {
                p = fxScriptOps[*p >> 24](obj, script, p);
                if (script->loopStart == NULL) {
                    script->loopCount = 0;
                    return p;
                }
            }
            if (--script->loopCount != 0) {
                script->pc = script->loopStart;
            } else {
                script->pc = p;
            }
            script->wait = cnt;
            p = NULL;
        } else {
            r = p;
            while (script->loopCount > 0) {
                p = r;
                for (i = n; i > 0; i--) {
                    p = fxScriptOps[*p >> 24](obj, script, p);
                }
                script->loopCount = script->loopCount - 1;
            }
        }
        break;
    case 7:
        script->loopStart = NULL;
        p += 1;
        script->loopCount = 0;
        break;
    case 8:
        r = fxGetOperand(script->regs, &x, p);
        p = r + 1;
        obj->scripts[*x]->pc = (u32 *)((u8 *)r + *r);
        break;
    case 9:
        p++;
        script->handler = (u32 *)((u8 *)p + *p);
        p++;
        break;
    case 10:
        script->handler = NULL;
        p += 1;
        break;
    case 11:
        v = pauseState.active;
        p += 1;
        script->value = v;
        script->cmp = v;
        break;
    case 12:
        p = (u32 *)((u8 *)p + p[1]);
        script->loopStart = NULL;
        p += 1;
        break;
    case 13:
        if (script->cmp == 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 14:
        if (script->cmp != 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 15:
        if (script->cmp > 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 16:
        if (script->cmp >= 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 17:
        if (script->cmp < 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 18:
        if (script->cmp <= 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 19:
        if (script->cmp < 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 20:
        if (script->cmp >= 0) { p = (u32 *)((u8 *)p + p[1]); script->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 21:
        v = script->repeat;
        if (v < 0) {
            p = (u32 *)((u8 *)p + p[1]);
            p += 1;
        } else {
            script->repeat = v - 1;
            if (script->repeat != 0) {
                p = (u32 *)((u8 *)p + p[1]);
                p += 1;
            } else {
                p += 2;
            }
        }
        break;
    case 22:
        r = fxGetOperand(script->regs, &x, p);
        p = r + 1;
        n = *r;
        if (*x < 0 || *x >= n || p[*x] == 0) {
            p += n;
        } else {
            p = (u32 *)((u8 *)&p[*x] + p[*x]);
        }
        break;
    case 23:
        k = p[1];
        p += 2;
        v = (k * (u16)HSD_Rand()) / 65536;
        if (*(q = p + v) == 0) {
            p += k;
        } else {
            p = (u32 *)((u8 *)q + *q);
        }
        break;
    case 24: {
        s32 index, model, end;
        u32 link, prio;

        r = fxGetOperand(script->regs, &x, p);
        link = (*r >> 16) & 0xFF;
        prio = *r & 0xFF;
        model = index = *x;
        if (index < 0) {
            end = obj->modelCount;
            model = 0;
        } else {
            end = model + 1;
        }
        for (; model < end; model++) {
            GObj_SetupGXLink(obj->models[model]->model->gobj, modelGXProc, link, prio);
        }
        p = r + 1;
        break;
    }
    case 25:
        r = fxGetOperand(script->regs, &x, p);
        p = (u32 *)*x;
        script->loopStart = NULL;
        break;
    case 26:
    case 27:
    case 28:
    case 29:
        break;
    }
    return p;
}

u32 *fxOpDebug(FxOwner *obj, FxScript *script, u32 *p) {
    HSD_CObj *cobj;
    s32 *o1;
    u32 *o2;
    u32 *o3;
    u32 *o4;
    int i;
    ListNode *node;
    int n;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p++;
        while (1) {
            u32 w = *p;
            if ((w & 0xFF000000) == 0 || (w & 0xFF0000) == 0 || (w & 0xFF00) == 0 || (w & 0xFF) == 0) break;
            p++;
        }
        p++;
        break;
    case 1:
        p++;
        script->msg = *p;
        p++;
        script->msgPc = (u32 *)((u8 *)p + *p);
        p++;
        break;
    case 2:
        p = fxGetOperand(script->regs, &o1, p);
        script->msg = *o1;
        script->msgPc = (u32 *)((u8 *)p + *p);
        p++;
        break;
    case 3:
        node = obj->anims.next;
        n = 0;
        while (node->item != LIST_END) {
            node = node->next;
            n++;
        }
        script->value = n;
        p++;
        break;
    case 10:
        p = fxGetTwoOperands(script, (void *)&o1, &o2, p);
        p = fxGetOperand(script->regs, (void *)&o3, p);
        p = fxGetOperand(script->regs, (void *)&o4, p);
        break;
    case 11:
        GXSetZMode(1, 1, 0);
        p++;
        break;
    case 12:
        cobj = camGetCObj(0);
        dbgMoveTo(0x1e, 0x30);
        dbgPrintf("MTX \n");
        for (i = 0; i < 3; i++) {
            dbgPrintf("    { %8f %8f %8f %8f }\n", cobj->view_mtx[i][0], cobj->view_mtx[i][1], cobj->view_mtx[i][2], cobj->view_mtx[i][3]);
        }
        p++;
        break;
    }
    return p;
}


/* spawn an effect that inherits from owner and becomes the script's result; the parameter order sets the operand loads */
static inline void fx_spawn(s32 listNo, s32 modelCount, s32 scriptCount, void *data, FxScript *script, FxOwner *owner) {
    FxOwner *obj = fxCreate(data, scriptCount, modelCount, listNo);
    if (obj != NULL) {
        obj->target = owner->target;
        obj->targetNo = owner->targetNo;
    }
    script->cmp = script->value = (s32)obj;
}

static inline void fx_set_reg(FxScript *script, u32 reg, void *src, u32 count) {
    memcpy(&script->regs[reg], src, count * sizeof(s32));
}

u32 *fxOpCreate(FxOwner *a, FxScript *script, u32 *p) {
    s32 *x;
    s32 *y;
    FxOwner *obj;
    s32 i;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(script->regs, &x, p);
        obj = fxCreateModels((Model *)*x, (u32 *)((u8 *)p + p[0]), p[1], p[2], p[3]);
        if (obj != NULL) {
            obj->target = a->target;
            obj->targetNo = a->targetNo;
            for (i = 0; i < obj->modelCount; i++) {
                GObj_SetupGXLink(obj->models[i]->model->gobj, modelGXProc, 0x14, 0xF0);
            }
        }
        script->cmp = script->value = (s32)obj;
        p += 4;
        break;
    case 1:
        p++;
        fx_spawn(p[3], p[2], p[1], (u8 *)p + p[0], script, a);
        p += 4;
        break;
    case 2:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = fxSetModel((FxOwner *)*x, (Model *)*y, *p);
        p++;
        break;
    case 3:
        p = fxGetOperand(script->regs, &x, p);
        taskRun((void *)*x);
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        obj = (FxOwner *)*x;
        fx_set_reg(obj->scripts[*p >> 24], (*p >> 16) & 0xFF, y, (*p >> 8) & 0xFF);
        p++;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    return p;
}

u32 *fxOpInt(FxOwner *obj, FxScript *script, u32 *p) {
    u32 *x;
    u32 *y;
    u32 *z;
    u32 *w;
    u32 *v;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand(script->regs, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        script->cmp = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x + *y);
        break;
    case 7:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x -= *y);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x * *y);
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x / *y);
        break;
    case 10:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x << *y);
        break;
    case 11:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x >> *y);
        break;
    case 12:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & *y);
        break;
    case 13:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x | *y);
        break;
    case 14:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x ^ *y);
        break;
    case 15:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = ~*y);
        break;
    case 16:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = -*y);
        break;
    case 17:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand(script->regs, (s32 **)&z, p);
        script->cmp = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        u32 lo;
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand(script->regs, (s32 **)&w, p);
        lo = *y;
        script->cmp = (*x = lo + (((*w - lo) * (u16)HSD_Rand()) >> 16));
        break;
    }
    case 19:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x % *y);
        break;
    case 20:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*(s16 *)x = (s16)*y);
        break;
    case 21: {
        u32 off;
        p = fxGetOperand(script->regs, (s32 **)&x, p);
        if (*x == 0) {
            off = *p;
            script->loopStart = NULL;
            p = (u32 *)((u8 *)p + off);
        } else {
            p += 1;
        }
        break;
    }
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        break;
    }
    return p;
}

u32 *fxOpShort(FxOwner *obj, FxScript *script, u32 *p) {
    s16 *x;
    s16 *y;
    s16 *z;
    s16 *w;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand(script->regs, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        script->cmp = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x + *y);
        break;
    case 7:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x -= *y);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x * *y);
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x / *y);
        break;
    case 10:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x << *y);
        break;
    case 11:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x >> *y);
        break;
    case 12:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & *y);
        break;
    case 13:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x | *y);
        break;
    case 14:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x ^ *y);
        break;
    case 15:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = ~*y);
        break;
    case 16:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = -*y);
        break;
    case 17:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand(script->regs, (s32 **)&z, p);
        script->cmp = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        s32 lo;
        s32 r;
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand(script->regs, (s32 **)&w, p);
        lo = *y;
        r = (s16)(lo + ((*w - lo) * (u16) HSD_Rand()) / 65536);
        *x = r;
        script->cmp = r;
        break;
    }
    case 19: {
        s32 v;
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        v = *y;
        *(s32 *)x = v;
        script->cmp = v;
        break;
    }
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        break;
    }
    return p;
}

u32 *fxOpChar(FxOwner *obj, FxScript *script, u32 *p) {
    s8 *x;
    s8 *y;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand(script->regs, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        script->cmp = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x & *y);
        break;
    case 7:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x | *y);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = *x ^ *y);
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = ~*y);
        break;
    case 10:
        p = fxGetTwoOperands(script, (u32 ***)&x, (u32 **)&y, p);
        script->cmp = (*x = -*y);
        break;
    }
    return p;
}

u32 *fxOpFloat(FxOwner *obj, FxScript *script, u32 *ip) {
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *c8;
    f32 *c9;
    f32 *c11;
    switch ((*ip >> 16) & 0xFF) {
    case 0:
        ip = fxGetOperand(script->regs, (s32 **)&a, ip);
        break;
    case 1: {
        f32 v;
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        v = *b;
        *a = v;
        script->cmp = (s32)v;
        break;
    }
    case 2:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        if (*a - *b > 0.0001f) {
            script->cmp = 1;
        } else if (*b - *a > 0.0001f) {
            script->cmp = -1;
        } else {
            script->cmp = 0;
        }
        break;
    case 3:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c, ip);
        *a = *b + *c;
        break;
    case 4:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c, ip);
        *a = *b - *c;
        break;
    case 5:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c, ip);
        *a = *b * *c;
        break;
    case 6:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c, ip);
        *a = *b / *c;
        break;
    case 7:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        *a = -*b;
        break;
    case 8:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c8, ip);
        *a = *a < *b ? *b : (*a > *c8 ? *c8 : *a);
        break;
    case 9: {
        f32 lo;
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c9, ip);
        lo = *b;
        *a = lo + ((*c9 - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
        break;
    }
    case 10: {
        f32 *p = (f32 *)fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = (u32 *)(p + 3);
        *a = *b * (p[0] / p[1]) + p[2];
        break;
    }
    case 11:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(script->regs, (s32 **)&c11, ip);
        *a = 0.0054931640625f * (f32)mathAtan2(*b, *c11);
        break;
    case 12:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        *a = sinTable[(((s32)(182.04445f * *b) + 2) >> 2) & 0x3FFF];
        break;
    case 13:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        *a = sinTable[((((s32)(182.04445f * *b) + 2) >> 2) + 0x1000) & 0x3FFF];
        break;
    case 14:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        *(s32 *)a = (s32)*b;
        break;
    case 15:
        ip = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, ip);
        *a = 0.017453292f * *b;
        break;
    case 16:
    case 17:
        break;
    }
    return ip;
}

static inline void fx_vec_copy(Vec *dst, Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void fx_vec_sum(Vec *a, Vec *b, Vec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void fx_vec_sub(Vec *a, Vec *b, Vec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void fx_vec_mul(Vec *a, Vec *b, Vec *out) {
    out->x = a->x * b->x;
    out->y = a->y * b->y;
    out->z = a->z * b->z;
}

static inline void fx_vec_scale(Vec *in, Vec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline f32 fx_vec_length(Vec *v) {
    return PSVECMag((Vec *) v);
}

static inline void fx_vec_normalize(Vec *out, Vec *in) {
    f32 len = fx_vec_length(in);
    if (0.0f != len) {
        fx_vec_scale(in, out, 1.0f / len);
    }
}

/* nudges x first so that a zero vector still gets a direction */
static inline void fx_vec_normalize_safe(Vec *out, Vec *in) {
    in->x += 0.00001f;
    fx_vec_normalize(out, in);
}

static inline void fx_vec_random_dir(Vec *out) {
    out->x = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->y = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->z = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    fx_vec_normalize(out, out);
}

static inline void fx_vec_cross(Vec *a, Vec *b, Vec *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void fx_vec_lerp(Vec *b, Vec *a, Vec *out, f32 t) {
    out->x = t * (b->x - a->x) + a->x;
    out->y = t * (b->y - a->y) + a->y;
    out->z = t * (b->z - a->z) + a->z;
}

u32 *fxGetOperand();
u32 *fxOpPointer(FxOwner *obj, FxScript *script, u32 *p) {
    u32 **dst;
    u32 *val;
    u32 *q;
    u32 t;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand(script->regs, &dst);
        break;
    case 1:
        p = fxGetTwoOperands(script, &dst, &val, p);
        t = *val;
        *(u32 *)dst = t;
        script->cmp = t;
        break;
    case 2:
        p = fxGetTwoOperands(script, &dst, &val, p);
        *dst = val;
        break;
    case 3:
        q = fxGetOperand(script->regs, &dst);
        p = q + 1;
        *dst = (u32 *)((u8 *)q + *q);
        break;
    }
    return p;
}

u32 *fxOpVec(FxOwner *obj, FxScript *script, u32 *p) {
    Vec *a;
    Vec *b;
    Vec *c3;
    Vec *c4;
    Vec *c5;
    f32 *c6;
    f32 *c7;
    Vec *c12;
    f32 *t12;
    Vec *c15;
    f32 *c17;
    Vec *c18;
    f32 *imm;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(script->regs, &a, p);
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_vec_copy(a, b);
        break;
    case 2:
        p = fxGetOperand(script->regs, &a, p);
        fx_vec_copy(a, (Vec *)p);
        p += 3;
        break;
    case 3:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c3, p);
        fx_vec_sum(b, c3, a);
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c4, p);
        fx_vec_sub(b, c4, a);
        break;
    case 5:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c5, p);
        fx_vec_mul(b, c5, a);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c6, p);
        fx_vec_scale(b, a, 1.0f / *c6);
        break;
    case 7:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c7, p);
        fx_vec_scale(b, a, *c7);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_vec_scale(b, a, -1.0f);
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_vec_normalize_safe(a, b);
        break;
    case 10:
        imm = (f32 *)fxGetOperand(script->regs, (s32 **) &a, p);
        vecFromPolar((Vec *) a, (s32)(182.04445f * imm[0]), (s32)(182.04445f * imm[1]));
        p = (u32 *)(imm + 2);
        break;
    case 11:
        imm = (f32 *)fxGetOperand(script->regs, &a, p);
        vecFromPolar((Vec *) a, (s32)(182.04445f * (imm[0] + ((imm[1] - imm[0]) * (f32)(s32)HSD_Rand()) / 65536.0f)),
                    (s32)(182.04445f * ((360.0f * (f32)(s32)HSD_Rand()) / 65536.0f)));
        p = (u32 *)(imm + 2);
        break;
    case 12:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c12, p);
        p = fxGetOperand(script->regs, (s32 **) &t12, p);
        fx_vec_lerp(b, c12, a, *t12);
        break;
    case 13:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        axisToEuler((f32 *) a, (f32 *) b);
        break;
    case 14:
        p = fxGetOperand(script->regs, (s32 **) &a, p);
        fx_vec_random_dir(a);
        break;
    case 15:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c15, p);
        fx_vec_copy(a, b);
        vecBounce((f32 *) a, (f32 *) c15, *(f32 *)p);
        p++;
        break;
    case 16:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        *(f32 *)a = fx_vec_length(b);
        break;
    case 17: {
        s32 type;
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        type = *p;
        p = fxGetOperand(script->regs, (s32 **) &c17, p + 1);
        switch (type) {
        case 0:
            vecFromPolarX((Vec *) a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        case 1:
            vecFromPolar((Vec *) a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        }
        break;
    }
    case 18:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c18, p);
        fx_vec_cross(b, c18, a);
        break;
    case 19:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        mathAxisToRot((f32 *) a, (f32 *) b);
        break;
    case 20:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        mathRotToAxis((f32 *) a, (f32 *) b);
        break;
    }
    return p;
}

u32 *fxOpMtx(FxOwner *obj, FxScript *script, u32 *p) {
    FxMtxArg *a;
    FxMtxArg *b;
    FxMtxArg *c6;
    FxMtxArg *c7;
    FxMtxArg *c8;
    f32 (*m)[4];

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(script->regs, &a, p);
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        PSMTXCopy(b->mtx, a->mtx);
        break;
    case 2:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_mtx_put_col(a->mtx, p[0], b->f);
        p++;
        break;
    case 3:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_mtx_move_col(a->mtx, p[0], b->mtx, p[0]);
        p++;
        break;
    case 4:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_mtx_get_col(b->mtx, p[1], a->f);
        if (p[0] != 0) {
            a->f[3] = 0.0f;
        }
        p += 2;
        break;
    case 5:
        p = fxGetOperand(script->regs, &a, p);
        PSMTXIdentity(a->mtx);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c6, p);
        m = c6->mtx;
        PSMTXConcat(b->mtx, m, a->mtx);
        break;
    case 7:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c7, p);
        PSMTXMultVec(b->mtx, (Vec *) c7, (Vec *) a);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        p = fxGetOperand(script->regs, (s32 **) &c8, p);
        PSMTXMultVecSR(b->mtx, (Vec *) c8, (Vec *) a);
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        PSMTXTranspose(b->mtx, a->mtx);
        break;
    case 10:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        mtxFromYDir((f32 *) a->mtx, (f32 *) b);
        break;
    case 11:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        fx_mtx_move_col(a->mtx, p[0], b->mtx, p[1]);
        p += 2;
        break;
    case 12:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        switch (p[0]) {
        case 0:
            fx_mtx_rot(b->f[0], a->mtx, 'X');
            break;
        case 1:
            fx_mtx_rot(b->f[0], a->mtx, 'Y');
            break;
        case 2:
            fx_mtx_rot(b->f[0], a->mtx, 'Z');
            break;
        }
        p++;
        break;
    case 13:
        p = fxGetTwoOperands(script, (u32 ***) &a, (u32 **) &b, p);
        mtxFromAxisDir((f32 *) a->mtx, p[0], (f32 *) b);
        p++;
        break;
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        break;
    }
    return p;
}

/* append an entry to an effect's list */
static inline void fx_anim_add(ListNode *list, ListNode *node, void *entry) {
    list->next->prev = node;
    node->item = entry;
    node->prev = list;
    node->next = list->next;
    list->next = node;
}

static inline HSD_DObj *fx_part_get_dobj(ModelJoint *part, s32 index) {
    s32 i;
    HSD_DObj *dobj = part->dobj;
    for (i = 0; i < index && dobj != NULL; i++) {
        dobj = dobj->next;
    }
    if (dobj == NULL) {
        *(s32 *)1 = 0;
    }
    return dobj;
}

static inline HSD_DObj *fx_part_first_dobj(ModelJoint *part) {
    return part->dobj;
}

u32 *fxOpModel(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *a;
    s32 *b;
    u32 *q;

    switch ((u8)(*p >> 16)) {
    case 0: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            obj->models[i]->model->flags |= q[0];
            obj->models[i]->model->flags &= ~q[1];
        }
        p = q + 2;
        break;
    }
    case 1: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        switch ((s32)q[0]) {
        case 0:
            for (; i < end; i++) {
                modelUpdate(obj->models[i]->model);
            }
            break;
        case 1:
            for (; i < end; i++) {
                modelUpdateRootMtx(obj->models[i]->model, 0);
            }
            break;
        case 2:
            for (; i < end; i++) {
                modelShiftJoints(obj->models[i]->model);
            }
            break;
        }
        p = q + 1;
        break;
    }
    case 2: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            modelReqAnim(obj->models[i]->model, q[0]);
        }
        p = q + 1;
        break;
    }
    case 3: {
        s32 **pool = (s32 **) fxOpModelPool;
        s32 *head = *pool;
        FxSharedMat *shared;
        if (head == NULL) {
            shared = NULL;
        } else {
            shared = (FxSharedMat *)(head + 1);
            *pool = (s32 *)*head;
        }
        if (shared != NULL) {
            memset(shared, 0, sizeof(FxSharedMat));
            memcpy(shared, p + 1, sizeof(HSD_Material));
            fx_anim_add(&obj->sharedMats, &shared->node, shared);
        }
        script->value = (s32)shared;
        p += 6;
        script->cmp = (s32)shared;
        break;
    }
    case 4: {
        FxSharedMat *shared;
        s32 i, end, j, jend, k;
        s32 n;
        s32 part;
        HSD_DObj *dobj;
        q = fxGetOperand(script->regs, &a, p);
        shared = (FxSharedMat *)*a;
        part = q[1];
        i = n = q[0];
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[2] >= 0) {
            for (; i < end; i++) {
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < q[2] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        shared->slots[shared->count] = &dobj->mobj->mat;
                        shared->saved[shared->count] = dobj->mobj->mat;
                        dobj->mobj->mat = &shared->mat;
                        shared->count++;
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        dobj->mobj->mat = &shared->mat;
                    }
                }
            }
        }
        p = q + 3;
        break;
    }
    case 5: {
        s32 i, end, j, jend, k;
        s32 n;
        s32 part;
        u32 flags;
        HSD_DObj *dobj;
        q = fxGetOperand(script->regs, &a, p);
        part = q[0];
        flags = q[2];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[1] >= 0) {
            for (; i < end; i++) {
                obj->models[i]->flags |= 1;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < q[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        if (flags & 1) {
                            dobj->mobj->mat->diffuse = *(GXColor *)&q[3];
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)&q[4];
                        }
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                obj->models[i]->flags |= 1;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        if (flags & 1) {
                            dobj->mobj->mat->diffuse = *(GXColor *)&q[3];
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)&q[4];
                        }
                    }
                }
            }
        }
        p = q + 5;
        break;
    }
    case 6: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            modelSetupMtx(obj->models[i]->model);
        }
        p = q + 1;
        break;
    }
    case 7:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        modelSetPos((Model *) *a, (f32 *)b);
        break;
    case 8:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        modelGetPos((Model *) *a, (f32 *)b);
        break;
    case 9:
        q = fxGetOperand(script->regs, &a, p);
        switch ((s32)q[0]) {
        case 0:
            modelUpdate((Model *) *a);
            break;
        case 1:
            modelUpdateRootMtx((Model *) *a, 0);
            break;
        case 2:
            modelShiftJoints((Model *) *a);
            break;
        }
        p = q + 1;
        break;
    case 10:
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = q + 1;
        *a = (s32)((Model *)*b)->joints[q[0]].jobj->mtx;
        break;
    case 11: {
        s32 *c;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        q = fxGetOperand(script->regs, &c, p);
        if ((Chr *)*c != NULL) {
            *a = (s32)modelGetMappedJointMtx(((Chr *)*c)->motion, (Model *)*b, q[0]);
        } else {
            *a = (s32)modelGetMappedJointMtx(obj->target->motion, (Model *)*b, q[0]);
        }
        p = q + 1;
        break;
    }
    case 12: {
        s32 *c;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, &c, p);
        if ((Chr *)*b != NULL) {
            *a = (s32)modelGetMappedJointMtx(((Chr *)*b)->motion, ((Chr *)*b)->model, *c);
        } else {
            *a = (s32)modelGetMappedJointMtx(obj->target->motion, obj->target->model, *c);
        }
        break;
    }
    case 13: {
        s32 *c;
        Chr *target;
        s16 *map;
        s32 index;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, &c, p);
        if ((Chr *)*b != NULL) {
            target = (Chr *)*b;
        } else {
            target = obj->target;
        }
        index = *c;
        if (target->motion->flags & 4) {
            map = target->motion->mirrorMap;
        } else {
            map = target->motion->map;
        }
        *a = (s32)target->model->joints[index < map[0] ? map[index + 1] : index].jobj;
        break;
    }
    case 14: {
        s32 index;
        u16 part;
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        part = q[0] >> 16;
        index = (u16)q[0];
        for (; i < end; i++) {
            HSD_DObj *dobj = fx_part_first_dobj(&obj->models[i]->model->joints[part]);
            HSD_AObj *aobj;
            s32 k;
            for (k = 0; k < index && dobj != NULL; k++) {
                dobj = dobj->next;
            }
            if (dobj == NULL) {
                *(s32 *)1 = 0;
            }
            aobj = dobj->mobj->tobj->aobj;
            aobj->flags |= q[1];
            aobj->flags &= ~(s32)q[2];
            aobj->curr_frame = *(f32 *)&q[3];
            aobj->rewind_frame = *(f32 *)&q[4];
            aobj->end_frame = *(f32 *)&q[5];
            aobj->framerate = *(f32 *)&q[6];
        }
        p = q + 7;
        break;
    }
    case 15: {
        s32 i, end, j, jend, k;
        s32 part;
        u32 flags;
        HSD_DObj *dobj;
        s32 *c;
        u32 *r;
        q = fxGetOperand(script->regs, &a, p);
        i = *a;
        part = q[0];
        flags = q[2];
        r = q + 3;
        if (flags & 1) {
            r = fxGetOperand(script->regs, &b, r);
        }
        if (flags & 2) {
            r = fxGetOperand(script->regs, &c, r);
        }
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[1] >= 0) {
            for (; i < end; i++) {
                obj->models[i]->flags |= 1;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < q[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        if (flags & 1) {
                            dobj->mobj->mat->diffuse = *(GXColor *)b;
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)c;
                        }
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                obj->models[i]->flags |= 1;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        if (flags & 1) {
                            dobj->mobj->mat->diffuse = *(GXColor *)b;
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)c;
                        }
                    }
                }
            }
        }
        p = r;
        break;
    }
    case 16: {
        u8 offset;
        s32 i;
        s32 part, index;
        s32 jend, j, k;
        s32 n;
        HSD_DObj *dobj;
        s32 end;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        part = (s8)(q[0] >> 24);
        index = (s8)(q[0] >> 16);
        offset = (u8)(q[0] >> 8);
        if (index >= 0) {
            for (; i < end; i++) {
                obj->models[i]->flags |= 2;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < index && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        *(u8 *)((u32)dobj->mobj->pe + offset) = q[0];
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                obj->models[i]->flags |= 2;
                if (part < 0) {
                    jend = obj->models[i]->source->count;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        if (dobj != NULL) {
                            *(u8 *)((u32)dobj->mobj->pe + offset) = q[0];
                        }
                    }
                }
            }
        }
        p = q + 1;
        break;
    }
    case 17: {
        s32 i, end, n;
        u16 part;
        s32 index;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        part = q[0] >> 16;
        index = (u16)q[0];
        for (; i < end; i++) {
            fx_part_get_dobj(&obj->models[i]->model->joints[part], index)->mobj->aobj->framerate = *(f32 *)b;
        }
        p = q + 1;
        break;
    }
    case 18: {
        s32 i, end, n;
        u16 part;
        s32 index;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        part = q[0] >> 16;
        index = (u16)q[0];
        for (; i < end; i++) {
            fx_part_get_dobj(&obj->models[i]->model->joints[part], index)->mobj->tobj->aobj->framerate = *(f32 *)b;
        }
        p = q + 1;
        break;
    }
    case 19: {
        s32 i, part, end, n;
        q = fxGetOperand(script->regs, &a, p);
        part = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            HSD_JObj *jobj = obj->models[i]->model->joints[part].jobj;
            if (jobj != NULL && jobj->aobj != NULL) {
                jobj->aobj->framerate = *(f32 *)&q[1];
            }
        }
        p = q + 2;
        break;
    }
    case 20:
    case 21:
        break;
    }
    return p;
}

static inline void d4_vec_copy(Vec *d, Vec *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void d4_vec_scale(Vec *d, Vec *s, f32 k) {
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void d4_vec_add(Vec *a, Vec *b, Vec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void d4_vec_mul(Vec *in, Vec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void d4_vec_normalize(Vec *in, Vec *out) {
    f32 len = PSVECMag((Vec *) in);
    if (0.0f != len) {
        d4_vec_mul(in, out, 1.0f / len);
    }
}

static inline void d4_vec_middle(Vec *a, Vec *b, Vec *out) {
    out->x = 0.5f * (b->x - a->x) + a->x;
    out->y = 0.5f * (b->y - a->y) + a->y;
    out->z = 0.5f * (b->z - a->z) + a->z;
}

static inline void d4_mtx_get_pos(f32 (*mtx)[4], Vec *out) {
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

static inline void d4_vec4_copy(Vec4 *d, Vec4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void d4_vec4_scale(Vec4 *d, Vec4 *s, f32 k) {
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
    d->w = k * s->w;
}

static inline void d4_vec4_add(Vec4 *d, Vec4 *s) {
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
    d->w += s->w;
}

static inline void d4_vec4_add_scaled(Vec4 *d, Vec4 *s, f32 k) {
    d->x += k * s->x;
    d->y += k * s->y;
    d->z += k * s->z;
    d->w += k * s->w;
}

static inline void d4_vec4_mul(Vec4 *d, f32 k) {
    d->x *= k;
    d->y *= k;
    d->z *= k;
    d->w *= k;
}

static inline void d4_vec4_random(Vec4 *d, f32 lo, f32 hi) {
    d->x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->w = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
}

static inline f32 tbl_sin(s32 angle) {
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

static inline MtxPtr d4_jobj_get_mtx(HSD_JObj *jobj) {
    return jobj->mtx;
}

/* World position of one of the model's joints. */
static inline void d4_model_get_joint_pos(Model *model, int joint, Vec *pos) {
    MtxPtr mtx = model->joints[joint].jobj->mtx;
    d4_mtx_get_pos(mtx, pos);
}

static inline void d4_mtx_copy(f32 (*dst)[4], f32 (*src)[4]) {
    PSMTXCopy(src, dst);
}

static inline void d4_mtx_rot(f32 (*m)[4], char axis, int angle) {
    f32 sn = tbl_sin(angle);
    f32 cs = tbl_cos(angle);
    PSMTXRotTrig(m, axis, sn, cs);
}

static inline void d4_mtx_copy_col(f32 (*d)[4], s32 dcol, f32 (*s)[4], s32 scol) {
    d[0][dcol] = s[0][scol];
    d[1][dcol] = s[1][scol];
    d[2][dcol] = s[2][scol];
}

static inline void d4_mtx_set_col(f32 (*m)[4], s32 col, Vec *v) {
    m[0][col] = v->x;
    m[1][col] = v->y;
    m[2][col] = v->z;
}

static inline void d4_mtx_add_col(f32 (*m)[4], s32 col, Vec *v) {
    m[0][col] += v->x;
    m[1][col] += v->y;
    m[2][col] += v->z;
}

u32 *fxOpPart(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *a;
    f32 *b;
    f32 pos[3];
    f32 view[3][4];
    s32 *c;
    f32 inv[3][4];
    Vec dir;
    f32 rot[3][4];
    u32 *q;
    u32 kind;
    s32 mask;
    s32 joint;
    f32 (*mtx)[4];

    switch (kind = (u8)(*p >> 16)) {
    case 0: {
        s32 i, end, j, jend, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if ((s32)q[0] < 0) {
                j = 0;
                jend = obj->models[i]->source->count;
            } else {
                j = q[0];
                jend = j + 1;
            }
            for (; j < jend; j++) {
                obj->models[i]->model->joints[j].flags |= q[1];
                obj->models[i]->model->joints[j].flags &= ~q[2];
            }
        }
        p = q + 3;
        break;
    }
    case 1: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            PSMTXIdentity(obj->models[i]->model->joints[q[0]].mtx);
        }
        p = q + 1;
        break;
    }
    case 2: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            PSMTXCopy(*(void **)b, obj->models[i]->model->joints[q[0]].mtx);
        }
        p = q + 1;
        break;
    }
    case 3: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->models[i]->model->joints[q[0]].mtx, (u16)(q[1] >> 16), *(f32 (**)[4])b, (u16)q[1]);
        }
        p = q + 2;
        break;
    }
    case 4: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_set_col(obj->models[i]->model->joints[q[0]].mtx, q[1], (Vec *)b);
        }
        p = q + 2;
        break;
    }
    case 5: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            mtxFromYDir((f32 *)obj->models[i]->model->joints[q[0]].mtx, b);
        }
        p = q + 1;
        break;
    }
    case 6:
    case 7:
    case 8:
    case 9: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if (kind == 6) {
            for (; i < end; i++) {
                d4_vec4_copy((Vec4 *)&obj->models[i]->model->joints[q[0]].translate, (Vec4 *)(q + 1));
            }
        } else if (kind == 7) {
            for (; i < end; i++) {
                d4_vec4_copy((Vec4 *)&obj->models[i]->model->joints[q[0]].scale, (Vec4 *)(q + 1));
            }
        } else if (kind == 8) {
            for (; i < end; i++) {
                d4_vec4_copy((Vec4 *)&obj->models[i]->model->joints[q[0]].quat, (Vec4 *)(q + 1));
            }
        } else if (kind == 9) {
            for (; i < end; i++) {
                Vec4 *deg = (Vec4 *)(q + 1);
                d4_vec4_scale((Vec4 *)&obj->models[i]->model->joints[q[0]].rotate, deg, 0.017453292f);
            }
        }
        p = q + 5;
        break;
    }
    case 10:
    case 11:
    case 12:
    case 13: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 10) {
                d4_vec_copy(&obj->models[i]->model->joints[q[0]].translate, (Vec *)b);
            } else if (kind == 11) {
                d4_vec_copy(&obj->models[i]->model->joints[q[0]].scale, (Vec *)b);
            } else if (kind == 12) {
                d4_vec_copy((Vec *)&obj->models[i]->model->joints[q[0]].quat, (Vec *)b);
            } else if (kind == 13) {
                d4_vec4_scale((Vec4 *)&obj->models[i]->model->joints[q[0]].rotate, (Vec4 *)b, 0.017453292f);
            }
        }
        p = q + 1;
        break;
    }
    case 14:
    case 15:
    case 16:
    case 17: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 14) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].translate, (Vec4 *)(q + 1));
            } else if (kind == 15) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].scale, (Vec4 *)(q + 1));
            } else if (kind == 16) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].quat, (Vec4 *)(q + 1));
            } else if (kind == 17) {
                Vec4 *deg = (Vec4 *)(q + 1);
                d4_vec4_add_scaled((Vec4 *)&obj->models[i]->model->joints[q[0]].rotate, deg, 0.017453292f);
            }
        }
        p = q + 5;
        break;
    }
    case 18:
    case 19:
    case 20:
    case 21: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 18) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].translate, (Vec4 *)b);
            } else if (kind == 19) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].scale, (Vec4 *)b);
            } else if (kind == 20) {
                d4_vec4_add((Vec4 *)&obj->models[i]->model->joints[q[0]].quat, (Vec4 *)b);
            } else if (kind == 21) {
                d4_vec4_scale((Vec4 *)&obj->models[i]->model->joints[q[0]].rotate, (Vec4 *)b, 0.017453292f);
            }
        }
        p = q + 1;
        break;
    }
    case 22:
    case 23: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 22) {
                d4_vec4_mul((Vec4 *)&obj->models[i]->model->joints[q[0]].translate, *b);
            } else if (kind == 23) {
                d4_vec4_mul((Vec4 *)&obj->models[i]->model->joints[q[0]].scale, *b);
            }
        }
        p = q + 1;
        break;
    }
    case 24:
    case 25:
    case 26:
    case 27: {
        s32 i, end, n;
        f32 lo, hi;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        lo = ((f32 *)q)[1];
        hi = ((f32 *)q)[2];
        if (kind == 24) {
            for (; i < end; i++) {
                Vec4 *v = (Vec4 *)&obj->models[i]->model->joints[q[0]].translate;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 25) {
            for (; i < end; i++) {
                Vec4 *v = (Vec4 *)&obj->models[i]->model->joints[q[0]].scale;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 26) {
            for (; i < end; i++) {
                Vec4 *v = (Vec4 *)&obj->models[i]->model->joints[q[0]].quat;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 27) {
            lo = 0.017453292f * lo;
            hi = 0.017453292f * hi;
            for (; i < end; i++) {
                Vec4 *v = (Vec4 *)&obj->models[i]->model->joints[q[0]].rotate;
                d4_vec4_random(v, lo, hi);
            }
        }
        p = q + 3;
        break;
    }
    case 28: {
        s32 i, end, n;
        f32 lo;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            lo = 0.017453292f * ((f32 *)q)[1];
            obj->models[i]->model->joints[q[0]].rotate.z =
                lo + ((0.017453292f * ((f32 *)q)[2] - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        p = q + 3;
        break;
    }
    case 29: {
        s32 i, end, j, jend, n;
        s32 joint;
        q = fxGetOperand(script->regs, &a, p);
        joint = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[1] >= 0) {
            for (; i < end; i++) {
                if (joint < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = joint + 1;
                    j = joint;
                }
                for (; j < jend; j++) {
                    u32 k;
                    HSD_DObj *dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < q[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj == NULL) {
                        *(s32 *)1 = 0;
                    }
                    dobj->flags |= q[2];
                    dobj->flags &= ~(s32)q[3];
                    dobj->flags ^= q[4];
                }
            }
        } else {
            for (; i < end; i++) {
                s32 jend, j;
                if (joint < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = joint + 1;
                    j = joint;
                }
                for (; j < jend; j++) {
                    HSD_DObj *dobj;
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        dobj->flags |= q[2];
                        dobj->flags &= ~(s32)q[3];
                        dobj->flags ^= q[4];
                    }
                }
            }
        }
        p = q + 5;
        break;
    }
    case 30: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if (q[2] == 0) {
            for (; i < end; i++) {
                d4_mtx_copy(obj->models[i]->model->joints[q[0]].mtx, d4_jobj_get_mtx((obj->target->model)->joints[q[1]].jobj));
            }
        } else {
            s32 j;
            d4_model_get_joint_pos(obj->target->model, q[1], (Vec *)pos);
            for (j = i; j < end; j++) {
                PSMTXTrans(obj->models[j]->model->joints[q[0]].mtx, pos[0], pos[1], pos[2]);
            }
        }
        p = q + 3;
        break;
    }
    case 31: {
        s32 i, end, n;
        q = fxGetOperand(script->regs, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            obj->models[i]->model->joints[q[0]].mtx[1][3] = obj->target->groundY;
        }
        p = q + 1;
        break;
    }
    case 32: {
        s32 i, end, n;
        HSD_CObj *cam;
        q = fxGetOperand(script->regs, &a, p);
        cam = camGetCObj(0);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        PSMTXTranspose(cam->view_mtx, view);
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->models[i]->model->joints[q[0]].mtx, 0, view, 0);
            d4_mtx_copy_col(obj->models[i]->model->joints[q[0]].mtx, 1, view, 1);
            d4_mtx_copy_col(obj->models[i]->model->joints[q[0]].mtx, 2, view, 2);
        }
        p = q + 1;
        break;
    }
    case 33: {
        s32 i, start, end, n;
        s32 flags;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            start = 0;
        } else {
            end = start + 1;
        }
        switch ((u16)(flags >> 16)) {
        case 0x40:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.x = *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.y = *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.z = *b;
                }
            }
            break;
        case 0x80:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.x = *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.y = *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.z = *b;
                }
            }
            break;
        case 0x100:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.x = 0.017453292f * *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.y = 0.017453292f * *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.z = 0.017453292f * *b;
                }
            }
            break;
        }
        p = q + 2;
        break;
    }
    case 34:
    case 35: {
        s32 i, start, end, n;
        s32 flags;
        f32 sign;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            start = 0;
        } else {
            end = start + 1;
        }
        if (kind == 34) {
            sign = 1.0f;
        } else {
            sign = -1.0f;
        }
        switch ((u16)(flags >> 16)) {
        case 0x40:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.x += *b * sign;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.y += *b * sign;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.z += *b * sign;
                }
            }
            break;
        case 0x80:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.x += *b * sign;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.y += *b * sign;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.z += *b * sign;
                }
            }
            break;
        case 0x100:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.x += 0.017453292f * (*b * sign);
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.y += 0.017453292f * (*b * sign);
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.z += 0.017453292f * (*b * sign);
                }
            }
            break;
        }
        p = q + 2;
        break;
    }
    case 36: {
        s32 i, start, end, n;
        s32 flags;
        f32 lo, hi;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        lo = ((f32 *)q)[2];
        hi = ((f32 *)q)[3];
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            start = 0;
        } else {
            end = start + 1;
        }
        switch ((u16)(flags >> 16)) {
        case 0x40:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].translate.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        case 0x80:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].scale.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        case 0x100:
            lo = 0.017453292f * lo;
            hi = 0.017453292f * hi;
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->models[i]->model->joints[q[0]].rotate.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        }
        p = q + 4;
        break;
    }
    case 37: {
        s32 i, end, n;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_add_col(obj->models[i]->model->joints[q[0]].mtx, q[1], (Vec *)b);
        }
        p = q + 2;
        break;
    }
    case 38:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, &c, p);
        *a = (s32)obj->models[*(s32 *)b]->model->joints[*c].jobj;
        break;
    case 39: {
        s32 joint;
        s32 i, end, n;
        HSD_CObj *cam;
        q = fxGetOperand(script->regs, &a, p);
        cam = camGetCObj(0);
        joint = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        PSMTXTranspose(cam->view_mtx, inv);
        switch ((s32)q[1]) {
        case 0:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 1, inv, 0);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 2, inv, 1);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 0, inv, 2);
            }
            break;
        case 1:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 2, inv, 0);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 0, inv, 1);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 1, inv, 2);
            }
            break;
        case 2:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 0, inv, 0);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 1, inv, 1);
                d4_mtx_copy_col(obj->models[i]->model->joints[joint].mtx, 2, inv, 2);
            }
            break;
        }
        p = q + 2;
        break;
    }
    case 40: {
        s32 i, end, n;
        s32 dstCol, srcCol;
        f32 *mtx;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        dstCol = (u16)(q[1] >> 16);
        srcCol = (u16)q[1];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        mtx = (f32 *)modelGetMappedJointMtx(obj->target->motion, obj->target->model, *(s32 *)b);
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->models[i]->model->joints[q[0]].mtx, dstCol, (f32 (*)[4])mtx, srcCol);
        }
        p = q + 2;
        break;
    }
    case 41:
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        *a = (s32)obj->models[*(s32 *)b]->model->joints[q[0]].mtx;
        p = q + 1;
        break;
    case 42: {
        s32 i, end, n;
        s32 joint;
        s32 yLo, yHi, xLo, xHi;
        s32 x, y;
        f32 r;
        Vec *center;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        joint = q[0];
        center = (Vec *)b;
        yLo = (s32)(182.04445f * ((f32 *)q)[3]);
        yHi = (s32)(182.04445f * ((f32 *)q)[4]);
        xLo = (s32)(182.04445f * ((f32 *)q)[5]);
        xHi = (s32)(182.04445f * ((f32 *)q)[6]);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            r = ((f32 *)q)[1];
            r = r + ((((f32 *)q)[2] - r) * (f32)(s32)HSD_Rand()) / 65536.0f;
            y = yLo + ((yHi - yLo) * (u16)HSD_Rand()) / 65536;
            x = xLo + ((xHi - xLo) * (u16)HSD_Rand()) / 65536;
            vecFromPolar(&dir, y, x);
            obj->models[i]->model->joints[joint].mtx[0][3] = dir.x * r + center->x;
            obj->models[i]->model->joints[joint].mtx[1][3] = dir.y * r + center->y;
            obj->models[i]->model->joints[joint].mtx[2][3] = dir.z * r + center->z;
        }
        p = q + 7;
        break;
    }
    case 43: {
        s32 i, end, n;
        s32 axis;
        q = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        joint = (u16)(q[1] >> 16);
        axis = (u16)q[1];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        switch ((s32)q[0]) {
        case 0:
            for (; i < end; i++) {
                mtx = obj->models[i]->model->joints[joint].mtx;
                switch (axis) {
                case 0:
                    d4_mtx_rot(mtx, 'X', 182.04445f * *b);
                    break;
                case 1:
                    d4_mtx_rot(mtx, 'Y', 182.04445f * *b);
                    break;
                case 2:
                    d4_mtx_rot(mtx, 'Z', 182.04445f * *b);
                    break;
                }
            }
            break;
        case 1:
            for (; i < end; i++) {
                mtx = obj->models[i]->model->joints[joint].mtx;
                switch (axis) {
                case 0:
                    d4_mtx_rot(rot, 'X', 182.04445f * *b);
                    break;
                case 1:
                    d4_mtx_rot(rot, 'Y', 182.04445f * *b);
                    break;
                case 2:
                    d4_mtx_rot(rot, 'Z', 182.04445f * *b);
                    break;
                }
                PSMTXConcat(mtx, rot, mtx);
            }
            break;
        }
        p = q + 2;
        break;
    }
    case 44:
        break;
    }
    return p;
}


static inline ColShape *d8_hit_alloc(s32 **head) {
    s32 *n = *head;
    if (n == NULL) {
        n = NULL;
    } else {
        *head = (s32 *)*n;
        n++;
    }
    return (ColShape *)n;
}

static inline void d8_hit_clear(ColShape *hit) {
    hit->id = 0;
    hit->mtx = NULL;
    hit->mtx2 = 0;
    hit->pos[0] = 0.0f;
    hit->pos[1] = 0.0f;
    hit->pos[2] = 0.0f;
}

static inline void d8_hit_set(ColShape *hit, f32 (*mtx)[4], s32 size) {
    hit->flags = 4;
    if (0.0f == (f32)size) {
        hit->flags |= 0x400;
    }
    hit->flags |= 0x800;
    if (mtx != NULL) {
        hit->mtx = mtx;
    }
    hit->start[0] = 0.0f;
    hit->start[1] = 0.0f;
    hit->start[2] = 0.0f;
    hit->radius = (f32)size;
}

/* same tests as PLAYER_IS_INVINCIBLE in text_800315DC.c */
#define D8_IS_DOWN(p) \
    ((((p)->actionFlags & 0x30000) && !((p)->actionFlags & 0x08000000)) != 0)
#define D8_IS_OPEN(p) \
    ((!((p)->stateFlags & 0x80) || ((p)->stateFlags & 0x80000000)) != 0)
#define D8_IS_INVINCIBLE(p) \
    (((p)->actionFlags & 0x40000) || ((D8_IS_DOWN(p) && D8_IS_OPEN(p)) != 0))

u32 *fxOpPartAxis(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *modelNo;
    s32 *sp18;
    Vec *vec;
    u32 *q;
    u32 kind;

    kind = (p[0] >> 16) & 0xFF;
    switch (kind) {
    case 0:
    case 1:
    case 2: {
        s32 i, end;
        q = fxGetTwoOperands(script, (u32 ***)&modelNo, (u32 **)&sp18, p);
        i = *modelNo;
        p = fxGetOperand(script->regs, (s32 **)&vec, q);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 0) {
                d4_vec_copy(&obj->models[i]->model->joints[*sp18].translate, vec);
            } else if (kind == 1) {
                d4_vec_copy(&obj->models[i]->model->joints[*sp18].scale, vec);
            } else if (kind == 2) {
                d4_vec_scale(&obj->models[i]->model->joints[*sp18].rotate, vec, 0.017453292f);
            }
        }
        break;
    }
    case 3: {
        s32 i, end, j, jend;
        s32 n;
        q = fxGetTwoOperands(script, (u32 ***)&modelNo, (u32 **)&sp18, p);
        i = n = *modelNo;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (*sp18 < 0) {
                j = 0;
                jend = obj->models[i]->source->count;
            } else {
                j = *sp18;
                jend = j + 1;
            }
            for (; j < jend; j++) {
                obj->models[i]->model->joints[j].flags |= q[0];
                obj->models[i]->model->joints[j].flags &= ~q[1];
            }
        }
        p = q + 2;
        break;
    }
    case 4: {
        s32 i, end;
        s32 n;
        q = fxGetTwoOperands(script, (u32 ***)&modelNo, (u32 **)&sp18, p);
        i = n = *modelNo;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            mtxFromAxisDir((f32 *)obj->models[i]->model->joints[q[0]].mtx, q[1], (f32 *)sp18);
        }
        p = q + 2;
        break;
    }
    }
    return p;
}

static inline void fx_color_from_bytes(FxColor *out, u8 *in) {
    out->r = in[0];
    out->g = in[1];
    out->b = in[2];
    out->a = in[3];
}

static inline void fx_color_sub(FxColor *a, FxColor *b, FxColor *out) {
    out->r = a->r - b->r;
    out->g = a->g - b->g;
    out->b = a->b - b->b;
    out->a = a->a - b->a;
}

static inline void fx_color_scale(FxColor *in, FxColor *out, f32 s) {
    out->r = in->r * s;
    out->g = in->g * s;
    out->b = in->b * s;
    out->a = in->a * s;
}

/* an object with an integer and a float that an effect can animate; which one is not known */

static inline HSD_DObj *d4_joint_first_dobj(ModelJoint *joint) {
    return joint->dobj;
}

static inline void d4_slot_mark_used(FxModel *slot) {
    slot->flags |= 1;
}

u32 *fxOpAnim(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *a;
    s32 *b;
    u32 kind;

    kind = (p[0] >> 16) & 0xFF;
    switch (kind) {
    case 0: {
        HSD_Material *mat;
        FxAnimInt *e1;
        FxAnimFloat *e2;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        mat = (HSD_Material *)*b;
        e1 = (FxAnimInt *)fl_pop(fxAnimPool);
        if (e1 == NULL) {
            return p += 2;
        }
        e2 = (FxAnimFloat *)fl_pop(fxAnimPool);
        if (e2 == NULL) {
            return p += 2;
        }
        fx_anim_add(&obj->anims, &e1->node, e1);
        fx_anim_add(&obj->anims, &e2->node, e2);
        e1->type = 1;
        e2->type = 2;
        e1->time = *a;
        e2->time = *a;
        e1->target = (s32 *) &mat->diffuse;
        e2->target = &mat->alpha;
        e1->vel = ((s32)p[0] - *(s32 *) &mat->diffuse) / e1->time;
        e2->vel = (((f32 *)p)[1] - mat->alpha) / (f32)e2->time;
        p += 2;
        break;
    }
    case 1: {
        s32 i, end, j, jend;
        s32 n;
        s32 part;
        FxAnimFloat *last;
        HSD_DObj *dobj;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        part = p[0];
        i = n = *b;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)p[1] >= 0) {
            for (; i < end; i++) {
                d4_slot_mark_used(obj->models[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    FxAnimFloat *e;
                    u32 k;
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < p[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj == NULL) {
                        continue;
                    }
                    e = (FxAnimFloat *)fl_pop(fxAnimPool);
                    if ((last = e) == NULL) {
                        return p += 3;
                    }
                    fx_anim_add(&obj->anims, &e->node, e);
                    e->type = 2;
                    e->time = *a;
                    e->target = &dobj->mobj->mat->alpha;
                    e->vel = (((f32 *)p)[2] - *e->target) / (f32)e->time;
                }
            }
        } else {
            for (; i < end; i++) {
                s32 jend, j;
                d4_slot_mark_used(obj->models[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        FxAnimFloat *e = (FxAnimFloat *)fl_pop(fxAnimPool);
                        if ((last = e) == NULL) {
                            return p += 3;
                        }
                        fx_anim_add(&obj->anims, &e->node, e);
                        e->type = 2;
                        e->time = *a;
                        e->target = &dobj->mobj->mat->alpha;
                        e->vel = (((f32 *)p)[2] - *e->target) / (f32)e->time;
                    }
                }
            }
        }
        script->value = (s32)last;
        p += 3;
        break;
    }
    case 2: {
        s32 i, end, j, jend;
        s32 n;
        s32 part;
        HSD_DObj *dobj;
        FxAnimColor *last;
        f32 delta[4];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        part = p[0];
        i = n = *b;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)p[1] >= 0) {
            for (; i < end; i++) {
                d4_slot_mark_used(obj->models[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    FxAnimColor *e;
                    u32 k;
                    dobj = obj->models[i]->model->joints[j].dobj;
                    for (k = 0; k < p[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj == NULL) {
                        continue;
                    }
                    e = (FxAnimColor *)fl_pop(fxAnimPool);
                    if ((last = e) == NULL) {
                        return p += 3;
                    }
                    fx_anim_add(&obj->anims, &e->node, e);
                    e->type = 6;
                    e->time = *a;
                    e->target = (u8 *)&dobj->mobj->mat->diffuse;
                    fx_color_from_bytes(&e->cur, e->target);
                    fx_color_from_bytes((FxColor *)delta, (u8 *)&p[2]);
                    fx_color_sub((FxColor *)delta, &e->cur, (FxColor *)delta);
                    fx_color_scale((FxColor *)delta, &e->vel, 1.0f / (f32)e->time);
                }
            }
        } else {
            for (; i < end; i++) {
                s32 jend, j;
                d4_slot_mark_used(obj->models[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->models[i]->source->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->models[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        FxAnimColor *e = (FxAnimColor *)fl_pop(fxAnimPool);
                        if ((last = e) == NULL) {
                            return p += 3;
                        }
                        fx_anim_add(&obj->anims, &e->node, e);
                        e->type = 6;
                        e->time = *a;
                        e->target = (u8 *)&dobj->mobj->mat->diffuse;
                        fx_color_from_bytes(&e->cur, e->target);
                        fx_color_from_bytes((FxColor *)delta, (u8 *)&p[2]);
                        fx_color_sub((FxColor *)delta, &e->cur, (FxColor *)delta);
                        fx_color_scale((FxColor *)delta, &e->vel, 1.0f / (f32)e->time);
                    }
                }
            }
        }
        script->value = (s32)last;
        p += 3;
        break;
    }
    case 3:
    case 4: {
        s32 i, end;
        s32 n;
        FxAnimVec *last;
        f32 delta[3];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *b;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p += 4;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 0;
            e->time = *a;
            if (kind == 3) {
                e->target = &obj->models[i]->model->joints[p[0]].translate;
            } else {
                e->target = &obj->models[i]->model->joints[p[0]].scale;
            }
            fx_vec_sub((Vec *)&p[1], e->target, (Vec *)delta);
            fx_vec_scale((Vec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        script->value = (s32)last;
        p += 4;
        break;
    }
    case 5:
    case 6: {
        s32 i, end;
        FxAnimVec *last;
        f32 delta[3];
        Vec *goal;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        p = fxGetOperand(script->regs, (s32 **)&goal, p);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 0;
            e->time = *a;
            if (kind == 5) {
                e->target = &obj->models[i]->model->joints[p[0]].translate;
            } else {
                e->target = &obj->models[i]->model->joints[p[0]].scale;
            }
            fx_vec_sub(goal, e->target, (Vec *)delta);
            fx_vec_scale((Vec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        script->value = (s32)last;
        p++;
        break;
    }
    case 7: {
        s32 i, end;
        s32 n;
        s32 joint, flags, mask;
        f32 *target;
        f32 accel[3];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *b;
        joint = (u16)(p[0] >> 16);
        flags = p[0] & 0xFFFF;
        mask = p[1];
        p += 2;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((mask & 7) == 7) {
            Vec *out;
            FxAnimVecAccel *last;
            d4_vec_normalize((Vec *)p, (Vec *)accel);
            fx_vec_scale((Vec *)accel, (Vec *)accel, ((f32 *)p)[3]);
            for (; i < end; i++) {
                FxAnimVecAccel *e = (FxAnimVecAccel *)fl_pop(fxAnimPool);
                if ((last = e) == NULL) {
                    return p += 4;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].translate;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].scale;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].rotate;
                }
                fx_anim_add(&obj->anims, &e->node, e);
                e->type = 5;
                e->time = *a;
                e->target = (Vec *)target;
                if (flags & 0x100) {
                    out = &e->vel;
                    d4_vec_scale(out, (Vec *)p, 0.017453292f);
                    out = &e->accel;
                    d4_vec_scale(out, (Vec *)accel, 0.017453292f);
                } else {
                    d4_vec_copy(&e->vel, (Vec *)p);
                    d4_vec_copy(&e->accel, (Vec *)accel);
                }
            }
            script->value = (s32)last;
        } else {
            FxAnimFloatAccel *last;
            FxAnimFloatAccel *e;
            s32 j;
            for (; i < end; i++) {
                for (j = 0; j <= 2; j++) {
                    switch (j) {
                    case 0:
                        if (!(mask & 1)) continue;
                        break;
                    case 1:
                        if (!(mask & 2)) continue;
                        break;
                    case 2:
                        if (!(mask & 4)) continue;
                        break;
                    }
                    e = (FxAnimFloatAccel *)fl_pop(fxAnimPool);
                    if ((last = e) == NULL) {
                        return p += 4;
                    }
                    if (flags & 0x40) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].translate;
                    } else if (flags & 0x80) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].scale;
                    } else if (flags & 0x100) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].rotate;
                    }
                    fx_anim_add(&obj->anims, &e->node, e);
                    e->type = 4;
                    e->time = *a;
                    e->target = &target[j];
                    if (flags & 0x100) {
                        e->vel = 0.017453292f * ((f32 *)p)[j];
                        e->accel = 0.017453292f * ((f32 *)p)[3];
                    } else {
                        e->vel = ((f32 *)p)[j];
                        e->accel = ((f32 *)p)[3];
                    }
                }
            }
            script->value = (s32)last;
        }
        p += 4;
        break;
    }
    case 8: {
        s32 i, end;
        s32 joint, flags, mask;
        f32 *target;
        f32 *vel;
        f32 *acc;
        f32 accel[3];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        p = fxGetOperand(script->regs, (s32 **)&vel, p);
        p = fxGetOperand(script->regs, (s32 **)&acc, p);
        joint = (u16)(p[0] >> 16);
        flags = p[0] & 0xFFFF;
        mask = p[1];
        p += 2;
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((mask & 7) == 7) {
            Vec *out;
            FxAnimVecAccel *last;
            d4_vec_normalize((Vec *)vel, (Vec *)accel);
            fx_vec_scale((Vec *)accel, (Vec *)accel, *acc);
            for (; i < end; i++) {
                FxAnimVecAccel *e = (FxAnimVecAccel *)fl_pop(fxAnimPool);
                if ((last = e) == NULL) {
                    return p;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].translate;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].scale;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].rotate;
                }
                fx_anim_add(&obj->anims, &e->node, e);
                e->type = 5;
                e->time = *a;
                e->target = (Vec *)target;
                if (flags & 0x100) {
                    out = &e->vel;
                    d4_vec_scale(out, (Vec *)vel, 0.017453292f);
                    out = &e->accel;
                    d4_vec_scale(out, (Vec *)accel, 0.017453292f);
                } else {
                    d4_vec_copy(&e->vel, (Vec *)vel);
                    d4_vec_copy(&e->accel, (Vec *)accel);
                }
            }
            script->value = (s32)last;
        } else {
            FxAnimFloatAccel *last;
            FxAnimFloatAccel *e;
            s32 j;
            for (; i < end; i++) {
                for (j = 0; j <= 2; j++) {
                    switch (j) {
                    case 0:
                        if (!(mask & 1)) continue;
                        break;
                    case 1:
                        if (!(mask & 2)) continue;
                        break;
                    case 2:
                        if (!(mask & 4)) continue;
                        break;
                    }
                    e = (FxAnimFloatAccel *)fl_pop(fxAnimPool);
                    if ((last = e) == NULL) {
                        return p;
                    }
                    if (flags & 0x40) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].translate;
                    } else if (flags & 0x80) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].scale;
                    } else if (flags & 0x100) {
                        target = (f32 *)&obj->models[i]->model->joints[joint].rotate;
                    }
                    fx_anim_add(&obj->anims, &e->node, e);
                    e->type = 4;
                    e->time = *a;
                    e->target = &target[j];
                    if (flags & 0x100) {
                        e->vel = 0.017453292f * vel[j];
                        e->accel = 0.017453292f * *acc;
                    } else {
                        e->vel = vel[j];
                        e->accel = *acc;
                    }
                }
            }
            script->value = (s32)last;
        }
        break;
    }
    case 9: {
        FxAnimInt *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = (FxAnimInt *)fl_pop(fxAnimPool);
        if (e == NULL) {
            return p;
        }
        fx_anim_add(&obj->anims, &e->node, e);
        e->type = 1;
        e->time = *a;
        e->target = b;
        e->vel = (*(f32 *)++p - *(f32 *)b) / (f32)e->time;
        script->value = (s32)e;
        break;
    }
    case 10: {
        FxAnimFloat *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = (FxAnimFloat *)fl_pop(fxAnimPool);
        if (e == NULL) {
            return p;
        }
        fx_anim_add(&obj->anims, &e->node, e);
        e->type = 2;
        e->time = *a;
        e->target = (f32 *)b;
        e->vel = (*(f32 *)p - *(f32 *)b) / (f32)e->time;
        script->value = (s32)e;
        p++;
        break;
    }
    case 11: {
        FxAnimIntAccel *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = (FxAnimIntAccel *)fl_pop(fxAnimPool);
        if (e == NULL) {
            return p += 2;
        }
        fx_anim_add(&obj->anims, &e->node, e);
        e->type = 3;
        e->time = *a;
        e->target = b;
        e->vel = p[0];
        e->accel = p[1];
        script->value = (s32)e;
        p += 2;
        break;
    }
    case 12: {
        FxAnimFloatAccel *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = (FxAnimFloatAccel *)fl_pop(fxAnimPool);
        if (e == NULL) {
            return p += 2;
        }
        fx_anim_add(&obj->anims, &e->node, e);
        e->type = 4;
        e->time = *a;
        e->target = (f32 *)b;
        e->vel = ((f32 *)p)[0];
        e->accel = ((f32 *)p)[1];
        script->value = (s32)e;
        p += 2;
        break;
    }
    case 13:
    case 14: {
        s32 joint, index;
        s32 i, end;
        s32 n;
        HSD_DObj *dobj;
        HSD_AObj *aobj;
        FxAnimFloat *last;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *b;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        joint = (u16)(p[0] >> 16);
        index = (u16)p[0];
        for (; i < end; i++) {
            FxAnimFloat *e;
            s32 k;
            Model *model = obj->models[i]->model;
            ModelJoint *part = &model->joints[joint];
            dobj = d4_joint_first_dobj(part);
            for (k = 0; k < index && dobj != NULL; k++) {
                dobj = dobj->next;
            }
            if (dobj == NULL) {
                *(s32 *)1 = 0;
            }
            aobj = dobj->mobj->tobj->aobj;
            e = (FxAnimFloat *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p += 2;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 2;
            e->time = *a;
            if (kind == 13) {
                e->target = &aobj->curr_frame;
            } else {
                e->target = &aobj->framerate;
            }
            e->vel = (((f32 *)p)[1] - *e->target) / (f32)e->time;
        }
        script->value = (s32)last;
        p += 2;
        break;
    }
    case 15: {
        ListNode *node;
        FxAnim *e;
        p = fxGetOperand(script->regs, &a, p);
        for (node = obj->anims.next; (e = node->item) != LIST_END; node = node->next) {
            if ((s32)e == *a) {
                release_entry(e);
                break;
            }
        }
        break;
    }
    case 16: {
        ListNode *node;
        FxAnim *e;
        for (node = obj->anims.next; (e = node->item) != LIST_END; node = node->next) {
            release_entry(e);
        }
        p++;
        break;
    }
    case 17: {
        s32 i, end;
        s32 lo, hi;
        s32 joint;
        FxAnimCircle *last;
        Vec *center;
        f32 *start;
        f32 *stop;
        f32 *accel;
        f32 pos[3];
        f32 delta[3];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = p[0];
        p = fxGetOperand(script->regs, (s32 **)&center, p + 1);
        p = fxGetOperand(script->regs, (s32 **)&start, p);
        p = fxGetOperand(script->regs, (s32 **)&stop, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        lo = (s32)(182.04445f * *start);
        hi = (s32)(182.04445f * *stop);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimCircle *e = (FxAnimCircle *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 7;
            e->time = *a;
            e->target = obj->models[i]->model->joints[joint].mtx;
            d4_vec_copy((Vec *) e->center, center);
            d4_mtx_get_pos(e->target, (Vec *) pos);
            fx_vec_sub((Vec *) e->center, (Vec *) pos, (Vec *) delta);
            e->radius = PSVECMag((Vec *) delta);
            e->angle = mathAtan2(delta[0], delta[2]);
            e->speed = lo + ((hi - lo) * (u16)HSD_Rand()) / 65536;
            if (lo == 0) {
                e->accel = (s32)(182.04445f * *accel);
            } else {
                e->accel = (s32)(182.04445f * (*accel * ((f32)e->speed / (f32)lo)));
            }
        }
        script->value = (s32)last;
        break;
    }
    case 18: {
        s32 i, end, j;
        s32 joint, flags, mask;
        f32 *target;
        FxAnimFloatAccel *last;
        FxAnimFloatAccel *e;
        f32 *min;
        f32 *max;
        f32 *accel;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = (u16)(p[0] >> 16);
        flags = p[0] & 0xFFFF;
        mask = p[1];
        p = fxGetOperand(script->regs, (s32 **)&min, p + 2);
        p = fxGetOperand(script->regs, (s32 **)&max, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            for (j = 0; j <= 2; j++) {
                switch (j) {
                case 0:
                    if (!(mask & 1)) continue;
                    break;
                case 1:
                    if (!(mask & 2)) continue;
                    break;
                case 2:
                    if (!(mask & 4)) continue;
                    break;
                }
                e = (FxAnimFloatAccel *)fl_pop(fxAnimPool);
                if ((last = e) == NULL) {
                    return p;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].translate;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].scale;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->models[i]->model->joints[joint].rotate;
                }
                fx_anim_add(&obj->anims, &e->node, e);
                e->type = 4;
                e->time = *a;
                e->target = &target[j];
                e->vel = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
                if (0.0f == *min) {
                    e->accel = *accel;
                } else {
                    e->accel = *accel * (e->vel / *min);
                }
                if (flags & 0x100) {
                    e->vel = 0.017453292f * e->vel;
                    e->accel = 0.017453292f * e->accel;
                }
            }
        }
        script->value = (s32)last;
        break;
    }
    case 19: {
        s32 i, end;
        s32 joint;
        FxAnimPos *last;
        f32 *min;
        f32 *max;
        f32 *accel;
        f32 dir[3];
        f32 x, y, speed;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = p[0];
        p = fxGetOperand(script->regs, (s32 **)&min, p + 1);
        p = fxGetOperand(script->regs, (s32 **)&max, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p += 4;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 8;
            e->time = *a;
            e->target = obj->models[i]->model->joints[joint].mtx;
            x = ((f32 *)p)[0] + ((((f32 *)p)[1] - ((f32 *)p)[0]) * (f32)(s32)HSD_Rand()) / 65536.0f;
            y = ((f32 *)p)[2] + ((((f32 *)p)[3] - ((f32 *)p)[2]) * (f32)(s32)HSD_Rand()) / 65536.0f;
            vecFromPolarDeg((Vec *) dir, x, y);
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((Vec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((Vec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((Vec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        script->value = (s32)last;
        p += 4;
        break;
    }
    case 20: {
        s32 i, end;
        s32 joint;
        FxAnimPos *last;
        f32 *min;
        f32 *max;
        f32 *accel;
        Vec *axis;
        f32 dir[3];
        f32 speed;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = p[0];
        p = fxGetOperand(script->regs, (s32 **)&min, p + 1);
        p = fxGetOperand(script->regs, (s32 **)&max, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        p = fxGetOperand(script->regs, (s32 **)&axis, p);
        d4_vec_normalize(axis, (Vec *)dir);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 8;
            e->time = *a;
            e->target = obj->models[i]->model->joints[joint].mtx;
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((Vec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((Vec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((Vec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        script->value = (s32)last;
        break;
    }
    case 21: {
        s32 i, end;
        s32 joint;
        FxAnimPos *last;
        f32 *range;
        f32 *min;
        f32 *max;
        f32 *accel;
        Vec *axis;
        f32 mtx[3][4];
        f32 dir[3];
        f32 speed;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = p[0];
        p = fxGetOperand(script->regs, (s32 **)&min, p + 1);
        p = fxGetOperand(script->regs, (s32 **)&max, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        range = (f32 *)fxGetOperand(script->regs, (s32 **)&axis, p);
        mtxFromYDir(mtx[0], (f32 *)axis);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return (u32 *)(range + 2);
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 8;
            e->time = *a;
            e->target = obj->models[i]->model->joints[joint].mtx;
            vecFromPolarDeg((Vec *) dir, range[0] + ((range[1] - range[0]) * (f32)(s32)HSD_Rand()) / 65536.0f,
                        360.0 * (s32)HSD_Rand() / 65536.0);
            PSMTXMultVecSR(mtx, (Vec *) dir, (Vec *) dir);
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((Vec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((Vec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((Vec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        script->value = (s32)last;
        p = (u32 *)(range + 2);
        break;
    }
    case 22: {
        s32 i, end;
        s32 joint;
        FxAnimBounce *last;
        f32 *min;
        f32 *max;
        f32 *accel;
        Vec *axis;
        f32 *offset;
        f32 *floor;
        f32 dir[3];
        f32 speed;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        joint = p[0];
        p = fxGetOperand(script->regs, (s32 **)&min, p + 1);
        p = fxGetOperand(script->regs, (s32 **)&max, p);
        p = fxGetOperand(script->regs, (s32 **)&accel, p);
        p = fxGetOperand(script->regs, (s32 **)&axis, p);
        p = fxGetOperand(script->regs, (s32 **)&offset, p);
        p = fxGetOperand(script->regs, (s32 **)&floor, p);
        d4_vec_normalize(axis, (Vec *)dir);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimBounce *e = (FxAnimBounce *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p + 3;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 9;
            e->time = *a;
            e->target = obj->models[i]->model->joints[joint].mtx;
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((Vec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((Vec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((Vec *)dir, &e->accel, *accel * (speed / *min));
            }
            e->script = script;
            e->offset = *offset;
            e->floor = *floor;
            e->gravity = ((f32 *)p)[0];
            e->bounce = ((f32 *)p)[1];
            if (p[2] != 0) {
                e->pc = (u32 *)((u8 *)&p[2] + p[2]);
            } else {
                e->pc = NULL;
            }
        }
        script->value = (s32)last;
        p += 3;
        break;
    }
    case 23:
    case 24:
    case 25: {
        s32 i, end;
        FxAnimVec *last;
        f32 delta[3];
        s32 *joint;
        Vec *goal;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = *b;
        p = fxGetOperand(script->regs, &joint, p);
        p = fxGetOperand(script->regs, (s32 **)&goal, p);
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(fxAnimPool);
            if ((last = e) == NULL) {
                return p;
            }
            fx_anim_add(&obj->anims, &e->node, e);
            e->type = 0;
            e->time = *a;
            switch (kind) {
            case 23:
                e->target = &obj->models[i]->model->joints[*joint].translate;
                fx_vec_sub(goal, e->target, (Vec *)delta);
                break;
            case 24:
                e->target = &obj->models[i]->model->joints[*joint].scale;
                fx_vec_sub(goal, e->target, (Vec *)delta);
                break;
            case 25:
                e->target = &obj->models[i]->model->joints[*joint].rotate;
                d4_vec_scale((Vec *)delta, goal, 0.017453292f);
                fx_vec_sub((Vec *)delta, e->target, (Vec *)delta);
                break;
            }
            fx_vec_scale((Vec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        script->value = (s32)last;
        break;
    }
    case 26: {
        FxAnimVec *e;
        f32 delta[3];
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = (FxAnimVec *)fl_pop(fxAnimPool);
        if (e == NULL) {
            return p += 3;
        }
        fx_anim_add(&obj->anims, &e->node, e);
        e->type = 0;
        e->time = *a;
        e->target = (Vec *)b;
        fx_vec_sub((Vec *)p, e->target, (Vec *)delta);
        fx_vec_scale((Vec *)delta, &e->vel, 1.0f / (f32)e->time);
        script->value = (s32)e;
        p += 3;
        break;
    }
    }
    return p;
}

u32 *fxOpParticle(FxOwner *obj, FxScript *script, u32 *p) {
    u32 kind = (*p >> 16) & 0xFF;
    HSD_Generator *gp;
    s32 r;
    u32 *a;
    u32 *b;
    u32 *c;
    u32 *d;
    u32 *e;
    u32 *f;
    u32 *g;
    u32 *q;

    switch (kind) {
    case 0:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, (s32 **)&c, p);
        r = (s32) psStartGenerator(*a, *b, *c);
        script->value = r;
        script->cmp = r;
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, (s32 **)&d, p);
        p = fxGetOperand(script->regs, (s32 **)&e, p);
        if (*p == 0) {
            r = (s32) psStartGeneratorJObj(*a, *b, *d, (HSD_JObj *) *e);
            script->value = r;
            script->cmp = r;
        } else {
            r = (s32) psStartGeneratorJObjDelayed(*a, *b, *d, (HSD_JObj *) *e);
            script->value = r;
            script->cmp = r;
        }
        p += 1;
        break;
    case 2:
        q = fxGetOperand(script->regs, (s32 **)&a, p);
        r = (s32) psAddGeneratorAppSRT_begin((HSD_Generator *) *a, (u8)*q);
        script->value = r;
        p = q + 1;
        script->cmp = r;
        break;
    case 3: {
        u8 *cmd;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        gp = (HSD_Generator *) *a;
        cmd = gp->cmdList;
        cmd[0] = 0xE1;
        cmd[1] = *b;
        break;
    }
    case 4: {
        u8 *cmd;
        p = fxGetOperand(script->regs, (s32 **)&a, p);
        gp = (HSD_Generator *) *a;
        cmd = gp->cmdList;
        cmd[0] = 0xE1;
        cmd[1] = gp->cmdList[1] - 0x20;
        break;
    }
    case 5:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        gp = (HSD_Generator *) *a;
        psSetUserFunc(gp, parUserFuncs[*b]);
        break;
    case 6:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        psSetPointJObj(*b, (HSD_JObj *) *a);
        break;
    case 7:
        psClearTargetJObjs();
        p += 1;
        break;
    case 8:
        parKillRange(p[1], p[2]);
        p += 3;
        break;
    case 9:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, (s32 **)&g, p);
        r = (s32) psStartParticle(*a, *b, *g);
        script->value = r;
        script->cmp = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *fxOpHit(FxOwner *obj, FxScript *script, u32 *p) {
    extern f32 colFindDeepest(ColList *); /* called without the second argument, which it ignores */
    s32 *a;
    s32 *b;
    u32 kind;
    s32 n;
    u32 *r;
    u32 flags;
    ColShape *hit;
    Vec *v;
    Vec *w;

    kind = (p[0] >> 16) & 0xFF;
    switch (kind) {
    case 0: {
        s32 i, end;
        s32 joint;
        s32 size;
        r = fxGetOperand(script->regs, &a, p);
        size = (s32)((f32 *)r)[1];
        joint = r[0];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (obj->models[i]->hit == NULL) {
                hit = d8_hit_alloc(fxHitPool);
                if (hit == NULL) {
                    return r + 2;
                }
                d8_hit_clear(hit);
                d8_hit_set(hit, obj->models[i]->model->joints[joint].mtx, size);
                obj->models[i]->hit = hit;
            }
        }
        p = r + 2;
        break;
    }
    case 1:
        r = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        script->cmp = 0;
        script->value = 0;
        if ((hit = obj->models[*b]->hit) == NULL) {
            return r + 5;
        }
        if (colTestShapeList(hit, r[1], r[2], &btlHitWork[r[3]]) != NULL) {
            f32 dist = colFindDeepest(&btlHitWork[r[3]]);
            ColShape *o = sysWork.msgPtrs[1];
            Vec dir;
            Vec pos;
            flags = r[4];
            if (flags != 0 && !(o->flags & flags)) {
                return r + 5;
            }
            v = &dir;
            w = &pos;
            d4_vec_normalize((Vec *)o->pos, (Vec *)a);
            d4_vec_mul((Vec *)a, v, dist);
            d4_mtx_get_pos(hit->mtx, w);
            d4_vec_add(w, v, (Vec *) &sysWork.workVec[0]);
            script->cmp = 1;
            *(f32 *)&script->value = dist;
        }
        p = r + 5;
        break;
    case 2:
        r = fxGetOperand(script->regs, &a, p);
        chrEnableCollision((Chr *) *a, r[0]);
        wallUpdate((void *)*a, r[0]);
        p = r + 1;
        break;
    case 3: {
        s32 *c;
        s32 *d;
        Chr *atk;
        Chr *def;
        u32 invincible;
        u32 guard;
        ColShape *face;
        s32 i;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(script->regs, &c, p);
        p = fxGetOperand(script->regs, &d, p);
        def = (Chr *) *c;
        atk = (Chr *) *d;
        invincible = D8_IS_INVINCIBLE(atk);
        guard = def->attackFlags & 0x1000;
        if (invincible && !guard) {
            return p;
        }
        script->cmp = 0;
        for (i = 0; i < def->hitSetA->count; i++) {
            face = &def->hitSetA->shapes[i];
            if (!(face->flags & 3) && colTestSet(atk->hitSetB, def->hitSetA, face)) {
                Vec mid;
                Vec pos;
                v = &mid;
                d4_vec_middle((Vec *) face->end, (Vec *) face->start, v);
                hitGetCenter(atk->hitSetB, (f32 *)&pos);
                w = &pos;
                d4_vec_middle(w, v, (Vec *)a);
                vecFromAngles((f32 *)b, -(def->enemy->damageDir + 0x4000), -(def->attackAngle + 0x4000));
                script->cmp = 1;
                break;
            }
        }
        break;
    }
    case 4:
    case 5:
        break;
    }
    return p;
}

static inline void d8_vec_sub(Vec *a, Vec *b, Vec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void d8_vec_scale(Vec *in, Vec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void d8_vec_normalize(Vec *in, Vec *out) {
    f32 len = PSVECMag((Vec *) in);
    if (0.0f != len) {
        d8_vec_scale(in, out, 1.0f / len);
    }
}

/* the same tables as in the next file */
static f32 boltImages[8] = { 0.0f, 1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 2.0f, 3.0f };
static f32 boltTexStarts[8] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 boltTexSpeeds[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

u32 *fxOpCamera(FxOwner *obj, FxScript *script, u32 *p) {
    s32 *a;
    s32 *b;
    HSD_CObj *cam;
    u32 kind;

    switch (kind = (u8)(*p >> 16)) {
    case 0:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        cam = camGetCObj(0);
        switch (*b) {
        case 0:
            PSMTXCopy(cam->view_mtx, *(void **)a);
            break;
        case 1:
            PSMTXTranspose(cam->view_mtx, *(void **)a);
            break;
        case 2:
            *a = (s32)cam->view_mtx;
            break;
        }
        break;
    case 1:
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        cam = camGetCObj(0);
        switch (*b) {
        case 0:
            d4_vec_copy((Vec *)a, (Vec *) &cam->eyepos->pos);
            break;
        case 1:
            d4_vec_copy((Vec *)a, (Vec *) &cam->interest->pos);
            break;
        case 2: {
            Vec dir;
            d8_vec_sub((Vec *) &cam->eyepos->pos, (Vec *) &cam->interest->pos, &dir);
            d8_vec_normalize(&dir, (Vec *)a);
            break;
        }
        }
        break;
    case 2:
    case 3: {
        s32 i, end;
        s32 n;
        FxTrail *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            e = fxTrailCreate(NULL, obj->models[i]->model->joints[p[0]].jobj->mtx, p[1], p[2], p[3]);
            if (e != NULL) {
                u32 color = p[4];
                e->color.r = (color >> 24) & 0xFF;
                e->color.g = (color >> 16) & 0xFF;
                e->color.b = (color >> 8) & 0xFF;
                e->color.a = color & 0xFF;
                color = p[5];
                e->edgeColor.r = (color >> 24) & 0xFF;
                e->edgeColor.g = (color >> 16) & 0xFF;
                e->edgeColor.b = (color >> 8) & 0xFF;
                e->edgeColor.a = color & 0xFF;
                e->width = ((f32 *)p)[6];
                e->taper = ((f32 *)p)[7];
                e->fadeTime = p[8];
                e->stop = b;
                if (kind == 3) {
                    e->pos.x = ((f32 *)p)[9];
                    e->pos.y = ((f32 *)p)[10];
                    e->pos.z = ((f32 *)p)[11];
                }
            }
        }
        script->value = (s32)e;
        p += 9;
        if (kind == 3) {
            p += 3;
        }
        break;
    }
    case 4: {
        s32 tex;
        HSD_JObj *jobj;
        FxBolt *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        tex = txgLoad((s32) ("chr/cmn/1100"), 0);
        jobj = obj->models[*a]->model->joints[p[0]].jobj;
        e = fxBoltCreate(0x420001, NULL, (Txg *) tex, jobj->mtx, NULL);
        if (e != NULL) {
            e->image = boltImages[p[1]];
            e->texStart = boltTexStarts[p[1]];
            e->texSpeed = boltTexSpeeds[p[1]];
            e->shots = (s16)p[2];
            e->perShot = (s16)p[3];
            e->param.maxPoints = (s16)p[4];
            e->param.step = p[5];
            e->interval = (s16)p[6];
            e->fadeTime = (s16)p[7];
            e->param.width = ((f32 *)p)[8];
            e->param.length = ((f32 *)p)[9];
            e->bendAngle = ((f32 *)p)[10];
            e->param.branchRate = ((f32 *)p)[11];
        }
        script->value = (s32)e;
        p += 12;
        break;
    }
    case 5: {
        void *e;
        p = fxGetTwoOperands(script, (u32 ***)&a, (u32 **)&b, p);
        e = fxSpriteCreate(p[0], (Txg *)*a, (MtxPtr)*b);
        if (e != NULL) {
            script->value = (s32)e;
        } else {
            script->value = 0;
        }
        p += 1;
        break;
    }
    case 6:
        p = fxGetOperand(script->regs, &a, p);
        HSD_GObjFree((HSD_GObj *) (*(void **)a));
        break;
    case 7:
    case 8:
    case 9:
        break;
    }
    return p;
}
