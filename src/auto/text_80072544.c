/* 0x80072544-0x80076B40. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80013358.h"
#include "auto/text_80013C70.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80017E34.h"
#include "auto/text_80036D40.h"
#include "auto/text_8004A0F4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_80096D34.h"
#include "game/gl_shad.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/jobj.h"
#include "string.h"

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

u32 *scrOpHeap(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 *sp;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        r = heapAlloc((Blk **) mainHeap, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 1:
        p = scrGetOperand(script, thread, &a, p);
        r = (s32) heapAllocEnd((Heap *) mainHeap, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 2:
        p = scrGetOperand(script, thread, &a, p);
        r = heapAlloc((Blk **) mainHeap, heapGetLargestFree((Heap *) mainHeap));
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32) heapRealloc(mainHeap, (void *) *a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 4:
        p = scrGetOperand(script, thread, &a, p);
        if (*a != 0) {
            heapFree((Blk **) mainHeap, (Blk *) *a);
        }
        break;
    case 5:
        sp = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        memcpy((void *)*a, (void *)*b, *sp);
        thread->sp += 1;
        break;
    case 6:
        sp = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        memset((void *)*a, *b, *sp);
        thread->sp += 1;
        break;
    case 7:
        p = scrGetOperand(script, thread, &a, p);
        r = fn_80007D6C(mainHeap, (void *) *a, (s32) p);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;; p++) {
            if ((*p & 0xFF000000) == 0 || (*p & 0xFF0000) == 0 || (*p & 0xFF00) == 0 || (*p & 0xFF) == 0) {
                break;
            }
        }
        p++;
        break;
    case 8:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fn_80007D6C(mainHeap, (void *) *a, (s32) ((u32 *)*b));
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 9:
        heapReport((Heap *) mainHeap);
        p++;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *scrOpFile(Script *script, ScrThread *thread, u32 *p) {
    extern u8 lbl_801FE6B8;
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        r = F_Load((s32)p, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fn_8000BB90((s32)p, *a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 2:
        r = fileLoadAlloc((s32)p);
        thread->result = (s32) r;
        p++;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 3:
        r = fileLoadAllocEnd((s32)p);
        thread->result = (s32) r;
        p++;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        r = F_IsFile((s32)p);
        thread->result = (s32) r;
        p++;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 5:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = F_Load(*b, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 6:
        q = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fn_8000BB90(*q, *a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        thread->sp += 1;
        break;
    case 7:
        p = scrGetOperand(script, thread, &a, p);
        r = fileLoadAlloc(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 8:
        p = scrGetOperand(script, thread, &a, p);
        r = fileLoadAllocEnd(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        r = F_IsFile(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 10:
        q = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        assetMakePath((char *) *a, *b, q[2], q[1], q[0], (char *) &lbl_801FE6B8);
        thread->sp += 3;
        break;
    case 11:
        p = scrGetOperand(script, thread, &a, p);
        aramFileLoad((s32)p, *a);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 12:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        aramFileLoad(*a, *b);
        break;
    case 13:
        p = scrGetOperand(script, thread, &a, p);
        r = aramFileSetCacheFlags(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 14:
        p = scrGetOperand(script, thread, &a, p);
        r = packOpen((void *) ((s32)p), *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 15:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = packOpen((void *) *a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 16:
        p = scrGetOperand(script, thread, &a, p);
        r = packClose(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 17:
        q = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        packMakePath((char *) *a, *b, q[2], q[1], q[0], 0);
        thread->sp += 3;
        break;
    case 18:
        r = fileReqGetCount();
        thread->result = (s32) r;
        p++;
        thread->cond = (s32) r;
        break;
    case 19:
        fileReqFreeAll();
        p++;
        break;
    case 20:
        p = scrGetOperand(script, thread, &a, p);
        r = fileReqLoadAram((s32)p, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 21:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fileReqLoadAram(*a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    }
    return p;
}

GObj_RenderFunc gobjGetGXProc(HSD_GObj *gobj) {
    s32 t = gobj->obj_kind;
    if (t == gobjKindCObj) {
        return camGXProc;
    }
    if (t == gobjKindFog) {
        return fogGXProc;
    }
    if (t == gobjKindJObj) {
        return modelGXProc;
    }
    if (t == gobjKindLObj) {
        return lightGXProc;
    }
    return 0;
}

/* Operands packed in a script command word. */
static inline s32 getCommandArg(u32 *p) {
    return (s8)(*p >> 8);
}


u32 *scrOpGObj(Script *script, ScrThread *thread, u32 *p) {
    extern GObj_RenderFunc gobjGetGXProc(s32, s32);
    s32 *a;
    s32 *b;
    HSD_GObj *r;
    s32 c;
    u32 w;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        r = GObj_Create(*a, (s16)(w >> 16), (s16)w);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        p++;
        break;
    case 1:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        r = gobjCreateFirst(*a, (s16)(w >> 16), (s16)w);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        p++;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = gobjCreateBefore(*a, (HSD_GObj *) *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = gobjCreateAfter(*a, (HSD_GObj *) *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 4:
        p = scrGetOperand(script, thread, &a, p);
        HSD_GObjFree((HSD_GObj *) *a);
        break;
    case 5:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetObj((HSD_GObj *) *a, gobjKindCObj, (void *) *b);
        break;
    case 6:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetObj((HSD_GObj *) *a, gobjKindFog, (void *) *b);
        break;
    case 7:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetObj((HSD_GObj *) *a, gobjKindJObj, (void *) *b);
        break;
    case 8:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetObj((HSD_GObj *) *a, gobjKindLObj, (void *) *b);
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        GObj_SetupGXLinkMax((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(w >> 16)), (s16)w);
        p++;
        break;
    case 10:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        GObj_SetupGXLinkMaxSorted((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(w >> 16)), (s16)w);
        p++;
        break;
    case 11:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetupGXLinkMaxBefore((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(*p >> 16)), (HSD_GObj *) *b);
        p++;
        break;
    case 12:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetupGXLinkMaxAfter((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(*p >> 16)), (HSD_GObj *) *b);
        p++;
        break;
    case 13:
        c = getCommandArg(p);
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        GObj_SetupGXLink((HSD_GObj *) *a, gobjGetGXProc(*a, c), (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 14:
        c = getCommandArg(p);
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        gobjSetupGXLinkFirst((HSD_GObj *) *a, gobjGetGXProc(*a, c), (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 15:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetupGXLinkBefore((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(*p >> 16)), (HSD_GObj *) *b);
        break;
    case 16:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjSetupGXLinkAfter((HSD_GObj *) *a, gobjGetGXProc(*a, (s16)(*p >> 16)), (HSD_GObj *) *b);
        break;
    case 17:
        c = getCommandArg(p);
        p = scrGetOperand(script, thread, &a, p);
        gobjMoveGXLinkMax((HSD_GObj *) *a, c);
        break;
    case 18:
        c = getCommandArg(p);
        p = scrGetOperand(script, thread, &a, p);
        gobjMoveGXLinkMaxFirst((HSD_GObj *) *a, c);
        break;
    case 19:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjMoveGXLinkMaxBefore((HSD_GObj *) *a, (HSD_GObj *) *b);
        break;
    case 20:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjMoveGXLinkMaxAfter((HSD_GObj *) *a, (HSD_GObj *) *b);
        break;
    case 21:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        gobjMoveGXLink((HSD_GObj *) *a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 22:
        p = scrGetOperand(script, thread, &a, p);
        w = *p;
        gobjMoveGXLinkFirst((HSD_GObj *) *a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjMoveGXLinkBefore((HSD_GObj *) *a, (HSD_GObj *) *b);
        break;
    case 24:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        gobjMoveGXLinkAfter((HSD_GObj *) *a, (HSD_GObj *) *b);
        break;
    case 25:
        p = scrGetOperand(script, thread, &a, p);
        gobjRemoveGXLink((HSD_GObj *) *a);
        break;
    case 26:
        p = scrGetOperand(script, thread, &a, p);
        *(u64 *)(*a + 0x20) = *(u64 *)p;
        p += 2;
        break;
    case 30:
        break;
    }
    return p;
}

u32 *scrOpAsset(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        r = (s32)assetLoad((s32) p, *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32)assetLoad(*a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 2:
        assetFreeByFlags(0xFF, 0x10000);
        p++;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = assetFreeByName((s32) p, *a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        q = thread->sp;
        r = assetFreeByName((s32) ((u32 *)*a), *b, *q);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        thread->sp += 1;
        break;
    case 5:
        p = scrGetOperand(script, thread, &a, p);
        r = assetFree((u32 *) *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 6:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = assetFreeByFlags(*a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 7:
        p = scrGetOperand(script, thread, &a, p);
        r = assetSetDefaultFlags(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    }
    return p;
}

/* index = -1 when the model doesn't have that joint */
#define MODEL_CHECK_JOINT(model, index) { \
    if ((model)->jointTable == NULL) { \
        index = -1; \
    } else if (*(model)->jointTable <= 0) { \
        index = -1; \
    } else if (index >= *(model)->jointTable) { \
        index = -1; \
    } \
}

/* a model's animation; jointMap/mirrorMap renumber the joints (flag 4 picks the second) */
/* Opcodes: the result is joint b of model a (its matrix, jobj, dobj), or 0 when the model doesn't have it. */
static inline void opGetJoint(ScrThread *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->cond = task->result = (s32)&model->joints[index];
    } else {
        task->cond = task->result = 0;
    }
}

static inline void opGetJointMtx(ScrThread *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->cond = task->result = (s32) model->joints[index].jobj->mtx;
    } else {
        task->cond = task->result = 0;
    }
}

static inline void opGetJointJObj(ScrThread *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->cond = task->result = (s32)model->joints[index].jobj;
    } else {
        task->cond = task->result = 0;
    }
}

static inline void opGetJointDObj(ScrThread *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->cond = task->result = (s32) model->joints[index].dobj;
    } else {
        task->cond = task->result = 0;
    }
}

/* dst = number, or -1 when the model doesn't have that joint */
#define MODEL_JOINT_INDEX(dst, model, number) { \
    s16 *table_ = (model)->jointTable; \
    if (table_ == NULL) { \
        dst = -1; \
    } else if (*table_ <= 0) { \
        dst = -1; \
    } else if ((number) >= *table_) { \
        dst = -1; \
    } else { \
        dst = (number); \
    } \
}

/* dst = the model's joint number for the animation's */
#define MAP_ANIM_JOINT(dst, anim, number) { \
    s16 *map_; \
    if ((anim)->flags & 4) { \
        map_ = (anim)->mirrorMap; \
    } else { \
        map_ = (anim)->map; \
    } \
    if ((number) < *map_) { \
        dst = map_[(number) + 1]; \
    } else { \
        dst = (number); \
    } \
}

u32 *scrOpModel(Script *script, ScrThread *thread, u32 *p) {
    ScrThread *task = (ScrThread *)thread;
    s32 *a;
    s32 *b;
    s32 *sp;
    u32 w = *p;
    switch ((w >> 16) & 0xFF) {
    case 0:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = task->result = (s32) modelCreate(p, *a, *b | 1);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        sp = task->sp;
        task->cond = task->result = (s32) (modelCreate((void *)*a, *b, *sp | 1));
        task->sp++;
        break;
    case 2:
        p = scrGetOperand(script, task, &a, p);
        task->cond = task->result = assetFree((u32 *) ((Model *)*a)->asset);
        break;
    case 3:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = task->result = assetFreeByFlags(*a | 1, *b);
        break;
    case 4:
        p = scrGetOperand(script, task, &a, p);
        if ((u32)*a != 0) {
            modelFreeTree((Model *) *a);
        }
        break;
    case 5:
        p = scrGetOperand(script, task, &a, p);
        switch ((s8)(w >> 8)) {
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
        break;
    case 6:
        p = scrGetOperand(script, task, &a, p);
        break;
    case 7:
        p = scrGetOperand(script, task, &a, p);
        break;
    case 8:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelCopyPose((Model *) *a, (Model *) *b, (s16)(*p >> 16));
        p++;
        break;
    case 9:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelSetPos((Model *) *a, (f32 *) b);
        break;
    case 10:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelSetAngle((Model *) *a, *b);
        break;
    case 11:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelGetPos((Model *) *a, (f32 *) b);
        break;
    case 12:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        *b = modelGetAngle((Model *) *a);
        break;
    case 13:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelMove((Model *) *a, (f32 *) b);
        break;
    case 14:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelRotate((Model *) *a, *b);
        break;
    case 15:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        opGetJoint(task, a, b);
        break;
    case 16:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        opGetJointMtx(task, a, b);
        break;
    case 17:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        opGetJointJObj(task, a, b);
        break;
    case 18:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        opGetJointDObj(task, a, b);
        break;
    case 19:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        HSD_JObjSetFlagsAll(((Model *)*a)->jobj, *b);
        break;
    case 20:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        HSD_JObjClearFlagsAll(((Model *)*a)->jobj, *b);
        break;
    case 21:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        sp = task->sp;
        task->cond = task->result = (s32) lightCreate((void *)*a, *b, *sp);
        task->sp++;
        break;
    case 22:
        p = scrGetOperand(script, task, &a, p);
        task->cond = task->result = lightCountList(((Model *)*a)->asset->sceneData);
        break;
    case 23:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = task->result = (s32) fogCreate((void *)*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = task->result = camCreate(*a, *b);
        break;
    case 25:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelSetGObjData((void *) *a, (void *) *b);
        break;
    case 26:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        modelHookJoints((Model *) *a, *b);
        break;
    case 27:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        sp = task->sp;
        task->cond = task->result = modelAddChildren(*a, *b, *sp);
        task->sp++;
        break;
    case 28:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = task->result = (s32) modelGetChild((Model *) *a, *b);
        break;
    }
    return p;
}

u32 *scrOpMot(Script *script, ScrThread *thread, u32 *p) {
    ScrThread *task = (ScrThread *)thread;
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    u32 w;
    Model *model;
    s32 op = (*p >> 16) & 0xFF;
    switch (op) {
    case 0:
        p = scrGetOperand(script, task, &a, p);
        w = *p;
        r = (s32) (motCreate((Model *) *a, (s16)(w >> 16), (s16)w));
        task->result = r;
        task->cond = r;
        p++;
        break;
    case 1:
        p = scrGetOperand(script, task, &a, p);
        if ((u32)*a != 0) {
            motFree((Motion *) *a);
        }
        break;
    case 2:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        *a = ((Asset *) assetLoad((s32) p, *b | 2))->motion;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 3:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        q = task->sp;
        *a = ((Asset *) assetLoad(*b, *q | 2))->motion;
        task->sp++;
        break;
    case 4:
        p = scrGetOperand(script, task, &a, p);
        motUpdate((Motion *) *a);
        break;
    case 5:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        r = motStart((Motion *) *a, *b, *(f32 *)p);
        task->result = r;
        task->cond = r;
        p++;
        break;
    case 6:
        p = scrGetOperand(script, task, &a, p);
        if (!(((Motion *)*a)->flags & 2)) {
            p = NULL;
        }
        break;
    case 7:
        p = scrGetOperand(script, task, &a, p);
        motBindTracks((Motion *) *a);
        break;
    case 8:
        p = scrGetOperand(script, task, &a, p);
        motDebugPrint((Motion *) *a);
        break;
    case 9:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        w = p[0];
        motCopy((Motion *) *a, (Motion *) *b, (s16)(w >> 16), (s16)w, (s16)(p[1] >> 16));
        p += 2;
        break;
    case 10:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        task->cond = motExists((Motion *) *a, *b);
        break;
    case 11: {
        Motion *anim;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        joint = *b;
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)&anim->joints[i];
            task->result = r;
            task->cond = r;
        } else {
            task->result = 0;
            task->cond = 0;
        }
        break;
    }
    case 12: {
        Motion *anim;
        f32 time;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        time = (f32)(u32)*b / 60.0f;
        if (!(anim->flags & 2)) {
            if (anim->timeStep >= 0.0f) {
                if (anim->time + anim->timeStep < time - 0.0001f) {
                    p = NULL;
                }
            } else {
                if (anim->time + anim->timeStep > 0.0001f + time) {
                    p = NULL;
                }
            }
        }
        break;
    }
    case 13:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        ((Motion *)*a)->blendEnd = (f32)(u32)*b / 60.0f;
        break;
    case 14:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        q = task->sp;
        r = motStartFrom((Motion *) *a, (Motion *) *b, *q, *(f32 *)p);
        task->result = r;
        task->cond = r;
        p++;
        task->sp++;
        break;
    case 15:
        p = scrGetOperand(script, task, &a, p);
        task->cond = motApplyFlip((Motion *) *a);
        break;
    case 16:
        p = scrGetOperand(script, task, &a, p);
        r = assetFreeByData(*a, 2);
        task->result = r;
        task->cond = r;
        break;
    case 17:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        r = assetFreeByFlags(*a | 2, *b);
        task->result = r;
        task->cond = r;
        break;
    case 18: {
        Motion *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)&anim->joints[i];
            task->result = r;
            task->cond = r;
        } else {
            task->result = 0;
            task->cond = 0;
        }
        break;
    }
    case 19: {
        Motion *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32) anim->joints[i].jobj->mtx;
            task->result = r;
            task->cond = r;
        } else {
            task->result = 0;
            task->cond = 0;
        }
        break;
    }
    case 20: {
        Motion *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)anim->joints[i].jobj;
            task->result = r;
            task->cond = r;
        } else {
            task->result = 0;
            task->cond = 0;
        }
        break;
    }
    case 21: {
        Motion *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(script, task, &a, &b, p);
        anim = (Motion *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32) anim->joints[i].dobj;
            task->result = r;
            task->cond = r;
        } else {
            task->result = 0;
            task->cond = 0;
        }
        break;
    }
    case 22:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        r = motFindBank((Motion *) *a, *b);
        task->result = r;
        task->cond = r;
        break;
    case 23:
        p = scrGetTwoOperands(script, task, &a, &b, p);
        q = task->sp;
        r = motFindBankOf((Motion *) *a, (Motion *) *b, *q);
        task->result = r;
        task->cond = r;
        task->sp++;
        break;
    }
    return p;
}

static inline void *getIdentityMtx(void) {
    return sysWork.identityMtx;
}

/* dst = matrix of the model's joint, the identity matrix for a negative number */
#define MODEL_JOINT_MTX(dst, model, number) { \
    dst = NULL; \
    if ((number) < 0) { \
        dst = getIdentityMtx(); \
    } else { \
        s32 joint_; \
        MODEL_JOINT_INDEX(joint_, model, number); \
        if (joint_ >= 0) { \
            dst = (u8 *) (model)->joints[joint_].jobj->mtx; \
        } \
    } \
}

static inline void setColSphere(ColShape *shape, void *mtx, f32 x, f32 y, f32 z, f32 radius) {
    shape->flags = 4;
    if (0.0f == radius) {
        shape->flags |= 0x400;
    }
    if (x == y == z == 0.0f) {
        shape->flags |= 0x800;
    }
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x;
    shape->start[1] = y;
    shape->start[2] = z;
    shape->radius = radius;
}

static inline void setColCapsule(ColShape *shape, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 r0, f32 r1) {
    shape->flags = 8;
    if (mtx != NULL) {
        shape->mtx = mtx;
        shape->mtx2 = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->radius = r0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
    shape->radius = r1;
}

static inline void setColBox10(ColShape *shape, u32 flags, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    shape->flags = flags | 0x10;
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
}

static inline void setColBox20(ColShape *shape, u32 flags, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    shape->flags = flags | 0x20;
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
}

/* script lengths are in tenths */
#define COL_ARG(p, n) (0.1 * ((f32 *)(p))[n])

u32 *scrOpCol(Script *script, ScrThread *thread, u32 *p) {
    extern f32 colFindDeepest(ColList *); /* used differently here than in its header */
    s32 *a;
    s32 *b;
    s32 *q;
    int n;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        n = (int) colSetCreateIn(*a, &btlHitWork[*b]);
        thread->result = n;
        thread->cond = n;
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        n = (int) colSetCreate(*a, &btlHitWork[*b]);
        thread->result = n;
        thread->cond = n;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        if (*a != 0) {
            colSetFree((ColSet *)  *a, &btlHitWork[*b]);
        }
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        colSetUnlink((ColSet *)  *a, &btlHitWork[*b]);
        break;
    case 4: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColSphere(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 5;
        break;
    }
    case 5: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColCapsule(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6), COL_ARG(p, 7), COL_ARG(p, 8));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 9;
        break;
    }
    case 6: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColBox10(shape, p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 7: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColBox20(shape, p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 8:
        p = scrGetOperand(script, thread, &a, p);
        colSetEnable((ColSet *)  *a, 1);
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        colSetEnable((ColSet *)  *a, 0);
        break;
    case 10: {
        ColSet *set;
        s32 offset;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        set = (ColSet *)*a;
        offset = *b * sizeof(ColShape);
        if (*(u32 *)((u8 *)set->shapes + offset) & 0x3C) {
            *(u32 *)((u8 *)set->shapes + offset) &= ~1;
        }
        break;
    }
    case 11:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        ((ColSet *)*a)->shapes[*b].flags |= 1;
        break;
    case 12:
        q = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        colListDraw(*a, *b, q[1], &btlHitWork[q[0]]);
        thread->sp += 2;
        break;
    case 13:
        q = thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        n = (int) colTestShape((ColSet *) *a, *b, q[2], q[1], &btlHitWork[q[0]]);
        thread->result = n;
        thread->cond = n;
        thread->sp += 3;
        break;
    case 14:
        p = scrGetOperand(script, thread, &a, p);
        *(f32 *)&thread->result = colFindDeepest(&btlHitWork[*a]);
        thread->cond = *(f32 *)&thread->result;
        break;
    case 15:
        p = scrGetOperand(script, thread, &a, p);
        *(f32 *)&thread->result = colSumPush(&btlHitWork[*a]);
        thread->cond = *(f32 *)&thread->result;
        break;
    case 16:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        *(f32 *)&thread->result = colProjectPoint((f32 *) a, &btlHitWork[*b]);
        thread->cond = *(f32 *)&thread->result;
        break;
    case 17:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        *(f32 *)&thread->result = colFindNearest((f32 *) a, &btlHitWork[*b]);
        thread->cond = *(f32 *)&thread->result;
        break;
    case 18:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        colSetBindJoints((ColSet *)  *a, (Model *) *b);
        break;
    case 19: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColSphere(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 5;
        break;
    }
    case 20: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColCapsule(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6), COL_ARG(p, 7), COL_ARG(p, 8));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 9;
        break;
    }
    case 21: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColBox10(shape, 0.1 * (f32)p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 22: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColBox20(shape, 0.1 * (f32)p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        p += 2;
        break;
    case 24:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        p += 2;
        break;
    }
    return p;
}

u32 *scrOpPause(Script *script, ScrThread *thread, u32 *p) {
    extern void padFlush(s32, s32 *);
    s32 *a;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        pauseInit(*a, a);
        break;
    case 1:
        pauseExit();
        p += 1;
        break;
    case 2:
        p = scrGetOperand(script, thread, &a, p);
        r = pauseUpdate((PadInput *) *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 3:
        p = scrGetOperand(script, thread, &a, p);
        pauseHold(*a, a);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        p = scrGetOperand(script, thread, &a, p);
        padFlush(*a, a);
        break;
    case 11:
        p = scrGetOperand(script, thread, &a, p);
        r = (s32) padSetConfig(*a, a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    }
    return p;
}

u32 *scrOpSnd(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 r;
    u32 *q;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        sndRequest(0x203, *a, 0, 0);
        sndRequest(0x200, *a, 0, 0);
        break;
    case 1: p += 1; bgmStop(); break;
    case 2: p += 1; bgmFadeOut(); break;
    case 3: p += 1; bgmPause(); break;
    case 4: p += 1; bgmResume(); break;
    case 5:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        sndRequest(0x300, *a, 0x7f00, *b);
        break;
    case 6:
        p += 1;
        sndRequest(0x303, -1, 0x7f00, 0);
        break;
    case 7:
        p = scrGetOperand(script, thread, &a, p);
        r = bgmRequestStage(*a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 8:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = sndBankLoad(*a, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 9:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = sndBankLoad(*a, *b + 2, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 10:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = sndRequest(0x303, *a, 0x7f00, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 11:
        p += 1;
        sndReverbInit();
        break;
    case 12:
        q = (u32 *)thread->sp;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        sndReverbSetMode(*a, *b, q[1], q[0]);
        thread->sp += 2;
        break;
    case 13: p += 1; sndReverbOff(); break;
    case 14: p += 1; sndBankUnload(); break;
    }
    return p;
}

u32 *scrOpDebugFile(Script *script, ScrThread *thread, u32 *arg2) {
    extern u8 lbl_80185F9C[];
    u32 sp14[64];
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2++;
        strcpy((char *) sp14, (const char *) arg2);
        {
            s32 *p = &SCR_MAIN(script)->unk30;
            if (*p < 0) {
                dbgPanic(lbl_80185F9C);
            } else {
                *p = *p + 1;
            }
        }
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2++;
        *&SCR_MAIN(script)->unk30 = 0;
        break;
    case 2:
        break;
    }
    return arg2;
}

u32 *scrOpTxg(Script *script, ScrThread *thread, u32 *arg2) {
    s32 *sp18;
    s32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(script, thread, &sp18, arg2);
        r = txgLoad((s32) arg2, *sp18 | 8);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = scrGetTwoOperands(script, thread, &sp18, &sp14, arg2);
        r = txgLoad((s32) ((u32 *)*sp18), *sp14 | 8);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    }
    return arg2;
}

u32 *scrOpDbg(Script *script, ScrThread *thread, u32 *p) {
    extern char lbl_801FE6BC;
    extern char lbl_801FE6C0;
    extern char lbl_801FE6C4;
    extern char lbl_801FE6C8;
    s32 *c;
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        switch ((u8)(*p >> 8)) {
        case 0:
            dbgMoveTo((s16)(p[1] >> 16), (s16)p[1]);
            p += 2;
            break;
        case 1:
            if ((u8)*p != 0) {
                dbgSetPos(0, 0, 1);
                p += 1;
            } else {
                dbgSetPos((s16)(p[1] >> 16), (s16)p[1], 0);
                p += 2;
            }
            break;
        }
        break;
    case 1:
        dbgSetColor(p[1] >> 24, p[1] >> 16, p[1] >> 8, p[1]);
        p += 2;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        dbgSetCharSize(*(f32 *)a, *(f32 *)b);
        break;
    case 3:
        switch ((u8)(*p >> 8)) {
        case 0:
            p += 1;
            dbgPrintf((char *)p);
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintf(&lbl_801FE6BC, *c);
            break;
        case 2:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintf(&lbl_801FE6C0, *c);
            break;
        case 3:
            p = scrGetOperand(script, thread, &a, p);
            dbgPrintf(&lbl_801FE6C4, *(f32 *)a);
            break;
        }
        break;
    case 4:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                u32 v = p[1];
                p += 2;
                dbgPrintfColor(v, (char *)p);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintfColor(*p, &lbl_801FE6C8, *c);
            p++;
            break;
        case 2:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintfColor(*p, &lbl_801FE6C0, *c);
            p++;
            break;
        case 3:
            p = scrGetOperand(script, thread, &a, p);
            dbgPrintfColor(*p, &lbl_801FE6C4, *(f32 *)a);
            p++;
            break;
        }
        break;
    case 5:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[1];
                f32 y = ((f32 *)p)[2];
                p += 3;
                dbgPrintfSize((char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintfSize(&lbl_801FE6C8, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 2:
            p = scrGetOperand(script, thread, &c, p);
            dbgPrintfSize(&lbl_801FE6C0, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 3:
            p = scrGetOperand(script, thread, &a, p);
            dbgPrintfSize(&lbl_801FE6C4, ((f32 *)p)[0], ((f32 *)p)[1], *(f32 *)a);
            p += 2;
            break;
        }
        break;
    case 6:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[2];
                f32 y = ((f32 *)p)[3];
                s32 v = p[1];
                p += 4;
                dbgPrintfColorSize(v, (char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            {
                f32 x, y;
                p = scrGetOperand(script, thread, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C8, x, y, *c);
                p += 3;
            }
            break;
        case 2:
            {
                f32 x, y;
                p = scrGetOperand(script, thread, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C0, x, y, *c);
                p += 3;
            }
            break;
        case 3:
            {
                f32 x, y;
                p = scrGetOperand(script, thread, &a, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C4, x, y, *(f32 *)a);
                p += 3;
            }
            break;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    return p;
}

u32 *scrOpLight(Script *script, ScrThread *thread, u32 *p) {
    extern void *lightGetNth();
    s32 *a;
    s32 *b;
    s32 r;
    s32 w;
    HSD_LObj *lobj;
    s32 *t;
    LightSlot *slot;
    f32 v[3];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        r = (s32)fogLoad(p, *a | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32)fogLoad((void *)*a, *b | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 2:
        p = scrGetOperand(script, thread, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = fogFreeAll();
            thread->result = (s32) r;
            thread->cond = (s32) r;
        } else {
            r = fn_80013AC4(r);
            thread->result = (s32) r;
            thread->cond = (s32) r;
        }
        break;
    case 20:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32)lightLoad(p, *a, *b | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 21:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        r = (s32)lightLoad((void *)*a, *b, *t | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        thread->sp += 1;
        break;
    case 22:
        p = scrGetOperand(script, thread, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = lightFreeAll();
            thread->result = (s32) r;
            thread->cond = (s32) r;
        } else {
            r = fn_80013564(r);
            thread->result = (s32) r;
            thread->cond = (s32) r;
        }
        break;
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        w = *a;
        lobj = lightCreateAmbient(0, 0);
        r = (s32)fightLightSet((LightSet *)w, lobj, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 24:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        w = *a;
        lobj = lightCreateInfinite(0, 0);
        r = (s32)fightLightSet((LightSet *)w, lobj, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 25:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        w = *a;
        lobj = lightCreatePoint(0, 0);
        r = (s32)fightLightSet((LightSet *)w, lobj, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 26:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        w = *a;
        lobj = lightCreateSpot(0, 0);
        r = (s32)fightLightSet((LightSet *)w, lobj, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 27:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        w = *a;
        r = (s32)fightLightSet((LightSet *)w, NULL, *b, 0);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 28:
        p = scrGetOperand(script, thread, &a, p);
        slot = (LightSlot *)*a;
        v[0] = 0.1 * slot->pos[0];
        v[1] = 0.1 * slot->pos[1];
        v[0] = 0.1 * slot->pos[2];
        HSD_LObjSetPosition(slot->lobj, (Vec *)v);
        break;
    case 29:
        p = scrGetOperand(script, thread, &a, p);
        HSD_LObjSetDistAttn(((LightSlot *)*a)->lobj, 0.1 * ((f32 *)p)[0], ((f32 *)p)[1], GX_DA_STEEP);
        p += 2;
        break;
    case 40:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelAddShadow((Model *) *a, (HSD_LObj *) *b, (s16)(*p >> 16), (s16)*p);
        p++;
        break;
    case 41:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelUpdateShadows((Model *) *a, *b);
        break;
    case 42:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32)lightGetNth(*a, *b);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 43:
        p = scrGetOperand(script, thread, &a, p);
        modelEnableShadow((Model *) *a);
        break;
    case 44:
        p = scrGetOperand(script, thread, &a, p);
        modelDisableShadow((Model *) *a);
        break;
    case 45:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelEnableJointShadow((Model *) *a, *b);
        break;
    case 46:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelDisableJointShadow((Model *) *a, *b);
        break;
    case 47:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelEnablePartShadow((Model *) *a, *b);
        break;
    case 48:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelDisablePartShadow((Model *) *a, *b);
        break;
    case 49:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        modelSetShadowActive((Model *) *a, *b);
        break;
    }
    return p;
}

u32 *scrOpCam(Script *script, ScrThread *thread, u32 *arg2) {
    u32 *sp18;
    u32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(script, thread, (void *)&sp18, arg2);
        r = camLoad((u32)arg2, *sp18 | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = scrGetTwoOperands(script, thread, (s32 **) &sp18, (s32 **) &sp14, arg2);
        r = camLoad(*sp18, *sp14 | 1);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 2:
        arg2 = scrGetOperand(script, thread, (void *)&sp18, arg2);
        if (*sp18 == 0) {
            r = camFreeAll(*sp18);
            thread->result = (s32) r;
            thread->cond = (s32) r;
        } else {
            r = fn_80013258(*sp18);
            thread->result = (s32) r;
            thread->cond = (s32) r;
        }
        break;
    }
    return arg2;
}

u32 *scrOpAnim(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    f32 *c;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        q = thread->sp;
        r = modelAddAnim(*a, *b, *q);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        thread->sp += 1;
        break;
    case 1:
        p = scrGetOperand(script, thread, &a, p);
        r = modelCountAnims((void *) *a);
        thread->result = (s32) r;
        thread->cond = (s32) r;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, (s32 **) &c, p);
        modelReqAnim((void *) *a, *c);
        break;
    }
    return p;
}
