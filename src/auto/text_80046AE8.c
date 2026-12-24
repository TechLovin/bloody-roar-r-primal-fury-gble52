/* 0x80046AE8-0x80048C78. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern f32 PSVECMag(void *);
extern f32 PSVECMag(void *);
typedef struct ArE { u32 flags; s16 f4; s16 pad6; s16 f8; s16 fA; u8 padC[0xA]; s16 f16; s16 f18; u8 pad1A[6]; s16 f20; u8 pad22[2]; f32 f24, f28, f2C; u32 pad30; } ArE;
typedef struct ArT { u8 pad[0x3C]; f32 *p3C; } ArT;
typedef struct ArO { u32 flags; u8 pad4[0x3C]; s32 count; ArE *ents; u8 pad48[4]; ArT *t4C; } ArO;
extern s32 fn_80048C78(void *, void *, s32);
extern f64 lbl_80200870;
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
extern void PSMTXConcat(void *, void *, void *);
extern f32 PSVECMag(void *);
typedef struct Sub17 { u32 flags; u8 pad[0x18]; f32 f1C; u8 pad2[0x20]; } Sub17;
typedef struct Node17 { u8 pad[0xC]; struct Node17 *next; u8 pad2[0x24]; s32 count; u8 pad3[4]; Sub17 *items; } Node17;
typedef struct { char pad[0xA8]; char *obj; char pad2[8]; } Fn48764Ent;
typedef struct { char pad[0x38]; Fn48764Ent *ents; } Fn48764Ctx;
typedef struct EntA { u32 flags; f32 pos[3]; u8 pad2[0x98]; void *obj; u8 pad3[8]; } EntA;
typedef struct MgrA { u8 pad[0x38]; EntA *ents; } MgrA;
typedef struct OwnA { u32 flags; u8 pad[0x14]; MgrA *m18; u8 pad2[4]; MgrA *m20; } OwnA;
typedef struct InA { u32 flags; u8 pad[4]; s16 h8; s16 hA; s16 hC; s16 hE; s16 h10; u8 pad2[0xa]; s16 h1C; s16 h1E; u8 pad3[0xc]; f32 f2C; } InA;
typedef struct OutA { s32 pad; void *p4; } OutA;
typedef struct LstHead { s32 pad0; s32 pad4; struct LstNode *list; struct LstEnt *res; s32 cnt; } LstHead;
typedef struct LstNode { struct LstEnt *ent; s32 pad4; struct LstNode *next; } LstNode;
typedef struct LstEnt { s32 pad0[3]; struct LstEnt *chain; s32 pad10[8]; s32 flags; } LstEnt;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
extern char lbl_801AA480[];
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void HSD_JObjSetupMatrixSub(void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
extern char lbl_801FE128, lbl_801FE130;

static inline s32 eobj_check2(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FE128, 0x232, &lbl_801FE130);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

static inline void *cam_pos_slot(u8 **pp) {
    u8 *p = *pp;
    if (p == NULL) {
        return lbl_801A8D78;
    }
    return p + 0x7C;
}

void fn_80006BA0(void *arg0);
s32 fn_800083E8(s32 arg0);
void fn_80010494(u32 arg0);
extern void fn_80010494(u32);
void PSMTXIdentity(void *);
s32 fn_80013E48(void *arg0, f32 *arg1, f32 *arg2);
void fn_80017030(u8 *arg0, u8 *arg1);
void fn_8001708C(s32 a0, s32 arg1);
f32 fn_80017AD4(char *arg0, Node17 *arg1, f32 lim);
void *fn_80017D7C(s32 *arg0, s32 arg1, s32 arg2, LstHead *arg3);
void fn_8001B594(char *arg0, int arg1);
extern s16 lbl_801AA12C[];
extern s32 fn_800083E8(s32);
extern void *fn_80047480(void);
extern f32 PSVECMag(void *);
extern f32 fn_80047458(s32);
extern void *fn_80047480();
f32 PSVECMag(void *);
extern s32 fn_800468F4();
extern s32 fn_80046868();
s32 fn_80046868();
s32 fn_800468F4(s32 unused);
f32 fn_80046994(void *arg0);
void fn_80046AE8(s32 *p) {
    extern f32 lbl_80200858;
    s32 pad[4];
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    p[20] = 0;
    p[21] = 2;
    p[22] = 0;
    p[23] = 0;
    p[24] = 0;
    p[25] = 0;
    ((f32 *)p)[26] = lbl_80200858;
    p[27] = 0;
    p[28] = -1;
    p[29] = -1;
    p[30] = -1;
    PSMTXIdentity((u8 *)p + 0x7C);
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
}

void fn_80046BA8(u32 *p) {
    extern char lbl_801AA480[];
    extern void fn_80010494(u32);
    extern void fn_80017030(u8 *, u8 *);
    int i;
    if (p[4] != 0) { fn_80010494(p[4]); }
    p[4] = 0;
    if (p[5] != 0) { fn_80010494(p[5]); }
    p[5] = 0;
    if (p[6] != 0) { fn_80010494(p[6]); }
    p[6] = 0;
    if (p[7] != 0) { fn_80010494(p[7]); }
    p[7] = 0;
    if (p[8] != 0) { fn_80010494(p[8]); }
    p[8] = 0;
    if (p[9] != 0) { fn_80010494(p[9]); }
    p[9] = 0;
    for (i = 0; i < 4; i++) {
        fn_80010494(p[10 + i]);
        p[10 + i] = 0;
    }
    if (p[18] != 0) { fn_80017030((u8 *)p[18], (u8 *)lbl_801AA480 + 0x18); }
    p[18] = 0;
    if (p[19] != 0) { fn_80017030((u8 *)p[19], (u8 *)lbl_801AA480 + 0x18); }
    p[19] = 0;
    if (p[20] != 0) { fn_80017030((u8 *)p[20], (u8 *)lbl_801AA480 + 0x18); }
    p[20] = 0;
}

typedef struct Entry46D0C {
    u32 flags;
    u8 pad4[4];
    s16 count;
    s16 pos;
    s16 idC;
    s16 idE;
    s16 id10;
    u8 pad12[0xE];
    s16 unk20;
    u8 pad22[0x12];
} Entry46D0C;

static inline void set80046D0C(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void release80046D0C(char *p, Entry46D0C *e) {
    if (e->flags & 0x20) {
        if (e->idC >= 0) fn_8001B594(p, e->idC);
        if (e->idE >= 0) fn_8001B594(p, e->idE);
        if (e->id10 >= 0) fn_8001B594(p, e->id10);
    }
}

void fn_80046D0C(u8 *obj, s32 mode) {
    extern f32 lbl_8020085C;
    extern void fn_800474AC(f32 *, void *, s32);
    extern s16 lbl_801AA12C[];
    s32 i;
    if (*(u32 *)(obj + 0x44) != 0) {
        f32 v[3];
        s32 k;
        set80046D0C(v, *(f32 *)(obj + 0x88), lbl_8020085C, *(f32 *)(obj + 0xA8));
        fn_800474AC(v, obj + 0x68, 0);
        *(u32 *)obj &= ~3;
        k = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C);
        if (k != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 8)) {
            mode = 3;
        }
        if (k != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x10)) {
            mode = 0;
        }
        if (k != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 0x20)) {
            mode = 2;
        }
        switch (mode) {
        case 0:
            *(u32 *)obj |= 3;
            break;
        case 4:
            *(u32 *)obj |= 0x43;
            break;
        case 5:
            *(u32 *)obj |= 0x83;
            break;
        case 6:
            fn_8001708C(*(s32 *)(obj + 0x48), 0);
            for (i = 0; i < *(s32 *)(*(u8 **)(obj + 0x48) + 0x34); i++) {
                *(u32 *)(*(u8 **)(*(u8 **)(obj + 0x48) + 0x3C) + i * 0x40) |= 3;
            }
            break;
        case 7:
            *(u32 *)obj |= 0x1000;
            break;
        }
        {
            s32 *m = (s32 *)((u8 *)&lbl_801AAFF8 + 0x10);
            if (*m == 4) {
                *(u32 *)obj = 0x1000;
                mode = 1;
            }
            if (*m == 1) {
                *(u32 *)obj = 0x1000;
                mode = 1;
            }
            if (*m == 8 || *m == 9) {
                if (**(u32 **)((u8 *)&lbl_801AAFF8 + 0x664) & 0x100000) {
                    *(u32 *)obj = 3;
                } else {
                    *(u32 *)obj = 0x2000;
                }
                mode = 1;
            }
        }
        for (i = 0; i < *(s32 *)(obj + 0x40); i++) {
            Entry46D0C *e = &(*(Entry46D0C **)(obj + 0x44))[i];
            switch ((u32)mode) {
            case 0:
            case 4:
            case 5:
                e->pos = 0;
                break;
            case 1:
                e->pos = 0;
                break;
            case 2:
                if (!(e->flags & 8)) {
                    e->pos = e->count - 1;
                }
                break;
            case 3:
                if (!(e->flags & 8)) {
                    e->pos = -1;
                    e->unk20 = 0;
                }
                break;
            case 6:
                if (!(e->flags & 8)) {
                    e->pos = -1;
                }
                break;
            case 7:
                e->pos = 0;
                break;
            }
            if (!(e->flags & 0x10) && (e->flags & 0x20)) {
                release80046D0C(*(char **)(obj + 0x18), e);
            }
            if ((e->flags & 0x10) && (e->flags & 0x20)) {
                release80046D0C(*(char **)(obj + 0x20), e);
            }
        }
    }
}

extern f32 lbl_80200858;
void fn_80047078(s32 arg0) {
    *(s32 *)(lbl_801A8D78 + 0x60) = 7;
    *(s32 *)(lbl_801A8D78 + 0x64) = arg0;
    fn_800083E8(0x200);
}

void fn_800470B0(s32 arg0) {
    *(s32 *)(lbl_801A8D78 + 0x60) = 6;
    *(s32 *)(lbl_801A8D78 + 0x64) = arg0;
    fn_800083E8(0x200);
}

extern s32 fn_8004886C(Fn48764Ctx *, s32, s32, s32);
void fn_800470E8(OwnA *o, InA *in, OutA *out) {
    MgrA *m;
    s32 st = 0;
    s32 idx = in->hC;
    void *obj;
    u32 t = in->flags & 0x10;
    f32 unused[6];
    if (t == 0) {
        m = o->m18;
    }
    if (t != 0) {
        m = o->m20;
    }
    if (in->hA < 0) {
        idx = in->h10;
        st = 2;
    } else if (in->hA > in->h8 / 2) {
        st = 1;
        idx = in->hE;
    }
    if (in->hC >= 0) {
        f32 *p = m->ents[in->hC].pos;
        f32 z = lbl_80200858;
        p[0] = z;
        p[1] = z;
        p[2] = z;
        m->ents[in->hC].flags |= 0x40;
        m->ents[in->hC].flags &= ~6;
        obj = m->ents[in->hC].obj;
        m->ents[in->hC].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->hC) {
            out->p4 = (char *)m->ents[in->hC].obj + 0x44;
        }
    }
    if (in->hE >= 0) {
        f32 *p = m->ents[in->hE].pos;
        f32 z = lbl_80200858;
        p[0] = z;
        p[1] = z;
        p[2] = z;
        m->ents[in->hE].flags |= 0x40;
        m->ents[in->hE].flags &= ~6;
        obj = m->ents[in->hE].obj;
        m->ents[in->hE].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
        if (idx != in->hE) {
            out->p4 = (char *)m->ents[in->hE].obj + 0x44;
        }
    }
    if (in->h10 >= 0) {
        obj = m->ents[in->h10].obj;
        m->ents[in->h10].flags &= ~0x30000;
        HSD_JObjSetFlagsAll(obj, 0x10);
    }
    if (in->h1C >= 0) {
        obj = m->ents[in->h1C].obj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (((o->flags & 0x10) && !(in->flags & 0x10)) || st == 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (in->h1E >= 0) {
        obj = m->ents[in->h1E].obj;
        HSD_JObjClearFlagsAll(obj, 0x10);
        if (st < 2) {
            HSD_JObjSetFlagsAll(obj, 0x10);
        }
    }
    if (idx >= 0) {
        f32 *p;
        f32 z;
        obj = m->ents[idx].obj;
        m->ents[idx].flags &= ~0x30000;
        HSD_JObjClearFlagsAll(obj, 0x10);
        p = m->ents[idx].pos;
        z = lbl_80200858;
        p[0] = z;
        p[1] = z;
        p[2] = z;
        if (st != 2) {
            if (in->f2C < z) {
                m->ents[idx].pos[2] = 1.5 * in->f2C;
            }
        }
        m->ents[idx].flags |= 0x40;
        m->ents[idx].flags &= ~6;
        if (!(in->flags & 0x100)) {
            if (!(o->flags & 0x80)) {
                s32 r = 0;
                if (o->flags & 0x40) {
                    r |= 1;
                }
                if (in->flags & 0x80) {
                    r |= 0x10;
                }
                fn_8004886C((Fn48764Ctx *)m, idx, 0x38E3, r);
            }
        }
    }
}

f32 fn_80047458(s32 unused) {
    u8 *p = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
    if (p == NULL) {
        return lbl_80200858;
    }
    return *(f32 *)(p + 0x68);
}

void *fn_80047480(void) {
    u8 *p = *(u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
    if (p == NULL) {
        return lbl_801A8D78;
    }
    return p + 0x7C;
}

s32 fn_800474AC(f32 *arg0, f32 *arg1, s32 arg2) {
    extern f32 lbl_80200858;
    extern f32 lbl_8020085C;
    extern f32 lbl_80200868;
    extern char lbl_801AA480[];
    struct { s32 k; void *p1; s32 p2; void *p3; double pad[2]; f32 a[4]; f32 b[4]; } h;
    s32 r = 0;
    if (*(u32 *)(*(char **)((char *)&lbl_801AAFF8 + 0x664) + 0x2C) == 0) {
        return 0;
    }
    h.k = 8;
    h.p1 = lbl_801A8D78;
    h.p3 = lbl_801A8D78;
    h.a[0] = arg0[0]; h.a[1] = arg0[1]; h.a[2] = arg0[2];
    h.b[0] = arg0[0]; h.b[1] = arg0[1]; h.b[2] = arg0[2];
    h.a[1] = lbl_80200868;
    h.b[1] = lbl_8020085C;
    h.a[3] = lbl_80200858;
    h.b[3] = lbl_80200858;
    *arg1 = lbl_80200858;
    if (fn_80017D7C((s32 *)&h, 2, 0, (LstHead *)(lbl_801AA480 + 0x18)) != NULL) {
        if (fn_80017AD4((char *)arg0, (Node17 *)(lbl_801AA480 + 0x18), lbl_8020085C) > lbl_80200858) {
            r = 0;
            *arg1 = *(f32 *)(*(char **)(lbl_801A8D78 + 0x864) + 0x14);
        }
    } else if (fn_80017D7C((s32 *)&h, 4, 0, (LstHead *)(lbl_801AA480 + 0x18)) != NULL) {
        if (fn_80017AD4((char *)arg0, (Node17 *)(lbl_801AA480 + 0x18), arg0[1]) > lbl_80200858) {
            r = 1;
            *arg1 = *(f32 *)(*(char **)(lbl_801A8D78 + 0x864) + 0x14);
        }
    }
    if (arg2 != 0) {
        Node17 *n = *(Node17 **)(lbl_801AA480 + 0x24);
        for (; n != NULL; n = n->next) {
            Sub17 *s = n->items;
            s32 i;
            for (i = 0; i < n->count; i++, s++) {
                if (!(s->flags & 3) && lbl_80200858 != s->f1C) {
                    r |= s->flags & 0xC000F000;
                }
            }
        }
    }
    return r;
}

void fn_80047678(void *arg0, s32 arg1) {
    s16 a = *(s16 *)((char *)arg0 + 0x18);
    s16 b;
    if (a >= 0 && *(s16 *)((char *)arg0 + 0x1A) >= 0) {
        fn_8008F5E8(0x300, a, 0x7F00, 0);
        return;
    }
    if (a >= 0) {
        fn_8008F5E8(0x300, a + arg1, 0x7F00, 0);
    }
    b = *(s16 *)((char *)arg0 + 0x1A);
    if (b >= 0) {
        switch (arg1) {
        case 0: arg1 = 0; break;
        case 1: arg1 = 1; break;
        case 2: arg1 = 1; break;
        case 3: arg1 = 2; break;
        }
        fn_8008F5E8(0x300, b + arg1, 0x7F00, 0);
    }
}

void fn_8004775C(ArO *o, s32 a, s32 mode) {
    s32 i;
    if (o->t4C != NULL) {
        f32 z = lbl_80200858;
        f64 k = lbl_80200870;
        for (i = 0; i < o->count; i++) {
            ArE *e = &o->ents[i];
            if (e->fA >= 0) {
                if (z != *(f32 *)((u8 *)o->t4C->p3C + i * 0x40 + 0x1C)) {
                    if (o->flags & 0x2000000) {
                        o->flags &= ~0x2000000;
                        fn_80047678(e, 0);
                    }
                    switch (mode) {
                    case 0:
                        if (!(e->flags & 1)) {
                            if (!(e->flags & 8) && e->fA >= 0) {
                                if (a >= 0x14) {
                                    s32 n = e->fA + a;
                                    if (n < e->f8) {
                                        if (n <= e->f8 / 2) {
                                            fn_80047678(e, 0);
                                        } else {
                                            fn_80047678(e, 1);
                                        }
                                    }
                                }
                                if (!(o->flags & 0x2000)) {
                                    e->fA += a;
                                }
                                if (e->fA >= e->f8) {
                                    if (e->flags & 4) {
                                        e->fA = -1;
                                        e->f20 = 0x1E;
                                    } else {
                                        e->fA = e->f8 - 1;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->f24 = z;
                                e->f28 = z;
                                e->f2C = k * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 1:
                        if (!(e->flags & 1)) {
                    case 2:
                            if (!(e->flags & 8) && e->fA >= 0) {
                                fn_80047678(e, 1);
                                if (!(o->flags & 0x2000)) {
                                    e->fA += a;
                                }
                                if (e->flags & 4) {
                                    e->fA = -1;
                                    e->f20 = 0x1E;
                                } else if (e->fA >= e->f8) {
                                    if ((o->flags & 0x1000) || (o->flags & 1) || (e->flags & 0x40)) {
                                        e->fA = e->f8 - 1;
                                    } else {
                                        e->fA = -1;
                                        e->f20 = 0x1E;
                                    }
                                }
                            }
                            if (!(e->flags & 2)) {
                                a *= 2;
                                if (a > 0x64) {
                                    a = 0x64;
                                }
                                e->f24 = z;
                                e->f28 = z;
                                e->f2C = k * (f32)a;
                                e->flags |= 1;
                            }
                        }
                        break;
                    case 3:
                        if (!(e->flags & 8) && e->fA >= 0) {
                            fn_80047678(e, 1);
                            if (!(o->flags & 0x2000)) {
                                e->fA += a;
                            }
                            if (e->flags & 4) {
                                e->fA = -1;
                                e->f20 = 0x1E;
                            } else if (e->fA >= e->f8) {
                                if (o->flags & 0x1000) {
                                    e->fA = e->f8 - 1;
                                } else {
                                    e->fA = -1;
                                    e->f20 = 0;
                                }
                            }
                        }
                        break;
                    }
                    if (e->fA < 0) {
                        s32 j;
                        fn_80047678(e, 2);
                        e->f24 = z;
                        e->f28 = z;
                        e->f2C = z;
                        if (e->f16 >= 0) {
                            fn_80048C78(o, e, mode);
                        }
                        if (e->flags & 0x200) {
                            for (j = 0; j < o->count; j++) {
                                ArE *f = &o->ents[j];
                                if (e != f && e->f4 == f->f4 && !(f->flags & 8) && f->fA >= 0) {
                                    f->flags |= 0x400;
                                }
                            }
                        }
                    }
                }
                if (e->flags & 0x400) {
                    e->fA = -1;
                    e->f20 = 0x1E;
                    e->f24 = z;
                    e->f28 = z;
                    e->f2C = z;
                    if (e->f16 >= 0) {
                        fn_80048C78(o, e, mode);
                    }
                }
            }
        }
    }
}

void fn_80047BEC(u8 *o, s32 arg1) {
    extern s32 lbl_801FF54C;
    extern s32 lbl_801FF548;
    extern f32 lbl_8020085C;
    extern f32 lbl_801FF550;
    extern s32 fn_800498EC(s32, s32 *, f32 *);
    f32 a, b;
    s32 i;
    if (*(u32 *)o & 0x4000) {
        return;
    }
    if (*(u32 *)*(u8 **)(o + 0x10) & 0x40) {
        fn_80013E48(*(void **)(o + 0x10), &a, &b);
        *(f32 *)(o + 0xAC) = a;
    }
    lbl_801FF54C = fn_80046868(0);
    lbl_801FF548 = fn_800468F4(0);
    if (lbl_801AA1F8[0] == 0) {
        if (*(s32 *)(o + 0x58) == 0) {
            *(s32 *)(o + 0x58) = *(s32 *)(o + 0x54);
            for (i = 0; i < *(s32 *)(o + 0x40); i++) {
                u8 *e = *(u8 **)(o + 0x44) + i * 0x34;
                if (*(u32 *)e & 1) {
                    f32 *py = (f32 *)(e + 0x28);
                    f32 *pz = (f32 *)(e + 0x2C);
                    *(f32 *)(e + 0x24) *= -0.8f;
                    *py *= -0.8f;
                    *pz *= -0.8f;
                    if (__fabs(*(f32 *)(e + 0x24)) < 0.010000000149011612 && __fabs(*py) < 0.010000000149011612 && __fabs(*pz) < 0.010000000149011612) {
                        *(u32 *)e &= ~1;
                        *(f32 *)(e + 0x24) = 0.0f;
                        *py = 0.0f;
                        *pz = 0.0f;
                    }
                }
            }
        } else {
            *(s32 *)(o + 0x58) = *(s32 *)(o + 0x58) - 1;
        }
    }
    lbl_801FF550 = ((f32 (*)(s32, s32))fn_80046994)(*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), arg1);
    for (i = 0; i < *(s32 *)(o + 0x40); i++) {
        u8 *e = *(u8 **)(o + 0x44) + i * 0x34;
        u32 *f = (u32 *)(*(u8 **)(*(u8 **)(o + 0x4C) + 0x3C) + i * 0x40);
        *f &= ~1;
        ((void (*)(void *, void *, void *, s32))fn_800470E8)(o, e, f, 0);
        if (*(s16 *)(e + 0xA) < 0) {
            if (*(s16 *)(e + 0x20) > 0) {
                *(s16 *)(e + 0x20) = *(s16 *)(e + 0x20) - 1;
            }
            if (*(s16 *)(e + 0x20) == 0) {
                *f |= 1;
            }
        }
    }
    if (lbl_801AA1F8[0] == 0 && !(*(u32 *)o & 0x10) && *(s32 *)(o + 0x5C) >= 0x7D0) {
        u8 *p1 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x668);
        u8 *p2 = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x66C);
        s32 r1 = 0;
        s32 r2 = 0;
        f32 v[3];
        if (p1 == 0 || p2 == 0) {
            return;
        }
        if (!(*(u32 *)(p1 + 0x120) & 0x40100000) && ((*(u32 *)(p1 + 0x124) & 0x10000000) || (*(u32 *)(p1 + 0x124) & 0x80) || (*(u32 *)(p1 + 0x120) & 0x8000))) {
            r1 = 1;
        }
        if (!(*(u32 *)(p2 + 0x120) & 0x40100000) && ((*(u32 *)(p2 + 0x124) & 0x10000000) || (*(u32 *)(p2 + 0x124) & 0x80) || (*(u32 *)(p2 + 0x120) & 0x8000))) {
            r2 = 1;
        }
        if (*(u32 *)(p1 + 0x128) & 0x810000) {
            r1 = 0;
        }
        if (*(u32 *)(p2 + 0x128) & 0x810000) {
            r2 = 0;
        }
        if (*(u32 *)(p1 + 0x124) & 0x80000) {
            r1 = 0;
        }
        if (*(u32 *)(p2 + 0x124) & 0x80000) {
            r2 = 0;
        }
        v[0] = 0.5f * (*(f32 *)(p1 + 0x17C) - *(f32 *)(p2 + 0x17C)) + *(f32 *)(p2 + 0x17C);
        v[1] = 0.5f * (*(f32 *)(p1 + 0x180) - *(f32 *)(p2 + 0x180)) + *(f32 *)(p2 + 0x180);
        v[2] = 0.5f * (*(f32 *)(p1 + 0x184) - *(f32 *)(p2 + 0x184)) + *(f32 *)(p2 + 0x184);
        fn_800498EC((s32)o, *(s32 **)(o + 0x14), v);
        if (r1 != 0 && r2 != 0) {
            u8 *t;
            *(u32 *)o |= 0x10;
            *(u32 *)o |= 0x60000;
            t = *(u8 **)(*(u8 **)(o + 0x48) + 0x3C);
            *(u32 *)(t + 0x140) &= ~1;
            t = *(u8 **)(*(u8 **)(o + 0x48) + 0x3C);
            *(u32 *)t |= 1;
            fn_8008F5E8(0x300, 0x406, 0x7F00, 0);
        }
    }
    {
        f32 v[3];
        v[2] = *(f32 *)(o + 0xA8);
        v[0] = *(f32 *)(o + 0x88);
        v[1] = lbl_8020085C;
        fn_800474AC(v, (f32 *)(o + 0x68), 0);
    }
}

void fn_80047FB8(s32 *p, s32 arg1) {
    u32 flags = p[0];
    if (flags & 0x20) {
        return;
    }
    if (p[23] >= 0x7D0) {
        return;
    }
    if (!(flags & 0x2000)) {
        p[23] = p[23] + arg1;
    }
    if (p[23] >= 0x7D0) {
        p[0] |= 0x20;
    }
}

s32 fn_80047FFC(void) {
    s32 *p = *(s32 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
    s32 f;
    if (p == NULL) {
        return 0;
    }
    f = *p;
    if (!(f & 0x20)) {
        return 0;
    }
    if (f & 0x10) {
        if (f & 0x20000) {
            return 1;
        }
        return 0;
    }
    return 1;
}

void fn_80048058(void) {

}

s32 fn_8004805C(Fn48764Ctx *arg0, s32 arg1) {
    extern void __assert(void *, s32, void *);
    extern char lbl_801FE128, lbl_801FE130;
    extern char *lbl_801FF54C;
    extern f32 lbl_80200858;
    f32 buf[16];
    char *o;
    s32 flags;
    s32 ok;
    s32 var_r31;

    var_r31 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->ents[arg1].obj) != NULL) {
        if (o == NULL) {
            __assert(&lbl_801FE128, 0x232, &lbl_801FE130);
        }
        flags = *(s32 *)(o + 0x14);
        ok = 0;
        if (!(flags & 0x800000) && (flags & 0x40)) {
            ok = 1;
        }
        if (ok != 0) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    {
        char *p = arg0->ents[arg1].obj + 0x44;
        PSMTXConcat(lbl_801FF54C + 0x54, p, &buf[3]);
    }
    if (buf[14] >= lbl_80200858) {
        var_r31 = 1;
    }
    if (var_r31 != 0) {
        *(u32 *)arg0 |= 2;
    } else {
        *(u32 *)arg0 &= ~2;
    }
    return var_r31;
}

s32 fn_80048168(Fn48764Ctx *arg0, s32 arg1) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *lbl_801FF54C;
    extern f32 lbl_80200858;
    f32 buf[16];
    s32 var_r30;
    EObj *o;
    char *p;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    p = arg0->ents[arg1].obj + 0x44;
    PSMTXConcat(lbl_801FF54C + 0x54, p, &buf[3]);
    if (buf[14] >= lbl_80200858) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 fn_80048284(Fn48764Ctx *arg0, s32 arg1, s32 arg2) {
    extern void __assert(void *, s32, void *);
    extern char lbl_801FE128, lbl_801FE130;
    extern char *lbl_801FF54C;
    extern s32 lbl_801FF548;
    extern f32 lbl_80200858;
    extern f32 lbl_80200894;
    extern s32 fn_80006BA0(void *);
    extern f32 PSVECMag(void *);
    f32 buf[16];
    f32 c[3];
    f32 pad[9];
    s32 flags;
    s32 ok;
    char *o;
    s32 var_r30;
    f32 *src;
    f32 len;
    s16 d;
    s32 m;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = arg0->ents[arg1].obj) != NULL) {
        if (o == NULL) {
            __assert(&lbl_801FE128, 0x232, &lbl_801FE130);
        }
        flags = *(s32 *)(o + 0x14);
        ok = 0;
        if (!(flags & 0x800000) && (flags & 0x40)) {
            ok = 1;
        }
        if (ok != 0) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    PSMTXConcat(lbl_801FF54C + 0x54, arg0->ents[arg1].obj + 0x44, &buf[3]);
    if (buf[14] >= lbl_80200858) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        src = (f32 *)(arg0->ents[arg1].obj + 0x44);
        buf[0] = src[3];
        buf[1] = src[7];
        buf[2] = src[11];
        if (lbl_80200858 == buf[0] && lbl_80200858 == buf[1] && lbl_80200858 == buf[2]) {
            return var_r30;
        }
        c[0] = *(f32 *)((char *)fn_80047480() + 0xC);
        c[1] = lbl_80200858;
        c[2] = *(f32 *)((char *)fn_80047480() + 0x2C);
        buf[0] -= c[0];
        buf[1] -= c[1];
        buf[2] -= c[2];
        len = PSVECMag(buf);
        if (lbl_80200858 != len) {
            len = lbl_80200894 / len;
            buf[0] *= len;
            buf[1] *= len;
            buf[2] *= len;
        }
        d = (s16)(-fn_80006BA0(buf) + 0x4000) - lbl_801FF548;
        m = d >> 31;
        if ((m ^ d) - m < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        *(u32 *)arg0 |= 2;
    } else {
        *(u32 *)arg0 &= ~2;
    }
    return var_r30;
}

s32 fn_800484EC(Fn48764Ctx *arg0, s32 arg1, s32 arg2) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *lbl_801FF54C;
    extern s32 lbl_801FF548;
    extern f32 lbl_80200858;
    extern f32 lbl_80200894;
    extern s32 fn_80006BA0(void *);
    extern f32 PSVECMag(void *);
    struct { f32 v[3]; f32 vec[3]; f32 m[12]; } L;
    f32 pad[11];
    EObj *o;
    s32 var_r30;
    f32 len;
    s16 d;
    u8 **pp;

    var_r30 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    PSMTXConcat(lbl_801FF54C + 0x54, arg0->ents[arg1].obj + 0x44, L.m);
    if (L.m[11] >= lbl_80200858) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        f32 *src = (f32 *)(arg0->ents[arg1].obj + 0x44);
        L.vec[0] = src[3];
        L.vec[1] = src[7];
        L.vec[2] = src[11];
        if (lbl_80200858 == L.vec[0] && lbl_80200858 == L.vec[1] && lbl_80200858 == L.vec[2]) {
            return var_r30;
        }
        pp = (u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
        L.v[0] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0xC);
        L.v[1] = lbl_80200858;
        L.v[2] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0x2C);
        L.vec[0] -= L.v[0];
        L.vec[1] -= L.v[1];
        L.vec[2] -= L.v[2];
        len = PSVECMag(L.vec);
        if (lbl_80200858 != len) {
            len = lbl_80200894 / len;
            L.vec[0] *= len;
            L.vec[1] *= len;
            L.vec[2] *= len;
        }
        d = (s16)(-fn_80006BA0(L.vec) + 0x4000) - lbl_801FF548;
        if ((d >> 31 ^ d) - (d >> 31) < arg2) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 fn_80048764(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern s32 lbl_801FF548;
    s32 var_r30 = 0;
    EObj *o;
    s32 pad[1];
    s32 d;
    s32 m;

    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    d = (((((arg2 + 0x4000) << 16) >> 16) - lbl_801FF548) << 16) >> 16;
    m = d >> 31;
    if (((d ^ m) - m) < arg3) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
    }
    return var_r30;
}

s32 fn_8004886C(Fn48764Ctx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern char *lbl_801FF54C;
    extern s32 lbl_801FF548;
    extern f32 lbl_801FF550;
    extern f32 lbl_80200858;
    extern f32 lbl_80200894;
    extern f32 lbl_80200898;
    extern s32 fn_80006BA0(f32 *);
    extern f32 PSVECMag(void *);
    struct { f32 v[3]; f32 vec[3]; f32 gap; f32 m[12]; } L;
    f32 pad[20];
    EObj *o;
    s32 var_r30;
    s32 var_r29;
    f32 len;
    s32 d;
    u8 **pp;

    var_r30 = 0;
    var_r29 = 0;
    if (arg1 < 0) {
        return 0;
    }
    if ((o = (EObj *)arg0->ents[arg1].obj) != NULL) {
        if (eobj_check2(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
    PSMTXConcat(lbl_801FF54C + 0x54, arg0->ents[arg1].obj + 0x44, L.m);
    if (L.m[11] >= 0.0f) {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        if (arg3 & 0x10) {
            f32 *src = (f32 *)(arg0->ents[arg1].obj + 0x44);
            L.vec[0] = src[3];
            L.vec[1] = src[7];
            L.vec[2] = src[11];
            if (0.0f == L.vec[0] && 0.0f == L.vec[1] && 0.0f == L.vec[2]) {
                return 0;
            }
            pp = (u8 **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x2C);
            L.v[0] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0xC);
            L.v[1] = 0.0f;
            L.v[2] = *(f32 *)((u8 *)cam_pos_slot(pp) + 0x2C);
            L.vec[0] -= L.v[0];
            L.vec[1] -= L.v[1];
            L.vec[2] -= L.v[2];
            len = PSVECMag((f32 *)&L + 3);
            if (0.0f != len) {
                len = lbl_80200894 / len;
                L.vec[0] *= len;
                L.vec[1] *= len;
                L.vec[2] *= len;
            }
            d = ((-fn_80006BA0(L.vec) + 0x4000) << 16) >> 16;
        } else {
            L.vec[0] = *(f32 *)(arg0->ents[arg1].obj + 0x4C);
            L.vec[1] = *(f32 *)(arg0->ents[arg1].obj + 0x5C);
            L.vec[2] = *(f32 *)(arg0->ents[arg1].obj + 0x6C);
            d = ((-fn_80006BA0(L.vec) - 0x4000) << 16) >> 16;
        }
        d = ((d - lbl_801FF548) << 16) >> 16;
        if (((d ^ (d >> 31)) - (d >> 31)) < arg2) {
            var_r29 = 1;
        }
        if (!(arg3 & 1) && L.m[11] < lbl_801FF550 - lbl_80200898) {
            var_r29 = 0;
        }
    }
    if (var_r30 != 0 || var_r29 != 0) {
        HSD_JObjSetFlagsAll(arg0->ents[arg1].obj, 0x10);
        if (!(arg3 & 1)) {
            *(u32 *)((u8 *)arg0->ents + arg1 * 0xB4) |= 0x10000;
        }
    } else {
        HSD_JObjClearFlagsAll(arg0->ents[arg1].obj, 0x10);
        if (!(arg3 & 1)) {
            *(u32 *)((u8 *)arg0->ents + arg1 * 0xB4) |= 0x20000;
        }
    }
    return var_r29;
}

void fn_80048BA8(void *arg0) {
    s32 i;
    u8 *p = 0;
    for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x38); i++) {
        p += 16;
    }
    p = 0;
    for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x40); i++) {
        p += 0x34;
    }
}
