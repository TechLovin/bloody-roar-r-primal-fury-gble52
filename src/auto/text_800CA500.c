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

/* state of one effect script; names are a GUESS from fn_800CBF98 */
typedef struct FxScript {
    u8 pad00[0x40];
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
    u8 pad08[8];
    FxScript *scripts[8];
    s32 scriptCount;
    FxModel *models[8];
    s32 modelCount;
    FxList list58;
    FxList list64;
} FxOwner;
/* model record of a joint tree, 0xB4 bytes; the tree has them at 0x38, count at 0x34 */
typedef struct FxPart { u32 unk0; u8 mtx04[0x40]; u8 pad44[0x30]; u8 mtx74[0x40]; } FxPart;
typedef struct FxTree { u32 flags; u8 pad04[0x30]; s32 partCount; FxPart *parts; } FxTree;

static inline void fx_release_trees(FxTree **trees, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        trees[i]->flags &= 0xFFFDFFFF;
        trees[i]->flags |= 1;
    }
}
typedef u32 *(*FxOp)(FxOwner *, FxScript *, u32 *);



extern s32 fn_80017E34(void *, s32, s32 *);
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
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void PSMTXCopy(void *, void *);
s32 fn_80006854(f32 x, f32 y);
void fn_80006C5C(f32 *out, s32 x, s32 y);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
s32 *fn_80008064(s32 arg0, s32 arg1, AllocNode **arg2);
void fn_800083A0(void *arg0);
s32 fn_800083D4(void);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void fn_800085D0();
void fn_800087DC(s32 arg0, s32 arg1);
s32 fn_80008924(const char *fmt, ...);
s32 *fn_80010700(s32 *arg0, s32 arg1);
extern void PSMTXCopy(void *dst, void *src);
void fn_80012E54(void *arg0, u32 arg1);
void PSMTXIdentity(void *);
f32 fn_800176BC(LstHead *arg0, void *arg1);
void *fn_80017D7C(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3);
s32 fn_80017E34(void *list_, s32 arg1, s32 *a2);
void *memcpy(void *, const void *, unsigned long);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
extern u8 lbl_801A8C74[];
extern void *memset(void *, int, u32);
void fn_800324E0(u8 *arg0, f32 *arg1);
void fn_800345F8(u8 *arg0, s32 arg1);
void fn_800358AC(void *a_, s32 arg1);
extern f32 PSVECMag(void *);
extern void fn_800358AC(void *, s32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern u32 HSD_Rand();
extern u32 HSD_Rand();
f32 PSVECMag(void *);
extern s32 fn_80046868();
s32 fn_80046868();
extern u8 lbl_801AA0EC[];
extern void fn_80012E54(void *, u32);
extern void fn_800C56D0(f32 *, f32 *);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void fn_800085D0();
extern void PSMTXMultVec(void *, f32 *, f32 *);
void fn_800083A0();
void fn_800083A0(void);
extern char lbl_801AA480[];
void fn_800C56D0(f32 *arg0, f32 *arg1);
void fn_800C58D4(f32 *arg0, s32 arg1, f32 *arg2);
s32 fn_800C5B7C(void *arg0, F7Src *arg1, s32 arg2);
extern void fn_80165BC8(s32, s32, s32);
void fn_800C9510(u32 lo, u32 hi);
u8 *fn_800CA500(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern void *fn_80008064(s32, void *, s32);
    extern void fn_800085D0(void *);
    extern FxTree *fn_80010700(s32, s32);
    extern void PSMTXIdentity();
    extern void *memset(void *, int, u32);
    extern void *memcpy(void *, const void *, u32);
    extern char fn_800CB8A4[];
    extern char lbl_8019A940[];
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern s32 lbl_801FF874;
    FxTree *trees[8];
    s32 i;
    s32 j;
    FxOwner *obj;

    if (arg2 > 8) return 0;
    if (arg3 > 8) return 0;
    for (i = 0; i < arg3; i++) {
        if ((trees[i] = fn_80010700(arg0, -1)) == 0) {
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
    obj = fn_80008064(arg4, fn_800CB8A4, lbl_801FF874);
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
    fn_800085D0(obj);
    return 0;
}

extern s32 fn_800CB8A4(u8 *arg0, u32 arg1);
u8 *fn_800CAC80(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 **lbl_801FF844;
    extern s32 **lbl_801FF848;
    extern s32 lbl_801FF874;
    extern void *fn_80008064(s32, void *, s32);
    extern void *memset(void *, s32, u32);
    extern void fn_800085D0(void *);
    u8 *obj;
    s32 cnt;
    u8 *p;
    s32 i;
    if (arg1 > 8) {
        return 0;
    }
    if (arg2 > 8) {
        return 0;
    }
    obj = fn_80008064(arg3, (void *)fn_800CB8A4, lbl_801FF874);
    if (obj == 0) {
        return 0;
    }
    memset(obj, 0, 0x70);
    p = obj;
    cnt = arg1 + 1;
    for (i = 0; i < cnt; p += 4, i++) {
        s32 *n = *lbl_801FF848;
        s32 *r;
        if (n == 0) {
            r = 0;
        } else {
            r = n + 1;
            *lbl_801FF848 = (s32 *)*n;
        }
        *(s32 **)(p + 0x10) = r;
        if (r == 0) {
            goto fail;
        }
        memset(*(void **)(p + 0x10), 0, 0x70);
        *(u8 **)(*(u8 **)(p + 0x10) + 0x54) = obj;
        *(s32 *)(obj + 0x30) += 1;
    }
    *(void **)(*(u8 **)(obj + 0x10) + 0x50) = arg0;
    p = obj;
    for (i = 0; i < arg2; p += 4, i++) {
        s32 *r = fl_pop(lbl_801FF844);
        *(s32 **)(p + 0x34) = r;
        if (r == 0) {
            goto fail;
        }
        *(s32 *)(obj + 0x54) += 1;
        **(s32 **)(p + 0x34) = 0;
        *(s32 *)(*(u8 **)(p + 0x34) + 0xc) = 0;
    }
    *(s32 *)obj = 0;
    *(s32 *)(obj + 4) = 0;
    *(s32 *)(obj + 0x58) = 1;
    *(u8 **)(obj + 0x5c) = obj + 0x58;
    *(u8 **)(obj + 0x60) = obj + 0x58;
    *(s32 *)(obj + 0x64) = 1;
    *(u8 **)(obj + 0x68) = obj + 0x64;
    *(u8 **)(obj + 0x6c) = obj + 0x64;
    return obj;
fail:
    p = obj;
    for (i = 0; i < *(s32 *)(obj + 0x30); p += 4, i++) {
        fl_push(lbl_801FF848, *(s32 **)(p + 0x10));
    }
    p = obj;
    for (i = 0; i < *(s32 *)(obj + 0x54); p += 4, i++) {
        fl_push(lbl_801FF844, *(s32 **)(p + 0x34));
    }
    fn_800085D0(obj);
    return 0;
}

s32 fn_800CAE94(u8 *arg0, s32 arg1, u32 arg2) {
    extern u8 lbl_8019A940[];
    extern s32 *lbl_801FF844;
    extern s32 *lbl_801FF848;
    extern u8 *fn_80010700(s32, s32);
    extern void *memcpy(void *, const void *, u32);
    extern void PSMTXIdentity(void *);
    extern void fn_800085D0(void *);
    s32 pad[2];
    u8 *obj;
    u8 *p;
    s32 *h;
    s32 *n;
    s32 k;
    s32 j;
    if (arg2 >= *(u32 *)(arg0 + 0x54)) {
        return 0;
    }
    obj = fn_80010700(arg1, -1);
    if (obj != 0) {
        u8 *slot = arg0 + arg2 * 4;
        u8 *src;
        s32 i;
        **(s32 **)(slot + 0x34) = 1;
        i = 0;
        src = lbl_8019A940;
        *(u8 **)(*(u8 **)(slot + 0x34) + 4) = obj;
        *(s32 *)(*(u8 **)(slot + 0x34) + 8) = arg1;
        for (; i < *(s32 *)(obj + 0x34); i++) {
            memcpy(*(u8 **)(obj + 0x38) + i * 0xB4 + 4, src, 0x40);
            PSMTXIdentity(*(u8 **)(obj + 0x38) + i * 0xB4 + 0x74);
        }
        *(u32 *)obj = *(u32 *)obj & 0x10001;
        *(u32 *)obj = *(u32 *)obj | 0x20000;
        *(u32 *)obj = *(u32 *)obj & ~1;
        return 1;
    }
    p = arg0;
    for (j = 0; j < *(s32 *)(arg0 + 0x30); j++, p += 4) {
        n = *(s32 **)(p + 0x10);
        h = lbl_801FF848;
        *--n = *h;
        *h = (s32)n;
    }
    p = arg0;
    for (k = 0; k < *(s32 *)(arg0 + 0x54); k++, p += 4) {
        if (**(s32 **)(p + 0x34) != 0) {
            **(u32 **)(*(u8 **)(p + 0x34) + 4) &= 0xFFFDFFFF;
            **(u32 **)(*(u8 **)(p + 0x34) + 4) |= 1;
        }
        n = *(s32 **)(p + 0x34);
        h = lbl_801FF844;
        *--n = *h;
        *h = (s32)n;
    }
    fn_800085D0(arg0);
    return 0;
}

void fn_800CB03C(u8 *arg0) {
    u8 *a = arg0;
    u8 *q;
    s32 i;
    u8 *r;
    s32 j;
    for (i = 0, q = a; i < *(s32 *)(a + 0x54); q += 4, i++) {
        u8 *o = *(u8 **)(q + 0x34);
        if (o != 0) {
            u32 flags = *(u32 *)o;
            if (flags & 3) {
                s32 k = *(s32 *)(*(u8 **)(o + 8) + 0x34) - 1;
                s32 off = k * 0xb4;
                s32 doA = flags & 1;
                s32 doB = flags & 2;
                for (; k >= 0; off -= 0xb4, k--) {
                    u8 *sn = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)(q + 0x34) + 8) + 0x38) + off + 0xb0);
                    u8 *dn = *(u8 **)(*(u8 **)(*(u8 **)(*(u8 **)(q + 0x34) + 4) + 0x38) + off + 0xb0);
                    u8 *n;
                    if (doA != 0) {
                        for (n = dn; n != 0; n = *(u8 **)(n + 4)) {
                            memcpy(*(void **)(*(u8 **)(n + 8) + 0xc), *(void **)(*(u8 **)(sn + 8) + 0xc), 0x14);
                        }
                    }
                    if (doB != 0) {
                        for (n = dn; n != 0; n = *(u8 **)(n + 4)) {
                            memcpy(*(void **)(*(u8 **)(n + 8) + 0x10), *(void **)(*(u8 **)(sn + 8) + 0x10), 0xc);
                        }
                    }
                }
            }
        }
    }
    for (j = 0, r = a; j < *(s32 *)(a + 0x54); r += 4, j++) {
        if (*(u8 **)(r + 0x34) != 0) {
            if (*(u8 *)(*(u8 **)(*(u8 **)(*(u8 **)(r + 0x34) + 4) + 0x2c) + 3) != 0xff) {
                fn_80162C3C();
            }
            *(u32 *)(*(u8 **)(*(u8 **)(r + 0x34) + 4)) &= 0xFFFDFFFF;
            *(u32 *)(*(u8 **)(*(u8 **)(r + 0x34) + 4)) |= 1;
        }
    }
}

extern s32 **lbl_801FF834;
extern s32 **lbl_801FF83C;
extern s32 **lbl_801FF844;
extern s32 **lbl_801FF848;
void fn_800CB1BC(s32 *arg0) {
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
    fn_800085D0();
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

extern char lbl_8019A980[];
void fn_800CB28C(void *arg0)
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

extern void fn_800CB28C(void *);
typedef u32 *(*Op17)(void *, void *, void *);
s32 fn_800CB8A4(u8 *arg0, u32 arg1) {
    extern u8 lbl_8019A940[];
    typedef u32 *(*Op17)(u8 *, u8 *, u32 *);
    u8 *tbl = lbl_8019A940;
    s32 i;
    u32 *op;
    u8 *item;
    if (arg1 != 0) {
        if (arg1 & 1) {
            *(s32 *)(arg0 + 4) = 0xF1;
            return 1;
        }
        if (arg1 & 0x800) {
            u8 *g = lbl_801A8D78 + 0x58;
            if (*(s32 *)g == 0x3E9 && !(*(u32 *)arg0 & 2)) {
                *(s32 *)(arg0 + 4) = 0xF0;
                return 1;
            }
            if (*(s32 *)(lbl_801A8D78 + 0x54) == *(s32 *)(arg0 + 0xC)) {
                for (i = 0; i < *(s32 *)(arg0 + 0x30); i++) {
                    item = *(u8 **)(arg0 + 0x10 + i * 4);
                    if (*(s32 *)g == *(s32 *)(item + 0x68)) {
                        *(u32 *)(item + 0x50) = *(u32 *)(item + 0x4C);
                        *(s32 *)(item + 0x68) = 0;
                        *(s32 *)(item + 0x60) = 0;
                        fn_800083D4();
                    }
                }
            }
        }
        return 0;
    }
    switch (*(s32 *)(arg0 + 4)) {
    case 0:
        *(s32 *)(arg0 + 4) = 1;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            fn_800CB28C(arg0 + 0x58);
        }
        for (i = 0; i < *(s32 *)(arg0 + 0x30); i++) {
            item = *(u8 **)(arg0 + 0x10 + i * 4);
            if (lbl_801AA1F8[0] == 0) {
                s32 c = *(s32 *)(item + 0x60);
                if (c == 0 || (c >= 0 && (*(s32 *)(item + 0x60) = c - 1, *(s32 *)(item + 0x60) == 0))) {
                    op = *(u32 **)(item + 0x50);
                    if (op != 0) {
                        while (1) {
                            op = (*(Op17 *)(tbl + 0x40 + ((*op >> 22) & 0x3FC)))(arg0, item, op);
                            if (op == 0) break;
                            *(u32 **)(item + 0x50) = op;
                        }
                    }
                }
            }
            op = *(u32 **)(item + 0x64);
            if (op != 0) {
                do {
                    op = (*(Op17 *)(tbl + 0x40 + ((*op >> 22) & 0x3FC)))(arg0, item, op);
                } while (op != 0);
            }
        }
        if (*(s32 *)(arg0 + 4) == 1) break;
    case 0xF0:
        if (!(*(u32 *)arg0 & 1)) {
            fn_800CB03C(arg0);
        }
    case 0xF1:
        for (i = 0; i < *(s32 *)(arg0 + 0x30); i++) {
            item = *(u8 **)(arg0 + 0x10 + i * 4);
            op = *(u32 **)(item + 0x6C);
            if (op != 0) {
                do {
                    op = (*(Op17 *)(tbl + 0x40 + ((*op >> 22) & 0x3FC)))(arg0, item, op);
                } while (op != 0);
            }
        }
        fn_800CB1BC((s32 *)arg0);
        break;
    }
    return 0;
}

void fn_800CBB40(s32 c, s32 *out) {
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
u32 *fn_800CBBE4(s32 *regs, s32 **out, u32 *p) {
    u32 op = *p & 0xFF;
    if ((s32)op < 0x1C) {
        *out = (s32 *)((u8 *)regs + op * 4);
        p += 1;
    } else if ((s32)op < 0x25) {
        fn_800CBB40(op, (s32 *)out);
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
            fn_800CBB40(r, (s32 *)out);
            off = p[1];
            p += 3;
            *(s32 *)out = off + *(s32 *)out;
        } else {
            u32 *q = p;
            p = fn_800CBBE4(regs, out, p + 2);
            *(s32 *)out = q[1] + **out;
        }
    } else if ((s32)op == 0x28) {
        *(f32 *)(lbl_801A8D78 + 0x780) = lbl_802013E0 * *(f32 *)(p + 1);
        p += 2;
        *out = (s32 *)(lbl_801A8D78 + 0x780);
    }
    return p;
}

u32 *fn_800CBD24(void *arg0, u32 ***o1, u32 **o2, u32 *p) {
    s32 t = (*p >> 8) & 0xFF;
    int op = t;
    if (t < 0x1C) {
        *(s32 **)o1 = (s32 *)((u8 *)arg0 + op * 4);
        op = (u8)*p;
    } else if (op < 0x25) {
        fn_800CBB40(op, (s32 *)o1);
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
            fn_800CBB40(p[2], (s32 *)o1);
            *(s32 *)o1 = p[1] + *(s32 *)o1;
            p += 3;
        } else {
            u32 *q = p;
            p = fn_800CBBE4((s32 *)arg0, (s32 **)o1, p + 2);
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
        fn_800CBB40(op, (s32 *)o2);
        p += 1;
    } else if (op == 0x26) {
        *(s32 **)o2 = (s32 *)(p + 1);
        p += 2;
    } else if (op == 0x27) {
        if (p[2] < 0x1C) {
            *(s32 *)o2 = p[1] + ((s32 *)arg0)[p[2]];
            p += 3;
        } else if (p[2] < 0x25) {
            fn_800CBB40(p[2], (s32 *)o2);
            *(s32 *)o2 = p[1] + *(s32 *)o2;
            p += 3;
        } else {
            u32 *q = p;
            p = fn_800CBBE4((s32 *)arg0, (s32 **)o2, p + 2);
            *(s32 *)o2 = q[1] + **(s32 **)o2;
        }
    } else if (op == 0x28) {
        *(f32 *)(lbl_801A8D78 + 0x784) = lbl_802013E0 * *(f32 *)(p + 1);
        p += 2;
        *(s32 **)o2 = (s32 *)(lbl_801A8D78 + 0x784);
    }
    return p;
}

u32 *fn_800CBF98(FxOwner *a, FxScript *b, u32 *p) {
    extern u32 *fn_800CBBE4(s32 *, s32 **, u32 *);
    extern u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
    extern s16 lbl_801AA1F8[];
    extern u32 HSD_Rand();
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void fn_80012E54(void *, u32);
    s32 *x;
    s32 *y;
    u32 *r;
    u32 *q;
    s32 i, n, cnt, v, k;
    u32 hi, lo;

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
        b->pc = fn_800CBBE4((s32 *)b, &x, p);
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
        r = fn_800CBD24(b, (u32 ***)&x, (u32 **)&y, p);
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
        r = fn_800CBBE4((s32 *)b, &x, p);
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
        r = fn_800CBBE4((s32 *)b, &x, p);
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
    case 24:
        r = fn_800CBBE4((s32 *)b, &x, p);
        hi = (*r >> 16) & 0xFF;
        lo = *r & 0xFF;
        k = v = *x;
        if (v < 0) {
            n = a->modelCount;
            k = 0;
        } else {
            n = k + 1;
        }
        for (; k < n; k++) {
            GObj_SetupGXLink(a->models[k]->link->gobj, (void *)fn_80012E54, hi, lo);
        }
        p = r + 1;
        break;
    case 25:
        r = fn_800CBBE4((s32 *)b, &x, p);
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

u32 *fn_800CC5CC(void *a, void *ctx, u32 *p) {
    extern u32 *fn_800CBBE4(s32 *, s32 **, u32 *);
    extern u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
    extern void GXSetZMode();
    extern void *fn_80046868();
    extern char lbl_801FEE98;
    extern char lbl_8019AA88[];
    u32 *o4;
    u32 *o3;
    u32 *o2;
    s32 *o1;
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
        *(u32 *)((u8 *)ctx + 0x68) = p[1];
        *(u32 *)((u8 *)ctx + 0x4c) = (u32)(p + p[2] / 4 * 0 + 2) + p[2] - (u32)(p + 2) + (u32)(p + 2);
        p += 3;
        break;
    case 2:
        p = fn_800CBBE4(ctx, &o1, p);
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
        p = fn_800CBD24(ctx, (void *)&o1, &o2, p);
        p = fn_800CBBE4(ctx, (void *)&o3, p);
        p = fn_800CBBE4(ctx, (void *)&o4, p);
        break;
    case 11:
        GXSetZMode(1, 1, 0);
        p++;
        break;
    case 12:
        ctx = fn_80046868(0);
        fn_800087DC(0x1e, 0x30);
        fn_80008924(&lbl_801FEE98);
        for (i = 0; i < 3; i++) {
            u8 *c = (u8 *)ctx + i * 16;
            fn_80008924(lbl_8019AA88, *(f32 *)(c + 0x54), *(f32 *)(c + 0x58), *(f32 *)(c + 0x5c), *(f32 *)(c + 0x60));
        }
        p++;
        break;
    }
    return p;
}

extern void fn_80012E54();
extern u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
extern u8 *fn_800CA500(s32, void *, s32, s32, s32);
extern u8 *fn_800CAC80(void *, s32, s32, s32);
u32 *fn_800CC7B0(u8 *arg0, u8 *arg1, u32 *arg2) {
    u32 **sp18;
    u32 *sp14;
    u32 *q;
    u8 *obj;
    u8 *t;
    s32 i;

    switch ((arg2[0] >> 16) & 0xFF) {
    case 0:
        q = fn_800CBBE4((s32 *)arg1, (s32 **)&sp18, arg2);
        obj = fn_800CA500(*(s32 *)sp18, (u8 *)q + q[0], q[1], q[2], q[3]);
        if (obj != NULL) {
            *(s32 *)(obj + 8) = *(s32 *)(arg0 + 8);
            *(s32 *)(obj + 0xC) = *(s32 *)(arg0 + 0xC);
            for (i = 0; i < *(s32 *)(obj + 0x54); i++) {
                GObj_SetupGXLink(*(s32 *)(*(u8 **)(*(u8 **)(obj + i * 4 + 0x34) + 4) + 0x2C), (void *)fn_80012E54, 0x14, 0xF0);
            }
        }
        *(u8 **)(arg1 + 0x5C) = obj;
        arg2 = q + 4;
        *(u8 **)(arg1 + 0x58) = obj;
        break;
    case 1:
        t = (u8 *)arg2 + arg2[1];
        obj = fn_800CAC80(t + 4, arg2[2], arg2[3], arg2[4]);
        if (obj != NULL) {
            *(s32 *)(obj + 8) = *(s32 *)(arg0 + 8);
            *(s32 *)(obj + 0xC) = *(s32 *)(arg0 + 0xC);
        }
        *(u8 **)(arg1 + 0x5C) = obj;
        arg2 += 5;
        *(u8 **)(arg1 + 0x58) = obj;
        break;
    case 2:
        arg0 = (u8 *)fn_800CBD24(arg1, &sp18, &sp14, arg2);
        *(s32 *)(arg1 + 0x58) = fn_800CAE94((u8 *)*sp18, *sp14, *(u32 *)arg0);
        arg2 = (u32 *)arg0 + 1;
        break;
    case 3:
        arg2 = fn_800CBBE4((s32 *)arg1, (s32 **)&sp18, arg2);
        {
            extern void fn_800083A0(void *);
            fn_800083A0((void *)*sp18);
        }
        break;
    case 4:
        arg0 = (u8 *)fn_800CBD24(arg1, &sp18, &sp14, arg2);
        t = (u8 *)*sp18 + ((*(u32 *)arg0 >> 22) & 0x3FC);
        memcpy(*(u8 **)(t + 0x10) + ((*(u32 *)arg0 >> 14) & 0x3FC), sp14, (*(u32 *)arg0 >> 6) & 0x3FC);
        arg2 = (u32 *)arg0 + 1;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
    return arg2;
}

extern u32 *fn_800CBBE4(s32 *, s32 **, u32 *);
u32 *fn_800CC9B4(void *unused, u8 *a1, u32 *p) {
    u32 *x;
    u32 *y;
    u32 *z;
    u32 *w;
    u32 *v;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_800CBBE4((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x + *y);
        break;
    case 7:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x -= *y);
        break;
    case 8:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x * *y);
        break;
    case 9:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x / *y);
        break;
    case 10:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x << *y);
        break;
    case 11:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x >> *y);
        break;
    case 12:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 13:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 14:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 15:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 16:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = -*y);
        break;
    case 17:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fn_800CBBE4((s32 *)a1, (s32 **)&z, p);
        *(u32 *)(a1 + 0x58) = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        u32 lo;
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fn_800CBBE4((s32 *)a1, (s32 **)&w, p);
        lo = *y;
        *(u32 *)(a1 + 0x58) = (*x = lo + (((*w - lo) * (u16)HSD_Rand()) >> 16));
        break;
    }
    case 19:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*x = *x % *y);
        break;
    case 20:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(u32 *)(a1 + 0x58) = (*(s16 *)x = (s16)*y);
        break;
    case 21: {
        u32 off;
        p = fn_800CBBE4((s32 *)a1, (s32 **)&x, p);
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

u32 *fn_800CCF30(void *unused, u8 *a1, u32 *p) {
    extern u16 HSD_Rand();
    s16 *x;
    s16 *y;
    s16 *z;
    s16 *w;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_800CBBE4((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x + *y);
        break;
    case 7:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x -= *y);
        break;
    case 8:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x * *y);
        break;
    case 9:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x / *y);
        break;
    case 10:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x << *y);
        break;
    case 11:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x >> *y);
        break;
    case 12:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 13:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 14:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 15:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 16:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = -*y);
        break;
    case 17:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fn_800CBBE4((s32 *)a1, (s32 **)&z, p);
        *(s32 *)(a1 + 0x58) = (*x = (*x < *y ? *y : (*x > *z ? *z : *x)));
        break;
    case 18: {
        s32 lo;
        s32 r;
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        p = fn_800CBBE4((s32 *)a1, (s32 **)&w, p);
        lo = *y;
        r = (s16)(lo + ((*w - lo) * HSD_Rand()) / 65536);
        *x = r;
        *(s32 *)(a1 + 0x58) = r;
        break;
    }
    case 19: {
        s32 v;
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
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

u32 *fn_800CD46C(void *a0, u8 *a1, u32 *p) {
    s8 *x;
    s8 *y;
    f32 f;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_800CBBE4((s32 *)a1, (s32 **)&x, p);
        break;
    case 1:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *y);
        break;
    case 2:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x - *y;
        break;
    case 3:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = *x & *y;
        break;
    case 4:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        f = (f32)*y;
        *(f32 *)x = f;
        *(s32 *)(a1 + 0x58) = (s32)f;
        break;
    case 5:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & ~*y);
        break;
    case 6:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x & *y);
        break;
    case 7:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x | *y);
        break;
    case 8:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = *x ^ *y);
        break;
    case 9:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = ~*y);
        break;
    case 10:
        p = fn_800CBD24(a1, (u32 ***)&x, (u32 **)&y, p);
        *(s32 *)(a1 + 0x58) = (*x = -*y);
        break;
    }
    return p;
}

u32 *fn_800CD738(void *unused, s32 *ctx, u32 *ip) {
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *c8;
    f32 *c9;
    f32 *c11;
    switch ((*ip >> 16) & 0xFF) {
    case 0:
        ip = fn_800CBBE4(ctx, (s32 **)&a, ip);
        break;
    case 1: {
        f32 v;
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        v = *b;
        *a = v;
        ctx[0x58 / 4] = (s32)v;
        break;
    }
    case 2:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        if (*a - *b > 0.0001f) {
            ctx[0x58 / 4] = 1;
        } else if (*b - *a > 0.0001f) {
            ctx[0x58 / 4] = -1;
        } else {
            ctx[0x58 / 4] = 0;
        }
        break;
    case 3:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c, ip);
        *a = *b + *c;
        break;
    case 4:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c, ip);
        *a = *b - *c;
        break;
    case 5:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c, ip);
        *a = *b * *c;
        break;
    case 6:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c, ip);
        *a = *b / *c;
        break;
    case 7:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = -*b;
        break;
    case 8:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c8, ip);
        *a = *a < *b ? *b : (*a > *c8 ? *c8 : *a);
        break;
    case 9: {
        f32 lo;
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c9, ip);
        lo = *b;
        *a = lo + ((*c9 - lo) * (f32)(s32)HSD_Rand()) / 65536.0f;
        break;
    }
    case 10: {
        f32 *p = (f32 *)fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = (u32 *)(p + 3);
        *a = *b * (p[0] / p[1]) + p[2];
        break;
    }
    case 11:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        ip = fn_800CBBE4(ctx, (s32 **)&c11, ip);
        *a = 0.0054931640625f * (f32)fn_80006854(*b, *c11);
        break;
    case 12:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = *(f32 *)((char *)lbl_801FF46C + (((s32)(182.04445f * *b) + 2) & 0xFFFC));
        break;
    case 13:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *a = lbl_801FF46C[((((s32)(182.04445f * *b) + 2) >> 2) + 0x1000) & 0x3FFF];
        break;
    case 14:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
        *(s32 *)a = (s32)*b;
        break;
    case 15:
        ip = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, ip);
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

static inline void fx_vec_normalize(FxVec *in, FxVec *out) {
    f32 len = PSVECMag(in);
    if (0.0f != len) {
        fx_vec_scale(in, out, 1.0f / len);
    }
}

static inline void fx_vec_random_dir(FxVec *out) {
    out->x = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->y = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    out->z = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
    fx_vec_normalize(out, out);
}

static inline void fx_vec_lerp(FxVec *a, FxVec *b, FxVec *out, f32 t) {
    out->x = t * (b->x - a->x) + a->x;
    out->y = t * (b->y - a->y) + a->y;
    out->z = t * (b->z - a->z) + a->z;
}

u32 *fn_800CBBE4();
u32 *fn_800CBD24(void *, u32 ***, u32 **, u32 *);
u32 *fn_800CDC48(void *unused, void *ctx, u32 *p) {
    u32 **dst;
    u32 *val;
    u32 *q;
    u32 t;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = fn_800CBBE4(ctx, &dst);
        break;
    case 1:
        p = fn_800CBD24(ctx, &dst, &val, p);
        t = *val;
        *(u32 *)dst = t;
        *(u32 *)((u8 *)ctx + 0x58) = t;
        break;
    case 2:
        p = fn_800CBD24(ctx, &dst, &val, p);
        *dst = val;
        break;
    case 3:
        q = fn_800CBBE4(ctx, &dst);
        p = q + 1;
        *dst = (u32 *)((u8 *)q + *q);
        break;
    }
    return p;
}

u32 *fn_800CDD30(void *unused, void *ctx, u32 *p) {
    extern u32 *fn_800CBBE4();
    extern u32 *fn_800CBD24();
    extern void fn_800C540C(FxVec *, s32, s32);
    extern void fn_800C546C(FxVec *, s32, s32);
    extern void fn_80006DDC(FxVec *, FxVec *);
    extern void fn_80006EF4(FxVec *, FxVec *);
    extern void fn_80006D40(FxVec *, FxVec *, f32);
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
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_800CBBE4(ctx, &a, p);
        break;
    case 1:
        p = fn_800CBD24(ctx, &a, &b, p);
        fx_vec_copy(a, b);
        break;
    case 2:
        p = fn_800CBBE4(ctx, &a, p);
        fx_vec_copy(a, (FxVec *)p);
        p += 3;
        break;
    case 3:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c3, p);
        fx_vec_sum(b, c3, a);
        break;
    case 4:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c4, p);
        fx_vec_sub(b, c4, a);
        break;
    case 5:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c5, p);
        fx_vec_mul(b, c5, a);
        break;
    case 6:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c6, p);
        fx_vec_scale(b, a, 1.0f / *c6);
        break;
    case 7:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c7, p);
        fx_vec_scale(b, a, *c7);
        break;
    case 8:
        p = fn_800CBD24(ctx, &a, &b, p);
        fx_vec_scale(b, a, -1.0f);
        break;
    case 9:
        p = fn_800CBD24(ctx, &a, &b, p);
        b->x += 0.00001f;
        fx_vec_normalize(b, a);
        break;
    case 10: {
        f32 *angle = (f32 *)fn_800CBBE4(ctx, &a, p);
        fn_800C540C(a, (s32)(182.04445f * angle[0]), (s32)(182.04445f * angle[1]));
        p = (u32 *)(angle + 2);
        break;
    }
    case 11: {
        f32 *range = (f32 *)fn_800CBBE4(ctx, &a, p);
        s32 y = (s32)(182.04445f * ((360.0f * (f32)(s32)HSD_Rand()) / 65536.0f));
        f32 lo = range[0];
        fn_800C540C(a, (s32)(182.04445f * (lo + ((range[1] - lo) * (f32)(s32)HSD_Rand()) / 65536.0f)), y);
        p = (u32 *)(range + 2);
        break;
    }
    case 12:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c12, p);
        p = fn_800CBBE4(ctx, &t12, p);
        fx_vec_lerp(c12, b, a, *t12);
        break;
    case 13:
        p = fn_800CBD24(ctx, &a, &b, p);
        fn_80006DDC(a, b);
        break;
    case 14: {
        FxVec *v;
        p = fn_800CBBE4(ctx, &a, p);
        v = a;
        v->x = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
        v->y = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
        v->z = -1.0f + (2.0f * (f32)(s32)HSD_Rand()) / 65536.0f;
        fx_vec_normalize(v, v);
        break;
    }
    case 15:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c15, p);
        fx_vec_copy(a, b);
        fn_80006D40(a, c15, *(f32 *)p);
        p++;
        break;
    case 16:
        p = fn_800CBD24(ctx, &a, &b, p);
        *(f32 *)a = PSVECMag(b);
        break;
    case 17: {
        s32 type;
        p = fn_800CBD24(ctx, &a, &b, p);
        type = *p++;
        p = fn_800CBBE4(ctx, &c17, p);
        switch (type) {
        case 0:
            fn_800C546C(a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        case 1:
            fn_800C540C(a, (s32)(182.04445f * *(f32 *)b), (s32)(182.04445f * *c17));
            break;
        }
        break;
    }
    case 18: {
        FxVec diff;
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c18, p);
        fx_vec_sub(b, c18, &diff);
        *(f32 *)a = PSVECMag(&diff);
        break;
    }
    case 19:
        p = fn_800CBD24(ctx, &a, &b, p);
        fn_80006DDC(a, b);
        break;
    case 20:
        p = fn_800CBD24(ctx, &a, &b, p);
        fn_80006EF4(a, b);
        break;
    }
    return p;
}

u32 *fn_800CE5D4(void *unused, void *ctx, u32 *p) {
    extern u32 *fn_800CBBE4();
    extern u32 *fn_800CBD24();
    extern void PSMTXCopy();
    extern void PSMTXIdentity();
    extern void PSMTXConcat();
    extern void PSMTXMultVec();
    extern void PSMTXMultVecSR();
    extern void PSMTXTranspose();
    extern void fn_800C56D0();
    extern void fn_800C58D4();
    extern void PSMTXRotTrig();
    extern f32 lbl_802013D8;
    extern f32 lbl_80201404;
    extern f32 *lbl_801FF46C;
    f32 **a;
    f32 **b;
    f32 **c6;
    f32 **c7;
    f32 **c8;
    s32 pad[7];
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_800CBBE4(ctx, &a, p);
        break;
    case 1:
        p = fn_800CBD24(ctx, &a, &b, p);
        PSMTXCopy(*(void **)b, *a);
        break;
    case 2: {
        f32 *bp;
        f32 *arr;
        s32 i;
        p = fn_800CBD24(ctx, &a, &b, p);
        i = p[0];
        bp = (f32 *)b;
        arr = *a;
        p++;
        arr[i] = bp[0];
        arr[i + 4] = bp[1];
        arr[i + 8] = bp[2];
        break;
    }
    case 3: {
        f32 *src;
        f32 *dst;
        s32 i;
        p = fn_800CBD24(ctx, &a, &b, p);
        i = p[0];
        p++;
        src = *b;
        dst = *a;
        dst[i] = src[i];
        dst[i + 4] = src[i + 4];
        dst[i + 8] = src[i + 8];
        break;
    }
    case 4: {
        f32 *src;
        f32 *d;
        s32 i;
        p = fn_800CBD24(ctx, &a, &b, p);
        i = p[1];
        src = *b;
        d = (f32 *)a;
        d[0] = src[i];
        d[1] = src[i + 4];
        d[2] = src[i + 8];
        if (p[0] != 0) {
            ((f32 *)a)[3] = lbl_802013D8;
        }
        p += 2;
        break;
    }
    case 5:
        p = fn_800CBBE4(ctx, &a, p);
        PSMTXIdentity(*(void **)a);
        break;
    case 6: {
        void *x;
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c6, p);
        x = *(void **)c6;
        PSMTXConcat(*(void **)b, x, *(void **)a);
        break;
    }
    case 7:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c7, p);
        PSMTXMultVec(*(void **)b, c7, a);
        break;
    case 8:
        p = fn_800CBD24(ctx, &a, &b, p);
        p = fn_800CBBE4(ctx, &c8, p);
        PSMTXMultVecSR(*(void **)b, c8, a);
        break;
    case 9:
        p = fn_800CBD24(ctx, &a, &b, p);
        PSMTXTranspose(*(void **)b, *a);
        break;
    case 10:
        p = fn_800CBD24(ctx, &a, &b, p);
        fn_800C56D0(*(void **)a, b);
        break;
    case 11: {
        f32 *src;
        f32 *dst;
        s32 i0, i1;
        p = fn_800CBD24(ctx, &a, &b, p);
        i1 = p[1];
        i0 = p[0];
        p += 2;
        src = *b;
        dst = *a;
        dst[i0] = src[i1];
        dst[i0 + 4] = src[i1 + 4];
        dst[i0 + 8] = src[i1 + 8];
        break;
    }
    case 12:
        p = fn_800CBD24(ctx, &a, &b, p);
        switch (p[0]) {
        case 0:
            PSMTXRotTrig(*(void **)a, 0x58, lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) & 0x3FFF], lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) + 0x1000 & 0x3FFF]);
            break;
        case 1:
            PSMTXRotTrig(*(void **)a, 0x59, lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) & 0x3FFF], lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) + 0x1000 & 0x3FFF]);
            break;
        case 2:
            PSMTXRotTrig(*(void **)a, 0x5a, lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) & 0x3FFF], lbl_801FF46C[((s32)(lbl_80201404 * *(f32 *)b) + 2 >> 2) + 0x1000 & 0x3FFF]);
            break;
        }
        p++;
        break;
    case 13:
        p = fn_800CBD24(ctx, &a, &b, p);
        fn_800C58D4(*(void **)a, p[0], b);
        p++;
        break;
    case 14: case 15: case 16: case 17: case 18: case 19: case 20:
        break;
    }
    return p;
}

unsigned int *fn_800CEA8C(int a, int b, unsigned int *p)
{
    switch ((*p >> 16) & 0xff) {
    default:
        break;
    }
    return p;
}

unsigned int *fn_800CFC40(void *a, void *b, unsigned int *c) { return c; }

extern void fn_800C58D4(f32 *, s32, f32 *);
extern f32 lbl_80201408;
typedef struct D4Vec { f32 x, y, z; } D4Vec;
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
    u8 padAC[8];
} D4Joint;
typedef struct D4Model { u8 pad0[0x34]; s32 count; D4Joint *joints; } D4Model;
typedef struct D4Slot { s32 used; D4Model *model; D4Model *src; } D4Slot;
typedef struct D4Obj { u8 pad0[0x34]; D4Slot *slots[8]; s32 count; } D4Obj;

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

static inline s32 d8_flags120_active(D8Fighter *p) {
    s32 ret = 0;
    if ((p->flags120 & 0x30000) && !(p->flags120 & 0x08000000)) {
        ret = 1;
    }
    return ret;
}

static inline s32 d8_flags124_active(D8Fighter *p) {
    s32 ret = 1;
    if ((p->flags124 & 0x80) && !(p->flags124 & 0x80000000)) {
        ret = 0;
    }
    return ret;
}

static inline s32 d8_is_active(D8Fighter *p) {
    s32 ret = 0;
    if (d8_flags120_active(p) && d8_flags124_active(p)) {
        ret = 1;
    }
    return ret;
}

static inline u32 d8_is_hittable(D8Fighter *p) {
    u32 ret = 1;
    if (!(p->flags120 & 0x40000) && !d8_is_active(p)) {
        ret = 0;
    }
    return ret;
}

u32 *fn_800D4BCC(u8 *arg0, u8 *arg1, u32 *arg2) {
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
        q = fn_800CBD24(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
        i = *sp1C;
        arg2 = fn_800CBBE4((s32 *)arg1, (s32 **)&sp14, q);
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
        q = fn_800CBD24(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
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
        q = fn_800CBD24(arg1, (u32 ***)&sp1C, (u32 **)&sp18, arg2);
        i = n = *sp1C;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            fn_800C58D4((f32 *)obj->slots[i]->model->joints[q[0]].mtx, q[1], (f32 *)sp18);
        }
        arg2 = q + 2;
        break;
    }
    }
    return arg2;
}

u32 *fn_800D4FE8(void *a, void *b, u32 *c) { return c; }

u32 *fn_800D7DE4(void *unused, u8 *ctx, u32 *p) {
    extern s32 fn_8016BC70();
    extern s32 fn_8016BBD8();
    extern s32 fn_8016C2C8();
    extern s32 psAddGeneratorAppSRT_begin();
    extern void psSetUserFunc();
    extern void psSetPointJObj();
    extern void fn_80165FB4();
    extern void fn_800C9510();
    extern s32 fn_80165BC8();
    extern u32 lbl_8019A858[];
    u32 *a;
    u32 *b;
    u32 *c;
    u32 *d;
    u32 *e;
    u32 *f;
    u32 *g;
    u32 *q;
    s32 r;
    u32 x;
    D7DE4Obj *o;
    u8 *t;

    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fn_800CBBE4((s32 *)ctx, (s32 **)&c, p);
        r = fn_8016BC70(*a, *b, *c);
        *(s32 *)(ctx + 0x5C) = r;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 1:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fn_800CBBE4((s32 *)ctx, (s32 **)&d, p);
        p = fn_800CBBE4((s32 *)ctx, (s32 **)&e, p);
        if (*p == 0) {
            r = fn_8016BBD8(*a, *b, *d, *e);
            *(s32 *)(ctx + 0x5C) = r;
            *(s32 *)(ctx + 0x58) = r;
        } else {
            r = fn_8016C2C8(*a, *b, *d, *e);
            *(s32 *)(ctx + 0x5C) = r;
            *(s32 *)(ctx + 0x58) = r;
        }
        p += 1;
        break;
    case 2:
        q = fn_800CBBE4((s32 *)ctx, (s32 **)&a, p);
        r = psAddGeneratorAppSRT_begin(*a, (u8)*q);
        *(s32 *)(ctx + 0x5C) = r;
        p = q + 1;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 3:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        t = ((D7DE4Obj *)*a)->f20;
        t[0] = 0xE1;
        t[1] = *b;
        break;
    case 4:
        p = fn_800CBBE4((s32 *)ctx, (s32 **)&a, p);
        o = (D7DE4Obj *)*a;
        t = o->f20;
        t[0] = 0xE1;
        t[1] = o->f20[1] - 0x20;
        break;
    case 5:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        x = *a;
        psSetUserFunc(x, lbl_8019A858[*b]);
        break;
    case 6:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        psSetPointJObj(*b, *a);
        break;
    case 7:
        fn_80165FB4();
        p += 1;
        break;
    case 8:
        fn_800C9510(p[1], p[2]);
        p += 3;
        break;
    case 9:
        p = fn_800CBD24(ctx, (u32 ***)&a, (u32 **)&b, p);
        p = fn_800CBBE4((s32 *)ctx, (s32 **)&g, p);
        r = fn_80165BC8(*a, *b, *g);
        *(s32 *)(ctx + 0x5C) = r;
        *(s32 *)(ctx + 0x58) = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *fn_800D80D4(u8 *arg0, u8 *arg1, u32 *arg2) {
    extern f32 fn_800176BC();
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
        r = fn_800CBBE4((s32 *)arg1, &a, arg2);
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
                hit = (D8Hit *)d8_hit_alloc(lbl_801FF834);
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
        r = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        *(s32 *)(arg1 + 0x58) = 0;
        *(s32 *)(arg1 + 0x5C) = 0;
        hit = obj->slots[*b]->hit;
        if (hit == NULL) {
            return r + 5;
        }
        if (fn_80017D7C((s32 *)hit, r[1], r[2], (LstHead *)(lbl_801AA480 + r[3] * 0x18)) != NULL) {
            f32 dist = fn_800176BC((LstHead *)(lbl_801AA480 + r[3] * 0x18));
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
        r = fn_800CBBE4((s32 *)arg1, &a, arg2);
        fn_800345F8((u8 *)*a, r[0]);
        fn_800358AC((void *)*a, r[0]);
        arg2 = r + 1;
        break;
    case 3: {
        s32 *c;
        s32 *d;
        D8Fighter *atk;
        D8Fighter *def;
        u32 guard;
        D8Face *face;
        s32 i;
        arg2 = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        arg2 = fn_800CBBE4((s32 *)arg1, &c, arg2);
        arg2 = fn_800CBBE4((s32 *)arg1, &d, arg2);
        def = (D8Fighter *)*c;
        atk = (D8Fighter *)*d;
        flags = d8_is_hittable(atk);
        guard = def->flags12C & 0x1000;
        if (flags && !guard) {
            return arg2;
        }
        *(s32 *)(arg1 + 0x58) = 0;
        for (i = 0; i < def->unk148->count; i++) {
            face = &def->unk148->faces[i];
            if (!(face->flags & 3) && fn_80017E34(atk->unk14C, (s32)def->unk148, (s32 *)face)) {
                D4Vec mid;
                D4Vec pos;
                v = &mid;
                d4_vec_middle(&face->min, &face->max, v);
                fn_800324E0(atk->unk14C, (f32 *)&pos);
                w = &pos;
                d4_vec_middle(w, v, (D4Vec *)a);
                fn_80006C5C((f32 *)b, -(def->other->unk1D0 + 0x4000), -(def->unk280 + 0x4000));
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

u32 *fn_800D8660(u8 *arg0, u8 *arg1, u32 *arg2) {
    extern u8 lbl_8019A940[];
    extern void PSMTXTranspose(void *, void *);
    extern s32 fn_8001A3C4(void *, s32);
    extern D8Trail *fn_800DB7BC(void *, u8 *, s32, s32, s32);
    extern D8Bolt *fn_800E4388(s32, s32 *, s32, u8 *, u32);
    extern void *fn_800E3D80(s32, s32, s32);
    extern void HSD_GObjFree(void *);
    D4Obj *obj = (D4Obj *)arg0;
    u8 *tbl = lbl_8019A940;
    s32 *a;
    s32 *b;
    D8Camera *cam;
    u32 *r;
    u32 kind = (arg2[0] >> 16) & 0xFF;

    switch (kind) {
    case 0:
        arg2 = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        cam = (D8Camera *)fn_80046868(0);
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
        arg2 = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        cam = (D8Camera *)fn_80046868(0);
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
        r = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        i = n = *a;
        if (n < 0) {
            end = obj->count;
            i = 0;
        } else {
            end = i + 1;
        }
        for (; i < end; i++) {
            e = fn_800DB7BC(NULL, obj->slots[i]->model->joints[r[0]].jobj + 0x44, r[1], r[2], r[3]);
            if (e != NULL) {
                u32 color = r[4];
                e->color0[0] = (color >> 24) & 0xFF;
                e->color0[1] = (color >> 16) & 0xFF;
                e->color0[2] = (color >> 8) & 0xFF;
                e->color0[3] = color & 0xFF;
                color = r[5];
                e->color1[0] = (color >> 24) & 0xFF;
                e->color1[1] = (color >> 16) & 0xFF;
                e->color1[2] = (color >> 8) & 0xFF;
                e->color1[3] = color & 0xFF;
                e->unk68 = ((f32 *)r)[6];
                e->unk6C = ((f32 *)r)[7];
                e->unk74 = r[8];
                e->unk60 = b;
                if (kind == 3) {
                    e->pos.x = ((f32 *)r)[9];
                    e->pos.y = ((f32 *)r)[10];
                    e->pos.z = ((f32 *)r)[11];
                }
            }
        }
        *(D8Trail **)(arg1 + 0x5C) = e;
        arg2 = r + 9;
        if (kind == 3) {
            arg2 += 3;
        }
        break;
    }
    case 4: {
        s32 tex;
        u8 *jobj;
        D8Bolt *e;
        r = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        tex = fn_8001A3C4(tbl + 0x594, 0);
        jobj = obj->slots[*a]->model->joints[r[0]].jobj;
        e = fn_800E4388(0x420001, NULL, tex, jobj + 0x44, 0);
        if (e != NULL) {
            e->unk14 = ((f32 *)(tbl + 0x534))[r[1]];
            e->unk18 = ((f32 *)(tbl + 0x554))[r[1]];
            e->unk1C = ((f32 *)(tbl + 0x574))[r[1]];
            e->unk84 = (s16)r[2];
            e->unk8C = (s16)r[3];
            e->unk2C = (s16)r[4];
            e->unk30 = r[5];
            e->unk86 = (s16)r[6];
            e->unk8A = (s16)r[7];
            e->unk34 = ((f32 *)r)[8];
            e->unk38 = ((f32 *)r)[9];
            e->unk80 = ((f32 *)r)[10];
            e->unk3C = ((f32 *)r)[11];
            *(D8Bolt **)(arg1 + 0x5C) = e;
        }
        arg2 = r + 12;
        break;
    }
    case 5: {
        void *e;
        r = fn_800CBD24(arg1, (u32 ***)&a, (u32 **)&b, arg2);
        e = fn_800E3D80(r[0], *a, *b);
        if (e != NULL) {
            *(void **)(arg1 + 0x5C) = e;
        } else {
            *(void **)(arg1 + 0x5C) = NULL;
        }
        arg2 = r + 1;
        break;
    }
    case 6:
        arg2 = fn_800CBBE4((s32 *)arg1, &a, arg2);
        HSD_GObjFree(*(void **)a);
        break;
    case 7:
    case 8:
    case 9:
        break;
    }
    return arg2;
}

void fn_800D8B2C(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4, s32 arg5) {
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

s32 fn_800D8BAC(s32 a, s32 b, s32 arg2) {
    fn_80008544(0x10, 0x800, 1);
    return arg2;
}

s32 *fn_800D8BE8(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 fn_800C5B7C(void *, void *, s32);
    u32 r;
    *(s32 *)(lbl_801A8D78 + 0x60) = *arg2;
    r = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    *(u32 *)(lbl_801A8D78 + 0x864) = r;
    if (r != 0) {
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 1;
}

s32 *fn_800D8C58(s32 a, u8 *arg1, s32 *arg2) {
    extern u32 fn_800C5B7C(void *, void *, s32);
    u32 r = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), *arg2);
    *(u32 *)(lbl_801A8D78 + 0x864) = r;
    if (r != 0) {
        *(s32 *)(lbl_801A8D78 + 0x60) = arg2[1];
        *(f32 *)(lbl_801A8D78 + 0x460) = *(f32 *)&arg2[1];
        *(s32 *)(lbl_801A8D78 + 0x64) = arg2[0];
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 2;
}

s32 *fn_800D8CD0(s32 a, u8 *arg1, s32 *arg2) {
    extern s32 fn_800C5B7C(void *, void *, s32);
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[0]);
    *(s32 *)(lbl_801A8D78 + 0x868) = fn_800C5B7C(*(void **)(arg1 + 0x10C), *(void **)(arg1 + 0x108), arg2[1]);
    if (*(u32 *)(lbl_801A8D78 + 0x864) != 0 && *(u32 *)(lbl_801A8D78 + 0x868) != 0) {
        fn_80008544(0x10, 0x800, 1);
    }
    return arg2 + 2;
}
