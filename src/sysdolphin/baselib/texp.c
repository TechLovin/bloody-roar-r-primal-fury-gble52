/* 0x8015B534-0x8015E0D0. File name from an assert. */
#include "common.h"
#include <dolphin/gx/GXStruct.h>

typedef struct ClrNode { s32 type; struct ClrNode *next; void *data; u8 kind; u8 fmt; u8 idx; u8 chan; } ClrNode;
extern f32 lbl_80201E20;
extern f64 lbl_80201E28;
extern void GXSetTevColor(s32, GXColor);
extern void GXSetTevKColor(s32, GXColor);
#define CLAMP_U8(v) ((v) > 0xFF ? 0xFF : (v) < 0 ? 0 : (v))
typedef struct Node8015 { int type; struct Node8015 *next; int c_ref; int c_dst; u8 c_scale; u8 pad[3]; int a_ref; } Node8015;
void hsdFreeMemPiece(void *, int);

#define unlink2_8015(pp, kind_) do { \
    Node8015 *next_ = n->next; \
    if (n == 0) kind_ = 0; \
    else if ((u32)n + 0x10000 == 0xFFFF) kind_ = 2; \
    else if ((u32)n + 0x10000 == 0xFFFE) kind_ = 3; \
    switch (kind_) { \
    case 1: hsdFreeMemPiece(n, 0x6C); break; \
    case 4: hsdFreeMemPiece(n, 0x14); break; \
    } \
    *(pp) = next_; \
} while (0)

extern void __assert(void *, int, void *);
typedef struct Pair { u8 st; u8 b; u8 pad[2]; void *ptr; } Pair;
typedef struct Hold3 { u8 p0[0x20]; u8 g20; u8 g21; u8 p22[2]; Pair a; u8 p2C[0x18]; Pair b; } Hold3;
extern void __assert(void *, int, void *);
typedef struct { u8 pad[0xC]; u8 type; u8 pad2; u8 a; u8 b; } CC78Slot;
typedef struct { u8 cnt; u8 flag; } CC78Pair;
typedef struct { u8 pad[0xC]; CC78Pair p[4]; } CC78Pairs;
typedef struct { u8 pad[0x24C]; s32 a[4][4]; s32 b[4]; } CC78Tab;
typedef struct { u8 type; u8 pad; u8 arg; u8 pad2; CC78Slot *p; } CC78Ent;
typedef struct { u8 pad[0x20]; u8 v; u8 pad2[3]; CC78Ent e[1]; } CC78Obj;
extern void HSD_Panic(void *, s32, void *);
extern void __assert(void *, int, void *);
typedef struct { u8 pad[0xE]; u8 a; u8 b; } E98Ent;
typedef struct { u8 a; u8 pad; u8 b; u8 pad2; E98Ent *e; } E98Slot;
typedef struct { u8 pad[0x21]; u8 v; u8 pad2[0x22]; E98Slot s[1]; } E98Obj;
typedef struct { u8 pad[0x29C]; u32 t[4][4]; } E98T;
typedef struct Pair5CA4C { u8 pad0[0xC]; struct { u8 a; u8 b; } e[8]; } Pair5CA4C;
void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
void hsdFreeMemPiece(void *, int);
s32 HSD_TExpCompile(void *, void *, void *);
void HSD_TExpFreeTevDesc(void *);
void *HSD_TExpFreeList(void *, int, int);
typedef struct {
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
} S_8013D7D8;
s32 HSD_Index2TevStage(u32);
s32 HSD_StateAssignTev(void);
void HSD_SetupTevStage(S_8013D7D8 *);
void hsdFreeMemPiece(void *, int);
void HSD_StateInvalidate(s32 arg0);
extern s32 lbl_801A7A04[];
extern s32 lbl_801FF370;
extern s32 lbl_801FF378;
extern s32 lbl_801A77F0[];
extern s32 lbl_801A77C8[];
extern s32 lbl_801FF384;
typedef struct S8015D458Tbl { char pad[0x2E8]; s32 v[1]; } S8015D458Tbl;
typedef struct S8015D458Src {
    s32 f0; u8 pad4[4]; s32 c_ref; u8 c_dst; u8 c_op; u8 c_clamp; u8 c_bias; u8 c_scale; u8 pad11[3]; s32 a_ref;
    u8 a_dst; u8 a_op; u8 a_clamp; u8 a_bias; u8 a_scale; u8 pad1D; u8 tex_swap; u8 ras_swap; u8 kcsel; u8 kasel; u8 pad22[4];
    u8 c_arg0; u8 pad27[7]; u8 c_arg1; u8 pad2F[7]; u8 c_arg2; u8 pad37[7]; u8 c_arg3; u8 pad3F[7];
    u8 a_arg0; u8 pad47[7]; u8 a_arg1; u8 pad4F[7]; u8 a_arg2; u8 pad57[7]; u8 a_arg3; u8 pad5F[5];
    u32 tex; u8 chan;
} S8015D458Src;
typedef struct S8015D458Dst {
    s32 next, flags, stage; s32 coord, map, color, clr_op, clr_a, clr_b, clr_c, clr_d, clr_scale, clr_bias; u8 clr_clamp; u8 pad35[3]; s32 clr_out_reg;
    s32 alpha_op, alpha_a, alpha_b, alpha_c, alpha_d, alpha_scale, alpha_bias; u8 alpha_clamp; u8 pad59[3]; s32 alpha_out_reg, mode, ras_swap, tex_swap, kcsel, kasel, tobj;
} S8015D458Dst;
s32 HSD_StateAssignTev(void);
void HSD_SetupTevStage(S_8013D7D8 *a);
s32 HSD_Index2TevStage(u32 arg0);
void HSD_TExpFreeTevDesc(void *);
void HSD_TExpFreeTevDesc(void *);
typedef struct N15B { s32 type; struct N15B *next; u32 key; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } N15B;
void HSD_StateInvalidate(s32);
void HSD_StateInvalidate(s32);
void *hsdAllocMemPiece(int arg0);
void hsdFreeMemPiece(void *arg0, int arg1);
s32 HSD_TExpGetType(s32 *arg0) {
    if (arg0 == 0) {
        return 0;
    }
    if ((u32)arg0 + 0x10000 == 0xFFFF) {
        return 2;
    }
    if ((u32)arg0 + 0x10000 == 0xFFFE) {
        return 3;
    }
    return *arg0;
}

void HSD_TExpRef(s32 *arg0, u8 arg1) {
    switch (HSD_TExpGetType(arg0)) {
    case 1:
        if (arg1 == 1) {
            arg0[2]++;
        } else {
            arg0[5]++;
        }
        return;
    case 4:
        ((u8 *)arg0)[0x10]++;
        return;
    }
}

typedef struct Slot8015 {
    u8 kind;
    u8 type;
    u8 state;
    u8 pad;
    s32 *ptr;
} Slot8015;
typedef struct Owner8015 {
    u8 pad0[0x21];
    u8 sel;
    u8 pad22[0x44 - 0x22];
    Slot8015 slots[4];
} Owner8015;
typedef struct Owner5BDC {
    u8 pad0[0x1E];
    u8 sel1E;
    u8 sel1F;
    u8 sel20;
    u8 pad21[3];
    Slot8015 slots[4];
} Owner5BDC;

typedef struct TevRefs8015 {
    s32 type;
    struct TevRefs8015 *next;
    s32 c_ref;
    u8 padC[8];
    s32 a_ref;
    u8 pad18[0x24 - 0x18];
    Slot8015 c_in[4];
    Slot8015 a_in[4];
} TevRefs8015;

#define KIND8015(out, p) \
    if ((p) == 0) { out = 0; } \
    else if ((u32)(p) + 0x10000 == 0xFFFF) { out = 2; } \
    else if ((u32)(p) + 0x10000 == 0xFFFE) { out = 3; } \
    else { out = *(p); }

#define REF8015(s) { \
    s32 *q = (s)->ptr; \
    u8 t = (s)->type; \
    s32 k; \
    KIND8015(k, q); \
    switch (k) { \
    case 1: \
        if (t == 1) { q[2]++; } else { q[5]++; } \
        break; \
    case 4: \
        ((u8 *)q)[0x10]++; \
        break; \
    } \
}

void HSD_TExpUnref(s32 *arg0, u8 arg1) {
    TevRefs8015 *tev = (TevRefs8015 *)arg0;
    N15B *cnst = (N15B *)arg0;
    s32 i;

    switch (HSD_TExpGetType(arg0)) {
    case 1:
        if (arg1 == 1) {
            if (tev->c_ref != 0) {
                tev->c_ref--;
            }
        } else {
            if (tev->a_ref != 0) {
                tev->a_ref--;
            }
        }
        if (tev->c_ref == 0 && tev->a_ref == 0) {
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(tev->c_in[i].ptr, tev->c_in[i].type);
                HSD_TExpUnref(tev->a_in[i].ptr, tev->a_in[i].type);
            }
        }
        break;
    case 4:
        if (cnst->e != 0) {
            cnst->e = cnst->e - 1;
        }
        break;
    }
}

extern s32 lbl_801FF380;
void *HSD_TExpFreeList(void *head, int type, int flag) {
    Node8015 **pp = (Node8015 **)&head;
    Node8015 *n;
    int kind;
    if (flag != 0) {
        while (*pp != 0) {
            n = *pp;
            if (type == 7 || type == n->type) {
                switch (kind = n->type) {
                case 1:
                    unlink2_8015(pp, kind);
                    break;
                case 4:
                    unlink2_8015(pp, kind);
                    break;
                default:
                    __assert(&lbl_801FF370, 0xDC, &lbl_801FF380);
                    goto adv1;
                }
            } else {
adv1:
                pp = &(*pp)->next;
            }
        }
    } else {
        if (type == 7 || type == 1) {
            Node8015 *q = *pp;
            while (q != 0) {
                switch (q->type) {
                case 1:
                    if (q->c_ref == 0 && q->c_ref == 0) {
                        HSD_TExpUnref((s32 *)q, 1);
                        HSD_TExpUnref((s32 *)q, 5);
                    }
                    break;
                }
                q = q->next;
            }
        }
        while (*pp != 0) {
            n = *pp;
            if (type == 7 || type == n->type) {
                switch (kind = n->type) {
                case 1:
                    if (n->c_ref == 0 && n->a_ref == 0) {
                        unlink2_8015(pp, kind);
                    } else goto adv2;
                    break;
                case 4:
                    if (n->c_scale == 0) {
                        unlink2_8015(pp, kind);
                    } else goto adv2;
                    break;
                default:
                    __assert(&lbl_801FF370, 0x10C, &lbl_801FF380);
                    goto adv2;
                }
            } else {
adv2:
                pp = &(*pp)->next;
            }
        }
    }
    return head;
}

s32 *HSD_TExpTev(s32 *arg0) {
    s32 *p;
    s32 pad[4];
    if (arg0 == 0) {
        __assert(&lbl_801FF370, 0x127, "texp_list");
    }
    p = (s32 *)hsdAllocMemPiece(0x6C);
    if (p == 0) {
        __assert(&lbl_801FF370, 0x3F, &lbl_801FF378);
    }
    memset(p, 0xFF, 0x6C);
    p[0] = 1;
    p[1] = *arg0;
    *arg0 = (s32)p;
    p[2] = 0;
    p[5] = 0;
    p[0x19] = 0;
    p[10] = 0;
    p[0x12] = 0;
    p[12] = 0;
    p[0x14] = 0;
    p[14] = 0;
    p[0x16] = 0;
    p[16] = 0;
    p[0x18] = 0;
    return p;
}

extern char lbl_801A77D4[];

N15B *HSD_TExpCnst(u32 key, s32 a, s32 b, N15B **head) {
    N15B *p;
    s32 pad[2];
    if (head == 0) {
        __assert(&lbl_801FF370, 0x16a, "texp_list");
    }
    for (p = *head; p != 0; p = p->next) {
        if (p->type == 4 && p->key == key && p->a == a) {
            if (p->b != b) {
                __assert(&lbl_801FF370, 0x171, "texp->cnst.ctype == type");
            }
            return p;
        }
    }
    if (a == 7) {
        return 0;
    }
    p = (N15B *)hsdAllocMemPiece(0x14);
    if (p == 0) {
        __assert(&lbl_801FF370, 0x47, &lbl_801FF378);
    }
    p->type = 4;
    p->next = *head;
    *head = p;
    p->e = 0;
    p->key = key;
    p->a = a;
    p->b = b;
    p->c = 0xff;
    p->d = 0xff;
    p->f = 0;
    return p;
}

void HSD_TExpColorOp(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4) {
    s32 kind;
    u8 flag;
    s32 pad[2];
    if (arg0 == 0) {
        __assert(&lbl_801FF370, 0x19A, &lbl_801FF378);
    }
    if (arg0 == 0) {
        kind = 0;
    } else if ((u32)arg0 + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)arg0 + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *arg0;
    }
    if (kind != 1) {
        __assert(&lbl_801FF370, 0x19B, "HSD_TExpGetType(texp) == HSD_TE_TEV");
    }
    ((u8 *)arg0)[0xD] = arg1;
    if (arg4 != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    ((u8 *)arg0)[0xE] = flag;
    if (arg1 <= 1) {
        ((s8 *)arg0)[0xF] = arg2;
        ((s8 *)arg0)[0x10] = arg3;
    } else {
        ((s8 *)arg0)[0xF] = 0;
        ((s8 *)arg0)[0x10] = 0;
    }
}

void HSD_TExpAlphaOp(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4) {
    s32 kind;
    u8 flag;
    s32 pad[2];
    if (arg0 == 0) {
        __assert(&lbl_801FF370, 0x1B4, &lbl_801FF378);
    }
    if (arg0 == 0) {
        kind = 0;
    } else if ((u32)arg0 + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)arg0 + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *arg0;
    }
    if (kind != 1) {
        __assert(&lbl_801FF370, 0x1B5, lbl_801A77F0);
    }
    ((u8 *)arg0)[0x19] = arg1;
    if (arg4 != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    ((u8 *)arg0)[0x1A] = flag;
    if (arg1 <= 1) {
        ((s8 *)arg0)[0x1B] = arg2;
        ((s8 *)arg0)[0x1C] = arg3;
    } else {
        ((s8 *)arg0)[0x1B] = 0;
        ((s8 *)arg0)[0x1C] = 0;
    }
}

void HSD_TExpColorInSub(Owner5BDC *o, s32 type, s32 ptrv, s32 idx) {
    s32 *ptr = (s32 *)ptrv;
    Slot8015 old = o->slots[idx];
    u8 swap;
    u8 v;

    o->slots[idx].kind = HSD_TExpGetType(ptr);
    o->slots[idx].type = type;
    o->slots[idx].ptr = ptr;
    o->slots[idx].state = 0xFF;
    switch (type) {
    case 7:
        o->slots[idx].state = 0xF;
        o->slots[idx].kind = 0;
        o->slots[idx].ptr = 0;
        break;
    case 8:
        o->slots[idx].state = 0xC;
        o->slots[idx].kind = 5;
        o->slots[idx].ptr = 0;
        break;
    case 12:
        o->slots[idx].state = 0xD;
        o->slots[idx].kind = 5;
        o->slots[idx].ptr = 0;
        break;
    case 9: case 10: case 11: case 13: case 14: case 15:
        o->slots[idx].state = 0xE;
        switch (type) {
        case 9: v = 7; break;
        case 10: v = 6; break;
        case 11: v = 5; break;
        case 13: v = 3; break;
        case 14: v = 2; break;
        case 15: v = 1; break;
        default:
            __assert(&lbl_801FF370, 0x1F4, &lbl_801FF380);
            break;
        }
        if (o->sel20 == 0xFF) {
            o->sel20 = v;
        } else if (o->sel20 == v) {
            HSD_Panic(&lbl_801FF370, 0x1F9, "tev can't select multiple konst input.\n");
        }
        o->slots[idx].kind = 6;
        break;
    default:
        switch (o->slots[idx].kind) {
        case 0:
            o->slots[idx].kind = 0;
            o->slots[idx].type = 7;
            o->slots[idx].state = 0xF;
            break;
        case 1:
            (type == 1 || type == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x209, "sel == HSD_TE_RGB || sel == HSD_TE_A");
            (idx == 3 || type != 1 || ((u8 *)ptr)[0xE]) ? ((void)0) : __assert(&lbl_801FF370, 0x20B, "idx == 3 || sel != HSD_TE_RGB || exp->tev.c_clamp");
            (idx == 3 || type != 5 || ((u8 *)ptr)[0x1A]) ? ((void)0) : __assert(&lbl_801FF370, 0x20C, "idx == 3 || sel != HSD_TE_A || exp->tev.a_clamp");
            REF8015(&o->slots[idx]);
            break;
        case 4:
            o->slots[idx].type = ((u8 *)ptr)[0xC];
            REF8015(&o->slots[idx]);
            break;
        case 2:
            swap = 0xFF;
            switch (type) {
            case 1: o->slots[idx].state = 8; swap = 0; break;
            case 2: o->slots[idx].state = 8; swap = 1; break;
            case 3: o->slots[idx].state = 8; swap = 2; break;
            case 4: o->slots[idx].state = 8; swap = 3; break;
            case 5: o->slots[idx].state = 9; break;
            default:
                __assert(&lbl_801FF370, 0x22F, &lbl_801FF380);
                break;
            }
            if (o->sel1E == 0xFF) {
                o->sel1E = swap;
            } else {
                (swap == 0xFF || o->sel1E == swap) ? ((void)0) : __assert(&lbl_801FF370, 0x234, "swap == HSD_TE_UNDEF || tev->tex_swap == swap");
            }
            break;
        case 3:
            swap = 0xFF;
            switch (type) {
            case 1: o->slots[idx].state = 10; swap = 0; break;
            case 2: o->slots[idx].state = 10; swap = 1; break;
            case 3: o->slots[idx].state = 10; swap = 2; break;
            case 4: o->slots[idx].state = 10; swap = 3; break;
            case 5: o->slots[idx].state = 11; break;
            default:
                __assert(&lbl_801FF370, 0x25F, &lbl_801FF380);
                break;
            }
            if (o->sel1F == 0xFF) {
                o->sel1F = swap;
            } else {
                (swap == 0xFF || o->sel1F == swap) ? ((void)0) : __assert(&lbl_801FF370, 0x264, "swap == HSD_TE_UNDEF || tev->ras_swap == swap");
            }
            break;
        default:
            __assert(&lbl_801FF370, 0x276, &lbl_801FF380);
            break;
        }
        break;
    }
    HSD_TExpUnref(old.ptr, old.type);
}

void HSD_TExpColorIn(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 *p = arg0;
    s32 kind;
    if (p == 0) {
        __assert(&lbl_801FF370, 0x2B5, &lbl_801FF378);
    }
    if (p == 0) {
        kind = 0;
    } else if ((u32)p + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)p + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *p;
    }
    if (kind != 1) {
        __assert(&lbl_801FF370, 0x2B6, lbl_801A77F0);
    }
    HSD_TExpColorInSub((void *)p, a1, a2, 0);
    HSD_TExpColorInSub((void *)p, a3, a4, 1);
    HSD_TExpColorInSub((void *)p, a5, a6, 2);
    HSD_TExpColorInSub((void *)p, a7, a8, 3);
}

void HSD_TExpAlphaInSub(s32 *base, s32 type, s32 ptrv, s32 idx) {
    Owner8015 *o = (Owner8015 *)base;
    s32 *ptr = (s32 *)ptrv;
    Slot8015 old = o->slots[idx];
    u8 v;

    o->slots[idx].type = type;
    o->slots[idx].ptr = ptr;
    o->slots[idx].kind = HSD_TExpGetType(ptr);
    o->slots[idx].state = 0xFF;
    switch (type) {
    case 7:
        o->slots[idx].kind = 0;
        o->slots[idx].state = 7;
        o->slots[idx].ptr = 0;
        break;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        o->slots[idx].ptr = 0;
        o->slots[idx].state = 6;
        switch (type) {
        case 9: v = 7; break;
        case 10: v = 6; break;
        case 11: v = 5; break;
        case 12: v = 4; break;
        case 13: v = 3; break;
        case 14: v = 2; break;
        case 15: v = 1; break;
        default: v = 0; break;
        }
        if (o->sel == 0xFF) {
            o->sel = v;
        } else {
            (o->sel == v) ? ((void)0) : __assert(&lbl_801FF370, 0x2EE, "tev->kasel == ksel");
        }
        o->slots[idx].kind = 6;
        break;
    default:
        switch (o->slots[idx].kind) {
        case 0:
            o->slots[idx].ptr = 0;
            o->slots[idx].kind = 0;
            o->slots[idx].type = 7;
            o->slots[idx].state = 7;
            break;
        case 1:
            (type == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x305, "sel == HSD_TE_A");
            (idx == 3 || ((u8 *)ptr)[0x1A]) ? ((void)0) : __assert(&lbl_801FF370, 0x306, "idx == 3 || exp->tev.a_clamp");
            REF8015(&o->slots[idx]);
            break;
        case 4:
            (type == 5 || type == 6) ? ((void)0) : __assert(&lbl_801FF370, 0x30A, "sel == HSD_TE_A || sel == HSD_TE_X");
            (((u8 *)ptr)[0xC] == 6) ? ((void)0) : __assert(&lbl_801FF370, 0x30B, "exp->cnst.comp == HSD_TE_X");
            o->slots[idx].type = 6;
            REF8015(&o->slots[idx]);
            break;
        case 2:
            (type == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x310, "sel == HSD_TE_A");
            o->slots[idx].state = 4;
            break;
        case 3:
            (type == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x314, "sel == HSD_TE_A");
            o->slots[idx].state = 5;
            break;
        default:
            __assert(&lbl_801FF370, 0x318, &lbl_801FF380);
            break;
        }
        break;
    }
    HSD_TExpUnref(old.ptr, old.type);
}

void HSD_TExpAlphaIn(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 *p = arg0;
    s32 kind;
    if (p == 0) {
        __assert(&lbl_801FF370, 0x337, &lbl_801FF378);
    }
    if (p == 0) {
        kind = 0;
    } else if ((u32)p + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)p + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *p;
    }
    if (kind != 1) {
        __assert(&lbl_801FF370, 0x338, lbl_801A77F0);
    }
    HSD_TExpAlphaInSub(p, a1, a2, 0);
    HSD_TExpAlphaInSub(p, a3, a4, 1);
    HSD_TExpAlphaInSub(p, a5, a6, 2);
    HSD_TExpAlphaInSub(p, a7, a8, 3);
}

void HSD_TExpOrder(s32 *arg0, s32 arg1, s32 arg2) {
    s32 kind;
    if (arg0 == 0) {
        __assert(&lbl_801FF370, 0x347, &lbl_801FF378);
    }
    if (arg0 == 0) {
        kind = 0;
    } else if ((u32)arg0 + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)arg0 + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *arg0;
    }
    if (kind != 1) {
        __assert(&lbl_801FF370, 0x348, lbl_801A77F0);
    }
    arg0[0x64 / 4] = arg1;
    if (arg2 == 0xFF) {
        ((u8 *)arg0)[0x68] = 0xFF;
    } else {
        ((u8 *)arg0)[0x68] = arg2;
    }
}

s32 AssignColorReg(u8 *arg0, s32 idx, Pair5CA4C *arg2) {
    static s32 alpha_in[4] = { 3, 5, 7, 1 };
    static s32 color_in[4] = { 2, 4, 6, 0 };
    CC78Obj *obj = (CC78Obj *)arg0;
    CC78Slot *slot = obj->e[idx].p;
    s32 i;
    if (slot->a != 0xFF) {
        if (slot->a < 4) {
            return -1;
        }
        obj->e[idx].type = 5;
        if (slot->type == 6) {
            obj->e[idx].arg = alpha_in[slot->a - 4];
        } else {
            obj->e[idx].arg = color_in[slot->a - 4];
        }
        return 0;
    }
    if (slot->type == 6) {
        for (i = 4; i < 8; i++) {
            if (arg2->e[i].b == 0) {
                arg2->e[i].b = 1;
                slot->a = i;
                slot->b = 3;
                obj->e[idx].type = 5;
                obj->e[idx].arg = alpha_in[i - 4];
                return 0;
            }
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (arg2->e[i].a == 0) {
                arg2->e[i].a = 3;
                slot->a = i;
                slot->b = 0;
                obj->e[idx].type = 5;
                obj->e[idx].arg = color_in[i - 4];
                return 0;
            }
        }
    }
    return -1;
}

s32 AssignAlphaReg(u8 *a, s32 idx, u8 *c) {
    static s32 alpha_in[4] = { 1, 2, 3, 0 };
    u8 *e = a + idx * 8;
    u8 *t = *(u8 **)(e + 0x48);
    u8 k = t[0xE];
    s32 i;
    u8 *p;
    if (k != 0xFF) {
        if (k < 4) return -1;
        e[0x44] = 5;
        e[0x46] = alpha_in[t[0xE] - 4];
        return 0;
    }
    p = c + 8;
    for (i = 4; i < 8; p += 2, i++) {
        if (p[0xD] == 0) {
            c[i * 2 + 0xD] = 1;
            t[0xE] = i;
            t[0xF] = 3;
            a[idx * 8 + 0x44] = 5;
            a[idx * 8 + 0x46] = alpha_in[i - 4];
            return 0;
        }
    }
    return -1;
}

s32 AssignColorKonst(CC78Obj *obj, s32 idx, CC78Pairs *pairs) {
    static s32 scalar_sel[4][4] = {
        { 0x10, 0x14, 0x18, 0x1C },
        { 0x11, 0x15, 0x19, 0x1D },
        { 0x12, 0x16, 0x1A, 0x1E },
        { 0x13, 0x17, 0x1B, 0x1F },
    };
    static s32 color_sel[4] = { 0xC, 0xD, 0xE, 0xF };
    CC78Slot *slot = obj->e[idx].p;
    s32 i;
    if (slot->a != 0xFF) {
        if (slot->a >= 4) return -1;
        if (slot->type == 6) {
            obj->v = scalar_sel[slot->a][slot->b];
            obj->e[idx].type = 6;
            obj->e[idx].arg = 0xE;
        } else {
            obj->v = color_sel[slot->a];
            obj->e[idx].type = 6;
            obj->e[idx].arg = 0xE;
        }
        return 0;
    }
    if (slot->type == 6) {
        for (i = 1; i < 4; i++) {
            if (pairs->p[i].flag == 0) {
                pairs->p[i].flag = 1;
                slot->a = i;
                slot->b = 3;
                obj->v = scalar_sel[slot->a][slot->b];
                obj->e[idx].type = 6;
                obj->e[idx].arg = 0xE;
                return 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (pairs->p[i].cnt < 3) {
                slot->a = i;
                slot->b = pairs->p[i].cnt++;
                obj->v = scalar_sel[slot->a][slot->b];
                obj->e[idx].type = 6;
                obj->e[idx].arg = 0xE;
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (pairs->p[i].cnt == 0) {
                pairs->p[i].cnt = 3;
                slot->a = i;
                slot->b = 0;
                obj->v = color_sel[slot->a];
                obj->e[idx].type = 6;
                obj->e[idx].arg = 0xE;
                return 0;
            }
        }
    }
    return -1;
}

s32 AssignAlphaKonst(E98Obj *p, s32 idx, CC78Pairs *pairs) {
    static s32 scalar_sel[4][4] = {
        { 0x10, 0x14, 0x18, 0x1C },
        { 0x11, 0x15, 0x19, 0x1D },
        { 0x12, 0x16, 0x1A, 0x1E },
        { 0x13, 0x17, 0x1B, 0x1F },
    };
    E98Ent *e = p->s[idx].e;
    s32 i;
    if (e->a != 0xFF) {
        if (e->a >= 4) return -1;
        p->v = scalar_sel[e->a][e->b];
        p->s[idx].a = 6;
        p->s[idx].b = 6;
        return 0;
    }
    for (i = 1; i < 4; i++) {
        if (pairs->p[i].flag == 0) {
            pairs->p[i].flag = 1;
            e->a = i;
            e->b = 3;
            p->v = scalar_sel[e->a][e->b];
            p->s[idx].a = 6;
            p->s[idx].b = 6;
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (pairs->p[i].cnt < 3) {
            e->a = i;
            e->b = pairs->p[i].cnt++;
            p->v = scalar_sel[e->a][e->b];
            p->s[idx].a = 6;
            p->s[idx].b = 6;
            return 0;
        }
    }
    return -1;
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
    s32 a_ref;
    u8 a_dst;
    u8 a_op;
    u8 a_clamp;
    u8 a_bias;
    u8 a_scale;
    u8 c_range;
    u8 tex_swap;
    u8 ras_swap;
    u8 kcsel;
    u8 kasel;
    HSD_TEArg c_in[4];
    HSD_TEArg a_in[4];
} HSD_TETev;

typedef union HSD_TExp {
    s32 type;
    HSD_TETev tev;
} HSD_TExp;

static inline s32 IsThroughColor(HSD_TETev *tev) {
    return tev->c_op == 0 && tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_bias == 0 && tev->c_scale == 0;
}

static inline s32 IsThroughAlpha(HSD_TETev *tev) {
    return tev->a_op == 0 && tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_bias == 0 && tev->a_scale == 0;
}

s32 TExpAssignReg(u8 *arg0, void *res) {
    HSD_TETev *tev = (HSD_TETev *)arg0;
    s32 i;
    s32 val;
    if (tev->c_ref > 0) {
        if (tev->kcsel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == 4) {
                    val = AssignColorReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x47D, "val >= 0");
                        return val;
                    }
                }
            }
        } else if (IsThroughColor(tev) && tev->c_in[3].type == 4) {
            if (AssignColorReg((u8 *)tev, 3, res) < 0) {
                val = AssignColorKonst((CC78Obj *)tev, 3, res);
                if (val < 0) {
                    (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x489, "val >= 0");
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == 4 && AssignColorKonst((CC78Obj *)tev, i, res) < 0) {
                    val = AssignColorReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x496, "val >= 0");
                        return val;
                    }
                }
            }
            for (; i < 4; i++) {
                if (tev->c_in[i].type == 4) {
                    val = AssignColorReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x49F, "val >= 0");
                        return val;
                    }
                }
            }
        }
    }
    if (tev->a_ref > 0) {
        if (tev->kasel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == 4) {
                    val = AssignAlphaReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4AF, "val >= 0");
                        return val;
                    }
                }
            }
        } else if (IsThroughAlpha(tev) && tev->a_in[3].type == 4) {
            if (AssignAlphaReg((u8 *)tev, 3, res) < 0) {
                val = AssignAlphaKonst((E98Obj *)tev, 3, res);
                if (val < 0) {
                    (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4BB, "val >= 0");
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == 4 && AssignAlphaKonst((E98Obj *)tev, i, res) < 0) {
                    val = AssignAlphaReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4C8, "val >= 0");
                        return val;
                    }
                }
            }
            for (; i < 4; i++) {
                if (tev->a_in[i].type == 4) {
                    val = AssignAlphaReg((u8 *)tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4D1, "val >= 0");
                        return val;
                    }
                }
            }
        }
    }
    return 0;
}

void TExp2TevDesc(void *src, void *dst, s32 *a2, s32 *a3) {
    static s32 out_reg[4] = { 1, 2, 3, 0 };
    S8015D458Src *s = src;
    S8015D458Dst *d = dst;
    s32 type;
    if (s == NULL) __assert(&lbl_801FF370, 0x509, &lbl_801FF378);
    if (d == NULL) __assert(&lbl_801FF370, 0x50A, &lbl_801FF384);
    if (s == NULL) type = 0;
    else if ((u32)s + 0x10000 == 0xFFFF) type = 2;
    else if ((u32)s + 0x10000 == 0xFFFE) type = 3;
    else type = s->f0;
    if (type != 1) __assert(&lbl_801FF370, 0x50B, "HSD_TExpGetType(texp) == HSD_TE_TEV");
    d->next = 0;
    d->flags = 1;
    d->tobj = s->tex;
    if (s->tex == 0) { d->coord = 0xFF; d->map = 0xFF; }
    d->color = (s->chan == 0xFF) ? 0xFF : s->chan;
    d->ras_swap = (s->ras_swap == 0xFF) ? 0 : s->ras_swap;
    d->tex_swap = (s->tex_swap == 0xFF) ? 0 : s->tex_swap;
    d->kcsel = (s->kcsel == 0xFF) ? 0 : s->kcsel;
    d->kasel = (s->kasel == 0xFF) ? 0 : s->kasel;
    if (s->c_op == 0xFF || (s->c_ref == 0 && s->a_op != 8 && s->a_op != 9 && s->a_op != 10 && s->a_op != 11 && s->a_op != 12 && s->a_op != 13)) {
        d->clr_op = 0; d->clr_a = 0xF; d->clr_b = 0xF; d->clr_c = 0xF;
        if (*a2 != 0) { *a2 = 0; d->clr_d = 0xF; } else d->clr_d = 0;
        d->clr_scale = 0; d->clr_bias = 0; d->clr_clamp = 0; d->clr_out_reg = 0;
    } else {
        d->clr_op = s->c_op;
        d->clr_a = (s->c_arg0 == 0xFF) ? 0xF : s->c_arg0;
        d->clr_b = (s->c_arg1 == 0xFF) ? 0xF : s->c_arg1;
        d->clr_c = (s->c_arg2 == 0xFF) ? 0xF : s->c_arg2;
        d->clr_d = (s->c_arg3 == 0xFF) ? 0xF : s->c_arg3;
        d->clr_scale = (s->c_scale == 0xFF) ? 0 : s->c_scale;
        d->clr_bias = (s->c_bias == 0xFF) ? 0 : s->c_bias;
        d->clr_clamp = (s->c_clamp != 0) ? 1 : 0;
        if (s->c_dst == 0xFF) __assert(&lbl_801FF370, 0x54A, "tev->c_dst != HSD_TE_UNDEF");
        d->clr_out_reg = out_reg[s->c_dst];
        if (d->clr_out_reg == 0) *a2 = 0;
    }
    if (s->a_op == 0xFF || s->a_ref == 0) {
        d->alpha_op = 0; d->alpha_a = 7; d->alpha_b = 7; d->alpha_c = 7;
        if (*a3 != 0) { *a3 = 0; d->alpha_d = 7; } else d->alpha_d = 0;
        d->alpha_scale = 0; d->alpha_bias = 0; d->alpha_clamp = 0; d->alpha_out_reg = 0;
    } else {
        d->alpha_op = s->a_op;
        d->alpha_a = (s->a_arg0 == 0xFF) ? 7 : s->a_arg0;
        d->alpha_b = (s->a_arg1 == 0xFF) ? 7 : s->a_arg1;
        d->alpha_c = (s->a_arg2 == 0xFF) ? 7 : s->a_arg2;
        d->alpha_d = (s->a_arg3 == 0xFF) ? 7 : s->a_arg3;
        d->alpha_scale = (s->a_scale == 0xFF) ? 0 : s->a_scale;
        d->alpha_bias = (s->a_bias == 0xFF) ? 0 : s->a_bias;
        d->alpha_clamp = (s->a_clamp != 0) ? 1 : 0;
        if (s->a_dst == 0xFF) __assert(&lbl_801FF370, 0x56E, "tev->a_dst != HSD_TE_UNDEF");
        d->alpha_out_reg = out_reg[s->a_dst];
        if (d->alpha_out_reg == 0) *a3 = 0;
    }
    d->mode = 0;
}

void HSD_TExpSetReg(ClrNode *clist) {
    static s32 kcolor_id[4] = { 0, 1, 2, 3 };
    static s32 tevreg_id[3] = { 1, 2, 3 };
    GXColor out[8];
    u32 mask = 0;
    int i;
    for (; clist != NULL; clist = clist->next) {
        if (clist->type != 4) __assert(&lbl_801FF370, 0x586, "clist->type == HSD_TE_CNST");
        if (clist->idx < 8) {
            mask |= 1 << clist->idx;
            if (clist->kind == 1) {
                int r, g, b;
                switch (clist->fmt) {
                case 0: {
                    GXColor t = *(GXColor *)clist->data;
                    t.a = out[clist->idx].a;
                    out[clist->idx] = t;
                    break;
                }
                case 2: {
                    u32 *p = clist->data;
                    out[clist->idx].r = p[0] < 0x100 ? p[0] : 0xFF;
                    out[clist->idx].g = p[1] < 0x100 ? p[1] : 0xFF;
                    out[clist->idx].b = p[2] < 0x100 ? p[2] : 0xFF;
                    break;
                }
                default:
                    switch (clist->fmt) {
                    case 1: {
                        u16 *p = clist->data;
                        r = p[0];
                        g = p[1];
                        b = p[2];
                        break;
                    }
                    case 3: {
                        f32 *p = clist->data;
                        r = 255.0f * p[0];
                        g = 255.0f * p[1];
                        b = 255.0f * p[2];
                        break;
                    }
                    default: {
                        f64 *p = clist->data;
                        r = 255.0 * p[0];
                        g = 255.0 * p[1];
                        b = 255.0 * p[2];
                        break;
                    }
                    }
                    out[clist->idx].r = CLAMP_U8(r);
                    out[clist->idx].g = CLAMP_U8(g);
                    out[clist->idx].b = CLAMP_U8(b);
                    break;
                }
            } else {
                int v;
                u8 val;
                switch (clist->fmt) {
                case 0:
                    val = *(u8 *)clist->data;
                    break;
                case 1:
                    v = *(u16 *)clist->data;
                    val = CLAMP_U8(v);
                    break;
                case 2:
                    v = *(int *)clist->data;
                    val = CLAMP_U8(v);
                    break;
                case 3:
                    v = 255.0f * *(f32 *)clist->data;
                    val = CLAMP_U8(v);
                    break;
                default:
                    v = 255.0 * *(f64 *)clist->data;
                    val = CLAMP_U8(v);
                    break;
                }
                if (clist->idx < 4) {
                    switch (clist->chan) {
                    case 0: out[clist->idx].r = val; break;
                    case 1: out[clist->idx].g = val; break;
                    case 2: out[clist->idx].b = val; break;
                    default: out[clist->idx].a = val; break;
                    }
                } else if (clist->chan == 3) {
                    out[clist->idx].a = val;
                } else {
                    out[clist->idx].r = val;
                    out[clist->idx].g = val;
                    out[clist->idx].b = val;
                }
            }
        }
    }
    if (mask != 0) {
        GXPixModeSync();
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                GXSetTevKColor(kcolor_id[i], out[i]);
            }
        }
        for (i = 4; i < 7; i++) {
            if (mask & (1 << i)) {
                GXSetTevColor(tevreg_id[i - 4], out[i]);
            }
        }
        HSD_StateInvalidate(0x10);
        GXPixModeSync();
    }
}

void HSD_TExpSetupTev(void *arg0, ClrNode *arg1) {
    void **p = arg0;
    HSD_TExpSetReg(arg1);
    for (; p != 0; p = (void **)*p) {
        u8 *q = (u8 *)p;
        u8 *t = *(u8 **)(q + 0x74);
        if (t != 0) {
            *(s32 *)(q + 0x10) = *(s32 *)(t + 0xC);
            *(s32 *)(q + 0xC) = *(s32 *)(*(u8 **)(q + 0x74) + 0xA4);
        }
        HSD_StateAssignTev();
        HSD_SetupTevStage((void *)p);
    }
}

extern s32 HSD_TExpSimplify(s32);
extern s32 HSD_TExpSimplify2(Hold3 *);
extern void TExp2TevDesc(void *, void *, s32 *, s32 *);
extern s32 HSD_TExpMakeDag(void *, void *);
extern void HSD_TExpSchedule(s32, u8 *, u8 **, u8 *);
extern s32 lbl_801FF38C;
extern u8 lbl_801A7AA4[];
typedef struct F15DDEC_A { s32 w[0x140]; } F15DDEC_A;
s32 HSD_TExpCompile(void *arg0, void *arg1, void *arg2) {
    u8 sp59C[0x2C];
    void *sp51C[32];
    F15DDEC_A sp1C;
    s32 n, i, k;
    void *node;
    s32 sp14 = 1;
    s32 sp18 = 1;
    if (arg1 == NULL) __assert(&lbl_801FF370, 0x650, &lbl_801FF38C);
    if (arg2 == NULL) __assert(&lbl_801FF370, 0x651, lbl_801A77C8);
    memset(sp59C, 0, 0x2C);
    if (arg0 == NULL) k = 0;
    else if ((u32)arg0 == -1) k = 2;
    else if ((u32)arg0 == -2) k = 3;
    else k = *(s32 *)arg0;
    switch (k) {
    case 1: *(s32 *)((u8 *)arg0 + 8) += 1; break;
    case 4: ((u8 *)arg0)[0x10] += 1; break;
    }
    if (arg0 == NULL) k = 0;
    else if ((u32)arg0 == -1) k = 2;
    else if ((u32)arg0 == -2) k = 3;
    else k = *(s32 *)arg0;
    switch (k) {
    case 1: *(s32 *)((u8 *)arg0 + 0x14) += 1; break;
    case 4: ((u8 *)arg0)[0x10] += 1; break;
    }
    HSD_TExpSimplify((s32)arg0);
    n = HSD_TExpMakeDag(arg0, &sp1C);
    HSD_TExpSchedule(n, (u8 *)&sp1C, (u8 **)sp51C, sp59C);
    for (i = 0; i < n; i++) {
        if (TExpAssignReg(sp51C[i], sp59C) < 0) __assert(&lbl_801FF370, 0x671, lbl_801A7AA4);
    }
    for (i = n - 1; i >= 0; i--) HSD_TExpSimplify2(sp51C[i]);
    n = HSD_TExpMakeDag(arg0, &sp1C);
    HSD_TExpSchedule(n, (u8 *)&sp1C, (u8 **)sp51C, sp59C);
    *(void **)arg1 = NULL;
    for (i = 0; i < n; i++) {
        node = (void *)hsdAllocMemPiece(0x78);
        *(s32 *)((u8 *)node + 8) = HSD_Index2TevStage(i);
        TExp2TevDesc(sp51C[n - i - 1], node, &sp14, &sp18);
        *(void **)node = *(void **)arg1;
        *(void **)arg1 = node;
    }
    *(void **)arg2 = HSD_TExpFreeList(*(void **)arg2, 1, 1);
    *(void **)arg2 = HSD_TExpFreeList(*(void **)arg2, 4, 0);
    return n;
}

void HSD_TExpFreeTevDesc(void *p) {
    extern void hsdFreeMemPiece(void *, s32);
    while (p != NULL) {
        void *next = *(void **)p;
        hsdFreeMemPiece(p, 0x78);
        p = next;
    }
}
