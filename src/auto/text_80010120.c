/* 0x80010120-0x80013358. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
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
#include "sysdolphin/baselib/generator.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjuserdata.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "dolphin/mtx.h"

static inline void unlink_node(void **x) {
    void **p = (void **)x[2];
    void **n = (void **)x[3];
    p[2] = n;
    n[1] = p;
}


#define modelUpdateRoot(o, s, m) do { \
    if (*(u32 *)(s) & 8) { \
        char *q = *(char **)((s) + 0xA4); \
        PSMTXConcat(q + 0x9C, q + 0xCC, (m) + 0x44); \
    } \
    if (*(char **)((m) + 0xC) != 0) { \
        PSMTXConcat(*(char **)((m) + 0xC) + 0x44, (m) + 0x44, (m) + 0x44); \
    } else if (*(void **)((o) + 0xFC) != 0) { \
        PSMTXConcat(*(void **)((o) + 0xFC), (m) + 0x44, (m) + 0x44); \
    } \
    *(u32 *)(s) |= 0x1D0; \
} while (0)

typedef struct F123F { u32 w; } F123F;
typedef struct F123S { F123F fl; u8 pad[0xA0]; u8 *unkA4; u8 *unkA8; } F123S;

#define F123_tail(o) do { \
    u8 *p; F123S *s; u8 **src; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    src = &s->unkA4; \
    p = s->unkA8; \
        jointMakeMtx(p, s, *src + 0xCC); \
      if (s->fl.w & 8) { \
          u8 *q = s->unkA4; \
          PSMTXConcat(q + 0x9C, q + 0xCC, p + 0x44); \
      } \
      if (*(u8 **)(p + 0xC) != 0) { \
          PSMTXConcat(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
      } else if (*(u8 **)((o) + 0xFC) != 0) { \
          PSMTXConcat(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
      } \
      *(u32 *)s |= 0x1D0; \
  } while (0)

#define F123_tail2(o) do { \
    F123S *s; u8 *p; u8 **src; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    src = &s->unkA4; \
    p = s->unkA8; \
    jointMakeMtx(p, s, *src + 0xCC); \
    if (s->fl.w & 8) { \
        u8 *q = s->unkA4; \
        PSMTXConcat(q + 0x9C, q + 0xCC, p + 0x44); \
    } \
    if (*(u8 **)(p + 0xC) != 0) { \
        PSMTXConcat(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
    } else if (*(u8 **)((o) + 0xFC) != 0) { \
        PSMTXConcat(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
    } \
    *(u32 *)s |= 0x1D0; \
} while (0)

typedef struct { f32 x, y, z; } V3_8001295C;
typedef struct { f32 x, y, z, w; } V4_8001295C;
extern f32 *sinTable;
typedef struct { s16 count; s32 f4; void *f8; void *fC; } L440;
extern L440 modelList;
extern void HSD_JObjWalkTree(void *, void *, int);
typedef struct Ent12 {
    char pad0[0xB0];
    void *obj;
} Ent12;
extern char mainHeap[];
extern int heapAlloc();
extern char lbl_801FD918;
extern char lbl_801FD920;
extern void HSD_JObjSetFlags(void *, int);
extern void HSD_JObjClearFlags(void *, int);

struct O10BAC;
void jobjMakeMtx(struct O10BAC *);
typedef struct V10BAC { f32 x, y, z; } V10BAC;
typedef struct B10BAC { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V10BAC *m74; } B10BAC;
typedef struct T10BAC { u8 pad0[0x38]; struct S10BAC2 *m38; u8 pad3C[0x60]; u8 m9C[0x30]; u8 mCC[0x30]; u32 mFC; } T10BAC;
typedef struct S10BAC2 { u32 flags; V10BAC m4; u8 pad10[4]; V10BAC m14; u8 pad20[4]; u8 m24[0x10]; V10BAC m34; u8 pad40[0x34]; u8 m74[0x30]; T10BAC *mA4; struct O10BAC *mA8; } S10BAC2;

typedef struct O10BAC { u8 pad0[0xC]; B10BAC *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; V10BAC m1C; u8 pad28[4]; V10BAC m2C; V10BAC m38; u8 m44[0x30]; V10BAC *m74; u8 pad78[4]; struct { u8 pad[0x18]; B10BAC *f18; } *m7C; u8 pad80[4]; S10BAC2 *m84; } O10BAC;
/* jobj.h inlines */
static inline int jobjMtxIsDirty(B10BAC *jobj) {
    int dirty;
    if (jobj == NULL) {
        __assert(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    dirty = 0;
    if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
        dirty = 1;
    }
    return dirty;
}

static inline void jobjSetupMatrix(B10BAC *jobj) {
    if (jobj != NULL && jobjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline int jobjHasScale(B10BAC *jobj) {
    int has = 0;
    if (jobj != NULL && jobj->m74 != NULL) {
        has = 1;
    }
    return has;
}

extern s32 jobjFindIndex;
extern s32 jobjFindWanted;
extern s32 jobjFindDObjIndex;
extern s32 jobjFindDObjWanted;
extern void *jobjFindResult;
extern void *jobjFindDObjResult;
typedef struct EVt { u8 pad[0x40]; void *make_mtx; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 flags; void *dobj; u8 pad1C[0x68]; void *id; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; u8 padB0[4]; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *jobj; s32 count; ESlot *slots; } EOwner;
typedef struct ENode { struct ENode *prev; struct ENode *next; } ENode;

static inline s32 eobj_check(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void eobj_set_mtx_dirty(EObj *o) {
    if (o != NULL && !eobj_check(o)) {
        HSD_JObjSetMtxDirtySub(o);
    }
}

extern f32 *sinTable;
extern f32 *sinTable;
void heapFree();
int heapAlloc();
extern void heapFree(void *, s32);
void modelListInit(void) {
    modelList.count = 0;
    modelList.f4 = 1;
    modelList.f8 = &modelList.f4;
    modelList.fC = &modelList.f4;
}

s32 modelGetCount(void) {
    return modelList.count;
}

u32 modelGetNth(s32 arg0) {
    u32 v;
    s32 i;
    u32 *n;
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= modelList.count) {
        return 0;
    }
    n = modelList.fC;
    i = 0;
    while ((v = *n) != 1) {
        if (i == arg0) {
            return v;
        }
        n = *(u32 **)(n + 2);
        i++;
    }
    return 0;
}

void modelReport(s32 arg0) {
    L440 *list = &modelList;
    u32 *n;
    if (arg0 == 0) {
        n = list->fC;
        while (*n != 1) {
            n = *(u32 **)(n + 2);
        }
    }
}

s32 ptrListCount(u32 **arg0) {
    u32 *p = *arg0;
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}


/* Links are { data, prev, next }; a list head holds 1 as its data. */
static inline void init_list(void **head) {
    head[0] = (void *)1;
    head[1] = head;
    head[2] = head;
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
static inline void get_slot_tables(s32 ***tables, s32 idx, s16 **a, s16 **b) {
    if (tables != NULL) {
        s32 **e = tables[idx];
        *a = (s16 *)e[0];
        *b = (s16 *)e[1];
    }
}

/* Entry idx of a zero-terminated list (see ptrListCount for its length). */
static inline u32 *get_list_entry(u32 **list, s32 idx) {
    u32 *entries = *list;
    return &entries[idx];
}

static inline void insert_node(void **p, void **x, void *data) {
    ((void **)p[2])[1] = x;
    x[0] = data;
    x[1] = p;
    x[2] = p[2];
    p[2] = x;
}

static inline void append_node(void **head, void **x, void *data) {
    insert_node(head[1], x, data);
}

struct EOwner;
void modelHookJoints(struct EOwner *, s32);
void *modelCreate(void *arg0, s32 arg1, s32 arg2) {
    L440 *g = &modelList;
    s32 *owner;
    s32 *o;
    s32 hash;
    s32 v0;
    s32 v1;
    s32 ***tables;
    u32 *entry;
    s16 *a;
    s16 *b;
    s32 sz;

    owner = (s32 *) (assetLoad((s32)arg0, arg2 | 1));
    if (owner == NULL) {
        return NULL;
    }
    if (arg1 >= ptrListCount((u32 **)owner[10])) {
        return NULL;
    }
    entry = get_list_entry((u32 **)owner[10], arg1);
    hash = (s32) (HSD_JObjLoadJoint(*(s32 *)*entry));
    tables = (s32 ***)owner[11];
    a = NULL;
    b = NULL;
    v0 = -1;
    v1 = -1;
    sz = 0;
    get_slot_tables(tables, arg1, &a, &b);
    read_slot_count(a, &v0, &sz);
    read_slot_count(b, &v1, &sz);
    o = (s32 *)heapAlloc(mainHeap, sz * 0xB4 + 0x120);
    if (o == NULL) {
        return NULL;
    }
    g->count += 1;
    append_node((void **)&g->f4, (void **)(o + 1), o);
    init_list((void **)(o + 4));
    o[9] = (s32)a;
    o[10] = (s32)b;
    o[0] = 0;
    o[7] = (s32)owner;
    o[8] = *entry;
    o[11] = 0;
    o[12] = hash;
    o[13] = sz;
    o[64] = 0;
    o[65] = 0;
    o[66] = 0;
    o[68] = 0;
    o[70] = -1;
    o[69] = 0;
    o[71] = -1;
    PSMTXIdentity((f32 (*)[4]) (o + 15));
    PSMTXIdentity((f32 (*)[4]) (o + 27));
    PSMTXIdentity((f32 (*)[4]) (o + 39));
    PSMTXIdentity((f32 (*)[4]) (o + 51));
    o[63] = 0;
    if (sz != 0) {
        o[14] = (s32)(o + 72);
        modelInitJoints(o, 0);
        modelHookJoints((struct EOwner *)o, 0);
    } else {
        o[14] = 0;
    }
    return o;
}

void modelHookJoints(EOwner *, s32);
void modelFree(void *arg0) {
    extern char mainHeap[];
    extern void heapFree(void *, void *);
    extern void HSD_JObjRemoveAll(s32);
    void **p = (void **)arg0;
    void **temp_r5;
    void **temp_r6;
    modelHookJoints(arg0, 1);
    modelRemoveShadows(arg0);
    if (p[0x2C / 4] != 0) {
        HSD_GObjFree(p[0x2C / 4]);
    } else {
        HSD_JObjRemoveAll((s32)p[0x30 / 4]);
    }
    modelList.count -= 1;
    temp_r6 = (void **)p[2];
    temp_r5 = (void **)p[3];
    temp_r6[2] = temp_r5;
    temp_r5[1] = temp_r6;
    heapFree(mainHeap, arg0);
}

void modelFreeTree(u32 arg0) {
    extern void modelHookJoints(void *, int);
    extern void HSD_GObjFree(void *);
    extern void HSD_JObjRemoveAll(void *);
    extern void heapFree(void *, void *);
    void **node;
    void **it;
    void **a;
    s16 *cnt = &modelList.count;
    if ((a = (void **)arg0) != NULL) {
        if (*(u32 *)a & 0x10000) {
            it = (void **)a[6];
            while ((node = (void **)*it) != (void **)1) {
                modelHookJoints(node, 1);
                modelRemoveShadows((u8 *) node);
                if (node[0x2c / 4] != NULL) {
                    HSD_GObjFree(node[0x2c / 4]);
                } else {
                    HSD_JObjRemoveAll(node[0x30 / 4]);
                }
                (*cnt)--;
                unlink_node(node);
                heapFree(mainHeap, node);
                it = (void **)it[2];
            }
        }
        modelHookJoints(a, 1);
        modelRemoveShadows((u8 *) a);
        if (a[0x2c / 4] != NULL) {
            HSD_GObjFree(a[0x2c / 4]);
        } else {
            HSD_JObjRemoveAll(a[0x30 / 4]);
        }
        (*cnt)--;
        unlink_node(a);
        heapFree(mainHeap, a);
    }
}

/* Frees an object and, if it owns any, its children. */
static inline void free_with_children(u32 *o) {
    u32 *p;
    u32 child;
    if (o != NULL) {
        if (o[0] & 0x10000) {
            p = (u32 *)o[0x18 / 4];
            while ((child = *p) != 1) {
                modelFree((void *)child);
                p = (u32 *)p[2];
            }
        }
        modelFree(o);
    }
}

void modelFreeAll(void) {
    u32 o;
    for (;;) {
        o = modelGetNth(0);
        if (o == 0) {
            break;
        }
        free_with_children((u32 *)o);
    }
}

s32 modelAddChildren(s32 *arg0, s32 arg1) {
    s32 pad[2];
    s32 count = 0;
    s32 i = 0;
    s32 *p = (s32 *)arg0[7];
    arg0[0] |= 0x10000;
    while (i < arg1) {
        s32 *n = modelCreate(p + 5, 0, *p);
        s32 *h = (s32 *)arg0[5];
        count++;
        i++;
        ((s32 *)h[2])[1] = (s32)(n + 4);
        n[4] = (s32)n;
        n[5] = (s32)h;
        n[6] = h[2];
        h[2] = (s32)(n + 4);
    }
    return count;
}

s32 *modelGetChild(s32 *arg0, s32 arg1) {
    s32 *p;
    s32 i = 1;
    if (arg1 == 0 && !(*arg0 & 0x20000)) {
        return arg0;
    }
    p = (s32 *)arg0[6];
    while ((u32)p[0] != 1) {
        s32 *node = (s32 *)p[0];
        if (arg1 < 0) {
            if (!(*node & 0x20000)) {
                return node;
            }
        } else if (i == arg1) {
            if (*node & 0x20000) {
                return NULL;
            }
            return node;
        }
        p = (s32 *)p[2];
        i++;
    }
    return NULL;
}

static inline f32 sqrtf_80010778(f32 x) {
    if (x > 0.0f) {
        volatile f32 y;
        f64 guess = __frsqrte((f64)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

void axisToMtxSRT(f32 *m, f32 *v, f32 *scale, f32 *pos, u32 unused) {
    extern f32 *sinTable;
    extern void PSMTXConcat(void *, void *, void *);
    f32 rot[3][4];
    f32 inv, a, b, e, t, s, c;
    s32 i;

    inv = 1.0f / sqrtf_80010778(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    m[0] = v[0] * inv;
    m[4] = v[1] * inv;
    m[8] = v[2] * inv;
    a = m[4] * m[4];
    b = m[8] * m[8];
    e = a + b;
    if (0.0f != e) {
        t = (1.0f - m[0]) / e;
        m[1] = -m[4];
        m[5] = b * t + m[0];
        m[9] = t * (-m[8] * m[4]);
        m[2] = -m[8];
        m[6] = t * (-m[8] * m[4]);
        m[10] = a * t + m[0];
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
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[5] = c;
        m[6] = -s;
        m[9] = s;
        m[10] = c;
    }
    if (scale != NULL) {
        m[0] = m[0] * scale[0];
        m[4] = m[4] * scale[0];
        m[8] = m[8] * scale[0];
        m[1] = m[1] * scale[1];
        m[5] = m[5] * scale[1];
        m[9] = m[9] * scale[1];
        m[2] = m[2] * scale[2];
        m[6] = m[6] * scale[2];
        m[10] = m[10] * scale[2];
    }
    m[3] = pos[0];
    m[7] = pos[1];
    m[11] = pos[2];
}


void jointMakeMtx(void *a0, void *a1, void *a2) {
    u8 *arg0 = a0;
    u8 *arg1 = a1;
    if (!(*(u32 *)arg1 & 2)) {
        if (!(*(u32 *)arg1 & 4)) {
            axisToEuler((f32 *)(arg1 + 0x34), (f32 *)(arg1 + 0x24));
        }
        *(f32 *)(arg0 + 0x1C) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(arg0 + 0x20) = *(f32 *)(arg1 + 0x38);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(arg1 + 0x3C);
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(arg0 + 0x30) = *(f32 *)(arg1 + 0x18);
        *(f32 *)(arg0 + 0x34) = *(f32 *)(arg1 + 0x1C);
        *(f32 *)(arg0 + 0x38) = *(f32 *)(arg1 + 0x4);
        *(f32 *)(arg0 + 0x3C) = *(f32 *)(arg1 + 0x8);
        *(f32 *)(arg0 + 0x40) = *(f32 *)(arg1 + 0xC);
    }
    if (!(*(u32 *)arg1 & 6)) {
        u8 *o = *(u8 **)(arg0 + 0xC);
        axisToMtxSRT(a2, (f32 *)(arg1 + 0x24), (f32 *)(arg0 + 0x2C), (f32 *)(arg0 + 0x38), (o != 0 && *(u32 *)(o + 0x74) != 0) ? *(u32 *)(o + 0x74) : 0);
        return;
    }
    {
        u8 *o = *(u8 **)(arg0 + 0xC);
        HSD_MtxSRT(a2, (f32 *) (arg0 + 0x2C), (f32 *) (arg0 + 0x1C), (f32 *) (arg0 + 0x38), (f32 *) ((o != 0 && *(u32 *)(o + 0x74) != 0) ? *(u32 *)(o + 0x74) : 0));
    }
}

void jobjMakeMtx(O10BAC *self) {
    extern void PSMTXConcat(void *, void *, void *);
    S10BAC2 *s;
    void *dst;
    V10BAC *scale;
    B10BAC *parent;
    if ((parent = self->parent) != NULL && jobjMtxIsDirty(parent)) {
        HSD_JObjSetupMatrixSub(parent);
    }
    if (self->flags & 0x8000) {
        s = self->m84;
        if (!(self->flags & 0x1000000) && self->parent != NULL && self->parent->m74 != NULL) {
            if (self->m74 == NULL) self->m74 = HSD_VecAlloc();
            *self->m74 = *self->parent->m74;
        } else if (self->m74 != NULL) {
            HSD_VecFree((s32)self->m74);
            self->m74 = NULL;
        }
        s->flags &= ~0x10;
        if (s->flags & 8) {
            dst = s->mA4->mCC;
            if (!(s->flags & 2)) {
                if (!(s->flags & 4)) axisToEuler((f32 *) &s->m34, (f32 *) s->m24);
                self->m1C.x = s->m34.x;
                self->m1C.y = s->m34.y;
                self->m1C.z = s->m34.z;
                self->m2C.x = s->m14.x;
                self->m2C.y = s->m14.y;
                self->m2C.z = s->m14.z;
                self->m38.x = s->m4.x;
                self->m38.y = s->m4.y;
                self->m38.z = s->m4.z;
            }
            if (!(s->flags & 6)) {
                if (jobjHasScale(self->parent)) {
                    scale = self->parent->m74;
                } else {
                    scale = NULL;
                }
                axisToMtxSRT(dst, (f32 *)s->m24, &self->m2C.x, &self->m38.x, (u32)scale);
            } else {
                if (jobjHasScale(self->parent)) {
                    scale = self->parent->m74;
                } else {
                    scale = NULL;
                }
                HSD_MtxSRT(dst, (f32 *) &self->m2C, (f32 *) &self->m1C, (f32 *) &self->m38, (f32 *) scale);
            }
            PSMTXConcat(s->mA4->m9C, s->mA4->mCC, self->m44);
        } else {
            if (!(s->flags & 2)) {
                if (!(s->flags & 4)) axisToEuler((f32 *) &s->m34, (f32 *) s->m24);
                self->m1C.x = s->m34.x;
                self->m1C.y = s->m34.y;
                self->m1C.z = s->m34.z;
                self->m2C.x = s->m14.x;
                self->m2C.y = s->m14.y;
                self->m2C.z = s->m14.z;
                self->m38.x = s->m4.x;
                self->m38.y = s->m4.y;
                self->m38.z = s->m4.z;
            }
            if (!(s->flags & 6)) {
                if (jobjHasScale(self->parent)) {
                    scale = self->parent->m74;
                } else {
                    scale = NULL;
                }
                axisToMtxSRT((f32 *)self->m44, (f32 *)s->m24, &self->m2C.x, &self->m38.x, (u32)scale);
            } else {
                if (jobjHasScale(self->parent)) {
                    scale = self->parent->m74;
                } else {
                    scale = NULL;
                }
                HSD_MtxSRT((f32 *) self->m44, (f32 *) &self->m2C, (f32 *) &self->m1C, (f32 *) &self->m38, (f32 *) scale);
            }
        }
        if (!(s->flags & 2) && (s->flags & 0x20)) {
            PSMTXConcat(s->m74, self->m44, self->m44);
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->m44, self->m44, self->m44);
        } else if (s->mA4->mFC != 0) {
            PSMTXConcat((void *)s->mA4->mFC, self->m44, self->m44);
        }
        if (s->flags & 2) {
            B10BAC *target;
            if (self->m7C != NULL && (target = self->m7C->f18) != NULL) {
                V10BAC pos;
                jobjSetupMatrix(target);
                PSMTXMultVec((f32 (*)[4]) target->m44, (Vec *) &self->m38, (Vec *) &pos);
                *(f32 *)((u8 *)self + 0x50) = pos.x;
                *(f32 *)((u8 *)self + 0x60) = pos.y;
                *(f32 *)((u8 *)self + 0x70) = pos.z;
            }
        }
    } else {
        B10BAC *target;
        if (self->flags & 8) {
            if (self->parent != NULL && self->parent->m74 != NULL) {
                if (self->m74 == NULL) self->m74 = HSD_VecAlloc();
                *self->m74 = *self->parent->m74;
            } else if (self->m74 != NULL) {
                HSD_VecFree((s32)self->m74);
                self->m74 = NULL;
            }
        } else {
            if (self->m74 == NULL) self->m74 = HSD_VecAlloc();
            if (self->parent != NULL && self->parent->m74 != NULL) {
                self->m74->x = self->m2C.x * self->parent->m74->x;
                self->m74->y = self->m2C.y * self->parent->m74->y;
                self->m74->z = self->m2C.z * self->parent->m74->z;
            } else {
                *self->m74 = self->m2C;
            }
        }
        if (self->flags & 0x20000) {
            HSD_MtxSRTQuat((f32 *) self->m44, (f32 *) &self->m2C, &self->m1C, (f32 *) &self->m38, (f32 *) (jobjHasScale(self->parent) ? self->parent->m74 : NULL));
        } else {
            HSD_MtxSRT((f32 *) self->m44, (f32 *) &self->m2C, (f32 *) &self->m1C, (f32 *) &self->m38, (f32 *) (jobjHasScale(self->parent) ? self->parent->m74 : NULL));
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->m44, self->m44, self->m44);
        }
        if (self->m7C != NULL && (target = self->m7C->f18) != NULL) {
            V10BAC pos;
            jobjSetupMatrix(target);
            PSMTXMultVec((f32 (*)[4]) target->m44, (Vec *) &self->m38, (Vec *) &pos);
            *(f32 *)((u8 *)self + 0x50) = pos.x;
            *(f32 *)((u8 *)self + 0x60) = pos.y;
            *(f32 *)((u8 *)self + 0x70) = pos.z;
        }
    }
}

void jobjFindJoint(EObj *o) {
    ENode *n;
    ENode *first;
    s32 ok;
    s32 pad[2];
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
        first = o->dobj;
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

extern void jointInit();
void modelInitJoints(void *a0, s32 unused) {
    char *arg0 = a0;
    s32 i;
    for (i = 0; i < *(s32 *)(arg0 + 0x34); i++) {
        char *p;
        jointInit(*(char **)(arg0 + 0x38) + i * 0xB4, 0);
        jobjFindWanted = (*(s16 **)(arg0 + 0x24))[i + 1];
        jobjFindDObjWanted = (*(s16 **)(arg0 + 0x28))[i + 1];
        if (i >= **(s16 **)(arg0 + 0x24)) jobjFindWanted = -1;
        if (i >= **(s16 **)(arg0 + 0x28)) jobjFindDObjWanted = -1;
        *(char **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xA4) = arg0;
        if (jobjFindWanted >= 0 || jobjFindDObjWanted >= 0) {
            jobjFindIndex = 0;
            jobjFindDObjIndex = 0;
            jobjFindResult = 0;
            jobjFindDObjResult = 0;
            HSD_JObjWalkTree(*(void **)(arg0 + 0x30), jobjFindJoint, 0);
            *(void **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xA8) = jobjFindResult;
            *(void **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xB0) = jobjFindDObjResult;
            if (jobjFindWanted >= 0) {
                p = *(char **)((char *)jobjFindResult + 0x84);
                if (1.0f == *(f32 *)(p + 0x20) && 1.0f == *(f32 *)(p + 0x24) && 1.0f == *(f32 *)(p + 0x28)
                    && 0.0f == *(f32 *)(p + 0x2C) && 0.0f == *(f32 *)(p + 0x30) && 0.0f == *(f32 *)(p + 0x34)
                    && 0.0f == *(f32 *)(p + 0x14) && 0.0f == *(f32 *)(p + 0x18) && 0.0f == *(f32 *)(p + 0x1C)) {
                    PSMTXIdentity((f32 (*)[4]) (*(char **)(arg0 + 0x38) + i * 0xB4 + 0x74));
                } else {
                    *(u32 *)(*(char **)(arg0 + 0x38) + i * 0xB4) |= 0x20;
                    HSD_MtxSRT((f32 *) (*(char **)(arg0 + 0x38) + i * 0xB4 + 0x74), (f32 *) (p + 0x20), (f32 *) (p + 0x14), (f32 *) (p + 0x2C), 0);
                }
            }
        }
    }
    *(u32 *)*(char **)(arg0 + 0x38) |= 8;
}

void modelHookJoints(EOwner *p, s32 mode) {
    u8 sp[0x30];
    s32 i;
    PSMTXIdentity((f32 (*)[4]) sp);
    for (i = 0; i < p->count; i++) {
        ESlot *s = (ESlot *)((char *)p->slots + i * 0xB4);
        EObj *o = s->obj;
        if (o != NULL) {
            switch (mode) {
            case 0:
                HSD_JObjSetFlags(o, 0x10000 - 0x8000);
                s->link = o->id;
                o->id = s;
                o->vt->make_mtx = (void *)jobjMakeMtx;
                break;
            case 1:
                HSD_JObjClearFlags(o, 0x10000 - 0x8000);
                o->id = s->link;
                break;
            case 2:
                s->flags |= 6;
                break;
            case 3:
                s->flags &= ~6;
                break;
            }
        }
    }
}

void modelAnimate(EOwner *p, s32 arg1) {
    s32 off = 0;
    s32 i = 0;
    ESlot *s;
    EObj *o;
    for (; i < p->count; i++) {
        s = (ESlot *)((char *)p->slots + off);
        o = s->obj;
        if (o != NULL) {
            if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                s->flags &= ~0x1C0;
                if (o != NULL) {
                    if (!eobj_check(o)) {
                        HSD_JObjSetMtxDirtySub(o);
                    }
                }
            }
        }
        off += 0xB4;
    }
    if (p->flags & 0x40) {
        HSD_JObjAnimAll(p->jobj);
    } else {
        jobjCheckDependAll(p->jobj);
    }
}

void jobjUpdateMtx(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void modelUpdate(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    modelAnimate(p, 0);
    if (p->flags & 0x20) {
        HSD_JObjWalkTree(p->jobj, jobjUpdateMtx, 0);
    } else if (p->flags & 0x10) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            o = *(EObj **)((char *)p->slots + off + 0xA8);
            if (o != NULL) {
                if (o != NULL) {
                    if (eobj_check(o)) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            PSMTXCopy((f32 (*)[4]) (*(char **)((char *)s + 0xA8) + 0x44), (f32 (*)[4]) ((char *)p + 0x6C));
        }
    }
}

static inline void eowner_anim(EOwner *p) {
    if (p->flags & 0x40) {
        HSD_JObjAnimAll(p->jobj);
    } else {
        jobjCheckDependAll(p->jobj);
    }
}

static inline void eowner_set_mtx_dirty(EOwner *p) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        EObj *o = p->slots[i].obj;
        if (o != NULL) {
            EObj *jobj = o;
            if (jobj != NULL && !eobj_check(jobj)) {
                HSD_JObjSetMtxDirtySub(jobj);
            }
        }
    }
}

static inline void eowner_copy_mtx(EOwner *p) {
    if (p->slots != NULL && p->slots->obj != NULL) {
        PSMTXCopy((f32 (*)[4]) ((char *)p->slots->obj + 0x44), (f32 (*)[4]) ((char *)p + 0x6C));
    }
}

void modelUpdateAll(EOwner *p) {
    eowner_anim(p);
    eowner_set_mtx_dirty(p);
    HSD_JObjWalkTree(p->jobj, jobjUpdateMtx, 0);
    eowner_copy_mtx(p);
}

void modelUpdateRootMtx(void *a0, s32 arg1) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    T10BAC *owner = a0;
    S10BAC2 *s = owner->m38;
    O10BAC *obj = s->mA8;

    if (arg1 == 0) {
        void *dst = s->mA4->mCC;
        if (!(s->flags & 2)) {
            if (!(s->flags & 4)) {
                axisToEuler((f32 *)&s->m34, (f32 *)s->m24);
            }
            obj->m1C.x = s->m34.x;
            obj->m1C.y = s->m34.y;
            obj->m1C.z = s->m34.z;
            obj->m2C.x = s->m14.x;
            obj->m2C.y = s->m14.y;
            obj->m2C.z = s->m14.z;
            obj->m38.x = s->m4.x;
            obj->m38.y = s->m4.y;
            obj->m38.z = s->m4.z;
        }
        if (!(s->flags & 6)) {
            axisToMtxSRT(dst, (f32 *)s->m24, &obj->m2C.x, &obj->m38.x, (u32)(jobjHasScale(obj->parent) ? obj->parent->m74 : NULL));
        } else {
            HSD_MtxSRT(dst, (f32 *) &obj->m2C, (f32 *) &obj->m1C, (f32 *) &obj->m38, (f32 *) ((u32)(jobjHasScale(obj->parent) ? obj->parent->m74 : NULL)));
        }
    }
    if (s->flags & 8) {
        PSMTXConcat(s->mA4->m9C, s->mA4->mCC, obj->m44);
    }
    if (obj->parent != NULL) {
        PSMTXConcat(obj->parent->m44, obj->m44, obj->m44);
    } else if (owner->mFC != 0) {
        PSMTXConcat((void *)owner->mFC, obj->m44, obj->m44);
    }
    s->flags |= 0x1D0;
}

static inline f32 tbl_sin(s32 angle) {
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return sinTable[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

void modelSetAngle(char *o, int angle) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    f32 x, y, z;
    char *s = *(char **)(o + 0x38);
    char *m = *(char **)(s + 0xA8);

    if (!(*(u32 *)s & 0x10)) {
        jointMakeMtx(m, s, *(char **)(s + 0xA4) + 0xCC);
        modelUpdateRoot(o, s, m);
    }
    x = *(f32 *)(m + 0x50);
    y = *(f32 *)(m + 0x60);
    z = *(f32 *)(m + 0x70);
    if (*(u32 *)o & 0x400) {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        *(f32 *)(o + 0x9C) = cs;
        *(f32 *)(o + 0xA0) = 0.0f;
        *(f32 *)(o + 0xA4) = sn;
        *(f32 *)(o + 0xAC) = 0.0f;
        *(f32 *)(o + 0xB0) = 1.0f;
        *(f32 *)(o + 0xB4) = 0.0f;
        *(f32 *)(o + 0xBC) = -sn;
        *(f32 *)(o + 0xC0) = 0.0f;
        *(f32 *)(o + 0xC4) = cs;
        {
            char *m2;
            char *s2 = *(char **)(o + 0x38);
            m2 = *(char **)(s2 + 0xA8);
            modelUpdateRoot(o, s2, m2);
        }
        *(f32 *)(o + 0xA8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xB8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xC8) += z - *(f32 *)(m + 0x70);
        F123_tail2(o);
    } else {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        *(f32 *)(o + 0x9C) = 1.0f;
        *(f32 *)(o + 0xA0) = 0.0f;
        *(f32 *)(o + 0xA4) = 0.0f;
        *(f32 *)(o + 0xAC) = 0.0f;
        *(f32 *)(o + 0xB0) = cs;
        *(f32 *)(o + 0xB4) = -sn;
        *(f32 *)(o + 0xBC) = 0.0f;
        *(f32 *)(o + 0xC0) = sn;
        *(f32 *)(o + 0xC4) = cs;
        {
            char *s2 = *(char **)(o + 0x38);
            char *m2 = *(char **)(s2 + 0xA8);
            modelUpdateRoot(o, s2, m2);
        }
        *(f32 *)(o + 0xC8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xA8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xB8) += z - *(f32 *)(m + 0x70);
        F123_tail2(o);
    }
}

static inline void owner_concat(void *a0) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    T10BAC *owner = a0;
    O10BAC *obj;
    S10BAC2 *s = owner->m38;

    obj = s->mA8;
    if (s->flags & 8) {
        PSMTXConcat(s->mA4->m9C, s->mA4->mCC, obj->m44);
    }
    if (obj->parent != NULL) {
        PSMTXConcat(obj->parent->m44, obj->m44, obj->m44);
    } else if (owner->mFC != 0) {
        PSMTXConcat((void *)owner->mFC, obj->m44, obj->m44);
    }
    s->flags |= 0x1D0;
}

static inline void owner_setup(void *a0) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    T10BAC *owner = a0;
    S10BAC2 *s = owner->m38;
    O10BAC *obj = s->mA8;

    if (!(s->flags & 0x10)) {
        jointMakeMtx(obj, s, s->mA4->mCC);
        if (s->flags & 8) {
            PSMTXConcat(s->mA4->m9C, s->mA4->mCC, obj->m44);
        }
        if (obj->parent != NULL) {
            PSMTXConcat(obj->parent->m44, obj->m44, obj->m44);
        } else if (owner->mFC != 0) {
            PSMTXConcat((void *)owner->mFC, obj->m44, obj->m44);
        }
        s->flags |= 0x1D0;
    }
}

static inline void mtx_concat_rot_y(void *mtx, f32 sn, f32 cs) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    f32 rot[3][4];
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

static inline void mtx_concat_rot_x(void *mtx, f32 sn, f32 cs) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    f32 rot[3][4];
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

void modelRotate(char *o, int angle) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    f32 x, y, z;
    char *m = *(char **)(*(char **)(o + 0x38) + 0xA8);

    owner_setup(o);
    x = *(f32 *)(m + 0x50);
    y = *(f32 *)(m + 0x60);
    z = *(f32 *)(m + 0x70);
    if (*(u32 *)o & 0x400) {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        mtx_concat_rot_y(o + 0x9C, sn, cs);
        owner_concat(o);
        *(f32 *)(o + 0xA8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xB8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xC8) += z - *(f32 *)(m + 0x70);
        F123_tail2(o);
    } else {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        mtx_concat_rot_x(o + 0x9C, sn, cs);
        owner_concat(o);
        *(f32 *)(o + 0xC8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xA8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xB8) += z - *(f32 *)(m + 0x70);
        F123_tail2(o);
    }
}

void modelSetPos(u8 *o, f32 *arg1) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    f32 v[3];
    if (*(u32 *)o & 0x400) {
        modelGetPos(o, v);
        *(f32 *)(o + 0xA8) += arg1[0] - v[0];
        *(f32 *)(o + 0xB8) += arg1[1] - v[1];
        *(f32 *)(o + 0xC8) += arg1[2] - v[2];
        F123_tail(o);
    } else {
        modelGetPos(o, v);
        *(f32 *)(o + 0xC8) += arg1[0] - v[0];
        *(f32 *)(o + 0xA8) += arg1[1] - v[1];
        *(f32 *)(o + 0xB8) += arg1[2] - v[2];
        F123_tail2(o);
    }
}

void modelMove(u8 *arg0, f32 *arg1) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    if (*(u32 *)arg0 & 0x400) {
        *(f32 *)(arg0 + 0xA8) += arg1[0];
        *(f32 *)(arg0 + 0xB8) += arg1[1];
        *(f32 *)(arg0 + 0xC8) += arg1[2];
        F123_tail(arg0);
    } else {
        *(f32 *)(arg0 + 0xC8) += arg1[0];
        *(f32 *)(arg0 + 0xA8) += arg1[1];
        *(f32 *)(arg0 + 0xB8) += arg1[2];
        F123_tail2(arg0);
    }
}

s32 modelGetAngle(void *arg0) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        jointMakeMtx(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            PSMTXConcat(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            PSMTXConcat(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            PSMTXConcat(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    return mathAtan2(*(f32 *)(q + 0x6C), *(f32 *)(q + 0x4C));
}

void modelGetPos(void *arg0, f32 *arg1) {
    extern void PSMTXConcat(void *, void *, void *); /* used differently here than in its header */
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        jointMakeMtx(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            PSMTXConcat(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            PSMTXConcat(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            PSMTXConcat(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    arg1[0] = *(f32 *)(q + 0x50);
    arg1[1] = *(f32 *)(q + 0x60);
    arg1[2] = *(f32 *)(q + 0x70);
}

void modelCopyPose(u8 *dst, u8 *src, s32 count) {
    s32 pad[2];
    V3_8001295C *d, *s;
    V3_8001295C *d2, *s2;
    V3_8001295C *d3, *s3;
    V4_8001295C *d4, *s4;
    s32 off;
    s32 i;
    PSMTXCopy((f32 (*)[4]) (src + 0x3C), (f32 (*)[4]) (dst + 0x3C));
    PSMTXCopy((f32 (*)[4]) (src + 0x9C), (f32 (*)[4]) (dst + 0x9C));
    PSMTXCopy((f32 (*)[4]) (src + 0xCC), (f32 (*)[4]) (dst + 0xCC));
    i = 0;
    off = 0;
    pad[0] = 0;
    for (; i < count; i++) {
        PSMTXCopy((f32 (*)[4]) (*(u8 **)(*(u8 **)(src + 0x38) + off + 0xA8) + 0x44), (f32 (*)[4]) (*(u8 **)(*(u8 **)(dst + 0x38) + off + 0xA8) + 0x44));
        s = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 4);
        d = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 4);
        d->x = s->x; d->y = s->y; d->z = s->z;
        s2 = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x14);
        d2 = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x14);
        d2->x = s2->x; d2->y = s2->y; d2->z = s2->z;
        s3 = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x34);
        d3 = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x34);
        d3->x = s3->x; d3->y = s3->y; d3->z = s3->z;
        s4 = (V4_8001295C *)(*(u8 **)(src + 0x38) + off + 0x24);
        d4 = (V4_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x24);
        d4->x = s4->x; d4->y = s4->y; d4->z = s4->z; d4->w = s4->w;
        off += 0xB4;
    }
}

extern f32 jobjShiftMtx[];
void jobjShiftPos(f32 *o) {
    f32 *t = jobjShiftMtx;
    if (jobjFindIndex < 0) {
        if (jobjFindResult == o) {
            jobjFindIndex = 1;
        }
        return;
    }
    o[0x14] += t[3];
    o[0x18] += t[7];
    o[0x1C] += t[11];
    jobjFindIndex++;
}

void modelShiftJoints(char *arg0) {
    char *p = *(char **)(arg0 + 0x38);
    f32 *t = jobjShiftMtx;
    if (p != NULL) {
        char *q = *(char **)(p + 0xA8);
        if (q != NULL) {
            t[3] = *(f32 *)(q + 0x50) - *(f32 *)(arg0 + 0x78);
            t[7] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x60) - *(f32 *)(arg0 + 0x88);
            t[11] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x70) - *(f32 *)(arg0 + 0x98);
            jobjFindIndex = -1;
            jobjFindResult = *(void **)(*(char **)(arg0 + 0x38) + 0xA8);
            HSD_JObjWalkTree(*(void **)(arg0 + 0x30), jobjShiftPos, 0);
            PSMTXCopy((f32 (*)[4]) (*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x44), (f32 (*)[4]) (arg0 + 0x6C));
        }
    }
}

typedef struct { u32 flags; u8 pad[0xA4]; void *obj; u8 pad2[8]; } E14Ent;
typedef struct { u32 flags; u8 pad[0x30]; s32 count; E14Ent *ents; } E14Grp;
typedef struct { u8 pad[0x28]; u32 hsd_obj; } E14Obj;

typedef struct ModelColor {
    u8 r, g, b, a;
} ModelColor;

typedef struct ModelChan {
    struct ModelChan *next;
    s32 chan;
    u32 flags;
    ModelColor amb_color;
    ModelColor mat_color;
    u8 enable;
    s32 amb_src;
    s32 mat_src;
    s32 light_mask;
    s32 diff_fn;
    s32 attn_fn;
    void *aobj;
} ModelChan;

typedef struct ModelTevDesc {
    struct ModelTevDesc *next;
    u32 flags;
    s32 stage;
    s32 coord;
    s32 map;
    s32 color;
    s32 clr_op;
    s32 clr_a, clr_b, clr_c, clr_d;
    s32 clr_scale;
    s32 clr_bias;
    u8 clr_clamp;
    s32 clr_out_reg;
    s32 alpha_op;
    s32 alpha_a, alpha_b, alpha_c, alpha_d;
    s32 alpha_scale;
    s32 alpha_bias;
    u8 alpha_clamp;
    s32 alpha_out_reg;
    s32 mode;
    s32 ras_swap;
    s32 tex_swap;
    s32 kcsel;
    s32 kasel;
} ModelTevDesc;

typedef struct ModelPEDesc {
    u8 flags;
    u8 ref0;
    u8 ref1;
    u8 dst_alpha;
    u8 type;
    u8 src_factor;
    u8 dst_factor;
    u8 logic_op;
    u8 z_comp;
    u8 alpha_comp0;
    u8 alpha_op;
    u8 alpha_comp1;
} ModelPEDesc;

static ModelChan const_chan = {
    NULL, 4, 0, { 0x80, 0x80, 0x80, 0x40 }, { 0xFF, 0xFF, 0xFF, 0xFF }, 0, 0, 0, 0, 2, 2, NULL,
};

static ModelChan light_chan = {
    NULL, 4, 0, { 0x80, 0x80, 0x80, 0x40 }, { 0xFF, 0xFF, 0xFF, 0xFF }, 1, 0, 0, 0, 2, 2, NULL,
};

static ModelTevDesc const_tev = {
    NULL, 1, 0, 0xFF, 0xFF, 4,
    0, 15, 15, 15, 10, 0, 0, 1, 0,
    0, 7, 7, 7, 5, 0, 0, 1, 0,
    0, 0, 0, 0, 0,
};

static ModelPEDesc blend_pe = { 0x39, 0, 0, 0, 1, 4, 5, 15, 3, 7, 0, 7 };
static ModelPEDesc blend_noz_pe = { 0x19, 0, 0, 0, 1, 4, 5, 15, 3, 7, 0, 7 };
static ModelPEDesc add_pe = { 0x39, 0, 0, 0, 1, 4, 1, 15, 3, 7, 0, 7 };
static ModelPEDesc add_noz_pe = { 0x19, 0, 0, 0, 1, 4, 1, 15, 3, 7, 0, 7 };

static inline u32 getJObj(E14Obj *gobj) {
    return gobj->hsd_obj;
}

void modelDrawFlat(void *arg0, u8 r, u8 g, u8 b, u8 a, s32 mode) {
    extern void HSD_SetupTevStageAll(void *);
    extern void HSD_SetupChannelAll(void *);
    extern void HSD_JObjDispAll(u32, int, int, int);
    E14Obj *gobj = arg0;
    u32 jobj;

    HSD_StateInitTev();
    HSD_SetupTevStageAll(&const_tev);
    HSD_StateSetNumTexGens();
    switch (mode & 0xF0) {
    case 0:
        HSD_SetupPEMode(0, (s32) &blend_pe);
        break;
    case 0x10:
        HSD_SetupPEMode(0, (s32) &blend_noz_pe);
        break;
    case 0x20:
        HSD_SetupPEMode(0, (s32) &add_pe);
        break;
    default:
    case 0x30:
        HSD_SetupPEMode(0, (s32) &add_noz_pe);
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
    HSD_JObjDispAll(jobj, 0, 5, 0x4000000);
}

extern s32 gobjGetRenderPass(s32);
extern void HSD_JObjDispAll(u32, int, int, int);

static inline void dispJObj(E14Obj *gobj, u32 pass) {
    u32 jobj = gobj->hsd_obj;
    HSD_JObjDispAll(jobj, 0, gobjGetRenderPass(pass), 0);
}

void modelDrawGroup(E14Grp *grp, E14Obj *gobj, u32 pass) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    s32 i;

    if (grp->flags & 0x1000) {
        if (pass == 2) {
            modelDrawFlat(gobj, 0x80, 0x80, 0x80, 0x80, 0x120);
        }
    } else if (pass == 2) {
        dispJObj(gobj, pass);
        for (i = 0; i < grp->count; i++) {
            if (grp->ents[i].flags & 0x10000) {
                HSD_JObjClearFlagsAll(grp->ents[i].obj, 0x10);
            }
            if (grp->ents[i].flags & 0x20000) {
                HSD_JObjSetFlagsAll(grp->ents[i].obj, 0x10);
            }
        }
        modelDrawFlat(gobj, 0x80, 0x80, 0x80, 0x20, 0x10);
    } else {
        dispJObj(gobj, pass);
    }
}

extern s32 gobjGetRenderPass(s32);
void modelGXProc(void *arg0, u32 arg1) {
    extern u8 videoConfig[];
    u32 *p;
    s32 v;
    s32 t;
    if ((p = ((u32 **)arg0)[0x2C / 4]) != NULL) {
        if ((*p & 3) == 0) {
            if (*p & 0x80) {
                fogOff();
            } else {
                fogOn();
            }
            t = *(s32 *)(videoConfig + 0x34);
            v = t;
            if (t == 0) {
                if (*p & 0x100) {
                    v = 1;
                }
            }
            zlistSetMode(v, 0);
            goto tail;
        }
    } else {
tail:
        if (*p & 0x2000) {
            modelDrawGroup((void *)p, arg0, arg1);
            return;
        }
        if (*p & 0x800) {
            modelShowDObj(p, p[0x10C / 4], 0);
            modelShowOtherDObjs(p, p[0x10C / 4], 1);
        }
        if (*p & 0x1000) {
            if (arg1 == 2) {
                modelDrawFlat(arg0, 0x80, 0x80, 0x80, 0x80, 0x120);
            }
        } else {
            u32 t = *(u32 *)((char *)arg0 + 0x28);
            HSD_JObjDispAll(t, 0, gobjGetRenderPass(arg1), 0);
        }
    }
}

void modelFreeUserData(void) {

}

extern void *modelShowExceptObj;
extern s32 modelShowMode;
void modelSetGObjData(void *arg0, void *arg1) {
    GObj_InitUserData(arg0, 1, modelFreeUserData, arg1);
}

void modelShowDObj(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    void *o;
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    o = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    switch (mode) {
    case 0: HSD_DObjSetFlags(o, 1); break;
    case 1: HSD_DObjClearFlags(o, 1); break;
    }
}

void jobjShowOtherDObjs(void) {
    char pad[0x18];
    void *p = (void *) HSD_JObjGetDObj();
    while (p != NULL) {
        if (p == modelShowExceptObj) {
            p = p != NULL ? *(void **)((char *)p + 4) : NULL;
            continue;
        }
        switch (modelShowMode) {
        case 0: HSD_DObjSetFlags(p, 1); break;
        case 1: HSD_DObjClearFlags(p, 1); break;
        }
        p = p != NULL ? *(void **)((char *)p + 4) : NULL;
    }
}

void modelShowOtherDObjs(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    modelShowExceptObj = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    modelShowMode = mode;
    HSD_JObjWalkTree(*(void **)((char *)arg0 + 0x30), jobjShowOtherDObjs, 0);
}

s32 camCreate(s32 arg0, s32 unused1) {
    extern void HSD_CObjSetAspect(f32);
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = *(void **)((char *)arg0 + 0x1C);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = (s32) HSD_CObjLoadDesc((void **) *temp_r3_2);
    HSD_CObjSetAspect(1.27f);
    psSetCamera(temp_r31);
    return temp_r31;
}

s32 camLoad(s32 arg0, s32 arg1) {
    extern void HSD_CObjSetAspect(f32);
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = assetLoad(arg0, arg1 | 1);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = (s32) HSD_CObjLoadDesc((void **) *temp_r3_2);
    HSD_CObjSetAspect(1.27f);
    psSetCamera(temp_r31);
    return temp_r31;
}

s32 fn_80013258(u32 unused0) {
    return 0;
}

s32 camFreeAll(void) {
    extern void *gobjFind(s32);
    extern void HSD_GObjFree(void *);
    s32 n = 0;
    u8 *p;
    for (;;) {
        p = gobjFind(0);
        if (p == NULL) break;
        psSetCamera(0);
        p[6] = 0xFF;
        HSD_GObjFree(p);
        n++;
    }
    return n;
}

void camGXProc(u8 *arg0) {
    extern void HSD_FogSet(s32);
    extern u8 videoConfig[];
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent((char *) (*(s32 *)(arg0 + 0x28))) != 0) {
        gobjRunGXLinks((char *) arg0, 7);
        zlistSetMode(*(s32 *)(videoConfig + 0x34), *(s32 *)(videoConfig + 0x38));
        HSD_CObjEndCurrent();
        fn_800C9E48(arg0);
        parDraw((char *) arg0);
        primRender((char *) arg0);
        HSD_LObjDeleteCurrentAll(0);
        HSD_FogSet(0);
    }
}
