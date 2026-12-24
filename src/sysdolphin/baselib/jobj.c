/* 0x80149B84-0x8014DDDC. File name from an assert. */
#include "common.h"

extern void HSD_JObjCheckDepend(void *);
extern void HSD_RObjAnimAll(void *);
extern void HSD_AObjInterpretAnim();
extern void HSD_DObjAnimAll();
typedef struct V3_8014D028 { f32 x, y, z; } V3_8014D028;

static inline int chk8014C0CC(void *o) {
    if (*(u32 *)((char *)o + 0x14) & 0x4020) {
        return 0;
    }
    return 1;
}

static inline u8 *findChild8014C83C(u8 *self, u32 kind) {
    u8 *n;
    for (n = *(u8 **) (self + 0x10); n != NULL; n = *(u8 **) (n + 8)) {
        if ((*(u32 *) (n + 0x14) & 0x600000) == kind) {
            return n;
        }
    }
    return NULL;
}

extern void *HSD_RObjGetByType(void *, u32, u32);
extern void PSMTXRotAxisRad(void *, void *, void *);
extern f32 acosf(f32);
extern f32 lbl_80201C18;
extern f32 lbl_80201C1C;
extern f32 lbl_80201BD8;
extern u8 lbl_8017B300[];
extern M2C_UNK lbl_801FF174;
extern M2C_UNK lbl_801FF178;
typedef struct { s32 a, b, c; } V8014B558;
typedef struct N8014B558 {
    struct N8014B558 *next;
    u32 flags;
} N8014B558;
typedef struct Src8014B558 {
    u8 pad0[4];
    u32 flags;
    u32 *p8;
    u32 *pC;
    N8014B558 *p10;
    f32 f14, f18, f1C;
    s32 f20, f24, f28, f2C, f30, f34;
    void *f38;
    s32 f3C;
} Src8014B558;
typedef struct Dst8014B558 {
    u8 pad0[8];
    void **p8;
    s32 pC;
    void **p10;
    u32 flags;
    N8014B558 *p18;
    f32 f1C, f20, f24;
    u8 pad28[4];
    s32 f2C, f30, f34, f38, f3C, f40;
    u8 pad44[0x30];
    s32 f74;
    void *f78;
    u8 pad7C[4];
    s32 f80;
    void *f84;
} Dst8014B558;

static inline void **make8014B558(u32 *p, void *owner) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern s32 HSD_JObjAlloc(void);
    extern void __assert(void *, int, void *);
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    void **obj;
    if (p == NULL) {
        return NULL;
    }
    if (*p == 0 || hsdSearchClassInfo(*p) == 0) {
        obj = (void **)HSD_JObjAlloc();
    } else {
        obj = hsdNew();
        if (obj == NULL) {
            __assert(&lbl_801FF158, 0x3C3, &lbl_801FF150);
        }
    }
    ((void (*)(void **, u32 *, void *))((void **)*obj)[0x3C / 4])(obj, p, owner);
    return obj;
}

extern void HSD_JObjSetupMatrixSub(void *);
typedef struct { u8 p0[0x44]; f32 f44; u8 p48[8]; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[8]; f32 f70; f32 *f74; u8 p78[8]; s32 f80; } O8014D598b;
typedef struct { u8 p0[0x50]; void (*f50)(s32, s32, void *); } V8014D598;
typedef struct { V8014D598 *vt; u8 p4[8]; O8014D598b *fC; u8 p10[4]; u32 flags; u8 p18[0x38]; f32 f50; u8 p54[0xC]; f32 f60; u8 p64[0xC]; f32 f70; u8 p74[0xC]; u32 f80; } O8014D598;
extern f32 lbl_80201BD8;
extern f32 lbl_80201BE8;
extern f64 lbl_80201BF0;
extern f32 lbl_80201C04;
extern f64 lbl_80201C08;

static inline s32 chk8014D598(O8014D598 *o) {
    s32 t = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        t = 1;
    }
    return t;
}

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void PSVECScale(void *, void *, f32);
extern f32 PSVECDotProduct(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
extern void HSD_Panic(void *, s32, void *);
typedef struct Obj8014BCDC Obj8014BCDC;

struct Obj8014BCDC {
    void (**vt)(Obj8014BCDC *);
    u16 rc;
    u16 rc2;
    Obj8014BCDC *next;
    Obj8014BCDC *parent;
};
extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
extern void HSD_JObjSetMtxDirtySub(void *);
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;

static inline int chk14C1B8(N14C1B8 *o) {
    if (o == NULL) {
        __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
    }
    return !(o->flags & 0x800000) && (o->flags & 0x40);
}

typedef struct V80149F90 { f32 x, y, z; } V80149F90;
typedef struct B80149F90 { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V80149F90 *m74; } B80149F90;
typedef struct O80149F90 { u8 pad0[0xC]; B80149F90 *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; u8 m1C[0x10]; V80149F90 m2C; u8 m38[0xC]; u8 m44[0x30]; V80149F90 *m74; u8 pad78[4]; struct { u8 pad[0x18]; B80149F90 *f18; } *m7C; } O80149F90;

static inline int isActive80149F90(B80149F90 *o) {
    if (o == NULL) {
        __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
    }
    return !(o->flags & 0x800000) && (o->flags & 0x40);
}

static inline void chk80149F90(B80149F90 *o) {
    if (o != NULL) {
        if (isActive80149F90(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

static inline int has74(B80149F90 *p) {
    int r = 0;
    if (p != NULL) {
        if (p->m74 != NULL) r = 1;
    }
    return r;
}

static inline void set14C1B8(N14C1B8 *o, u32 fl) {
    if (o != NULL) {
        if ((o->flags ^ fl) & 8) {
            if (o != NULL) {
                if (!chk14C1B8(o)) {
                    HSD_JObjSetMtxDirtySub(o);
                }
            }
        }
        o->flags |= fl;
    }
}

static inline void clr14C1B8(N14C1B8 *o, u32 fl) {
    if (o != NULL) {
        if ((o->flags ^ fl) & 8) {
            if (o != NULL) {
                if (!chk14C1B8(o)) {
                    HSD_JObjSetMtxDirtySub(o);
                }
            }
        }
        o->flags &= ~fl;
    }
}

typedef struct R960 { int p0; u16 cnt; } R960;
typedef struct A960 { char p0[8]; struct A960 *next; int p2; struct A960 *child; u32 flags; int c; char p1[0x64]; int x; } A960;
typedef struct B960 { char p0[8]; struct B960 *child; struct B960 *next; int d; char p1[0x28]; int y; } B960;
typedef struct BENode {
    u8 pad0[8];
    struct BENode *next;
    struct BENode *parent;
    struct BENode *child;
    u32 flags;
} BENode;
extern s32 HSD_AObjLoadDesc(s32);
extern u8 lbl_801A665C[];
typedef struct LNode4D4 { struct LNode4D4 *next; u8 pad4[0xF]; u8 f13; } LNode4D4;
typedef struct Hd4D4 { u8 pad0[0x14]; LNode4D4 *f14; } Hd4D4;
typedef struct Obj4D4 { u8 pad0[0x14]; u32 f14; s32 f18; u8 pad1c[0x7C - 0x1C]; Hd4D4 *f7C; s32 f80; } Obj4D4;
typedef struct Src4D4 { u8 pad0[8]; s32 f8; s32 fC; u32 f10; } Src4D4;
typedef struct Arg4D4 { u8 pad0[8]; s32 f8; } Arg4D4;
typedef struct Node8014A2F8 {
    u8 pad0[8];
    struct Node8014A2F8 *next;
    s32 unkC;
    struct Node8014A2F8 *child;
    u32 flags;
    void *unk18;
    u8 pad1c[0x7c - 0x1c];
    void *unk7C;
    void *unk80;
} Node8014A2F8;
typedef struct Obj8014C584 {
    u8 pad0[8];
    struct Obj8014C584 *next;
    s32 unkC;
    struct Obj8014C584 *child;
    u32 flags;
    void *data;
} Obj8014C584;
typedef struct Obj8014A404 {
    s32 unk0[1];
    s32 unk4;
    struct Obj8014A404 *next;
    s32 unkC;
    struct Obj8014A404 *child;
    u32 flags;
} Obj8014A404;
void HSD_JObjSetCurrent(void *);
typedef struct Obj58 { void **vt; struct Obj58 *next; u8 pad[0xC]; u32 flags; struct Obj58 *child; } Obj58;
void __assert(void *, int, void *);
typedef struct R858 { char pad0[4]; u16 cnt; } R858;
typedef struct O858 { char pad0[0x10]; R858 *res; u32 flags; s32 f18; char pad1[0x64]; s32 f80; } O858;
typedef struct E858 { char pad0[8]; u32 id; s32 fC; s32 f10; char pad1[0x28]; s32 f3C; } E858;
extern void *memcpy(void *, const void *, u32);
typedef struct N155 { struct N155 *next; unsigned key; int val; } N155;
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
extern M2C_UNK lbl_801FF158;
extern u8 lbl_801A68DC[];
extern void HSD_Panic(void *, s32, void *);
extern void HSD_JObjSetMtxDirtySub(void *);
typedef struct Nd { u8 pad0[8]; struct Nd *next; struct Nd *parent; struct Nd *child; u32 flags; s32 val; } Nd;
void HSD_AObjRemove(void *);
typedef struct N8014A620 {
    struct N8014A620 *f0;
    struct N8014A620 *f4;
    struct N8014A620 *f8;
    s32 fC;
    struct N8014A620 *f10;
    s32 f14;
    s32 f18;
    char pad1C[0x60];
    u32 f7C;
    s32 f80;
} N8014A620;
extern void HSD_JObjAddAnimAll(N8014A620 *, N8014A620 *, N8014A620 *, N8014A620 *);

static inline void walk8014A620(N8014A620 *p, N8014A620 *a, N8014A620 *b, N8014A620 *e) {
    N8014A620 *d;
    if (!(p->f14 & 0x1000)) {
        d = p->f10;
        a = a != NULL ? a->f0 : NULL;
        b = b != NULL ? b->f0 : NULL;
        e = e != NULL ? e->f0 : NULL;
        while (d != NULL) {
            HSD_JObjAddAnimAll(d, a, b, e);
            d = d->f8;
            a = a != NULL ? a->f4 : NULL;
            b = b != NULL ? b->f4 : NULL;
            e = e != NULL ? e->f4 : NULL;
        }
    }
}

typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void HSD_DObjAddAnimAll(void *a, void *b, void *c);
void HSD_DObjReqAnimAllByFlags(void *a, s32 arg1, f32 farg0);
void HSD_DObjAnimAll(void *arg0);

void **HSD_DObjLoadDesc(void **arg0);
void HSD_DObjRemoveAll(void **arg0);
void HSD_DObjResolveRefsAll(void **arg0, void **arg1);
void fn_80139688(void *arg0, s32 *arg1, s32 *arg2);
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_AObjRemove(void *);
void HSD_AObjRemove(void *);
void HSD_AObjRemove();
s32 HSD_AObjLoadDesc(s32);
void HSD_AObjReqAnim(void *, f32);
void HSD_AObjInitEndCallBack(void);
void HSD_AObjInvokeCallBacks(void);
void HSD_AObjReqAnim(void *arg0, f32 farg0);
void HSD_AObjInterpretAnim(s32 arg0, void *arg1, s32 arg2);
s32 HSD_AObjLoadDesc(s32 a0);
void HSD_AObjRemove(Obj8013F8EC *arg0);
void *HSD_MtxAlloc(void);
extern void PSMTXInverse(void *, void *);
s32 HSD_CObjGetCurrent(void);
extern s32 HSD_JObjGetCurrent(void);
void HSD_JObjCheckDepend(void *arg0) {
    Nd *o = arg0;
    Nd *c;
    u32 fl;
    u32 t;
    s32 r;

    if (o != NULL) {
        if (o == NULL) {
            __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
        }
        fl = o->flags;
        t = fl & 0x800000;
        r = (t == 0 && (fl & 0x40));
        switch (r) {
        case 0:
            if (t != 0) {
                if (!(fl & 0x01000000)) {
                    c = o->parent;
                    if (c != NULL) {
                        if (c == NULL) {
                            __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                        }
                        fl = c->flags;
                        r = (!(fl & 0x800000) && (fl & 0x40));
                        if (r != 0) {
                            o->flags |= 0x40;
                        }
                    }
                }
            } else {
                c = o->parent;
                if ((c != NULL && (c->flags & 0x40)) || (fl & 0x600000) == 0x200000 || (fl & 0x600000) == 0x400000 || (fl & 0x600000) == 0x600000 || *(u32 *)((u8 *)o + 0x80) != 0) {
                    o->flags |= 0x40;
                }
            }
            break;
        default:
            break;
        }
    }
}

void fn_80149CB0(char *arg0) {
    extern void HSD_JObjCheckDepend(void *);
    char *b;
    char *a;
    if (arg0 != NULL) {
        HSD_JObjCheckDepend(arg0);
        if (!(*(u32 *)(arg0 + 0x14) & 0x1000)) {
            for (a = *(char **)(arg0 + 0x10); a != NULL; a = *(char **)(a + 8)) {
                char *c = a;
                if (c != NULL) {
                    HSD_JObjCheckDepend(c);
                    if (!(*(u32 *)(c + 0x14) & 0x1000)) {
                        for (b = *(char **)(c + 0x10); b != NULL; b = *(char **)(b + 8)) {
                            fn_80149CB0(b);
                        }
                    }
                }
            }
        }
    }
}

void HSD_JObjWalkTree0(Nd *o, void (*cb)(Nd *, s32, s32), s32 arg) {
    Nd *g;
    Nd *c;
    if (o != NULL) {
        s32 kind;
        if (o->parent == NULL) {
            __assert(&lbl_801FF158, 0xAD, lbl_801A665C);
        }
        kind = (o->parent->child == o) ? 1 : 2;
        if (cb != NULL) {
            cb(o, arg, kind);
        }
        if (!(o->flags & 0x1000)) {
            for (c = o->child; c != NULL; c = c->next) {
                s32 kind2;
                if (c != NULL) {
                    if (c->parent == NULL) {
                        __assert(&lbl_801FF158, 0xAD, lbl_801A665C);
                    }
                    if (c->parent->child == c) {
                        kind2 = 1;
                    } else {
                        kind2 = 2;
                    }
                    if (cb != NULL) {
                        cb(c, arg, kind2);
                    }
                    if (!(c->flags & 0x1000)) {
                        for (g = c->child; g != NULL; g = g->next) {
                            HSD_JObjWalkTree0(g, cb, arg);
                        }
                    }
                }
            }
        }
    }
}

extern u8 lbl_801A665C[];
extern void HSD_JObjWalkTree0(Nd *, void (*)(Nd *, s32, s32), s32);
void HSD_JObjWalkTree(Nd *o, void (*cb)(Nd *, s32, s32), s32 arg) {
    Nd *g;
    Nd *c;
    if (o != NULL) {
        if (cb != NULL) {
            cb(o, arg, 0);
        }
        if (!(o->flags & 0x1000)) {
            for (c = o->child; c != NULL; c = c->next) {
                s32 kind;
                if (c != NULL) {
                    if (c->parent == NULL) {
                        __assert(&lbl_801FF158, 0xAD, lbl_801A665C);
                    }
                    if (c->parent->child == c) {
                        kind = 1;
                    } else {
                        kind = 2;
                    }
                    if (cb != NULL) {
                        cb(c, arg, kind);
                    }
                    if (!(c->flags & 0x1000)) {
                        for (g = c->child; g != NULL; g = g->next) {
                            HSD_JObjWalkTree0(g, cb, arg);
                        }
                    }
                }
            }
        }
    }
}

void HSD_JObjMakeMatrix(O80149F90 *self) {
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void HSD_MtxSRT(void *, void *, void *, void *, void *);
    extern void HSD_MtxSRTQuat(f32 *, f32 *, void *, f32 *, f32 *);
    extern void *HSD_VecAlloc(void);
    extern void HSD_VecFree(s32);
    B80149F90 *q;
    f32 sp[3];
    chk80149F90(self->parent);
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
        HSD_MtxSRTQuat((f32 *)self->m44, &self->m2C.x, self->m1C, (f32 *)self->m38, has74(self->parent) ? &self->parent->m74->x : NULL);
    } else {
        HSD_MtxSRT(self->m44, &self->m2C, self->m1C, self->m38, has74(self->parent) ? self->parent->m74 : NULL);
    }
    if (self->parent != NULL) {
        PSMTXConcat(self->parent->m44, self->m44, self->m44);
    }
    if (self->m7C != NULL && (q = self->m7C->f18) != NULL) {
        chk80149F90(q);
        PSMTXMultVec(q->m44, self->m38, sp);
        *(f32 *)((u8 *)self + 0x50) = sp[0];
        *(f32 *)((u8 *)self + 0x60) = sp[1];
        *(f32 *)((u8 *)self + 0x70) = sp[2];
    }
}

void HSD_JObjReqAnimByFlags(void *arg0, s32 arg1, f32 farg0) {
    extern void HSD_RObjReqAnimAllByFlags(void **, u32, f32);
    char *p = arg0;
    int ok;
    if (p != NULL) {
        if (arg1 & 1) {
            HSD_AObjReqAnim(*(void **)(p + 0x7C), farg0);
        }
        if (*(u32 *)(p + 0x14) & 0x4020) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok) {
            HSD_DObjReqAnimAllByFlags(*(void **)(p + 0x18), arg1, farg0);
        }
        HSD_RObjReqAnimAllByFlags(*(void ***)(p + 0x80), arg1, farg0);
    }
}

#pragma push
#pragma dont_inline on
void HSD_JObjReqAnimAllByFlags(void *arg, s32 mode, f32 dt) {
    extern void HSD_RObjReqAnimAllByFlags(void **, u32, f32);
    Node8014A2F8 *node = arg;
    Node8014A2F8 *b;
    Node8014A2F8 *a;
    s32 ok;
    if (node != NULL) {
        if (node != NULL) {
            if (mode & 1) {
                HSD_AObjReqAnim(node->unk7C, dt);
            }
            if (node->flags & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                HSD_DObjReqAnimAllByFlags(node->unk18, mode, dt);
            }
            HSD_RObjReqAnimAllByFlags(node->unk80, mode, dt);
        }
        if (!(node->flags & 0x1000)) {
            for (a = node->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    HSD_JObjReqAnimByFlags(a, mode, dt);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            HSD_JObjReqAnimAllByFlags(b, mode, dt);
                        }
                    }
                }
            }
        }
    }
}
#pragma pop

#pragma push
#pragma dont_inline on
void HSD_JObjReqAnimAll(Obj8014A404 *p, f32 farg0) {
    if (p != NULL) {
        HSD_JObjReqAnimByFlags(p, 0x7FF, farg0);
        if (!(p->flags & 0x1000)) {
            for (p = p->child; p != NULL; p = p->next) {
                HSD_JObjReqAnimAllByFlags(p, 0x7FF, farg0);
            }
        }
    }
}
#pragma pop

void JObjSortAnim(void *arg0) {
    char *p = arg0;
    char *cur;
    char *prev;
    if (p != NULL) {
        if (*(char **)(p + 0x14) == NULL) {
            return;
        }
        prev = p + 0x14;
        while ((cur = *(char **)prev) != NULL) {
            if (*(u8 *)(cur + 0x13) == 0xC) {
                *(char **)prev = *(char **)cur;
                *(char **)cur = *(char **)(p + 0x14);
                *(char **)(p + 0x14) = cur;
                return;
            }
            prev = cur;
        }
    }
}

extern void HSD_JObjSetFlags(struct Nd *, u32);
extern void HSD_JObjClearFlags(struct Nd *, u32);
void HSD_JObjAddAnim(Obj4D4 *arg0, Src4D4 *arg1, Arg4D4 *arg2, Arg4D4 *arg3) {
    void HSD_AObjRemove();
    void HSD_RObjAddAnimAll(s32, s32);
    void HSD_DObjAddAnimAll(s32, s32, s32);
    s32 pad[2];
    if (arg0 != NULL) {
        if (arg1 != NULL) {
            Hd4D4 *hd;
            LNode4D4 **pp;
            LNode4D4 *n;
            if (arg0->f7C != NULL) {
                HSD_AObjRemove(arg0->f7C);
            }
            arg0->f7C = (Hd4D4 *)HSD_AObjLoadDesc(arg1->f8);
            hd = arg0->f7C;
            if (hd != NULL && hd->f14 != NULL) {
                pp = &hd->f14;
                while ((n = *pp) != NULL) {
                    if (n->f13 == 0xC) {
                        *pp = n->next;
                        n->next = hd->f14;
                        hd->f14 = n;
                        break;
                    }
                    pp = &n->next;
                }
            }
            HSD_RObjAddAnimAll(arg0->f80, arg1->fC);
            if (arg1->f10 & 1) {
                HSD_JObjSetFlags((struct Nd *)arg0, 8);
            } else {
                HSD_JObjClearFlags((struct Nd *)arg0, 8);
            }
        }
        {
            int ok;
            s32 a;
            s32 b;
            if (arg0->f14 & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                if (arg3 != NULL) {
                    b = arg3->f8;
                } else {
                    b = 0;
                }
                if (arg2 != NULL) {
                    a = arg2->f8;
                } else {
                    a = 0;
                }
                HSD_DObjAddAnimAll(arg0->f18, a, b);
            }
        }
    }
}

void HSD_JObjAddAnimAll(N8014A620 *arg0, N8014A620 *arg1, N8014A620 *arg2, N8014A620 *arg3) {
    extern M2C_UNK HSD_DObjAddAnimAll();
    extern M2C_UNK HSD_AObjLoadDesc();
    extern M2C_UNK HSD_AObjRemove();
    extern M2C_UNK JObjSortAnim();
    extern M2C_UNK HSD_JObjAddAnim();
    extern M2C_UNK HSD_JObjSetFlags();
    extern M2C_UNK HSD_JObjClearFlags();
    extern M2C_UNK HSD_RObjAddAnimAll();
    N8014A620 *c;
    s32 ok;

    if (arg0 != NULL) {
        if (arg0 != NULL) {
            if (arg1 != NULL) {
                if (arg0->f7C != 0) {
                    HSD_AObjRemove(arg0->f7C);
                }
                arg0->f7C = HSD_AObjLoadDesc(*(s32 *)((char *)arg1 + 8));
                JObjSortAnim(arg0->f7C);
                HSD_RObjAddAnimAll(arg0->f80, *(s32 *)((char *)arg1 + 0xC));
                if (*(s32 *)((char *)arg1 + 0x10) & 1) {
                    HSD_JObjSetFlags(arg0, 8);
                } else {
                    HSD_JObjClearFlags(arg0, 8);
                }
            }
            if (arg0->f14 & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                HSD_DObjAddAnimAll(arg0->f18, arg2 != NULL ? *(s32 *)((char *)arg2 + 8) : 0,
                            arg3 != NULL ? *(s32 *)((char *)arg3 + 8) : 0);
            }
        }
        if (!(arg0->f14 & 0x1000)) {
            c = arg0->f10;
            arg1 = arg1 != NULL ? arg1->f0 : NULL;
            arg2 = arg2 != NULL ? arg2->f0 : NULL;
            arg3 = arg3 != NULL ? arg3->f0 : NULL;
            while (c != NULL) {
                HSD_JObjAddAnim(c, arg1, arg2, arg3);
                walk8014A620(c, arg1, arg2, arg3);
                c = c->f8;
                arg1 = arg1 != NULL ? arg1->f4 : NULL;
                arg2 = arg2 != NULL ? arg2->f4 : NULL;
                arg3 = arg3 != NULL ? arg3->f4 : NULL;
            }
        }
    }
}

typedef union HSD_ObjData {
    f32 fv;
    s32 iv;
    V80149F90 p;
} HSD_ObjData;

typedef struct HSD_JObj {
    u8 pad0[0xC];
    struct HSD_JObj *parent;
    struct HSD_JObj *child;
    u32 flags;
    void *spline;
    f32 rotate_x, rotate_y, rotate_z, rotate_w;
    V80149F90 scale;
    V80149F90 translate;
    f32 mtx[3][4];
    void *scl;
    void *envelopemtx;
    struct HSD_JObjAObj *aobj;
    void *robj;
} HSD_JObj;

typedef struct HSD_JObjAObj {
    u8 pad0[0x18];
    HSD_JObj *hsd_obj;
} HSD_JObjAObj;

typedef struct HSD_IKHintRObj {
    u8 pad0[0xC];
    f32 rotate_x;
} HSD_IKHintRObj;

typedef struct JObjUserCallback {
    struct JObjUserCallback *next;
    void (*func)(HSD_JObj *, u32, f32);
} JObjUserCallback;

extern M2C_UNK lbl_801FF160;
extern void splArcLengthPoint(void *, void *, f32);
extern void HSD_MtxInverseConcat(void *, void *, void *);
extern void PSMTXCopy(void *, void *);
extern void HSD_MtxGetTranslate(void *, void *);
extern void HSD_MtxGetRotation(void *, void *);
extern void HSD_MtxGetScale(void *, void *);
extern void HSD_JObjSetFlagsAll(N14C1B8 *, u32);
extern void HSD_JObjClearFlagsAll(N14C1B8 *, u32);

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj != NULL && !chk14C1B8((N14C1B8 *)jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

#define JOBJ_SETTER(name, field, line) \
static inline void name(HSD_JObj *jobj, f32 value) { \
    if (jobj == NULL) { \
        __assert(&lbl_801FF148, line, &lbl_801FF150); \
    } \
    jobj->field = value; \
    if (!(jobj->flags & 0x02000000)) { \
        HSD_JObjSetMtxDirty(jobj); \
    } \
}

/* Euler rotation setters also assert that the joint isn't using a quaternion. */
#define JOBJ_ROT_SETTER(name, field, line) \
static inline void name(HSD_JObj *jobj, f32 value, char *base) { \
    if (jobj == NULL) { \
        __assert(&lbl_801FF148, line, &lbl_801FF150); \
    } \
    if (jobj->flags & 0x20000) { \
        __assert(&lbl_801FF148, line + 1, base + 0x80); \
    } \
    jobj->field = value; \
    if (!(jobj->flags & 0x02000000)) { \
        HSD_JObjSetMtxDirty(jobj); \
    } \
}

JOBJ_ROT_SETTER(HSD_JObjSetRotationX, rotate_x, 0x27D)
JOBJ_ROT_SETTER(HSD_JObjSetRotationY, rotate_y, 0x292)
JOBJ_ROT_SETTER(HSD_JObjSetRotationZ, rotate_z, 0x2A7)
JOBJ_SETTER(HSD_JObjSetScaleX, scale.x, 0x306)
JOBJ_SETTER(HSD_JObjSetScaleY, scale.y, 0x315)
JOBJ_SETTER(HSD_JObjSetScaleZ, scale.z, 0x324)
JOBJ_SETTER(HSD_JObjSetTranslateX, translate.x, 0x3A2)
JOBJ_SETTER(HSD_JObjSetTranslateY, translate.y, 0x3B1)
JOBJ_SETTER(HSD_JObjSetTranslateZ, translate.z, 0x3C0)

void JObjUpdateFunc(void *obj, u32 type, HSD_ObjData *val) {
    extern char lbl_801A6608[];
    extern JObjUserCallback *lbl_801FFF2C;
    extern void (*lbl_801FFF30)(s32, u32, u32, HSD_JObj *);
    extern void (*lbl_801FFF34)(s32);
    extern void (*lbl_801FFF38)(HSD_JObj *, s32);
    char *base = lbl_801A6608;
    HSD_JObj *jobj = obj;

    if (jobj == NULL) {
        return;
    }
    switch (type) {
    case 4: {
        V80149F90 p;
        HSD_JObj *jp;
        if (val->fv < 0.0) {
            val->fv = 0.0f;
        }
        if (1.0 < val->fv) {
            val->fv = 1.0f;
        }
        if (jobj->aobj == NULL) {
            __assert(&lbl_801FF158, 0x24E, base + 0x64);
        }
        jp = jobj->aobj->hsd_obj;
        if (jp == NULL) {
            __assert(&lbl_801FF158, 0x250, &lbl_801FF160);
        }
        if (jp->spline == NULL) {
            __assert(&lbl_801FF158, 0x251, base + 0x70);
        }
        splArcLengthPoint(&p, jp->spline, val->fv);
        HSD_JObjSetTranslateX(jobj, p.x);
        HSD_JObjSetTranslateY(jobj, p.y);
        HSD_JObjSetTranslateZ(jobj, p.z);
        break;
    }
    case 1:
        if (jobj->flags & 0x200000) {
            HSD_IKHintRObj *robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
            if (robj != NULL) {
                robj->rotate_x = val->fv;
            }
        }
        HSD_JObjSetRotationX(jobj, val->fv, base);
        break;
    case 2:
        HSD_JObjSetRotationY(jobj, val->fv, base);
        break;
    case 3:
        HSD_JObjSetRotationZ(jobj, val->fv, base);
        break;
    case 5:
        HSD_JObjSetTranslateX(jobj, val->fv);
        break;
    case 6:
        HSD_JObjSetTranslateY(jobj, val->fv);
        break;
    case 7:
        HSD_JObjSetTranslateZ(jobj, val->fv);
        break;
    case 8:
        HSD_JObjSetScaleX(jobj, val->fv);
        break;
    case 9:
        HSD_JObjSetScaleY(jobj, val->fv);
        break;
    case 10:
        HSD_JObjSetScaleZ(jobj, val->fv);
        break;
    case 12:
        if (val->fv > 0.5) {
            HSD_JObjClearFlagsAll((N14C1B8 *)jobj, 0x10);
        } else {
            HSD_JObjSetFlagsAll((N14C1B8 *)jobj, 0x10);
        }
        break;
    case 11:
        if (val->fv > 0.5) {
            HSD_JObjClearFlags((struct Nd *)jobj, 0x10);
        } else {
            HSD_JObjSetFlags((struct Nd *)jobj, 0x10);
        }
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29: {
        JObjUserCallback *cb;
        for (cb = lbl_801FFF2C; cb != NULL; cb = cb->next) {
            cb->func(jobj, type, val->iv);
        }
        break;
    }
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39: {
        JObjUserCallback *cb;
        for (cb = lbl_801FFF2C; cb != NULL; cb = cb->next) {
            cb->func(jobj, type, val->fv);
        }
        break;
    }
    case 40: {
        u32 bank = val->iv & 0x3F;
        u32 id = (val->iv >> 6) & 0xFFFFFF;
        if (lbl_801FFF30 != NULL) {
            lbl_801FFF30(0, bank, id, jobj);
        }
        break;
    }
    case 41:
        if (lbl_801FFF34 != NULL) {
            lbl_801FFF34(val->iv);
        }
        break;
    case 42:
        if (lbl_801FFF38 != NULL) {
            lbl_801FFF38(jobj, val->iv);
        }
        break;
    case 50:
        jobj->mtx[0][0] = val->p.x;
        jobj->mtx[1][0] = val->p.y;
        jobj->mtx[2][0] = val->p.z;
        break;
    case 51:
        jobj->mtx[0][1] = val->p.x;
        jobj->mtx[1][1] = val->p.y;
        jobj->mtx[2][1] = val->p.z;
        break;
    case 52:
        jobj->mtx[0][2] = val->p.x;
        jobj->mtx[1][2] = val->p.y;
        jobj->mtx[2][2] = val->p.z;
        break;
    case 53:
        jobj->mtx[0][3] = val->p.x;
        jobj->mtx[1][3] = val->p.y;
        jobj->mtx[2][3] = val->p.z;
        break;
    case 54:
    case 55:
    case 56:
    case 57: {
        f32 mtx[3][4];
        if (jobj->parent != NULL) {
            HSD_MtxInverseConcat(jobj->parent->mtx, jobj->mtx, mtx);
        } else {
            PSMTXCopy(jobj->mtx, mtx);
        }
        if (type == 54 || type == 56) {
            HSD_MtxGetTranslate(mtx, &jobj->translate);
        }
        if (type == 54 || type == 55) {
            HSD_MtxGetRotation(mtx, &jobj->rotate_x);
        }
        if (type == 54 || type == 57) {
            HSD_MtxGetScale(mtx, &jobj->scale);
        }
        break;
    }
    }
}

void JObjAnimAll(char *p) {
    char *b;
    s32 ok;
    if (p != NULL) {
        if (p != NULL) {
            HSD_JObjCheckDepend(p);
            HSD_AObjInterpretAnim(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
            HSD_RObjAnimAll(*(void **)(p + 0x80));
            if (*(u32 *)(p + 0x14) & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                HSD_DObjAnimAll(*(void **)(p + 0x18));
            }
        }
        if (!(*(u32 *)(p + 0x14) & 0x1000)) {
            p = *(char **)(p + 0x10);
            goto chk;
            do {
                if (p != NULL) {
                    HSD_JObjCheckDepend(p);
                    HSD_AObjInterpretAnim(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
                    HSD_RObjAnimAll(*(void **)(p + 0x80));
                    if (*(u32 *)(p + 0x14) & 0x4020) {
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    if (ok != 0) {
                        HSD_DObjAnimAll(*(void **)(p + 0x18));
                    }
                }
                if (!(*(u32 *)(p + 0x14) & 0x1000)) {
                    for (b = *(char **)(p + 0x10); b != NULL; b = *(char **)(b + 8)) {
                        JObjAnimAll(b);
                    }
                }
                p = *(char **)(p + 8);
chk:
                ;
            } while (p != NULL);
        }
    }
}

void HSD_JObjAnimAll(void *arg0) {
    extern void HSD_RObjAnimAll(void *);
    char *p = arg0;
    if (p != NULL) {
        HSD_AObjInitEndCallBack();
        if (p != NULL) {
            HSD_JObjCheckDepend(p);
            HSD_AObjInterpretAnim(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
            HSD_RObjAnimAll(*(void **)(p + 0x80));
            if (!(*(u32 *)(p + 0x14) & 0x4020)) {
                HSD_DObjAnimAll(*(void **)(p + 0x18));
            }
        }
        if (!(*(u32 *)(p + 0x14) & 0x1000)) {
            for (p = *(char **)(p + 0x10); p != NULL; p = *(char **)(p + 8)) {
                JObjAnimAll(p);
            }
        }
        HSD_AObjInvokeCallBacks();
    }
}

void HSD_JObjDispAll(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3) {
    extern void HSD_JObjSetupMatrixSub(void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXInverse(void *, void *);
    extern void HSD_JObjDisp(void *, void *, s32, s32);
    extern s32 HSD_CObjGetCurrent(void);
    extern s32 lbl_801FF158, lbl_801FF164;
    f32 sp20[12];
    f32 sp8[2];
    if (arg0 != NULL) {
        if (arg0->flags & 0x1000) {
            if (!(arg0->flags & 0x10)) {
                if (arg0 != NULL) {
                    if (chk14C1B8(arg0)) {
                        HSD_JObjSetupMatrixSub(arg0);
                    }
                }
                if ((arg1 = arg0->child) != NULL) {
                    if (chk14C1B8(arg1)) {
                        HSD_JObjSetupMatrixSub(arg1);
                    }
                }
                PSMTXInverse((char *)arg0->child + 0x44, sp20);
                PSMTXConcat((char *)arg0 + 0x44, sp20, sp20);
                arg1 = (void *)HSD_CObjGetCurrent();
                if (arg1 == NULL) {
                    __assert(&lbl_801FF158, 0x350, &lbl_801FF164);
                }
                {
                    void *d = (char *)arg1 + 0x54;
                    PSMTXConcat(d, sp20, sp20);
                }
                HSD_JObjDispAll(arg0->child, sp20, arg2, arg3);
            }
        } else {
            if (arg0->flags & (arg2 << 18)) {
                HSD_JObjDisp(arg0, arg1, arg2, arg3);
            }
            if (arg0->flags & (arg2 << 28)) {
                arg0 = arg0->child;
                while (arg0 != NULL) {
                    HSD_JObjDispAll(arg0, arg1, arg2, arg3);
                    arg0 = arg0->next;
                }
            }
        }
    }
}

extern void PSMTXIdentity(void *, s32);
extern s32 HSD_JObjAlloc(void);
extern u32 HSD_RObjLoadDesc(s32);
extern void HSD_IDInsertToTable(struct N155 **, unsigned, int);
extern void PSMTXIdentity();
s32 JObjLoad(Dst8014B558 *dst, Src8014B558 *src, s32 arg2) {
    N8014B558 *n;
    s32 t;
    if (!(src->flags & 0x1000)) {
        dst->p10 = make8014B558(src->p8, dst);
    }
    dst->p8 = make8014B558(src->pC, (void *)arg2);
    dst->pC = arg2;
    dst->flags |= src->flags;
    t = (dst->flags & 0x4000) ? 1 : 0;
    if (t != 0) {
        dst->p18 = src->p10;
    } else {
        t = (dst->flags & 0x20) ? 1 : 0;
        if (t != 0) {
            dst->p18 = src->p10;
            for (n = src->p10; n != NULL; n = n->next) {
                n->flags |= 0x80000000;
            }
        } else {
            dst->p18 = (N8014B558 *)HSD_DObjLoadDesc((void **)src->p10);
        }
    }
    dst->f80 = HSD_RObjLoadDesc(src->f3C);
    dst->f1C = src->f14;
    dst->f20 = src->f18;
    dst->f24 = src->f1C;
    *(V8014B558 *)&dst->f2C = *(V8014B558 *)&src->f20;
    *(V8014B558 *)&dst->f38 = *(V8014B558 *)&src->f2C;
    PSMTXIdentity((u8 *)dst + 0x44);
    dst->f74 = 0;
    if (src->f38 != NULL) {
        dst->f78 = HSD_MtxAlloc();
        memcpy(dst->f78, src->f38, 0x30);
    }
    HSD_IDInsertToTable(0, (unsigned)src, (int)dst);
    dst->f84 = src;
    return 0;
}

void **HSD_JObjLoadJoint(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern void **HSD_JObjAlloc();
    extern void HSD_JObjResolveRefsAll(void *, void *);
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    void **var_r31;

    if (arg0 == NULL) {
        var_r31 = NULL;
    } else {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = HSD_JObjAlloc();
        } else {
            var_r31 = hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF158, 0x3C3, &lbl_801FF150);
            }
        }
        ((void (*)(void *, void *, s32))((void **)*var_r31)[0x3C / 4])(var_r31, arg0, 0);
    }
    HSD_JObjResolveRefsAll(var_r31, arg0);
    return var_r31;
}

void HSD_JObjResolveRefs(O858 *o, E858 *e) {
    extern void HSD_RObjResolveRefsAll();
    extern void HSD_JObjUnref(void *);
    extern void *HSD_IDGetDataFromTable(int, u32, int);
    extern void HSD_DObjResolveRefsAll();
    extern M2C_UNK lbl_801FF158;
    extern char lbl_801A6608[];
    char *base = lbl_801A6608;
    u16 *p;
    s32 r;
    s32 pad[2];

    if (o == NULL || e == NULL) {
        return;
    }
    HSD_RObjResolveRefsAll(o->f80, e->f3C);
    if (o->flags & 0x1000) {
        HSD_JObjUnref(o->res);
        o->res = HSD_IDGetDataFromTable(0, e->id, 0);
        if (o->res == NULL) {
            __assert(&lbl_801FF158, 0x440, base + 0x1D4);
        }
        if (o->res != NULL) {
            p = &o->res->cnt;
            *p = *p + 1;
            if (*p == 0xFFFF) {
                __assert(base + 0x1E0, 0x5D, base + 0x1EC);
            }
        }
    }
    if (o->flags & 0x4020) {
        r = 0;
    } else {
        r = 1;
    }
    if (r != 0) {
        HSD_DObjResolveRefsAll(o->f18, e->f10);
    }
}

void HSD_JObjResolveRefsAll(A960 *o, B960 *e) {
    extern void HSD_RObjResolveRefsAll();
    extern void HSD_JObjUnref(void *);
    extern void *HSD_IDGetDataFromTable(int, u32, int);
    extern void HSD_DObjResolveRefsAll();
    extern char lbl_801A6608[];
    char *base = lbl_801A6608;
    u16 *p;
    s32 r;
    s32 pad[2];
    A960 *co;
    B960 *ce;

    for (; o != NULL && e != NULL; o = o->next, e = e->next) {
        if (o != NULL && e != NULL) {
            HSD_RObjResolveRefsAll(o->x, e->y);
            if (o->flags & 0x1000) {
                HSD_JObjUnref(o->child);
                o->child = HSD_IDGetDataFromTable(0, (u32)e->child, 0);
                if (o->child == NULL) {
                    __assert(&lbl_801FF158, 0x440, base + 0x1D4);
                }
                if (o->child != NULL) {
                    p = &((R960 *)o->child)->cnt;
                    *p = *p + 1;
                    if (*p == 0xFFFF) {
                        __assert(base + 0x1E0, 0x5D, base + 0x1EC);
                    }
                }
            }
            if (o->flags & 0x4020) {
                r = 0;
            } else {
                r = 1;
            }
            if (r != 0) {
                HSD_DObjResolveRefsAll(o->c, e->d);
            }
        }
        if (!(o->flags & 0x1000)) {
            ce = (B960 *)e->child;
            co = o->child;
            for (; co != NULL && ce != NULL; co = co->next, ce = ce->next) {
                HSD_JObjResolveRefs((O858 *)co, (E858 *)ce);
                if (!(co->flags & 0x1000)) {
                    HSD_JObjResolveRefsAll(co->child, (B960 *)ce->child);
                }
            }
        }
    }
}

void HSD_JObjUnref(void *arg0) {
    extern char lbl_801A67E8[];
    extern char lbl_801A681C[];
    register u8 *o = arg0;
    extern void __assert(void *, s32, void *);
    u16 *r;
    u16 *c;
    u16 cur;
    s32 z;
    if (o != 0) {
        c = (u16 *)(o + 4);
        cur = *c;
        z = (cur == 0xFFFF);
        switch (z) {
        case 0:
            *c = cur - 1;
            z = (cur == 0);
            break;
        default:
            break;
        }
        if (z != 0) {
            r = (u16 *)((s32)o + 6);
            cur = *r;
            if ((s32)(cur - 1) < 0) {
                if (o != 0) {
                    (*(void (**)(void *))(*(u8 **)o + 0x30))(o);
                    (*(void (**)(void *))(*(u8 **)o + 0x34))(o);
                }
            } else {
                *r = cur + 1;
                if (*r == 0) {
                    __assert(lbl_801A67E8, 0x9e, lbl_801A681C);
                }
                (*(void (**)(void *))(*(u8 **)o + 0x4c))(o);
                cur = *r;
                z = (cur == 0);
                switch (z) {
                case 0:
                    *r = cur - 1;
                    z = (*r == 0);
                    break;
                default:
                    break;
                }
                if (z != 0 && o != 0) {
                    (*(void (**)(void *))(*(u8 **)o + 0x30))(o);
                    (*(void (**)(void *))(*(u8 **)o + 0x34))(o);
                }
            }
        }
    }
}

void HSD_JObjUnrefThis(void *arg0) {
    char *p = arg0;
    if (p != NULL) {
        u16 *c = (u16 *)(p + 6);
        u16 v = *c;
        s32 done = v == 0;
        switch (done) {
        case 0:
            *c = v - 1;
            done = *c == 0;
            break;
        default:
            break;
        }
        if (done != 0) {
            u32 w = *(u16 *)(p + 4);
            if (w == 0xFFFF) {
                w = -1;
            }
            if ((s32)w < 0 && p != NULL) {
                (*(void (**)(void *))(*(char **)p + 0x30))(p);
                (*(void (**)(void *))(*(char **)p + 0x34))(p);
            }
        }
    }
}

void HSD_JObjRemoveAll(Obj8014BCDC *p) {
    extern void *HSD_JObjGetPrev(void *);
    extern char lbl_801A67E8[];
    extern char lbl_801A681C[];
    Obj8014BCDC *next;
    u16 *c1;
    u16 *c2;
    u16 v;
    u16 w;
    int z;
    if (p == NULL) return;
    if (p->parent != NULL) {
        s32 *r = HSD_JObjGetPrev(p);
        if (r != NULL) {
            r[2] = 0;
        } else {
            ((s32 *)p->parent)[4] = 0;
        }
    }
    {
    u32 big = 0x10000;
    u16 max = big - 1;
    while (p != NULL) {
        next = p->next;
        p->parent = NULL;
        p->next = NULL;
        if (p != NULL) {
            c1 = &p->rc;
            v = *c1;
            z = (v == max);
            switch (z) {
            case 0:
                *c1 = v - 1;
                z = (v == 0);
                break;
            default:
                break;
            }
            if (z) {
                c2 = (u16 *)((s32)p + 6);
                w = *c2;
                if ((s32)(w - 1) < 0) {
                    if (p != NULL) {
                        p->vt[0x30 / 4](p);
                        p->vt[0x34 / 4](p);
                    }
                } else {
                    *c2 = w + 1;
                    if (*c2 == 0) __assert(lbl_801A67E8, 0x9E, lbl_801A681C);
                    p->vt[0x4C / 4](p);
                    w = *c2;
                    z = (w == 0);
                    switch (z) {
                    case 0:
                        *c2 = w - 1;
                        z = (*c2 == 0);
                        break;
                    default:
                        break;
                    }
                    if (z && p != NULL) {
                        p->vt[0x30 / 4](p);
                        p->vt[0x34 / 4](p);
                    }
                }
            }
        }
        p = next;
    }
    }
}

void RecalcParentTrspBits(Nd *o) {
    u32 t;
    u32 f;
    while (o != NULL) {
        Nd *c;
        u32 m = 0x8FFFFFFF;
        for (c = o->child; c != NULL; c = c->next) {
            t = c->flags;
            m |= (t | (t << 10)) & 0x70000000;
        }
        f = o->flags;
        if ((f & ~m) == 0) {
            return;
        }
        o->flags = f & m;
        o = o->next;
    }
}

void HSD_JObjAddChild(BENode *arg0, BENode *arg1) {
    extern char lbl_801A6608[];
    extern void OSReport(const char *, ...);
    extern void __assert(void *, int, void *);
    char *base = lbl_801A6608;
    BENode *n;
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    if (arg1->parent != NULL) {
        OSReport(base + 0x250);
        __assert(&lbl_801FF158, 0x52A, base + 0x26C);
    }
    if (arg1->next != NULL) {
        OSReport(base + 0x284);
        __assert(&lbl_801FF158, 0x52B, base + 0x23C);
    }
    if (arg0->child == NULL) {
        arg0->child = arg1;
    } else {
        if (arg0->flags & 0x1000) {
            __assert(&lbl_801FF158, 0x531, base + 0x2A4);
        }
        n = arg0->child;
        while (n->next != NULL) {
            if (n == arg1) {
                __assert(&lbl_801FF158, 0x534, base + 0x2C4);
            }
            n = n->next;
        }
        n->next = arg1;
    }
    arg1->parent = arg0;
    {
        u32 f = arg1->flags;
        u32 mask = (f | (f << 10)) & 0x70000000;
        BENode *p = arg0;
        while (p != NULL) {
            u32 cur = p->flags;
            if ((mask & ~cur) == 0) {
                break;
            }
            p->flags = cur | mask;
            p = p->parent;
        }
    }
}

Nd *HSD_JObjGetPrev(Nd *o) {
    Nd *c;
    Nd *k;
    if (o == NULL || (c = o->parent) == NULL) {
        return NULL;
    }
    k = c->child;
    if (o == k) {
        return NULL;
    }
    c = k;
    while (c != NULL) {
        if (c->next == o) {
            return c;
        }
        c = c->next;
    }
    HSD_Panic(&lbl_801FF158, 0x5d0, lbl_801A68DC);
    return NULL;
}

extern void HSD_JObjSetMtxDirtySub(void *);
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
extern M2C_UNK lbl_801FF158;
s32 HSD_JObjGetDObj(void *arg0) {
    if (arg0 == NULL || !chk8014C0CC(arg0)) {
        return 0;
    }
    return *(s32 *)((char *)arg0 + 0x18);
}

s32 HSD_JObjGetFlags(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x14);
    }
    return 0;
}

void HSD_JObjSetFlags(Nd *o, u32 bits) {
    if (o != NULL) {
        if ((o->flags ^ bits) & 8) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    HSD_JObjSetMtxDirtySub(o);
                }
            }
        }
        o->flags |= bits;
    }
}

void HSD_JObjSetFlagsAll(N14C1B8 *arg0, u32 arg1) {
    N14C1B8 *b, *a;
    if (arg0 != NULL) {
        set14C1B8(arg0, arg1);
        if (!(arg0->flags & 0x1000)) {
            for (a = arg0->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    set14C1B8(a, arg1);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            HSD_JObjSetFlagsAll(b, arg1);
                        }
                    }
                }
            }
        }
    }
}

void HSD_JObjClearFlags(Nd *o, u32 bits) {
    if (o != NULL) {
        if ((o->flags ^ bits) & 8) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    HSD_JObjSetMtxDirtySub(o);
                }
            }
        }
        o->flags &= ~bits;
    }
}

void HSD_JObjClearFlagsAll(N14C1B8 *arg0, u32 arg1) {
    N14C1B8 *b, *a;
    if (arg0 != NULL) {
        clr14C1B8(arg0, arg1);
        if (!(arg0->flags & 0x1000)) {
            for (a = arg0->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    clr14C1B8(a, arg1);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            HSD_JObjClearFlagsAll(b, arg1);
                        }
                    }
                }
            }
        }
    }
}

s32 HSD_JObjAlloc(void) {
    extern void *hsdNew();
    extern char lbl_801A6608[];
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    extern char *lbl_801FFF28;
    void *var_r31;

    var_r31 = hsdNew(lbl_801FFF28 ? lbl_801FFF28 : lbl_801A6608);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF158, 0x7B7, &lbl_801FF150);
    }
    return (s32)var_r31;
}

void fn_8014C584(Obj8014C584 *arg0, s32 *out1, s32 *out2) {
    Obj8014C584 *n = arg0;
    s32 a = 0;
    s32 b = 0;
    s32 c, d;
    if (n != NULL) {
        if (n->flags & 0x1000) {
            fn_8014C584(n->child, &a, &b);
        } else {
            if (!(n->flags & 0x10)) {
                s32 ok = (n->flags & 0x4020) ? 0 : 1;
                if (ok != 0) {
                    fn_80139688(n->data, &a, &b);
                }
            }
            n = n->child;
            while (n != NULL) {
                fn_8014C584(n, &c, &d);
                a += c;
                b += d;
                n = n->next;
            }
        }
    }
    if (out1 != NULL) *out1 = a;
    if (out2 != NULL) *out2 = b;
}

void HSD_JObjSetCurrent(void *arg0) {
    extern void *lbl_801FFF3C;
    extern u8 lbl_801A6608[];
    extern void __assert(void *, int, void *);
    s32 r;
    u16 v;
    u16 *q;
    void *o;
    u8 *base = lbl_801A6608;
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 4) += 1;
        if (*(u16 *)((u8 *)arg0 + 4) == 0xFFFF) {
            __assert(base + 0x1E0, 0x5D, base + 0x1EC);
        }
    }
    if ((o = lbl_801FFF3C) != NULL) {
        v = *(u16 *)((u8 *)o + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)o + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0) {
            q = (u16 *)((u8 *)o + 6);
            v = *q;
            if ((s32)(v - 1) < 0) {
                if (o != NULL) {
                    (*(void (**)(void *))(*(u8 **)o + 0x30))(o);
                    (*(void (**)(void *))(*(u8 **)o + 0x34))(o);
                }
            } else {
                *q = v + 1;
                if (*q == 0) {
                    __assert(base + 0x1E0, 0x9E, base + 0x214);
                }
                (*(void (**)(void *))(*(u8 **)o + 0x4C))(o);
                v = *q;
                r = (v == 0);
                switch (r) {
                case 0:
                    *q = v - 1;
                    r = (*q == 0);
                    break;
                default:
                    break;
                }
                if (r != 0 && o != NULL) {
                    (*(void (**)(void *))(*(u8 **)o + 0x30))(o);
                    (*(void (**)(void *))(*(u8 **)o + 0x34))(o);
                }
            }
        }
    }
    lbl_801FFF3C = arg0;
}

s32 HSD_JObjGetCurrent(void) {
    extern s32 lbl_801FFF3C;
    return lbl_801FFF3C;
}

typedef struct IKJObj {
    u8 pad0[8];
    struct IKJObj *next;
    struct IKJObj *parent;
    struct IKJObj *child;
    u32 flags;
    u8 pad18[0x14];
    V3_8014D028 scale;
    V3_8014D028 position;
    f32 mtx[3][4];
    V3_8014D028 *scl;
    u8 pad78[8];
    void *robj;
} IKJObj;

typedef struct IKRObj {
    void *next;
    u32 flags;
    f32 value;
    f32 rotate_x;
} IKRObj;

typedef struct IKHint {
    f32 bone_length;
    f32 rotate_x;
} IKHint;

static inline IKJObj *jobj_get_joint2(IKJObj *jobj) {
    IKJObj *child;
    for (child = jobj->child; child != NULL; child = child->next) {
        if ((child->flags & 0x600000) == 0x400000) {
            return child;
        }
    }
    return NULL;
}

static inline IKJObj *jobj_get_effector(IKJObj *jobj) {
    IKJObj *child;
    for (child = jobj->child; child != NULL; child = child->next) {
        if ((child->flags & 0x600000) == 0x600000) {
            return child;
        }
    }
    return NULL;
}

static inline IKJObj *jobj_check_effector(IKJObj *eff) {
    if (eff == NULL) {
        __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
    }
    if (HSD_RObjGetByType(eff->robj, 0x10000000, 1) != NULL) {
        return eff;
    }
    return NULL;
}

static inline IKJObj *jobj_get_effector_checked(IKJObj *jobj) {
    IKJObj *eff = jobj_get_effector(jobj);
    if (eff == NULL) {
        __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
    }
    return HSD_RObjGetByType(eff->robj, 0x10000000, 1) != NULL ? eff : NULL;
}

static inline void mtx_get_column(f32 (*mtx)[4], int col, V3_8014D028 *v) {
    v->x = mtx[0][col];
    v->y = mtx[1][col];
    v->z = mtx[2][col];
}

static inline f32 ik_rsqrtf(f32 x) {
    volatile f32 y;
    x = lbl_80201BE8 / (lbl_80201C04 + x);
    if (x > lbl_80201BD8) {
        f64 guess = __frsqrte((f64) x);
        guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * x);
        guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * x);
        guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

/* len = 1 / sqrt(sq); same steps as ik_rsqrtf, working on len in place */
#define IK_RSQRTF(len, sq)                                                        \
    {                                                                             \
        len = lbl_80201BE8 / (lbl_80201C04 + (sq));                               \
        if (len > lbl_80201BD8) {                                                 \
            volatile f32 y;                                                       \
            f64 guess = __frsqrte((f64) len);                                     \
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * len); \
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * len); \
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * len); \
            y = (f32) (len * guess);                                              \
            len = y;                                                              \
        }                                                                         \
    }

void resolveIKJoint1(IKJObj *jobj) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSMTXRotAxisRad(void *, void *, f32);
    extern void HSD_MtxGetTranslate(void *, void *);
    extern s32 HSD_RObjGetGlobalPosition(void *, s32, void *);
    extern void HSD_RObjUpdateAll(void *, void *, void *);
    extern M2C_UNK lbl_801FF148;
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    extern f32 lbl_80201C00;
    extern u8 lbl_8017B2E8[];
    extern u8 lbl_8017B2F4[];
    V3_8014D028 scale;
    V3_8014D028 pos;
    V3_8014D028 unused;
    V3_8014D028 xAxis;
    V3_8014D028 dir;
    V3_8014D028 zAxis;
    V3_8014D028 yAxis;
    V3_8014D028 axis;
    V3_8014D028 up;
    V3_8014D028 side;
    f32 rot[3][4];
    volatile f32 tmp;
    f64 guess;
    f32 d;
    f32 len0;
    f32 len1 = 0.0f;
    f32 rotate;
    f32 distSq;
    f32 sq0;
    f32 sq1;
    f32 xSq;
    f32 ySq;
    f32 x;
    f32 zLen;
    f32 yLen;
    f32 xLen;
    s32 flip = 0;
    IKJObj *joint2;
    IKJObj *eff;
    IKRObj *robj;
    IKHint *ik;

    scale = *(V3_8014D028 *) lbl_8017B2E8;
    joint2 = jobj_get_joint2(jobj);
    pos = *(V3_8014D028 *) lbl_8017B2F4;
    if (jobj->scl != NULL) {
        scale = *jobj->scl;
    }
    robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
    if (robj == NULL) {
        __assert(&lbl_801FF158, 0x834, &lbl_801FF178);
    }
    ik = (IKHint *) &robj->value;
    len0 = ik->bone_length * scale.x;
    rotate = ik->rotate_x;
    if (joint2 != NULL) {
        IKRObj *hint = HSD_RObjGetByType(joint2->robj, 0x40000000, 0);
        if (hint == NULL) {
            __assert(&lbl_801FF158, 0x83F, &lbl_801FF178);
        }
        len1 = scale.x * (hint->value * joint2->scale.x);
        flip = (hint->flags & 4) ? 1 : 0;
        eff = jobj_check_effector(jobj_get_effector(joint2));
    } else {
        eff = jobj_check_effector(jobj_get_effector(jobj));
    }
    if (eff == NULL) {
        return;
    }
    if (HSD_RObjGetByType(jobj->robj, 0x10000000, 3) == NULL && jobj != NULL && jobj->robj != NULL) {
        HSD_RObjUpdateAll(jobj->robj, jobj, (*(void ***) jobj)[0x50 / 4]);
        if (jobj == NULL) {
            __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
        }
        if (chk8014D598((O8014D598 *) jobj)) {
            ((void (*)(void *)) (*(void ***) jobj)[0x40 / 4])(jobj);
            jobj->flags &= ~0x40;
        }
    }
    if (jobj->parent != NULL) {
        HSD_MtxGetTranslate(jobj->parent->mtx, &pos);
    }
    HSD_RObjGetGlobalPosition(eff->robj, 1, &eff->position);
    PSVECSubtract(&eff->position, &pos, &dir);
    distSq = PSVECDotProduct(&dir, &dir);
    if (distSq > lbl_80201C00) {
        axis = dir;
        if (HSD_RObjGetGlobalPosition(jobj->robj, 3, &up)) {
            PSVECSubtract(&up, &pos, &up);
            if (0.0f != rotate) {
                PSMTXRotAxisRad(rot, &axis, rotate);
                PSMTXMultVec(rot, &up, &up);
            }
            PSVECCrossProduct(&axis, &up, &side);
            PSVECCrossProduct(&side, &axis, &up);
        } else {
            side.x = jobj->mtx[0][2];
            side.y = jobj->mtx[1][2];
            side.z = jobj->mtx[2][2];
            PSVECCrossProduct(&side, &axis, &up);
            PSVECCrossProduct(&axis, &up, &side);
        }
        zLen = ik_rsqrtf(PSVECDotProduct(&side, &side));
        PSVECScale(&side, &zAxis, zLen);
        yLen = ik_rsqrtf(PSVECDotProduct(&up, &up));
        PSVECScale(&up, &yAxis, yLen);
        sq0 = len0 * len0;
        sq1 = len1 * len1;
        ySq = 0.25f * (2.0f * (sq0 + sq1) - distSq - (sq0 - sq1) * (sq0 - sq1) / distSq);
        if (ySq < 0.0f) {
            ySq = 0.0f;
        }
        xSq = (sq0 - ySq) / distSq;
        x = ik_sqrtf(xSq);
        d = lbl_80201BE8 / (lbl_80201C04 + ySq);
        if (d > lbl_80201BD8) {
            guess = __frsqrte((f64) d);
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * d);
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * d);
            guess = lbl_80201BF0 * guess * (lbl_80201C08 - guess * guess * d);
            tmp = (f32) (d * guess);
            d = tmp;
        }
        len1 = ySq * d;
    } else {
        x = 0.0f;
        len1 = len0;
    }
    if (flip) {
        len1 = -len1;
    }
    if (sq1 - ySq < distSq) {
        PSVECScale(&dir, &xAxis, x);
    } else {
        PSVECScale(&dir, &xAxis, -x);
    }
    PSVECScale(&yAxis, &up, len1);
    PSVECAdd(&xAxis, &up, &xAxis);
    xLen = ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis));
    PSVECScale(&xAxis, &xAxis, xLen);
    jobj->mtx[0][0] = xAxis.x * scale.x;
    jobj->mtx[1][0] = xAxis.y * scale.x;
    jobj->mtx[2][0] = xAxis.z * scale.x;
    PSVECCrossProduct(&zAxis, &xAxis, &up);
    jobj->mtx[0][1] = up.x * scale.y;
    jobj->mtx[1][1] = up.y * scale.y;
    jobj->mtx[2][1] = up.z * scale.y;
    jobj->mtx[0][2] = zAxis.x * scale.z;
    jobj->mtx[1][2] = zAxis.y * scale.z;
    jobj->mtx[2][2] = zAxis.z * scale.z;
    jobj->mtx[0][3] = pos.x;
    jobj->mtx[1][3] = pos.y;
    jobj->mtx[2][3] = pos.z;
}

void resolveIKJoint2(void *arg0) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    extern void PSMTXRotAxisRad(void *, void *, f32);
    IKJObj *jobj = arg0;
    V3_8014D028 scale;
    V3_8014D028 pos;
    V3_8014D028 parentPos;
    V3_8014D028 xAxis;
    V3_8014D028 yAxis;
    V3_8014D028 zAxis;
    f32 rot[3][4];
    V3_8014D028 parentX;
    V3_8014D028 parentZ;
    f32 xScale = lbl_80201BE8;
    f32 xLen;
    f32 yLen;
    IKJObj *eff;
    IKJObj *parent;
    IKRObj *robj;

    scale = *(V3_8014D028 *) lbl_8017B300;
    eff = jobj_get_effector_checked(jobj);
    if (eff == NULL || jobj->parent == NULL) {
        return;
    }
    if (jobj->scl != NULL) {
        scale = *jobj->scl;
    }
    mtx_get_column(jobj->parent->mtx, 3, &parentPos);
    mtx_get_column(jobj->parent->mtx, 0, &xAxis);
    xLen = ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis));
    PSVECScale(&xAxis, &xAxis, xLen);
    parent = jobj->parent;
    if (parent->scl != NULL) {
        xScale = parent->scl->x;
    }
    robj = HSD_RObjGetByType(parent->robj, 0x40000000, 0);
    if (robj == NULL) {
        __assert(&lbl_801FF158, 0x8DD, &lbl_801FF178);
    }
    PSVECScale(&xAxis, &xAxis, robj->value * xScale);
    PSVECAdd(&parentPos, &xAxis, &pos);
    PSVECSubtract(&eff->position, &pos, &xAxis);
    PSVECScale(&xAxis, &xAxis, ik_rsqrtf(PSVECDotProduct(&xAxis, &xAxis)));
    {
        IKRObj *lower = HSD_RObjGetByType(jobj->robj, 0x20000000, 5);
        IKRObj *upper = HSD_RObjGetByType(jobj->robj, 0x20000000, 6);
        if (lower != NULL || upper != NULL) {
            f32 angle;
            s32 limited = 0;
            s32 flip;
            robj = HSD_RObjGetByType(jobj->robj, 0x40000000, 0);
            if (robj == NULL) {
                __assert(&lbl_801FF158, 0x8FF, &lbl_801FF178);
            }
            flip = (robj->flags & 4) ? 1 : 0;
            mtx_get_column(jobj->parent->mtx, 0, &parentX);
            PSVECNormalize(&parentX, &parentX);
            angle = PSVECDotProduct(&parentX, &xAxis);
            if (angle >= lbl_80201BE8) {
                angle = lbl_80201BD8;
            } else if (angle <= lbl_80201C18) {
                angle = lbl_80201C1C;
            } else {
                angle = acosf(angle);
            }
            if (flip == 0) {
                angle = -angle;
            }
            if (lower != NULL && angle < lower->value) {
                angle = lower->value;
                limited = 1;
            } else if (upper != NULL && upper->value < angle) {
                angle = upper->value;
                limited = 1;
            }
            if (limited) {
                mtx_get_column(jobj->parent->mtx, 2, &parentZ);
                PSMTXRotAxisRad(rot, &parentZ, angle);
                PSMTXMultVec(rot, &parentX, &xAxis);
            }
        }
    }
    mtx_get_column(jobj->parent->mtx, 2, &zAxis);
    PSVECCrossProduct(&zAxis, &xAxis, &yAxis);
    yLen = ik_rsqrtf(PSVECDotProduct(&yAxis, &yAxis));
    PSVECScale(&yAxis, &yAxis, yLen);
    PSVECCrossProduct(&xAxis, &yAxis, &zAxis);
    jobj->mtx[0][0] = xAxis.x * scale.x;
    jobj->mtx[1][0] = xAxis.y * scale.x;
    jobj->mtx[2][0] = xAxis.z * scale.x;
    jobj->mtx[0][1] = yAxis.x * scale.y;
    jobj->mtx[1][1] = yAxis.y * scale.y;
    jobj->mtx[2][1] = yAxis.z * scale.y;
    jobj->mtx[0][2] = zAxis.x * scale.z;
    jobj->mtx[1][2] = zAxis.y * scale.z;
    jobj->mtx[2][2] = zAxis.z * scale.z;
    jobj->mtx[0][3] = pos.x;
    jobj->mtx[1][3] = pos.y;
    jobj->mtx[2][3] = pos.z;
}


extern void resolveIKJoint2(void *);
extern void *HSD_RObjGetByType(void *, u32, u32);
extern f32 lbl_80201BD8;
extern void HSD_RObjUpdateAll(void *, s32, void (*)(s32, s32, void *));
void HSD_JObjSetupMatrixSub(void *arg0) {
    volatile f32 y;
    f32 sp28[3];
    f32 sp1C[3];
    f32 sp10[3];
    f32 d;
    f64 r;
    f32 s;
    O8014D598b *b;
    void *p;
    O8014D598 *o = arg0;

    ((void (*)(void *))((void **)o->vt)[0x40 / 4])(arg0);
    o->flags &= ~0x40;
    if (!(o->flags & 0x800000)) {
        switch (o->flags & 0x600000) {
        case 0x200000:
            resolveIKJoint1(arg0);
            break;
        case 0x400000:
            resolveIKJoint2(arg0);
            break;
        case 0x600000:
            b = o->fC;
            s = lbl_80201BE8;
            if (b != NULL) {
                p = HSD_RObjGetByType((void *) b->f80, 0x40000000, 0);
                if (p != NULL) {
                    sp1C[0] = b->f50;
                    sp1C[1] = b->f60;
                    sp1C[2] = b->f70;
                    sp10[0] = b->f44;
                    sp10[1] = b->f54;
                    sp10[2] = b->f64;
                    d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp10, sp10));
                    if (d > lbl_80201BD8) {
                        r = __frsqrte(d);
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        y = (f32) ((f64) d * r);
                        d = y;
                    }
                    PSVECScale(sp10, sp10, d);
                    if (b->f74 != NULL) {
                        s = *b->f74;
                    }
                    PSVECScale(sp10, sp10, ((f32 *) p)[2] * s);
                    PSVECAdd(sp1C, sp10, sp28);
                    o->f50 = sp28[0];
                    o->f60 = sp28[1];
                    o->f70 = sp28[2];
                }
            }
            break;
        default:
            if (o->f80 != 0 && arg0 != NULL && o->f80 != 0) {
                HSD_RObjUpdateAll((void *) o->f80, (s32) arg0, o->vt->f50);
                if (arg0 == NULL) {
                    __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                if (chk8014D598(o) != 0) {
                    ((void (*)(void *))((void **)o->vt)[0x40 / 4])(arg0);
                    o->flags &= ~0x40;
                }
            }
            break;
        }
        o->flags &= ~0x40;
    }
}

void HSD_JObjSetMtxDirtySub(void *arg0) {
    Nd *o = arg0;
    Nd *b;
    Nd *a;
    u32 fl;
    s32 r;

    o->flags |= 0x40;
    if (!(o->flags & 0x1000)) {
        for (a = o->child; a != NULL; a = a->next) {
            if (!(a->flags & 0x01000000)) {
                if (a == NULL) {
                    __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = a->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    a->flags |= 0x40;
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            if (!(b->flags & 0x01000000)) {
                                if (b == NULL) {
                                    __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
                                }
                                fl = b->flags;
                                r = (!(fl & 0x800000) && (fl & 0x40));
                                if (r == 0) {
                                    HSD_JObjSetMtxDirtySub(b);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void HSD_JObjSetDPtclCallback(s32 arg0) {
    extern s32 lbl_801FFF30;
    lbl_801FFF30 = arg0;
}

void fn_8014D92C(s32 arg0) {
    extern s32 lbl_801FFF34;
    lbl_801FFF34 = arg0;
}

void fn_8014D934(s32 arg0) {
    extern s32 lbl_801FFF38;
    lbl_801FFF38 = arg0;
}

s32 JObjInit(void *arg0) {
    extern u8 lbl_801A6608[];
    extern f32 lbl_80201BE8;
    f32 z;
    s32 r = (*(s32 (**)(void *))(*(u8 **)(lbl_801A6608 + 0x14) + 0x2C))(arg0);
    if (r >= 0) {
        *(s32 *)((u8 *)arg0 + 0x14) = 0x40;
        r = 0;
        z = lbl_80201BE8;
        *(f32 *)((u8 *)arg0 + 0x2C) = z;
        *(f32 *)((u8 *)arg0 + 0x30) = z;
        *(f32 *)((u8 *)arg0 + 0x34) = z;
    }
    return r;
}

#pragma push
#pragma inline_depth(0)
void JObjReleaseChild(void *arg0) {
    extern char lbl_801A67E8[];
    extern char lbl_801A681C[];
    extern M2C_UNK lbl_801FF16C;
    extern void HSD_DObjRemoveAll();
    extern void HSD_AObjRemove();
    extern void HSD_RObjRemoveAll();
    char *p;
    char *o;
    s32 z;
    p = *(char **)((char *)arg0 + 0x10);
    o = arg0;
    if (p != NULL) {
        if (*(u32 *)(o + 0x14) & 0x1000) {
            if (p != NULL) {
                u16 *c1 = (u16 *)(p + 4);
                u16 *c2 = (u16 *)(p + 6);
                u16 v = *c1;
                z = ((u16)0xFFFF == v);
                switch (z) {
                case 0:
                    *c1 = v - 1;
                    z = (v == 0);
                    break;
                default:
                    break;
                }
                if (z != 0) {
                    if ((s32)(*c2 - 1) < 0) {
                        if (p != NULL) {
                            (*(void (**)(void *))(*(char **)p + 0x30))(p);
                            (*(void (**)(void *))(*(char **)p + 0x34))(p);
                        }
                    } else {
                        *c2 = *c2 + 1;
                        if (*c2 == 0) __assert(lbl_801A67E8, 0x9E, lbl_801A681C);
                        (*(void (**)(void *))(*(char **)p + 0x4C))(p);
                        z = (*c2 == 0);
                        switch (z) {
                        case 0:
                            *c2 = *c2 - 1;
                            z = (*c2 == 0);
                            break;
                        default:
                            break;
                        }
                        if (z != 0 && p != NULL) {
                            (*(void (**)(void *))(*(char **)p + 0x30))(p);
                            (*(void (**)(void *))(*(char **)p + 0x34))(p);
                        }
                    }
                }
            }
        } else {
            *(u32 *)(p + 0xC) = 0;
            HSD_JObjRemoveAll(*(void **)(o + 0x10));
        }
        *(u32 *)(o + 0x10) = 0;
    }
    {
        Nd *par = *(Nd **)(o + 0xC);
        if (par != NULL && o != NULL) {
            u32 nx = *(u32 *)(o + 8);
            if (par != NULL) {
                if (par->child == (Nd *)o) {
                    par->child = (Nd *)nx;
                } else {
                    Nd *r = HSD_JObjGetPrev((Nd *)o);
                    if (r == NULL) __assert(&lbl_801FF158, 0x553, &lbl_801FF16C);
                    r->next = (Nd *)nx;
                }
                RecalcParentTrspBits(*(Nd **)(o + 0xC));
                *(u32 *)(o + 0xC) = 0;
            }
            *(u32 *)(o + 8) = 0;
            HSD_JObjAddChild(0, (BENode *)o);
        }
    }
    {
        int v;
        if (*(u32 *)(o + 0x14) & 0x4020) v = 0; else v = 1;
        if (v != 0 && *(u32 *)(o + 0x18) != 0) {
            HSD_DObjRemoveAll();
            *(u32 *)(o + 0x18) = 0;
        }
    }
    if (*(u32 *)(o + 0x80) != 0) {
        HSD_RObjRemoveAll();
        *(u32 *)(o + 0x80) = 0;
    }
    if (*(u32 *)(o + 0x7C) != 0) {
        HSD_AObjRemove();
        *(u32 *)(o + 0x7C) = 0;
    }
}
#pragma pop

extern char lbl_801A6608[];
extern u32 lbl_801FFF28;
extern s32 lbl_801FFF2C;
void *HSD_IDGetDataFromTable(int, void *, int);
void HSD_IDRemoveByIDFromTable(int, void *);
void HSD_VecFree(s32);
void HSD_MtxFree(s32);
s32 JObjInit(void *);
void HSD_JObjMakeMatrix(O80149F90 *);
void HSD_JObjMakePositionMtx(u8 *, f32 *, f32 *);
void HSD_JObjDispSub(Obj58 *, s32, s32, s32, u32);
s32 JObjLoad(Dst8014B558 *, Src8014B558 *, s32);
void JObjReleaseChild(void *);
void JObjRelease(void *);
void JObjAmnesia(void *);
void JObjRelease(void *self) {
    char *p = self;
    void *HSD_IDGetDataFromTable(int, void *, int);
    void HSD_IDRemoveByIDFromTable(int, void *);
    void HSD_VecFree(u32);
    void HSD_MtxFree(u32);
    extern char lbl_801A6608[];
    (*(void (**)(void *))(*(char **)p + 0x4C))(self);
    if (HSD_IDGetDataFromTable(0, *(void **)(p + 0x84), 0) == self) {
        void *h = *(void **)(p + 0x84);
        HSD_IDRemoveByIDFromTable(0, h);
    }
    if (*(u32 *)(p + 0x74) != 0) {
        HSD_VecFree(*(u32 *)(p + 0x74));
    }
    if (*(u32 *)(p + 0x78) != 0) {
        HSD_MtxFree(*(u32 *)(p + 0x78));
    }
    (*(void (**)(void *))(*(char **)(lbl_801A6608 + 0x14) + 0x30))(self);
}

void JObjAmnesia(void *self) {
    extern char lbl_801A6608[];
    extern u32 lbl_801FFF28;
    extern s32 lbl_801FFF2C;
    extern s32 lbl_801FFF3C;
    if ((u32)self == lbl_801FFF28) {
        lbl_801FFF28 = 0;
    }
    if ((u32)self == (u32)lbl_801A6608) {
        lbl_801FFF2C = 0;
        lbl_801FFF3C = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A6608 + 0x14) + 0x38))(self);
}

void JObjInfoInit(void) {
    extern char lbl_801A6608[];
    extern char lbl_801A71B0[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    void HSD_JObjMakeMatrix(O80149F90 *);
    void HSD_JObjMakePositionMtx(u8 *, f32 *, f32 *);
    s32 JObjLoad(Dst8014B558 *, Src8014B558 *, s32);
    void JObjReleaseChild(void *);
    hsdInitClassInfo(lbl_801A6608, lbl_801A71B0, lbl_801A6608 + 0x39C, lbl_801A6608 + 0x3B4, 0x54, 0x88);
    *(void **)(lbl_801A6608 + 0x2C) = JObjInit;
    *(void **)(lbl_801A6608 + 0x30) = JObjRelease;
    *(void **)(lbl_801A6608 + 0x38) = JObjAmnesia;
    *(void **)(lbl_801A6608 + 0x40) = HSD_JObjMakeMatrix;
    *(void **)(lbl_801A6608 + 0x44) = HSD_JObjMakePositionMtx;
    *(void **)(lbl_801A6608 + 0x48) = HSD_JObjDispSub;
    *(void **)(lbl_801A6608 + 0x3C) = JObjLoad;
    *(void **)(lbl_801A6608 + 0x4C) = JObjReleaseChild;
    *(void **)(lbl_801A6608 + 0x50) = JObjUpdateFunc;
}
