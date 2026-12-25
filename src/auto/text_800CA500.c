/* 0x800CA500-0x800D8D78. Original file name unknown; boundaries from constant pools. */
#include "common.h"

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

extern f32 PSVECMag(void *);
extern u32 HSD_Rand();

#define EI(o) (*(s32 *)((char *)e + (o)))

#define EF(o) (*(f32 *)((char *)e + (o)))

#define EP(o) (*(void **)((char *)e + (o)))

extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct D7DE4Obj { u8 pad0[0x20]; u8 *f20; } D7DE4Obj;

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);

static inline void push_free(s32 **head, s32 *n) {
    *--n = (s32) *head;
    *head = n;
}

/* state of one effect script; names are a GUESS from fxOpFlow */
typedef struct FxScript {
    s32 regs[16];
    u32 *loopStart;
    s32 loopCount;
    s32 repeat;
    u8 pad4C[4];
    u32 *pc;
    u8 pad54[4];
    s32 cmp;
    s32 value;
    s32 wait;
    u32 *handler;
} FxScript;
typedef struct FxLink { u8 pad00[0x2C]; s32 gobj; } FxLink;
typedef struct FxModel { s32 unk0; FxLink *link; s32 unk8; s32 unkC; } FxModel;
typedef struct FxList { s32 unk0; struct FxList *next; struct FxList *prev; } FxList;
typedef struct FxOwner {
    s32 unk0;
    s32 state;
    s32 unk8;
    s32 unkC;
    FxScript *scripts[8];
    s32 scriptCount;
    FxModel *models[8];
    s32 modelCount;
    FxList list58;
    FxList list64;
} FxOwner;
/* model record of a joint tree, 0xB4 bytes; the tree has them at 0x38, count at 0x34 */
typedef struct FxMaterial { u8 ambient[4]; u8 diffuse[4]; u8 specular[4]; f32 alpha; f32 shininess; } FxMaterial;
typedef struct FxRgba { u8 r; u8 g; u8 b; u8 a; } FxRgba;
/* head of HSD_AObj */
typedef struct FxAobj { u32 flags; f32 curr_frame; f32 rewind_frame; f32 end_frame; f32 framerate; } FxAobj;
typedef struct FxTobj { u8 pad00[0x64]; FxAobj *aobj; } FxTobj;
typedef struct FxMobj { u8 pad0[8]; FxTobj *tobj; FxMaterial *mat; u8 *pe; FxAobj *aobj; } FxMobj;
typedef struct FxDobj { u32 unk0; struct FxDobj *next; FxMobj *mobj; } FxDobj;
typedef struct FxJobj { u8 pad00[0x44]; f32 mtx[3][4]; u8 pad74[8]; FxAobj *aobj; } FxJobj;
typedef struct FxPart { u32 unk0; u8 mtx04[0x40]; u8 pad44[0x30]; u8 mtx74[0x30]; u8 padA4[4]; FxJobj *jobj; u8 padAC[4]; FxDobj *dobj; } FxPart;
typedef struct FxTree { u32 flags; u8 pad04[0x28]; u8 *gobj; u8 pad30[4]; s32 partCount; FxPart *parts; } FxTree;
/* material shared by several objects; remembers the materials it replaced (0xA4 bytes) */
typedef struct FxSharedMat {
    FxMaterial mat;
    FxMaterial **slots[16];
    FxMaterial *saved[16];
    s32 count;
    FxList node;
} FxSharedMat;
/* the fighter an effect belongs to: its model and the table that maps joint numbers */
typedef struct FxJointTable { u32 flags; u8 pad04[0x20]; s16 *unk24; s16 *unk28; } FxJointTable;
typedef struct FxTarget { u8 pad000[0x108]; FxTree *model; FxJointTable *joints; } FxTarget;

static inline void fx_release_trees(FxTree **trees, s32 count) {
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

/* the part of HSD_CObj used by the camera dump in fxOpDebug */
typedef struct FxCObj { u8 pad00[0x54]; f32 view_mtx[3][4]; } FxCObj;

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

extern void PSMTXRotTrig(f32 (*m)[4], char axis, f32 sinA, f32 cosA);
extern f32 lbl_80201404;

/* sine table lookup, lbl_80201404 = 65536 / 360 */
#define FX_SIN(angle) (lbl_801FF46C[(((angle) + 2) >> 2) & 0x3FFF])
#define FX_COS(angle) (lbl_801FF46C[((((angle) + 2) >> 2) + 0x1000) & 0x3FFF])

extern f32 *lbl_801FF46C;
static inline void fx_mtx_rot(f32 deg, f32 (*m)[4], char axis) {
    s32 angle = lbl_80201404 * deg;
    PSMTXRotTrig(m, axis, FX_SIN(angle), FX_COS(angle));
}

/* default part matrix, followed by the opcode handlers (indexed by the top byte of an op) */
typedef struct FxTables { f32 mtx[4][4]; FxOp ops[18]; } FxTables;



extern s32 colTestSet(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern char lbl_801AA480[];
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern u32 lbl_801A8C34[];
extern f32 *lbl_801FF46C;
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void PSMTXCopy(void *, void *);
s32 mathAtan2(f32 x, f32 y);
void vecFromAngles(f32 *out, s32 x, s32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
s32 *taskCreateFromPool(s32 arg0, s32 arg1, AllocNode **arg2);
void taskRun(void *arg0);
s32 taskReply(void);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void taskDelete();
void dbgMoveTo(s32 arg0, s32 arg1);
s32 dbgPrintf(const char *fmt, ...);
s32 *modelGetChild(s32 *arg0, s32 arg1);
extern void PSMTXCopy(void *dst, void *src);
void modelGXProc(void *arg0, u32 arg1);
void PSMTXIdentity(void *);
f32 colFindDeepest(LstHead *arg0, void *arg1);
void *colTestShapeList(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3);
s32 colTestSet(void *list_, s32 arg1, s32 *a2);
void *memcpy(void *, const void *, unsigned long);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
extern u8 lbl_801A8C74[];
extern void *memset(void *, int, u32);
void hitGetCenter(u8 *arg0, f32 *arg1);
void chrEnableCollision(u8 *arg0, s32 arg1);
void wallUpdate(void *a_, s32 arg1);
extern f32 PSVECMag(void *);
extern void wallUpdate(void *, s32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 camGetCObj();
s32 camGetCObj();
extern u8 lbl_801AA0EC[];
extern void modelGXProc(void *, u32);
extern void mtxFromYDir(f32 *, f32 *);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void taskDelete();
extern void PSMTXMultVec(void *, f32 *, f32 *);
void taskRun();
void taskRun(void);
extern char lbl_801AA480[];
void mtxFromYDir(f32 *arg0, f32 *arg1);
void mtxFromAxisDir(f32 *arg0, s32 arg1, f32 *arg2);
s32 modelGetMappedJointMtx(void *arg0, F7Src *arg1, s32 arg2);
extern void psStartParticle(s32, s32, s32);
void parKillRange(u32 lo, u32 hi);
u8 *fxCreateModels(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void *taskCreateFromPool(s32, void *, s32);
    extern void taskDelete(void *);
    extern FxTree *modelGetChild(s32, s32);
    extern void PSMTXIdentity();
    extern void *memset(void *, int, u32);
    extern void *memcpy(void *, const void *, u32);
    extern char fxTask[];
    extern char lbl_8019A940[];
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern s32 lbl_801FF874;
    FxTree *trees[8];
    FxOwner *obj;
    s32 i;
    s32 j;
    s32 list;

    if (arg2 > 8) return 0;
    if (arg3 > 8) return 0;
    for (i = 0; i < arg3; i++) {
        if ((trees[i] = modelGetChild(arg0, -1)) == 0) {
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
    list = lbl_801FF874;
    obj = taskCreateFromPool(arg4, fxTask, list);
    if (obj == 0) {
        fx_release_trees(trees, arg3);
        return 0;
    }
    memset(obj, 0, 0x70);
    for (i = 0; i < arg2 + 1; i++) {
        if ((obj->scripts[i] = (FxScript *)fl_pop(lbl_801FF848)) == 0) goto fail;
        memset(obj->scripts[i], 0, 0x70);
        *(FxOwner **)obj->scripts[i]->pad54 = obj;
        obj->scriptCount++;
    }
    obj->scripts[0]->pc = arg1;
    for (i = 0; i < arg3; i++) {
        if ((obj->models[i] = (FxModel *)fl_pop(lbl_801FF844)) == 0) goto fail;
        obj->modelCount++;
        obj->models[i]->unk0 = 1;
        obj->models[i]->link = (FxLink *)trees[i];
        obj->models[i]->unk8 = arg0;
        obj->models[i]->unkC = 0;
        for (j = 0; j < trees[0]->partCount; j++) {
            memcpy(trees[i]->parts[j].mtx04, lbl_8019A940, 0x40);
            PSMTXIdentity(trees[i]->parts[j].mtx74);
        }
    }
    obj->unk0 = 0;
    obj->state = 0;
    obj->list58.unk0 = 1;
    obj->list58.next = &obj->list58;
    obj->list58.prev = &obj->list58;
    obj->list64.unk0 = 1;
    obj->list64.next = &obj->list64;
    obj->list64.prev = &obj->list64;
    return (u8 *)obj;
fail:
    for (i = 0; i < obj->scriptCount; i++) {
        fl_push(lbl_801FF848, (s32 *)obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        fl_push(lbl_801FF844, (s32 *)obj->models[i]);
    }
    fx_release_trees(trees, arg3);
    taskDelete(obj);
    return 0;
}

extern s32 fxTask(u8 *arg0, u32 arg1);
u8 *fxCreate(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern s32 lbl_801FF874;
    extern void *taskCreateFromPool(s32, void *, s32);
    extern void *memset(void *, s32, u32);
    extern void taskDelete(void *);
    s32 i;
    FxOwner *obj;

    if (arg1 > 8) return 0;
    if (arg2 > 8) return 0;
    obj = taskCreateFromPool(arg3, (void *)fxTask, lbl_801FF874);
    if (obj == 0) return 0;
    memset(obj, 0, 0x70);
    for (i = 0; i < arg1 + 1; i++) {
        if ((obj->scripts[i] = (FxScript *)fl_pop(lbl_801FF848)) == 0) goto fail;
        memset(obj->scripts[i], 0, 0x70);
        *(FxOwner **)obj->scripts[i]->pad54 = obj;
        obj->scriptCount++;
    }
    obj->scripts[0]->pc = arg0;
    for (i = 0; i < arg2; i++) {
        if ((obj->models[i] = (FxModel *)fl_pop(lbl_801FF844)) == 0) goto fail;
        obj->modelCount++;
        obj->models[i]->unk0 = 0;
        obj->models[i]->unkC = 0;
    }
    obj->unk0 = 0;
    obj->state = 0;
    obj->list58.unk0 = 1;
    obj->list58.next = &obj->list58;
    obj->list58.prev = &obj->list58;
    obj->list64.unk0 = 1;
    obj->list64.next = &obj->list64;
    obj->list64.prev = &obj->list64;
    return (u8 *)obj;
fail:
    for (i = 0; i < obj->scriptCount; i++) {
        fl_push(lbl_801FF848, (s32 *)obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        fl_push(lbl_801FF844, (s32 *)obj->models[i]);
    }
    taskDelete(obj);
    return 0;
}

s32 fxSetModel(FxOwner *obj, s32 arg1, u32 arg2) {
    extern char lbl_8019A940[];
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern FxTree *modelGetChild(s32, s32);
    extern void *memcpy(void *, const void *, u32);
    extern void PSMTXIdentity();
    extern void taskDelete(void *);
    FxTree *tree;
    s32 i;

    if (arg2 >= obj->modelCount) {
        return 0;
    }
    tree = modelGetChild(arg1, -1);
    if (tree != 0) {
        obj->models[arg2]->unk0 = 1;
        obj->models[arg2]->link = (FxLink *)tree;
        obj->models[arg2]->unk8 = arg1;
        for (i = 0; i < tree->partCount; i++) {
            memcpy(tree->parts[i].mtx04, lbl_8019A940, 0x40);
            PSMTXIdentity(tree->parts[i].mtx74);
        }
        tree->flags &= 0x10001;
        tree->flags |= 0x20000;
        tree->flags &= ~1;
        return 1;
    }
    for (i = 0; i < obj->scriptCount; i++) {
        fx_pool_free(lbl_801FF848, obj->scripts[i]);
    }
    for (i = 0; i < obj->modelCount; i++) {
        if (obj->models[i]->unk0 != 0) {
            ((FxTree *)obj->models[i]->link)->flags &= 0xFFFDFFFF;
            ((FxTree *)obj->models[i]->link)->flags |= 1;
        }
        fx_pool_free(lbl_801FF844, obj->models[i]);
    }
    taskDelete(obj);
    return 0;
}

void fxCopyMaterials(FxOwner *obj) {
    s32 i;
    s32 j;
    for (i = 0; i < obj->modelCount; i++) {
        if (obj->models[i] != 0) {
            s32 flags = obj->models[i]->unk0;
            if (flags & 3) {
                for (j = ((FxTree *)obj->models[i]->unk8)->partCount - 1; j >= 0; j--) {
                    FxDobj *src = ((FxTree *)obj->models[i]->unk8)->parts[j].dobj;
                    FxDobj *dst = ((FxTree *)obj->models[i]->link)->parts[j].dobj;
                    FxDobj *d;
                    if (flags & 1) {
                        for (d = dst; d != 0; d = d->next) {
                            memcpy(d->mobj->mat, src->mobj->mat, sizeof(FxMaterial));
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
            if (((FxTree *)obj->models[i]->link)->gobj[3] != 0xFF) {
                gobjRemoveGXLink();
            }
            ((FxTree *)obj->models[i]->link)->flags &= 0xFFFDFFFF;
            ((FxTree *)obj->models[i]->link)->flags |= 1;
        }
    }
}

extern s32 **lbl_801FF834;
extern s32 **lbl_801FF83C;
extern s32 **lbl_801FF844;
extern s32 **lbl_801FF848;
void fxFree(s32 *arg0) {
    s32 **p;
    s32 *m;
    s32 i;
    s32 j;

    p = (s32 **) arg0[0x60 / 4];
    while ((u32) *p != 1U) {
        push_free(lbl_801FF83C, *p);
        p = (s32 **) p[2];
    }
    for (i = 0; i < arg0[0x30 / 4]; i++) {
        push_free(lbl_801FF848, (s32 *) arg0[0x10 / 4 + i]);
    }
    for (j = 0; j < arg0[0x54 / 4]; j++) {
        push_free(lbl_801FF844, (s32 *) arg0[0x34 / 4 + j]);
        m = ((s32 **) arg0[0x34 / 4 + j])[0xc / 4];
        if (m != 0) {
            push_free(lbl_801FF834, m);
        }
    }
    taskDelete();
}

typedef struct FxVec { f32 x, y, z; } FxVec;
typedef struct FxColor { f32 r, g, b, a; } FxColor;

/* per-frame animations of an effect, one struct per entry type */
typedef struct FxAnimVec { s32 head[4]; FxVec vel; FxVec *target; s32 time; } FxAnimVec;
typedef struct FxAnimInt { s32 head[4]; s32 vel; s32 *target; s32 time; } FxAnimInt;
typedef struct FxAnimFloat { s32 head[4]; f32 vel; f32 *target; s32 time; } FxAnimFloat;
typedef struct FxAnimIntAccel { s32 head[4]; s32 vel; s32 accel; s32 *target; s32 time; } FxAnimIntAccel;
typedef struct FxAnimFloatAccel { s32 head[4]; f32 vel; f32 accel; f32 *target; s32 time; } FxAnimFloatAccel;
typedef struct FxAnimVecAccel { s32 head[4]; FxVec vel; FxVec accel; FxVec *target; s32 time; } FxAnimVecAccel;
typedef struct FxAnimColor { s32 head[4]; FxColor cur; FxColor vel; u8 *target; s32 time; } FxAnimColor;
typedef struct FxAnimCircle {
    s32 head[4]; FxVec center; f32 radius; s32 angle; s32 speed; s32 accel; f32 (*target)[4]; s32 time;
} FxAnimCircle;
typedef struct FxAnimPos { s32 head[4]; FxVec vel; FxVec accel; f32 (*target)[4]; s32 time; } FxAnimPos;
typedef struct FxAnimBounce {
    s32 head[4]; FxScript *script; u32 *pc; f32 offset; f32 floor; f32 gravity; f32 bounce;
    FxVec vel; FxVec accel; f32 (*target)[4]; s32 time;
} FxAnimBounce;

static inline void fx_vec_add(FxVec *dst, FxVec *src) {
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

static inline void fx_mtx_add_pos(f32 (*m)[4], FxVec *v) {
    m[0][3] += v->x;
    m[1][3] += v->y;
    m[2][3] += v->z;
}

/* unlink a finished entry from its list and give it back to the free list */
static inline void release_entry(s32 *e) {
    s32 **prev = (s32 **) e[2];
    s32 **next = (s32 **) e[3];
    s32 **head;
    prev[2] = (s32 *) next;
    next[1] = (s32 *) prev;
    head = lbl_801FF83C;
    push_free(head, e);
}

struct D4Obj;
u32 *fxOpFlow(FxOwner *a, FxScript *b, u32 *p);
u32 *fxOpDebug(void *a, void *ctx, u32 *p);
u32 *fxOpCreate(FxOwner *a, FxScript *b, u32 *p);
u32 *fxOpInt(void *unused, u8 *a1, u32 *p);
u32 *fxOpShort(void *unused, u8 *a1, u32 *p);
u32 *fxOpChar(void *a0, u8 *a1, u32 *p);
u32 *fxOpFloat(void *unused, s32 *ctx, u32 *ip);
u32 *fxOpPointer(void *unused, void *ctx, u32 *p);
u32 *fxOpVec(void *unused, void *ctx, u32 *p);
u32 *fxOpMtx(void *unused, void *ctx, u32 *p);
u32 *fxOpModel(FxOwner *obj, FxScript *ctx, u32 *p);
u32 *fxOpPart(struct D4Obj *obj, s32 *ctx, u32 *p);
u32 *fxOpPartAxis(u8 *arg0, u8 *arg1, u32 *arg2);
u32 *fxOpAnim(struct D4Obj *obj, u8 *arg1, u32 *arg2);
u32 *fxOpParticle(u8 *arg0, u8 *ctx, u32 *p);
u32 *fxOpHit(u8 *arg0, u8 *arg1, u32 *arg2);
u32 *fxOpCamera(struct D4Obj *obj, u8 *arg1, u32 *arg2);

FxTables lbl_8019A940 = {
    {
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 1.0f, 1.0f, 1.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        (FxOp)fxOpFlow, (FxOp)fxOpDebug, (FxOp)fxOpCreate, (FxOp)fxOpInt,
        (FxOp)fxOpShort, (FxOp)fxOpChar, (FxOp)fxOpFloat, (FxOp)fxOpPointer,
        (FxOp)fxOpVec, (FxOp)fxOpMtx, (FxOp)fxOpModel, (FxOp)fxOpPart,
        (FxOp)fxOpPartAxis, (FxOp)fxOpAnim, (FxOp)fxOpParticle, (FxOp)fxOpHit,
        (FxOp)fxOpCamera,
    },
};
extern char lbl_8019A980[];
void fxRunAnims(void *arg0)
{
    s32 *e;
    s32 *node;
    for (node = *(s32 **)((char *)arg0 + 8); (e = (s32 *)node[0]) != (s32 *)1; node = (s32 *)node[2]) {
        switch (*(s16 *)e) {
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
            a->target[0][3] = a->radius * lbl_801FF46C[(((a->angle + 2) >> 2) + 0x1000) & 0x3FFF] + a->center.x;
            a->target[2][3] = a->radius * *(f32 *)((char *)lbl_801FF46C + ((a->angle + 2) & 0xFFFC)) + a->center.z;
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
                    while ((pc = (*(FxOp *)(lbl_8019A980 + (*pc >> 22 & 0x3FC)))(*(FxOwner **)a->script->pad54, a->script, pc)) != NULL) {
                    }
                }
            }
            if (--a->time == 0) release_entry(e);
            break;
        }
        }
    }
}

extern void fxRunAnims(void *);
typedef u32 *(*Op17)(void *, void *, void *);
s32 fxTask(u8 *arg0, u32 arg1) {
    extern FxTables lbl_8019A940;
    FxTables *tbl = &lbl_8019A940;
    FxOwner *obj = (FxOwner *)arg0;
    FxScript *script;
    u32 *pc;
    s32 i;

    if (arg1 != 0) {
        if (arg1 & 1) {
            obj->state = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            s32 *g = (s32 *)(lbl_801A8D78 + 0x58);
            if (*g == 0x3E9 && !(obj->unk0 & 2)) {
                obj->state = 0xF0;
                return 1;
            }
            if (*(s32 *)(lbl_801A8D78 + 0x54) == obj->unkC) {
                for (i = 0; i < obj->scriptCount; i++) {
                    script = obj->scripts[i];
                    if (*g == *(s32 *)((u8 *)script + 0x68)) {
                        script->pc = *(u32 **)script->pad4C;
                        *(s32 *)((u8 *)script + 0x68) = 0;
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
        if (lbl_801AA1F8[0] == 0) {
            fxRunAnims(&obj->list58);
        }
        for (i = 0; i < obj->scriptCount; i++) {
            script = obj->scripts[i];
            if (lbl_801AA1F8[0] == 0) {
                if (script->wait == 0 || (script->wait >= 0 && (script->wait--, script->wait == 0))) {
                    if ((pc = script->pc) != NULL) {
                        while (1) {
                            pc = (*(FxOp *)((u8 *)tbl->ops + (*pc >> 22 & 0x3FC)))(obj, script, pc);
                            if (pc == NULL) break;
                            script->pc = pc;
                        }
                    }
                }
            }
            if ((pc = script->handler) != NULL) {
                while ((pc = (*(FxOp *)((u8 *)tbl->ops + (*pc >> 22 & 0x3FC)))(obj, script, pc)) != NULL) {
                }
            }
        }
        if (obj->state == 1) break;
    case 0xF0:
        if (!(obj->unk0 & 1)) {
            fxCopyMaterials(obj);
        }
    case 0xF1:
        for (i = 0; i < obj->scriptCount; i++) {
            script = obj->scripts[i];
            if ((pc = *(u32 **)((u8 *)script + 0x6C)) != NULL) {
                while ((pc = (*(FxOp *)((u8 *)tbl->ops + (*pc >> 22 & 0x3FC)))(obj, script, pc)) != NULL) {
                }
            }
        }
        fxFree((s32 *)obj);
        break;
    }
    return 0;
}

void fxGetGlobal(s32 c, s32 *out) {
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801AA0EC[];
    switch (c) {
    case 0x1D: *out = (s32)lbl_801A8D78; break;
    case 0x1E: *out = (s32)lbl_801A8C74; break;
    case 0x1F: *out = (s32)lbl_801A8C34; break;
    case 0x20: *out = (s32)lbl_801AA0EC; break;
    case 0x21: *out = (s32)lbl_801AA12C; break;
    case 0x22: *out = (s32)lbl_801AA188; break;
    case 0x23: *out = (s32)lbl_801AA1F8; break;
    case 0x24: *out = (s32)&lbl_801AAFF8; break;
    }
}

extern f64 lbl_802013E0;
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
        *(f32 *)(lbl_801A8D78 + 0x780) = lbl_802013E0 * *(f32 *)(p + 1);
        p += 2;
        *out = (s32 *)(lbl_801A8D78 + 0x780);
    }
    return p;
}

u32 *fxGetTwoOperands(void *arg0, u32 ***o1, u32 **o2, u32 *p) {
    s32 t = (*p >> 8) & 0xFF;
    int op = t;
    if (t < 0x1C) {
        *(s32 **)o1 = (s32 *)((u8 *)arg0 + op * 4);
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
            *(s32 *)o1 = p[1] + ((s32 *)arg0)[p[2]];
            p += 3;
        } else if (p[2] < 0x25) {
            fxGetGlobal(p[2], (s32 *)o1);
            *(s32 *)o1 = p[1] + *(s32 *)o1;
            p += 3;
        } else {
            u32 *q = p;
            p = fxGetOperand((s32 *)arg0, (s32 **)o1, p + 2);
            *(s32 *)o1 = q[1] + **(s32 **)o1;
        }
        op = *p >> 24;
    } else if (op == 0x28) {
        *(f32 *)(lbl_801A8D78 + 0x780) = lbl_802013E0 * *(f32 *)(p + 1);
        p += 2;
        *(s32 **)o1 = (s32 *)(lbl_801A8D78 + 0x780);
        op = *p >> 24;
    }
    if (op < 0x1C) {
        *(s32 **)o2 = (s32 *)((u8 *)arg0 + op * 4);
        p += 1;
    } else if (op < 0x25) {
        fxGetGlobal(op, (s32 *)o2);
        p += 1;
    } else if (op == 0x26) {
        *(s32 **)o2 = (s32 *)(p + 1);
        p += 2;
    } else if (op == 0x27) {
        if (p[2] < 0x1C) {
            *(s32 *)o2 = p[1] + ((s32 *)arg0)[p[2]];
            p += 3;
        } else if (p[2] < 0x25) {
            fxGetGlobal(p[2], (s32 *)o2);
            *(s32 *)o2 = p[1] + *(s32 *)o2;
            p += 3;
        } else {
            u32 *q = p;
            p = fxGetOperand((s32 *)arg0, (s32 **)o2, p + 2);
            *(s32 *)o2 = q[1] + **(s32 **)o2;
        }
    } else if (op == 0x28) {
        *(f32 *)(lbl_801A8D78 + 0x784) = lbl_802013E0 * *(f32 *)(p + 1);
        p += 2;
        *(s32 **)o2 = (s32 *)(lbl_801A8D78 + 0x784);
    }
    return p;
}

u32 *fxOpFlow(FxOwner *a, FxScript *b, u32 *p) {
    extern u32 *fxGetOperand(s32 *, s32 **, u32 *);
    extern u32 *fxGetTwoOperands(void *, u32 ***, u32 **, u32 *);
    extern s16 lbl_801AA1F8[];
    extern u32 HSD_Rand();
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void modelGXProc(void *, u32);
    s32 *x;
    s32 *y;
    u32 *r;
    u32 *q;
    s32 i, n, cnt, v, k;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        a->state = 0xF0;
        for (i = 0; i < a->scriptCount; i++) {
            a->scripts[i]->pc = NULL;
            a->scripts[i]->handler = NULL;
            a->scripts[i]->loopStart = NULL;
        }
        p = NULL;
        break;
    case 1:
        b->pc = NULL;
        b->handler = NULL;
        b->loopStart = NULL;
        for (i = cnt = 0; i < a->scriptCount; i++) {
            if (a->scripts[i]->pc != NULL) {
                cnt++;
            }
        }
        if (cnt == 0) {
            a->state = 0xF0;
        }
        p = NULL;
        break;
    case 2:
        p = NULL;
        break;
    case 3:
        b->pc = p + 1;
        p = NULL;
        break;
    case 4:
        b->pc = fxGetOperand((s32 *)b, &x, p);
        p = NULL;
        b->wait = *x;
        break;
    case 5:
        b->pc = p + 2;
        b->wait = p[1];
        p = NULL;
        break;
    case 6:
        b->loopStart = p;
        r = fxGetTwoOperands(b, (u32 ***)&x, (u32 **)&y, p);
        n = *r;
        p = r + 1;
        if (b->loopCount == 0) {
            b->loopCount = *x;
        }
        cnt = *y;
        if (cnt != 0) {
            for (i = n; i > 0; i--) {
                p = (*(FxOp *)(lbl_8019A980 + (*p >> 22 & 0x3FC)))(a, b, p);
                if (b->loopStart == NULL) {
                    b->loopCount = 0;
                    return p;
                }
            }
            if (--b->loopCount != 0) {
                b->pc = b->loopStart;
            } else {
                b->pc = p;
            }
            b->wait = cnt;
            p = NULL;
        } else {
            r = p;
            while (b->loopCount > 0) {
                p = r;
                for (i = n; i > 0; i--) {
                    p = (*(FxOp *)(lbl_8019A980 + (*p >> 22 & 0x3FC)))(a, b, p);
                }
                b->loopCount = b->loopCount - 1;
            }
        }
        break;
    case 7:
        b->loopStart = NULL;
        p += 1;
        b->loopCount = 0;
        break;
    case 8:
        r = fxGetOperand((s32 *)b, &x, p);
        p = r + 1;
        a->scripts[*x]->pc = (u32 *)((u8 *)r + *r);
        break;
    case 9:
        p++;
        b->handler = (u32 *)((u8 *)p + *p);
        p++;
        break;
    case 10:
        b->handler = NULL;
        p += 1;
        break;
    case 11:
        v = lbl_801AA1F8[0];
        p += 1;
        b->value = v;
        b->cmp = v;
        break;
    case 12:
        p = (u32 *)((u8 *)p + p[1]);
        b->loopStart = NULL;
        p += 1;
        break;
    case 13:
        if (b->cmp == 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 14:
        if (b->cmp != 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 15:
        if (b->cmp > 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 16:
        if (b->cmp >= 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 17:
        if (b->cmp < 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 18:
        if (b->cmp <= 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 19:
        if (b->cmp < 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 20:
        if (b->cmp >= 0) { p = (u32 *)((u8 *)p + p[1]); b->loopStart = NULL; p += 1; } else p += 2;
        break;
    case 21:
        v = b->repeat;
        if (v < 0) {
            p = (u32 *)((u8 *)p + p[1]);
            p += 1;
        } else {
            b->repeat = v - 1;
            if (b->repeat != 0) {
                p = (u32 *)((u8 *)p + p[1]);
                p += 1;
            } else {
                p += 2;
            }
        }
        break;
    case 22:
        r = fxGetOperand((s32 *)b, &x, p);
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

        r = fxGetOperand((s32 *)b, &x, p);
        link = (*r >> 16) & 0xFF;
        prio = *r & 0xFF;
        model = index = *x;
        if (index < 0) {
            end = a->modelCount;
            model = 0;
        } else {
            end = model + 1;
        }
        for (; model < end; model++) {
            GObj_SetupGXLink(a->models[model]->link->gobj, (void *)modelGXProc, link, prio);
        }
        p = r + 1;
        break;
    }
    case 25:
        r = fxGetOperand((s32 *)b, &x, p);
        p = (u32 *)*x;
        b->loopStart = NULL;
        break;
    case 26:
    case 27:
    case 28:
    case 29:
        break;
    }
    return p;
}

u32 *fxOpDebug(void *a, void *ctx, u32 *p) {
    extern u32 *fxGetOperand(s32 *, s32 **, u32 *);
    extern u32 *fxGetTwoOperands(void *, u32 ***, u32 **, u32 *);
    extern void GXSetZMode();
    extern void *camGetCObj();
    extern char lbl_801FEE98;
    extern char lbl_8019AA88[];
    FxCObj *cobj;
    s32 *o1;
    u32 *o2;
    u32 *o3;
    u32 *o4;
    int i;
    u32 *node;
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
        *(u32 *)((u8 *)ctx + 0x68) = *p;
        p++;
        *(u32 *)((u8 *)ctx + 0x4c) = (u32)((u8 *)p + *p);
        p++;
        break;
    case 2:
        p = fxGetOperand(ctx, &o1, p);
        *(u32 *)((u8 *)ctx + 0x68) = *o1;
        *(u32 *)((u8 *)ctx + 0x4c) = (u32)((u8 *)p + *p);
        p++;
        break;
    case 3:
        node = *(u32 **)((u8 *)a + 0x60);
        n = 0;
        while (node[0] != 1) {
            node = (u32 *)node[2];
            n++;
        }
        *(int *)((u8 *)ctx + 0x5c) = n;
        p++;
        break;
    case 10:
        p = fxGetTwoOperands(ctx, (void *)&o1, &o2, p);
        p = fxGetOperand(ctx, (void *)&o3, p);
        p = fxGetOperand(ctx, (void *)&o4, p);
        break;
    case 11:
        GXSetZMode(1, 1, 0);
        p++;
        break;
    case 12:
        cobj = camGetCObj(0);
        dbgMoveTo(0x1e, 0x30);
        dbgPrintf(&lbl_801FEE98);
        for (i = 0; i < 3; i++) {
            dbgPrintf("    { %8f %8f %8f %8f }\n", cobj->view_mtx[i][0], cobj->view_mtx[i][1], cobj->view_mtx[i][2], cobj->view_mtx[i][3]);
        }
        p++;
        break;
    }
    return p;
}

extern void modelGXProc();
extern u32 *fxGetTwoOperands(void *, u32 ***, u32 **, u32 *);
extern u8 *fxCreateModels(s32, void *, s32, s32, s32);
extern u8 *fxCreate(void *, s32, s32, s32);

/* spawn an effect that inherits from owner and becomes the script's result; the parameter order sets the operand loads */
static inline void fx_spawn(s32 arg3, s32 arg2, s32 arg1, void *data, FxScript *script, FxOwner *owner) {
    FxOwner *obj = (FxOwner *)fxCreate(data, arg1, arg2, arg3);
    if (obj != NULL) {
        obj->unk8 = owner->unk8;
        obj->unkC = owner->unkC;
    }
    script->cmp = script->value = (s32)obj;
}

static inline void fx_set_reg(FxScript *script, u32 reg, void *src, u32 count) {
    memcpy(&script->regs[reg], src, count * sizeof(s32));
}

u32 *fxOpCreate(FxOwner *a, FxScript *b, u32 *p) {
    extern void taskRun(void *);
    s32 *x;
    s32 *y;
    FxOwner *obj;
    s32 i;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(b->regs, &x, p);
        obj = (FxOwner *)fxCreateModels(*x, (u8 *)p + p[0], p[1], p[2], p[3]);
        if (obj != NULL) {
            obj->unk8 = a->unk8;
            obj->unkC = a->unkC;
            for (i = 0; i < obj->modelCount; i++) {
                GObj_SetupGXLink(obj->models[i]->link->gobj, (void *)modelGXProc, 0x14, 0xF0);
            }
        }
        b->cmp = b->value = (s32)obj;
        p += 4;
        break;
    case 1:
        p++;
        fx_spawn(p[3], p[2], p[1], (u8 *)p + p[0], b, a);
        p += 4;
        break;
    case 2:
        p = fxGetTwoOperands(b, (u32 ***)&x, (u32 **)&y, p);
        b->cmp = fxSetModel((FxOwner *)*x, *y, *p);
        p++;
        break;
    case 3:
        p = fxGetOperand(b->regs, &x, p);
        taskRun((void *)*x);
        break;
    case 4:
        p = fxGetTwoOperands(b, (u32 ***)&x, (u32 **)&y, p);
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

extern u32 *fxGetOperand(s32 *, s32 **, u32 *);
u32 *fxOpInt(void *unused, u8 *a1, u32 *p) {
    u32 *x;
    u32 *y;
    u32 *z;
    u32 *w;
    u32 *v;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x + *y);
        break;
    case 7:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x -= *y);
        break;
    case 8:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x * *y);
        break;
    case 9:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x / *y);
        break;
    case 10:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x << *y);
        break;
    case 11:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x >> *y);
        break;
    case 12:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 13:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 14:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 15:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 16:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = -*y);
        break;
    case 17:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand((s32 *)a1, (s32 **)&z, p);
        *(u32 *)(a1 + 0x58) = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        u32 lo;
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand((s32 *)a1, (s32 **)&w, p);
        lo = *y;
        *(u32 *)(a1 + 0x58) = (*x = lo + (((*w - lo) * (u16)HSD_Rand()) >> 16));
        break;
    }
    case 19:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x % *y);
        break;
    case 20:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*(s16 *)x = (s16)*y);
        break;
    case 21: {
        u32 off;
        p = fxGetOperand((s32 *)a1, (s32 **)&x, p);
        if (*x == 0) {
            off = *p;
            *(u32 *)(a1 + 0x40) = 0;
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

u32 *fxOpShort(void *unused, u8 *a1, u32 *p) {
    extern u16 HSD_Rand();
    s16 *x;
    s16 *y;
    s16 *z;
    s16 *w;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x + *y);
        break;
    case 7:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x -= *y);
        break;
    case 8:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x * *y);
        break;
    case 9:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x / *y);
        break;
    case 10:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x << *y);
        break;
    case 11:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x >> *y);
        break;
    case 12:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 13:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 14:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 15:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 16:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = -*y);
        break;
    case 17:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand((s32 *)a1, (s32 **)&z, p);
        *(s32 *)(a1 + 0x58) = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        s32 lo;
        s32 r;
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fxGetOperand((s32 *)a1, (s32 **)&w, p);
        lo = *y;
        r = (s16)(lo + ((*w - lo) * HSD_Rand()) / 65536);
        *x = r;
        *(s32 *)(a1 + 0x58) = r;
        break;
    }
    case 19: {
        s32 v;
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        v = *y;
        *(s32 *)x = v;
        *(s32 *)(a1 + 0x58) = v;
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

u32 *fxOpChar(void *a0, u8 *a1, u32 *p) {
    s8 *x;
    s8 *y;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 7:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 8:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 9:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 10:
        p = fxGetTwoOperands(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = -*y);
        break;
    }
    return p;
}

u32 *fxOpFloat(void *unused, s32 *ctx, u32 *ip) {
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *c8;
    f32 *c9;
    f32 *c11;
    switch ((*ip >> 16) & 0xFF) {
    case 0:
        ip = fxGetOperand(ctx, (s32 **)&a, ip);
        break;
    case 1: {
        f32 v;
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        v = *b;
        *a = v;
        ctx[0x58 / 4] = (s32)v;
        break;
    }
    case 2:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        if (*a - *b > 0.0001f) {
            ctx[0x58 / 4] = 1;
        } else if (*b - *a > 0.0001f) {
            ctx[0x58 / 4] = -1;
        } else {
            ctx[0x58 / 4] = 0;
        }
        break;
    case 3:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c, ip);
        *a = *b + *c;
        break;
    case 4:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c, ip);
        *a = *b - *c;
        break;
    case 5:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c, ip);
        *a = *b * *c;
        break;
    case 6:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c, ip);
        *a = *b / *c;
        break;
    case 7:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = -*b;
        break;
    case 8:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c8, ip);
        *a = *a < *b ? *b : (*a > *c8 ? *c8 : *a);
        break;
    case 9: {
        f32 lo;
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c9, ip);
        lo = *b;
        *a = lo + ((*c9 - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
        break;
    }
    case 10: {
        f32 *p = (f32 *)fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = (u32 *)(p + 3);
        *a = *b * (p[0] / p[1]) + p[2];
        break;
    }
    case 11:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fxGetOperand(ctx, (s32 **)&c11, ip);
        *a = 0.0054931640625f * (f32)mathAtan2(*b, *c11);
        break;
    case 12:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = *(f32 *)((char *)lbl_801FF46C + (((s32)(182.04445f * *b) + 2) & 0xFFFC));
        break;
    case 13:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = lbl_801FF46C[((((s32)(182.04445f * *b) + 2) >> 2) + 0x1000) & 0x3FFF];
        break;
    case 14:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *(s32 *)a = (s32)*b;
        break;
    case 15:
        ip = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = 0.017453292f * *b;
        break;
    case 16:
    case 17:
        break;
    }
    return ip;
}

static inline void fx_vec_copy(FxVec *dst, FxVec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void fx_vec_sum(FxVec *a, FxVec *b, FxVec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void fx_vec_sub(FxVec *a, FxVec *b, FxVec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void fx_vec_mul(FxVec *a, FxVec *b, FxVec *out) {
    out->x = a->x * b->x;
    out->y = a->y * b->y;
    out->z = a->z * b->z;
}

static inline void fx_vec_scale(FxVec *in, FxVec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline f32 fx_vec_length(FxVec *v) {
    return PSVECMag(v);
}

static inline void fx_vec_normalize(FxVec *out, FxVec *in) {
    f32 len = fx_vec_length(in);
    if (0.0f != len) {
        fx_vec_scale(in, out, 1.0f / len);
    }
}

/* nudges x first so that a zero vector still gets a direction */
static inline void fx_vec_normalize_safe(FxVec *out, FxVec *in) {
    in->x += 0.00001f;
    fx_vec_normalize(out, in);
}

static inline void fx_vec_random_dir(FxVec *out) {
    out->x = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->y = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->z = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    fx_vec_normalize(out, out);
}

static inline void fx_vec_cross(FxVec *a, FxVec *b, FxVec *out) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void fx_vec_lerp(FxVec *b, FxVec *a, FxVec *out, f32 t) {
    out->x = t * (b->x - a->x) + a->x;
    out->y = t * (b->y - a->y) + a->y;
    out->z = t * (b->z - a->z) + a->z;
}

u32 *fxGetOperand();
u32 *fxGetTwoOperands(void *, u32 ***, u32 **, u32 *);
u32 *fxOpPointer(void *unused, void *ctx, u32 *p) {
    u32 **dst;
    u32 *val;
    u32 *q;
    u32 t;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = fxGetOperand(ctx, &dst);
        break;
    case 1:
        p = fxGetTwoOperands(ctx, &dst, &val, p);
        t = *val;
        *(u32 *)dst = t;
        *(u32 *)((u8 *)ctx + 0x58) = t;
        break;
    case 2:
        p = fxGetTwoOperands(ctx, &dst, &val, p);
        *dst = val;
        break;
    case 3:
        q = fxGetOperand(ctx, &dst);
        p = q + 1;
        *dst = (u32 *)((u8 *)q + *q);
        break;
    }
    return p;
}

u32 *fxOpVec(void *unused, void *ctx, u32 *p) {
    extern u32 *fxGetOperand();
    extern u32 *fxGetTwoOperands();
    extern void vecFromPolar(FxVec *, s32, s32);
    extern void vecFromPolarX(FxVec *, s32, s32);
    extern void axisToEuler(FxVec *, FxVec *);
    extern void mathAxisToRot(FxVec *, FxVec *);
    extern void mathRotToAxis(FxVec *, FxVec *);
    extern void vecBounce(FxVec *, FxVec *, f32);
    FxVec *a;
    FxVec *b;
    FxVec *c3;
    FxVec *c4;
    FxVec *c5;
    f32 *c6;
    f32 *c7;
    FxVec *c12;
    f32 *t12;
    FxVec *c15;
    f32 *c17;
    FxVec *c18;
    f32 *imm;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(ctx, &a, p);
        break;
    case 1:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_vec_copy(a, b);
        break;
    case 2:
        p = fxGetOperand(ctx, &a, p);
        fx_vec_copy(a, (FxVec *)p);
        p += 3;
        break;
    case 3:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c3, p);
        fx_vec_sum(b, c3, a);
        break;
    case 4:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c4, p);
        fx_vec_sub(b, c4, a);
        break;
    case 5:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c5, p);
        fx_vec_mul(b, c5, a);
        break;
    case 6:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c6, p);
        fx_vec_scale(b, a, 1.0f / *c6);
        break;
    case 7:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c7, p);
        fx_vec_scale(b, a, *c7);
        break;
    case 8:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_vec_scale(b, a, -1.0f);
        break;
    case 9:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_vec_normalize_safe(a, b);
        break;
    case 10:
        imm = (f32 *)fxGetOperand(ctx, &a, p);
        vecFromPolar(a, (s32)(182.04445f * imm[0]), (s32)(182.04445f * imm[1]));
        p = (u32 *)(imm + 2);
        break;
    case 11:
        imm = (f32 *)fxGetOperand(ctx, &a, p);
        vecFromPolar(a, (s32)(182.04445f * (imm[0] + ((imm[1] - imm[0]) * (f32)(s32)HSD_Rand()) / 65536.0f)),
                    (s32)(182.04445f * ((360.0f * (f32)(s32)HSD_Rand()) / 65536.0f)));
        p = (u32 *)(imm + 2);
        break;
    case 12:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c12, p);
        p = fxGetOperand(ctx, &t12, p);
        fx_vec_lerp(b, c12, a, *t12);
        break;
    case 13:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        axisToEuler(a, b);
        break;
    case 14:
        p = fxGetOperand(ctx, &a, p);
        fx_vec_random_dir(a);
        break;
    case 15:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c15, p);
        fx_vec_copy(a, b);
        vecBounce(a, c15, *(f32 *)p);
        p++;
        break;
    case 16:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        *(f32 *)a = fx_vec_length(b);
        break;
    case 17: {
        s32 type;
        p = fxGetTwoOperands(ctx, &a, &b, p);
        type = *p;
        p = fxGetOperand(ctx, &c17, p + 1);
        switch (type) {
        case 0:
            vecFromPolarX(a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        case 1:
            vecFromPolar(a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        }
        break;
    }
    case 18:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c18, p);
        fx_vec_cross(b, c18, a);
        break;
    case 19:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        mathAxisToRot(a, b);
        break;
    case 20:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        mathRotToAxis(a, b);
        break;
    }
    return p;
}

u32 *fxOpMtx(void *unused, void *ctx, u32 *p) {
    extern u32 *fxGetOperand();
    extern u32 *fxGetTwoOperands();
    extern void PSMTXMultVec();
    extern void PSMTXMultVecSR();
    extern void PSMTXTranspose();
    extern void mtxFromYDir();
    extern void mtxFromAxisDir();
    extern f32 lbl_802013D8;
    FxMtxArg *a;
    FxMtxArg *b;
    FxMtxArg *c6;
    FxMtxArg *c7;
    FxMtxArg *c8;
    f32 (*m)[4];

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fxGetOperand(ctx, &a, p);
        break;
    case 1:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        PSMTXCopy(b->mtx, a->mtx);
        break;
    case 2:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_mtx_put_col(a->mtx, p[0], b->f);
        p++;
        break;
    case 3:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_mtx_move_col(a->mtx, p[0], b->mtx, p[0]);
        p++;
        break;
    case 4:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_mtx_get_col(b->mtx, p[1], a->f);
        if (p[0] != 0) {
            a->f[3] = lbl_802013D8;
        }
        p += 2;
        break;
    case 5:
        p = fxGetOperand(ctx, &a, p);
        PSMTXIdentity(a->mtx);
        break;
    case 6:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c6, p);
        m = c6->mtx;
        PSMTXConcat(b->mtx, m, a->mtx);
        break;
    case 7:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c7, p);
        PSMTXMultVec(b->mtx, c7, a);
        break;
    case 8:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        p = fxGetOperand(ctx, &c8, p);
        PSMTXMultVecSR(b->mtx, c8, a);
        break;
    case 9:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        PSMTXTranspose(b->mtx, a->mtx);
        break;
    case 10:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        mtxFromYDir(a->mtx, b);
        break;
    case 11:
        p = fxGetTwoOperands(ctx, &a, &b, p);
        fx_mtx_move_col(a->mtx, p[0], b->mtx, p[1]);
        p += 2;
        break;
    case 12:
        p = fxGetTwoOperands(ctx, &a, &b, p);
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
        p = fxGetTwoOperands(ctx, &a, &b, p);
        mtxFromAxisDir(a->mtx, p[0], b);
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
static inline void fx_anim_add(FxList *list, FxList *node, void *entry) {
    list->prev->next = node;
    node->unk0 = (s32)entry;
    node->next = list;
    node->prev = list->prev;
    list->prev = node;
}

static inline FxDobj *fx_part_get_dobj(FxPart *part, s32 index) {
    s32 i;
    FxDobj *dobj = part->dobj;
    for (i = 0; i < index && dobj != NULL; i++) {
        dobj = dobj->next;
    }
    if (dobj == NULL) {
        *(s32 *)1 = 0;
    }
    return dobj;
}

static inline FxDobj *fx_part_first_dobj(FxPart *part) {
    return part->dobj;
}

u32 *fxOpModel(FxOwner *obj, FxScript *ctx, u32 *p) {
    extern void modelUpdate(void *);
    extern void modelUpdateRootMtx(void *, s32);
    extern void modelSetPos(void *, f32 *);
    extern void modelGetPos(void *, f32 *);
    extern void modelShiftJoints(void *);
    extern void modelReqAnim(void *, f32);
    extern void modelSetupMtx(void *);
    extern s32 **lbl_801FF840;
    s32 *a;
    s32 *b;
    u32 *q;

    switch ((u8)(*p >> 16)) {
    case 0: {
        s32 i, end, n;
        q = fxGetOperand((s32 *)ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            ((FxTree *)obj->models[i]->link)->flags |= q[0];
            ((FxTree *)obj->models[i]->link)->flags &= ~q[1];
        }
        p = q + 2;
        break;
    }
    case 1: {
        s32 i, end, n;
        q = fxGetOperand((s32 *)ctx, &a, p);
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
                modelUpdate(obj->models[i]->link);
            }
            break;
        case 1:
            for (; i < end; i++) {
                modelUpdateRootMtx(obj->models[i]->link, 0);
            }
            break;
        case 2:
            for (; i < end; i++) {
                modelShiftJoints(obj->models[i]->link);
            }
            break;
        }
        p = q + 1;
        break;
    }
    case 2: {
        s32 i, end, n;
        q = fxGetOperand((s32 *)ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            modelReqAnim(obj->models[i]->link, q[0]);
        }
        p = q + 1;
        break;
    }
    case 3: {
        s32 **pool = lbl_801FF840;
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
            memcpy(shared, p + 1, sizeof(FxMaterial));
            fx_anim_add(&obj->list64, &shared->node, shared);
        }
        ctx->value = (s32)shared;
        p += 6;
        ctx->cmp = (s32)shared;
        break;
    }
    case 4: {
        FxSharedMat *shared;
        s32 i, end, j, jend, k;
        s32 n;
        s32 part;
        FxDobj *dobj;
        q = fxGetOperand((s32 *)ctx, &a, p);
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
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj;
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
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj; dobj != NULL; dobj = dobj->next) {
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
        FxDobj *dobj;
        q = fxGetOperand((s32 *)ctx, &a, p);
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
                obj->models[i]->unk0 |= 1;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj;
                    for (k = 0; k < q[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        if (flags & 1) {
                            *(FxRgba *)dobj->mobj->mat->diffuse = *(FxRgba *)&q[3];
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)&q[4];
                        }
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                obj->models[i]->unk0 |= 1;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj; dobj != NULL; dobj = dobj->next) {
                        if (flags & 1) {
                            *(FxRgba *)dobj->mobj->mat->diffuse = *(FxRgba *)&q[3];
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
        q = fxGetOperand((s32 *)ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            modelSetupMtx(obj->models[i]->link);
        }
        p = q + 1;
        break;
    }
    case 7:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        modelSetPos((void *)*a, (f32 *)b);
        break;
    case 8:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        modelGetPos((void *)*a, (f32 *)b);
        break;
    case 9:
        q = fxGetOperand((s32 *)ctx, &a, p);
        switch ((s32)q[0]) {
        case 0:
            modelUpdate((void *)*a);
            break;
        case 1:
            modelUpdateRootMtx((void *)*a, 0);
            break;
        case 2:
            modelShiftJoints((void *)*a);
            break;
        }
        p = q + 1;
        break;
    case 10:
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = q + 1;
        *a = (s32)((FxTree *)*b)->parts[q[0]].jobj->mtx;
        break;
    case 11: {
        s32 *c;
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        q = fxGetOperand((s32 *)ctx, &c, p);
        if ((FxTarget *)*c != NULL) {
            *a = modelGetMappedJointMtx(((FxTarget *)*c)->joints, (F7Src *)*b, q[0]);
        } else {
            *a = modelGetMappedJointMtx(((FxTarget *)obj->unk8)->joints, (F7Src *)*b, q[0]);
        }
        p = q + 1;
        break;
    }
    case 12: {
        s32 *c;
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand((s32 *)ctx, &c, p);
        if ((FxTarget *)*b != NULL) {
            *a = modelGetMappedJointMtx(((FxTarget *)*b)->joints, (F7Src *)((FxTarget *)*b)->model, *c);
        } else {
            *a = modelGetMappedJointMtx(((FxTarget *)obj->unk8)->joints, (F7Src *)((FxTarget *)obj->unk8)->model, *c);
        }
        break;
    }
    case 13: {
        s32 *c;
        FxTarget *target;
        s16 *map;
        s32 index;
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand((s32 *)ctx, &c, p);
        if ((FxTarget *)*b != NULL) {
            target = (FxTarget *)*b;
        } else {
            target = (FxTarget *)obj->unk8;
        }
        index = *c;
        if (target->joints->flags & 4) {
            map = target->joints->unk28;
        } else {
            map = target->joints->unk24;
        }
        *a = (s32)target->model->parts[index < map[0] ? map[index + 1] : index].jobj;
        break;
    }
    case 14: {
        s32 index;
        u16 part;
        s32 i, end, n;
        q = fxGetOperand((s32 *)ctx, &a, p);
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
            FxDobj *dobj = fx_part_first_dobj(&((FxTree *)obj->models[i]->link)->parts[part]);
            FxAobj *aobj;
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
        FxDobj *dobj;
        s32 *c;
        u32 *r;
        q = fxGetOperand((s32 *)ctx, &a, p);
        i = *a;
        part = q[0];
        flags = q[2];
        r = q + 3;
        if (flags & 1) {
            r = fxGetOperand((s32 *)ctx, &b, r);
        }
        if (flags & 2) {
            r = fxGetOperand((s32 *)ctx, &c, r);
        }
        if (i < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[1] >= 0) {
            for (; i < end; i++) {
                obj->models[i]->unk0 |= 1;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj;
                    for (k = 0; k < q[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj != NULL) {
                        if (flags & 1) {
                            *(FxRgba *)dobj->mobj->mat->diffuse = *(FxRgba *)b;
                        }
                        if (flags & 2) {
                            dobj->mobj->mat->alpha = *(f32 *)c;
                        }
                    }
                }
            }
        } else {
            for (; i < end; i++) {
                obj->models[i]->unk0 |= 1;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj; dobj != NULL; dobj = dobj->next) {
                        if (flags & 1) {
                            *(FxRgba *)dobj->mobj->mat->diffuse = *(FxRgba *)b;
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
        FxDobj *dobj;
        s32 end;
        q = fxGetOperand((s32 *)ctx, &a, p);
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
                obj->models[i]->unk0 |= 2;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj;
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
                obj->models[i]->unk0 |= 2;
                if (part < 0) {
                    jend = ((FxTree *)obj->models[i]->unk8)->partCount;
                    j = 0;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = ((FxTree *)obj->models[i]->link)->parts[j].dobj; dobj != NULL; dobj = dobj->next) {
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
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
            fx_part_get_dobj(&((FxTree *)obj->models[i]->link)->parts[part], index)->mobj->aobj->framerate = *(f32 *)b;
        }
        p = q + 1;
        break;
    }
    case 18: {
        s32 i, end, n;
        u16 part;
        s32 index;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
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
            fx_part_get_dobj(&((FxTree *)obj->models[i]->link)->parts[part], index)->mobj->tobj->aobj->framerate = *(f32 *)b;
        }
        p = q + 1;
        break;
    }
    case 19: {
        s32 i, part, end, n;
        q = fxGetOperand((s32 *)ctx, &a, p);
        part = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->modelCount;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxJobj *jobj = ((FxTree *)obj->models[i]->link)->parts[part].jobj;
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

extern void mtxFromAxisDir(f32 *, s32, f32 *);
extern f32 lbl_80201408;
typedef FxVec D4Vec;
typedef struct D4Vec4 { f32 x, y, z, w; } D4Vec4;
/* material and texture values an effect can animate */
typedef struct D4Tev { s32 unk0; f32 unk4; u8 pad8[8]; f32 unk10; } D4Tev;
typedef struct D4Tobj { u8 pad0[0x64]; D4Tev *tev; } D4Tobj;
typedef struct D4Material { u8 ambient[4]; u8 diffuse[4]; u8 specular[4]; f32 alpha; } D4Material;
typedef struct D4Mobj { u8 pad0[8]; D4Tobj *tobj; D4Material *mat; } D4Mobj;
/* list of display objects hanging off a joint */
typedef struct D4Dobj { u32 unk0; struct D4Dobj *next; D4Mobj *mobj; u8 padC[8]; u32 flags; } D4Dobj;
typedef struct D4Joint {
    u32 flags;
    D4Vec rot; f32 pad10;
    D4Vec trans; f32 pad20;
    f32 pad24[4];
    D4Vec scale; f32 pad40;
    u8 pad44[0x30];
    f32 mtx[3][4];
    u8 padA4[4];
    u8 *jobj;
    u8 padAC[4];
    D4Dobj *dobj;
} D4Joint;
typedef struct D4Model { u8 pad0[0x34]; s32 count; D4Joint *joints; } D4Model;
typedef struct D4Slot { s32 used; D4Model *model; D4Model *src; } D4Slot;
typedef struct D4Owner { u8 pad0[0x108]; D4Model *model; void *unk10C; u8 pad110[0x44]; f32 unk154; } D4Owner;
typedef struct D4Obj { u8 pad0[8]; D4Owner *owner; u8 padC[0x28]; D4Slot *slots[8]; s32 count; FxList anims; } D4Obj;

static inline void d4_vec_copy(D4Vec *d, D4Vec *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void d4_vec_scale(D4Vec *d, D4Vec *s, f32 k) {
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void d4_vec_add(D4Vec *a, D4Vec *b, D4Vec *out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void d4_vec_mul(D4Vec *in, D4Vec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void d4_vec_normalize(D4Vec *in, D4Vec *out) {
    f32 len = PSVECMag(in);
    if (0.0f != len) {
        d4_vec_mul(in, out, 1.0f / len);
    }
}

static inline void d4_vec_middle(D4Vec *a, D4Vec *b, D4Vec *out) {
    out->x = 0.5f * (b->x - a->x) + a->x;
    out->y = 0.5f * (b->y - a->y) + a->y;
    out->z = 0.5f * (b->z - a->z) + a->z;
}

static inline void d4_mtx_get_pos(f32 (*mtx)[4], D4Vec *out) {
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

static inline void d4_vec4_copy(D4Vec4 *d, D4Vec4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void d4_vec4_scale(D4Vec4 *d, D4Vec4 *s, f32 k) {
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
    d->w = k * s->w;
}

static inline void d4_vec4_add(D4Vec4 *d, D4Vec4 *s) {
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
    d->w += s->w;
}

static inline void d4_vec4_add_scaled(D4Vec4 *d, D4Vec4 *s, f32 k) {
    d->x += k * s->x;
    d->y += k * s->y;
    d->z += k * s->z;
    d->w += k * s->w;
}

static inline void d4_vec4_mul(D4Vec4 *d, f32 k) {
    d->x *= k;
    d->y *= k;
    d->z *= k;
    d->w *= k;
}

static inline void d4_vec4_random(D4Vec4 *d, f32 lo, f32 hi) {
    d->x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
    d->w = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
}

static inline f32 tbl_sin(s32 angle) {
    return lbl_801FF46C[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

static inline f32 (*d4_jobj_get_mtx(u8 *jobj))[4] {
    return (f32 (*)[4])(jobj + 0x44);
}

/* World position of one of the model's joints. */
static inline void d4_model_get_joint_pos(D4Model *model, int joint, D4Vec *pos) {
    f32 (*mtx)[4] = (f32 (*)[4])(model->joints[joint].jobj + 0x44);
    d4_mtx_get_pos(mtx, pos);
}

static inline void d4_mtx_copy(f32 (*dst)[4], f32 (*src)[4]) {
    PSMTXCopy(src, dst);
}

static inline void d4_mtx_rot(f32 (*m)[4], char axis, int angle) {
    extern void PSMTXRotTrig(f32 (*)[4], char, f32, f32);
    f32 sn = tbl_sin(angle);
    f32 cs = tbl_cos(angle);
    PSMTXRotTrig(m, axis, sn, cs);
}

static inline void d4_mtx_copy_col(f32 (*d)[4], s32 dcol, f32 (*s)[4], s32 scol) {
    d[0][dcol] = s[0][scol];
    d[1][dcol] = s[1][scol];
    d[2][dcol] = s[2][scol];
}

static inline void d4_mtx_set_col(f32 (*m)[4], s32 col, D4Vec *v) {
    m[0][col] = v->x;
    m[1][col] = v->y;
    m[2][col] = v->z;
}

static inline void d4_mtx_add_col(f32 (*m)[4], s32 col, D4Vec *v) {
    m[0][col] += v->x;
    m[1][col] += v->y;
    m[2][col] += v->z;
}


static inline D4Dobj *d4_joint_get_dobj(D4Joint *joint, u32 index) {
    D4Dobj *dobj = joint->dobj;
    u32 i;
    for (i = 0; i < index && dobj != NULL; i++) {
        dobj = dobj->next;
    }
    if (dobj == NULL) {
        *(s32 *)1 = 0;
    }
    return dobj;
}

u32 *fxOpPart(D4Obj *obj, s32 *ctx, u32 *p) {
    extern void PSMTXTrans(void *, f32, f32, f32);
    extern void PSMTXTranspose();
    extern void PSMTXRotTrig(f32 (*)[4], char, f32, f32);
    extern void vecFromPolar(FxVec *, s32, s32);
    s32 *a;
    f32 *b;
    f32 pos[3];
    f32 view[3][4];
    s32 *c;
    f32 inv[3][4];
    FxVec dir;
    f32 rot[3][4];
    u32 *q;
    u32 kind;
    s32 mask;
    s32 joint;
    f32 (*mtx)[4];

    switch (kind = (u8)(*p >> 16)) {
    case 0: {
        s32 i, end, j, jend, n;
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if ((s32)q[0] < 0) {
                j = 0;
                jend = obj->slots[i]->src->count;
            } else {
                j = q[0];
                jend = j + 1;
            }
            for (; j < jend; j++) {
                obj->slots[i]->model->joints[j].flags |= q[1];
                obj->slots[i]->model->joints[j].flags &= ~q[2];
            }
        }
        p = q + 3;
        break;
    }
    case 1: {
        s32 i, end, n;
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            PSMTXIdentity(obj->slots[i]->model->joints[q[0]].mtx);
        }
        p = q + 1;
        break;
    }
    case 2: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            PSMTXCopy(*(void **)b, obj->slots[i]->model->joints[q[0]].mtx);
        }
        p = q + 1;
        break;
    }
    case 3: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->slots[i]->model->joints[q[0]].mtx, (u16)(q[1] >> 16), *(f32 (**)[4])b, (u16)q[1]);
        }
        p = q + 2;
        break;
    }
    case 4: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_set_col(obj->slots[i]->model->joints[q[0]].mtx, q[1], (D4Vec *)b);
        }
        p = q + 2;
        break;
    }
    case 5: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            mtxFromYDir((f32 *)obj->slots[i]->model->joints[q[0]].mtx, b);
        }
        p = q + 1;
        break;
    }
    case 6:
    case 7:
    case 8:
    case 9: {
        s32 i, end, n;
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if (kind == 6) {
            for (; i < end; i++) {
                d4_vec4_copy((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].rot, (D4Vec4 *)(q + 1));
            }
        } else if (kind == 7) {
            for (; i < end; i++) {
                d4_vec4_copy((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].trans, (D4Vec4 *)(q + 1));
            }
        } else if (kind == 8) {
            for (; i < end; i++) {
                d4_vec4_copy((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].pad24, (D4Vec4 *)(q + 1));
            }
        } else if (kind == 9) {
            for (; i < end; i++) {
                D4Vec4 *deg = (D4Vec4 *)(q + 1);
                d4_vec4_scale((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].scale, deg, 0.017453292f);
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 10) {
                d4_vec_copy(&obj->slots[i]->model->joints[q[0]].rot, (D4Vec *)b);
            } else if (kind == 11) {
                d4_vec_copy(&obj->slots[i]->model->joints[q[0]].trans, (D4Vec *)b);
            } else if (kind == 12) {
                d4_vec_copy((D4Vec *)&obj->slots[i]->model->joints[q[0]].pad24, (D4Vec *)b);
            } else if (kind == 13) {
                d4_vec4_scale((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].scale, (D4Vec4 *)b, 0.017453292f);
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
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 14) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].rot, (D4Vec4 *)(q + 1));
            } else if (kind == 15) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].trans, (D4Vec4 *)(q + 1));
            } else if (kind == 16) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].pad24, (D4Vec4 *)(q + 1));
            } else if (kind == 17) {
                D4Vec4 *deg = (D4Vec4 *)(q + 1);
                d4_vec4_add_scaled((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].scale, deg, 0.017453292f);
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 18) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].rot, (D4Vec4 *)b);
            } else if (kind == 19) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].trans, (D4Vec4 *)b);
            } else if (kind == 20) {
                d4_vec4_add((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].pad24, (D4Vec4 *)b);
            } else if (kind == 21) {
                d4_vec4_scale((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].scale, (D4Vec4 *)b, 0.017453292f);
            }
        }
        p = q + 1;
        break;
    }
    case 22:
    case 23: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 22) {
                d4_vec4_mul((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].rot, *b);
            } else if (kind == 23) {
                d4_vec4_mul((D4Vec4 *)&obj->slots[i]->model->joints[q[0]].trans, *b);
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
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        lo = ((f32 *)q)[1];
        hi = ((f32 *)q)[2];
        if (kind == 24) {
            for (; i < end; i++) {
                D4Vec4 *v = (D4Vec4 *)&obj->slots[i]->model->joints[q[0]].rot;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 25) {
            for (; i < end; i++) {
                D4Vec4 *v = (D4Vec4 *)&obj->slots[i]->model->joints[q[0]].trans;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 26) {
            for (; i < end; i++) {
                D4Vec4 *v = (D4Vec4 *)&obj->slots[i]->model->joints[q[0]].pad24;
                d4_vec4_random(v, lo, hi);
            }
        } else if (kind == 27) {
            lo = 0.017453292f * lo;
            hi = 0.017453292f * hi;
            for (; i < end; i++) {
                D4Vec4 *v = (D4Vec4 *)&obj->slots[i]->model->joints[q[0]].scale;
                d4_vec4_random(v, lo, hi);
            }
        }
        p = q + 3;
        break;
    }
    case 28: {
        s32 i, end, n;
        f32 lo;
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            lo = 0.017453292f * ((f32 *)q)[1];
            obj->slots[i]->model->joints[q[0]].scale.z =
                lo + ((0.017453292f * ((f32 *)q)[2] - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
        }
        p = q + 3;
        break;
    }
    case 29: {
        s32 i, end, j, jend, n;
        s32 joint;
        q = fxGetOperand(ctx, &a, p);
        joint = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)q[1] >= 0) {
            for (; i < end; i++) {
                if (joint < 0) {
                    j = 0;
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = joint + 1;
                    j = joint;
                }
                for (; j < jend; j++) {
                    u32 k;
                    D4Dobj *dobj = obj->slots[i]->model->joints[j].dobj;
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
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = joint + 1;
                    j = joint;
                }
                for (; j < jend; j++) {
                    D4Dobj *dobj;
                    for (dobj = obj->slots[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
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
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if (q[2] == 0) {
            for (; i < end; i++) {
                d4_mtx_copy(obj->slots[i]->model->joints[q[0]].mtx, d4_jobj_get_mtx(obj->owner->model->joints[q[1]].jobj));
            }
        } else {
            s32 j;
            d4_model_get_joint_pos(obj->owner->model, q[1], (D4Vec *)pos);
            for (j = i; j < end; j++) {
                PSMTXTrans(obj->slots[j]->model->joints[q[0]].mtx, pos[0], pos[1], pos[2]);
            }
        }
        p = q + 3;
        break;
    }
    case 31: {
        s32 i, end, n;
        q = fxGetOperand(ctx, &a, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            obj->slots[i]->model->joints[q[0]].mtx[1][3] = obj->owner->unk154;
        }
        p = q + 1;
        break;
    }
    case 32: {
        s32 i, end, n;
        u8 *cam;
        q = fxGetOperand(ctx, &a, p);
        cam = (u8 *)camGetCObj(0);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        PSMTXTranspose(cam + 0x54, view);
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->slots[i]->model->joints[q[0]].mtx, 0, view, 0);
            d4_mtx_copy_col(obj->slots[i]->model->joints[q[0]].mtx, 1, view, 1);
            d4_mtx_copy_col(obj->slots[i]->model->joints[q[0]].mtx, 2, view, 2);
        }
        p = q + 1;
        break;
    }
    case 33: {
        s32 i, start, end, n;
        s32 flags;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->count;
            start = 0;
        } else {
            end = start + 1;
        }
        switch ((u16)(flags >> 16)) {
        case 0x40:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.x = *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.y = *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.z = *b;
                }
            }
            break;
        case 0x80:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.x = *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.y = *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.z = *b;
                }
            }
            break;
        case 0x100:
            mask = (u16)flags;
            if (mask & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.x = 0.017453292f * *b;
                }
            }
            if (mask & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.y = 0.017453292f * *b;
                }
            }
            if (mask & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.z = 0.017453292f * *b;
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->count;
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
                    obj->slots[i]->model->joints[q[0]].rot.x += *b * sign;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.y += *b * sign;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.z += *b * sign;
                }
            }
            break;
        case 0x80:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.x += *b * sign;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.y += *b * sign;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.z += *b * sign;
                }
            }
            break;
        case 0x100:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.x += 0.017453292f * (*b * sign);
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.y += 0.017453292f * (*b * sign);
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.z += 0.017453292f * (*b * sign);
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        lo = ((f32 *)q)[2];
        hi = ((f32 *)q)[3];
        flags = q[1];
        start = n = *a;
        if (n < 0) {
            end = obj->count;
            start = 0;
        } else {
            end = start + 1;
        }
        switch ((u16)(flags >> 16)) {
        case 0x40:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].rot.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        case 0x80:
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].trans.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        case 0x100:
            lo = 0.017453292f * lo;
            hi = 0.017453292f * hi;
            if ((u16)flags & 1) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.x = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 2) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.y = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            if ((u16)flags & 4) {
                for (i = start; i < end; i++) {
                    obj->slots[i]->model->joints[q[0]].scale.z = lo + ((hi - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
                }
            }
            break;
        }
        p = q + 4;
        break;
    }
    case 37: {
        s32 i, end, n;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            d4_mtx_add_col(obj->slots[i]->model->joints[q[0]].mtx, q[1], (D4Vec *)b);
        }
        p = q + 2;
        break;
    }
    case 38:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand(ctx, &c, p);
        *a = (s32)obj->slots[*(s32 *)b]->model->joints[*c].jobj;
        break;
    case 39: {
        s32 joint;
        s32 i, end, n;
        u8 *cam;
        q = fxGetOperand(ctx, &a, p);
        cam = (u8 *)camGetCObj(0);
        joint = q[0];
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        PSMTXTranspose(cam + 0x54, inv);
        switch ((s32)q[1]) {
        case 0:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 1, inv, 0);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 2, inv, 1);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 0, inv, 2);
            }
            break;
        case 1:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 2, inv, 0);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 0, inv, 1);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 1, inv, 2);
            }
            break;
        case 2:
            for (; i < end; i++) {
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 0, inv, 0);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 1, inv, 1);
                d4_mtx_copy_col(obj->slots[i]->model->joints[joint].mtx, 2, inv, 2);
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
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        dstCol = (u16)(q[1] >> 16);
        srcCol = (u16)q[1];
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        mtx = (f32 *)modelGetMappedJointMtx(obj->owner->unk10C, (F7Src *)obj->owner->model, *(s32 *)b);
        for (; i < end; i++) {
            d4_mtx_copy_col(obj->slots[i]->model->joints[q[0]].mtx, dstCol, (f32 (*)[4])mtx, srcCol);
        }
        p = q + 2;
        break;
    }
    case 41:
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        *a = (s32)obj->slots[*(s32 *)b]->model->joints[q[0]].mtx;
        p = q + 1;
        break;
    case 42: {
        s32 i, end, n;
        s32 joint;
        s32 yLo, yHi, xLo, xHi;
        s32 x, y;
        f32 r;
        D4Vec *center;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        joint = q[0];
        center = (D4Vec *)b;
        yLo = (s32)(182.04445f * ((f32 *)q)[3]);
        yHi = (s32)(182.04445f * ((f32 *)q)[4]);
        xLo = (s32)(182.04445f * ((f32 *)q)[5]);
        xHi = (s32)(182.04445f * ((f32 *)q)[6]);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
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
            obj->slots[i]->model->joints[joint].mtx[0][3] = dir.x * r + center->x;
            obj->slots[i]->model->joints[joint].mtx[1][3] = dir.y * r + center->y;
            obj->slots[i]->model->joints[joint].mtx[2][3] = dir.z * r + center->z;
        }
        p = q + 7;
        break;
    }
    case 43: {
        s32 i, end, n;
        s32 axis;
        q = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        joint = (u16)(q[1] >> 16);
        axis = (u16)q[1];
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        switch ((s32)q[0]) {
        case 0:
            for (; i < end; i++) {
                mtx = obj->slots[i]->model->joints[joint].mtx;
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
                mtx = obj->slots[i]->model->joints[joint].mtx;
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

/* 0x20-byte hit entry attached to a slot */
typedef struct D8Hit {
    u32 flags;
    f32 (*mtx)[4];
    u32 unk8;
    u32 unkC;
    D4Vec unk10; f32 pad1C;
    D4Vec unk20; f32 unk2C;
} D8Hit;

typedef struct D8HitSlot { s32 used; D4Model *model; D4Model *src; D8Hit *hit; } D8HitSlot;
typedef struct D8HitObj { u8 pad0[0x34]; D8HitSlot *slots[8]; s32 count; } D8HitObj;

typedef struct D8Face {
    u32 flags; u8 pad4[0x1C];
    D4Vec max; f32 pad2C;
    D4Vec min; f32 pad3C;
} D8Face;
typedef struct D8FaceList { u8 pad0[0x34]; s32 count; u8 pad38[4]; D8Face *faces; } D8FaceList;
typedef struct D8Fighter {
    u8 pad0[0x38];
    struct D8Fighter *other;
    u8 pad3C[0xE4];
    u32 flags120; u32 flags124; u8 pad128[4]; u32 flags12C;
    u8 pad130[0x18];
    D8FaceList *unk148; u8 *unk14C;
    u8 pad150[0x80];
    s32 unk1D0;
    u8 pad1D4[0xAC];
    s32 unk280;
} D8Fighter;

static inline D8Hit *d8_hit_alloc(s32 **head) {
    s32 *n = *head;
    if (n == NULL) {
        n = NULL;
    } else {
        *head = (s32 *)*n;
        n++;
    }
    return (D8Hit *)n;
}

static inline void d8_hit_clear(D8Hit *hit) {
    hit->unk8 = 0;
    hit->mtx = NULL;
    hit->unkC = 0;
    hit->unk10.x = 0.0f;
    hit->unk10.y = 0.0f;
    hit->unk10.z = 0.0f;
}

static inline void d8_hit_set(D8Hit *hit, f32 (*mtx)[4], s32 size) {
    hit->flags = 4;
    if (0.0f == (f32)size) {
        hit->flags |= 0x400;
    }
    hit->flags |= 0x800;
    if (mtx != NULL) {
        hit->mtx = mtx;
    }
    hit->unk20.x = 0.0f;
    hit->unk20.y = 0.0f;
    hit->unk20.z = 0.0f;
    hit->unk2C = (f32)size;
}

/* same tests as PLAYER_IS_INVINCIBLE in text_800315DC.c */
#define D8_IS_DOWN(p) \
    ((((p)->flags120 & 0x30000) && !((p)->flags120 & 0x08000000)) != 0)
#define D8_IS_OPEN(p) \
    ((!((p)->flags124 & 0x80) || ((p)->flags124 & 0x80000000)) != 0)
#define D8_IS_INVINCIBLE(p) \
    (((p)->flags120 & 0x40000) || ((D8_IS_DOWN(p) && D8_IS_OPEN(p)) != 0))

u32 *fxOpPartAxis(u8 *arg0, u8 *arg1, u32 *arg2) {
    D4Obj *obj = (D4Obj *)arg0;
    s32 *sp1C;
    s32 *sp18;
    D4Vec *sp14;
    u32 *q;
    u32 kind;

    kind = (arg2[0] >> 16) & 0xFF;
    switch (kind) {
    case 0:
    case 1:
    case 2: {
        s32 i, end;
        q = fxGetTwoOperands(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
        i = *sp1C;
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&sp14, q);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (kind == 0) {
                d4_vec_copy(&obj->slots[i]->model->joints[*sp18].rot, sp14);
            } else if (kind == 1) {
                d4_vec_copy(&obj->slots[i]->model->joints[*sp18].trans, sp14);
            } else if (kind == 2) {
                d4_vec_scale(&obj->slots[i]->model->joints[*sp18].scale, sp14, 0.017453292f);
            }
        }
        break;
    }
    case 3: {
        s32 i, end, j, jend;
        s32 n;
        q = fxGetTwoOperands(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
        i = n = *sp1C;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (*sp18 < 0) {
                j = 0;
                jend = obj->slots[i]->src->count;
            } else {
                j = *sp18;
                jend = j + 1;
            }
            for (; j < jend; j++) {
                obj->slots[i]->model->joints[j].flags |= q[0];
                obj->slots[i]->model->joints[j].flags &= ~q[1];
            }
        }
        arg2 = q + 2;
        break;
    }
    case 4: {
        s32 i, end;
        s32 n;
        q = fxGetTwoOperands(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
        i = n = *sp1C;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            mtxFromAxisDir((f32 *)obj->slots[i]->model->joints[q[0]].mtx, q[1], (f32 *)sp18);
        }
        arg2 = q + 2;
        break;
    }
    }
    return arg2;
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

static inline D4Dobj *d4_joint_first_dobj(D4Joint *joint) {
    return joint->dobj;
}

static inline void d4_slot_mark_used(D4Slot *slot) {
    slot->used |= 1;
}

u32 *fxOpAnim(D4Obj *obj, u8 *arg1, u32 *arg2) {
    extern void vecFromPolarDeg(FxVec *, f32, f32);
    extern void PSMTXMultVecSR(void *, FxVec *, FxVec *);
    s32 *a;
    s32 *b;
    u32 kind;
    FxVec *out;

    kind = (arg2[0] >> 16) & 0xFF;
    switch (kind) {
    case 0: {
        D4Tev *val;
        FxAnimInt *e1;
        FxAnimFloat *e2;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        val = (D4Tev *)*b;
        e1 = (FxAnimInt *)fl_pop(lbl_801FF83C);
        if (e1 == NULL) {
            return arg2 += 2;
        }
        e2 = (FxAnimFloat *)fl_pop(lbl_801FF83C);
        if (e2 == NULL) {
            return arg2 += 2;
        }
        fx_anim_add(&obj->anims, (FxList *)&e1->head[1], e1);
        fx_anim_add(&obj->anims, (FxList *)&e2->head[1], e2);
        *(s16 *)e1 = 1;
        *(s16 *)e2 = 2;
        e1->time = *a;
        e2->time = *a;
        e1->target = (s32 *)&val->unk4;
        e2->target = (f32 *)&val->pad8[4];
        e1->vel = ((s32)arg2[0] - *(s32 *)&val->unk4) / e1->time;
        e2->vel = (((f32 *)arg2)[1] - *(f32 *)&val->pad8[4]) / (f32)e2->time;
        arg2 += 2;
        break;
    }
    case 1: {
        s32 i, end, j, jend;
        s32 n;
        s32 part;
        FxAnimFloat *last;
        D4Dobj *dobj;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        part = arg2[0];
        i = n = *b;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)arg2[1] >= 0) {
            for (; i < end; i++) {
                d4_slot_mark_used(obj->slots[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    FxAnimFloat *e;
                    u32 k;
                    dobj = obj->slots[i]->model->joints[j].dobj;
                    for (k = 0; k < arg2[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj == NULL) {
                        continue;
                    }
                    e = (FxAnimFloat *)fl_pop(lbl_801FF83C);
                    if ((last = e) == NULL) {
                        return arg2 += 3;
                    }
                    fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                    *(s16 *)e = 2;
                    e->time = *a;
                    e->target = &dobj->mobj->mat->alpha;
                    e->vel = (((f32 *)arg2)[2] - *e->target) / (f32)e->time;
                }
            }
        } else {
            for (; i < end; i++) {
                s32 jend, j;
                d4_slot_mark_used(obj->slots[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->slots[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        FxAnimFloat *e = (FxAnimFloat *)fl_pop(lbl_801FF83C);
                        if ((last = e) == NULL) {
                            return arg2 += 3;
                        }
                        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                        *(s16 *)e = 2;
                        e->time = *a;
                        e->target = &dobj->mobj->mat->alpha;
                        e->vel = (((f32 *)arg2)[2] - *e->target) / (f32)e->time;
                    }
                }
            }
        }
        *(FxAnimFloat **)(arg1 + 0x5C) = last;
        arg2 += 3;
        break;
    }
    case 2: {
        s32 i, end, j, jend;
        s32 n;
        s32 part;
        D4Dobj *dobj;
        FxAnimColor *last;
        f32 delta[4];
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        part = arg2[0];
        i = n = *b;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((s32)arg2[1] >= 0) {
            for (; i < end; i++) {
                d4_slot_mark_used(obj->slots[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    FxAnimColor *e;
                    u32 k;
                    dobj = obj->slots[i]->model->joints[j].dobj;
                    for (k = 0; k < arg2[1] && dobj != NULL; k++) {
                        dobj = dobj->next;
                    }
                    if (dobj == NULL) {
                        continue;
                    }
                    e = (FxAnimColor *)fl_pop(lbl_801FF83C);
                    if ((last = e) == NULL) {
                        return arg2 += 3;
                    }
                    fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                    *(s16 *)e = 6;
                    e->time = *a;
                    e->target = dobj->mobj->mat->diffuse;
                    fx_color_from_bytes(&e->cur, e->target);
                    fx_color_from_bytes((FxColor *)delta, (u8 *)&arg2[2]);
                    fx_color_sub((FxColor *)delta, &e->cur, (FxColor *)delta);
                    fx_color_scale((FxColor *)delta, &e->vel, 1.0f / (f32)e->time);
                }
            }
        } else {
            for (; i < end; i++) {
                s32 jend, j;
                d4_slot_mark_used(obj->slots[i]);
                if (part < 0) {
                    j = 0;
                    jend = obj->slots[i]->src->count;
                } else {
                    jend = part + 1;
                    j = part;
                }
                for (; j < jend; j++) {
                    for (dobj = obj->slots[i]->model->joints[j].dobj; dobj != NULL; dobj = dobj->next) {
                        FxAnimColor *e = (FxAnimColor *)fl_pop(lbl_801FF83C);
                        if ((last = e) == NULL) {
                            return arg2 += 3;
                        }
                        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                        *(s16 *)e = 6;
                        e->time = *a;
                        e->target = dobj->mobj->mat->diffuse;
                        fx_color_from_bytes(&e->cur, e->target);
                        fx_color_from_bytes((FxColor *)delta, (u8 *)&arg2[2]);
                        fx_color_sub((FxColor *)delta, &e->cur, (FxColor *)delta);
                        fx_color_scale((FxColor *)delta, &e->vel, 1.0f / (f32)e->time);
                    }
                }
            }
        }
        *(FxAnimColor **)(arg1 + 0x5C) = last;
        arg2 += 3;
        break;
    }
    case 3:
    case 4: {
        s32 i, end;
        s32 n;
        FxAnimVec *last;
        f32 delta[3];
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = n = *b;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2 += 4;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 0;
            e->time = *a;
            if (kind == 3) {
                e->target = &obj->slots[i]->model->joints[arg2[0]].rot;
            } else {
                e->target = &obj->slots[i]->model->joints[arg2[0]].trans;
            }
            fx_vec_sub((FxVec *)&arg2[1], e->target, (FxVec *)delta);
            fx_vec_scale((FxVec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        *(FxAnimVec **)(arg1 + 0x5C) = last;
        arg2 += 4;
        break;
    }
    case 5:
    case 6: {
        s32 i, end;
        FxAnimVec *last;
        f32 delta[3];
        FxVec *goal;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&goal, arg2);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 0;
            e->time = *a;
            if (kind == 5) {
                e->target = &obj->slots[i]->model->joints[arg2[0]].rot;
            } else {
                e->target = &obj->slots[i]->model->joints[arg2[0]].trans;
            }
            fx_vec_sub(goal, e->target, (FxVec *)delta);
            fx_vec_scale((FxVec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        *(FxAnimVec **)(arg1 + 0x5C) = last;
        arg2++;
        break;
    }
    case 7: {
        s32 i, end;
        s32 n;
        s32 joint, flags, mask;
        f32 *target;
        f32 accel[3];
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = n = *b;
        joint = (u16)(arg2[0] >> 16);
        flags = arg2[0] & 0xFFFF;
        mask = arg2[1];
        arg2 += 2;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((mask & 7) == 7) {
            FxAnimVecAccel *last;
            d4_vec_normalize((FxVec *)arg2, (FxVec *)accel);
            fx_vec_scale((FxVec *)accel, (FxVec *)accel, ((f32 *)arg2)[3]);
            for (; i < end; i++) {
                FxAnimVecAccel *e = (FxAnimVecAccel *)fl_pop(lbl_801FF83C);
                if ((last = e) == NULL) {
                    return arg2 += 4;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].rot;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].trans;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].scale;
                }
                fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                *(s16 *)e = 5;
                e->time = *a;
                e->target = (FxVec *)target;
                if (flags & 0x100) {
                    out = &e->vel;
                    d4_vec_scale(out, (FxVec *)arg2, 0.017453292f);
                    out = &e->accel;
                    d4_vec_scale(out, (FxVec *)accel, 0.017453292f);
                } else {
                    d4_vec_copy(&e->vel, (FxVec *)arg2);
                    d4_vec_copy(&e->accel, (FxVec *)accel);
                }
            }
            *(FxAnimVecAccel **)(arg1 + 0x5C) = last;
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
                    e = (FxAnimFloatAccel *)fl_pop(lbl_801FF83C);
                    if ((last = e) == NULL) {
                        return arg2 += 4;
                    }
                    if (flags & 0x40) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].rot;
                    } else if (flags & 0x80) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].trans;
                    } else if (flags & 0x100) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].scale;
                    }
                    fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                    *(s16 *)e = 4;
                    e->time = *a;
                    e->target = &target[j];
                    if (flags & 0x100) {
                        e->vel = 0.017453292f * ((f32 *)arg2)[j];
                        e->accel = 0.017453292f * ((f32 *)arg2)[3];
                    } else {
                        e->vel = ((f32 *)arg2)[j];
                        e->accel = ((f32 *)arg2)[3];
                    }
                }
            }
            *(FxAnimFloatAccel **)(arg1 + 0x5C) = last;
        }
        arg2 += 4;
        break;
    }
    case 8: {
        s32 i, end;
        s32 joint, flags, mask;
        f32 *target;
        f32 *vel;
        f32 *acc;
        f32 accel[3];
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&vel, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&acc, arg2);
        joint = (u16)(arg2[0] >> 16);
        flags = arg2[0] & 0xFFFF;
        mask = arg2[1];
        arg2 += 2;
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        if ((mask & 7) == 7) {
            FxAnimVecAccel *last;
            d4_vec_normalize((FxVec *)vel, (FxVec *)accel);
            fx_vec_scale((FxVec *)accel, (FxVec *)accel, *acc);
            for (; i < end; i++) {
                FxAnimVecAccel *e = (FxAnimVecAccel *)fl_pop(lbl_801FF83C);
                if ((last = e) == NULL) {
                    return arg2;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].rot;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].trans;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].scale;
                }
                fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                *(s16 *)e = 5;
                e->time = *a;
                e->target = (FxVec *)target;
                if (flags & 0x100) {
                    out = &e->vel;
                    d4_vec_scale(out, (FxVec *)vel, 0.017453292f);
                    out = &e->accel;
                    d4_vec_scale(out, (FxVec *)accel, 0.017453292f);
                } else {
                    d4_vec_copy(&e->vel, (FxVec *)vel);
                    d4_vec_copy(&e->accel, (FxVec *)accel);
                }
            }
            *(FxAnimVecAccel **)(arg1 + 0x5C) = last;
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
                    e = (FxAnimFloatAccel *)fl_pop(lbl_801FF83C);
                    if ((last = e) == NULL) {
                        return arg2;
                    }
                    if (flags & 0x40) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].rot;
                    } else if (flags & 0x80) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].trans;
                    } else if (flags & 0x100) {
                        target = (f32 *)&obj->slots[i]->model->joints[joint].scale;
                    }
                    fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                    *(s16 *)e = 4;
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
            *(FxAnimFloatAccel **)(arg1 + 0x5C) = last;
        }
        break;
    }
    case 9: {
        FxAnimInt *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = (FxAnimInt *)fl_pop(lbl_801FF83C);
        if (e == NULL) {
            return arg2;
        }
        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
        *(s16 *)e = 1;
        e->time = *a;
        e->target = b;
        e->vel = (*(f32 *)++arg2 - *(f32 *)b) / (f32)e->time;
        *(FxAnimInt **)(arg1 + 0x5C) = e;
        break;
    }
    case 10: {
        FxAnimFloat *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = (FxAnimFloat *)fl_pop(lbl_801FF83C);
        if (e == NULL) {
            return arg2;
        }
        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
        *(s16 *)e = 2;
        e->time = *a;
        e->target = (f32 *)b;
        e->vel = (*(f32 *)arg2 - *(f32 *)b) / (f32)e->time;
        *(FxAnimFloat **)(arg1 + 0x5C) = e;
        arg2++;
        break;
    }
    case 11: {
        FxAnimIntAccel *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = (FxAnimIntAccel *)fl_pop(lbl_801FF83C);
        if (e == NULL) {
            return arg2 += 2;
        }
        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
        *(s16 *)e = 3;
        e->time = *a;
        e->target = b;
        e->vel = arg2[0];
        e->accel = arg2[1];
        *(FxAnimIntAccel **)(arg1 + 0x5C) = e;
        arg2 += 2;
        break;
    }
    case 12: {
        FxAnimFloatAccel *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = (FxAnimFloatAccel *)fl_pop(lbl_801FF83C);
        if (e == NULL) {
            return arg2 += 2;
        }
        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
        *(s16 *)e = 4;
        e->time = *a;
        e->target = (f32 *)b;
        e->vel = ((f32 *)arg2)[0];
        e->accel = ((f32 *)arg2)[1];
        *(FxAnimFloatAccel **)(arg1 + 0x5C) = e;
        arg2 += 2;
        break;
    }
    case 13:
    case 14: {
        s32 joint, index;
        s32 i, end;
        s32 n;
        D4Dobj *dobj;
        D4Tev *tev;
        FxAnimFloat *last;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = n = *b;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        joint = (u16)(arg2[0] >> 16);
        index = (u16)arg2[0];
        for (; i < end; i++) {
            FxAnimFloat *e;
            s32 k;
            D4Model *model = obj->slots[i]->model;
            D4Joint *part = &model->joints[joint];
            dobj = d4_joint_first_dobj(part);
            for (k = 0; k < index && dobj != NULL; k++) {
                dobj = dobj->next;
            }
            if (dobj == NULL) {
                *(s32 *)1 = 0;
            }
            tev = dobj->mobj->tobj->tev;
            e = (FxAnimFloat *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2 += 2;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 2;
            e->time = *a;
            if (kind == 13) {
                e->target = &tev->unk4;
            } else {
                e->target = &tev->unk10;
            }
            e->vel = (((f32 *)arg2)[1] - *e->target) / (f32)e->time;
        }
        *(FxAnimFloat **)(arg1 + 0x5C) = last;
        arg2 += 2;
        break;
    }
    case 15: {
        FxList *node;
        s32 *e;
        arg2 = fxGetOperand((s32 *)arg1, &a, arg2);
        for (node = obj->anims.prev; (e = (s32 *)node->unk0) != (s32 *)1; node = node->prev) {
            if ((s32)e == *a) {
                release_entry(e);
                break;
            }
        }
        break;
    }
    case 16: {
        FxList *node;
        s32 *e;
        for (node = obj->anims.prev; (e = (s32 *)node->unk0) != (s32 *)1; node = node->prev) {
            release_entry(e);
        }
        arg2++;
        break;
    }
    case 17: {
        s32 i, end;
        s32 lo, hi;
        s32 joint;
        FxAnimCircle *last;
        FxVec *center;
        f32 *start;
        f32 *stop;
        f32 *accel;
        FxVec pos;
        FxVec delta;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = arg2[0];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&center, arg2 + 1);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&start, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&stop, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        lo = (s32)(182.04445f * *start);
        hi = (s32)(182.04445f * *stop);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimCircle *e = (FxAnimCircle *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 7;
            e->time = *a;
            e->target = obj->slots[i]->model->joints[joint].mtx;
            out = &pos;
            d4_vec_copy(&e->center, center);
            d4_mtx_get_pos(e->target, out);
            out = &e->center;
            fx_vec_sub(out, &pos, &delta);
            e->radius = PSVECMag(&delta);
            e->angle = mathAtan2(delta.x, delta.z);
            e->speed = lo + ((hi - lo) * (u16)HSD_Rand()) / 65536;
            if (lo == 0) {
                e->accel = (s32)(182.04445f * *accel);
            } else {
                e->accel = (s32)(182.04445f * (*accel * ((f32)e->speed / (f32)lo)));
            }
        }
        *(FxAnimCircle **)(arg1 + 0x5C) = last;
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
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = (u16)(arg2[0] >> 16);
        flags = arg2[0] & 0xFFFF;
        mask = arg2[1];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&min, arg2 + 2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&max, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        if (i < 0) {
            end = obj->count;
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
                e = (FxAnimFloatAccel *)fl_pop(lbl_801FF83C);
                if ((last = e) == NULL) {
                    return arg2;
                }
                if (flags & 0x40) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].rot;
                } else if (flags & 0x80) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].trans;
                } else if (flags & 0x100) {
                    target = (f32 *)&obj->slots[i]->model->joints[joint].scale;
                }
                fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
                *(s16 *)e = 4;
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
        *(FxAnimFloatAccel **)(arg1 + 0x5C) = last;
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
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = arg2[0];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&min, arg2 + 1);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&max, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2 += 4;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 8;
            e->time = *a;
            e->target = obj->slots[i]->model->joints[joint].mtx;
            x = ((f32 *)arg2)[0] + ((((f32 *)arg2)[1] - ((f32 *)arg2)[0]) * (f32)(s32)HSD_Rand()) / 65536.0f;
            y = ((f32 *)arg2)[2] + ((((f32 *)arg2)[3] - ((f32 *)arg2)[2]) * (f32)(s32)HSD_Rand()) / 65536.0f;
            vecFromPolarDeg((FxVec *)dir, x, y);
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((FxVec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        *(FxAnimPos **)(arg1 + 0x5C) = last;
        arg2 += 4;
        break;
    }
    case 20: {
        s32 i, end;
        s32 joint;
        FxAnimPos *last;
        f32 *min;
        f32 *max;
        f32 *accel;
        FxVec *axis;
        f32 dir[3];
        f32 speed;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = arg2[0];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&min, arg2 + 1);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&max, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&axis, arg2);
        d4_vec_normalize(axis, (FxVec *)dir);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 8;
            e->time = *a;
            e->target = obj->slots[i]->model->joints[joint].mtx;
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((FxVec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        *(FxAnimPos **)(arg1 + 0x5C) = last;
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
        FxVec *axis;
        f32 mtx[3][4];
        f32 dir[3];
        f32 speed;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = arg2[0];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&min, arg2 + 1);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&max, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        range = (f32 *)fxGetOperand((s32 *)arg1, (s32 **)&axis, arg2);
        mtxFromYDir(mtx[0], (f32 *)axis);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimPos *e = (FxAnimPos *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return (u32 *)(range + 2);
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 8;
            e->time = *a;
            e->target = obj->slots[i]->model->joints[joint].mtx;
            vecFromPolarDeg((FxVec *)dir, range[0] + ((range[1] - range[0]) * (f32)(s32)HSD_Rand()) / 65536.0f,
                        360.0 * (s32)HSD_Rand() / 65536.0);
            PSMTXMultVecSR(mtx, (FxVec *)dir, (FxVec *)dir);
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((FxVec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel * (speed / *min));
            }
        }
        *(FxAnimPos **)(arg1 + 0x5C) = last;
        arg2 = (u32 *)(range + 2);
        break;
    }
    case 22: {
        s32 i, end;
        s32 joint;
        FxAnimBounce *last;
        f32 *min;
        f32 *max;
        f32 *accel;
        FxVec *axis;
        f32 *offset;
        f32 *floor;
        f32 dir[3];
        f32 speed;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        joint = arg2[0];
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&min, arg2 + 1);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&max, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&accel, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&axis, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&offset, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&floor, arg2);
        d4_vec_normalize(axis, (FxVec *)dir);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimBounce *e = (FxAnimBounce *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2 + 3;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 9;
            e->time = *a;
            e->target = obj->slots[i]->model->joints[joint].mtx;
            speed = *min + ((*max - *min) * (f32)(s32)HSD_Rand()) / 65536.0f;
            fx_vec_scale((FxVec *)dir, &e->vel, speed);
            if (0.0f == *min) {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel);
            } else {
                fx_vec_scale((FxVec *)dir, &e->accel, *accel * (speed / *min));
            }
            e->script = (FxScript *)arg1;
            e->offset = *offset;
            e->floor = *floor;
            e->gravity = ((f32 *)arg2)[0];
            e->bounce = ((f32 *)arg2)[1];
            if (arg2[2] != 0) {
                e->pc = (u32 *)((u8 *)&arg2[2] + arg2[2]);
            } else {
                e->pc = NULL;
            }
        }
        *(FxAnimBounce **)(arg1 + 0x5C) = last;
        arg2 += 3;
        break;
    }
    case 23:
    case 24:
    case 25: {
        s32 i, end;
        FxAnimVec *last;
        f32 delta[3];
        s32 *joint;
        FxVec *goal;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = *b;
        arg2 = fxGetOperand((s32 *)arg1, &joint, arg2);
        arg2 = fxGetOperand((s32 *)arg1, (s32 **)&goal, arg2);
        if (i < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            FxAnimVec *e = (FxAnimVec *)fl_pop(lbl_801FF83C);
            if ((last = e) == NULL) {
                return arg2;
            }
            fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
            *(s16 *)e = 0;
            e->time = *a;
            switch (kind) {
            case 23:
                e->target = &obj->slots[i]->model->joints[*joint].rot;
                fx_vec_sub(goal, e->target, (FxVec *)delta);
                break;
            case 24:
                e->target = &obj->slots[i]->model->joints[*joint].trans;
                fx_vec_sub(goal, e->target, (FxVec *)delta);
                break;
            case 25:
                e->target = &obj->slots[i]->model->joints[*joint].scale;
                d4_vec_scale((FxVec *)delta, goal, 0.017453292f);
                fx_vec_sub((FxVec *)delta, e->target, (FxVec *)delta);
                break;
            }
            fx_vec_scale((FxVec *)delta, &e->vel, 1.0f / (f32)e->time);
        }
        *(FxAnimVec **)(arg1 + 0x5C) = last;
        break;
    }
    case 26: {
        FxAnimVec *e;
        f32 delta[3];
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = (FxAnimVec *)fl_pop(lbl_801FF83C);
        if (e == NULL) {
            return arg2 += 3;
        }
        fx_anim_add(&obj->anims, (FxList *)&e->head[1], e);
        *(s16 *)e = 0;
        e->time = *a;
        e->target = (FxVec *)b;
        fx_vec_sub((FxVec *)arg2, e->target, (FxVec *)delta);
        fx_vec_scale((FxVec *)delta, &e->vel, 1.0f / (f32)e->time);
        *(FxAnimVec **)(arg1 + 0x5C) = e;
        arg2 += 3;
        break;
    }
    }
    return arg2;
}

u32 *fxOpParticle(u8 *arg0, u8 *ctx, u32 *p) {
    extern s32 psStartGenerator();
    extern s32 psStartGeneratorJObj();
    extern s32 psStartGeneratorJObjDelayed();
    extern s32 psAddGeneratorAppSRT_begin();
    extern void psSetUserFunc();
    extern void psSetPointJObj();
    extern void psClearTargetJObjs();
    extern void parKillRange();
    extern s32 psStartParticle();
    extern u32 lbl_8019A858[];
    D4Obj *obj = (D4Obj *)arg0;
    u32 kind = (*p >> 16) & 0xFF;
    D7DE4Obj *o;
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
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand((s32 *)ctx, (s32 **)&c, p);
        r = psStartGenerator(*a, *b, *c);
        *(s32 *)(ctx + 0x5C) = r;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 1:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand((s32 *)ctx, (s32 **)&d, p);
        p = fxGetOperand((s32 *)ctx, (s32 **)&e, p);
        if (*p == 0) {
            r = psStartGeneratorJObj(*a, *b, *d, *e);
            *(s32 *)(ctx + 0x5C) = r;
            *(s32 *)(ctx + 0x58) = r;
        } else {
            r = psStartGeneratorJObjDelayed(*a, *b, *d, *e);
            *(s32 *)(ctx + 0x5C) = r;
            *(s32 *)(ctx + 0x58) = r;
        }
        p += 1;
        break;
    case 2:
        q = fxGetOperand((s32 *)ctx, (s32 **)&a, p);
        r = psAddGeneratorAppSRT_begin(*a, (u8)*q);
        *(s32 *)(ctx + 0x5C) = r;
        p = q + 1;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 3: {
        u8 *cmd;
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        o = (D7DE4Obj *)*a;
        cmd = o->f20;
        cmd[0] = 0xE1;
        cmd[1] = *b;
        break;
    }
    case 4: {
        u8 *cmd;
        p = fxGetOperand((s32 *)ctx, (s32 **)&a, p);
        o = (D7DE4Obj *)*a;
        cmd = o->f20;
        cmd[0] = 0xE1;
        cmd[1] = o->f20[1] - 0x20;
        break;
    }
    case 5:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        o = (D7DE4Obj *)*a;
        psSetUserFunc(o, lbl_8019A858[*b]);
        break;
    case 6:
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        psSetPointJObj(*b, *a);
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
        p = fxGetTwoOperands(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fxGetOperand((s32 *)ctx, (s32 **)&g, p);
        r = psStartParticle(*a, *b, *g);
        *(s32 *)(ctx + 0x5C) = r;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *fxOpHit(u8 *arg0, u8 *arg1, u32 *arg2) {
    extern f32 colFindDeepest();
    D8HitObj *obj = (D8HitObj *)arg0;
    s32 *a;
    s32 *b;
    u32 kind;
    s32 n;
    u32 *r;
    u32 flags;
    D8Hit *hit;
    D4Vec *v;
    D4Vec *w;

    kind = (arg2[0] >> 16) & 0xFF;
    switch (kind) {
    case 0: {
        s32 i, end;
        s32 joint;
        s32 size;
        r = fxGetOperand((s32 *)arg1, &a, arg2);
        size = (s32)((f32 *)r)[1];
        joint = r[0];
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            if (obj->slots[i]->hit == NULL) {
                hit = d8_hit_alloc(lbl_801FF834);
                if (hit == NULL) {
                    return r + 2;
                }
                d8_hit_clear(hit);
                d8_hit_set(hit, obj->slots[i]->model->joints[joint].mtx, size);
                obj->slots[i]->hit = hit;
            }
        }
        arg2 = r + 2;
        break;
    }
    case 1:
        r = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        *(s32 *)(arg1 + 0x58) = 0;
        *(s32 *)(arg1 + 0x5C) = 0;
        if ((hit = obj->slots[*b]->hit) == NULL) {
            return r + 5;
        }
        if (colTestShapeList((s32 *)hit, r[1], r[2], (LstHead *)(lbl_801AA480 + r[3] * 0x18)) != NULL) {
            f32 dist = colFindDeepest((LstHead *)(lbl_801AA480 + r[3] * 0x18));
            u8 *o = *(u8 **)(lbl_801A8D78 + 0x864);
            D4Vec dir;
            D4Vec pos;
            flags = r[4];
            if (flags != 0 && !(*(u32 *)o & flags)) {
                return r + 5;
            }
            v = &dir;
            w = &pos;
            d4_vec_normalize((D4Vec *)(o + 0x10), (D4Vec *)a);
            d4_vec_mul((D4Vec *)a, v, dist);
            d4_mtx_get_pos(hit->mtx, w);
            d4_vec_add(w, v, (D4Vec *)(lbl_801A8D78 + 0xF60));
            *(s32 *)(arg1 + 0x58) = 1;
            *(f32 *)(arg1 + 0x5C) = dist;
        }
        arg2 = r + 5;
        break;
    case 2:
        r = fxGetOperand((s32 *)arg1, &a, arg2);
        chrEnableCollision((u8 *)*a, r[0]);
        wallUpdate((void *)*a, r[0]);
        arg2 = r + 1;
        break;
    case 3: {
        s32 *c;
        s32 *d;
        D8Fighter *atk;
        D8Fighter *def;
        u32 invincible;
        u32 guard;
        D8Face *face;
        s32 i;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        arg2 = fxGetOperand((s32 *)arg1, &c, arg2);
        arg2 = fxGetOperand((s32 *)arg1, &d, arg2);
        def = (D8Fighter *)*c;
        atk = (D8Fighter *)*d;
        invincible = D8_IS_INVINCIBLE(atk);
        guard = def->flags12C & 0x1000;
        if (invincible && !guard) {
            return arg2;
        }
        *(s32 *)(arg1 + 0x58) = 0;
        for (i = 0; i < def->unk148->count; i++) {
            face = &def->unk148->faces[i];
            if (!(face->flags & 3) && colTestSet(atk->unk14C, (s32)def->unk148, (s32 *)face)) {
                D4Vec mid;
                D4Vec pos;
                v = &mid;
                d4_vec_middle(&face->min, &face->max, v);
                hitGetCenter(atk->unk14C, (f32 *)&pos);
                w = &pos;
                d4_vec_middle(w, v, (D4Vec *)a);
                vecFromAngles((f32 *)b, -(def->other->unk1D0 + 0x4000), -(def->unk280 + 0x4000));
                *(s32 *)(arg1 + 0x58) = 1;
                break;
            }
        }
        break;
    }
    case 4:
    case 5:
        break;
    }
    return arg2;
}

typedef struct D8Eye { u8 pad0[0xC]; D4Vec pos; } D8Eye;
typedef struct D8Camera { u8 pad0[0x24]; D8Eye *eye; D8Eye *interest; u8 pad2C[0x28]; f32 mtx[3][4]; } D8Camera;
typedef struct D8Trail {
    u8 pad0[0x38];
    D4Vec pos; u8 pad44[8];
    u8 color0[4]; u8 color1[4];
    u8 pad54[0xC];
    s32 *unk60; s32 pad64; f32 unk68; f32 unk6C; s32 pad70; s32 unk74;
} D8Trail;
typedef struct D8Bolt {
    u8 pad0[0x14];
    s32 unk14; f32 unk18; f32 unk1C; u8 pad20[0xC];
    s16 unk2C; s32 unk30; f32 unk34; f32 unk38; f32 unk3C; u8 pad40[0x40];
    f32 unk80; s16 unk84; s16 unk86; s16 pad88; s16 unk8A; s16 unk8C;
} D8Bolt;

static inline void d8_vec_sub(D4Vec *a, D4Vec *b, D4Vec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void d8_vec_scale(D4Vec *in, D4Vec *out, f32 s) {
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void d8_vec_normalize(D4Vec *in, D4Vec *out) {
    f32 len = PSVECMag(in);
    if (0.0f != len) {
        d8_vec_scale(in, out, 1.0f / len);
    }
}

static f32 boltKinds[8] = { 0.0f, 1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 2.0f, 3.0f };
static f32 boltUnk18[8] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 boltUnk1C[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

u32 *fxOpCamera(D4Obj *obj, u8 *arg1, u32 *arg2) {
    extern void PSMTXTranspose(void *, void *);
    extern s32 txgLoad(void *, s32);
    extern D8Trail *fxTrailCreate(void *, u8 *, s32, s32, s32);
    extern D8Bolt *fxBoltCreate(s32, s32 *, s32, u8 *, u32);
    extern void *fxSpriteCreate(s32, s32, s32);
    extern void HSD_GObjFree(void *);
    s32 *a;
    s32 *b;
    D8Camera *cam;
    u32 kind;

    switch (kind = (u8)(*arg2 >> 16)) {
    case 0:
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        cam = (D8Camera *)camGetCObj(0);
        switch (*b) {
        case 0:
            PSMTXCopy(cam->mtx, *(void **)a);
            break;
        case 1:
            PSMTXTranspose(cam->mtx, *(void **)a);
            break;
        case 2:
            *a = (s32)cam->mtx;
            break;
        }
        break;
    case 1:
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        cam = (D8Camera *)camGetCObj(0);
        switch (*b) {
        case 0:
            d4_vec_copy((D4Vec *)a, &cam->eye->pos);
            break;
        case 1:
            d4_vec_copy((D4Vec *)a, &cam->interest->pos);
            break;
        case 2: {
            D4Vec dir;
            d8_vec_sub(&cam->eye->pos, &cam->interest->pos, &dir);
            d8_vec_normalize(&dir, (D4Vec *)a);
            break;
        }
        }
        break;
    case 2:
    case 3: {
        s32 i, end;
        s32 n;
        D8Trail *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            e = fxTrailCreate(NULL, obj->slots[i]->model->joints[arg2[0]].jobj + 0x44, arg2[1], arg2[2], arg2[3]);
            if (e != NULL) {
                u32 color = arg2[4];
                e->color0[0] = (color >> 24) & 0xFF;
                e->color0[1] = (color >> 16) & 0xFF;
                e->color0[2] = (color >> 8) & 0xFF;
                e->color0[3] = color & 0xFF;
                color = arg2[5];
                e->color1[0] = (color >> 24) & 0xFF;
                e->color1[1] = (color >> 16) & 0xFF;
                e->color1[2] = (color >> 8) & 0xFF;
                e->color1[3] = color & 0xFF;
                e->unk68 = ((f32 *)arg2)[6];
                e->unk6C = ((f32 *)arg2)[7];
                e->unk74 = arg2[8];
                e->unk60 = b;
                if (kind == 3) {
                    e->pos.x = ((f32 *)arg2)[9];
                    e->pos.y = ((f32 *)arg2)[10];
                    e->pos.z = ((f32 *)arg2)[11];
                }
            }
        }
        *(D8Trail **)(arg1 + 0x5C) = e;
        arg2 += 9;
        if (kind == 3) {
            arg2 += 3;
        }
        break;
    }
    case 4: {
        s32 tex;
        u8 *jobj;
        D8Bolt *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        tex = txgLoad("chr/cmn/1100", 0);
        jobj = obj->slots[*a]->model->joints[arg2[0]].jobj;
        e = fxBoltCreate(0x420001, NULL, tex, jobj + 0x44, 0);
        if (e != NULL) {
            e->unk14 = boltKinds[arg2[1]];
            e->unk18 = boltUnk18[arg2[1]];
            e->unk1C = boltUnk1C[arg2[1]];
            e->unk84 = (s16)arg2[2];
            e->unk8C = (s16)arg2[3];
            e->unk2C = (s16)arg2[4];
            e->unk30 = arg2[5];
            e->unk86 = (s16)arg2[6];
            e->unk8A = (s16)arg2[7];
            e->unk34 = ((f32 *)arg2)[8];
            e->unk38 = ((f32 *)arg2)[9];
            e->unk80 = ((f32 *)arg2)[10];
            e->unk3C = ((f32 *)arg2)[11];
        }
        *(D8Bolt **)(arg1 + 0x5C) = e;
        arg2 += 12;
        break;
    }
    case 5: {
        void *e;
        arg2 = fxGetTwoOperands(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = fxSpriteCreate(arg2[0], *a, *b);
        if (e != NULL) {
            *(void **)(arg1 + 0x5C) = e;
        } else {
            *(void **)(arg1 + 0x5C) = NULL;
        }
        arg2 += 1;
        break;
    }
    case 6:
        arg2 = fxGetOperand((s32 *)arg1, &a, arg2);
        HSD_GObjFree(*(void **)a);
        break;
    case 7:
    case 8:
    case 9:
        break;
    }
    return arg2;
}

void fxStart(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5) {
    extern void (*lbl_8019AF10[])(s32, s32, s32);
    if (arg3 == NULL) {
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    } else {
        *(s32 *)(lbl_801A8D78 + 0x54) = arg3[5] + 1;
    }
    *(s32 *)(lbl_801A8D78 + 0x58) = arg1;
    *(s32 *)(lbl_801A8D78 + 0x860) = arg4;
    lbl_8019AF10[arg2](arg0, arg4, arg5);
}

s32 fxSendNone(s32 a, s32 b, s32 arg2) {
    taskSendList(0x10, 0x800, 1);
    return arg2;
}

s32 *fxSendJoint(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 modelGetMappedJointMtx(void *, void *, s32);
    u32 r;
    *(s32 *)(lbl_801A8D78 + 0x60) = *arg2;
    r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    *(u32 *)(lbl_801A8D78 + 0x864) = r;
    if (r != 0) {
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 1;
}

s32 *fxSendJointValue(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 modelGetMappedJointMtx(void *, void *, s32);
    u32 r = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    *(u32 *)(lbl_801A8D78 + 0x864) = r;
    if (r != 0) {
        *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
        *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
        *(s32 *)(lbl_801A8D78 + 0x64) = arg2[0];
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

s32 *fxSendTwoJoints(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 modelGetMappedJointMtx(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = modelGetMappedJointMtx(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (*(u32 *)(lbl_801A8D78 + 0x864) != 0 && *(u32 *)(lbl_801A8D78 + 0x868) != 0) {
        taskSendList(0x10, 0x800, 1);
    }
    return arg2 + 2;
}
