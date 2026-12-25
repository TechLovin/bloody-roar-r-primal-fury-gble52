/* 0x80016DE4-0x80017E34. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_8000984C.h"
#include "auto/text_80016DE4.h"
#include "auto/text_80017E34.h"
#include "auto/text_8003B800.h"
#include "auto/text_800B083C.h"
#include "game/d_put.h"
#include "dolphin/mtx.h"

typedef struct { f32 a, b, c, d; } V4_17;
typedef struct { f32 x, y, z; } V3_17;


/* sysWork: the shape a search found and its set */
typedef struct ColWork {
    u8 pad0[0x60];
    s32 index;
    u8 pad64[0x860 - 0x64];
    ColSet *set;
    ColShape *shape;
    u8 pad868[0xF60 - 0x868];
    f32 sum[4];
} ColWork;

/* debug report, compiled out in this build */
#define COL_REPORT (void)

/* insert p in front of h's first node */
static inline void link_node(ColSet *p, ColSet *h, s32 *cnt) {
    h->next->prev = p;
    p->self = p;
    p->prev = h;
    p->next = h->next;
    h->next = p;
    (*cnt)++;
}

/* take p out of its list, if it's in one */
static inline void unlink_node(ColSet *p, s32 *cnt) {
    ColSet *prev = p->prev;
    ColSet *next;
    if (prev != NULL) {
        next = p->next;
        prev->next = next;
        next->prev = prev;
        p->prev = NULL;
        (*cnt)--;
    }
}

static inline void set_v3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void copy_v3(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline void clear_v3(f32 *v) {
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

/* vector along x, used to measure a matrix's scale */
static inline void set_x4(f32 *v, f32 x) {
    v[0] = x;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 0.0f;
}

static inline void sum_v3(V3_17 *dst, V3_17 *a, V3_17 *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void scale_v3(V3_17 *dst, V3_17 *src, f32 s) {
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

static inline void normalize_v3(V3_17 *dst, V3_17 *src) {
    f32 len = PSVECMag((Vec *) src);
    if (0.0f != len) {
        scale_v3(dst, src, 1.0f / len);
    }
}

static inline void clear_v4(V4_17 *v) {
    f32 z = 0.0f;
    v->a = z;
    v->b = z;
    v->c = z;
    v->d = z;
}

static inline void init_node(ColSet *p, ColSet *h, s32 *cnt) {
    p->unk20 = 0;
    p->unk28 = 0;
    link_node(p, h, cnt);
    p->nextHit = NULL;
    clear_v4((V4_17 *)p->unk10);
    p->unk2C = 0;
    p->flags = 0;
}

ColSet *colSetCreate(s32 arg0, ColList *arg1) {
    ColSet *p;
    s32 i;
    p = (ColSet *) (heapAlloc((Blk **) mainHeap, arg0 * sizeof(ColShape) + sizeof(ColSet)));
    if (p == NULL) return NULL;
    init_node(p, (ColSet *)arg1, &arg1->count);
    p->count = arg0;
    p->shapes = (ColShape *)(p + 1);
    for (i = 0; i < p->count; i++) {
        p->shapes[i].flags = 3;
        p->shapes[i].mtx = NULL;
        p->shapes[i].id = 0;
        p->shapes[i].mtx2 = 0;
        clear_v4((V4_17 *)p->shapes[i].pos);
    }
    return p;
}

ColSet *colSetCreateIn(s32 arg0, ColList *arg1) {
    ColSet *p;
    s32 i;
    p = (ColSet *) (heapAlloc((Blk **) mainHeap, arg0 * sizeof(ColShape) + sizeof(ColSet)));
    if (p == NULL) return NULL;
    p->unk20 = 0;
    p->unk28 = 0;
    link_node(p, arg1->last, &arg1->count);
    p->nextHit = NULL;
    clear_v4((V4_17 *)p->unk10);
    p->unk2C = 0;
    p->flags = 0;
    p->count = arg0;
    p->shapes = (ColShape *)(p + 1);
    for (i = 0; i < p->count; i++) {
        p->shapes[i].flags = 3;
        p->shapes[i].mtx = NULL;
        p->shapes[i].id = 0;
        p->shapes[i].mtx2 = 0;
        clear_v4((V4_17 *)p->shapes[i].pos);
    }
    return p;
}

void colSetFree(ColSet *arg0, ColList *arg1) {
    unlink_node(arg0, &arg1->count);
    heapFree((Blk **) mainHeap, (Blk *) arg0);
}

void colSetEnable(ColSet *set, s32 mode) {
    s32 i;

    switch (mode) {
    case 0:
        for (i = 0; i < set->count; i++) {
            set->shapes[i].flags |= 1;
        }
        break;
    case 1:
        for (i = 0; i < set->count; i++) {
            if (set->shapes[i].flags & 0x3C) {
                set->shapes[i].flags &= ~1;
            }
        }
        break;
    case 2:
        for (i = 0; i < set->count; i++) {
            set->shapes[i].flags = 3;
        }
        break;
    }
}

void colSetBindJoints(ColSet *a, Model *b) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        ColShape *e = &a->shapes[i];
        void *r;
        e->flags &= ~2;
        if (e->flags & 0x3C) {
            ColShape *f = &a->shapes[i];
            s32 idx = f->id;
            r = NULL;
            if (idx < 0) {
                r = (u8 *)&sysWork;
            } else {
                char *t = (char *) b->joints[idx].jobj;
                if (t != NULL) r = t + 0x44;
            }
            f->mtx = r;
            a->shapes[i].mtx2 = 0;
            if (r == NULL) e->flags |= 2;
        } else {
            e->flags |= 2;
        }
    }
}

void colSetChangeFlags(ColSet *a, s32 mode, s32 mask) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        ColShape *e = &a->shapes[i];
        if (e->flags & mask) {
            switch (mode) {
            case 0: e->flags |= 1; break;
            case 1: e->flags &= ~1; break;
            case 2: e->flags |= 2; break;
            case 3: e->flags &= ~2; break;
            }
        }
    }
}

void colSetLink(ColSet *a, ColList *b) {
    f32 z;
    a->unk20 = 0;
    a->unk28 = 0;
    b->first->prev = a;
    a->self = a;
    a->prev = (ColSet *)b;
    a->next = b->first;
    b->first = a;
    b->count = b->count + 1;
    a->nextHit = NULL;
    z = 0.0f;
    a->unk10[0] = z;
    a->unk10[1] = z;
    a->unk10[2] = z;
    a->unk10[3] = z;
    a->unk2C = 0;
    a->flags = 0;
}

void colSetUnlink(ColSet *a, ColList *b) {
    unlink_node(a, &b->count);
}


/* draw a box, in world space when it has no matrix */
static inline void draw_box(void *mtx, f32 *min, f32 *max, u32 color, u32 flags) {
    if (mtx == NULL) {
        dbgDrawBox(0, (u8 *)&sysWork, min, max, color, flags);
    } else {
        dbgDrawBox(0, mtx, min, max, color, flags);
    }
}

void colSetDraw(ColSet *set, s32 arg1) {
    s32 i;
    s32 color = arg1;
    ColShape *e = set->shapes;

    for (i = 0; i < set->count; i++, e++) {
        if (e->flags & 3) continue;
        if (e->flags & 4) {
            f32 pos[3];
            if (e->mtx == NULL) {
                clear_v3(pos);
            } else {
                copy_v3(pos, e->start);
                PSMTXMultVec(e->mtx, (Vec *) pos, (Vec *) pos);
            }
            if (!(e->flags & 0x10000)) {
                dbgDrawCircle(0, pos, color, e->radius);
            } else {
                f32 r[4];
                set_x4(r, e->radius);
                mtxMultVecSR(r, e->mtx, r);
                dbgDrawCircle(0, pos, color, PSVECMag((Vec *) r));
            }
        } else if (e->flags & 8) {
            f32 start[3];
            f32 end[3];
            copy_v3(start, e->start);
            copy_v3(end, e->end);
            if (e->mtx != NULL) {
                PSMTXMultVec(e->mtx, (Vec *) start, (Vec *) start);
                if (!(e->flags & 0x10000000)) {
                    if (e->mtx2 != NULL && !(e->flags & 0x20000000)) {
                        PSMTXMultVec(e->mtx2, (Vec *) end, (Vec *) end);
                    } else {
                        void *mtx = e->mtx;
                        PSMTXMultVec(mtx, (Vec *) end, (Vec *) end);
                    }
                }
            }
            dbgDrawLine(0, start, end, color);
            if (e->radius > 0.0f) {
                if (!(e->flags & 0x10000)) {
                    dbgDrawCircle(0, start, color, e->radius);
                    dbgDrawCircle(0, end, color, e->radius);
                } else {
                    f32 r[4];
                    f32 len;
                    set_x4(r, e->radius);
                    mtxMultVecSR(r, e->mtx, r);
                    len = PSVECMag((Vec *) r);
                    dbgDrawCircle(0, start, color, len);
                    dbgDrawCircle(0, end, color, len);
                }
            }
        } else if (e->flags & 0x10) {
            draw_box(e->mtx, e->start, e->end, color, e->flags);
        } else if (e->flags & 0x20) {
            draw_box(e->mtx, e->start, e->end, color, e->flags);
        } else if (e->flags & 0x40) {
        } else if (e->flags & 0x80) {
        } else if (e->flags & 0x100) {
        } else if (e->flags & 0x200) {
            COL_REPORT("%x (%f, %f, %f)\n", e->flags, e->start[0], e->start[1], e->start[2]);
        }
    }
}

void colListDraw(s32 kinds, s32 skip, s32 color, ColList *list) {
    ColSet *p;
    ColSet *e;
    for (p = list->first; (e = p->self) != (ColSet *)1; p = p->next) {
        if (!(e->flags & skip) && (e->flags & kinds)) {
            s32 n = e->count;
            if (n != 0 && !(n & 0x80000000)) {
                colSetDraw(e, color);
            }
        }
    }
}

f32 colFindDeepest(ColList *list, Chr *unused) {
    f32 best = -1.0f;
    ColWork *g = (ColWork *)&sysWork;
    s32 i;
    ColSet *a = list->hits;
    ColShape *b;
    ColShape **out = &g->shape;
    *out = NULL;
    for (; a != NULL; a = a->nextHit) {
        b = a->shapes;
        for (i = 0; i < a->count; i++, b++) {
            if (!(b->flags & 3)) {
                f32 v = b->depth;
                if (best < v) {
                    *out = b;
                    best = v;
                    g->set = a;
                }
            }
        }
    }
    return best;
}

f32 colSumPush(ColList *list) {
    f32 d[4];
    ColWork *g = (ColWork *)&sysWork;
    f32 *x = &g->sum[0];
    f32 *y;
    f32 *z;
    ColShape **slot = &g->shape;
    f32 v = 0.0f;
    s32 i;
    ColSet *n = list->hits;
    ColShape *s;

    y = &x[1];
    z = &x[2];
    g->sum[0] = 0.0f;
    g->sum[1] = 0.0f;
    g->sum[2] = 0.0f;
    g->sum[3] = 0.0f;
    *slot = NULL;
    for (; n != NULL; n = n->nextHit) {
        s = n->shapes;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                v = s->depth;
                if (v > 0.0f) {
                    normalize_v3((V3_17 *)d, (V3_17 *)s->pos);
                    scale_v3((V3_17 *)d, (V3_17 *)d, v);
                    *x += d[0];
                    *y += d[1];
                    *z += d[2];
                    *slot = s;
                    g->set = n;
                }
            }
        }
    }
    return v;
}

extern void colProjectPointSide();
f32 colProjectPoint(f32 *point, ColList *list) {
    V4_17 *dst = (V4_17 *)((u8 *)&sysWork + 0xF60);
    V4_17 *src = (V4_17 *)&point;
    f32 ret;
    s32 i;
    ColSet *n;
    ColShape *s;
    for (n = list->hits; n != 0; n = n->nextHit) {
        s = n->shapes;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                ret = s->depth;
                if (0.0f != ret) {
                    if (s->flags & 0x10) colProjectPointSide(s, point, dst);
                    else if (s->flags & 0x20) fn_8001A3A4(s, point, dst);
                    else { dst->a = src->a; dst->b = src->b; dst->c = src->c; dst->d = src->d; }
                }
            }
        }
    }
    return ret;
}

f32 colFindNearest(f32 *point, ColList *list) {
    ColWork *g = (ColWork *)&sysWork;
    ColShape **ps = &g->shape;
    s32 *pi = &g->index;
    f32 best = 100000.0f;
    f32 v[3];
    f32 d;
    s32 i;
    ColSet *n = list->hits;
    ColShape *s;
    *ps = 0;
    *pi = 0;
    for (; n != 0; n = n->nextHit) {
        s = n->shapes;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && 0.0f != s->depth) {
                if (s->flags & 0xF0) {
                    d = PSVECDistance((Vec *) &point, (Vec *) (s->pos));
                } else {
                    f32 *q = s->mtx[0];
                    set_v3(v, q[3], q[7], q[11]);
                    d = PSVECDistance((Vec *) &point, (Vec *) v);
                }
                if (!(d > 10000.0) && best > d) {
                    *ps = s;
                    best = d;
                    g->set = n;
                    *pi = i;
                }
            }
        }
    }
    if (best == 100000.0) return -1.0f;
    return best;
}


/* a matrix's translation */
static inline void get_trans(f32 *v, f32 *m) {
    set_v3(v, m[3], m[7], m[11]);
}


f32 colFindGround(f32 *point, ColList *list, f32 maxY) {
    ColWork *g = (ColWork *)&sysWork;
    ColShape **ps = &g->shape;
    s32 *pi = &g->index;
    f32 best = 100000.0f;
    f32 v1[3];
    f32 v2[3];
    f32 d;
    s32 i;
    ColSet *n = list->hits;
    ColShape *s;
    s32 ok;
    *ps = 0;
    *pi = 0;
    for (; n != 0; n = n->nextHit) {
        s = n->shapes;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && 0.0f != s->depth) {
                ok = 0;
                if ((s->flags & 0x10) && (s->flags & 0x8000000)) {
                    ok = 1;
                    get_trans(v1, s->mtx[0]);
                    sum_v3((V3_17 *)s->pos, (V3_17 *)v1, (V3_17 *)s->end);
                } else if ((s->flags & 0x20) && (s->flags & 0x4000000)) {
                    ok = 1;
                    get_trans(v2, s->mtx[0]);
                    sum_v3((V3_17 *)s->pos, (V3_17 *)v2, (V3_17 *)s->start);
                }
                if (ok && s->pos[1] < maxY) {
                    d = point[1] - s->pos[1];
                    if (!(d <= -0.0001f) && best > d) {
                        *ps = s;
                        best = d;
                        g->set = n;
                        *pi = i;
                    }
                }
            }
        }
    }
    if (best == 100000.0) return -1.0f;
    return best;
}

ColSet *colTestShape(ColSet *set, s32 index, s32 kinds, s32 skip, ColList *list) {
    s32 f;
    ColSet *q;
    ColSet *e;
    ColSet *p;
    ColShape *shape;
    list->hitCount = 0;
    list->hits = NULL;
    if (set == NULL) {
        return NULL;
    }
    f = set->count;
    if (f == 0 || (f & 0x80000000)) {
        return NULL;
    }
    shape = &set->shapes[index];
    if (shape->flags & 3) {
        return NULL;
    }
    for (p = list->first; (e = p->self) != (ColSet *)1; p = p->next) {
        q = e;
        f = e->flags;
        if ((f & skip) == 0 && (f & kinds) != 0) {
            if (e != set || (e->unk2C & 0x40000000)) {
                e->nextHit = NULL;
                if (colTestSet(q, set, shape)) {
                    e->nextHit = list->hits;
                    list->hits = e;
                    list->hitCount++;
                }
            }
        }
    }
    return list->hits;
}

ColSet *colTestShapeList(ColShape *shape, s32 kinds, s32 skip, ColList *list) {
    ColSet *e;
    ColSet *p;
    ColSet *q;
    s32 f;
    list->hitCount = 0;
    list->hits = NULL;
    if (shape->flags & 3) {
        return NULL;
    }
    for (p = list->first; (e = p->self) != (ColSet *)1; p = p->next) {
        q = e;
        f = e->flags;
        if ((f & skip) == 0 && (f & kinds) != 0) {
            e->nextHit = NULL;
            if (colTestSet(q, NULL, shape)) {
                e->nextHit = list->hits;
                list->hits = e;
                list->hitCount++;
            }
        }
    }
    return list->hits;
}
