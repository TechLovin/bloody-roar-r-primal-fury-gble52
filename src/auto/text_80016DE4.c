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
typedef struct Sub17 { u32 flags; u8 pad[0x18]; f32 f1C; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
extern f32 lbl_802002D4;
extern s32 fn_80017E34(void *, s32, s32 *);
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
typedef struct F7NodeA { s32 unk0; struct F7NodeA *prev; struct F7NodeA *next; s32 unkC; f32 f10, f14, f18, f1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } F7NodeA;
typedef struct F7ListA { s32 unk0; s32 unk4; F7NodeA *tail; s32 unkC; s32 unk10; s32 count; } F7ListA;
typedef struct F7Ent { u32 flags; void *ptr; s32 id; s32 unkC; char pad[0x30]; } F7Ent;
typedef struct F7Set { char pad[0x34]; s32 count; char *tbl; F7Ent *ents; } F7Set;
typedef struct F7Rec { char pad[0xA8]; char *p; char pad2[0xB4 - 0xAC]; } F7Rec;
typedef struct F7Src { char pad[0x38]; F7Rec *recs; } F7Src;
extern char lbl_801A8760[];
extern int fn_80007870();
extern u8 lbl_801A8D78[];
void fn_800077F8();
int fn_80007870();
extern void fn_800077F8(void *, s32);

G16 *fn_80016DE4(s32 arg0, O16 *arg1) {
    extern char lbl_801A8760[];
    extern f32 lbl_802002D0;
    extern void *fn_80007870(void *, s32);
    G16 *p;
    f32 *f;
    s32 off, i;
    f32 z;
    s32 zero;
    p = fn_80007870(lbl_801A8760, (arg0 << 6) + 0x40);
    if (p == NULL) return NULL;
    zero = 0;
    p->unk20 = zero;
    off = zero;
    p->unk28 = zero;
    ((G16 *)arg1->head)->owner = p;
    p->self = p;
    p->owner = (G16 *)arg1;
    p->next = arg1->head;
    arg1->head = p;
    arg1->cnt++;
    p->unkC = zero;
    z = lbl_802002D0;
    p->f10 = z;
    p->f14 = z;
    p->f18 = z;
    p->f1C = z;
    p->unk2C = zero;
    p->unk30 = zero;
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    for (i = 0; i < p->count; i++) {
        *(s32 *)(p->ents + off) = 3;
        *(s32 *)(p->ents + off + 4) = zero;
        *(s32 *)(p->ents + off + 8) = zero;
        *(s32 *)(p->ents + off + 0xC) = zero;
        f = (f32 *)(p->ents + off + 0x10);
        f[0] = z;
        f[1] = z;
        f[2] = z;
        f[3] = z;
        off += 0x40;
    }
    return p;
}

G16 *fn_80016F08(s32 arg0, L16 *arg1) {
    extern char lbl_801A8760[];
    extern f32 lbl_802002D0;
    extern void *fn_80007870(void *, s32, s32);
    G16 *p;
    G16 *h;
    f32 *f;
    s32 off, i;
    f32 z;
    s32 zero;
    p = fn_80007870(lbl_801A8760, (arg0 << 6) + 0x40, arg0 << 6);
    if (p == NULL) return NULL;
    zero = 0;
    p->unk20 = zero;
    p->unk28 = zero;
    h = arg1->head;
    h->next->owner = p;
    p->self = p;
    p->owner = h;
    p->next = h->next;
    h->next = p;
    arg1->cnt++;
    p->unkC = zero;
    z = lbl_802002D0;
    p->f10 = z;
    p->f14 = z;
    p->f18 = z;
    p->f1C = z;
    p->unk2C = zero;
    p->unk30 = zero;
    p->count = arg0;
    p->ents = (u8 *)p + 0x40;
    off = zero;
    for (i = 0; i < p->count; i++) {
        *(s32 *)(p->ents + off) = 3;
        *(s32 *)(p->ents + off + 4) = zero;
        *(s32 *)(p->ents + off + 8) = zero;
        *(s32 *)(p->ents + off + 0xC) = zero;
        f = (f32 *)(p->ents + off + 0x10);
        f[0] = z;
        f[1] = z;
        f[2] = z;
        f[3] = z;
        off += 0x40;
    }
    return p;
}

void fn_80017030(u8 *arg0, u8 *arg1) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, void *);
    u8 *p = *(u8 **)(arg0 + 4);
    if (p != NULL) {
        u8 *n = *(u8 **)(arg0 + 8);
        *(u8 **)(n + 4) = p;
        *(u8 **)(p + 8) = n;
        *(u8 **)(arg0 + 4) = NULL;
        *(s32 *)(arg1 + 0x14) -= 1;
    }
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_8001708C(s32 a0, s32 arg1) {
    u8 *arg0 = (u8 *)a0;
    s32 off, i;
    switch (arg1) {
    case 0:
        for (i = 0, off = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u8 *p = *(u8 **)(arg0 + 0x3C);
            *(u32 *)(p + off) |= 1;
        }
        break;
    case 1:
        for (off = 0, i = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u32 *p = (u32 *)(*(u8 **)(arg0 + 0x3C) + off);
            if (*p & 0x3C) {
                *p &= ~1;
            }
        }
        break;
    case 2:
        for (off = 0, i = 0; i < *(s32 *)(arg0 + 0x34); i++, off += 0x40) {
            u8 *p = *(u8 **)(arg0 + 0x3C);
            *(u32 *)(p + off) = 3;
        }
        break;
    }
}

void fn_80017154(F7Set *a, F7Src *b) {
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

void fn_80017210(F7Set *a, s32 mode, s32 mask) {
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

void fn_8001729C(F7NodeA *a, F7ListA *b) {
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
    z = lbl_802002D0;
    a->f10 = z;
    a->f14 = z;
    a->f18 = z;
    a->f1C = z;
    a->unk2C = 0;
    a->unk30 = 0;
}

extern f32 lbl_802002D0;
void fn_800172F4(F7NodeA *a, F7ListA *b) {
    F7NodeA *m;
    F7NodeA *n;
    n = a->prev;
    if (n != NULL) {
        m = a->next;
        m->prev = n;
        n->next = m;
        a->prev = NULL;
        b->count--;
    }
}

void fn_80017324(LstEnt *p0, s32 arg1) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern f32 PSVECMag(void *);
    extern void fn_800B0C64(f32 *, void *, f32 *);
    extern void fn_800AF63C(s32, f32 *, s32, f32);
    extern void fn_800AED1C(s32, f32 *, f32 *, s32);
    extern void fn_800AF0DC(s32, void *, void *, void *, s32);
    extern f32 lbl_802002D0;
    u8 *arg0 = (u8 *)p0;
    u32 fl;
    u8 *e;
    s32 i;
    f32 d[3];
    f32 v2[4];
    f32 a[3];
    f32 b[3];
    f32 c[4];
    f32 pad[5];
    f32 zero = lbl_802002D0;
    pad[0] = 0;
    e = *(u8 **)(arg0 + 0x3C);
    for (i = 0; i < *(s32 *)(arg0 + 0x34); i++, e += 0x40) {
        fl = *(u32 *)e;
        if (fl & 3) continue;
        if (fl & 4) {
            if (*(u32 *)(e + 4) == 0) {
                d[0] = zero;
                d[1] = zero;
                d[2] = zero;
            } else {
                d[0] = *(f32 *)(e + 0x20);
                d[1] = *(f32 *)(e + 0x24);
                d[2] = *(f32 *)(e + 0x28);
                PSMTXMultVec(*(void **)(e + 4), d, d);
            }
            if (!(*(u32 *)e & 0x10000)) {
                fn_800AF63C(0, d, arg1, *(f32 *)(e + 0x2C));
            } else {
                v2[0] = *(f32 *)(e + 0x2C);
                v2[1] = zero;
                v2[2] = zero;
                v2[3] = zero;
                fn_800B0C64(v2, *(void **)(e + 4), v2);
                fn_800AF63C(0, d, arg1, PSVECMag(v2));
            }
        } else if (fl & 8) {
            a[0] = *(f32 *)(e + 0x20);
            a[1] = *(f32 *)(e + 0x24);
            a[2] = *(f32 *)(e + 0x28);
            b[0] = *(f32 *)(e + 0x30);
            b[1] = *(f32 *)(e + 0x34);
            b[2] = *(f32 *)(e + 0x38);
            if (*(void **)(e + 4) != 0) {
                u32 f2;
                PSMTXMultVec(*(void **)(e + 4), a, a);
                f2 = *(u32 *)e;
                if (!(f2 & 0x10000000)) {
                    if (*(void **)(e + 0xC) != 0 && !(f2 & 0x20000000)) {
                        PSMTXMultVec(*(void **)(e + 0xC), b, b);
                    } else {
                        PSMTXMultVec(*(void **)(e + 4), b, b);
                    }
                }
            }
            fn_800AED1C(0, a, b, arg1);
            if (*(f32 *)(e + 0x2C) > zero) {
                if (!(*(u32 *)e & 0x10000)) {
                    fn_800AF63C(0, a, arg1, *(f32 *)(e + 0x2C));
                    fn_800AF63C(0, b, arg1, *(f32 *)(e + 0x2C));
                } else {
                    f32 len;
                    c[0] = *(f32 *)(e + 0x2C);
                    c[1] = zero;
                    c[2] = zero;
                    c[3] = zero;
                    fn_800B0C64(c, *(void **)(e + 4), c);
                    len = PSVECMag(c);
                    fn_800AF63C(0, a, arg1, len);
                    fn_800AF63C(0, b, arg1, len);
                }
            }
        } else if (fl & 0x10) {
            if (*(void **)(e + 4) == 0) {
                fn_800AF0DC(0, lbl_801A8D78, e + 0x20, e + 0x30, arg1);
            } else {
                fn_800AF0DC(0, *(void **)(e + 4), e + 0x20, e + 0x30, arg1);
            }
        } else if (fl & 0x20) {
            if (*(void **)(e + 4) == 0) {
                fn_800AF0DC(0, lbl_801A8D78, e + 0x20, e + 0x30, arg1);
            } else {
                fn_800AF0DC(0, *(void **)(e + 4), e + 0x20, e + 0x30, arg1);
            }
        } else if (!(fl & 0x40) && !(fl & 0x80) && !(fl & 0x100)) {
        }
    }
}

void fn_8001762C(s32 arg0, s32 arg1, s32 arg2, LstHead *arg3) {
    LstNode *p;
    LstEnt *e;
    for (p = arg3->list; (e = p->ent) != (LstEnt *)1; p = p->next) {
        if (!(e->flags & arg1) && (e->flags & arg0)) {
            s32 n = *(s32 *)((char *)e + 0x34);
            if (n != 0 && !(n & 0x80000000)) {
                fn_80017324(e, arg2);
            }
        }
    }
}

f32 fn_800176BC(LstHead *arg0, void *arg1) {
    f32 best = lbl_802002D4;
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
f32 fn_80017730(LstHead *arg0) {
    extern f32 PSVECMag(void *);
    f32 d[3];
    struct { u8 pad[0x860]; void *grp; void *slot; } *g = (void *)lbl_801A8D78;
    f32 *p0 = (f32 *)(lbl_801A8D78 + 0xF60);
    f32 *p1 = p0 + 1;
    f32 *p2 = p0 + 2;
    void **slot = &g->slot;
    f32 v = lbl_802002D0;
    f32 z2 = v;
    f32 zero = v;
    f32 one = lbl_802002D8;
    f32 len;
    char *a = *(char **)((char *)arg0 + 0xC);
    char *b;
    s32 i;
    p0[0] = v;
    p0[1] = v;
    p0[2] = v;
    p0[3] = v;
    *slot = 0;
    for (; a != NULL; a = *(char **)(a + 0xC)) {
        b = *(char **)(a + 0x3C);
        for (i = 0; i < *(s32 *)(a + 0x34); i++, b += 0x40) {
            if (!(*(u32 *)b & 3)) {
                s32 k;
                v = *(f32 *)(b + 0x1C);
                if (v > z2) {
                    len = PSVECMag(b + 0x10);
                    if (zero != len) {
                        f32 r = one / len;
                        for (k = 0; k < 3; k++) d[k] = ((f32 *)(b + 0x10))[k] * r;
                    }
                    for (k = 0; k < 3; k++) d[k] = d[k] * v;
                    *p0 = *p0 + d[0];
                    *p1 = *p1 + d[1];
                    *p2 = *p2 + d[2];
                    *slot = b;
                    g->grp = a;
                }
            }
        }
    }
    return v;
}

extern void fn_8001A26C();
extern void fn_8001A3A4();
f32 fn_8001789C(s32 arg0, Node17 *arg1) {
    V4_17 *dst = (V4_17 *)(lbl_801A8D78 + 0xF60);
    V4_17 *src = (V4_17 *)&arg0;
    f32 zero = lbl_802002D0;
    f32 ret;
    s32 i;
    Node17 *n;
    Sub17 *s;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0) {
                ret = s->f1C;
                if (zero != ret) {
                    if (s->flags & 0x10) fn_8001A26C(s, arg0, dst);
                    else if (s->flags & 0x20) fn_8001A3A4(s, arg0, dst);
                    else { dst->a = src->a; dst->b = src->b; dst->c = src->c; dst->d = src->d; }
                }
            }
        }
    }
    return ret;
}

f32 fn_800179A8(s32 arg0, Node17 *arg1) {
    u8 *g = lbl_801A8D78;
    Sub17 **ps = (Sub17 **)(g + 0x864);
    s32 *pi = (s32 *)(g + 0x60);
    f32 best = 1e30f;
    f32 zero = 0.0f;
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
            if ((s->flags & 3) == 0 && zero != s->f1C) {
                if (s->flags & 0xF0) {
                    d = PSVECDistance((f32 *)&arg0, (f32 *)((u8 *)s + 0x10));
                } else {
                    f32 *q = *(f32 **)((u8 *)s + 4);
                    f32 a = q[3];
                    f32 b = q[7];
                    f32 c = q[11];
                    v[0] = a;
                    v[1] = b;
                    v[2] = c;
                    d = PSVECDistance((f32 *)&arg0, v);
                }
                if (!(d > 1e30) && best > d) {
                    *ps = s;
                    best = d;
                    *(Node17 **)(g + 0x860) = n;
                    *pi = i;
                }
            }
        }
    }
    if (best == 1e30) return 1.0f;
    return best;
}

extern f32 lbl_802002DC;
extern f32 lbl_802002F0;
f32 fn_80017AD4(char *arg0, Node17 *arg1, f32 lim) {
    Sub17 *s;
    Node17 *n;
    s32 i;
    s32 ok;
    f32 best = lbl_802002DC;
    f32 zero = lbl_802002D0;
    f32 lo = lbl_802002F0;
    f32 d;
    f32 *p;
    V3_17 v1;
    V3_17 v2;
    V3_17 *vp1 = &v1;
    V3_17 *vp2 = &v2;
    *(u32 *)(lbl_801A8D78 + 0x864) = 0;
    *(s32 *)(lbl_801A8D78 + 0x60) = 0;
    for (n = arg1->next; n != 0; n = n->next) {
        s = n->items;
        for (i = 0; i < n->count; i++, s++) {
            if ((s->flags & 3) == 0 && zero != s->f1C) {
                ok = 0;
                p = (f32 *)s;
                if ((s->flags & 0x10) && (s->flags & 0x8000000)) {
                    f32 *q = *(f32 **)((u8 *)s + 4);
                    f32 z = q[11], y = q[7], x = q[3];
                    ok = 1;
                    vp1->x = x;
                    vp1->y = y;
                    vp1->z = z;
                    p[4] = vp1->x + p[12];
                    p[5] = vp1->y + p[13];
                    p[6] = vp1->z + p[14];
                } else if ((s->flags & 0x20) && (s->flags & 0x4000000)) {
                    f32 *q = *(f32 **)((u8 *)s + 4);
                    f32 z = q[11], y = q[7], x = q[3];
                    ok = 1;
                    vp2->x = x;
                    vp2->y = y;
                    vp2->z = z;
                    p[4] = vp2->x + p[8];
                    p[5] = vp2->y + p[9];
                    p[6] = vp2->z + p[10];
                }
                if (ok && p[5] < lim) {
                    d = *(f32 *)(arg0 + 4) - p[5];
                    if (d > lo && best > d) {
                        *(Sub17 **)(lbl_801A8D78 + 0x864) = s;
                        best = d;
                        *(Node17 **)(lbl_801A8D78 + 0x860) = n;
                        *(s32 *)(lbl_801A8D78 + 0x60) = i;
                    }
                }
            }
        }
    }
    if (best == 1e30) return lbl_802002D4;
    return best;
}

void *fn_80017C74(char *arg0, s32 arg1, s32 arg2, s32 arg3, LstHead *arg4) {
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
                if (fn_80017E34(q, (s32)arg0, (s32 *)rec)) {
                    e->chain = arg4->res;
                    arg4->res = e;
                    arg4->cnt++;
                }
            }
        }
    }
    return arg4->res;
}

void *fn_80017D7C(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3) {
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
            if (fn_80017E34(q, 0, arg0)) {
                e->chain = arg3->res;
                arg3->res = e;
                arg3->cnt++;
            }
        }
    }
    return arg3->res;
}
