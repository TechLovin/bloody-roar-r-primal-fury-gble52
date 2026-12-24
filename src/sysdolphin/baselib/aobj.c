/* 0x8013F4C8-0x8014070C. File name from an assert. */
#include "common.h"

extern void fn_8013F5B0();
typedef struct N8013FD34 N8013FD34;

struct N8013FD34 {
    N8013FD34 *p0; N8013FD34 *p4; N8013FD34 *p8; N8013FD34 *pC; N8013FD34 *p10; u32 f14; N8013FD34 *p18;
    char pad1C[0x7C - 0x1C]; N8013FD34 *p7C; N8013FD34 *p80;
};

static inline int visible_8013FD34(N8013FD34 *n) {
    if (n->f14 & 0x4020) return 0;
    return 1;
}

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
typedef struct AnimCtl {
    u32 flags;
    f32 cur;
    f32 start;
    f32 end;
    f32 speed;
    void *handle;
} AnimCtl;
extern f32 fn_8013F760(f32, f32);
extern void fn_80145AE4(void *, s32, s32, f32);
extern void fn_80146638(void *, s32, s32, f32);
extern s32 lbl_801FFED4;
extern s32 lbl_801FFED8;
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;
extern void *__va_arg(va_list, int);

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))

#define va_arg(ap, t) (*((t *)__va_arg(ap, _var_arg_typeof(t))))

extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
typedef struct FBNode {
    u8 pad0[4];
    struct FBNode *next;
    struct FBNode *child;
    struct FBNode *list;
    void *f10;
    void *f14;
    void *f18;
    u8 pad1c[0x64 - 0x1C];
    void *f64;
} FBNode;
extern void fn_8013F9F8(void *, void *, s32, s32, s32, s32);
extern s32 fn_8013F7BC(s32);
void fn_801615F4(void *, int, void *);
extern void fn_8016164C(void *, s32, void *);
typedef struct Obj14167C { void *vt; u16 cnt; u16 pad; u16 pad8; u16 prio; } Obj14167C;
typedef struct S13F7BC { u32 flags; f32 f4; void *p8; void *pC; } S13F7BC;
typedef struct D13F7BC { u32 flags; u8 pad4[0x10]; void *p14; void *p18; } D13F7BC;
void fn_8013F9C8(s32 arg0);
void fn_8013F8EC(void *);
void fn_801543A0(void *, int, int);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void fn_8013F8EC(void *);
void fn_8013F8EC(void *);
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_8013F570(void *, f32);
void fn_8013F4C8(void) {
    M2C_UNK fn_801543A0(void *, M2C_UNK, M2C_UNK);
    extern char lbl_801F99A0[];
    fn_801543A0(lbl_801F99A0, 0x1C, 4);
}

void *fn_8013F4F8(void) {
    extern char lbl_801F99A0[];
    return lbl_801F99A0;
}

void fn_8013F504(void) {
    extern s32 lbl_801FFED4;
    extern s32 lbl_801FFED8;
    lbl_801FFED4 = 0;
    lbl_801FFED8 = 0;
}

void fn_8013F514(void) {
    extern void *lbl_801FFED0;
    extern s32 lbl_801FFED4;
    extern s32 lbl_801FFED8;
    void *n;
    void (*f)(void);
    if (lbl_801FFED4 != 0 && lbl_801FFED8 == 0) {
        for (n = lbl_801FFED0; n != NULL; n = M2C_FIELD(n, void **, 0)) {
            f = M2C_FIELD(n, void **, 4);
            f();
        }
    }
}

void fn_8013F570(void *arg0, f32 farg0) {
    M2C_UNK fn_80145A40(s32);
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 4) = farg0;
        M2C_FIELD(arg0, s32 *, 0) = (s32) ((M2C_FIELD(arg0, s32 *, 0) & 0xBFFFFFFF) | 0x08000000);
        fn_80145A40(M2C_FIELD(arg0, s32 *, 0x14));
    }
}

void fn_8013F5B0(s32 arg0, void *arg1, s32 arg2) {
    extern void fn_80145A40(void *, f32);
    extern void fn_80145AE4();
    extern void fn_80146638();
    AnimCtl *p = (AnimCtl *)arg0;
    f32 delta;
    if (p != NULL && (p->flags & 0x40000000) == 0) {
        if (p->flags & 0x08000000) {
            p->flags &= ~0x08000000;
            delta = 0.0f;
        } else {
            delta = p->speed;
            p->cur = delta + p->cur;
        }
        if ((p->flags & 0x20000000) && p->end <= p->cur) {
            if (p->start < p->end) {
                fn_80145AE4(p->handle, arg1, arg2);
                p->cur = p->start + fn_8013F760(p->cur - p->start, p->end - p->start);
                fn_80145A40(p->handle, p->cur);
            } else {
                p->cur = p->end;
                delta = 0.0f;
                p->flags |= 0x04000000;
            }
        } else {
            p->flags &= ~0x04000000;
        }
        if (p->flags & 0x10000000) {
            fn_80146638(p->handle, arg1, 0);
        } else {
            fn_80146638(p->handle, arg1, arg2);
        }
        if (!(p->flags & 0x20000000) && p->end <= p->cur && p != NULL) {
            fn_80145AE4(p->handle, arg1, arg2, p->speed);
            p->flags |= 0x40000000;
        }
        if (p->flags & 0x40000000) {
            lbl_801FFED4++;
        } else {
            lbl_801FFED8++;
        }
    }
}

f32 fn_8013F760(f32 farg0, f32 farg1) {
    f32 __cvt_sll_flt();
    void __cvt_dbl_usll(f32);
    f32 x;
    f32 pad[2];
    if (__fabsf(farg1) > __fabsf(farg0)) {
        x = farg0;
    } else {
        x = farg0 / farg1;
    }
    __cvt_dbl_usll(x);
    return farg0 - farg1 * __cvt_sll_flt();
}

extern f32 lbl_80201AF0;
extern u8 lbl_801A5EF0[], lbl_801A5EFC[];
s32 fn_8013F7BC(s32 a0) {
    extern void *fn_8013F95C(void);
    extern void fn_801406EC(void *, f32);
    extern void fn_801406FC(void *, f32);
    extern void *fn_801466A8(void *);
    extern void fn_8014595C(void *);
    extern void fn_8014BAC8(void *);
    extern void *fn_8014B7B0(void *);
    extern void *fn_80156030(int, void *, int);
    extern void fn_801615F4(void *, int, void *);
    S13F7BC *arg0 = (S13F7BC *)a0;
    D13F7BC *d;
    void *r;
    Obj14167C *res;
    u16 *p;
    u32 fl;
    if (arg0 != 0) {
        d = fn_8013F95C();
        fl = arg0->flags;
        if (d != 0) {
            d->flags = (fl & 0x30000000) | d->flags;
        }
        fn_801406EC(d, lbl_80201AF0);
        fn_801406FC(d, arg0->f4);
        r = fn_801466A8(arg0->p8);
        if (d != 0) {
            if (d->p14 != 0) {
                fn_8014595C(d->p14);
            }
            d->p14 = r;
        }
        if (arg0->pC != 0) {
            res = fn_80156030(0, arg0->pC, 0);
            r = res;
            if (res != 0) {
                if (res != 0) {
                    p = &res->cnt;
                    *p = *p + 1;
                    if (*p == 0xFFFF) {
                        fn_801615F4(lbl_801A5EF0, 0x5D, lbl_801A5EFC);
                    }
                }
            } else {
                r = fn_8014B7B0(arg0->pC);
            }
            if (d != 0) {
                if (d->p18 != 0) {
                    fn_8014BAC8(d->p18);
                }
                d->p18 = r;
            }
        }
        return (s32)d;
    }
    return 0;
}

void fn_8013F8EC(Obj8013F8EC *arg0) {
    void fn_8014595C(void *);
    void fn_8014BAC8(void *);
    if (arg0 != NULL) {
        if (arg0 != NULL) {
            if (arg0->unk14 != NULL) {
                fn_8014595C(arg0->unk14);
            }
            arg0->unk14 = NULL;
        }
        if (arg0 != NULL) {
            if (arg0->unk18 != NULL) {
                fn_8014BAC8(arg0->unk18);
            }
            arg0->unk18 = NULL;
        }
        fn_8013F9C8((s32)arg0);
    }
}

void *fn_8013F95C(void) {
    void *fn_80154220(void *);
    extern char lbl_801F99A0[];
    extern M2C_UNK lbl_801FF0C0;
    extern M2C_UNK lbl_801FF0C8;
    extern f32 lbl_80201AF4;
    void *p = fn_80154220(lbl_801F99A0);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF0C0, 0x1E9, &lbl_801FF0C8);
    }
    memset(p, 0, 0x1C);
    *(s32 *)p = 0x40000000;
    *(f32 *)((char *)p + 0x10) = lbl_80201AF4;
    return p;
}

void fn_8013F9C8(s32 arg0) {
    void fn_80154378(void *, s32);
    extern char lbl_801F99A0[];
    if (arg0 != 0) {
        fn_80154378(lbl_801F99A0, arg0);
    }
}

#pragma push
#pragma dont_inline off
void fn_8013F9F8(void *a, void *b, s32 c, s32 fn, s32 idx, s32 args) {
    switch (idx) {
    case 0: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 1: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 2: ((void (*)(void *, s32, s32))fn)(a, *(s32 *)args, c); break;
    case 3: ((void (*)(void *, void *, s32))fn)(a, *(void **)args, c); break;
    case 4: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 8: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 5: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 6: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 7: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 9: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 10: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    case 11: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    }
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_8013FB14(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void fn_8013F9F8(void *, void *, s32, s32, s32, s32);
    s32 f = arg1 & 0x400;
    while (arg0 != NULL) {
        if (f != 0 && *(void **)((char *)arg0 + 0x64) != NULL) {
            fn_8013F9F8(*(void **)((char *)arg0 + 0x64), arg0, 0xB, arg2, arg3, arg4);
        }
        arg0 = *(void **)((char *)arg0 + 8);
    }
}
#pragma pop

#pragma push
#pragma dont_inline off
void fn_8013FB88(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 f = arg1 & 0x200;
    while (arg0 != NULL) {
        if (f != 0 && *(void **)((char *)arg0 + 0x18) != NULL) {
            fn_8013F9F8(*(void **)((char *)arg0 + 0x18), arg0, 0xA, arg2, arg3, arg4);
        }
        arg0 = *(void **)arg0;
    }
}
#pragma pop

#pragma push
#pragma dont_inline off
void fn_8013FBFC(FBNode *node, s32 flags, s32 a, s32 b, s32 c) {
    s32 m4 = flags & 4;
    s32 m80 = flags & 0x80;
    s32 m400 = flags & 0x400;
    s32 m100 = flags & 0x100;
    FBNode *p;
    for (; node != NULL; node = node->next) {
        if (m4 != 0 && node->f10 != NULL) {
            fn_8013F9F8(node->f10, node, 3, a, b, c);
        }
        if ((p = node->child) != NULL) {
            if (m80 != 0 && p->f14 != NULL) {
                fn_8013F9F8(p->f14, p, 8, a, b, c);
            }
            for (p = p->child; p != NULL; p = p->child) {
                if (m400 != 0 && p->f64 != NULL) {
                    fn_8013F9F8(p->f64, p, 0xb, a, b, c);
                }
            }
        }
        for (p = node->list; p != NULL; p = p->next) {
            if (m100 != 0 && p->f18 != NULL) {
                fn_8013F9F8(p->f18, p, 9, a, b, c);
            }
        }
    }
}
#pragma pop

extern char lbl_801FF0C0, lbl_801FF0CC;

#define F8(p, o, t) (*(t *)((char *)(p) + (o)))

#pragma push
#pragma dont_inline off
void fn_8013FD34(N8013FD34 *n, s32 a, s32 b, s32 c, s32 d) {
    N8013FD34 *p, *q, *r;
    s32 m, t, m4, m80, m100;
    N8013FD34 *s;
    if (n == NULL) fn_801615F4(&lbl_801FF0C0, 0x2CB, &lbl_801FF0CC);
    m = a & 0x20;
    if (m != 0 && n->p7C != NULL) fn_8013F9F8(n->p7C, n, 6, b, c, d);
    if (visible_8013FD34(n)) {
        m4 = a & 4;
        m80 = a & 0x80;
        m100 = a & 0x100;
        for (p = n->p18; p != NULL; p = p->p4) {
            if (m4 != 0 && p->p10 != NULL) fn_8013F9F8(p->p10, p, 3, b, c, d);
            if ((q = p->p8) != NULL) {
                if (m80 != 0 && q->f14 != 0) fn_8013F9F8((void *)q->f14, q, 8, b, c, d);
                fn_8013FB14(q->p8, a, b, c, d);
            }
            for (q = p->pC; q != NULL; q = q->p4) {
                if (m100 != 0 && q->p18 != NULL) fn_8013F9F8(q->p18, q, 9, b, c, d);
            }
        }
    }
    t = a & 0x200;
    for (q = n->p80; q != NULL; q = q->p0) {
        if (t != 0 && q->p18 != NULL) fn_8013F9F8(q->p18, q, 10, b, c, d);
    }
    if (!(n->f14 & 0x1000)) {
        for (n = n->p10; n != NULL; n = n->p8) {
            r = n;
            if (n == NULL) fn_801615F4(&lbl_801FF0C0, 0x2CB, &lbl_801FF0CC);
            if (m != 0 && n->p7C != NULL) fn_8013F9F8(r->p7C, r, 6, b, c, d);
            if (visible_8013FD34(n)) fn_8013FBFC((FBNode *)r->p18, a, b, c, d);
            for (q = n->p80; q != NULL; q = q->p0) {
                if (t != 0 && q->p18 != NULL) fn_8013F9F8(q->p18, q, 10, b, c, d);
            }
            if (!(n->f14 & 0x1000)) {
                for (s = n->p10; s != NULL; s = s->p8) fn_8013FD34(s, a, b, c, d);
            }
        }
    }
}
#pragma pop

#pragma push
#pragma dont_inline off
void fn_80140008(N8013FD34 *node, u32 mode, s32 flags, s32 b, u32 idx, ...) {
    extern void fn_8016164C();
    extern void fn_801615F4();
    va_list ap;
    union { f32 f; s32 i; } u;
    void *p, *q;
    s32 m1, m2, m3;
    if (node == NULL) return;
    va_start(ap, idx);
    switch (idx) {
    case 1: case 5: case 9:
        u.f = va_arg(ap, f64);
        break;
    case 2: case 6: case 10:
        u.i = va_arg(ap, s32);
        break;
    case 3: case 7: case 11:
        u.i = va_arg(ap, s32);
        break;
    case 0: case 4: case 8:
        break;
    default:
        fn_8016164C(&lbl_801FF0C0, 0x33a, "unexpected argument format.\n");
        break;
    }
    switch (mode) {
    case 6:
        if (node == NULL) fn_801615F4(&lbl_801FF0C0, 0x2CB, &lbl_801FF0CC);
        if ((flags & 0x20) && F8(node, 0x7C, void *) != NULL) fn_8013F9F8(F8(node, 0x7C, void *), node, 6, b, idx, (s32)&u);
        if (visible_8013FD34(node)) fn_8013FBFC((void *)node->p18, flags, b, idx, (s32)&u);
        m1 = flags & 0x200;
        for (q = node->p80; q != NULL; q = F8(q, 0, void *)) {
            if (m1 != 0 && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 10, b, idx, (s32)&u);
        }
        if (!(node->f14 & 0x1000)) {
            for (p = node->p10; p != NULL; p = F8(p, 8, void *)) fn_8013FD34(p, flags, b, idx, (s32)&u);
        }
        break;
    case 3:
        m1 = flags & 4; m2 = flags & 0x80; m3 = flags & 0x100;
        for (; node != NULL; node = F8(node, 4, void *)) {
            if (m1 != 0 && F8(node, 0x10, void *) != NULL) fn_8013F9F8(F8(node, 0x10, void *), node, 3, b, idx, (s32)&u);
            if ((q = F8(node, 8, void *)) != NULL) {
                if (m2 != 0 && F8(q, 0x14, void *) != NULL) fn_8013F9F8(F8(q, 0x14, void *), q, 8, b, idx, (s32)&u);
                fn_8013FB14(F8(q, 8, void *), flags, b, idx, (s32)&u);
            }
            for (q = F8(node, 0xC, void *); q != NULL; q = F8(q, 4, void *)) {
                if (m3 != 0 && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 9, b, idx, (s32)&u);
            }
        }
        break;
    case 8:
        if (node != NULL) {
            if ((flags & 0x80) && F8(node, 0x14, void *) != NULL) fn_8013F9F8(F8(node, 0x14, void *), node, 8, b, idx, (s32)&u);
            node = F8(node, 8, void *);
            m1 = flags & 0x400;
            for (; node != NULL; node = F8(node, 8, void *)) {
                if (m1 != 0 && F8(node, 0x64, void *) != NULL) fn_8013F9F8(F8(node, 0x64, void *), node, 0xB, b, idx, (s32)&u);
            }
        }
        break;
    case 9:
        m1 = flags & 0x100;
        for (; node != NULL; node = F8(node, 4, void *)) {
            if (m1 != 0 && F8(node, 0x18, void *) != NULL) fn_8013F9F8(F8(node, 0x18, void *), node, 9, b, idx, (s32)&u);
        }
        break;
    case 11:
        m1 = flags & 0x400;
        for (; node != NULL; node = F8(node, 8, void *)) {
            if (m1 != 0 && F8(node, 0x64, void *) != NULL) fn_8013F9F8(F8(node, 0x64, void *), node, 0xB, b, idx, (s32)&u);
        }
        break;
    case 7:
        m1 = flags & 0x40; m2 = flags & 0x800;
        for (; node != NULL; node = F8(node, 0xC, void *)) {
            if (m1 != 0 && F8(node, 0x48, void *) != NULL) fn_8013F9F8(F8(node, 0x48, void *), node, 7, b, idx, (s32)&u);
            if ((q = F8(node, 0x18, void *)) != NULL) {
                if (m2 != 0 && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 0xC, b, idx, (s32)&u);
                fn_8013FB88(F8(q, 0x1C, void *), flags, b, idx, (s32)&u);
            }
            if ((q = F8(node, 0x1C, void *)) != NULL) {
                if (m2 != 0 && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 0xC, b, idx, (s32)&u);
                fn_8013FB88(F8(q, 0x1C, void *), flags, b, idx, (s32)&u);
            }
        }
        break;
    case 2:
        if (node != NULL) {
            if ((flags & 2) && F8(node, 0x84, void *) != NULL) fn_8013F9F8(F8(node, 0x84, void *), node, 2, b, idx, (s32)&u);
            if ((q = F8(node, 0x24, void *)) != NULL) {
                if ((flags & 0x800) && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 0xC, b, idx, (s32)&u);
                fn_8013FB88(F8(q, 0x1C, void *), flags, b, idx, (s32)&u);
            }
            if ((q = F8(node, 0x28, void *)) != NULL) {
                if ((flags & 0x800) && F8(q, 0x18, void *) != NULL) fn_8013F9F8(F8(q, 0x18, void *), q, 0xC, b, idx, (s32)&u);
                fn_8013FB88(F8(q, 0x1C, void *), flags, b, idx, (s32)&u);
            }
        }
        break;
    case 10:
        m1 = flags & 0x200;
        for (; node != NULL; node = F8(node, 0, void *)) {
            if (m1 != 0 && F8(node, 0x18, void *) != NULL) fn_8013F9F8(F8(node, 0x18, void *), node, 10, b, idx, (s32)&u);
        }
        break;
    case 12:
        if (node != NULL) {
            if ((flags & 0x800) && F8(node, 0x18, void *) != NULL) fn_8013F9F8(F8(node, 0x18, void *), node, 0xC, b, idx, (s32)&u);
            node = F8(node, 0x1C, void *);
            m1 = flags & 0x200;
            for (; node != NULL; node = F8(node, 0, void *)) {
                if (m1 != 0 && F8(node, 0x18, void *) != NULL) fn_8013F9F8(F8(node, 0x18, void *), node, 10, b, idx, (s32)&u);
            }
        }
        break;
    case 5:
        if ((flags & 0x10) && node != NULL && F8(node, 0x1C, void *) != NULL) fn_8013F9F8(F8(node, 0x1C, void *), node, 5, b, idx, (s32)&u);
        break;
    default:
        fn_8016164C(&lbl_801FF0C0, 0x35e, "unexpected type of object.\n");
        break;
    }
}
#pragma pop

void fn_801406EC(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 8) = farg0;
    }
}

void fn_801406FC(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0xC) = farg0;
    }
}
