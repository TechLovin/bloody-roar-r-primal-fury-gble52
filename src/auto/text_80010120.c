/* 0x80010120-0x80013358. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline void unlink_node(void **x) {
    void **p = (void **)x[2];
    void **n = (void **)x[3];
    p[2] = n;
    n[1] = p;
}

extern void PSMTXConcat(void *, void *, void *);

#define fn_80011B38_upd(o, s, m) do { \
    if (*(u32 *)(s) & 8) { \
        char *q = *(char **)((s) + 0xA4); \
        PSMTXConcat(q + 0x9C, q + 0xCC, (m) + 0x44); \
    } \
    if (*(char **)((m) + 0xC) != 0) { \
        PSMTXConcat(*(char **)((m) + 0xC) + 0x44, (m) + 0x44, (m) + 0x44); \
    } else if (*(void **)((o) + 0xFC) != 0) { \
        PSMTXConcat(*(void **)((o) + 0xFC), (m) + 0x44, (m) + 0x44); \
    } \
    *(u32 *)(s) |= 0x1D0; \
} while (0)

extern void fn_80010A64(void *, void *, void *);
extern void PSMTXConcat(void *, void *, void *);
typedef struct F123F { u32 w; } F123F;
typedef struct F123S { F123F fl; u8 pad[0xA0]; u8 *unkA4; u8 *unkA8; } F123S;

#define F123_tail(o) do { \
    u8 *p; F123S *s; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    p = s->unkA8; \
        fn_80010A64(p, &s->fl.w, s->unkA4 + 0xCC); \
      if (s->fl.w & 8) { \
          u8 *q = s->unkA4; \
          PSMTXConcat(q + 0x9C, q + 0xCC, p + 0x44); \
      } \
      if (*(u8 **)(p + 0xC) != 0) { \
          PSMTXConcat(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
      } else if (*(u8 **)((o) + 0xFC) != 0) { \
          PSMTXConcat(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
      } \
      *(u32 *)s |= 0x1D0; \
  } while (0)

#define F123_tail2(o) do { \
    F123S *s; u8 *p; \
    **(u32 **)((o) + 0x38) &= ~0x1D0; \
    s = *(F123S **)((o) + 0x38); \
    p = s->unkA8; \
    fn_80010A64(p, &s->fl, s->unkA4 + 0xCC); \
    if (s->fl.w & 8) { \
        u8 *q = s->unkA4; \
        PSMTXConcat(q + 0x9C, q + 0xCC, p + 0x44); \
    } \
    if (*(u8 **)(p + 0xC) != 0) { \
        PSMTXConcat(*(u8 **)(p + 0xC) + 0x44, p + 0x44, p + 0x44); \
    } else if (*(u8 **)((o) + 0xFC) != 0) { \
        PSMTXConcat(*(u8 **)((o) + 0xFC), p + 0x44, p + 0x44); \
    } \
    *(u32 *)s |= 0x1D0; \
} while (0)

typedef struct { f32 x, y, z; } V3_8001295C;
typedef struct { f32 x, y, z, w; } V4_8001295C;
extern f32 *lbl_801FF46C;
extern void *fn_8000F478(s32, s32);
typedef struct { s16 f0; s32 f4; void *f8; void *fC; } L440;
extern L440 lbl_801AA440;
extern void HSD_JObjWalkTree(void *, void *, int);
typedef struct Ent12 {
    char pad0[0xB0];
    void *obj;
} Ent12;
extern char lbl_801A8760[];
extern int fn_80007870();
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern char lbl_801FD918, lbl_801FD920;
extern void HSD_JObjSetupMatrixSub(void *);
extern void HSD_JObjSetMtxDirtySub(void *);
extern void HSD_JObjSetFlags(void *, int);
extern void HSD_JObjClearFlags(void *, int);
extern void HSD_JObjAnimAll(void *);
extern void fn_80149CB0(void *);

struct O10BAC;
void fn_80010BAC(struct O10BAC *);
typedef struct V10BAC { f32 x, y, z; } V10BAC;
typedef struct B10BAC { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V10BAC *m74; } B10BAC;
typedef struct T10BAC { u8 pad0[0x9C]; u8 m9C[0x30]; u8 mCC[0x30]; u32 mFC; } T10BAC;
typedef struct S10BAC2 { u32 flags; V10BAC m4; u8 pad10[4]; V10BAC m14; u8 pad20[4]; u8 m24[0x10]; V10BAC m34; u8 pad40[0x34]; u8 m74[0x30]; T10BAC *mA4; } S10BAC2;

#define CHK10BAC(o, r) do { \
    if ((o) != NULL) { \
        if ((o) == NULL) { \
            __assert(&lbl_801FD918, 0x232, &lbl_801FD920); \
        } \
        r = 0; \
        if (!((o)->flags & 0x800000) && ((o)->flags & 0x40)) { \
            r = 1; \
        } \
        if (r) { \
            HSD_JObjSetupMatrixSub(o); \
        } \
    } \
} while (0)

#define HAS10BAC(r, p) (r = 0, ((p) != NULL && (p)->m74 != NULL) ? (r = 1) : 0, r ? (p)->m74 : NULL)

typedef struct O10BAC { u8 pad0[0xC]; B10BAC *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; V10BAC m1C; u8 pad28[4]; V10BAC m2C; V10BAC m38; u8 m44[0x30]; V10BAC *m74; u8 pad78[4]; struct { u8 pad[0x18]; B10BAC *f18; } *m7C; u8 pad80[4]; S10BAC2 *m84; } O10BAC;
extern s32 lbl_801FF4D0, lbl_801FF4D4, lbl_801FF4DC, lbl_801FF4E0;
extern void *lbl_801FF4D8;
extern void *lbl_801FF4E4;
extern void PSMTXCopy(void *, void *);
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
typedef struct ENode { struct ENode *prev; struct ENode *next; } ENode;

static inline s32 eobj_check(EObj *o) {
    s32 r;
    if (o == NULL) {
        __assert(&lbl_801FD918, 0x232, &lbl_801FD920);
    }
    r = 0;
    if (!(o->f14 & 0x800000) && (o->f14 & 0x40)) {
        r = 1;
    }
    return r;
}

s32 fn_80006854(f32 x, f32 y);
extern f32 *lbl_801FF46C;
void fn_80006DDC(f32 *arg0, f32 *arg1);
extern f32 *lbl_801FF46C;
void fn_800077F8();
int fn_80007870();
extern void fn_800077F8(void *, s32);
void *fn_8000F478(s32 arg0, s32 flags);
void fn_80010120(void) {
    lbl_801AA440.f0 = 0;
    lbl_801AA440.f4 = 1;
    lbl_801AA440.f8 = &lbl_801AA440.f4;
    lbl_801AA440.fC = &lbl_801AA440.f4;
}

s32 fn_80010144(void) {
    return lbl_801AA440.f0;
}

u32 fn_80010160(s32 arg0) {
    s32 i;
    u32 *n;
    u32 v;
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= lbl_801AA440.f0) {
        return 0;
    }
    n = lbl_801AA440.fC;
    i = 0;
    while ((v = *n) != 1) {
        if (i == arg0) {
            return v;
        }
        n = *(u32 **)(n + 2);
        i++;
    }
    return 0;
}

void *fn_800101C0(s32 arg0) {
    u32 *n;
    if (arg0 != 0) {
        return &lbl_801AA440;
    }
    n = lbl_801AA440.fC;
    while (*n != 1) {
        n = *(u32 **)(n + 2);
    }
    return n;
}

s32 fn_800101EC(u32 **arg0) {
    u32 *p = *arg0;
    s32 i = 0;
    while (*p != 0) {
        p++;
        i++;
    }
    return i;
}

extern s32 HSD_JObjLoadJoint(s32);
extern void fn_800112E8(void *, s32);

struct EOwner;
void fn_800114F0(struct EOwner *, s32);
void *fn_80010210(void *arg0, s32 arg1, s32 arg2) {
    L440 *g = &lbl_801AA440;
    s32 *owner;
    s32 *o;
    s32 *n;
    s32 cnt;
    s32 hash;
    s32 v0;
    s32 v1;
    u32 tbl;
    u32 *list;
    s16 *a;
    s16 *b;
    s32 sz;
    s32 pad[8];

    pad[0] = 0;
    owner = fn_8000F478((s32)arg0, arg2 | 1);
    if (owner == NULL) {
        return NULL;
    }
    cnt = 0;
    list = *(u32 **)owner[10];
    {
        u32 *p = list;
        while (*p != 0) {
            p++;
            cnt++;
        }
    }
    if (arg1 >= cnt) {
        return NULL;
    }
    hash = HSD_JObjLoadJoint(*(s32 *)list[arg1]);
    tbl = owner[11];
    a = NULL;
    b = NULL;
    v0 = -1;
    v1 = -1;
    sz = 0;
    if (tbl != 0) {
        s32 *e = *(s32 **)(tbl + arg1 * 4);
        a = (s16 *)e[0];
        b = (s16 *)e[1];
    }
    if (a != NULL) {
        v0 = *a;
    }
    if (v0 > 0) {
        sz = v0;
    }
    if (b != NULL) {
        v1 = *b;
    }
    if (v1 > sz) {
        sz = v1;
    }
    o = (s32 *)fn_80007870(lbl_801A8760, sz * 0xB4 + 0x120);
    if (o == NULL) {
        return NULL;
    }
    g->f0 += 1;
    n = (s32 *)g->f8;
    ((s32 *)n[2])[1] = (s32)(o + 1);
    o[1] = (s32)o;
    o[2] = (s32)n;
    o[3] = n[2];
    n[2] = (s32)(o + 1);
    o[4] = 1;
    o[5] = (s32)(o + 4);
    o[6] = (s32)(o + 4);
    o[9] = (s32)a;
    o[10] = (s32)b;
    o[0] = 0;
    o[7] = (s32)owner;
    o[8] = list[arg1];
    o[11] = 0;
    o[12] = hash;
    o[13] = sz;
    o[64] = 0;
    o[65] = 0;
    o[66] = 0;
    o[68] = 0;
    o[70] = -1;
    o[69] = 0;
    o[71] = -1;
    PSMTXIdentity(o + 15);
    PSMTXIdentity(o + 27);
    PSMTXIdentity(o + 39);
    PSMTXIdentity(o + 51);
    o[63] = 0;
    if (sz != 0) {
        o[14] = (s32)(o + 72);
        fn_800112E8(o, 0);
        fn_800114F0((struct EOwner *)o, 0);
    } else {
        o[14] = 0;
    }
    return o;
}

void fn_800114F0(EOwner *, s32);
void fn_8001AD14(u8 *);
void fn_8001040C(void *arg0) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, void *);
    extern void HSD_JObjRemoveAll(s32);
    void **p = (void **)arg0;
    void **temp_r5;
    void **temp_r6;
    fn_800114F0(arg0, 1);
    fn_8001AD14(arg0);
    if (p[0x2C / 4] != 0) {
        HSD_GObjFree(p[0x2C / 4]);
    } else {
        HSD_JObjRemoveAll((s32)p[0x30 / 4]);
    }
    lbl_801AA440.f0 -= 1;
    temp_r6 = (void **)p[2];
    temp_r5 = (void **)p[3];
    temp_r6[2] = temp_r5;
    temp_r5[1] = temp_r6;
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_80010494(u32 arg0) {
    extern void fn_800114F0(void *, int);
    extern void fn_8001AD14(void *);
    extern void HSD_GObjFree(void *);
    extern void HSD_JObjRemoveAll(void *);
    extern void fn_800077F8(void *, void *);
    void **node;
    void **it;
    void **a;
    s16 *cnt = &lbl_801AA440.f0;
    if ((a = (void **)arg0) != NULL) {
        if (*(u32 *)a & 0x10000) {
            it = (void **)a[6];
            while ((node = (void **)*it) != (void **)1) {
                fn_800114F0(node, 1);
                fn_8001AD14(node);
                if (node[0x2c / 4] != NULL) {
                    HSD_GObjFree(node[0x2c / 4]);
                } else {
                    HSD_JObjRemoveAll(node[0x30 / 4]);
                }
                (*cnt)--;
                unlink_node(node);
                fn_800077F8(lbl_801A8760, node);
                it = (void **)it[2];
            }
        }
        fn_800114F0(a, 1);
        fn_8001AD14(a);
        if (a[0x2c / 4] != NULL) {
            HSD_GObjFree(a[0x2c / 4]);
        } else {
            HSD_JObjRemoveAll(a[0x30 / 4]);
        }
        (*cnt)--;
        unlink_node(a);
        fn_800077F8(lbl_801A8760, a);
    }
}

#pragma push
#pragma dont_inline on
void fn_800105A8(void) {
    u32 *p;
    u32 *o;
    u32 *n;
    s32 i;
    u32 *v;
    u32 t;
    for (;;) {
        if (lbl_801AA440.f0 <= 0) {
            v = NULL;
        } else {
            n = lbl_801AA440.fC;
            i = 0;
            while ((v = (u32 *)*n) != (u32 *)1) {
                if (i == 0) {
                    goto found;
                }
                n = *(u32 **)(n + 2);
                i++;
            }
            v = NULL;
        }
    found:
        o = v;
        if (v == NULL) {
            break;
        }
        if (o == NULL) {
            continue;
        }
        if (o[0] & 0x10000) {
            p = (u32 *)o[0x18 / 4];
            while ((t = *p) != 1) {
                fn_8001040C((void *)t);
                p = *(u32 **)(p + 2);
            }
        }
        fn_8001040C(o);
    }
}
#pragma pop

void *fn_80010210(void *, s32, s32);
s32 fn_8001066C(s32 *arg0, s32 arg1) {
    s32 pad[2];
    s32 count = 0;
    s32 i = 0;
    s32 *p = (s32 *)arg0[7];
    arg0[0] |= 0x10000;
    while (i < arg1) {
        s32 *n = fn_80010210(p + 5, 0, *p);
        s32 *h = (s32 *)arg0[5];
        count++;
        i++;
        ((s32 *)h[2])[1] = (s32)(n + 4);
        n[4] = (s32)n;
        n[5] = (s32)h;
        n[6] = h[2];
        h[2] = (s32)(n + 4);
    }
    return count;
}

s32 *fn_80010700(s32 *arg0, s32 arg1) {
    s32 *p;
    s32 i = 1;
    u32 t;
    if (arg1 == 0) {
        if (!(*arg0 & 0x20000)) {
            return arg0;
        }
    }
    p = (s32 *)arg0[6];
    while ((t = p[0]) != 1) {
        arg0 = (s32 *)t;
        if (arg1 < 0) {
            if (!(*arg0 & 0x20000)) {
                return arg0;
            }
        } else if (i == arg1) {
            return (*arg0 & 0x20000) ? NULL : arg0;
        }
        p = (s32 *)p[2];
        i++;
    }
    return NULL;
}

void fn_80010778(void *arg0, void *arg1, void *arg2, void *arg3, u32 unused) {
    f32 *m = arg0, *v = arg1, *scale = arg2, *pos = arg3;
    extern f32 *lbl_801FF46C;
    extern f32 lbl_80200250, lbl_80200268, lbl_8020026C;
    extern f64 lbl_80200258, lbl_80200260;
    extern void PSMTXConcat(void *, void *, void *);
    f32 buf[9];
    volatile f32 y;
    f32 d = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    f32 a, b, k, e, t, s, c;
    s32 i;
    if (d > lbl_80200250) {
        f64 r = __frsqrte(d);
        r = lbl_80200258 * r * -(((f64) d * (r * r)) - lbl_80200260);
        r = lbl_80200258 * r * -(((f64) d * (r * r)) - lbl_80200260);
        r = lbl_80200258 * r * -(((f64) d * (r * r)) - lbl_80200260);
        y = (f32) ((f64) d * r);
        d = y;
    }
    k = lbl_80200268 / d;
    m[0] = v[0] * k;
    m[4] = v[1] * k;
    m[8] = v[2] * k;
    a = m[4] * m[4];
    b = m[8] * m[8];
    e = a + b;
    if (lbl_80200250 != e) {
        m[1] = -m[4];
        t = (lbl_80200268 - m[0]) / e;
        m[5] = b * t + m[0];
        m[9] = t * (-m[8] * m[4]);
        m[2] = -m[8];
        m[6] = t * (-m[8] * m[4]);
        m[10] = a * t + m[0];
        if (lbl_80200250 != v[3]) {
            i = ((s32) (lbl_8020026C * v[3]) + 2) >> 2;
            s = *(f32 *)((char *)lbl_801FF46C + ((i * 4) & 0xFFFC));
            c = *(f32 *)((char *)lbl_801FF46C + (((i + 0x1000) * 4) & 0xFFFC));
            buf[0] = lbl_80200268;
            buf[1] = lbl_80200250;
            buf[2] = lbl_80200250;
            buf[3] = lbl_80200250;
            buf[4] = c;
            buf[5] = -s;
            buf[6] = lbl_80200250;
            buf[7] = s;
            buf[8] = c;
            PSMTXConcat(m, buf, m);
        }
    } else {
        i = ((s32) (lbl_8020026C * v[3]) + 2) >> 2;
        s = *(f32 *)((char *)lbl_801FF46C + ((i * 4) & 0xFFFC));
        c = *(f32 *)((char *)lbl_801FF46C + (((i + 0x1000) * 4) & 0xFFFC));
        m[1] = lbl_80200250;
        m[2] = lbl_80200250;
        m[5] = c;
        m[6] = -s;
        m[9] = s;
        m[10] = c;
    }
    if (scale != 0) {
        m[0] = m[0] * scale[0];
        m[4] = m[4] * scale[0];
        m[8] = m[8] * scale[0];
        m[1] = m[1] * scale[1];
        m[5] = m[5] * scale[1];
        m[9] = m[9] * scale[1];
        m[2] = m[2] * scale[2];
        m[6] = m[6] * scale[2];
        m[10] = m[10] * scale[2];
    }
    m[3] = pos[0];
    m[7] = pos[1];
    m[11] = pos[2];
}

extern void fn_80010778(void *, void *, void *, void *, u32);
extern void HSD_MtxSRT(void *, void *, void *, void *, u32);
void fn_80010A64(void *a0, void *a1, void *a2) {
    u8 *arg0 = a0;
    u8 *arg1 = a1;
    if (!(*(u32 *)arg1 & 2)) {
        if (!(*(u32 *)arg1 & 4)) {
            fn_80006DDC((f32 *)(arg1 + 0x34), (f32 *)(arg1 + 0x24));
        }
        *(f32 *)(arg0 + 0x1C) = *(f32 *)(arg1 + 0x34);
        *(f32 *)(arg0 + 0x20) = *(f32 *)(arg1 + 0x38);
        *(f32 *)(arg0 + 0x24) = *(f32 *)(arg1 + 0x3C);
        *(f32 *)(arg0 + 0x2C) = *(f32 *)(arg1 + 0x14);
        *(f32 *)(arg0 + 0x30) = *(f32 *)(arg1 + 0x18);
        *(f32 *)(arg0 + 0x34) = *(f32 *)(arg1 + 0x1C);
        *(f32 *)(arg0 + 0x38) = *(f32 *)(arg1 + 0x4);
        *(f32 *)(arg0 + 0x3C) = *(f32 *)(arg1 + 0x8);
        *(f32 *)(arg0 + 0x40) = *(f32 *)(arg1 + 0xC);
    }
    if (!(*(u32 *)arg1 & 6)) {
        u8 *o = *(u8 **)(arg0 + 0xC);
        fn_80010778(a2, arg1 + 0x24, arg0 + 0x2C, arg0 + 0x38, (o != 0 && *(u32 *)(o + 0x74) != 0) ? *(u32 *)(o + 0x74) : 0);
        return;
    }
    {
        u8 *o = *(u8 **)(arg0 + 0xC);
        HSD_MtxSRT(a2, arg0 + 0x2C, arg0 + 0x1C, arg0 + 0x38, (o != 0 && *(u32 *)(o + 0x74) != 0) ? *(u32 *)(o + 0x74) : 0);
    }
}

void fn_80010BAC(O10BAC *self) {
    extern void fn_80006DDC(void *, void *);
    extern void fn_80010778(void *, void *, void *, void *, void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXMultVec(void *, void *, void *);
    extern void HSD_MtxSRT(void *, void *, void *, void *, void *);
    extern void HSD_MtxSRTQuat(void *, void *, void *, void *, void *);
    extern void *HSD_VecAlloc(void);
    extern void HSD_VecFree(s32);
    int r;
    B10BAC *par;
    S10BAC2 *s;
    void *dst;
    f32 sp[3];
    par = self->parent;
    CHK10BAC(par, r);
    if (self->flags & 0x8000) {
        s = self->m84;
        if (!(self->flags & 0x1000000) && self->parent != NULL && self->parent->m74 != NULL) {
            if (self->m74 == NULL) self->m74 = HSD_VecAlloc();
            *self->m74 = *self->parent->m74;
        } else if (self->m74 != NULL) {
            HSD_VecFree((s32)self->m74);
            self->m74 = NULL;
        }
        s->flags &= ~0x10;
        if (s->flags & 8) {
            dst = (u8 *)s->mA4 + 0xCC;
            if (!(s->flags & 2)) {
                if (!(s->flags & 4)) fn_80006DDC(&s->m34, s->m24);
                self->m1C = s->m34;
                self->m2C = s->m14;
                self->m38 = s->m4;
            }
            if (!(s->flags & 6)) {
                fn_80010778(dst, s->m24, &self->m2C, &self->m38, HAS10BAC(r, self->parent));
            } else {
                HSD_MtxSRT(dst, &self->m2C, &self->m1C, &self->m38, HAS10BAC(r, self->parent));
            }
            PSMTXConcat(s->mA4->m9C, s->mA4->mCC, self->m44);
        } else {
            if (!(s->flags & 2)) {
                if (!(s->flags & 4)) fn_80006DDC(&s->m34, s->m24);
                self->m1C = s->m34;
                self->m2C = s->m14;
                self->m38 = s->m4;
            }
            if (!(s->flags & 6)) {
                fn_80010778(self->m44, s->m24, &self->m2C, &self->m38, HAS10BAC(r, self->parent));
            } else {
                HSD_MtxSRT(self->m44, &self->m2C, &self->m1C, &self->m38, HAS10BAC(r, self->parent));
            }
        }
        if (!(s->flags & 2) && (s->flags & 0x20)) {
            PSMTXConcat(s->m74, self->m44, self->m44);
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->m44, self->m44, self->m44);
        } else if (s->mA4->mFC != 0) {
            PSMTXConcat((void *)s->mA4->mFC, self->m44, self->m44);
        }
        if ((s->flags & 2) && self->m7C != NULL && (par = self->m7C->f18) != NULL) {
            CHK10BAC(par, r);
            PSMTXMultVec(par->m44, &self->m38, sp);
            *(f32 *)((u8 *)self + 0x50) = sp[0];
            *(f32 *)((u8 *)self + 0x60) = sp[1];
            *(f32 *)((u8 *)self + 0x70) = sp[2];
        }
    } else {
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
            HSD_MtxSRTQuat(self->m44, &self->m2C, &self->m1C, &self->m38, HAS10BAC(r, self->parent));
        } else {
            HSD_MtxSRT(self->m44, &self->m2C, &self->m1C, &self->m38, HAS10BAC(r, self->parent));
        }
        if (self->parent != NULL) {
            PSMTXConcat(self->parent->m44, self->m44, self->m44);
        }
        if (self->m7C != NULL && (par = self->m7C->f18) != NULL) {
            CHK10BAC(par, r);
            PSMTXMultVec(par->m44, &self->m38, sp);
            *(f32 *)((u8 *)self + 0x50) = sp[0];
            *(f32 *)((u8 *)self + 0x60) = sp[1];
            *(f32 *)((u8 *)self + 0x70) = sp[2];
        }
    }
}

void fn_80011238(EObj *o) {
    ENode *n;
    ENode *first;
    s32 ok;
    s32 pad[2];
    HSD_JObjClearFlags(o, 0x600000);
    if (lbl_801FF4D4 == lbl_801FF4D0) {
        lbl_801FF4D8 = o;
    }
    lbl_801FF4D0++;
    if (o->f14 & 0x4020) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        first = o->f18;
        if (first != NULL) {
            n = first;
            while (n != NULL) {
                if (lbl_801FF4E0 == lbl_801FF4DC) {
                    lbl_801FF4E4 = n;
                }
                lbl_801FF4DC++;
                n = n->next;
            }
        }
    }
}

extern void fn_80013F24();
void fn_800112E8(void *a0, s32 unused) {
    char *arg0 = a0;
    s32 j;
    s32 i;
    for (i = 0, j = 0; i < *(s32 *)(arg0 + 0x34); i++) {
        char *p;
        fn_80013F24(*(char **)(arg0 + 0x38) + i * 0xB4, 0);
        lbl_801FF4D4 = *(s16 *)(*(char **)(arg0 + 0x24) + j + 2);
        lbl_801FF4E0 = *(s16 *)(*(char **)(arg0 + 0x28) + j + 2);
        if (i >= **(s16 **)(arg0 + 0x24)) lbl_801FF4D4 = -1;
        if (i >= **(s16 **)(arg0 + 0x28)) lbl_801FF4E0 = -1;
        *(char **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xA4) = arg0;
        if (lbl_801FF4D4 >= 0 || lbl_801FF4E0 >= 0) {
            lbl_801FF4D0 = 0;
            lbl_801FF4DC = 0;
            lbl_801FF4D8 = 0;
            lbl_801FF4E4 = 0;
            HSD_JObjWalkTree(*(void **)(arg0 + 0x30), fn_80011238, 0);
            *(void **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xA8) = lbl_801FF4D8;
            *(void **)(*(char **)(arg0 + 0x38) + i * 0xB4 + 0xB0) = lbl_801FF4E4;
            if (lbl_801FF4D4 >= 0) {
                p = *(char **)((char *)lbl_801FF4D8 + 0x84);
                if (0.0f == *(f32 *)(p + 0x20) && 0.0f == *(f32 *)(p + 0x24) && 0.0f == *(f32 *)(p + 0x28)
                    && 1.0f == *(f32 *)(p + 0x2C) && 1.0f == *(f32 *)(p + 0x30) && 1.0f == *(f32 *)(p + 0x34)
                    && 1.0f == *(f32 *)(p + 0x14) && 1.0f == *(f32 *)(p + 0x18) && 1.0f == *(f32 *)(p + 0x1C)) {
                    PSMTXIdentity(*(char **)(arg0 + 0x38) + i * 0xB4 + 0x74);
                } else {
                    *(u32 *)(*(char **)(arg0 + 0x38) + i * 0xB4) |= 0x20;
                    HSD_MtxSRT(*(char **)(arg0 + 0x38) + i * 0xB4 + 0x74, p + 0x20, p + 0x14, p + 0x2C, 0);
                }
            }
        }
        j += 2;
    }
    *(u32 *)*(char **)(arg0 + 0x38) |= 8;
}

void fn_800114F0(EOwner *p, s32 mode) {
    u8 sp[0x30];
    s32 i;
    PSMTXIdentity(sp);
    for (i = 0; i < p->count; i++) {
        ESlot *s = (ESlot *)((char *)p->slots + i * 0xB4);
        EObj *o = s->obj;
        if (o != NULL) {
            switch (mode) {
            case 0:
                HSD_JObjSetFlags(o, 0x10000 - 0x8000);
                s->link = o->f84;
                o->f84 = s;
                o->vt->f40 = (void *)fn_80010BAC;
                break;
            case 1:
                HSD_JObjClearFlags(o, 0x10000 - 0x8000);
                o->f84 = s->link;
                break;
            case 2:
                s->flags |= 6;
                break;
            case 3:
                s->flags &= ~6;
                break;
            }
        }
    }
}

void fn_800115E8(EOwner *p, s32 arg1) {
    s32 off = 0;
    s32 i = 0;
    ESlot *s;
    EObj *o;
    for (; i < p->count; i++) {
        s = (ESlot *)((char *)p->slots + off);
        o = s->obj;
        if (o != NULL) {
            if (!(s->flags & 2) && (s->flags & 0x1C0)) {
                s->flags &= ~0x1C0;
                if (o != NULL) {
                    if (!eobj_check(o)) {
                        HSD_JObjSetMtxDirtySub(o);
                    }
                }
            }
        }
        off += 0xB4;
    }
    if (p->flags & 0x40) {
        HSD_JObjAnimAll(p->f30);
    } else {
        fn_80149CB0(p->f30);
    }
}

void fn_800116E4(EObj *o) {
    s32 pad[2];
    if (o != NULL) {
        if (eobj_check(o)) {
            HSD_JObjSetupMatrixSub(o);
        }
    }
}

void fn_80011750(EOwner *p) {
    s32 off, i;
    EObj *o;
    ESlot *s;
    fn_800115E8(p, 0);
    if (p->flags & 0x20) {
        HSD_JObjWalkTree(p->f30, fn_800116E4, 0);
    } else if (p->flags & 0x10) {
        i = 0;
        off = 0;
        for (; i < p->count; i++) {
            o = *(EObj **)((char *)p->slots + off + 0xA8);
            if (o != NULL) {
                if (o != NULL) {
                    if (eobj_check(o)) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
            }
            off += 0xB4;
        }
    }
    if (p->slots != NULL) {
        s = p->slots;
        if (*(void **)((char *)s + 0xA8) != NULL) {
            PSMTXCopy(*(char **)((char *)s + 0xA8) + 0x44, (char *)p + 0x6C);
        }
    }
}

void fn_80011864(EOwner *p) {
    s32 off, i;
    EObj *o;
    if (p->flags & 0x40) {
        HSD_JObjAnimAll(p->f30);
    } else {
        fn_80149CB0(p->f30);
    }
    i = 0;
    off = 0;
    for (; i < p->count; i++) {
        o = *(EObj **)((char *)p->slots + off + 0xA8);
        if (o != NULL) {
            if (!eobj_check(o)) {
                HSD_JObjSetMtxDirtySub(o);
            }
        }
        off += 0xB4;
    }
    HSD_JObjWalkTree(p->f30, fn_800116E4, 0);
    if (p->slots != NULL) {
        void *q = p->slots->obj;
        if (q != NULL) {
            PSMTXCopy((char *)q + 0x44, (char *)p + 0x6C);
        }
    }
}

void fn_80011974(void *a0, s32 arg1) {
    s32 pad[2];
    u8 *p = *(u8 **)((u8 *)a0 + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    u8 *o;
    int ok;
    if (arg1 == 0) {
        u8 *a2 = *(u8 **)(p + 0xA4) + 0xCC;
        if (!(*(u32 *)p & 2)) {
            if (!(*(u32 *)p & 4)) {
                fn_80006DDC((f32 *)(p + 0x34), (f32 *)(p + 0x24));
            }
            *(f32 *)(q + 0x1C) = *(f32 *)(p + 0x34);
            *(f32 *)(q + 0x20) = *(f32 *)(p + 0x38);
            *(f32 *)(q + 0x24) = *(f32 *)(p + 0x3C);
            *(f32 *)(q + 0x2C) = *(f32 *)(p + 0x14);
            *(f32 *)(q + 0x30) = *(f32 *)(p + 0x18);
            *(f32 *)(q + 0x34) = *(f32 *)(p + 0x1C);
            *(f32 *)(q + 0x38) = *(f32 *)(p + 0x4);
            *(f32 *)(q + 0x3C) = *(f32 *)(p + 0x8);
            *(f32 *)(q + 0x40) = *(f32 *)(p + 0xC);
        }
        if (!(*(u32 *)p & 6)) {
            o = *(u8 **)(q + 0xC);
            ok = 0;
            if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
            fn_80010778(a2, p + 0x24, q + 0x2C, q + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
        } else {
            o = *(u8 **)(q + 0xC);
            ok = 0;
            if (o != 0 && *(u32 *)(o + 0x74) != 0) ok = 1;
            HSD_MtxSRT(a2, q + 0x2C, q + 0x1C, q + 0x38, ok ? *(u32 *)(o + 0x74) : 0);
        }
    }
    if (*(u32 *)p & 8) {
        u8 *r = *(u8 **)(p + 0xA4);
        PSMTXConcat(r + 0x9C, r + 0xCC, q + 0x44);
    }
    if (*(u8 **)(q + 0xC) != NULL) {
        PSMTXConcat(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
    } else if (*(void **)((u8 *)a0 + 0xFC) != NULL) {
        PSMTXConcat(*(void **)((u8 *)a0 + 0xFC), q + 0x44, q + 0x44);
    }
    *(u32 *)p |= 0x1D0;
}

extern f32 lbl_80200250;
extern f32 lbl_80200268;

static inline void slot_concat(char *o, char *s, char *m) {
    if (*(u32 *)s & 8) {
        char *q = *(char **)(s + 0xA4);
        PSMTXConcat(q + 0x9C, q + 0xCC, m + 0x44);
    }
    if (*(char **)(m + 0xC) != NULL) {
        PSMTXConcat(*(char **)(m + 0xC) + 0x44, m + 0x44, m + 0x44);
    } else if (*(void **)(o + 0xFC) != NULL) {
        PSMTXConcat(*(void **)(o + 0xFC), m + 0x44, m + 0x44);
    }
    *(u32 *)s |= 0x1D0;
}

/* Build the slot's local matrix from its transform. */
static inline void slot_setup(EOwner *o, int i) {
    fn_80010A64(o->slots[i].obj, &o->slots[i], *(char **)((char *)&o->slots[i] + 0xA4) + 0xCC);
}

/* Mark the root slot out of date and rebuild its matrices. */
static inline void slot_refresh(char *o) {
    char *s;
    char *m;
    **(u32 **)(o + 0x38) &= ~0x1D0;
    s = *(char **)(o + 0x38);
    m = *(char **)(s + 0xA8);
    fn_80010A64(m, s, *(char **)(s + 0xA4) + 0xCC);
    fn_80011B38_upd(o, s, m);
}

static inline void slot_apply_root(char *o) {
    char *s = *(char **)(o + 0x38);
    char *m = *(char **)(s + 0xA8);
    slot_concat(o, s, m);
}

static inline void slot_rebuild(char *o) {
    char *s;
    char *m;
    **(u32 **)(o + 0x38) &= ~0x1D0;
    s = *(char **)(o + 0x38);
    m = *(char **)(s + 0xA8);
    fn_80010A64(m, s, *(char **)(s + 0xA4) + 0xCC);
    slot_concat(o, s, m);
}

static inline f32 tbl_sin(s32 angle) {
    return lbl_801FF46C[((angle + 2) >> 2) & 0x3FFF];
}

static inline f32 tbl_cos(s32 angle) {
    return lbl_801FF46C[(((angle + 2) >> 2) + 0x1000) & 0x3FFF];
}

static inline void mtx_rot_y(f32 *mtx, s32 angle) {
    f32 sn, cs;
    angle = -angle;
    sn = tbl_sin(angle);
    cs = tbl_cos(angle);
    mtx[0] = cs;
    mtx[1] = 0.0f;
    mtx[2] = sn;
    mtx[3] = 0.0f;
    mtx[4] = 0.0f;
    mtx[5] = 1.0f;
    mtx[6] = 0.0f;
    mtx[7] = 0.0f;
    mtx[8] = -sn;
    mtx[9] = 0.0f;
    mtx[10] = cs;
    mtx[11] = 0.0f;
}

static inline void mtx_rot_x(f32 *mtx, s32 angle) {
    f32 sn, cs;
    angle = -angle;
    sn = tbl_sin(angle);
    cs = tbl_cos(angle);
    mtx[0] = 1.0f;
    mtx[1] = 0.0f;
    mtx[2] = 0.0f;
    mtx[3] = 0.0f;
    mtx[4] = 0.0f;
    mtx[5] = cs;
    mtx[6] = -sn;
    mtx[7] = 0.0f;
    mtx[8] = 0.0f;
    mtx[9] = sn;
    mtx[10] = cs;
    mtx[11] = 0.0f;
}

void fn_80011B38(char *o, int angle) {
    f32 x, y, z;
    char *s = *(char **)(o + 0x38);
    char *m = *(char **)(s + 0xA8);

    if (!(*(u32 *)s & 0x10)) {
        fn_80010A64(m, s, *(char **)(s + 0xA4) + 0xCC);
        fn_80011B38_upd(o, s, m);
    }
    x = *(f32 *)(m + 0x50);
    y = *(f32 *)(m + 0x60);
    z = *(f32 *)(m + 0x70);
    if (*(u32 *)o & 0x400) {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        *(f32 *)(o + 0x9C) = cs;
        *(f32 *)(o + 0xA0) = 0.0f;
        *(f32 *)(o + 0xA4) = sn;
        *(f32 *)(o + 0xAC) = 0.0f;
        *(f32 *)(o + 0xB0) = 1.0f;
        *(f32 *)(o + 0xB4) = 0.0f;
        *(f32 *)(o + 0xBC) = -sn;
        *(f32 *)(o + 0xC0) = 0.0f;
        *(f32 *)(o + 0xC4) = cs;
        {
            char *m2;
            char *s2 = *(char **)(o + 0x38);
            m2 = *(char **)(s2 + 0xA8);
            fn_80011B38_upd(o, s2, m2);
        }
        *(f32 *)(o + 0xA8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xB8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xC8) += z - *(f32 *)(m + 0x70);
        {
            int i = 0;
            char *s2;
            char *m2;
            **(u32 **)(o + 0x38) &= ~0x1D0;
            s2 = *(char **)(o + 0x38);
            m2 = *(char **)(s2 + 0xA8);
            fn_80010A64(m2, &((ESlot *)s2)[i], *(char **)(s2 + 0xA4) + 0xCC);
            fn_80011B38_upd(o, s2, m2);
        }
    } else {
        f32 sn = tbl_sin(-angle);
        f32 cs = tbl_cos(-angle);
        *(f32 *)(o + 0x9C) = 1.0f;
        *(f32 *)(o + 0xA0) = 0.0f;
        *(f32 *)(o + 0xA4) = 0.0f;
        *(f32 *)(o + 0xAC) = 0.0f;
        *(f32 *)(o + 0xB0) = cs;
        *(f32 *)(o + 0xB4) = -sn;
        *(f32 *)(o + 0xBC) = 0.0f;
        *(f32 *)(o + 0xC0) = sn;
        *(f32 *)(o + 0xC4) = cs;
        {
            char *s2 = *(char **)(o + 0x38);
            char *m2 = *(char **)(s2 + 0xA8);
            fn_80011B38_upd(o, s2, m2);
        }
        *(f32 *)(o + 0xC8) += x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xA8) += y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xB8) += z - *(f32 *)(m + 0x70);
        {
            int i;
            char *s2;
            char *m2;
            **(u32 **)(o + 0x38) &= ~0x1D0;
            for (i = 0; i < 1; i++) {
                s2 = (char *)&(*(ESlot **)(o + 0x38))[i];
                m2 = *(char **)(s2 + 0xA8);
                fn_80010A64(m2, s2, *(char **)(s2 + 0xA4) + 0xCC);
                fn_80011B38_upd(o, s2, m2);
            }
        }
    }
}

void fn_80011F5C(char *o, s32 angle) {
    V3_8001295C pos;
    f32 sn, cs;
    s32 rev;
    s32 idx;
    char *m;
    char *s;

    s = *(char **)(o + 0x38);
    m = *(char **)(s + 0xA8);
    if (!(*(u32 *)s & 0x10)) {
        fn_80010A64(m, s, *(char **)(s + 0xA4) + 0xCC);
        slot_concat(o, s, m);
    }
    pos.x = *(f32 *)(m + 0x50);
    pos.y = *(f32 *)(m + 0x60);
    pos.z = *(f32 *)(m + 0x70);
    if (*(u32 *)o & 0x400) {
        f32 rot[3][4];
        char *root;
        char *joint;
        idx = ((rev = -angle) + 2) >> 2;
        sn = lbl_801FF46C[idx & 0x3FFF];
        cs = lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
        rot[0][0] = cs;
        rot[0][1] = 0.0f;
        rot[0][2] = sn;
        rot[0][3] = 0.0f;
        rot[1][0] = 0.0f;
        rot[1][1] = 1.0f;
        rot[1][2] = 0.0f;
        rot[1][3] = 0.0f;
        rot[2][0] = -sn;
        rot[2][1] = 0.0f;
        rot[2][2] = cs;
        rot[2][3] = 0.0f;
        PSMTXConcat(o + 0x9C, rot, o + 0x9C);
        s = *(char **)(o + 0x38);
        root = *(char **)(s + 0xA8);
        slot_concat(o, s, root);
        *(f32 *)(o + 0xA8) += pos.x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xB8) += pos.y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xC8) += pos.z - *(f32 *)(m + 0x70);
        **(u32 **)(o + 0x38) &= ~0x1D0;
        s = *(char **)(o + 0x38);
        joint = *(char **)(s + 0xA8);
        fn_80010A64(joint, s, *(char **)(s + 0xA4) + 0xCC);
        slot_concat(o, s, joint);
    } else {
        f32 rot[3][4];
        char *root;
        char *joint;
        idx = ((rev = -angle) + 2) >> 2;
        sn = lbl_801FF46C[idx & 0x3FFF];
        cs = lbl_801FF46C[(idx + 0x1000) & 0x3FFF];
        rot[0][0] = 1.0f;
        rot[0][1] = 0.0f;
        rot[0][2] = 0.0f;
        rot[0][3] = 0.0f;
        rot[1][0] = 0.0f;
        rot[1][1] = cs;
        rot[1][2] = -sn;
        rot[1][3] = 0.0f;
        rot[2][0] = 0.0f;
        rot[2][1] = sn;
        rot[2][2] = cs;
        rot[2][3] = 0.0f;
        PSMTXConcat(o + 0x9C, rot, o + 0x9C);
        s = *(char **)(o + 0x38);
        root = *(char **)(s + 0xA8);
        slot_concat(o, s, root);
        *(f32 *)(o + 0xC8) += pos.x - *(f32 *)(m + 0x50);
        *(f32 *)(o + 0xA8) += pos.y - *(f32 *)(m + 0x60);
        *(f32 *)(o + 0xB8) += pos.z - *(f32 *)(m + 0x70);
        **(u32 **)(o + 0x38) &= ~0x1D0;
        s = *(char **)(o + 0x38);
        joint = *(char **)(s + 0xA8);
        fn_80010A64(joint, s, *(char **)(s + 0xA4) + 0xCC);
        slot_concat(o, s, joint);
    }
}

extern void fn_80012874(void *, f32 *);
extern void fn_80010A64(void *, void *, void *);
void fn_800123B8(u8 *o, f32 *arg1) {
    f32 v[3];
    if (*(u32 *)o & 0x400) {
        fn_80012874(o, v);
        *(f32 *)(o + 0xA8) += arg1[0] - v[0];
        *(f32 *)(o + 0xB8) += arg1[1] - v[1];
        *(f32 *)(o + 0xC8) += arg1[2] - v[2];
        F123_tail(o);
    } else {
        fn_80012874(o, v);
        *(f32 *)(o + 0xC8) += arg1[0] - v[0];
        *(f32 *)(o + 0xA8) += arg1[1] - v[1];
        *(f32 *)(o + 0xB8) += arg1[2] - v[2];
        F123_tail2(o);
    }
}

void fn_800125D4(u8 *arg0, f32 *arg1) {
    if (*(u32 *)arg0 & 0x400) {
        *(f32 *)(arg0 + 0xA8) += arg1[0];
        *(f32 *)(arg0 + 0xB8) += arg1[1];
        *(f32 *)(arg0 + 0xC8) += arg1[2];
        F123_tail(arg0);
    } else {
        *(f32 *)(arg0 + 0xC8) += arg1[0];
        *(f32 *)(arg0 + 0xA8) += arg1[1];
        *(f32 *)(arg0 + 0xB8) += arg1[2];
        F123_tail2(arg0);
    }
}

void fn_80010A64(void *, void *, void *);
s32 fn_800127A4(void *arg0) {
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        fn_80010A64(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            PSMTXConcat(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            PSMTXConcat(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            PSMTXConcat(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    return fn_80006854(*(f32 *)(q + 0x6C), *(f32 *)(q + 0x4C));
}

void fn_80012874(void *arg0, f32 *arg1) {
    u8 *a = arg0;
    u8 *p = *(u8 **)(a + 0x38);
    u8 *q = *(u8 **)(p + 0xA8);
    if (!(*(u32 *)p & 0x10)) {
        fn_80010A64(q, p, *(u8 **)(p + 0xA4) + 0xCC);
        if (*(u32 *)p & 8) {
            u8 *r = *(u8 **)(p + 0xA4);
            PSMTXConcat(r + 0x9C, r + 0xCC, q + 0x44);
        }
        if (*(u8 **)(q + 0xC) != NULL) {
            PSMTXConcat(*(u8 **)(q + 0xC) + 0x44, q + 0x44, q + 0x44);
        } else if (*(void **)(a + 0xFC) != NULL) {
            PSMTXConcat(*(void **)(a + 0xFC), q + 0x44, q + 0x44);
        }
        *(u32 *)p |= 0x1D0;
    }
    arg1[0] = *(f32 *)(q + 0x50);
    arg1[1] = *(f32 *)(q + 0x60);
    arg1[2] = *(f32 *)(q + 0x70);
}

extern void PSMTXCopy(void *dst, void *src);
void fn_8001295C(u8 *dst, u8 *src, s32 count) {
    s32 pad[2];
    V3_8001295C *d, *s;
    V3_8001295C *d2, *s2;
    V3_8001295C *d3, *s3;
    V4_8001295C *d4, *s4;
    s32 off;
    s32 i;
    PSMTXCopy(src + 0x3C, dst + 0x3C);
    PSMTXCopy(src + 0x9C, dst + 0x9C);
    PSMTXCopy(src + 0xCC, dst + 0xCC);
    i = 0;
    off = 0;
    pad[0] = 0;
    for (; i < count; i++) {
        PSMTXCopy(*(u8 **)(*(u8 **)(src + 0x38) + off + 0xA8) + 0x44, *(u8 **)(*(u8 **)(dst + 0x38) + off + 0xA8) + 0x44);
        s = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 4);
        d = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 4);
        d->x = s->x; d->y = s->y; d->z = s->z;
        s2 = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x14);
        d2 = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x14);
        d2->x = s2->x; d2->y = s2->y; d2->z = s2->z;
        s3 = (V3_8001295C *)(*(u8 **)(src + 0x38) + off + 0x34);
        d3 = (V3_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x34);
        d3->x = s3->x; d3->y = s3->y; d3->z = s3->z;
        s4 = (V4_8001295C *)(*(u8 **)(src + 0x38) + off + 0x24);
        d4 = (V4_8001295C *)(*(u8 **)(dst + 0x38) + off + 0x24);
        d4->x = s4->x; d4->y = s4->y; d4->z = s4->z; d4->w = s4->w;
        off += 0xB4;
    }
}

extern f32 lbl_801AA450[];
void fn_80012AB4(f32 *o) {
    f32 *t = lbl_801AA450;
    if (lbl_801FF4D0 < 0) {
        if (lbl_801FF4D8 == o) {
            lbl_801FF4D0 = 1;
        }
        return;
    }
    o[0x14] += t[3];
    o[0x18] += t[7];
    o[0x1C] += t[11];
    lbl_801FF4D0++;
}

extern void fn_80012AB4(f32 *);
void fn_80012B20(char *arg0) {
    char *p = *(char **)(arg0 + 0x38);
    f32 *t = lbl_801AA450;
    if (p != NULL) {
        char *q = *(char **)(p + 0xA8);
        if (q != NULL) {
            t[3] = *(f32 *)(q + 0x50) - *(f32 *)(arg0 + 0x78);
            t[7] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x60) - *(f32 *)(arg0 + 0x88);
            t[11] = *(f32 *)(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x70) - *(f32 *)(arg0 + 0x98);
            lbl_801FF4D0 = -1;
            lbl_801FF4D8 = *(void **)(*(char **)(arg0 + 0x38) + 0xA8);
            HSD_JObjWalkTree(*(void **)(arg0 + 0x30), fn_80012AB4, 0);
            PSMTXCopy(*(char **)(*(char **)(arg0 + 0x38) + 0xA8) + 0x44, arg0 + 0x6C);
        }
    }
}

typedef struct { u32 flags; u8 pad[0xA4]; void *obj; u8 pad2[8]; } E14Ent;
typedef struct { u32 flags; u8 pad[0x30]; s32 count; E14Ent *ents; } E14Grp;
typedef struct { u8 pad[0x28]; u32 f28; } E14Obj;
void fn_80012BE4(void *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    extern void HSD_StateInitTev(void);
    extern void HSD_SetupTevStageAll(void *);
    extern void HSD_StateSetNumTexGens(void);
    extern void HSD_SetupPEMode(int, void *);
    extern void HSD_SetupChannelAll(void *);
    extern void HSD_JObjDispAll(u32, int, int, int);
    extern u8 lbl_8017C0A0[];
    u8 *file = lbl_8017C0A0;
    u8 *r1, *r2;

    HSD_StateInitTev();
    HSD_SetupTevStageAll(file + 0x60);
    HSD_StateSetNumTexGens();
    switch (arg5 & 0xF0) {
    case 0:
        HSD_SetupPEMode(0, file + 0xD4);
        break;
    case 0x10:
        HSD_SetupPEMode(0, file + 0xE0);
        break;
    case 0x20:
        HSD_SetupPEMode(0, file + 0xEC);
        break;
    default:
    case 0x30:
        HSD_SetupPEMode(0, file + 0xF8);
        break;
    }
    switch (arg5 & 0xF00) {
    case 0:
        file[0x10] = arg1;
        file[0x11] = arg2;
        file[0x12] = arg3;
        file[0x13] = arg4;
        HSD_SetupChannelAll(file);
        break;
    default:
    case 0x100:
        *(s32 *)(file + 0x50) = 1;
        file[0x40] = arg1;
        file[0x41] = arg2;
        file[0x42] = arg3;
        file[0x43] = arg4;
        HSD_SetupChannelAll(file + 0x30);
        break;
    }
    HSD_JObjDispAll(*(u32 *)((char *)arg0 + 0x28), 0, 5, 0x4000000);
}

void fn_80012D14(void *a0, void *a1, u32 arg2) {
    extern void HSD_JObjDispAll(u32, int, int, int);
    extern void HSD_JObjSetFlagsAll(void *, s32);
    extern void HSD_JObjClearFlagsAll(void *, s32);
    extern s32 fn_80163504(s32);
    E14Obj *arg1 = a1;
    E14Grp *arg0 = a0;
    s32 off;
    s32 i;
    E14Ent *p;
    if (arg0->flags & 0x1000) {
        if (arg2 == 2) {
            fn_80012BE4(arg1, 0x80, 0x80, 0x80, 0x80, 0x120);
        }
    } else if (arg2 == 2) {
        off = arg1->f28;
        HSD_JObjDispAll(off, 0, fn_80163504(arg2), 0);
        i = 0;
        off = 0;
        while (i < arg0->count) {
            p = (E14Ent *)((u8 *)arg0->ents + off);
            if (p->flags & 0x10000) {
                HSD_JObjClearFlagsAll(p->obj, 0x10);
            }
            p = (E14Ent *)((u8 *)arg0->ents + off);
            if (p->flags & 0x20000) {
                HSD_JObjSetFlagsAll(p->obj, 0x10);
            }
            off += sizeof(E14Ent);
            i++;
        }
        fn_80012BE4(arg1, 0x80, 0x80, 0x80, 0x20, 0x10);
    } else {
        off = arg1->f28;
        HSD_JObjDispAll(off, 0, fn_80163504(arg2), 0);
    }
}

extern void fn_80012D14(void *, void *, u32);
extern void fn_80012FBC(void *, s32, s32);
extern void fn_800130F8(void *, s32, s32);
extern void fn_80013B80(void);
extern void fn_80013BC4(void);
extern s32 fn_80163504(s32);
void fn_80012E54(void *arg0, u32 arg1) {
    extern u8 lbl_801AA0EC[];
    u32 *p;
    s32 v;
    s32 t;
    if ((p = ((u32 **)arg0)[0x2C / 4]) != NULL) {
        if ((*p & 3) == 0) {
            if (*p & 0x80) {
                fn_80013BC4();
            } else {
                fn_80013B80();
            }
            t = *(s32 *)(lbl_801AA0EC + 0x34);
            v = t;
            if (t == 0) {
                if (*p & 0x100) {
                    v = 1;
                }
            }
            fn_8014EF50(v, 0);
            goto tail;
        }
    } else {
tail:
        if (*p & 0x2000) {
            fn_80012D14(p, arg0, arg1);
            return;
        }
        if (*p & 0x800) {
            fn_80012FBC(p, p[0x10C / 4], 0);
            fn_800130F8(p, p[0x10C / 4], 1);
        }
        if (*p & 0x1000) {
            if (arg1 == 2) {
                fn_80012BE4(arg0, 0x80, 0x80, 0x80, 0x80, 0x120);
            }
        } else {
            u32 t = *(u32 *)((char *)arg0 + 0x28);
            HSD_JObjDispAll(t, 0, fn_80163504(arg1), 0);
        }
    }
}

void fn_80012F88(void) {

}

extern void fn_80012F88(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
extern void HSD_DObjSetFlags(void *, s32);
extern void HSD_DObjClearFlags(void *, s32);
extern void *HSD_JObjGetDObj(void);
extern void *lbl_801FF4E8;
extern s32 lbl_801FF4EC;
void fn_80013048(void);
void fn_80012F8C(void *arg0, void *arg1) {
    GObj_InitUserData(arg0, 1, fn_80012F88, arg1);
}

void fn_80012FBC(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    void *o;
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    o = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    switch (mode) {
    case 0: HSD_DObjSetFlags(o, 1); break;
    case 1: HSD_DObjClearFlags(o, 1); break;
    }
}

void fn_80013048(void) {
    char pad[0x18];
    void *p = HSD_JObjGetDObj();
    while (p != NULL) {
        if (p == lbl_801FF4E8) {
            p = p != NULL ? *(void **)((char *)p + 4) : NULL;
            continue;
        }
        switch (lbl_801FF4EC) {
        case 0: HSD_DObjSetFlags(p, 1); break;
        case 1: HSD_DObjClearFlags(p, 1); break;
        }
        p = p != NULL ? *(void **)((char *)p + 4) : NULL;
    }
}

void fn_800130F8(void *arg0, s32 idx, s32 mode) {
    s16 *cnt = *(s16 **)((char *)arg0 + 0x24);
    if (cnt == NULL) {
        idx = -1;
    } else if (*cnt <= 0) {
        idx = -1;
    } else if (idx >= *cnt) {
        idx = -1;
    }
    lbl_801FF4E8 = (*(Ent12 **)((char *)arg0 + 0x38))[idx].obj;
    lbl_801FF4EC = mode;
    HSD_JObjWalkTree(*(void **)((char *)arg0 + 0x30), fn_80013048, 0);
}

s32 fn_80013174(void *arg0) {
    extern void HSD_CObjSetAspect(f32);
    extern s32 HSD_CObjLoadDesc(s32);
    extern void fn_8016C370(s32);
    extern f32 lbl_80200270;
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = *(void **)((char *)arg0 + 0x1C);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = HSD_CObjLoadDesc(*temp_r3_2);
    HSD_CObjSetAspect(lbl_80200270);
    fn_8016C370(temp_r31);
    return temp_r31;
}

s32 fn_800131E4(s32 arg0, s32 arg1) {
    extern void *fn_8000F478(s32, s32);
    extern void HSD_CObjSetAspect(f32);
    extern s32 HSD_CObjLoadDesc(s32);
    extern void fn_8016C370(s32);
    extern f32 lbl_80200270;
    s32 pad[2];
    s32 *temp_r3_2;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = fn_8000F478(arg0, arg1 | 1);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = *(s32 **)(*(char **)((char *)temp_r3 + 0x28) + 4);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    temp_r31 = HSD_CObjLoadDesc(*temp_r3_2);
    HSD_CObjSetAspect(lbl_80200270);
    fn_8016C370(temp_r31);
    return temp_r31;
}

s32 fn_80013258(void) {
    return 0;
}

s32 fn_80013260(void) {
    extern void *fn_8016317C(s32);
    extern void fn_8016C370(s32);
    extern void HSD_GObjFree(void *);
    s32 n = 0;
    u8 *p;
    for (;;) {
        p = fn_8016317C(0);
        if (p == NULL) break;
        fn_8016C370(0);
        p[6] = 0xFF;
        HSD_GObjFree(p);
        n++;
    }
    return n;
}

void fn_800132CC(u8 *arg0) {
    extern void HSD_StateInvalidate(s32);
    extern s32 HSD_CObjSetCurrent(s32);
    extern void fn_8016351C(void *, s32);
    extern void fn_8014EF50(s32, s32);
    extern void HSD_CObjEndCurrent();
    extern void fn_800C9E48(void *);
    extern void fn_800C9458(void *);
    extern void fn_800AEC00(void *);
    extern void HSD_LObjDeleteCurrentAll(s32);
    extern void HSD_FogSet(s32);
    extern u8 lbl_801AA0EC[];
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(*(s32 *)(arg0 + 0x28)) != 0) {
        fn_8016351C(arg0, 7);
        fn_8014EF50(*(s32 *)(lbl_801AA0EC + 0x34), *(s32 *)(lbl_801AA0EC + 0x38));
        HSD_CObjEndCurrent();
        fn_800C9E48(arg0);
        fn_800C9458(arg0);
        fn_800AEC00(arg0);
        HSD_LObjDeleteCurrentAll(0);
        HSD_FogSet(0);
    }
}
