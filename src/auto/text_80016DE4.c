/* 0x80016DE4-0x80017E34. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct G16 {
    struct G16 *self;
    struct G16 *owner;
    struct G16 *next;
    s32 unkC;
    f32 f10, f14, f18, f1C;
    s32 unk20;
    s32 pad24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 count;
    s32 pad38;
    u8 *ents;
} G16;
typedef struct O16 {
    s32 pad[2];
    G16 *head;
    s32 pad2[2];
    s32 cnt;
} O16;
typedef struct L16 { s32 pad0; G16 *head; s32 pad8[3]; s32 cnt; } L16;
extern f32 PSVECDistance(f32 *, f32 *);
typedef struct { f32 a, b, c, d; } V4_17;
typedef struct { f32 x, y, z; } V3_17;

typedef struct Sub17 { u32 flags; u8 pad[0xC]; f32 dir[3]; f32 f1C; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
extern f32 lbl_802002D4;
extern s32 colTestSet(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
typedef struct F7Ent { u32 flags; void *ptr; s32 id; s32 unkC; char pad[0x30]; } F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
/* collision shape: same 0x40 bytes as F7Ent, seen by the debug drawing */
typedef struct ColShape {
    u32 flags;
    void *mtx;
    s32 id;
    void *mtx2;
    f32 pos[3];
    f32 f1C;
    f32 start[3];
    f32 radius;
    f32 end[3];
    s32 pad3C;
} ColShape;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
extern char lbl_801A8760[];
extern int heapAlloc();
extern u8 lbl_801A8D78[];
void heapFree();
int heapAlloc();
extern void heapFree(void *, s32);

/* debug report, compiled out in this build */
#define COL_REPORT (void)

/* insert p in front of h's first node */
static inline void link_node(G16 *p, G16 *h, s32 *cnt) {
    h->next->owner = p;
    p->self = p;
    p->owner = h;
    p->next = h->next;
    h->next = p;
    (*cnt)++;
}

/* take p out of its list, if it's in one */
static inline void unlink_node(G16 *p, s32 *cnt) {
    G16 *owner = p->owner;
    G16 *next;
    if (owner != NULL) {
        next = p->next;
        owner->next = next;
        next->owner = owner;
        p->owner = NULL;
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
    f32 len = PSVECMag(src);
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

static inline void init_node(G16 *p, G16 *h, s32 *cnt) {
    p->unk20 = 0;
    p->unk28 = 0;
    link_node(p, h, cnt);
    p->unkC = 0;
    clear_v4((V4_17 *)&p->f10);
    p->unk2C = 0;
    p->unk30 = 0;
}

G16 *colSetCreate(s32 arg0, O16 *arg1) {
    extern char lbl_801A8760[];
    extern void *heapAlloc(void *, s32);
    G16 *p;
    s32 i;
    p = heapAlloc(lbl_801A8760, (arg0 << 6) + 0x40);
    if (p == NULL) return NULL;
    init_node(p, (G16 *)arg1, &arg1->cnt);
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    for (i = 0; i < p->count; i++) {
        ((F7Ent *)p->ents)[i].flags = 3;
        ((F7Ent *)p->ents)[i].ptr = NULL;
        ((F7Ent *)p->ents)[i].id = 0;
        ((F7Ent *)p->ents)[i].unkC = 0;
        clear_v4((V4_17 *)((F7Ent *)p->ents)[i].pad);
    }
    return p;
}

G16 *colSetCreateIn(s32 arg0, L16 *arg1) {
    extern char lbl_801A8760[];
    extern void *heapAlloc(void *, s32);
    G16 *p;
    s32 i;
    p = heapAlloc(lbl_801A8760, (arg0 << 6) + 0x40);
    if (p == NULL) return NULL;
    p->unk20 = 0;
    p->unk28 = 0;
    link_node(p, arg1->head, &arg1->cnt);
    p->unkC = 0;
    clear_v4((V4_17 *)&p->f10);
    p->unk2C = 0;
    p->unk30 = 0;
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    for (i = 0; i < p->count; i++) {
        ((F7Ent *)p->ents)[i].flags = 3;
        ((F7Ent *)p->ents)[i].ptr = NULL;
        ((F7Ent *)p->ents)[i].id = 0;
        ((F7Ent *)p->ents)[i].unkC = 0;
        clear_v4((V4_17 *)((F7Ent *)p->ents)[i].pad);
    }
    return p;
}

void colSetFree(G16 *arg0, O16 *arg1) {
    extern char lbl_801A8760[];
    void heapFree(void *, void *);
    unlink_node(arg0, &arg1->cnt);
    heapFree(lbl_801A8760, arg0);
}

void colSetEnable(F7Set *set, s32 mode) {
    s32 i;

    switch (mode) {
    case 0:
        for (i = 0; i < set->count; i++) {
            set->ents[i].flags |= 1;
        }
        break;
    case 1:
        for (i = 0; i < set->count; i++) {
            if (set->ents[i].flags & 0x3C) {
                set->ents[i].flags &= ~1;
            }
        }
        break;
    case 2:
        for (i = 0; i < set->count; i++) {
            set->ents[i].flags = 3;
        }
        break;
    }
}

void colSetBindJoints(F7Set *a, F7Src *b) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        F7Ent *e = &a->ents[i];
        void *r;
        e->flags &= ~2;
        if (e->flags & 0x3C) {
            F7Ent *f = &a->ents[i];
            s32 idx = f->id;
            r = NULL;
            if (idx < 0) {
                r = lbl_801A8D78;
            } else {
                char *t = b->recs[idx].p;
                if (t != NULL) r = t + 0x44;
            }
            f->ptr = r;
            a->ents[i].unkC = 0;
            if (r == NULL) e->flags |= 2;
        } else {
            e->flags |= 2;
        }
    }
}

void colSetChangeFlags(F7Set *a, s32 mode, s32 mask) {
    s32 i;
    for (i = 0; i < a->count; i++) {
        F7Ent *e = &a->ents[i];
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

void colSetLink(F7NodeA *a, F7ListA *b) {
    extern f32 lbl_802002D0;
    f32 z;
    a->unk20 = 0;
    a->unk28 = 0;
    b->tail->prev = a;
    a->unk0 = (s32)a;
    a->prev = (F7NodeA *)b;
    a->next = b->tail;
    b->tail = a;
    b->count = b->count + 1;
    a->unkC = 0;
    z = 0.0f;
    a->f10 = z;
    a->f14 = z;
    a->f18 = z;
    a->f1C = z;
    a->unk2C = 0;
    a->unk30 = 0;
}

extern f32 lbl_802002D0;
void colSetUnlink(G16 *a, O16 *b) {
    unlink_node(a, &b->cnt);
}

extern void PSMTXMultVec(void *, f32 *, f32 *);

extern void dbgDrawBox(s32, void *, f32 *, f32 *, u32, u32);
/* draw a box, in world space when it has no matrix */
static inline void draw_box(void *mtx, f32 *min, f32 *max, u32 color, u32 flags) {
    if (mtx == NULL) {
        dbgDrawBox(0, lbl_801A8D78, min, max, color, flags);
    } else {
        dbgDrawBox(0, mtx, min, max, color, flags);
    }
}

void colSetDraw(LstEnt *p0, s32 arg1) {
    extern void mtxMultVecSR(f32 *, void *, f32 *);
    extern void dbgDrawCircle(s32, f32 *, s32, f32);
    extern void dbgDrawLine(s32, f32 *, f32 *, s32);
    s32 i;
    s32 color = arg1;
    ColShape *e = (ColShape *)((F7Set *)p0)->ents;

    for (i = 0; i < ((F7Set *)p0)->count; i++, e++) {
        if (e->flags & 3) continue;
        if (e->flags & 4) {
            f32 pos[3];
            if (e->mtx == NULL) {
                clear_v3(pos);
            } else {
                copy_v3(pos, e->start);
                PSMTXMultVec(e->mtx, pos, pos);
            }
            if (!(e->flags & 0x10000)) {
                dbgDrawCircle(0, pos, color, e->radius);
            } else {
                f32 r[4];
                set_x4(r, e->radius);
                mtxMultVecSR(r, e->mtx, r);
                dbgDrawCircle(0, pos, color, PSVECMag(r));
            }
        } else if (e->flags & 8) {
            f32 start[3];
            f32 end[3];
            copy_v3(start, e->start);
            copy_v3(end, e->end);
            if (e->mtx != NULL) {
                PSMTXMultVec(e->mtx, start, start);
                if (!(e->flags & 0x10000000)) {
                    if (e->mtx2 != NULL && !(e->flags & 0x20000000)) {
                        PSMTXMultVec(e->mtx2, end, end);
                    } else {
                        void *mtx = e->mtx;
                        PSMTXMultVec(mtx, end, end);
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
                    len = PSVECMag(r);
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

void colListDraw(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3) {
    LstNode *p;
    LstEnt *e;
    for (p = arg3->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        if (!(e->flags & arg1) && (e->flags & arg0)) {
            s32 n = *(s32 *)((char *)e + 0x34);
            if (n != 0 && !(n & 0x80000000)) {
                colSetDraw(e, arg2);
            }
        }
    }
}

f32 colFindDeepest(LstHead *arg0, void *arg1) {
    f32 best = -1.0f;
    struct { u8 pad[0x860]; void *grp; void *slot; } *g = (void *)lbl_801A8D78;
    s32 i;
    char *a = *(char **)((char *)arg0 + 0xC);
    char *b;
    void **out = &g->slot;
    *out = NULL;
    for (; a != NULL; a = *(char **)(a + 0xC)) {
        b = *(char **)(a + 0x3C);
        for (i = 0; i < *(s32 *)(a + 0x34); i++, b += 0x40) {
            if (!(*(u32 *)b & 3)) {
                f32 v = *(f32 *)(b + 0x1C);
                if (best < v) {
                    *out = b;
                    best = v;
                    g->grp = a;
                }
            }
        }
    }
    return best;
}

extern f32 lbl_802002D8;
f32 colSumPush(LstHead *arg0) {
    f32 d[4];
    struct { u8 pad[0x860]; Node17 *grp; Sub17 *slot; u8 pad868[0x6F8]; f32 sum[4]; } *g = (void *)lbl_801A8D78;
    f32 *x = &g->sum[0];
    f32 *y;
    f32 *z;
    Sub17 **slot = &g->slot;
    f32 v = 0.0f;
    s32 i;
    Node17 *n = (Node17 *)arg0->res;
    Sub17 *s;

    y = &x[1];
    z = &x[2];
    g->sum[0] = 0.0f;
    g->sum[1] = 0.0f;
    g->sum[2] = 0.0f;
    g->sum[3] = 0.0f;
    *slot = NULL;
    for (; n != NULL; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                v = s->f1C;
                if (v > 0.0f) {
                    normalize_v3((V3_17 *)d, (V3_17 *)s->dir);
                    scale_v3((V3_17 *)d, (V3_17 *)d, v);
                    *x += d[0];
                    *y += d[1];
                    *z += d[2];
                    *slot = s;
                    g->grp = n;
                }
            }
        }
    }
    return v;
}

extern void colProjectPointSide();
extern void fn_8001A3A4();
f32 colProjectPoint(s32 arg0, Node17 *arg1) {
    V4_17 *dst = (V4_17 *)(lbl_801A8D78 + 0xF60);
    V4_17 *src = (V4_17 *)&arg0;
    f32 ret;
    s32 i;
    Node17 *n;
    Sub17 *s;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                ret = s->f1C;
                if (0.0f != ret) {
                    if (s->flags & 0x10) colProjectPointSide(s, arg0, dst);
                    else if (s->flags & 0x20) fn_8001A3A4(s, arg0, dst);
                    else { dst->a = src->a; dst->b = src->b; dst->c = src->c; dst->d = src->d; }
                }
            }
        }
    }
    return ret;
}

f32 colFindNearest(s32 arg0, Node17 *arg1) {
    u8 *g = lbl_801A8D78;
    Sub17 **ps = (Sub17 **)(g + 0x864);
    s32 *pi = (s32 *)(g + 0x60);
    f32 best = 100000.0f;
    f32 v[3];
    f32 d;
    s32 i;
    Node17 *n = arg1->next;
    Sub17 *s;
    *ps = 0;
    *pi = 0;
    for (; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && 0.0f != s->f1C) {
                if (s->flags & 0xF0) {
                    d = PSVECDistance((f32 *)&arg0, (f32 *)((u8 *)s + 0x10));
                } else {
                    f32 *q = *(f32 **)((u8 *)s + 4);
                    set_v3(v, q[3], q[7], q[11]);
                    d = PSVECDistance((f32 *)&arg0, v);
                }
                if (!(d > 10000.0) && best > d) {
                    *ps = s;
                    best = d;
                    *(Node17 **)(g + 0x860) = n;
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


f32 colFindGround(char *arg0, Node17 *arg1, f32 lim) {
    u8 *g = lbl_801A8D78;
    Sub17 **ps = (Sub17 **)(g + 0x864);
    s32 *pi = (s32 *)(g + 0x60);
    f32 best = 100000.0f;
    f32 v1[3];
    f32 v2[3];
    f32 d;
    s32 i;
    Node17 *n = arg1->next;
    ColShape *s;
    s32 ok;
    *ps = 0;
    *pi = 0;
    for (; n != 0; n = n->next) {
        s = (ColShape *)n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && 0.0f != s->f1C) {
                ok = 0;
                if ((s->flags & 0x10) && (s->flags & 0x8000000)) {
                    ok = 1;
                    get_trans(v1, s->mtx);
                    sum_v3((V3_17 *)s->pos, (V3_17 *)v1, (V3_17 *)s->end);
                } else if ((s->flags & 0x20) && (s->flags & 0x4000000)) {
                    ok = 1;
                    get_trans(v2, s->mtx);
                    sum_v3((V3_17 *)s->pos, (V3_17 *)v2, (V3_17 *)s->start);
                }
                if (ok && s->pos[1] < lim) {
                    d = *(f32 *)(arg0 + 4) - s->pos[1];
                    if (!(d <= -0.0001f) && best > d) {
                        *ps = (Sub17 *)s;
                        best = d;
                        *(Node17 **)(g + 0x860) = n;
                        *pi = i;
                    }
                }
            }
        }
    }
    if (best == 100000.0) return -1.0f;
    return best;
}

void *colTestShape(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4) {
    s32 f;
    void *q;
    LstEnt *e;
    LstNode *p;
    char *rec;
    arg4->cnt = 0;
    arg4->res = NULL;
    if (arg0 == NULL) {
        return NULL;
    }
    f = *(s32 *)(arg0 + 0x34);
    if (f == 0 || (f & 0x80000000)) {
        return NULL;
    }
    rec = *(char **)(arg0 + 0x3C) + (arg1 << 6);
    if (*(u32 *)rec & 3) {
        return NULL;
    }
    for (p = arg4->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        q = e;
        f = e->flags;
        if ((f & arg3) == 0 && (f & arg2) != 0) {
            if ((char *)e != arg0 || (*(u32 *)((char *)e + 0x2C) & 0x40000000)) {
                e->chain = NULL;
                if (colTestSet(q, (s32)arg0, (s32 *)rec)) {
                    e->chain = arg4->res;
                    arg4->res = e;
                    arg4->cnt++;
                }
            }
        }
    }
    return arg4->res;
}

void *colTestShapeList(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3) {
    LstEnt *e;
    LstNode *p;
    void *q;
    s32 f;
    arg3->cnt = 0;
    arg3->res = NULL;
    if (*arg0 & 3) {
        return NULL;
    }
    for (p = arg3->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        q = e;
        f = e->flags;
        if ((f & arg2) == 0 && (f & arg1) != 0) {
            e->chain = NULL;
            if (colTestSet(q, 0, arg0)) {
                e->chain = arg3->res;
                arg3->res = e;
                arg3->cnt++;
            }
        }
    }
    return arg3->res;
}
