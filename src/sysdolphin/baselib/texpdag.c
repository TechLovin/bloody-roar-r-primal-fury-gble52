/* 0x8015E0D0-0x8016155C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/texpdag.h"

s32 assign_reg(s32 n, u32 *unused, HSD_TExpDag *list, s32 *order) {
    u8 a[4] = { 0 };
    u8 b[4] = { 0 };
    s32 i, j, k, t, m;
    s32 minA = 4;
    s32 minB = 4;
    for (i = n - 1; i >= 0; i--) {
        HSD_TExpDag *dag = &list[order[i]];
        HSD_TETev *tev = dag->tev;
        for (j = 0; j < 4; j++) {
            if (HSD_TExpGetType(tev->c_in[j].exp) == 1) {
                u8 sel = tev->c_in[j].sel;
                if (sel == 1) {
                    a[tev->c_in[j].exp->tev.c_dst]--;
                } else {
                    b[tev->c_in[j].exp->tev.a_dst]--;
                }
            }
            if (HSD_TExpGetType(tev->a_in[j].exp) == 1) {
                b[tev->a_in[j].exp->tev.a_dst]--;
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

void order_dag(s32 num, u32 *dep_mtx, u32 *full_dep_mtx, HSD_TExpDag *list, s32 depth, s32 idx, s32 done_set, s32 ready_set, s32 *order, s32 *min, s32 *min_order) {
    s32 i;
    u32 ready;
    u32 dep;
    HSD_TExpDag *dag;
    done_set |= 1 << idx;
    ready_set &= ~(1 << idx);
    order[depth++] = (u8) idx;
    if (depth == num) {
        s32 regs = assign_reg(num, dep_mtx, list, order);
        if (regs < *min) {
            *min = regs;
            for (i = 0; i < num; i++) min_order[i] = order[i];
        }
    } else {
        ready = ready_set | dep_mtx[idx];
        dep = 0;
        for (i = 0; i < num; i++) {
            if (ready & (1 << i)) dep |= full_dep_mtx[i];
        }
        dag = &list[idx];
        ready_set = ready & ~dep;
        if (dag->nb_dep == 1 && (ready_set & dep_mtx[idx])) {
            order_dag(num, dep_mtx, full_dep_mtx, list, depth, dag->depend[0]->idx, done_set, ready_set, order, min, min_order);
            return;
        }
        for (i = 0; i < num; i++) {
            if (ready_set & (1 << i)) order_dag(num, dep_mtx, full_dep_mtx, list, depth, i, done_set, ready_set, order, min, min_order);
        }
    }
}

void CalcDistance(HSD_TETev **tevs, s32 *dist, HSD_TETev *tev, s32 num, s32 depth) {
    s32 i;
    for (i = 0; i < num; i++) {
        if (tevs[i] == tev) {
            if (dist[i] < depth) {
                s32 j;
                dist[i] = depth;
                for (j = 0; j < 4; j++) {
                    if (tev->c_in[j].type == 1) CalcDistance(tevs, dist, &tev->c_in[j].exp->tev, num, depth + 1);
                    if (tev->a_in[j].type == 1) CalcDistance(tevs, dist, &tev->a_in[j].exp->tev, num, depth + 1);
                }
            }
            return;
        }
    }
}

s32 HSD_TExpMakeDag(HSD_TExp *root, HSD_TExpDag *list) {
    HSD_TETev *nodes[32];
    s32 dist[32];
    s32 i, j, k, l, num;
    if (HSD_TExpGetType(root) != 1) {
        __assert("texpdag.c", 0xEE, "HSD_TExpGetType(root) == HSD_TE_TEV");
    }
    i = 0;
    nodes[i++] = &root->tev;
    for (j = 0; j < i; j++) {
        HSD_TETev *tev;
        if (j >= 0x20) __assert("texpdag.c", 0xF6, "j<HSD_TEXP_MAX_NUM");
        tev = nodes[j];
        for (k = 0; k < 4; k++) {
            if (tev->c_in[k].type == 1) {
                for (l = 0; l < i; l++) if (nodes[l] == &tev->c_in[k].exp->tev) break;
                if (l >= i) nodes[i++] = &tev->c_in[k].exp->tev;
            }
        }
        for (k = 0; k < 4; k++) {
            if (tev->a_in[k].type == 1) {
                for (l = 0; l < i; l++) if (nodes[l] == &tev->a_in[k].exp->tev) break;
                if (l >= i) nodes[i++] = &tev->a_in[k].exp->tev;
            }
        }
    }
    num = i;
    for (i = 0; i < num; i++) dist[i] = -1;
    CalcDistance(nodes, dist, nodes[0], num, 0);
    for (i = 0; i < num; i++) {
        for (j = i + 1; j < num; j++) {
            if (dist[j - 1] > dist[j]) {
                HSD_TETev *t = nodes[j - 1];
                s32 d;
                nodes[j - 1] = nodes[j];
                nodes[j] = t;
                d = dist[j - 1];
                dist[j - 1] = dist[j];
                dist[j] = d;
            }
        }
    }
    for (i = num - 1; i >= 0; i--) {
        HSD_TExpDag *dag = &list[i];
        HSD_TETev *tev = nodes[i];
        dag->idx = i;
        dag->nb_ref = 0;
        dag->nb_dep = 0;
        dag->tev = tev;
        for (j = 0; j < 4; j++) {
            if (tev->c_in[j].type == 1) {
                for (l = i; l < num; l++) {
                    if (&tev->c_in[j].exp->tev == nodes[l]) {
                        HSD_TExpDag *t = &list[l];
                        /* reuses l, so the assert below checks the list index here */
                        for (l = 0; l < dag->nb_dep; l++) if (dag->depend[l] == t) break;
                        if (l >= dag->nb_dep) {
                            dag->depend[dag->nb_dep++] = t;
                            t->nb_ref++;
                        }
                        break;
                    }
                }
                if (l >= num) __assert("texpdag.c", 0x145, "l < num");
            }
        }
        for (j = 0; j < 4; j++) {
            if (tev->a_in[j].type == 1) {
                for (l = i; l < num; l++) {
                    if (&tev->a_in[j].exp->tev == nodes[l]) {
                        HSD_TExpDag *t = &list[l];
                        for (l = 0; l < dag->nb_dep; l++) if (dag->depend[l] == t) break;
                        if (l >= dag->nb_dep) {
                            dag->depend[dag->nb_dep++] = t;
                            t->nb_ref++;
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

void make_full_dependancy_mtx(s32 n, u32 *src, u32 *dst) {
    s32 i, j, changed;
    u32 mask, row, old;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
    do {
        changed = 0;
        for (i = 0; i < n; i++) {
            mask = 1 << i;
            row = dst[i];
            for (j = 0; j < n; j++) {
                old = dst[j];
                if (mask & old) {
                    dst[j] = old | row;
                    if (old != dst[j]) {
                        changed = 1;
                    }
                }
            }
        }
    } while (changed != 0);
}


static inline void make_dependency_mtx(s32 num, HSD_TExpDag *list, u32 *mtx) {
    s32 i, j;
    for (i = 0; i < num; i++) {
        mtx[i] = 0;
        for (j = 0; j < list[i].nb_dep; j++) {
            mtx[i] |= 1 << list[i].depend[j]->idx;
        }
    }
}

/* The GX_CC_*, GX_CC_A* and GX_CA_* inputs that read a TEV register. */
static s32 regToColorArg[4] = { 2, 4, 6, 0 };
static s32 regToAlphaColorArg[4] = { 3, 5, 7, 1 };
static s32 regToAlphaArg[5] = { 1, 2, 3, 0 }; /* GUESS: 5, there are 4 more zero bytes */

void HSD_TExpSchedule(s32 num, HSD_TExpDag *list, HSD_TExp **result, HSD_TExpRes *resource) {
    s32 i, j;
    u32 dep_mtx[32];
    u32 full_dep_mtx[32];
    s32 path[32];
    s32 order[32];
    s32 min = 5;

    memset(order, 0, sizeof(order));
    make_dependency_mtx(num, list, dep_mtx);
    make_full_dependancy_mtx(num, dep_mtx, full_dep_mtx);
    order_dag(num, dep_mtx, full_dep_mtx, list, 0, 0, 0, 0, path, &min, order);
    for (i = 0; i < num; i++) {
        result[i] = (HSD_TExp *) list[order[i]].tev;
        if (result[i]->tev.c_dst != 0xFF) {
            resource->reg[result[i]->tev.c_dst + 4].color = 3;
            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType(result[i]->tev.c_in[j].exp) == 1) {
                    if (result[i]->tev.c_in[j].sel == 1) {
                        result[i]->tev.c_in[j].arg = regToColorArg[result[i]->tev.c_in[j].exp->tev.c_dst];
                    } else {
                        result[i]->tev.c_in[j].arg = regToAlphaColorArg[result[i]->tev.c_in[j].exp->tev.c_dst];
                    }
                }
            }
        }
        if (result[i]->tev.a_dst != 0xFF) {
            resource->reg[result[i]->tev.a_dst + 4].alpha = 1;
            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType(result[i]->tev.a_in[j].exp) == 1) {
                    result[i]->tev.a_in[j].arg = regToAlphaArg[result[i]->tev.a_in[j].exp->tev.a_dst];
                }
            }
        }
    }
}

/* An input that is zero. */
static HSD_TEArg texpArgZero = { 0, 7, 0xFF, NULL };

s32 SimplifySrc(HSD_TETev *self) {
    s32 ret = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->c_in[i].type == 1) {
            HSD_TETev *s = &self->c_in[i].exp->tev;
            u8 sel = self->c_in[i].sel;
            if (HSD_TExpSimplify((HSD_TExp *) s) != 0) {
                ret = 1;
            }
            if (sel == 1) {
                switch (s->c_op) {
                case 0xFF:
                    HSD_TExpUnref((HSD_TExp *) s, sel);
                    self->c_in[i] = texpArgZero;
                    ret = 1;
                    break;
                case 0:
                    if (s->c_in[0].sel == 7 && s->c_in[1].sel == 7 && s->c_bias == 0 && s->c_scale == 0) {
                        switch (s->c_in[3].type) {
                        case 5:
                            self->c_in[i] = s->c_in[3];
                            HSD_TExpRef(self->c_in[i].exp, self->c_in[i].sel);
                            HSD_TExpUnref((HSD_TExp *) s, sel);
                            ret = 1;
                            break;
                        case 1:
                            if (i == 3 && s->c_clamp != 0 && s->c_range == 1) {
                                break;
                            }
                            self->c_in[i] = s->c_in[3];
                            HSD_TExpRef(self->c_in[i].exp, self->c_in[i].sel);
                            HSD_TExpUnref((HSD_TExp *) s, sel);
                            ret = 1;
                            break;
                        case 2:
                            if ((self->tex == NULL || self->tex == s->tex)
                                && (self->tex_swap == 0xFF || s->tex_swap == 0xFF || self->tex_swap == s->tex_swap)) {
                                self->c_in[i] = s->c_in[3];
                                self->tex = s->tex;
                                if (self->tex_swap == 0xFF) {
                                    self->tex_swap = s->tex_swap;
                                }
                                HSD_TExpUnref((HSD_TExp *) s, sel);
                                ret = 1;
                            }
                            break;
                        case 3:
                            if ((self->chan == 0xFF || self->chan == s->chan)
                                && (self->ras_swap == 0xFF || s->ras_swap == 0xFF || self->ras_swap == s->ras_swap)) {
                                self->c_in[i] = s->c_in[3];
                                self->chan = s->chan;
                                if (self->ras_swap == 0xFF) {
                                    self->ras_swap = s->ras_swap;
                                }
                                HSD_TExpUnref((HSD_TExp *) s, sel);
                                ret = 1;
                            }
                            break;
                        }
                    }
                    break;
                }
            } else {
                switch (s->a_op) {
                case 0xFF:
                    HSD_TExpUnref((HSD_TExp *) s, sel);
                    self->c_in[i] = texpArgZero;
                    ret = 1;
                    break;
                case 0:
                    break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (self->a_in[i].type == 1) {
            HSD_TETev *s = &self->a_in[i].exp->tev;
            u8 sel = self->a_in[i].sel;
            HSD_TExpSimplify((HSD_TExp *) s);
            switch (s->a_op) {
            case 0xFF:
                HSD_TExpUnref((HSD_TExp *) s, sel);
                self->a_in[i] = texpArgZero;
                ret = 1;
                break;
            case 0:
                if (s->a_in[0].sel == 7 && s->a_in[1].sel == 7 && s->a_bias == 0 && s->a_scale == 0) {
                    switch (s->a_in[3].type) {
                    case 5:
                        self->a_in[i] = s->a_in[3];
                        HSD_TExpRef(self->a_in[i].exp, self->a_in[i].sel);
                        HSD_TExpUnref((HSD_TExp *) s, sel);
                        ret = 1;
                        /* fallthrough */
                    case 1:
                        if (i == 3 && s->a_clamp != 0 && s->a_range == 1) {
                            break;
                        }
                        self->a_in[i] = s->a_in[3];
                        HSD_TExpRef(self->a_in[i].exp, self->a_in[i].sel);
                        HSD_TExpUnref((HSD_TExp *) s, sel);
                        ret = 1;
                        break;
                    case 2:
                        if (self->tex == NULL || self->tex == s->tex) {
                            self->a_in[i] = s->a_in[3];
                            self->tex = s->tex;
                            HSD_TExpUnref((HSD_TExp *) s, sel);
                            ret = 1;
                        }
                        break;
                    case 3:
                        if (self->chan == 0xFF || self->chan == s->chan) {
                            self->a_in[i] = s->a_in[3];
                            self->chan = s->chan;
                            HSD_TExpUnref((HSD_TExp *) s, sel);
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

s32 SimplifyThis(HSD_TExp *texp) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    s32 ret = 0;
    s32 changed;
    s32 i;
    s32 ic, id, ia, ib;
    do {
        ic = -1; id = -1; ia = -1; ib = -1;
        for (i = 0; i < 4; i++) {
            switch (tev->c_in[i].type) {
            case 2: ic = i; break;
            case 3: ia = i; break;
            }
            switch (tev->a_in[i].type) {
            case 2: id = i; break;
            case 3: ib = i; break;
            }
        }
        if (ic == -1 && id == -1) {
            tev->tex = NULL;
            tev->tex_swap = 0xff;
        }
        if (ia == -1 && ib == -1) {
            tev->chan = 0xff;
            tev->ras_swap = 0xff;
        }
        changed = 0;
        if (tev->a_op == 0xff || tev->a_op == 14 || tev->a_op == 15 || tev->a_op == 0 || tev->a_op == 1) {
            if (tev->c_op != 0xff && tev->c_ref == 0) {
                tev->c_op = 0xff;
                for (i = 0; i < 4; i++) {
                    HSD_TExpUnref(tev->c_in[i].exp, tev->c_in[i].sel);
                    tev->c_in[i] = texpArgZero;
                }
                changed = 1;
            }
            switch (tev->c_op) {
            case 0:
            case 1:
                if (tev->c_in[2].sel == 7) {
                    if (tev->c_in[1].sel != 7) {
                        HSD_TExpUnref(tev->c_in[1].exp, tev->c_in[1].sel);
                        tev->c_in[1] = texpArgZero;
                        changed = 1;
                    }
                    if (tev->c_op == 0 && tev->c_in[3].sel == 7) {
                        tev->c_in[3] = tev->c_in[0];
                        tev->c_in[0] = texpArgZero;
                        tev->c_clamp = 1;
                        changed = 1;
                    }
                }
                if (tev->c_in[2].sel == 8) {
                    if (tev->c_in[0].sel != 7) {
                        HSD_TExpUnref(tev->c_in[0].exp, tev->c_in[0].sel);
                        tev->c_in[0] = texpArgZero;
                        changed = 1;
                    }
                    if (tev->c_op == 0 && tev->c_in[3].sel == 7) {
                        tev->c_in[3] = tev->c_in[1];
                        tev->c_in[1] = texpArgZero;
                        tev->c_in[2] = texpArgZero;
                        changed = 1;
                    }
                }
                if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 8) {
                    tev->c_in[0] = tev->c_in[2];
                    tev->c_in[1] = texpArgZero;
                    tev->c_in[2] = texpArgZero;
                    changed = 1;
                }
                if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_in[3].sel == 7 && tev->c_bias == 0) {
                    tev->c_op = 0xff;
                    HSD_TExpUnref(tev->c_in[2].exp, tev->c_in[2].sel);
                    tev->c_in[2] = texpArgZero;
                    changed = 1;
                }
                break;
            case 8:
            case 10:
            case 12:
            case 14:
                if (tev->c_in[2].sel == 7) {
                    tev->c_op = 0;
                    HSD_TExpUnref(tev->c_in[0].exp, tev->c_in[0].sel);
                    tev->c_in[0] = texpArgZero;
                    HSD_TExpUnref(tev->c_in[1].exp, tev->c_in[1].sel);
                    tev->c_in[1] = texpArgZero;
                    changed = 1;
                } else if (tev->c_in[0].sel == 7) {
                    tev->c_op = 0;
                    HSD_TExpUnref(tev->c_in[1].exp, tev->c_in[1].sel);
                    tev->c_in[1] = texpArgZero;
                    HSD_TExpUnref(tev->c_in[2].exp, tev->c_in[2].sel);
                    tev->c_in[2] = texpArgZero;
                    changed = 1;
                }
                break;
            case 9:
            case 11:
            case 13:
            case 15:
                if (tev->c_in[2].sel == 7) {
                    tev->c_op = 0;
                    HSD_TExpUnref(tev->c_in[0].exp, tev->c_in[0].sel);
                    tev->c_in[0] = texpArgZero;
                    HSD_TExpUnref(tev->c_in[1].exp, tev->c_in[1].sel);
                    tev->c_in[1] = texpArgZero;
                    changed = 1;
                } else if (tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7) {
                    tev->c_op = 0;
                    tev->c_in[0] = tev->c_in[2];
                    tev->c_in[2] = texpArgZero;
                    changed = 1;
                }
                break;
            }
        }
        if (tev->a_op != 0xff && tev->a_ref == 0) {
            tev->a_op = 0xff;
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(tev->a_in[i].exp, tev->a_in[i].sel);
                tev->a_in[i] = texpArgZero;
            }
            changed = 1;
        }
        switch (tev->a_op) {
        case 0:
        case 1:
            if (tev->a_in[2].sel == 7) {
                if (tev->a_in[1].sel != 7) {
                    HSD_TExpUnref(tev->a_in[1].exp, tev->a_in[1].sel);
                    tev->a_in[1] = texpArgZero;
                    changed = 1;
                }
                if (tev->a_op == 0 && tev->a_in[3].sel == 7) {
                    tev->a_in[3] = tev->a_in[0];
                    tev->a_in[0] = texpArgZero;
                    changed = 1;
                }
            }
            if (tev->a_in[2].sel == 8) {
                if (tev->a_in[0].sel != 7) {
                    HSD_TExpUnref(tev->a_in[0].exp, tev->a_in[0].sel);
                    tev->a_in[0] = texpArgZero;
                    changed = 1;
                }
                if (tev->a_op == 0 && tev->a_in[3].sel == 7) {
                    tev->a_in[3] = tev->a_in[1];
                    tev->a_in[1] = texpArgZero;
                    tev->a_in[2] = texpArgZero;
                    changed = 1;
                }
            }
            if (tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_in[3].sel == 7) {
                tev->a_op = 0xff;
                changed = 1;
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            if (tev->a_in[2].sel == 7) {
                tev->a_op = 0;
                HSD_TExpUnref(tev->a_in[0].exp, tev->a_in[0].sel);
                tev->a_in[0] = texpArgZero;
                HSD_TExpUnref(tev->a_in[1].exp, tev->a_in[1].sel);
                tev->a_in[1] = texpArgZero;
                changed = 1;
            }
            break;
        case 14:
            if (tev->a_in[2].sel == 7) {
                tev->a_op = 0;
                HSD_TExpUnref(tev->a_in[0].exp, tev->a_in[0].sel);
                tev->a_in[0] = texpArgZero;
                HSD_TExpUnref(tev->a_in[1].exp, tev->a_in[1].sel);
                tev->a_in[1] = texpArgZero;
                changed = 1;
            } else if (tev->a_in[0].sel == 7) {
                tev->a_op = 0;
                HSD_TExpUnref(tev->a_in[1].exp, tev->a_in[1].sel);
                tev->a_in[1] = texpArgZero;
                HSD_TExpUnref(tev->a_in[2].exp, tev->a_in[2].sel);
                tev->a_in[2] = texpArgZero;
                changed = 1;
            }
            break;
        case 15:
            if (tev->a_in[2].sel == 7) {
                tev->a_op = 0;
                HSD_TExpUnref(tev->a_in[0].exp, tev->a_in[0].sel);
                tev->a_in[0] = texpArgZero;
                HSD_TExpUnref(tev->a_in[1].exp, tev->a_in[1].sel);
                tev->a_in[1] = texpArgZero;
                changed = 1;
            } else if (tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7) {
                tev->a_op = 0;
                tev->a_in[0] = tev->a_in[2];
                tev->a_in[2] = texpArgZero;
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

s32 texpMergeBias(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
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

s32 texpGetScale(s32 arg0) {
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
    switch (texpGetScale(scale1) * texpGetScale(scale0) / 2) {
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

s32 SimplifyByMerge(HSD_TExp *texp)
{
    HSD_TETev *tev = (HSD_TETev *) texp;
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
            src = &tev->c_in[0].exp->tev;
            sel = tev->c_in[0].sel;
            if (tev->c_in[0].type == 1 && tev->c_in[0].sel == 1 && src->c_range == 0 && src->c_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                goto merge_color;
            }
            src = &tev->c_in[3].exp->tev;
            sel = tev->c_in[3].sel;
            if (tev->c_op == 0 && tev->c_in[3].type == 1 && tev->c_in[3].sel == 1 && src->c_range == 0 && src->c_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                HSD_TEArg tmp;
                if (tev->c_in[0].type == 1) {
                    if (tev->c_in[0].sel == 1) {
                        if (tev->c_in[0].exp->tev.c_range != 0 && tev->c_in[0].exp->tev.c_clamp != 1) {
                            goto skip_color;
                        }
                    } else {
                        if (tev->c_in[0].exp->tev.a_range != 0 && tev->c_in[0].exp->tev.a_clamp != 1) {
                            goto skip_color;
                        }
                    }
                }
                tmp = tev->c_in[0];
                tev->c_in[0] = tev->c_in[3];
                tev->c_in[3] = tmp;
            merge_color:
                if (src->c_scale == 0) {
                    if (!texpMergeBias(tev->c_op, tev->c_bias, src->c_bias, &bias)) {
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
                HSD_TExpUnref((HSD_TExp *) src, sel);
                MergeTexChan(tev, src);
                merged = 1;
            }
        }
    skip_color:
        {
            u8 sel;
            HSD_TETev *src;
            src = &tev->c_in[3].exp->tev;
            sel = tev->c_in[3].sel;
            if (tev->c_in[3].type == 1 && sel == 1 && !IsTexChanConflict(tev, src)
                && (!HasColorKonst(tev) || !HasColorKonst(src))) {
                if (src->c_range != 0 && src->c_clamp == 1) {
                    src = &tev->c_in[3].exp->tev;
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
                            HSD_TExp *old = tev->c_in[i].exp;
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
                        if (!texpMergeBias(0, tev->c_bias, src->c_bias, &bias)) {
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
                            HSD_TExp *old = tev->c_in[i].exp;
                            u8 old_sel = tev->c_in[i].sel;
                            tev->c_in[i] = src->c_in[i];
                            HSD_TExpRef(tev->c_in[i].exp, tev->c_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                    HSD_TExpUnref((HSD_TExp *) src, sel);
                }
            }
        }
    next_color:
        if ((tev->a_op == 0 || tev->a_op == 1) && tev->a_in[2].sel == 7) {
            u8 sel;
            HSD_TETev *src;
            src = &tev->a_in[0].exp->tev;
            sel = tev->a_in[0].sel;
            if (tev->a_in[0].type == 1 && src->a_range == 0 && src->a_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasAlphaKonst(tev) || !HasAlphaKonst(src))) {
                goto merge_alpha;
            }
            src = &tev->a_in[3].exp->tev;
            sel = tev->a_in[3].sel;
            /* the original tests src twice here, not tev and src */
            if (tev->a_op == 0 && tev->a_in[3].type == 1 && src->a_range == 0 && src->a_in[3].sel == 7
                && !IsTexChanConflict(tev, src) && (!HasAlphaKonst(src) || !HasAlphaKonst(src))) {
                HSD_TEArg tmp;
                if (tev->a_in[0].type == 1) {
                    if (tev->a_in[0].exp->tev.a_range != 0 && tev->a_in[0].exp->tev.a_clamp != 1) {
                        goto skip_alpha;
                    }
                }
                tmp = tev->a_in[0];
                tev->a_in[0] = tev->a_in[3];
                tev->a_in[3] = tmp;
            merge_alpha:
                if (src->a_scale == 0) {
                    if (!texpMergeBias(tev->a_op, tev->a_bias, src->a_bias, &bias)) {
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
                HSD_TExpUnref((HSD_TExp *) src, sel);
                MergeTexChan(tev, src);
                merged = 1;
            }
        }
    skip_alpha:
        {
            u8 sel;
            HSD_TETev *src;
            src = &tev->a_in[3].exp->tev;
            sel = tev->a_in[3].sel;
            if (tev->a_in[3].type == 1 && !IsTexChanConflict(tev, src)
                && (!HasAlphaKonst(tev) || !HasAlphaKonst(src))) {
                if (src->a_range != 0 && src->a_clamp == 1) {
                    src = &tev->a_in[3].exp->tev;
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
                            HSD_TExp *old = tev->a_in[i].exp;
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
                        if (!texpMergeBias(0, tev->a_bias, src->a_bias, &bias)) {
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
                            HSD_TExp *old = tev->a_in[i].exp;
                            u8 old_sel = tev->a_in[i].sel;
                            tev->a_in[i] = src->a_in[i];
                            HSD_TExpRef(tev->a_in[i].exp, tev->a_in[i].sel);
                            HSD_TExpUnref(old, old_sel);
                        }
                    }
                    HSD_TExpUnref((HSD_TExp *) src, sel);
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

void texpSimplifyStage(HSD_TETev *tev) {
    s32 range = 0;
    s32 i;
    HSD_TETev *src;
    if (tev->c_in[3].sel != 7) {
        switch (HSD_TExpGetType(tev->c_in[3].exp)) {
        case 1:
            if (tev->c_in[3].sel == 1) {
                src = &tev->c_in[3].exp->tev;
                if (src->c_clamp != 1 && src->c_range == 1) {
                    tev->c_range = 1;
                    goto second;
                }
                range = 0x100;
            } else {
                src = &tev->c_in[3].exp->tev;
                if (src->a_clamp != 1 && src->a_range == 1) {
                    tev->c_range = 1;
                    goto second;
                }
                range = 0x100;
            }
            break;
        default:
            range = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (tev->c_in[i].sel != 7) {
            if (tev->c_op == 1) {
                tev->c_range = 1;
                goto second;
            }
            range += 0x100;
            break;
        }
    }
    switch (tev->c_bias) {
    case 1:
        range += 0x80;
        break;
    case 2:
        tev->c_range = 1;
        goto second;
    }
    switch (tev->c_scale) {
    case 1:
        range *= 2;
        break;
    case 2:
        range *= 4;
        break;
    case 3:
        range /= 2;
        break;
    }
    tev->c_range = (range > 0x100) ? 1 : 0;
second:
    range = 0;
    if (tev->a_in[3].sel != 7) {
        switch (HSD_TExpGetType(tev->a_in[3].exp)) {
        case 1:
            src = &tev->a_in[3].exp->tev;
            if (src->a_clamp != 1 && src->a_range == 1) {
                tev->a_range = 1;
                return;
            }
            range = 0x100;
            break;
        default:
            range = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (tev->a_in[i].sel != 7) {
            if (tev->a_op == 1) {
                tev->a_range = 1;
                return;
            }
            range += 0x100;
            break;
        }
    }
    switch (tev->a_bias) {
    case 1:
        range += 0x80;
        break;
    case 2:
        tev->a_range = 1;
        return;
    }
    switch (tev->a_scale) {
    case 1:
        range *= 2;
        break;
    case 2:
        range *= 4;
        break;
    case 3:
        range /= 2;
        break;
    }
    tev->a_range = (range > 0x100) ? 1 : 0;
}


#pragma push
#pragma dont_inline on
s32 HSD_TExpSimplify(HSD_TExp *texp) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    s32 ret = 0;
    if (HSD_TExpGetType(texp) != 1) {
        return 0;
    }
    if (SimplifySrc(tev) != 0) {
        ret = 1;
    }
    if (SimplifyThis(texp) != 0) {
        ret = 1;
    }
    if (SimplifyByMerge(texp) != 0) {
        ret = 1;
    }
    texpSimplifyStage(tev);
    return ret;
}
#pragma pop

static inline s32 IsThroughColor(HSD_TETev *tev) {
    return tev->c_op == 0 && tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_bias == 0 && tev->c_scale == 0;
}

static inline s32 IsThroughAlpha(HSD_TETev *tev) {
    return tev->a_op == 0 && tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_bias == 0 && tev->a_scale == 0;
}

s32 HSD_TExpSimplify2(HSD_TExp *texp) {
    HSD_TETev *src;
    u8 sel;
    s32 i;
    HSD_TETev *tev = (HSD_TETev *) texp;

    for (i = 0; i < 4; i++) {
        src = &tev->c_in[i].exp->tev;
        sel = tev->c_in[i].sel;
        if (tev->c_in[i].type == 1 && sel == 1 && IsThroughColor(src)) {
            switch (src->c_in[3].type) {
            case 6:
                if (tev->kcsel == 0xFF) {
                    tev->kcsel = src->kcsel;
                } else if (tev->kcsel != src->kcsel) {
                    break;
                }
                /* fallthrough */
            case 5:
                tev->c_in[i] = src->c_in[3];
                HSD_TExpRef(tev->c_in[i].exp, tev->c_in[i].sel);
                HSD_TExpUnref((HSD_TExp *) src, sel);
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        src = &tev->a_in[i].exp->tev;
        sel = tev->a_in[i].sel;
        if (tev->a_in[i].type == 1 && IsThroughAlpha(src)) {
            switch (src->a_in[3].type) {
            case 6:
                if (tev->kasel == 0xFF) {
                    tev->kasel = src->kasel;
                } else if (tev->kasel != src->kasel) {
                    break;
                }
                /* fallthrough */
            case 5:
                tev->a_in[i] = src->a_in[3];
                HSD_TExpRef(tev->a_in[i].exp, tev->a_in[i].sel);
                HSD_TExpUnref((HSD_TExp *) src, sel);
                break;
            }
        }
    }
    return 0;
}
