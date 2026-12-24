/* 0x80154480-0x80155E18. File name from an assert. */
#include "common.h"

extern void fn_801545D4(void *);
extern void fn_8013F5B0();
extern void *fn_80154524(void *, u32, u32);
extern void fn_8014D598(void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern f64 lbl_80201D30;
extern f32 lbl_80201D38;
extern f32 lbl_80201D48;
extern f32 lbl_80201D4C;
extern f64 lbl_80201D50;
extern void PSVECScale(void *, void *, f32);
extern f32 PSVECDotProduct(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);

static inline f32 rsqrt_inl4(f32 d) {
    volatile f32 y;
    f64 r;
    f32 out;
    if (d > lbl_80201D4C) {
        r = __frsqrte(d);
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        out = y;
    } else {
        out = d;
    }
    return out;
}

typedef struct Node154 {
    struct Node154 *next;
    u32 flags;
    f32 val;
} Node154;

static inline int Node154_isType2(Node154 *n) {
    if ((n->flags & 0x70000000) == 0x20000000) {
        return 1;
    }
    return 0;
}

extern void fn_8016164C(void *, s32, void *);
typedef void (*Cb801551AC)(s32, s32, void *);
extern f32 lbl_80201D4C;
extern void OSReport(const char *, ...);
typedef struct V154BD4 { f32 x, y, z; } V154BD4;
typedef struct O154BD4 { char pad[0x50]; f32 x; char pad2[0xC]; f32 y; char pad3[0xC]; f32 z; V154BD4 *p; } O154BD4;
extern void fn_801615F4(void *, int, void *);
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;
typedef struct N7BC { struct N7BC *next; u32 f4; N14C1B8 *obj; } N7BC;
typedef struct V80149F90 { f32 x, y, z; } V80149F90;
typedef struct B80149F90 { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V80149F90 *m74; } B80149F90;
typedef struct O80149F90 { u8 pad0[0xC]; B80149F90 *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; u8 m1C[0x10]; V80149F90 m2C; u8 m38[0xC]; u8 m44[0x30]; V80149F90 *m74; u8 pad78[4]; struct { u8 pad[0x18]; B80149F90 *f18; } *m7C; } O80149F90;

static inline int n7bcIsType(N7BC *n) {
    if ((n->f4 & 0x70000000) == 0x10000000) {
        return 1;
    }
    return 0;
}

static inline int n7bcIsActive(N7BC *n) {
    if (n->f4 & 0x80000000) {
        return 1;
    }
    return 0;
}

static inline N14C1B8 *n7bcObj(N7BC *n) {
    extern M2C_UNK lbl_801FF258;
    extern char lbl_801A6D68[];
    if (n->obj == NULL) {
        fn_801615F4(&lbl_801FF258, 0x1F2, lbl_801A6D68);
    }
    return n->obj;
}

static inline int n7bcChk(N14C1B8 *o) {
    extern M2C_UNK lbl_801FF260;
    extern M2C_UNK lbl_801FF268;
    if (o == NULL) {
        fn_801615F4(&lbl_801FF260, 0x232, &lbl_801FF268);
    }
    {
        int r = 0;
        if (!(o->flags & 0x800000) && (o->flags & 0x40)) r = 1;
        return r;
    }
}

static inline u32 n7bcId(N7BC *n) {
    if (n == NULL) {
        return 0;
    }
    return n->f4 & 0x0FFFFFFF;
}

typedef struct N801553 { struct N801553 *unk0; u32 unk4; void *unk8; } N801553;
void *fn_801555CC(void);
void *fn_80154220(void *);
void fn_80155B50(void **, void **);
void fn_80155C3C(void *, void *);
extern s32 fn_8013F7BC(s32);
extern s32 fn_80157BD0(s32);
typedef struct N801546C0 {
    struct N801546C0 *next;
    int unk4;
    void *unk8;
    void *unkC;
    int unk10;
    int unk14;
    void *unk18;
} N801546C0;
void fn_801615F4(void *, int, void *);
extern f32 lbl_80201D38;
extern f64 lbl_80201D30;
extern f32 lbl_80201D48;
extern f32 lbl_80201D4C;

static inline f32 sqrt_154(f32 d) {
    volatile f32 y;
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

typedef struct Nd154 { struct Nd154 *parent; u32 flags; u8 *obj; } Nd154;

static inline Nd154 *find154(Nd154 *p) {
    while (p != NULL) {
        u32 f = p->flags;
        int a = (f & 0x80000000) ? 1 : 0;
        if (a != 0 && (f & 0x70000000) == 0x10000000 && (f & 0xFFFFFFF) == 4) {
            return p;
        }
        p = p->parent;
    }
    return NULL;
}

typedef struct R155 { u16 pad; u16 pad2; u16 pad3; u16 cnt; } R155;
typedef struct O155 { struct O155 *next; int a; R155 *res; } O155;
typedef struct E155 { int a; unsigned id; } E155;
typedef struct S552 { struct S552 *next; u32 flags; R155 *res; O155 *c; } S552;
typedef struct T552 { struct T552 *next; int a; struct { int a; E155 *id; } *res; } T552;
extern void fn_80155D2C(O155 *o, E155 *e);
extern void fn_8016164C(void *, s32, void *);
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
void fn_8013F570(void *arg0, f32 farg0);
void fn_8013F5B0(s32 arg0, void *arg1, s32 arg2);
s32 fn_8013F7BC(s32 a0);
void fn_8013F8EC(Obj8013F8EC *arg0);

M2C_UNK PSMTXCopy(s32, s32);
void fn_80154378(void *, s32);
void fn_80149F90(O80149F90 *self);
extern u32 fn_801553E8(s32);
void fn_8014BC2C(void *arg0);
extern void *fn_80154524(void *, u32, u32);
extern void fn_801551AC(void *, s32, void (*)(s32, s32, void *));
void fn_8014D598(void *arg0);
void *fn_80156030(int, void *, int);
void fn_80149F90(O80149F90 *);
extern void fn_8014D598(void *);
void fn_801531F0(f32 *m, f32 *out);
void fn_80153508(f32 *arg0, f32 *arg1);
s32 fn_80153D4C(u32 arg0);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801543A0(void *arg0, int arg1, int arg2);
void fn_80154480(void) {
    extern char lbl_801FB378[];
    extern char lbl_801FB3A4[];
    fn_801543A0(lbl_801FB378, 0x1C, 4);
    fn_801543A0(lbl_801FB3A4, 0xC, 4);
}

void *fn_801544C4(void) {
    extern char lbl_801FB378[];
    return lbl_801FB378;
}

void *fn_801544D0(void) {
    extern char lbl_801FB3A4[];
    return lbl_801FB3A4;
}

s32 fn_801544DC(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 4);
    }
    return 0;
}

void fn_801544F4(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) |= arg1;
    }
}

void fn_8015450C(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) &= ~arg1;
    }
}

void *fn_80154524(void *arg0, u32 arg1, u32 arg2) {
    if (arg0 == NULL) {
        return NULL;
    }
    while (arg0 != NULL) {
        u32 flags = M2C_FIELD(arg0, u32 *, 4);
        s32 set;
        if (flags & 0x80000000) {
            set = 1;
        } else {
            set = 0;
        }
        if (set != 0 && (flags & 0x70000000) == arg1) {
            if (arg2 == 0 || arg2 == (flags & 0x0FFFFFFF)) {
                return arg0;
            }
        }
        arg0 = M2C_FIELD(arg0, void **, 0);
    }
    return NULL;
}

void fn_80154590(void *arg0, s32 arg1, f32 *arg2) {
    extern f64 lbl_80201D30;
    if (arg0 != NULL && arg1 == 1) {
        if (*arg2 >= lbl_80201D30) {
            M2C_FIELD(arg0, u32 *, 4) |= 0x80000000;
        } else {
            M2C_FIELD(arg0, u32 *, 4) &= 0x7FFFFFFF;
        }
    }
}

void fn_801545D4(void *arg0) {
    extern void fn_80154590();
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 0)) {
            if (p != NULL) {
                fn_8013F5B0(M2C_FIELD(p, s32 *, 0x18), p, (s32)&fn_80154590);
            }
        }
    }
}

void fn_8015463C(N801546C0 *p, u32 arg1, f32 farg0) {
    extern void fn_8013F570(void *, f32);
    u32 f;
    if (p == NULL) {
        goto end;
    } else {
        goto setup;
    }
loop:
    if (p != NULL && p->unk18 != NULL && f != 0) {
        fn_8013F570(p->unk18, farg0);
    }
    p = p->next;
    if (p != NULL) goto loop;
    goto end;
setup:
    f = arg1 & 0x80;
    goto loop;
end:
    return;
}

void fn_801546C0(void *arg0, f32 farg0) {
    extern void fn_8013F570(void *, f32);
    N801546C0 *p = arg0;
    if (arg0 == NULL) {
        return;
    }
    for (; p != NULL; p = p->next) {
        if (p != NULL && p->unk18 != NULL) {
            fn_8013F570(p->unk18, farg0);
        }
    }
}

void fn_8015472C(N801546C0 *a, N801546C0 *b) {
    extern void fn_8013F8EC(void *);
    extern s32 fn_8013F7BC(s32);
    N801546C0 *p;
    N801546C0 *q;
    if (a == NULL || b == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL && q != NULL; p = p->next, q = q->next) {
        if (p != NULL && q != NULL) {
            if (p->unk18 != NULL) {
                fn_8013F8EC(p->unk18);
            }
            p->unk18 = (void *)fn_8013F7BC(q->unk4);
        }
    }
}

s32 fn_801547BC(void *arg0, s32 id, void *arg2) {
    extern void fn_8014D598(void *);
    extern V154BD4 lbl_8017B390[];
    extern f32 lbl_80201D38;
    N7BC *list = arg0;
    V154BD4 *out = arg2;
    V154BD4 v;
    N7BC *p;
    s32 n = 0;
    v = lbl_8017B390[0];
    if (list == NULL) {
        return 0;
    }
    for (p = list; p != NULL; p = p->next) {
        if (n7bcIsType(p) && n7bcIsActive(p) && id == n7bcId(p)) {
            N14C1B8 *o;
            O154BD4 *q;
            o = n7bcObj(p);
            if (o != NULL) {
                if (n7bcChk(o)) {
                    fn_8014D598(o);
                }
            }
            q = (O154BD4 *)p->obj;
            n++;
            v.x += q->x;
            v.y += q->y;
            v.z += q->z;
        }
    }
    if (n != 0) {
        f32 s = lbl_80201D38 / (f32)n;
        out->x = s * v.x;
        out->y = s * v.y;
        out->z = s * v.z;
    }
    return n;
}

typedef void (*Cb3_8015498C)(void *, int, void *);
void fn_8015498C(void *a0, void *a1, void *a2, void *arg3, s32 arg4) {
    f32 sp30[3];
    f32 sp24[3];
    f32 d1, d2;

    PSVECCrossProduct(a0, a1, sp30);
    d1 = lbl_80201D38 / (lbl_80201D48 + PSVECDotProduct(a0, a0));
    PSVECScale(a0, a0, rsqrt_inl4(d1));
    d2 = lbl_80201D38 / (lbl_80201D48 + PSVECDotProduct(sp30, sp30));
    PSVECScale(sp30, sp30, rsqrt_inl4(d2));
    PSVECCrossProduct(sp30, a0, a1);
    sp24[0] = ((f32 *) a0)[0] * ((f32 *) a2)[0];
    sp24[1] = ((f32 *) a0)[1] * ((f32 *) a2)[0];
    sp24[2] = ((f32 *) a0)[2] * ((f32 *) a2)[0];
    ((Cb3_8015498C) arg4)(arg3, 0x32, sp24);
    sp24[0] = ((f32 *) a1)[0] * ((f32 *) a2)[1];
    sp24[1] = ((f32 *) a1)[1] * ((f32 *) a2)[1];
    sp24[2] = ((f32 *) a1)[2] * ((f32 *) a2)[1];
    ((Cb3_8015498C) arg4)(arg3, 0x33, sp24);
    sp24[0] = sp30[0] * ((f32 *) a2)[2];
    sp24[1] = sp30[1] * ((f32 *) a2)[2];
    sp24[2] = sp30[2] * ((f32 *) a2)[2];
    ((Cb3_8015498C) arg4)(arg3, 0x34, sp24);
    ((Cb3_8015498C) arg4)(arg3, 0x37, 0);
}

extern V154BD4 lbl_8017B39C;
extern V154BD4 lbl_8017B3A8;
extern f32 lbl_80201D38;
extern f32 lbl_80201D48;
extern s32 fn_801547BC(void *, s32, void *);
extern f32 PSVECDotProduct(void *, void *);
extern void fn_8015498C(void *, void *, void *, void *, s32);
void fn_80154BD4(void *arg0, s32 arg1, Cb801551AC arg2) {
    V154BD4 sp44 = lbl_8017B39C;
    V154BD4 sp38 = lbl_8017B3A8;
    V154BD4 sp2C;
    V154BD4 sp20;
    f32 d;
    f32 pad[2];
    if (fn_801547BC(arg0, 2, &sp2C) != 0) {
        sp20.x = ((O154BD4 *)arg1)->x;
        sp20.y = ((O154BD4 *)arg1)->y;
        sp20.z = ((O154BD4 *)arg1)->z;
        PSVECSubtract(&sp2C, &sp20, &sp2C);
        if (fn_801547BC(arg0, 3, &sp38) != 0) {
            PSVECSubtract(&sp38, &sp20, &sp38);
        } else {
            d = lbl_80201D38 - PSVECDotProduct(&sp2C, &sp38);
            *(u32 *)&d &= 0x7FFFFFFF;
            if (d < lbl_80201D48) {
                sp38.x = lbl_80201D4C;
                sp38.y = lbl_80201D4C;
                sp38.z = lbl_80201D38;
            }
        }
        if (((O154BD4 *)arg1)->p != NULL) {
            sp44 = *((O154BD4 *)arg1)->p;
        }
        fn_8015498C(&sp2C, &sp38, &sp44, (void *)arg1, (s32)arg2);
    }
}

void fn_80154D3C(void *node0, s32 arg1, Cb801551AC cb) {
    extern char lbl_801FF258, lbl_801FF260, lbl_801FF268, lbl_801FF270;
    extern s32 lbl_801A6D74[];
    extern void fn_80094694(u8 *);
    extern void PSMTXCopy(u8 *, f32 *);
    extern f32 PSVECMag(f32 *);
    u8 *obj;
    f32 m[12];
    f32 v[4];
    s32 i;
    Nd154 *p;
    Nd154 *node = (Nd154 *)node0;
    if (arg1 == 0) {
        fn_801615F4(&lbl_801FF258, 0x276, &lbl_801FF270);
    }
    p = NULL;
    if (node != NULL) {
        p = find154(node);
    }
    if (p != NULL) {
        obj = p->obj;
        if (obj == NULL) {
            fn_801615F4(&lbl_801FF260, 0x476, &lbl_801FF268);
        }
        fn_80094694(obj);
        PSMTXCopy(obj + 0x44, m);
        for (i = 0; i < 3; i++) {
            f32 len, s;
            f32 *a = (f32 *)(arg1 + i * 4);
            v[0] = m[i];
            v[1] = m[i + 4];
            v[2] = m[i + 8];
            len = PSVECMag(v);
            if (len > 1.0E-10f) {
                len = 1.0f / len;
            }
            s = sqrt_154(a[0x54 / 4] * a[0x54 / 4] + a[0x44 / 4] * a[0x44 / 4] + a[0x64 / 4] * a[0x64 / 4]);
            len = len * s;
            v[0] *= len;
            v[1] *= len;
            v[2] *= len;
            cb(arg1, lbl_801A6D74[i], v);
        }
        cb(arg1, 0x37, NULL);
    }
}

void fn_80154F80(void *arg0, s32 arg1, Cb801551AC arg2) {
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80149F90(void *);
    extern char lbl_801FF258, lbl_801FF268;
    u8 *dst = (u8 *)arg1;
    int changed = 0;
    Node154 *list = (Node154 *)arg0;
    Node154 *n;
    if (dst == NULL) {
        fn_801615F4(&lbl_801FF258, 0x29E, &lbl_801FF268);
    }
    n = list;
    for (; n != NULL; n = n->next) {
        if (Node154_isType2(n)) {
            break;
        }
    }
    if (n == NULL) {
        return;
    }
    for (n = list; n != NULL; n = n->next) {
        if (Node154_isType2(n)) {
            switch (n->flags & 0xFFFFFFF) {
            case 1:
                if (*(f32 *)(dst + 0x1C) < n->val) { *(f32 *)(dst + 0x1C) = n->val; }
                break;
            case 2:
                if (*(f32 *)(dst + 0x1C) > n->val) { *(f32 *)(dst + 0x1C) = n->val; }
                break;
            case 3:
                if (*(f32 *)(dst + 0x20) < n->val) { *(f32 *)(dst + 0x20) = n->val; }
                break;
            case 4:
                if (*(f32 *)(dst + 0x20) > n->val) { *(f32 *)(dst + 0x20) = n->val; }
                break;
            case 5:
                if (*(f32 *)(dst + 0x24) < n->val) { *(f32 *)(dst + 0x24) = n->val; }
                break;
            case 6:
                if (*(f32 *)(dst + 0x24) > n->val) { *(f32 *)(dst + 0x24) = n->val; }
                break;
            case 7:
                if (*(f32 *)(dst + 0x38) < n->val) { *(f32 *)(dst + 0x38) = n->val; }
                break;
            case 8:
                if (*(f32 *)(dst + 0x38) > n->val) { *(f32 *)(dst + 0x38) = n->val; }
                break;
            case 9:
                if (*(f32 *)(dst + 0x3C) < n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 10:
                if (*(f32 *)(dst + 0x3C) > n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 11:
                if (*(f32 *)(dst + 0x3C) < n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 12:
                if (*(f32 *)(dst + 0x3C) > n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 0:
            default:
                continue;
            }
            changed = 1;
        }
    }
    if (changed) {
        fn_80149F90(dst);
    }
}

typedef void (*Cb801551AC)(s32, s32, void *);
s32 fn_801547BC(void *, s32, void *);
void fn_80154BD4(void *, s32, Cb801551AC);
void fn_80154D3C(void *, s32, Cb801551AC);
void fn_80154F80(void *, s32, Cb801551AC);
void fn_80155654(void *, s32, s32, Cb801551AC);
typedef struct N655 { struct N655 *next; u32 flags; u8 *obj; } N655;
typedef struct H655 { f32 (*fn)(f32 *); N655 *head; u32 count; u8 flag; } H655;
typedef struct O655 { u8 p0[0x14]; u32 flags; } O655;
extern M2C_UNK lbl_801FF260;
extern M2C_UNK lbl_801FF268;

static inline void chk655(O655 *o) {
    s32 r;
    if (o != 0) {
        if (o == 0) {
            fn_801615F4(&lbl_801FF260, 0x232, &lbl_801FF268);
        }
        r = 0;
        if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
            r = 1;
        }
        if (r) {
            fn_8014D598(o);
        }
    }
}

void fn_801551AC(void *arg0, s32 arg1, Cb801551AC arg2) {
    char sp14[12];
    u32 *n;
    if ((n = arg0) != NULL) {
        if (fn_801547BC(n, 1, sp14) != 0) {
            arg2(arg1, 0x35, sp14);
            arg2(arg1, 0x38, NULL);
        }
        fn_80154BD4(n, arg1, arg2);
        fn_80154D3C(n, arg1, arg2);
        fn_80154F80(n, arg1, arg2);
        for (; n != NULL; n = (u32 *)n[0]) {
            u32 f = n[1];
            s32 a, b;
            if (!(f & 0x70000000)) {
                a = 1;
            } else {
                a = 0;
            }
            if (a != 0) {
                if (f & 0x80000000) {
                    b = 1;
                } else {
                    b = 0;
                }
                if (b != 0) {
                    fn_80155654(n + 2, f & 0x0FFFFFFF, arg1, arg2);
                }
            }
        }
    }
}

void fn_801552C8(u32 arg0, s32 arg1) {
    extern void fn_8014BC2C(void *);
    extern void *fn_80156030(int, void *, int);
    extern M2C_UNK lbl_801FF258;
    extern char lbl_801A6D68[];
    T552 *b = (T552 *)arg1;
    S552 *a = (S552 *)arg0;
    char *base = lbl_801A6D68;
    u16 *p;
    s32 pad[2];
    for (; a != NULL && b != NULL; a = a->next, b = b->next) {
        if (a != NULL && b != NULL) {
            switch (a->flags & 0x70000000) {
            case 0x10000000:
                fn_8014BC2C(a->res);
                a->res = fn_80156030(0, b->res, 0);
                if (a->res == NULL) {
                    fn_801615F4(&lbl_801FF258, 0x330, base + 0x4c);
                }
                if (a->res != NULL) {
                    p = &a->res->cnt;
                    *p = *p + 1;
                    if (*p == 0) {
                        fn_801615F4(base + 0x5c, 0x9e, base + 0x68);
                    }
                }
                break;
            case 0:
                fn_80155D2C(a->c, b->res->id);
                break;
            }
        }
    }
}

extern f32 lbl_80201D58;
u32 fn_801553E8(s32 a0) {
    extern char lbl_801FF258;
    extern char lbl_801A6DF8[];
    N801553 *arg0 = (N801553 *)a0;
    N801553 *r;
    if (arg0 != NULL) {
        s32 t;
        r = fn_801555CC();
        r->unk0 = (N801553 *)fn_801553E8((s32)arg0->unk0);
        r->unk4 = arg0->unk4;
        switch ((s32)r->unk4 & 0x70000000) {
        case 0x20000000:
            t = r->unk4 & 0x0FFFFFFF;
            switch (t) {
            case 1: case 2: case 3: case 4: case 5: case 6:
                *(f32 *)&r->unk8 = lbl_80201D58 * *(f32 *)&arg0->unk8;
                break;
            default:
                *(f32 *)&r->unk8 = *(f32 *)&arg0->unk8;
                break;
            }
            break;
        case 0:
            fn_80155B50(&r->unk8, arg0->unk8);
            break;
        case 0x30000000:
            fn_80155C3C(&r->unk8, arg0->unk8);
            r->unk4 &= 0x8FFFFFFF;
            break;
        case 0x40000000:
            *(f32 *)&r->unk8 = ((f32 *)arg0->unk8)[0];
            ((f32 *)r)[3] = ((f32 *)arg0->unk8)[1];
            break;
        case 0x10000000:
            break;
        default:
            fn_8016164C(&lbl_801FF258, 0x37D, lbl_801A6DF8);
            break;
        }
        return (u32)r;
    }
    return 0;
}

void fn_80155530(u32 arg0) {
    extern void fn_8013F8EC(void *);
    extern void fn_8014BC2C(void *);
    extern void fn_80155628(void *);
    extern void fn_80155AE0(void *);
    N801546C0 *next;
    N801546C0 *p;
    for (p = (N801546C0 *)arg0; p != NULL; p = next) {
        next = p->next;
        if (p != NULL) {
            switch (p->unk4 & 0x70000000) {
            case 0x10000000:
                fn_8014BC2C(p->unk8);
                break;
            case 0:
                fn_80155AE0(p->unkC);
                break;
            }
            fn_8013F8EC(p->unk18);
            fn_80155628(p);
        }
    }
}

void *fn_801555CC(void) {
    extern char lbl_801FB378[];
    extern char lbl_801FF258;
    extern char lbl_801FF274;
    void *p = (void *)fn_80154220(lbl_801FB378);
    if (p == 0) {
        fn_801615F4(&lbl_801FF258, 0x3C5, &lbl_801FF274);
    }
    memset(p, 0, 0x1C);
    return p;
}

extern char lbl_801FB378[];
void fn_80155628(s32 arg0) {
    extern char lbl_801FB378[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801FB378, arg0);
}

void fn_80155654(void *arg0, s32 arg1, s32 arg2, Cb801551AC arg3) {
    extern f32 *lbl_801FFF90;
    extern u32 lbl_801FFF94;
    extern f32 lbl_80201D58;
    extern f32 lbl_80201D5C;
    extern char lbl_801A6E2C[];
    extern M2C_UNK lbl_801FF258;
    extern M2C_UNK lbl_801FF278;
    extern f32 fn_8015933C(void *, f32 *, u32);
    H655 *h = arg0;
    f32 sp3C[3];
    f32 sp2C[4];
    f32 sp1C[4];
    s32 pad[1];
    s32 bit;
    u32 cnt;
    N655 *q;
    u8 *p;
    f32 sc;
    N655 *n;
    f32 *dst;
    if ((u32)h->count == 0xFFFFFFFF) {
        q = h->head;
        cnt = 0;
        for (; q != NULL; q = q->next) {
            cnt += fn_80153D4C(q->flags);
        }
        h->count = cnt;
    }
    if (lbl_801FFF90 == NULL) {
        if (lbl_801FFF94 == 0) {
            lbl_801FFF94 = 100;
        }
        lbl_801FFF90 = (f32 *)fn_80157BD0(lbl_801FFF94 * 4);
    }
    if (lbl_801FFF94 < h->count) {
        OSReport(lbl_801A6E2C, h->count, lbl_801FFF94);
        fn_8016164C(&lbl_801FF258, 0x41B, &lbl_801FF278);
    }
    dst = lbl_801FFF90;
    n = h->head;
    sc = lbl_80201D5C;
    for (; n != NULL; n = n->next) {
        p = n->obj;
        if (p == NULL) {
            fn_801615F4(&lbl_801FF258, 0x424, &lbl_801FF268);
        }
        chk655((O655 *)n->obj);
        for (bit = 1; bit != 0 && (u32)bit <= n->flags; bit <<= 1) {
            switch (n->flags & bit) {
            case 0x1: *dst = sc * *(f32 *)(p + 0x1C); dst++; break;
            case 0x2: *dst = sc * *(f32 *)(p + 0x20); dst++; break;
            case 0x4: *dst = sc * *(f32 *)(p + 0x24); dst++; break;
            case 0x8: break;
            case 0x10: *dst = *(f32 *)(p + 0x38); dst++; break;
            case 0x20: *dst = *(f32 *)(p + 0x3C); dst++; break;
            case 0x40: *dst = *(f32 *)(p + 0x40); dst++; break;
            case 0x80: *dst = *(f32 *)(p + 0x2C); dst++; break;
            case 0x100: *dst = *(f32 *)(p + 0x30); dst++; break;
            case 0x200: *dst = *(f32 *)(p + 0x34); dst++; break;
            case 0x400: break;
            case 0x800: break;
            case 0x10000: fn_801531F0((f32 *)(p + 0x44), sp2C); *dst = sc * sp2C[0]; dst++; break;
            case 0x20000: fn_801531F0((f32 *)(p + 0x44), sp2C); *dst = sc * sp2C[1]; dst++; break;
            case 0x40000: fn_801531F0((f32 *)(p + 0x44), sp2C); *dst = sc * sp2C[2]; dst++; break;
            case 0x100000: *dst = *(f32 *)(p + 0x50); dst++; break;
            case 0x200000: *dst = *(f32 *)(p + 0x60); dst++; break;
            case 0x400000: *dst = *(f32 *)(p + 0x70); dst++; break;
            case 0x800000: fn_80153508((f32 *)(p + 0x44), sp3C); *dst = sp3C[0]; dst++; break;
            case 0x1000000: fn_80153508((f32 *)(p + 0x44), sp3C); *dst = sp3C[1]; dst++; break;
            case 0x2000000: fn_80153508((f32 *)(p + 0x44), sp3C); *dst = sp3C[2]; dst++; break;
            }
        }
    }
    if (h->flag != 0) {
        sp1C[0] = fn_8015933C(h->fn, lbl_801FFF90, h->count);
    } else {
        sp1C[0] = h->fn(lbl_801FFF90);
    }
    if ((u32)(arg1 - 1) <= 2) {
        sp1C[0] = lbl_80201D58 * sp1C[0];
    }
    arg3(arg2, arg1, sp1C);
}

f32 fn_80155AD8(void) {
    extern f32 lbl_80201D4C;
    return lbl_80201D4C;
}

void fn_80155AE0(void **arg0) {
    extern void fn_8014BC2C(s32);
    extern char lbl_801FB3A4[];
    void **next;
    void **p = arg0;
    while (p != NULL) {
        next = *p;
        if (p != NULL) {
            fn_8014BC2C((s32)p[2]);
            fn_80154378(lbl_801FB3A4, (s32)p);
        }
        p = next;
    }
}

void fn_80155B50(void **arg0, void **arg1) {
    extern void *fn_80154220(void *);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FB3A4[];
    extern char lbl_801FF258;
    extern char lbl_801FF27C;
    void *list;
    void *result;
    void **p;
    u32 *src;
    void *n;
    f32 pad[2];
    memset(arg0, 0, 0x10);
    if (arg1 != NULL) {
        if (arg1[0] != NULL) {
            arg0[0] = arg1[0];
        } else {
            arg0[0] = (void *)fn_80155AD8;
        }
        src = (u32 *)arg1[1];
        result = NULL;
        list = NULL;
        p = &list;
        if (src != NULL) {
            for (; src[1] != 0; src += 2) {
                n = fn_80154220(lbl_801FB3A4);
                if (n == NULL) {
                    fn_801615F4(&lbl_801FF258, 0x485, &lbl_801FF27C);
                }
                memset(n, 0, 0xC);
                *p = n;
                ((u32 *)*p)[1] = src[0];
                p = (void **)*p;
            }
            result = list;
        }
        arg0[1] = result;
        arg0[2] = (void *)-1;
    }
}

void fn_80155C3C(void *arg0, void *arg1) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF258;
    extern M2C_UNK lbl_801FF27C;
    extern char lbl_801FB3A4[];
    extern void *fn_80154220(void *);
    void *list;
    void **p;
    u32 *src;
    void *res;
    void *n;
    s32 pad[2];
    memset(arg0, 0, 0x10);
    if (arg1 != NULL) {
        if (*(u32 *)arg1 != 0) {
            *(u32 *)arg0 = *(u32 *)arg1;
        } else {
            *(u32 *)arg0 = 0;
        }
        src = *(u32 **)((char *)arg1 + 4);
        res = NULL;
        p = &list;
        list = NULL;
        if (src != NULL) {
            while (src[1] != 0) {
                n = fn_80154220(lbl_801FB3A4);
                if (n == NULL) {
                    fn_801615F4(&lbl_801FF258, 0x485, &lbl_801FF27C);
                }
                memset(n, 0, 0xC);
                *p = n;
                ((u32 *)*p)[1] = src[0];
                p = (void **)*p;
                src += 2;
            }
            res = list;
        }
        *(void **)((char *)arg0 + 4) = res;
        *(s32 *)((char *)arg0 + 8) = -1;
        *(u8 *)((char *)arg0 + 0xC) = 1;
    }
}

void fn_80155D2C(O155 *o, E155 *e) {
    extern void fn_8014BC2C(void *);
    extern void *fn_80156030(int, u32, int);
    extern M2C_UNK lbl_801FF258;
    extern char lbl_801A6D68[];
    char *base = lbl_801A6D68;
    u16 *p;
    s32 pad[2];
    if (e == NULL) {
        return;
    }
    for (; o != NULL && e->id != 0; o = o->next, e++) {
        if (o != NULL && e != NULL) {
            fn_8014BC2C(o->res);
            o->res = fn_80156030(0, e->id, 0);
            if (o->res == NULL) {
                fn_801615F4(&lbl_801FF258, 0x4f2, base + 0x130);
            }
            if (o->res != NULL) {
                p = &o->res->cnt;
                *p = *p + 1;
                if (*p == 0) {
                    fn_801615F4(base + 0x5c, 0x9e, base + 0x68);
                }
            }
        }
    }
}
