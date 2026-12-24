/* 0x8015E0D0-0x8016155C. File name from an assert. */
#include "common.h"

extern u8 lbl_801A7B30[];
extern u8 lbl_801FF398[];
typedef struct E8015 {
    u8 pad0[0x24];
    struct { u8 flag; u8 p[3]; void *ptr; } a[4];
    struct { u8 flag; u8 p[3]; void *ptr; } b[4];
} E8015;
typedef struct O8015 {
    void *src;
    u8 idx;
    u8 cnt;
    u8 ref;
    u8 pad;
    struct O8015 *list[8];
} O8015;
typedef struct Ent8015F238 { u8 a; u8 b; u8 pad[2]; s32 *c; } Ent8015F238;
typedef struct S8015F238 {
    u8 pad0[8];
    s32 f8;
    u8 padc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 pad10[4];
    s32 f14;
    u8 pad18;
    u8 f19;
    u8 pad1a[4];
    u8 f1e;
    u8 f1f;
    u8 pad20[4];
    Ent8015F238 A[4];
    Ent8015F238 B[4];
    s32 f64;
    u8 f68;
} S8015F238;
extern Ent8015F238 lbl_801FF3A0;
extern s32 *tbl;
extern void __assert(void *, int, void *);
typedef struct Pair { u8 st; u8 b; u8 pad[2]; void *ptr; } Pair;
typedef struct Hold3 { u8 p0[0x20]; u8 g20; u8 g21; u8 p22[2]; Pair a; u8 p2C[0x18]; Pair b; } Hold3;
typedef struct SlotA2 { u8 p0[0xD]; u8 f0D; u8 p0E; u8 f0F; u8 f10; u8 p11[0xF]; u8 f20; u8 p21[4]; u8 f25; u8 p26[7]; u8 f2D; u8 p2E[0xE]; Pair t; } SlotA2;
typedef struct Slot5 {
    u8 p0[0xD]; u8 f0D; u8 f0E; u8 f0F; u8 f10; u8 f11; u8 p12[7];
    u8 f19; u8 f1A; u8 f1B; u8 f1C; u8 f1D; u8 f1E; u8 f1F; u8 f20; u8 f21; u8 p22[3];
    u8 f25; u8 p26[7]; u8 f2D; u8 p2E[0xE]; Pair tA; u8 f44; u8 f45; u8 p46[7];
    u8 f4D; u8 p4E[0xE]; Pair tB; u32 f64; u8 f68;
} Slot5;
typedef struct Hold5 {
    u8 p0[0x1E]; u8 f1E; u8 f1F; u8 f20; u8 f21; u8 p22[2]; Pair a[4]; Pair b[4]; u32 f64; u8 f68;
} Hold5;
typedef struct SlotB2 { u8 p0[0x19]; u8 f19; u8 p1A; u8 f1B; u8 f1C; u8 p1D[4]; u8 f21; u8 p22[0x23]; u8 f45; u8 p46[7]; u8 f4D; u8 p4E[0xE]; Pair t; } SlotB2;
extern void __assert(void *, int, void *);
typedef struct { u8 pad[4]; u8 val; } F8E27C_B;
typedef struct { u8 pad[5]; u8 kind; u8 pad2[2]; F8E27C_B *next; u8 pad3[0x1c]; } F8E27C_A;
typedef struct Node8015E0D0 { s32 pad0[2]; s32 unk8; u8 unkC; u8 padD[7]; s32 unk14; u8 unk18; } Node8015E0D0;
typedef struct Ent8015E0D0 { u8 pad[0x25]; u8 unk25; u8 pad26[2]; Node8015E0D0 *unk28; u8 pad2C[0x1c]; Node8015E0D0 *unk48; } Ent8015E0D0;
typedef struct Grp8015E0D0 { Ent8015E0D0 *ents; u8 pad[0x24]; } Grp8015E0D0;
struct Tev8015E0D0;
typedef struct Arg8015E0D0 { u8 type; u8 sel; u8 arg; struct Tev8015E0D0 *exp; } Arg8015E0D0;
typedef struct Tev8015E0D0 {
    s32 type;
    struct Tev8015E0D0 *next;
    s32 c_ref;
    u8 c_dst;
    u8 padD[7];
    s32 a_ref;
    u8 a_dst;
    u8 pad19[0xB];
    Arg8015E0D0 c_in[4];
    Arg8015E0D0 a_in[4];
} Tev8015E0D0;
typedef struct Dag8015E0D0 { Tev8015E0D0 *tev; u8 pad[0x24]; } Dag8015E0D0;
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
s32 HSD_TExpGetType(s32 *arg0);
void HSD_TExpRef(s32 *arg0, u8 arg1);
void HSD_TExpUnref(s32 *arg0, u8 arg1);
extern s32 HSD_TExpSimplify(s32);
extern s32 HSD_TExpMakeDag(void *, void *);
extern void HSD_TExpSchedule(s32, u8 *, u8 **, u8 *);
s32 assign_reg(s32 n, s32 *unused, Grp8015E0D0 *grps, s32 *idx) {
    Dag8015E0D0 *list = (Dag8015E0D0 *)grps;
    u8 a[4] = { 0 };
    u8 b[4] = { 0 };
    s32 i, j, k, t, m;
    s32 minA = 4;
    s32 minB = 4;
    for (i = n - 1; i >= 0; i--) {
        Dag8015E0D0 *dag = &list[idx[i]];
        Tev8015E0D0 *tev = dag->tev;
        for (j = 0; j < 4; j++) {
            if (HSD_TExpGetType((s32 *)tev->c_in[j].exp) == 1) {
                u8 sel = tev->c_in[j].sel;
                if (sel == 1) {
                    a[tev->c_in[j].exp->c_dst]--;
                } else {
                    b[tev->c_in[j].exp->a_dst]--;
                }
            }
            if (HSD_TExpGetType((s32 *)tev->a_in[j].exp) == 1) {
                b[tev->a_in[j].exp->a_dst]--;
            }
        }
        tev = dag->tev;
        if (tev->c_ref > 0) {
            for (k = 3; k >= 0; k--) {
                if (a[k] == 0) {
                    a[k] = tev->c_ref;
                    tev->c_dst = k;
                    if (minA > k) minA = k;
                    break;
                }
            }
        }
        t = tev->a_ref;
        if (t > 0) {
            for (m = 3; m >= 0; m--) {
                if (b[m] == 0) {
                    b[m] = t;
                    tev->a_dst = m;
                    if (minB > m) minB = m;
                    break;
                }
            }
        }
    }
    return (4 - minA) + (4 - minB);
}

extern s32 assign_reg(s32, s32 *, Grp8015E0D0 *, s32 *);
void order_dag(s32 n, u32 *a, u32 *b, void *c, s32 depth, s32 idx, s32 d, s32 e, u32 *path, s32 *best, s32 *out) {
    s32 i;
    u32 m;
    u32 acc;
    F8E27C_A *p;
    d |= 1 << idx;
    e &= ~(1 << idx);
    path[depth++] = (u8)idx;
    if (depth == n) {
        s32 r = assign_reg(n, (s32 *)a, (Grp8015E0D0 *)c, (s32 *)path);
        if (r < *best) {
            *best = r;
            for (i = 0; i < n; i++) out[i] = path[i];
        }
    } else {
        m = e | a[idx];
        acc = 0;
        for (i = 0; i < n; i++) {
            if (m & (1 << i)) acc |= b[i];
        }
        p = &((F8E27C_A *)c)[idx];
        e = m & ~acc;
        if (p->kind == 1 && (e & a[idx])) {
            order_dag(n, a, b, c, depth, p->next->val, d, e, path, best, out);
            return;
        }
        for (i = 0; i < n; i++) {
            if (e & (1 << i)) order_dag(n, a, b, c, depth, i, d, e, path, best, out);
        }
    }
}

void CalcDistance(u8 **a, s32 *b, u8 *node, s32 n, s32 depth) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (a[i] == node) {
            if (b[i] < depth) {
                u8 *c = node;
                s32 j;
                b[i] = depth;
                for (j = 0; j < 4; j++, c += 8) {
                    if (c[0x24] == 1) CalcDistance(a, b, *(u8 **)(c + 0x28), n, depth + 1);
                    if (c[0x44] == 1) CalcDistance(a, b, *(u8 **)(c + 0x48), n, depth + 1);
                }
            }
            return;
        }
    }
}

s32 HSD_TExpMakeDag(void *arg0, void *arg1) {
    O8015 *out = (O8015 *)arg1;
    void *nodes[32];
    s32 keys[32];
    s32 i, j, k, l, num;
    if (HSD_TExpGetType(arg0) != 1) {
        __assert("texpdag.c", 0xEE, "HSD_TExpGetType(root) == HSD_TE_TEV");
    }
    i = 0;
    nodes[i++] = arg0;
    for (j = 0; j < i; j++) {
        E8015 *e;
        if (j >= 0x20) __assert("texpdag.c", 0xF6, "j<HSD_TEXP_MAX_NUM");
        e = nodes[j];
        for (k = 0; k < 4; k++) {
            if (e->a[k].flag == 1) {
                for (l = 0; l < i; l++) if (nodes[l] == e->a[k].ptr) break;
                if (l >= i) nodes[i++] = e->a[k].ptr;
            }
        }
        for (k = 0; k < 4; k++) {
            if (e->b[k].flag == 1) {
                for (l = 0; l < i; l++) if (nodes[l] == e->b[k].ptr) break;
                if (l >= i) nodes[i++] = e->b[k].ptr;
            }
        }
    }
    num = i;
    for (i = 0; i < num; i++) keys[i] = -1;
    CalcDistance((u8 **)nodes, keys, nodes[0], num, 0);
    for (i = 0; i < num; i++) {
        for (j = i + 1; j < num; j++) {
            if (keys[j - 1] > keys[j]) {
                void *t = nodes[j - 1];
                s32 u;
                nodes[j - 1] = nodes[j];
                nodes[j] = t;
                u = keys[j - 1];
                keys[j - 1] = keys[j];
                keys[j] = u;
            }
        }
    }
    for (i = num - 1; i >= 0; i--) {
        O8015 *o = &out[i];
        E8015 *e = nodes[i];
        o->idx = i;
        o->ref = 0;
        o->cnt = 0;
        o->src = e;
        for (j = 0; j < 4; j++) {
            if (e->a[j].flag == 1) {
                for (l = i; l < num; l++) {
                    if (e->a[j].ptr == nodes[l]) {
                        O8015 *t = &out[l];
                        /* reuses l, so the assert below checks the list index here */
                        for (l = 0; l < o->cnt; l++) if (o->list[l] == t) break;
                        if (l >= o->cnt) {
                            o->list[o->cnt++] = t;
                            t->ref++;
                        }
                        break;
                    }
                }
                if (l >= num) __assert("texpdag.c", 0x145, "l < num");
            }
        }
        for (j = 0; j < 4; j++) {
            if (e->b[j].flag == 1) {
                for (l = i; l < num; l++) {
                    if (e->b[j].ptr == nodes[l]) {
                        O8015 *t = &out[l];
                        for (l = 0; l < o->cnt; l++) if (o->list[l] == t) break;
                        if (l >= o->cnt) {
                            o->list[o->cnt++] = t;
                            t->ref++;
                        }
                        break;
                    }
                }
                if (l >= num) __assert("texpdag.c", 0x15B, "l < num");
            }
        }
    }
    return num;
}

void fn_8015EA38(s32 n, u32 *src, u32 *dst) {
    s32 i, j, changed;
    u32 *p, row, old;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
    do {
        p = dst;
        changed = 0;
        for (i = 0; i < n; i++) {
            row = *p;
            for (j = 0; j < n; j++) {
                old = dst[j];
                if ((1 << i) & old) {
                    dst[j] = old | row;
                    if (old != dst[j]) {
                        changed = 1;
                    }
                }
            }
            p++;
        }
    } while (changed != 0);
}

void fn_8015EB68(void) {

}

extern u8 lbl_801A7B30[];
typedef struct TExpRes8015 {
    u8 pad0[0x14];
    struct { u8 color; u8 alpha; } reg[8];
} TExpRes8015;

static inline void make_dependency_mtx(s32 num, O8015 *list, u32 *mtx) {
    s32 i, j;
    for (i = 0; i < num; i++) {
        mtx[i] = 0;
        for (j = 0; j < list[i].cnt; j++) {
            mtx[i] |= 1 << list[i].list[j]->idx;
        }
    }
}

void order_dag(s32, u32 *, u32 *, void *, s32, s32, s32, s32, u32 *, s32 *, s32 *);
void HSD_TExpSchedule(s32 n, u8 *grps, u8 **out, u8 *outb) {
    s32 i, j;
    u32 dep_mtx[32];
    u32 full_dep_mtx[32];
    u32 path[32];
    s32 order[32];
    s32 min = 5;
    Tev8015E0D0 **result = (Tev8015E0D0 **)out;
    u8 *tbl = lbl_801A7B30;

    memset(order, 0, sizeof(order));
    make_dependency_mtx(n, (O8015 *)grps, dep_mtx);
    fn_8015EA38(n, dep_mtx, full_dep_mtx);
    order_dag(n, dep_mtx, full_dep_mtx, grps, 0, 0, 0, 0, path, &min, order);
    for (i = 0; i < n; i++) {
        result[i] = ((Dag8015E0D0 *)grps)[order[i]].tev;
        if (result[i]->c_dst != 0xFF) {
            ((TExpRes8015 *)outb)->reg[result[i]->c_dst].color = 3;
            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType((s32 *)result[i]->c_in[j].exp) == 1) {
                    if (result[i]->c_in[j].sel == 1) {
                        result[i]->c_in[j].arg = ((s32 *)(tbl + 0x44))[result[i]->c_in[j].exp->c_dst];
                    } else {
                        result[i]->c_in[j].arg = ((s32 *)(tbl + 0x54))[result[i]->c_in[j].exp->c_dst];
                    }
                }
            }
        }
        if (result[i]->a_dst != 0xFF) {
            ((TExpRes8015 *)outb)->reg[result[i]->a_dst].alpha = 1;
            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType((s32 *)result[i]->a_in[j].exp) == 1) {
                    result[i]->a_in[j].arg = ((s32 *)(tbl + 0x64))[result[i]->a_in[j].exp->a_dst];
                }
            }
        }
    }
}

s32 SimplifySrc(Hold5 *self) {
    s32 ret = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->a[i].st == 1) {
            Slot5 *s = self->a[i].ptr;
            u8 v = self->a[i].b;
            if (HSD_TExpSimplify((s32)s) != 0) {
                ret = 1;
            }
            if (v == 1) {
                switch (s->f0D) {
                case 0xFF:
                    HSD_TExpUnref((s32 *)s, v);
                    self->a[i] = *(Pair *)&lbl_801FF3A0;
                    ret = 1;
                    break;
                case 0:
                    if (s->f25 == 7 && s->f2D == 7 && s->f0F == 0 && s->f10 == 0) {
                        switch (s->tA.st) {
                        case 5:
                            self->a[i] = s->tA;
                            HSD_TExpRef(self->a[i].ptr, self->a[i].b);
                            HSD_TExpUnref((s32 *)s, v);
                            ret = 1;
                            break;
                        case 1:
                            if (i == 3 && s->f0E != 0 && s->f11 == 1) {
                                break;
                            }
                            self->a[i] = s->tA;
                            HSD_TExpRef(self->a[i].ptr, self->a[i].b);
                            HSD_TExpUnref((s32 *)s, v);
                            ret = 1;
                            break;
                        case 2:
                            if ((self->f64 == 0 || self->f64 == s->f64)
                                && (self->f1E == 0xFF || s->f1E == 0xFF || self->f1E == s->f1E)) {
                                self->a[i] = s->tA;
                                self->f64 = s->f64;
                                if (self->f1E == 0xFF) {
                                    self->f1E = s->f1E;
                                }
                                HSD_TExpUnref((s32 *)s, v);
                                ret = 1;
                            }
                            break;
                        case 3:
                            if ((self->f68 == 0xFF || self->f68 == s->f68)
                                && (self->f1F == 0xFF || s->f1F == 0xFF || self->f1F == s->f1F)) {
                                self->a[i] = s->tA;
                                self->f68 = s->f68;
                                if (self->f1F == 0xFF) {
                                    self->f1F = s->f1F;
                                }
                                HSD_TExpUnref((s32 *)s, v);
                                ret = 1;
                            }
                            break;
                        }
                    }
                    break;
                }
            } else {
                switch (s->f19) {
                case 0xFF:
                    HSD_TExpUnref((s32 *)s, v);
                    self->a[i] = *(Pair *)&lbl_801FF3A0;
                    ret = 1;
                    break;
                case 0:
                    break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (self->b[i].st == 1) {
            Slot5 *s = self->b[i].ptr;
            u8 v = self->b[i].b;
            HSD_TExpSimplify((s32)s);
            switch (s->f19) {
            case 0xFF:
                HSD_TExpUnref((s32 *)s, v);
                self->b[i] = *(Pair *)&lbl_801FF3A0;
                ret = 1;
                break;
            case 0:
                if (s->f45 == 7 && s->f4D == 7 && s->f1B == 0 && s->f1C == 0) {
                    switch (s->tB.st) {
                    case 5:
                        self->b[i] = s->tB;
                        HSD_TExpRef(self->b[i].ptr, self->b[i].b);
                        HSD_TExpUnref((s32 *)s, v);
                        ret = 1;
                        /* fallthrough */
                    case 1:
                        if (i == 3 && s->f1A != 0 && s->f1D == 1) {
                            break;
                        }
                        self->b[i] = s->tB;
                        HSD_TExpRef(self->b[i].ptr, self->b[i].b);
                        HSD_TExpUnref((s32 *)s, v);
                        ret = 1;
                        break;
                    case 2:
                        if (self->f64 == 0 || self->f64 == s->f64) {
                            self->b[i] = s->tB;
                            self->f64 = s->f64;
                            HSD_TExpUnref((s32 *)s, v);
                            ret = 1;
                        }
                        break;
                    case 3:
                        if (self->f68 == 0xFF || self->f68 == s->f68) {
                            self->b[i] = s->tB;
                            self->f68 = s->f68;
                            HSD_TExpUnref((s32 *)s, v);
                            ret = 1;
                        }
                        break;
                    }
                }
                break;
            }
        }
    }
    return ret;
}

s32 SimplifyThis(s32 arg0) {
    S8015F238 *s = (S8015F238 *)arg0;
    s32 ret = 0;
    s32 changed;
    s32 i;
    s32 ic, id, ia, ib;
    do {
        ic = -1; id = -1; ia = -1; ib = -1;
        for (i = 0; i < 4; i++) {
            switch (s->A[i].a) {
            case 2: ic = i; break;
            case 3: ia = i; break;
            }
            switch (s->B[i].a) {
            case 2: id = i; break;
            case 3: ib = i; break;
            }
        }
        if (ic == -1 && id == -1) {
            s->f64 = 0;
            s->f1e = 0xff;
        }
        if (ia == -1 && ib == -1) {
            s->f68 = 0xff;
            s->f1f = 0xff;
        }
        changed = 0;
        if (s->f19 == 0xff || s->f19 == 14 || s->f19 == 15 || s->f19 == 0 || s->f19 == 1) {
            if (s->fd != 0xff && s->f8 == 0) {
                s->fd = 0xff;
                for (i = 0; i < 4; i++) {
                    HSD_TExpUnref(s->A[i].c, s->A[i].b);
                    s->A[i] = lbl_801FF3A0;
                }
                changed = 1;
            }
            switch (s->fd) {
            case 0:
            case 1:
                if (s->A[2].b == 7) {
                    if (s->A[1].b != 7) {
                        HSD_TExpUnref(s->A[1].c, s->A[1].b);
                        s->A[1] = lbl_801FF3A0;
                        changed = 1;
                    }
                    if (s->fd == 0 && s->A[3].b == 7) {
                        s->A[3] = s->A[0];
                        s->A[0] = lbl_801FF3A0;
                        s->fe = 1;
                        changed = 1;
                    }
                }
                if (s->A[2].b == 8) {
                    if (s->A[0].b != 7) {
                        HSD_TExpUnref(s->A[0].c, s->A[0].b);
                        s->A[0] = lbl_801FF3A0;
                        changed = 1;
                    }
                    if (s->fd == 0 && s->A[3].b == 7) {
                        s->A[3] = s->A[1];
                        s->A[1] = lbl_801FF3A0;
                        s->A[2] = lbl_801FF3A0;
                        changed = 1;
                    }
                }
                if (s->A[0].b == 7 && s->A[1].b == 8) {
                    s->A[0] = s->A[2];
                    s->A[1] = lbl_801FF3A0;
                    s->A[2] = lbl_801FF3A0;
                    changed = 1;
                }
                if (s->A[0].b == 7 && s->A[1].b == 7 && s->A[3].b == 7 && s->ff == 0) {
                    s->fd = 0xff;
                    HSD_TExpUnref(s->A[2].c, s->A[2].b);
                    s->A[2] = lbl_801FF3A0;
                    changed = 1;
                }
                break;
            case 8:
            case 10:
            case 12:
            case 14:
                if (s->A[2].b == 7) {
                    s->fd = 0;
                    HSD_TExpUnref(s->A[0].c, s->A[0].b);
                    s->A[0] = lbl_801FF3A0;
                    HSD_TExpUnref(s->A[1].c, s->A[1].b);
                    s->A[1] = lbl_801FF3A0;
                    changed = 1;
                } else if (s->A[0].b == 7) {
                    s->fd = 0;
                    HSD_TExpUnref(s->A[1].c, s->A[1].b);
                    s->A[1] = lbl_801FF3A0;
                    HSD_TExpUnref(s->A[2].c, s->A[2].b);
                    s->A[2] = lbl_801FF3A0;
                    changed = 1;
                }
                break;
            case 9:
            case 11:
            case 13:
            case 15:
                if (s->A[2].b == 7) {
                    s->fd = 0;
                    HSD_TExpUnref(s->A[0].c, s->A[0].b);
                    s->A[0] = lbl_801FF3A0;
                    HSD_TExpUnref(s->A[1].c, s->A[1].b);
                    s->A[1] = lbl_801FF3A0;
                    changed = 1;
                } else if (s->A[0].b == 7 && s->A[1].b == 7) {
                    s->fd = 0;
                    s->A[0] = s->A[2];
                    s->A[2] = lbl_801FF3A0;
                    changed = 1;
                }
                break;
            }
        }
        if (s->f19 != 0xff && s->f14 == 0) {
            s->f19 = 0xff;
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(s->B[i].c, s->B[i].b);
                s->B[i] = lbl_801FF3A0;
            }
            changed = 1;
        }
        switch (s->f19) {
        case 0:
        case 1:
            if (s->B[2].b == 7) {
                if (s->B[1].b != 7) {
                    HSD_TExpUnref(s->B[1].c, s->B[1].b);
                    s->B[1] = lbl_801FF3A0;
                    changed = 1;
                }
                if (s->f19 == 0 && s->B[3].b == 7) {
                    s->B[3] = s->B[0];
                    s->B[0] = lbl_801FF3A0;
                    changed = 1;
                }
            }
            if (s->B[2].b == 8) {
                if (s->B[0].b != 7) {
                    HSD_TExpUnref(s->B[0].c, s->B[0].b);
                    s->B[0] = lbl_801FF3A0;
                    changed = 1;
                }
                if (s->f19 == 0 && s->B[3].b == 7) {
                    s->B[3] = s->B[1];
                    s->B[1] = lbl_801FF3A0;
                    s->B[2] = lbl_801FF3A0;
                    changed = 1;
                }
            }
            if (s->B[0].b == 7 && s->B[1].b == 7 && s->B[3].b == 7) {
                s->f19 = 0xff;
                changed = 1;
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            if (s->B[2].b == 7) {
                s->f19 = 0;
                HSD_TExpUnref(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                HSD_TExpUnref(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                changed = 1;
            }
            break;
        case 14:
            if (s->B[2].b == 7) {
                s->f19 = 0;
                HSD_TExpUnref(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                HSD_TExpUnref(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                changed = 1;
            } else if (s->B[0].b == 7) {
                s->f19 = 0;
                HSD_TExpUnref(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                HSD_TExpUnref(s->B[2].c, s->B[2].b);
                s->B[2] = lbl_801FF3A0;
                changed = 1;
            }
            break;
        case 15:
            if (s->B[2].b == 7) {
                s->f19 = 0;
                HSD_TExpUnref(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                HSD_TExpUnref(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                changed = 1;
            } else if (s->B[0].b == 7 && s->B[1].b == 7) {
                s->f19 = 0;
                s->B[0] = s->B[2];
                s->B[2] = lbl_801FF3A0;
                changed = 1;
            }
            break;
        }
        if (changed) {
            ret = 1;
        }
    } while (changed);
    return ret;
}

s32 fn_8015FAEC(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 var_r5;

    switch (arg2) {                                 /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        var_r5 = 1;
        break;
    case 2:                                         /* switch 1 */
        var_r5 = -1;
        break;
    default:                                        /* switch 1 */
        var_r5 = 0;
        break;
    }
    if (arg0 == 1) {
        var_r5 = -var_r5;
    }
    switch (arg1) {                                 /* switch 2; irregular */
    case 1:                                         /* switch 2 */
        var_r5 += 1;
        break;
    case 2:                                         /* switch 2 */
        var_r5 -= 1;
        break;
    }
    switch (var_r5) {                               /* switch 3; irregular */
    case 0:                                         /* switch 3 */
        *arg3 = 0;
        return 1;
    case 1:                                         /* switch 3 */
        *arg3 = 1;
        return 1;
    case -1:                                        /* switch 3 */
        *arg3 = 2;
        return 1;
    default:                                        /* switch 3 */
        return 0;
    }
}

s32 fn_8015FBA4(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        return 2;
    case 1:
        return 4;
    case 2:
        return 8;
    case 3:
        return 1;
    default:
        return 2;
    }
}

typedef struct HSD_TEArg {
    u8 type;
    u8 sel;
    u8 arg;
    void *exp;
} HSD_TEArg;

typedef struct HSD_TETev {
    s32 type;
    struct HSD_TETev *next;
    s32 c_ref;
    u8 c_dst;
    u8 c_op;
    u8 c_clamp;
    u8 c_bias;
    u8 c_scale;
    u8 c_range;
    s32 a_ref;
    u8 a_dst;
    u8 a_op;
    u8 a_clamp;
    u8 a_bias;
    u8 a_scale;
    u8 a_range;
    u8 tex_swap;
    u8 ras_swap;
    u8 kcsel;
    u8 kasel;
    HSD_TEArg c_in[4];
    HSD_TEArg a_in[4];
    void *tex;
    u8 chan;
} HSD_TETev;

static inline s32 IsTexChanConflict(HSD_TETev *t0, HSD_TETev *t1)
{
    if (t0->tex != NULL && t1->tex != NULL && t0->tex != t1->tex) {
        return 1;
    }
    if (t0->chan != 0xFF && t1->chan != 0xFF && t0->chan != t1->chan) {
        return 1;
    }
    return 0;
}

static inline s32 HasColorKonst(HSD_TETev *tev)
{
    return tev->c_in[0].type == 4 || tev->c_in[1].type == 4 || tev->c_in[2].type == 4 || tev->c_in[3].type == 4;
}

static inline s32 HasAlphaKonst(HSD_TETev *tev)
{
    return tev->a_in[0].type == 4 || tev->a_in[1].type == 4 || tev->a_in[2].type == 4 || tev->a_in[3].type == 4;
}

static inline s32 MergeScale(s32 scale0, s32 scale1, s32 *scale)
{
    switch (fn_8015FBA4(scale1) * fn_8015FBA4(scale0) / 2) {
    case 1:
        *scale = 3;
        break;
    case 2:
        *scale = 0;
        break;
    case 4:
        *scale = 1;
        break;
    case 8:
        *scale = 2;
        break;
    default:
        return 0;
    }
    return 1;
}

static inline void MergeTexChan(HSD_TETev *tev, HSD_TETev *src)
{
    if (tev->tex == NULL) {
        tev->tex = src->tex;
    }
    if (tev->chan == 0xFF) {
        tev->chan = src->chan;
    }
    if (tev->tex_swap == 0xFF) {
        tev->tex_swap = src->tex_swap;
    }
    if (tev->ras_swap == 0xFF) {
        tev->ras_swap = src->ras_swap;
    }
}

s32 SimplifyByMerge(s32 param_1)
{
    HSD_TETev *tev = (HSD_TETev *)param_1;
    s32 scale;
    s32 merged;
    s32 ret = 0;
    s32 i;
    s32 bias;

    do {
        merged = 0;
        if ((tev->c_op == 0 || tev->c_op == 1) && tev->c_in[2].sel == 7) {
            u8 sel;
            HSD_TETev *src;
            src = tev->c_in[0].exp;
            sel = tev->c_in[0].sel;
            if (tev->c_in[0].type == 1 && tev->c_in[0].sel == 1 && src->c_range == 0 && src->c_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                goto merge_color;
            }
            src = tev->c_in[3].exp;
            sel = tev->c_in[3].sel;
            if (tev->c_op == 0 && tev->c_in[3].type == 1 && tev->c_in[3].sel == 1 && src->c_range == 0 && src->c_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                HSD_TEArg tmp;
                if (tev->c_in[0].type == 1) {
                    if (tev->c_in[0].sel == 1) {
                        if (((HSD_TETev *)tev->c_in[0].exp)->c_range != 0 && ((HSD_TETev *)tev->c_in[0].exp)->c_clamp != 1) {
                            goto skip_color;
                        }
                    } else {
                        if (((HSD_TETev *)tev->c_in[0].exp)->a_range != 0 && ((HSD_TETev *)tev->c_in[0].exp)->a_clamp != 1) {
                            goto skip_color;
                        }
                    }
                }
                tmp = tev->c_in[0];
                tev->c_in[0] = tev->c_in[3];
                tev->c_in[3] = tmp;
            merge_color:
                if (src->c_scale == 0) {
                    if (!fn_8015FAEC(tev->c_op, tev->c_bias, src->c_bias, &bias)) {
                        goto skip_color;
                    }
                    scale = tev->c_scale;
                } else {
                    if (tev->c_in[3].sel != 7 || tev->c_bias != 0 || !MergeScale(src->c_scale, tev->c_scale, &scale)) {
                        goto skip_color;
                    }
                    bias = src->c_bias;
                }
                if (tev->c_op == 1) {
                    tev->c_op = (src->c_op == 0) ? 1 : 0;
                } else {
                    tev->c_op = src->c_op;
                }
                for (i = 0; i < 3; i++) {
                    tev->c_in[i] = src->c_in[i];
                    HSD_TExpRef(tev->c_in[i].exp, tev->c_in[i].sel);
                }
                tev->c_bias = bias;
                tev->c_scale = scale;
                HSD_TExpUnref((s32 *)src, sel);
                MergeTexChan(tev, src);
                merged = 1;
            }
        }
    skip_color:
        {
            u8 sel;
            HSD_TETev *src;
            src = tev->c_in[3].exp;
            sel = tev->c_in[3].sel;
            if (tev->c_in[3].type == 1 && sel == 1 && !IsTexChanConflict(tev, src)
                && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                if (src->c_range != 0 && src->c_clamp == 1) {
                    src = tev->c_in[3].exp;
                    if (tev->c_in[0].sel == 7 && tev->c_in[2].sel == 7 && tev->c_bias == 0 && tev->c_scale != 3
                        && MergeScale(src->c_scale, tev->c_scale, &scale)) {
                        merged = 1;
                        tev->c_bias = src->c_bias;
                        tev->c_scale = scale;
                        if (tev->c_clamp != 1) {
                            tev->c_clamp = src->c_clamp;
                        }
                        MergeTexChan(tev, src);
                        for (i = 0; i < 4; i++) {
                            void *old = tev->c_in[i].exp;
                            u8 old_sel = tev->c_in[i].sel;
                            tev->c_in[i] = src->c_in[i];
                            HSD_TExpRef(tev->c_in[i].exp, tev->c_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                } else if (tev->a_op == 0xFF || tev->a_op == 14 || tev->a_op == 15 || tev->a_op == 0 || tev->a_op == 1
                           || (src->c_in[0].sel == 7 && src->c_in[1].sel == 7 && src->c_in[2].sel == 7)) {
                    if (src->c_scale == 0) {
                        if (!(tev->c_in[0].sel == 7 && tev->c_in[2].sel == 7)
                            && !(src->c_in[0].sel == 7 && src->c_in[2].sel == 7)) {
                            goto next_color;
                        }
                        if (!fn_8015FAEC(0, tev->c_bias, src->c_bias, &bias)) {
                            goto next_color;
                        }
                        scale = tev->c_scale;
                    } else {
                        if (tev->c_in[0].sel != 7 || tev->c_in[1].sel != 7 || tev->c_in[2].sel != 7 || tev->c_bias != 0
                            || !MergeScale(src->c_scale, tev->c_scale, &scale)) {
                            goto next_color;
                        }
                        bias = src->c_bias;
                    }
                    merged = 1;
                    tev->c_in[3] = src->c_in[3];
                    HSD_TExpRef(tev->c_in[3].exp, tev->c_in[3].sel);
                    tev->c_bias = bias;
                    tev->c_scale = scale;
                    MergeTexChan(tev, src);
                    if (src->c_in[0].sel != 7 || src->c_in[1].sel != 7 || src->c_in[2].sel != 7) {
                        for (i = 0; i < 3; i++) {
                            void *old = tev->c_in[i].exp;
                            u8 old_sel = tev->c_in[i].sel;
                            tev->c_in[i] = src->c_in[i];
                            HSD_TExpRef(tev->c_in[i].exp, tev->c_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                    HSD_TExpUnref((s32 *)src, sel);
                }
            }
        }
    next_color:
        if ((tev->a_op == 0 || tev->a_op == 1) && tev->a_in[2].sel == 7) {
            u8 sel;
            HSD_TETev *src;
            src = tev->a_in[0].exp;
            sel = tev->a_in[0].sel;
            if (tev->a_in[0].type == 1 && src->a_range == 0 && src->a_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasAlphaKonst(tev) || !HasAlphaKonst(src))) {
                goto merge_alpha;
            }
            src = tev->a_in[3].exp;
            sel = tev->a_in[3].sel;
            /* the original tests src twice here, not tev and src */
            if (tev->a_op == 0 && tev->a_in[3].type == 1 && src->a_range == 0 && src->a_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasAlphaKonst(src) || !HasAlphaKonst(src))) {
                HSD_TEArg tmp;
                if (tev->a_in[0].type == 1) {
                    if (((HSD_TETev *)tev->a_in[0].exp)->a_range != 0 && ((HSD_TETev *)tev->a_in[0].exp)->a_clamp != 1) {
                        goto skip_alpha;
                    }
                }
                tmp = tev->a_in[0];
                tev->a_in[0] = tev->a_in[3];
                tev->a_in[3] = tmp;
            merge_alpha:
                if (src->a_scale == 0) {
                    if (!fn_8015FAEC(tev->a_op, tev->a_bias, src->a_bias, &bias)) {
                        goto skip_alpha;
                    }
                    scale = tev->a_scale;
                } else {
                    if (tev->a_in[3].sel != 7 || tev->a_bias != 0 || !MergeScale(src->a_scale, tev->a_scale, &scale)) {
                        goto skip_alpha;
                    }
                    bias = src->a_bias;
                }
                if (tev->a_op == 1) {
                    tev->a_op = (src->a_op == 0) ? 1 : 0;
                } else {
                    tev->a_op = src->a_op;
                }
                for (i = 0; i < 3; i++) {
                    tev->a_in[i] = src->a_in[i];
                    HSD_TExpRef(tev->a_in[i].exp, tev->a_in[i].sel);
                }
                tev->a_bias = bias;
                tev->a_scale = scale;
                HSD_TExpUnref((s32 *)src, sel);
                MergeTexChan(tev, src);
                merged = 1;
            }
        }
    skip_alpha:
        {
            u8 sel;
            HSD_TETev *src;
            src = tev->a_in[3].exp;
            sel = tev->a_in[3].sel;
            if (tev->a_in[3].type == 1 && !IsTexChanConflict(tev, src)
                && (!HasAlphaKonst(tev) || !HasAlphaKonst(src))) {
                if (src->a_range != 0 && src->a_clamp == 1) {
                    src = tev->a_in[3].exp;
                    if (tev->a_in[0].sel == 7 && tev->a_in[2].sel == 7 && tev->a_bias == 0 && tev->a_scale != 3
                        && MergeScale(src->a_scale, tev->a_scale, &scale)) {
                        merged = 1;
                        tev->a_bias = src->a_bias;
                        tev->a_scale = scale;
                        if (tev->a_clamp != 1) {
                            tev->a_clamp = src->a_clamp;
                        }
                        MergeTexChan(tev, src);
                        for (i = 0; i < 4; i++) {
                            void *old = tev->a_in[i].exp;
                            u8 old_sel = tev->a_in[i].sel;
                            tev->a_in[i] = src->a_in[i];
                            HSD_TExpRef(tev->a_in[i].exp, tev->a_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                } else {
                    if (src->a_scale == 0) {
                        if (!(tev->a_in[0].sel == 7 && tev->a_in[2].sel == 7)
                            && !(src->a_in[0].sel == 7 && src->a_in[2].sel == 7)) {
                            goto next_alpha;
                        }
                        if (!fn_8015FAEC(0, tev->a_bias, src->a_bias, &bias)) {
                            goto next_alpha;
                        }
                        scale = tev->a_scale;
                    } else {
                        if (tev->a_in[0].sel != 7 || tev->a_in[1].sel != 7 || tev->a_in[2].sel != 7 || tev->a_bias != 0
                            || !MergeScale(src->a_scale, tev->a_scale, &scale)) {
                            goto next_alpha;
                        }
                        bias = src->a_bias;
                    }
                    merged = 1;
                    tev->a_in[3] = src->a_in[3];
                    HSD_TExpRef(tev->a_in[3].exp, tev->a_in[3].sel);
                    tev->a_bias = bias;
                    tev->a_scale = scale;
                    MergeTexChan(tev, src);
                    if (src->a_in[0].sel != 7 || src->a_in[1].sel != 7 || src->a_in[2].sel != 7) {
                        for (i = 0; i < 3; i++) {
                            void *old = tev->a_in[i].exp;
                            u8 old_sel = tev->a_in[i].sel;
                            tev->a_in[i] = src->a_in[i];
                            HSD_TExpRef(tev->a_in[i].exp, tev->a_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                    HSD_TExpUnref((s32 *)src, sel);
                }
            }
        }
    next_alpha:
        if (merged) {
            ret = 1;
        }
    } while (merged);
    return ret;
}

void fn_80160FD4(u8 *arg0) {
    s32 r4 = 0;
    s32 i;
    u8 *s;
    if (arg0[0x3D] != 7) {
        switch (HSD_TExpGetType(*(void **)(arg0 + 0x40))) {
        case 1:
            if (arg0[0x3D] == 1) {
                s = *(u8 **)(arg0 + 0x40);
                if (s[0xE] != 1 && s[0x11] == 1) {
                    arg0[0x11] = 1;
                    goto second;
                }
                r4 = 0x100;
            } else {
                s = *(u8 **)(arg0 + 0x40);
                if (s[0x1A] != 1 && s[0x1D] == 1) {
                    arg0[0x11] = 1;
                    goto second;
                }
                r4 = 0x100;
            }
            break;
        default:
            r4 = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (arg0[0x25 + i * 8] != 7) {
            if (arg0[0xD] == 1) {
                arg0[0x11] = 1;
                goto second;
            }
            r4 += 0x100;
            break;
        }
    }
    switch (arg0[0xF]) {
    case 1:
        r4 += 0x80;
        break;
    case 2:
        arg0[0x11] = 1;
        goto second;
    }
    switch (arg0[0x10]) {
    case 1:
        r4 *= 2;
        break;
    case 2:
        r4 *= 4;
        break;
    case 3:
        r4 /= 2;
        break;
    }
    arg0[0x11] = (r4 > 0x100) ? 1 : 0;
second:
    r4 = 0;
    if (arg0[0x5D] != 7) {
        switch (HSD_TExpGetType(*(void **)(arg0 + 0x60))) {
        case 1:
            s = *(u8 **)(arg0 + 0x60);
            if (s[0x1A] != 1 && s[0x1D] == 1) {
                arg0[0x1D] = 1;
                return;
            }
            r4 = 0x100;
            break;
        default:
            r4 = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (arg0[0x45 + i * 8] != 7) {
            if (arg0[0x19] == 1) {
                arg0[0x1D] = 1;
                return;
            }
            r4 += 0x100;
            break;
        }
    }
    switch (arg0[0x1B]) {
    case 1:
        r4 += 0x80;
        break;
    case 2:
        arg0[0x1D] = 1;
        return;
    }
    switch (arg0[0x1C]) {
    case 1:
        r4 *= 2;
        break;
    case 2:
        r4 *= 4;
        break;
    case 3:
        r4 /= 2;
        break;
    }
    arg0[0x1D] = (r4 > 0x100) ? 1 : 0;
}

s32 HSD_TExpGetType();
s32 SimplifySrc(Hold5 *);
s32 SimplifyThis(s32);
s32 SimplifyByMerge(s32);

#pragma push
#pragma dont_inline on
s32 HSD_TExpSimplify(s32 arg0) {
    s32 self = arg0;
    s32 var_r30 = 0;
    if (HSD_TExpGetType() != 1) {
        return 0;
    }
    if (SimplifySrc((Hold5 *)self) != 0) {
        var_r30 = 1;
    }
    if (SimplifyThis(self) != 0) {
        var_r30 = 1;
    }
    if (SimplifyByMerge(self) != 0) {
        var_r30 = 1;
    }
    fn_80160FD4((u8 *)self);
    return var_r30;
}
#pragma pop

static inline s32 IsThroughColor(Slot5 *s) {
    return s->f0D == 0 && s->f25 == 7 && s->f2D == 7 && s->f0F == 0 && s->f10 == 0;
}

static inline s32 IsThroughAlpha(Slot5 *s) {
    return s->f19 == 0 && s->f45 == 7 && s->f4D == 7 && s->f1B == 0 && s->f1C == 0;
}

s32 HSD_TExpSimplify2(Hold3 *self) {
    Hold3 *h = self;
    Hold3 *p;
    s32 i;
    i = 0;
    for (p = h; i < 4; i++, p = (Hold3 *)((u8 *)p + 8)) {
        SlotA2 *s = p->a.ptr;
        u8 v = p->a.b;
        if (p->a.st == 1 && v == 1) {
            s32 r3 = 0, r4 = r3, r5 = r3, r6 = r3;
            if (s->f0D == 0 && s->f25 == 7) r6 = 1;
            if (r6 && s->f2D == 7) r5 = 1;
            if (r5 && s->f0F == 0) r4 = 1;
            if (r4 && s->f10 == 0) r3 = 1;
            if (r3) {
                switch (s->t.st) {
                case 6:
                    if (h->g20 == 0xFF) {
                        h->g20 = s->f20;
                    } else if (h->g20 != s->f20) {
                        break;
                    }
                case 5:
                    p->a = s->t;
                    HSD_TExpRef(p->a.ptr, p->a.b);
                    HSD_TExpUnref((s32 *)s, v);
                    break;
                }
            }
        }
    }
    i = 0;
    for (p = h; i < 4; i++, p = (Hold3 *)((u8 *)p + 8)) {
        SlotB2 *s = p->b.ptr;
        u8 v = p->b.b;
        if (p->b.st == 1) {
            s32 r3 = 0, r4 = r3, r5 = r3, r6 = r3;
            if (s->f19 == 0 && s->f45 == 7) r6 = 1;
            if (r6 && s->f4D == 7) r5 = 1;
            if (r5 && s->f1B == 0) r4 = 1;
            if (r4 && s->f1C == 0) r3 = 1;
            if (r3) {
                switch (s->t.st) {
                case 6:
                    if (h->g21 == 0xFF) {
                        h->g21 = s->f21;
                    } else if (h->g21 != s->f21) {
                        break;
                    }
                case 5:
                    p->b = s->t;
                    HSD_TExpRef(p->b.ptr, p->b.b);
                    HSD_TExpUnref((s32 *)s, v);
                    break;
                }
            }
        }
    }
    return 0;
}
