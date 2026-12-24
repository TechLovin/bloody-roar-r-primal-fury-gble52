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

void JObjUpdateFunc() {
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
    u8 pad18[0x20];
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
} IKRObj;

static inline IKJObj *jobj_get_effector(IKJObj *jobj) {
    IKJObj *child;
    for (child = jobj->child; child != NULL; child = child->next) {
        if ((child->flags & 0x600000) == 0x600000) {
            return child;
        }
    }
    return NULL;
}

static inline IKJObj *jobj_get_effector_checked(IKJObj *jobj) {
    IKJObj *eff = jobj_get_effector(jobj);
    if (eff == NULL) {
        __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
    }
    if (HSD_RObjGetByType(eff->robj, 0x10000000, 1) != NULL) {
        return eff;
    }
    return NULL;
}

static inline void mtx_get_column(f32 (*mtx)[4], int col, V3_8014D028 *v) {
    v->x = mtx[0][col];
    v->y = mtx[1][col];
    v->z = mtx[2][col];
}

static inline f32 ik_sqrtf(f32 x) {
    volatile f32 y;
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

static inline void vec_normalize(V3_8014D028 *src, V3_8014D028 *dst) {
    f32 mag = ik_sqrtf(lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(src, src)));
    PSVECScale(src, dst, mag);
}

void resolveIKJoint1(void *arg0) {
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
    extern f32 lbl_80201C10;
    extern f32 lbl_80201C14;
    extern u8 lbl_8017B2E8[];
    extern u8 lbl_8017B2F4[];
    V3_8014D028 sc;
    f32 spB0[3];
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp20[12];
    volatile f32 y1;
    volatile f32 y2;
    volatile f32 y3;
    volatile f32 y4;
    volatile f32 y5;
    f32 d;
    f64 r;
    f32 f1;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f27;
    f32 f26;
    u32 fl;
    u8 *node;
    s32 dir;
    u8 *p;
    u8 *self = arg0;
    u8 *a;

    dir = 0;
    f29 = lbl_80201BD8;
    sc = *(V3_8014D028 *) lbl_8017B2E8;
    a = findChild8014C83C(self, 0x400000);
    *(V3_8014D028 *) spB0 = *(V3_8014D028 *) lbl_8017B2F4;
    if (*(V3_8014D028 **) (self + 0x74) != NULL) {
        sc = **(V3_8014D028 **) (self + 0x74);
    }
    node = HSD_RObjGetByType(*(void **) (self + 0x80), 0x40000000, 0);
    if (node == NULL) {
        __assert(&lbl_801FF158, 0x834, &lbl_801FF178);
    }
    f30 = ((f32 *) node)[2] * sc.x;
    f26 = ((f32 *) node)[3];
    if (a != NULL) {
        p = HSD_RObjGetByType(*(void **) (a + 0x80), 0x40000000, 0);
        if (p == NULL) {
            __assert(&lbl_801FF158, 0x83F, &lbl_801FF178);
        }
        f29 = sc.x * (((f32 *) p)[2] * ((f32 *) a)[0x2C / 4]);
        dir = (*(u32 *) (p + 4) & 4) ? 1 : 0;
        node = findChild8014C83C(a, 0x600000);
        if (node == NULL) {
            __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
        }
        node = HSD_RObjGetByType(*(void **) (node + 0x80), 0x10000000, 1) ? node : NULL;
    } else {
        node = findChild8014C83C(self, 0x600000);
        if (node == NULL) {
            __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
        }
        node = HSD_RObjGetByType(*(void **) (node + 0x80), 0x10000000, 1) ? node : NULL;
    }
    if (node != NULL) {
        if (HSD_RObjGetByType(*(void **) (self + 0x80), 0x10000000, 3) == NULL && self != NULL && *(void **) (self + 0x80) != NULL) {
            HSD_RObjUpdateAll(*(void **) (self + 0x80), self, (*(void ***) self)[0x50 / 4]);
            if (self == NULL) {
                __assert(&lbl_801FF148, 0x232, &lbl_801FF150);
            }
            fl = *(u32 *) (self + 0x14);
            if (!(fl & 0x800000) && (fl & 0x40)) {
                ((void (*)(void *))(*(void ***) self)[0x40 / 4])(self);
                *(u32 *) (self + 0x14) &= ~0x40;
            }
        }
        if (*(u8 **) (self + 0xC) != NULL) {
            HSD_MtxGetTranslate(*(u8 **) (self + 0xC) + 0x44, spB0);
        }
        HSD_RObjGetGlobalPosition(*(void **) (node + 0x80), 1, node + 0x38);
        PSVECSubtract(node + 0x38, spB0, sp8C);
        f31 = PSVECDotProduct(sp8C, sp8C);
        if (f31 > lbl_80201C00) {
            sp68[0] = sp8C[0];
            sp68[1] = sp8C[1];
            sp68[2] = sp8C[2];
            if (HSD_RObjGetGlobalPosition(*(void **) (self + 0x80), 3, sp5C) != 0) {
                PSVECSubtract(sp5C, spB0, sp5C);
                if (lbl_80201BD8 != f26) {
                    PSMTXRotAxisRad(sp20, sp68, f26);
                    PSMTXMultVec(sp20, sp5C, sp5C);
                }
                PSVECCrossProduct(sp68, sp5C, sp50);
                PSVECCrossProduct(sp50, sp68, sp5C);
            } else {
                sp50[0] = *(f32 *) (self + 0x4C);
                sp50[1] = *(f32 *) (self + 0x5C);
                sp50[2] = *(f32 *) (self + 0x6C);
                PSVECCrossProduct(sp50, sp68, sp5C);
                PSVECCrossProduct(sp68, sp5C, sp50);
            }
            d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp50, sp50));
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y1 = (f32) ((f64) d * r);
                d = y1;
            }
            PSVECScale(sp50, sp80, d);
            d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp5C, sp5C));
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y2 = (f32) ((f64) d * r);
                d = y2;
            }
            PSVECScale(sp5C, sp74, d);
            {
                f32 t5 = f30 * f30;
                f28 = f29 * f29;
                f27 = lbl_80201C10 * (((lbl_80201C14 * (t5 + f28)) - f31) - (((t5 - f28) * (t5 - f28)) / f31));
                if (f27 < lbl_80201BD8) {
                    f27 = lbl_80201BD8;
                }
                f1 = (t5 - f27) / f31;
            }
            d = lbl_80201BE8 / (lbl_80201C04 + f1);
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y3 = (f32) ((f64) d * r);
                d = y3;
            }
            f1 = f1 * d;
            d = lbl_80201BE8 / (lbl_80201C04 + f27);
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y4 = (f32) ((f64) d * r);
                d = y4;
            }
            f29 = f27 * d;
        } else {
            f1 = lbl_80201BD8;
            f29 = f30;
        }
        if (dir != 0) {
            f29 = -f29;
        }
        if (f28 - f27 < f31) {
            PSVECScale(sp8C, sp98, f1);
        } else {
            PSVECScale(sp8C, sp98, -f1);
        }
        PSVECScale(sp74, sp5C, f29);
        PSVECAdd(sp98, sp5C, sp98);
        d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp98, sp98));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y5 = (f32) ((f64) d * r);
            d = y5;
        }
        PSVECScale(sp98, sp98, d);
        ((f32 *) self)[0x44 / 4] = sp98[0] * sc.x;
        ((f32 *) self)[0x54 / 4] = sp98[1] * sc.x;
        ((f32 *) self)[0x64 / 4] = sp98[2] * sc.x;
        PSVECCrossProduct(sp80, sp98, sp5C);
        ((f32 *) self)[0x48 / 4] = sp5C[0] * sc.y;
        ((f32 *) self)[0x58 / 4] = sp5C[1] * sc.y;
        ((f32 *) self)[0x68 / 4] = sp5C[2] * sc.y;
        ((f32 *) self)[0x4C / 4] = sp80[0] * sc.z;
        ((f32 *) self)[0x5C / 4] = sp80[1] * sc.z;
        ((f32 *) self)[0x6C / 4] = sp80[2] * sc.z;
        ((f32 *) self)[0x50 / 4] = spB0[0];
        ((f32 *) self)[0x60 / 4] = spB0[1];
        ((f32 *) self)[0x70 / 4] = spB0[2];
    }
}

void resolveIKJoint2(void *arg0) {
    extern void PSMTXMultVec(void *, void *, void *);
    extern void PSVECAdd(void *, void *, void *);
    extern void PSVECSubtract(void *, void *, void *);
    extern void PSVECNormalize(void *, void *);
    u8 *self = arg0;
    V3_8014D028 sc;
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp34[12];
    f32 sp28[3];
    f32 sp1C[3];
    volatile f32 y;
    volatile f32 y2;
    volatile f32 y3;
    f32 d;
    f64 r;
    f32 s;
    u8 *node;
    u8 *m;
    u8 *p;
    u8 *q;
    u8 *lo;
    u8 *hi;
    s32 hit;
    long dir;
    f32 *pos;
    s32 pad[1];

    s = lbl_80201BE8;
    sc = *(V3_8014D028 *) lbl_8017B300;
    for (node = *(u8 **) (self + 0x10); node != NULL; node = *(u8 **) (node + 8)) {
        if ((*(u32 *) (node + 0x14) & 0x600000) == 0x600000) {
            goto found;
        }
    }
    node = NULL;
found:
    if (node == NULL) {
        __assert(&lbl_801FF158, 0x805, &lbl_801FF174);
    }
    p = HSD_RObjGetByType(*(void **) (node + 0x80), 0x10000000, 1);
    if (p == NULL) {
        node = NULL;
    }
    if (node != NULL) {
        m = *(u8 **) (self + 0xC);
        if (m == NULL) {
            return;
        }
        if (*(V3_8014D028 **) (self + 0x74) != NULL) {
            sc = **(V3_8014D028 **) (self + 0x74);
        }
        q = m + 0x44;
        sp88[0] = ((f32 *) m)[3];
        sp88[1] = ((f32 *) q)[7];
        sp88[2] = ((f32 *) q)[11];
        m = *(u8 **) (self + 0xC);
        m += 0x44;
        sp7C[0] = ((f32 *) m)[0];
        sp7C[1] = ((f32 *) m)[4];
        sp7C[2] = ((f32 *) m)[8];
        d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp7C, sp7C));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y = (f32) ((f64) d * r);
            d = y;
        }
        PSVECScale(sp7C, sp7C, d);
        m = *(u8 **) (self + 0xC);
        pos = *(f32 **) (m + 0x74);
        if (pos != NULL) {
            s = *pos;
        }
        p = HSD_RObjGetByType(*(void **) (m + 0x80), 0x40000000, 0);
        if (p == NULL) {
            __assert(&lbl_801FF158, 0x8DD, &lbl_801FF178);
        }
        PSVECScale(sp7C, sp7C, ((f32 *) p)[2] * s);
        PSVECAdd(sp88, sp7C, sp94);
        PSVECSubtract(node + 0x38, sp94, sp7C);
        d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp7C, sp7C));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y2 = (f32) ((f64) d * r);
            d = y2;
        }
        PSVECScale(sp7C, sp7C, d);
        lo = HSD_RObjGetByType(*(void **) (self + 0x80), 0x20000000, 5);
        hi = HSD_RObjGetByType(*(void **) (self + 0x80), 0x20000000, 6);
        if (lo != NULL || hi != NULL) {
            hit = 0;
            p = HSD_RObjGetByType(*(void **) (self + 0x80), 0x40000000, 0);
            if (p == NULL) {
                __assert(&lbl_801FF158, 0x8FF, &lbl_801FF178);
            }
            if (*(u32 *) (p + 4) & 4) {
                dir = 1;
            } else {
                dir = 0;
            }
            m = *(u8 **) (self + 0xC);
            q = m + 0x44;
            sp28[0] = ((f32 *) q)[0];
            sp28[1] = ((f32 *) q)[4];
            sp28[2] = ((f32 *) q)[8];
            PSVECNormalize(sp28, sp28);
            d = PSVECDotProduct(sp28, sp7C);
            if (d >= lbl_80201BE8) {
                d = lbl_80201BD8;
            } else if (d <= lbl_80201C18) {
                d = lbl_80201C1C;
            } else {
                d = acosf(d);
            }
            if (dir == 0) {
                d = -d;
            }
            if (lo != NULL && d < ((f32 *) lo)[2]) {
                d = ((f32 *) lo)[2];
                hit = 1;
            } else if (hi != NULL && ((f32 *) hi)[2] < d) {
                d = ((f32 *) hi)[2];
                hit = 1;
            }
            if (hit != 0) {
                m = *(u8 **) (self + 0xC);
                q = m + 0x44;
                sp1C[0] = ((f32 *) m)[0x4C / 4];
                sp1C[1] = ((f32 *) q)[6];
                sp1C[2] = ((f32 *) q)[10];
                PSMTXRotAxisRad(sp34, sp1C, q);
                PSMTXMultVec(sp34, sp28, sp7C);
            }
        }
        m = *(u8 **) (self + 0xC);
        q = m + 0x44;
        sp64[0] = ((f32 *) m)[0x4C / 4];
        sp64[1] = ((f32 *) q)[6];
        sp64[2] = ((f32 *) q)[10];
        PSVECCrossProduct(sp64, sp7C, sp70);
        d = lbl_80201BE8 / (lbl_80201C04 + PSVECDotProduct(sp70, sp70));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y3 = (f32) ((f64) d * r);
            d = y3;
        }
        PSVECScale(sp70, sp70, d);
        PSVECCrossProduct(sp7C, sp70, sp64);
        ((f32 *) self)[0x44 / 4] = sp7C[0] * sc.x;
        ((f32 *) self)[0x54 / 4] = sp7C[1] * sc.x;
        ((f32 *) self)[0x64 / 4] = sp7C[2] * sc.x;
        ((f32 *) self)[0x48 / 4] = sp70[0] * sc.y;
        ((f32 *) self)[0x58 / 4] = sp70[1] * sc.y;
        ((f32 *) self)[0x68 / 4] = sp70[2] * sc.y;
        ((f32 *) self)[0x4C / 4] = sp64[0] * sc.z;
        ((f32 *) self)[0x5C / 4] = sp64[1] * sc.z;
        ((f32 *) self)[0x6C / 4] = sp64[2] * sc.z;
        ((f32 *) self)[0x50 / 4] = sp94[0];
        ((f32 *) self)[0x60 / 4] = sp94[1];
        ((f32 *) self)[0x70 / 4] = sp94[2];
    }
}

extern void resolveIKJoint1(void *);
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
void JObjUpdateFunc(void);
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
    void JObjUpdateFunc(void);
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
