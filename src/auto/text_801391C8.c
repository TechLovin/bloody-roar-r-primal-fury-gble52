/* Functions from 0x801391C8 to 0x8017882C, found by decomp-toolkit. */
#include "common.h"
#define GX1(M1, M2, n, o) v[n] = p[o]; M1 |= 1 << p[o]; M2 |= 0x80000000 >> p[o];
#define GROWA(M1, M2, r) GX1(M1, M2, r*4+0, 0) GX1(M1, M2, r*4+1, 1) GX1(M1, M2, r*4+2, 2) GX1(M1, M2, r*4+3, 3)
#define GROWB(M1, M2, r) GX1(M1, M2, r*4+0, 0) GX1(M1, M2, r*4+1, 2) GX1(M1, M2, r*4+2, 4) GX1(M1, M2, r*4+3, 6)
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
typedef struct RefObj8014C688 { void **vt; u16 strong; u16 weak; } RefObj8014C688;
static inline void RefDestroy8014C688(RefObj8014C688 *o) {
    if (o != NULL) {
        ((void (*)(RefObj8014C688 *))o->vt[0x30 / 4])(o);
        ((void (*)(RefObj8014C688 *))o->vt[0x34 / 4])(o);
    }
}
extern void fn_80149B84(void *);
extern void fn_801545D4(void *);
extern void fn_8013F5B0();
extern void fn_80139338();
static inline void Part8014B1CC(char *p) {
    s32 ok;
    if (p != NULL) {
        fn_80149B84(p);
        fn_8013F5B0(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
        fn_801545D4(*(void **)(p + 0x80));
        if (*(u32 *)(p + 0x14) & 0x4020) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok != 0) {
            fn_80139338(*(void **)(p + 0x18));
        }
    }
}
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
typedef struct NN8014595C { struct NN8014595C *n; } NN8014595C;
typedef struct FNode { struct FNode *next; char pad[0xF]; u8 kind; } FNode;
typedef struct Fn164Node {
    struct Fn164Node *next;
    s32 n;
    f32 f0;
    s32 i0;
    f32 f1;
    s32 i1;
    f32 f2;
    u8 pad[0x88 - 0x1c];
} Fn164Node;
typedef struct FHead { char pad[0x14]; FNode *list; } FHead;
typedef struct Cls8015B08C {
    void (*f0)(void);
    u32 f4;
    u8 pad8[8];
    s16 f10;
    u8 pad12[0x16];
    void *(*f28)(void *);
    s32 (*f2C)(void *);
    u8 pad30[4];
    void (*f34)(void *);
} Cls8015B08C;
extern s32 lbl_801A5AF0[];
extern s32 lbl_801FFEAC[2];
extern s32 lbl_801FFEB4[2];
void fn_8011A830(s32, u32 *);
void fn_8011A998(s32, u32 *);
static inline void chA8013D320(char *p, s32 id, char *base, s32 idx) {
    s32 *f = &lbl_801FFEAC[idx];
    u32 sp;
    char *e;
    if (*f != 0) {
        *f = 0;
        sp = *(u32 *)(p + 0xC);
        fn_8011A830(idx + 4, &sp);
        e = base + idx * 0x30;
        *(u32 *)(e + 0x3C) = *(u32 *)(p + 0xC);
        return;
    }
    e = base + idx * 0x30;
    if ((u32)(id - 4) <= 1) {
        u32 v = *(u32 *)(p + 0xC);
        if (v == *(u32 *)(e + 0x3C)) return;
        *(u32 *)(e + 0x3C) = v;
    } else if ((u32)id <= 1) {
        u32 v = *(u32 *)(p + 0xC);
        u32 o = *(u32 *)(e + 0x3C);
        if (!((v ^ o) & 0xFFFFFF00)) return;
        *(u32 *)(e + 0x3C) = (v & 0xFFFFFF00) | (o & 0xFF);
    } else {
        u8 v = *(u8 *)(p + 0xF);
        if (v == *(u8 *)(e + 0x3F)) return;
        *(u8 *)(e + 0x3F) = v;
    }
    sp = *(u32 *)(p + 0xC);
    fn_8011A830(id, &sp);
}
static inline void chB8013D320(char *p, s32 id, char *base, s32 idx) {
    s32 *f = &lbl_801FFEB4[idx];
    u32 sp;
    char *e;
    if (*f != 0) {
        *f = 0;
        sp = *(u32 *)(p + 0x10);
        fn_8011A998(idx + 4, &sp);
        e = base + idx * 0x30;
        *(u32 *)(e + 0x40) = *(u32 *)(p + 0x10);
        return;
    }
    e = base + idx * 0x30;
    if ((u32)(id - 4) <= 1) {
        u32 v = *(u32 *)(p + 0x10);
        if (v == *(u32 *)(e + 0x40)) return;
        *(u32 *)(e + 0x40) = v;
    } else if ((u32)id <= 1) {
        u32 v = *(u32 *)(p + 0x10);
        u32 o = *(u32 *)(e + 0x40);
        if (!((v ^ o) & 0xFFFFFF00)) return;
        *(u32 *)(e + 0x40) = (v & 0xFFFFFF00) | (o & 0xFF);
    } else {
        u8 v = *(u8 *)(p + 0x13);
        if (v == *(u8 *)(e + 0x43)) return;
        *(u8 *)(e + 0x43) = v;
    }
    sp = *(u32 *)(p + 0x10);
    fn_8011A998(id, &sp);
}
static inline int fn_8014BC2C_z(u16 *c) { return *c == 0; }
static inline void fn_80149950_free(void *p, s32 n) {
    extern void fn_8015AEB4(void *, s32);
    if (p != NULL) {
        fn_8015AEB4(p, n);
    }
}
typedef struct P8 { u8 *a; u8 *b; s32 c, d, e, f, g; u16 h; u16 pad; s32 i, j, k; s32 t0, t1; } P8;
#define DEC2(c, tabo, rd, outv, sh) { \
    u8 *t_ = *(u8 **)((c) + tabo); \
    s32 n_ = *(s32 *)(t_ + 4); \
    s32 lim_ = 1 << ((sh) + 5); \
    s32 r_, k_; \
    while (n_ >= 0x100) { n_ = *(s32 *)(t_ + 8 + n_ * 4 + (fn_80171C50(rd) << 11)); } \
    r_ = *(s32 *)(t_ + 8 + n_ * 4) << (sh); \
    for (k_ = (sh) - 1; k_ >= 0; k_--) { \
        s32 b_ = *(s32 *)((rd) + 0xc); u32 w_; \
        if (b_ < 0) { u32 *p_ = *(u32 **)(rd); b_ = 31; *(u32 **)(rd) = p_ + 4; w_ = *p_; *(u32 *)((rd) + 8) = w_; } \
        else w_ = *(u32 *)((rd) + 8); \
        *(s32 *)((rd) + 0xc) = b_ - 1; \
        r_ += ((w_ >> b_) & 1) << k_; \
    } \
    outv += r_; \
    if (outv >= lim_) outv -= lim_ * 2; else if (outv < -lim_) outv += lim_ * 2; }
#define SP ((void *)&T.s)
typedef struct S8 { s32 x0, x1; P8 p[3]; } S8;
#define DEC(c, tabo, rdo, outv, sh) { \
    u8 *t_ = *(u8 **)((c) + tabo); \
    s32 n_ = *(s32 *)(t_ + 4); \
    s32 lim_ = 1 << ((sh) + 5); \
    s32 r_, k_; \
    while (n_ >= 0x100) { n_ = *(s32 *)(t_ + 8 + n_ * 4 + (fn_80171C50((c) + rdo) << 11)); } \
    r_ = *(s32 *)(t_ + 8 + n_ * 4) << (sh); \
    for (k_ = (sh) - 1; k_ >= 0; k_--) { \
        s32 b_ = *(s32 *)((c) + rdo + 0xc); u32 w_; \
        if (b_ < 0) { u32 *p_ = *(u32 **)((c) + rdo); b_ = 31; *(u32 **)((c) + rdo) = p_ + 4; w_ = *p_; *(u32 *)((c) + rdo + 8) = w_; } \
        else w_ = *(u32 *)((c) + rdo + 8); \
        *(s32 *)((c) + rdo + 0xc) = b_ - 1; \
        r_ += ((w_ >> b_) & 1) << k_; \
    } \
    outv += r_; \
    if (outv >= lim_) outv -= lim_ * 2; else if (outv < -lim_) outv += lim_ * 2; }
typedef struct PoolHdr {
    int size;
    int used;
    int free_cnt;
    void **head;
    struct PoolHdr *next;
} PoolHdr;
typedef struct S5AF0C { u8 pad[0x10]; s16 id; u8 pad2[0xE]; u32 cur; u32 max; } S5AF0C;
#define SETUP_80177E80(ioff, o) \
    { u32 off = *(u32 *)(a1 + (ioff)); u32 *p = (u32 *)(base + off); u32 v = *p; \
    *(u32 *)(c + (o) + 4) = v; \
    if (v == 0) *(u32 *)(c + (o)) = 0; else *(u32 *)(c + (o)) = (u32)(p + 1); } \
    *(s32 *)(c + (o) + 0xc) = -1;
#define SETUP2_80177E80(hoff, a) \
    do { \
        u32 *qq = (u32 *)(hdr + *(u32 *)(arg1 + (hoff))); \
        u32 vv = *qq; \
        F(ctx, (a) + 4) = vv; \
        if (vv == 0) { \
            F(ctx, (a)) = 0; \
        } else { \
            F(ctx, (a)) = (u32)(qq + 1); \
        } \
        F(ctx, (a) + 0xC) = -1; \
    } while (0)
#define INIT_80177E80(poff, o, v0, v1) \
    q = *(s32 **)(c + (poff)); \
    lbl_802000E8 = (v0); lbl_802000EC = (v1); \
    q[0] = 0x100; \
    if (*(u32 *)(c + (o) + 4) != 0) q[1] = fn_801715D0(q, c + (o)); else q[1] = 0;
typedef struct V3_8014D028 { f32 x, y, z; } V3_8014D028;
typedef struct Node145A40 {
    struct Node145A40 *next;
    s32 f4;
    s32 f8;
    u8 pad[4];
    u8 flags;
    u8 f11;
    u8 f12;
    u8 pad2[3];
    s16 f16;
    s16 f18;
    s16 f1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} Node145A40;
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
static inline u8 *find8014D028(u8 *self) {
    u8 *n;
    for (n = *(u8 **) (self + 0x10); n != NULL; n = *(u8 **) (n + 8)) {
        if ((*(u32 *) (n + 0x14) & 0x600000) == 0x600000) {
            return n;
        }
    }
    return NULL;
}
extern void *fn_80154524(void *, u32, u32);
extern void fn_80103310(void *, void *, void *);
extern f32 fn_800F01A4(f32);
extern f32 lbl_80201C18;
extern f32 lbl_80201C1C;
extern f32 lbl_80201BD8;
extern u8 lbl_8017B300[];
extern M2C_UNK lbl_801FF174;
extern M2C_UNK lbl_801FF178;
typedef struct ClrNode { s32 type; struct ClrNode *next; void *data; u8 kind; u8 fmt; u8 idx; u8 chan; } ClrNode;
typedef struct ClrC { u8 c[4]; } ClrC;
extern f32 lbl_80201E20;
extern f64 lbl_80201E28;
extern void fn_8011C7E4(s32, ClrC *);
extern void fn_8011C8CC(s32, ClrC *);
extern u32 lbl_801FD008[];
#define NIB(o, off) { u32 t = (src[off] >> 4) & 0xF; out[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t; }
#define ROW1(r) NIB(r, 0) NIB(r + 1, 1) NIB(r + 2, 2) NIB(r + 3, 3) src += step;
#define ROW2(r) NIB(r, 0) NIB(r + 1, 2) NIB(r + 2, 4) NIB(r + 3, 6) src += step;
#define F(p, o) (*(u32 *)((p) + (o)))
#define SETUP(hoff, a) \
    do { \
        u32 *qq; \
        u32 vv; \
        qq = (u32 *)(hdr + *(u32 *)(arg1 + (hoff))); \
        vv = *qq; \
        F(ctx, (a) + 4) = vv; \
        if (vv == 0) { \
            F(ctx, (a)) = 0; \
        } else { \
            F(ctx, (a)) = (u32)(qq + 1); \
            } \
            F(ctx, (a) + 0xC) = -1; \
        } while (0)
extern f32 lbl_80201CB8;
extern f32 lbl_80201CBC;
extern f32 lbl_80201CC0;
extern f32 lbl_80201CC4;
extern f32 lbl_80201CC8;
extern f32 lbl_80201CCC;
extern f32 lbl_80201CD0;
typedef struct RcObj142200 { void **vt; u16 cnt; } RcObj142200;
typedef struct Dst142200 {
    u8 pad0[8]; u16 flags; u16 pad0A; u8 pad0C[4]; s32 i10; u8 pad14[4];
    RcObj142200 *objA; RcObj142200 *objB; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34;
} Dst142200;
typedef struct Src142200 {
    u8 pad0[8]; u16 flags; u16 flagsA; s32 i0C; s32 i10; s32 i14; f32 *vals;
} Src142200;
#define REL_SET2(self, fld, nv) \
    do { \
        RcObj142200 *o_; \
        u16 v_; \
        u16 *cp_; \
        s32 r_; \
        if ((self) != NULL) { \
            if ((o_ = (self)->fld) != NULL) { \
                cp_ = &o_->cnt; \
                v_ = *cp_; \
                                                  r_ = ((u16)0xFFFF == v_); \
                  switch (r_) { \
                  case 0: \
                      *cp_ = v_ - 1; \
                      r_ = (v_ == 0); \
                      break; \
                  default: \
                      break; \
                  } \
                  if (r_ != 0 && o_ != NULL) { \
                      (*(void (**)(void *))((u8 *)o_->vt + 0x30))(o_); \
                    (*(void (**)(void *))((u8 *)o_->vt + 0x34))(o_); \
                } \
            } \
            (self)->fld = (nv); \
        } \
    } while (0)
#define REL_SET(self, off, nv) \
    do { \
        void **o_; \
        u16 v_; \
        s32 r_; \
        if ((self) != NULL) { \
            o_ = *(void ***)((u8 *)(self) + (off)); \
            if (o_ != NULL) { \
                v_ = *(u16 *)((u8 *)o_ + 4); \
                r_ = (v_ == 0xFFFF); \
                if (r_ == 0) { \
                    *(u16 *)((u8 *)o_ + 4) = v_ - 1; \
                    r_ = (v_ == 0); \
                } \
                if (r_ != 0 && o_ != NULL) { \
                    (*(void (**)(void *))((u8 *)o_[0] + 0x30))(o_); \
                    (*(void (**)(void *))((u8 *)o_[0] + 0x34))(o_); \
                } \
            } \
            *(void **)((u8 *)(self) + (off)) = (nv); \
        } \
    } while (0)
typedef struct Fn7F8Ent {
    u8 *p0;
    u8 *p4;
    u8 pad8[4];
    u16 uC;
    u16 uE;
    u8 pad10[0x28];
} Fn7F8Ent;

typedef struct Fn7F8Src {
    void *dst;
    u16 w;
    u16 h;
    u8 a;
    u8 b;
} Fn7F8Src;

extern s32 lbl_801A85B8[];
#pragma always_inline on
static inline void adpcm_step(s16 *predp, u8 *idxp, u32 nib) {
    s32 step = lbl_801A85B8[0x10 + *idxp];
    s32 diff = step >> 3;
    s32 pred = *predp;
    s32 idx;
    if (nib & 1) diff += step >> 2;
    if (nib & 2) diff += step >> 1;
    if (nib & 4) diff += step;
    if (nib & 8) {
        pred -= diff;
        if (pred < -0x8000) pred = -0x8000;
    } else {
        pred += diff;
        if (pred > 0x7FFF) pred = 0x7FFF;
    }
    idx = *idxp + lbl_801A85B8[nib & 0xF];
    if (idx < 0) idx = 0;
    else if (idx > 0x58) idx = 0x58;
    *predp = pred;
    *idxp = idx;
}
#pragma always_inline reset
extern s32 *tbl;
#define ADPCM_STEP(PRED, IDX, NIB) \
    do { \
        s32 step_ = (tbl + 0x10)[(IDX)]; \
        s32 diff_ = step_ >> 3; \
        s32 pred_ = (PRED); \
        s32 idx_; \
        if ((NIB) & 1) diff_ += step_ >> 2; \
        if ((NIB) & 2) diff_ += step_ >> 1; \
        if ((NIB) & 4) diff_ += step_; \
        if ((NIB) & 8) { pred_ -= diff_; if (pred_ < -0x8000) pred_ = -0x8000; } \
        else { pred_ += diff_; if (pred_ > 0x7FFF) pred_ = 0x7FFF; } \
        idx_ = (IDX) + tbl[(NIB) & 0xF]; \
        if (idx_ < 0) idx_ = 0; else if (idx_ > 0x58) idx_ = 0x58; \
        (PRED) = pred_; \
        (IDX) = idx_; \
    } while (0)
typedef struct S4516C { char pad0[8]; u32 f8; f32 fC, f10, f14, f18; s32 f1C, f20; void *f24, *f28; f32 f2C, f30, f34, f38, f3C, f40, f44, f48, f4C; u8 f50; } S4516C;
typedef struct V3_4516C { f32 x, y, z; } V3_4516C;
static inline void setposB_4516C(S4516C *o, V3_4516C *p, char *base) {
    if (o != NULL) {
        if (o->f8 & 1) {
            if (o->f2C != p->x || o->f30 != p->y || o->f34 != p->z) {
                o->f8 |= 0xC0000000;
            }
            *(V3_4516C *)&o->f2C = *p;
        } else {
            extern void fn_80143880(void *, void *);
            extern void fn_80103514(void *, void *, void *, void *);
            extern void fn_801038DC(void *, void *, f32 *);
            extern f32 fn_801441B8(f32, f32);
            extern void fn_80144888(void *, f32);
            f32 t3[3];
            char t1[12], t2[12];
            fn_80143880(o, t1);
            fn_80103514(t2, base + 0xB8, base + 0xC4, t1);
            fn_801038DC(t2, p, t3);
            fn_80144888(o, fn_801441B8(-t3[0], t3[1]));
        }
    }
}
static inline void setposC_4516C(S4516C *o, V3_4516C *p, char *base) {
    if (p != NULL) {
        setposB_4516C(o, p, base);
    } else {
        setposB_4516C(o, (V3_4516C *)(base + 0xF4), base);
    }
}
static inline void setp1_4516C(S4516C *o, f32 a, f32 b) {
    if (o != NULL) {
        o->f50 = 1;
        o->f40 = a;
        o->f44 = b;
    }
}
static inline void setp4_4516C(S4516C *o, int m, f32 a, f32 b, f32 c, f32 e) {
    if (o != NULL) {
        o->f50 = m;
        o->f40 = a;
        o->f44 = b;
        o->f48 = c;
        o->f4C = e;
    }
}
static inline void setf38_4516C(S4516C *o, f32 v) { if (o != NULL) o->f38 = v; }
static inline void setf3C_4516C(S4516C *o, f32 v) { if (o != NULL) o->f3C = v; }
static inline void setpos_4516C(S4516C *o, V3_4516C *p) {
    if (o != NULL) {
        if (o->f8 & 1) {
            if (o->f2C != p->x || o->f30 != p->y || o->f34 != p->z) {
                o->f8 |= 0xC0000000;
            }
            *(V3_4516C *)&o->f2C = *p;
        } else {
            extern char lbl_801A6158[];
            extern void fn_80143880(void *, void *);
            extern void fn_80103514(void *, void *, void *, void *);
            extern void fn_801038DC(void *, void *, f32 *);
            extern f32 fn_801441B8(f32, f32);
            extern void fn_80144888(void *, f32);
            char t1[12], t2[12];
            f32 t3[3];
            fn_80143880(o, t1);
            fn_80103514(t2, lbl_801A6158 + 0xB8, lbl_801A6158 + 0xC4, t1);
            fn_801038DC(t2, p, t3);
            fn_80144888(o, fn_801441B8(-t3[0], t3[1]));
        }
    }
}
typedef struct D4516C { char pad0[4]; u16 f4, f6; s16 f8, fA, fC, fE; s32 f10, f14; void *f18, *f1C; f32 f20; f32 *f24; f32 f28, f2C, f30, f34, f38, f3C; } D4516C;
static inline void setflags_4516C(S4516C *o, u32 v) {
    if (o != NULL) {
        o->f8 = (o->f8 & 0xC0000000) | v;
    }
}
typedef struct RelocEnt {
    u32 count;
    u32 type;
    u8 pad[0xC];
    u16 unk14;
    u16 unk16;
    u32 slots[1];
} RelocEnt;
typedef struct VtxFmt478C4 {
    int pad0;
    int idxType;
    int unk8;
    int compType;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} VtxFmt478C4;
typedef struct VtxSrc478C4 {
    char pad[0x14];
    VtxFmt478C4 *fmt;
    u8 **idx;
} VtxSrc478C4;
typedef struct {
    u8 pad0[4];
    s32 idxType;
    s32 unk8;
} Fn80147538Idx;

typedef struct {
    u8 pad0[0xC];
    s32 type;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} Fn80147538Fmt;

typedef struct {
    u8 pad0[8];
    void *info;
    u8 **tables;
} Fn80147538Obj;
typedef struct Obj139AF4 {
    u8 pad0[0x18]; f32 f18; f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; u8 pad30[4]; f32 f34; f32 f38;
    u8 pad3C[0x10]; u32 flags4C; f32 f50; u8 pad54[4]; void **f58; u8 pad5C[4]; f32 *f60; u8 pad64[4];
    void **f68; u8 *f6C; u8 f70; u8 pad71[0x37]; u8 *fA8;
} Obj139AF4;
extern f32 lbl_80201AA0;
static inline void *tex_at_80139AF4(void **a, f32 v) { return a[(s32)v]; }
extern char lbl_801A550C[];
#define hexval(c) ((c) >= 0 && (c) < 10 ? (c) - '0' : (c) >= 'A' && (c) < 'G' ? (c) - 'A' + 10 : (c) >= 'a' && (c) < 'g' ? (c) - 'a' + 10 : 0)
typedef struct BlobHdr {
    u32 size;
    u32 f4;
    u32 n8;
    u32 nC;
    u32 n10;
    u32 f14[3];
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
} BlobHdr;
typedef struct GXVtxEnt148 { s32 attr; s32 type; s32 unk8; s32 fmt; s32 unk10; s32 unk14; } GXVtxEnt148;
typedef struct GXVtxDesc148 { u8 pad0[8]; GXVtxEnt148 *ents; u16 pad0C; u16 count; u8 *data; } GXVtxDesc148;
extern void fn_80119668(int, int, int);
extern f32 lbl_801FF3D8;
extern f32 lbl_801FF3DC;
extern u8 lbl_801A7DD0[][13];
typedef struct V3_148 { f32 x, y, z; } V3_148;
typedef struct RcObj636FC { void **vtbl; u16 cnt; } RcObj636FC;
static inline int dec_ref_801636FC(RcObj636FC *o) {
    u16 c = o->cnt;
    if (c == 0xFFFF) {
        return 1;
    }
    o->cnt = c - 1;
    return c == 0;
}
typedef struct Node8015 { int type; struct Node8015 *next; int f8; int fC; u8 f10; u8 pad[3]; int f14; } Node8015;
void fn_8015AEB4(void *, int);
#define unlink_8015(pp) do { \
    Node8015 *n_ = *(pp); \
    Node8015 *next_ = n_->next; \
    int kind_ = n_->type; \
    if (n_ == 0) kind_ = 0; \
    else if ((u32)n_ + 0x10000 == 0xFFFF) kind_ = 2; \
    else if ((u32)n_ + 0x10000 == 0xFFFE) kind_ = 3; \
    switch (kind_) { \
    case 1: fn_8015AEB4(n_, 0x6C); break; \
    case 4: fn_8015AEB4(n_, 0x14); break; \
    } \
    *(pp) = next_; \
} while (0)
#define unlink2_8015(pp, kind_) do { \
    Node8015 *next_ = n->next; \
    if (n == 0) kind_ = 0; \
    else if ((u32)n + 0x10000 == 0xFFFF) kind_ = 2; \
    else if ((u32)n + 0x10000 == 0xFFFE) kind_ = 3; \
    switch (kind_) { \
    case 1: fn_8015AEB4(n, 0x6C); break; \
    case 4: fn_8015AEB4(n, 0x14); break; \
    } \
    *(pp) = next_; \
} while (0)
#define unlink3_8015(pp, kind_) do { \
    next_ = n->next; \
    if (n == 0) kind_ = 0; \
    else if ((u32)n + 0x10000 == 0xFFFF) kind_ = 2; \
    else if ((u32)n + 0x10000 == 0xFFFE) kind_ = 3; \
    switch (kind_) { \
    case 1: fn_8015AEB4(n, 0x6C); break; \
    case 4: fn_8015AEB4(n, 0x14); break; \
    } \
    *(pp) = next_; \
} while (0)
typedef struct TexInfo { u32 unk0; u32 unk4; s32 unk8; u16 unkC; } TexInfo;
typedef struct DrawInfo { u32 unk0; u16 unk4; u16 unk6; s32 unk8; u32 unkC; f32 unk10; f32 unk14; } DrawInfo;
typedef struct MatInfo { s32 unk0; f32 unk4; u8 unk8; u8 unk9; s32 unkC; } MatInfo;
typedef struct DrawNode { u8 pad0[8]; struct DrawNode *next; s32 unkC; u8 pad10[0x30]; s32 unk40; s32 unk44; u8 pad48[0xC]; s32 unk54; DrawInfo *unk58; TexInfo *unk5C; MatInfo *unk60; u8 pad64[8]; TexInfo **unk6C; u8 unk70; } DrawNode;
typedef struct N8013FD34 N8013FD34;
struct N8013FD34 {
    N8013FD34 *p0; N8013FD34 *p4; N8013FD34 *p8; N8013FD34 *pC; N8013FD34 *p10; u32 f14; N8013FD34 *p18;
    char pad1C[0x7C - 0x1C]; N8013FD34 *p7C; N8013FD34 *p80;
};
static inline int visible_8013FD34(N8013FD34 *n) {
    if (n->f14 & 0x4020) return 0;
    return 1;
}
typedef struct PadEnt150 {
    u16 bits;
    u8 pad2[8];
    s8 axis;
    u8 pad[1];
} PadEnt150;
typedef struct PadSet150 {
    PadEnt150 e[4];
    s32 extra;
} PadSet150;
typedef struct PadHist150 {
    u8 count;
    u8 head;
    u8 tail;
    u8 filled;
    u8 mode;
    u8 pad5[3];
    PadSet150 *buf;
    u8 pad0c[0x1e];
    u8 flag;
    u8 flag2;
} PadHist150;
typedef struct { u8 pad[0x24]; u32 a; u32 b; } P80143A90;
static inline f32 sqrt_80143A90(f32 d) {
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
extern f32 fn_800F01E8(f32, f32);
static inline f32 atan2_801531F0(f32 y, f32 x) {
    if (0.0f == x) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return fn_800F01E8(y, x);
}
extern f32 fn_800F00D8(f32);
static inline f32 asin_801531F0(f32 x) {
    if (x >= 1.0f) {
        return 1.5707964f;
    }
    if (x <= -1.0f) {
        return -1.5707964f;
    }
    return fn_800F00D8(x);
}
typedef struct FnEnt {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    s32 pad[2];
} FnEnt;

typedef struct FnNode {
    u8 pad0[4];
    struct FnNode* next;
    FnEnt* ents;
    u8 pad1[2];
    u16 size;
    u8* data;
} FnNode;
typedef struct Obj801657 {
    u8 pad0[4];
    u32 u4;
    u8 u8_;
    u8 u9;
    u8 uA;
    u8 uB;
    s16 uC;
    s16 uE;
    s16 u10;
    u8 u12, u13, u14, u15, u16, u17, u18, u19;
    u16 u1A;
    u8 pad1C;
    u8 u1D;
    u16 u1E;
    u32 u20;
    s16 u24;
    s16 u26;
    s16 pad28;
    s16 u2A;
    f32 u2C, u30, u34, u38, u3C, u40, u44, u48, u4C, u50;
    s16 u54;
    u8 u56, u57, u58, u59;
    s16 u5A, u5C, u5E;
    u8 pad60[4];
    f32 u64;
    s16 u68, u6A;
    u8 pad6C[8];
    s16 u74, u76, u78;
    u8 pad7A[2];
    u8 u7C, u7D, u7E, u7F;
    f32 u80x;
    f32 u84;
    void *u88;
    s32 u8C;
    s32 u90;
    s32 u94;
} Obj801657;
typedef struct Par801657 {
    u8 pad[0x1C];
    u16 u1C;
    u8 pad1E[0x32];
    s32 u50;
    void *u54;
    void (**u58)(void *);
} Par801657;
typedef struct L163Node { struct L163Node *next; u8 cnt; u8 pad[3]; u32 *vals; } L163Node;
typedef struct L163Pair { u32 a, b; } L163Pair;
typedef struct L163Cfg { u8 a; u8 b; u8 c; u8 d; L163Node *list; } L163Cfg;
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
static inline int has8014B558(u32 f, u32 m) {
    int r;
    if (f & m) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
static inline void **sel8014B558(u32 *p) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern s32 fn_8014C528(void);
    extern void fn_801615F4(void *, int, void *);
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    void **obj;
    if (*p == 0 || fn_8015B148(*p) == 0) {
        return (void **)fn_8014C528();
    }
    obj = fn_8015B08C();
    if (obj == NULL) {
        fn_801615F4(&lbl_801FF158, 0x3C3, &lbl_801FF150);
    }
    return obj;
}
static inline void **make8014B558(u32 *p, void *owner) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern s32 fn_8014C528(void);
    extern void fn_801615F4(void *, int, void *);
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    void **obj;
    if (p == NULL) {
        return NULL;
    }
    if (*p == 0 || fn_8015B148(*p) == 0) {
        obj = (void **)fn_8014C528();
    } else {
        obj = fn_8015B08C();
        if (obj == NULL) {
            fn_801615F4(&lbl_801FF158, 0x3C3, &lbl_801FF150);
        }
    }
    ((void (*)(void **, u32 *, void *))((void **)*obj)[0x3C / 4])(obj, p, owner);
    return obj;
}
extern void fn_8014D598(void *);
typedef struct { u8 p0[0x44]; f32 f44; u8 p48[8]; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[8]; f32 f70; f32 *f74; u8 p78[8]; s32 f80; } O8014D598b;
typedef struct { u8 p0[0x50]; void (*f50)(s32, s32, void *); } V8014D598;
typedef struct { V8014D598 *vt; u8 p4[8]; O8014D598b *fC; u8 p10[4]; u32 flags; u8 p18[0x38]; f32 f50; u8 p54[0xC]; f32 f60; u8 p64[0xC]; f32 f70; u8 p74[0xC]; u32 f80; } O8014D598;
extern f32 lbl_80201BD8;
extern f32 lbl_80201BE8;
extern f64 lbl_80201BF0;
extern f32 lbl_80201C04;
extern f64 lbl_80201C08;
static inline f32 rsqrt8014D598(f32 d) {
    volatile f32 y;
    if (d > lbl_80201BD8) {
        f64 r = __frsqrte(d);
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        d = y;
    }
    return d;
}
static inline s32 chk8014D598(O8014D598 *o) {
    s32 t = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        t = 1;
    }
    return t;
}
extern char lbl_801FF42C;
extern char lbl_801FF434;
typedef struct { u8 p0[4]; char *head; u8 p8[4]; s32 free; u8 p10[0x10]; u32 size; u32 align; } Pool3FC0;
typedef struct { f32 x, y, z; } A2FC_V;
typedef struct { u8 p0[4]; void *owner; f32 f8, fC, f10; } A2FC_P;
typedef struct { u8 p0[0x14]; u32 flags; u8 p18[0x2C]; f32 f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70; } A2FC_B;
typedef struct { u8 p0[0x10]; A2FC_B *f10; u8 p14[2]; u16 f16; u8 p18[0xC]; f32 f24, f28, f2C, f30, f34, f38; u8 p3C[0x18]; A2FC_P *f54; u8 p58[8]; f32 f60, f64, f68; } A2FC_O;
extern void fn_801615F4(void *, int, void *);
static inline void chk2FC(A2FC_B *o) {
    s32 r;
    if (o != 0) {
        if (o == 0) {
            fn_801615F4(&lbl_801FF42C, 0x232, &lbl_801FF434);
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
static inline s32 flg2FC(A2FC_B *o) {
    s32 r;
    if (o == 0) {
        fn_801615F4(&lbl_801FF42C, 0x232, &lbl_801FF434);
    }
    r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}
typedef struct SlotA { u8 p0[0xD]; u8 f0D; u8 p0E; u8 f0F; u8 f10; u8 p11[0xF]; u8 f20; u8 p21[4]; u8 f25; u8 p26[7]; u8 f2D; u8 p2E[0xE]; u8 f3C; u8 p3D[3]; u32 f40; } SlotA;
typedef struct SlotB { u8 p0[0x19]; u8 f19; u8 p1A; u8 f1B; u8 f1C; u8 p1D[4]; u8 f21; u8 p22[0x23]; u8 f45; u8 p46[7]; u8 f4D; u8 p4E[0xE]; u8 f5C; u8 p5D[3]; u32 f60; } SlotB;
typedef struct Ent { u8 st; u8 b; u8 p[2]; void *ptr; } Ent;
typedef struct Pair { u8 st; u8 b; u8 pad[2]; void *ptr; } Pair;
typedef struct Hold3 { u8 p0[0x20]; u8 g20; u8 g21; u8 p22[2]; Pair a; u8 p2C[0x18]; Pair b; } Hold3;
typedef struct SlotA2 { u8 p0[0xD]; u8 f0D; u8 p0E; u8 f0F; u8 f10; u8 p11[0xF]; u8 f20; u8 p21[4]; u8 f25; u8 p26[7]; u8 f2D; u8 p2E[0xE]; Pair t; } SlotA2;
typedef struct Slot5 {
    u8 p0[0xD]; u8 f0D; u8 f0E; u8 f0F; u8 f10; u8 f11; u8 p12[7];
    u8 f19; u8 f1A; u8 f1B; u8 f1C; u8 f1D; u8 f1E; u8 f1F; u8 p20[5];
    u8 f25; u8 p26[7]; u8 f2D; u8 p2E[0xE]; Pair tA; u8 f44; u8 f45; u8 p46[7];
    u8 f4D; u8 p4E[0xE]; Pair tB; u32 f64; u8 f68;
} Slot5;
typedef struct Hold5 {
    u8 p0[0x1E]; u8 f1E; u8 f1F; u8 p20[4]; Pair a[4]; Pair b[4]; u32 f64; u8 f68;
} Hold5;
typedef struct SlotB2 { u8 p0[0x19]; u8 f19; u8 p1A; u8 f1B; u8 f1C; u8 p1D[4]; u8 f21; u8 p22[0x23]; u8 f45; u8 p46[7]; u8 f4D; u8 p4E[0xE]; Pair t; } SlotB2;
typedef struct Hold2 { u8 p0[0x20]; u8 g20; u8 g21; u8 p22[2]; u8 st24; u8 b25; u8 p26[2]; void *ptr28; u8 p2C[0x18]; u8 st44; u8 b45; u8 p46[2]; void *ptr48; } Hold2;
typedef struct Hold { u8 p0[0x20]; u8 g20; u8 g21; u8 p22[2]; Ent a[4]; Ent b[4]; } Hold;
typedef struct { u32 a; u32 b; u32 c; u32 d; } G9A28;
typedef struct { u8 pad[0x14]; u32 flags; } O91E0b;
typedef struct { u8 pad[0x14]; u32 *f14; } O91E0;
extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
extern void fn_801615F4(void *, int, void *);
static inline void chk91E0(O91E0b *o) {
    s32 r;
    if (o != 0) {
        if (o == 0) {
            fn_801615F4(&lbl_801FF130, 0x232, &lbl_801FF138);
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
#pragma always_inline on
static inline s32 isX91E0(O91E0b *o) {
    s32 r = 0;
    if (!(o->flags & 0x800000) && (o->flags & 0x40)) {
        r = 1;
    }
    return r;
}
#pragma always_inline reset
extern u8 lbl_801FF228;
extern u8 lbl_801A6BE0[];
extern void fn_801022D4(void *);
extern void fn_80102BF8(s32);
extern void fn_80102A70(void);
extern void fn_80102B8C(s32);
extern s32 lbl_801FFF80;
extern s32 lbl_801FFF84;
typedef struct { s32 h; s32 st; s32 f8; u8 p0[0x38]; s32 f44; u8 p1[0x14]; u8 f5c; u8 p2[3]; } FA58Ent;
typedef struct { u8 pad[0x1458]; FA58Ent e[3]; s32 f1578; u8 f157C[0x3c]; s32 f15b8; u8 p3[0x14]; u8 f15d0; u8 p4[3]; s32 f15d4; void (*f15d8)(void *); u8 p5[0x10]; s32 f15ec; s32 f15f0; } FA58G;
static inline s32 fa58_find(u8 *e, s32 v) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (*(s32 *)(e + 0x5C) == v) return i;
        e += 0x60;
    }
    return -1;
}
extern u8 lbl_801FCE08[];
extern f64 lbl_80201D30;
extern f32 lbl_80201D38;
extern f32 lbl_80201D48;
extern f32 lbl_80201D4C;
extern f64 lbl_80201D50;
extern void fn_80103B7C(void *, void *, f32);
extern f32 fn_80103C30(void *, void *);
extern void fn_80103C50(void *, void *, void *);
static inline f32 rsqrt_inl(f32 d) {
    volatile f32 y;
    f32 res = d;
    if (d > lbl_80201D4C) {
        f64 r = __frsqrte(d);
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        res = y;
    }
    return res;
}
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
static inline f32 rsqrt_inl5(f32 d) {
    volatile f32 y;
    if (d > lbl_80201D4C) {
        f64 r = __frsqrte(d);
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        r = lbl_80201D30 * r * (lbl_80201D50 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        d = y;
    }
    return d;
}
static inline void norm_inl(void *v) {
    f32 d = lbl_80201D38 / (lbl_80201D48 + fn_80103C30(v, v));
    fn_80103B7C(v, v, rsqrt_inl(d));
}

typedef struct { u8 pad[6]; u16 w; } G142F14;

extern f32 lbl_80201EF0;
extern f32 lbl_80201EF4;
extern f32 lbl_80201EF8;
extern f32 lbl_80201EFC;
extern f64 lbl_80201F00;
extern f64 lbl_80201F08;
extern f64 lbl_80201F10;
extern f64 lbl_80201F18;

typedef struct { u8 pad[4]; u8 val; } F8E27C_B;
typedef struct { u8 pad[5]; u8 kind; u8 pad2[2]; F8E27C_B *next; u8 pad3[0x1c]; } F8E27C_A;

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

typedef struct { u8 b[12]; f32 f; } FnE0C8A;
typedef struct { u8 pad[0xC]; FnE0C8A *a; u8 *b; } FnE0C8Obj;

typedef struct { u8 pad[0xC]; u8 type; u8 pad2; u8 a; u8 b; } CC78Slot;
typedef struct { u8 cnt; u8 flag; } CC78Pair;
typedef struct { u8 pad[0xC]; CC78Pair p[4]; } CC78Pairs;
typedef struct { u8 pad[0x24C]; s32 a[4][4]; s32 b[4]; } CC78Tab;
typedef struct { u8 s24; u8 pad; u8 s26; u8 pad2; CC78Slot *p; } CC78Ent;
typedef struct { u8 pad[0x20]; u8 v; u8 pad2[3]; CC78Ent e[1]; } CC78Obj;
typedef struct { u8 pad[0x24]; CC78Ent e; } CC78Off;

typedef struct EA20Obj EA20Obj;
struct EA20Vt {
    char pad[0x44];
    void (*f44)(EA20Obj *, void *, void *);
    void (*f48)(EA20Obj *, void *, void *, int, int);
};
struct EA20Obj {
    struct EA20Vt *vt;
    char pad[0x10];
    unsigned flags;
};
typedef struct EA20Node {
    char pad[0x30];
    void *p30;
    void *p34;
    int p38;
    void *n3C;
    void *n40;
    char n44[4];
} EA20Node;

typedef struct {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    u8 mode;
    u8 id;
    u8 pad14[6];
    u16 count;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
} Fn145DDC;
extern char lbl_801A6A04[];
extern char lbl_801A6A14[];
f32 fn_8014E7E8(f32 d);

typedef struct SplineData {
    u8 type;
    u8 pad1;
    s16 count;
    s32 pad4[2];
    f32 scale;
    f32 *knots;
    f32 (*coef)[5];
} SplineData;

#define SPLINE_EVAL(v, p, t) \
    do { \
        f32 t2 = (t) * (t); \
        f32 t3 = t2 * (t); \
        (v) = (p)[4] + (((p)[3] * (t)) + (((p)[2] * t2) + (((p)[0] * (t3 * (t))) + ((p)[1] * t3)))); \
        if ((v) < lbl_80201CD0 && (v) > lbl_80201CE0) (v) = lbl_80201CD0; \
    } while (0)
extern void fn_80102FE4(void *, void *, void *);
extern void fn_801031F8(void *, s32, f32);
extern void fn_80103448(f32 m[3][4], f32 x, f32 y, f32 z);
extern void fn_8014DEA0(void *, f32 *, f32 *);
extern void fn_8014E0CC(void *, f32 *, f32 *);
extern void fn_8014E380(void *, f32 *, f32 *);
extern void fn_8016164C(void *, s32, void *);

typedef struct S8013A1FC {
    char pad0[0x18];
    float f18, f1c, f20;
    char pad24[4];
    float f28, f2c, f30, f34, f38, f3c;
    char pad40[4];
    int i44;
    unsigned char b48, b49;
    char pad4a[0x74 - 0x4a];
    char m74[0x30];
} S8013A1FC;

typedef struct PadSlot {
    u32 cur;
    u32 prev;
    u32 pressed;
    u32 repeat;
    u32 released;
    s32 timer;
    u8 b18[8];
    f32 f20[8];
    u8 pad40[2];
    u8 b42;
} PadSlot;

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
#define va_end(ap) ((void)0)

struct Vec12_80140DBC { s32 a, b, c; };

typedef struct Obj8014BCDC Obj8014BCDC;
struct Obj8014BCDC {
    void (**vt)(Obj8014BCDC *);
    u16 rc;
    u16 rc2;
    Obj8014BCDC *next;
    Obj8014BCDC *parent;
};

static inline int Obj8014BCDC_dec(u16 *c, u16 lim) {
    if (*c == lim) {
        return 1;
    }
    return (*c)-- == 0;
}

typedef struct Node8015E0D0 { s32 pad0[2]; s32 unk8; u8 unkC; u8 padD[7]; s32 unk14; u8 unk18; } Node8015E0D0;
typedef struct Ent8015E0D0 { u8 pad[0x25]; u8 unk25; u8 pad26[2]; Node8015E0D0 *unk28; u8 pad2C[0x1c]; Node8015E0D0 *unk48; } Ent8015E0D0;
typedef struct { u8 b[0x34]; } S34_80151974;
typedef struct { u8 b[0x44]; } S44_80151974;
typedef struct Grp8015E0D0 { Ent8015E0D0 *ents; u8 pad[0x24]; } Grp8015E0D0;

typedef struct RcObj8014567C {
    void **vt;
    u16 cnt;
} RcObj8014567C;

static inline s32 rcDec8014567C(RcObj8014567C *o) {
    u16 v = o->cnt;
    u16 *cp = &o->cnt;
    s32 r = (v == 0xFFFF);
    if (r != 0) {
    } else {
        *cp = v - 1;
        r = (v == 0);
    }
    return r;
}

typedef struct SeqState {
    u8 pad0[8];
    u8 state;
    u8 pad9;
    u8 val;
    u8 padB;
    u16 loopCnt;
    u16 runCnt;
    s32 remain;
    u8 *loopPtr;
    u8 *cur;
    u8 *start;
} SeqState;

typedef void (*Cb801551AC)(s32, s32, void *);
extern f32 lbl_80201D4C;
extern void OSReport(const char *, ...);
extern char lbl_801A73B0[];

static inline int fn_8014280C_dec(void *o) {
    u16 *p = (u16 *)((u8 *)o + 4);
    u16 v = *p;
    if (v == 0xFFFF) {
        return 1;
    }
    *p = v - 1;
    return v == 0;
}

static inline void fn_8014280C_rel(void **o) {
    if (o != NULL) {
        if (fn_8014280C_dec(o) && o != NULL) {
            ((void (*)(void *))(*(void ***)((u8 *)o + 0))[0x30 / 4])(o);
            ((void (*)(void *))(*(void ***)((u8 *)o + 0))[0x34 / 4])(o);
        }
    }
}

typedef struct RelocFile {
    u32 size;
    u32 n4;
    u32 n8;
    u32 nC;
    u32 n10;
    u32 pad14[3];
    u32 p20;
    u32 *p24;
    u32 p28;
    u32 p2C;
    u32 p30;
    u32 pad34[2];
    u32 flags;
    u8 *base;
} RelocFile;

typedef struct S8015818C_Rect { u32 f0; u16 w; u16 h; } S8015818C_Rect;
typedef struct S8015818C_Inner { u8 pad[0x58]; S8015818C_Rect *f58; } S8015818C_Inner;
typedef struct S8015818C_Node { struct S8015818C_Node *next; u32 f4; } S8015818C_Node;
typedef struct S8015818C { S8015818C_Node *list; u32 f4; S8015818C_Inner *f8; u8 pad[0x14]; u8 f20; } S8015818C;

typedef struct V154BD4 { f32 x, y, z; } V154BD4;
typedef struct O154BD4 { char pad[0x50]; f32 x; char pad2[0xC]; f32 y; char pad3[0xC]; f32 z; V154BD4 *p; } O154BD4;

extern void fn_801615F4(void *, int, void *);
extern void fn_8014D808(void *);
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
typedef struct N14C1B8 { u8 pad0[8]; struct N14C1B8 *next; u32 padC; struct N14C1B8 *child; u32 flags; } N14C1B8;

static inline int chk14C1B8(N14C1B8 *o) {
    if (o == NULL) {
        fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
    }
    return !(o->flags & 0x800000) && (o->flags & 0x40);
}

typedef struct N7BC { struct N7BC *next; u32 f4; N14C1B8 *obj; } N7BC;

typedef struct V80149F90 { f32 x, y, z; } V80149F90;
typedef struct B80149F90 { u8 pad0[0x14]; u32 flags; u8 pad18[0x2C]; u8 m44[0x30]; V80149F90 *m74; } B80149F90;
typedef struct O80149F90 { u8 pad0[0xC]; B80149F90 *parent; u8 pad10[4]; u32 flags; u8 pad18[4]; u8 m1C[0x10]; V80149F90 m2C; u8 m38[0xC]; u8 m44[0x30]; V80149F90 *m74; u8 pad78[4]; struct { u8 pad[0x18]; B80149F90 *f18; } *m7C; } O80149F90;
static inline int isActive80149F90(B80149F90 *o) {
    if (o == NULL) {
        fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
    }
    return !(o->flags & 0x800000) && (o->flags & 0x40);
}
static inline void chk80149F90(B80149F90 *o) {
    if (o != NULL) {
        if (isActive80149F90(o)) {
            fn_8014D598(o);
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

static inline void set14C1B8(N14C1B8 *o, u32 fl) {
    if (o != NULL) {
        if ((o->flags ^ fl) & 8) {
            if (o != NULL) {
                if (!chk14C1B8(o)) {
                    fn_8014D808(o);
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
                    fn_8014D808(o);
                }
            }
        }
        o->flags &= ~fl;
    }
}

typedef struct { u8 pad[0xE]; u8 a; u8 b; } E98Ent;
typedef struct { u8 pad0[0x44]; u8 a; u8 pad; u8 b; u8 pad2; E98Ent *e; } E98Slot;
typedef struct { u8 pad[0x21]; u8 v; u8 pad2[0x22]; E98Slot s[1]; } E98Obj;
typedef struct { u8 pad[0xC]; u8 c[4][2]; } E98Q;
typedef struct { u8 pad[0x29C]; u32 t[4][4]; } E98T;
typedef struct R960 { int p0; u16 cnt; } R960;
typedef struct A960 { char p0[8]; struct A960 *next; int p2; struct A960 *child; u32 flags; int c; char p1[0x64]; int x; } A960;
typedef struct B960 { char p0[8]; struct B960 *child; struct B960 *next; int d; char p1[0x28]; int y; } B960;
#define SLOT(p, idx) ((E98Slot *)((u8 *)(p) + (idx) * 8))

typedef struct N801553 { struct N801553 *unk0; u32 unk4; void *unk8; } N801553;
void *fn_801555CC(void);
void *fn_80154220(void *);

typedef struct Pool80154220 {
    u32 limited : 1;
    u32 gated : 1;
    u32 pad : 30;
    u32 *head;
    u32 used;
    u32 free;
    u32 peak;
    u32 cap;
    u32 thresh;
    u32 limit;
} Pool80154220;
void fn_80155B50(void **, void **);
void fn_80155C3C(void *, void *);

typedef struct BENode {
    u8 pad0[8];
    struct BENode *next;
    struct BENode *parent;
    struct BENode *child;
    u32 flags;
} BENode;
typedef struct F170C { u8 pad[0x18]; u32 f18; } F170C;
typedef struct F170B { u8 pad[0x18]; F170C *f18; } F170B;
typedef struct F170A { u8 pad0[8]; u32 f8; u8 padC[0xC]; F170B *f18; } F170A;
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
typedef struct F980Obj {
    struct F980Vt { u8 pad0[0x40]; void (*f40)(struct F980Obj *, s32, s32, s32); } *vt;
    u8 pad4[4];
    void *f8;
    u16 fC;
    u16 fE;
    s32 f10;
    u32 f14;
} F980Obj;
extern void fn_8013F9F8(void *, void *, s32, s32, s32, s32);
typedef struct S9E0Src { struct S9E0Src *next; s32 f4; s32 f8; s32 fC; s32 *f10; u8 pad14[2]; u16 f16; } S9E0Src;
typedef struct NodeFB0 { u8 pad0[0x34]; struct NodeFB0 *next; s32 name; } NodeFB0;
typedef NodeFB0 *(*CreateFB0)(char *, void *);
extern s32 fn_8013F7BC(s32);
extern void fn_8013C52C(u32);
extern s32 fn_80157BD0(s32);
typedef struct S9E0 { u8 pad0[0xC]; s32 fC; u8 pad10[0x64 - 0x10]; s32 f64; s32 f68; s32 *f6C; u8 f70; } S9E0;
extern u8 lbl_801A665C[];
typedef struct LNode4D4 { struct LNode4D4 *next; u8 pad4[0xF]; u8 f13; } LNode4D4;
typedef struct Hd4D4 { u8 pad0[0x14]; LNode4D4 *f14; } Hd4D4;
typedef struct Obj4D4 { u8 pad0[0x14]; u32 f14; s32 f18; u8 pad1c[0x7C - 0x1C]; Hd4D4 *f7C; s32 f80; } Obj4D4;
typedef struct Src4D4 { u8 pad0[8]; s32 f8; s32 fC; u32 f10; } Src4D4;
typedef struct Arg4D4 { u8 pad0[8]; s32 f8; } Arg4D4;
typedef struct Ent5CA4C { u8 pad0[0xC]; u8 fC; u8 pad0D; u8 fE; u8 fF; } Ent5CA4C;
typedef struct Slot5CA4C { u8 f0; u8 pad1; u8 f2; u8 pad3; Ent5CA4C *f4; } Slot5CA4C;
typedef struct Obj5CA4C { u8 pad0[0x24]; Slot5CA4C slot[1]; } Obj5CA4C;
typedef struct Row5CA4C { u8 pad0[0x24]; u8 f24; u8 pad25; u8 f26; u8 pad27; Ent5CA4C *f28; } Row5CA4C;
typedef struct Pair5CA4C { u8 pad0[0xC]; struct { u8 a; u8 b; } e[8]; } Pair5CA4C;

typedef struct N8013A6DC { u8 pad0[8]; struct N8013A6DC *next; s32 fC; s32 f10; s32 f14; u8 pad18[0x4C - 0x18]; u32 f4C; u8 pad50[0xA4 - 0x50]; s32 fA4; } N8013A6DC;
typedef struct N8013EFDC { u8 pad0[8]; struct N8013EFDC *next; u8 pad0C[0x58 - 0xC]; u32 f58; } N8013EFDC;
typedef struct { s32 x0; s32 x4; s32 x8; f32 xC; f32 x10; } B8013EFDC;
typedef struct { void **vt; u32 flags; N8013EFDC *list; B8013EFDC *blk; s32 x10; } O8013EFDC;

typedef struct CpySrc { struct CpySrc *child; s32 f4; f32 f8; u8 c, d, e, padF; s32 f10; } CpySrc;
typedef struct CpyDst { struct CpyDst *child; s32 pad4; s32 f8; s32 fC; u8 f10; u8 pad11[2]; u8 f13, f14, f15; u8 pad16[2]; s16 f18; } CpyDst;
extern void *fn_801467B4(void);
typedef struct { u8 pad0[4]; u16 w; u16 h; } Fn171450Src;
typedef struct {
    u8 pad0[8];
    u16 u8_, uA, uC, uE, u10, u12, u14, u16_;
    s32 u18, u1C, u20, u24;
    u16 u28, u2A;
    s32 u2C;
    u8 u30, u31, u32, u33, u34;
} Fn171450Ent;
typedef struct { s32 a[64]; s32 b[64]; void *c[64]; void *d[64]; s32 e[64]; void *f[64]; } Tbl80165028;
typedef struct { u8 r, g, b, a; } Col801643D8;
typedef struct { f32 t; u8 c[4]; } Key801643D8;

static inline void fn_801466A8_copy(CpyDst *d, CpySrc *s) {
    d->f18 = (s16)s->f8;
    d->f13 = s->c;
    d->f14 = s->d;
    d->f15 = s->e;
    d->f8 = s->f10;
    d->fC = s->f4;
    d->f10 = 0;
}

extern void fn_801572BC(u8 *a, u8 *b);
extern int fn_80157A50(int *arg0, int *arg1);
extern s32 fn_8013C4D4(void);
extern s32 fn_8013C558(void);
extern u8 lbl_801FB2F0[];
extern u8 lbl_801FB098[];
extern void fn_80151BBC();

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

typedef struct { s32 a; s32 b; } Pair8;
typedef struct { u8 pad[0x5C]; s32 state; } Ent5C;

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

typedef struct RefObj { u8 pad[4]; u16 refs; } RefObj;
extern RefObj *lbl_801FCC78[8];
extern char lbl_801A8120[];
extern char lbl_801A812C[];

typedef struct Obj161F10 {
    u8 pad[0xC];
    u8 unkC;
    u8 a : 1;
    u8 b : 1;
    u8 c : 2;
    u8 rest : 4;
    s32 x10;
    s32 x14;
} Obj161F10;

typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;
struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
typedef struct Fl161 { u8 a:1; u8 b:1; u8 c:1; u8 rest:5; } Fl161;
typedef struct Nd388 {
    u8 pad0[4];
    struct Nd388 *next;
    u8 pad8[5];
    u8 f0:1;
    u8 f1:1;
    u8 stamp:2;
    u8 rest:4;
    u8 padE[2];
    s32 arg;
    void (*fn)(s32);
} Nd388;
typedef struct Fl388 {
    u8 a:1;
    u8 b:1;
    u8 c:1;
    u8 d:1;
    u8 rest:4;
    u8 pad1[3];
    s32 x4;
    u8 x8;
    u8 x9;
    u8 padA[2];
    s32 xC;
} Fl388;
struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };
typedef struct Q568 {
    u16 id;
    u8 idx;
    u8 b3;
    u8 pri;
    u8 pad5[3];
    struct Q568 *next;
    struct Q568 *prev;
    u8 pad10[8];
    Nd161 *list;
} Q568;
typedef struct L568 {
    struct L568 *next0;
    u8 pad4[9];
    u8 f;
} L568;

typedef struct N801546C0 {
    struct N801546C0 *next;
    int unk4;
    void *unk8;
    void *unkC;
    int unk10;
    int unk14;
    void *unk18;
} N801546C0;
typedef struct { s32 a; s32 b; s32 flag; } Ent12;

static inline s32 fn_8013DC68_map(s32 i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 0;
    }
    return 1;
}

typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;
extern Node161 **lbl_801FFFC4;
extern Node161 *lbl_801FFFC0;
s32 fn_80124ED0(s32);
s32 fn_80125064(s32);
void fn_80140C74(s32);
void fn_8014C688(void *);
s32 fn_8014EC20(s32, s32, s32);
void fn_8014EEB0(void);
typedef struct Obj58 { void **vt; struct Obj58 *next; u8 pad[0xC]; u32 flags; struct Obj58 *child; } Obj58;
extern s32 lbl_801FFE6C;
extern s32 lbl_801FFE70;
extern s32 lbl_801FFE74;
extern s32 lbl_801FFE78;
extern u8 lbl_801FFE7C;
extern s32 lbl_801FFE80;
extern u8 lbl_801FFE84;
extern s32 lbl_801FFE88;
extern u8 lbl_801FFE8C;
extern s32 lbl_801FFE90;
extern s32 lbl_801FFE94;
extern u8 lbl_801FFE98;
extern u8 lbl_801FFE99;
extern u8 lbl_801FFE9A;
extern u8 lbl_801FFE9B;
extern u8 lbl_801FFE9C;
extern u8 lbl_801FFE9D;
extern u8 lbl_801FFE9E;

extern u16 lbl_8020005A;
extern void *lbl_802000D8;

typedef struct BitReader {
    u32 *ptr;
    u32 unk4;
    u32 cache;
    s32 bits;
    u32 *tree;
} BitReader;

static inline u32 fn_8017156C_body(BitReader *r) {
    u32 *p;
    u32 v;
    s32 n = r->bits;
    if (n >= 7) {
        v = r->cache;
        v >>= n - 7;
        n -= 8;
    } else {
        p = r->ptr;
        v = r->cache;
        v <<= 7 - n;
        r->ptr = p + 1;
        r->cache = *p;
        v |= r->cache >> (n + 25);
        n += 24;
    }
    r->bits = n;
    return v;
}

typedef struct {
    u8 pad0[4];
    u8 *buf;
    u16 w;
    u16 h;
    u16 stride;
    u8 pad[0x38 - 0xE];
} Fn171B14Ch;
s32 fn_80171C50(void *);
s32 fn_80171C90(BitReader *);
typedef struct HTree {
    s32 count;
    s32 root;
    s32 a[512];
    s32 b[512];
} HTree;

typedef struct Fn176Plane {
    s32 pad0;
    s32 val;
    u8* buf;
    u8* rowBuf;
    s32 rowPos;
    s32 pos;
    u8 pad18[0xC];
    u16 colPosStep;
    u8 pad26[2];
    s32 rowPosStep;
    s32 colBufStep;
    s32 rowBufStep;
} Fn176Plane;

typedef struct Fn176Ctx {
    u8 pad0[4];
    u16 w;
    u16 h;
} Fn176Ctx;

extern s32 lbl_8017B3E8[2][3];

#define RA ((BitReader*)(ctx + 0x6234))
#define RB ((BitReader*)(ctx + 0x6248))
#define BITREADER_GETBIT(out, r) \
    do { \
        s32 n_ = (r)->bits; \
        u32 v_; \
        if (n_ < 0) { \
            u32 *p_ = (r)->ptr; \
            n_ = 31; \
            (r)->ptr = p_ + 1; \
            v_ = *p_; \
            (r)->cache = v_; \
        } else { \
            v_ = (r)->cache; \
        } \
        (r)->bits = n_ - 1; \
        (out) = (v_ >> n_) & 1; \
    } while (0)
static inline s32 BitReader_getbit(BitReader *r) {
    s32 n = r->bits;
    u32 v;
    s32 bit;
    if (n < 0) {
        u32 *p = r->ptr;
        n = 31;
        r->ptr = p + 1;
        v = *p;
        r->cache = v;
    } else {
        v = r->cache;
    }
    bit = (v >> n) & 1;
    r->bits = n - 1;
    return bit;
}

#define BITREADER_DECODE2(out, r) \
    do { \
        tree_ = (char *)(r)->tree; \
        idx_ = *(s32 *)(tree_ + 4); \
        while (idx_ >= 0x100) { \
            s32 n_ = (r)->bits; \
            u32 v_; \
            if (n_ < 0) { \
                u32 *p_ = (r)->ptr; \
                n_ = 31; \
                (r)->ptr = p_ + 1; \
                v_ = *p_; \
                (r)->cache = v_; \
            } else { \
                v_ = (r)->cache; \
            } \
            (r)->bits = n_ - 1; \
            idx_ = *(s32 *)(tree_ + (((v_ >> n_) & 1) << 11) + idx_ * 4 + 8); \
        } \
        (out) = *(s32 *)(tree_ + idx_ * 4 + 8); \
    } while (0)
#define BITREADER_DECODE(out, r) \
    do { \
        char *tree_ = (char *)(r)->tree; \
        s32 idx_ = *(s32 *)(tree_ + 4); \
        while (idx_ >= 0x100) { \
            s32 n_ = (r)->bits; \
            u32 v_; \
            if (n_ < 0) { \
                u32 *p_ = (r)->ptr; \
                n_ = 31; \
                (r)->ptr = p_ + 1; \
                v_ = *p_; \
                (r)->cache = v_; \
            } else { \
                v_ = (r)->cache; \
            } \
            (r)->bits = n_ - 1; \
            idx_ = *(s32 *)(tree_ + (((v_ >> n_) & 1) << 11) + idx_ * 4 + 8); \
        } \
        (out) = *(s32 *)(tree_ + idx_ * 4 + 8); \
    } while (0)

static inline s16 BR_dec(BitReader *r) {
    char *tree = (char *)r->tree;
    s32 idx = *(s32 *)(tree + 4);
    while (idx >= 0x100) {
        s32 n = r->bits;
        u32 v;
        if (n < 0) {
            u32 *p = r->ptr;
            n = 31;
            r->ptr = p + 1;
            v = *p;
            r->cache = v;
        } else {
            v = r->cache;
        }
        r->bits = n - 1;
        idx = *(s32 *)(tree + (((v >> n) & 1) << 11) + idx * 4 + 8);
    }
    return *(s32 *)(tree + idx * 4 + 8);
}

extern char lbl_801A84F0[];
extern char lbl_801A8534[];
extern s32 lbl_801FCDC8[];
void fn_801615F4(void *, int, void *);
extern char lbl_801A838C[];
extern char lbl_801FF420;
extern u16 lbl_80200058;
extern u16 lbl_8020005E;
extern void *lbl_802000E0;
s32 fn_80170C50(s32 arg0);
extern s16 lbl_80200056;
extern u16 lbl_8020005C;
extern s32 lbl_80200068;
extern s32 lbl_8020006C;
extern RefObj *lbl_80200070;
extern s32 lbl_80200074;
extern void *lbl_80200078;
extern void *lbl_8020007C;
extern void *lbl_80200080;

typedef struct HdTgt { char pad[0x18]; struct Nd *node; } HdTgt;
typedef struct Hd { char pad0[8]; u32 flags; f32 val; char pad1[8]; HdTgt *tgt; } Hd;
typedef struct R858 { char pad0[4]; u16 cnt; } R858;
typedef struct O858 { char pad0[0x10]; R858 *res; u32 flags; s32 f18; char pad1[0x64]; s32 f80; } O858;
typedef struct E858 { char pad0[8]; u32 id; s32 fC; s32 f10; char pad1[0x28]; s32 f3C; } E858;

typedef struct PoolObj {
    struct PoolObj *next;
    s32 unk4;
    f32 unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    u8 unk30;
    u8 unk31;
    s16 unk32;
    u8 pad34[0x68];
    s32 unk9C;
    s16 unkA0;
    u8 unkA2;
} PoolObj;

typedef struct RcObj RcObj;
struct RcObj {
    RcObj *next;
    RcObj *unk4;
    u8 pad8[0x2A];
    u16 refs;
    u8 pad34[0x20];
    RcObj *unk54;
    u8 pad58[0x34];
    RcObj *unk8C;
    u8 pad90[0xC];
    void (*dtor)(RcObj *);
};

typedef struct { char pad[4]; char a[0xC]; s32 unk10; } Src80156308;
typedef struct { char pad[0x1C]; u32 unk1C; } Dst80156308;

typedef struct QNode {
    struct QNode *next;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} QNode;

typedef struct QPool {
    u16 max;
    u16 pad;
    QNode *free;
} QPool;

typedef struct QList {
    u32 pad0;
    u16 count;
    u16 pad6;
    QNode *head;
} QList;
typedef struct QInit { s32 a, b, c; } QInit;
extern QInit lbl_801A6CE0;
extern void *memcpy(void *, const void *, u32);
extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;

typedef struct N8016 {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[0xA];
    struct N8016 *prev;
    struct N8016 *next;
    s32 x18;
    s32 x1C;
} N8016;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct S801587CC {
    s32 a, b, c;
    V3 v0C;
    V3 v18;
    V3 v24;
    V3 v30;
    f32 f3C, f40, f44, f48, f4C;
    s32 f50;
} S801587CC;

typedef struct PoolEnt { s32 id; s32 off; } PoolEnt;
typedef struct PoolA {
    u8 pad0[4];
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u8 pad14[0xC];
    s32 f20;
    u8 pad24[8];
    PoolEnt *f2C;
    s32 f30;
} PoolA;
typedef struct PoolB {
    u8 pad0[0xC];
    u32 fC;
    u8 pad10[0x10];
    s32 f20;
    u8 pad24[4];
    PoolEnt *f28;
    u8 pad2C[4];
    s32 f30;
} PoolB;

typedef struct Pool9100 {
    u8 pad0[0xC];
    u32 fC;
    u32 f10;
    u8 pad14[0xC];
    s32 f20;
    u8 pad24[4];
    PoolEnt *f28;
    PoolEnt *f2C;
    s32 f30;
    struct Pool9100 *next;
    s32 name;
} Pool9100;

extern s32 fn_800EEF54(s32, s32);

static inline s32 pool_name9100(Pool9100 *p, u32 i) {
    if (((s32)i < 0) || (p->f10 <= i)) {
        return 0;
    }
    return p->f30 + p->f2C[i].off;
}

static inline s32 pool_id9100(Pool9100 *p, s32 name) {
    u32 j;
    for (j = 0; j < p->fC; j++) {
        if (fn_800EEF54(p->f30 + p->f28[j].off, name) == 0) {
            return p->f20 + p->f28[j].id;
        }
    }
    return 0;
}

typedef struct N80165 {
    u8 pad0[2];
    u16 h2;
    u16 pad4;
    u16 h6;
    s32 w8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[0xC];
    f32 f2C;
    u8 pad30[0xC];
    u8 data3C[1];
} N80165;

typedef struct VT58 { s32 pad0; void (*cb)(void *); } VT58;
typedef struct Own { u8 pad0[0x50]; s32 cnt; u8 pad54[4]; VT58 *vt; } Own;
typedef struct Emitter { struct Emitter *next; u8 pad4[0x19]; u8 id; u8 pad1e[0x6A]; Own *own; void *x8c; } Emitter;
typedef struct E2 { struct E2 *next; u32 flags; u8 pad8[0x11]; u8 id; u8 pad1a[2]; u16 x1c; u16 x1e; u8 pad20[0x68]; Own *own; void *x8c; } E2;
typedef struct RO { u8 pad0[2]; u16 idx; u16 u4; u16 u6; s32 u8; f32 uC; f32 u10; f32 u14; f32 u18; f32 u1C; u8 pad20[0xC]; f32 u2C; u8 pad30[0xC]; u8 u3C[1]; } RO;
extern u8 lbl_801FC678[];
extern f32 lbl_80201EE8;
typedef struct N80165B { u8 pad0[0x16]; u16 h16; } N80165B;

typedef struct N164 { u8 pad0[3]; u8 idx; u8 pad4; u8 prio; u8 pad6[0xE]; struct N164 *link; u32 pad18; s32 val; } N164;
extern f32 lbl_80201D38;
extern f64 lbl_80201D30;
extern f32 lbl_80201D48;
extern f32 lbl_80201D4C;
extern f64 lbl_80201D50;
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
typedef struct Q170 {
    u16 id; u8 idx; u8 b3; u8 pri; u8 b5; u8 b6; u8 b7;
    struct Q170 *next; struct Q170 *prev;
    s32 x10, x14, x18, x1c, x20, x24, x28, x2c, x30;
} Q170;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
typedef struct F8015 { void (**vt)(void); u32 flags; void *p8; void *pC; s16 s10; s16 s12; struct F8015 *parent; struct F8015 *next; struct F8015 *c1C; int i20; int i24; } F8015;
typedef struct N162 { u16 id; u8 pad; u8 idx; int a; int b; int c; struct N162 *next; struct N162 *prev; } N162;
typedef struct N155 { struct N155 *next; unsigned key; int val; } N155;
typedef struct R155 { u16 pad; u16 pad2; u16 pad3; u16 cnt; } R155;
typedef struct O155 { struct O155 *next; int a; R155 *res; } O155;
typedef struct E155 { int a; unsigned id; } E155;
typedef struct S552 { struct S552 *next; u32 flags; R155 *res; O155 *c; } S552;
typedef struct T552 { struct T552 *next; int a; struct { int a; E155 *id; } *res; } T552;
extern void fn_80155D2C(O155 *o, E155 *e);

typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;

typedef struct { u8 p0[0xc]; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; } St801F9A68;
typedef struct { u8 p0[8]; u16 f8; u8 pA[6]; u16 f10; u8 p12[6]; u8 f18; u8 f19; } St801FAEA0;
extern ListNode80164 *lbl_80200010;
extern ListNode80164 *fn_801579CC(ListNode80164 *, void *);
extern void fn_80164754(u32 arg0, s32 arg1);
typedef struct Pair801648A8 { s32 cnt; s32 val; } Pair801648A8;
typedef struct Txt801648A8 {
    struct Txt801648A8 *next;
    s32 type;
    Pair801648A8 p[1];
} Txt801648A8;
typedef struct Obj801648A8 { void **vt; } Obj801648A8;
typedef struct Lst801648A8 { struct Lst801648A8 *next; Obj801648A8 *obj; } Lst801648A8;
extern u8 lbl_801FF3E8[4];
extern const u32 lbl_80201E98;
extern const f32 lbl_80201E9C, lbl_80201EA0, lbl_80201EA4, lbl_80201EA8, lbl_80201EAC;
extern const f64 lbl_80201EB0;
extern const f32 lbl_80201EB8, lbl_80201EBC, lbl_80201EC0;
typedef struct ObjF801648A8 { struct Txt801648A8 *(*f)(void *); } ObjF801648A8;
extern M2C_UNK lbl_801FF0D0;
extern M2C_UNK lbl_801FF0D8;
typedef struct E801738C0 {
    u8 pad0[4];
    s32 p;
    u16 h;
    u16 rows;
    u16 c;
    u8 pad1[0x28 - 0xe];
    u16 w;
    u8 pad2[0x38 - 0x2a];
} E801738C0;
typedef struct N8014EF5C {
    struct N8014EF5C *next;
    u32 w;
} N8014EF5C;
typedef struct O8014EF5C {
    u8 pad[0x14];
    u32 flags;
    N8014EF5C *list;
} O8014EF5C;
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
extern M2C_UNK lbl_801FF158;
extern u8 lbl_801A68DC[];
extern void fn_8016164C(void *, s32, void *);
extern void fn_8014D808(void *);
typedef struct Nd { u8 pad0[8]; struct Nd *next; struct Nd *parent; struct Nd *child; u32 flags; s32 val; } Nd;
typedef struct N8014EEB0 {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x10];
    struct N8014EEB0 *next;
} N8014EEB0;
typedef struct Obj141EDC Obj141EDC;
struct Obj141EDC {
    void **vtbl;
    u16 cnt;
    u16 pad;
    s32 unk8;
    Obj141EDC *next;
};
void fn_801417DC(Obj141EDC *);
static inline int dec141EDC(Obj141EDC *o) {
    int r;
    if (o->cnt == 0xFFFF) {
        r = 1;
    } else {
        u16 c = o->cnt;
        o->cnt = c - 1;
        r = (c == 0);
    }
    return r;
}
static inline int decU16(u16 *p, u32 lim) {
    int r;
    if (*p == lim) {
        r = 1;
    } else {
        u16 c = *p;
        *p = c - 1;
        r = (c == 0);
    }
    return r;
}
typedef struct LNode141D4C {
    struct LNode141D4C *next;
    struct { u8 pad[8]; u16 flags; } *data;
} LNode141D4C;
typedef struct LNode14179C {
    u8 pad[0xC];
    struct LNode14179C *next;
} LNode14179C;
void fn_8014167C(void *);
typedef struct Obj14167C { void *vt; u16 cnt; u16 pad; u16 pad8; u16 prio; } Obj14167C;
typedef struct LNode14167C { struct LNode14167C *next; struct { u8 pad[0xA]; u16 prio; } *data; } LNode14167C;
typedef struct S13F7BC { u32 flags; f32 f4; void *p8; void *pC; } S13F7BC;
typedef struct D13F7BC { u32 flags; u8 pad4[0x10]; void *p14; void *p18; } D13F7BC;
static inline void orFlags13F7BC(D13F7BC *d, u32 v) {
    if (d != 0) {
        d->flags |= v;
    }
}
static inline u8 prio14167C(Obj14167C *p) {
    extern u8 lbl_801FF0DC, lbl_801FF0E4;
    if (p == 0) {
        fn_801615F4(&lbl_801FF0DC, 0x164, &lbl_801FF0E4);
    }
    return p->prio;
}
void fn_801437A8(void *arg0, s32 arg1);
void fn_801436D0(void *arg0, s32 arg1);
void fn_8014373C(void *arg0, s32 arg1);
void fn_80143814(void *arg0, s32 arg1);
void fn_80144C2C(void *arg0, f32 farg0);
void fn_80144EEC(void *arg0, f32 farg0);
void fn_80144F14(void *arg0, f32 farg0);
void fn_80144888(void *arg0, f32 farg0);
void fn_80143D30(void *arg0, void *arg1);
void fn_80103514(void *arg0, void *arg1, void *arg2, void *arg3);
s32 fn_80144210(void *arg0);
void fn_801450D8(void *arg0, s32 arg1);
void fn_801450F0(void *arg0, s32 arg1);

typedef struct Node8016360C {
    u8 pad0[0x10];
    struct Node8016360C *next;
    u8 pad14[8];
    void (*cb)(struct Node8016360C *, s32);
} Node8016360C;
extern void *lbl_801FFFD4;
extern u8 *lbl_801FFFE4;
extern u64 fn_800EC534(u64, s32);
typedef struct LNode { struct LNode *next; u8 val; } LNode;
typedef struct N162C {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[10];
    struct N162C *next;
    struct N162C *prev;
} N162C;
typedef struct E146 { u32 id; u32 pad; } E146;
typedef struct R146 { u16 pad0[3]; u16 cnt; } R146;
typedef struct N146 { struct N146 *next; R146 *res; } N146;
typedef struct O146 { struct O146 *next; N146 *list; } O146;
typedef struct { s32 a, b, c; } V144324;
typedef struct { u32 pad0[2]; u32 flags; } F144210;
typedef struct { u8 pad0[8]; u32 flags; F144210 *a; F144210 *b; } O144210;
static inline s32 chk144210(F144210 *o) {
    s32 t = 0;
    if (o != NULL && (o->flags & 2)) {
        t = 1;
    }
    return t;
}
typedef struct { s32 id; s32 a; s32 b; s32 c; u8 d; u8 pad[7]; } Ent147468;
typedef struct { s32 w[4]; } Q4_80144F78;
typedef struct { s32 w[2]; } Q2_80144F40;
typedef struct Obj80139708 {
    void **vt;
    struct Obj80139708 *next;
} Obj80139708;
typedef struct Node80139708 {
    char pad[8];
    Obj80139708 *obj;
    Obj80139708 *list;
} Node80139708;
extern char lbl_801A53A0[];
extern char lbl_801A7620[];
void fn_8013F9C8(s32 arg0);
extern char lbl_801A54C0[];
extern u32 lbl_801FFE50;
extern u32 lbl_801FFE54;
void fn_8015AEB4(void *, int);
void fn_80157B9C(void *);
void fn_8013F8EC(void *);
void fn_80139AF4(Obj139AF4 *, int, f32 *);
typedef struct { u8 p0[4]; s32 f4, f8, fC; f32 f10, f14, f18; s32 f1C, f20, f24, f28, f2C, f30, f34, f38; u8 f3C, f3D; u8 p3E[2]; s32 f40; f32 f44; s32 f48, f4C, f50, f54, f58; } Src80139EC4;
typedef struct { u8 p0[8]; s32 f8, fC, f10, f14; f32 f18, f1C, f20; u8 p24[4]; s32 f28, f2C, f30, f34, f38, f3C, f40, f44; u8 f48, f49; u8 p4A[2]; s32 f4C; f32 f50; s32 f54, f58, f5C, f60, f64; u8 p68[8]; u8 f70; u8 p71[0x37]; s32 fA8; } Dst80139EC4;
s32 fn_80139EC4(Dst80139EC4 *, Src80139EC4 *);
void **fn_80139FEC(void **arg0);
s32 fn_8013A084(void *arg0);
s32 fn_8013A0D8(void *arg0);
void fn_8014F6B4(s32 arg0);
void fn_8013A1FC(S8013A1FC *p);
void fn_8013B364(char *, int, int, int *, int *, int);
void fn_8013C62C(void *);
void fn_8013C6E8(void *);
void fn_801543A0(void *, int, int);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
typedef struct Pool {
    char pad0[0x14];
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    struct Pool *unk28;
} Pool;
typedef struct N8013EE44 {
    char pad0[8];
    struct N8013EE44 *next;
    char pad1[0x4C];
    u32 unk58;
} N8013EE44;
typedef struct N8013B9C0 {
    char pad0[8];
    struct N8013B9C0 *next;
    u32 fC;
    u32 f10;
    u32 f14;
    char pad18[0x34];
    u32 f4C;
    char pad50[0x54];
    s32 fA4;
} N8013B9C0;
s32 fn_8013B9C0(void *);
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
extern void fn_8014A620(N8014A620 *, N8014A620 *, N8014A620 *, N8014A620 *);
static inline void walk8014A620(N8014A620 *p, N8014A620 *a, N8014A620 *b, N8014A620 *e) {
    N8014A620 *d;
    if (!(p->f14 & 0x1000)) {
        d = p->f10;
        a = a != NULL ? a->f0 : NULL;
        b = b != NULL ? b->f0 : NULL;
        e = e != NULL ? e->f0 : NULL;
        while (d != NULL) {
            fn_8014A620(d, a, b, e);
            d = d->f8;
            a = a != NULL ? a->f4 : NULL;
            b = b != NULL ? b->f4 : NULL;
            e = e != NULL ? e->f4 : NULL;
        }
    }
}
s32 fn_8015DDEC(void *, void *, void *);
void fn_8015E090(void *);
void *fn_8015B710(void *, int, int);
typedef struct Node8014595C {
    struct Node8014595C *next;
} Node8014595C;
typedef struct List8013F2B8 {
    char pad[8];
    struct List8013F2B8 *next;
} List8013F2B8;
typedef struct Node8013A978 {
    char pad0[8];
    struct Node8013A978 *next;
    s32 fC;
    char pad10[0x3C];
    u32 f4C;
    char pad50[0x54];
    s32 fA4;
} Node8013A978;
typedef struct Glob8013A978 {
    char pad0[0x16C];
    s32 f16C, f170, f174, f178, f17C;
    char pad180[0x60];
    s32 f1E0, f1E4, f1E8, f1EC, f1F0, f1F4, f1F8;
    char pad1FC[0x18];
    u8 f214;
    char pad215[7];
    s32 f21C;
} Glob8013A978;
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;

typedef struct {
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
} S_8013D7D8;

s32 fn_8013D9F8(u32);
s32 fn_8013DD34();
void fn_8013D738(void);
s32 fn_8013D774(void);
s32 fn_8013D77C(void);
void fn_8013D7A8(void);
void fn_8013D7D8(S_8013D7D8 *);
void fn_8013DC68(void);
void fn_8013C9F4(s32, s32);
void fn_8013C7DC(s32);

typedef struct Node8013 {
    struct Node8013 *next;
    s32 unk4;
    s32 unk8;
} Node8013;

extern s32 lbl_801FFEA4;
extern s32 lbl_801FFEA0;
extern void fn_8013D320(void *);

#pragma dont_inline on
void fn_801391C8(s32 arg0) {
    extern s32 lbl_801FFE4C;
    lbl_801FFE4C = arg0;
}
#pragma dont_inline reset

void fn_801391D0(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) |= arg1;
    }
}

void fn_801391E8(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x14) &= ~arg1;
    }
}

void fn_80139200(void *a, void *b, void *c) {
    void fn_8014683C(s32, s32);
    void fn_8013DFF8(s32, void *);
    void *p;
    void *q;
    void *r;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b, r = c; p != NULL; p = M2C_FIELD(p, void **, 4), q = (q != NULL) ? M2C_FIELD(q, void **, 0) : NULL, r = (r != NULL) ? M2C_FIELD(r, void **, 0) : NULL) {
        if (p != NULL) {
            fn_8014683C(M2C_FIELD(p, s32 *, 0xC), r != NULL ? M2C_FIELD(r, s32 *, 4) : 0);
            fn_8013DFF8(M2C_FIELD(p, s32 *, 8), q);
        }
    }
}

void fn_801392B8(void *a, s32 arg1, f32 farg0) {
    void fn_801468D0(s32, s32, f32);
    void fn_8013E060(s32, s32, f32);
    void *p;
    if (a == NULL) {
        return;
    }
    for (p = a; p != NULL; p = M2C_FIELD(p, void **, 4)) {
        if (p != NULL) {
            fn_801468D0(M2C_FIELD(p, s32 *, 0xC), arg1, farg0);
            fn_8013E060(M2C_FIELD(p, s32 *, 8), arg1, farg0);
        }
    }
}

void fn_80139338(void *arg0) {
    extern void fn_8013F5B0(s32, void *, s32);
    extern void fn_80146990(void *);
    extern void fn_8013E2D8(void *);
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = ((void **)p)[1]) {
            if (p != NULL) {
                fn_8013F5B0(((s32 *)p)[4], p, ((s32 *)((void **)p)[0])[0x44 / 4]);
                fn_80146990(((void **)p)[3]);
                fn_8013E2D8(((void **)p)[2]);
            }
        }
    }
}

s32 fn_801393A4(u8 *arg0, u8 *arg1) {
    extern void OSReport(const char *, ...);
    extern void fn_8016164C(void *, s32, void *);
    extern void **fn_801394B4(void **);
    extern void **fn_8013E3C0(void **);
    extern void **fn_80146C94(void **);
    extern char lbl_801A53E8[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF038;
    u32 *obj;
    *(void ***)(arg0 + 4) = fn_801394B4(*(void ***)(arg1 + 4));
    *(void ***)(arg0 + 8) = fn_8013E3C0(*(void ***)(arg1 + 8));
    *(void ***)(arg0 + 0xC) = fn_80146C94(*(void ***)(arg1 + 0xC));
    obj = *(u32 **)(arg0 + 8);
    if (obj != NULL) {
        switch (obj[1] & 0x60000000) {
        case 0:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 2;
            }
            break;
        case 0x40000000:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 8;
            }
            break;
        case 0x60000000:
            if (arg0 != NULL) {
                *(u32 *)(arg0 + 0x14) = (*(u32 *)(arg0 + 0x14) & 0xFFFFFFF1) | 4;
            }
            break;
        default:
            OSReport(lbl_801A53E8);
            fn_8016164C(&lbl_801FF030, 0x13F, &lbl_801FF038);
            break;
        }
    }
    return 0;
}

#pragma dont_inline on
void **fn_801394B4(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_801395C0();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    void **var_r31;

    if (arg0 == NULL) {
        return NULL;
    }
    if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
        var_r31 = fn_801395C0();
    } else {
        var_r31 = fn_8015B08C();
        if (var_r31 == NULL) {
            fn_801615F4(&lbl_801FF030, 0x181, &lbl_801FF03C);
        }
    }
    ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
    return var_r31;
}
#pragma dont_inline reset

void fn_8013954C(void **arg0) {
    void **next;
    while (arg0 != NULL) {
        next = (void **) arg0[1];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)arg0[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)arg0[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *fn_801395C0(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A53A0[];
    extern M2C_UNK lbl_801FF030;
    extern M2C_UNK lbl_801FF03C;
    extern char *lbl_801FFE48;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFE48 ? lbl_801FFE48 : lbl_801A53A0);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF030, 0x214, &lbl_801FF03C);
    }
    return var_r31;
}

void fn_8013961C(void **arg0, void **arg1) {
    extern void fn_80146EF8();
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            fn_80146EF8(arg0[3], arg1[3]);
        }
        arg0 = (void **) arg0[1];
        arg1 = (void **) arg1[1];
    }
}

void fn_80139688(void *arg0, s32 *arg1, s32 *arg2) {
    extern void fn_80147018(s32, s32 *, s32 *);
    s32 sp18;
    s32 sp14;
    s32 a = 0;
    s32 b = 0;
    while (arg0 != NULL) {
        fn_80147018(M2C_FIELD(arg0, s32 *, 0xC), &sp18, &sp14);
        arg0 = M2C_FIELD(arg0, void **, 4);
        a += sp18;
        b += sp14;
    }
    if (arg1 != NULL) {
        *arg1 = a;
    }
    if (arg2 != NULL) {
        *arg2 = b;
    }
}

extern char lbl_801A53A0[];
extern char lbl_801A7620[];
extern u32 lbl_801FFE48;
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8013F144(void **);
void fn_80146D2C(void *);
void fn_8013F8EC(void *);
void fn_8013DFC0(s32);
s32 fn_801393A4(u8 *, u8 *);
void fn_80139708(void *self, int a, int b, u32 c);
void fn_801397C0(void *self);
void fn_8013981C(u32 self);
void fn_80139708(void *arg, int a, int b, u32 c) {
    Node80139708 *self = arg;
    Obj80139708 *p;
    u32 flag;
    fn_8013DFC0((s32)self->obj);
    flag = c & 0x4000000;
    if (flag == 0) {
        (*(void (**)(void *, u32))((char *)self->obj->vt + 0x3C))(self->obj, c);
    }
    p = self->list;
    while (p != 0) {
        (*(void (**)(void *, int, int, u32))((char *)p->vt + 0x3C))(p, a, b, c);
        p = p->next;
    }
    if (flag == 0) {
        (*(void (**)(void *, u32))((char *)self->obj->vt + 0x50))(self->obj, c);
    }
    fn_8013DFC0(0);
}

void fn_801397C0(void *self) {
    fn_8013F144(*(void ***)((char *)self + 8));
    fn_80146D2C(*(void **)((char *)self + 0xC));
    fn_8013F8EC(*(void **)((char *)self + 0x10));
    (*(void (**)(void *))(*(char **)(lbl_801A53A0 + 0x14) + 0x30))(self);
}

extern char lbl_801A53A0[];
extern u32 lbl_801FFE48;
void fn_8013F144(void **);
void fn_80146D2C(void *);
void fn_8013DFC0(s32);
void fn_80139708(void *self, int a, int b, u32 c);
void fn_801397C0(void *self);
void fn_8013981C(u32 self);
void fn_8013981C(u32 self) {
    if (self == lbl_801FFE48) {
        lbl_801FFE48 = 0;
    }
    (*(void (**)(u32))(*(char **)(lbl_801A53A0 + 0x14) + 0x38))(self);
}

void fn_80139864(void) {
    fn_8015A960(lbl_801A53A0, lbl_801A7620, lbl_801A53A0 + 0xFC, lbl_801A53A0 + 0x114, 0x48, 0x18);
    *(void **)(lbl_801A53A0 + 0x30) = fn_801397C0;
    *(void **)(lbl_801A53A0 + 0x38) = fn_8013981C;
    *(void **)(lbl_801A53A0 + 0x3C) = fn_80139708;
    *(void **)(lbl_801A53A0 + 0x40) = fn_801393A4;
}

void fn_801398E0(S9E0 *obj, S9E0Src *list) {
    S9E0Src *src;
    s32 i;
    s32 j;
    s32 key;
    if (obj == NULL) {
        return;
    }
    key = obj->fC;
    while (list != NULL) {
        if (list->f4 == key) {
            src = list;
            goto found;
        }
        list = list->next;
    }
    src = NULL;
found:
    if (src == NULL) {
        return;
    }
    if ((u32)obj->f64 != 0) {
        fn_8013F8EC((void *)obj->f64);
    }
    obj->f64 = fn_8013F7BC(src->f8);
    obj->f68 = src->fC;
    if (obj->f6C != NULL) {
        for (i = 0; (u32)obj->f6C[i] != 0; i++) {
            fn_8013C52C(obj->f6C[i]);
        }
        fn_80157B9C(obj->f6C);
    }
    if (src->f16 != 0) {
        obj->f6C = (s32 *)fn_80157BD0((src->f16 + 1) * 4);
        for (j = 0; j < src->f16; j++) {
            obj->f6C[j] = fn_8013A084((void *)src->f10[j]);
        }
        obj->f6C[j] = 0;
    } else {
        obj->f6C = NULL;
    }
    obj->f70 = 0xFF;
}

#pragma dont_inline on
void fn_80139A28(s32 arg0, s32 arg1) {
    u32 p;
    if ((u32)arg0 != 0) {
        for (p = arg0; p != 0; p = *(u32 *)(p + 8)) {
            fn_801398E0((S9E0 *)p, (S9E0Src *)arg1);
        }
    }
}

void fn_80139A80(s32 a, s32 b, f32 farg0) {
    extern void fn_8013F570(void *, f32);
    u32 arg0 = a;
    u32 arg1 = b;
    u32 p;
    if (arg0 != 0) {
        for (p = arg0; p != 0; p = M2C_FIELD(p, u32 *, 8)) {
            if (p != 0 && (arg1 & 0x10) != 0) {
                fn_8013F570(M2C_FIELD(p, void **, 0x64), farg0);
            }
        }
    }
}

#pragma dont_inline off

void fn_80139AF4(Obj139AF4 *obj, int idx, f32 *val) {
    extern char lbl_801FF048;
    if (obj == 0) return;
    switch (idx) {
    case 1: {
        void **t;
        if (obj->f68 == 0) fn_801615F4(&lbl_801FF048, 0x115, lbl_801A550C);
        t = (void **)obj->f68;
        if (t[(s32)*val] != 0) {
            obj->f58 = (void **)t[(u32)*val];
        }
        break;
    }
    case 10:
        if (obj->f6C != 0) obj->f70 = (s32)*val;
        break;
    case 9:
        obj->f50 = *val;
        break;
    case 6: obj->f18 = *val; goto flag;
    case 7: obj->f1C = *val; goto flag;
    case 8: obj->f20 = *val; goto flag;
    case 2: obj->f34 = *val; goto flag;
    case 3: obj->f38 = *val; goto flag;
    case 4: obj->f28 = *val; goto flag;
    case 5:
        obj->f2C = *val;
    flag:
        obj->flags4C |= 0x80000000;
        break;
    case 11:
        if (obj->f60 != 0) obj->f60[1] = *val;
        break;
#define CB(n, o) case n: if (obj->fA8 != 0) obj->fA8[o] = (s32)(lbl_80201AA0 * *val); break;
    CB(12, 0x10) CB(13, 0x11) CB(14, 0x12) CB(15, 0x13) CB(16, 0x14) CB(17, 0x15)
    CB(18, 0x16) CB(19, 0x17) CB(20, 0x18) CB(21, 0x19) CB(22, 0x1A) CB(23, 0x1B)
    case 24:
        obj->f50 = *val;
        break;
    }
}

void fn_80139E68(void *arg0) {
    extern void fn_8013F5B0(s32, void *, s32);
    void *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 8)) {
            if (p != NULL) {
                fn_8013F5B0(M2C_FIELD(p, s32 *, 0x64), p, M2C_FIELD(M2C_FIELD(p, void **, 0), s32 *, 0x48));
            }
        }
    }
}

s32 fn_80139EC4(Dst80139EC4 *arg0, Src80139EC4 *arg1) {
    arg0->f8 = (s32)fn_80139FEC((void **)arg1->f4);
    arg0->fC = arg1->f8;
    arg0->f10 = arg1->fC;
    arg0->f14 = 0x3C;
    arg0->f18 = arg1->f10;
    arg0->f1C = arg1->f14;
    arg0->f20 = arg1->f18;
    *(Pair8 *)&arg0->f28 = *(Pair8 *)&arg1->f1C;
    arg0->f30 = arg1->f24;
    *(Pair8 *)&arg0->f34 = *(Pair8 *)&arg1->f28;
    arg0->f3C = arg1->f30;
    arg0->f40 = arg1->f34;
    arg0->f44 = arg1->f38;
    arg0->f48 = arg1->f3C;
    arg0->f49 = arg1->f3D;
    arg0->f4C = arg1->f40;
    arg0->f50 = arg1->f44;
    arg0->f54 = arg1->f48;
    arg0->f58 = arg1->f4C;
    arg0->f5C = fn_8013A084((void *)arg1->f50);
    arg0->f60 = arg1->f54;
    arg0->f64 = 0;
    arg0->f4C |= 0x80000000;
    arg0->f70 = 0xFF;
    arg0->fA8 = fn_8013A0D8((void *)arg1->f58);
    fn_8014F6B4(2);
    return 0;
}

void **fn_80139FEC(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void *fn_8013C444(void);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF048;
    extern char lbl_801FF050;
    void **var_r31;
    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8013C444();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF048, 0x1DE, &lbl_801FF050);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

s32 fn_8013A084(void *arg0) {
    s32 r;
    if (arg0 != 0) {
        r = fn_8013C4D4();
        memcpy((void *)r, arg0, 0x10);
        return r;
    }
    return 0;
}

s32 fn_8013A0D8(void *arg0) {
    s32 r;
    if (arg0 != 0) {
        r = fn_8013C558();
        memcpy((void *)r, arg0, 0x20);
        return r;
    }
    return 0;
}

extern char lbl_801A5580[];
u32 *fn_8013A12C(u32 *arg0, u32 arg1) {
    u32 *n;
    if (arg0 == NULL) {
        n = (u32 *)lbl_801FFE54;
    } else {
        n = (u32 *)arg0[2];
    }
    while (n != NULL) {
        if ((n[0x4C / 4] & 0xF) == arg1) {
            return n;
        }
        n = (u32 *)n[2];
    }
    return NULL;
}

s32 fn_8013A168(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    switch (arg0) {
    case 0: return 0x40;
    case 1: return 0x43;
    case 2: return 0x46;
    case 3: return 0x49;
    case 4: return 0x4C;
    case 5: return 0x4F;
    case 6: return 0x52;
    case 7: return 0x55;
    }
    fn_8016164C(&lbl_801FF048, 0x249, lbl_801A5580);
    return 0;
}

void fn_8013A1FC(S8013A1FC *p) {
    extern char lbl_801A55B8[];
    extern M2C_UNK lbl_801FF048;
    extern float lbl_80201AA4, lbl_80201AA8, lbl_80201AAC;
    extern void fn_80102FE4(void *, void *, void *);
    extern void fn_80103414(void *, float, float, float);
    extern void fn_80103448(void *, float, float, float);
    extern void fn_801536A0(void *, float *);
    extern void fn_801615F4(void *, int, void *);
    char sp30[0x40];
    float sp20[4];
    float sp14[3];
    float sp8[2];
    float a, b, c, d, e;
    int ok = 0;
    if (p->b48 != 0 && p->b49 != 0) ok = 1;
    if (ok == 0) fn_801615F4(&lbl_801FF048, 0x258, lbl_801A55B8);
    if (__fabsf(p->f28) < lbl_80201AA4) a = lbl_80201AA8; else a = (float)p->b48 / p->f28;
    if (__fabsf(p->f2c) < lbl_80201AA4) b = lbl_80201AA8; else b = (float)p->b49 / p->f2c;
    c = p->f30;
    sp14[0] = p->f18;
    sp14[1] = p->f1c;
    sp14[2] = -p->f20;
    e = -p->f34;
    if (p->i44 == 2) d = lbl_80201AAC / ((float)p->b49 / p->f2c); else d = lbl_80201AA8;
    fn_80103414(p->m74, e, -(p->f38 + d), p->f3c);
    fn_801536A0(sp30, sp14);
    fn_80102FE4(sp30, p->m74, p->m74);
    fn_80103448(sp30, a, b, c);
    fn_80102FE4(sp30, p->m74, p->m74);
}

void fn_8013A3B0(u8 *arg0) {
    extern void fn_80102FE4(void *, void *, void *);
    extern void fn_801038DC(void *, void *, void *);
    extern void fn_80103B98(void *, void *);
    extern void fn_8011DD18();
    extern void fn_80140A70(void *, void *);
    extern void *fn_80141D4C();
    extern void *fn_801442C0();
    extern s32 fn_80145108(void);
    extern void fn_801615F4();
    extern f32 lbl_801A55DC;
    extern f32 lbl_80201AA8, lbl_80201AAC, lbl_80201AB8, lbl_80201ABC, lbl_80201AC0;
    extern f64 lbl_80201AC8;
    extern char lbl_801FF048, lbl_801FF058;
    f32 m[12];
    f32 v[3];
    f32 p[3];
    f32 q[12];
    f32 s10[12];
    s32 pad;
    u8 *self = arg0;
    u32 t = *(u32 *)(self + 0x4C);
    if ((t & 0xF) != 4) {
        if (t & 0x80000000) {
            (*(void (**)(void *))(*(u8 **)self + 0x3C))(self);
            *(u32 *)(self + 0x4C) &= 0x7FFFFFFF;
        }
        t = *(u32 *)(self + 0x4C);
        switch (t & 0xF) {
        case 1:
            m[0] = lbl_80201AB8 * *(f32 *)(self + 0x74);
            m[1] = lbl_80201ABC * *(f32 *)(self + 0x78);
            m[2] = lbl_80201AA8;
            m[3] = *(f32 *)(self + 0x80) + (*(f32 *)(self + 0x7C) + (lbl_80201AB8 * *(f32 *)(self + 0x74) + lbl_80201AB8 * *(f32 *)(self + 0x78)));
            m[4] = lbl_80201AB8 * *(f32 *)(self + 0x84);
            m[5] = lbl_80201ABC * *(f32 *)(self + 0x88);
            m[6] = lbl_80201AA8;
            m[7] = *(f32 *)(self + 0x90) + (*(f32 *)(self + 0x8C) + (lbl_80201AB8 * *(f32 *)(self + 0x84) + lbl_80201AB8 * *(f32 *)(self + 0x88)));
            m[8] = lbl_80201AB8 * *(f32 *)(self + 0x94);
            m[9] = lbl_80201ABC * *(f32 *)(self + 0x98);
            m[10] = lbl_80201AA8;
            m[11] = *(f32 *)(self + 0xA0) + (*(f32 *)(self + 0x9C) + (lbl_80201AB8 * *(f32 *)(self + 0x94) + lbl_80201AB8 * *(f32 *)(self + 0x98)));
            fn_8011DD18(m, *(s32 *)(self + 0x14), 0);
            return;
        case 2: {
            void *a = fn_80141D4C(1);
            if (a != NULL) {
                u8 *b = (u8 *)fn_80145108();
                if (b == NULL) {
                    fn_801615F4(&lbl_801FF048, 0x2B3, &lbl_801FF058);
                }
                fn_80140A70(a, v);
                fn_801038DC(b + 0x54, v, v);
                v[2] += lbl_80201AC0;
                fn_80103B98(v, p);
                p[0] = p[0] * lbl_80201AC8;
                p[1] = p[1] * lbl_80201AC8;
                p[2] = p[2] * lbl_80201AC8;
                q[0] = *(f32 *)(self + 0x74) * p[0];
                q[1] = *(f32 *)(self + 0x74) * p[1];
                q[2] = *(f32 *)(self + 0x74) * p[2];
                q[3] = lbl_80201AB8 * *(f32 *)(self + 0x74) + *(f32 *)(self + 0x80);
                q[4] = *(f32 *)(self + 0x84) * p[0];
                q[5] = *(f32 *)(self + 0x84) * p[1];
                q[6] = *(f32 *)(self + 0x84) * p[2];
                q[7] = lbl_80201AB8 * *(f32 *)(self + 0x84) + *(f32 *)(self + 0x90);
                q[10] = lbl_80201AA8;
                q[9] = lbl_80201AA8;
                q[8] = lbl_80201AA8;
                q[11] = lbl_80201AAC;
                fn_8011DD18(q, *(s32 *)(self + 0x14), 0);
                return;
            }
            fn_8011DD18(&lbl_801A55DC, *(s32 *)(self + 0x14), 0);
            return;
        }
        case 3:
            fn_80145108();
            fn_80102FE4(self + 0x74, fn_801442C0(), s10);
            fn_8011DD18(s10, *(s32 *)(self + 0x14), 0);
            return;
        default:
            if (t & 0x01000000) {
                fn_8011DD18(self + 0x74, *(s32 *)(self + 0x14), 1);
                return;
            }
            fn_8011DD18(self + 0x74, *(s32 *)(self + 0x14), 0);
            break;
        }
    }
}

extern void fn_80118E40(s32, s32, s32, s32, s32, s32);
static inline void fn_8013A6DC_sub(N8013A6DC *p, u32 flags, u32 flag) {
    switch (flags & 0xF) {
    case 3:
        fn_80118E40(p->fA4, 0, 0, 0, 0, p->f14);
        break;
    case 1:
    case 2:
        fn_80118E40(p->fA4, 0, 1, 0x1E, 1, p->f14);
        break;
    default:
        if (flag != 0) {
            fn_80118E40(p->fA4, 1, p->f10, p->f14, 0, 0x7D);
        } else {
            fn_80118E40(p->fA4, 1, p->f10, 0x3C, 0, p->f14);
        }
        break;
    }
}
void fn_8013A6DC(N8013A6DC *p) {
    extern void fn_80118E40(s32, s32, s32, s32, s32, s32);
    extern s32 fn_8013BF9C(u32);
    extern s32 fn_8014073C(void);
    extern s32 lbl_801A560C[];
    s32 *tbl = lbl_801A560C;
    N8013A6DC *cur = p;
    s32 i;
    for (; cur != 0; cur = cur->next) {
        u32 flags;
        u32 flag;
        s32 bits;
        if (cur->fC == 0xFF) continue;
        flags = cur->f4C;
        flag = flags & 0x01000000;
        if (flag != 0) {
            switch (flags & 0xF) {
            case 3:
                fn_80118E40(cur->fA4, 0, 0, 0, 0, cur->f14);
                break;
            case 1:
            case 2:
                fn_80118E40(cur->fA4, 0, 1, 0x1E, 1, cur->f14);
                break;
            default:
                if (flag != 0) {
                    fn_80118E40(cur->fA4, 1, cur->f10, cur->f14, 0, 0x7D);
                } else {
                    fn_80118E40(cur->fA4, 1, cur->f10, 0x3C, 0, cur->f14);
                }
                break;
            }
            bits = fn_8014073C();
            for (i = 0; i < 8; i++) {
                if (bits & (1 << i)) break;
            }
            if (i >= 8) i = 0;
            fn_80118E40(cur->fA4 + 1, tbl[i], fn_8013BF9C(cur->fA4), 0x3C, 0, 0x7D);
        } else if ((flags & 0xF) == 4) {
            fn_80118E40(cur->fA4, 0xA, cur->f10, 0x3C, 0, 0x7D);
        } else {
            switch (flags & 0xF) {
            case 3:
                fn_80118E40(cur->fA4, 0, 0, 0, 0, cur->f14);
                break;
            case 1:
            case 2:
                fn_80118E40(cur->fA4, 0, 1, 0x1E, 1, cur->f14);
                break;
            default:
                if (flag != 0) {
                    fn_80118E40(cur->fA4, 1, cur->f10, cur->f14, 0, 0x7D);
                } else {
                    fn_80118E40(cur->fA4, 1, cur->f10, 0x3C, 0, cur->f14);
                }
                break;
            }
        }
    }
}

void fn_8013A978(Node8013A978 *node) {
    extern char lbl_801A54C0[];
    Glob8013A978 *g = (Glob8013A978 *)lbl_801A54C0;
    for (; node != NULL; node = node->next) {
        if (node->fC == 0xFF) {
            continue;
        }
        if (node->f4C & 0x01000000) {
            *(s32 *)(lbl_801A54C0 + 0x1E8) = fn_8013D77C();
            *(s32 *)(lbl_801A54C0 + 0x1EC) = node->fA4;
            g->f1F0 = node->fC;
            *(s32 *)(lbl_801A54C0 + 0x1F8) = 0;
            *(s32 *)(lbl_801A54C0 + 0x21C) = 0;
            *(u8 *)(lbl_801A54C0 + 0x214) = 0;
            fn_8013D7D8((S_8013D7D8 *)&g->f1E0);
            *(s32 *)(lbl_801A54C0 + 0x1E8) = fn_8013D77C();
            *(s32 *)(lbl_801A54C0 + 0x1EC) = node->fA4 + 1;
            *(s32 *)(lbl_801A54C0 + 0x1F8) = 1;
            *(s32 *)(lbl_801A54C0 + 0x21C) = 1;
            *(u8 *)(lbl_801A54C0 + 0x214) = 1;
            fn_8013D7D8((S_8013D7D8 *)&g->f1E0);
        }
        if (node->f4C & 0x100) {
            Node8013A978 *n = node;
            while (n != NULL && (n->f4C & 0xF) == 3) {
                g->f174 = fn_8013D77C();
                g->f178 = n->fA4;
                g->f17C = n->fC;
                fn_8013D7D8((S_8013D7D8 *)&g->f16C);
                n = n->next;
            }
            return;
        }
    }
}

void fn_8013AA94(int a1, char *obj, int *out1, int *out2, int a5) {
    extern int fn_8015BA30(int);
    extern void fn_8015C988(int, void *, int);
    extern int fn_8015BAF0(void *, int, int, int);
    extern void fn_8015BC08(int, int, int, int, int);
    extern void fn_8015BCE4(int, int, int, int, int);
    extern void fn_8015C39C(int, int, int, int, int, int, int, int, int);
    extern void fn_8015C888(int, int, int, int, int, int, int, int, int);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF048, lbl_801FF060;
    u8 *info;
    u8 *p;
    int has80 = 0, has81 = 0, has82 = 0, has83 = 0, has84 = 0, has86 = 0, has88 = 0;
    int has85 = 0, has87 = 0;
    int i, h, h2;
    int v80, v81, v82, v83, v84, v85, v86, v87, v88;
    int types[4];
    int vals[4];
    int types2[4];
    int vals2[4];
    info = *(u8 **)(obj + 0xA8);
    p = info + 8;
    for (i = 0; i < 4; i++) {
        switch (*p) {
        case 0x80: has80 = 1; break;
        case 0x81: has81 = 1; break;
        case 0x82: has82 = 1; break;
        case 0x83: has83 = 1; break;
        case 0x84: has84 = 1; break;
        case 0x85: has85 = 1; break;
        case 0x86: has86 = 1; break;
        case 0x87: has87 = 1; break;
        case 0x88: has88 = 1; break;
        }
        p++;
    }
    p = info + 0xC;
    for (i = 0; i < 4; i++) {
        switch (*p) {
        case 0x40: has81 = 1; break;
        case 0x41: has82 = 1; break;
        case 0x42: has83 = 1; break;
        case 0x43: has84 = 1; break;
        case 0x44: has86 = 1; break;
        case 0x45: has88 = 1; break;
        }
        p++;
    }
    if (has80) v80 = fn_8015BAF0(info + 0x10, 1, 0, a5);
    if (has81) v81 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x10, 6, 0, a5);
    if (has82) v82 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x11, 6, 0, a5);
    if (has83) v83 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x12, 6, 0, a5);
    if (has84) v84 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x13, 6, 0, a5);
    if (has85) v85 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x14, 1, 0, a5);
    if (has86) v86 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x17, 6, 0, a5);
    if (has87) v87 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x18, 1, 0, a5);
    if (has88) v88 = fn_8015BAF0(*(char **)(obj + 0xA8) + 0x1B, 6, 0, a5);
    h = fn_8015BA30(a5);
    fn_8015C988(h, obj, 0xFF);
    if (*(u32 *)(info + 0x1C) & 0x40000000) {
        p = info + 8;
        for (i = 0; i < 4; i++) {
            switch (*p) {
            case 8: types[i] = 1; vals[i] = -1; break;
            case 9: types[i] = 5; vals[i] = -1; break;
            case 0xC: types[i] = 8; vals[i] = 0; break;
            case 0xD: types[i] = 0xC; vals[i] = 0; break;
            case 0xF: types[i] = 7; vals[i] = 0; break;
            case 0x80: types[i] = 1; vals[i] = v80; break;
            case 0x81: types[i] = 6; vals[i] = v81; break;
            case 0x82: types[i] = 6; vals[i] = v82; break;
            case 0x83: types[i] = 6; vals[i] = v83; break;
            case 0x84: types[i] = 6; vals[i] = v84; break;
            case 0x85:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BC08(h2, 0, 0, 0, 1);
                fn_8015C39C(h2, 7, 0, 7, 0, 7, 0, 1, v85);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x86:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BC08(h2, 0, 0, 0, 1);
                fn_8015C39C(h2, 7, 0, 7, 0, 7, 0, 6, v86);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x87:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BC08(h2, 0, 0, 0, 1);
                fn_8015C39C(h2, 7, 0, 7, 0, 7, 0, 1, v87);
                types[i] = 1; vals[i] = h2;
                break;
            case 0x88:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BC08(h2, 0, 0, 0, 1);
                fn_8015C39C(h2, 7, 0, 7, 0, 7, 0, 6, v88);
                types[i] = 1; vals[i] = h2;
                break;
            default:
                fn_801615F4(&lbl_801FF048, 0x4B2, &lbl_801FF060);
                break;
            }
            p++;
        }
        fn_8015BC08(h, info[0], info[2], info[4], info[6]);
        fn_8015C39C(h, types[0], vals[0], types[1], vals[1], types[2], vals[2], types[3], vals[3]);
        *out1 = h;
    }
    if (*(u32 *)(info + 0x1C) & 0x80000000) {
        p = info + 0xC;
        for (i = 0; i < 4; i++) {
            switch (*p) {
            case 4: types2[i] = 5; vals2[i] = -1; break;
            case 7: types2[i] = 7; vals2[i] = 0; break;
            case 0x40: types2[i] = 6; vals2[i] = v81; break;
            case 0x41: types2[i] = 6; vals2[i] = v82; break;
            case 0x42: types2[i] = 6; vals2[i] = v83; break;
            case 0x43: types2[i] = 6; vals2[i] = v84; break;
            case 0x44:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BCE4(h2, 0, 0, 0, 1);
                fn_8015C888(h2, 7, 0, 7, 0, 7, 0, 6, v86);
                types2[i] = 5; vals2[i] = h2;
                break;
            case 0x45:
                h2 = fn_8015BA30(a5);
                fn_8015C988(h2, 0, 0xFF);
                fn_8015BCE4(h2, 0, 0, 0, 1);
                fn_8015C888(h2, 7, 0, 7, 0, 7, 0, 6, v88);
                types2[i] = 5; vals2[i] = h2;
                break;
            default:
                fn_801615F4(&lbl_801FF048, 0x4FB, &lbl_801FF060);
                break;
            }
            p++;
        }
        fn_8015BCE4(h, info[1], info[3], info[5], info[7]);
        fn_8015C888(h, types2[0], vals2[0], types2[1], vals2[1], types2[2], vals2[2], types2[3], vals2[3]);
        *out2 = h;
    }
}

void fn_8013B364(char *obj, int a1, int mask, int *out1, int *out2, int a5) {
    extern int fn_8015BA30(int);
    extern void fn_8013AA94(int, void *, int *, int *, int, int);
    extern void fn_8015C988(int, void *, int);
    extern int fn_8015BAF0(void *, int, int, int);
    extern void fn_8015BC08(int, int, int, int, int);
    extern void fn_8015BCE4(int, int, int, int, int);
    extern void fn_8015C39C(int, int, int, int, int, int, int, int, int);
    extern void fn_8015C888(int, int, int, int, int, int, int, int, int);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF048, lbl_801FF060;
    int h;
    int flag;
    int sp2C;
    int sp28;
    int m;
    int t;
    m = mask & (*(u32 *)(obj + 0x4C) & 0x1F0);
    sp2C = -1;
    sp28 = -1;
    flag = m != 0;
    h = fn_8015BA30(a5);
    if (*(char **)(obj + 0xA8) != 0 && (*(u32 *)(*(char **)(obj + 0xA8) + 0x1C) & 0xC0000000)) {
        fn_8013AA94(a1, obj, &sp2C, &sp28, a5, flag);
    }
    fn_8015C988(h, obj, 0xFF);
    switch (*(u32 *)(obj + 0x4C) & 0xF0000) {
    case 0x10000:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, *out1, 1, sp2C, 5, sp28, 7, 0);
        break;
    case 0x20000:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, *out1, 1, sp2C, 1, sp2C, 7, 0);
        break;
    case 0x30000:
        t = fn_8015BAF0(obj + 0x50, 6, 3, a5);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, *out1, 1, sp2C, 6, t, 7, 0);
        break;
    case 0x40000:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 1, *out1, 1, sp2C, 7, 0);
        break;
    case 0x50000:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, sp2C);
        break;
    case 0x60000:
    case 0:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, *out1);
        break;
    case 0x70000:
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, sp2C, 7, 0, 7, 0, 1, *out1);
        break;
    case 0x80000:
        fn_8015BC08(h, 1, 0, 0, 1);
        fn_8015C39C(h, 1, sp2C, 7, 0, 7, 0, 1, *out1);
        break;
    default:
        fn_801615F4(&lbl_801FF048, 0x567, &lbl_801FF060);
        break;
    }
    *out1 = h;
    if (flag == 0) {
        switch (*(u32 *)(obj + 0x4C) & 0xF00000) {
        case 0x100000:
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, *out2, 5, sp28, 5, sp28, 7, 0);
            break;
        case 0x200000:
            t = fn_8015BAF0(obj + 0x50, 6, 3, a5);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, *out2, 5, sp28, 6, t, 7, 0);
            break;
        case 0x300000:
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 5, *out2, 5, sp28, 7, 0);
            break;
        case 0x400000:
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, sp28);
            break;
        case 0x500000:
        case 0:
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, *out2);
            break;
        case 0x600000:
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, sp28, 7, 0, 7, 0, 5, *out2);
            break;
        case 0x700000:
            fn_8015BCE4(h, 1, 0, 0, 1);
            fn_8015C888(h, 5, sp28, 7, 0, 7, 0, 5, *out2);
            break;
        default:
            fn_801615F4(&lbl_801FF048, 0x5A1, &lbl_801FF060);
            break;
        }
        *out2 = h;
    }
}

s32 fn_8013B9C0(void *arg0) {
    extern M2C_UNK lbl_801FF048;
    extern char lbl_801A5580[];
    extern s32 fn_8013C2B0(u32);
    extern s32 fn_8013C0B4(u32);
    extern void fn_8016164C(void *, s32, void *);
    N8013B9C0 *head = arg0;
    N8013B9C0 *q4 = NULL;
    N8013B9C0 *q24 = NULL;
    u32 limit = 8;
    s32 b = 0;
    u32 a = 0;
    N8013B9C0 *p;
    N8013B9C0 *s;
    N8013B9C0 *r;

    if (head == NULL) {
        return 0;
    }
    for (s = head; s != NULL; s = s->next) {
        if ((s->f4C & 0xF) == 4) {
            q4 = s;
        } else if (s->f4C & 0x1000000) {
            q24 = s;
        }
    }
    if (q4 != NULL) {
        limit = 7;
    }
    if (q24 != NULL) {
        limit -= 2;
    }
    for (p = head; p != NULL; p = p->next) {
        if ((p->f4C & 0xF) == 4) {
            if (p != q4) {
                p->fC = 0xFF;
            }
        } else if (p->f4C & 0x1000000) {
            if (p != q24) {
                p->fC = 0xFF;
            }
        } else if (a < limit) {
            s32 t;
            p->fC = fn_8013C2B0(a++);
            switch (p->fC) {
            case 0: p->f14 = 0x40; break;
            case 1: p->f14 = 0x43; break;
            case 2: p->f14 = 0x46; break;
            case 3: p->f14 = 0x49; break;
            case 4: p->f14 = 0x4C; break;
            case 5: p->f14 = 0x4F; break;
            case 6: p->f14 = 0x52; break;
            case 7: p->f14 = 0x55; break;
            default:
                fn_8016164C(&lbl_801FF048, 0x249, lbl_801A5580);
                p->f14 = 0;
                break;
            }
            t = p->f4C & 0xF;
            if (t >= 1 && t < 4) {
                p->fA4 = fn_8013C0B4(b++);
            }
        } else {
            p->fC = 0xFF;
        }
    }
    for (r = head; r != NULL; r = r->next) {
        if (r->fC != 0xFF && !(r->f4C & 0x1000000) && (r->f4C & 0xF) == 0) {
            r->fA4 = fn_8013C0B4(b++);
        }
    }
    if (q24 != NULL) {
        q24->fC = fn_8013C2B0(a++);
        q24->f14 = 0x39;
        q24->fA4 = fn_8013C0B4(b);
        b += 2;
    }
    if (q4 != NULL) {
        q4->fC = fn_8013C2B0(a);
        q4->fA4 = fn_8013C0B4(b++);
    }
    return b;
}

void fn_8013BC20(DrawNode *node) {
    extern char lbl_801FF048;
    extern char lbl_801FF060;
    extern char lbl_801FF064;
    extern u32 lbl_801FFE54;
    extern s32 fn_8013B9C0(void *);
    extern void fn_8013C0B4(s32);
    extern void fn_8013D708(void);
    extern void fn_8013A3B0(void *);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_8011B5A8(void *, u32, u32, u16);
    extern void fn_8011B5F0(void *, s32);
    extern void fn_8011B1C8(void *, u32, u16, u16, s32, s32, s32, s32, s32);
    extern void fn_8011AF54(void *, u32, u16, u16, s32, s32, s32, s32);
    extern void fn_8011B210(void *, s32, s32, u8, u8, s32, f32, f32, f32);
    extern void fn_8011B554(void *, s32);
    u8 sp58[0x10];
    u8 sp38[0x20];
    TexInfo *list[8];
    s32 count = 0;
    s32 idxA = 0;
    s32 idxB = 0x10;
    char *base = lbl_801A54C0;
    DrawInfo *info;
    MatInfo *mat;
    TexInfo *tex;
    s32 flags;
    s32 i;
    lbl_801FFE54 = (u32)node;
    if (node != 0) {
        s32 n = fn_8013B9C0(node);
        if (n > 0) {
            fn_8013C0B4(n - 1);
            fn_8013D708();
        }
        for (; node != 0; node = node->next) {
            info = node->unk58;
            if (node->unkC == 0xFF) continue;
            fn_8013A3B0(node);
            if (info == 0) fn_801615F4(&lbl_801FF048, 0x635, base + 0x2A8);
            if (info->unk0 == 0) fn_801615F4(&lbl_801FF048, 0x636, base + 0x2B4);
            mat = node->unk60 ? node->unk60 : (MatInfo *)(base + 0x298);
            flags = mat->unk0;
            switch (info->unk8) {
            case 8: case 9: case 10:
                if (node->unk70 != 0xFF) tex = node->unk6C[node->unk70];
                else tex = node->unk5C;
                if (tex == 0) fn_801615F4(&lbl_801FF048, 0x646, &lbl_801FF064);
                for (i = 0; i < count; i++) {
                    if (list[i]->unkC == tex->unkC) break;
                }
                if (i < count) {
                    tex->unk8 = list[i]->unk8;
                } else if (count < 8) {
                    if (tex->unkC >= 0x100) tex->unk8 = idxB++;
                    else tex->unk8 = idxA++;
                    fn_8011B5A8(sp58, tex->unk0, tex->unk4, tex->unkC);
                    fn_8011B5F0(sp58, tex->unk8);
                    list[count] = tex;
                    count++;
                } else {
                    tex->unk8 = 0;
                }
                fn_8011B1C8(sp38, info->unk0, info->unk4, info->unk6, info->unk8, node->unk40, node->unk44, info->unkC != 0, tex->unk8);
                if (flags == 5) flags = 3;
                break;
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 0xE:
                fn_8011AF54(sp38, info->unk0, info->unk4, info->unk6, info->unk8, node->unk40, node->unk44, info->unkC != 0);
                break;
            default:
                fn_801615F4(&lbl_801FF048, 0x682, &lbl_801FF060);
                break;
            }
            if (info->unkC == 0) flags &= 1;
            fn_8011B210(sp38, flags, node->unk54, mat->unk8, mat->unk9, mat->unkC, info->unk10, info->unk14, mat->unk4);
            fn_8011B554(sp38, node->unkC);
        }
    }
}

s32 fn_8013BF08(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 4: return 0;
    case 5: return 1;
    case 6: return 2;
    case 7: return 3;
    case 8: return 4;
    case 9: return 5;
    case 10: return 6;
    case 11: return 7;
    }
    fn_801615F4(&lbl_801FF048, 0x6b0, &lbl_801FF060);
    return 4;
}

s32 fn_8013BF9C(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 12;
    case 1: return 13;
    case 2: return 14;
    case 3: return 15;
    case 4: return 16;
    case 5: return 17;
    case 6: return 18;
    case 7: break;
    }
    fn_801615F4(&lbl_801FF048, 0x6d5, &lbl_801FF060);
    return 12;
}

s32 fn_8013C024(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    fn_801615F4(&lbl_801FF048, 0x6fb, &lbl_801FF060);
    return 0;
}

s32 fn_8013C0B4(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    fn_801615F4(&lbl_801FF048, 0x713, &lbl_801FF060);
    return 0;
}

s32 fn_8013C144(s32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern char lbl_801A580C[];
    extern void fn_8016164C(M2C_UNK *, M2C_UNK, char *);
    switch (arg0) {
    case 30: return 0;
    case 31: return 1;
    case 32: return 2;
    case 33: return 3;
    case 34: return 4;
    case 35: return 5;
    case 36: return 6;
    case 37: return 7;
    case 38: return 8;
    case 39: return 9;
    case 40: return 10;
    case 60: break;
    }
    fn_8016164C(&lbl_801FF048, 0x740, lbl_801A580C);
    return -1;
}

static inline s32 fn_8013C1F4_sub(u32 v) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF06C;
    extern char lbl_801A58AC[];
    extern void OSReport(char *, ...);
    extern void fn_8016164C(M2C_UNK *, M2C_UNK, M2C_UNK *);
    s32 ret;
    switch (v) {
    case 0: ret = 30; break;
    case 1: ret = 33; break;
    case 2: ret = 36; break;
    case 3: ret = 39; break;
    case 4: ret = 42; break;
    case 5: ret = 45; break;
    case 6: ret = 48; break;
    case 7: ret = 51; break;
    case 8: ret = 54; break;
    case 9: ret = 57; break;
    case 10: ret = 60; break;
    default:
        OSReport(lbl_801A58AC);
        fn_8016164C(&lbl_801FF048, 0x760, &lbl_801FF06C);
        ret = 60;
        break;
    }
    return ret;
}

s32 fn_8013C1F4(s32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF06C;
    extern char lbl_801A58AC[];
    extern void OSReport(char *, ...);
    extern void fn_8016164C(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch ((u32)arg0) {
    case 0: return 30;
    case 1: return 33;
    case 2: return 36;
    case 3: return 39;
    case 4: return 42;
    case 5: return 45;
    case 6: return 48;
    case 7: return 51;
    case 8: return 54;
    case 9: return 57;
    case 10: return 60;
    default:
        OSReport(lbl_801A58AC);
        fn_8016164C(&lbl_801FF048, 0x760, &lbl_801FF06C);
        return 60;
    }
}

s32 fn_8013C2B0(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    fn_801615F4(&lbl_801FF048, 0x786, &lbl_801FF060);
    return 0;
}

s32 fn_8013C340(u32 arg0) {
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF060;
    extern void fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    }
    fn_801615F4(&lbl_801FF048, 0x79e, &lbl_801FF060);
    return 0;
}

#pragma dont_inline on
void fn_8013C3D0(void *arg0) {
    void *next;
    while (arg0 != NULL) {
        next = ((void **)arg0)[2];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}
#pragma dont_inline reset

void *fn_8013C444(void) {
    extern void *fn_8015B08C();
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A54C0[];
    extern u32 lbl_801FFE50;
    extern char lbl_801FF048;
    extern char lbl_801FF070;
    void *var_r31 = fn_8015B08C(lbl_801FFE50 ? (char *)lbl_801FFE50 : lbl_801A54C0);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF048, 0x803, &lbl_801FF070);
    }
    return var_r31;
}

void fn_8013C4A0(void **arg0) {
    void *temp_r4;

    if (arg0 != NULL) {
        temp_r4 = *arg0;
        (*(void (**)(void *))((char *)temp_r4 + 0x34))(arg0);
    }
}

s32 fn_8013C4D4(void) {
    s32 fn_8015ACF0(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF064;
    s32 temp_r3;

    temp_r3 = fn_8015ACF0(0x10);
    if (temp_r3 == 0) {
        fn_801615F4(&lbl_801FF048, 0x820, &lbl_801FF064);
    }
    memset(temp_r3, 0, 0x10);
    return temp_r3;
}

void fn_8013C52C(u32 arg0) {
    M2C_UNK fn_8015AEB4(M2C_UNK, M2C_UNK);
    if (arg0 != 0U) {
        fn_8015AEB4(arg0, 0x10);
    }
}

s32 fn_8013C558(void) {
    s32 fn_8015ACF0(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF074;
    s32 temp_r3;

    temp_r3 = fn_8015ACF0(0x20);
    if (temp_r3 == 0) {
        fn_801615F4(&lbl_801FF048, 0x84B, &lbl_801FF074);
    }
    memset(temp_r3, 0, 0x20);
    return temp_r3;
}

s32 fn_8013C5B0(void) {
    s32 fn_8015ACF0(M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK lbl_801FF048;
    extern M2C_UNK lbl_801FF078;
    s32 temp_r3;

    temp_r3 = fn_8015ACF0(0x18);
    if (temp_r3 == 0) {
        fn_801615F4(&lbl_801FF048, 0x876, &lbl_801FF078);
    }
    memset(temp_r3, 0, 0x18);
    return temp_r3;
}

void fn_8013C608(void *a) {
    fn_8015AEB4(a, 0x18);
}

void fn_8013C62C(void *self) {
    char *p = self;
    int i;
    void *v;
    fn_8013F8EC(*(void **)(p + 0x64));
    if (*(void **)(p + 0x5C) != 0) {
        fn_8015AEB4(*(void **)(p + 0x5C), 0x10);
    }
    if (*(void **)(p + 0xA8) != 0) {
        fn_8015AEB4(*(void **)(p + 0xA8), 0x20);
    }
    if (*(u32 *)(p + 0x6C) != 0) {
        for (i = 0; (v = *(void **)(*(char **)(p + 0x6C) + i)) != 0; i += 4) {
            if (v != 0) {
                fn_8015AEB4(v, 0x10);
            }
        }
        fn_80157B9C(*(void **)(p + 0x6C));
    }
    (*(void (**)(void *))(*(char **)(lbl_801A54C0 + 0x14) + 0x30))(self);
}

extern char lbl_801A54C0[];
extern u32 lbl_801FFE50;
extern u32 lbl_801FFE54;
void fn_8015AEB4(void *, int);
void fn_80157B9C(void *);
void fn_8013F8EC(void *);
void fn_8013C6E8(void *self) {
    if ((u32)self == lbl_801FFE50) {
        lbl_801FFE50 = 0;
    }
    if ((u32)self == (u32)lbl_801A54C0) {
        lbl_801FFE54 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A54C0 + 0x14) + 0x38))(self);
}

void fn_8013C748(void) {
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    fn_8015A960(lbl_801A54C0, lbl_801A71B0, lbl_801A54C0 + 0x4A8, lbl_801A54C0 + 0x4C0, 0x4C, 0xAC);
    *(void **)(lbl_801A54C0 + 0x30) = fn_8013C62C;
    *(void **)(lbl_801A54C0 + 0x38) = fn_8013C6E8;
    *(void **)(lbl_801A54C0 + 0x40) = fn_80139EC4;
    *(void **)(lbl_801A54C0 + 0x44) = fn_8013B364;
    *(void **)(lbl_801A54C0 + 0x3C) = fn_8013A1FC;
    *(void **)(lbl_801A54C0 + 0x48) = fn_80139AF4;
}

void fn_8013C7DC(s32 arg0) {
    extern u8 lbl_801A5990[];
    extern f32 lbl_801F9900[];
    extern s32 lbl_801FF080;
    extern void fn_8013D64C(s32);
    extern s32 fn_8014073C(void);
    extern s32 fn_8014074C(void);
    extern s32 fn_80140754(void);
    extern s32 fn_8014075C(void);
    extern u8 *fn_801407B0(s32);
    extern u8 *fn_80140764(s32);
    extern void fn_80140B18(u8 *, s32 *, f32);
    extern void fn_80153CE0(u8 *, u8 *, u8 *);
    u8 *g = lbl_801A5990;
    s32 spC;
    s32 a, b, i, n;
    u32 c;
    u8 *p;
    u8 *q;
    u8 v;
    a = arg0 & 3;
    if (a == 0) a = 1;
    b = arg0 & 0x6000;
    if (b == 0) b = a << 13;
    c = arg0 & 8;
    if (c != 0 || ((arg0 & 4) && (b & 0x4000))) {
        fn_8013D64C(2);
    } else {
        fn_8013D64C(1);
    }
    if (c != 0) {
        *(s32 *)(g + 0x20) = fn_80140754();
        fn_8013D320(g);
        n = fn_8014075C();
        for (i = 0; i < n; i++) {
            p = fn_801407B0(i);
            if (p != 0) {
                spC = *(s32 *)(p + 0x10);
                fn_80140B18(p, &spC, lbl_801F9900[4]);
            }
        }
    }
    if (arg0 & 4) {
        q = fn_80140764(0x100);
        if (q != 0 && (*(u16 *)(q + 8) & 4)) {
            fn_80153CE0((u8 *)lbl_801F9900, q + 0x10, g + 0x3c);
        } else {
            *(s32 *)(g + 0x3c) = lbl_801FF080;
        }
        *(s32 *)(g + 0x4c) = (a & 2) ? 1 : 0;
        *(s32 *)(g + 0x50) = fn_8014073C();
        fn_8013D320(g + 0x30);
        if (b & 0x4000) {
            *(s32 *)(g + 0x64) = 3;
            fn_8013D320(g + 0x90);
        } else {
            *(s32 *)(g + 0x64) = 2;
        }
        *(s32 *)(g + 0x80) = fn_8014074C();
        if (q != 0 && (*(u16 *)(q + 8) & 0x10)) {
            v = q[0x13];
        } else {
            v = 0;
        }
        if (*(s32 *)(g + 0x80) != 0) {
            g[0x74] = 1;
            g[0x73] = 0xff;
            g[0x6f] = v;
        } else {
            g[0x74] = 0;
            g[0x73] = v;
        }
        fn_8013D320(g + 0x60);
        return;
    }
    *(s32 *)(g + 0xdc) = (a & 2) ? 1 : 0;
    fn_8013D320(g + 0xc0);
    *(s32 *)(g + 0x10c) = (b & 0x4000) ? 1 : 0;
    fn_8013D320(g + 0xf0);
}

void fn_8013CD94(s32, s32, s32, s32);
u8 fn_8013CE34(s32, s32, s32);
void fn_8013CF40(s32, u8, s32, s32, u8);
u8 fn_8013CFE8(s32);
u8 fn_8013D03C(s32);
u8 fn_8013D090(s32, u8);
u8 fn_8013D108(s32);
u8 fn_8013D15C(s32);
void fn_8013C9F4(s32 arg0, s32 arg1_) {
    u8 *arg1 = (u8 *)arg1_;
    s32 r3;
    u8 r3b;
    s32 r4;
    if (arg1 != NULL) {
        fn_8013CFE8(arg1[0] & 1);
        fn_8013D03C(arg1[0] & 2);
        fn_8013D090(arg1[0] & 4, arg1[3]);
        fn_8013CD94(arg1[4], arg1[5], arg1[6], arg1[7]);
        fn_8013CE34(arg1[0] & 0x10, arg1[8], arg1[0] & 0x20);
        fn_8013D108(arg1[0] & 8);
        fn_8013CF40(arg1[9], arg1[1], arg1[10], arg1[11], arg1[2]);
        fn_8013D15C(arg1[0] & 0x40);
        return;
    }
    fn_8013CFE8(1);
    fn_8013D03C(0);
    fn_8013D090(0, 0);
    if (arg0 & 0x40000000) {
        r3 = 1;
    } else {
        r3 = 0;
    }
    fn_8013CD94(r3, 4, 5, 0xF);
    if (arg0 & 0x20000000) {
        r3b = 0;
    } else {
        r3b = 1;
    }
    if (arg0 & 0x08000000) {
        r4 = 7;
    } else {
        r4 = 3;
    }
    fn_8013CE34(1, r4, r3b);
    if ((u32)(arg0 & 0x20000000) == 0 && (u32)(arg0 & 0x40000000) != 0) {
        fn_8013D108(0);
        fn_8013CF40(4, 0, 0, 4, 0);
    } else {
        fn_8013D108(1);
        fn_8013CF40(7, 0, 0, 7, 0);
    }
    fn_8013D15C(0);
}

#pragma push
#pragma dont_inline on
void fn_8013CB88(s32 arg0, s32 arg1) {
    S_8013D7D8 s;
    if (fn_8013D774() == 0) {
        s.f4 = 0;
        s.f8 = fn_8013D77C();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        fn_8013D7D8(&s);
    }
    fn_8013C9F4(arg0, arg1);
    fn_8013DC68();
    fn_8013D7A8();
    fn_8013D738();
    fn_8013C7DC(arg0);
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_8013CC18(s32 arg0) {
    S_8013D7D8 s;
    if (fn_8013D774() == 0) {
        s.f4 = 0;
        s.f8 = fn_8013D77C();
        s.fC = 0xFF;
        s.f10 = 0xFF;
        s.f14 = 4;
        s.f18 = 4;
        fn_8013D7D8(&s);
    }
    fn_8013C9F4(arg0, 0);
    fn_8013DC68();
    fn_8013D7A8();
    fn_8013D738();
    fn_8013C7DC(arg0);
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_8013CC9C(s32 *arg0, s32 *arg1, s32 *arg2, f32 farg0) {
    extern struct { s32 a; s32 b; s32 c; u8 d; } lbl_801F9900;
    extern f64 lbl_80201AD0;
    lbl_801F9900.a = *arg0;
    lbl_801F9900.b = *arg1;
    lbl_801F9900.c = *arg2;
    lbl_801F9900.d = lbl_80201AD0 * farg0;
}

void fn_8013CCE0(f32 farg0) {
    extern f32 lbl_801F9900[];
    lbl_801F9900[4] = farg0;
}
#pragma pop

void fn_8013CCF0(u8 arg0, s32 arg1) {
    extern void fn_801197CC(u8, s32);
    extern u8 lbl_801FFE58;
    extern s32 lbl_801FFE5C;
    if (lbl_801FFE58 != arg0 || lbl_801FFE5C != arg1) {
        fn_801197CC(arg0, arg1);
        lbl_801FFE58 = arg0;
        lbl_801FFE5C = arg1;
    }
}

void fn_8013CD54(s32 arg0) {
    extern void fn_801198DC(s32);
    extern s32 lbl_801FFE68;
    if (lbl_801FFE68 != arg0) {
        fn_801198DC(arg0);
        lbl_801FFE68 = arg0;
    }
}

void fn_8013CD94(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fn_8011D26C(s32, s32, s32, s32);
    extern s32 lbl_801FFE6C;
    extern s32 lbl_801FFE70;
    extern s32 lbl_801FFE74;
    extern s32 lbl_801FFE78;
    if (((s32) lbl_801FFE6C != arg0) || ((s32) lbl_801FFE70 != arg1) || ((s32) lbl_801FFE74 != arg2) || ((s32) lbl_801FFE78 != arg3)) {
        fn_8011D26C(arg0, arg1, arg2, arg3);
        lbl_801FFE6C = arg0;
        lbl_801FFE70 = arg1;
        lbl_801FFE74 = arg2;
        lbl_801FFE78 = arg3;
    }
}

u8 fn_8013CE34(s32 arg0, s32 arg1, s32 arg2) {
    u8 fn_8011D3F0(u8, s32, u8);
    u8 var_r31;
    u8 var_r30;
    u8 var_r3;
    u8 var_r5;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (arg2 != 0) {
        var_r30 = 1;
    } else {
        var_r30 = 0;
    }
    var_r5 = var_r30;
    if (((u8) lbl_801FFE7C != var_r31) || ((s32) lbl_801FFE80 != arg1) || ((u8) lbl_801FFE84 != var_r30)) {
        var_r3 = fn_8011D3F0(var_r3, arg1, var_r5);
        lbl_801FFE7C = var_r31;
        lbl_801FFE80 = arg1;
        lbl_801FFE84 = var_r30;
    }
    return var_r3;
}

void fn_8013CEDC(u8 arg0, s32 arg1) {
    extern void fn_80119824(u8, s32);
    extern u8 lbl_801FFE60;
    extern s32 lbl_801FFE64;
    if (lbl_801FFE60 != arg0 || lbl_801FFE64 != arg1) {
        fn_80119824(arg0, arg1);
        lbl_801FFE60 = arg0;
        lbl_801FFE64 = arg1;
    }
}

void fn_8013CF40(s32 arg0, u8 arg1, s32 arg2, s32 arg3, u8 arg4) {
    M2C_UNK fn_8011CB10(s32, u8, s32, s32, u8);
    extern s32 lbl_801FFE88;
    extern u8 lbl_801FFE8C;
    extern s32 lbl_801FFE90;
    extern s32 lbl_801FFE94;
    extern u8 lbl_801FFE98;
    if (((s32) lbl_801FFE88 != arg0) || ((u8) lbl_801FFE8C != arg1) || ((s32) lbl_801FFE90 != arg2) || ((s32) lbl_801FFE94 != arg3) || ((u8) lbl_801FFE98 != arg4)) {
        fn_8011CB10(arg0, arg1, arg2, arg3, arg4);
        lbl_801FFE88 = arg0;
        lbl_801FFE8C = arg1;
        lbl_801FFE90 = arg2;
        lbl_801FFE94 = arg3;
        lbl_801FFE98 = arg4;
    }
}

u8 fn_8013CFE8(s32 arg0) {
    u8 fn_8011D370();
    extern u8 lbl_801FFE99;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE99 != var_r31) {
        var_r3 = fn_8011D370();
        lbl_801FFE99 = var_r31;
    }
    return var_r3;
}

u8 fn_8013D03C(s32 arg0) {
    u8 fn_8011D3B0();
    extern u8 lbl_801FFE9A;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9A != var_r31) {
        var_r3 = fn_8011D3B0();
        lbl_801FFE9A = var_r31;
    }
    return var_r3;
}

u8 fn_8013D090(s32 arg0, u8 arg1) {
    u8 fn_8011D5F8(u8, u8);
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if (((u8) lbl_801FFE9B != var_r31) || ((u8) lbl_801FFE9C != arg1)) {
        var_r3 = fn_8011D5F8(var_r3, arg1);
        lbl_801FFE9B = var_r31;
        lbl_801FFE9C = arg1;
    }
    return var_r3;
}

u8 fn_8013D108(s32 arg0) {
    u8 fn_8011D468();
    extern u8 lbl_801FFE9D;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9D != var_r31) {
        var_r3 = fn_8011D468();
        lbl_801FFE9D = var_r31;
    }
    return var_r3;
}

u8 fn_8013D15C(s32 arg0) {
    u8 fn_8011D5B8();
    extern u8 lbl_801FFE9E;
    u8 var_r31;
    u8 var_r3;

    if (arg0 != 0) {
        var_r31 = 1;
    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((u8) lbl_801FFE9E != var_r31) {
        var_r3 = fn_8011D5B8();
        lbl_801FFE9E = var_r31;
    }
    return var_r3;
}

void fn_8013D1B0(void) {
    extern s8 lbl_801FFE58;
    extern s8 lbl_801FFE60;
    extern s32 lbl_801FFE68;
    lbl_801FFE58 = 0;
    lbl_801FFE60 = 0;
    lbl_801FFE68 = -1;
}

void fn_8013D1C8(void) {
    M2C_UNK fn_801472A8();
    fn_801472A8();
}

void fn_8013D1E8(void) {
    lbl_801FFE6C = -1;
    lbl_801FFE70 = -1;
    lbl_801FFE74 = -1;
    lbl_801FFE78 = -1;
    lbl_801FFE7C = 0xFF;
    lbl_801FFE80 = -1;
    lbl_801FFE84 = 0xFF;
    lbl_801FFE88 = -1;
    lbl_801FFE8C = 0;
    lbl_801FFE90 = -1;
    lbl_801FFE94 = -1;
    lbl_801FFE98 = 0;
    lbl_801FFE99 = 0xFF;
    lbl_801FFE9A = 0xFF;
    lbl_801FFE9B = 0xFF;
    lbl_801FFE9C = 0;
    lbl_801FFE9D = 0xFF;
    lbl_801FFE9E = 0xFF;
}

extern u8 lbl_801FFE7C;
extern s32 lbl_801FFE80;
extern u8 lbl_801FFE84;
extern u8 lbl_801FFE9B;
extern u8 lbl_801FFE9C;
void fn_8013D240(s32 arg0) {
    extern struct { s32 mask; void (*fn)(void); } lbl_801A5AB0[];
    int i = 0;
    s32 m;
    while ((m = lbl_801A5AB0[i].mask) != 0) {
        if (arg0 & m) {
            lbl_801A5AB0[i].fn();
        }
        i++;
    }
}

void fn_8013D2A0(void) {
    extern void fn_801543A0(void *, s32, s32);
    extern char lbl_801F9918[];
    fn_801543A0(lbl_801F9918, 0x1C, 4);
    fn_801543A0(lbl_801F9918 + 0x2C, 0x14, 4);
    fn_801543A0(lbl_801F9918 + 0x58, 0x30, 4);
}

void *fn_8013D2FC(void) {
    extern char lbl_801F9918[];
    return lbl_801F9918;
}

void *fn_8013D308(void) {
    extern char lbl_801F9944[];
    return lbl_801F9944;
}

void *fn_8013D314(void) {
    extern char lbl_801F9970[];
    return lbl_801F9970;
}

void fn_8011A830(s32, u32 *);
void fn_8011A998(s32, u32 *);
void fn_8011AB4C(s32, s32, s32, s32, s32, s32);
void fn_8013D320(void *arg) {
    extern s32 lbl_801A5AF0[];
    extern s32 lbl_801FFEAC[2];
    extern s32 lbl_801FFEB4[2];
    char *p = arg;
    char *base = (char *)lbl_801A5AF0;
    u32 sp[4];
    s32 pad[11];
    s32 idx;
    s32 idx2;
    s32 id;
    char *e;
    u32 o;
    if (p == NULL) return;
    id = *(s32 *)(p + 4);
    if (id == 0xFF) return;
    idx = id & 1;
    idx2 = id & 3;
    if (*(u8 *)(p + 0x14) != 0 && *(s32 *)(p + 0x18) == 0) {
        s32 *f = &lbl_801FFEAC[idx];
        if (*f != 0) {
            *f = 0;
            sp[3] = *(u32 *)(p + 0xC);
            fn_8011A830(idx + 4, &sp[3]);
            e = base + idx * 0x30;
            *(u32 *)(e + 0x3C) = *(u32 *)(p + 0xC);
        } else if ((u32)(id - 4) <= 1) {
            u32 v = *(u32 *)(p + 0xC);
            e = base + idx * 0x30;
            if (v != *(u32 *)(e + 0x3C)) {
                *(u32 *)(e + 0x3C) = v;
                goto l1;
            }
        } else if ((u32)id <= 1) {
            u32 v = *(u32 *)(p + 0xC);
            e = base + idx * 0x30;
            o = *(u32 *)(e + 0x3C);
            if ((v ^ o) & 0xFFFFFF00) {
                *(u32 *)(e + 0x3C) = (v & 0xFFFFFF00) | (o & 0xFF);
                goto l1;
            }
        } else {
            u8 v = *(u8 *)(p + 0xF);
            e = base + idx * 0x30;
            if (v != *(u8 *)(e + 0x3F)) {
                *(u8 *)(e + 0x3F) = v;
            l1:
                sp[2] = *(u32 *)(p + 0xC);
                fn_8011A830(id, &sp[2]);
            }
        }
    }
    if (*(s32 *)(p + 0x1C) == 0) {
        s32 *f = &lbl_801FFEB4[idx];
        if (*f != 0) {
            *f = 0;
            sp[1] = *(u32 *)(p + 0x10);
            fn_8011A998(idx + 4, &sp[1]);
            e = base + idx * 0x30;
            *(u32 *)(e + 0x40) = *(u32 *)(p + 0x10);
        } else if ((u32)(id - 4) <= 1) {
            u32 v = *(u32 *)(p + 0x10);
            e = base + idx * 0x30;
            if (v != *(u32 *)(e + 0x40)) {
                *(u32 *)(e + 0x40) = v;
                goto l2;
            }
        } else if ((u32)id <= 1) {
            u32 v = *(u32 *)(p + 0x10);
            e = base + idx * 0x30;
            o = *(u32 *)(e + 0x40);
            if ((v ^ o) & 0xFFFFFF00) {
                *(u32 *)(e + 0x40) = (v & 0xFFFFFF00) | (o & 0xFF);
                goto l2;
            }
        } else {
            u8 v = *(u8 *)(p + 0x13);
            e = base + idx * 0x30;
            if (v != *(u8 *)(e + 0x43)) {
                *(u8 *)(e + 0x43) = v;
            l2:
                sp[0] = *(u32 *)(p + 0x10);
                fn_8011A998(id, &sp[0]);
            }
        }
    }
    idx2 *= 0x30;
    e = base + idx2;
    if (*(u8 *)(p + 0x14) != *(u8 *)(e + 0x44) ||
        *(s32 *)(p + 0x18) != *(s32 *)(e + 0x48) ||
        *(s32 *)(p + 0x1C) != *(s32 *)(e + 0x4C) ||
        *(s32 *)(p + 0x20) != *(s32 *)(e + 0x50) ||
        *(s32 *)(p + 0x24) != *(s32 *)(e + 0x54) ||
        *(s32 *)(p + 0x28) != *(s32 *)(e + 0x58)) {
        fn_8011AB4C(id, *(s32 *)(p + 0x18), *(s32 *)(p + 0x1C), *(s32 *)(p + 0x20), *(s32 *)(p + 0x24), *(s32 *)(p + 0x28));
        *(u8 *)(e + 0x44) = *(u8 *)(p + 0x14);
        *(s32 *)(e + 0x48) = *(s32 *)(p + 0x18);
        *(s32 *)(e + 0x4C) = *(s32 *)(p + 0x1C);
        *(s32 *)(e + 0x50) = *(s32 *)(p + 0x20);
        *(s32 *)(e + 0x54) = *(s32 *)(p + 0x24);
        *(s32 *)(e + 0x58) = *(s32 *)(p + 0x28);
        if ((u32)(id - 4) <= 1) {
            *(u8 *)(e + 0xA4) = *(u8 *)(p + 0x14);
            *(s32 *)(e + 0xA8) = *(s32 *)(p + 0x18);
            *(s32 *)(e + 0xAC) = *(s32 *)(p + 0x1C);
            *(s32 *)(e + 0xB0) = *(s32 *)(p + 0x20);
            *(s32 *)(e + 0xB4) = *(s32 *)(p + 0x24);
            *(s32 *)(e + 0xB8) = *(s32 *)(p + 0x28);
        }
    }
}

void fn_8013D64C(s32 arg0) {
    M2C_UNK fn_8011AB00(u8);
    extern s32 lbl_801FFEA8;
    if ((s32) lbl_801FFEA8 != arg0) {
        fn_8011AB00((u8) arg0);
        lbl_801FFEA8 = arg0;
    }
}

void fn_8013D68C(Node8013 *arg0) {
    extern s32 lbl_801FFEA8;
    extern s32 fn_8013D948(s32);
    s32 max = 0;
    Node8013 *p = arg0;
    while (p != NULL) {
        s32 v = fn_8013D948(p->unk4);
        if (v > max) {
            max = v;
        }
        fn_8013D320(p);
        p = p->next;
    }
    max = (u8)max;
    if (lbl_801FFEA8 != max) {
        fn_8011AB00((u8)max);
        lbl_801FFEA8 = max;
    }
}

void fn_8013D708(void) {
    s32 v = fn_8013DD34();
    if (v > lbl_801FFEA4) {
        lbl_801FFEA4 = v;
    }
}

void fn_8013D738(void) {
    fn_80119110((u8)lbl_801FFEA4);
    lbl_801FFEA4 = 0;
}

#pragma dont_inline on
void fn_8013D768(void) {
    extern s32 lbl_801FFEA0;
    lbl_801FFEA0 = 0;
}
#pragma dont_inline reset

s32 fn_8013D774(void) {
    extern s32 lbl_801FFEA0;
    return lbl_801FFEA0;
}

extern s32 lbl_801A7A04[];
extern s32 lbl_801FF370;
extern s32 lbl_801FF378;
extern s32 lbl_801A77F0[];
extern s32 lbl_801A77C8[];
extern s32 lbl_801FF384;
typedef struct S8015D458Tbl { char pad[0x2E8]; s32 v[1]; } S8015D458Tbl;
typedef struct S8015D458Src {
    s32 f0; u8 pad4[4]; s32 f8; u8 fC; u8 fD; u8 fE; u8 fF; u8 f10; u8 pad11[3]; s32 f14;
    u8 f18; u8 f19; u8 f1A; u8 f1B; u8 f1C; u8 pad1D; u8 f1E; u8 f1F; u8 f20; u8 f21; u8 pad22[4];
    u8 f26; u8 pad27[7]; u8 f2E; u8 pad2F[7]; u8 f36; u8 pad37[7]; u8 f3E; u8 pad3F[7];
    u8 f46; u8 pad47[7]; u8 f4E; u8 pad4F[7]; u8 f56; u8 pad57[7]; u8 f5E; u8 pad5F[5];
    u32 f64; u8 f68;
} S8015D458Src;
typedef struct S8015D458Dst {
    s32 f0, f4, f8; s32 fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30; u8 f34; u8 pad35[3]; s32 f38;
    s32 f3C, f40, f44, f48, f4C, f50, f54; u8 f58; u8 pad59[3]; s32 f5C, f60, f64, f68, f6C, f70, f74;
} S8015D458Dst;

s32 fn_8013D77C(void) {
    s32 v = lbl_801FFEA0;
    lbl_801FFEA0 = v + 1;
    return fn_8013D9F8(v);
}

void fn_8013D7A8(void) {
    fn_8011CDC0((u8)lbl_801FFEA0);
    lbl_801FFEA0 = 0;
}

void fn_8011C3BC(s32, s32);
void fn_8011C560(s32, s32, s32, s32, s32);
void fn_8011C5E0(s32, s32, s32, s32, s32);
void fn_8011C664(s32, s32, s32, s32, u8, s32);
void fn_8011C724(s32, s32, s32, s32, u8, s32);
void fn_8011C940(s32, s32);
void fn_8011C9AC(s32, s32);
void fn_8011CA18(s32, s32, s32);
void fn_8011CBE4(s32, s32, s32, s32);
void fn_8013D7D8(S_8013D7D8 *a) {
    s32 pad[2];
    fn_8011CBE4(a->f8, a->fC, a->f10, a->f14);
    if (a->f4 == 0) {
        fn_8011C3BC(a->f8, a->f18);
        fn_8011CA18(a->f8, 0, 0);
        return;
    }
    fn_8011C664(a->f8, a->f18, a->f30, a->f2C, a->f34, a->f38);
    fn_8011C560(a->f8, a->f1C, a->f20, a->f24, a->f28);
    fn_8011C724(a->f8, a->f3C, a->f54, a->f50, a->f58, a->f5C);
    fn_8011C5E0(a->f8, a->f40, a->f44, a->f48, a->f4C);
    fn_8011CA18(a->f8, a->f64, a->f68);
    fn_8011C940(a->f8, a->f6C);
    fn_8011C9AC(a->f8, a->f70);
}

extern s32 fn_8013DB98(u32);
#pragma dont_inline on
void fn_8013D8D0(Node8013 *arg0) {
    s32 max = 0;
    Node8013 *p = arg0;
    while (p != NULL) {
        s32 v = fn_8013DB98(p->unk8);
        if (v > max) {
            max = v;
        }
        fn_8013D7D8((S_8013D7D8 *)p);
        p = p->next;
    }
    lbl_801FFEA0 = max;
    fn_8011CDC0((u8)lbl_801FFEA0);
    lbl_801FFEA0 = 0;
}
#pragma dont_inline reset
s32 fn_8013D948(s32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 1;
    case 3: return 2;
    case 4: return 1;
    case 5: return 2;
    case 0xFF: return 0;
    }
    fn_801615F4(&lbl_801FF088, 0x291, &lbl_801FF090);
    return 0;
}

s32 fn_8013D9F8(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    case 10: return 10;
    case 11: return 11;
    case 12: return 12;
    case 13: return 13;
    case 14: return 14;
    case 15: return 15;
    }
    fn_801615F4(&lbl_801FF088, 0x2C6, &lbl_801FF090);
    return 15;
}

s32 fn_8013DAC8(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    case 10: return 10;
    case 11: return 11;
    case 12: return 12;
    case 13: return 13;
    case 14: return 14;
    case 15: return 15;
    }
    fn_801615F4(&lbl_801FF088, 0x2FB, &lbl_801FF090);
    return 0;
}

s32 fn_8013DB98(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 9;
    case 9: return 10;
    case 10: return 11;
    case 11: return 12;
    case 12: return 13;
    case 13: return 14;
    case 14: return 15;
    case 15: return 16;
    }
    fn_801615F4(&lbl_801FF088, 0x31A, &lbl_801FF090);
    return 0;
}

void fn_8013DC68(void) {
    extern s32 lbl_801A5AF0[];
    extern void fn_8011C858(s32, Pair8 *);
    Pair8 tmp;
    Pair8 *q = &tmp;
    Ent12 *p = (Ent12 *)lbl_801A5AF0;
    u32 i = 0;
    do {
        if (p->flag != 0) {
            s32 r = fn_8013DC68_map(i);
            q->a = p->a;
            q->b = p->b;
            fn_8011C858(r, q);
            p->flag = 0;
        }
        i++;
        p++;
    } while (i < 4);
}

s32 fn_8013DD34(s32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 0xFF: return 0;
    }
    fn_801615F4(&lbl_801FF088, 0x3F3, &lbl_801FF090);
    return 0;
}

void fn_8013DDFC(u8 *o, s32 idx, f32 *v) {
    if (o != NULL) {
        switch (idx) {
        case 5: o[0x10] = 255.0 * *v; break;
        case 6: o[0x11] = 255.0 * *v; break;
        case 7: o[0x12] = 255.0 * *v; break;
        case 8: o[0x13] = 255.0 * *v; break;
        case 9: o[0xc] = 255.0 * *v; break;
        case 10: o[0xd] = 255.0 * *v; break;
        case 11: o[0xe] = 255.0 * *v; break;
        case 12: o[0xf] = 255.0 * *v; break;
        }
    }
}

void fn_8013DF30(void) {
    extern u8 lbl_801A5B20[];
    extern u8 lbl_801A5CC0[];
    extern s32 lbl_801FFEA8;
    extern s32 lbl_801FFEAC[2];
    extern s32 lbl_801FFEB4[2];
    memcpy(lbl_801A5B20, lbl_801A5CC0, 0xC0);
    lbl_801FFEAC[0] = 1;
    lbl_801FFEAC[1] = 1;
    lbl_801FFEB4[0] = 1;
    lbl_801FFEB4[1] = 1;
    lbl_801FFEA8 = -1;
}

void fn_8013DF88(void) {
    extern s32 lbl_801FFEA0;
    lbl_801FFEA0 = 0;
}

void fn_8013DF94(void) {
    extern s32 lbl_801A5AF0[];
    lbl_801A5AF0[2] = 0;
    lbl_801A5AF0[5] = 0;
    lbl_801A5AF0[8] = 0;
    lbl_801A5AF0[11] = 0;
}

void fn_8013DFB4(void) {
    extern s32 lbl_801FFEA4;
    lbl_801FFEA4 = 0;
}

void fn_8013DFC0(s32 arg0) {
    extern s32 lbl_801FFEC4;
    lbl_801FFEC4 = arg0;
}

s32 fn_8013DFC8(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 4);
    }
    return 0;
}

extern s32 lbl_801A5AF0[];
typedef struct Obj8013DFF8 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void *unk14;
} Obj8013DFF8;
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_80139A28(s32, s32);
void fn_8013F570(void *, f32);
void fn_80139A80(s32, s32, f32);
void fn_8013DFE0(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 4) |= arg1;
    }
}

void fn_8013DFF8(Obj8013DFF8 *arg0, Obj8013DFF8 *arg1) {
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0->unk14 != NULL) {
            fn_8013F8EC(arg0->unk14);
        }
        arg0->unk14 = (void *) fn_8013F7BC(arg1->unk4);
        fn_80139A28(arg0->unk8, arg1->unk8);
    }
}

void fn_8013E060(void *arg0, s32 arg1, f32 arg2) {
    if (arg0 != NULL) {
        if (arg1 & 4) {
            fn_8013F570(M2C_FIELD(arg0, void **, 0x14), arg2);
        }
        fn_80139A80(M2C_FIELD(arg0, s32 *, 8), arg1, arg2);
    }
}

void fn_8013E0C8(FnE0C8Obj *obj, u32 idx, f32 *val) {
    if (obj == NULL) return;
    switch (idx) {
    case 0: obj->a->b[0] = 255.0 * *val; break;
    case 1: obj->a->b[1] = 255.0 * *val; break;
    case 2: obj->a->b[2] = 255.0 * *val; break;
    case 3: obj->a->b[4] = 255.0 * *val; break;
    case 4: obj->a->b[5] = 255.0 * *val; break;
    case 5: obj->a->b[6] = 255.0 * *val; break;
    case 6: obj->a->f = 1.0f - *val; break;
    case 7: obj->a->b[8] = 255.0 * *val; break;
    case 8: obj->a->b[9] = 255.0 * *val; break;
    case 9: obj->a->b[10] = 255.0 * *val; break;
    case 10: if (obj->b != NULL) obj->b[1] = 255.0 * *val; break;
    case 11: if (obj->b != NULL) obj->b[2] = 255.0 * *val; break;
    case 12: if (obj->b != NULL) obj->b[3] = 255.0 * *val; break;
    case 13: break;
    }
}

void fn_8013E2D8(void *arg0) {
    M2C_UNK fn_80139E68(s32);
    M2C_UNK fn_8013F5B0(s32, void *, s32);
    if (arg0 != NULL) {
        fn_8013F5B0(M2C_FIELD(arg0, s32 *, 0x14), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x4C));
        fn_80139E68(M2C_FIELD(arg0, s32 *, 8));
    }
}

s32 fn_8013E320(s32* arg0, s32* arg1) {
    extern s32 fn_80139FEC(s32);
    extern s32 fn_8013F1F4(void);
    extern void *fn_8015ACF0(int);
    arg0[1] = arg1[1];
    arg0[2] = fn_80139FEC(arg1[2]);
    arg0[3] = fn_8013F1F4();
    memcpy((void*)arg0[3], (void*)arg1[3], 0x14);
    arg0[1] |= 0x1000;
    if ((u32)arg1[5] != 0) {
        arg0[4] = (s32)fn_8015ACF0(0xC);
        memcpy((void*)arg0[4], (void*)arg1[5], 0xC);
    }
    arg0[5] = 0;
    return 0;
}

void **fn_8013E3C0(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_8013F198();
    extern void fn_8013EE44(void *);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF098;
    extern char lbl_801FF0A0;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8013F198();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF098, 0x15D, &lbl_801FF0A0);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x40 / 4])(var_r31, arg0);
        fn_8013EE44(var_r31);
        return var_r31;
    }
    return NULL;
}

s32 fn_8013E460(char *a, char *list, s32 *err) {
    extern int fn_8015BA30(s32 *);
    extern void fn_8015C988(int, void *, int);
    extern int fn_8015BAF0(void *, int, int, s32 *);
    extern void fn_8015BC08(int, int, int, int, int);
    extern void fn_8015BCE4(int, int, int, int, int);
    extern void fn_8015C39C(int, int, int, int, int, int, int, int, int);
    extern void fn_8015C888(int, int, int, int, int, int, int, int, int);
    extern int fn_8015B534(int);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF098, lbl_801FF0A5, lbl_801FF0A8;
    int sp2C, sp28, sp24, sp20;
    int pad;
    char *p;
    int v;
    u32 t;
    int mode;
    int h;
    char *obj;
    int flags;
    int kind;
    obj = 0;
    flags = 0;
    if (err == 0) {
        fn_801615F4(&lbl_801FF098, 0x173, &lbl_801FF0A8);
    }
    *err = 0;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0xF) == 4) obj = p;
    }
    mode = *(u32 *)(a + 4) & 3;
    if (mode == 0) mode = 1;
    kind = *(u32 *)(a + 4) & 0x6000;
    if (kind == 0) kind = mode << 13;
    h = fn_8015BA30(err);
    if (*(u32 *)(a + 4) & 4) {
        switch (mode) {
        case 2:
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 8, 0);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x4000:
            v = fn_8015BAF0(&lbl_801FF0A5, 6, 0, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        }
    } else {
        switch (mode) {
        case 1:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
            break;
        case 2:
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, obj != 0 ? -1 : -2);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 4, 1, 0, err);
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 1, obj != 0 ? -1 : -2, 7, 0, 7, 0, 1, v);
            break;
        }
        switch (kind) {
        case 0x2000:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 6, v);
            break;
        case 0x4000:
            fn_8015C988(h, obj, 4);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, -2);
            break;
        default:
            v = fn_8015BAF0(*(char **)(a + 0xC) + 0xC, 6, 3, err);
            fn_8015C988(h, obj, 4);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 5, -2, 6, v, 7, 0);
            break;
        }
    }
    sp2C = h;
    sp20 = h;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0x50) && *(int *)(p + 0xC) != 0xFF) {
            (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x50, 0, &sp2C, &sp20, err);
        }
    }
    flags |= 0x50;
    if (*(u32 *)(a + 4) & 4) {
        t = kind & 0x4000;
        if (t) {
            h = fn_8015BA30(err);
            fn_8015C988(h, 0, 5);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, sp2C);
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, sp20, 7, 0, 5, -2, 7, 0);
            sp2C = h;
            sp20 = h;
        }
        h = fn_8015BA30(err);
        if (obj != 0) {
            fn_8015C988(h, obj, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 1, sp2C, 1, -1, 7, 0);
        } else {
            fn_8015C988(h, 0, 4);
            fn_8015BC08(h, 0, 0, 0, 1);
            fn_8015C39C(h, 7, 0, 1, sp2C, 1, -2, 7, 0);
        }
        sp2C = h;
        if (t) {
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 7, 0, 5, sp20, 5, -2, 7, 0);
        } else {
            fn_8015BCE4(h, 0, 0, 0, 1);
            fn_8015C888(h, 5, sp20, 7, 0, 5, -2, 7, 0);
        }
        sp20 = h;
    }
    if (*(u32 *)(a + 4) & 8) {
        v = fn_8015BAF0(*(char **)(a + 0xC) + 8, 1, 0, err);
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, v);
        sp28 = h;
        for (p = list; p != 0; p = *(char **)(p + 8)) {
            if ((*(u32 *)(p + 0x4C) & 0x20) && *(int *)(p + 0xC) != 0xFF) {
                (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x20, flags, &sp28, &sp20, err);
            }
        }
        flags |= 0x20;
        h = fn_8015BA30(err);
        fn_8015C988(h, 0, 5);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 1, sp28, 1, -2, 7, 0);
        sp28 = h;
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 1, sp28, 7, 0, 7, 0, 1, sp2C);
        sp2C = h;
    }
    sp24 = sp2C;
    for (p = list; p != 0; p = *(char **)(p + 8)) {
        if ((*(u32 *)(p + 0x4C) & 0x80) && *(int *)(p + 0xC) != 0xFF) {
            (*(void (**)(char *, int, int, int *, int *, s32 *))(*(int *)p + 0x44))(p, 0x80, flags, &sp24, &sp20, err);
        }
    }
    if ((u32)sp24 != (u32)sp20 || fn_8015B534(sp24) != 1 || fn_8015B534(sp20) != 1) {
        h = fn_8015BA30(err);
        fn_8015BC08(h, 0, 0, 0, 1);
        fn_8015C39C(h, 7, 0, 7, 0, 7, 0, 1, sp24);
        fn_8015BCE4(h, 0, 0, 0, 1);
        fn_8015C888(h, 7, 0, 7, 0, 7, 0, 5, sp20);
        return h;
    }
    return sp24;
}

void fn_8013EE44(void *self) {
    extern s32 lbl_801FFEC8;
    extern N8013EE44 *lbl_801FFECC;
    N8013EE44 **link = 0;
    char *p = self;
    N8013EE44 *head;
    void *r;
    if (p != 0) {
        void *a = *(void **)(p + 0x18);
        if (a != 0) {
            fn_8015E090(a);
            *(u32 *)(p + 0x18) = 0;
        }
        a = *(void **)(p + 0x1C);
        if (a != 0) {
            fn_8015B710(a, 7, 1);
            *(u32 *)(p + 0x1C) = 0;
        }
        head = *(N8013EE44 **)(p + 8);
        if ((*(u32 *)(p + 4) & 0x4000000) && lbl_801FFECC != 0) {
            link = &head;
            while (*link != 0) {
                link = &(*link)->next;
            }
            *link = lbl_801FFECC;
        }
        if ((*(u32 *)(p + 4) & 0x1000) && *(N8013EE44 **)&lbl_801FFEC8 != 0 && (*(N8013EE44 **)&lbl_801FFEC8)->unk58 != 0) {
            (*(N8013EE44 **)&lbl_801FFEC8)->next = head;
            head = *(N8013EE44 **)&lbl_801FFEC8;
        }
        fn_8013B9C0(head);
        r = (*(void *(**)(void *, void *, void *))(*(char **)p + 0x44))(p, head, p + 0x1C);
        fn_8015DDEC(r, p + 0x18, p + 0x1C);
        if (link != 0) {
            *link = 0;
        }
    }
}

void fn_8013EF64(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    M2C_UNK fn_8013A978(s32, s32);
    M2C_UNK fn_8015DD80(u32, s32);
    extern char lbl_801A5E30[];
    extern M2C_UNK lbl_801FF098;
    if (*(u32 *)(p + 0x18) == 0U) {
        fn_801615F4(&lbl_801FF098, 0x306, lbl_801A5E30);
    }
    fn_8015DD80(*(u32 *)(p + 0x18), *(s32 *)(p + 0x1C));
    fn_8013A978(arg1, arg2);
}

void fn_8013EFDC(O8013EFDC *self) {
    extern void fn_8013BC20(N8013EFDC *);
    extern void fn_8013A6DC(N8013EFDC *);
    extern s32 lbl_801FFEC8;
    extern List8013F2B8 *lbl_801FFECC;
    N8013EFDC *head;
    s32 v[4];
    N8013EFDC **tail;
    u32 flags;
    fn_8013D768();
    flags = self->flags;
    v[1] = self->blk->x8;
    v[2] = self->blk->x4;
    v[3] = self->blk->x0;
    fn_8013CC9C(&v[3], &v[2], &v[1], self->blk->xC);
    if (flags & 8) {
        fn_8013CCE0(self->blk->x10);
    }
    tail = 0;
    head = self->list;
    if ((flags & 0x04000000) && lbl_801FFECC != 0) {
        tail = &head;
        while (*tail != 0) {
            tail = &(*tail)->next;
        }
        *tail = (N8013EFDC *)lbl_801FFECC;
    }
    if ((flags & 0x1000) && (N8013EFDC *)lbl_801FFEC8 != 0 && ((N8013EFDC *)lbl_801FFEC8)->f58 != 0) {
        ((N8013EFDC *)lbl_801FFEC8)->next = head;
        head = (N8013EFDC *)lbl_801FFEC8;
    }
    fn_8013BC20(head);
    fn_8013A6DC(head);
    ((void (*)(O8013EFDC *, N8013EFDC *, u32))self->vt[0x48 / 4])(self, head, flags);
    fn_8013CB88(flags, self->x10);
    if (tail != 0) {
        *tail = 0;
    }
}

void fn_8013F120(void) {
    M2C_UNK fn_8013BC20(M2C_UNK);
    fn_8013BC20(0);
}

void fn_8013F144(void **arg0) {
    void *temp_r4;
    void *temp_r4_2;

    if (arg0 != NULL) {
        temp_r4 = *arg0;
        M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x30)(arg0, temp_r4);
        temp_r4_2 = *arg0;
        M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x34)(arg0, temp_r4_2);
    }
}

void *fn_8013F198(void) {
    extern void *fn_8015B08C();
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A5D80[];
    extern char lbl_801FF098, lbl_801FF0A0;
    extern char *lbl_801FFEC0;
    void *r = fn_8015B08C(lbl_801FFEC0 ? lbl_801FFEC0 : lbl_801A5D80);
    if (r == NULL) {
        fn_801615F4(&lbl_801FF098, 0x432, &lbl_801FF0A0);
    }
    return r;
}

void *fn_8013F1F4(void) {
    void *fn_8015ACF0(s32);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B0;
    extern f32 lbl_80201AE8;
    void *p = fn_8015ACF0(0x14);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF098, 0x44E, &lbl_801FF0B0);
    }
    memset(p, 0, 0x14);
    *(f32 *)((char *)p + 0xC) = lbl_80201AE8;
    return p;
}

void fn_8013F254(void *arg0) {
    M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF098;
    extern M2C_UNK lbl_801FF0B4;
    extern void *lbl_801FFECC;
    void *p;
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF098, 0x47D, &lbl_801FF0B4);
    }
    for (p = lbl_801FFECC; p != NULL; p = M2C_FIELD(p, void **, 8)) {
        if (p == arg0) return;
    }
    M2C_FIELD(arg0, void **, 8) = lbl_801FFECC;
    lbl_801FFECC = arg0;
}

void fn_8013F2B8(List8013F2B8 *arg0) {
    extern List8013F2B8 *lbl_801FFECC;
    List8013F2B8 **pp;
    List8013F2B8 *cur;
    if (arg0 != 0) {
        pp = &lbl_801FFECC;
        while ((cur = *pp) != 0) {
            if (cur == arg0) {
                *pp = arg0->next;
                arg0->next = 0;
                return;
            }
            pp = &cur->next;
        }
    } else {
        while (lbl_801FFECC != 0) {
            List8013F2B8 **n = &lbl_801FFECC->next;
            List8013F2B8 *t = *n;
            *n = 0;
            lbl_801FFECC = t;
        }
    }
}

extern char lbl_801A5D80[];
extern char lbl_801A7620[];
extern u32 lbl_801FFEC0;
extern s32 lbl_801FFEC8;
extern List8013F2B8 *lbl_801FFECC;
void fn_8013C3D0(void *);
void fn_8015E090(void *);
void fn_8013EFDC(O8013EFDC *);
void fn_8013F120(void);
s32 fn_8013E320(s32 *, s32 *);
s32 fn_8013E460(char *, char *, s32 *);
void fn_8013EF64(void *, s32, s32);
void fn_8013E0C8(FnE0C8Obj *, u32, f32 *);
void fn_8013F31C(void *);
void fn_8013F3B8(void *);
void fn_8013F31C(void *self) {
    char *p = self;
    fn_8013F8EC(*(void **)(p + 0x14));
    fn_8015AEB4(*(void **)(p + 0xC), 0x14);
    fn_8013C3D0(*(void **)(p + 0x8));
    if (*(void **)(p + 0x18) != 0) {
        fn_8015E090(*(void **)(p + 0x18));
    }
    if (*(void **)(p + 0x1C) != 0) {
        fn_8015B710(*(void **)(p + 0x1C), 7, 1);
    }
    if (*(void **)(p + 0x10) != 0) {
        fn_8015AEB4(*(void **)(p + 0x10), 0xC);
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x30))(self);
}

extern char lbl_801A5D80[];
extern char lbl_801A7620[];
extern u32 lbl_801FFEC0;
extern s32 lbl_801FFEC8;
extern List8013F2B8 *lbl_801FFECC;
void fn_8013C3D0(void *);
void fn_8015E090(void *);
void fn_8013EFDC(O8013EFDC *);
void fn_8013F120(void);
s32 fn_8013E320(s32 *, s32 *);
s32 fn_8013E460(char *, char *, s32 *);
void fn_8013EF64(void *, s32, s32);
void fn_8013E0C8(FnE0C8Obj *, u32, f32 *);
void fn_8013F31C(void *);
void fn_8013F3B8(void *);
void fn_8013F3B8(void *self) {
    if ((u32)self == lbl_801FFEC0) {
        lbl_801FFEC0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5D80) {
        lbl_801FFEC8 = 0;
        lbl_801FFECC = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5D80 + 0x14) + 0x38))(self);
}

void fn_8013F41C(void) {
    void fn_8015A960(void *, void *, void *, void *, int, int);
    fn_8015A960(lbl_801A5D80, lbl_801A7620, lbl_801A5D80 + 0x148, lbl_801A5D80 + 0x160, 0x54, 0x20);
    *(void **)(lbl_801A5D80 + 0x30) = fn_8013F31C;
    *(void **)(lbl_801A5D80 + 0x38) = fn_8013F3B8;
    *(void **)(lbl_801A5D80 + 0x3C) = fn_8013EFDC;
    *(void **)(lbl_801A5D80 + 0x50) = fn_8013F120;
    *(void **)(lbl_801A5D80 + 0x40) = fn_8013E320;
    *(void **)(lbl_801A5D80 + 0x44) = fn_8013E460;
    *(void **)(lbl_801A5D80 + 0x48) = fn_8013EF64;
    *(void **)(lbl_801A5D80 + 0x4C) = fn_8013E0C8;
}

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

#pragma dont_inline on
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

#pragma scheduling off
f32 fn_8013F760(f32 farg0, f32 farg1) {
    f32 fn_800EC580();
    void fn_800EC634(f32);
    f32 x;
    f32 pad[2];
    if (__fabsf(farg1) > __fabsf(farg0)) {
        x = farg0;
    } else {
        x = farg0 / farg1;
    }
    fn_800EC634(x);
    return farg0 - farg1 * fn_800EC580();
}
#pragma scheduling reset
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

#pragma dont_inline reset

typedef struct N8014683C {
    s32 unk0;
    struct N8014683C *next;
    s32 pad[4];
    void *unk18;
} N8014683C;
typedef struct M8014683C {
    struct M8014683C *next;
    s32 unk4;
} M8014683C;
#pragma dont_inline on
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

#pragma dont_inline reset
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

void fn_8013F9F8(void *a, void *b, s32 c, s32 fn, s32 idx, s32 args) {
    switch (idx) {
    case 0: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 1: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 2: ((void (*)(void *, s32, s32))fn)(a, *(s32 *)args, c); break;
    case 3: ((void (*)(void *, void *, s32))fn)(a, *(void **)args, c); break;
    case 4: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 5: ((void (*)(void *, void *, s32))fn)(a, b, c); break;
    case 6: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 7: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 8: ((void (*)(void *, void *, s32))fn)(a, b, *(s32 *)args); break;
    case 9: ((void (*)(void *, void *, s32, f32))fn)(a, b, c, *(f32 *)args); break;
    case 10: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    case 11: ((void (*)(void *, void *, s32, s32))fn)(a, b, c, *(s32 *)args); break;
    }
}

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
#pragma dont_inline reset

void fn_8013FB88(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 f = arg1 & 0x200;
    while (arg0 != NULL) {
        if (f != 0 && *(void **)((char *)arg0 + 0x18) != NULL) {
            fn_8013F9F8(*(void **)((char *)arg0 + 0x18), arg0, 0xA, arg2, arg3, arg4);
        }
        arg0 = *(void **)arg0;
    }
}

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

extern char lbl_801FF0C0, lbl_801FF0CC;
#define F8(p, o, t) (*(t *)((char *)(p) + (o)))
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

extern s32 fn_80141D80();
extern s32 lbl_801F99D0[];
void fn_8014070C(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) |= arg1;
    }
}

void fn_80140724(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 8) &= ~arg1;
    }
}

s32 fn_8014073C(void) {
    extern s32 lbl_801FFEEC;
    return lbl_801FFEEC;
}

s32 fn_80140744(void) {
    extern s32 lbl_801FFEF4;
    return lbl_801FFEF4;
}

s32 fn_8014074C(void) {
    extern s32 lbl_801FFEF8;
    return lbl_801FFEF8;
}

s32 fn_80140754(void) {
    extern s32 lbl_801FFEF0;
    return lbl_801FFEF0;
}

s32 fn_8014075C(void) {
    extern s32 lbl_801FFEE8;
    return lbl_801FFEE8;
}

extern s32 fn_80141D80();
extern s32 lbl_801F99D0[];
s32 fn_80140764(void) {
    s32 i = fn_80141D80();
    if (i >= 0 && i < 9) {
        return lbl_801F99D0[i];
    }
    return 0;
}

s32 fn_801407B0(s32 i) {
    if (i >= 0 && i < 8) {
        return lbl_801F99D0[i];
    }
    return 0;
}

void fn_801407E0(void *obj, u32 cmd, f32 *val) {
    u8 *o = obj;
    f32 *f = (f32 *)o;
    if (obj != NULL) {
        switch (cmd) {
        case 12:
            if (*val >= 0.5) {
                *(u16 *)(o + 8) &= ~0x20;
            } else {
                *(u16 *)(o + 8) |= 0x20;
            }
            break;
        case 13:
        case 19:
            if (*(u16 *)(o + 8) & 0x40) {
                f[8] = *val;
            } else {
                f[8] = *val;
            }
            break;
        case 14:
        case 20:
            if (*(u16 *)(o + 8) & 0x40) {
                f[9] = *val;
            } else {
                f[11] = *val;
            }
            break;
        case 15:
        case 21:
            if (*(u16 *)(o + 8) & 0x40) {
                f[10] = *val;
            } else {
                f[10] = *val;
            }
            break;
        case 16:
            if (*(u16 *)(o + 8) & 0x40) {
                f[11] = *val;
            }
            break;
        case 17:
            if (*(u16 *)(o + 8) & 0x40) {
                f[12] = *val;
            }
            break;
        case 18:
            if (*(u16 *)(o + 8) & 0x40) {
                f[13] = *val;
            }
            break;
        case 9:
            o[0x10] = 255.0 * *val;
            break;
        case 10:
            o[0x11] = 255.0 * *val;
            break;
        case 11:
            o[0x12] = 255.0 * *val;
            break;
        case 22:
            o[0x13] = 255.0 * *val;
            break;
        }
    }
}

s32 fn_801421D0(void *);
s32 fn_801421E8(void *);
void fn_801562C0(void *);
void fn_8014097C(void *arg0) {
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = *(void **)((char *)p + 0xC)) {
            if (p != NULL) {
                fn_8013F5B0(*(s32 *)((char *)p + 0x48), p, *(s32 *)(*(char **)p + 0x40));
                fn_801562C0((void *)fn_801421D0(p));
                fn_801562C0((void *)fn_801421E8(p));
            }
        }
    }
}

void fn_801409F0(void *arg0, f32 farg0) {
    extern void fn_8013F570(s32, f32);
    extern void fn_801421D0(void *);
    extern void fn_801421E8(void *);
    extern void fn_801560B8(f32);
    void *p;
    if (arg0 == NULL) {
        return;
    }
    for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 0xC)) {
        if (p != NULL) {
            fn_8013F570(M2C_FIELD(p, s32 *, 0x48), farg0);
            fn_801421D0(p);
            fn_801560B8(farg0);
            fn_801421E8(p);
            fn_801560B8(farg0);
        }
    }
}

void fn_80140A70(void *arg0, void *arg1) {
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103B98(void *, void *);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    struct V12 { s32 a, b, c; };
    extern struct V12 lbl_8017B2D0;
    extern struct V12 lbl_8017B2DC;
    struct V12 v1 = lbl_8017B2D0;
    struct V12 v2 = lbl_8017B2DC;
    if (arg0 != NULL) {
        fn_8014206C(arg0, &v1);
        fn_80142134(arg0, &v2);
        fn_80103B58(&v2, &v1, arg1);
        fn_80103B98(arg1, arg1);
    }
}

void fn_80140B18(u8* self, u8* col, f32 val) {
    extern f32 lbl_80201B08;
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void fn_8011A428(void*, f32, f32, f32, f32, f32, f32);
    extern void fn_8011A6C0(void*, s32*);
    extern void fn_8011A6E8(void*, s32);
    s32 tmp;
    s32 pad;
    u16 fl = *(u16*)(self + 8);
    if (!(fl & 0x20) && ((fl & 3) != 0)) {
        if (fl & 0x14) {
            if (self[0x14] != col[0] || self[0x15] != col[1] || self[0x16] != col[2] || self[0x17] != col[3]) {
                s32 *p = &tmp;
                tmp = *(s32*)col;
                fn_8011A6C0(self + 0x50, p);
                *(s32*)(self + 0x14) = *(s32*)col;
                *(u16*)(self + 8) |= 0x80;
            }
            if (*(u16*)(self + 8) & 0x80) {
                fn_8011A6E8(self + 0x50, *(s32*)(self + 0x4c));
                *(u16*)(self + 8) &= ~0x80;
            }
        }
        if (*(s32*)(self + 0x90) != 0) {
            if (*(f32*)(self + 0x38) != val) {
                f32 t;
                *(f32*)(self + 0x38) = val;
                t = val * lbl_80201B08;
                fn_8011A428(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
                *(u16*)(self + 8) |= 0x100;
            }
            if (*(u16*)(self + 8) & 0x100) {
                fn_8011A6E8(self + 0x94, *(s32*)(self + 0x90));
                *(u16*)(self + 8) &= ~0x100;
            }
        }
    }
}

void fn_80140C74(s32 arg) {
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103B34(void *, void *, void *);
    extern void fn_8011A6A4(void *, f32, f32, f32);
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8;
    f32 *arg0 = (f32 *)arg;
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 spC[3];
    s32 n;
    u8 *o;
    s32 i;
    sp24[0] = arg0[3];
    sp24[1] = arg0[7];
    sp24[2] = arg0[11];
    fn_80103B98(sp24, sp30);
    n = lbl_801FFEE8;
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = (u8 *)lbl_801F99D0[i];
        } else {
            o = NULL;
        }
        if (*(s32 *)(o + 0x90) != 0) {
            switch (*(u16 *)(o + 8) & 3) {
            case 2:
            case 3:
                fn_80103B58(sp24, o + 0x3C, spC);
                fn_80103B98(spC, spC);
                fn_80103B34(spC, sp30, sp18);
                break;
            case 1:
                fn_80103B34(o + 0x3C, sp30, sp18);
                break;
            default:
                fn_801615F4(&lbl_801FF0D0, 0x26B, &lbl_801FF0D8);
                break;
            }
            fn_80103B98(sp18, sp18);
            fn_8011A6A4(o + 0x94, sp18[0], sp18[1], sp18[2]);
            *(u16 *)(o + 8) |= 0x100;
        }
    }
}

void fn_80140DBC(u8 *self, void *arg1, s32 arg2) {
    extern void fn_8011A6C0(void *, void *);
    extern void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    extern void fn_80103888(void *, void *, void *);
    extern void fn_801038DC(void *, void *, void *);
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103B98(void *, void *);
    extern struct Vec12_80140DBC lbl_8017B2D0;
    extern struct Vec12_80140DBC lbl_8017B2DC;
    extern f32 lbl_80201B08, lbl_80201B0C, lbl_80201B10, lbl_80201B14;
    extern s32 lbl_801FFEF0;
    s32 sp2C;
    *(s32 *)(self + 0x90) = arg2;
    if (arg2 != 0) {
        f32 t;
        s32 *p = &sp2C;
        sp2C = *(s32 *)(self + 0x10);
        fn_8011A6C0(self + 0x94, p);
        *(f32 *)(self + 0x38) = lbl_80201B14;
        t = *(f32 *)(self + 0x38) * lbl_80201B08;
        fn_8011A428(self + 0x94, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, t, lbl_80201B0C, lbl_80201B10 - t);
        switch (*(u16 *)(self + 8) & 3) {
        case 2:
        case 3:
            fn_8014206C(self, self + 0x3C);
            fn_80103888(arg1, self + 0x3C, self + 0x3C);
            break;
        case 1: {
            struct Vec12_80140DBC v2;
            struct Vec12_80140DBC v1;
            v1 = lbl_8017B2D0;
            v2 = lbl_8017B2DC;
            if (self != 0) {
                fn_8014206C(self, &v1);
                fn_80142134(self, &v2);
                fn_80103B58(&v2, &v1, self + 0x3C);
                fn_80103B98(self + 0x3C, self + 0x3C);
            }
            fn_801038DC(arg1, self + 0x3C, self + 0x3C);
            fn_80103B98(self + 0x3C, self + 0x3C);
            break;
        }
        default:
            fn_801615F4(&lbl_801FF0D0, 0x2AB, &lbl_801FF0D8);
            break;
        }
        *(u16 *)(self + 8) |= 0x100;
        lbl_801FFEF0 |= arg2;
    }
}

void fn_80140F48(u8 *arg0, void *arg1) {
    extern f32 lbl_80201B0C;
    extern f32 lbl_80201B10;
    extern void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011A444(void *, s32, f32);
    extern void fn_8011A5C4(void *, s32, f32, f32);
    extern void fn_8011A694(void *, f32, f32, f32);
    extern void fn_8011A6C0(void *, s32 *);
    extern void fn_80103888(void *, f32 *, f32 *);
    extern void fn_8014206C(void *, void *);
    f32 v[3];
    s32 sp10[1];
    s32 *p = sp10;
    sp10[0] = *(s32 *)(arg0 + 0x10);
    fn_8011A6C0(arg0 + 0x50, p);
    *(s32 *)(arg0 + 0x14) = *(s32 *)(arg0 + 0x10);
    fn_8014206C(arg0, v);
    fn_80103888(arg1, v, v);
    fn_8011A694(arg0 + 0x50, v[0], v[1], v[2]);
    fn_8011A694(arg0 + 0x94, v[0], v[1], v[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        fn_8011A428(arg0 + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
        return;
    } else {
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        s32 c = *(s32 *)(arg0 + 0x30);
        fn_8011A5C4(arg0 + 0x50, c, b, a);
        fn_8011A444(arg0 + 0x50, 0, lbl_80201B0C);
        fn_8011A5C4(arg0 + 0x94, c, b, a);
    }
}

void fn_80141064(u8 *arg0, void *arg1) {
    typedef struct { s32 x, y, z; } V3i;
    extern V3i lbl_8017B2D0;
    extern V3i lbl_8017B2DC;
    extern void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011A444(void *, s32, f32);
    extern void fn_8011A5C4(void *, s32, f32, f32);
    extern void fn_8011A694(void *, f32, f32, f32);
    extern void fn_8011A6A4(void *, f32, f32, f32);
    extern void fn_80103888(void *, f32 *, f32 *);
    extern void fn_801038DC(void *, f32 *, f32 *);
    extern void fn_80103B58(void *, void *, f32 *);
    extern void fn_80103B98(f32 *, f32 *);
    extern void fn_8014206C(void *, void *);
    extern void fn_80142134(void *, void *);
    f32 v[3];
    f32 w[3];
    V3i sp1C;
    V3i sp10;
    fn_8014206C(arg0, v);
    fn_80103888(arg1, v, v);
    sp10 = lbl_8017B2D0;
    sp1C = lbl_8017B2DC;
    if (arg0 != NULL) {
        fn_8014206C(arg0, &sp10);
        fn_80142134(arg0, &sp1C);
        fn_80103B58(&sp1C, &sp10, w);
        fn_80103B98(w, w);
    }
    fn_801038DC(arg1, w, w);
    fn_80103B98(w, w);
    fn_8011A694(arg0 + 0x50, v[0], v[1], v[2]);
    fn_8011A694(arg0 + 0x94, v[0], v[1], v[2]);
    fn_8011A6A4(arg0 + 0x50, w[0], w[1], w[2]);
    if (*(u16 *)(arg0 + 8) & 0x40) {
        fn_8011A428(arg0 + 0x50, *(f32 *)(arg0 + 0x20), *(f32 *)(arg0 + 0x24), *(f32 *)(arg0 + 0x28), *(f32 *)(arg0 + 0x2C), *(f32 *)(arg0 + 0x30), *(f32 *)(arg0 + 0x34));
    } else {
        s32 e;
        s32 c;
        f32 a = *(f32 *)(arg0 + 0x28);
        f32 b = *(f32 *)(arg0 + 0x2C);
        f32 d;
        c = *(s32 *)(arg0 + 0x30);
        d = *(f32 *)(arg0 + 0x20);
        e = *(s32 *)(arg0 + 0x24);
        fn_8011A5C4(arg0 + 0x50, c, b, a);
        fn_8011A5C4(arg0 + 0x94, c, b, a);
        fn_8011A444(arg0 + 0x50, e, d);
    }
}

void fn_80141220(u8 *arg0) {
    typedef struct LN141220 { struct LN141220 *next; u8 *data; } LN141220;
    extern LN141220 *lbl_801FFEE4;
    extern s32 lbl_801F99D0[];
    extern s32 lbl_801FFEE8, lbl_801FFEEC, lbl_801FFEF0, lbl_801FFEF4, lbl_801FFEF8;
    extern f32 lbl_80201B0C, lbl_80201B10, lbl_80201B18;
    extern void fn_80103888(void *, f32 *, f32 *);
    extern void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011A694(void *, f32, f32, f32);
    extern void fn_8011A6C0(void *, s32 *);
    extern void fn_80140B18(s32 *, f32);
    extern void fn_80140DBC(void *, void *, s32);
    extern void fn_80140F48(void *, void *);
    extern void fn_80141064(void *, void *);
    extern s32 fn_80141D80(s32);
    extern s32 fn_80141E6C(s32);
    extern void fn_8014206C(void *, f32 *);
    s32 sp34;
    f32 sp28[3];
    s32 sp24;
    s32 *p24 = &sp24;
    s32 *p34 = &sp34;
    u8 *vec = arg0 + 0x54;
    u8 **tbl = (u8 **)lbl_801F99D0;
    s32 cnt = 0;
    s32 i;
    s32 n;
    LN141220 *node;
    u8 *o;
    s32 idx;
    s32 flags;
    s32 kind;
    f32 scale;
    lbl_801FFEEC = 0;
    lbl_801FFEF0 = 0;
    lbl_801FFEF4 = 0;
    lbl_801FFEF8 = 0;
    for (i = 0; i < 9; i++) {
        tbl[i] = NULL;
    }
    node = lbl_801FFEE4;
    lbl_801FFEE8 = 0;
    scale = lbl_80201B18;
    for (; cnt < 8 && node != NULL; node = node->next) {
        o = node->data;
        if (o == NULL) continue;
        if (*(u16 *)(o + 8) & 0x20) continue;
        flags = *(u16 *)(o + 8) & 0x1C;
        kind = *(u16 *)(o + 8) & 3;
        if (flags == 0) continue;
        if (kind == 0) {
            idx = 8;
            if (tbl[8] != NULL) continue;
        } else {
            idx = lbl_801FFEE8++;
        }
        tbl[idx] = o;
        *(s32 *)(o + 0x4C) = fn_80141E6C(idx);
        cnt = lbl_801FFEE8;
        *(s32 *)(o + 0x90) = 0;
        switch (kind) {
        case 0:
            continue;
        case 1:
            fn_8014206C(o, sp28);
            sp28[0] *= scale;
            sp28[1] *= scale;
            sp28[2] *= scale;
            fn_80103888(vec, sp28, sp28);
            if (*(u16 *)(o + 8) & 4) {
                fn_8011A694(o + 0x50, sp28[0], sp28[1], sp28[2]);
                fn_8011A428(o + 0x50, lbl_80201B10, lbl_80201B0C, lbl_80201B0C, lbl_80201B10, lbl_80201B0C, lbl_80201B0C);
            }
            if (*(u16 *)(o + 8) & 8) {
                fn_8011A694(o + 0x94, sp28[0], sp28[1], sp28[2]);
            }
            break;
        case 2:
            fn_80140F48(o, vec);
            break;
        case 3:
            fn_80141064(o, vec);
            break;
        }
        if (flags & 0x14) {
            sp24 = *(s32 *)(o + 0x10);
            fn_8011A6C0(o + 0x50, p24);
            *(s32 *)(o + 0x14) = *(s32 *)(o + 0x10);
            *(u16 *)(o + 8) |= 0x80;
            switch (*(u16 *)(o + 8) & 3) {
            case 1:
                break;
            case 2:
            case 3:
                lbl_801FFEF4 |= *(s32 *)(o + 0x4C);
                break;
            default:
                fn_801615F4(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
                break;
            }
            if (*(u16 *)(o + 8) & 4) {
                lbl_801FFEEC |= *(s32 *)(o + 0x4C);
            }
            if (*(u16 *)(o + 8) & 0x10) {
                lbl_801FFEF8 |= *(s32 *)(o + 0x4C);
            }
        } else if (flags & 8) {
            fn_80140DBC(o, vec, *(s32 *)(o + 0x4C));
        }
    }
    idx = fn_80141D80(0x100);
    if (idx >= 0 && idx < 9) {
        o = tbl[idx];
    } else {
        o = NULL;
    }
    if (o == NULL) {
        for (; node != NULL; node = node->next) {
            o = node->data;
            if (o != NULL && !(*(u16 *)(o + 8) & 0x20) && (*(u16 *)(o + 8) & 3) == 0 && (*(u16 *)(o + 8) & 0x14)) {
                idx = 8;
                if (tbl[8] != NULL) break;
                tbl[idx] = o;
                *(s32 *)(o + 0x4C) = fn_80141E6C(idx);
                break;
            }
        }
    }
    n = lbl_801FFEE8;
    for (i = 0; cnt < 8 && i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL && (*(u16 *)(o + 8) & 8) && (*(u16 *)(o + 8) & 0x14)) {
            fn_80140DBC(o, vec, fn_80141E6C(cnt++));
        }
    }
    for (i = 0; i < n; i++) {
        if (i >= 0 && i < 8) {
            o = tbl[i];
        } else {
            o = NULL;
        }
        if (o != NULL) {
            sp34 = *(s32 *)(o + 0x10);
            fn_80140B18(p34, *(f32 *)(o + 0x38));
        }
    }
}

void fn_8014167C(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern u8 lbl_801A6074[], lbl_801A6080[];
    extern LNode14167C *fn_801579CC(LNode14167C *, void *);
    extern void fn_801417DC(void *);
    LNode14167C **pp;
    LNode14167C *n;
    if (arg0 != 0) {
        for (n = lbl_801FFEE4; n != 0; n = n->next) {
            if ((void *)n->data == arg0) {
                fn_801417DC(arg0);
                break;
            }
        }
        if (arg0 != 0) {
            ((Obj14167C *)arg0)->cnt++;
            if (((Obj14167C *)arg0)->cnt == 0xFFFF) {
                fn_801615F4(lbl_801A6074, 0x5D, lbl_801A6080);
            }
        }
        pp = &lbl_801FFEE4;
        while (*pp != 0) {
            u8 p = prio14167C(arg0);
            if (prio14167C((Obj14167C *)(*pp)->data) > p) {
                break;
            }
            pp = (LNode14167C **)*pp;
        }
        *pp = fn_801579CC(*pp, arg0);
    }
}

void fn_8014179C(void *arg0) {
    LNode14179C *p;
    for (p = arg0; p != 0; p = p->next) {
        fn_8014167C(p);
    }
}

void fn_801417DC(Obj141EDC *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    s32 *p;
    s32 i;
    s32 r;
    u16 v;
    LNode14167C **pp;
    if (arg0 != NULL) {
        for (pp = &lbl_801FFEE4; *pp != NULL; pp = (LNode14167C **)*pp) {
            if ((void *)(*pp)->data == (void *)arg0) {
                p = lbl_801F99D0;
                for (i = 0; i < 9; i++) {
                    if ((void *)arg0 == (void *)p[i]) {
                        p[i] = 0;
                    }
                }
                *pp = fn_80157B10(*pp);
                if (arg0 != NULL) {
                    v = *(u16 *)((u8 *)arg0 + 4);
                    r = ((u16)0xFFFF == v);
                    switch (r) {
                    case 0:
                        *(u16 *)((u8 *)arg0 + 4) = v - 1;
                        r = (v == 0);
                        break;
                    default:
                        break;
                    }
                    if (r != 0 && arg0 != NULL) {
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x30))(arg0);
                        (*(void (**)(void *))(*(u8 **)arg0 + 0x34))(arg0);
                    }
                }
                break;
            }
        }
    }
}

void fn_8014195C(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    extern void fn_801417DC(void *);
    int i;
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    LNode14179C *p;
    if ((p = arg0) != 0) {
        for (; p != 0; p = p->next) {
            fn_801417DC(p);
        }
    } else {
        for (i = 0; i < 9; i++) {
            lbl_801F99D0[i] = 0;
        }
        lbl_801FFEE8 = 0;
        while (lbl_801FFEE4) {
            if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
                cp = &obj->cnt;
                v = *cp;
                r = (v == 0xFFFF);
                switch (r) {
                case 0:
                    *cp = v - 1;
                    r = (v == 0);
                    break;
                default:
                    break;
                }
                if (r != 0) {
                    if (obj != NULL) {
                        (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                        (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                    }
                }
            }
            lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
        }
    }
}

void fn_80141AB0(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
    }
    fn_8014167C(arg0);
}

void fn_80141BF4(void *arg0) {
    extern LNode14167C *lbl_801FFEE4;
    extern LNode14167C *fn_80157B10(LNode14167C *);
    extern s32 lbl_801FFEE8;
    LNode14179C *q;
    s32 pad[2];
    s32 r;
    register u16 v;
    Obj14167C *obj;
    u16 *cp;
    int i;
    for (i = 0; i < 9; i++) {
        lbl_801F99D0[i] = 0;
    }
    lbl_801FFEE8 = 0;
    while (lbl_801FFEE4) {
        if ((obj = (Obj14167C *)lbl_801FFEE4->data) != NULL) {
            cp = &obj->cnt;
            v = *cp;
            r = (v == 0xFFFF);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0) {
                if (obj != NULL) {
                    (*(void (**)(void *))((u8 *)obj->vt + 0x30))(obj);
                    (*(void (**)(void *))((u8 *)obj->vt + 0x34))(obj);
                }
            }
        }
        lbl_801FFEE4 = fn_80157B10(lbl_801FFEE4);
    }
    for (q = arg0; q != 0; q = q->next) {
        fn_8014167C(q);
    }
}

void *fn_80141D4C(u32 arg0) {
    extern LNode141D4C *lbl_801FFEE4;
    LNode141D4C *n = lbl_801FFEE4;
    u32 m = arg0 & 3;
    while (n != 0) {
        if (m == (n->data->flags & 3)) {
            return n->data;
        }
        n = n->next;
    }
    return 0;
}

s32 fn_80141D80(s32 arg0) {
    s32 r;
    switch (arg0) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    case 0x100: r = 8; break;
    default:
        fn_801615F4(&lbl_801FF0D0, 0x487, &lbl_801FF0D8);
        break;
    }
    return r;
}

s32 fn_80141E6C(u32 arg0) {
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    case 4: return 0x10;
    case 5: return 0x20;
    case 6: return 0x40;
    case 7: return 0x80;
    case 8: return 0x100;
    default: return 0;
    }
}

void fn_80141EDC(void **arg0) {
    void fn_801417DC(void *);
    u16 lim = 0xFFFF;
    void **next;
    void **p = arg0;
    while (p != NULL) {
        u16 *cp;
        u16 v;
        s32 r;
        next = (void **)p[3];
        fn_801417DC(p);
        if (p != NULL) {
            cp = (u16 *)((char *)p + 4);
            v = *cp;
            r = (lim == v);
            switch (r) {
            case 0:
                *cp = v - 1;
                r = (v == 0);
                break;
            default:
                break;
            }
            if (r != 0 && p != NULL) {
                void **vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x30 / 4])(p, vt);
                vt = (void **)p[0];
                ((void (*)(void *, void *))vt[0x34 / 4])(p, vt);
            }
        }
        p = next;
    }
}

void fn_80141FAC(void *arg0, s32 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) *arg1;
}

void fn_80141FB8(void *arg0, s32 arg1, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x20) = farg0;
        M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    }
}

void fn_80141FCC(void *arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x2C) = farg0;
        M2C_FIELD(arg0, f32 *, 0x28) = farg1;
        M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    }
}

void fn_80141FE4(void *arg0, s32 arg1) {
    struct S { char pad[0x18]; void *unk18; } *p = arg0;
    extern void fn_80156480(void *, s32);
    extern void *fn_80156CE8();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60CC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x54E, &lbl_801FF0E4);
    }
    if (p->unk18 == NULL) {
        p->unk18 = fn_80156CE8();
        if (p->unk18 == NULL) {
            fn_801615F4(&lbl_801FF0D0, 0x551, lbl_801A60CC);
        }
    }
    fn_80156480(p->unk18, arg1);
}

s32 fn_8014206C(void *arg0) {
    extern void fn_80156744();
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x18) != NULL) {
        fn_80156744(*(void **)((char *)arg0 + 0x18));
        return 1;
    }
    return 0;
}

void fn_801420AC(void *arg0, s32 arg1) {
    struct S { char pad[0x1C]; void *unk1C; } *p = arg0;
    extern void fn_80156480(void *, s32);
    extern void *fn_80156CE8();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801A60DC[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0E4;
    if (p == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x572, &lbl_801FF0E4);
    }
    if (p->unk1C == NULL) {
        p->unk1C = fn_80156CE8();
        if (p->unk1C == NULL) {
            fn_801615F4(&lbl_801FF0D0, 0x575, lbl_801A60DC);
        }
    }
    fn_80156480(p->unk1C, arg1);
}

extern void fn_80156744();
s32 fn_80142134(void *arg0) {
    if (arg0 != NULL && *(void **)((char *)arg0 + 0x1C) != NULL) {
        fn_80156744(*(void **)((char *)arg0 + 0x1C));
        return 1;
    }
    return 0;
}

void *fn_80142174(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern char *lbl_801FFEE0;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
    }
    return var_r31;
}

s32 fn_801421D0(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x18);
    }
    return 0;
}

s32 fn_801421E8(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x1C);
    }
    return 0;
}

s32 fn_80142200(Dst142200 *self, Src142200 *src) {
    extern char lbl_801A6110[];
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0F0;
    extern void *fn_801563E8(s32);
    extern void fn_8016164C(void *, s32, void *);
    extern void OSReport(const char *, ...);
    register f32 *s;
    RcObj142200 *n;
    f32 a, b, c, d, e, f;
    s32 w;
    u16 fl, fm;
    self->i10 = src->i0C;
    fl = src->flags;
    if (self != NULL) {
        self->flags |= fl;
    }
    fm = src->flags;
    switch (fm & 3) {
    case 0:
        break;
    case 1:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        break;
    case 2:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        if (src->flagsA & 1) {
            if (self != NULL) {
                self->flags |= 0x40;
            }
            s = src->vals;
            f = s[5]; e = s[4]; d = s[3];
            if (self != NULL) {
                self->f2C = d;
                self->f30 = e;
                self->f34 = f;
            }
        } else {
            s = src->vals;
            w = ((s32 *)s)[2]; b = s[1]; a = s[0];
            if (self != NULL) {
                self->f28 = a;
                self->f2C = b;
                *(s32 *)&self->f30 = w;
            }
        }
        break;
    case 3:
        n = fn_801563E8(src->i10);
        REL_SET2(self, objA, n);
        n = fn_801563E8(src->i14);
        REL_SET2(self, objB, n);
        if (src->flagsA != 0) {
            if (self != NULL) {
                self->flags |= 0x40;
            }
            s = src->vals;
            f = s[5]; e = s[4]; d = s[3]; c = s[2]; b = s[1]; a = s[0];
            if (self != NULL) {
                self->f20 = a;
                self->f24 = b;
                self->f28 = c;
            }
            if (self != NULL) {
                self->f2C = d;
                self->f30 = e;
                self->f34 = f;
            }
        } else {
            s = src->vals;
            w = ((s32 *)s)[4]; a = s[2]; b = s[3];
            if (self != NULL) {
                self->f28 = a;
                self->f2C = b;
                *(s32 *)&self->f30 = w;
            }
            s = src->vals;
            w = ((s32 *)s)[1]; a = s[0];
            if (self != NULL) {
                self->f20 = a;
                *(s32 *)&self->f24 = w;
            }
        }
        break;
    default:
        OSReport(lbl_801A6110);
        fn_8016164C(&lbl_801FF0D0, 0x63F, &lbl_801FF0F0);
        break;
    }
    return 0;
}

void *fn_80142634(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A5FF8[];
    extern char *lbl_801FFEE0;
    extern M2C_UNK lbl_801FF0D0;
    extern M2C_UNK lbl_801FF0EC;
    extern M2C_UNK lbl_801FF0F4;
    void *head;
    void **tail = &head;
    void **var_r31;
    s32 pad[2];

    while (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8015B08C(lbl_801FFEE0 ? lbl_801FFEE0 : lbl_801A5FF8);
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
            }
            *tail = var_r31;
        } else {
            *tail = fn_8015B08C();
            if (*tail == NULL) {
                fn_801615F4(&lbl_801FF0D0, 0x661, &lbl_801FF0F4);
            }
        }
        ((void (*)(void *, void *))(*(void ***)*tail)[0x3C / 4])(*tail, arg0);
        arg0 = (void **)arg0[1];
        tail = (void **)((char *)*tail + 0xC);
    }
    *tail = NULL;
    return head;
}

void fn_80142730(char *a, char *b) {
    void *fn_8013F7BC(void *);
    void fn_8013F8EC();
    void fn_80156108(void *, void *);
    char *p;
    char *q;
    if (a == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p ? *(char **)(p + 0xC) : NULL, q = q ? *(char **)q : NULL) {
        if (p != NULL && q != NULL) {
            if (*(void **)(p + 0x48) != NULL) {
                fn_8013F8EC(*(void **)(p + 0x48));
            }
            *(void **)(p + 0x48) = fn_8013F7BC(*(void **)(q + 4));
            fn_80156108(p != NULL ? *(void **)(p + 0x18) : NULL, *(void **)(q + 8));
            fn_80156108(p != NULL ? *(void **)(p + 0x1C) : NULL, *(void **)(q + 0xC));
        }
    }
}

void fn_8014280C(void *arg0) {
    extern M2C_UNK fn_8013F8EC(s32);
    extern char lbl_801A5FF8[];
    char *self = (char *)arg0;
    void **obj;
    s32 pad[2];
    fn_8013F8EC(*(s32 *)(self + 0x48));
    obj = self != NULL ? *(void ***)(self + 0x18) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    obj = self != NULL ? *(void ***)(self + 0x1C) : NULL;
    if (obj != NULL) {
        int r;
        u16 v = *(u16 *)((u8 *)obj + 4);
        r = ((u16)0xFFFF == v);
        switch (r) {
        case 0:
            *(u16 *)((u8 *)obj + 4) = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && obj != NULL) {
            (*(void (**)(void *))((u8 *)obj[0] + 0x30))(obj);
            (*(void (**)(void *))((u8 *)obj[0] + 0x34))(obj);
        }
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x30))(self);
}

#define REL_SET(self, off, nv) \
    do { \
        void **o_; \
        u16 v_; \
        s32 r_; \
        if ((self) != NULL) { \
            o_ = *(void ***)((u8 *)(self) + (off)); \
            if (o_ != NULL) { \
                v_ = *(u16 *)((u8 *)o_ + 4); \
                r_ = (v_ == 0xFFFF); \
                if (r_ == 0) { \
                    *(u16 *)((u8 *)o_ + 4) = v_ - 1; \
                    r_ = (v_ == 0); \
                } \
                if (r_ != 0 && o_ != NULL) { \
                    (*(void (**)(void *))((u8 *)o_[0] + 0x30))(o_); \
                    (*(void (**)(void *))((u8 *)o_[0] + 0x34))(o_); \
                } \
            } \
            *(void **)((u8 *)(self) + (off)) = (nv); \
        } \
    } while (0)

extern char lbl_801A5FF8[];
extern u32 lbl_801FFEE0;
extern u32 lbl_801FFEE4;
void fn_80142980(void *);
void fn_80142980(void *self) {
    if ((u32)self == lbl_801FFEE0) {
        lbl_801FFEE0 = 0;
    }
    if ((u32)self == (u32)lbl_801A5FF8) {
        lbl_801FFEE4 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A5FF8 + 0x14) + 0x38))(self);
}

void fn_801429E0(void) {
    extern char lbl_801A5FF8[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_8014280C(void *);
    void fn_80142980(void *);
    void fn_80142200(void *);
    void fn_801407E0(void *);
    fn_8015A960(lbl_801A5FF8, lbl_801A71B0, lbl_801A5FF8 + 0x13C, lbl_801A5FF8 + 0x154, 0x44, 0xD4);
    *(void **)(lbl_801A5FF8 + 0x30) = fn_8014280C;
    *(void **)(lbl_801A5FF8 + 0x38) = fn_80142980;
    *(void **)(lbl_801A5FF8 + 0x3C) = fn_80142200;
    *(void **)(lbl_801A5FF8 + 0x40) = fn_801407E0;
}

void fn_80142A5C(void *obj, u32 cmd, f32 *val) {
    f32 v[3];
    void *o = obj;
    f32 *p = val;
    if (o != NULL) {
        switch (cmd) {
        case 1:
            fn_801437A8(o, (s32)v);
            v[0] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 2:
            fn_801437A8(o, (s32)v);
            v[1] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 3:
            fn_801437A8(o, (s32)v);
            v[2] = *p;
            fn_80143814(o, (s32)v);
            break;
        case 5:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 6:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 7:
            fn_801436D0(o, (s32)v);
            v[0] = *p;
            fn_8014373C(o, (s32)v);
            break;
        case 9:
            fn_80144888(o, *p);
            break;
        case 10:
            fn_80144C2C(o, *p);
            break;
        case 11:
            fn_80144EEC(o, *p);
            break;
        case 12:
            fn_80144F14(o, *p);
            break;
        }
    }
}

extern void fn_80103930(s32, f32, f32, f32, f32, f32, f32);
extern void fn_801039CC(s32, f32, f32, f32, f32);
extern void fn_80103A9C(s32, f32, f32, f32, f32, f32, f32);
#pragma dont_inline on
s32 fn_80142BCC(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        fn_801039CC(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        fn_80103930(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        fn_80103A9C(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

s32 fn_80142C8C(char *p) {
    extern s32 fn_800EC0A0(f32);
    extern void fn_80102CDC(void);
    extern void fn_80103930(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_801039CC(void *, f32, f32, f32, f32);
    extern void fn_80103A9C(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011DA88(void *, s32);
    extern void fn_8011DD9C(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DF28(s32, s32, s32, s32);
    extern u8 lbl_801FAEA0[];
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    u8 *g = lbl_801FAEA0;
    char sp[0x40];
    s32 pad[2];
    s32 mode;
    f32 sx, sy, y, x, w, h, x2, y2;
    sx = (f32) * (u16 *)(g + 4) / (f32) * (u16 *)(g + 0xE);
    sy = (f32) * (u16 *)(g + 6) / (f32) * (u16 *)(g + 0x10);
    x = *(f32 *)(p + 0xC) * sx;
    y = *(f32 *)(p + 0x14) * sy;
    x2 = *(f32 *)(p + 0x10) * sx;
    y2 = *(f32 *)(p + 0x18) * sy;
    w = x2 - x;
    h = y2 - y;
    if (g[0x18] != 0) {
        fn_80102CDC();
        fn_8011DD9C(x, y, w, h, lbl_80201B30, lbl_80201B34);
    } else {
        fn_8011DEB8(x, y, w, h, lbl_80201B30, lbl_80201B34);
    }
    y = (f32) * (u16 *)(p + 0x20) * sy;
    y2 = (f32) * (u16 *)(p + 0x22) * sy;
    h = y2 - y;
    x = (f32) * (u16 *)(p + 0x1C) * sx;
    x2 = (f32) * (u16 *)(p + 0x1E) * sx;
    w = x2 - x;
    fn_8011DF28(fn_800EC0A0(x), fn_800EC0A0(y), fn_800EC0A0(w), fn_800EC0A0(h));
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        fn_801039CC(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        fn_80103930(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        fn_80103A9C(sp, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fn_8011DA88(sp, mode);
    return 1;
}

#pragma opt_common_subs off
s32 fn_80142F14(char *p) {
    extern s32 fn_800EC0A0(f32);
    extern f32 fn_800F02C0(f32, f64);
    extern void fn_80103930(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_80103A9C(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011DA88(void *, s32);
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DF28(s32, s32, s32, s32);
    extern u16 lbl_801FAEA0[];
    extern f64 lbl_80201B20;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    extern f64 lbl_80201B40;
    extern f32 lbl_80201B48;
    char sp[0x40];
    s32 pad[1];
    s32 mode;
    f32 a, c, b, d, lim, t, a0;
    u16 *g = lbl_801FAEA0;
    a0 = *(f32 *)(p + 0x14);
    if (a0 >= (f32)g[3]) {
        return 0;
    }
    a = a0;
    lim = *(f32 *)(p + 0x18);
    c = *(f32 *)(p + 0xC);
    d = *(f32 *)(p + 0x10);
    lim = (lim < (f32)g[3]) ? lim : (f32)g[3];
    b = d - c;
    fn_8011DF28(fn_800EC0A0(c), fn_800EC0A0(a), fn_800EC0A0(b), fn_800EC0A0(lim - a));
    {
        f32 e = *(f32 *)(p + 0x18);
        f32 f = *(f32 *)(p + 0x14);
        f32 x = *(f32 *)(p + 0xC);
        f32 y = *(f32 *)(p + 0x10);
        f32 l2 = (e < (f32)g[3]) ? e : (f32)g[3];
        t = (l2 - f) / (e - f);
        fn_8011DEB8(x, f, y - x, l2 - f, lbl_80201B30, lbl_80201B34);
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1: {
        mode = 0;
        a = *(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B40 * (lbl_80201B20 * *(f32 *)(p + 0x40)), lbl_80201B40);
        b = a * *(f32 *)(p + 0x44);
        fn_80103930(sp, a, a * -(lbl_80201B48 * t - lbl_80201B34), -b, b, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    case 2:
        mode = 0;
        a = *(f32 *)(p + 0x40);
        fn_80103930(sp, a, -(t * (a - *(f32 *)(p + 0x44)) - a), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        a = *(f32 *)(p + 0x40);
        fn_80103A9C(sp, a, -(t * (a - *(f32 *)(p + 0x44)) - a), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fn_8011DA88(sp, mode);
    return 1;
}
#pragma opt_common_subs reset
s32 fn_8014315C(char *p) {
    extern s32 fn_800EC0A0(f32);
    extern f32 fn_800F02C0(f32, f64);
    extern void fn_80103930(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_80103A9C(void *, f32, f32, f32, f32, f32, f32);
    extern void fn_8011DA88(void *, s32);
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DF28(s32, s32, s32, s32);
    extern u8 lbl_801FAEA0[];
    extern f64 lbl_80201B20;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    extern f64 lbl_80201B40;
    extern f32 lbl_80201B48;
    extern f32 lbl_80201B4C;
    u32 s;
    u32 v;
    u8 *g = lbl_801FAEA0;
    char sp[0x40];
    f32 y0, x0, w, x1, h, t, a, b, f, e, c, d;
    s32 mode;
    s32 pad[2];
    s = *(u16 *)(g + 6) - 8;
    if (*(f32 *)(p + 0x18) < (f32)s) {
        return 0;
    }
    x0 = (f32) * (u16 *)(p + 0x1C);
    x1 = (f32) * (u16 *)(p + 0x1E);
    v = *(u16 *)(p + 0x20);
    if (v > s) {
    } else {
        v = s;
    }
    y0 = (f32)(v - s);
    h = (f32)(*(u16 *)(p + 0x22) - s) - y0;
    w = x1 - x0;
    fn_8011DF28(fn_800EC0A0(x0), fn_800EC0A0(y0), fn_800EC0A0(w), fn_800EC0A0(h));
    f = *(f32 *)(p + 0x14);
    c = *(f32 *)(p + 0xC);
    d = *(f32 *)(p + 0x10);
    if (f > (f32)s) {
        a = f;
    } else {
        a = (f32)s;
    }
    e = *(f32 *)(p + 0x18);
    b = (e - (f32)s) - (a - (f32)s);
    t = b / (e - f);
    fn_8011DEB8(c, a - (f32)s, d - c, b, lbl_80201B30, lbl_80201B34);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        mode = 0;
        a = *(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B40 * (lbl_80201B20 * *(f32 *)(p + 0x40)), lbl_80201B40);
        b = a * *(f32 *)(p + 0x44);
        fn_80103930(sp, a * (lbl_80201B48 * t + lbl_80201B4C), -a, -b, b, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        mode = 0;
        a = *(f32 *)(p + 0x44);
        fn_80103930(sp, t * (*(f32 *)(p + 0x40) - a) + a, a, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        mode = 1;
        a = *(f32 *)(p + 0x44);
        fn_80103A9C(sp, t * (*(f32 *)(p + 0x40) - a) + a, a, *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fn_8011DA88(sp, mode);
    return 1;
}

#pragma dont_inline reset

void fn_80143408(void *arg0) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    u32 *p;
    s32 x;
    if (!(*(u32 *)((char *)arg0 + 8) & 2) && fn_80144210(arg0) != 0) {
        x = 0;
        fn_801437A8(arg0, (s32)a);
        fn_80143D30(arg0, b);
        fn_801436D0(arg0, (s32)c);
        fn_80103514((char *)arg0 + 0x54, a, b, c);
        p = *(u32 **)((char *)arg0 + 0x24);
        p[2] &= ~2;
        p = *(u32 **)((char *)arg0 + 0x28);
        p[2] &= ~2;
        fn_801450F0(arg0, 0x40000000);
        fn_801450D8(arg0, 0x80000000);
    }
}

s32 fn_801434BC(char *p) {
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DF28(u16, u16, s32, s32);
    extern void fn_8011DA88(void *, s32);
    extern void fn_8016164C(void *, s32, void *);
    extern s32 fn_8014F600(void);
    extern void fn_8014EEB0(void);
    extern s32 fn_80142C8C(void *);
    extern s32 fn_80142F14(void *);
    extern s32 fn_8014315C(void *);
    extern void *lbl_801FFF04;
    extern char lbl_801A61D0[];
    extern char lbl_801FF0F8;
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B34;
    s32 pad2;
    char pad[0x30];
    char sp[12];
    s32 r;
    s32 t;
    if (p == NULL) {
        return 0;
    }
    t = fn_8014F600();
    fn_8014EEB0();
    lbl_801FFF04 = p;
    switch (t) {
    case 3:
        fn_8011DEB8(*(f32 *)(p + 0xC), *(f32 *)(p + 0x14), *(f32 *)(p + 0x10) - *(f32 *)(p + 0xC), *(f32 *)(p + 0x18) - *(f32 *)(p + 0x14), lbl_80201B30, lbl_80201B34);
        fn_8011DF28(*(u16 *)(p + 0x1C), *(u16 *)(p + 0x20), *(u16 *)(p + 0x1E) - *(u16 *)(p + 0x1C), *(u16 *)(p + 0x22) - *(u16 *)(p + 0x20));
        fn_8011DA88(sp, fn_80142BCC(p, (s32)sp));
        r = 1;
        break;
    case 0:
        r = fn_80142C8C(p);
        break;
    case 1:
        r = fn_80142F14(p);
        break;
    case 2:
        r = fn_8014315C(p);
        break;
    default:
        fn_8016164C(&lbl_801FF0F8, 0x274, lbl_801A61D0);
        return 0;
    }
    if (r == 0) {
        return 0;
    }
    fn_80143408(p);
    return 1;
}

void fn_8014366C(void) {
    M2C_UNK fn_8014ED98();
    M2C_UNK fn_8014EDE8();
    fn_8014ED98();
    fn_8014EDE8();
}

s32 fn_80143690(void *arg0) {
    M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    return M2C_FIELD(arg0, s32 *, 0x28);
}

void fn_801436D0(void *arg0, s32 arg1) {
    extern void fn_80156744(void *, s32);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    fn_80156744(*(void **)((char *)arg0 + 0x28), arg1);
}

void fn_8014373C(void *arg0, s32 arg1) {
    extern void fn_80156480(void *, s32);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2D5, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    fn_80156480(*(void **)((char *)arg0 + 0x28), arg1);
}

void fn_801437A8(void *arg0, s32 arg1) {
    extern void fn_80156744(void *, s32);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    fn_80156744(*(void **)((char *)arg0 + 0x24), arg1);
}

void fn_80143814(void *arg0, s32 arg1) {
    extern void fn_80156480(void *, s32);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    s32 pad[2];
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2ED, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    fn_80156480(*(void **)((char *)arg0 + 0x24), arg1);
}

void fn_80143880(u32 *arg0, void *arg1) {
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 sp24[3];
    u32 sp18[3];
    u32 sp0C[2];

    if (arg0 != NULL) {
        if (arg0[9] == 0U) {
            fn_801615F4(&lbl_801FF0F8, 0x302, lbl_801A61F0);
        }
        if (arg0[10] == 0U) {
            fn_801615F4(&lbl_801FF0F8, 0x303, lbl_801A6200);
        }
        if (arg0 == NULL) {
            fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        }
        if (arg0 == NULL) {
            fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        }
        fn_80156744(arg0[9], sp24);
        if (arg0 == NULL) {
            fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        }
        if (arg0 == NULL) {
            fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        }
        fn_80156744(arg0[10], sp18);
        fn_80103B58(sp18, sp24, arg1);
        fn_80103B98(arg1, arg1);
    }
}

f32 fn_8014398C(u32 *arg0) {
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern f32 fn_80103BF4();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    extern f32 lbl_80201B30;
    u32 sp2C[3];
    u32 sp20[3];
    u32 sp14[3];
    u32 sp8[2];

    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    if (arg0[9] == 0U) {
        fn_801615F4(&lbl_801FF0F8, 0x319, lbl_801A61F0);
    }
    if (arg0[10] == 0U) {
        fn_801615F4(&lbl_801FF0F8, 0x31A, lbl_801A6200);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    fn_80156744(arg0[9], sp2C);
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    fn_80156744(arg0[10], sp20);
    fn_80103B58(sp20, sp2C, sp14);
    return fn_80103BF4(sp14);
}

void fn_80143A90(void *self, void *outp, f32 ang) {
    extern void fn_80103310(void *, f32 *, f32);
    extern void fn_801038DC(void *, f32 *, f32 *);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    u32 *arg0 = self;
    f32 *out = outp;
    f32 v[3];
    f32 r[3];
    f32 w[3];
    f32 q[12];
    f32 b[3];
    f32 a[3];
    f32 pad[2];
    f32 len;
    if (arg0 != NULL) {
        if (arg0[9] == 0U) fn_801615F4(&lbl_801FF0F8, 0x302, lbl_801A61F0);
        if (arg0[10] == 0U) fn_801615F4(&lbl_801FF0F8, 0x303, lbl_801A6200);
        if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
        if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
        fn_80156744(arg0[9], a);
        if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
        if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
        fn_80156744(arg0[10], b);
        fn_80103B58(b, a, v);
        fn_80103B98(v, v);
    }
    if (1.0 - __fabs(v[1]) < 1e-3) {
        len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
        r[0] = len;
        r[1] = v[1] * (-v[0] / r[0]);
        r[2] = v[2] * (-v[0] / r[0]);
    } else {
        len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
        r[1] = len;
        r[0] = v[0] * (-v[1] / r[1]);
        r[2] = v[2] * (-v[1] / r[1]);
    }
    fn_80103310(q, v, -ang);
    fn_801038DC(q, r, w);
    fn_80103B98(w, out);
}

void fn_80143D30(void *self, void *outp) {
    extern void fn_80103310(void *, f32 *, f32);
    extern void fn_801038DC(void *, f32 *, f32 *);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern char lbl_801A61F0[], lbl_801A6200[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    typedef struct V3_43D30 { f32 x, y, z; } V3_43D30;
    u32 *arg0 = self;
    f32 q[12];
    f32 w[3];
    f32 r[3];
    f32 v[3];
    f32 b[3];
    f32 a[3];
    f32 pad[2];
    f32 len;
    f32 ang;
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            *(V3_43D30 *)outp = *(V3_43D30 *)&arg0[0x2c / 4];
            return;
        }
        ang = ((f32 *)arg0)[0x2c / 4];
        if (arg0 != NULL) {
            if (arg0[9] == 0U) fn_801615F4(&lbl_801FF0F8, 0x302, lbl_801A61F0);
            if (arg0[10] == 0U) fn_801615F4(&lbl_801FF0F8, 0x303, lbl_801A6200);
            if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            fn_80156744(arg0[9], a);
            if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            if (arg0 == NULL) fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            fn_80156744(arg0[10], b);
            fn_80103B58(b, a, v);
            fn_80103B98(v, v);
        }
        if (1.0 - (f64)__fabs(v[1]) < 1e-3) {
            len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
            r[0] = len;
            r[1] = v[1] * (-v[0] / r[0]);
            r[2] = v[2] * (-v[0] / r[0]);
        } else {
            len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
            r[1] = len;
            r[0] = v[0] * (-v[1] / r[1]);
            r[2] = v[2] * (-v[1] / r[1]);
        }
        fn_80103310(q, v, -ang);
        fn_801038DC(q, r, w);
        fn_80103B98(w, outp);
    }
}

void fn_80144000(u32 *arg0, void *arg1_) {
    typedef struct V144000 { f32 x, y, z; } V144000;
    typedef struct S144000 { char pad[0x2c]; V144000 pos; } S144000;
    V144000 *arg1 = arg1_;
    S144000 *s = (S144000 *)arg0;
    extern void fn_80103514(void *, void *, void *, void *);
    extern void fn_801038DC(void *, void *, f32 *);
    extern f32 fn_801441B8(f32, f32);
    extern void fn_80144200(void *);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    char *base = lbl_801A6158;
    f32 pad1[8];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    f32 pad0[2];
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            if (s->pos.x != arg1->x || s->pos.y != arg1->y || s->pos.z != arg1->z) {
                fn_80144200(arg0);
            }
            s->pos = *arg1;
            return;
        }
        if (arg0 != NULL) {
            if (arg0[9] == 0U) {
                fn_801615F4(&lbl_801FF0F8, 0x302, base + 0x98);
            }
            if (arg0[10] == 0U) {
                fn_801615F4(&lbl_801FF0F8, 0x303, base + 0xa8);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            }
            fn_80156744(arg0[9], sp18);
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            }
            fn_80156744(arg0[10], sp24);
            fn_80103B58(sp24, sp18, sp3C);
            fn_80103B98(sp3C, sp3C);
        }
        fn_80103514(sp48, base + 0xb8, base + 0xc4, sp3C);
        fn_801038DC(sp48, arg1, sp30);
        fn_80144888(arg0, fn_801441B8(-sp30[0], sp30[1]));
    }
}

f32 fn_801441B8(f32 x, f32 y) {
    extern f32 lbl_80201B30;
    extern f32 lbl_80201B50;
    extern f32 lbl_80201B54;
    f32 fn_800F01E8(f32, f32);
    if (lbl_80201B30 == y) {
        if (x >= lbl_80201B30) {
            return lbl_80201B50;
        }
        return lbl_80201B54;
    }
    return fn_800F01E8(x, y);
}

void fn_80144200(void *arg0) {
    *(u32 *)((char *)arg0 + 8) |= 0xC0000000;
}

s32 fn_80144210(void *arg0) {
    s32 ret = 1;
    s32 ok = 1;
    if (!(*(u32 *)((char *)arg0 + 8) & 0x40000000)) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x24)) == 0) {
            ok = 0;
        }
    }
    if (ok == 0) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x28)) == 0) {
            ret = 0;
        }
    }
    return ret;
}

static inline s32 chk801444D8(void *arg0) {
    s32 ok;
    s32 ret;
    ret = 1;
    ok = ret;
    if (!(*(u32 *)((char *)arg0 + 8) & 0x40000000)) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x24)) == 0) {
            ok = 0;
        }
    }
    if (ok == 0) {
        if (chk144210(*(F144210 **)((char *)arg0 + 0x28)) == 0) {
            ret = 0;
        }
    }
    return ret;
}

M2C_UNK fn_80102FB0(s32, s32);
void *fn_80144324(void *arg0);
void fn_8014428C(s32 arg0, s32 arg1) {
    fn_80102FB0((s32)fn_80144324((void *)arg0), arg1);
}

void *fn_80153BEC(void);
extern void fn_80103100(void *, void *);
void fn_801450F0(void *arg0, s32 arg1);
void *fn_801442C0(void *arg0) {
    char *p = arg0;
    if (*(u32 *)(p + 8) & 0x80000000) {
        if (*(void **)(p + 0x88) == NULL) {
            *(void **)(p + 0x88) = fn_80153BEC();
        }
        fn_80103100(p + 0x54, *(void **)(p + 0x88));
        fn_801450F0(p, 0x80000000);
    }
    return *(void **)(p + 0x88);
}

extern long lbl_801FF0F8;
extern long lbl_801FF100;
void fn_80143A90(void *, void *, f32);
void *fn_80144324(void *arg0) {
    extern void fn_80156744();
    char *p = arg0;
    V144324 sp4C;
    V144324 sp40;
    V144324 sp34;
    s32 pad[7];
    if (!(*(u32 *)(p + 8) & 2) && chk801444D8(p) != 0) {
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100); }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100); }
        fn_80156744(*(void **)(p + 0x24), &sp34);
        if (p != NULL) {
            if (*(u32 *)(p + 8) & 1) {
                sp40 = *(V144324 *)(p + 0x2C);
            } else {
                fn_80143A90(p, &sp40, *(f32 *)(p + 0x2C));
            }
        }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100); }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100); }
        fn_80156744(*(void **)(p + 0x28), &sp4C);
        fn_80103514(p + 0x54, &sp34, &sp40, &sp4C);
        *(u32 *)(*(char **)(p + 0x24) + 8) &= ~2;
        *(u32 *)(*(char **)(p + 0x28) + 8) &= ~2;
        fn_801450F0(p, 0x40000000);
        fn_801450D8(p, 0x80000000);
    }
    return p + 0x54;
}

void *fn_801444D8(void *arg0) {
    extern void fn_80156744();
    char *p = arg0;
    V144324 sp4C;
    V144324 sp40;
    V144324 sp34;
    s32 pad[7];
    if (!(*(u32 *)(p + 8) & 2) && chk801444D8(p) != 0) {
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100); }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100); }
        fn_80156744(*(void **)(p + 0x24), &sp34);
        if (p != NULL) {
            if (*(u32 *)(p + 8) & 1) {
                sp40 = *(V144324 *)(p + 0x2C);
            } else {
                fn_80143A90(p, &sp40, *(f32 *)(p + 0x2C));
            }
        }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100); }
        if (p == NULL) { fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100); }
        fn_80156744(*(void **)(p + 0x28), &sp4C);
        fn_80103514(p + 0x54, &sp34, &sp40, &sp4C);
        *(u32 *)(*(char **)(p + 0x24) + 8) &= ~2;
        *(u32 *)(*(char **)(p + 0x28) + 8) &= ~2;
        fn_801450F0(p, 0x40000000);
        fn_801450D8(p, 0x80000000);
    }
    return fn_801442C0(arg0);
}

f32 fn_801446C4(u32 *arg0) {
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern char lbl_801A6158[];
    extern f32 lbl_80201B30;
    char *base = lbl_801A6158;
    V144324 sp74;
    f32 pad[9];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    f32 pad0[2];
    f32 x;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    if (arg0[2] & 1) {
        if (arg0 != NULL) {
            if (arg0[2] & 1) {
                sp74 = *(V144324 *)(arg0 + 11);
            } else {
                fn_80143A90(arg0, &sp74, *(f32 *)(arg0 + 11));
            }
        }
        if (arg0 != NULL) {
            if (arg0[9] == 0U) {
                fn_801615F4(&lbl_801FF0F8, 0x302, base + 0x98);
            }
            if (arg0[10] == 0U) {
                fn_801615F4(&lbl_801FF0F8, 0x303, base + 0xa8);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
            }
            fn_80156744(arg0[9], sp14);
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
            }
            if (arg0 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
            }
            fn_80156744(arg0[10], sp20);
            fn_80103B58(sp20, sp14, sp38);
            fn_80103B98(sp38, sp38);
        }
        fn_80103514(sp44, base + 0xb8, base + 0xc4, sp38);
        fn_801038DC(sp44, &sp74, sp2C);
        x = -sp2C[0];
        return fn_801441B8(x, sp2C[1]);
    }
    return *(f32 *)(arg0 + 11);
}

void fn_80144888(void *arg0_, f32 ang) {
    typedef struct V144888 { f32 x, y, z; } V144888;
    typedef struct S144888 { char pad[0x2c]; V144888 pos; } S144888;
    u32 *arg0 = arg0_;
    S144888 *s = (S144888 *)arg0;
    extern void fn_80103310(void *, f32 *, f32);
    extern void fn_80103514(void *, void *, void *, void *);
    extern void fn_801038DC(void *, void *, f32 *);
    extern f32 fn_801441B8(f32, f32);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80156744();
    extern void fn_80103B58();
    extern void fn_80103B98();
    extern void fn_80143880(void *, void *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF100;
    char *base = lbl_801A6158;
    f32 out[3];
    f32 q[12];
    f32 w[3];
    f32 r[3];
    f32 v[3];
    f32 b[3];
    f32 a[3];
    f32 pad0[11];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];
    f32 len;
    f64 fa;
    if (arg0 != NULL) {
        if (arg0[2] & 1) {
            if (arg0 != NULL) {
                if (arg0[9] == 0U) {
                    fn_801615F4(&lbl_801FF0F8, 0x302, base + 0x98);
                }
                if (arg0[10] == 0U) {
                    fn_801615F4(&lbl_801FF0F8, 0x303, base + 0xa8);
                }
                if (arg0 == NULL) {
                    fn_801615F4(&lbl_801FF0F8, 0x2E1, &lbl_801FF100);
                }
                if (arg0 == NULL) {
                    fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
                }
                fn_80156744(arg0[9], a);
                if (arg0 == NULL) {
                    fn_801615F4(&lbl_801FF0F8, 0x2C9, &lbl_801FF100);
                }
                if (arg0 == NULL) {
                    fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
                }
                fn_80156744(arg0[10], b);
                fn_80103B58(b, a, v);
                fn_80103B98(v, v);
            }
            fa = __fabs(v[1]);
            if (1.0 - fa < 1e-3) {
                len = sqrt_80143A90(v[1] * v[1] + v[2] * v[2]);
                r[0] = len;
                r[1] = v[1] * (-v[0] / r[0]);
                r[2] = v[2] * (-v[0] / r[0]);
            } else {
                len = sqrt_80143A90(v[0] * v[0] + v[2] * v[2]);
                r[1] = len;
                r[0] = v[0] * (-v[1] / r[1]);
                r[2] = v[2] * (-v[1] / r[1]);
            }
            fn_80103310(q, v, -ang);
            fn_801038DC(q, r, w);
            fn_80103B98(w, out);
            if (arg0 != NULL) {
                if (arg0[2] & 1) {
                    if (s->pos.x != out[0] || s->pos.y != out[1] || s->pos.z != out[2]) {
                        arg0[2] |= 0xC0000000;
                    }
                    s->pos = *(V144888 *)out;
                    return;
                }
                fn_80143880(arg0, sp28);
                fn_80103514(sp34, base + 0xb8, base + 0xc4, sp28);
                fn_801038DC(sp34, out, sp1C);
                fn_80144888(arg0, fn_801441B8(-sp1C[0], sp1C[1]));
            }
        } else {
            if (s->pos.x != ang) {
                arg0[2] |= 0xC0000000;
            }
            s->pos.x = ang;
        }
    }
}

f32 fn_80144C08(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return lbl_80201B30;
    }
    return *(f32 *)((char *)arg0 + 0x40);
}

void fn_80144C2C(void *arg0, f32 farg0) {
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return;
    }
    *(f32 *)((char *)arg0 + 0x40) = farg0;
}

void fn_80144C4C(void *arg0, f32 farg0) {
    if (arg0 == NULL || *(u8 *)((char *)arg0 + 0x50) != 1) {
        return;
    }
    *(f32 *)((char *)arg0 + 0x44) = farg0;
}

f32 fn_80144C6C(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 fn_800F02C0(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28);
    case 2:
        return *(f32 *)(p + 0x40);
    case 3:
        return *(f32 *)(p + 0x40);
    default:
        return lbl_80201B30;
    }
}

f32 fn_80144D00(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 fn_800F02C0(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return -*(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28);
    case 2:
        return *(f32 *)(p + 0x44);
    case 3:
        return *(f32 *)(p + 0x44);
    default:
        return lbl_80201B30;
    }
}

f32 fn_80144D98(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 fn_800F02C0(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x44) * (-*(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28));
    case 2:
        return *(f32 *)(p + 0x48);
    case 3:
        return *(f32 *)(p + 0x48);
    default:
        return lbl_80201B30;
    }
}

f32 fn_80144E38(void *arg0) {
    extern f32 lbl_80201B28;
    extern f32 lbl_80201B2C;
    extern f32 lbl_80201B30;
    f32 fn_800F02C0(f32, f32);
    char *p = arg0;
    if (p == NULL) {
        return lbl_80201B30;
    }
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        return *(f32 *)(p + 0x44) * (*(f32 *)(p + 0x38) * fn_800F02C0(lbl_80201B28 * (lbl_80201B2C * *(f32 *)(p + 0x40)), lbl_80201B28));
    case 2:
        return *(f32 *)(p + 0x4C);
    case 3:
        return *(f32 *)(p + 0x4C);
    default:
        return lbl_80201B30;
    }
}

#pragma dont_inline on
f32 fn_80144ED4(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    return M2C_FIELD(arg0, f32 *, 0x38);
}
#pragma dont_inline reset

void fn_80144EEC(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x38) = farg0;
    }
}

#pragma dont_inline on
f32 fn_80144EFC(void *arg0) {
    extern f32 lbl_80201B30;
    if (arg0 == NULL) {
        return lbl_80201B30;
    }
    return M2C_FIELD(arg0, f32 *, 0x3C);
}
#pragma dont_inline reset

void fn_80144F14(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0x3C) = farg0;
    }
}

void fn_80144F24(void *arg0, Q2_80144F40 *arg1) {
    if (arg0 != NULL) {
        *arg1 = *(Q2_80144F40 *)((char *)arg0 + 0x1C);
    }
}

void fn_80144F40(void *arg0, Q2_80144F40 *arg1) {
    if (arg0 != NULL) {
        *(Q2_80144F40 *)((char *)arg0 + 0x1C) = *arg1;
    }
}

void fn_80144F5C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s16 *, 0x1C) = arg1;
        M2C_FIELD(arg0, s16 *, 0x1E) = arg2;
        M2C_FIELD(arg0, s16 *, 0x20) = arg3;
        M2C_FIELD(arg0, s16 *, 0x22) = arg4;
    }
}

void fn_80144F78(void *arg0, Q4_80144F78 *arg1) {
    if (arg0 != NULL) {
        *arg1 = *(Q4_80144F78 *)((char *)arg0 + 0xC);
    }
}

void fn_80144FA4(void *arg0, void *arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, s16 *, 0);
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) M2C_FIELD(arg1, s16 *, 2);
        M2C_FIELD(arg0, f32 *, 0x14) = (f32) M2C_FIELD(arg1, s16 *, 4);
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) M2C_FIELD(arg1, s16 *, 6);
    }
}

void fn_80145030(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, f32 *, 0xC) = farg0;
        M2C_FIELD(arg0, f32 *, 0x10) = farg1;
        M2C_FIELD(arg0, f32 *, 0x14) = farg2;
        M2C_FIELD(arg0, f32 *, 0x18) = farg3;
    }
}

s32 fn_8014504C(void *arg0) {
    if (arg0 == NULL) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x50);
}

void fn_80145064(void *arg0, s8 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = arg1;
    }
}

void fn_80145074(void *arg0, f32 farg0, f32 farg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 1;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
    }
}

void fn_80145090(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 2;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
        M2C_FIELD(arg0, f32 *, 0x48) = farg2;
        M2C_FIELD(arg0, f32 *, 0x4C) = farg3;
    }
}

void fn_801450B4(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x50) = 3;
        M2C_FIELD(arg0, f32 *, 0x40) = farg0;
        M2C_FIELD(arg0, f32 *, 0x44) = farg1;
        M2C_FIELD(arg0, f32 *, 0x48) = farg2;
        M2C_FIELD(arg0, f32 *, 0x4C) = farg3;
    }
}

void fn_801450D8(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 8) |= arg1;
    }
}

void fn_801450F0(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s32 *, 8) &= ~arg1;
    }
}

#pragma dont_inline on
s32 fn_80145108(void) {
    extern s32 lbl_801FFF04;
    return lbl_801FFF04;
}
#pragma dont_inline reset

void *fn_80145110(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *lbl_801FFF00;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF00 ? lbl_801FFF00 : lbl_801A6158);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x739, &lbl_801FF100);
    }
    return var_r31;
}

s32 fn_8014516C(S4516C *o, D4516C *d) {
    typedef struct P8 { s32 a, b; } P8;
    extern void fn_80156370(void *, void *);
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80143A90(void *, void *);
    extern void fn_80144000(void *, void *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8, lbl_801FF108;
    char *base = lbl_801A6158;
    char spA0[12];
    char padB[36];
    char padA[36];
    o->f8 = d->f4;
    setflags_4516C(o, d->f4);
    if (o != NULL) {
        o->fC = d->f8;
        o->f10 = d->fA;
        o->f14 = d->fC;
        o->f18 = d->fE;
    }
    if (o != NULL) {
        *(P8 *)&o->f1C = *(P8 *)&d->f10;
    }
    fn_80156370(o->f24, d->f18);
    fn_80156370(o->f28, d->f1C);
    setf38_4516C(o, d->f28);
    setf3C_4516C(o, d->f2C);
    if (d->f4 & 1) {
        if (d->f24 != NULL) {
            setposB_4516C(o, (V3_4516C *)d->f24, base);
        } else {
            setposB_4516C(o, (V3_4516C *)(base + 0xF4), base);
        }
    } else {
        f32 t = d->f20;
        if (o != NULL) {
            u32 fl = o->f8;
            if (fl & 1) {
                fn_80143A90(o, spA0);
                fn_80144000(o, spA0);
            } else {
                if (o->f2C != t) {
                    o->f8 = fl | 0xC0000000;
                }
                o->f2C = t;
            }
        }
    }
    switch (d->f6) {
    case 1:
        setp1_4516C(o, d->f30, d->f34);
        break;
    case 3:
        setp4_4516C(o, 3, d->f30, d->f34, d->f38, d->f3C);
        break;
    case 2:
        setp4_4516C(o, 2, d->f30, d->f34, d->f38, d->f3C);
        break;
    default:
        fn_801615F4(&lbl_801FF0F8, 0x767, &lbl_801FF108);
        break;
    }
    return 0;
}

void **fn_80145544(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6158[];
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern char *lbl_801FFF00;
    void **var_r31;
    s32 pad[2];

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8015B08C(lbl_801FFF00 ? lbl_801FFF00 : lbl_801A6158);
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x739, &lbl_801FF100);
            }
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF0F8, 0x78E, &lbl_801FF100);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x3C / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

s32 fn_80145608(void *arg0) {
    s32 fn_80156CE8();
    extern u8 lbl_801A6158[];
    s32 r;

    r = (*(s32 (**)(void *))(*(u8 **)(lbl_801A6158 + 0x14) + 0x2C))(arg0);
    if (r < 0) {
        return r;
    }
    if (arg0 != NULL) {
        *(u32 *)((u8 *)arg0 + 8) |= 0xC0000000;
    }
    *(s32 *)((u8 *)arg0 + 0x24) = fn_80156CE8();
    *(s32 *)((u8 *)arg0 + 0x28) = fn_80156CE8();
    return 0;
}

void fn_8014567C(void *arg0) {
    extern void fn_8013F8EC(void *);
    extern void fn_80153C38(void *);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF0F8;
    extern M2C_UNK lbl_801FF100;
    extern u8 lbl_801A6158[];
    RcObj8014567C *o;
    u16 *cp;
    u16 v;
    s32 r;
    s32 pad[2];
    fn_8013F8EC(*(void **)((u8 *)arg0 + 0x84));
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x2B1, &lbl_801FF100);
    }
    if ((o = *(RcObj8014567C **)((u8 *)arg0 + 0x24)) != NULL) {
        v = o->cnt;
        r = ((u16)0xFFFF == v);
        cp = &o->cnt;
        switch (r) {
        case 0:
            *cp = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && o != NULL) {
            (*(void (**)(void *))((u8 *)o->vt + 0x30))(o);
            (*(void (**)(void *))((u8 *)o->vt + 0x34))(o);
        }
    }
    if (arg0 == NULL) {
        fn_801615F4(&lbl_801FF0F8, 0x299, &lbl_801FF100);
    }
    if ((o = *(RcObj8014567C **)((u8 *)arg0 + 0x28)) != NULL) {
        v = o->cnt;
        r = ((u16)0xFFFF == v);
        cp = &o->cnt;
        switch (r) {
        case 0:
            *cp = v - 1;
            r = (v == 0);
            break;
        default:
            break;
        }
        if (r != 0 && o != NULL) {
            (*(void (**)(void *))((u8 *)o->vt + 0x30))(o);
            (*(void (**)(void *))((u8 *)o->vt + 0x34))(o);
        }
    }
    if (*(void **)((u8 *)arg0 + 0x88) != NULL) {
        fn_80153C38(*(void **)((u8 *)arg0 + 0x88));
    }
    (*(void (**)(void *))(*(u8 **)(lbl_801A6158 + 0x14) + 0x30))(arg0);
}

void fn_80145810(void *self) {
    extern char lbl_801A6158[];
    extern u32 lbl_801FFF00;
    extern s32 lbl_801FFF04;
    if ((u32)self == lbl_801FFF00) {
        lbl_801FFF00 = 0;
    }
    if ((u32)self == (u32)lbl_801A6158) {
        lbl_801FFF04 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A6158 + 0x14) + 0x38))(self);
}

void fn_80145870(void) {
    extern char lbl_801A6158[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_80145608(void);
    void fn_8014567C(void);
    void fn_80145810(void);
    void fn_8014516C(void);
    void fn_80142A5C(void);
    fn_8015A960(lbl_801A6158, lbl_801A71B0, lbl_801A6158 + 0x100, lbl_801A6158 + 0x118, 0x44, 0x8C);
    *(void **)(lbl_801A6158 + 0x2C) = fn_80145608;
    *(void **)(lbl_801A6158 + 0x30) = fn_8014567C;
    *(void **)(lbl_801A6158 + 0x38) = fn_80145810;
    *(void **)(lbl_801A6158 + 0x3C) = fn_8014516C;
    *(void **)(lbl_801A6158 + 0x40) = fn_80142A5C;
}

void *fn_801458F8(void) {
    extern char lbl_801F99F8[];
    return lbl_801F99F8;
}

void fn_80145904(void) {
    extern char lbl_801F99F8[];
    void fn_801543A0(void *, int, int);
    fn_801543A0(lbl_801F99F8, 0x30, 4);
}

void fn_80145934(u32 arg0) {
    M2C_UNK fn_80146810();
    if (arg0 != 0U) {
        fn_80146810();
    }
}

void fn_8014595C(void **arg0) {
    void fn_80145934(u32);
    void fn_80146810(s32);
    u32 *a;
    u32 *b;
    u32 *c;
    if (arg0 != NULL) {
        a = *(u32 **)arg0;
        if (a != NULL) {
            b = (u32 *)*a;
            if (b != NULL) {
                c = (u32 *)*b;
                if (c != NULL) {
                    fn_8014595C((void **)*c);
                    fn_80145934((u32)c);
                }
                if (b != NULL) {
                    fn_80146810((s32)b);
                }
            }
            if (a != NULL) {
                fn_80146810((s32)a);
            }
        }
        if (arg0 != NULL) {
            fn_80146810((s32)arg0);
        }
    }
}

int fn_80145A04(unsigned char *arg0, int arg1) {
    if (arg0 != NULL) {
        arg0[0x10] = (arg0[0x10] & 0xF0) | (arg1 & 0xF);
    }
    return arg1;
}

s32 fn_80145A24(void *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return M2C_FIELD(arg0, u8 *, 0x10) & 0xF;
}

void fn_80145A40(Node145A40 *p, f32 arg) {
    if (p != NULL) {
        while (p != NULL) {
            if (p != NULL) {
                p->f4 = p->f8;
                p->f1C = (f32)p->f18 + arg;
                p->f11 = 0;
                p->f12 = 0;
                p->flags &= ~0x40;
                p->f16 = 0;
                p->f1A = 0;
                p->f20 = 0.0f;
                p->f24 = 0.0f;
                p->f28 = 0.0f;
                p->f2C = 0.0f;
                if (p != NULL) {
                    p->flags = (p->flags & 0xF0) | 1;
                }
            }
            p = p->next;
        }
    }
}

void fn_80145AE4(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void fn_80145F9C(void *, s32, s32, f32);

    for (; arg0 != NULL; arg0 = *(void **)arg0) {
        if (arg0 != NULL) {
            if (*(u8 *)((char *)arg0 + 0x12) == 6) {
                fn_80145F9C(arg0, arg1, arg2, farg0);
            }
            if (arg0 != NULL) {
                *(u8 *)((char *)arg0 + 0x10) &= 0xF0;
            }
        }
    }
}

f32 fn_80145B7C(u8 **p, u8 mode) {
    s32 v;
    f32 n;
    s32 d;
    u8 *q;
    if (mode == 0) {
        v = *(*p)++;
        v |= *(*p)++ << 8;
        v |= *(*p)++ << 16;
        v |= *(*p)++ << 24;
        return *(f32 *)&v;
    }
    d = 1 << (mode & 0x1F);
    switch (mode & 0xE0) {
    case 0x60:
        q = *p;
        n = (s8)*q;
        *p = q + 1;
        break;
    case 0x80:
        q = *p;
        n = *q;
        *p = q + 1;
        break;
    case 0x20:
        q = *p;
        n = (s32)((((s8)q[1]) << 8) | q[0]);
        *p = q + 2;
        break;
    case 0x40:
        q = *p;
        n = (s32)((q[1] << 8) | q[0]);
        *p = q + 2;
        break;
    default:
        return 0.0f;
    }
    return n / (f32)d;
}

s32 fn_80145D48(u8 **arg0) {
    s32 var_r5;
    s32 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_4;
    u8 temp_r4_2;
    u8 temp_r4_3;

    temp_r4 = *arg0;
    var_r6 = 3;
    *arg0 = temp_r4 + 1;
    temp_r4_2 = *temp_r4;
    var_r5 = ((temp_r4_2 >> 4U) & 7) + 1;
    if (!(temp_r4_2 & 0x80)) {
        return var_r5;
    }
    do {
        temp_r4_4 = *arg0;
        *arg0 = temp_r4_4 + 1;
        temp_r4_3 = *temp_r4_4;
        var_r5 += (temp_r4_3 & 0x7F) << var_r6;
        var_r6 += 7;
    } while (temp_r4_3 & 0x80);
    return var_r5;
}

void fn_80145DA4(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (!(p[0x10] & 0x40)) {
        return;
    }
    p[0x12] = p[0x11];
    p[0x10] &= ~0x40;
    p[0x10] |= 0x80;
    *(f32 *)(p + 0x20) = *(f32 *)(p + 0x24);
}

extern f32 fn_801522FC(f32, f32, f32, f32, f32, f32);
extern f32 lbl_80201B78;
void fn_80145DDC(Fn145DDC *p, s32 arg1, void (*cb)(s32, u8, f32 *)) {
    f32 w[2];
    f32 v;
    if (cb == NULL) return;
    switch (p->mode) {
    case 6:
        if (p->flags & 0x80) {
            v = p->b;
            p->flags &= ~0x80;
            break;
        }
        return;
    case 1:
        v = (p->a >= (f32)p->count) ? p->c : p->b;
        break;
    case 2:
        if (p->flags & 0x20) {
            p->flags &= ~0x20;
            if (p->count != 0) {
                p->d = (p->c - p->b) / (f32)p->count;
            } else {
                p->d = lbl_80201B78;
                p->b = p->c;
            }
        }
        v = p->d * p->a + p->b;
        break;
    case 3:
    case 4:
    case 5:
        if (p->count != 0) {
            v = fn_801522FC(1.0 / p->count, p->a, p->b, p->c, p->d, p->e);
        } else {
            v = p->c;
        }
        break;
    default:
        break;
    }
    cb(arg1, p->id, &v);
}

#pragma dont_inline on
void fn_80145F9C(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern char lbl_801A6280[];
    extern char lbl_801FF110;
    extern f64 lbl_80201B98;
    typedef struct {
        u8 pad0[4];
        u8 *cur;
        u8 *base;
        u32 size;
        u8 flags;
        u8 cmd;
        u8 prev;
        u8 pad13;
        u8 m0;
        u8 m1;
        u16 cnt;
        u8 pad18[2];
        u16 dur;
        f32 time;
        f32 f20;
        f32 f24;
        f32 f28;
        f32 f2C;
    } N;
    typedef void (*CB)(s32, u8, f32 *);
    N *p = arg0;
    char *str = lbl_801A6280;
    f32 zero = lbl_80201B78;
    f32 carry = lbl_80201B78;
    u32 s;
    s32 st;
    s32 k;
    u32 v;
    s32 sh;
    u8 b;

    if (p != NULL) {
        s = fn_80145A24(p);
    } else {
        s = 0;
    }
    if (s == 0) return;
    p->time = p->time + farg0;
    if (p->time < lbl_80201B98) return;
    while (1) {
        switch (s) {
        case 6:
            p->time = p->time + carry;
            if (p->flags & 0x40) {
                p->prev = p->cmd;
                p->flags &= ~0x40;
                p->flags |= 0x80;
                p->f20 = p->f24;
            }
            fn_80145DDC((void *)p, arg1, (CB)arg2);
            return;
        default:
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            p->prev = p->cmd;
            if (p->cnt == 0) {
                p->cmd = *p->cur & 0xF;
                p->cnt = fn_80145D48(&p->cur);
            }
            p->cnt = p->cnt - 1;
            switch (p->cmd) {
            case 1:
            case 2:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, p->cmd == 1 ? 0x17F : 0x193, str + 0x18);
                p->f20 = p->f24;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                if (p->prev != 5) {
                    p->f28 = p->f2C;
                    p->f2C = zero;
                }
                s = (st == 1) ? 3 : 4;
                if (p != NULL) p->flags = (p->flags & 0xF0) | (s & 0xF);
                break;
            case 3:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1A7, str + 0x18);
                p->f20 = p->f24;
                p->f28 = p->f2C;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->f2C = zero;
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 4:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1B9, str + 0x18);
                p->f20 = p->f24;
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->f28 = p->f2C;
                p->f2C = fn_80145B7C(&p->cur, p->m1);
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 5:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1CC, str + 0x18);
                p->f28 = p->f2C;
                p->f2C = fn_80145B7C(&p->cur, p->m1);
                s = fn_80145A24(p);
                break;
            case 6:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) fn_801615F4(&lbl_801FF110, 0x1E9, str + 0x18);
                fn_80145DA4(p);
                p->f24 = fn_80145B7C(&p->cur, p->m0);
                p->flags |= 0x40;
                s = fn_80145A04((u8 *)p, (st == 1) ? 3 : 4);
                break;
            default:
                s = 0;
                break;
            }
            break;
        case 3:
            if (p->flags & 0x80) fn_80145DDC((void *)p, arg1, (CB)arg2);
            st = (p != NULL) ? (p->flags & 0xF) : 0;
            if (st != 3) fn_801615F4(&lbl_801FF110, 0x16C, str);
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            v = 0;
            sh = 0;
            do {
                b = *p->cur++;
                v |= (b & 0x7F) << sh;
                sh += 7;
            } while (b & 0x80);
            p->dur = v;
            p->flags |= 0x20;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 2;
            s = 2;
            break;
        case 4:
            if ((f32)p->dur <= p->time) {
                s = 3;
                carry = (f32)p->dur;
                p->time = p->time - (f32)p->dur;
                if (p != NULL) p->flags = (p->flags & 0xF0) | 3;
                break;
            }
            fn_80145DDC((void *)p, arg1, (CB)arg2);
            if (p != NULL) {
                p->flags = (p->flags & 0xF0) | 5;
                return;
            }
            return;
        case 5:
            s = 4;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 4;
            break;
        case 0:
            return;
        }
    }
}
#pragma dont_inline reset
void fn_80146638(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    void *p;
    for (p = arg0; p != NULL; p = *(void **)p) {
        fn_80145F9C(p, arg1, arg2, farg0);
    }
}

#pragma dont_inline on
CpyDst *fn_801466A8(CpySrc *src) {
    CpyDst *dst;
    CpyDst *child;
    CpySrc *sc;
    if (src != NULL) {
        dst = fn_801467B4();
        sc = src->child;
        if (sc != NULL) {
            child = fn_801467B4();
            child->child = fn_801466A8(sc->child);
            child->f18 = (s16)sc->f8;
            child->f13 = sc->c;
            child->f14 = sc->d;
            child->f15 = sc->e;
            child->f8 = sc->f10;
            child->fC = sc->f4;
            child->f10 = 0;
        } else {
            child = NULL;
        }
        dst->child = child;
        dst->f18 = (s16)src->f8;
        dst->f13 = src->c;
        dst->f14 = src->d;
        dst->f15 = src->e;
        dst->f8 = src->f10;
        dst->fC = src->f4;
        dst->f10 = 0;
        return dst;
    }
    return NULL;
}
#pragma dont_inline reset
void *fn_801467B4(void) {
    extern char lbl_801F99F8[];
    extern char lbl_801FF110;
    extern char lbl_801FF118;
    void *p = (void *)fn_80154220(lbl_801F99F8);
    if (p == 0) {
        fn_801615F4(&lbl_801FF110, 0x2F3, &lbl_801FF118);
    }
    memset(p, 0, 0x30);
    return p;
}

extern char lbl_801F99F8[];
void fn_80154378(void *, s32);
void fn_80146810(s32 arg0) {
    extern char lbl_801F99F8[];
    void fn_80154378(void *, s32);
    fn_80154378(lbl_801F99F8, arg0);
}

#pragma auto_inline off
void fn_8014683C(N8014683C *a, M8014683C *b) {
    N8014683C *p;
    M8014683C *q;
    if (a == NULL || b == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p->next, q = (q != NULL) ? q->next : NULL) {
        if (p != NULL) {
            if (p->unk18 != NULL) {
                fn_8013F8EC(p->unk18);
            }
            p->unk18 = (void *)fn_8013F7BC(q->unk4);
        }
    }
}

void fn_801468D0(N8014683C *arg0, u32 arg1, f32 farg0) {
    N8014683C *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = p->next) {
            if (p != NULL && (arg1 & 8) != 0) {
                fn_8013F570(p->unk18, farg0);
            }
        }
    }
}

void fn_80146944(void *arg0, s32 arg1, f32 *arg2) {
    char *p;
    if (arg0 != NULL && (*(u16 *)((char *)arg0 + 0xC) & 0x3000) == 0x1000) {
        p = *(char **)((char *)arg0 + 0x14);
        if (*(u16 *)p & 2) {
            p = *(char **)(p + 0x1C);
            p += arg1 * 4;
            *(f32 *)(p - 8) = *arg2;
        } else {
            *(f32 *)(p + 0x1C) = *arg2;
        }
    }
}

void fn_80146990(void *arg0) {
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 4)) {
            if (p != NULL) {
                fn_8013F5B0(M2C_FIELD(p, s32 *, 0x18), p, M2C_FIELD(M2C_FIELD(p, void **, 0), s32 *, 0x48));
            }
        }
    }
}

void *fn_801469EC(void **arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6314[];
    extern void *fn_8015ACF0(int);
    extern void *fn_801578EC(void);
    void *n;
    void *result = NULL;
    void **tail = &result;
    void *list;
    void **p;
    f32 *src;
    f32 pad[2];
    if (arg0 == NULL) {
        return NULL;
    }
    for (; *arg0 != NULL; arg0++) {
        list = NULL;
        p = &list;
        src = (f32 *)*arg0;
        for (; *(u32 *)src != 0; src += 2) {
            n = fn_8015ACF0(0xC);
            if (n == NULL) {
                fn_801615F4(&lbl_801FF120, 0x1A9, (M2C_UNK *)lbl_801A6314);
            }
            memset(n, 0, 0xC);
            *p = n;
            ((f32 *)*p)[2] = src[1];
            p = (void **)*p;
        }
        *tail = fn_801578EC();
        ((void **)*tail)[1] = list;
        tail = (void **)*tail;
    }
    return result;
}

void *fn_80146ACC(u16 *arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6320[];
    extern void *fn_8015ACF0(int);
    extern void *fn_80157BD0(int);
    extern f32 lbl_80201BA0;
    u16 *n;
    int i;
    n = fn_8015ACF0(0x20);
    if (n == NULL) {
        fn_801615F4(&lbl_801FF120, 0x1E2, (M2C_UNK *)lbl_801A6320);
    }
    memset(n, 0, 0x20);
    n[0] = arg0[0];
    n[1] = arg0[1];
    *(u32 *)(n + 2) = *(u32 *)(arg0 + 2);
    *(u32 *)(n + 4) = *(u32 *)(arg0 + 4);
    *(u32 *)(n + 6) = *(u32 *)(arg0 + 6);
    *(u32 *)(n + 8) = *(u32 *)(arg0 + 8);
    *(u32 *)(n + 10) = *(u32 *)(arg0 + 10);
    *(u32 *)(n + 12) = *(u32 *)(arg0 + 12);
    if (n[0] & 2) {
        *(f32 **)(n + 14) = fn_80157BD0(n[1] * 4);
        for (i = 0; i < n[1];) {
            (*(f32 **)(n + 14))[i++] = lbl_80201BA0;
        }
    } else {
        *(f32 *)(n + 14) = lbl_80201BA0;
    }
    return n;
}

s32 fn_80146BC8(u8 *arg0, u8 *arg1) {
    extern M2C_UNK fn_8016164C(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A632C[];
    extern void *fn_80146C94(void *);
    extern void *fn_80146ACC(void *);
    extern void *fn_801469EC(void *);
    extern void fn_8014F6B4(s32);
    *(void **)(arg0 + 4) = fn_80146C94(*(void **)(arg1 + 4));
    *(u32 *)(arg0 + 8) = *(u32 *)(arg1 + 8);
    *(u16 *)(arg0 + 0xC) = *(u16 *)(arg1 + 0xC);
    *(u16 *)(arg0 + 0xE) = *(u16 *)(arg1 + 0xE);
    *(u32 *)(arg0 + 0x10) = *(u32 *)(arg1 + 0x10);
    switch (*(u16 *)(arg0 + 0xC) & 0x3000) {
    case 0:
        break;
    case 0x1000:
        *(void **)(arg0 + 0x14) = fn_80146ACC(*(void **)(arg1 + 0x14));
        break;
    case 0x2000:
        *(void **)(arg0 + 0x14) = fn_801469EC(*(void **)(arg1 + 0x14));
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x22A, (M2C_UNK *)lbl_801A632C);
        break;
    }
    fn_8014F6B4(1);
    return 0;
}

#pragma auto_inline reset
void **fn_80146C94(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_80146DA0();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_80146DA0();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF120, 0x247, &lbl_801FF128);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x44 / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void fn_80146D2C(void *arg0) {
    void **next;
    while (arg0 != NULL) {
        next = (void **) ((void **)arg0)[1];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *fn_80146DA0(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    extern char *lbl_801FFF08;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF08 ? lbl_801FFF08 : lbl_801A62C8);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF120, 0x2A9, &lbl_801FF128);
    }
    return var_r31;
}

typedef struct S146 {
    u8 pad0[4];
    struct S146 *next;
    u8 pad8[4];
    u16 flags;
    u8 padE[6];
    u32 res;
} S146;

typedef struct N151 {
    struct N151 *next;
} N151;

typedef struct E151 {
    u8 cur;
    u8 prev;
    u8 raw;
    u8 pad3;
    u16 count;
    u8 pad6[2];
    N151 *list;
} E151;

void fn_80146DFC(O146 *arg0, E146 **arg1) {
    extern void fn_8014BC2C(void *);
    extern void *fn_80156030(int, u32, int);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    char *base = lbl_801A62C8;
    N146 *n;
    E146 *e;
    u16 *p;
    s32 pad[2];

    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    for (; arg0 != NULL && *arg1 != NULL; arg0 = arg0->next, arg1++) {
        for (n = arg0->list, e = *arg1; n != NULL && e->id != 0; n = n->next, e++) {
            fn_8014BC2C(n->res);
            n->res = fn_80156030(0, e->id, 0);
            if (n->res == NULL) {
                fn_801615F4(&lbl_801FF120, 0x2CA, (M2C_UNK *)(base + 0xA0));
            }
            if (n->res != NULL) {
                p = &n->res->cnt;
                *p = *p + 1;
                if (*p == 0) {
                    fn_801615F4((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                }
            }
        }
    }
}

void fn_80146EF8(S146 *arg0, S146 *arg1) {
    extern void fn_80146DFC(u32, u32);
    extern void fn_8014BC2C(u32);
    extern u32 fn_80156030(int, u32, int);
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A62C8[];
    extern M2C_UNK lbl_801FF120;
    char *base = lbl_801A62C8;
    u16 *p;
    s32 pad[2];
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            switch (arg0->flags & 0x3000) {
            case 0x2000:
                fn_80146DFC(arg0->res, arg1->res);
                break;
            case 0:
                fn_8014BC2C(arg0->res);
                arg0->res = 0;
                if (arg1->res != 0) {
                    arg0->res = fn_80156030(0, arg1->res, 0);
                    if (arg0->res == 0) {
                        fn_801615F4(&lbl_801FF120, 0x2E5, (M2C_UNK *)(base + 0xE0));
                    }
                    if (arg0->res != 0) {
                        p = (u16 *)(arg0->res + 6);
                        *p = *p + 1;
                        if (*p == 0) {
                            fn_801615F4((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                        }
                    }
                }
                break;
            }
        }
        arg0 = arg0->next;
        arg1 = arg1->next;
    }
}

void fn_80147018(s32 arg, s32* out0, s32* out1) {
    FnNode* node = (FnNode*)arg;
    s32 s0 = 0;
    s32 s1 = 0;
    s32 acc;
    s32 mul;
    s32 t;
    for (; node != NULL; node = node->next) {
        FnEnt* e = node->ents;
        u8* d;
        s32 i;
        s32 lim;
        acc = 0;
        for (; (t = e->type) != 0xFF; e++) {
            switch (e->a) {
            case 2:
                acc += 1;
                break;
            case 3:
                acc += 2;
                break;
            case 1:
                if ((u32)(t - 0xB) <= 1) {
                    switch (e->c) {
                    case 0:
                    case 3:
                        mul = 2;
                        break;
                    case 1:
                    case 4:
                        mul = 3;
                        break;
                    case 2:
                    case 5:
                        mul = 4;
                        break;
                    }
                } else {
                    switch (e->c) {
                    case 0:
                    case 1:
                        mul = 1;
                        break;
                    case 2:
                    case 3:
                        mul = 2;
                        break;
                    case 4:
                        mul = 4;
                        break;
                    default:
                        goto next;
                    }
                }
                switch (t) {
                case 0:
                    acc += 1;
                    break;
                case 9:
                    if (e->b == 0) {
                        acc += mul * 2;
                    } else {
                        acc += mul * 3;
                    }
                    break;
                case 10:
                    if (e->b == 0) {
                        acc += mul * 3;
                    }
                    break;
                case 11:
                case 12:
                    acc += mul;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                    if (e->b == 0) {
                        acc += mul;
                    } else {
                        acc += mul * 2;
                    }
                    break;
                default:
                    goto next;
                }
                break;
            }
        }
        d = node->data;
        lim = node->size << 5;
        if (d != NULL) {
            i = 0;
            while (i < lim) {
                u8 b = d[i];
                s32 op;
                i++;
                op = b & 0xF8;
                if (op != 0) {
                    u32 len = (d[i] << 8) + d[i + 1];
                    s0 += len;
                    i += len * acc + 2;
                    switch (op) {
                    case 0x90:
                        s1 += len / 3;
                        break;
                    case 0x98:
                    case 0xA0:
                        s1 += len - 2;
                        break;
                    case 0x80:
                        s1 += len >> 1;
                        break;
                    }
                }
            }
        }
    next:;
    }
    if (out0 != NULL) {
        *out0 = s0;
    }
    if (out1 != NULL) {
        *out1 = s1;
    }
}

#pragma dont_inline on
void fn_801472A8(void) {
    M2C_UNK fn_80118960();
    extern s32 lbl_801FFF1C;
    extern s32 lbl_801FFF20;
    fn_80118960();
    lbl_801FFF1C = 0;
    lbl_801FFF20 = 0;
}
#pragma dont_inline reset

void fn_801472D4(u8 *arg0) {
    extern void fn_80118DA4(s32, s32, u8);
    extern u8 *lbl_801FFF1C;
    u8 *p;
    if (lbl_801FFF1C != arg0) {
        p = arg0;
        while (*(s32 *)p != 0xFF) {
            if (*(s32 *)(p + 4) != 1) {
                fn_80118DA4(*(s32 *)p, *(s32 *)(p + 0x14), (u8)*(u16 *)(p + 0x12));
            }
            p += 0x18;
        }
        lbl_801FFF1C = arg0;
    }
}

extern void fn_80118498(s32, s32);
extern void fn_80118960(void);
extern void fn_801189AC(s32, s32, s32, s32, u8);
extern u8 *lbl_801FFF20;
void fn_8014734C(u8 *arg0) {
    s32 *p;
    if (lbl_801FFF20 != *(u8 **)(arg0 + 8)) {
        fn_80118960();
        p = *(s32 **)(arg0 + 8);
        while (p[0] != 0xFF) {
            fn_80118498(p[0], p[1]);
            if (p[0] >= 9 || p[0] < 0) {
                fn_801189AC(0, p[0], p[2], p[3], *(u8 *)(p + 4));
            }
            p += 6;
        }
        lbl_801FFF20 = *(u8 **)(arg0 + 8);
    }
}

void fn_801473E8(s32 *p) {
    extern void fn_80118DA4(s32, s32, u8);
    extern s32 lbl_801FFF1C;
    while (p[0] != 0xFF) {
        if (p[1] != 1 && p[0] != 0x19 && (p[0] >= 0x19 || p[0] >= 0xB || p[0] < 9)) {
            fn_80118DA4(p[0], p[5], (u8)*(u16 *)((u8 *)p + 0x12));
        }
        p += 6;
    }
    lbl_801FFF1C = 0;
}

void fn_80147468(void *arg0) {
    Ent147468 *e;
    s32 id;
    fn_80118960();
    e = *(Ent147468 **)((char *)arg0 + 8);
    while ((id = e->id) != 0xFF) {
        switch (id) {
        case 9:
        case 10:
        case 0x19:
            fn_80118498(*(u32 *)e, 1);
            fn_801189AC(0, *(u32 *)e, e->b, 4, 0);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            fn_80118498(*(u32 *)e, e->a);
            break;
        default:
            fn_80118498(*(u32 *)e, e->a);
            fn_801189AC(0, *(u32 *)e, e->b, e->c, e->d);
            break;
        }
        e++;
    }
    lbl_801FFF20 = 0;
}

void fn_80147538(Fn80147538Obj *obj, s32 a, s32 b, f32 *out) {
    extern char lbl_801FF120;
    extern u8 lbl_801A63B8[];
    extern u8 lbl_801A63E8[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_8016164C(void *, s32, void *);
    Fn80147538Idx *idx = obj->info;
    u8 *tbl = (u8 *)obj->tables[a];
    u32 i;
    Fn80147538Fmt *fmt;
    s32 type;
    u8 *p;
    s32 sh;
    int pad[4];

    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->unk8 != 1) {
        fn_801615F4(&lbl_801FF120, 0x438, lbl_801A63B8);
    }
    fmt = obj->info;
    p = fmt->data + i * fmt->stride;
    type = fmt->type;
    if (type == 4) {
        memcpy(out, p, 0xC);
        return;
    }
    sh = 1 << fmt->shift;
    switch (type) {
    case 0:
        out[0] = (f32)p[0] / (f32)sh;
        out[1] = (f32)p[1] / (f32)sh;
        out[2] = (f32)p[2] / (f32)sh;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)sh;
        out[1] = (f32)((s8 *)p)[1] / (f32)sh;
        out[2] = (f32)((s8 *)p)[2] / (f32)sh;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)sh;
        out[1] = (f32)((u16 *)p)[1] / (f32)sh;
        out[2] = (f32)((u16 *)p)[2] / (f32)sh;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)sh;
        out[1] = (f32)((s16 *)p)[1] / (f32)sh;
        out[2] = (f32)((s16 *)p)[2] / (f32)sh;
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x463, lbl_801A63E8);
        break;
    }
}

void fn_801478C4(VtxSrc478C4 *src, int a, int b, f32 *out) {
    extern char lbl_801FF120;
    extern char lbl_801A6404[];
    extern char lbl_801A6434[];
    VtxFmt478C4 *idx = src->fmt;
    u8 *tbl = src->idx[a];
    u32 i;
    u8 *p;
    int d;
    int pad[4];
    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->unk8 != 0) {
        fn_801615F4(&lbl_801FF120, 0x477, lbl_801A6404);
    }
    p = src->fmt->data + i * src->fmt->stride;
    if (src->fmt->compType == 4) {
        memcpy(out, p, 12);
        return;
    }
    d = 1 << src->fmt->shift;
    switch (src->fmt->compType) {
    case 0:
        out[0] = (f32)p[0] / (f32)d;
        out[1] = (f32)p[1] / (f32)d;
        out[2] = (f32)p[2] / (f32)d;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)d;
        out[1] = (f32)((s8 *)p)[1] / (f32)d;
        out[2] = (f32)((s8 *)p)[2] / (f32)d;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)d;
        out[1] = (f32)((u16 *)p)[1] / (f32)d;
        out[2] = (f32)((u16 *)p)[2] / (f32)d;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)d;
        out[1] = (f32)((s16 *)p)[1] / (f32)d;
        out[2] = (f32)((s16 *)p)[2] / (f32)d;
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x4A2, lbl_801A6434);
        break;
    }
}

void fn_80147C50(void *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    extern void fn_801615F4(void *, int, void *);
    extern void fn_8016164C(void *, int, void *);
    extern void *memcpy(void *, const void *, unsigned long);
    extern char lbl_801FF120;
    extern char lbl_801A62C8[];
    typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u8 f10; u8 pad11; u16 f12; u8 *f14; } Fmt;
    typedef struct { char pad[0x14]; Fmt *f14; u8 **f18; } Obj;
    Obj *obj = (Obj *)arg0;
    char *tbl = lbl_801A62C8;
    u8 *base = obj->f18[arg1];
    Fmt *fmt;
    s32 type;
    u32 idx;
    u8 *src;
    s32 scale;
    u32 i;

    if (*(s32 *)obj->f14 != 0x19) {
        fn_801615F4(&lbl_801FF120, 0x4AF, tbl + 0x184);
    }
    if (obj->f14->f4 == 3) {
        idx = (base[arg2 * 2] << 8) + base[arg2 * 2 + 1];
    } else {
        idx = base[arg2];
    }
    if (obj->f14->f8 != 0) {
        fn_801615F4(&lbl_801FF120, 0x4B8, tbl + 0x13C);
    }
    fmt = obj->f14;
    src = fmt->f14 + idx * fmt->f12;
    type = fmt->fC;
    if (type == 4) {
        memcpy(arg3, src, 0x24);
        return;
    }
    scale = 1 << fmt->f10;
    switch (type) {
    case 0:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u8 *)src)[i] / (f32)scale;
        }
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s8 *)src)[i] / (f32)scale;
        }
        break;
    case 2:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u16 *)src)[i] / (f32)scale;
        }
        break;
    case 3:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s16 *)src)[i] / (f32)scale;
        }
        break;
    default:
        fn_8016164C(&lbl_801FF120, 0x4D7, tbl + 0x16C);
        break;
    }
}

extern char lbl_801A6478[];
typedef struct F48848Aux { s32 type; s32 pad[4]; u32 pad2; } F48848Aux;
typedef struct F48848Obj {
    u16 flags;
    u16 cols;
    s32 rows;
    u8 pad8[8];
    s32 n2;
    s32 *aux;
    s32 pad18;
    union { f32 t; f32 *w; } u;
} F48848Obj;
void fn_80148534(GXVtxDesc148 *desc, f32 *pos, f32 *nrm) {
    int k;
    u8 *p;
    int limit;
    int total;
    u16 n;
    int off;
    int j;
    total = 0;
    limit = desc->count << 5;
    p = desc->data;
    while (total + 3 < limit) {
        u8 b0 = p[0];
        off = 3;
        n = p[2];
        n = (n & 0xFF) | (p[1] << 8);
        if ((b0 & 0xF8) == 0) {
            return;
        }
        fn_80119668(b0 & 0xF8, b0 & 7, n);
        for (j = 0; j < n; j++) {
            k = 0;
            for (;; k += 0x18) {
                GXVtxEnt148 *e = (GXVtxEnt148 *)((u8 *)desc->ents + k);
                int idx;
                if (e->attr == 0xFF) {
                    break;
                }
                idx = p[off++];
                switch (e->attr) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    *(volatile u8 *)0xCC008000 = idx;
                    break;
                case 9:
                    if (e->type == 3) {
                        u32 lo = p[off++];
                        f32 *v = pos + (u16)((idx << 8) | lo) * 3;
                        f32 z = v[2], y = v[1], x = v[0];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 10:
                    if (e->type == 3) {
                        u32 lo = p[off++];
                        f32 *v = nrm + (u16)((idx << 8) | lo) * 3;
                        f32 z = v[2], y = v[1], x = v[0];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 25:
                    if (e->type == 3) {
                        f32 *v = nrm + (u16)(((idx << 8) | p[off++]) * 3) * 3;
                        f32 x = v[0], y = v[1], z = v[2];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                        x = v[3]; y = v[4]; z = v[5];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                        x = v[6]; y = v[7]; z = v[8];
                        *(volatile f32 *)0xCC008000 = x;
                        *(volatile f32 *)0xCC008000 = y;
                        *(volatile f32 *)0xCC008000 = z;
                    }
                    break;
                case 11: case 12:
                    if (e->type == 3) {
                        *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                    } else if (e->type == 2) {
                        *(volatile u8 *)0xCC008000 = idx;
                    } else {
                        switch (e->fmt) {
                        case 0: case 3:
                            *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                            break;
                        case 1: case 4: {
                            u8 a = p[off];
                            u8 b = p[off + 1];
                            off += 2;
                            *(volatile u8 *)0xCC008000 = idx;
                            *(volatile u8 *)0xCC008000 = a;
                            *(volatile u8 *)0xCC008000 = b;
                            break;
                        }
                        case 2: case 5: {
                            u8 a = p[off];
                            u8 b = p[off + 1];
                            u8 c = p[off + 2];
                            off += 3;
                            *(volatile u8 *)0xCC008000 = idx;
                            *(volatile u8 *)0xCC008000 = a;
                            *(volatile u8 *)0xCC008000 = b;
                            *(volatile u8 *)0xCC008000 = c;
                            break;
                        }
                        }
                    }
                    break;
                case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
                    if (e->type == 3) {
                        *(volatile u16 *)0xCC008000 = (idx << 8) | p[off++];
                    } else {
                        *(volatile u8 *)0xCC008000 = idx;
                    }
                    break;
                default:
                    if (e->type == 3) {
                        off++;
                    }
                    OSReport(lbl_801A6478);
                    break;
                }
            }
        }
        total += off;
        p += off;
    }
}

void fn_80148848(void *arg0) {
    extern void fn_80147C50(void *, s32, s32, f32 *);
    extern s32 fn_80157BD0(s32);
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A62C8[];
    extern char lbl_801FF120;
    extern f32 *lbl_801FFF0C;
    extern f32 *lbl_801FFF10;
    extern u32 lbl_801FFF14;
    extern u32 lbl_801FFF18;
    char *str = lbl_801A62C8;
    F48848Obj *o = *(F48848Obj **)((char *)arg0 + 0x14);
    int mode;
    int i, j, k;
    f32 w;
    int i0;
#define IPOS(x) ((int)(x) < 0 ? 0 : (int)(x))
#define FPOS(x) (0.0 > (x) ? 0.0 : (x))
#define FCLAMP(x) (FPOS(x) < 1.0 ? FPOS(x) : 1.0)

    if (lbl_801FFF14 == 0) {
        lbl_801FFF14 = 0x7D0;
        lbl_801FFF0C = (f32 *)fn_80157BD0(lbl_801FFF14 * 0xC);
    }
    if (lbl_801FFF14 < (u32)o->rows) {
        fn_801615F4(&lbl_801FF120, 0x569, str + 0x244);
    }
    if (o->aux != 0 && lbl_801FFF18 == 0) {
        lbl_801FFF18 = 0x7D0;
        lbl_801FFF10 = (f32 *)fn_80157BD0(lbl_801FFF18 * 0xC);
    }
    if (o->aux != 0) {
        if (*o->aux == 10) {
            if (lbl_801FFF18 < (u32)o->n2) {
                fn_801615F4(&lbl_801FF120, 0x572, str + 0x278);
            }
            mode = 0;
        } else {
            if (lbl_801FFF18 < (u32)(o->n2 * 3)) {
                fn_801615F4(&lbl_801FF120, 0x575, str + 0x2AC);
            }
            mode = 1;
        }
    }
    if (o->flags & 1) {
        f32 ft = o->u.t;
        f32 fr;
        i0 = IPOS(ft) < o->cols - 1 ? IPOS(ft) : o->cols - 1;
        fr = FCLAMP(ft - (f32)i0);
        for (i = 0; i < o->rows; i++) {
            f32 p[3], q[3];
            fn_80147538((void *)o, i0, i, p);
            fn_80147538((void *)o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, q);
            lbl_801FFF0C[i * 3] = fr * (q[0] - p[0]) + p[0];
            lbl_801FFF0C[i * 3 + 1] = fr * (q[1] - p[1]) + p[1];
            lbl_801FFF0C[i * 3 + 2] = fr * (q[2] - p[2]) + p[2];
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (i = 0; i < o->n2; i++) {
                    f32 a[9], b[9];
                    fn_80147C50(o, i0, i, a);
                    fn_80147C50(o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, b);
                    for (j = 0; j < 9; j++) {
                        lbl_801FFF10[i * 9 + j] = fr * (b[j] - a[j]) + a[j];
                    }
                }
            } else {
                for (i = 0; i < o->n2; i++) {
                    f32 p[3], q[3];
                    fn_801478C4((void *)o, i0, i, p);
                    fn_801478C4((void *)o, (i0 + 1 < o->cols - 1) ? i0 + 1 : o->cols - 1, i, q);
                    lbl_801FFF10[i * 3] = fr * (q[0] - p[0]) + p[0];
                    lbl_801FFF10[i * 3 + 1] = fr * (q[1] - p[1]) + p[1];
                    lbl_801FFF10[i * 3 + 2] = fr * (q[2] - p[2]) + p[2];
                }
            }
        }
    } else {
        f32 *wt = o->u.w;
        for (i = 0; i < o->rows; i++) {
            f32 p[3];
            fn_80147538((void *)o, 0, i, lbl_801FFF0C + i * 3);
            for (j = 0; j < o->cols; j++) {
                w = wt[j];
                if (0.0 > w) w = 0.0;
                fn_80147538((void *)o, j + 1, i, p);
                lbl_801FFF0C[i * 3] += p[0] * w;
                lbl_801FFF0C[i * 3 + 1] += p[1] * w;
                lbl_801FFF0C[i * 3 + 2] += p[2] * w;
            }
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (i = 0; i < o->n2; i++) {
                    f32 a[9];
                    fn_80147C50(o, 0, i, lbl_801FFF10 + i * 9);
                    for (j = 0; j < o->cols; j++) {
                        w = wt[j];
                        if (0.0 > w) w = 0.0;
                        fn_80147C50(o, j + 1, i, a);
                        for (k = 0; k < 9; k++) {
                            lbl_801FFF10[i * 9 + k] += a[k] * w;
                        }
                    }
                }
            } else {
                for (i = 0; i < o->n2; i++) {
                    f32 p[3];
                    fn_801478C4((void *)o, 0, i, lbl_801FFF10 + i * 3);
                    for (j = 0; j < o->cols; j++) {
                        w = wt[j];
                        if (0.0 > w) w = 0.0;
                        fn_801478C4((void *)o, j + 1, i, p);
                        lbl_801FFF10[i * 3] += p[0] * w;
                        lbl_801FFF10[i * 3 + 1] += p[1] * w;
                        lbl_801FFF10[i * 3 + 2] += p[2] * w;
                    }
                }
            }
        }
    }
    fn_80148534((GXVtxDesc148 *)arg0, lbl_801FFF0C, lbl_801FFF10);
}

#pragma dont_inline on
void fn_80149098(s32 arg0, s32 arg1) {
    extern struct { s32 a; s32 b; s32 c; s32 d; } lbl_801F9A28;
    lbl_801F9A28.a = arg0;
    lbl_801F9A28.b = arg1;
    lbl_801F9A28.c = arg0;
    lbl_801F9A28.d = arg1;
}

extern void fn_8011DC60(s32, s32);
extern void fn_8011DC9C(void *, s32);
extern void fn_8011DCDC(s32);
extern void fn_8011DD18(void *, s32, s32);
extern void fn_80153014(s32, void *);
extern s32 fn_8014C834(void);
void fn_801490B0(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 fn_8014C834(void);
    extern struct { u32 a; u32 b; u32 c; u32 d; } lbl_801F9A28;
    extern s32 lbl_801A7120[];
    char sp20[0x30];
    char pad[0xc];
    s32 var_r30;
    s32 *cnt;
    u32 *p = (u32 *)fn_8014C834();
    u32 b = lbl_801F9A28.b;
    if (lbl_801F9A28.a != (u32)p || b != 1) {
        fn_8011DCDC(0);
        fn_8011DC60(arg2, 0);
        cnt = &lbl_801A7120[3];
        var_r30 = 0;
        *cnt = *cnt + 1;
        if (p[5] & 0x80) var_r30 |= 1;
        if (fn_8013A12C(0, 1) != 0) var_r30 |= 3;
        if (fn_8013A12C(0, 2) != 0) var_r30 |= 5;
        if (var_r30 & 1) {
            fn_80153014(arg2, sp20);
            if (p[5] & 0x80) {
                fn_8011DC9C(sp20, 0);
                *cnt = *cnt + 1;
            }
            if (var_r30 & 6) {
                fn_8011DD18(sp20, 0x1E, 0);
                *cnt = *cnt + 1;
            }
        }
    }
}

extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
void fn_801491E0(O91E0 *arg0, void *arg1, s32 arg2) {
    extern G9A28 lbl_801F9A28;
    extern s32 lbl_801A7120[];
    char sp84[0x30];
    char sp54[0x30];
    char sp24[0x30];
    char pad[0x10];
    G9A28 *g = &lbl_801F9A28;
    s32 var_r26;
    s32 var_r30 = 0;
    u32 *p = (u32 *)fn_8014C834();
    O91E0b *q;
    u32 gb;
    u32 gd;
    gb = g->b;
    if (g->a != (u32)p && gb != 1) {
        var_r30 |= 1;
    }
    gd = g->d;
    if (g->c != (u32)arg0->f14 && gd != 1) {
        var_r30 |= 2;
    }
    if (var_r30 != 0) {
        var_r26 = 0;
        if (p[5] & 0x80) var_r26 |= 1;
        if (fn_8013A12C(0, 1) != 0) var_r26 |= 3;
        if (fn_8013A12C(0, 2) != 0) var_r26 |= 5;
        var_r30 |= var_r26;
        if ((var_r30 | 1) != 0) {
            fn_8011DCDC(0);
            fn_8011DC60(arg2, 0);
            lbl_801A7120[3] = lbl_801A7120[3] + 1;
            if (var_r30 & 1) {
                fn_80153014(arg2, sp84);
                if (p[5] & 0x80) {
                    fn_8011DC9C(sp84, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
                if (var_r30 & 6) {
                    fn_8011DD18(sp84, 0x1E, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
            }
        }
        if ((var_r30 | 2) != 0) {
            s32 r;
            if ((q = (O91E0b *)arg0->f14) != 0) {
                if (q == 0) {
                    fn_801615F4(&lbl_801FF130, 0x232, &lbl_801FF138);
                }
                r = 0;
                if (!(q->flags & 0x800000) && (q->flags & 0x40)) {
                    r = 1;
                }
                if (r) {
                    fn_8014D598(q);
                }
            }
            fn_80102FE4(arg1, (char *)arg0->f14 + 0x44, sp24);
            fn_8011DC60((s32)sp24, 3);
            lbl_801A7120[3] = lbl_801A7120[3] + 1;
            if (var_r30 & 1) {
                fn_80153014((s32)sp24, sp54);
                if (p[5] & 0x80) {
                    fn_8011DC9C(sp54, 3);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
                if (var_r30 & 6) {
                    fn_8011DD18(sp54, 0x21, 0);
                    lbl_801A7120[3] = lbl_801A7120[3] + 1;
                }
            }
        }
    }
}

void fn_80149430(void *a, float *b) {
}

#pragma dont_inline reset

void fn_8014979C(void *arg0) {
    M2C_UNK fn_801490B0();
    M2C_UNK fn_801491E0();
    M2C_UNK fn_80149430();
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u16 *, 0xC) & 0x3000;
    switch (temp_r0) {                              /* irregular */
    case 0x0:
        if ((u32) M2C_FIELD(arg0, u32 *, 0x14) == 0U) {
            fn_801490B0();
            return;
        }
        fn_801491E0();
        return;
    case 0x1000:
        fn_801490B0();
        return;
    case 0x2000:
        fn_80149430();
        return;
    }
}

extern void fn_80148848(void *);
extern void fn_8011D8A4(s32, s32);
extern char lbl_801A65CC[];
extern char lbl_801FF120;
#pragma dont_inline on
void fn_8014980C(F980Obj *obj, s32 a, s32 b, s32 c) {
    switch (obj->fC & 0xC000) {
    case 0:
        fn_8013CD54(0);
        break;
    case 0x4000:
        fn_8013CD54(1);
        break;
    case 0x8000:
        fn_8013CD54(2);
        break;
    case 0xC000:
        return;
    }
    obj->vt->f40(obj, a, b, c);
    if ((obj->fC & 0x3000) == 0x1000) {
        fn_801473E8(obj->f8);
        fn_80147468(obj);
        if (obj->f14 == 0) {
            fn_801615F4(&lbl_801FF120, 0x778, lbl_801A65CC);
        }
        fn_80148848(obj);
        return;
    }
    fn_801472D4(obj->f8);
    fn_8014734C((u8 *)obj);
    fn_8011D8A4(obj->f10, obj->fE << 5);
}
#pragma dont_inline reset
void fn_80149950(void *arg0) {
    void fn_8013F8EC();
    void fn_8014BC2C(void *);
    void *fn_80157B10(void *);
    void fn_80157B9C(s32);
    void fn_8015AEB4(void *, s32);
    extern char lbl_801A62C8[];
    void *temp_r31;
    void *var_r30;
    void *var_r29;
    void *temp_r29;

    if (*(u32 *)((char *)arg0 + 0x18) != 0U) {
        fn_8013F8EC();
    }
    switch (*(u16 *)((char *)arg0 + 0xC) & 0x3000) {
    case 0x1000:
        temp_r29 = *(void **)((char *)arg0 + 0x14);
        if (temp_r29 != NULL) {
            if (*(u16 *)temp_r29 & 2) {
                fn_80157B9C(*(s32 *)((char *)temp_r29 + 0x1C));
            }
            if (temp_r29 != NULL) {
                fn_8015AEB4(temp_r29, 0x20);
            }
        }
        break;
    case 0x2000:
        var_r30 = *(void **)((char *)arg0 + 0x14);
        while (var_r30 != NULL) {
            var_r29 = *(void **)((char *)var_r30 + 4);
            while (var_r29 != NULL) {
                temp_r31 = *(void **)var_r29;
                fn_8014BC2C(*(void **)((char *)var_r29 + 4));
                if (var_r29 != NULL) {
                    fn_8015AEB4(var_r29, 0xC);
                }
                var_r29 = temp_r31;
            }
            var_r30 = fn_80157B10(var_r30);
        }
        break;
    case 0x0:
        fn_8014BC2C(*(void **)((char *)arg0 + 0x14));
        break;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A62C8 + 0x14) + 0x30))(arg0);
}

void fn_80149A7C(void *self) {
    extern char lbl_801A62C8[];
    extern u32 lbl_801FFF08;
    extern s32 lbl_801FFF0C;
    extern s32 lbl_801FFF10;
    extern s32 lbl_801FFF14;
    extern s32 lbl_801FFF18;
    extern u8 *lbl_801FFF1C;
    extern u8 *lbl_801FFF20;
    if ((u32)self == lbl_801FFF08) {
        lbl_801FFF08 = 0;
    }
    if ((u32)self == (u32)lbl_801A62C8) {
        lbl_801FFF0C = 0;
        lbl_801FFF14 = 0;
        lbl_801FFF10 = 0;
        lbl_801FFF18 = 0;
        lbl_801FFF1C = 0;
        lbl_801FFF20 = 0;
    }
    (*(void (**)(void *))(*(char **)(lbl_801A62C8 + 0x14) + 0x38))(self);
}

void fn_80149AF0(void) {
    extern char lbl_801A62C8[];
    extern char lbl_801A7620[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    extern void fn_80149950(void);
    extern void fn_8014980C(void);
    extern void fn_8014979C(void);
    extern void fn_80146BC8(void);
    extern void fn_80146944(void);
    fn_8015A960(lbl_801A62C8, lbl_801A7620, lbl_801A62C8 + 0x318, lbl_801A62C8 + 0x330, 0x4C, 0x1C);
    *(void **)(lbl_801A62C8 + 0x30) = fn_80149950;
    *(void **)(lbl_801A62C8 + 0x38) = fn_80149A7C;
    *(void **)(lbl_801A62C8 + 0x3C) = fn_8014980C;
    *(void **)(lbl_801A62C8 + 0x40) = fn_8014979C;
    *(void **)(lbl_801A62C8 + 0x44) = fn_80146BC8;
    *(void **)(lbl_801A62C8 + 0x48) = fn_80146944;
}

void fn_80149B84(void *arg0) {
    Nd *o = arg0;
    Nd *c;
    u32 fl;
    u32 t;
    s32 r;

    if (o != NULL) {
        if (o == NULL) {
            fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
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
                            fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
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
    extern void fn_80149B84(void *);
    char *b;
    char *a;
    if (arg0 != NULL) {
        fn_80149B84(arg0);
        if (!(*(u32 *)(arg0 + 0x14) & 0x1000)) {
            for (a = *(char **)(arg0 + 0x10); a != NULL; a = *(char **)(a + 8)) {
                char *c = a;
                if (c != NULL) {
                    fn_80149B84(c);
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

void fn_80149D44(Nd *o, void (*cb)(Nd *, s32, s32), s32 arg) {
    Nd *g;
    Nd *c;
    if (o != NULL) {
        s32 kind;
        if (o->parent == NULL) {
            fn_801615F4(&lbl_801FF158, 0xAD, lbl_801A665C);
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
                        fn_801615F4(&lbl_801FF158, 0xAD, lbl_801A665C);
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
                            fn_80149D44(g, cb, arg);
                        }
                    }
                }
            }
        }
    }
}

extern u8 lbl_801A665C[];
extern void fn_80149D44(Nd *, void (*)(Nd *, s32, s32), s32);
void fn_80149E88(Nd *o, void (*cb)(Nd *, s32, s32), s32 arg) {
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
                        fn_801615F4(&lbl_801FF158, 0xAD, lbl_801A665C);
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
                            fn_80149D44(g, cb, arg);
                        }
                    }
                }
            }
        }
    }
}

void fn_80149F90(O80149F90 *self) {
    extern void fn_80102FE4(void *, void *, void *);
    extern void fn_80103888(void *, void *, void *);
    extern void fn_801537B0(void *, void *, void *, void *, void *);
    extern void fn_8015399C(f32 *, f32 *, void *, f32 *, f32 *);
    extern void *fn_80153B70(void);
    extern void fn_80153BBC(s32);
    B80149F90 *q;
    f32 sp[3];
    chk80149F90(self->parent);
    if (self->flags & 8) {
        if (self->parent != NULL && self->parent->m74 != NULL) {
            if (self->m74 == NULL) self->m74 = fn_80153B70();
            *self->m74 = *self->parent->m74;
        } else if (self->m74 != NULL) {
            fn_80153BBC((s32)self->m74);
            self->m74 = NULL;
        }
    } else {
        if (self->m74 == NULL) self->m74 = fn_80153B70();
        if (self->parent != NULL && self->parent->m74 != NULL) {
            self->m74->x = self->m2C.x * self->parent->m74->x;
            self->m74->y = self->m2C.y * self->parent->m74->y;
            self->m74->z = self->m2C.z * self->parent->m74->z;
        } else {
            *self->m74 = self->m2C;
        }
    }
    if (self->flags & 0x20000) {
        fn_8015399C((f32 *)self->m44, &self->m2C.x, self->m1C, (f32 *)self->m38, has74(self->parent) ? &self->parent->m74->x : NULL);
    } else {
        fn_801537B0(self->m44, &self->m2C, self->m1C, self->m38, has74(self->parent) ? self->parent->m74 : NULL);
    }
    if (self->parent != NULL) {
        fn_80102FE4(self->parent->m44, self->m44, self->m44);
    }
    if (self->m7C != NULL && (q = self->m7C->f18) != NULL) {
        chk80149F90(q);
        fn_80103888(q->m44, self->m38, sp);
        *(f32 *)((u8 *)self + 0x50) = sp[0];
        *(f32 *)((u8 *)self + 0x60) = sp[1];
        *(f32 *)((u8 *)self + 0x70) = sp[2];
    }
}

#pragma dont_inline on
void fn_8014A260(void *arg0, s32 arg1, f32 farg0) {
    extern void fn_8015463C(void **, u32, f32);
    char *p = arg0;
    int ok;
    if (p != NULL) {
        if (arg1 & 1) {
            fn_8013F570(*(void **)(p + 0x7C), farg0);
        }
        if (*(u32 *)(p + 0x14) & 0x4020) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok) {
            fn_801392B8(*(void **)(p + 0x18), arg1, farg0);
        }
        fn_8015463C(*(void ***)(p + 0x80), arg1, farg0);
    }
}

void fn_8014A2F8(void *arg, s32 mode, f32 dt) {
    extern void fn_8015463C(void **, u32, f32);
    Node8014A2F8 *node = arg;
    Node8014A2F8 *b;
    Node8014A2F8 *a;
    s32 ok;
    if (node != NULL) {
        if (node != NULL) {
            if (mode & 1) {
                fn_8013F570(node->unk7C, dt);
            }
            if (node->flags & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                fn_801392B8(node->unk18, mode, dt);
            }
            fn_8015463C(node->unk80, mode, dt);
        }
        if (!(node->flags & 0x1000)) {
            for (a = node->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    fn_8014A260(a, mode, dt);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            fn_8014A2F8(b, mode, dt);
                        }
                    }
                }
            }
        }
    }
}

void fn_8014A404(Obj8014A404 *p, f32 farg0) {
    if (p != NULL) {
        fn_8014A260(p, 0x7FF, farg0);
        if (!(p->flags & 0x1000)) {
            for (p = p->child; p != NULL; p = p->next) {
                fn_8014A2F8(p, 0x7FF, farg0);
            }
        }
    }
}
#pragma dont_inline reset
static inline void fn_8014B1CC_part(Node8014A2F8 *node) {
    s32 ok;
    extern void fn_80149B84(void *);
    extern void fn_801545D4(void *);
    if (node != NULL) {
        fn_80149B84(node);
        fn_8013F5B0((s32)node->unk7C, node, *(s32 *)(*(char **)node + 0x50));
        fn_801545D4(node->unk80);
        if (node->flags & 0x4020) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok != 0) {
            fn_80139338(node->unk18);
        }
    }
}

#pragma peephole off
void fn_8014A47C(void *arg0) {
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
#pragma peephole reset
extern void fn_8014C11C(struct Nd *, u32);
extern void fn_8014C31C(struct Nd *, u32);
void fn_8014A4D4(Obj4D4 *arg0, Src4D4 *arg1, Arg4D4 *arg2, Arg4D4 *arg3) {
    void fn_8013F8EC();
    void fn_8015472C(s32, s32);
    void fn_80139200(s32, s32, s32);
    s32 pad[2];
    if (arg0 != NULL) {
        if (arg1 != NULL) {
            Hd4D4 *hd;
            LNode4D4 **pp;
            LNode4D4 *n;
            if (arg0->f7C != NULL) {
                fn_8013F8EC(arg0->f7C);
            }
            arg0->f7C = (Hd4D4 *)fn_8013F7BC(arg1->f8);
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
            fn_8015472C(arg0->f80, arg1->fC);
            if (arg1->f10 & 1) {
                fn_8014C11C((struct Nd *)arg0, 8);
            } else {
                fn_8014C31C((struct Nd *)arg0, 8);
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
                fn_80139200(arg0->f18, a, b);
            }
        }
    }
}

void fn_8014A620(N8014A620 *arg0, N8014A620 *arg1, N8014A620 *arg2, N8014A620 *arg3) {
    extern M2C_UNK fn_80139200();
    extern M2C_UNK fn_8013F7BC();
    extern M2C_UNK fn_8013F8EC();
    extern M2C_UNK fn_8014A47C();
    extern M2C_UNK fn_8014A4D4();
    extern M2C_UNK fn_8014C11C();
    extern M2C_UNK fn_8014C31C();
    extern M2C_UNK fn_8015472C();
    N8014A620 *c;
    s32 ok;

    if (arg0 != NULL) {
        if (arg0 != NULL) {
            if (arg1 != NULL) {
                if (arg0->f7C != 0) {
                    fn_8013F8EC(arg0->f7C);
                }
                arg0->f7C = fn_8013F7BC(*(s32 *)((char *)arg1 + 8));
                fn_8014A47C(arg0->f7C);
                fn_8015472C(arg0->f80, *(s32 *)((char *)arg1 + 0xC));
                if (*(s32 *)((char *)arg1 + 0x10) & 1) {
                    fn_8014C11C(arg0, 8);
                } else {
                    fn_8014C31C(arg0, 8);
                }
            }
            if (arg0->f14 & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                fn_80139200(arg0->f18, arg2 != NULL ? *(s32 *)((char *)arg2 + 8) : 0,
                            arg3 != NULL ? *(s32 *)((char *)arg3 + 8) : 0);
            }
        }
        if (!(arg0->f14 & 0x1000)) {
            c = arg0->f10;
            arg1 = arg1 != NULL ? arg1->f0 : NULL;
            arg2 = arg2 != NULL ? arg2->f0 : NULL;
            arg3 = arg3 != NULL ? arg3->f0 : NULL;
            while (c != NULL) {
                fn_8014A4D4(c, arg1, arg2, arg3);
                walk8014A620(c, arg1, arg2, arg3);
                c = c->f8;
                arg1 = arg1 != NULL ? arg1->f4 : NULL;
                arg2 = arg2 != NULL ? arg2->f4 : NULL;
                arg3 = arg3 != NULL ? arg3->f4 : NULL;
            }
        }
    }
}

void fn_8014A884() {
}

#pragma dont_inline on
void fn_8014B1CC(char *p) {
    char *b;
    s32 ok;
    if (p != NULL) {
        if (p != NULL) {
            fn_80149B84(p);
            fn_8013F5B0(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
            fn_801545D4(*(void **)(p + 0x80));
            if (*(u32 *)(p + 0x14) & 0x4020) {
                ok = 0;
            } else {
                ok = 1;
            }
            if (ok != 0) {
                fn_80139338(*(void **)(p + 0x18));
            }
        }
        if (!(*(u32 *)(p + 0x14) & 0x1000)) {
            p = *(char **)(p + 0x10);
            goto chk;
            do {
                if (p != NULL) {
                    fn_80149B84(p);
                    fn_8013F5B0(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
                    fn_801545D4(*(void **)(p + 0x80));
                    if (*(u32 *)(p + 0x14) & 0x4020) {
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    if (ok != 0) {
                        fn_80139338(*(void **)(p + 0x18));
                    }
                }
                if (!(*(u32 *)(p + 0x14) & 0x1000)) {
                    for (b = *(char **)(p + 0x10); b != NULL; b = *(char **)(b + 8)) {
                        fn_8014B1CC(b);
                    }
                }
                p = *(char **)(p + 8);
chk:
                ;
            } while (p != NULL);
        }
    }
}
#pragma dont_inline reset
void fn_8014B2F0(void *arg0) {
    extern void fn_801545D4(void *);
    char *p = arg0;
    if (p != NULL) {
        fn_8013F504();
        if (p != NULL) {
            fn_80149B84(p);
            fn_8013F5B0(*(s32 *)(p + 0x7C), p, *(s32 *)(*(char **)p + 0x50));
            fn_801545D4(*(void **)(p + 0x80));
            if (!(*(u32 *)(p + 0x14) & 0x4020)) {
                fn_80139338(*(void **)(p + 0x18));
            }
        }
        if (!(*(u32 *)(p + 0x14) & 0x1000)) {
            for (p = *(char **)(p + 0x10); p != NULL; p = *(char **)(p + 8)) {
                fn_8014B1CC(p);
            }
        }
        fn_8013F514();
    }
}
#pragma auto_inline reset
void fn_8014B3A4(N14C1B8 *arg0, void *arg1, s32 arg2, s32 arg3) {
    extern void fn_8014D598(void *);
    extern void fn_80102FE4(void *, void *, void *);
    extern void fn_80103100(void *, void *);
    extern void fn_8014EF5C(void *, void *, s32, s32);
    extern s32 fn_80145108(void);
    extern s32 lbl_801FF158, lbl_801FF164;
    f32 sp20[12];
    f32 sp8[2];
    if (arg0 != NULL) {
        if (arg0->flags & 0x1000) {
            if (!(arg0->flags & 0x10)) {
                if (arg0 != NULL) {
                    if (chk14C1B8(arg0)) {
                        fn_8014D598(arg0);
                    }
                }
                if ((arg1 = arg0->child) != NULL) {
                    if (chk14C1B8(arg1)) {
                        fn_8014D598(arg1);
                    }
                }
                fn_80103100((char *)arg0->child + 0x44, sp20);
                fn_80102FE4((char *)arg0 + 0x44, sp20, sp20);
                arg1 = (void *)fn_80145108();
                if (arg1 == NULL) {
                    fn_801615F4(&lbl_801FF158, 0x350, &lbl_801FF164);
                }
                {
                    void *d = (char *)arg1 + 0x54;
                    fn_80102FE4(d, sp20, sp20);
                }
                fn_8014B3A4(arg0->child, sp20, arg2, arg3);
            }
        } else {
            if (arg0->flags & (arg2 << 18)) {
                fn_8014EF5C(arg0, arg1, arg2, arg3);
            }
            if (arg0->flags & (arg2 << 28)) {
                arg0 = arg0->child;
                while (arg0 != NULL) {
                    fn_8014B3A4(arg0, arg1, arg2, arg3);
                    arg0 = arg0->next;
                }
            }
        }
    }
}

extern void fn_80102F84(void *, s32);
extern s32 fn_8014C528(void);
extern u32 fn_801553E8(s32);
extern void fn_80155E84(struct N155 **, unsigned, int);
extern void fn_80102F84();
s32 fn_8014B558(Dst8014B558 *dst, Src8014B558 *src, s32 arg2) {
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
            dst->p18 = (N8014B558 *)fn_801394B4((void **)src->p10);
        }
    }
    dst->f80 = fn_801553E8(src->f3C);
    dst->f1C = src->f14;
    dst->f20 = src->f18;
    dst->f24 = src->f1C;
    *(V8014B558 *)&dst->f2C = *(V8014B558 *)&src->f20;
    *(V8014B558 *)&dst->f38 = *(V8014B558 *)&src->f2C;
    fn_80102F84((u8 *)dst + 0x44);
    dst->f74 = 0;
    if (src->f38 != NULL) {
        dst->f78 = fn_80153BEC();
        memcpy(dst->f78, src->f38, 0x30);
    }
    fn_80155E84(0, (unsigned)src, (int)dst);
    dst->f84 = src;
    return 0;
}

void **fn_8014B7B0(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_8014C528();
    extern void fn_8014B960(void *, void *);
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    void **var_r31;

    if (arg0 == NULL) {
        var_r31 = NULL;
    } else {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_8014C528();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF158, 0x3C3, &lbl_801FF150);
            }
        }
        ((void (*)(void *, void *, s32))((void **)*var_r31)[0x3C / 4])(var_r31, arg0, 0);
    }
    fn_8014B960(var_r31, arg0);
    return var_r31;
}

void fn_8014B858(O858 *o, E858 *e) {
    extern void fn_801552C8();
    extern void fn_8014BAC8(void *);
    extern void *fn_80156030(int, u32, int);
    extern void fn_8013961C();
    extern M2C_UNK lbl_801FF158;
    extern char lbl_801A6608[];
    char *base = lbl_801A6608;
    u16 *p;
    s32 r;
    s32 pad[2];

    if (o == NULL || e == NULL) {
        return;
    }
    fn_801552C8(o->f80, e->f3C);
    if (o->flags & 0x1000) {
        fn_8014BAC8(o->res);
        o->res = fn_80156030(0, e->id, 0);
        if (o->res == NULL) {
            fn_801615F4(&lbl_801FF158, 0x440, base + 0x1D4);
        }
        if (o->res != NULL) {
            p = &o->res->cnt;
            *p = *p + 1;
            if (*p == 0xFFFF) {
                fn_801615F4(base + 0x1E0, 0x5D, base + 0x1EC);
            }
        }
    }
    if (o->flags & 0x4020) {
        r = 0;
    } else {
        r = 1;
    }
    if (r != 0) {
        fn_8013961C(o->f18, e->f10);
    }
}

void fn_8014B960(A960 *o, B960 *e) {
    extern void fn_801552C8();
    extern void fn_8014BAC8(void *);
    extern void *fn_80156030(int, u32, int);
    extern void fn_8013961C();
    extern char lbl_801A6608[];
    char *base = lbl_801A6608;
    u16 *p;
    s32 r;
    s32 pad[2];
    A960 *co;
    B960 *ce;

    for (; o != NULL && e != NULL; o = o->next, e = e->next) {
        if (o != NULL && e != NULL) {
            fn_801552C8(o->x, e->y);
            if (o->flags & 0x1000) {
                fn_8014BAC8(o->child);
                o->child = fn_80156030(0, (u32)e->child, 0);
                if (o->child == NULL) {
                    fn_801615F4(&lbl_801FF158, 0x440, base + 0x1D4);
                }
                if (o->child != NULL) {
                    p = &((R960 *)o->child)->cnt;
                    *p = *p + 1;
                    if (*p == 0xFFFF) {
                        fn_801615F4(base + 0x1E0, 0x5D, base + 0x1EC);
                    }
                }
            }
            if (o->flags & 0x4020) {
                r = 0;
            } else {
                r = 1;
            }
            if (r != 0) {
                fn_8013961C(o->c, e->d);
            }
        }
        if (!(o->flags & 0x1000)) {
            ce = (B960 *)e->child;
            co = o->child;
            for (; co != NULL && ce != NULL; co = co->next, ce = ce->next) {
                fn_8014B858((O858 *)co, (E858 *)ce);
                if (!(co->flags & 0x1000)) {
                    fn_8014B960(co->child, (B960 *)ce->child);
                }
            }
        }
    }
}

void fn_8014BAC8(void *arg0) {
    extern char lbl_801A67E8[];
    extern char lbl_801A681C[];
    register u8 *o = arg0;
    extern void fn_801615F4(void *, s32, void *);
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
                    fn_801615F4(lbl_801A67E8, 0x9e, lbl_801A681C);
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

void fn_8014BC2C(void *arg0) {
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

void fn_8014BCDC(Obj8014BCDC *p) {
    extern void *fn_8014C040(void *);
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
        s32 *r = fn_8014C040(p);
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
                    if (*c2 == 0) fn_801615F4(lbl_801A67E8, 0x9E, lbl_801A681C);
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

#pragma inline_depth()
void fn_8014BE9C(Nd *o) {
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

static inline void BENode_propagateFlags(BENode *p, u32 mask) {
    for (; p != NULL; p = p->parent) {
        if ((mask & ~p->flags) == 0) {
            break;
        }
        p->flags |= mask;
    }
}

static inline void BENode_prop2(u32 mask, BENode *p) {
    for (; p != NULL; p = p->parent) {
        if ((mask & ~p->flags) == 0) {
            break;
        }
        p->flags |= mask;
    }
}

void fn_8014BEF4(BENode *arg0, BENode *arg1) {
    extern char lbl_801A6608[];
    extern void OSReport(const char *, ...);
    extern void fn_801615F4(void *, int, void *);
    char *base = lbl_801A6608;
    BENode *n;
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    if (arg1->parent != NULL) {
        OSReport(base + 0x250);
        fn_801615F4(&lbl_801FF158, 0x52A, base + 0x26C);
    }
    if (arg1->next != NULL) {
        OSReport(base + 0x284);
        fn_801615F4(&lbl_801FF158, 0x52B, base + 0x23C);
    }
    if (arg0->child == NULL) {
        arg0->child = arg1;
    } else {
        if (arg0->flags & 0x1000) {
            fn_801615F4(&lbl_801FF158, 0x531, base + 0x2A4);
        }
        n = arg0->child;
        while (n->next != NULL) {
            if (n == arg1) {
                fn_801615F4(&lbl_801FF158, 0x534, base + 0x2C4);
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

Nd *fn_8014C040(Nd *o) {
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
    fn_8016164C(&lbl_801FF158, 0x5d0, lbl_801A68DC);
    return NULL;
}

extern void fn_8014D808(void *);
extern M2C_UNK lbl_801FF148;
extern M2C_UNK lbl_801FF150;
extern M2C_UNK lbl_801FF158;
extern u8 lbl_801A68DC[];
s32 fn_8014C0CC(void *arg0) {
    if (arg0 == NULL || !chk8014C0CC(arg0)) {
        return 0;
    }
    return *(s32 *)((char *)arg0 + 0x18);
}

s32 fn_8014C104(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 0x14);
    }
    return 0;
}

void fn_8014C11C(Nd *o, u32 bits) {
    if (o != NULL) {
        if ((o->flags ^ bits) & 8) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    fn_8014D808(o);
                }
            }
        }
        o->flags |= bits;
    }
}

void fn_8014C1B8(N14C1B8 *arg0, u32 arg1) {
    N14C1B8 *b, *a;
    if (arg0 != NULL) {
        set14C1B8(arg0, arg1);
        if (!(arg0->flags & 0x1000)) {
            for (a = arg0->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    set14C1B8(a, arg1);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            fn_8014C1B8(b, arg1);
                        }
                    }
                }
            }
        }
    }
}

void fn_8014C31C(Nd *o, u32 bits) {
    if (o != NULL) {
        if ((o->flags ^ bits) & 8) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    fn_8014D808(o);
                }
            }
        }
        o->flags &= ~bits;
    }
}

void fn_8014C3B8(N14C1B8 *arg0, u32 arg1) {
    N14C1B8 *b, *a;
    if (arg0 != NULL) {
        clr14C1B8(arg0, arg1);
        if (!(arg0->flags & 0x1000)) {
            for (a = arg0->child; a != NULL; a = a->next) {
                if (a != NULL) {
                    clr14C1B8(a, arg1);
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            fn_8014C3B8(b, arg1);
                        }
                    }
                }
            }
        }
    }
}

s32 fn_8014C528(void) {
    extern void *fn_8015B08C();
    extern char lbl_801A6608[];
    extern M2C_UNK lbl_801FF150;
    extern M2C_UNK lbl_801FF158;
    extern char *lbl_801FFF28;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF28 ? lbl_801FFF28 : lbl_801A6608);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF158, 0x7B7, &lbl_801FF150);
    }
    return (s32)var_r31;
}

#pragma dont_inline on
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

void fn_8014C688(void *arg0) {
    extern void *lbl_801FFF3C;
    extern u8 lbl_801A6608[];
    extern void fn_801615F4(void *, int, void *);
    s32 r;
    u16 v;
    u16 *q;
    void *o;
    u8 *base = lbl_801A6608;
    if (arg0 != NULL) {
        *(u16 *)((u8 *)arg0 + 4) += 1;
        if (*(u16 *)((u8 *)arg0 + 4) == 0xFFFF) {
            fn_801615F4(base + 0x1E0, 0x5D, base + 0x1EC);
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
                    fn_801615F4(base + 0x1E0, 0x9E, base + 0x214);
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

#pragma dont_inline reset
s32 fn_8014C834(void) {
    extern s32 lbl_801FFF3C;
    return lbl_801FFF3C;
}

void fn_8014C83C(void *arg0) {
    extern void fn_80103888(void *, void *, void *);
    extern void fn_80103B34(void *, void *, void *);
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103310(void *, void *, f32);
    extern void fn_801534EC(void *, void *);
    extern s32 fn_801547BC(void *, s32, void *);
    extern void fn_801551AC(void *, void *, void *);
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
    node = fn_80154524(*(void **) (self + 0x80), 0x40000000, 0);
    if (node == NULL) {
        fn_801615F4(&lbl_801FF158, 0x834, &lbl_801FF178);
    }
    f30 = ((f32 *) node)[2] * sc.x;
    f26 = ((f32 *) node)[3];
    if (a != NULL) {
        p = fn_80154524(*(void **) (a + 0x80), 0x40000000, 0);
        if (p == NULL) {
            fn_801615F4(&lbl_801FF158, 0x83F, &lbl_801FF178);
        }
        f29 = sc.x * (((f32 *) p)[2] * ((f32 *) a)[0x2C / 4]);
        dir = (*(u32 *) (p + 4) & 4) ? 1 : 0;
        node = findChild8014C83C(a, 0x600000);
        if (node == NULL) {
            fn_801615F4(&lbl_801FF158, 0x805, &lbl_801FF174);
        }
        node = fn_80154524(*(void **) (node + 0x80), 0x10000000, 1) ? node : NULL;
    } else {
        node = findChild8014C83C(self, 0x600000);
        if (node == NULL) {
            fn_801615F4(&lbl_801FF158, 0x805, &lbl_801FF174);
        }
        node = fn_80154524(*(void **) (node + 0x80), 0x10000000, 1) ? node : NULL;
    }
    if (node != NULL) {
        if (fn_80154524(*(void **) (self + 0x80), 0x10000000, 3) == NULL && self != NULL && *(void **) (self + 0x80) != NULL) {
            fn_801551AC(*(void **) (self + 0x80), self, (*(void ***) self)[0x50 / 4]);
            if (self == NULL) {
                fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
            }
            fl = *(u32 *) (self + 0x14);
            if (!(fl & 0x800000) && (fl & 0x40)) {
                ((void (*)(void *))(*(void ***) self)[0x40 / 4])(self);
                *(u32 *) (self + 0x14) &= ~0x40;
            }
        }
        if (*(u8 **) (self + 0xC) != NULL) {
            fn_801534EC(*(u8 **) (self + 0xC) + 0x44, spB0);
        }
        fn_801547BC(*(void **) (node + 0x80), 1, node + 0x38);
        fn_80103B58(node + 0x38, spB0, sp8C);
        f31 = fn_80103C30(sp8C, sp8C);
        if (f31 > lbl_80201C00) {
            sp68[0] = sp8C[0];
            sp68[1] = sp8C[1];
            sp68[2] = sp8C[2];
            if (fn_801547BC(*(void **) (self + 0x80), 3, sp5C) != 0) {
                fn_80103B58(sp5C, spB0, sp5C);
                if (lbl_80201BD8 != f26) {
                    fn_80103310(sp20, sp68, f26);
                    fn_80103888(sp20, sp5C, sp5C);
                }
                fn_80103C50(sp68, sp5C, sp50);
                fn_80103C50(sp50, sp68, sp5C);
            } else {
                sp50[0] = *(f32 *) (self + 0x4C);
                sp50[1] = *(f32 *) (self + 0x5C);
                sp50[2] = *(f32 *) (self + 0x6C);
                fn_80103C50(sp50, sp68, sp5C);
                fn_80103C50(sp68, sp5C, sp50);
            }
            d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp50, sp50));
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y1 = (f32) ((f64) d * r);
                d = y1;
            }
            fn_80103B7C(sp50, sp80, d);
            d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp5C, sp5C));
            if (d > lbl_80201BD8) {
                r = __frsqrte(d);
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                y2 = (f32) ((f64) d * r);
                d = y2;
            }
            fn_80103B7C(sp5C, sp74, d);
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
            fn_80103B7C(sp8C, sp98, f1);
        } else {
            fn_80103B7C(sp8C, sp98, -f1);
        }
        fn_80103B7C(sp74, sp5C, f29);
        fn_80103B34(sp98, sp5C, sp98);
        d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp98, sp98));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y5 = (f32) ((f64) d * r);
            d = y5;
        }
        fn_80103B7C(sp98, sp98, d);
        ((f32 *) self)[0x44 / 4] = sp98[0] * sc.x;
        ((f32 *) self)[0x54 / 4] = sp98[1] * sc.x;
        ((f32 *) self)[0x64 / 4] = sp98[2] * sc.x;
        fn_80103C50(sp80, sp98, sp5C);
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

static inline void nrm_8014D028(f32 *v) {
    volatile f32 y;
    f32 d;
    f64 r;
    d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(v, v));
    if (d > lbl_80201BD8) {
        r = __frsqrte(d);
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        d = y;
    }
    fn_80103B7C(v, v, d);
}

void fn_8014D028(void *arg0) {
    extern void fn_80103888(void *, void *, void *);
    extern void fn_80103B34(void *, void *, void *);
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103B98(void *, void *);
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
        fn_801615F4(&lbl_801FF158, 0x805, &lbl_801FF174);
    }
    p = fn_80154524(*(void **) (node + 0x80), 0x10000000, 1);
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
        d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp7C, sp7C));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y = (f32) ((f64) d * r);
            d = y;
        }
        fn_80103B7C(sp7C, sp7C, d);
        m = *(u8 **) (self + 0xC);
        pos = *(f32 **) (m + 0x74);
        if (pos != NULL) {
            s = *pos;
        }
        p = fn_80154524(*(void **) (m + 0x80), 0x40000000, 0);
        if (p == NULL) {
            fn_801615F4(&lbl_801FF158, 0x8DD, &lbl_801FF178);
        }
        fn_80103B7C(sp7C, sp7C, ((f32 *) p)[2] * s);
        fn_80103B34(sp88, sp7C, sp94);
        fn_80103B58(node + 0x38, sp94, sp7C);
        d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp7C, sp7C));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y2 = (f32) ((f64) d * r);
            d = y2;
        }
        fn_80103B7C(sp7C, sp7C, d);
        lo = fn_80154524(*(void **) (self + 0x80), 0x20000000, 5);
        hi = fn_80154524(*(void **) (self + 0x80), 0x20000000, 6);
        if (lo != NULL || hi != NULL) {
            hit = 0;
            p = fn_80154524(*(void **) (self + 0x80), 0x40000000, 0);
            if (p == NULL) {
                fn_801615F4(&lbl_801FF158, 0x8FF, &lbl_801FF178);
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
            fn_80103B98(sp28, sp28);
            d = fn_80103C30(sp28, sp7C);
            if (d >= lbl_80201BE8) {
                d = lbl_80201BD8;
            } else if (d <= lbl_80201C18) {
                d = lbl_80201C1C;
            } else {
                d = fn_800F01A4(d);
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
                fn_80103310(sp34, sp1C, q);
                fn_80103888(sp34, sp28, sp7C);
            }
        }
        m = *(u8 **) (self + 0xC);
        q = m + 0x44;
        sp64[0] = ((f32 *) m)[0x4C / 4];
        sp64[1] = ((f32 *) q)[6];
        sp64[2] = ((f32 *) q)[10];
        fn_80103C50(sp64, sp7C, sp70);
        d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp70, sp70));
        if (d > lbl_80201BD8) {
            r = __frsqrte(d);
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
            y3 = (f32) ((f64) d * r);
            d = y3;
        }
        fn_80103B7C(sp70, sp70, d);
        fn_80103C50(sp7C, sp70, sp64);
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

extern void fn_8014C83C(void *);
extern void fn_8014D028(void *);
extern void *fn_80154524(void *, u32, u32);
extern void fn_80103310(void *, void *, void *);
extern f32 fn_800F01A4(f32);
extern f32 lbl_80201C18;
extern f32 lbl_80201C1C;
extern f32 lbl_80201BD8;
extern u8 lbl_8017B300[];
extern M2C_UNK lbl_801FF174;
extern M2C_UNK lbl_801FF178;
extern void fn_801551AC(void *, s32, void (*)(s32, s32, void *));
static inline f32 rsqrt_8014D598(f32 d) {
    volatile f32 y;
    f32 res = d;
    if (d > lbl_80201BD8) {
        f64 r = __frsqrte(d);
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        res = y;
    }
    return res;
}
void fn_8014D598(void *arg0) {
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
            fn_8014C83C(arg0);
            break;
        case 0x400000:
            fn_8014D028(arg0);
            break;
        case 0x600000:
            b = o->fC;
            s = lbl_80201BE8;
            if (b != NULL) {
                p = fn_80154524((void *) b->f80, 0x40000000, 0);
                if (p != NULL) {
                    sp1C[0] = b->f50;
                    sp1C[1] = b->f60;
                    sp1C[2] = b->f70;
                    sp10[0] = b->f44;
                    sp10[1] = b->f54;
                    sp10[2] = b->f64;
                    d = lbl_80201BE8 / (lbl_80201C04 + fn_80103C30(sp10, sp10));
                    if (d > lbl_80201BD8) {
                        r = __frsqrte(d);
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        r = lbl_80201BF0 * r * (lbl_80201C08 - ((f64) d * (r * r)));
                        y = (f32) ((f64) d * r);
                        d = y;
                    }
                    fn_80103B7C(sp10, sp10, d);
                    if (b->f74 != NULL) {
                        s = *b->f74;
                    }
                    fn_80103B7C(sp10, sp10, ((f32 *) p)[2] * s);
                    fn_80103B34(sp1C, sp10, sp28);
                    o->f50 = sp28[0];
                    o->f60 = sp28[1];
                    o->f70 = sp28[2];
                }
            }
            break;
        default:
            if (o->f80 != 0 && arg0 != NULL && o->f80 != 0) {
                fn_801551AC((void *) o->f80, (s32) arg0, o->vt->f50);
                if (arg0 == NULL) {
                    fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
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

void fn_8014D808(void *arg0) {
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
                    fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
                }
                fl = a->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r == 0) {
                    a->flags |= 0x40;
                    if (!(a->flags & 0x1000)) {
                        for (b = a->child; b != NULL; b = b->next) {
                            if (!(b->flags & 0x01000000)) {
                                if (b == NULL) {
                                    fn_801615F4(&lbl_801FF148, 0x232, &lbl_801FF150);
                                }
                                fl = b->flags;
                                r = (!(fl & 0x800000) && (fl & 0x40));
                                if (r == 0) {
                                    fn_8014D808(b);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void fn_8014D924(s32 arg0) {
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

s32 fn_8014D93C(void *arg0) {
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
void fn_8014D9A0(void *arg0) {
    extern char lbl_801A67E8[];
    extern char lbl_801A681C[];
    extern M2C_UNK lbl_801FF16C;
    extern void fn_8013954C();
    extern void fn_8013F8EC();
    extern void fn_80155530();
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
                        if (*c2 == 0) fn_801615F4(lbl_801A67E8, 0x9E, lbl_801A681C);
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
            fn_8014BCDC(*(void **)(o + 0x10));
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
                    Nd *r = fn_8014C040((Nd *)o);
                    if (r == NULL) fn_801615F4(&lbl_801FF158, 0x553, &lbl_801FF16C);
                    r->next = (Nd *)nx;
                }
                fn_8014BE9C(*(Nd **)(o + 0xC));
                *(u32 *)(o + 0xC) = 0;
            }
            *(u32 *)(o + 8) = 0;
            fn_8014BEF4(0, (BENode *)o);
        }
    }
    {
        int v;
        if (*(u32 *)(o + 0x14) & 0x4020) v = 0; else v = 1;
        if (v != 0 && *(u32 *)(o + 0x18) != 0) {
            fn_8013954C();
            *(u32 *)(o + 0x18) = 0;
        }
    }
    if (*(u32 *)(o + 0x80) != 0) {
        fn_80155530();
        *(u32 *)(o + 0x80) = 0;
    }
    if (*(u32 *)(o + 0x7C) != 0) {
        fn_8013F8EC();
        *(u32 *)(o + 0x7C) = 0;
    }
}
#pragma pop
extern char lbl_801A6608[];
extern u32 lbl_801FFF28;
extern s32 lbl_801FFF2C;
extern char lbl_801F9A38[];
void *fn_80156030(int, void *, int);
void fn_80155F80(int, void *);
void fn_80153BBC(s32);
void fn_80153C38(s32);
s32 fn_8014D93C(void *);
void fn_80149F90(O80149F90 *);
void fn_8014E624(u8 *, f32 *, f32 *);
void fn_8014E958(Obj58 *, s32, s32, s32, u32);
s32 fn_8014B558(Dst8014B558 *, Src8014B558 *, s32);
void fn_8014D9A0(void *);
void fn_8014A884(void);
void fn_8014DC28(void *);
void fn_8014DCC0(void *);
void fn_8014DC28(void *self) {
    char *p = self;
    void *fn_80156030(int, void *, int);
    void fn_80155F80(int, void *);
    void fn_80153BBC(u32);
    void fn_80153C38(u32);
    extern char lbl_801A6608[];
    (*(void (**)(void *))(*(char **)p + 0x4C))(self);
    if (fn_80156030(0, *(void **)(p + 0x84), 0) == self) {
        void *h = *(void **)(p + 0x84);
        fn_80155F80(0, h);
    }
    if (*(u32 *)(p + 0x74) != 0) {
        fn_80153BBC(*(u32 *)(p + 0x74));
    }
    if (*(u32 *)(p + 0x78) != 0) {
        fn_80153C38(*(u32 *)(p + 0x78));
    }
    (*(void (**)(void *))(*(char **)(lbl_801A6608 + 0x14) + 0x30))(self);
}

void fn_8014DCC0(void *self) {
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

void fn_8014DD24(void) {
    extern char lbl_801A6608[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_80149F90(O80149F90 *);
    void fn_8014E624(u8 *, f32 *, f32 *);
    s32 fn_8014B558(Dst8014B558 *, Src8014B558 *, s32);
    void fn_8014D9A0(void *);
    void fn_8014A884(void);
    fn_8015A960(lbl_801A6608, lbl_801A71B0, lbl_801A6608 + 0x39C, lbl_801A6608 + 0x3B4, 0x54, 0x88);
    *(void **)(lbl_801A6608 + 0x2C) = fn_8014D93C;
    *(void **)(lbl_801A6608 + 0x30) = fn_8014DC28;
    *(void **)(lbl_801A6608 + 0x38) = fn_8014DCC0;
    *(void **)(lbl_801A6608 + 0x40) = fn_80149F90;
    *(void **)(lbl_801A6608 + 0x44) = fn_8014E624;
    *(void **)(lbl_801A6608 + 0x48) = fn_8014E958;
    *(void **)(lbl_801A6608 + 0x3C) = fn_8014B558;
    *(void **)(lbl_801A6608 + 0x4C) = fn_8014D9A0;
    *(void **)(lbl_801A6608 + 0x50) = fn_8014A884;
}

void fn_8014DDDC(void) {
    fn_801543A0(lbl_801F9A38, 0x48, 4);
}

void fn_8014DE0C(s32 arg0, s32 arg1) {
    fn_801472A8();
    fn_801189AC(arg0, 9, 1, 4, 0);
    fn_801189AC(arg0, 0xB, 1, 5, 0);
    fn_8013D768();
    fn_8013CC18(arg1 | 0x28000000);
    fn_80118498(9, 1);
    fn_80118498(0xB, 1);
    fn_8011DCDC(0);
}

extern f32 lbl_80201C20;
extern f64 lbl_80201C28;
extern f64 lbl_80201C30;
static inline f32 sqrt_inl(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

static inline f32 sqrt_inl_c(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

static inline f32 sqrt_inl_b(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void fn_8014DEA0(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69E0[];
    extern f32 fn_80103BF4(void *);
    extern void fn_80103C50(void *, void *, void *);
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 a, b, c, d;
    sp48[0] = arg1[3];
    sp48[1] = arg1[7];
    sp48[2] = arg1[11];
    sp30[0] = arg1[1];
    sp30[1] = arg1[5];
    sp30[2] = arg1[9];
    a = sqrt_inl(arg1[8] * arg1[8] + (arg1[4] * arg1[4] + arg1[0] * arg1[0]));
    b = sqrt_inl(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        fn_80103C50(sp48, sp30, sp3C);
    } else {
        fn_80103C50(sp30, lbl_801A69E0, sp3C);
    }
    fn_80103C50(sp3C, sp30, sp24);
    c = a / fn_80103BF4(sp3C);
    d = b / fn_80103BF4(sp24);
    arg2[0] = c * sp3C[0];
    arg2[4] = c * sp3C[1];
    arg2[8] = c * sp3C[2];
    arg2[1] = sp30[0];
    arg2[5] = sp30[1];
    arg2[9] = sp30[2];
    arg2[2] = d * sp24[0];
    arg2[6] = d * sp24[1];
    arg2[10] = d * sp24[2];
    arg2[3] = sp48[0];
    arg2[7] = sp48[1];
    arg2[11] = sp48[2];
}

void fn_8014E0CC(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69EC[];
    extern f32 fn_80103BF4(void *);
    extern void fn_80103C50(void *, void *, void *);
    f32 pad[4];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    s32 pad2[1];
    f32 b, a, z, y, x;
    x = arg1[3];
    y = arg1[7];
    z = arg1[11];
    sp4C[0] = arg1[0];
    sp4C[1] = arg1[4];
    sp4C[2] = arg1[8];
    a = sqrt_inl(arg1[9] * arg1[9] + (arg1[5] * arg1[5] + arg1[1] * arg1[1]));
    b = sqrt_inl_b(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        f32 n = sqrt_inl_c(x * x + z * z);
        sp28[1] = n;
        sp28[0] = x * (-y / sp28[1]);
        sp28[2] = z * (-y / sp28[1]);
        fn_80103C50(sp4C, sp28, sp34);
    } else {
        fn_80103C50(sp4C, lbl_801A69EC, sp34);
    }
    fn_80103C50(sp34, sp4C, sp40);
    a = a / fn_80103BF4(sp40);
    b = b / fn_80103BF4(sp34);
    arg2[0] = sp4C[0];
    arg2[4] = sp4C[1];
    arg2[8] = sp4C[2];
    arg2[1] = a * sp40[0];
    arg2[5] = a * sp40[1];
    arg2[9] = a * sp40[2];
    arg2[2] = b * sp34[0];
    arg2[6] = b * sp34[1];
    arg2[10] = b * sp34[2];
    arg2[3] = x;
    arg2[7] = y;
    arg2[11] = z;
}

void fn_8014E380(void *arg0, f32 *arg1, f32 *arg2) {
    extern f32 lbl_801A69E0[];
    extern f32 fn_80103BF4(void *);
    extern void fn_80103C50(void *, void *, void *);
    f32 *g = lbl_801A69E0;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 *p;
    f32 a, b, c, d;
    volatile f32 pad[2];
    a = sqrt_inl(arg1[8] * arg1[8] + (arg1[4] * arg1[4] + arg1[0] * arg1[0]));
    b = sqrt_inl(arg1[10] * arg1[10] + (arg1[6] * arg1[6] + arg1[2] * arg1[2]));
    sp30[0] = arg1[1];
    sp30[1] = arg1[5];
    sp30[2] = arg1[9];
    c = fn_80103BF4(sp30);
    sp24[0] = arg1[3];
    sp24[1] = arg1[7];
    sp24[2] = arg1[11];
    if (*(u32 *)((u8 *)arg0 + 0x14) & 0x2000) {
        fn_80103C50(sp24, sp30, sp3C);
        fn_80103C50(sp3C, sp24, sp30);
        p = sp24;
        b = b / -fn_80103BF4(p);
    } else {
        fn_80103C50(sp30, g + 6, sp3C);
        fn_80103C50(g + 6, sp3C, sp30);
        p = g + 6;
        b = b / fn_80103BF4(p);
    }
    a = a / fn_80103BF4(sp3C);
    d = c / fn_80103BF4(sp30);
    arg2[0] = a * sp3C[0];
    arg2[4] = a * sp3C[1];
    arg2[8] = a * sp3C[2];
    arg2[1] = d * sp30[0];
    arg2[5] = d * sp30[1];
    arg2[9] = d * sp30[2];
    arg2[2] = b * p[0];
    arg2[6] = b * p[1];
    arg2[10] = b * p[2];
    arg2[3] = sp24[0];
    arg2[7] = sp24[1];
    arg2[11] = sp24[2];
}

void fn_8014E624(u8 *arg0, f32 *arg1, f32 *arg2) {
    f32 m[12];
    f32 r[3][4];
    f32 q[12];
    f32 b, a;
    if (*(u32 *)(arg0 + 0x14) & 0xE00) {
        fn_80102FE4(arg1, (f32 *)(arg0 + 0x44), m);
        switch (*(u32 *)(arg0 + 0x14) & 0xE00) {
        case 0x200:
            fn_8014E380(arg0, m, arg2);
            return;
        case 0x400:
            fn_8014DEA0(arg0, m, arg2);
            return;
        case 0x600:
            fn_8014E0CC(arg0, m, arg2);
            return;
        case 0x800:
            a = fn_8014E7E8(m[4] * m[4] + m[0] * m[0] + m[8] * m[8]);
            b = fn_8014E7E8(m[5] * m[5] + m[1] * m[1] + m[9] * m[9]);
            fn_80103448(r, a, b, fn_8014E7E8(m[6] * m[6] + m[2] * m[2] + m[10] * m[10]));
            fn_801031F8(q, 0x7A, *(f32 *)(arg0 + 0x24));
            q[3] = m[3];
            q[7] = m[7];
            q[11] = m[11];
            fn_80102FE4(q, r, arg2);
            return;
        default:
            fn_8016164C(lbl_801A6A04, 0x142, lbl_801A6A14);
            return;
        }
    } else {
        fn_80102FE4(arg1, (f32 *)(arg0 + 0x44), arg2);
    }
}

f32 fn_8014E7E8(f32 d) {
    extern f32 lbl_80201C20;
    extern f64 lbl_80201C28;
    extern f64 lbl_80201C30;
    volatile f32 y;
    if (d > lbl_80201C20) {
        f64 r = __frsqrte(d);
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        r = lbl_80201C28 * r * (lbl_80201C30 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

extern char lbl_801A6A04[];
extern u8 lbl_801FF18C;
extern u8 lbl_801FF194;
extern void fn_80102FE4(void *, void *, void *);
extern void fn_80152BD8(void *, void *, void *);
typedef struct N15B { s32 type; struct N15B *next; u32 key; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } N15B;

static inline char *fn_8014E84C_find(char *p) {
    if (p == 0) {
        fn_801615F4(lbl_801A6A04, 0x156, &lbl_801FF18C);
    }
    while (p != 0) {
        if (*(unsigned *)(p + 0x14) & 3) {
            return p;
        }
        p = *(char **)(p + 0xC);
    }
    return 0;
}

void *fn_8014E84C(char *a, void *b) {
    char tmp[0x30];
    char *p;
    if (*(unsigned *)(a + 0x14) & 2) {
        return 0;
    }
    p = fn_8014E84C_find(a);
    if (p == 0) {
        fn_801615F4(lbl_801A6A04, 0x1a6, &lbl_801FF194);
    }
    if (p == a) {
        fn_80103100(*(void **)(p + 0x78), b);
    } else if (*(unsigned *)(p + 0x14) & 2) {
        fn_80152BD8(p + 0x44, a + 0x44, b);
    } else {
        fn_80102FE4(p + 0x44, *(void **)(p + 0x78), tmp);
        fn_80152BD8(tmp, a + 0x44, b);
    }
    return b;
}

extern void fn_8014D598(void *);
extern u8 lbl_801FF198;

static inline void fn_8014EA20_check(EA20Obj *o) {
    int r;
    if (o != 0) {
        if (o == 0) {
            fn_801615F4(&lbl_801FF198, 0x232, &lbl_801FF18C);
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

void fn_8014E958(Obj58 *arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    Obj58 *p;
    s32 mask;
    fn_8014C688(arg0);
    mask = arg3 << 1;
    p = arg0;
    if (!(arg4 & 0x4000000) && (arg0->flags & 0x10000)) {
        fn_80140C74(arg2);
        fn_80149098(0, 0);
        p = arg0->child;
    }
    for (; p != 0; p = p->next) {
        if (!(p->flags & 1) && (p->flags & mask)) {
            fn_801391C8((s32)p);
            (*(void (**)(Obj58 *, s32, s32, u32))((u8 *)p->vt + 0x3C))(p, arg1, arg2, arg4);
        }
    }
    fn_801391C8(0);
    fn_8014C688(0);
}

void fn_8014EA20(EA20Obj *o, char *p, int a, int arg) {
    extern char lbl_801F9A38[];
    extern s32 lbl_801FFF44, lbl_801FFF54, lbl_801FFF5C;
    extern void **lbl_801FF180, **lbl_801FF184, **lbl_801FF188;
    char sp[0x30];
    char tmp[0xc];
    unsigned f = o->flags;
    unsigned m;
    if (!(f & 0x10) && (m = f & (a << 18))) {
        fn_8014EA20_check(o);
        if (p == 0) {
            p = (char *)fn_80145108() + 0x54;
        }
        o->vt->f44(o, p, sp);
        if (m & 0x40000) {
            o->vt->f48(o, p, sp, 1, arg);
        }
        if (lbl_801FFF44 == 0) {
            if (m & 0x100000) {
                o->vt->f48(o, p, sp, 4, arg);
            }
            if (m & 0x80000) {
                o->vt->f48(o, p, sp, 2, arg);
            }
        } else if (m & 0x180000) {
            EA20Node *n = fn_80154220(lbl_801F9A38);
            s32 dst;
            memset((char *)n + 0x30, 0, 0x18);
            dst = (s32)n;
            fn_80102FB0((s32)sp, dst);
            if (p != 0) {
                n->p30 = fn_80153BEC();
                fn_80102FB0((s32)p, (s32)n->p30);
            }
            n->p34 = o;
            n->p38 = arg;
            *lbl_801FF180 = n;
            lbl_801FF180 = (void **)n->n44;
            if (m & 0x100000) {
                *lbl_801FF184 = n;
                lbl_801FF184 = &n->n3C;
                lbl_801FFF54 += 1;
            }
            if (m & 0x80000) {
                *lbl_801FF188 = n;
                lbl_801FF188 = &n->n40;
                lbl_801FFF5C += 1;
            }
        }
    }
}

s32 fn_8014EC20(s32 arg0, s32 arg1, s32 arg2) {
    s32 half;
    s32 i;
    u32 *tail;
    u32 a;
    s32 rest;
    u32 b;
    u32 p;

    if (arg1 <= 1) {
        if ((u32)arg0 != 0) {
            *(s32 *)(arg0 + arg2) = 0;
        }
        return arg0;
    }
    half = arg1 / 2;
    rest = arg1 - half;
    p = arg0;
    for (i = 0; i < half; i++) {
        p = *(u32 *)(p + arg2);
    }
    a = fn_8014EC20(arg0, half, arg2);
    b = fn_8014EC20(p, rest, arg2);
    arg0 = 0;
    tail = (u32 *)&arg0;
    while (a != 0 && b != 0) {
        if (*(f32 *)(a + 0x2C) <= *(f32 *)(b + 0x2C)) {
            *tail = a;
            a = *(u32 *)(a + arg2);
        } else {
            *tail = b;
            b = *(u32 *)(b + arg2);
        }
        tail = (u32 *)(*tail + arg2);
    }
    if (a != 0) {
        *tail = a;
    } else if (b != 0) {
        *tail = b;
    }
    return arg0;
}

void fn_8014ED98(void) {
    extern s32 lbl_801FFF48, lbl_801FFF50, lbl_801FFF54, lbl_801FFF58, lbl_801FFF5C;
    if (lbl_801FFF48 != 0) {
        lbl_801FFF50 = fn_8014EC20(lbl_801FFF50, lbl_801FFF54, 0x3C);
        lbl_801FFF58 = fn_8014EC20(lbl_801FFF58, lbl_801FFF5C, 0x40);
    }
}

void fn_8014EDE8(void) {
    extern s32 lbl_801FFF50, lbl_801FFF58;
    s32 pad[2];
    u8 *base = (u8 *)fn_80145108() + 0x54;
    u8 *p;
    u8 *q;
    for (p = *(u8 **)&lbl_801FFF50; p != 0; p = *(u8 **)(p + 0x3C)) {
        (*(void (**)(void *, u8 *, u8 *, s32, s32))(**(u8 ***)(p + 0x34) + 0x48))(*(void **)(p + 0x34), *(u8 **)(p + 0x30) ? *(u8 **)(p + 0x30) : base, p, 4, *(s32 *)(p + 0x38));
    }
    for (q = *(u8 **)&lbl_801FFF58; q != 0; q = *(u8 **)(q + 0x40)) {
        (*(void (**)(void *, u8 *, u8 *, s32, s32))(**(u8 ***)(q + 0x34) + 0x48))(*(void **)(q + 0x34), *(u8 **)(q + 0x30) ? *(u8 **)(q + 0x30) : base, q, 2, *(s32 *)(q + 0x38));
    }
    fn_8014EEB0();
}

void fn_8014EEB0(void) {
    extern void fn_80153C38(u32);
    extern void fn_80154378(void *, void *);
    extern char lbl_801F9A38[];
    extern N8014EEB0 *lbl_801FFF4C;
    extern void *lbl_801FF180, *lbl_801FF184, *lbl_801FF188;
    extern s32 lbl_801FFF50, lbl_801FFF54, lbl_801FFF58, lbl_801FFF5C;
    N8014EEB0 *n = lbl_801FFF4C;
    N8014EEB0 *next;
    while (n != NULL) {
        next = n->next;
        if ((u32)n->f30 != 0) {
            fn_80153C38(n->f30);
        }
        fn_80154378(lbl_801F9A38, n);
        n = next;
    }
    lbl_801FFF4C = NULL;
    lbl_801FF180 = &lbl_801FFF4C;
    lbl_801FFF50 = 0;
    lbl_801FF184 = &lbl_801FFF50;
    lbl_801FFF54 = 0;
    lbl_801FFF58 = 0;
    lbl_801FF188 = &lbl_801FFF58;
    lbl_801FFF5C = 0;
}

void fn_8014EF50(s32 arg0, s32 arg1) {
    extern s32 lbl_801FFF44;
    extern s32 lbl_801FFF48;
    lbl_801FFF44 = arg0;
    lbl_801FFF48 = arg1;
}

#pragma scheduling off
void fn_8014EF5C(O8014EF5C *o) {
    extern void fn_8014EA20(void *);
    extern void (*lbl_801FFF40)(s32, u32, u32, void *);
    N8014EF5C *n;
    s32 ok;
    s32 pad[2];
    if (o != NULL) {
        if (o->flags & 0x4020) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok != 0) {
            fn_8014EA20(o);
            return;
        }
        if (o->flags & 0x20) {
            ok = 1;
        } else {
            ok = 0;
        }
        if (ok != 0 && lbl_801FFF40 != NULL) {
            n = o->list;
            while (n != NULL) {
                if (n->w & 0x80000000) {
                    lbl_801FFF40(0, n->w & 0x3F, (n->w >> 6) & 0xFFFFFF, o);
                }
                n->w &= 0x7FFFFFFF;
                n = n->next;
            }
        }
    }
}
#pragma scheduling reset
void fn_8014F02C(s32 arg0) {
    extern s32 lbl_801FFF40;
    lbl_801FFF40 = arg0;
}

void fn_8014F034(void) {
    struct Base { s32 w[15]; };
    struct Cfg {
        struct Base base;
        s32 a;
        u8 b;
        s32 c;
        s32 d;
        s32 e;
        u8 f, g, h;
    } cfg;
    s32 pad;
    extern s32 lbl_801F9A68[];
    extern struct Base *lbl_801FF1A4;
    extern s32 lbl_80201C38;
    extern s32 lbl_801FFF74;
    void fn_8014F4EC();
    void fn_80150614(void *, s32, s32, s32);
    void fn_8014F440(void);
    void fn_8014F160(void);
    void fn_80155E54(void);
    void fn_80101E0C(void);
    void fn_8014F6C4(void);
    s32 *p = lbl_801F9A68;

    fn_8014F4EC();
    cfg.base = *lbl_801FF1A4;
    cfg.a = 1;
    cfg.b = 1;
    cfg.c = 0;
    cfg.d = lbl_80201C38;
    cfg.e = 0xFFFFFF;
    cfg.f = 1;
    cfg.g = 1;
    cfg.h = 1;
    fn_80150614(&cfg, p[0], p[1], p[2]);
    fn_8014F440();
    fn_8014F160();
    fn_80155E54();
    fn_80101E0C();
    fn_8014F6C4();
    lbl_801FFF74 = 1;
}

void fn_8014F148(s32 arg0) {
    extern s32 lbl_801F9A74[];
    extern s32 lbl_801FF1AC;
    extern s32 lbl_801FFF6C;
    lbl_801F9A74[3] = lbl_801FF1AC;
    lbl_801FFF6C = arg0;
}

void fn_8014F160(void) {

}

u32 *fn_8014F164(s32 arg0, void *arg1) {
    extern s32 OSGetArenaLo(void);
    extern s32 OSGetArenaHi(void);
    extern void OSSetArenaLo(s32);
    extern u32 fn_800F7478(s32, s32);
    extern void fn_8016164C(void *, s32, void *);
    extern u8 lbl_801A6AC0[];
    extern u8 lbl_801A6AD0[];
    extern u32 lbl_801F9A68[];
    extern s32 lbl_801FEF20;
    s32 i;
    u32 hi;
    u32 lo;
    u32 size;
    u32 *base;
    if (arg1 == NULL) {
        return NULL;
    }
    base = lbl_801F9A68;
    size = (((u16 *)arg1)[2] + 0xF) & 0xFFF0;
    size = size * ((u16 *)arg1)[4] * 2;
    lo = (OSGetArenaLo() + 0x1F) & ~0x1F;
    hi = OSGetArenaHi() & ~0x1F;
    base[5] = size * arg0;
    if (lo == hi) {
        for (i = 0; i < arg0; i++) {
            base[i] = fn_800F7478(lbl_801FEF20, size);
        }
    } else {
        for (i = 0; i < arg0; i++) {
            base[i] = lo;
            lo = (lo + size + 0x1F) & ~0x1F;
        }
        if (lo > hi) {
            fn_8016164C(lbl_801A6AC0, 0x10A, lbl_801A6AD0);
        }
        OSSetArenaLo(lo);
    }
    for (i = arg0; i < 3; i++) {
        base[i] = 0;
    }
    return base;
}

#pragma peephole off
u32 fn_8014F37C(s32 arg0) {
    extern s32 OSGetArenaLo(void);
    extern s32 OSGetArenaHi(void);
    extern void OSSetArenaLo(s32);
    extern u32 fn_800F7478(s32, s32);
    extern void fn_8016164C(void *, s32, void *);
    extern u8 lbl_801A6AC0[];
    extern s32 lbl_801FEF20;
    u8 *base = lbl_801A6AC0;
    u32 ret;
    u32 lo;
    u32 hi;
    lo = (OSGetArenaLo() + 0x1F) & ~0x1F;
    hi = OSGetArenaHi() & ~0x1F;
    if (lo == 0 && hi == 0) {
        ret = fn_800F7478(lbl_801FEF20, arg0);
        if (ret == 0) {
            fn_8016164C(base, 0x128, base + 0x34);
        }
    } else {
        ret = lo;
        lo += arg0;
        if (lo > OSGetArenaHi()) {
            fn_8016164C(base, 0x12F, base + 0x5C);
        }
        OSSetArenaLo(lo);
    }
    return ret;
}
#pragma peephole reset
extern u8 lbl_801FB098[];
extern u8 lbl_801FAEA0[];
extern s32 lbl_801FF1BC;
extern f32 lbl_80201C3C;
extern f32 lbl_80201C40;
void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
void fn_8011A694(void *, f32, f32, f32);
void fn_8011A6A4(void *, f32, f32, f32);
void fn_8011A6C0(void *, s32 *);
void fn_8011A6E8(void *, s32);
void fn_8013D240(s32);
#pragma push
#pragma inline_depth(0)
void fn_8014F440(void) {
    u8 spC[0x40];
    s32 sp8;
    s32 *p;
    s32 i;
    fn_8011A694(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    fn_8011A6A4(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    fn_8011A428(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    p = &sp8;
    sp8 = lbl_801FF1BC;
    fn_8011A6C0(spC, p);
    i = 0;
    do {
        fn_8011A6E8(spC, fn_80141E6C(i));
        i++;
    } while (i < 8);
    fn_8013D240(-1);
}
#pragma pop
extern St801F9A68 lbl_801F9A68;
extern s32 lbl_801FF1A0, lbl_801FF1B4, lbl_801FF1B8, lbl_801FF3B0, lbl_801FFF60, lbl_801FFF64;
extern s32 OSGetArenaLo(void);
extern s32 OSGetArenaHi(void);
extern void OSSetArenaLo(s32);
extern void fn_800F75F0(s32);
extern s32 fn_800F7600(s32, s32, s32);
extern s32 fn_800F7670(s32, s32);
extern s32 fn_800FA930(void);
void fn_80153EAC(s32, s32);
void fn_8014F4EC(void) {
    s32 a, lo, b, hi;
    s32 *g = (s32 *)&lbl_801F9A68;
    lo = OSGetArenaLo();
    hi = OSGetArenaHi();
    g[3] = fn_800FA930();
    g[4] = g[3] - OSGetArenaHi() + OSGetArenaLo() - g[5] - g[6];
    a = fn_800F7600(lo, hi, lbl_801FF1B4);
    OSSetArenaLo(a);
    a = (a + 0x1F) & ~0x1F;
    b = hi & ~0x1F;
    lbl_801FF3B0 = fn_800F7670(a, a + lbl_801FF1B8);
    a += lbl_801FF1B8;
    lbl_801FFF60 = a;
    lbl_801FFF64 = b;
    lbl_801FF1A0 = fn_800F7670(a, b);
    fn_800F75F0(lbl_801FF1A0);
    g[7] = b - a;
    fn_80153EAC(b - a, 0);
    OSSetArenaLo(b);
}

#pragma push
#pragma dont_inline on
s32 fn_8014F5EC(void) {
    extern s32 lbl_801FF1A0;
    return lbl_801FF1A0;
}
#pragma pop

void *fn_8014F5F4(void) {
    extern char lbl_801F9A74[];
    return lbl_801F9A74;
}

s32 fn_8014F600(void) {
    extern s32 lbl_801FFF68;
    return lbl_801FFF68;
}

extern s32 lbl_801FFF68;
extern s32 lbl_801FFF70;
extern s32 lbl_801FFF7C;
extern s32 lbl_801FF1A8;
extern u8 lbl_801FAEA0[];
extern void fn_8011D4A8(s32, s32);
extern void fn_8011D684(u8, u32);
extern void fn_80118E30(void);
extern void fn_8011B7F4(void);
void fn_8014F608(s32 arg0) {
    extern s32 lbl_801FFF68;
    St801FAEA0 *s = (St801FAEA0 *)lbl_801FAEA0;
    lbl_801FFF68 = arg0;
    if (s->f19 != 0) {
        fn_8011D4A8(2, lbl_801FF1A8);
    } else {
        fn_8011D4A8(lbl_801FFF70, 0);
    }
    fn_8011D684(s->f18, s->f8 < s->f10);
    if (lbl_801FFF7C != 0) {
        if (lbl_801FFF7C & 1) {
            fn_80118E30();
        }
        if (lbl_801FFF7C & 2) {
            fn_8011B7F4();
        }
        lbl_801FFF7C = 0;
    }
}

#pragma optimization_level 0
void fn_8014F6A8(void) {
    extern s32 lbl_801FFF68;
    switch (lbl_801FFF68) {
    case 3:
        break;
    }
}
#pragma optimization_level reset
void fn_8014F6B4(s32 arg0) {
    extern s32 lbl_801FFF7C;
    lbl_801FFF7C |= arg0;
}

void fn_8014F6C4(void) {
    M2C_UNK fn_8013D2A0();
    M2C_UNK fn_8013F4C8();
    M2C_UNK fn_80145904();
    M2C_UNK fn_8014DDDC();
    M2C_UNK fn_80153C74();
    M2C_UNK fn_80153CB0();
    M2C_UNK fn_80154480();
    M2C_UNK fn_80155E24();
    M2C_UNK fn_80157890();
    M2C_UNK fn_80157C3C();
    fn_80157890();
    fn_8013F4C8();
    fn_80145904();
    fn_80155E24();
    fn_80153C74();
    fn_80153CB0();
    fn_80154480();
    fn_8013D2A0();
    fn_80157C3C();
    fn_8014DDDC();
}

void fn_8014F708(void) {
    typedef struct { int (*fn)(void); u32 id; } Ent;
    typedef struct { Ent e[14]; } E14;
    extern E14 lbl_8017B310;
    extern char lbl_801A6AC0[];
    extern char lbl_801FF21C;
    extern void OSReport(const char *, ...);
    char *g = lbl_801A6AC0;
    E14 tbl = lbl_8017B310;
    int pad[3];
    char *o;
    int a, b, c;
    Ent *p = &tbl.e[0];
    while (p->id != 0) {
        o = (char *)p->fn();
        if (o == NULL) fn_801615F4(g + 0xB0, 0xED, &lbl_801FF21C);
        a = *(int *)(o + 0x10);
        o = (char *)p->fn();
        if (o == NULL) fn_801615F4(g + 0xB0, 0xDD, &lbl_801FF21C);
        b = *(int *)(o + 0xC);
        o = (char *)p->fn();
        if (o == NULL) fn_801615F4(g + 0xB0, 0xCD, &lbl_801FF21C);
        c = *(int *)(o + 8);
        OSReport(g + 0xBC, p->id, c, b, a);
        p++;
    }
}

s32 fn_8014F808(s32 kind, ...) {
    extern void OSReport(const char *, ...);
    extern s32 lbl_801FFF74, lbl_801FFF78;
    extern char lbl_801A6BA4[];
    extern s32 lbl_801FF1A4, lbl_801FF1AC, lbl_801FF1B0, lbl_801FF1B4, lbl_801FF1B8;
    va_list args;
    s32 ret = 0;
    u32 v;
    if (lbl_801FFF74 != 0) {
        if (lbl_801FFF78 == 0) {
            OSReport(lbl_801A6BA4);
            lbl_801FFF78 = 1;
        }
        return 0;
    }
    va_start(args, kind);
    switch (kind) {
    case 0:
        v = va_arg(args, u32);
        if (v != 0) { lbl_801FF1AC = v; ret = 1; }
        break;
    case 1:
        v = va_arg(args, u32);
        if (v != 0) { lbl_801FF1B0 = v; ret = 1; }
        break;
    case 2:
        v = va_arg(args, u32);
        if (v != 0) { lbl_801FF1B4 = v; ret = 1; }
        break;
    case 3:
        v = va_arg(args, u32);
        if (v != 0) { lbl_801FF1B8 = v; ret = 1; }
        break;
    case 4:
        v = va_arg(args, u32);
        if (v != 0) { lbl_801FF1A4 = v; ret = 1; }
        break;
    }
    va_end(args);
    return ret;
}

extern u8 lbl_801F9AA0[];
extern void fn_8014FFE8(void *, s32, s32);
static inline s32 find5C(s32 st) {
    Ent5C *e = (Ent5C *)(lbl_801F9AA0 + 0x1400);
    if (*(s32 *)(lbl_801F9AA0 + 0x145C) == st) return 0;
    if (e[1].state == st) return 1;
    if (e[2].state == st) return 2;
    return -1;
}

static inline s32 find5CP(u8 *p, s32 st) {
    Ent5C *e = (Ent5C *)(p + 0x1400);
    if (*(s32 *)(p + 0x145C) == st) return 0;
    if (e[1].state == st) return 1;
    if (e[2].state == st) return 2;
    return -1;
}

extern void (*lbl_801A8598[4])(s32, s32, s32, s32);
extern void fn_8017533C(void *, s32, s32, s32, s32, u16, s32, s32);
extern void (*lbl_801A85A8[])(s32 *, s32 *, s32 *, s32, s32);
extern s32 lbl_801FD048[];
extern void fn_8017564C(void *, s32, s32, u16, s32, s32, u16, s32, s32);
extern s32 fn_80175DD8(u8 *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx);
typedef struct { u8 pad0[0x8]; u8 *f8; u8 pad1[0x8]; s32 f14; s32 f18; u8 pad2[0x18]; } In34;
typedef struct { u8 pad0[0x10]; u16 f10[4]; s32 f18[4]; u16 f28; u8 pad2[6]; u8 f30; u8 f31; u8 pad3[2]; u8 f34; u8 pad4[3]; } Pl38;
typedef struct { Pl38 pl[3]; u8 pad[0x61DC - 3 * 0x38]; s32 *f61DC; } Ctx;
typedef struct { u8 pad[0x1400]; Ent5C ent[3]; u8 pad2[0x1578 - 0x1400 - 3 * 0x60]; s32 f1578; u8 f157C[0x60]; } G5C;
static inline s32 find5CE(Ent5C *e, s32 st) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (e[i].state == st) return i;
    }
    return -1;
}

s32 fn_8014F9A8(s32 arg0) {
    s32 old;
    s32 en;
    old = *(s32 *)(lbl_801FAEA0 + 0x1D8);
    en = OSDisableInterrupts();
    *(s32 *)(lbl_801FAEA0 + 0x1D8) = arg0;
    OSRestoreInterrupts(en);
    return old;
}

s32 fn_8014FA00(s32 arg0) {
    extern u8 lbl_801FAEA0[];
    s32 old;
    s32 en;
    old = *(s32 *)(lbl_801FAEA0 + 0x1DC);
    en = OSDisableInterrupts();
    *(s32 *)(lbl_801FAEA0 + 0x1DC) = arg0;
    OSRestoreInterrupts(en);
    return old;
}

void fn_8014FA58(void *arg0) {
    u8 *p = lbl_801F9AA0;
    u8 *e = p + 0x1400;
    s32 r5 = 0;
    s32 r28 = 0;
    s32 i = fa58_find(e, 6);
    if (i != -1) {
        s32 off = i * 0x60;
        r28 = (s32)(p + off) + 0x1400;
        fn_80102B8C(*(s32 *)(p + off + 0x1458));
        if (*(u8 *)(p + off + 0x14B4) != 0) {
            fn_801022D4((u8 *)r28 + 0x60);
            fn_80102BF8(*(s32 *)((u8 *)r28 + 0x9C));
        }
        r5 = 1;
        r28 = 1;
    } else if (*(s32 *)(p + 0x15D4) == 1 && *(s32 *)(p + 0x1578) == 1) {
        r28 = fa58_find(e, 7);
        if (r28 == -1) {
            r28 = fa58_find(e, 2);
            if (r28 == -1) {
                fn_801615F4(&lbl_801FF228, 0xFC, lbl_801A6BE0);
            }
            fn_80102B8C(*(s32 *)(p + r28 * 0x60 + 0x1458));
            r5 = 1;
        }
        *(s32 *)(p + r28 * 0x60 + 0x145C) = 8;
        if (*(u8 *)(p + 0x15D0) != 0) {
            fn_801022D4(p + 0x157C);
            fn_80102BF8(*(s32 *)(p + 0x15B8));
            r5 = 1;
        }
        r28 = 1;
    }
    if (r5 != 0) {
        fn_80102A70();
    }
    if (r28 != 0) {
        lbl_801FFF84 += 1;
    }
    lbl_801FFF80 += 1;
    if (lbl_801FFF80 >= *(s32 *)(p + 0x15EC)) {
        *(s32 *)(p + 0x15F0) = lbl_801FFF84;
        lbl_801FFF84 = 0;
        lbl_801FFF80 = 0;
    }
    if (*(void **)(p + 0x15D8) != 0) {
        (*(void (**)(void *))(p + 0x15D8))(arg0);
    }
}

void fn_8014FCA8(s32 arg0) {
    u8 *p = lbl_801F9AA0;
    G5C *g = (G5C *)p;
    Ent5C *e = g->ent;
    s32 a, b;
    s32 r;
    u8 *q;
    s32 arg = arg0;
    r = find5CE(e, 6);
    if (r != -1) {
        a = find5CE(e, 7);
        if (a != -1) {
            g->ent[a].state = 2;
        }
        g->ent[r].state = 7;
        b = find5CE(e, 5);
        if (b != -1) {
            g->ent[b].state = 6;
        }
    } else {
        a = find5CE(e, 8);
        if (a != -1) {
            q = p + a * 0x60;
            fn_8014FFE8(p + 0x157C, *(s32 *)(q + 0x1458), 0);
            *(s32 *)(q + 0x145C) = 7;
            g->f1578 = 0;
        }
    }
    if (*(void (**)(s32))(p + 0x15DC) != NULL) {
        (*(void (**)(s32))(p + 0x15DC))(arg);
    }
}

void fn_8014FE90(void) {
    extern u8 lbl_801F9AA0[];
    *(s32 *)(lbl_801F9AA0 + 0x15E0) = 0;
    if (*(void (**)(s32))(lbl_801F9AA0 + 0x15E8) != NULL) {
        (*(void (**)(s32))(lbl_801F9AA0 + 0x15E8))(*(s32 *)(lbl_801F9AA0 + 0x15E4));
    }
}

extern u8 lbl_801F9AA0[];
extern void fn_80101E0C(void);
extern s32 fn_8014FEE4(void);
extern void fn_8014FFE8(void *, s32, s32);
static inline s32 find5CQ(Ent5C *e, s32 st) {
    if (e[0].state == st) return 0;
    if (e[1].state == st) return 1;
    if (e[2].state == st) return 2;
    return -1;
}
extern void fn_801191B4(void);
extern void fn_80119200(void);
extern s32 fn_8014FED4(void);
#pragma dont_inline on
s32 fn_8014FED4(void) {
    return *(s32 *)(lbl_801FAEA0 + 0x1E0);
}

s32 fn_8014FEE4(void) {
    s32 pad[2];
    s32 idx;
    s32 r;
    Ent5C *e;
    idx = -1;
    if (*(s32 *)(lbl_801F9AA0 + 0x15D4) >= 2) {
        OSDisableInterrupts();
        e = (Ent5C *)(lbl_801F9AA0 + 0x1400);
        if (*(s32 *)(lbl_801F9AA0 + 0x145C) == 3) r = 0;
        else if (e[1].state == 3) r = 1;
        else if (e[2].state == 3) r = 2;
        else r = -1;
        idx = r;
        if (idx == -1) {
            if (e[0].state == 2) r = 0;
            else if (e[1].state == 2) r = 1;
            else if (e[2].state == 2) r = 2;
            else r = -1;
            idx = r;
            if (idx != -1) {
                *(s32 *)(lbl_801F9AA0 + r * 0x60 + 0x145C) = 3;
            }
        }
        OSRestoreInterrupts();
    }
    return idx;
}

extern void fn_80119994(s32, s32, u16, u16);
extern void fn_80119B14(u16, u16);
extern void fn_80119CF4(s32);
extern s32 fn_80119D70(f32);
extern void fn_80119E44(s32 *, s32);
extern void fn_80119EAC(u8, void *, u8, void *);
extern void fn_8011A0D4(s32);
extern void fn_8011A0F0(s32, s32);
extern char lbl_801A6BEC[];
extern f32 lbl_80201C48;
void fn_8014FFE8(void *arg, s32 b, s32 mode) {
    u8 *a = arg;
    s32 sp14;
    u16 t;
    u32 v;
    fn_80119EAC(a[0x19], a + 0x1A, a[0x40], a + 0x32);
    fn_8011A0D4(*(s32 *)(a + 0x44));
    fn_8013CFE8(a[0x50]);
    fn_8013D03C(a[0x51]);
    fn_8013CE34(a[0x52], 3, 1);
    sp14 = *(s32 *)(a + 0x48);
    fn_80119E44(&sp14, *(s32 *)(a + 0x4C));
    switch (mode) {
    case 0:
        fn_80119CF4(3);
        fn_80119994(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6));
        v = fn_80119D70((f32)*(u16 *)(a + 8) / (f32)*(u16 *)(a + 6));
        fn_80119B14(*(u16 *)(a + 4), v);
        fn_8011A0F0(b, 1);
        break;
    case 1:
        fn_80119994(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        v = fn_80119D70(lbl_80201C48);
        fn_80119B14(*(u16 *)(a + 4), v);
        fn_80119CF4(1);
        fn_80119994(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        fn_8011A0F0(b, 1);
        fn_80119280();
        return;
    case 2:
        fn_80119994(0, 0, *(u16 *)(a + 4), *(u16 *)(a + 6) - 4);
        v = fn_80119D70(lbl_80201C48);
        fn_80119B14(*(u16 *)(a + 4), v);
        fn_80119CF4(2);
        t = *(u16 *)(a + 6) - 4;
        fn_80119994(0, 4, *(u16 *)(a + 4), t);
        fn_8011A0F0(b + (((*(u16 *)(a + 4) + 0xF) & 0xFFF0) * t * 2), 1);
        fn_80119994(0, 0, *(u16 *)(a + 4), 4);
        fn_80119CF4(3);
        fn_8011A0F0((s32)lbl_801F9AA0, 1);
        break;
    default:
        fn_8016164C(&lbl_801FF228, 0x209, lbl_801A6BEC);
        break;
    }
    fn_80119280();
}

#pragma dont_inline reset

void fn_80150234(s32 arg0) {
    u8 *p = lbl_801F9AA0;
    s32 id;
    s32 sp[4];
    s32 n = *(s32 *)(p + 0x15D4);
    if (n >= 2) {
        u8 *e;
        id = -1;
        if (n >= 2) {
            goto mid;
            do {
                fn_80101E0C();
mid:
                id = fn_8014FEE4();
            } while (id == -1);
        }
        e = p + id * 0x60;
        fn_8014FFE8(p + 0x1400, *(s32 *)(e + 0x1458), arg0);
        while (fn_8014FED4() != 0) {
            fn_801191B4();
        }
        *(s32 *)(p + 0x15E0) = 1;
        *(s32 *)(p + 0x15E4) = id;
        fn_80119200();
    }
}

extern u8 lbl_801FF228;
extern u8 lbl_801A6BE0[];
void fn_801502DC(void) {
    typedef struct { s32 w[22]; } S58;
    u8 *p = lbl_801F9AA0;
    u8 *s = lbl_801A6BE0;
    s32 *st;
    Ent5C *x;
    s32 en2;
    s32 r;
    Ent5C *e;
    s32 en;
    s32 pad[2];
    if (*(s32 *)(p + 0x15D4) >= 2) {
        en = OSDisableInterrupts();
        e = (Ent5C *)(p + 0x1400);
        r = find5CE(e, 3);
        if (r == -1) {
            fn_801615F4(&lbl_801FF228, 0x2FD, s);
        }
        en2 = OSDisableInterrupts();
        x = (Ent5C *)(p + r * 0x60);
        st = (s32 *)((u8 *)x + 0x145C);
        x = (Ent5C *)((u8 *)x + 0x1400);
        if (*st != 3) {
            fn_801615F4(&lbl_801FF228, 0x250, s + 0x30);
        }
        *st = 4;
        *(S58 *)((u8 *)x + 0x60) = *(S58 *)(p + 0x1400);
        p[0x1454] = 0;
        OSRestoreInterrupts(en2);
        en2 = OSDisableInterrupts();
        if (*st != 4) {
            fn_801615F4(&lbl_801FF228, 0x2D4, s + 0x5C);
        }
        *st = (find5CE(e, 6) != -1) ? 5 : 6;
        OSRestoreInterrupts(en2);
        OSRestoreInterrupts(en);
    }
}

s32 fn_80150484(void) {
    s32 r;
    s32 en;
    s32 pad[2];
    en = OSDisableInterrupts();
    if (*(s32 *)(lbl_801FAEA0 + 0x178) == 0) {
        r = 1;
    } else {
        r = 0;
    }
    OSRestoreInterrupts(en);
    return r;
}

void fn_801504D4(void) {
    typedef struct { s32 w[22]; } S58;
    u8 *p = lbl_801F9AA0;
    s32 en;
    s32 pad[2];
    if (*(s32 *)(p + 0x15D4) > 1) {
        return;
    }
    while (fn_8014FED4() != 0) {
        fn_801191B4();
    }
    *(s32 *)(p + 0x15E0) = 1;
    *(s32 *)(p + 0x15E4) = -1;
    fn_80119200();
    en = OSDisableInterrupts();
    *(S58 *)(p + 0x157C) = *(S58 *)(p + 0x1400);
    p[0x1454] = 0;
    *(s32 *)(p + 0x1578) = 1;
    OSRestoreInterrupts(en);
}

void fn_80150484_dummy_never_used(void);
void fn_80150574(void *arg0) {
    typedef struct { s32 w[15]; } S3C;
    *(S3C *)lbl_801FAEA0 = *(S3C *)arg0;
    lbl_801FAEA0[0x54] = 1;
}

void fn_80150484_dummy_never_used(void);
void fn_801505FC(s32 arg0) {
    *(s32 *)(lbl_801FAEA0 + 0x3C) = arg0;
    lbl_801FAEA0[0x54] = 1;
}

extern void fn_80101994(void *);
extern void fn_80101684(void *);
extern void fn_801016C8(void *);
extern void fn_80119494(void *);
extern void fn_801022D4(void *);
extern void fn_80102BF8(s32);
extern void fn_80102A70(void);
extern u32 VIGetTvFormat(void);
extern void fn_8014FA58(void *);
extern void fn_8014FCA8(s32);
extern void fn_8014FE90(void);
extern void fn_80101994();
void fn_80150614(u8 *src, s32 a1, s32 a2, s32 a3) {
    typedef struct { s32 w[22]; } Blk58;
    typedef struct { s32 w[21]; } Blk54;
    u8 *p = lbl_801F9AA0;
    u8 *q;
    u8 *e;
    s32 i, n, r;
    fn_80101994();
    *(Blk54 *)(p + 0x13F8 + 8) = *(Blk54 *)src;
    src = p + 0x1400;
    e = src;
    *(u8 *)(p + 0x1454) = 0;
    *(s32 *)(p + 0x1458) = a1;
    *(s32 *)(p + 0x14B8) = a2;
    *(s32 *)(p + 0x1518) = a3;
    n = 0;
    q = e;
    for (i = 0; i < 3; i++) {
        *(Blk58 *)(q + 0x60) = *(Blk58 *)(p + 0x1400);
        if ((u32)*(s32 *)(q + 0x58) != 0) {
            *(s32 *)(q + 0x5C) = 2;
            n++;
        } else {
            *(s32 *)(q + 0x5C) = 0;
        }
        q += 0x60;
    }
    *(s32 *)(p + 0x15D4) = n;
    *(s32 *)(p + 0x1578) = 0;
    *(Blk58 *)(p + 0x157C) = *(Blk58 *)(p + 0x1400);
    fn_80101684((void *)fn_8014FA58);
    fn_801016C8((void *)fn_8014FCA8);
    *(s32 *)(p + 0x15D8) = 0;
    *(s32 *)(p + 0x15DC) = 0;
    *(s32 *)(p + 0x15E0) = 0;
    *(s32 *)(p + 0x15E4) = 0;
    fn_80119494((void *)fn_8014FE90);
    *(s32 *)(p + 0x15E8) = 0;
    *(s32 *)(p + 0x15EC) = (VIGetTvFormat() == 0) ? 0x3C : 0x32;
    *(s32 *)(p + 0x15F0) = 0;
    fn_801022D4(p + 0x1400);
    fn_80102BF8(*(s32 *)(p + 0x143C));
    fn_80102A70();
    r = find5CE((Ent5C *)e, 2);
    {
        u8 *t = p + r * 0x60;
        fn_8014FFE8(p + 0x1400, *(s32 *)(t + 0x1458), 0);
    }
}

extern u8 lbl_801FB098[];
extern s32 lbl_801FF1BC;
extern f32 lbl_80201C3C;
extern f32 lbl_80201C40;
void fn_8011A428(void *, f32, f32, f32, f32, f32, f32);
void fn_8011A694(void *, f32, f32, f32);
void fn_8011A6A4(void *, f32, f32, f32);
void fn_8011A6C0(void *, s32 *);
void fn_8011A6E8(void *, s32);
void fn_8013D240(s32);
u8 fn_801507F8(void) {
    s32 en;
    u8 v;
    s32 pad[2];
    en = OSDisableInterrupts();
    v = lbl_801FB098[3];
    OSRestoreInterrupts(en);
    return v;
}

extern void fn_80151FD4(void);
extern s32 fn_801090B4(PadSet150 *);
extern void fn_80108DA4(u32);
extern s32 fn_800FB98C(void);
extern u32 lbl_8017B380[4];
void fn_80150834(void) {
    PadSet150 cur;
    u8 spare[0x20];
    PadHist150 *h = (PadHist150 *)lbl_801FB098;
    PadSet150 *prev;
    u32 flags;
    int i;
    fn_80151FD4();
    cur.extra = fn_801090B4(&cur);
    prev = (PadSet150 *)((u8 *)h->buf + h->tail * 0x34);
    if (h->filled == h->count) {
        switch (h->mode) {
        case 0: {
            PadSet150 *n;
            h->head = (h->head + 1) % h->count;
            n = (PadSet150 *)((u8 *)h->buf + h->head * 0x34);
            if (h->count != 1) {
                n->e[0].bits = prev->e[0].bits | n->e[0].bits;
                n->e[1].bits = prev->e[1].bits | n->e[1].bits;
                n->e[2].bits = prev->e[2].bits | n->e[2].bits;
                n->e[3].bits = prev->e[3].bits | n->e[3].bits;
            } else {
                cur.e[0].bits = cur.e[0].bits | n->e[0].bits;
                cur.e[1].bits = cur.e[1].bits | n->e[1].bits;
                cur.e[2].bits = cur.e[2].bits | n->e[2].bits;
                cur.e[3].bits = cur.e[3].bits | n->e[3].bits;
            }
            break;
        }
        case 1:
            h->head = (h->head + 1) % h->count;
            break;
        case 2:
            goto skip;
        }
    } else {
        h->filled = h->filled + 1;
    }
    *prev = cur;
    h->tail = (h->tail + 1) % h->count;
skip:
    flags = 0;
    for (i = 0; i < 4; i++) {
        if (cur.e[i].axis == -1) {
            flags |= lbl_8017B380[i];
        }
    }
    if (flags != 0) {
        fn_80108DA4(flags);
    }
    if (fn_800FB98C() != 0) {
        h->flag = 1;
    } else if (h->flag != 0) {
        h->flag2 = 1;
        h->flag = 0;
    }
}

void fn_80150ADC(s32 arg0) {
    s32 en;
    s32 pad[4];
    u8 *p = lbl_801FB098;
    u8 *b;
    u8 *a;
    u8 v;
    en = OSDisableInterrupts();
    switch (arg0) {
    case 0:
        while (p[3] > 1) {
            u8 old = p[1];
            a = *(u8 **)(p + 8) + old * 0x34;
            p[1] = (old + 1) % p[0];
            b = *(u8 **)(p + 8) + p[1] * 0x34;
            *(u16 *)(b + 0x0) = *(u16 *)(a + 0x0) | *(u16 *)(b + 0x0);
            *(u16 *)(b + 0xC) = *(u16 *)(a + 0xC) | *(u16 *)(b + 0xC);
            *(u16 *)(b + 0x18) = *(u16 *)(a + 0x18) | *(u16 *)(b + 0x18);
            *(u16 *)(b + 0x24) = *(u16 *)(a + 0x24) | *(u16 *)(b + 0x24);
            p[3] = p[3] - 1;
        }
        break;
    case 1:
        p[1] = p[2];
        p[3] = 0;
        break;
    case 2:
        if (p[3] > 1) {
            if (p[2] != 0) {
                v = p[2] - 1;
            } else {
                v = p[0] - 1;
            }
            p[1] = v;
            p[3] = 1;
        }
        break;
    }
    OSRestoreInterrupts(en);
}

#pragma dont_inline on
void fn_80150C20(u8 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 temp_r7;

    temp_r7 = *arg0;
    if (temp_r7 < arg2) {
        *arg0 = 0;
        return;
    }
    if (temp_r7 > arg3) {
        *arg0 = arg3;
    }
    if (arg1 == 1) {
        *arg0 -= arg2;
    }
}

extern f32 lbl_80201C58;
extern f64 lbl_80201C60;
extern f64 lbl_80201C68;
extern f32 lbl_80201C70;
static inline f32 rsqrt80150C68(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C58) {
        f64 r = __frsqrte(d);
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}
#pragma dont_inline reset
void fn_80150C68(u8 *arg0, u8 *arg1, u8 arg2, s8 arg3, s8 arg4) {
    f32 len = rsqrt80150C68((f32)(s8)*arg0 * (f32)(s8)*arg0 + (f32)(s8)*arg1 * (f32)(s8)*arg1);
    if (len < (f32)arg3) {
        *arg1 = 0;
        *arg0 = 0;
        return;
    }
    if (len > (f32)arg4) {
        *arg0 = (u8)(s32)((f32)(s8)*arg0 * (f32)arg4 / len);
        *arg1 = (u8)(s32)((f32)(s8)*arg1 * (f32)arg4 / len);
        len = rsqrt80150C68((f32)(s8)*arg0 * (f32)(s8)*arg0 + (f32)(s8)*arg1 * (f32)(s8)*arg1);
        if (arg2 == 1 && len > lbl_80201C70) {
            *arg0 = (u8)(s32)((f32)(s8)*arg0 - (f32)(s8)*arg0 * (f32)arg3 / len);
            *arg1 = (u8)(s32)((f32)(s8)*arg1 - (f32)(s8)*arg1 * (f32)arg3 / len);
        }
    }
}
#pragma dont_inline reset
extern f32 lbl_80201C58;
extern f64 lbl_80201C60;
extern f64 lbl_80201C68;
static inline f32 sqrt_150(f32 d) {
    volatile f32 y[2];
    if (d > lbl_80201C58) {
        f64 r = __frsqrte(d);
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        y[0] = (f32) ((f64) d * r);
        return y[0];
    }
    return d;
}

void fn_80150FAC(s32 *arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern u8 lbl_801FB098[];
    extern f32 lbl_80201C80;
    extern f32 lbl_80201C84;
    extern f32 lbl_80201C88;
    extern f64 lbl_80201C90;
    extern f64 lbl_80201C98;
    extern f64 lbl_80201CA0;
    extern f64 lbl_80201CA8;
    extern f32 fn_800F01E8(f32, f32);
    u8 *g = lbl_801FB098;
    f32 len;
    f32 ang;
    f32 t;
    len = sqrt_150((f32) arg1 * (f32) arg1 + (f32) arg2 * (f32) arg2);
    if (lbl_80201C58 == (f32) arg1) {
        if ((f32) arg2 >= lbl_80201C58) {
            ang = lbl_80201C80;
        } else {
            ang = lbl_80201C84;
        }
    } else {
        ang = fn_800F01E8((f32) arg2, (f32) arg1);
    }
    t = lbl_80201C88 * *(f32 *)(g + 0x18);
    if (!(len < (f32) (s8) g[0x15])) {
        if (ang < lbl_80201C90 + t) {
            *arg0 |= arg5;
        }
        if (ang >= lbl_80201C90 - t && ang <= lbl_80201C98 + t) {
            *arg0 |= arg4;
        }
        if (ang > lbl_80201C98 - t && ang < lbl_80201CA0 + t) {
            *arg0 |= arg6;
        }
        if (ang >= lbl_80201CA0 - t && ang <= lbl_80201CA8 + t) {
            *arg0 |= arg3;
        }
        if (ang > lbl_80201CA8 - t) {
            *arg0 |= arg5;
        }
    }
}

void fn_8015123C(u8 *arg0) {
    u32 *flags = (u32 *)arg0;
    switch (lbl_801FB098[0x29]) {
    case 0:
        break;
    case 1:
        if (*flags & 0xC) {
            *flags &= ~3;
        }
        break;
    case 2:
        if (*flags & 3) {
            *flags &= ~0xC;
        }
        break;
    case 3:
        if (*flags & 0xC) {
            if (*flags & 3) {
                if (arg0[0x40] == 1) {
                    *flags &= ~3;
                } else {
                    *flags &= ~0xC;
                }
            } else {
                arg0[0x40] = 1;
            }
        } else if (*flags & 3) {
            arg0[0x40] = 2;
        }
        break;
    }
}

#pragma push
#pragma inline_depth(0)
void fn_801512F8(void) {
    s32 pad[4];
    u32 *btn;
    u8 *d26;
    u8 *d27;
    u8 *d28;
    PadSlot *slot;
    u8 *src;
    u32 flags;
    s32 i;
    s32 en;
    f32 z;
    u8 *g;
    g = lbl_801FB098;
    slot = (PadSlot *)(g + 0x34);
    en = OSDisableInterrupts();
    if (g[3] != 0) {
        btn = lbl_8017B380;
        src = *(u8 **)(g + 8) + g[1] * 0x34;
        flags = *(u32 *)(src + 0x30);
        g[1] = (g[1] + 1) % g[0];
        d26 = g + 0x26;
        d27 = g + 0x27;
        d28 = g + 0x28;
        g[3] = g[3] - 1;
        i = 0;
        z = lbl_80201C58;
        do {
            slot->prev = slot->cur;
            slot->b42 = src[0xA];
            slot->pad40[1] = (flags & *btn) ? 1 : 0;
            if ((s8)slot->b42 == 0) {
                slot->cur = *(u16 *)src;
                slot->b18[0] = src[2];
                slot->b18[1] = src[3];
                slot->b18[2] = src[4];
                slot->b18[3] = src[5];
                slot->b18[4] = src[6];
                slot->b18[5] = src[7];
                slot->b18[6] = src[8];
                slot->b18[7] = src[9];
                switch ((s32)g[0x1C]) {
                case 0:
                    fn_80150C68(&slot->b18[0], &slot->b18[1], g[0x1D], g[0x1F], g[0x1E]);
                    fn_80150C68(&slot->b18[2], &slot->b18[3], g[0x1D], g[0x1F], g[0x1E]);
                    break;
                default:
                    break;
                }
                fn_80150C20(&slot->b18[4], g[0x20], g[0x22], g[0x21]);
                fn_80150C20(&slot->b18[5], g[0x20], g[0x22], g[0x21]);
                fn_80150C20(&slot->b18[6], g[0x23], g[0x25], g[0x24]);
                fn_80150C20(&slot->b18[7], g[0x23], g[0x25], g[0x24]);
                switch ((s32)g[0x14]) {
                case 0:
                    fn_80150FAC((s32 *)slot, slot->b18[0], slot->b18[1], 0x10000, 0x20000, 0x40000, 0x80000);
                    fn_80150FAC((s32 *)slot, slot->b18[2], slot->b18[3], 0x100000, 0x200000, 0x400000, 0x800000);
                    break;
                default:
                    break;
                }
                slot->f20[0] = (f32)(s8)slot->b18[0] / (f32)(s8)*d26;
                slot->f20[1] = (f32)(s8)slot->b18[1] / (f32)(s8)*d26;
                slot->f20[2] = (f32)(s8)slot->b18[2] / (f32)(s8)*d26;
                slot->f20[3] = (f32)(s8)slot->b18[3] / (f32)(s8)*d26;
                slot->f20[4] = (f32)slot->b18[4] / (f32)*d27;
                slot->f20[5] = (f32)slot->b18[5] / (f32)*d27;
                slot->f20[6] = (f32)slot->b18[6] / (f32)*d28;
                slot->f20[7] = (f32)slot->b18[7] / (f32)*d28;
                fn_8015123C((u8 *)slot);
            } else if ((s8)slot->b42 == -3) {
                slot->b42 = 0;
            } else {
                slot->cur = 0;
                slot->b18[3] = 0; slot->b18[2] = 0; slot->b18[1] = 0; slot->b18[0] = 0;
                slot->b18[7] = 0; slot->b18[6] = 0; slot->b18[5] = 0; slot->b18[4] = 0;
                slot->f20[3] = z; slot->f20[2] = z;
                slot->f20[1] = z; slot->f20[0] = z;
                slot->f20[7] = z; slot->f20[6] = z;
                slot->f20[5] = z; slot->f20[4] = z;
            }
            slot->pressed = slot->cur & (slot->prev ^ slot->cur);
            slot->released = slot->prev & (slot->prev ^ slot->cur);
            if ((slot->prev ^ slot->cur) != 0) {
                slot->repeat = slot->pressed;
                slot->timer = *(s32 *)(g + 0xC);
            } else if (--slot->timer != 0) {
                slot->repeat = 0;
            } else {
                slot->repeat = slot->cur;
                slot->timer = *(s32 *)(g + 0x10);
            }
            i++;
            btn++;
            slot = (PadSlot *)((u8 *)slot + 0x44);
            src += 0xC;
        } while (i < 4);
    }
    OSRestoreInterrupts(en);
}
#pragma pop
extern f32 lbl_80201C58;
void fn_801517D8(void) {
    u8 *base = lbl_801FB098;
    PadSlot *src = (PadSlot *)(base + 0x34);
    PadSlot *dst = (PadSlot *)(base + 0x144);
    int i;
    for (i = 0; i < 4; i++, src = (PadSlot *)((u8 *)src + 0x44), dst = (PadSlot *)((u8 *)dst + 0x44)) {
        dst->prev = dst->cur;
        dst->b42 = src->b42;
        dst->pad40[1] = src->pad40[1];
        if ((s8)dst->b42 == 0) {
            dst->cur = src->cur;
            dst->b18[0] = src->b18[0];
            dst->b18[1] = src->b18[1];
            dst->b18[2] = src->b18[2];
            dst->b18[3] = src->b18[3];
            dst->b18[4] = src->b18[4];
            dst->b18[5] = src->b18[5];
            dst->b18[6] = src->b18[6];
            dst->b18[7] = src->b18[7];
            dst->f20[0] = src->f20[0];
            dst->f20[1] = src->f20[1];
            dst->f20[2] = src->f20[2];
            dst->f20[3] = src->f20[3];
            dst->f20[4] = src->f20[4];
            dst->f20[5] = src->f20[5];
            dst->f20[6] = src->f20[6];
            dst->f20[7] = src->f20[7];
        } else {
            dst->cur = 0;
            dst->b18[3] = 0; dst->b18[2] = 0; dst->b18[1] = 0; dst->b18[0] = 0;
            dst->b18[7] = 0; dst->b18[6] = 0; dst->b18[5] = 0; dst->b18[4] = 0;
            dst->f20[3] = 0.0f; dst->f20[2] = 0.0f;
            dst->f20[1] = 0.0f; dst->f20[0] = 0.0f;
            dst->f20[7] = 0.0f; dst->f20[6] = 0.0f;
            dst->f20[5] = 0.0f; dst->f20[4] = 0.0f;
        }
        dst->pressed = dst->cur & (dst->prev ^ dst->cur);
        dst->released = dst->prev & (dst->prev ^ dst->cur);
        if ((dst->prev ^ dst->cur) != 0) {
            dst->repeat = dst->pressed;
            dst->timer = *(s32 *)(base + 0xC);
        } else if (--dst->timer != 0) {
            dst->repeat = 0;
        } else {
            dst->repeat = dst->cur;
            dst->timer = *(s32 *)(base + 0x10);
        }
    }
}

extern S34_80151974 lbl_801A6CAC;
extern S44_80151974 lbl_801A6C68;
void fn_80108EA4(void);
void fn_801520F8(u16, s32);
void fn_80151974(u8 arg0, s32 arg1, u16 arg2, s32 arg3) {
    u8 *g = lbl_801FB098;
    S44_80151974 tmp;
    s32 i;
    *(S34_80151974 *)g = lbl_801A6CAC;
    g[0] = arg0;
    *(s32 *)(g + 8) = arg1;
    fn_801520F8(arg2, arg3);
    tmp = lbl_801A6C68;
    for (i = 0; i < 4; i++) {
        S44_80151974 *a = &((S44_80151974 *)(g + 0x34))[i];
        S44_80151974 *b = &((S44_80151974 *)(g + 0x144))[i];
        *a = tmp;
        *b = tmp;
    }
    fn_80108EA4();
}

#pragma dont_inline on
void fn_80151BBC(QList *q, QNode *n) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QNode **pp = &q->head;
    while (*pp != n) {
        pp = &(*pp)->next;
    }
    *pp = n->next;
    q->count--;
    n->next = pool->free;
    pool->free = n;
}
#pragma dont_inline reset

void fn_80151C04(u8 arg0) {
    QList *q = (QList *)(lbl_801FB2F0 + arg0 * 0xC);
    QPool *pool;
    QNode *next;
    QNode *n;
    QNode **pp;
    BOOL en = OSDisableInterrupts();
    n = q->head;
    pool = (QPool *)(lbl_801FB098 + 0x2C);
    while (n != NULL) {
        next = n->next;
        pp = &q->head;
        while (*pp != n) {
            pp = &(*pp)->next;
        }
        *pp = next;
        q->count--;
        n->next = pool->free;
        pool->free = n;
        n = next;
    }
    OSRestoreInterrupts(en);
}

void fn_80151C9C(void) {
    QList *q;
    s32 en;
    QNode *n;
    QNode *next;
    s32 i;
    for (i = 0; i < 4; i++) {
        q = (QList *)(lbl_801FB2F0 + (u8)i * 0xC);
        en = OSDisableInterrupts();
        n = q->head;
        while (n != NULL) {
            next = n->next;
            fn_80151BBC(q, n);
            n = next;
        }
        OSRestoreInterrupts(en);
    }
}

s32 fn_80151D14(u8 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QList *q = (QList *)(lbl_801FB2F0 + arg0 * 0xC);
    s32 ret = 0;
    QNode *n;
    QNode **pp;
    OSDisableInterrupts();
    n = pool->free;
    if (n != NULL && q->count < pool->max) {
        pool->free = n->next;
        n->unk4 = arg1;
        n->unk8 = 0;
        n->unk9 = arg3;
        n->unkA = 0;
        n->unkC = 0;
        n->unkE = 0;
        n->unk10 = arg2;
        n->unk14 = 0;
        n->unk1C = arg4;
        n->unk18 = arg4;
        pp = &q->head;
        while (*pp != NULL && (*pp)->unk9 <= n->unk9) {
            pp = &(*pp)->next;
        }
        n->next = *pp;
        ret = 1;
        *pp = n;
        q->count++;
    }
    OSRestoreInterrupts();
    return ret;
}

void fn_80151E08(s16 arg0) {
    s32 en = OSDisableInterrupts();
    *(s16 *)(lbl_801FB098 + 0x2C) = arg0;
    OSRestoreInterrupts(en);
}

s32 fn_80151E44(SeqState *s, u8 *out) {
    if (s->state == 1) {
        return 0;
    }
    while (s->runCnt == 0) {
        switch ((*s->cur >> 5) & 7) {
        case 0:
            if (s->remain == -2) {
                return 1;
            }
            s->cur = s->start;
            break;
        case 1:
            s->val = 2;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 2:
            s->val = 1;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 3:
            s->val = 0;
            s->runCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            break;
        case 4:
            s->loopCnt = *(u16 *)s->cur & 0x1FFF;
            s->cur += 2;
            s->loopPtr = s->cur;
            break;
        case 5:
            if (--s->loopCnt != 0) {
                s->cur = s->loopPtr;
            } else {
                s->cur += 2;
            }
            break;
        }
    }
    *out = s->val;
    s->runCnt--;
    if (s->remain != -1 && s->remain != -2) {
        if (--s->remain == 0) {
            return 1;
        }
    }
    return 0;
}

void fn_80151FD4(void) {
    extern void fn_80109460(s32, s32);
    extern s32 fn_80151E44(N151 *, u8 *);
    extern u8 lbl_801FB098[];
    extern u8 lbl_801FB2F0[];
    N151 **pool;
    E151 *e;
    N151 *n;
    N151 *next;
    N151 *q;
    s32 i;
    s32 pad[2];
    e = (E151 *)lbl_801FB2F0;
    pool = (N151 **)(lbl_801FB098 + 0x2C);
    for (i = 0; i < 4; i++, e++) {
        e->prev = e->raw;
        for (n = e->list; n != NULL; n = next) {
            next = n->next;
            if (fn_80151E44(n, &e->prev) != 0) {
                q = (N151 *)&e->list;
                while (q->next != n) {
                    q = q->next;
                }
                q->next = n->next;
                e->count--;
                n->next = pool[1];
                pool[1] = n;
            }
        }
        if (e->prev != e->cur) {
            switch (e->prev) {
            case 0:
                fn_80109460(i, 2);
                break;
            case 1:
                fn_80109460(i, 0);
                break;
            case 2:
                fn_80109460(i, 1);
                break;
            }
            e->cur = e->prev;
        }
    }
}

void fn_801520F8(u16 arg0, s32 arg1) {
    QPool *pool = (QPool *)(lbl_801FB098 + 0x2C);
    QInit tmp;
    QInit *dst = (QInit *)lbl_801FB2F0;
    s32 i;
    s32 n = arg0;
    s32 pad[2];
    pool->max = arg0;
    pool->free = (QNode *)arg1;
    if (n != 0) {
        s32 last = n - 1;
        for (i = 0; i < last; i++) {
            pool->free[i].next = &pool->free[i + 1];
        }
        pool->free[i].next = NULL;
    }
    tmp = lbl_801A6CE0; dst[0] = tmp;
    tmp = lbl_801A6CE0; dst[1] = tmp;
    tmp = lbl_801A6CE0; dst[2] = tmp;
    tmp = lbl_801A6CE0; dst[3] = tmp;
}

f32 fn_801522FC(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    extern f32 lbl_80201CB8;
    extern f32 lbl_80201CBC;
    extern f32 lbl_80201CC0;
    f32 a = farg0 * farg0;
    f32 b = farg1 * farg1;
    f32 c = b * farg0;
    f32 d = a * (b * farg1);
    f32 f = d - c;
    f32 g = lbl_80201CB8 * d * farg0;
    f32 e = lbl_80201CBC * b * a;
    return (farg5 * f) + ((farg4 * (farg1 + (f - c))) + ((farg2 * (lbl_80201CC0 + (g - e))) + (farg3 * (-g + e))));
}

void fn_8015235C(f32 *out, u8 *arg1, f32 t) {
    if (!(t < lbl_80201CD0)) {
        if (t > lbl_80201CC0) {
        } else if (t < lbl_80201CC0) {
            u8 type = arg1[0];
            f32 x = t * (f32)(*(s16 *)(arg1 + 2) - 1);
            s16 i = (s16)x;
            f32 f = x - (f32)(s16)x;
            f32 *p;
            switch (type) {
            case 0:
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                out[0] = f * (p[3] - p[0]) + p[0];
                out[1] = f * (p[4] - p[1]) + p[1];
                out[2] = f * (p[5] - p[2]) + p[2];
                break;
            case 1: {
                f32 a = lbl_80201CC0 - f;
                f32 f2 = f * f;
                f32 a2 = a * a;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0x24);
                c1 = lbl_80201CBC * f * a2;
                c0 = a2 * a;
                c2 = lbl_80201CBC * f2 * a;
                c3 = f2 * f;
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            case 2: {
                f32 f2 = f * f;
                f32 a = lbl_80201CC0 - f;
                f32 f3 = f2 * f;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                c0 = a * (a * (lbl_80201CC4 * a));
                c1 = lbl_80201CC4 * (lbl_80201CC8 + (lbl_80201CBC * f3 - lbl_80201CCC * f2));
                c3 = lbl_80201CC4 * f3;
                c2 = lbl_80201CC4 * (lbl_80201CBC * (f + (-f3 + f2)) + lbl_80201CC0);
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            case 3: {
                f32 s = *(f32 *)(arg1 + 4);
                f32 f2 = f * f;
                f32 f3 = f2 * f;
                f32 c0, c1, c2, c3;
                p = (f32 *)(*(u8 **)(arg1 + 8) + i * 0xC);
                c1 = lbl_80201CC0 + ((lbl_80201CB8 - s) * f3 + (s - lbl_80201CBC) * f2);
                c0 = s * ((lbl_80201CB8 * f2 + -f3) - f);
                c2 = s * f + ((s - lbl_80201CB8) * f3 + -(lbl_80201CB8 * s - lbl_80201CBC) * f2);
                c3 = s * (f3 - f2);
                out[0] = p[9] * c3 + (p[6] * c2 + (p[0] * c0 + p[3] * c1));
                out[1] = p[10] * c3 + (p[7] * c2 + (p[1] * c0 + p[4] * c1));
                out[2] = p[11] * c3 + (p[8] * c2 + (p[2] * c0 + p[5] * c1));
                break;
            }
            }
        } else {
            u8 type = arg1[0];
            s16 n = *(s16 *)(arg1 + 2) - 1;
            f32 *p;
            switch (type) {
            case 0:
                p = (f32 *)(*(u8 **)(arg1 + 8) + n * 0xC);
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            case 1:
                p = (f32 *)(*(u8 **)(arg1 + 8) + n * 0x24);
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            case 2: {
                f32 c2;
                p = (f32 *)(*(u8 **)(arg1 + 8) + (n * 0xC - 0xC));
                c2 = lbl_80201CC4 * (lbl_80201CBC * (lbl_80201CC0 + (-lbl_80201CC0 + lbl_80201CC0)) + lbl_80201CC0);
                out[0] = p[9] * lbl_80201CC4 + (p[6] * c2 + (p[0] * lbl_80201CD0 + p[3] * lbl_80201CC4));
                out[1] = p[10] * lbl_80201CC4 + (p[7] * c2 + (p[1] * lbl_80201CD0 + p[4] * lbl_80201CC4));
                out[2] = p[11] * lbl_80201CC4 + (p[8] * c2 + (p[2] * lbl_80201CD0 + p[5] * lbl_80201CC4));
                break;
            }
            case 3:
                p = (f32 *)(*(u8 **)(arg1 + 8) + (n * 0xC + 0xC));
                out[0] = p[0]; out[1] = p[1]; out[2] = p[2];
                break;
            }
        }
    }
}

static inline f32 splineSpeed80152800(f32 *p, f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 v = p[4] + ((p[3] * t) + ((p[2] * t2) + ((p[0] * (t3 * t)) + (p[1] * t3))));
    if (v < 0.0f && v > -0.001f) {
        v = 0.0f;
    }
    return fn_8014E7E8(v);
}
static inline f32 splineLength80152800(f32 *p, f32 a, f32 b) {
    f32 step = (b - a) * 0.125f;
    f32 u = a + step;
    f32 sum = 0.0f;
    s32 j;
    for (j = 2; j <= 8; j++) {
        if ((j & 1) == 0) {
            sum += 4.0f * splineSpeed80152800(p, u);
        } else {
            sum += 2.0f * splineSpeed80152800(p, u);
        }
        u += step;
    }
    return (step * (sum + splineSpeed80152800(p, a) + splineSpeed80152800(p, b))) / 3.0f;
}
#pragma inline_depth(2)
f32 fn_80152800(SplineData *s, f32 x) {
    extern f32 lbl_80201CB8;
    extern f32 lbl_80201CBC;
    extern f32 lbl_80201CC0;
    extern f32 lbl_80201CC8;
    extern f32 lbl_80201CD0;
    extern f32 lbl_80201CE0;
    extern f32 lbl_80201CE4;
    extern f32 lbl_80201CE8;
    extern f32 lbl_80201CEC;
    s32 i = 0;
    f32 t;
    f32 *k;
    f32 hi = lbl_80201CC0;
    f32 lo = lbl_80201CD0;
    if (x <= lo) {
        return lo;
    }
    if (x >= hi) {
        return hi;
    }
    k = s->knots;
    while (k[1] < x) {
        k++;
        i++;
    }
    switch (s->type) {
    case 0:
        t = (x - s->knots[i]) / (s->knots[i + 1] - s->knots[i]);
        break;
    case 1:
    case 2:
    case 3: {
        s32 off = i * 0x14;
        f32 rem = s->scale * (x - s->knots[i]);
        f32 zero = lbl_80201CD0;
        f32 z2 = zero;
        f32 z3 = zero;
        f32 lim = lbl_80201CE0;
        f32 c4 = lbl_80201CC8;
        f32 c2 = lbl_80201CB8;
        f32 eps = lbl_80201CEC;
        f32 half = lbl_80201CE8;
        f32 eighth = lbl_80201CE4;
        f32 div = lbl_80201CBC;
        do {
            f32 d = lo - hi;
            if (d < zero) d = -d;
            if (d >= eps) {
                f32 *p = (f32 *)((u8 *)s->coef + off);
                f32 sum = lbl_80201CD0;
                f32 step, u, v, a, b, r;
                s32 j = 2;
                t = (lo + hi) * half;
                step = (t - lo) * eighth;
                u = lo + step;
                do {
                    f32 t2 = u * u;
                    f32 t3 = t2 * u;
                    v = p[4] + ((p[3] * u) + ((p[2] * t2) + ((p[0] * (t3 * u)) + (p[1] * t3))));
                    if (v < zero && v > lim) v = zero;
                    if ((j & 1) == 0) {
                        sum += c4 * fn_8014E7E8(v);
                    } else {
                        sum += c2 * fn_8014E7E8(v);
                    }
                    j++;
                    u += step;
                } while (j <= 8);
                {
                    f32 t2 = lo * lo;
                    f32 t3 = t2 * lo;
                    v = p[4] + ((p[3] * lo) + ((p[2] * t2) + ((p[0] * (t3 * lo)) + (p[1] * t3))));
                    if (v < z2 && v > lim) v = z2;
                    a = fn_8014E7E8(v);
                }
                {
                    f32 t2 = t * t;
                    f32 t3 = t2 * t;
                    v = p[4] + ((p[3] * t) + ((p[2] * t2) + ((p[0] * (t3 * t)) + (p[1] * t3))));
                    if (v < z3 && v > lim) v = z3;
                    b = fn_8014E7E8(v);
                }
                r = (step * (sum + a + b)) / div;
                if (rem < eps + r) {
                    hi = t;
                } else {
                    lo = t;
                    rem -= r;
                }
            } else break;
        } while (1);
        break;
    }
    }
    return (t + (f32)i) / ((f32)s->count - lbl_80201CC0);
}
#pragma inline_depth(smart)
void fn_80152B90(s32 arg0, s32 arg1) {
    void fn_8015235C(s32, s32);
    void fn_80152800(s32);
    s32 pad[2];
    fn_80152800(arg1);
    fn_8015235C(arg0, arg1);
}

void fn_80152BD8(void *A, void *B, void *C) {
    extern f32 lbl_80201CF0;
    extern f32 lbl_80201CF4;
    extern void fn_80102FB0(void *, void *);
    f32 *a = A, *b = B, *c = C;
    f32 sp[12];
    f32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f23, f26, f27, f28, f30, f31;
    f32 r0, r1, r2, r3, r4, r5, r6, r7, r8, t0, t1, t2;
    f7 = a[6];
    f30 = a[1];
    f3 = a[4];
    f8 = f30 * f7;
    f27 = a[8];
    f1 = a[5];
    f10 = f3 * f30;
    f6 = a[0];
    f2 = a[2];
    f11 = f6 * f1;
    f4 = a[10];
    f5 = a[9];
    f0 = f2 * f3;
    f9 = f27 * f1;
    f23 = f6 * f5;
    f26 = ((((f4 * f11 + f27 * f8) + f5 * f0) - f2 * f9) - f4 * f10) - f7 * f23;
    if (lbl_80201CF0 != f26) {
        f12 = a[7];
        f28 = lbl_80201CF4 / f26;
        f13 = a[3];
        f31 = a[11];
        r0 = f28 * ((f1 * f4) - (f5 * f7));
        r1 = f28 * -((f30 * f4) - (f5 * f2));
        r2 = f28 * -((f3 * f4) - (f27 * f7));
        r3 = f28 * ((f6 * f4) - (f27 * f2));
        r4 = f28 * ((f3 * f5) - f9);
        r5 = f28 * -(f23 - (f27 * f30));
        r6 = f28 * -((f1 * f2) - f8);
        r7 = f28 * -((f6 * f7) - f0);
        r8 = f28 * (f11 - f10);
        t0 = -((r6 * f31) - ((-r0 * f13) - (r1 * f12)));
        t1 = -((r7 * f31) - ((-r2 * f13) - (r3 * f12)));
        t2 = -((r8 * f31) - ((-r4 * f13) - (r5 * f12)));
        if (a == c || b == c) {
            sp[0] = (r6 * b[8]) + ((r0 * b[0]) + (r1 * b[4]));
            sp[1] = (r6 * b[9]) + ((r0 * b[1]) + (r1 * b[5]));
            sp[2] = (r6 * b[10]) + ((r0 * b[2]) + (r1 * b[6]));
            sp[3] = t0 + ((r6 * b[11]) + ((r0 * b[3]) + (r1 * b[7])));
            sp[4] = (r7 * b[8]) + ((r2 * b[0]) + (r3 * b[4]));
            sp[5] = (r7 * b[9]) + ((r2 * b[1]) + (r3 * b[5]));
            sp[6] = (r7 * b[10]) + ((r2 * b[2]) + (r3 * b[6]));
            sp[7] = t1 + ((r7 * b[11]) + ((r2 * b[3]) + (r3 * b[7])));
            sp[8] = (r8 * b[8]) + ((r4 * b[0]) + (r5 * b[4]));
            sp[9] = (r8 * b[9]) + ((r4 * b[1]) + (r5 * b[5]));
            sp[10] = (r8 * b[10]) + ((r4 * b[2]) + (r5 * b[6]));
            sp[11] = t2 + ((r8 * b[11]) + ((r4 * b[3]) + (r5 * b[7])));
            fn_80102FB0(sp, c);
            return;
        }
        c[0] = (r6 * b[8]) + ((r0 * b[0]) + (r1 * b[4]));
        c[1] = (r6 * b[9]) + ((r0 * b[1]) + (r1 * b[5]));
        c[2] = (r6 * b[10]) + ((r0 * b[2]) + (r1 * b[6]));
        c[3] = t0 + ((r6 * b[11]) + ((r0 * b[3]) + (r1 * b[7])));
        c[4] = (r7 * b[8]) + ((r2 * b[0]) + (r3 * b[4]));
        c[5] = (r7 * b[9]) + ((r2 * b[1]) + (r3 * b[5]));
        c[6] = (r7 * b[10]) + ((r2 * b[2]) + (r3 * b[6]));
        c[7] = t1 + ((r7 * b[11]) + ((r2 * b[3]) + (r3 * b[7])));
        c[8] = (r8 * b[8]) + ((r4 * b[0]) + (r5 * b[4]));
        c[9] = (r8 * b[9]) + ((r4 * b[1]) + (r5 * b[5]));
        c[10] = (r8 * b[10]) + ((r4 * b[2]) + (r5 * b[6]));
        c[11] = t2 + ((r8 * b[11]) + ((r4 * b[3]) + (r5 * b[7])));
    }
}

void fn_80153014(s32 arg0, void *arg1) {
    extern f32 lbl_80201CF0;
    extern f32 lbl_80201CF4;
    f32 sp10[12];
    f32 *m = (f32 *)arg0;
    f32 *o = (f32 *)arg1;
    f32 det;
    f32 inv;

    det = m[10] * (m[0] * m[5]) + m[8] * (m[1] * m[6]) + m[9] * (m[2] * m[4])
        - m[2] * (m[8] * m[5]) - m[10] * (m[4] * m[1]) - m[6] * (m[0] * m[9]);
    if (lbl_80201CF0 != det) {
        if (m == o) {
            fn_80102FB0(arg0, (s32)sp10);
            m = sp10;
        }
        inv = lbl_80201CF4 / det;
        o[0] = inv * (m[5] * m[10] - m[9] * m[6]);
        o[4] = inv * -(m[1] * m[10] - m[9] * m[2]);
        o[8] = inv * (m[1] * m[6] - m[5] * m[2]);
        o[1] = inv * -(m[4] * m[10] - m[8] * m[6]);
        o[5] = inv * (m[0] * m[10] - m[8] * m[2]);
        o[9] = inv * -(m[0] * m[6] - m[4] * m[2]);
        o[2] = inv * (m[4] * m[9] - m[8] * m[5]);
        o[6] = inv * -(m[0] * m[9] - m[8] * m[1]);
        o[10] = inv * (m[0] * m[5] - m[4] * m[1]);
        o[11] = o[7] = o[3] = lbl_80201CF0;
    }
}

void fn_801531F0(f32 *m, f32 *out) {
    f32 fn_800F0344(f32);
    f32 lx, ly, lz;
    lx = sqrt_80143A90(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);
    if (!(lx < 0.0001f)) {
        ly = sqrt_80143A90(m[1] * m[1] + m[5] * m[5] + m[9] * m[9]);
        if (!(ly < 0.0001f)) {
            lz = sqrt_80143A90(m[2] * m[2] + m[6] * m[6] + m[10] * m[10]);
            if (!(lz < 0.0001f)) {
                out[1] = asin_801531F0(-m[8] / lx);
                if (fn_800F0344(out[1]) >= 0.0001f) {
                    out[0] = atan2_801531F0(m[9] / ly, m[10] / lz);
                    out[2] = atan2_801531F0(m[4], m[0]);
                } else {
                    out[0] = atan2_801531F0(m[1], m[5]);
                    out[2] = 0.0f;
                }
                return;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
}

void fn_801534EC(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0xC);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x1C);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
}

#pragma scheduling off
void fn_80153508(f32 *arg0, f32 *arg1) {
    extern void fn_80103B58(void *, void *, void *);
    extern void fn_80103B7C(void *, void *);
    extern void fn_80103B98(void *, void *);
    extern f32 fn_80103BF4(void *);
    extern f32 fn_80103C30(void *, void *);
    extern void fn_80103C50(void *, void *, void *);
    extern f64 lbl_80201D18;
    extern f64 lbl_80201D20;
    f32 e[3];
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 d[3];

    a[0] = arg0[0];
    a[1] = arg0[4];
    a[2] = arg0[8];
    arg1[0] = fn_80103BF4(a);
    fn_80103B98(a, a);
    b[0] = arg0[1];
    b[1] = arg0[5];
    b[2] = arg0[9];
    fn_80103C30(a, b);
    fn_80103B7C(a, d);
    fn_80103B58(b, d, b);
    arg1[1] = fn_80103BF4(b);
    fn_80103B98(b, b);
    c[0] = arg0[2];
    c[1] = arg0[6];
    c[2] = arg0[10];
    fn_80103C30(b, c);
    fn_80103B7C(b, d);
    fn_80103B58(c, d, c);
    fn_80103C30(a, c);
    fn_80103B7C(a, d);
    fn_80103B58(c, d, c);
    arg1[2] = fn_80103BF4(c);
    fn_80103B98(c, c);
    fn_80103C50(b, c, d);
    if (fn_80103C30(a, d) < lbl_80201D18) {
        f64 s = lbl_80201D20;
        arg1[0] = arg1[0] * s;
        arg1[1] = arg1[1] * s;
        arg1[2] = arg1[2] * s;
    }
}
#pragma scheduling reset
f32 fn_800F0344(f32);
f32 fn_800F04D8(f32);
extern f32 lbl_80201CF0;
void fn_801536A0(f32 *dst, f32 *ang) {
    f32 sx = fn_800F04D8(ang[0]);
    f32 cx = fn_800F0344(ang[0]);
    f32 sy = fn_800F04D8(ang[1]);
    f32 cy = fn_800F0344(ang[1]);
    f32 sz = fn_800F04D8(ang[2]);
    f32 cz = fn_800F0344(ang[2]);
    f32 t = sx * sy;
    f32 u = cx * sy;
    f32 zero;
    dst[0] = cy * cz;
    dst[4] = cy * sz;
    dst[8] = -sy;
    dst[1] = cz * t - cx * sz;
    dst[5] = sz * t + cx * cz;
    dst[9] = sx * cy;
    dst[2] = cz * u + sx * sz;
    dst[6] = sz * u - sx * cz;
    dst[10] = cx * cy;
    zero = lbl_80201CF0;
    dst[3] = zero;
    dst[7] = zero;
    dst[11] = zero;
}

void fn_801537B0(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    extern f32 fn_800F0344(f32);
    extern f32 fn_800F04D8(f32);
    extern f64 lbl_80201D28;
    f32 *m = arg0;
    f32 *s = arg1;
    f32 *rot = arg2;
    f32 *t = arg3;
    f32 *k = arg4;
    f32 sx, sy, sz, ax, ay, az, bx, by, bz;
    f32 c0, s0, c1, s1, c2, s2;

    c0 = fn_800F04D8(rot[0]);
    s0 = fn_800F0344(rot[0]);
    c1 = fn_800F04D8(rot[1]);
    s1 = fn_800F0344(rot[1]);
    c2 = fn_800F04D8(rot[2]);
    s2 = fn_800F0344(rot[2]);
    sx = s[0]; sy = s[1]; sz = s[2];
    ax = sx; ay = sy; az = sz;
    bx = ax; by = ay; bz = az;
    if (k != NULL) {
        f32 ix = lbl_80201D28 / k[0];
        f32 iy = lbl_80201D28 / k[1];
        f32 iz = lbl_80201D28 / k[2];
        by *= k[1] * ix;
        bz *= k[2] * ix;
        ax *= k[0] * iy;
        az *= k[2] * iy;
        sx *= k[0] * iz;
        sy *= k[1] * iz;
    }
    m[0] = s2 * (bx * s1);
    m[4] = c2 * (ax * s1);
    m[8] = -sx * c1;
    m[1] = by * ((s2 * (c0 * c1)) - (s0 * c2));
    m[5] = ay * ((c2 * (c0 * c1)) + (s0 * s2));
    m[9] = s1 * (sy * c0);
    m[2] = bz * ((s2 * (s0 * c1)) + (c0 * c2));
    m[6] = az * ((c2 * (s0 * c1)) - (c0 * s2));
    m[10] = s1 * (sz * s0);
    m[3] = t[0];
    m[7] = t[1];
    m[11] = t[2];
}

extern void fn_80103414(f32 m[3][4], f32 x, f32 y, f32 z);
extern void fn_80103448(f32 m[3][4], f32 x, f32 y, f32 z);
extern void fn_80103470(f32 m[3][4], void *q);
extern f64 lbl_80201D28;
void fn_8015399C(f32 *dst, f32 *scale, void *quat, f32 *trans, f32 *div) {
    f32 m[3][4];
    fn_80103448((void *)dst, scale[0], scale[1], scale[2]);
    if (div != 0) {
        fn_80103448(m, div[0], div[1], div[2]);
        fn_80102FE4(m, dst, dst);
    }
    fn_80103470(m, quat);
    fn_80102FE4(m, dst, dst);
    if (div != 0) {
        fn_80103448(m, lbl_80201D28 / div[0], lbl_80201D28 / div[1], lbl_80201D28 / div[2]);
        fn_80102FE4(m, dst, dst);
    }
    fn_80103414(m, trans[0], trans[1], trans[2]);
    fn_80102FE4(m, dst, dst);
}

void fn_80153AAC(f32 *a, f32 *b, f32 *c, f32 t) {
    c[0] = t * a[0] + b[0];
    c[5] = t * a[5] + b[5];
    c[1] = t * a[1] + b[1];
    c[2] = t * a[2] + b[2];
    c[3] = t * a[3] + b[3];
    *(c + 4) = t * *(a + 4) + b[4];
    c[7] = t * a[7] + b[7];
    c[6] = t * a[6] + b[6];
    *(c + 9) = t * a[9] + b[9];
    c[8] = t * a[8] + b[8];
    c[10] = t * a[10] + b[10];
    *(c + 11) = t * a[11] + b[11];
}

void *fn_80153B70(void) {
    void *fn_80154220(void *);
    extern char lbl_801FB320[];
    extern M2C_UNK lbl_801FF230;
    extern M2C_UNK lbl_801FF238;
    void *p = fn_80154220(lbl_801FB320);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF230, 0x325, &lbl_801FF238);
    }
    return p;
}

void fn_80153BBC(s32 arg0) {
    void fn_80154378(void *, s32);
    extern char lbl_801FB320[];
    if (arg0 != 0) {
        fn_80154378(lbl_801FB320, arg0);
    }
}

void *fn_80153BEC(void) {
    void *fn_80154220(void *);
    extern char lbl_801FB34C[];
    extern M2C_UNK lbl_801FF230;
    extern M2C_UNK lbl_801FF23C;
    void *p = fn_80154220(lbl_801FB34C);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF230, 0x344, &lbl_801FF23C);
    }
    return p;
}

void fn_80153C38(s32 arg0) {
    void fn_80154378(void *, s32);
    extern char lbl_801FB34C[];
    if (arg0 != 0) {
        fn_80154378(lbl_801FB34C, arg0);
    }
}

void *fn_80153C68(void) {
    extern char lbl_801FB320[];
    return lbl_801FB320;
}

void fn_80153C74(void) {
    extern char lbl_801FB320[];
    fn_801543A0(lbl_801FB320, 0xC, 4);
}

void *fn_80153CA4(void) {
    extern char lbl_801FB34C[];
    return lbl_801FB34C;
}

void fn_80153CB0(void) {
    extern char lbl_801FB34C[];
    void fn_801543A0(void *, int, int);
    fn_801543A0(lbl_801FB34C, 0x30, 4);
}

void fn_80153CE0(u8 *a, u8 *b, u8 *c) {
    c[0] = (u32)(a[0] * b[0]) / 255;
    c[1] = (u32)(a[1] * b[1]) / 255;
    c[2] = (u32)(a[2] * b[2]) / 255;
    c[3] = (u32)(a[3] * b[3]) / 255;
}

#pragma dont_inline on
s32 fn_80153D4C(u32 arg0) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (arg0 & (1 << i)) {
            count++;
        }
    }
    return count;
}
#pragma dont_inline reset

s32 fn_80153E0C(u32 arg0) {
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF240;
    extern M2C_UNK lbl_801FF248;
    switch (arg0) {
    case 0: return 0;
    case 1: return 3;
    case 2: return 6;
    case 3: return 9;
    case 4: return 12;
    case 5: return 15;
    case 6: return 18;
    case 7: return 21;
    case 8: return 24;
    case 9: return 27;
    }
    fn_801615F4(&lbl_801FF240, 0x84, &lbl_801FF248);
    return 0;
}

void fn_80153EAC(s32 arg0, s32 arg1) {
    extern s32 lbl_801A6D48[];
    lbl_801A6D48[1] = arg1;
    lbl_801A6D48[0] = arg1;
    lbl_801A6D48[3] = arg0;
    lbl_801A6D48[2] = arg0;
}

void fn_80153EC8(s32 *arg0, s32 *arg1) {
    extern s32 lbl_801A6D48[];
    if (arg0 != NULL) {
        *arg0 = lbl_801A6D48[2];
    }
    if (arg1 != NULL) {
        *arg1 = lbl_801A6D48[0];
    }
}

extern char *lbl_801FFF88;
extern u32 lbl_801A6D48[];
s32 fn_80153EF8(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * (*(s32 *)(n + 8) + *(s32 *)(n + 0xC));
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 fn_80153F2C(void) {
    if (lbl_801A6D48[0] != 0) {
        return lbl_801A6D48[3];
    }
    fn_8014F5EC();
    return fn_800F76DC();
}

s32 fn_80153F68(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 8);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 fn_80153F94(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 0xC);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

#pragma scheduling off
u32 fn_80153FC0(void *p, u32 count) {
    extern char lbl_801FF250;
    Pool3FC0 *pool = p;
    u32 *g = lbl_801A6D48;
    u32 bytes;
    char *blk;
    s32 i;
    u32 end, avail;
    if (pool == NULL) {
        fn_801615F4(&g[4], 0xED, &lbl_801FF250);
    }
    bytes = pool->size * count;
    if (g[0] != 0) {
        u32 *cur = &g[1];
        end = g[0] + g[2];
        blk = (char *)((g[1] + pool->align) & ~pool->align);
        if ((u32)blk > end) {
            return 0;
        }
        avail = end - (u32)blk;
        if (avail < bytes) {
            bytes = avail - (avail % pool->size);
        }
        count = bytes / pool->size;
        if (count == 0) {
            return 0;
        }
        *cur = (u32)blk + bytes;
        g[3] = end - *cur;
    } else {
        blk = (char *)fn_80157BD0(bytes);
        if (blk == NULL) {
            return 0;
        }
        g[3] = g[3] - bytes;
    }
    for (i = 0; i < count - 1; i++) {
        *(char **)(blk + pool->size * i) = blk + pool->size * (i + 1);
    }
    *(char **)(blk + pool->size * i) = pool->head;
    pool->head = blk;
    pool->free += count;
    return count;
}
#pragma scheduling reset
extern u32 fn_80153FC0(void *, u32);
void *fn_80154220(void *a0) {
    Pool80154220 *arg0 = a0;
    u32 *g = lbl_801A6D48;
    u32 *p;
    u32 v;
    if (arg0->limited && arg0->used >= arg0->cap) {
        return NULL;
    }
    if (arg0->gated) {
        if (arg0->limit == -1) {
            if (g[0] != 0) {
                v = g[3];
            } else {
                fn_8014F5EC();
                v = fn_800F76DC();
            }
            if (v <= arg0->thresh) {
                arg0->limit = arg0->used + arg0->free;
            }
        } else {
            if (g[0] != 0) {
                v = g[3];
            } else {
                fn_8014F5EC();
                v = fn_800F76DC();
            }
            if (v > arg0->thresh) {
                arg0->limit = -1;
            }
        }
        if (arg0->used >= arg0->limit) {
            return NULL;
        }
    }
    if (arg0->free == 0) {
        fn_80153FC0(arg0, 1);
        if (arg0->free == 0) {
            return NULL;
        }
    }
    p = arg0->head;
    arg0->head = (u32 *)*p;
    arg0->used++;
    arg0->free--;
    if (arg0->used > arg0->peak) {
        arg0->peak = arg0->used;
    }
    return p;
}

#pragma dont_inline on
void fn_80154378(void *a0, s32 a1) {
    PoolNode *arg0 = a0;
    PoolNode *arg1 = (PoolNode *)a1;
    *(PoolNode **)arg1 = arg0->unk4;
    arg0->unk4 = arg1;
    arg0->unkC = arg0->unkC + 1;
    arg0->unk8 = arg0->unk8 - 1;
}
#pragma dont_inline reset

void fn_801543A0(void *arg0, int arg1, int arg2) {
    extern char lbl_801A6D58[];
    extern char lbl_801FF250;
    extern char *lbl_801FFF88;
    extern void fn_801615F4(void *, int, void *);
    Pool *q;
    if (arg0 == 0) {
        fn_801615F4(lbl_801A6D58, 0x184, &lbl_801FF250);
    }
    if (arg0 != 0) {
        Pool **p = (Pool **)&lbl_801FFF88;
        Pool *n;
        while ((n = *p) != 0) {
            if ((void *)n == arg0) {
                *p = n->unk28;
            } else {
                p = &n->unk28;
            }
        }
    } else {
        lbl_801FFF88 = 0;
    }
    memset((s32)arg0, 0, 0x2C);
    q = arg0;
    q->unk14 = -1;
    q->unk18 = 0;
    q->unk1C = -1;
    q->unk24 = arg2 - 1;
    q->unk20 = (arg1 + q->unk24) & ~q->unk24;
    q->unk28 = (Pool *)lbl_801FFF88;
    lbl_801FFF88 = (char *)q;
}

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

#pragma auto_inline off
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

typedef void (*Cb8015498C)(void *, int, void *, void *);
typedef void (*Cb3_8015498C)(void *, int, void *);
void fn_8015498C(void *a0, void *a1, void *a2, void *arg3, s32 arg4) {
    f32 sp30[3];
    f32 sp24[3];
    f32 d1, d2;

    fn_80103C50(a0, a1, sp30);
    d1 = lbl_80201D38 / (lbl_80201D48 + fn_80103C30(a0, a0));
    fn_80103B7C(a0, a0, rsqrt_inl4(d1));
    d2 = lbl_80201D38 / (lbl_80201D48 + fn_80103C30(sp30, sp30));
    fn_80103B7C(sp30, sp30, rsqrt_inl4(d2));
    fn_80103C50(sp30, a0, a1);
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
extern f32 fn_80103C30(void *, void *);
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
        fn_80103B58(&sp2C, &sp20, &sp2C);
        if (fn_801547BC(arg0, 3, &sp38) != 0) {
            fn_80103B58(&sp38, &sp20, &sp38);
        } else {
            d = lbl_80201D38 - fn_80103C30(&sp2C, &sp38);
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
    extern void fn_80102FB0(u8 *, f32 *);
    extern f32 fn_80103BF4(f32 *);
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
        fn_80102FB0(obj + 0x44, m);
        for (i = 0; i < 3; i++) {
            f32 len, s;
            f32 *a = (f32 *)(arg1 + i * 4);
            v[0] = m[i];
            v[1] = m[i + 4];
            v[2] = m[i + 8];
            len = fn_80103BF4(v);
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
            case 0:
                if (*(f32 *)(dst + 0x1C) < n->val) { *(f32 *)(dst + 0x1C) = n->val; }
                break;
            case 1:
                if (*(f32 *)(dst + 0x1C) > n->val) { *(f32 *)(dst + 0x1C) = n->val; }
                break;
            case 2:
                if (*(f32 *)(dst + 0x20) < n->val) { *(f32 *)(dst + 0x20) = n->val; }
                break;
            case 3:
                if (*(f32 *)(dst + 0x20) > n->val) { *(f32 *)(dst + 0x20) = n->val; }
                break;
            case 4:
                if (*(f32 *)(dst + 0x24) < n->val) { *(f32 *)(dst + 0x24) = n->val; }
                break;
            case 5:
                if (*(f32 *)(dst + 0x24) > n->val) { *(f32 *)(dst + 0x24) = n->val; }
                break;
            case 6:
                if (*(f32 *)(dst + 0x38) < n->val) { *(f32 *)(dst + 0x38) = n->val; }
                break;
            case 7:
                if (*(f32 *)(dst + 0x38) > n->val) { *(f32 *)(dst + 0x38) = n->val; }
                break;
            case 8:
                if (*(f32 *)(dst + 0x3C) < n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 9:
                if (*(f32 *)(dst + 0x3C) > n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 10:
                if (*(f32 *)(dst + 0x3C) < n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 11:
                if (*(f32 *)(dst + 0x3C) > n->val) { *(f32 *)(dst + 0x3C) = n->val; }
                break;
            case 12:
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
typedef struct V655 { f32 x, y, z, w; } V655;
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

typedef struct V3_6480 { s32 a, b, c; } V3_6480;
void *fn_80155E18(void) {
    extern char lbl_801FB3D0[];
    return lbl_801FB3D0;
}

void fn_80155E24(void) {
    extern char lbl_801FB3D0[];
    fn_801543A0(lbl_801FB3D0, 0xC, 4);
}

extern char lbl_801FB3FC[];
extern M2C_UNK lbl_801FF288;
extern M2C_UNK lbl_801FF290;
extern char lbl_801A6D68[];
void fn_80155E54(void) {
    memset(lbl_801FB3FC, 0, 0x194);
}

void fn_80155E84(N155 **tab, unsigned key, int val) {
    extern char lbl_801FB3D0[];
    N155 *n;
    N155 **slot;
    N155 *nn;
    s32 pad[4];
    if (tab == NULL) {
        tab = (N155 **)lbl_801FB3FC;
    }
    slot = &tab[key % 0x65];
    for (n = *slot; n != NULL; n = n->next) {
        if (n->key == key) break;
    }
    if (n != NULL) {
        n->key = key;
        n->val = val;
        return;
    }
    nn = (N155 *)fn_80154220(lbl_801FB3D0);
    if (nn == NULL) {
        fn_801615F4(&lbl_801FF288, 0x43, &lbl_801FF290);
    }
    memset(nn, 0, 0xC);
    nn->key = key;
    nn->val = val;
    nn->next = *slot;
    *slot = nn;
}

void fn_80155F80(int tabi, void *keyp) {
    extern char lbl_801FB3D0[];
    N155 **tab = (N155 **)tabi;
    unsigned key = (unsigned)keyp;
    N155 **slot;
    N155 *n;
    N155 *prev;
    if (tab == NULL) {
        tab = (N155 **)lbl_801FB3FC;
    }
    slot = &tab[key % 0x65];
    n = *slot;
    prev = NULL;
    while (n != NULL) {
        if (n->key == key) {
            if (prev != NULL) {
                prev->next = n->next;
            } else {
                *slot = n->next;
            }
            fn_80154378(lbl_801FB3D0, (s32)n);
            return;
        }
        prev = n;
        n = n->next;
    }
}

void *fn_80156030(int tabi, void *keyp, int found_) {
    N155 **tab = (N155 **)tabi;
    unsigned key = (unsigned)keyp;
    s32 *found = (s32 *)found_;
    N155 *n;
    if (tab == NULL) {
        tab = (N155 **)lbl_801FB3FC;
    }
    n = tab[key % 0x65];
    while (n != NULL) {
        if (n->key == key) {
            if (found != NULL) {
                *found = 1;
            }
            return (void *)n->val;
        }
        n = n->next;
    }
    if (found != NULL) {
        *found = 0;
    }
    return 0;
}

void fn_801546C0(void *, f32);
void fn_801560B8(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        fn_8013F570(M2C_FIELD(arg0, void **, 0x18), farg0);
        fn_801546C0(M2C_FIELD(arg0, void **, 0x1C), farg0);
    }
}

void fn_80156108(u32 *arg0, s32 *arg1) {
    u32 fn_8013F7BC(s32);
    void fn_8013F8EC();
    void fn_8015472C(s32, s32);
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0[6] != 0) {
            fn_8013F8EC(arg0[6]);
        }
        arg0[6] = fn_8013F7BC(arg1[0]);
        fn_8015472C(arg0[7], arg1[1]);
    }
}

void fn_80156170(F170A *arg0, s32 arg1, f32 *arg2) {
    extern void fn_80152B90(void *, u32, f32);
    extern void fn_80156480(void *, void *);
    extern void fn_801564C8(void *, f32);
    extern void fn_8015659C(void *, f32);
    extern void fn_80156670(void *, f32);
    extern char lbl_801A6F14[];
    extern char lbl_801A6F20[];
    extern char lbl_801FF298;
    extern char lbl_801FF2A0;
    extern f64 lbl_80201D60;
    extern f32 lbl_80201D68;
    extern f64 lbl_80201D70;
    extern f32 lbl_80201D78;
    u8 sp14[0xC];
    F170C *temp;
    f32 *val = arg2;
    F170A *self = arg0;

    if (self != NULL) {
        switch (arg1) {
        case 4:
            if (*val < lbl_80201D60) {
                *val = lbl_80201D68;
            }
            if (lbl_80201D70 < *val) {
                *val = lbl_80201D78;
            }
            if (self->f18 == NULL) {
                fn_801615F4(&lbl_801FF298, 0x98, lbl_801A6F14);
            }
            temp = self->f18->f18;
            if (temp == NULL) {
                fn_801615F4(&lbl_801FF298, 0x9A, &lbl_801FF2A0);
            }
            if (temp->f18 == 0) {
                fn_801615F4(&lbl_801FF298, 0x9B, lbl_801A6F20);
            }
            fn_80152B90(sp14, temp->f18, *val);
            fn_80156480(self, sp14);
            self->f8 |= 1;
            break;
        case 5:
            fn_801564C8(self, *val);
            break;
        case 6:
            fn_8015659C(self, *val);
            break;
        case 7:
            fn_80156670(self, *val);
            break;
        }
    }
}

void fn_801562C0(void *arg0) {
    M2C_UNK fn_801545D4(s32);
    if (arg0 != NULL) {
        fn_8013F5B0(M2C_FIELD(arg0, s32 *, 0x18), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x40));
        fn_801545D4(M2C_FIELD(arg0, s32 *, 0x1C));
    }
}

void fn_80155530(u32);
void fn_801552C8(u32, s32);
extern void fn_80156480(void *, s32);
s32 fn_80156308(Dst80156308 *arg0, Src80156308 *arg1) {
    fn_80156480(arg0, (s32)arg1->a);
    if (arg0->unk1C != 0) {
        fn_80155530(arg0->unk1C);
    }
    arg0->unk1C = fn_801553E8(arg1->unk10);
    fn_801552C8(arg0->unk1C, arg1->unk10);
    return 0;
}

void fn_80156370(Dst80156308 *arg0, Src80156308 *arg1) {
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    fn_80156480(arg0, (s32)arg1->a);
    if (arg0->unk1C != 0) {
        fn_80155530(arg0->unk1C);
    }
    arg0->unk1C = fn_801553E8(arg1->unk10);
    fn_801552C8(arg0->unk1C, arg1->unk10);
}

void **fn_801563E8(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_80156CE8();
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF298;
    extern char lbl_801FF2A4;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_80156CE8();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF298, 0x104, &lbl_801FF2A4);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x3C / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void fn_80156480(void *arg0, s32 arg1_) {
    V3_6480 *arg1 = (V3_6480 *)arg1_;
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    *(V3_6480 *)((char *)arg0 + 0xC) = *arg1;
    M2C_FIELD(arg0, u32 *, 8) |= 2;
    M2C_FIELD(arg0, u32 *, 8) &= ~1;
}

extern char lbl_801FF2AC, lbl_801FF2B4;
typedef V3_6480 V3_6744;
extern void fn_8014D598(void *);
extern void fn_80103888(void *, void *, void *);
void fn_801564C8(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        h->val = farg0;
        h->flags |= 2;
    }
}

void fn_8015659C(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) = farg0;
        h->flags |= 2;
    }
}

void fn_80156670(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) = farg0;
        h->flags |= 2;
    }
}

void fn_80156744(Hd *h, V3_6744 *out) {
    Nd *o;
    if (h == NULL || out == NULL) {
        return;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            fn_80103888((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    *out = *(V3_6744 *)((char *)h + 0xC);
}

f32 fn_8015682C(Hd *h) {
    Nd *o;
    extern f32 lbl_80201D7C;
    if (h == NULL) {
        return lbl_80201D7C;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            fn_80103888((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return h->val;
}

f32 fn_801568F0(Hd *h) {
    Nd *o;
    extern f32 lbl_80201D7C;
    if (h == NULL) {
        return lbl_80201D7C;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            fn_80103888((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x10);
}

f32 fn_801569B4(Hd *h) {
    Nd *o;
    extern f32 lbl_80201D7C;
    if (h == NULL) {
        return lbl_80201D7C;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            fn_80103888((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x14);
}

void fn_80156A78(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0xC) += farg0;
    }
}

void fn_80156B48(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) += farg0;
    }
}

void fn_80156C18(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                fn_80103888((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) += farg0;
    }
}

s32 fn_80156CE8(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6ED0[];
    extern M2C_UNK lbl_801FF298;
    extern M2C_UNK lbl_801FF2A4;
    extern char *lbl_801FFF98;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF98 ? lbl_801FFF98 : lbl_801A6ED0);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF298, 0x257, &lbl_801FF2A4);
    }
    return (s32)var_r31;
}

void fn_80156D44(void *self) {
    extern char lbl_801A6ED0[];
    extern void fn_80155530(void *);
    fn_80155530(*(void **)((char *)self + 0x1C));
    fn_8013F8EC(*(void **)((char *)self + 0x18));
    (*(void (**)(void *))(*(char **)(lbl_801A6ED0 + 0x14) + 0x30))(self);
}

extern char lbl_801A6ED0[];
extern u32 lbl_801FFF98;
void fn_80156D98(u32 self);
void fn_80156D98(u32 self) {
    if (self == lbl_801FFF98) {
        lbl_801FFF98 = 0;
    }
    (*(void (**)(u32))(*(char **)(lbl_801A6ED0 + 0x14) + 0x38))(self);
}

void fn_80156DE0(void) {
    extern char lbl_801A6ED0[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_80156D44(void *);
    void fn_80156D98(void *);
    void fn_80156308(void *);
    void fn_80156170(void *);
    fn_8015A960(lbl_801A6ED0, lbl_801A71B0, lbl_801A6ED0 + 0x84, lbl_801A6ED0 + 0x9C, 0x44, 0x20);
    *(void **)(lbl_801A6ED0 + 0x30) = fn_80156D44;
    *(void **)(lbl_801A6ED0 + 0x38) = fn_80156D98;
    *(void **)(lbl_801A6ED0 + 0x3C) = fn_80156308;
    *(void **)(lbl_801A6ED0 + 0x40) = fn_80156170;
}

void fn_80156E5C(u8 *o) {
    extern s32 lbl_80201D80;
    extern f32 lbl_80201D84;
    extern f32 lbl_80201D88;
    extern f32 lbl_80201D8C;
    extern f32 lbl_80201D90;
    extern f32 lbl_80201D94;
    extern char lbl_801A6FF4[];
    extern char lbl_801FF2C0;
    extern void fn_8011CDF4(s32, void *, f32, f32, f32, f32);
    extern void fn_8011CFA4(void *, u16, void *);
    extern void fn_8011D16C(u8, u16, void *);
    extern void fn_8011DB5C(f32 *);
    extern void fn_8011DEDC(f32 *);
    extern void fn_8016164C(void *, s32, void *);
    extern s32 fn_80157338(void *);
    u8 sp88[0x18];
    f32 sp70[4];
    f32 sp30[16];
    s32 spC;
    f32 sp14[7];
    s32 sp10;
    s32 *pC;
    u8 *c;
    s32 g;
    s32 flags;
    s32 a;
    s32 b;
    void *m;
    f32 f0;

    if (o == NULL) {
        sp10 = lbl_80201D80;
        fn_8011CDF4(0, &sp10, lbl_80201D84, lbl_80201D84, lbl_80201D84, lbl_80201D84);
        return;
    }
    g = fn_80145108();
    if (g == 0) {
        fn_8016164C(&lbl_801FF2C0, 0x4F, lbl_801A6FF4);
    }
    pC = &spC;
    spC = *(s32 *)(o + 0x18);
    f0 = fn_80144EFC((void *)g);
    fn_8011CDF4(*(s32 *)(o + 8), pC, *(f32 *)(o + 0x10), *(f32 *)(o + 0x14), fn_80144ED4((void *)g), f0);
    c = o != NULL ? *(u8 **)(o + (s32)0xC) : NULL;
    flags = fn_80157338(c);
    if (c != NULL && (flags & 7)) {
        fn_8011DEDC(sp70);
        if (flags & 1) {
            s32 v = c == NULL ? -1 : *(s16 *)(c + 0xC);
            a = (s32)(sp70[0] + sp70[1] * (f32)(v + 0x140) / lbl_80201D88);
        } else {
            a = (s32)(sp70[1] * lbl_80201D8C + sp70[0]);
        }
        if (flags & 2) {
            b = c == NULL ? -1 : *(u16 *)(c + 0xE);
        } else {
            b = sp70[1];
        }
        if (flags & 4) {
            m = c == NULL ? NULL : c + 0x10;
        } else {
            m = sp30;
            memset(m, 0, 0x40);
            fn_8011DB5C(sp14);
            if ((s32)*(sp14 + 0) != 0) {
                sp30[0] = sp14[1];
                sp30[3] = sp14[2];
                sp30[5] = sp14[3];
                sp30[10] = sp14[5];
                sp30[7] = sp14[4];
                sp30[11] = sp14[6];
                sp30[15] = lbl_80201D94;
            } else {
                sp30[0] = sp14[1];
                sp30[2] = sp14[2];
                sp30[5] = sp14[3];
                sp30[6] = sp14[4];
                sp30[10] = sp14[5];
                sp30[11] = sp14[6];
                sp30[14] = lbl_80201D90;
            }
        }
        fn_8011CFA4(sp88, b, m);
        fn_8011D16C(1, a, sp88);
        return;
    }
    fn_8011D16C(0, 0, NULL);
}

void *fn_8015711C(void *arg0) {
    extern char lbl_801A6F78[];
    extern char lbl_801FF2C0;
    extern char lbl_801FF2C8;
    extern void *fn_8015B08C();
    extern void *fn_8015723C(void *);
    extern void fn_801571B0(void *, void *);
    s32 pad[2];
    void *p = fn_8015B08C(lbl_801A6F78);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF2C0, 0x98, &lbl_801FF2C8);
    }
    if (p == NULL) {
        fn_801615F4(&lbl_801FF2C0, 0xA5, &lbl_801FF2C8);
    }
    fn_801571B0(p, arg0);
    if (*(void **)((u8 *)arg0 + 4) != NULL) {
        *(void **)((u8 *)p + 0xC) = fn_8015723C(*(void **)((u8 *)arg0 + 4));
    }
    return p;
}

void fn_801571B0(void *a, void *b) {
    extern void fn_8011DEDC(void *);
    u8 *d = a;
    u8 *s = b;
    u8 tmp[0x10];
    if (d != NULL) {
        if (s != NULL) {
            *(u32 *)(d + 8) = *(u32 *)s;
            *(f32 *)(d + 0x10) = *(f32 *)(s + 8);
            *(f32 *)(d + 0x14) = *(f32 *)(s + 0xC);
            *(u32 *)(d + 0x18) = *(u32 *)(s + 0x10);
        } else {
            fn_8011DEDC(tmp);
            *(u32 *)(d + 8) = 2;
            *(f32 *)(d + 0x10) = *(f32 *)(tmp + 0x10);
            *(f32 *)(d + 0x14) = *(f32 *)(tmp + 0x14);
            d[0x18] = 0xFF;
            d[0x19] = 0xFF;
            d[0x1A] = 0xFF;
            d[0x1B] = 0xFF;
        }
    }
}

void *fn_8015723C(void *arg0) {
    extern u8 lbl_801A6FB8[];
    extern char lbl_801FF2C0;
    extern char lbl_801FF2CC;
    s32 pad[2];
    void *p = (void *)fn_8015B08C(lbl_801A6FB8);
    if (p == NULL) {
        fn_801615F4(&lbl_801FF2C0, 0xE2, &lbl_801FF2CC);
    }
    if (p == NULL) {
        fn_801615F4(&lbl_801FF2C0, 0xF2, &lbl_801FF2CC);
    }
    fn_801572BC(p, arg0);
    return p;
}

void fn_801572BC(u8 *a, u8 *b) {
    if (a != NULL) {
        if (b != NULL) {
            *(s32 *)(a + 8) = *(s32 *)b;
            *(u16 *)(a + 0xE) = *(u16 *)(b + 6);
            *(s16 *)(a + 0xC) = *(s16 *)(b + 4);
            memcpy(a + 0x10, b + 8, 0x40);
        } else {
            *(s32 *)(a + 8) = 0;
            *(u16 *)(a + 0xE) = 0;
            *(s16 *)(a + 0xC) = 0;
            memset(a + 0x10, 0, 0x40);
        }
    }
}

s32 fn_80157338(void *arg0) {
    if (arg0 != NULL) {
        return M2C_FIELD(arg0, s32 *, 8);
    }
    return 0;
}

void fn_80157350(u8 *p, u32 id, f32 *v) {
    extern f32 lbl_80201DA0;
    if (p != NULL) {
        switch (id) {
        case 0:
            *(f32 *)(p + 0x10) = *v;
            break;
        case 1:
            *(f32 *)(p + 0x14) = *v;
            break;
        case 2:
            p[0x18] = (s32)(lbl_80201DA0 * *v);
            break;
        case 3:
            p[0x19] = (s32)(lbl_80201DA0 * *v);
            break;
        case 4:
            p[0x1A] = (s32)(lbl_80201DA0 * *v);
            break;
        case 5:
            p[0x1B] = (s32)(lbl_80201DA0 * *v);
            break;
        case 6: {
            s32 x = (s32)*v;
            u8 *q = p != NULL ? *(u8 **)(p + 0xC) : NULL;
            if (q != NULL) {
                if (x <= -0x140) {
                    *(s16 *)(q + 0xC) = -0x140;
                } else if (x >= 0x140) {
                    *(s16 *)(q + 0xC) = 0x140;
                } else {
                    *(s16 *)(q + 0xC) = x;
                }
            }
            break;
        }
        case 7: {
            s32 y = (s32)*v;
            u8 *q = p != NULL ? *(u8 **)(p + 0xC) : NULL;
            if (q != NULL) {
                if (y <= 0) {
                    *(s16 *)(q + 0xE) = 0;
                } else if (y >= 0x280) {
                    *(s16 *)(q + 0xE) = 0x280;
                } else {
                    *(u16 *)(q + 0xE) = y;
                }
            }
            break;
        }
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        case 15: case 16: case 17: case 18: case 19: case 20: case 21:
            break;
        }
    }
}

static int fn_801574D4_dec(u16 *r) {
    int v = (*r == 0xFFFF);
    if (v != 0) {
    } else {
        v = ((*r)-- == 0);
    }
    return v;
}

static void fn_801574D4_rel(void *o) {
    if (o != NULL) {
        if (fn_801574D4_dec((u16 *)((char *)o + 4)) != 0 && o != NULL) {
            (*(void (**)(void *))(*(char **)o + 0x30))(o);
            (*(void (**)(void *))(*(char **)o + 0x34))(o);
        }
    }
}

#pragma peephole off
void fn_801574D4(void *arg0) {
    M2C_UNK fn_8013F8EC(s32);
    extern char lbl_801A6F78[];
    void *self = arg0;
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r30;

    if ((temp_r30 = M2C_FIELD(self, void **, 0xC)) != NULL) {
        temp_r4 = M2C_FIELD(temp_r30, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(temp_r30, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (temp_r30 != NULL)) {
            temp_r4_2 = M2C_FIELD(temp_r30, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(temp_r30, temp_r4_2);
            temp_r4_3 = M2C_FIELD(temp_r30, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(temp_r30, temp_r4_3);
        }
    }
    fn_8013F8EC(M2C_FIELD(self, s32 *, 0x1C));
    M2C_FIELD(M2C_FIELD(lbl_801A6F78, void **, 0x14), M2C_UNK (**)(void *, void *), 0x30)(self, M2C_FIELD(lbl_801A6F78, void **, 0x14));
}
#pragma peephole reset
void fn_801575A8(void) {
    extern char lbl_801A6F78[];
    extern char lbl_801A71B0[];
    extern char lbl_801FF2D0[4];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_80157350(void *);
    fn_8015A960(lbl_801A6F78, lbl_801A71B0, lbl_801A6F78 + 0xF4, lbl_801FF2D0, 0x40, 0x20);
    *(void **)(lbl_801A6F78 + 0x30) = fn_801574D4;
    *(void **)(lbl_801A6F78 + 0x3C) = fn_80157350;
}

void fn_8015760C(void) {
    extern char lbl_801A6F78[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    fn_8015A960(lbl_801A6F78 + 0x40, lbl_801A71B0, lbl_801A6F78 + 0xF4, lbl_801A6F78 + 0x10C, 0x3C, 0x54);
}

void fn_80157650(void) {
    struct B90 { char b[0x90]; };
    extern struct B90 lbl_801A7090[];
    struct B90 *p = lbl_801A7090;
    *p = *(struct B90 *)((char *)p + 0x88 + 8);
    memset((char *)p + 0x90, 0, 0x90);
}

void fn_801576A8(void) {
    extern long long OSGetTime();
    extern long long lbl_801FFFA0;
    lbl_801FFFA0 = OSGetTime();
}

void fn_801576D0(void) {
    extern long long OSGetTime();
    extern float fn_800EC580(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)lbl_801A7120 = fn_800EC580(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void fn_80157744(void) {
    extern long long OSGetTime();
    extern float fn_800EC580(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)(lbl_801A7120 + 4) = fn_800EC580(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void fn_801577BC(void) {
    extern long long OSGetTime();
    extern float fn_800EC580(long long);
    extern char lbl_801A7120[];
    extern long long lbl_801FFFA0;
    long long t = OSGetTime();
    *(float *)(lbl_801A7120 + 8) = fn_800EC580(t - lbl_801FFFA0) / (float)((*(unsigned int *)0x800000F8 / 4) / 60);
}

void fn_80157834(int arg0) {
    extern char lbl_801A7120[];
    extern char lbl_801FF2D8;
    extern char lbl_801FF2E0;
    if (arg0 >= 0x20) {
        fn_801615F4(&lbl_801FF2D8, 0xA4, &lbl_801FF2E0);
    }
    ((int *)(lbl_801A7120 + 0x10))[arg0]++;
}

void fn_80157890(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FB5BC[];
    void fn_801543A0(void *, int, int);
    fn_801543A0(lbl_801FB590, 8, 4);
    fn_801543A0(lbl_801FB5BC, 0xC, 4);
}

void *fn_801578D4(void) {
    extern char lbl_801FB590[];
    return lbl_801FB590;
}

void *fn_801578E0(void) {
    extern char lbl_801FB5BC[];
    return lbl_801FB5BC;
}

void *fn_801578EC(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    void *p = (void *)fn_80154220(lbl_801FB590);
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    return p;
}

#pragma dont_inline on
int fn_80157948(void *arg0, int arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    int *p = (int *)fn_80154220(lbl_801FB590);
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = arg1;
    return fn_80157A50(p ? arg0 : arg0, p);
}

s32 *fn_80157AC0(s32 arg0, s32 *arg1);
ListNode80164 *fn_801579CC(ListNode80164 *arg0, void *arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    s32 *p = (s32 *)fn_80154220(lbl_801FB590);
    s32 *q;
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = (s32)arg1;
    q = p;
    return (ListNode80164 *)fn_80157AC0((s32)arg0, q);
}
#pragma scheduling reset
int fn_80157A50(int *arg0, int *arg1) {
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F8;
    if (arg1 == 0) {
        fn_801615F4(&lbl_801FF2E8, 0xB3, &lbl_801FF2F8);
    }
    if (arg0 != 0) {
        *arg1 = *arg0;
        *arg0 = (int)arg1;
        return (int)arg0;
    }
    *arg1 = 0;
    return (int)arg1;
}

s32 *fn_80157AC0(s32 arg0, s32 *arg1) {
    extern M2C_UNK lbl_801FF2E8;
    extern M2C_UNK lbl_801FF300;
    if (arg1 == NULL) {
        fn_801615F4(&lbl_801FF2E8, 0xCA, &lbl_801FF300);
    }
    *arg1 = arg0;
    return arg1;
}

#pragma dont_inline on
s32 fn_80157B10(s32 *arg0) {
    extern char lbl_801FB590[];
    void fn_80154378(void *, s32);
    s32 v;
    if (arg0 != NULL) {
        v = *arg0;
        fn_80154378(lbl_801FB590, (s32)arg0);
        return v;
    }
    return 0;
}

void fn_80157B58(void) {
    extern char lbl_801A71B0[];
    extern char lbl_801A71EC[];
    extern char lbl_801A7620[];
    extern char lbl_801FF308[4];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    fn_8015A960(lbl_801A71B0, lbl_801A7620, lbl_801A71EC, lbl_801FF308, 0x3C, 8);
}

#pragma dont_inline on
void fn_80157B9C(void *arg0) {
    fn_800F7574(fn_8014F5EC(), arg0);
}
#pragma dont_inline reset

s32 fn_80157BD0(s32 arg0) {
    extern char lbl_801A7208[];
    extern char lbl_801FF310;
    s32 temp_r3;

    if (arg0 <= 0) {
        return 0;
    }
    temp_r3 = fn_800F7478(fn_8014F5EC(), arg0);
    if (temp_r3 == 0) {
        fn_801615F4(lbl_801A7208, 0x34, &lbl_801FF310);
    }
    return temp_r3;
}

void *fn_80157C30(void) {
    extern char lbl_801FB5E8[];
    return lbl_801FB5E8;
}

void fn_80157C3C(void) {
    extern char lbl_801FB5E8[];
    fn_801543A0(lbl_801FB5E8, 0x28, 4);
}

void *fn_80157C6C(void) {
    extern char lbl_801FB5E8[];
    extern f32 lbl_80201DB0;
    extern f32 lbl_80201DB4;
    extern f32 lbl_80201DB8;
    extern f32 lbl_80201DBC;
    void *fn_80154220(void *);
    void *fn_8013C444(void);
    void *fn_8013C5B0(int);
    char *p = fn_80154220(lbl_801FB5E8);
    char *q;
    f32 z;
    f32 a, b;
    s32 pad[2];
    memset(p, 0, 0x28);
    *(void **)(p + 4) = (void *)fn_80145110();
    q = fn_8013C444();
    *(int *)(q + 0x10) = 0;
    *(int *)(q + 0x40) = 0;
    *(int *)(q + 0x44) = 0;
    *(int *)(q + 0x4C) = (0x540000 + 0x103);
    *(void **)(q + 0x58) = fn_8013C5B0((0x540000 + 0x103) - 0x103);
    *(void **)(p + 8) = q;
    z = lbl_80201DB0;
    *(f32 *)(p + 0xC) = z;
    *(f32 *)(p + 0x10) = lbl_80201DB4;
    *(f32 *)(p + 0x14) = z;
    *(f32 *)(p + 0x18) = z;
    *(u8 *)(p + 0x20) = 0;
    *(int *)(*(char **)(*(char **)(p + 8) + 0x58) + 8) = 0;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 4) = 0x100;
    *(s16 *)(*(char **)(*(char **)(p + 8) + 0x58) + 6) = 0x100;
    a = lbl_80201DB8;
    b = lbl_80201DBC;
    fn_80145030(*(void **)(p + 4), a, b, a, b);
    fn_80144F5C(*(void **)(p + 4), 0, 0x100, 0, 0x100);
    return p;
}

void fn_80157D6C(void *arg0) {
    extern void fn_8013C4A0(void *);
    extern void fn_8013C608(u32 *);
    extern void fn_8013F2B8(void *);
    extern void fn_80154378(char *, void *);
    extern void fn_80157B9C(u32);
    extern void fn_80158628(void *, int);
    extern char lbl_801FB5E8[];
    u8 *self = arg0;
    u32 *q;
    void **o;
    if (self != NULL) {
        if ((o = *(void ***)(self + 4)) != NULL) {
            int v;
            u16 c = ((u16 *)o)[2];
            v = (u16)0xFFFF == c;
            switch (v) {
            case 0:
                ((u16 *)o)[2] = c - 1;
                v = c == 0;
                break;
            default:
                break;
            }
            if (v != 0 && o != NULL) {
                (*(void (**)(void *))((u8 *)*o + 0x30))(o);
                (*(void (**)(void *))((u8 *)*o + 0x34))(o);
            }
        }
        fn_80158628(self, 0);
        if (*(s32 *)(self + 0x1C) != 0) {
            fn_8013F2B8(*(void **)(self + 8));
        }
        q = *(u32 **)(*(u8 **)(self + 8) + 0x58);
        if (*q != 0) {
            fn_80157B9C(*q);
        }
        o = *(void ***)(self + 8);
        fn_8013C608(*(u32 **)((u8 *)o + 0x58));
        fn_8013C4A0(o);
        fn_80154378(lbl_801FB5E8, self);
    }
}

void fn_80157E7C(void *arg0) {
    extern char lbl_801FF318;
    u8 *t;
    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0xF5, &lbl_801FF318);
    }
    t = *(u8 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    fn_80119A54(0, 0, *(u16 *)(t + 4), *(u16 *)(t + 6));
    fn_80119B58(*(u16 *)(t + 4), *(u16 *)(t + 6), 0x20, 0);
}

extern s32 fn_8011AD30(u16, u16, s32, s32, s32);
extern void fn_80144F5C(void *, short, short, short, short);
extern void fn_80145030(void *, f32, f32, f32, f32);
void fn_80157EEC(void *arg0, u16 w, u16 h) {
    extern char lbl_801FF318;
    extern f32 lbl_80201DB8;
    struct S157EEC { u32 f0; u16 w; u16 h; } *t;
    u8 *file = lbl_801A7218;
    s32 r;
    if (arg0 == NULL) {
        fn_801615F4(file, 0x115, &lbl_801FF318);
    }
    if (w == 0) {
        fn_801615F4(file, 0x116, file + 0xC);
    }
    if (h == 0) {
        fn_801615F4(file, 0x117, file + 0x18);
    }
    t = *(struct S157EEC **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    if (t->f0 == 0 || t->w != w || t->h != h) {
        if (t->f0 != 0) {
            fn_80157B9C((void *)t->f0);
        }
        r = fn_8011AD30(w, h, 0, 0, 0);
        if (r == 0) {
            fn_801615F4(file, 0x122, file + 0x24);
        }
        t->f0 = fn_80157BD0(r);
        t->w = w;
        t->h = h;
        fn_80145030(*(void **)((u8 *)arg0 + 4), lbl_80201DB8, (f32)w, lbl_80201DB8, (f32)h);
        fn_80144F5C(*(void **)((u8 *)arg0 + 4), 0, w, 0, h);
    }
}

void fn_80158048(void *arg0) {
    extern char lbl_801A6CF0[];
    struct S7120 { s32 a; s32 b; s32 c; s32 d; };
    extern struct S7120 lbl_801A7120;
    extern f32 lbl_80201DC8, lbl_80201DCC;
    extern void fn_801472A8(void);
    extern void fn_80118498(s32, s32);
    extern void fn_801189AC(s32, s32, s32, s32, s32);
    extern void fn_8013CD54(s32);
    extern f32 fn_80144D00(void *);
    extern f32 fn_80144D98(void *);
    extern f32 fn_80144E38(void *);
    extern f32 fn_80144ED4(void *);
    extern void fn_80119668(int, int, int);
    void *obj = *(void **)((u8 *)arg0 + 4);
    f32 a, b, c, d, e;
    fn_8011DC60((s32)lbl_801A6CF0, 0);
    lbl_801A7120.d++;
    fn_8011DCDC(0);
    fn_801472A8();
    fn_80118498(9, 1);
    fn_801189AC(0, 9, 1, 4, 0);
    fn_8013CD54(2);
    a = fn_80144C6C(obj);
    b = fn_80144D00(obj);
    c = fn_80144D98(obj);
    d = fn_80144E38(obj);
    e = fn_80144ED4(obj);
    a = a * lbl_80201DC8;
    b = b * lbl_80201DC8;
    c = c * lbl_80201DC8;
    d = d * lbl_80201DC8;
    e = e * lbl_80201DCC;
    fn_80119668(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = a;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = d;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
    *(volatile f32 *)0xCC008000 = c;
    *(volatile f32 *)0xCC008000 = b;
    *(volatile f32 *)0xCC008000 = e;
}

#pragma push
#pragma peephole off
u32 fn_8015818C(S8015818C *arg0) {
    extern char lbl_801FF318;
    extern u32 fn_801434BC(u32);
    extern void fn_8013D768(void);
    extern void fn_8013D8D0(void *);
    extern void fn_8013D738(void);
    extern void fn_8013C9F4(int, void *);
    extern void fn_8013D68C(void *);
    extern void fn_8011DF28(int, int, int, int);
    extern void fn_8014B3A4(u32, int, int, int);
    extern u32 fn_8014366C(void);
    u8 *file = lbl_801A7218;
    u8 *r1, *r2, *r3;
    S8015818C_Rect *t;
    S8015818C_Node *n;
    u32 ret;
    if (arg0 == NULL) {
        fn_801615F4(file, 0x167, &lbl_801FF318);
    }
    if (arg0->f4 == 0) {
        fn_801615F4(file, 0x168, file + 0xE0);
    }
    if (arg0->f8 == 0) {
        fn_801615F4(file, 0x169, file + 0xF0);
    }
    if (arg0->f8->f58 == 0) {
        fn_801615F4(file, 0x16A, file + 0x100);
    }
    ret = arg0->f4;
    t = arg0->f8->f58;
    if (arg0->list != 0) {
        fn_801434BC(ret);
        fn_8013D768();
        fn_8013D8D0(file + 0x60);
        fn_8013D738();
        fn_8013C9F4(0, file + 0xD4);
        r1 = file + 0x40;
        r2 = file + 0x41;
        r3 = file + 0x42;
        *r1 = 0xFF;
        *r2 = 0xFF;
        *r3 = 0xFF;
        fn_8013D68C(file + 0x30);
        fn_8011DF28(0, 0, t->w, t->h);
        fn_80158048(arg0);
        *r1 = arg0->f20;
        *r2 = arg0->f20;
        *r3 = arg0->f20;
        fn_8013D68C(file + 0x30);
        fn_8011DF28(2, 2, t->w - 4, t->h - 4);
        n = arg0->list;
        while (n != NULL) {
            fn_8014B3A4(n->f4, 0, 5, 0x4000000);
            n = n->next;
        }
        ret = fn_8014366C();
    }
    return ret;
}
#pragma pop
void fn_80158308(void *arg0) {
    extern char lbl_801FF318;
    extern void fn_80157EEC(void *, u16, u16);
    extern void fn_8011A260(u32, int);
    extern void fn_80119280();
    extern void fn_8011B7F4();
    extern void fn_801586BC(void *);
    u32 *p;
    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0x1F5, &lbl_801FF318);
    }
    p = *(u32 **)(*(u8 **)((u8 *)arg0 + 8) + 0x58);
    if (p[0] == 0) {
        fn_80157EEC(arg0, ((u16 *)p)[2], ((u16 *)p)[3]);
    }
    fn_8011A260(p[0], 1);
    fn_80119280();
    fn_8011B7F4();
    fn_801586BC(arg0);
}

#pragma peephole off
void fn_80158390(s32 *arg0, void *arg1, f32 farg0) {
    M2C_UNK fn_80103B34(void *, void *, void *);
    M2C_UNK fn_80103B7C(void *, void *, f32);
    f32 fn_80103BF4(void *);
    M2C_UNK fn_8014206C(void *, void *);
    M2C_UNK fn_801436D0(s32, void *);
    M2C_UNK fn_80143814(s32, void *);
    extern M2C_UNK lbl_801FF318;
    extern M2C_UNK lbl_801FF320;
    extern M2C_UNK lbl_801FF328;
    extern f32 lbl_80201DB8;
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    u8 *file = lbl_801A7218;

    if (arg0 == NULL) {
        fn_801615F4(file, 0x219, &lbl_801FF318);
    }
    if (arg1 == NULL) {
        fn_801615F4(file, 0x21A, &lbl_801FF320);
    }
    switch (M2C_FIELD(arg1, u16 *, 8) & 3) {
    case 1:
        if (!(farg0 > lbl_80201DB8)) {
            fn_801615F4(file, 0x21E, file + 0x11C);
        }
        fn_801436D0(arg0[1], sp20);
        fn_8014206C(arg1, sp14);
        fn_80103B7C(sp14, sp14, farg0 / fn_80103BF4(sp14));
        fn_80103B34(sp20, sp14, sp2C);
        fn_80143814(arg0[1], sp2C);
        break;
    case 2:
    case 3:
        fn_8014206C(arg1, sp2C);
        fn_80143814(arg0[1], sp2C);
        break;
    default:
        fn_801615F4(file, 0x22E, &lbl_801FF328);
        break;
    }
}
#pragma peephole reset
void fn_801584C4(char *obj, s32 val) {
    extern void fn_80157EEC(void *, u16, u16);
    extern char lbl_801FF318;
    if (obj == NULL) {
        fn_801615F4(lbl_801A7218, 0x244, &lbl_801FF318);
    }
    if (*(s32 *)(obj + 0x1c) != 0 && val != 0) {
        return;
    }
    if (*(s32 *)(obj + 0x1c) == 0 && val == 0) {
        return;
    }
    *(s32 *)(obj + 0x1c) = val;
    if (val != 0) {
        u32 *r = *(u32 **)(*(char **)(obj + 8) + 0x58);
        if (r[0] == 0) {
            fn_80157EEC(obj, ((u16 *)r)[2], ((u16 *)r)[3]);
        }
        fn_8013F254(*(void **)(obj + 8));
    } else {
        fn_8013F2B8(*(void **)(obj + 8));
    }
}

void fn_8015857C(void **head, void *item) {
    extern char lbl_801A7344[];
    extern char lbl_801A7350[];
    void **p;
    if (head != NULL && item != NULL) {
        for (p = *head; p != NULL; p = (void **)*p) {
            if (p[1] == item) {
                return;
            }
        }
        *head = fn_801579CC(*head, item);
        if (item != NULL) {
            u16 *cnt = (u16 *)((char *)item + 4);
            *cnt = *cnt + 1;
            if (*cnt == 0xFFFF) {
                fn_801615F4(lbl_801A7344, 0x5d, lbl_801A7350);
            }
        }
    }
}

void fn_80158628(void **arg0, void *arg1) {
    if (arg0 != 0) {
        if (arg1 != 0) {
            while (*arg0 != 0) {
                if (((void **)*arg0)[1] == arg1) {
                    fn_8014BAC8(arg1);
                    *arg0 = (void *)fn_80157B10((s32 *)*arg0);
                    return;
                }
                arg0 = (void **)*arg0;
            }
        } else {
            while (*arg0 != 0) {
                fn_8014BAC8(((void **)*arg0)[1]);
                *arg0 = (void *)fn_80157B10((s32 *)*arg0);
            }
        }
    }
}

extern void fn_801036A0(f32 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 sx, f32 sy, f32 ox, f32 oy);
extern void fn_80103734(f32 *m, f32 fov, f32 aspect, f32 a, f32 b, f32 c, f32 d);
extern void fn_80103800(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 sS, f32 sT, f32 tS, f32 tT);
extern u8 lbl_801FF328;
void fn_801586BC(u8 *arg0) {
    f32 mtx[12];
    f32 pad[1];
    u8 *p = *(u8 **)(arg0 + 4);
    pad[0] = 0;
    switch (fn_8014504C(p)) {
    case 1:
        p = *(u8 **)(arg0 + 4);
        fn_80103734(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 2:
        p = *(u8 **)(arg0 + 4);
        fn_801036A0(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    case 3:
        p = *(u8 **)(arg0 + 4);
        fn_80103800((void *)mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), *(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18));
        break;
    default:
        fn_801615F4(lbl_801A7218, 0x2BA, &lbl_801FF328);
        break;
    }
    fn_80102FE4(mtx, *(u8 **)(arg0 + 4) + 0x54, *(u8 **)(arg0 + 8) + 0x74);
}

extern u8 lbl_801A7218[];
extern u8 lbl_801FF32C;
extern f32 lbl_80201DD0;
extern f32 lbl_80201DD4;
void fn_801587CC(S801587CC *arg0, S801587CC *arg1, s32 arg2, void *arg3, s32 arg4) {
    V3 sp1C;
    void fn_801615F4(void *, int, void *);
    void fn_80103B58(s32, void *, void *);
    void fn_80103B98(void *, void *);
    f32 fn_80103BF4(void *);
    void fn_80103C50(void *, void *, void *);

    if (arg0 == NULL) {
        fn_801615F4(lbl_801A7218, 0x31B, &lbl_801FF32C);
    }
    *(V3 *)arg0 = *(V3 *)arg1;
    fn_80103B58(arg2, arg1, &arg0->v24);
    fn_80103B98(&arg0->v24, &arg0->v30);
    fn_80103B98(arg3, &sp1C);
    fn_80103C50(&arg0->v30, &sp1C, &arg0->v18);
    fn_80103C50(&arg0->v18, &arg0->v30, &arg0->v0C);
    arg0->f3C = fn_80103BF4(&arg0->v24);
    arg0->f40 = arg0->f4C = lbl_80201DD0;
    arg0->f44 = arg0->f48 = lbl_80201DD4;
    arg0->f50 = arg4;
}

#pragma scheduling off
s32 fn_801588A4(RelocFile *f, u8 *data, u32 size) {
    u32 off;
    u32 i;
    u32 idx;
    if (f == NULL) {
        return -1;
    }
    memset(f, 0, 0x44);
    f->flags |= 1;
    memcpy(f, data, 0x20);
    if (f->size != size) {
        OSReport(lbl_801A73B0);
        return -1;
    }
    off = 0x20;
    if (f->n4 != 0) {
        f->p20 = (u32)(data + 0x20);
        off = f->n4 + 0x20;
    }
    if (f->n8 != 0) {
        f->p24 = (u32 *)(data + off);
        off += f->n8 * 4;
    }
    if (f->nC != 0) {
        f->p28 = (u32)(data + off);
        off += f->nC * 8;
    }
    if (f->n10 != 0) {
        f->p2C = (u32)(data + off);
        off += f->n10 * 8;
    }
    if (off < f->size) {
        f->p30 = (u32)(data + off);
    }
    f->base = data;
    for (i = idx = 0; i < f->n8; i++, idx += 4) {
        u32 b = f->p20;
        unsigned short e = *(u32 *)((u8 *)f->p24 + idx);
        u32 *p = (u32 *)(b + e);
        *p += b;
    }
    return 0;
}
#pragma scheduling reset
s32 fn_80158A14(PoolB *arg0, s32 arg1) {
    s32 fn_800EEF54(s32, s32);
    u32 i;

    for (i = 0; i < arg0->fC; i++) {
        if (fn_800EEF54(arg0->f30 + arg0->f28[i].off, arg1) == 0) {
            return arg0->f20 + arg0->f28[i].id;
        }
    }
    return 0;
}

s32 fn_80158AB8(PoolA *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg0->f10 <= (u32) arg1)) {
        return 0;
    }
    return arg0->f30 + arg0->f2C[arg1].off;
}

void fn_80158AF0(PoolA *arg0, s32 arg1, u32 arg2) {
    s32 fn_800EEF54(s32, s32);
    u32 var_r29;
    u32 i;
    u32 *temp_r3;

    var_r29 = -1;
    for (i = 0; i < arg0->f10; i++) {
        if (fn_800EEF54(arg1, arg0->f30 + arg0->f2C[i].off) == 0) {
            var_r29 = arg0->f2C[i].id;
            break;
        }
    }
    if (var_r29 == 0xFFFF0000 + 0xFFFF + 1 - 0x10000 + 0xFFFF0000) {
        return;
    }
    do {
        temp_r3 = (u32 *)(arg0->f20 + var_r29);
        var_r29 = *temp_r3;
        *temp_r3 = arg2;
    } while (var_r29 + 0x10000 != 0xFFFFFFFF && var_r29 < arg0->f4);
}

extern s32 fn_80104EF4(const char *, void *);
extern void fn_80104FBC(void *);
extern u32 fn_80105448(void *, void *, u32, u32, u32);
void fn_80158EF0(void *);
void *fn_80158BB4(const char *name) {
    u32 fi[15];
    char *lbl = (char *)lbl_801A73B0;
    BlobHdr *h;
    u32 len, a, off;
    u32 i;
    s32 pad;
    OSReport(lbl + 0x44, name);
    if (!fn_80104EF4(name, fi)) {
        OSReport(lbl + 0x5C);
        return 0;
    }
    h = (BlobHdr *)fn_80157BD0(0x44);
    if (h) {
        memset(h, 0, 0x44);
        if (fn_80105448(fi, h, 0x20, 0, 2) != 0x20) {
            OSReport(lbl + 0x70);
            goto fail;
        }
        if (h->size != fi[13]) {
            OSReport(lbl + 0x9C);
            goto fail;
        }
        len = h->f4;
        a = (len + 0x1F) & ~0x1F;
        h->f20 = fn_80157BD0(a);
        if (h->f20) {
            h->f40 = 0;
            if (fn_80105448(fi, (void *)h->f20, a, 0x20, 2) < len) {
                OSReport(lbl + 0xE0);
                goto fail;
            }
            off = len + 0x20;
            if (h->n8) {
                len = h->n8 * 4;
                a = (len + 0x1F) & ~0x1F;
                h->f24 = fn_80157BD0(a);
                if (!h->f24) goto fail;
                if (fn_80105448(fi, (void *)h->f24, a, off, 2) < len) {
                    OSReport(lbl + 0x110);
                    goto fail;
                }
                off += len;
            }
            if (h->nC) {
                len = h->nC * 8;
                a = (len + 0x1F) & ~0x1F;
                h->f28 = fn_80157BD0(a);
                if (!h->f28) goto fail;
                if (fn_80105448(fi, (void *)h->f28, a, off, 2) < len) {
                    OSReport(lbl + 0x140);
                    goto fail;
                }
                off += len;
            }
            if (h->n10) {
                len = h->n10 * 8;
                a = (len + 0x1F) & ~0x1F;
                h->f2C = fn_80157BD0(a);
                if (!h->f2C) goto fail;
                if (fn_80105448(fi, (void *)h->f2C, a, off, 2) < len) {
                    OSReport(lbl + 0x170);
                    goto fail;
                }
                off += len;
            }
            len = h->size - off;
            if (len) {
                a = (len + 0x1F) & ~0x1F;
                h->f30 = fn_80157BD0(a);
                if (!h->f30) goto fail;
                if (fn_80105448(fi, (void *)h->f30, a, off, 2) < len) {
                    OSReport(lbl + 0x1A0);
                    goto fail;
                }
            }
            len = strlen(name);
            h->f38 = fn_80157BD0(len + 1);
            if (h->f38) {
                memcpy((void *)h->f38, name, len + 1);
                for (i = 0; i < h->n8; i++) {
                    u32 base = h->f20;
                    u32 o = ((u32 *)h->f24)[i];
                    *(u32 *)(base + o) = *(u32 *)(base + o) + base;
                }
                return h;
            }
        }
    }
fail:
    fn_80104FBC(fi);
    if (h) fn_80158EF0(h);
    return 0;
}

void fn_80158EF0(void *arg0) {
    char *p = arg0;
    if (p != 0) {
        if (!(*(u32 *)(p + 0x3C) & 1)) {
            if (*(void **)(p + 0x20) != 0) fn_80157B9C(*(void **)(p + 0x20));
            if (*(void **)(p + 0x24) != 0) fn_80157B9C(*(void **)(p + 0x24));
            if (*(void **)(p + 0x28) != 0) fn_80157B9C(*(void **)(p + 0x28));
            if (*(void **)(p + 0x2C) != 0) fn_80157B9C(*(void **)(p + 0x2C));
            if (*(void **)(p + 0x30) != 0) fn_80157B9C(*(void **)(p + 0x30));
            if (*(void **)(p + 0x38) != 0) fn_80157B9C(*(void **)(p + 0x38));
        }
        fn_80157B9C(arg0);
    }
}

#pragma auto_inline reset
void fn_80158F90(void) {
    M2C_UNK fn_80158BB4();
    fn_80158BB4();
}

extern u8 lbl_801FB618[];
void fn_800EF0E8(void *);
char *strchr(const char *, int);
void fn_80158FB0(PoolA *arg0, NodeFB0 *head, CreateFB0 create, void *ctx) {
    NodeFB0 *n;
    char *c;
    u32 name;
    NodeFB0 *prev;
    NodeFB0 *cur;
    char *buf = (char *)lbl_801FB618;
    u32 i;

    if (head == NULL) {
        head = (NodeFB0 *)arg0;
    }
    if (create == NULL) {
        create = (CreateFB0)fn_80158F90;
        ctx = head;
    }
    for (i = 0; i < arg0->f10; i++) {
        if (((s32)i < 0) || (arg0->f10 <= i)) {
            name = 0;
        } else {
            name = arg0->f30 + arg0->f2C[i].off;
        }
        if (name != 0) {
            fn_800EF0E8(buf);
            c = strchr(buf, 0x3A);
            if (c != NULL) {
                *c = 0;
            }
            prev = NULL;
            for (cur = head; cur != NULL; cur = cur->next) {
                if (fn_800EEF54(cur->name, (s32)buf) == 0) {
                    break;
                }
                prev = cur;
            }
            if (cur == NULL) {
                n = create(buf, ctx);
                if (n != NULL) {
                    n->next = NULL;
                    if (prev != NULL) {
                        prev->next = n;
                    }
                    fn_80158FB0(arg0, head, create, ctx);
                }
            }
        }
    }
}

#pragma dont_inline off
void fn_80159100(Pool9100 *arg0, Pool9100 *arg1) {
    void fn_80158AF0(void *, s32, s32);
    extern void fn_800EF0E8();
    s32 res;
    char *c;
    u32 i;
    Pool9100 *cur;
    char *base = (char *)lbl_801FB618;
    u32 name;

    if (arg1 == NULL) {
        arg1 = arg0;
    }
    for (; arg0 != NULL; arg0 = arg0->next) {
        for (i = 0; i < arg0->f10; i++) {
            name = pool_name9100(arg0, i);
            if (name != 0) {
                fn_800EF0E8(base + 0x400, name);
                c = strchr(base + 0x400, 0x3A);
                if (c != NULL) {
                    *c = 0;
                    c++;
                }
                for (cur = arg1; cur != NULL; cur = cur->next) {
                    if (fn_800EEF54(cur->name, (s32)(base + 0x400)) == 0) {
                        if (c != NULL) {
                            res = pool_id9100(cur, (s32)c);
                        } else {
                            res = cur->f20;
                        }
                        fn_80158AF0(arg0, name, res);
                    }
                }
            }
        }
    }
}
#pragma dont_inline reset
u32 fn_80159278(void) {
    extern u32 *lbl_801FF340;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (u32) *lbl_801FF340 >> 0x10U;
}

f32 fn_801592A8(void) {
    extern u32 *lbl_801FF340;
    extern f32 lbl_80201DD8;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (f32)((u32)*lbl_801FF340 >> 16) / lbl_80201DD8;
}

s32 fn_80159300(s32 arg0) {
    extern u32 *lbl_801FF340;
    *lbl_801FF340 = (*lbl_801FF340 * 0x343FD) + 0x269EC3;
    return (arg0 * (s32)((u32)*lbl_801FF340 >> 16)) / 65536;
}

f32 fn_8015933C(void *p, f32 *a, u32 n) {
    if (p == 0) {
        return 0.0f;
    }
    return 0.0f;
}

void fn_8015A92C(void *arg0) {
    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
        M2C_FIELD(arg0, M2C_UNK (**)(), 0)();
    }
}

extern u8 lbl_801FF358;
extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern char lbl_801A7728[];
extern char lbl_801A765C[], lbl_801A7694[];
extern void *memcpy(void *, const void *, unsigned long);
void fn_8015A960(void *arg0, void *arg1, void *a, void *b, int w, int h) {
    F8015 *parent = arg1;
    F8015 *self = arg0;
    self->flags = 1;
    self->p8 = a;
    self->pC = b;
    self->s10 = h;
    self->s12 = w;
    self->parent = parent;
    self->c1C = 0;
    self->next = 0;
    self->i20 = 0;
    self->i24 = 0;
    if (parent != 0) {
        if (!(parent->flags & 1)) {
            ((void (*)(void))parent->vt)();
        }
        if (self->s10 < parent->s10) {
            fn_801615F4(&lbl_801FF358, 0x5D, lbl_801A765C);
        }
        if (self->s12 < parent->s12) {
            fn_801615F4(&lbl_801FF358, 0x5E, lbl_801A7694);
        }
        memcpy((char *)self + 0x28, (char *)parent + 0x28, parent->s12 - 0x28);
        self->next = parent->c1C;
        parent->c1C = self;
    }
}

void fn_8015AA50(s32 n) {
    extern void OSReport(const char *, ...);
    extern char lbl_801FF360;
    s32 i;
    for (i = 0; i < n; i++) {
        OSReport(&lbl_801FF360);
    }
}

char *fn_8015AAA0(s32 arg0) {
    s32 sz;
    void *p;
    u32 *node;
    void **tbl;
    s32 found;
    s32 i;
    s32 old;
    s32 n;
    s32 m;
    if (arg0 < 0) {
        fn_801615F4(&lbl_801FF358, 0xAC, lbl_801A7728);
    }
    if (arg0 >= lbl_801FFFAC) {
        if (lbl_801FFFAC == 0) {
            n = 0x20;
            while (arg0 >= n) {
                n *= 2;
            }
            sz = n * 4;
            lbl_801FFFA8 = (void **)fn_80157BD0(sz);
            if (lbl_801FFFA8 == NULL) {
                return NULL;
            }
            memset(lbl_801FFFA8, 0, sz);
            lbl_801FFFAC = n;
        } else {
            m = lbl_801FFFAC * 2;
            while (arg0 >= m) {
                m *= 2;
            }
            p = (void *)fn_80157BD0(m * 4);
            if (p == NULL) {
                return NULL;
            }
            memcpy(p, lbl_801FFFA8, lbl_801FFFAC * 4);
            memset((char *)p + lbl_801FFFAC * 4, 0, (m - lbl_801FFFAC) * 4);
            old = lbl_801FFFAC;
            tbl = lbl_801FFFA8;
            lbl_801FFFAC = m;
            lbl_801FFFA8 = p;
            i = (old * 4) & 0xFFFFFFE0;
            fn_8015AEB4(tbl, i);
            node = (u32 *)lbl_801FFFA8[((u32)(i + 0x1F) >> 5) - 1];
            node[1] += 1;
        }
    }
    if (lbl_801FFFA8[arg0] == NULL) {
        u32 *e = (u32 *)fn_80157BD0(0x14);
        if (e == NULL) {
            return NULL;
        }
        memset(e, 0, 0x14);
        e[0] = (arg0 + 1) << 5;
        lbl_801FFFA8[arg0] = e;
        found = 0;
        for (i = arg0 - 1; i >= 0; i--) {
            if (lbl_801FFFA8[i] != NULL) {
                found = 1;
                e[4] = ((u32 *)lbl_801FFFA8[i])[4];
                ((u32 *)lbl_801FFFA8[i])[4] = (u32)e;
                break;
            }
        }
        if (found == 0) {
            for (i = arg0 + 1; i < lbl_801FFFAC; i++) {
                if (lbl_801FFFA8[i] != NULL) {
                    e[4] = (u32)lbl_801FFFA8[i];
                    break;
                }
            }
        }
    }
    return lbl_801FFFA8[arg0];
}

void *fn_8015ACF0(int arg0) {
    int idx = (arg0 + 31) / 32 - 1;
    PoolHdr *a = (PoolHdr *)fn_8015AAA0(idx);
    PoolHdr *b;
    PoolHdr *c;
    void **q;
    if (a == 0) {
        return 0;
    }
    if (a->head != 0) {
        void **p = a->head;
        a->head = (void **)*p;
        a->free_cnt -= 1;
        return p;
    }
    for (b = a->next; b != 0; b = b->next) {
        if (b->head != 0) {
            PoolHdr *t = (PoolHdr *)fn_8015AAA0((((b->size - a->size) + 31) / 32) - 1);
            void **e;
            void **blk;
            if (t == 0) {
                return 0;
            }
            blk = b->head;
            b->head = (void **)*b->head;
            b->free_cnt -= 1;
            b->used -= 1;
            e = (void **)((char *)blk + a->size);
            *e = t->head;
            t->head = e;
            t->used += 1;
            t->free_cnt += 1;
            a->used += 1;
            return blk;
        }
    }
    idx = lbl_801FFFAC - idx - 2;
    if (idx >= 0) {
        c = (PoolHdr *)fn_8015AAA0(idx);
        if (c == 0) {
            return 0;
        }
    }
    q = (void **)fn_80157BD0(lbl_801FFFAC << 5);
    if (q == 0) {
        return 0;
    }
    if (idx >= 0) {
        void **e = (void **)((char *)q + a->size);
        *e = c->head;
        c->head = e;
        c->used += 1;
        c->free_cnt += 1;
    }
    a->used += 1;
    return q;
}

void fn_8015AEB4(void *arg0, int arg1) {
    int *p;
    if (arg0 != 0) {
        p = (int *)fn_8015AAA0((arg1 + 31) / 32 - 1);
        *(int *)arg0 = p[3];
        p[3] = (int)arg0;
        p[2] = p[2] + 1;
    }
}

void fn_8015AF0C(S5AF0C *arg0) {
    extern s32 fn_8015ACF0(s32);
    if ((u32)fn_8015ACF0(arg0->id) != 0) {
        arg0->cur = arg0->cur + 1;
        if (arg0->cur <= arg0->max) {
        } else {
            arg0->max = arg0->cur;
        }
    }
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern char lbl_801A7728[];
s32 fn_8015AF64(void) {
    return 0;
}

void fn_8015AF6C(void) {

}

void fn_8015AF70(void **arg0) {
    char *p;
    char *q;
    s16 sz;
    extern char *fn_8015AAA0(s32);
    p = (char *)arg0[0];
    *(s32 *)(p + 0x20) -= 1;
    sz = *(s16 *)(p + 0x10);
    if (arg0 != 0) {
        q = fn_8015AAA0(((sz + 0x1F) / 32) - 1);
        arg0[0] = *(void **)(q + 0xC);
        *(void **)(q + 0xC) = arg0;
        *(s32 *)(q + 8) += 1;
    }
}

extern void **lbl_801FFFA8;
extern s32 lbl_801FFFAC;
extern s32 lbl_801FFFB0;
void fn_8015AFDC(void *arg0) {
    *(s32 *)((char *)arg0 + 0x20) = 0;
    *(s32 *)((char *)arg0 + 0x24) = 0;
    if ((char *)arg0 == lbl_801A7620) {
        lbl_801FFFAC = 0;
        lbl_801FFFA8 = 0;
        lbl_801FFFB0 = 0;
    }
}

void fn_8015B008(void) {
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_8015AF0C(void);
    void fn_8015AF64(void);
    void fn_8015AF6C(void);
    void fn_8015AF70(void *);
    fn_8015A960(lbl_801A7620, 0, lbl_801A7620 + 0x114, lbl_801A7620 + 0x12C, 0x3C, 4);
    *(void **)(lbl_801A7620 + 0x28) = fn_8015AF0C;
    *(void **)(lbl_801A7620 + 0x2C) = fn_8015AF64;
    *(void **)(lbl_801A7620 + 0x30) = fn_8015AF6C;
    *(void **)(lbl_801A7620 + 0x34) = fn_8015AF70;
    *(void **)(lbl_801A7620 + 0x38) = fn_8015AFDC;
}

int fn_8015B08C(Cls8015B08C *self) {
    extern void fn_8015A92C(void *);
    void *obj;
    if (!(self->f4 & 1)) {
        self->f0();
    }
    obj = (void *)((char *)self + 0);
    obj = self->f28(obj);
    if (obj == NULL) {
        return 0;
    }
    fn_8015A92C(self);
    memset(obj, 0, self->f10);
    *(void **)obj = self;
    if (self->f2C(obj) < 0) {
        self->f34(obj);
        return 0;
    }
    return (int)obj;
}

s32 fn_8015B148(s32 arg0) {
    extern s32 fn_8015B474(s32, s32, s32);
    if ((u32) lbl_801FFFB0 != 0U) {
        return fn_8015B474(lbl_801FFFB0, arg0, 0);
    }
    return 0;
}

void fn_8015B188(F8015 *n, s32 rec, s32 ind);
static inline void fn_8015B188_a(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    F8015 *c;
    if (n == NULL) {
        fn_8015B188((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        fn_8015AA50(ind);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        fn_8015AA50(ind);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                fn_8015B188(c, 1, ind + 2);
            }
        }
    }
}
#pragma inline_depth(4)
void fn_8015B188(F8015 *n, s32 rec, s32 ind) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7620[];
    extern char lbl_801FF360;
    F8015 *c;
    s32 i;
    if (n == NULL) {
        fn_8015B188_a((F8015 *)lbl_801A7620, 1, ind);
        return;
    }
    if (n->flags & 1) {
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x150, n->pC);
        for (i = 0; i < ind; i++) OSReport(&lbl_801FF360);
        OSReport(lbl_801A7620 + 0x15C, n->s12, n->s10, n->i20, n->i24);
        if (rec) {
            for (c = n->c1C; c != NULL; c = c->next) {
                fn_8015B188_a(c, 1, ind + 2);
            }
        }
    }
}
void *fn_8015B374(void *arg0, u32 arg1, s32 arg2, void ***arg3) {
    void **p;
    void **q;
    void **first;
    p = (void **)(*(char **)((char *)arg0 + 4) + arg1 * 4);
    first = (void **)*p;
    if (first == 0) {
        return 0;
    }
    if (arg3 != 0) {
        q = p;
        while (*q != 0) {
            if ((*(s32 (**)(void *, void *, s32))(*(char **)arg0 + 0x40))(arg0, ((void **)*q)[1], arg2) == 0) {
                *arg3 = q;
                return *q;
            }
            q = (void **)*q;
        }
    } else {
        q = first;
        while (q != 0) {
            if ((*(s32 (**)(void *, void *, s32))(*(char **)arg0 + 0x40))(arg0, q[1], arg2) == 0) {
                return q;
            }
            q = (void **)*q;
        }
    }
    return 0;
}

s32 fn_8015B474(void *arg0, s32 arg1, s32 *arg2) {
    extern char lbl_801A77B0[];
    extern char lbl_801FF368;
    u32 idx;
    s32 *r;
    idx = ((u32 (*)(void *))(*(void ***)arg0)[0x3C / 4])(arg0);
    if (idx >= *(u32 *)((char *)arg0 + 8)) {
        fn_801615F4(&lbl_801FF368, 0x71, lbl_801A77B0);
    }
    r = (s32 *)fn_8015B374(arg0, idx, arg1, 0);
    if (arg2 != 0) {
        *arg2 = r != 0;
    }
    if (r != 0) {
        return r[2];
    }
    return 0;
}

s32 fn_8015B534(s32 *arg0) {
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

void fn_8015B570(s32 *arg0, u8 arg1) {
    s32 kind;
    if (arg0 == 0) {
        kind = 0;
    } else if ((u32)arg0 + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)arg0 + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *arg0;
    }
    switch (kind) {
    case 1:
        if (arg1 == 1) {
            arg0[2] = arg0[2] + 1;
        } else {
            arg0[5] = arg0[5] + 1;
        }
        break;
    case 4:
        ((u8 *)arg0)[0x10]++;
        break;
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

#define KIND8015(out, p) \
    if ((p) == 0) { out = 0; } \
    else if ((u32)(p) + 0x10000 == 0xFFFF) { out = 2; } \
    else if ((u32)(p) + 0x10000 == 0xFFFE) { out = 3; } \
    else { out = *(p); }

#define REFP8015(tp, pp) { \
    s32 *q = *(pp); \
    s32 k; \
    KIND8015(k, q); \
    switch (k) { \
    case 1: \
        if (*(tp) == 1) { q[2]++; } else { q[5]++; } \
        break; \
    case 4: \
        ((u8 *)q)[0x10]++; \
        break; \
    } \
}

#define REF8015(s) { \
    s32 *q = (s)->ptr; \
    s32 k; \
    KIND8015(k, q); \
    switch (k) { \
    case 1: \
        if ((s)->type == 1) { q[2]++; } else { q[5]++; } \
        break; \
    case 4: \
        ((u8 *)q)[0x10]++; \
        break; \
    } \
}

void fn_8015B5F8(s32 *arg0, u8 arg1) {
    s32 kind;
    s32 i;
    u8 *p;
    if (arg0 == 0) {
        kind = 0;
    } else if ((u32)arg0 + 0x10000 == 0xFFFF) {
        kind = 2;
    } else if ((u32)arg0 + 0x10000 == 0xFFFE) {
        kind = 3;
    } else {
        kind = *arg0;
    }
    switch (kind) {
    case 1:
        if (arg1 == 1) {
            if (arg0[2] != 0) {
                arg0[2] = arg0[2] - 1;
            }
        } else {
            if (arg0[5] != 0) {
                arg0[5] = arg0[5] - 1;
            }
        }
        if (arg0[2] == 0 && arg0[5] == 0) {
            i = 0;
            for (; i < 4; i++) {
                p = (u8 *)arg0 + i * 8;
                fn_8015B5F8(*(s32 **)(p + 0x28), *(u8 *)(p + 0x25));
                fn_8015B5F8(*(s32 **)(p + 0x48), *(u8 *)(p + 0x45));
                p += 8;
            }
        }
        break;
    case 4: {
        u8 v = *(u8 *)(arg0 + 4);
        if (v != 0) {
            *(u8 *)(arg0 + 4) = v - 1;
        }
        break;
    }
    }
}

extern s32 lbl_801FF380;
void *fn_8015B710(void *head, int type, int flag) {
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
                    fn_801615F4(&lbl_801FF370, 0xDC, &lbl_801FF380);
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
                    if (q->f8 == 0 && q->f8 == 0) {
                        fn_8015B5F8((s32 *)q, 1);
                        fn_8015B5F8((s32 *)q, 5);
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
                    if (n->f8 == 0 && n->f14 == 0) {
                        unlink2_8015(pp, kind);
                    } else goto adv2;
                    break;
                case 4:
                    if (n->f10 == 0) {
                        unlink2_8015(pp, kind);
                    } else goto adv2;
                    break;
                default:
                    fn_801615F4(&lbl_801FF370, 0x10C, &lbl_801FF380);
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

s32 *fn_8015BA30(s32 *arg0) {
    s32 *p;
    s32 pad[4];
    if (arg0 == 0) {
        fn_801615F4(&lbl_801FF370, 0x127, lbl_801A77C8);
    }
    p = (s32 *)fn_8015ACF0(0x6C);
    if (p == 0) {
        fn_801615F4(&lbl_801FF370, 0x3F, &lbl_801FF378);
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
N15B *fn_8015BAF0(u32 key, s32 a, s32 b, N15B **head) {
    N15B *p;
    s32 pad[2];
    if (head == 0) {
        fn_801615F4(&lbl_801FF370, 0x16a, lbl_801A77C8);
    }
    for (p = *head; p != 0; p = p->next) {
        if (p->type == 4 && p->key == key && p->a == a) {
            if (p->b != b) {
                fn_801615F4(&lbl_801FF370, 0x171, lbl_801A77D4);
            }
            return p;
        }
    }
    if (a == 7) {
        return 0;
    }
    p = (N15B *)fn_8015ACF0(0x14);
    if (p == 0) {
        fn_801615F4(&lbl_801FF370, 0x47, &lbl_801FF378);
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

void fn_8015BC08(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4) {
    s32 kind;
    u8 flag;
    s32 pad[2];
    if (arg0 == 0) {
        fn_801615F4(&lbl_801FF370, 0x19A, &lbl_801FF378);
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
        fn_801615F4(&lbl_801FF370, 0x19B, lbl_801A77F0);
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

void fn_8015BCE4(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4) {
    s32 kind;
    u8 flag;
    s32 pad[2];
    if (arg0 == 0) {
        fn_801615F4(&lbl_801FF370, 0x1B4, &lbl_801FF378);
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
        fn_801615F4(&lbl_801FF370, 0x1B5, lbl_801A77F0);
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

void fn_8015BDC0(s32 *base, s32 type, s32 ptrv, s32 idx) {
    Owner5BDC *o = (Owner5BDC *)base;
    s32 *ptr = (s32 *)ptrv;
    u8 *tab = (u8 *)lbl_801A77C8;
    Slot8015 *s = &o->slots[idx];
    Slot8015 old = *s;
    s32 k;
    s32 v;

    KIND8015(k, ptr);
    s->kind = k;
    o->slots[idx].type = type;
    o->slots[idx].ptr = ptr;
    o->slots[idx].state = 0xFF;
    switch (type) {
    case 7:
        o->slots[idx].state = 0xF;
        s->kind = 0;
        o->slots[idx].ptr = 0;
        break;
    case 8:
        o->slots[idx].state = 0xC;
        s->kind = 5;
        o->slots[idx].ptr = 0;
        break;
    case 12:
        o->slots[idx].state = 0xD;
        s->kind = 5;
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
            fn_801615F4(&lbl_801FF370, 0x1F4, &lbl_801FF380);
            break;
        }
        if (o->sel20 == 0xFF) {
            o->sel20 = v;
        } else if (o->sel20 == (u8)v) {
            fn_8016164C(&lbl_801FF370, 0x1F9, tab + 0x4C);
        }
        s->kind = 6;
        break;
    default:
        switch (s->kind) {
        case 0:
            s->kind = 0;
            o->slots[idx].type = 7;
            o->slots[idx].state = 0xF;
            break;
        case 1: {
            s32 ok;
            s32 c;
            ok = 1;
            if (type != 1 && type != 5) ok = 0;
            if (ok == 0) {
                fn_801615F4(&lbl_801FF370, 0x209, tab + 0x74);
            }
            ok = 1;
            c = 1;
            if (idx != 3 && type == 1) c = 0;
            if (c == 0 && ((u8 *)ptr)[0xE] == 0) ok = 0;
            if (ok == 0) {
                fn_801615F4(&lbl_801FF370, 0x20B, tab + 0x9C);
            }
            ok = 1;
            c = 1;
            if (idx != 3 && type == 5) c = 0;
            if (c == 0 && ((u8 *)ptr)[0x1A] == 0) ok = 0;
            if (ok == 0) {
                fn_801615F4(&lbl_801FF370, 0x20C, tab + 0xD0);
            }
            {
                s32 *q = o->slots[idx].ptr;
                u8 t = o->slots[idx].type;
                s32 kk;
                KIND8015(kk, q);
                switch (kk) {
                case 1:
                    if (t == 1) { q[2]++; } else { q[5]++; }
                    break;
                case 4:
                    ((u8 *)q)[0x10]++;
                    break;
                }
            }
            break;
        }
        case 4: {
            s32 *q;
            u8 t;
            s32 kk;
            o->slots[idx].type = ((u8 *)ptr)[0xC];
            q = o->slots[idx].ptr;
            t = o->slots[idx].type;
            KIND8015(kk, q);
            switch (kk) {
            case 1:
                if (t == 1) { q[2]++; } else { q[5]++; }
                break;
            case 4:
                ((u8 *)q)[0x10]++;
                break;
            }
            break;
        }
        case 2: {
            u8 w = 0xFF;
            u8 cur;
            switch (type) {
            case 1: o->slots[idx].state = 8; w = 0; break;
            case 2: o->slots[idx].state = 8; w = 1; break;
            case 3: o->slots[idx].state = 8; w = 2; break;
            case 4: o->slots[idx].state = 8; w = 3; break;
            case 5: o->slots[idx].state = 9; break;
            default:
                fn_801615F4(&lbl_801FF370, 0x22F, &lbl_801FF380);
                break;
            }
            cur = o->sel1E;
            if (cur == 0xFF) {
                o->sel1E = w;
            } else {
                s32 ok = 1;
                if (w != 0xFF && cur != w) ok = 0;
                if (ok == 0) {
                    fn_801615F4(&lbl_801FF370, 0x234, tab + 0x100);
                }
            }
            break;
        }
        case 3: {
            u8 w = 0xFF;
            u8 cur;
            switch (type) {
            case 1: o->slots[idx].state = 10; w = 0; break;
            case 2: o->slots[idx].state = 10; w = 1; break;
            case 3: o->slots[idx].state = 10; w = 2; break;
            case 4: o->slots[idx].state = 10; w = 3; break;
            case 5: o->slots[idx].state = 11; break;
            default:
                fn_801615F4(&lbl_801FF370, 0x25F, &lbl_801FF380);
                break;
            }
            cur = o->sel1F;
            if (cur == 0xFF) {
                o->sel1F = w;
            } else {
                s32 ok = 1;
                if (w != 0xFF && cur != w) ok = 0;
                if (ok == 0) {
                    fn_801615F4(&lbl_801FF370, 0x264, tab + 0x130);
                }
            }
            break;
        }
        default:
            fn_801615F4(&lbl_801FF370, 0x276, &lbl_801FF380);
            break;
        }
        break;
    }
    fn_8015B5F8(old.ptr, old.type);
}

void fn_8015C39C(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 *p = arg0;
    s32 kind;
    if (p == 0) {
        fn_801615F4(&lbl_801FF370, 0x2B5, &lbl_801FF378);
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
        fn_801615F4(&lbl_801FF370, 0x2B6, lbl_801A77F0);
    }
    fn_8015BDC0(p, a1, a2, 0);
    fn_8015BDC0(p, a3, a4, 1);
    fn_8015BDC0(p, a5, a6, 2);
    fn_8015BDC0(p, a7, a8, 3);
}

void fn_8015C49C(s32 *base, s32 type, s32 ptrv, s32 idx) {
    Owner8015 *o = (Owner8015 *)base;
    s32 *ptr = (s32 *)ptrv;
    Slot8015 old = o->slots[idx];
    u8 *tab = (u8 *)lbl_801A77C8;
    s32 k;

    o->slots[idx].type = type;
    o->slots[idx].ptr = ptr;
    KIND8015(k, ptr);
    o->slots[idx].kind = k;
    o->slots[idx].state = 0xFF;
    switch (type) {
    case 7:
        o->slots[idx].kind = 0;
        o->slots[idx].state = 7;
        o->slots[idx].ptr = 0;
        break;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: {
        s32 v;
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
        } else if (o->sel != (u8)v) {
            fn_801615F4(&lbl_801FF370, 0x2EE, tab + 0x17C);
        }
        o->slots[idx].kind = 6;
        break;
    }
    default:
        switch (o->slots[idx].kind) {
        case 0:
            o->slots[idx].ptr = 0;
            o->slots[idx].kind = 0;
            o->slots[idx].type = 7;
            o->slots[idx].state = 7;
            break;
        case 1: {
            s32 ok;
            if (type != 5) {
                fn_801615F4(&lbl_801FF370, 0x305, tab + 0x190);
            }
            ok = 1;
            if (idx != 3 && ((u8 *)ptr)[0x1A] == 0) {
                ok = 0;
            }
            if (ok == 0) {
                fn_801615F4(&lbl_801FF370, 0x306, tab + 0x1A0);
            }
            REF8015(&o->slots[idx]);
            break;
        }
        case 2:
            if (type != 5) {
                fn_801615F4(&lbl_801FF370, 0x310, tab + 0x190);
            }
            o->slots[idx].state = 4;
            break;
        case 3:
            if (type != 5) {
                fn_801615F4(&lbl_801FF370, 0x314, tab + 0x190);
            }
            o->slots[idx].state = 5;
            break;
        case 4: {
            s32 ok = ((u32)(type - 5) <= 1) ? 1 : 0;
            if (ok == 0) {
                fn_801615F4(&lbl_801FF370, 0x30A, tab + 0x1C0);
            }
            if (((u8 *)ptr)[0xC] != 6) {
                fn_801615F4(&lbl_801FF370, 0x30B, tab + 0x1E4);
            }
            o->slots[idx].type = 6;
            REF8015(&o->slots[idx]);
            break;
        }
        default:
            fn_801615F4(&lbl_801FF370, 0x318, &lbl_801FF380);
            break;
        }
        break;
    }
    fn_8015B5F8(old.ptr, old.type);
}

void fn_8015C888(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 *p = arg0;
    s32 kind;
    if (p == 0) {
        fn_801615F4(&lbl_801FF370, 0x337, &lbl_801FF378);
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
        fn_801615F4(&lbl_801FF370, 0x338, lbl_801A77F0);
    }
    fn_8015C49C(p, a1, a2, 0);
    fn_8015C49C(p, a3, a4, 1);
    fn_8015C49C(p, a5, a6, 2);
    fn_8015C49C(p, a7, a8, 3);
}

void fn_8015C988(s32 *arg0, s32 arg1, s32 arg2) {
    s32 kind;
    if (arg0 == 0) {
        fn_801615F4(&lbl_801FF370, 0x347, &lbl_801FF378);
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
        fn_801615F4(&lbl_801FF370, 0x348, lbl_801A77F0);
    }
    arg0[0x64 / 4] = arg1;
    if (arg2 == 0xFF) {
        ((u8 *)arg0)[0x68] = 0xFF;
    } else {
        ((u8 *)arg0)[0x68] = arg2;
    }
}

s32 fn_8015CA4C(u8 *arg0, s32 idx, Pair5CA4C *arg2) {
    CC78Obj *obj = (CC78Obj *)arg0;
    s32 *tab = lbl_801A77C8;
    CC78Slot *slot = obj->e[idx].p;
    s32 i;
    if (slot->a != 0xFF) {
        if (slot->a < 4) {
            return -1;
        }
        obj->e[idx].s24 = 5;
        if (slot->type == 6) {
            obj->e[idx].s26 = tab[0x83 + slot->a];
        } else {
            obj->e[idx].s26 = tab[0x87 + slot->a];
        }
        return 0;
    }
    if (slot->type == 6) {
        for (i = 4; i < 8; i++) {
            if (arg2->e[i].b == 0) {
                arg2->e[i].b = 1;
                slot->a = i;
                slot->b = 3;
                obj->e[idx].s24 = 5;
                obj->e[idx].s26 = tab[0x83 + i];
                return 0;
            }
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (arg2->e[i].a == 0) {
                arg2->e[i].a = 3;
                slot->a = i;
                slot->b = 0;
                obj->e[idx].s24 = 5;
                obj->e[idx].s26 = tab[0x87 + i];
                return 0;
            }
        }
    }
    return -1;
}

s32 fn_8015CBAC(u8 *a, s32 idx, u8 *c) {
    u8 *e = a + idx * 8;
    u8 *t = *(u8 **)(e + 0x48);
    u8 k = t[0xE];
    s32 i;
    u8 *p;
    if (k != 0xFF) {
        if (k < 4) return -1;
        e[0x44] = 5;
        e[0x46] = lbl_801A7A04[t[0xE] - 4];
        return 0;
    }
    p = c + 8;
    for (i = 4; i < 8; p += 2, i++) {
        if (p[0xD] == 0) {
            c[i * 2 + 0xD] = 1;
            t[0xE] = i;
            t[0xF] = 3;
            a[idx * 8 + 0x44] = 5;
            a[idx * 8 + 0x46] = lbl_801A7A04[i - 4];
            return 0;
        }
    }
    return -1;
}

s32 fn_8015CC78(CC78Obj *obj, s32 idx, CC78Pairs *pairs) {
    CC78Tab *tab = (CC78Tab *)lbl_801A77C8;
    CC78Slot *slot = obj->e[idx].p;
    s32 i;
    if (slot->a != 0xFF) {
        if (slot->a >= 4) return -1;
        if (slot->type == 6) {
            obj->v = tab->a[slot->a][slot->b];
            obj->e[idx].s24 = 6;
            obj->e[idx].s26 = 0xE;
        } else {
            obj->v = tab->b[slot->a];
            obj->e[idx].s24 = 6;
            obj->e[idx].s26 = 0xE;
        }
        return 0;
    }
    if (slot->type == 6) {
        for (i = 1; i < 4; i++) {
            if (pairs->p[i].flag == 0) {
                pairs->p[i].flag = 1;
                slot->a = i;
                slot->b = 3;
                obj->v = tab->a[slot->a][slot->b];
                obj->e[idx].s24 = 6;
                obj->e[idx].s26 = 0xE;
                return 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (pairs->p[i].cnt < 3) {
                slot->a = i;
                slot->b = pairs->p[i].cnt++;
                obj->v = tab->a[slot->a][slot->b];
                obj->e[idx].s24 = 6;
                obj->e[idx].s26 = 0xE;
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (pairs->p[i].cnt == 0) {
                pairs->p[i].cnt = 3;
                slot->a = i;
                slot->b = 0;
                obj->v = tab->b[slot->a];
                obj->e[idx].s24 = 6;
                obj->e[idx].s26 = 0xE;
                return 0;
            }
        }
    }
    return -1;
}

s32 fn_8015CE98(E98Obj *p, s32 idx, E98Q *q) {
    E98T *t = (E98T *)lbl_801A77C8;
    s32 off = idx * 8;
    E98Slot *s = (E98Slot *)((u8 *)p + off);
    E98Ent *e = s->e;
    u8 a = e->a;
    s32 i;
    if (a != 0xFF) {
        if (a >= 4) {
            return -1;
        }
        p->v = t->t[a][e->b];
        s->a = 6;
        s->b = 6;
        return 0;
    }
    for (i = 1; i < 4; i++) {
        if (q->c[i][1] == 0) {
            q->c[i][1] = 1;
            e->a = i;
            e->b = 3;
            p->v = t->t[e->a][e->b];
            ((E98Slot *)((u8 *)p + off))->a = 6;
            ((E98Slot *)((u8 *)p + off))->b = 6;
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (q->c[i][0] < 3) {
            u8 n;
            e->a = i;
            n = q->c[i][0];
            q->c[i][0] = n + 1;
            e->b = n;
            p->v = t->t[e->a][e->b];
            ((E98Slot *)((u8 *)p + off))->a = 6;
            ((E98Slot *)((u8 *)p + off))->b = 6;
            return 0;
        }
    }
    return -1;
}

#pragma push
#pragma optimization_level 1
s32 fn_8015CFF8(void *arg0, void *arg1) {
    u8 *tab = (u8 *)lbl_801A77C8;
    u8 *p = arg0;
    s32 i;
    s32 r;
    u8 *q;
    s32 a, b, c, d;
    if (*(s32 *)(p + 8) > 0) {
        if (p[0x20] != 0xFF) {
            for (i = 0, q = p; i < 4; i++, q += 8) {
                if (q[0x24] == 4) {
                    r = fn_8015CA4C(p, i, arg1);
                    if (r < 0) {
                        if (r < 0) fn_801615F4(&lbl_801FF370, 0x47D, tab + 0x2DC);
                        return r;
                    }
                }
            }
        } else {
            a = 0, b = 0, c = 0, d = 0;
            if (p[0xD] == 0 && p[0x25] == 7) d = 1;
            if (d != 0 && p[0x2D] == 7) c = 1;
            if (c != 0 && p[0xF] == 0) b = 1;
            if (b != 0 && p[0x10] == 0) a = 1;
            if (a != 0 && p[0x3C] == 4) {
                if (fn_8015CA4C(p, 3, arg1) < 0) {
                    r = fn_8015CC78((void *)p, 3, arg1);
                    if (r < 0) {
                        if (r < 0) fn_801615F4(&lbl_801FF370, 0x489, tab + 0x2DC);
                        return r;
                    }
                }
            } else {
                for (i = 0, q = p; i < 4; i++, q += 8) {
                    if (q[0x24] == 4 && fn_8015CC78((void *)p, i, arg1) < 0) {
                        r = fn_8015CA4C(p, i, arg1);
                        if (r < 0) {
                            if (r < 0) fn_801615F4(&lbl_801FF370, 0x496, tab + 0x2DC);
                            return r;
                        }
                    }
                }
                for (q = p + i * 8; i < 4; i++, q += 8) {
                    if (q[0x24] == 4) {
                        r = fn_8015CA4C(p, i, arg1);
                        if (r < 0) {
                            if (r < 0) fn_801615F4(&lbl_801FF370, 0x49F, tab + 0x2DC);
                            return r;
                        }
                    }
                }
            }
        }
    }
    if (*(s32 *)(p + 0x14) > 0) {
        if (p[0x21] != 0xFF) {
            for (i = 0, q = p; i < 4; i++, q += 8) {
                if (q[0x44] == 4) {
                    r = fn_8015CBAC(p, i, arg1);
                    if (r < 0) {
                        if (r < 0) fn_801615F4(&lbl_801FF370, 0x4AF, tab + 0x2DC);
                        return r;
                    }
                }
            }
        } else {
            a = 0, b = 0, c = 0, d = 0;
            if (p[0x19] == 0 && p[0x45] == 7) d = 1;
            if (d != 0 && p[0x4D] == 7) c = 1;
            if (c != 0 && p[0x1B] == 0) b = 1;
            if (b != 0 && p[0x1C] == 0) a = 1;
            if (a != 0 && p[0x5C] == 4) {
                if (fn_8015CBAC(p, 3, arg1) < 0) {
                    r = fn_8015CE98((void *)p, 3, arg1);
                    if (r < 0) {
                        if (r < 0) fn_801615F4(&lbl_801FF370, 0x4BB, tab + 0x2DC);
                        return r;
                    }
                }
            } else {
                for (i = 0, q = p; i < 4; i++, q += 8) {
                    if (q[0x44] == 4 && fn_8015CE98((void *)p, i, arg1) < 0) {
                        r = fn_8015CBAC(p, i, arg1);
                        if (r < 0) {
                            if (r < 0) fn_801615F4(&lbl_801FF370, 0x4C8, tab + 0x2DC);
                            return r;
                        }
                    }
                }
                for (q = p + i * 8; i < 4; i++, q += 8) {
                    if (q[0x44] == 4) {
                        r = fn_8015CBAC(p, i, arg1);
                        if (r < 0) {
                            if (r < 0) fn_801615F4(&lbl_801FF370, 0x4D1, tab + 0x2DC);
                            return r;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#pragma pop
void fn_8015D458(void *src, void *dst, s32 *a2, s32 *a3) {
    S8015D458Src *s = src;
    S8015D458Dst *d = dst;
    char *base = (char *)lbl_801A77C8;
    S8015D458Tbl *tb = (S8015D458Tbl *)base;
    s32 type;
    if (s == NULL) fn_801615F4(&lbl_801FF370, 0x509, &lbl_801FF378);
    if (d == NULL) fn_801615F4(&lbl_801FF370, 0x50A, &lbl_801FF384);
    if (s == NULL) type = 0;
    else if ((u32)s + 0x10000 == 0xFFFF) type = 2;
    else if ((u32)s + 0x10000 == 0xFFFE) type = 3;
    else type = s->f0;
    if (type != 1) fn_801615F4(&lbl_801FF370, 0x50B, base + 0x28);
    d->f0 = 0;
    d->f4 = 1;
    d->f74 = s->f64;
    if (s->f64 == 0) { d->fC = 0xFF; d->f10 = 0xFF; }
    d->f14 = (s->f68 == 0xFF) ? 0xFF : s->f68;
    d->f64 = (s->f1F == 0xFF) ? 0 : s->f1F;
    d->f68 = (s->f1E == 0xFF) ? 0 : s->f1E;
    d->f6C = (s->f20 == 0xFF) ? 0 : s->f20;
    d->f70 = (s->f21 == 0xFF) ? 0 : s->f21;
    if (s->fD == 0xFF || (s->f8 == 0 && s->f19 != 8 && s->f19 != 9 && s->f19 != 10 && s->f19 != 11 && s->f19 != 12 && s->f19 != 13)) {
        d->f18 = 0; d->f1C = 0xF; d->f20 = 0xF; d->f24 = 0xF;
        if (*a2 != 0) { *a2 = 0; d->f28 = 0xF; } else d->f28 = 0;
        d->f2C = 0; d->f30 = 0; d->f34 = 0; d->f38 = 0;
    } else {
        d->f18 = s->fD;
        d->f1C = (s->f26 == 0xFF) ? 0xF : s->f26;
        d->f20 = (s->f2E == 0xFF) ? 0xF : s->f2E;
        d->f24 = (s->f36 == 0xFF) ? 0xF : s->f36;
        d->f28 = (s->f3E == 0xFF) ? 0xF : s->f3E;
        d->f2C = (s->f10 == 0xFF) ? 0 : s->f10;
        d->f30 = (s->fF == 0xFF) ? 0 : s->fF;
        d->f34 = (s->fE != 0) ? 1 : 0;
        if (s->fC == 0xFF) fn_801615F4(&lbl_801FF370, 0x54A, base + 0x2F8);
        d->f38 = tb->v[s->fC];
        if (d->f38 == 0) *a2 = 0;
    }
    if (s->f19 == 0xFF || s->f14 == 0) {
        d->f3C = 0; d->f40 = 7; d->f44 = 7; d->f48 = 7;
        if (*a3 != 0) { *a3 = 0; d->f4C = 7; } else d->f4C = 0;
        d->f50 = 0; d->f54 = 0; d->f58 = 0; d->f5C = 0;
    } else {
        d->f3C = s->f19;
        d->f40 = (s->f46 == 0xFF) ? 7 : s->f46;
        d->f44 = (s->f4E == 0xFF) ? 7 : s->f4E;
        d->f48 = (s->f56 == 0xFF) ? 7 : s->f56;
        d->f4C = (s->f5E == 0xFF) ? 7 : s->f5E;
        d->f50 = (s->f1C == 0xFF) ? 0 : s->f1C;
        d->f54 = (s->f1B == 0xFF) ? 0 : s->f1B;
        d->f58 = (s->f1A != 0) ? 1 : 0;
        if (s->f18 == 0xFF) fn_801615F4(&lbl_801FF370, 0x56E, base + 0x314);
        d->f5C = tb->v[s->f18];
        if (d->f5C == 0) *a3 = 0;
    }
    d->f60 = 0;
}

void fn_8015D860(s32 arg) {
    ClrNode *n = (ClrNode *)arg;
    ClrC out[8];
    u32 mask = 0;
    u8 *base = (u8 *)lbl_801A77C8;
    s32 i;
    s32 j;
    f64 sd = lbl_80201E28;
    f32 sf = lbl_80201E20;
    for (; n != 0; n = n->next) {
        u8 idx;
        if (n->type != 4) fn_801615F4(&lbl_801FF370, 0x586, base + 0x34C);
        idx = n->idx;
        if (idx >= 8) continue;
        mask |= 1 << idx;
        if (n->kind == 1) {
            s32 r, g, b;
            switch (n->fmt) {
            case 0: {
                ClrC t;
                *(u32 *)&t = *(u32 *)n->data;
                t.c[3] = out[idx].c[3];
                out[idx] = t;
                continue;
            }
            case 2: {
                u32 *p = n->data;
                out[idx].c[0] = p[0] < 0x100 ? p[0] : 0xFF;
                out[n->idx].c[1] = p[1] < 0x100 ? p[1] : 0xFF;
                out[n->idx].c[2] = p[2] < 0x100 ? p[2] : 0xFF;
                continue;
            }
            default:
                switch (n->fmt) {
                case 1: {
                    u16 *p = n->data;
                    r = p[0]; g = p[1]; b = p[2];
                    break;
                }
                case 3: {
                    f32 *p = n->data;
                    r = sf * p[0];
                    g = sf * p[1];
                    b = sf * p[2];
                    break;
                }
                default: {
                    f64 *p = n->data;
                    r = sd * p[0];
                    g = sd * p[1];
                    b = sd * p[2];
                    break;
                }
                }
                break;
            }
            if (r > 0xFF) r = 0xFF; else if (r < 0) r = 0;
            out[idx].c[0] = r;
            if (g > 0xFF) g = 0xFF; else if (g < 0) g = 0;
            out[n->idx].c[1] = g;
            if (b > 0xFF) b = 0xFF; else if (b < 0) b = 0;
            out[n->idx].c[2] = b;
        } else {
            s32 v;
            u8 val;
            switch (n->fmt) {
            case 0:
                val = *(u8 *)n->data;
                break;
            case 1:
                v = *(u16 *)n->data;
                if (v > 0xFF) v = 0xFF; else if (v < 0) v = 0;
                val = v;
                break;
            case 2:
                v = *(s32 *)n->data;
                if (v > 0xFF) v = 0xFF; else if (v < 0) v = 0;
                val = v;
                break;
            case 3:
                v = sf * *(f32 *)n->data;
                if (v > 0xFF) v = 0xFF; else if (v < 0) v = 0;
                val = v;
                break;
            default:
                v = sd * *(f64 *)n->data;
                if (v > 0xFF) v = 0xFF; else if (v < 0) v = 0;
                val = v;
                break;
            }
            if (idx < 4) {
                switch (n->chan) {
                case 0: out[idx].c[0] = val; break;
                case 1: out[idx].c[1] = val; break;
                case 2: out[idx].c[2] = val; break;
                default: out[idx].c[3] = val; break;
                }
            } else if (n->chan == 3) {
                out[idx].c[3] = val;
            } else {
                out[idx].c[0] = val;
                out[n->idx].c[1] = val;
                out[n->idx].c[2] = val;
            }
        }
    }
    if (mask != 0) {
        ClrC c;
        ClrC d;
        fn_80119280();
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                c = out[i];
                fn_8011C8CC(((s32 *)(base + 0x330))[i], &c);
            }
        }
        for (j = 4; j < 7; j++) {
            if (mask & (1 << j)) {
                d = out[j];
                fn_8011C7E4(((s32 *)(base + 0x330))[j], &d);
            }
        }
        fn_8013D240(0x10);
        fn_80119280();
    }
}

extern s32 lbl_801A7A04[];
void fn_8015D860(s32);
void fn_8015DD80(void *arg0, s32 arg1) {
    void **p = arg0;
    fn_8015D860(arg1);
    for (; p != 0; p = (void **)*p) {
        u8 *q = (u8 *)p;
        u8 *t = *(u8 **)(q + 0x74);
        if (t != 0) {
            *(s32 *)(q + 0x10) = *(s32 *)(t + 0xC);
            *(s32 *)(q + 0xC) = *(s32 *)(*(u8 **)(q + 0x74) + 0xA4);
        }
        fn_8013D77C();
        fn_8013D7D8((void *)p);
    }
}

extern s32 fn_80161278(s32);
extern s32 fn_80161308(Hold3 *);
extern s32 fn_8015CFF8(void *, void *);
extern void fn_8015D458(void *, void *, s32 *, s32 *);
extern s32 fn_8015E598(void *, void *);
extern void fn_8015EB6C(s32, u8 *, u8 **, u8 *);
extern s32 lbl_801FF38C;
extern u8 lbl_801A7AA4[];
typedef struct F15DDEC_A { s32 w[0x140]; } F15DDEC_A;
s32 fn_8015DDEC(void *arg0, void *arg1, void *arg2) {
    u8 sp59C[0x2C];
    void *sp51C[32];
    F15DDEC_A sp1C;
    s32 n, i, k;
    void *node;
    s32 sp14 = 1;
    s32 sp18 = 1;
    if (arg1 == NULL) fn_801615F4(&lbl_801FF370, 0x650, &lbl_801FF38C);
    if (arg2 == NULL) fn_801615F4(&lbl_801FF370, 0x651, lbl_801A77C8);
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
    fn_80161278((s32)arg0);
    n = fn_8015E598(arg0, &sp1C);
    fn_8015EB6C(n, (u8 *)&sp1C, (u8 **)sp51C, sp59C);
    for (i = 0; i < n; i++) {
        if (fn_8015CFF8(sp51C[i], sp59C) < 0) fn_801615F4(&lbl_801FF370, 0x671, lbl_801A7AA4);
    }
    for (i = n - 1; i >= 0; i--) fn_80161308(sp51C[i]);
    n = fn_8015E598(arg0, &sp1C);
    fn_8015EB6C(n, (u8 *)&sp1C, (u8 **)sp51C, sp59C);
    *(void **)arg1 = NULL;
    for (i = 0; i < n; i++) {
        node = (void *)fn_8015ACF0(0x78);
        *(s32 *)((u8 *)node + 8) = fn_8013D9F8(i);
        fn_8015D458(sp51C[n - i - 1], node, &sp14, &sp18);
        *(void **)node = *(void **)arg1;
        *(void **)arg1 = node;
    }
    *(void **)arg2 = fn_8015B710(*(void **)arg2, 1, 1);
    *(void **)arg2 = fn_8015B710(*(void **)arg2, 4, 0);
    return n;
}

void fn_8015E090(void *p) {
    extern void fn_8015AEB4(void *, s32);
    while (p != NULL) {
        void *next = *(void **)p;
        fn_8015AEB4(p, 0x78);
        p = next;
    }
}

extern s32 lbl_80201E30;
extern s32 lbl_80201E34;
s32 fn_8015E0D0(s32 n, s32 *unused, Grp8015E0D0 *grps, s32 *idx) {
    u8 a[4];
    u8 b[4];
    s32 i, j, k, t, m;
    s32 minA = 4;
    s32 minB = 4;
    *(s32 *)a = lbl_80201E30;
    *(s32 *)b = lbl_80201E34;
    for (i = n - 1; i >= 0; i--) {
        Grp8015E0D0 *g = &grps[idx[i]];
        u8 *base = (u8 *)g->ents;
        Node8015E0D0 *nd;
        for (j = 0; j < 4; j++) {
            Ent8015E0D0 *e = (Ent8015E0D0 *)(base + j * 8);
            if (fn_8015B534((s32 *)e->unk28) == 1) {
                if (e->unk25 == 1) {
                    a[e->unk28->unkC]--;
                } else {
                    b[e->unk28->unk18]--;
                }
            }
            if (fn_8015B534((s32 *)e->unk48) == 1) {
                b[e->unk48->unk18]--;
            }
        }
        nd = (Node8015E0D0 *)g->ents;
        if (nd->unk8 > 0) {
            for (k = 3; k >= 0; k--) {
                if (a[k] == 0) {
                    a[k] = nd->unk8;
                    nd->unkC = k;
                    if (minA > k) minA = k;
                    break;
                }
            }
        }
        t = nd->unk14;
        if (t > 0) {
            for (m = 3; m >= 0; m--) {
                if (b[m] == 0) {
                    b[m] = t;
                    nd->unk18 = m;
                    if (minB > m) minB = m;
                    break;
                }
            }
        }
    }
    return (4 - minA) + (4 - minB);
}

extern s32 fn_8015E0D0(s32, s32 *, Grp8015E0D0 *, s32 *);
void fn_8015E27C(s32 n, u32 *a, u32 *b, void *c, s32 depth, s32 idx, s32 d, s32 e, u32 *path, s32 *best, s32 *out) {
    s32 i;
    u32 m;
    u32 acc;
    F8E27C_A *p;
    d |= 1 << idx;
    e &= ~(1 << idx);
    path[depth++] = (u8)idx;
    if (depth == n) {
        s32 r = fn_8015E0D0(n, (s32 *)a, (Grp8015E0D0 *)c, (s32 *)path);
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
            fn_8015E27C(n, a, b, c, depth, p->next->val, d, e, path, best, out);
            return;
        }
        for (i = 0; i < n; i++) {
            if (e & (1 << i)) fn_8015E27C(n, a, b, c, depth, i, d, e, path, best, out);
        }
    }
}

void fn_8015E4C4(u8 **a, s32 *b, u8 *node, s32 n, s32 depth) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (a[i] == node) {
            if (b[i] < depth) {
                u8 *c = node;
                s32 j;
                b[i] = depth;
                for (j = 0; j < 4; j++, c += 8) {
                    if (c[0x24] == 1) fn_8015E4C4(a, b, *(u8 **)(c + 0x28), n, depth + 1);
                    if (c[0x44] == 1) fn_8015E4C4(a, b, *(u8 **)(c + 0x48), n, depth + 1);
                }
            }
            return;
        }
    }
}

s32 fn_8015E598(void *arg0, void *arg1) {
    O8015 *out = (O8015 *)arg1;
    u8 *f = lbl_801A7B30;
    void *nodes[32];
    s32 keys[32];
    void **p;
    s32 n, i, j, k, m;
    if (fn_8015B534((s32 *)f) != 1) {
        fn_801615F4(f, 0xEE, f + 0xC);
    }
    n = 0;
    nodes[n++] = arg0;
    p = nodes;
    for (i = 0; i < n; i++, p++) {
        E8015 *e;
        if (i >= 0x20) fn_801615F4(f, 0xF6, f + 0x30);
        e = (E8015 *)*p;
        for (j = 0; j < 4; j++) {
            if (e->a[j].flag == 1) {
                for (k = 0; k < n; k++) if (nodes[k] == e->a[j].ptr) break;
                if (k >= n) nodes[n++] = e->a[j].ptr;
            }
        }
        for (j = 0; j < 4; j++) {
            if (e->b[j].flag == 1) {
                for (k = 0; k < n; k++) if (nodes[k] == e->b[j].ptr) break;
                if (k >= n) nodes[n++] = e->b[j].ptr;
            }
        }
    }
    m = n;
    for (i = 0; i < m; i++) keys[i] = -1;
    fn_8015E4C4((u8 **)nodes, keys, nodes[0], m, 0);
    for (i = 0; i < m; i++) {
        for (j = i + 1; j < m; j++) {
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
    for (i = m - 1; i >= 0; i--) {
        O8015 *o = &out[i];
        E8015 *e = (E8015 *)nodes[i];
        o->idx = i;
        o->ref = 0;
        o->cnt = 0;
        o->src = e;
        for (j = 0; j < 4; j++) {
            if (e->a[j].flag == 1) {
                for (k = i; k < m; k++) {
                    if (e->a[j].ptr == nodes[k]) {
                        O8015 *t = &out[k];
                        for (n = 0; n < o->cnt; n++) if (o->list[n] == t) break;
                        if (n >= o->cnt) { o->list[o->cnt++] = t; t->ref++; }
                        break;
                    }
                }
                if (k >= m) fn_801615F4(f, 0x145, lbl_801FF398);
            }
        }
        for (j = 0; j < 4; j++) {
            if (e->b[j].flag == 1) {
                for (k = i; k < m; k++) {
                    if (e->b[j].ptr == nodes[k]) {
                        O8015 *t = &out[k];
                        for (n = 0; n < o->cnt; n++) if (o->list[n] == t) break;
                        if (n >= o->cnt) { o->list[o->cnt++] = t; t->ref++; }
                        break;
                    }
                }
                if (k >= m) fn_801615F4(f, 0x15B, lbl_801FF398);
            }
        }
    }
    return m;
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
void fn_8015E27C(s32, u32 *, u32 *, void *, s32, s32, s32, s32, u32 *, s32 *, s32 *);
void fn_8015EB6C(s32 n, u8 *grps, u8 **out, u8 *outb) {
    s32 sp28 = 5;
    u32 sp1AC[32];
    u32 sp12C[32];
    u32 spAC[32];
    s32 sp2C[32];
    s32 i, j, k;
    u32 *m;
    u8 *g;
    s32 *ord;
    u8 **po;
    u8 *tbl = (u8 *)lbl_801A7B30;
    memset(sp2C, 0, 0x80);
    g = grps;
    m = sp1AC;
    for (i = 0; i < n; i++) {
        *m = 0;
        for (j = 0; j < g[5]; j++) {
            *m |= 1 << (*(u8 **)(g + 8 + j * 4))[4];
        }
        m++;
        g += 0x28;
    }
    fn_8015EA38(n, sp1AC, sp12C);
    ord = sp2C;
    fn_8015E27C(n, sp1AC, sp12C, grps, 0, 0, 0, 0, spAC, &sp28, sp2C);
    po = out;
    for (i = 0; i < n; i++) {
        u8 *e;
        u8 c;
        *po = *(u8 **)(grps + *ord * 0x28);
        e = *po;
        c = e[0xC];
        if (c != 0xFF) {
            outb[0x14 + c * 2] = 3;
            for (k = 0; k < 4; k++) {
                if (fn_8015B534(*(s32 **)(*po + 0x28 + k * 8)) == 1) {
                    u8 *q = *po + k * 8;
                    if (q[0x25] == 1) {
                        q[0x26] = ((s32 *)(tbl + (*(u8 **)(q + 0x28))[0xC] * 4))[0x44 / 4];
                    } else {
                        q[0x26] = ((s32 *)(tbl + (*(u8 **)(q + 0x28))[0xC] * 4))[0x54 / 4];
                    }
                }
            }
        }
        c = (*po)[0x18];
        if (c != 0xFF) {
            outb[0x15 + c * 2] = 1;
            for (k = 0; k < 4; k++) {
                if (fn_8015B534(*(s32 **)(*po + 0x48 + k * 8)) == 1) {
                    u8 *q = *po + k * 8;
                    q[0x46] = ((s32 *)(tbl + (*(u8 **)(q + 0x48))[0x18] * 4))[0x64 / 4];
                }
            }
        }
        ord++;
        po++;
    }
}

s32 fn_8015EDA8(s32 arg0) {
    s32 ret;
    Slot5 *s;
    u8 v;
    s32 i;
    Hold5 *p;
    Hold5 *self = (Hold5 *)arg0;
    ret = 0;
    i = 0;
    p = self;
    for (; i < 4; i++, p = (Hold5 *)((u8 *)p + 8)) {
        if (p->a[0].st == 1) {
            s = p->a[0].ptr;
            v = p->a[0].b;
            if (fn_80161278((s32)s) != 0) {
                ret = 1;
            }
            if (v == 1) {
                switch (s->f0D) {
                case 0xFF:
                    fn_8015B5F8((s32 *)s, v);
                    ret = 1;
                    p->a[0] = *(Pair *)&lbl_801FF3A0;
                    break;
                case 0:
                    if (s->f25 == 7 && s->f2D == 7 && s->f0F == 0 && s->f10 == 0) {
                        switch (s->tA.st) {
                        case 5:
                            p->a[0] = s->tA;
                            fn_8015B570(p->a[0].ptr, p->a[0].b);
                            fn_8015B5F8((s32 *)s, v);
                            ret = 1;
                            break;
                        case 1:
                            if (i == 3 && s->f0E != 0 && s->f11 == 1) {
                                break;
                            }
                            p->a[0] = s->tA;
                            fn_8015B570(p->a[0].ptr, p->a[0].b);
                            fn_8015B5F8((s32 *)s, v);
                            ret = 1;
                            break;
                        case 2:
                            if ((self->f64 == 0 || self->f64 == s->f64)
                                && (self->f1E == 0xFF || s->f1E == 0xFF || self->f1E == s->f1E)) {
                                p->a[0] = s->tA;
                                self->f64 = s->f64;
                                if (self->f1E == 0xFF) {
                                    self->f1E = s->f1E;
                                }
                                fn_8015B5F8((s32 *)s, v);
                                ret = 1;
                            }
                            break;
                        case 3:
                            if ((self->f68 == 0xFF || self->f68 == s->f68)
                                && (self->f1F == 0xFF || s->f1F == 0xFF || self->f1F == s->f1F)) {
                                p->a[0] = s->tA;
                                self->f68 = s->f68;
                                if (self->f1F == 0xFF) {
                                    self->f1F = s->f1F;
                                }
                                fn_8015B5F8((s32 *)s, v);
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
                    fn_8015B5F8((s32 *)s, v);
                    ret = 1;
                    p->a[0] = *(Pair *)&lbl_801FF3A0;
                    break;
                case 0:
                    break;
                }
            }
        }
    }
    i = 0;
    p = self;
    for (; i < 4; i++, p = (Hold5 *)((u8 *)p + 8)) {
        if (p->b[0].st == 1) {
            s = p->b[0].ptr;
            v = p->b[0].b;
            fn_80161278((s32)s);
            switch (s->f19) {
            case 0xFF:
                fn_8015B5F8((s32 *)s, v);
                ret = 1;
                p->b[0] = *(Pair *)&lbl_801FF3A0;
                break;
            case 0:
                if (s->f45 == 7 && s->f4D == 7 && s->f1B == 0 && s->f1C == 0) {
                    switch (s->tB.st) {
                    case 5:
                        p->b[0] = s->tB;
                        fn_8015B570(p->b[0].ptr, p->b[0].b);
                        fn_8015B5F8((s32 *)s, v);
                        ret = 1;
                        break;
                    case 1:
                        if (i == 3 && s->f1A != 0 && s->f1D == 1) {
                            break;
                        }
                        p->b[0] = s->tB;
                        fn_8015B570(p->b[0].ptr, p->b[0].b);
                        fn_8015B5F8((s32 *)s, v);
                        ret = 1;
                        break;
                    case 2:
                        if (self->f64 == 0 || self->f64 == s->f64) {
                            p->b[0] = s->tB;
                            self->f64 = s->f64;
                            fn_8015B5F8((s32 *)s, v);
                            ret = 1;
                        }
                        break;
                    case 3:
                        if (self->f68 == 0xFF || self->f68 == s->f68) {
                            p->b[0] = s->tB;
                            self->f68 = s->f68;
                            fn_8015B5F8((s32 *)s, v);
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

s32 fn_8015F238(s32 arg0) {
    S8015F238 *s = (S8015F238 *)arg0;
    s32 ret = 0;
    s32 changed;
    s32 i;
    s32 ic, id, ia, ib;
    do {
        ic = -1; id = -1; ia = -1; ib = -1;
        for (i = 0; i < 4; i++) {
            switch (s->A[i].a) {
            case 3: ic = i; break;
            case 2: ia = i; break;
            }
            switch (s->B[i].a) {
            case 3: id = i; break;
            case 2: ib = i; break;
            }
        }
        if (ia == -1 && ib == -1) {
            s->f64 = 0;
            s->f1e = 0xff;
        }
        if (ic == -1 && id == -1) {
            s->f68 = 0xff;
            s->f1f = 0xff;
        }
        changed = 0;
        if (s->f19 == 0xff || (u8)(s->f19 - 0xe) < 2 || s->f19 < 2) {
            if (s->fd != 0xff && s->f8 == 0) {
                s->fd = 0xff;
                for (i = 0; i < 4; i++) {
                    fn_8015B5F8(s->A[i].c, s->A[i].b);
                    s->A[i] = lbl_801FF3A0;
                }
                changed = 1;
            }
            switch (s->fd) {
            case 0:
            case 1:
                if (s->A[2].b == 7) {
                    if (s->A[1].b != 7) {
                        fn_8015B5F8(s->A[1].c, s->A[1].b);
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
                        fn_8015B5F8(s->A[0].c, s->A[0].b);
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
                    fn_8015B5F8(s->A[2].c, s->A[2].b);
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
                    fn_8015B5F8(s->A[0].c, s->A[0].b);
                    s->A[0] = lbl_801FF3A0;
                    fn_8015B5F8(s->A[1].c, s->A[1].b);
                    s->A[1] = lbl_801FF3A0;
                    changed = 1;
                } else if (s->A[0].b == 7) {
                    s->fd = 0;
                    fn_8015B5F8(s->A[1].c, s->A[1].b);
                    s->A[1] = lbl_801FF3A0;
                    fn_8015B5F8(s->A[2].c, s->A[2].b);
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
                    fn_8015B5F8(s->A[0].c, s->A[0].b);
                    s->A[0] = lbl_801FF3A0;
                    fn_8015B5F8(s->A[1].c, s->A[1].b);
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
                fn_8015B5F8(s->B[i].c, s->B[i].b);
                s->B[i] = lbl_801FF3A0;
            }
            changed = 1;
        }
        switch (s->f19) {
        case 0:
        case 1:
            if (s->B[2].b == 7) {
                if (s->B[1].b != 7) {
                    fn_8015B5F8(s->B[1].c, s->B[1].b);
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
                    fn_8015B5F8(s->B[0].c, s->B[0].b);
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
                fn_8015B5F8(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                fn_8015B5F8(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                changed = 1;
            }
            break;
        case 14:
            if (s->B[2].b == 7) {
                s->f19 = 0;
                fn_8015B5F8(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                fn_8015B5F8(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                changed = 1;
            } else if (s->B[0].b == 7) {
                s->f19 = 0;
                fn_8015B5F8(s->B[1].c, s->B[1].b);
                s->B[1] = lbl_801FF3A0;
                fn_8015B5F8(s->B[2].c, s->B[2].b);
                s->B[2] = lbl_801FF3A0;
                changed = 1;
            }
            break;
        case 15:
            if (s->B[2].b == 7) {
                s->f19 = 0;
                fn_8015B5F8(s->B[0].c, s->B[0].b);
                s->B[0] = lbl_801FF3A0;
                fn_8015B5F8(s->B[1].c, s->B[1].b);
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

s32 fn_8015FBF4(s32 param_1)
{
    return 0;
}

void fn_80160FD4(u8 *arg0) {
    s32 r4 = 0;
    s32 i;
    u8 *s;
    if (arg0[0x3D] != 7) {
        switch (fn_8015B534(*(void **)(arg0 + 0x40))) {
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
        switch (fn_8015B534(*(void **)(arg0 + 0x60))) {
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

s32 fn_8015B534();
s32 fn_8015EDA8(s32);
s32 fn_8015F238(s32);
s32 fn_8015FBF4(s32);
s32 fn_80161278(s32 arg0) {
    s32 self = arg0;
    s32 var_r30 = 0;
    if (fn_8015B534() != 1) {
        return 0;
    }
    if (fn_8015EDA8(self) != 0) {
        var_r30 = 1;
    }
    if (fn_8015F238(self) != 0) {
        var_r30 = 1;
    }
    if (fn_8015FBF4(self) != 0) {
        var_r30 = 1;
    }
    fn_80160FD4((u8 *)self);
    return var_r30;
}

s32 fn_80161308(Hold3 *self) {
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
                    fn_8015B570(p->a.ptr, p->a.b);
                    fn_8015B5F8((s32 *)s, v);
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
                    fn_8015B570(p->b.ptr, p->b.b);
                    fn_8015B5F8((s32 *)s, v);
                    break;
                }
            }
        }
    }
    return 0;
}

extern char lbl_801FF3A8;
#pragma peephole reset
#pragma scheduling off
void fn_801615F4(void *a, int b, void *c) {
    extern void OSReport(const char *, ...);
    extern char lbl_801A7BE8[];
    OSReport(lbl_801A7BE8, c);
    fn_8016164C(a, b, &lbl_801FF3A8);
}
#pragma scheduling reset
#pragma peephole off
void fn_8016164C(void *a, s32 b, void *c) {
    extern void OSReport(const char *, ...);
    extern void fn_800F8BAC(void *, s32, void *, ...);
    extern void fn_8016155C(void);
    extern char lbl_801A7C00[];
    extern char lbl_801FBE18[];
    extern void (*lbl_801FFFB8)(const char *, ...);
    if (lbl_801FFFB8 != NULL) {
        fn_8016155C();
        OSReport(lbl_801A7C00, c, a, b);
        lbl_801FFFB8(lbl_801FBE18);
    }
    fn_800F8BAC(a, b, c);
}
#pragma peephole reset
extern M2C_UNK lbl_801FF3B4;
extern M2C_UNK lbl_801FF3BC;
extern char lbl_801A7C18[];
extern void OSReport(const char *, ...);
s32 fn_801616E4(s32 arg0) {
    s32 p = fn_800F7478(lbl_801FF3B0, arg0);
    if (p == 0) {
        OSReport(lbl_801A7C18);
        fn_801615F4(&lbl_801FF3B4, 0x37, &lbl_801FF3BC);
    }
    return p;
}

void fn_80161740(s32 arg0) {
    M2C_UNK fn_800F7574(s32, s32);
    extern s32 lbl_801FF3B0;
    fn_800F7574(lbl_801FF3B0, arg0);
}

void fn_80161768(void) {
    M2C_UNK fn_80161788();
    fn_80161788();
}

extern void fn_80137164(void *);
extern void fn_8010A95C(s32);
extern void fn_8013429C(s32, s32, s32, s32, s32, s32);
extern void fn_801250A8(s32, s32, s32);
extern void fn_8010A14C(s32);
extern s32 lbl_80201E38;
extern s32 lbl_80201E3C;
extern s32 lbl_801FC0E0[0x200];
void fn_80161788(s32 a, s32 b, s32 n0, s32 c) {
    s32 loc[2];
    Node161 *p;
    s32 i;
    s32 off;
    u8 n;
    loc[0] = lbl_80201E38;
    loc[1] = lbl_80201E3C;
    fn_80137164(loc);
    fn_8010A95C(c);
    fn_8013429C(a, b, n0, 8, 0, c);
    fn_801250A8(0x7F, 0, 0xFF);
    n = n0;
    p = (Node161 *)fn_800F7478(lbl_801FF3B0, (n + 2) * 0xC);
    if (p == NULL) {
        OSReport(lbl_801A7C18);
        fn_801615F4(&lbl_801FF3B4, 0x37, &lbl_801FF3BC);
    }
    lbl_801FFFC4 = (Node161 **)p;
    p->next = NULL;
    i = 1;
    lbl_801FFFC0 = (Node161 *)((char *)lbl_801FFFC4 + 0xC);
    for (off = 0xC; i <= n; i++) {
        Node161 *q = (Node161 *)((char *)lbl_801FFFC4 + off);
        q->next = q + 1;
        off += 0xC;
    }
    ((Node161 *)((char *)lbl_801FFFC4 + i * 0xC))->next = NULL;
    for (i = 0; i < 0x80; i++) {
        lbl_801FC0E0[i] = 0;
    }
    fn_8010A14C(0);
}

void fn_80161AA0(u16 arg0) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if (n->key == arg0) {
            if ((u32)(fn_80125064(n->id) + 0x10000) == 0xffff) {
                Node161 **pp = lbl_801FFFC4;
                while (*pp != NULL) {
                    if (*pp == n) {
                        *pp = n->next;
                        n->next = lbl_801FFFC0;
                        lbl_801FFFC0 = n;
                        break;
                    }
                    pp = (Node161 **)*pp;
                }
            } else {
                fn_80124ED0(n->id);
            }
        }
        n = next;
    }
}

void fn_80161B58(void) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if ((u32)(fn_80125064(n->id) + 0x10000) == 0xffff) {
            Node161 **pp = lbl_801FFFC4;
            while (*pp != NULL) {
                if (*pp == n) {
                    *pp = n->next;
                    n->next = lbl_801FFFC0;
                    lbl_801FFFC0 = n;
                    break;
                }
                pp = (Node161 **)*pp;
            }
        } else {
            fn_80124ED0(n->id);
        }
        n = next;
    }
}

void fn_80161BF8(s8 arg0, s32 arg1) {
    M2C_UNK fn_80161C20(s32);
    extern s8 lbl_801FF3C4;
    lbl_801FF3C4 = arg0;
    fn_80161C20(arg1);
}

extern u8 lbl_801FF3C4;
extern f32 lbl_801FF3C0;
extern void fn_80125108(int, int, int, int);
void fn_80161C20(int arg) {
    fn_80125108((int)(lbl_801FF3C4 * lbl_801FF3C0), arg, 0, 1);
}

void fn_80161C7C(Nd161 *n) {
    extern Fl161 lbl_801FC338[];
    extern u8 lbl_801FFFC8;
    extern Nd161 *lbl_801FFFF0;
    extern s32 lbl_801FFFF4;
    extern Nd161 *lbl_801FFFF8;
    extern Nd161 **lbl_80200000;
    extern Nd161 **lbl_80200004;
    Nd161 *q;
    Ty161 *t;
    s32 slot;
    u8 lvl = n->lvl;
    Ty161 *type = n->type;
    s32 idx = type->idx;
    s32 w = lbl_801FFFC8 + 1;
    if (lbl_80200004[idx + lvl * w] != NULL) {
        for (t = type; t != NULL; t = t->parent) {
            for (q = t->head; q != NULL; q = q->next0) {
                if (q->lvl == lvl) {
                    Nd161 **e = &lbl_80200004[idx + lvl * w];
                    if (*e == q) {
                        *e = n;
                    }
                    goto found;
                }
            }
        }
    } else {
        lbl_80200004[idx + lvl * w] = n;
    }
    slot = idx + lvl * (lbl_801FFFC8 + 1);
    do {
        q = lbl_80200004[slot];
        if (q != NULL) {
            goto found;
        }
        slot--;
    } while (idx-- != 0);
    n->next = lbl_80200000[lvl];
    lbl_80200000[lvl] = n;
    n->prev = NULL;
    goto done;
found:
    n->next = q->next;
    q->next = n;
    n->prev = q;
done:
    if (n->next != NULL) {
        n->next->prev = n;
    }
    n->next0 = type->head;
    type->head = n;
    if (lbl_801FC338[0].a) {
        if (n->prev == lbl_801FFFF8 && n->next == lbl_801FFFF0 && lvl == lbl_801FFFF4) {
            lbl_801FFFF0 = n;
        }
    }
}

void fn_80161DDC(Nd161 *n) {
    extern u8 lbl_801FC338[];
    extern u8 lbl_801FFFC8;
    extern Nd161 *lbl_801FFFF0;
    extern Nd161 **lbl_80200000;
    extern Nd161 **lbl_80200004;
    s32 idx = n->type->idx;
    u8 lvl = n->lvl;
    if (((lbl_801FC338[0] >> 7) & 1) && n == lbl_801FFFF0) {
        lbl_801FFFF0 = n->next;
    }
    if (n == lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)]) {
        Nd161 *p = n->prev;
        if (p != NULL && p->type->idx == idx) {
            lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)] = p;
        } else {
            lbl_80200004[idx + lvl * (lbl_801FFFC8 + 1)] = NULL;
        }
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_80200000[lvl] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
}

void fn_80161EA0(Nd161 *n) {
    Ty161 *t = n->type;
    Nd161 *p;
    fn_80161DDC(n);
    if (t->head == n) {
        t->head = n->next0;
    } else {
        p = t->head;
        while (p->next0 != n) p = p->next0;
        p->next0 = n->next0;
    }
}

void *fn_80161F10(s32 arg0, s32 arg1, u8 arg2) {
    extern char lbl_801A7C30[];
    extern char lbl_801FC30C[];
    extern u8 lbl_801FF3C8;
    extern u8 lbl_801FFFC8;
    extern void fn_80161C7C(void *, int);
    s32 pad[2];
    char *file = lbl_801A7C30;
    Obj161F10 *p = (Obj161F10 *)fn_80154220(lbl_801FC30C);
    if (p == NULL) {
        fn_801615F4(file, 0x1F, &lbl_801FF3C8);
    }
    if (arg2 > (&lbl_801FFFC8)[2]) {
        fn_801615F4(file, 0xD8, file + 0xC);
    }
    p->unkC = arg2;
    p->b = 0;
    p->a = p->b;
    p->c = 3;
    p->x10 = arg0;
    p->x14 = arg1;
    fn_80161C7C(p, 3);
    return p;
}

extern Fl161 lbl_801FC338[];
extern u8 lbl_801FC30C[];
extern Nd161 *lbl_801FFFF8;
void fn_80161FDC(Nd161 *n) {
    Ty161 *t;
    Nd161 *p;
    if (!lbl_801FC338[0].a && n == lbl_801FFFF8) {
        lbl_801FC338[0].c = 1;
        return;
    }
    t = n->type;
    fn_80161DDC(n);
    p = t->head;
    if (p == n) {
        t->head = n->next0;
    } else {
        while (p->next0 != n) p = p->next0;
        p->next0 = n->next0;
    }
    fn_80154378(lbl_801FC30C, (s32)n);
}

void fn_8016208C(Ty161 *t) {
    Nd161 *p = t->head;
    Nd161 *next;
    for (; p != NULL; p = next) {
        next = p->next0;
        if (!lbl_801FC338[0].a && p == lbl_801FFFF8) {
            lbl_801FC338[0].c = 1;
        } else {
            fn_80161EA0(p);
            fn_80154378(lbl_801FC30C, (s32)p);
        }
    }
}

void fn_80162114(N163 *n, N163 *p) {
    extern N163 **lbl_801FFFE8;
    extern N163 **lbl_801FFFEC;
    u8 i = n->idx;
    n->prev = p;
    if (p != NULL) {
        n->next = p->next;
        p->next = n;
    } else {
        n->next = lbl_801FFFEC[i];
        lbl_801FFFEC[i] = n;
    }
    if (n->next != NULL) {
        n->next->prev = n;
        return;
    }
    lbl_801FFFE8[i] = n;
}

Q170 *fn_80162170(s32 arg0, s32 id, s32 idx, s32 pri, Q170 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FC2E0[];
    extern u8 lbl_801FFFC8;
    extern Q170 **lbl_801FFFE8;
    extern Q170 **lbl_801FFFEC;
    Q170 *n;
    Q170 *p;
    Q170 *t;
    if ((u8)idx > lbl_801FFFC8) {
        fn_801615F4(lbl_801A7C68, 0xA8, lbl_801A7C74);
    }
    t = (Q170 *)fn_80154220(lbl_801FC2E0);
    n = t;
    if (t == NULL) {
        return NULL;
    }
    n->id = id;
    n->idx = idx;
    n->b3 = 0xFF;
    n->pri = pri;
    n->b5 = 0;
    n->b6 = 0xFF;
    n->b7 = 0xFF;
    n->x14 = 0;
    n->x10 = 0;
    n->x18 = 0;
    n->x1c = 0;
    n->x24 = 0;
    n->x20 = 0;
    n->x28 = 0;
    n->x2c = 0;
    n->x30 = 0;
    switch (arg0) {
    case 0:
        p = lbl_801FFFE8[n->idx];
        while (p != NULL && p->pri > n->pri) {
            p = p->prev;
        }
        fn_80162114((void *)n, (void *)p);
        break;
    case 1:
        p = lbl_801FFFEC[n->idx];
        while (p != NULL && p->pri < n->pri) {
            p = p->next;
        }
        if (p != NULL) {
            p = p->prev;
        } else {
            p = lbl_801FFFE8[n->idx];
        }
        fn_80162114((void *)n, (void *)p);
        break;
    case 2: {
        u8 i = n->idx;
        n->prev = ref;
        if (ref != NULL) {
            n->next = ref->next;
            ref->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    case 3: {
        Q170 *q = ref->prev;
        u8 i = n->idx;
        n->prev = q;
        if (q != NULL) {
            n->next = q->next;
            q->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    }
    return n;
}

void fn_801623A4(s32 arg0, s32 arg1, s32 arg2) {
    fn_80162170(0, arg0, arg1, arg2, 0);
}

void fn_801623DC(s32 arg0, s32 arg1, s32 arg2) {
    fn_80162170(1, arg0, arg1, arg2, 0);
}

void fn_80162414(s32 arg0, void *arg1) {
    M2C_UNK fn_80162170(M2C_UNK, s32, u8, u8, void *);
    fn_80162170(2, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void fn_80162448(s32 arg0, void *arg1) {
    fn_80162170(3, arg0, M2C_FIELD(arg1, u8 *, 2), M2C_FIELD(arg1, u8 *, 4), arg1);
}

void fn_8016247C(N163 *n) {
    extern N163 *lbl_801FFFDC;
    extern N163 **lbl_801FFFE8;
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FC2E0[];
    extern void fn_80163310();
    extern void fn_80163238();
    extern int fn_80162C3C();
    if (!lbl_801FC338[0].a && n == lbl_801FFFDC) {
        lbl_801FC338[0].b = 1;
        return;
    }
    fn_80163310(n);
    fn_80163238(n);
    fn_8016208C((Ty161 *)n);
    if (n->pad != 0xFF) {
        fn_80162C3C(n);
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFFEC[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        lbl_801FFFE8[n->idx] = n->prev;
    }
    fn_80154378(lbl_801FC2E0, (s32)n);
}

void fn_80162568(s32 arg0, Q568 *n, u8 idx, u8 pri, Q568 *ref) {
    extern char lbl_801A7C68[];
    extern char lbl_801A7C74[];
    extern u8 lbl_801FFFC8;
    extern Q568 *lbl_801FFFDC;
    extern Q568 **lbl_801FFFE8;
    extern Q568 **lbl_801FFFEC;
    extern s32 lbl_801FFFFC;
    extern void fn_80161C7C(void *);
    extern void fn_80161DDC(void *);
    extern void fn_80162114(void *, void *);
#define FL ((Fl388 *)lbl_801FC338)
    s32 pad[2];
    L568 *head;
    L568 *p;
    L568 *nx;
    s32 old;
    s32 new_;
    s32 s;

    if (idx > lbl_801FFFC8) {
        fn_801615F4(lbl_801A7C68, 0x19F, lbl_801A7C74);
    }
    if (!FL->a && n == lbl_801FFFDC) {
        FL->d = 1;
        FL->x4 = arg0;
        FL->x8 = idx;
        FL->x9 = pri;
        FL->xC = (s32)ref;
        return;
    }
    p = (L568 *)n->list;
    head = NULL;
    while (p != NULL) {
        fn_80161DDC(p);
        nx = p->next0;
        p->next0 = head;
        head = p;
        p = nx;
    }
    n->list = NULL;
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFFEC[n->idx] = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        lbl_801FFFE8[n->idx] = n->prev;
    }
    n->idx = idx;
    n->pri = pri;
    switch (arg0) {
    case 0: {
        Q568 *q = lbl_801FFFE8[n->idx];
        while (q != NULL && q->pri > n->pri) {
            q = q->prev;
        }
        fn_80162114(n, q);
        break;
    }
    case 1: {
        Q568 *q = lbl_801FFFEC[n->idx];
        while (q != NULL && q->pri < n->pri) {
            q = q->next;
        }
        if (q != NULL) {
            q = q->prev;
        } else {
            q = lbl_801FFFE8[n->idx];
        }
        fn_80162114(n, q);
        break;
    }
    case 2: {
        u8 i = n->idx;
        n->prev = ref;
        if (ref != NULL) {
            n->next = ref->next;
            ref->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    case 3: {
        Q568 *r = ref->prev;
        u8 i = n->idx;
        n->prev = r;
        if (r != NULL) {
            n->next = r->next;
            r->next = n;
        } else {
            n->next = lbl_801FFFEC[i];
            lbl_801FFFEC[i] = n;
        }
        if (n->next != NULL) {
            n->next->prev = n;
        } else {
            lbl_801FFFE8[i] = n;
        }
        break;
    }
    }
    s = lbl_801FFFFC;
    new_ = (s == 0) ? 2 : s - 1;
    old = (new_ == 0) ? 2 : new_ - 1;
    p = head;
    while (p != NULL) {
        nx = p->next0;
        fn_80161C7C(p);
        if (((p->f >> 4) & 3) == old) {
            p->f = (p->f & ~0x30) | ((new_ << 4) & 0x30);
        }
        p = nx;
    }
#undef FL
}

void fn_80162874(void *arg0, s32 arg1) {
    extern u8 *lbl_801FFFE0;
    N162 *n = arg0;
    N162 *p = (N162 *)arg1;
    u8 i = n->idx;
    n->prev = p;
    if (p != 0) {
        n->next = p->next;
        p->next = n;
    } else {
        int off = i * 4;
        n->next = *(N162 **)(lbl_801FFFE4 + off);
        *(N162 **)(lbl_801FFFE4 + off) = n;
    }
    if (n->next != 0) {
        n->next->prev = n;
        return;
    }
    *(N162 **)(lbl_801FFFE0 + n->idx * 4) = n;
}

void fn_801628D4(N164 *n, s32 val, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } lbl_801FFFC8;
    extern N164 **lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80162874(N164 *);
    N164 *p;
    s32 pad[2];
    if (idx > lbl_801FFFC8.b) {
        fn_801615F4(lbl_801A7CA0, 0xA7, lbl_801A7CB0);
    }
    n->val = val;
    n->idx = idx;
    n->prio = prio;
    p = lbl_801FFFE0[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    fn_80162874(n);
}

void fn_80162990(N8016 *arg0, s32 arg1, u8 arg2, u8 arg3) {
    extern void fn_80162874(void *, s32);
    extern void fn_801615F4(void *, int, void *);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    N8016 *n;
    if (arg2 > (&lbl_801FFFC8)[1]) {
        fn_801615F4(lbl_801A7CA0, 0xCD, lbl_801A7CB0);
    }
    arg0->x1C = arg1;
    arg0->b3 = arg2;
    arg0->b5 = arg3;
    for (n = *(N8016 **)(lbl_801FFFE4 + arg0->b3 * 4); n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162A64(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2);
}

void fn_80162A9C(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2->next);
}

void fn_80162AD4(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    u8 lvl = (&lbl_801FFFC8)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    for (n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162B3C(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    s32 off;
    u8 lvl = (&lbl_801FFFC8)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    off = arg0->b3 * 4;
    for (n = *(N8016 **)(lbl_801FFFE4 + off); n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + off);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162BBC(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    u8 lvl = (&lbl_801FFFC8)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2);
}

void fn_80162BFC(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    u8 lvl = (&lbl_801FFFC8)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2->next);
}

void fn_80162C3C(void *p, u8 unused) {
    N162C *n = p;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CDC[];
    if (n->b3 == 0xFF) {
        fn_801615F4(lbl_801A7CA0, 0x19F, lbl_801A7CDC);
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        *(N162C **)(lbl_801FFFE4 + n->b3 * 4) = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        *(N162C **)(lbl_801FFFE0 + n->b3 * 4) = n->prev;
    }
    n->b3 = 0xFF;
    n->b5 = 0;
    n->prev = NULL;
    n->next = NULL;
}

void fn_80162CF8(N164 *n, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } lbl_801FFFC8;
    extern N164 **lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80162874(N164 *);
    extern void fn_80162C3C();
    N164 *p;
    s32 pad[2];
    if (idx > lbl_801FFFC8.b) {
        fn_801615F4(lbl_801A7CA0, 0x1F7, lbl_801A7CB0);
    }
    fn_80162C3C(n);
    n->idx = idx;
    n->prio = prio;
    p = lbl_801FFFE0[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    fn_80162874(n);
}

void fn_80162DAC(N8016 *arg0, u8 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *);
    extern void fn_801615F4(void *, int, void *);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    N8016 *n;
    s32 pad[2];
    if (arg1 > (&lbl_801FFFC8)[1]) {
        fn_801615F4(lbl_801A7CA0, 0x217, lbl_801A7CB0);
    }
    fn_80162C3C(arg0);
    arg0->b3 = arg1;
    arg0->b5 = arg2;
    n = *(N8016 **)(lbl_801FFFE4 + arg0->b3 * 4);
    while (n != NULL && n->b5 < arg0->b5) {
        n = n->prev;
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162E78(u8 *arg0, u8 *arg1) {
    extern int fn_80162C3C();
    extern int fn_80162874();
    u8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = arg1[3];
    fn_80162C3C(arg0, arg1);
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, arg1);
}

void fn_80162EDC(N8016 *arg0, N8016 *arg1) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *);
    u8 b, a;
    s32 pad[4];
    a = arg1->b5;
    b = arg1->b3;
    fn_80162C3C(arg0);
    arg0->b3 = b;
    arg0->b5 = a;
    fn_80162874(arg0, (s32)arg1->next);
}

void fn_80162F40(N8016 *arg0, u8 arg1) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *, u8);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    s32 pad[2];
    u8 b = (&lbl_801FFFC8)[1] + 1;
    fn_80162C3C(arg0, arg1);
    arg0->b3 = b;
    arg0->b5 = arg1;
    for (n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162FCC(N8016 *arg0, u8 arg1) {
    extern void fn_80162874(void *, s32);
    extern int fn_80162C3C();
    extern u8 lbl_801FFFC8;
    extern N8016 **lbl_801FFFE0;
    N8016 *n;
    u8 b;
    u8 pad[8];
    b = (&lbl_801FFFC8)[1] + 1;
    fn_80162C3C(arg0);
    arg0->b3 = b;
    arg0->b5 = arg1;
    n = ((N8016 **)lbl_801FFFE4)[arg0->b3];
    while (n != NULL && n->b5 < arg0->b5) {
        n = n->prev;
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = lbl_801FFFE0[arg0->b3];
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80163070(u8 *arg0, u8 *arg1) {
    extern M2C_UNK lbl_801FFFC8;
    extern int fn_80162C3C();
    extern int fn_80162874();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&lbl_801FFFC8, u8 *, 1) + 1;
    fn_80162C3C(arg0, M2C_FIELD(&lbl_801FFFC8, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, arg1);
}

void fn_801630DC(u8 *arg0, u8 *arg1) {
    extern M2C_UNK lbl_801FFFC8;
    extern int fn_80162C3C();
    extern int fn_80162874();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&lbl_801FFFC8, u8 *, 1) + 1;
    fn_80162C3C(arg0, M2C_FIELD(&lbl_801FFFC8, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, *(s32 *)(arg1 + 0x14));
}

extern N163 **lbl_801FFFEC;
extern void fn_80162C3C(void *, u8);
extern void fn_80162874(void *, s32);
extern char lbl_801A7D08[];
extern char lbl_801A7D18[];
N163 *fn_80163148(u16 id, u8 idx) {
    extern N163 **lbl_801FFFEC;
    N163 *n = lbl_801FFFEC[idx];
    while (n != 0) {
        if (n->id == id) {
            break;
        }
        n = n->next;
    }
    return n;
}

static inline N163 *fn_8016317C_find(N163 *n, u16 id) {
    while (n != 0) {
        if (n->id == id) {
            break;
        }
        n = n->next;
    }
    return n;
}

void fn_8016317C(u16 id) {
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    N163 *n;
    for (i = 0; i <= (s32)lbl_801FFFC8; i++) {
        n = lbl_801FFFEC[(u8)i];
        while (n) {
            if (n->id == (unsigned)id) {
                return;
            }
            n = n->next;
        }
    }
}

void fn_801631CC(u8 *arg0, u8 arg1, s32 arg2) {
    extern int fn_801615F4();
    extern char lbl_801A7D08[];
    extern char lbl_801A7D18[];
    if (arg0[6] != 0xFF) {
        fn_801615F4(lbl_801A7D08, 0x2A, lbl_801A7D18);
    }
    arg0[6] = arg1;
    *(s32 *)(arg0 + 0x28) = arg2;
}

void fn_80163238(u8 *arg0) {
    extern void **lbl_801FFFD0;
    u8 idx = arg0[6];
    if (idx != 0xFF) {
        ((void (*)(void *))lbl_801FFFD0[idx])(*(void **)(arg0 + 0x28));
        arg0[6] = 0xFF;
        *(void **)(arg0 + 0x28) = NULL;
    }
}

void fn_80163294(u8 *arg0, u8 arg1, s32 arg2, s32 arg3) {
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A7D40[];
    extern char lbl_801A7D50[];
    if (arg0[7] != 0xFF) {
        fn_801615F4(lbl_801A7D40, 0x28, lbl_801A7D50);
    }
    arg0[7] = arg1;
    *(s32 *)(arg0 + 0x2C) = arg3;
    *(s32 *)(arg0 + 0x30) = arg2;
}

void fn_80163310(u8 *arg0) {
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801A7D40[];
    extern char lbl_801A7D80[];
    if (arg0[7] != 0xFF) {
        if (*(void (**)(void *))(arg0 + 0x30) == NULL) {
            fn_801615F4(lbl_801A7D40, 0x63, lbl_801A7D80);
        }
        (*(void (**)(void *))(arg0 + 0x30))(*(void **)(arg0 + 0x2C));
        arg0[7] = 0xFF;
        *(void **)(arg0 + 0x2C) = NULL;
    }
}

void fn_80163388(void) {
    extern u8 lbl_801FFFC8;
    extern s32 lbl_801FFFDC;
    extern Nd388 *lbl_801FFFF0;
    extern s32 lbl_801FFFF4;
    extern s32 lbl_801FFFFC;
    extern Nd388 **lbl_80200000;
    extern void fn_80162568(s32, s32, u8, u8, s32);
#define FL ((Fl388 *)lbl_801FC338)
    s32 i;
    Nd388 *n;

    lbl_801FFFFC++;
    if (lbl_801FFFFC > 2) {
        lbl_801FFFFC = 0;
    }
    for (i = 0; i <= (s32)(&lbl_801FFFC8)[2]; i++) {
        lbl_801FFFF4 = i;
        for (n = lbl_80200000[i]; n != NULL; n = lbl_801FFFF0) {
            lbl_801FFFF0 = n->next;
            if (n->stamp != lbl_801FFFFC) {
                n->stamp = lbl_801FFFFC;
                if (!n->f0 && !n->f1) {
                    lbl_801FFFDC = n->arg;
                    lbl_801FFFF8 = (Nd161 *)n;
                    n->fn(n->arg);
                    lbl_801FFFF0 = n->next;
                    if (*(u32 *)FL != 0) {
                        FL->a = 1;
                        if (FL->b) {
                            fn_8016247C((void *)n->arg);
                        } else {
                            if (FL->d) {
                                fn_80162568(FL->x4, n->arg, FL->x8, FL->x9, FL->xC);
                            }
                            if (FL->c) {
                                fn_80161FDC((void *)n);
                            }
                        }
                        *(u32 *)FL = 0;
                    }
                    lbl_801FFFDC = 0;
                    lbl_801FFFF8 = NULL;
                }
            }
        }
    }
#undef FL
}

extern s32 lbl_801A7DA0[];
s32 fn_80163504(s32 arg0) {
    return lbl_801A7DA0[arg0];
}

void fn_8016351C(char *arg0, u32 arg1) {
    void *old;
    s32 off;
    u64 bits;
    Node8016360C *o;
    s32 i;
    i = 0;
    while (arg1 != 0) {
        if (arg1 & 1) {
            bits = *(u64 *)(arg0 + 0x20);
            off = 0;
            while (bits != 0) {
                if (bits & 1) {
                    o = *(Node8016360C **)(lbl_801FFFE4 + off);
                    while (o != NULL) {
                        if (o->cb != NULL) {
                            old = lbl_801FFFD4;
                            lbl_801FFFD4 = o;
                            o->cb(o, i);
                            lbl_801FFFD4 = old;
                        }
                        o = o->next;
                    }
                }
                off += 4;
                bits = fn_800EC534(bits, 1);
            }
        }
        arg1 >>= 1;
        i++;
    }
}

void fn_8016360C(void) {
    extern M2C_UNK lbl_801FFFC8;
    extern Node8016360C *lbl_801FFFD8;
    extern u8 *lbl_801FFFE4;
    Node8016360C *temp_r31;
    Node8016360C *var_r30;
    Node8016360C **p;

    p = (Node8016360C **) lbl_801FFFE4 + M2C_FIELD(&lbl_801FFFC8, u8 *, 1);
    var_r30 = *++p;
    for (; var_r30 != NULL; var_r30 = var_r30->next) {
        if (var_r30->cb != NULL) {
            temp_r31 = lbl_801FFFD8;
            lbl_801FFFD8 = var_r30;
            var_r30->cb(var_r30, 0);
            lbl_801FFFD8 = temp_r31;
        }
    }
}

void fn_8016368C(void *arg0) {
    M2C_UNK fn_80141220();
    M2C_UNK fn_80141BF4(s32);
    fn_80141BF4(M2C_FIELD(arg0, s32 *, 0x28));
    fn_80145108();
    fn_80141220();
}
#pragma dont_inline reset
void fn_801636B8(void *arg0, s32 arg1) {
    M2C_UNK fn_8014B3A4(s32, M2C_UNK, s32, M2C_UNK);
    s32 fn_80163504(s32);
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x28);
    fn_8014B3A4(temp_r31, 0, fn_80163504(arg1), 0);
}

extern s32 lbl_801FF3D0;
extern s32 lbl_801FF3D4;
extern void *lbl_801FFFD4;
extern u64 fn_800EC534(u64, s32);
extern void fn_80119668(int, int, int);
extern char lbl_801A7D40[];
extern char lbl_801A7D50[];
extern char lbl_801A7D80[];
void fn_801636FC(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void fn_8016379C(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void fn_8016383C(s32 arg0) {
    s8 fn_80163884(s32, char *);
    extern char lbl_801A7DC0[];
    extern s8 lbl_80200008;
    extern s8 lbl_80200009;
    extern s8 lbl_8020000A;
    extern s8 lbl_8020000B;
    s8 v;

    v = fn_80163884(arg0, lbl_801A7DC0);
    lbl_8020000B = v;
    lbl_8020000A = ++v;
    lbl_80200009 = v++;
    lbl_80200008 = v;
}

s32 fn_80163884(char *arg0, LNode *arg1) {
    LNode **p = (LNode **)(arg0 + 4);
    s32 sum = 0;
    while (*p != NULL) {
        sum += (*p)->val;
        p = (LNode **)*p;
    }
    *p = arg1;
    (*p)->next = NULL;
    return sum;
}

void fn_801638BC(void *arg0) {
    typedef struct { s32 a; s32 b; } P8;
    *(P8 *)arg0 = *(P8 *)&lbl_801FF3D0;
}

void fn_801638D0(L163Cfg *cfg) {
    extern L163Pair lbl_801FFFC8;
    extern u32 *lbl_801FFFD0;
    extern s32 lbl_801FFFD8, lbl_801FFFDC, lbl_801FFFFC;
    extern s32 *lbl_801FFFE0, *lbl_801FFFE8, *lbl_80200000, *lbl_80200004;
    extern u8 lbl_801FC2E0[], lbl_801FC30C[];
    s32 i, j, n, k;
    L163Node *p;
    fn_8016383C((s32)cfg);
    lbl_801FFFC8 = *(L163Pair *)cfg;
    lbl_801FFFEC = (N163 **)fn_80157BD0((cfg->a + 1) * 4);
    lbl_801FFFE8 = (s32 *)fn_80157BD0((cfg->a + 1) * 4);
    for (i = 0; i < cfg->a + 1; i++) {
        lbl_801FFFE8[i] = 0;
        lbl_801FFFEC[i] = 0;
    }
    lbl_801FFFE4 = (u8 *)fn_80157BD0((cfg->b + 2) * 4);
    lbl_801FFFE0 = (s32 *)fn_80157BD0((cfg->b + 2) * 4);
    for (i = 0; i < cfg->b + 2; i++) {
        lbl_801FFFE0[i] = 0;
        ((s32 *)lbl_801FFFE4)[i] = 0;
    }
    lbl_80200000 = (s32 *)fn_80157BD0((cfg->c + 1) * 4);
    for (i = 0; i < cfg->c + 1; i++) {
        lbl_80200000[i] = 0;
    }
    lbl_80200004 = (s32 *)fn_80157BD0((cfg->a + 1) * ((cfg->c + 1) * 4));
    for (i = 0; i < (cfg->c + 1) * (cfg->a + 1); i++) {
        lbl_80200004[i] = 0;
    }
    fn_801543A0(lbl_801FC2E0, 0x38, 4);
    fn_801543A0(lbl_801FC30C, 0x18, 4);
    n = 0;
    for (p = cfg->list; p != NULL; p = p->next) {
        n += p->cnt;
    }
    if (n != 0) {
        lbl_801FFFD0 = (u32 *)fn_80157BD0(n * 4);
        k = 0;
        for (p = cfg->list; p != NULL; p = p->next) {
            for (j = 0; j < p->cnt; j++) {
                lbl_801FFFD0[k] = p->vals[j];
                k++;
            }
        }
    } else {
        lbl_801FFFD0 = 0;
    }
    lbl_801FFFFC = 0;
    lbl_801FFFDC = 0;
    lbl_801FFFF8 = 0;
    *(s32 *)lbl_801FC338 = 0;
    lbl_801FFFD8 = 0;
    lbl_801FFFD4 = 0;
}

void fn_80163B40(u8 *arg0, f32 x, f32 y, f32 w, f32 h) {
    extern void fn_80119668(int, int, int);
    f32 x2, y2;
    u8 r0, r4, r5, r6;
    fn_80119668(0x80, 0, 4);
    x2 = x + w;
    *(volatile f32 *)0xCC008000 = x;
    y2 = y + h;
    *(volatile f32 *)0xCC008000 = y;
    r6 = arg0[3];
    r5 = arg0[2];
    r4 = arg0[1];
    r0 = arg0[0];
    *(volatile u8 *)0xCC008000 = r0;
    *(volatile u8 *)0xCC008000 = r4;
    *(volatile u8 *)0xCC008000 = r5;
    *(volatile u8 *)0xCC008000 = r6;
    *(volatile f32 *)0xCC008000 = x2;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile u8 *)0xCC008000 = r0;
    *(volatile u8 *)0xCC008000 = r4;
    *(volatile u8 *)0xCC008000 = r5;
    *(volatile u8 *)0xCC008000 = r6;
    *(volatile f32 *)0xCC008000 = x2;
    *(volatile f32 *)0xCC008000 = y2;
    *(volatile u8 *)0xCC008000 = r0;
    *(volatile u8 *)0xCC008000 = r4;
    *(volatile u8 *)0xCC008000 = r5;
    *(volatile u8 *)0xCC008000 = r6;
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y2;
    *(volatile u8 *)0xCC008000 = r0;
    *(volatile u8 *)0xCC008000 = r4;
    *(volatile u8 *)0xCC008000 = r5;
    *(volatile u8 *)0xCC008000 = r6;
}

f32 fn_80163C24(int ch, s32 *cp, f32 px, f32 py) {
    u8 *c = (u8 *)cp;
    int idx;
    u8 *p;
    int i;
    if (ch >= '0' && ch <= '9') {
        idx = ch - '0';
    } else if (ch >= 'A' && ch <= 'Z') {
        idx = ch - 55;
    } else if (ch >= 'a' && ch <= 'z') {
        idx = ch - 87;
    } else {
        switch (ch) {
        case '.': {
            f32 sx, sy, x, y;
            u8 r0, r4, r5, r6;
            fn_80119668(0xB8, 0, 1);
            sx = lbl_801FF3D8;
            x = 0.3 * sx + px;
            sy = lbl_801FF3DC;
            y = 0.9 * sy + py;
            *(volatile f32 *)0xCC008000 = x;
            *(volatile f32 *)0xCC008000 = y;
            r6 = c[3]; r5 = c[2]; r4 = c[1]; r0 = c[0];
            *(volatile u8 *)0xCC008000 = r0;
            *(volatile u8 *)0xCC008000 = r4;
            *(volatile u8 *)0xCC008000 = r5;
            *(volatile u8 *)0xCC008000 = r6;
            return sx;
        }
        case ':': {
            f32 sx, sy;
            f64 k3 = 0.3;
            f64 k7 = 0.7;
            u8 r0, r4, r5, r6;
            fn_80119668(0xB8, 0, 2);
            sx = lbl_801FF3D8;
            sy = lbl_801FF3DC;
            *(volatile f32 *)0xCC008000 = k3 * sx + px;
            *(volatile f32 *)0xCC008000 = k3 * sy + py;
            r6 = c[3]; r5 = c[2]; r4 = c[1]; r0 = c[0];
            *(volatile u8 *)0xCC008000 = r0;
            *(volatile u8 *)0xCC008000 = r4;
            *(volatile u8 *)0xCC008000 = r5;
            *(volatile u8 *)0xCC008000 = r6;
            *(volatile f32 *)0xCC008000 = k3 * sx + px;
            *(volatile f32 *)0xCC008000 = k7 * sy + py;
            *(volatile u8 *)0xCC008000 = r0;
            *(volatile u8 *)0xCC008000 = r4;
            *(volatile u8 *)0xCC008000 = r5;
            *(volatile u8 *)0xCC008000 = r6;
            return sx;
        }
        case '-': idx = 36; break;
        case '_': idx = 37; break;
        case '~': idx = 38; break;
        case '>': idx = 39; break;
        case '/': idx = 40; break;
        case '(': idx = 41; break;
        case ')': idx = 42; break;
        case ',': idx = 43; break;
        case '<': idx = 44; break;
        case '+': idx = 45; break;
        case '$': idx = 46; break;
        default:
            return lbl_801FF3D8;
        }
    }
    p = lbl_801A7DD0[idx];
    for (i = 0; i < 41 && p[i] != 0xFF; ) {
        u8 a = p[i++];
        u8 b = p[i++];
        u8 r0, r4, r5, r6;
        f32 sx, sy, ax, ay, bx, by;
        fn_80119668(0xA8, 0, 2);
        sx = lbl_801FF3D8;
        sy = lbl_801FF3DC;
        ax = (f32)(a >> 4);
        ay = (f32)(a & 0xF);
        bx = (f32)(b >> 4);
        by = (f32)(b & 0xF);
        *(volatile f32 *)0xCC008000 = sx * (0.11f * ax) + px;
        *(volatile f32 *)0xCC008000 = sy * (0.11f * ay) + py;
        r5 = c[3]; r4 = c[2]; r6 = c[1]; r0 = c[0];
        *(volatile u8 *)0xCC008000 = r0;
        *(volatile u8 *)0xCC008000 = r6;
        *(volatile u8 *)0xCC008000 = r4;
        *(volatile u8 *)0xCC008000 = r5;
        *(volatile f32 *)0xCC008000 = sx * (0.11f * bx) + px;
        *(volatile f32 *)0xCC008000 = sy * (0.11f * by) + py;
        *(volatile u8 *)0xCC008000 = r0;
        *(volatile u8 *)0xCC008000 = r6;
        *(volatile u8 *)0xCC008000 = r4;
        *(volatile u8 *)0xCC008000 = r5;
    }
    return lbl_801FF3D8;
}

extern f32 lbl_801FF3D8;
extern f32 lbl_801FF3DC;
extern u8 lbl_801FF3E0;
void fn_80163FC4(u8 arg0, f32 farg0, f32 farg1) {
    s32 sp14[12];
    lbl_801FF3D8 = farg0;
    lbl_801FF3DC = farg1;
    lbl_801FF3E0 = arg0;
    fn_801472A8();
    fn_8011DCDC(0);
    fn_8014428C(fn_80145108(), (s32)sp14);
    fn_8011DC60((s32)sp14, 0);
    fn_8013CCF0(lbl_801FF3E0, 5);
    fn_8013CEDC((lbl_801FF3E0 & 0x7F) << 1, 5);
    fn_8013CC18(0x68000002);
    fn_801189AC(0, 9, 0, 4, 0);
    fn_801189AC(0, 0xB, 1, 5, 0);
    fn_80118498(9, 1);
    fn_80118498(0xB, 1);
    fn_8013CD54(0);
}


#pragma always_inline on
static inline s32 hexdigit(s32 c) {
    s32 r = 0;
    if (c < 0x47) {
        if (c < 10) {
            if (c >= 0) r = c - 0x30;
        } else if (c >= 0x41) r = c - 0x37;
    } else if (c < 0x67) {
        if (c >= 0x61) r = c - 0x57;
    }
    return r;
}
#pragma always_inline reset
static inline s32 hexdigit2(s32 c) {
    if (c >= 0x47) {
        if (c < 0x67 && c >= 0x61) return c - 0x57;
        return 0;
    }
    if (c >= 10) {
        if (c >= 0x41) return c - 0x37;
        return 0;
    }
    if (c >= 0) return c - 0x30;
    return 0;
}
#define HX(dst, ch) { s32 c_ = (ch); \
    if (c_ >= 0x47) { if (c_ >= 0x67) dst = 0; else if (c_ >= 0x61) dst = c_ - 0x57; else dst = 0; } \
    else if (c_ >= 10) { if (c_ >= 0x41) dst = c_ - 0x37; else dst = 0; } \
    else if (c_ >= 0) dst = c_ - 0x30; else dst = 0; }
#define HEXV(dst, ch)                                                              \
    {                                                                              \
        s32 c_ = (ch);                                                             \
        do {                                                                       \
            if (c_ < 0x47) {                                                       \
                if (c_ < 10) { if (c_ >= 0) { dst = c_ - 0x30; break; } }          \
                else if (c_ >= 0x41) { dst = c_ - 0x37; break; }                   \
            } else if (c_ < 0x67) {                                                \
                if (c_ >= 0x61) { dst = c_ - 0x57; break; }                        \
            }                                                                      \
            dst = 0;                                                               \
        } while (0);                                                               \
    }

s32 fn_80164088(s8 *str, u8 *col, f32 x, f32 y) {
    s32 tmp;
    s32 *p = &tmp;
    s32 i;
    s32 lo, hi;
    u8 *s;
    if (str == NULL) return (s32)x;
    for (i = 0; str[i] != 0; i++) {
        if (str[i] != '\\') {
            tmp = *(s32 *)col;
            x += fn_80163C24(str[i], p, x, y);
        } else {
            i++;
            switch (str[i]) {
            case 'c':
            case 'C':
                s = (u8 *)str + i;
                HEXV(lo, s[2]);
                HEXV(hi, s[1]);
                col[0] = lo + hi * 16;
                HEXV(lo, s[4]);
                HEXV(hi, s[3]);
                col[1] = lo + hi * 16;
                HEXV(lo, s[6]);
                HEXV(hi, s[5]);
                col[2] = lo + hi * 16;
                i += 6;
                col[3] = 0xFF;
                break;
            }
        }
    }
    return (s32)x;
}

extern f32 lbl_80201E78;
extern f64 lbl_80201E80;
extern f64 lbl_80201E88;
extern f32 lbl_80201E90;
extern f32 lbl_80201E94;
static inline f32 sqrt_inl2(f32 d) {
    volatile f32 y;
    if (d > lbl_80201E78) {
        f64 r = __frsqrte(d);
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void fn_801643D8(Key801643D8 *p, f32 x0, f32 y0, f32 x1, f32 y1) {
    Col801643D8 c;
    s32 pad[2];
    if (p != NULL) {
        f32 dx = x1 - x0, dy = y1 - y0;
        f32 t;
        f32 x = x0, y = y0;
        while (1) {
            t = p->t;
            c = *(Col801643D8 *)p->c;
            p++;
            if (t < 0.0) break;
            fn_80119668(0xA8, 0, 2);
            *(volatile f32 *)0xCC008000 = x;
            *(volatile f32 *)0xCC008000 = y;
            *(volatile u8 *)0xCC008000 = c.r;
            *(volatile u8 *)0xCC008000 = c.g;
            *(volatile u8 *)0xCC008000 = c.b;
            *(volatile u8 *)0xCC008000 = c.a;
            x = (f32)((f64)t * (f64)dx + (f64)x0);
            y = (f32)((f64)t * (f64)dy + (f64)y0);
            *(volatile f32 *)0xCC008000 = x;
            *(volatile f32 *)0xCC008000 = y;
            *(volatile u8 *)0xCC008000 = c.r;
            *(volatile u8 *)0xCC008000 = c.g;
            *(volatile u8 *)0xCC008000 = c.b;
            *(volatile u8 *)0xCC008000 = c.a;
        }
    }
}

extern f32 lbl_80201E78;
extern f64 lbl_80201E80;
extern f64 lbl_80201E88;
extern f32 lbl_80201E90;
extern f32 lbl_80201E94;
static inline f32 sqrt_inl3(f32 d) {
    volatile f32 y;
    if (d > lbl_80201E78) {
        f64 r = __frsqrte(d);
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void fn_801644E8(u8 *arg0, f32 x0, f32 y0, f32 x1, f32 y1, f32 n) {
    extern void fn_80119668(int, int, int);
    f32 dx = x1 - x0;
    f32 dy = y1 - y0;
    f32 len = dx * dx + dy * dy;
    f32 nx, ny;
    f32 ax, ay, bx, by;
    s32 i;
    if (len > lbl_80201E78) {
        volatile f32 y;
        f64 r = __frsqrte(len);
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) len * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) len * (r * r)));
        r = lbl_80201E80 * r * (lbl_80201E88 - ((f64) len * (r * r)));
        y = (f32) ((f64) len * r);
        len = y;
    }
    nx = -dy / len;
    ny = -dx / len;
    fn_80119668(0xA8, 0, 2);
    *(volatile f32 *)0xCC008000 = x0;
    *(volatile f32 *)0xCC008000 = y0;
    i = 0;
    ax = lbl_80201E90 * nx;
    ay = lbl_80201E90 * ny;
    *(volatile u8 *)0xCC008000 = arg0[0];
    bx = lbl_80201E94 * nx;
    *(volatile u8 *)0xCC008000 = arg0[1];
    by = lbl_80201E94 * ny;
    *(volatile u8 *)0xCC008000 = arg0[2];
    *(volatile u8 *)0xCC008000 = arg0[3];
    *(volatile f32 *)0xCC008000 = x1;
    *(volatile f32 *)0xCC008000 = y1;
    *(volatile u8 *)0xCC008000 = arg0[0];
    *(volatile u8 *)0xCC008000 = arg0[1];
    *(volatile u8 *)0xCC008000 = arg0[2];
    *(volatile u8 *)0xCC008000 = arg0[3];
    for (; (f32)i <= n; i++) {
        fn_80119668(0xA8, 0, 2);
        *(volatile f32 *)0xCC008000 = x0;
        *(volatile f32 *)0xCC008000 = y0;
        *(volatile u8 *)0xCC008000 = arg0[0];
        *(volatile u8 *)0xCC008000 = arg0[1];
        *(volatile u8 *)0xCC008000 = arg0[2];
        *(volatile u8 *)0xCC008000 = arg0[3];
        if (i % 5 == 0) {
            *(volatile f32 *)0xCC008000 = x0 + ax;
            *(volatile f32 *)0xCC008000 = y0 + ay;
        } else {
            *(volatile f32 *)0xCC008000 = x0 + bx;
            *(volatile f32 *)0xCC008000 = y0 + by;
        }
        x0 += dx / n;
        y0 += dy / n;
        *(volatile u8 *)0xCC008000 = arg0[0];
        *(volatile u8 *)0xCC008000 = arg0[1];
        *(volatile u8 *)0xCC008000 = arg0[2];
        *(volatile u8 *)0xCC008000 = arg0[3];
    }
}

void fn_80164754(u32 arg0, s32 arg1) {
    ListNode80164 *prev = NULL;
    ListNode80164 *n = lbl_80200010;
    u32 *p;
    while (n != NULL) {
        u32 *d = n->data;
        if (arg0 == d[0]) {
            return;
        }
        if ((s32)d[1] <= arg1) {
            prev = n;
        }
        n = n->next;
    }
    p = (u32 *)fn_80157BD0(8);
    p[0] = arg0;
    p[1] = arg1;
    if (prev != NULL) {
        fn_80157948(prev, (int)p);
    } else {
        lbl_80200010 = fn_801579CC(lbl_80200010, p);
    }
}
#pragma auto_inline reset

extern ListNode80164 *lbl_80200010;
extern f32 lbl_801A7090[3];
extern f32 lbl_80200018, lbl_8020001C, lbl_80200020;
extern f32 lbl_80200024, lbl_80200028, lbl_8020002C;
extern s32 lbl_80200030, lbl_80200034, lbl_80200038;
extern f32 lbl_8020003C, lbl_80200040, lbl_80200044;
extern void fn_80164754(u32 arg0, s32 arg1);
extern ListNode80164 *fn_801579CC(ListNode80164 *, void *);
void fn_801647FC(u32 arg0) {
    fn_80164754(arg0, 0x80);
}

#pragma auto_inline off
void fn_80164820(u32 arg0) {
    ListNode80164 *n = lbl_80200010;
    ListNode80164 *prev = NULL;
    while (n != NULL) {
        u32 *d = n->data;
        if (arg0 == d[0]) {
            fn_80157B9C(d);
            if (prev != NULL) {
                prev->next = (ListNode80164 *)fn_80157B10((s32 *)n);
            } else {
                lbl_80200010 = (ListNode80164 *)fn_80157B10((s32 *)n);
            }
            return;
        }
        prev = n;
        n = n->next;
    }
}

void fn_801648A8(void) {
    Col801643D8 sp28 = {255, 255, 255, 255};
    Col801643D8 sp24, sp20;
    Col801643D8 sp1C, sp18, sp14, sp10, spC, sp8;
    Col801643D8 *q1C = &sp1C, *q18 = &sp18, *q14 = &sp14, *q10 = &sp10, *qC = &spC, *q8 = &sp8;
    f32 y;
    f32 step;
    s32 col = 0x3C;
    s32 first = 1;
    Lst801648A8 *l;
    y = 1.0f;
    step = y;
    for (l = (Lst801648A8 *)lbl_80200010; l != NULL; l = l->next) {
        Txt801648A8 *t = ((ObjF801648A8 *)l->obj)->f(l->obj);
        for (; t != NULL; t = t->next) {
            if (first != 0) {
                if (lbl_801FF3E8[3] != 0) {
                    fn_80163FC4(6, 10.0f, 10.0f);
                    sp1C = *(Col801643D8 *)lbl_801FF3E8;
                    fn_80163B40((u8 *)q1C, -10.0f, 5.0f, 620.0f, 10.0f);
                }
                first = 0;
            }
            switch (t->type) {
            case 0: {
                s8 *b = (s8 *)t;
                s32 n = 0;
                if ((s8 *)&t->p != NULL) {
                    s32 i = n;
                    s32 len = strlen((char *)&t->p);
                    for (; i < len; i++) {
                        if (b[i + 8] != '\\') {
                            n++;
                        } else {
                            s8 c = b[++i + 8];
                            if (c == 'c' || c == 'C') {
                                i += 6;
                            }
                        }
                    }
                }
                if (col + n > 0x3C) {
                    y -= step;
                    col = 0;
                    if (lbl_801FF3E8[3] != 0) {
                        sp18 = *(Col801643D8 *)lbl_801FF3E8;
                        fn_80163B40((u8 *)q18, -10.0f, 10.0f * y - 5.0f, 620.0f, 10.0f);
                    }
                }
                fn_80163FC4(6, 10.0f, 10.0f);
                sp14 = sp28;
                fn_80164088((s8 *)&t->p, (u8 *)q14, (f32)(col * 10), 10.0f * y);
                col = n + col + 2;
                break;
            }
            case 2: {
                f32 f;
                if (col != 0) {
                    y = y - 0.5;
                    if (lbl_801FF3E8[3] != 0) {
                        sp10 = *(Col801643D8 *)lbl_801FF3E8;
                        fn_80163B40((u8 *)q10, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                    }
                }
                fn_80163FC4(0x18, 10.0f, 10.0f);
                f = 10.0f * y + 2.0f;
                fn_801643D8((void *)t->p, 0.0f, f, 600.0f, f);
                col = 0x3C;
                break;
            }
            case 1: {
                Pair801648A8 *p = t->p;
                s32 sum = 0;
                while (p->cnt > 0) {
                    sum += p->cnt;
                    p++;
                }
                if (sum > 0) {
                    f32 yy, x;
                    if (col != 0) {
                        y = y - 0.5;
                        if (lbl_801FF3E8[3] != 0) {
                            spC = *(Col801643D8 *)lbl_801FF3E8;
                            fn_80163B40((u8 *)qC, -10.0f, 10.0f * y - 5.0f, 620.0f, 5.0f);
                        }
                    }
                    fn_80163FC4(0xC, 10.0f, 10.0f);
                    yy = 10.0f * y + 2.0f;
                    x = 0.0f;
                    for (p = t->p; p->cnt > 0; p++) {
                        f32 x0 = x;
                        sp8 = *(Col801643D8 *)&p->val;
                        x += (600.0f / (f32)sum) * (f32)p->cnt;
                        fn_801644E8((u8 *)q8, x0, yy, x, yy, (f32)p->cnt);
                    }
                    col = 0x3C;
                }
                break;
            }
            }
        }
    }
}

void fn_80164C90(void) {
    lbl_80200018 = lbl_801A7090[0];
    lbl_8020001C = lbl_801A7090[1];
    lbl_80200020 = lbl_801A7090[2];
    if (lbl_80200024 < lbl_801A7090[0] || lbl_80200030-- < 0) {
        lbl_80200024 = lbl_801A7090[0];
        lbl_80200030 = 0x3C;
    }
    if (lbl_80200028 < lbl_801A7090[1] || lbl_80200034-- < 0) {
        lbl_80200028 = lbl_801A7090[1];
        lbl_80200034 = 0x3C;
    }
    if (lbl_8020002C < lbl_801A7090[2] || lbl_80200038-- < 0) {
        lbl_8020002C = lbl_801A7090[2];
        lbl_80200038 = 0x3C;
    }
    if (lbl_8020003C < lbl_801A7090[0]) {
        lbl_8020003C = lbl_801A7090[0];
    }
    if (lbl_80200040 < lbl_801A7090[1]) {
        lbl_80200040 = lbl_801A7090[1];
    }
    if (lbl_80200044 < lbl_801A7090[2]) {
        lbl_80200044 = lbl_801A7090[2];
    }
}

void fn_80164D64(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF3F0;
    extern s32 lbl_801FF3F4;
    extern f32 lbl_8020003C;
    extern f32 lbl_80200040;
    extern f32 lbl_80200044;
    extern s32 lbl_80200048;
    extern f32 lbl_80201ED0;
    lbl_801FF3F0 = arg0;
    lbl_801FF3F4 = arg1;
    if (((s32) lbl_80200048 == 0) && (arg2 != 0)) {
        lbl_8020003C = lbl_80201ED0;
        lbl_80200040 = lbl_80201ED0;
        lbl_80200044 = lbl_80201ED0;
    }
    lbl_80200048 = arg2;
}

void *fn_80164D98(void) {
    extern char lbl_801FC348[];
    extern char lbl_801A8038[];
    extern char lbl_801A8090[];
    extern s32 lbl_801FF3F0, lbl_801FF3F4, lbl_801FF3F8, lbl_801FF3FC, lbl_801FF400, lbl_801FF404, lbl_801FF408, lbl_801FF40C;
    extern f32 lbl_80200018, lbl_8020001C, lbl_80200020, lbl_80200024, lbl_80200028, lbl_8020002C, lbl_8020003C, lbl_80200040, lbl_80200044;
    extern s32 lbl_80200048;
    extern f32 lbl_80201ED4, lbl_80201ED8;
    extern s32 fn_800ED4AC(char *, char *, ...);
    char *b = lbl_801FC348;
    s32 sp8[1];
    s32 n = 0;
    s32 k;
    s32 v;
    if (lbl_801FF3F0 != 0) {
        char *pa = b + 8;
        char *pc = b + 0xC;
        s32 cnt = lbl_801FF3F0;
        *(s32 *)(b + 4) = 1;
        *(s32 *)(b + 8) = 1;
        k = 1;
        sp8[0] = lbl_801FF400;
        *(s32 *)(b + 0xC) = sp8[0];
        if (cnt > 1) {
            v = cnt - 1;
            if (v > 3) v = 3;
            *(s32 *)(pa + k * 8) = v;
            k = 2;
            *(s32 *)(pc + (k - 1) * 8) = lbl_801FF40C;
        }
        if (cnt > 4) {
            *(s32 *)(pa + k * 8) = cnt - 4;
            k++;
            *(s32 *)(pc + (k - 1) * 8) = lbl_801FF3FC;
        }
        *(s32 *)(pa + k * 8) = -1;
        *(char **)(b + 0) = b + 0x88;
        *(s32 *)(b + 0x8C) = 2;
        n = 4;
        *(f32 *)(b + 0x90) = lbl_80200020 / (f32)cnt;
        *(s32 *)(b + 0x94) = lbl_801FF404;
        *(f32 *)(b + 0x98) = (f32)(s32)(lbl_80201ED4 + lbl_80200020) / (f32)cnt;
        *(s32 *)(b + 0x9C) = lbl_801FF408;
        *(f32 *)(b + 0xA0) = lbl_80201ED8;
        *(char **)(b + 0x88) = b + 0x110;
        *(s32 *)(b + 0x114) = 2;
        *(f32 *)(b + 0x118) = lbl_8020001C / (f32)cnt;
        *(s32 *)(b + 0x11C) = lbl_801FF3F8;
        *(f32 *)(b + 0x120) = lbl_80201ED8;
        *(char **)(b + 0x110) = b + 0x198;
        *(s32 *)(b + 0x19C) = 2;
        *(f32 *)(b + 0x1A0) = lbl_80200018 / (f32)cnt;
        *(s32 *)(b + 0x1A4) = sp8[0];
        *(f32 *)(b + 0x1A8) = lbl_80201ED8;
        *(char **)(b + 0x198) = b + 0x220;
    }
    if (lbl_801FF3F4 != 0) {
        *(s32 *)(b + 4 + n * 0x88) = 0;
        fn_800ED4AC(b + n * 0x88 + 8, lbl_801A8038, lbl_80200018, lbl_8020001C, lbl_80200020, lbl_80200024, lbl_80200028, lbl_8020002C);
        *(char **)(b + n * 0x88) = b + (n + 1) * 0x88;
        n++;
        if (lbl_80200048 != 0) {
            *(s32 *)(b + 4 + n * 0x88) = 0;
            fn_800ED4AC(b + n * 0x88 + 8, lbl_801A8090, lbl_8020003C, lbl_80200040, lbl_80200044);
            *(char **)(b + n * 0x88) = b + (n + 1) * 0x88;
            n++;
        }
    }
    if (n == 0) return 0;
    *(s32 *)(b + n * 0x88 - 0x88) = 0;
    return b;
}

extern char lbl_801A80C0[];
extern void fn_800F8BAC(void *, int, void *, ...);
#pragma opt_propagation off
void fn_80165028(s32 arg0, u16 *arg1, s32 *arg2, s32 arg3, s32 *arg4) {
    extern u8 lbl_801FC678[];
    char *str = lbl_801A80C0;
    Tbl80165028 *t = (Tbl80165028 *)lbl_801FC678;
    if (arg4 != NULL && *arg4 != *arg2) {
        fn_800F8BAC(str, 0x56, str + 0xC);
    }
    t->a[arg0] = arg3;
    t->b[arg0] = *arg2;
    t->c[arg0] = arg2 + 1;
    if (arg4 != NULL) {
        t->d[arg0] = arg4 + 1;
    } else {
        t->d[arg0] = NULL;
    }
    switch (*arg1) {
    case 0:
        t->e[arg0] = ((s32 *)arg1)[1];
        t->f[arg0] = (u8 *)arg1 + 8;
        break;
    case 0x40: case 0x41: case 0x42: case 0x43: {
        s32 a = ((s32 *)arg1)[1];
        t->e[arg0] = ((s32 *)arg1)[2] + a;
        t->f[arg0] = (u8 *)arg1 + 0xC - a * 4;
        break;
    }
    default:
        fn_800F8BAC(str, 0x74, str + 0x3C);
        break;
    }
}
#pragma opt_propagation reset
void fn_80165148(u8 *arg0, s32 *arg1, s32 *arg2) {
    s32 start;
    u32 *tbl;
    u32 *e;
    s32 n;
    s32 i;
    u32 j;
    u32 *p;
    s32 end;

    switch (*(u16 *)arg0) {
    case 0:
        tbl = (u32 *)(arg0 + 8);
        end = *(s32 *)(arg0 + 4);
        start = 0;
        relocWords80165148(arg0, end);
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        start = *(s32 *)(arg0 + 4);
        end = *(s32 *)(arg0 + 8) + start;
        tbl = (u32 *)(arg0 + 0xC) - start;
        for (i = 0; i < *(s32 *)(arg0 + 8); i++) {
            s32 *q = (s32 *)arg0 + i;
            if (q[3] != 0) {
                q[3] += (s32)arg0;
            }
        }
        break;
    }
    for (i = start; i < end; i++) {
        if (tbl[i] != 0) {
            *(u32 *)(tbl[i] + 8) &= 0xF1FFFFFF;
            *(u32 *)(tbl[i] + 8) |= 0x08000000;
        }
    }
    n = arg1[0];
    for (i = 0; i < n; i++) {
        if (arg1[i + 1] != 0) {
            arg1[i + 1] += (s32)arg1;
        }
    }
    for (i = 0; i < n; i++) {
        if (arg1[i + 1] != 0) {
            for (j = 0; j < ((RelocEnt *)arg1[i + 1])->count; j++) {
                e = &((RelocEnt *)arg1[i + 1])->slots[j];
                if (*e != 0) {
                    *e += (u32)arg1;
                }
            }
            p = (u32 *)arg1[i + 1];
            if (p[1] == 8 || p[1] - 9 <= 1) {
                if (((RelocEnt *)p)->unk16 & 1) {
                    e = &((RelocEnt *)p)->slots[p[0]];
                    if (*e != 0) {
                        *e += (u32)arg1;
                    }
                } else if (((RelocEnt *)p)->unk14 != 0) {
                    for (j = p[0]; j < ((RelocEnt *)arg1[i + 1])->count + ((RelocEnt *)arg1[i + 1])->unk14; j++) {
                        e = &((RelocEnt *)arg1[i + 1])->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                } else {
                    for (j = p[0]; j < ((RelocEnt *)arg1[i + 1])->count * 2; j++) {
                        e = &((RelocEnt *)arg1[i + 1])->slots[j];
                        if (*e != 0) {
                            *e += (u32)arg1;
                        }
                    }
                }
            }
        }
    }
    if (arg2 != 0) {
        for (i = 0; i < n; i++) {
            if (arg2[i + 1] != 0) {
                arg2[i + 1] += (s32)arg2;
                p = (u32 *)arg2[i + 1];
                for (j = 0; j < p[0]; j++) {
                    if (p[j + 1] != 0) {
                        p[j + 1] += (u32)arg2;
                    }
                }
            }
        }
    }
}

void fn_801654D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK fn_80165028(s32, s32, s32, s32, s32);
    M2C_UNK fn_80165148(s32, s32, s32);
    if (arg0 < 0x40) {
        fn_80165148(arg1, arg2, arg4);
        fn_80165028(arg0, arg1, arg2, arg3, arg4);
    }
}

void fn_8016553C(void) {
    extern void fn_801708F0(void);
    extern u8 lbl_801FC678[];
    extern s32 lbl_80200050;
    Tbl80165028 *t = (Tbl80165028 *)lbl_801FC678;
    s32 i;
    s32 *e, *b, *f, *c, *d, *a;
    s32 pad[6];
    fn_801708F0();
    lbl_8020005E = 0;
    lbl_80200058 = 0;
    e = t->e; b = t->b; f = (s32 *)t->f; c = (s32 *)t->c; d = (s32 *)t->d; a = t->a;
    for (i = 8; i != 0; i--) {
        e[0] = 0; b[0] = 0; f[0] = 0; c[0] = 0; d[0] = 0; a[0] = 0;
        e[1] = 0; b[1] = 0; f[1] = 0; c[1] = 0; d[1] = 0; a[1] = 0;
        e[2] = 0; b[2] = 0; f[2] = 0; c[2] = 0; d[2] = 0; a[2] = 0;
        e[3] = 0; b[3] = 0; f[3] = 0; c[3] = 0; d[3] = 0; a[3] = 0;
        e[4] = 0; b[4] = 0; f[4] = 0; c[4] = 0; d[4] = 0; a[4] = 0;
        e[5] = 0; b[5] = 0; f[5] = 0; c[5] = 0; d[5] = 0; a[5] = 0;
        e[6] = 0; b[6] = 0; f[6] = 0; c[6] = 0; d[6] = 0; a[6] = 0;
        e[7] = 0; b[7] = 0; f[7] = 0; c[7] = 0; d[7] = 0; a[7] = 0;
        e += 8; b += 8; f += 8; c += 8; d += 8; a += 8;
    }
    lbl_80200050 = 0;
    ((s32 *)t)[0x180] = 0;
    ((s32 *)t)[0x181] = 0;
    ((s32 *)t)[0x182] = 0;
    ((s32 *)t)[0x183] = 0;
    ((s32 *)t)[0x184] = 0;
    ((s32 *)t)[0x185] = 0;
    ((s32 *)t)[0x186] = 0;
    ((s32 *)t)[0x187] = 0;
}

void fn_8016569C(void) {
    extern void fn_80165D98(void);
    extern void fn_8016A2A4(void);
    extern void fn_801709F8(void);
    extern void fn_80165FB4(void);
    extern u8 lbl_801FC678[];
    s32 pad[2];
    s32 i;
    s32 *e, *b, *f, *c, *d, *a;
    a = (s32 *)lbl_801FC678;
    fn_80165D98();
    fn_8016A2A4();
    fn_801709F8();
    e = (s32 *)lbl_801FC678 + 0x100; b = (s32 *)lbl_801FC678 + 0x40; f = (s32 *)lbl_801FC678 + 0x140; c = (s32 *)lbl_801FC678 + 0x80; d = (s32 *)lbl_801FC678 + 0xC0;
    for (i = 0; i < 8; i++) {
        e[0] = 0; b[0] = 0; f[0] = 0; c[0] = 0; d[0] = 0; a[0] = 0;
        e[1] = 0; b[1] = 0; f[1] = 0; c[1] = 0; d[1] = 0; a[1] = 0;
        e[2] = 0; b[2] = 0; f[2] = 0; c[2] = 0; d[2] = 0; a[2] = 0;
        e[3] = 0; b[3] = 0; f[3] = 0; c[3] = 0; d[3] = 0; a[3] = 0;
        e[4] = 0; b[4] = 0; f[4] = 0; c[4] = 0; d[4] = 0; a[4] = 0;
        e[5] = 0; b[5] = 0; f[5] = 0; c[5] = 0; d[5] = 0; a[5] = 0;
        e[6] = 0; b[6] = 0; f[6] = 0; c[6] = 0; d[6] = 0; a[6] = 0;
        e[7] = 0; b[7] = 0; f[7] = 0; c[7] = 0; d[7] = 0; a[7] = 0;
        e += 8; b += 8; f += 8; c += 8; d += 8; a += 8;
    }
    fn_80165FB4();
}

Obj801657 *fn_801657D4(s32 arg0, u8 a1, u32 a2, s32 a3, s32 a4, u32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, Par801657 *par, s32 flag) {
    extern void *fn_80170A94();
    extern u16 fn_80169FBC(void);
    extern void fn_80170720(void *, void *);
    extern void fn_80166628(void *, s32);
    extern f32 lbl_80201EE8;
    extern f32 lbl_80201EEC;
    Obj801657 *o = fn_80170A94();
    if (o == NULL) {
        return NULL;
    }
    if (par != NULL) {
        o->u1E = par->u1C;
    } else {
        o->u1E = fn_80169FBC();
    }
    o->u8C = 0;
    if (par != NULL && par->u54 != NULL) {
        fn_80170720(o, par->u54);
    }
    o->u8_ = a2;
    o->u1D = a1;
    o->u4 = a3;
    o->u9 = a4;
    o->u40 = f0;
    o->u44 = f1;
    o->u48 = f2;
    o->u2C = f3;
    o->u30 = f4;
    o->u34 = f5;
    o->u4C = f6;
    o->u38 = f7;
    o->u3C = f8;
    o->u2A = a6 + 1;
    o->u20 = a5;
    o->u26 = 0;
    o->u24 = 0;
    if (a7 != 0) {
        o->u4 |= 0x10;
    }
    o->u1A = (a5 != 0) ? 1 : 0;
    o->uA = 0;
    o->uB = 0xFF;
    o->u15 = 0xFF;
    o->u14 = 0xFF;
    o->u13 = 0xFF;
    o->u12 = 0xFF;
    o->u19 = 0;
    o->u18 = 0;
    o->u17 = 0;
    o->u16 = 0;
    o->u10 = 0;
    o->uE = 0;
    o->uC = 0;
    o->u6A = 0;
    o->u68 = 0;
    o->u56 = 0x33;
    o->u57 = 1;
    o->u58 = 0xFF;
    o->u78 = 0;
    o->u54 = 0;
    o->u5E = 0;
    o->u50 = o->u64 = lbl_80201EE8;
    o->u88 = par;
    if (par != NULL) {
        par->u50 = par->u50 + 1;
    }
    o->u59 = 0;
    o->u74 = 0;
    o->u5A = 0;
    o->u7C = 0xFF;
    o->u7D = 0xFF;
    o->u76 = 0;
    o->u5C = 0;
    o->u7E = 0xFF;
    o->u7F = 0xFF;
    o->u84 = lbl_80201EEC;
    o->u90 = 0;
    if (par != NULL && par->u58 != NULL && *par->u58 != NULL) {
        (*par->u58)(o);
    }
    o->u94 = 0;
    if (flag != 0) {
        fn_80166628(o, 0);
    }
    return o;
}

extern u8 lbl_801FC678[];
extern f32 lbl_80201EE8;
typedef s32 (*Fn801657D4)(s32, s32, s32, s32, u16, void *, u16, u16, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
#pragma scheduling off
s32 fn_80165A60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 fn_801657D4(s32, s32, s32, s32, u16, void *, u16, u16, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    extern u8 lbl_801FC678[];
    u8 *base = lbl_801FC678;
    u8 *tbl;
    N80165 *p;
    N80165B *q;
    u16 idx;
    u16 var;
    if (arg1 >= 8) {
        return 0;
    }
    if (arg2 >= 0x40) {
        return 0;
    }
    tbl = base + arg2 * 4;
    if (arg3 >= *(s32 *)(tbl + 0x400)) {
        return 0;
    }
    p = *(N80165 **)(*(u8 **)(tbl + 0x500) + arg3 * 4);
    if (p == NULL) {
        return 0;
    }
    idx = p->h2;
    q = *(N80165B **)(*(u8 **)(tbl + 0x200) + idx * 4);
    if (q != NULL) {
        var = q->h16;
    } else {
        var = 0;
    }
    return fn_801657D4(arg0, arg1, arg2, p->w8, idx, p->data3C, p->h6, var,
                       lbl_80201EE8, lbl_80201EE8, lbl_80201EE8, p->f14, p->f18, p->f1C, p->f2C, p->fC,
                       p->f10, 0, arg4);
}
#pragma scheduling reset
void fn_80165B48(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f) {
    extern void fn_801657D4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    fn_801657D4(0, a0, a1, a2, a3, a4, a5, a6, f1, f2, f3, f4, f5, f6, f7, f8, f, a7, 1);
}

#pragma scheduling off
s32 fn_80165BC8(s32 a, s32 b, s32 c) {
    extern s32 fn_801657D4(s32, s32, s32, s32, u16, void *, u16, u16, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
    u8 *tbl = lbl_801FC678;
    u8 *base;
    RO *o;
    u16 v;
    s32 *t;
    f32 z = lbl_80201EE8;
    if (a >= 8) return 0;
    if (b >= 0x40) return 0;
    base = tbl + b * 4;
    if (c >= *(s32 *)(base + 0x400)) return 0;
    o = ((RO **)*(s32 *)(base + 0x500))[c];
    if (o == NULL) return 0;
    t = ((s32 **)*(s32 *)(base + 0x200))[o->idx];
    if (t != NULL) v = *(u16 *)((u8 *)t + 0x16); else v = 0;
    return fn_801657D4(0, a, b, o->u8, o->idx, o->u3C, o->u6, v, z, z, z, o->u14, o->u18, o->u1C, o->u2C, o->uC, o->u10, 0, 1);
}
#pragma scheduling reset
void fn_80165CC0(Emitter *arg0) {
    extern Emitter *fn_80170C50(u8);
    extern void fn_8016601C(void *);
    extern void fn_80170798(void *);
    extern void fn_80170B7C(void *, void *);
    Emitter *prev = NULL;
    Emitter *cur;
    for (cur = fn_80170C50(arg0->id); cur != NULL; prev = cur, cur = cur->next) {
        if (cur == arg0) {
            if (arg0->own != NULL) {
                arg0->own->cnt--;
            }
            if (arg0->x8c != NULL) {
                fn_80170798(arg0);
            }
            fn_8016601C(cur);
            fn_80170B7C(cur, prev);
            if (arg0->own != NULL && arg0->own->vt != NULL && arg0->own->vt->cb != NULL) {
                arg0->own->vt->cb(arg0);
            }
            return;
        }
    }
}

struct PoolNode *next;
u8 pad[0x19];
u8 idx;
void fn_80165D98(void) {
    void **next;
    void **p;
    int i;
    int tmp[2];
    for (i = 0; i < 16; i++) {
        p = (void **)fn_80170C50(i);
        while (p != NULL) {
            next = (void **)*p;
            fn_80165CC0((Emitter *)p);
            p = next;
        }
    }
}

void fn_80165DF4(s32 idx, RefObj *obj) {
    RefObj **slot;
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    if (idx != 0) {
        slot = (RefObj **)((u8 *)lbl_801FCC78 + ((u32)idx << 2));
        if (*--slot != obj) {
            if (*slot != NULL) {
                fn_8014BAC8(obj);
            }
            *slot = obj;
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    fn_801615F4(lbl_801A8120, 0x5D, lbl_801A812C);
                }
            }
        }
    } else {
        slot = lbl_801FCC78;
        for (i = 0; i < 8; i++) {
            if (*slot == obj) {
                fn_8014BAC8(*slot);
                *slot = NULL;
            }
            slot++;
        }
    }
}

void fn_80165EF0(RefObj *obj, s32 idx) {
    s32 i;
    if (idx < 0 || idx > 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (lbl_801FCC78[i] == obj) {
            fn_8014BAC8(lbl_801FCC78[i]);
            lbl_801FCC78[i] = NULL;
        }
    }
    if (idx != 0) {
        lbl_801FCC78[idx - 1] = obj;
        if (obj != NULL) {
            obj->refs++;
            if (obj->refs == 0xFFFF) {
                fn_801615F4(lbl_801A8120, 0x5D, lbl_801A812C);
            }
        }
    }
}

void fn_80165FB4(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_801FCC78[i] != NULL) {
            fn_8014BAC8(lbl_801FCC78[i]);
            lbl_801FCC78[i] = NULL;
        }
    }
}

void fn_8016601C(u8 *arg0) {
    u32 flags = *(u32 *)(arg0 + 4);
    if (flags & 0x8000) {
        RefObj **slot = (RefObj **)((u8 *)lbl_801FCC78 + ((flags >> 10) & 0x1C));
        if (*slot != NULL) {
            fn_8014BAC8(*slot);
            *slot = NULL;
        }
    }
}

void fn_80166074(E2 *arg0) {
    extern E2 *fn_80170C50(u8);
    extern void fn_8014BAC8(void *);
    extern void fn_80170798(void *);
    extern void fn_80170B7C(void *, void *);
    E2 *prev = NULL;
    E2 *cur;
    u16 key;
    u8 id = arg0->id;
    key = arg0->x1c;
    cur = fn_80170C50(id);
    while (cur != NULL) {
        E2 *next = cur->next;
        if (cur->x1e == key && cur->own != NULL && cur->own == (Own *)arg0) {
            if (cur->own != NULL) {
                cur->own->cnt--;
            }
            if (cur->x8c != NULL) {
                fn_80170798(cur);
            }
            if (cur->flags & 0x8000) {
                void **slot = (void **)((u8 *)lbl_801FCC78 + ((cur->flags >> 10) & 0x1C));
                if (*slot != NULL) {
                    fn_8014BAC8(*slot);
                    *slot = NULL;
                }
            }
            fn_80170B7C(cur, prev);
            if (cur->own != NULL && cur->own->vt != NULL && cur->own->vt->cb != NULL) {
                cur->own->vt->cb(cur);
            }
        } else {
            prev = cur;
        }
        cur = next;
    }
}

void fn_80166184(s32 arg0) {
    extern s32 lbl_80200050;
    lbl_80200050 = arg0;
}

void fn_8016618C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x58) = arg1;
}

extern char lbl_801FF410[8];
extern char lbl_801FF418[8];
void fn_8014D598(void *);
void fn_80166194(void *arg0) {
    char *p = arg0;
    char *o;
    if (p != NULL && !(*(u32 *)(p + 4) & 0x800) && (*(u16 *)(p + 0x16) & 0x200) && (o = *(char **)(p + 0x10)) != NULL) {
        if (o != NULL) {
            u32 fl;
            s32 r;
            if (o == NULL) {
                fn_801615F4(lbl_801FF410, 0x232, lbl_801FF418);
            }
            fl = *(u32 *)(o + 0x14);
            r = (!(fl & 0x800000) && (fl & 0x40));
            if (r != 0) {
                fn_8014D598(o);
            }
        }
        if ((*(u16 *)(p + 0x16) & 0x100) && *(char **)(p + 0x54) != NULL) {
            if (*(char **)(*(char **)(p + 0x54) + 4) == p) {
                *(f32 *)(*(char **)(p + 0x54) + 8) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
                *(f32 *)(*(char **)(p + 0x54) + 0xc) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
                *(f32 *)(*(char **)(p + 0x54) + 0x10) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
            }
        } else {
            *(f32 *)(p + 0x24) = *(f32 *)(*(char **)(p + 0x10) + 0x50);
            *(f32 *)(p + 0x28) = *(f32 *)(*(char **)(p + 0x10) + 0x60);
            *(f32 *)(p + 0x2c) = *(f32 *)(*(char **)(p + 0x10) + 0x70);
        }
    }
}

extern f32 fn_800F01E8(f32, f32);
void fn_801662A8(void *arg0, f32 farg0) {
    f32 *v = arg0;
    f32 sp28, sp24;
    volatile f32 sp20;
    f32 pad[4];
    f32 x = v[0xB];
    f32 z = v[0xC];
    f32 y = v[0xD];
    f32 s1, c1, s2, c2, t, a, b, q, w;
    f32 ang;

    sp28 = y;
    *(u32 *)&sp28 &= 0x7FFFFFFF;
    if (sp28 < lbl_80201EF0) {
        if (z >= lbl_80201EF4) {
            ang = lbl_80201EF8;
        } else {
            ang = lbl_80201EFC;
        }
    } else {
        ang = fn_800F01E8(z, y);
    }
    s1 = fn_800F04D8(ang);
    c1 = fn_800F0344(ang);
    t = z * s1 + y * c1;
    sp24 = t;
    *(u32 *)&sp24 &= 0x7FFFFFFF;
    if (sp24 < lbl_80201EF0) {
        if (x >= lbl_80201EF4) {
            ang = lbl_80201EF8;
        } else {
            ang = lbl_80201EFC;
        }
    } else {
        ang = fn_800F01E8(x, t);
    }
    s2 = fn_800F04D8(ang);
    c2 = fn_800F0344(ang);
    x = y * y + (x * x + z * z);
    if (x > lbl_80201EF4) {
        f64 r0 = __frsqrte(x);
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        r0 = lbl_80201F00 * r0 * (lbl_80201F08 - ((f64) x * (r0 * r0)));
        sp20 = (f32) ((f64) x * r0);
        x = sp20;
    }
    {
        f64 d2 = lbl_80201F18 * fn_801592A8();
        f32 ang2;
        f32 g;
        w = farg0;
        ang2 = (f32) (lbl_80201F10 * d2);
        g = x * fn_800F04D8(w);
        b = g * fn_800F04D8(ang2);
        a = g * fn_800F0344(ang2);
        q = x * fn_800F0344(w);
        v[0xB] = a * c2 + q * s2;
        v[0xC] = c2 * (q * s1) + (s2 * (-a * s1) + b * c1);
        v[0xD] = c2 * (q * c1) + (s2 * (-a * c1) - b * s1);
    }
}

extern f32 lbl_80201EF4;
s32 fn_801664F4(void *arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 dx, dy, dz, d, t;
    s32 flags;
    s32 r;
    if (arg1 == NULL || farg1 < lbl_80201EF4) {
        return 0;
    }
    if (arg1 != NULL) {
        if (arg1 == NULL) {
            fn_801615F4(lbl_801FF410, 0x232, lbl_801FF418);
        }
        flags = *(s32 *)((char *)arg1 + 0x14);
        r = (!(flags & 0x800000) && (flags & 0x40));
        if (r != 0) {
            fn_8014D598(arg1);
        }
    }
    dx = *(f32 *)((char *)arg1 + 0x50) - *(f32 *)((char *)arg0 + 0x40);
    dy = *(f32 *)((char *)arg1 + 0x60) - *(f32 *)((char *)arg0 + 0x44);
    dz = *(f32 *)((char *)arg1 + 0x70) - *(f32 *)((char *)arg0 + 0x48);
    d = dz * dz + (dx * dx + dy * dy);
    if (d <= farg1 * farg1) {
        return 1;
    }
    if (lbl_80201EF4 == d) {
        return 0;
    }
    t = farg0 / d;
    *(f32 *)((char *)arg0 + 0x2C) += t * dx;
    *(f32 *)((char *)arg0 + 0x30) += t * dy;
    *(f32 *)((char *)arg0 + 0x34) += t * dz;
    return 0;
}

void fn_80169EEC(u32 arg0) {
    void **next;
    void **cur;
    void **prev;
    s32 i;
    s32 pad[4];
    for (i = 0; i < 16; i++, arg0 >>= 1) {
        if (!(arg0 & 0x10000)) {
            prev = NULL;
            cur = (void **)fn_80170C50(i);
            while (cur != NULL) {
                void **r;
                next = *cur;
                r = (void **)fn_80166628(cur, prev);
                if (next != NULL) {
                    if (*cur == next) {
                        prev = cur;
                    } else if (r != next) {
                        prev = r;
                        while (*prev != next) {
                            if (prev == NULL) {
                                fn_801615F4(lbl_801A838C, 0x5A4, &lbl_801FF420);
                            }
                            prev = *prev;
                        }
                    }
                }
                cur = next;
            }
        }
    }
}

u16 fn_80169FBC(void) {
    extern u16 lbl_801FF428;
    lbl_801FF428 += 1;
    if ((u16) lbl_801FF428 < 0x100U) {
        lbl_801FF428 = 0x100;
    }
    return lbl_801FF428;
}

void fn_80169FE4(s32 n) {
    s32 i;
    void **p;
    i = n - 1;
    lbl_8020007C = NULL;
    lbl_80200080 = NULL;
    while (i >= 0) {
        p = (void **)fn_80157BD0(0x94);
        memset(p, 0, 0x94);
        if (p == NULL) {
            return;
        }
        i--;
        *p = lbl_80200080;
        lbl_80200080 = p;
    }
    lbl_8020005C = 0;
    lbl_80200056 = 0;
    lbl_80200074 = 0;
    lbl_80200070 = 0;
    lbl_80200068 = 0;
    lbl_8020006C = 0;
    lbl_80200078 = 0;
}

extern void fn_80157B9C(void *);
extern void fn_80165D98(void);
extern void fn_8016A2A4(void);
extern void fn_8016C370(int);
extern void *fn_8016A0D4(void *, void *);
void fn_8016A07C(void) {
    PoolObj *p;
    fn_80165D98();
    fn_8016A2A4();
    p = lbl_80200080;
    while (p != NULL) {
        PoolObj *next = p->next;
        fn_80157B9C(p);
        p = next;
    }
    lbl_80200080 = NULL;
    fn_8016C370(0);
}

s32 fn_80170838(struct RcObj *);
void *fn_8016A0D4(void *self, void *prev) {
    extern f32 lbl_80201F48;
    char *p = self;
    u32 f;
    void *t;
    if (*(u16 *)(p + 0x16) & 0x80) {
        fn_80166074(self);
    }
    if (*(u32 *)(p + 0x50) != 0) {
        *(f32 *)(p + 8) = lbl_80201F48;
        *(u16 *)(p + 0x14) = 1;
        return p;
    }
    f = *(u16 *)(p + 0x16);
    if ((f & 0x200) && *(u32 *)(p + 0x10) != 0 && (f & 0x100)) {
        t = *(void **)(p + 0x54);
        if (t != 0 && *(void **)((char *)t + 4) == p && *(u16 *)((char *)t + 0x32) != 1) {
            *(f32 *)(p + 8) = lbl_80201F48;
            *(u16 *)(p + 0x14) = 1;
            return p;
        }
    }
    if (prev == 0) {
        lbl_8020007C = *(void **)p;
    } else {
        *(void **)prev = *(void **)p;
    }
    if (*(u32 *)(p + 0x54) != 0) {
        fn_80170838(self);
    }
    *(void **)p = lbl_80200080;
    lbl_80200080 = p;
    lbl_8020005C -= 1;
    if (*(u32 *)(p + 0x10) != 0) {
        fn_8014BAC8(*(void **)(p + 0x10));
        *(u32 *)(p + 0x10) = 0;
    }
    return prev;
}

void fn_8016A200(void *arg0) {
    void **p = lbl_8020007C;
    lbl_80200078 = NULL;
    while (p != NULL) {
        if ((void *)p == arg0) {
            lbl_80200078 = fn_8016A0D4(arg0, lbl_80200078);
            if (lbl_80200078 != NULL) {
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
                return;
            }
            if (lbl_8020007C != NULL) {
                lbl_80200078 = lbl_8020007C;
                while (*(void **)lbl_80200078 != NULL) {
                    lbl_80200078 = *(void **)lbl_80200078;
                }
            }
            return;
        }
        lbl_80200078 = p;
        p = *p;
    }
}

void fn_8016A2A4(void) {
    void **p = (void **)lbl_8020007C;
    while (p != NULL) {
        void **next = (void **)*p;
        fn_8016A200(p);
        p = next;
    }
    while ((u32)lbl_80200074 != 0) {
        lbl_80200074 = fn_80157B10((s32 *)lbl_80200074);
    }
}

void fn_8016A2FC(A2FC_O *o) {
    f32 pad1[12];
    A2FC_V v;
    f32 pad0[3];
    A2FC_B *b;
    f32 a0, a1, a2, b0, b1, b2, c0, c1, c2;
    f32 x, y, z;
    s32 r;
    u32 fl;
    if (o->f16 & 0x200) {
        if ((b = o->f10) != 0) {
            if (b != 0) {
                if (b == 0) {
                    fn_801615F4(&lbl_801FF42C, 0x232, &lbl_801FF434);
                }
                fl = b->flags;
                r = 0;
                if (!(fl & 0x800000)) {
                    if (fl & 0x40) {
                        r = 1;
                    }
                }
                if (r != 0) {
                    fn_8014D598(b);
                }
            }
            if ((o->f16 & 0x100) && o->f54 != 0) {
                if (o->f54->owner == o) {
                    o->f54->f8 = b->f50;
                    o->f54->fC = b->f60;
                    o->f54->f10 = b->f70;
                }
            } else {
                o->f24 = b->f50;
                o->f28 = b->f60;
                o->f2C = b->f70;
            }
            v.x = b->f44; v.y = b->f54; v.z = b->f64;
            fn_80103B98(&v, &v);
            a0 = v.x; a1 = v.y; a2 = v.z;
            v.x = b->f48; v.y = b->f58; v.z = b->f68;
            fn_80103B98(&v, &v);
            b0 = v.x; b1 = v.y; b2 = v.z;
            v.x = b->f4C; v.y = b->f5C; v.z = b->f6C;
            fn_80103B98(&v, &v);
            c0 = v.x; c1 = v.y; c2 = v.z;
            x = o->f30; y = o->f34; z = o->f38;
            o->f30 = a0 * x + b0 * y + c0 * z;
            o->f34 = a1 * x + b1 * y + c1 * z;
            o->f38 = a2 * x + b2 * y + c2 * z;
            if ((o->f16 & 0xF) == 1) {
                x = o->f60; y = o->f64; z = o->f68;
                o->f60 = b->f44 * x + b->f48 * y + b->f4C * z;
                o->f64 = b->f54 * x + b->f58 * y + b->f5C * z;
                o->f68 = b->f64 * x + b->f68 * y + b->f6C * z;
            }
        }
    }
}

void *fn_8016A554(void) {
    extern void *fn_80157BD0(int);
    extern u16 lbl_801FF428;
    void **n;
    void **q;
    if (lbl_80200080 == NULL) {
        lbl_80200080 = fn_80157BD0(0x94);
        memset(lbl_80200080, 0, 0x94);
    }
    n = (void **)lbl_80200080;
    if (lbl_80200080 == NULL) {
        return NULL;
    }
    lbl_8020005C += 1;
    if (lbl_8020005C > (u16)lbl_80200056) {
        lbl_80200056 = lbl_8020005C;
    }
    lbl_80200080 = *n;
    if (lbl_80200078 == NULL || (q = *(void ***)lbl_80200078) == NULL) {
        if (lbl_8020007C == NULL) {
            *n = NULL;
            lbl_8020007C = n;
        } else {
            *n = *(void **)lbl_8020007C;
            *(void ***)lbl_8020007C = n;
        }
    } else {
        *n = *q;
        **(void ****)lbl_80200078 = n;
    }
    lbl_801FF428 += 1;
    if (lbl_801FF428 < 0x100) {
        lbl_801FF428 = 0x100;
    }
    *(u16 *)((u8 *)n + 0x1c) = lbl_801FF428;
    *(u32 *)((u8 *)n + 0x54) = 0;
    *(u32 *)((u8 *)n + 0x58) = 0;
    return n;
}

f32 fn_8016A668(void *arg)
{
    char *p = arg;
    if (*(f32 *)(p + 0xc) < 0.0f) {
        return 0.0f;
    }
    return 0.0f;
}

extern f32 fn_801592A8();
extern f32 fn_8016A668(void *);
extern f32 fn_801592A8(void);
void fn_8016B984(u32 mask) {
    extern f32 lbl_80201F48;
    extern f32 lbl_80201F4C;
    char *cur;
    f32 lim, zero;
    while ((u32)lbl_80200074 != 0) {
        char *o = *(char **)(lbl_80200074 + 4);
        fn_8016A2FC((A2FC_O *)o);
        lbl_80200074 = fn_80157B10((s32 *)lbl_80200074);
        if (*(void **)(o + 0x10) != NULL) {
            fn_8014BAC8(*(void **)(o + 0x10));
            *(void **)(o + 0x10) = NULL;
        }
    }
    cur = lbl_8020007C;
    lbl_80200078 = NULL;
    zero = lbl_80201F48;
    lim = lbl_80201F4C;
    while (cur != NULL) {
        if (mask & (1 << (*(u8 *)(cur + 0x19) + 0x10))) {
            lbl_80200078 = cur;
            cur = *(char **)cur;
        } else if (*(u32 *)(cur + 4) & 0x800) {
            lbl_80200078 = cur;
            cur = *(char **)cur;
        } else {
            if (*(u16 *)(cur + 0x16) & 0x200) {
                char *p;
                if ((p = *(char **)(cur + 0x10)) != NULL) {
                    if (p != NULL) {
                        if (flg2FC((A2FC_B *)p) != 0) {
                            fn_8014D598(p);
                        }
                    }
                    if ((*(u16 *)(cur + 0x16) & 0x100) && *(char **)(cur + 0x54) != NULL) {
                        char *t = *(char **)(cur + 0x54);
                        if (*(char **)(t + 4) == cur) {
                            *(f32 *)(t + 8) = *(f32 *)(*(char **)(cur + 0x10) + 0x50);
                            *(f32 *)(*(char **)(cur + 0x54) + 0xC) = *(f32 *)(*(char **)(cur + 0x10) + 0x60);
                            *(f32 *)(*(char **)(cur + 0x54) + 0x10) = *(f32 *)(*(char **)(cur + 0x10) + 0x70);
                        }
                    } else {
                        *(f32 *)(cur + 0x24) = *(f32 *)(*(char **)(cur + 0x10) + 0x50);
                        *(f32 *)(cur + 0x28) = *(f32 *)(*(char **)(cur + 0x10) + 0x60);
                        *(f32 *)(cur + 0x2C) = *(f32 *)(*(char **)(cur + 0x10) + 0x70);
                    }
                }
            }
            {
                f32 s = *(f32 *)(cur + 8);
                if (s < zero) {
                    *(f32 *)(cur + 0xC) = *(f32 *)(cur + 0xC) - s;
                } else {
                    *(f32 *)(cur + 0xC) = *(f32 *)(cur + 8) * fn_801592A8() + *(f32 *)(cur + 0xC);
                }
            }
            if (*(f32 *)(cur + 0xC) >= lim) {
                *(f32 *)(cur + 0xC) = fn_8016A668(cur);
            }
            {
                u16 c = *(u16 *)(cur + 0x14);
                if (c != 0 && (*(u16 *)(cur + 0x14) = c - 1, (u16)(c - 1) == 0)) {
                    lbl_80200078 = fn_8016A0D4(cur, lbl_80200078);
                    if (lbl_80200078 != NULL) {
                        cur = *(char **)lbl_80200078;
                    } else {
                        cur = lbl_8020007C;
                    }
                } else {
                    lbl_80200078 = cur;
                    cur = *(char **)cur;
                }
            }
        }
    }
}

extern void *fn_8016BC70();
extern void fn_801615F4(void *, int, void *);
void *fn_8016BBD8(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)fn_8016BC70();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    fn_801615F4(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    return r;
}

void *fn_8016BC70(s32 a, s32 b, s32 c) {
    extern s32 lbl_801FCA78[];
    extern u8 **lbl_801FCB78[];
    extern u8 **lbl_801FC878[];
    extern f32 lbl_80201F48;
    extern f32 lbl_80201F4C;
    extern f64 lbl_80201F50;
    extern f64 lbl_80201F58;
    extern f32 lbl_80201F60;
    extern f32 lbl_80201F64;
    extern f32 lbl_80201F68;
    extern f32 lbl_80201F6C;
    extern f32 lbl_80201FA0;
    extern f32 lbl_80201FA4;
    extern f32 fn_800F01E8(f32, f32);
    extern f32 fn_801592A8(void);
    extern void fn_801706E8(void *, s32);
    s32 pad[4];
    u8 *o;
    u8 ***pp;
    f32 sp;
    f32 z;
    if (b >= 0x40) return 0;
    if (a >= 8) return 0;
    if (c >= lbl_801FCA78[b]) return 0;
    pp = &lbl_801FCB78[b];
    if (pp[0][c] == 0) return 0;
    o = fn_8016A554();
    if (o != 0) {
        *(u16 *)(o + 0x16) = *(u16 *)pp[0][c];
        o[0x18] = b;
        o[0x19] = a;
        *(u32 *)(o + 4) = *(u32 *)(pp[0][c] + 8);
        o[0x1a] = *(u16 *)(pp[0][c] + 2);
        *(u16 *)(o + 0x1e) = *(u16 *)(pp[0][c] + 6);
        *(u16 *)(o + 0x14) = *(u16 *)(pp[0][c] + 4);
        z = lbl_80201F48;
        *(f32 *)(o + 0x2c) = z;
        *(f32 *)(o + 0x28) = z;
        *(f32 *)(o + 0x24) = z;
        *(f32 *)(o + 0x30) = *(f32 *)(pp[0][c] + 0x14);
        *(f32 *)(o + 0x34) = *(f32 *)(pp[0][c] + 0x18);
        *(f32 *)(o + 0x38) = *(f32 *)(pp[0][c] + 0x1c);
        *(f32 *)(o + 0x3c) = *(f32 *)(pp[0][c] + 0xc);
        *(f32 *)(o + 0x40) = *(f32 *)(pp[0][c] + 0x10);
        *(f32 *)(o + 0x44) = *(f32 *)(pp[0][c] + 0x2c);
        *(u8 **)(o + 0x20) = pp[0][c] + 0x3c;
        *(f32 *)(o + 0x48) = *(f32 *)(pp[0][c] + 0x20);
        *(f32 *)(o + 0x4c) = *(f32 *)(pp[0][c] + 0x24);
        *(f32 *)(o + 8) = *(f32 *)(pp[0][c] + 0x28);
        if (*(u32 *)(o + 4) & 0x100) {
            if (*(f32 *)(o + 8) < z) {
                f32 t = lbl_80201F4C;
                if (t + *(f32 *)(o + 8) > lbl_80201F60) {
                } else {
                    t = z;
                }
                *(f32 *)(o + 0xc) = t;
            } else {
                *(f32 *)(o + 0xc) = lbl_80201FA0;
            }
        } else {
            if (*(f32 *)(o + 8) < z) {
                *(f32 *)(o + 0xc) = z;
            } else {
                *(f32 *)(o + 0xc) = fn_801592A8();
            }
        }
        {
            u8 *p = lbl_801FC878[b][o[0x1a]];
            if (p != 0 && *(u16 *)(p + 0x16) != 0) {
                *(u32 *)(o + 4) |= 0x10;
            }
        }
        *(u32 *)(o + 0x10) = 0;
        *(u32 *)(o + 0x50) = 0;
        switch (*(u16 *)(o + 0x16) & 0xF) {
        case 0:
        case 3:
        case 4: {
            u8 *t = pp[0][c];
            if (lbl_80201F48 == *(f32 *)(t + 0x30) && lbl_80201F48 == *(f32 *)(t + 0x34)) {
                *(f32 *)(o + 0x60) = lbl_80201F48;
                *(f32 *)(o + 0x64) = lbl_80201FA4;
            } else {
                *(f32 *)(o + 0x60) = *(f32 *)(t + 0x30);
                *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            }
            break;
        }
        case 1:
            *(f32 *)(o + 0x60) = *(f32 *)(pp[0][c] + 0x30);
            *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x38);
            break;
        case 6:
        case 7: {
            u8 *t = pp[0][c];
            if (lbl_80201F48 == *(f32 *)(t + 0x30) && lbl_80201F48 == *(f32 *)(t + 0x34)) {
                *(f32 *)(o + 0x60) = lbl_80201F48;
                *(f32 *)(o + 0x64) = lbl_80201FA4;
            } else {
                *(f32 *)(o + 0x60) = *(f32 *)(t + 0x30);
                *(f32 *)(o + 0x64) = *(f32 *)(pp[0][c] + 0x34);
            }
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x38);
            break;
        }
        case 5:
            *(f32 *)(o + 0x60) = *(f32 *)(o + 0x6c) = *(f32 *)(pp[0][c] + 0x30);
            *(f32 *)(o + 0x64) = *(f32 *)(o + 0x7c) = *(f32 *)(pp[0][c] + 0x34);
            *(f32 *)(o + 0x68) = *(f32 *)(o + 0x8c) = *(f32 *)(pp[0][c] + 0x38);
            *(f32 *)(o + 0x88) = lbl_80201F48;
            *(f32 *)(o + 0x84) = lbl_80201F48;
            *(f32 *)(o + 0x80) = lbl_80201F48;
            *(f32 *)(o + 0x78) = lbl_80201F48;
            *(f32 *)(o + 0x74) = lbl_80201F48;
            *(f32 *)(o + 0x70) = lbl_80201F48;
            *(u16 *)(o + 0x90) = 0;
            if (*(f32 *)(pp[0][c] + 0x30) < lbl_80201F48) *(u16 *)(o + 0x90) |= 1;
            if (*(f32 *)(pp[0][c] + 0x34) < lbl_80201F48) *(u16 *)(o + 0x90) |= 2;
            if (*(f32 *)(pp[0][c] + 0x38) < lbl_80201F48) *(u16 *)(o + 0x90) |= 4;
            break;
        case 8: {
            f32 len;
            f32 x = *(f32 *)(o + 0x30) * *(f32 *)(o + 0x30) + *(f32 *)(o + 0x34) * *(f32 *)(o + 0x34) + *(f32 *)(o + 0x38) * *(f32 *)(o + 0x38);
            if (x > lbl_80201F48) {
                f64 r0 = __frsqrte(x);
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) x * (r0 * r0)));
                sp = (f32) ((f64) x * r0);
                x = sp;
            }
            *(f32 *)(o + 0x60) = x;
            len = *(f32 *)(o + 0x30) * *(f32 *)(o + 0x30) + *(f32 *)(o + 0x38) * *(f32 *)(o + 0x38);
            if (len > lbl_80201F48) {
                f64 r0 = __frsqrte(len);
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                r0 = lbl_80201F50 * r0 * (lbl_80201F58 - ((f64) len * (r0 * r0)));
                sp = (f32) ((f64) len * r0);
                len = sp;
            }
            if (len < lbl_80201F64) {
                if (*(f32 *)(o + 0x34) >= lbl_80201F48) {
                    *(f32 *)(o + 0x64) = lbl_80201F68;
                } else {
                    *(f32 *)(o + 0x64) = lbl_80201F6C;
                }
            } else {
                *(f32 *)(o + 0x64) = fn_800F01E8(*(f32 *)(o + 0x34), len);
            }
            sp = *(f32 *)(o + 0x30);
            *(u32 *)&sp &= 0x7FFFFFFF;
            if (sp < lbl_80201F64) {
                if (*(f32 *)(o + 0x38) >= lbl_80201F48) {
                    *(f32 *)(o + 0x6c) = lbl_80201F68;
                } else {
                    *(f32 *)(o + 0x6c) = lbl_80201F6C;
                }
            } else {
                *(f32 *)(o + 0x6c) = fn_800F01E8(*(f32 *)(o + 0x38), *(f32 *)(o + 0x30));
            }
            *(f32 *)(o + 0x68) = *(f32 *)(pp[0][c] + 0x30);
            if (*(f32 *)(o + 0x68) < lbl_80201F48) {
                *(f32 *)(o + 0x68) = -*(f32 *)(o + 0x68);
                *(f32 *)(o + 0x60) = -*(f32 *)(o + 0x60);
            }
            *(f32 *)(o + 0x70) = *(f32 *)(pp[0][c] + 0x34);
            break;
        }
        default: {
            extern s32 lbl_8020006C;
            void (*cb)(void *) = (void (*)(void *))lbl_8020006C;
            if (cb != 0) cb(o);
            break;
        }
        }
        if (*(u32 *)(o + 4) & 0x20000) {
            *(u16 *)(o + 0x16) |= 0x100;
            fn_801706E8(o, 0);
            if (*(u8 **)(o + 0x54) != 0) {
                (*(u8 **)(o + 0x54))[0xa2] = 1;
                *(u8 **)((*(u8 **)(o + 0x54)) + 4) = o;
            }
        }
    }
    return o;
}

extern void *fn_8016BC70();
extern void fn_801615F4(void *, int, void *);
void *fn_8016C2C8(s32 a, s32 b, s32 c, RefObj *obj) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    u8 *r = (u8 *)fn_8016BC70();
    if (r == NULL) {
        return NULL;
    }
    if (r != NULL) {
        *(RefObj **)(r + 0x10) = obj;
        if (obj != NULL) {
            if (obj != NULL) {
                obj->refs++;
                if (obj->refs == 0xFFFF) {
                    fn_801615F4(lbl_801A83FC, 0x5D, lbl_801A8408);
                }
            }
        }
    }
    *(u16 *)(r + 0x16) |= 0x200;
    lbl_80200074 = fn_80157948((void *)lbl_80200074, (int)r);
    return r;
}

void fn_8016C370(int argi) {
    extern char lbl_801A83FC[];
    extern char lbl_801A8408[];
    RefObj *arg = (RefObj *)argi;
    RefObj *old;
    u16 *c;
    u16 cur;
    s32 z;
    if ((old = lbl_80200070) != NULL) {
        if (old != NULL) {
            c = &old->refs;
            cur = *c;
            z = cur == 0xFFFF;
            switch (z) {
            case 0:
                *c = cur - 1;
                z = cur == 0;
                break;
            default:
                break;
            }
            if (z != 0 && old != NULL) {
                void **o = (void **)old;
                ((void (*)(void *))(*(void ***)o)[0x30 / 4])(o);
                ((void (*)(void *))(*(void ***)o)[0x34 / 4])(o);
            }
        }
    }
    if (arg != NULL && lbl_80200070 != NULL) {
        u16 *r = &lbl_80200070->refs;
        (*r)++;
        if (*r == 0xFFFF) {
            fn_801615F4(lbl_801A83FC, 0x5D, lbl_801A8408);
        }
    }
    lbl_80200070 = arg;
}

void fn_8016C470(s32 arg0) {
    M2C_UNK fn_80118498(M2C_UNK, M2C_UNK);
    fn_80118960();
    switch (arg0) {                                 /* irregular */
    case 0:
        fn_80118498(9, 1);
        fn_80118498(0xD, 2);
        return;
    case 1:
        fn_80118498(9, 1);
        return;
    case 2:
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 2);
        return;
    case 3:
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        return;
    case 4:
        fn_80118498(9, 1);
        fn_80118498(0xD, 1);
        return;
    case 5:
        fn_80118498(9, 1);
        fn_80118498(0xB, 1);
        fn_80118498(0xD, 1);
        return;
    }
}

void fn_8016C580(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 fn_800F02C0(f32);
    f32 fn_800F0344(f32);
    f32 fn_800F04D8(f32);
    f32 sx, dy, dz, mag, c0, c1, s0, s1, a, b, t5, t6;
    u8 *p;

    p = *(u8 **)(arg0 + 0x88);
    if (p == NULL) {
        *arg1 = *(f32 *)(arg0 + 0x40);
        *arg2 = *(f32 *)(arg0 + 0x44);
        *arg3 = *(f32 *)(arg0 + 0x48);
        return;
    }
    c0 = fn_800F04D8(*(f32 *)(arg0 + 0x38));
    c1 = fn_800F04D8(*(f32 *)(arg0 + 0x3C));
    s0 = fn_800F0344(*(f32 *)(arg0 + 0x38));
    s1 = fn_800F0344(*(f32 *)(arg0 + 0x3C));
    dz = *(f32 *)(arg0 + 0x34) - *(f32 *)(p + 0x60);
    dy = *(f32 *)(arg0 + 0x2C) - *(f32 *)(p + 0x3C);
    mag = *(f32 *)(p + 0x48);
    if (mag < 0.0f) {
        mag = -mag;
    }
    a = *(f32 *)(p + 0x4C);
    if (a < 0.0f) {
        a = -a;
    }
    mag += dz * fn_800F02C0(a);
    mag *= *(f32 *)(arg0 + 0x30);
    sx = mag * fn_800F0344(dy);
    t6 = mag * fn_800F04D8(dy);
    t5 = -sx;
    b = (c1 * (t5 * c0)) + (t6 * s0);
    *arg1 = *(f32 *)(p + 0x24) + ((sx * s1) + (dz * c1));
    *arg2 = *(f32 *)(p + 0x28) + ((s1 * (dz * c0)) + b);
    *arg3 = *(f32 *)(p + 0x2C) + ((s1 * (dz * s0)) + ((c1 * (t5 * s0)) - (t6 * c0)));
}

void fn_8016C70C(u8 *arg0, u8 *arg1, u8 *arg2) {
    u16 d0 = *(u16 *)(arg0 + 0xE);
    if (d0 != 0) {
        u8 a;
        s32 t = (s32)(*(u16 *)(arg0 + 0x68) << 16) / (s32)d0;
        a = arg0[0x6C]; arg1[0] = ((a << 16) + t * (arg0[0x12] - a)) >> 16;
        a = arg0[0x6D]; arg1[1] = ((a << 16) + t * (arg0[0x13] - a)) >> 16;
        a = arg0[0x6E]; arg1[2] = ((a << 16) + t * (arg0[0x14] - a)) >> 16;
        a = arg0[0x6F]; arg1[3] = ((a << 16) + t * (arg0[0x15] - a)) >> 16;
    } else {
        *(u32 *)arg1 = *(u32 *)(arg0 + 0x12);
    }
    {
        u16 d1 = *(u16 *)(arg0 + 0x10);
        if (d1 != 0) {
            u8 a;
            s32 t = (s32)(*(u16 *)(arg0 + 0x6A) << 16) / (s32)d1;
            a = arg0[0x70]; arg2[0] = ((a << 16) + t * (arg0[0x16] - a)) >> 16;
            a = arg0[0x71]; arg2[1] = ((a << 16) + t * (arg0[0x17] - a)) >> 16;
            a = arg0[0x72]; arg2[2] = ((a << 16) + t * (arg0[0x18] - a)) >> 16;
            a = arg0[0x73]; arg2[3] = ((a << 16) + t * (arg0[0x19] - a)) >> 16;
        } else {
            *(u32 *)arg2 = *(u32 *)(arg0 + 0x16);
        }
    }
}

void fn_8016C858(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r6_2;
    s32 temp_r9;
    u16 temp_r6;
    u16 temp_r7;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r4;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r8;

    temp_r7 = M2C_FIELD(arg0, u16 *, 0x5A);
    if (temp_r7 != 0) {
        temp_r8 = M2C_FIELD(arg0, u8 *, 0x80);
        temp_r9 = (s32) (M2C_FIELD(arg0, u16 *, 0x74) << 0x10) / (s32) temp_r7;
        temp_r0 = (s32) ((temp_r8 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7C) - temp_r8))) >> 0x10;
        M2C_FIELD(arg1, u8 *, 2) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 1) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 0) = (u8) temp_r0;
        temp_r7_2 = M2C_FIELD(arg0, u8 *, 0x81);
        M2C_FIELD(arg1, u8 *, 3) = (u8) ((s32) ((temp_r7_2 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7D) - temp_r7_2))) >> 0x10);
    } else {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x7C);
        M2C_FIELD(arg1, u8 *, 2) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 1) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 0) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7D);
    }
    temp_r6 = M2C_FIELD(arg0, u16 *, 0x5C);
    if (temp_r6 != 0) {
        temp_r7_3 = M2C_FIELD(arg0, u8 *, 0x82);
        temp_r6_2 = (s32) (M2C_FIELD(arg0, u16 *, 0x76) << 0x10) / (s32) temp_r6;
        temp_r0_3 = (s32) ((temp_r7_3 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7E) - temp_r7_3))) >> 0x10;
        M2C_FIELD(arg2, u8 *, 2) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 1) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 0) = (u8) temp_r0_3;
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x83);
        M2C_FIELD(arg2, u8 *, 3) = (u8) ((s32) ((temp_r4 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7F) - temp_r4))) >> 0x10);
        return;
    }
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x7E);
    M2C_FIELD(arg2, u8 *, 2) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 1) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 0) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7F);
}

void fn_8016C954(int arg0, unsigned int arg1) {
    if (arg1 == 0) {
        return;
    }
}

void fn_8016FCF4(void) {
    M2C_UNK fn_8011C664(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011C724(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011CA18(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8011CBE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011C664(0, 0, 0, 0, 1, 0);
    fn_8011C724(0, 0, 0, 0, 1, 0);
    fn_8011CBE4(1, 0, 0, 4);
    fn_8011C664(1, 0, 0, 0, 1, 0);
    fn_8011C724(1, 0, 0, 0, 1, 0);
    fn_8011CBE4(2, 0, 0, 4);
    fn_8011C664(2, 0, 0, 0, 1, 0);
    fn_8011C724(2, 0, 0, 0, 1, 0);
    fn_8011CA18(0, 0, 0);
    fn_8011CA18(1, 0, 0);
    fn_8011CA18(2, 0, 0);
}

void fn_8016FE24(void) {
    extern s32 lbl_802000D0;
    lbl_802000D0 = -1;
}

void fn_8016FE30(int *arg0) {
    extern s32 lbl_802000D0;
    extern void fn_8011CDC0(int);
    extern void fn_80119110(int);
    extern void fn_8011CBE4(int, int, int, int);
    extern void fn_8011C560(int, int, int, int, int);
    extern void fn_8011C5E0(int, int, int, int, int);
    extern void fn_8011C3BC(int, int);
    if ((arg0[1] & 0x80100480) != lbl_802000D0) {
    lbl_802000D0 = arg0[1] & 0x80100480;
    switch (lbl_802000D0) {
    case 0x80000080:
        arg0[1] &= ~0x80;
        lbl_802000D0 &= ~0x80;
    case 0x80000000:
        fn_8011CDC0(2); fn_80119110(0); fn_8011CBE4(0, 0xff, 0xff, 4);
        fn_8011C560(0, 0xf, 6, 0xa, 0xf); fn_8011C5E0(0, 3, 7, 7, 7);
        fn_8011C560(1, 0xf, 2, 0, 0xf); fn_8011C5E0(1, 7, 1, 0, 7);
        break;
    case 0x80:
        arg0[1] &= ~0x80;
        lbl_802000D0 &= ~0x80;
    case 0:
        fn_8011CDC0(1); fn_80119110(0); fn_8011CBE4(0, 0xff, 0xff, 4);
        fn_8011C560(0, 2, 0xf, 0xf, 0xf); fn_8011C5E0(0, 1, 7, 7, 7);
        break;
    case 0x80000480:
        fn_8011CDC0(3); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 4, 2, 8, 0xf); fn_8011C5E0(0, 2, 1, 4, 7);
        fn_8011C560(1, 0xf, 6, 0, 0xf); fn_8011C5E0(1, 7, 3, 0, 7);
        fn_8011C560(2, 0xf, 0xa, 0, 0xf); fn_8011C5E0(2, 0, 7, 7, 7);
        break;
    case 0x80000400:
        fn_8011CDC0(2); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 0xf, 6, 0xa, 0xf); fn_8011C5E0(0, 3, 7, 7, 7);
        fn_8011C560(1, 0xf, 8, 0, 0xf); fn_8011C5E0(1, 7, 4, 0, 7);
        break;
    case 0x400:
    case 0x480:
        fn_8011CDC0(1); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 4, 2, 8, 0xf); fn_8011C5E0(0, 2, 1, 4, 7);
        break;
    case 0x100400:
        fn_8011CDC0(1); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C3BC(0, 0);
        break;
    case 0x100480:
        fn_8011CDC0(2); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 4, 2, 8, 0xf); fn_8011C5E0(0, 2, 1, 4, 7);
        fn_8011C560(1, 0, 0xf, 0xf, 0xf); fn_8011C5E0(1, 7, 5, 0, 7);
        break;
    case 0x80100400:
        fn_8011CDC0(2); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 0xf, 6, 0xa, 0xf); fn_8011C5E0(0, 7, 3, 5, 7);
        fn_8011C560(1, 0xf, 8, 0, 0xf); fn_8011C5E0(1, 7, 4, 0, 7);
        break;
    case 0x80100480:
        fn_8011CDC0(3); fn_80119110(1); fn_8011CBE4(0, 0, 0, 4);
        fn_8011C560(0, 4, 2, 8, 0xf); fn_8011C5E0(0, 2, 1, 4, 7);
        fn_8011C560(1, 0xf, 6, 0, 0xf); fn_8011C5E0(1, 7, 3, 0, 7);
        fn_8011C560(2, 0xf, 0xa, 0, 0xf); fn_8011C5E0(2, 7, 5, 0, 7);
        break;
    case 0x100080:
        arg0[1] &= ~0x80;
        lbl_802000D0 &= ~0x80;
    case 0x100000:
        fn_8011CDC0(1); fn_80119110(0); fn_8011CBE4(0, 0xff, 0xff, 4);
        fn_8011C560(0, 0xa, 0xf, 0xf, 0xf); fn_8011C5E0(0, 5, 7, 7, 7);
        break;
    case 0x80100080:
        arg0[1] &= ~0x80;
        lbl_802000D0 &= ~0x80;
    case 0x80100000:
        fn_8011CDC0(2); fn_80119110(0); fn_8011CBE4(0, 0xff, 0xff, 4);
        fn_8011C560(0, 0xf, 6, 0xa, 0xf); fn_8011C5E0(0, 7, 3, 5, 7);
        fn_8011C560(1, 0xf, 2, 0, 0xf); fn_8011C5E0(1, 7, 1, 0, 7);
        break;
    }
    }
}

extern u16 lbl_80200054;
extern u16 lbl_802000DC;
extern f32 lbl_80202000;
extern f32 lbl_80202004;
extern u32 lbl_801FCD48[];
extern void *lbl_802000E0;
s32 fn_8017050C(s32 arg0, s32 arg1) {
    s32 n = 0;
    PoolObj *p;
    lbl_8020005A = 0;
    lbl_80200054 = 0;
    lbl_802000DC = arg1;
    lbl_802000D8 = NULL;
    while (n < arg0) {
        p = (PoolObj *)fn_80157BD0(arg1);
        if (p == NULL) {
            return n;
        }
        memset(p, 0, arg1);
        n++;
        p->next = lbl_802000D8;
        lbl_802000D8 = p;
    }
    return n;
}

void fn_801705B0(void) {
    PoolObj *p = lbl_802000D8;
    while (p != NULL) {
        PoolObj *next = p->next;
        fn_80157B9C(p);
        p = next;
    }
    lbl_802000D8 = NULL;
}

void fn_801705F8(s8 arg0, s16 arg1) {
    PoolObj *p;
    f32 v;
    if (lbl_802000D8 == NULL) {
        lbl_802000D8 = (void *)fn_80157BD0(lbl_802000DC);
        if (lbl_802000D8 != NULL) {
            memset(lbl_802000D8, 0, lbl_802000DC);
        }
    }
    if (lbl_802000D8 == NULL) {
        return;
    }
    p = lbl_802000D8;
    lbl_802000D8 = p->next;
    p->next = NULL;
    p->unk32 = 1;
    p->unk31 = 0;
    p->unk30 = arg0;
    v = lbl_80202000;
    p->unk8 = p->unkC = p->unk10 = v;
    p->unk14 = p->unk18 = p->unk1C = v;
    p->unk24 = p->unk28 = p->unk2C = lbl_80202004;
    p->unk9C = 0;
    p->unkA2 = 0;
    p->unk4 = 0;
    p->unkA0 = arg1;
    lbl_8020005A += 1;
    if (lbl_8020005A > lbl_80200054) {
        lbl_80200054 = lbl_8020005A;
    }
}

void fn_801706E8(void *arg0, s32 arg1) {
    s32 fn_801705F8(s32, u16);
    M2C_FIELD(arg0, s32 *, 0x54) = fn_801705F8(arg1, M2C_FIELD(arg0, u16 *, 0x1C));
}

extern u16 lbl_8020005A;
extern void *lbl_802000D8;
s32 fn_80170720(RcObj *arg0, RcObj *arg1) {
    if ((arg1 == NULL) || (arg0 == NULL) || (arg0->unk8C != NULL)) {
        return -1;
    }
    arg0->unk8C = arg1;
    return ++arg1->refs;
}

s32 fn_8017075C(RcObj *arg0, RcObj *arg1) {
    if ((arg1 == NULL) || (arg0 == NULL) || (arg0->unk54 != NULL)) {
        return -1;
    }
    arg0->unk54 = arg1;
    return ++arg1->refs;
}

s32 fn_80170798(RcObj *arg0) {
    RcObj *p;
    u32 r;
    if (arg0->unk8C == NULL) {
        return -1;
    }
    r = --arg0->unk8C->refs;
    if (r == 0) {
        if ((p = arg0->unk8C)->dtor != NULL) {
            p->dtor(p);
        }
        p->next = lbl_802000D8;
        lbl_802000D8 = p;
        lbl_8020005A -= 1;
    }
    arg0->unk8C = NULL;
    return r;
}

s32 fn_80170838(RcObj *arg0) {
    RcObj *p;
    u32 r;
    if (arg0->unk54 == NULL) {
        return -1;
    }
    if (arg0->unk54->unk4 == arg0) {
        arg0->unk54->unk4 = NULL;
    }
    r = --arg0->unk54->refs;
    if (r == 0) {
        if ((p = arg0->unk54)->dtor != NULL) {
            p->dtor(p);
        }
        p->next = lbl_802000D8;
        lbl_802000D8 = p;
        lbl_8020005A -= 1;
    }
    arg0->unk54 = NULL;
    return r;
}

s32 fn_801708F0(s32 n) {
    s32 i;
    s32 j;
    void **p;
    s32 pad[2];
    u32 *a = lbl_801FCD48;
    u32 *c = a + 0x20;
    u32 *b = a + 0x10;
    for (i = 0; i < 2; i++) {
        c[0] = 0; a[0] = 0; b[0] = 0;
        c[1] = 0; a[1] = 0; b[1] = 0;
        c[2] = 0; a[2] = 0; b[2] = 0;
        c[3] = 0; a[3] = 0; b[3] = 0;
        c[4] = 0; a[4] = 0; b[4] = 0;
        c[5] = 0; a[5] = 0; b[5] = 0;
        c[6] = 0; a[6] = 0; b[6] = 0;
        c[7] = 0; a[7] = 0; b[7] = 0;
        c += 8; a += 8; b += 8;
    }
    lbl_802000E0 = NULL;
    for (j = n - 1; j >= 0; j--) {
        p = (void **)fn_80157BD0(0x98);
        memset(p, 0, 0x98);
        if (p == NULL) {
            return -1;
        }
        *p = lbl_802000E0;
        lbl_802000E0 = p;
    }
    return j;
}

extern u16 lbl_80200054;
extern u16 lbl_802000DC;
extern f32 lbl_80202000;
extern f32 lbl_80202004;
extern u32 lbl_801FCD48[];
extern void *lbl_802000E0;
static inline void FreeList801709F8(PoolObj *p) {
    while (p != NULL) {
        PoolObj *next = p->next;
        fn_80157B9C(p);
        p = next;
    }
}

void fn_801709F8(void) {
    u32 *c;
    u32 *a = lbl_801FCD48;
    u32 *b;
    s32 i;
    PoolObj *p;
    p = lbl_802000E0;
    while (p != NULL) {
        PoolObj *next = p->next;
        fn_80157B9C(p);
        p = next;
    }
    lbl_802000E0 = NULL;
    c = a + 0x20;
    b = a + 0x10;
    for (i = 0; i < 0x10; i++) {
        p = (PoolObj *)*c;
        while (p != NULL) {
            PoolObj *next = p->next;
            fn_80157B9C(p);
            p = next;
        }
        *c = 0;
        *a = 0;
        *b = 0;
        c++;
        a++;
        b++;
    }
}

void **fn_80170A94(void **arg0, s32 arg1) {
    void **n;
    if (lbl_802000E0 == NULL) {
        lbl_802000E0 = (void *)fn_80157BD0(0x98);
        memset(lbl_802000E0, 0, 0x98);
    }
    n = lbl_802000E0;
    if (lbl_802000E0 == NULL) {
        return NULL;
    }
    lbl_8020005E += 1;
    if (lbl_8020005E > lbl_80200058) {
        lbl_80200058 = lbl_8020005E;
    }
    lbl_802000E0 = *n;
    if (arg0 == NULL) {
        *n = (void *)lbl_801FCDC8[arg1];
        lbl_801FCDC8[arg1] = (s32)n;
    } else {
        *n = *arg0;
        *arg0 = n;
    }
    lbl_801FCD48[arg1] = 1;
    return n;
}

extern u32 lbl_801FCD48[];
typedef struct SortNode { struct SortNode *next; u32 flags; } SortNode;
typedef struct SortBucket { SortNode *head; SortNode **tail; } SortBucket;
typedef struct FreeNode { struct FreeNode *next; u8 pad[0x19]; u8 idx; } FreeNode;
void fn_80170B7C(u32 *arg0, u32 *arg1) {
    u32 *t = lbl_801FCD48;
    char *s = lbl_801A84F0;
    u8 *b = (u8 *)arg0;
    t[b[0x1d]] = 1;
    if (arg1 == NULL) {
        if ((u32 *)t[32 + b[0x1d]] != arg0) {
            fn_801615F4(s, 0x8A, s + 0xC);
        }
        t[32 + b[0x1d]] = *arg0;
    } else {
        if ((u32 *)*arg1 != arg0) {
            fn_801615F4(s, 0x8D, s + 0x30);
        }
        *arg1 = *arg0;
    }
    *arg0 = (u32)lbl_802000E0;
    lbl_802000E0 = arg0;
    lbl_8020005E -= 1;
}

s32 fn_80170C50(s32 arg0) {
    s32 ok = 0;
    if (arg0 >= 0 && arg0 < 0x10) {
        ok = 1;
    }
    if (ok == 0) {
        fn_801615F4(lbl_801A84F0, 0x9A, lbl_801A8534);
    }
    return lbl_801FCDC8[arg0];
}

SortNode *fn_80170CC0(s32 arg0, SortNode **arg1, SortNode **arg2) {
    s32 *t = (s32 *)lbl_801FCD48;
    s32 *q = t + arg0;
    SortBucket b[16];
    SortNode *cur;
    SortNode *nxt;
    SortNode *h0, *h1;
    SortNode **t0, **t1;
    SortNode *r;
    s32 i, k, key;
    SortBucket *p;
    cur = (SortNode *)q[32];
    key = 0;
    if (q[0] == 0) {
        if (cur == NULL) {
            *arg1 = NULL;
            *arg2 = NULL;
            return NULL;
        }
        if (cur->flags & 8) {
            *arg1 = cur;
        } else {
            *arg1 = NULL;
        }
        *arg2 = (SortNode *)t[16 + arg0];
        return cur;
    }
    q[0] = key;
    if (cur == NULL) {
        t[16 + arg0] = key;
        *arg1 = NULL;
        *arg2 = NULL;
        return NULL;
    }
    memset(b, 0, sizeof(b));
    if (cur->flags & 8) {
    } else {
        key = 1;
    }
    key = ((cur->flags >> 25) & 7) + key * 8;
    b[key].head = cur;
    k = key;
    nxt = cur->next;
    while (nxt != NULL) {
        if ((cur->flags ^ nxt->flags) & 0x0E000008) {
            b[k].tail = (SortNode **)cur;
            key = (nxt->flags & 8) ? 0 : 1;
            k = ((nxt->flags >> 25) & 7) + key * 8;
            if (b[k].head == NULL) {
                b[k].head = nxt;
            } else {
                *(SortNode **)b[k].tail = nxt;
            }
        }
        cur = nxt;
        nxt = nxt->next;
    }
    b[k].tail = (SortNode **)cur;
    h0 = NULL; h1 = NULL; t0 = NULL; t1 = NULL;
    p = b;
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h0 == NULL) h0 = p->head; else *t0 = p->head;
            t0 = p->tail;
        }
    }
    p = &b[8];
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h1 == NULL) h1 = p->head; else *t1 = p->head;
            t1 = p->tail;
        }
    }
    r = NULL;
    if (t0 != NULL) {
        r = h0;
        *t0 = h1;
    }
    if (t1 != NULL) {
        if (r == NULL) r = h1;
        *t1 = NULL;
    }
    q[32] = (s32)r;
    t[16 + arg0] = (s32)h1;
    *arg1 = h0;
    *arg2 = h1;
    return r;
}

void fn_801710F0(void) {
    u8 *b = lbl_801FCE08;
    u8 *t = b;
    s32 n, i;
    u32 j;
    for (n = 0, i = -128; n < 512; i++, n++) {
        *t++ = (i < 0) ? 0 : (i > 255) ? 255 : (u8)i;
    }
    ((s32 *)(b + 0x200))[0] = 0;
    for (j = 1; j < 16; j++) {
        ((s32 *)(b + 0x200))[j] = (0x1000 / (s32)(j << 4)) << 4;
    }
    ((s32 *)(b + 0x240))[0] = 0;
    for (j = 1; j < 512; j++) {
        ((s32 *)(b + 0x240))[j] = 0x1000 / (s32)j;
    }
}

void fn_80171450(void **arg0, s32 arg1, u8 arg2, u8 arg3) {
    Fn171450Ent *e = (Fn171450Ent *)((u8 *)arg0[0] + arg1 * 0x38);
    Fn171450Src *s = (Fn171450Src *)arg0;
    u16 t;
    s32 v;
    e->u30 = (arg2 == 2) ? 1 : 0;
    e->u28 = s->w >> e->u30;
    e->u31 = (arg3 == 2) ? 1 : 0;
    e->u2A = s->h >> e->u31;
    e->u2C = e->u28 * e->u2A;
    e->u32 = 2 >> e->u30;
    e->u33 = 2 >> e->u31;
    e->u34 = e->u32 * e->u33;
    e->u8_ = s->w / (arg2 * 4);
    e->uA = s->h / (arg3 * 4);
    e->uC = e->u8_ + 2;
    e->uE = e->uA + 2;
    e->u10 = 0;
    e->u16_ = 1;
    t = e->uC;
    e->u12 = t;
    e->u14 = t + 1;
    e->u18 = 0;
    e->u24 = 4;
    v = e->u28 * 4;
    e->u1C = v;
    e->u20 = v + 4;
}

u8 fn_8017156C(BitReader *r) {
    u32 *p;
    u32 v;
    u32 res;
    s32 n = r->bits;
    if (n >= 7) {
        v = r->cache;
        v >>= n - 7;
        n -= 8;
    } else {
        p = r->ptr;
        v = r->cache;
        v <<= 7 - n;
        r->ptr = p + 1;
        r->cache = *p;
        v |= r->cache >> (n + 25);
        n += 24;
    }
    r->bits = n;
    res = v & 0xFF;
    return res;
}

extern s32 lbl_802000E8;
extern s32 lbl_802000EC;
static inline s32 HuffBit(BitReader *r) {
    s32 n = r->bits;
    u32 c;
    if (n < 0) {
        u32 *p = r->ptr;
        n = 31;
        r->ptr = p + 1;
        c = *p;
        r->cache = c;
    } else {
        c = r->cache;
    }
    r->bits = n - 1;
    return (c >> n) & 1;
}
static inline void HuffLeaf(s32 *t, s32 v) {
    s32 s = v;
    if (lbl_802000E8 != 0 && v > 0x7F) {
        s -= 0x100;
    }
    t[v + 2] = s << lbl_802000EC;
}
s32 fn_801715D0(s32 *t, void *arg1) {
    BitReader *r = arg1;
    s32 n, idx, a, v, k, w;
    u32 *q;
    u32 c;
    n = r->bits;
    if (n < 0) { q = r->ptr; n = 31; r->ptr = q + 1; c = *q; r->cache = c; } else { c = r->cache; }
    r->bits = n - 1;
    if ((c >> n) & 1) {
        idx = t[0];
        t[0] = idx + 1;
        n = r->bits;
        if (n < 0) { q = r->ptr; n = 31; r->ptr = q + 1; c = *q; r->cache = c; } else { c = r->cache; }
        r->bits = n - 1;
        if ((c >> n) & 1) {
            k = t[0];
            t[0] = k + 1;
            t[k + 2] = fn_801715D0(t, r);
            t[k + 0x202] = fn_801715D0(t, r);
            a = k;
        } else {
            a = fn_8017156C(r);
            v = a;
            if (lbl_802000E8 != 0 && a > 0x7F) v -= 0x100;
            t[a + 2] = v << lbl_802000EC;
        }
        t[idx + 2] = a;
        n = r->bits;
        if (n < 0) { q = r->ptr; n = 31; r->ptr = q + 1; c = *q; r->cache = c; } else { c = r->cache; }
        r->bits = n - 1;
        if ((c >> n) & 1) {
            k = t[0];
            t[0] = k + 1;
            t[k + 2] = fn_801715D0(t, r);
            t[k + 0x202] = fn_801715D0(t, r);
            a = k;
        } else {
            a = fn_8017156C(r);
            v = a;
            if (lbl_802000E8 != 0 && a > 0x7F) v -= 0x100;
            t[a + 2] = v << lbl_802000EC;
        }
        t[idx + 0x202] = a;
        return idx;
    }
    n = r->bits;
    if (n >= 7) {
        w = r->cache >> (n - 7);
        r->bits = n - 8;
    } else {
        q = r->ptr;
        r->ptr = q + 1;
        w = r->cache << (7 - n);
        r->cache = *q;
        w |= r->cache >> (n + 25);
        r->bits = n + 24;
    }
    a = (u8)w;
    v = a;
    if (lbl_802000E8 != 0 && a > 0x7F) v -= 0x100;
    t[a + 2] = v << lbl_802000EC;
    return a;
}

void fn_80171860(char *arg0) {
    BitReader *a = (BitReader *)(arg0 + 0x618C);
    BitReader *b = (BitReader *)(arg0 + 0x61B4);
    char *p = *(char **)(arg0 + 4);
    int i, j;
    int run = 0;
    s32 pad[10];
    i = *(u16 *)(arg0 + 0xA) - 1;
    do {
        j = *(u16 *)(arg0 + 8) - 1;
        do {
            if (run == 0) {
                s16 v;
                BITREADER_DECODE(v, a);
                if (v == 0) {
                    BITREADER_DECODE(run, b);
                }
                p[1] = v;
                p += 2;
            } else {
                p[1] = 0;
                p += 2;
                run--;
            }
        } while (--j >= 0);
        p += 4;
    } while (--i >= 0);
    {
        BitReader *c = (BitReader *)(arg0 + 0x61A0);
        BitReader *d = (BitReader *)(arg0 + 0x61C8);
        char *q = *(char **)(arg0 + 0x3C);
        char *r = *(char **)(arg0 + 0x74);
        int run2 = 0;
        i = *(u16 *)(arg0 + 0x42) - 1;
        do {
            j = *(u16 *)(arg0 + 0x40) - 1;
            do {
                if (run2 == 0) {
                    s16 v;
                    BITREADER_DECODE(v, c);
                    if (v == 0) {
                        BITREADER_DECODE(run2, d);
                    }
                    q[1] = v & 0xF;
                    q += 2;
                    r[1] = (v >> 4) & 0xF;
                    r += 2;
                } else {
                    q[1] = 0;
                    run2--;
                    q += 2;
                    r[1] = 0;
                    r += 2;
                }
            } while (--j >= 0);
            q += 4;
            r += 4;
        } while (--i >= 0);
    }
}

void fn_80171B14(u8 *base) {
    Fn171B14Ch *ch = (Fn171B14Ch *)base;
    s32 c;
    s32 run;
    u8 *ent;
    run = 0;
    c = 0;
    for (ent = base + c * 0x14; c < 3; c++, ch++, ent += 0x14) {
        BitReader *rd = (BitReader *)(ent + 0x60D8);
        u8 *tab = ent + 0x6114;
        s32 w = ch->w;
        u8 *dst = ch->buf;
        s32 h = ch->h;
        s32 stride = ch->stride * 2;
        run = 0;
        while (h > 0) {
            u8 *src = dst - stride;
            u8 prev = *src;
            s32 x = w;
            while (x > 0) {
                s32 d;
                u8 cur;
                if (run == 0) {
                    s32 lo = *(s32 *)(base + 0x6CC8);
                    s32 hi = *(s32 *)(base + 0x6CCC);
                    s32 v;
                    d = 0;
                    do {
                        v = fn_80171C90(rd);
                        d += v;
                    } while (hi >= v || v >= lo);
                    if (d == 0) {
                        u8 *t = *(u8 **)(ent + 0x6124);
                        s32 n = *(s32 *)(t + 4);
                        while (n >= 0x100) {
                            n = *(s32 *)(t + 8 + n * 4 + (fn_80171C50(tab) << 11));
                        }
                        run = *(s32 *)(t + 8 + n * 4);
                    }
                } else {
                    d = 0;
                    run--;
                }
                cur = prev + d;
                src += 2;
                *dst = cur;
                prev = (*src + (cur + 1)) >> 1;
                x--;
                dst += 2;
            }
            dst += 4;
            h--;
        }
    }
}

#pragma scheduling off
s32 fn_80171C50(void *arg0) {
    BitReader *r = arg0;
    u32 *p;
    s32 n = r->bits;
    u32 bit;
    if (n < 0) {
        p = r->ptr;
        n = 31;
        r->ptr = p + 1;
        r->cache = *p;
    }
    bit = r->cache >> n;
    r->bits = n - 1;
    return bit & 1;
}
#pragma scheduling reset
s32 fn_80171C90(BitReader *r) {
    s32 n;
    HTree *tree = (HTree *)r->tree;
    s32 idx = tree->root;
    while (idx >= 0x100) {
        u32 *p;
        u32 v;
        n = r->bits;
        if (n < 0) {
            p = r->ptr;
            n = 31;
            r->ptr = p + 1;
            v = *p;
            r->cache = v;
        } else {
            v = r->cache;
        }
        v = (v >> n) & 1;
        r->bits = n - 1;
        idx = *(s32 *)((char *)tree + (v << 11) + idx * 4 + 8);
    }
    return tree->a[idx];
}

void fn_80171D00(u8 *ctx, s32 x, s32 y) {
    s32 stride = *(u16 *)(ctx + 0xC);
    s32 a = *(u16 *)(ctx + 8);
    u16 w = *(u16 *)(ctx + 0x625C);
    s32 b = *(u16 *)(ctx + 0xA);
    u8 *src = *(u8 **)(ctx + 4) + (x + y * stride) * 2;
    register s32 rowMirror;
    u8 *row;
    u8 *s;
    s32 i;
    s32 rows;
    s32 cnt;
    s32 mirror;
    s32 pad;
    u8 *dst;
    s32 rowPad;
    u32 rowCnt;
    s32 h;

    if (a < w) {
        cnt = a;
        mirror = w - a;
        if (mirror > a) {
            mirror = a;
        }
        pad = w - (a + mirror);
    } else {
        cnt = w;
        pad = 0;
        mirror = 0;
    }
    h = *(u16 *)(ctx + 0x625E);
    if (b < h) {
        register rowCnt = b;
        rowMirror = h - b;
        if (rowMirror > b) {
            rowMirror = b;
        }
        rowPad = h - (b + rowMirror);
    } else {
        register rowCnt = h;
        rowPad = 0;
        rowMirror = 0;
    }
    dst = ctx + 0x6261;
    for (rows = rowCnt; rows > 0; rows--) {
        s = src;
        for (i = cnt; i > 0; i--) {
            *dst++ = (*s >> 4) & 0xF;
            s += 2;
        }
        for (i = mirror; i > 0; i--) {
            s -= 2;
            *dst++ = (*s >> 4) & 0xF;
        }
        for (i = pad; i > 0; i--) {
            *dst++ = 0;
        }
        src += stride * 2;
    }
    row = dst - *(u16 *)(ctx + 0x625C);
    for (rows = rowMirror; rows > 0; rows--) {
        s = row;
        for (i = *(u16 *)(ctx + 0x625C); i > 0; i--) {
            *dst++ = *s++;
        }
        row -= *(u16 *)(ctx + 0x625C);
    }
    for (rows = rowPad; rows > 0; rows--) {
        for (i = *(u16 *)(ctx + 0x625C); i > 0; i--) {
            *dst++ = 0;
        }
    }
}

void fn_801720A4(u8 *arg0, u8 *dst, s32 stride, u8 *st) {
    s32 pad[2];
    u8 *pa = *(u8 **)(st + 4);
    u8 *pb;
    s32 e = st[0x12];
    s32 a, b, c, d;
    s32 k, s1, s2;
    u8 *t;
    if (pa[1] & 0x77) a = e; else a = pa[0];
    pb = *(u8 **)(st + 0xC);
    if (pb[1] & 0x77) b = e; else b = pb[0];
    if (st[0x11] & 0x77) c = e; else c = st[0x10];
    d = st[0x14];
    a = (u8)a; b = (u8)b; c = (u8)c;
    s1 = (a - b) + (d - c);
    s2 = (a - b) - (d - c);
    k = e * 8 + 4;
    t = lbl_801FCE08 + 0x80;
    dst[0] = t[(k + s1 + (a + d - e * 2)) >> 3];
    dst[1] = t[(k + s1 + (a - d)) >> 3];
    dst[2] = t[(k + s2 + (a - c)) >> 3];
    dst[3] = t[(k + s2 + (a + c - e * 2)) >> 3];
    dst += stride;
    dst[0] = t[(k + s1 - (a - d)) >> 3];
    dst[1] = t[(k - (b + c - e * 2)) >> 3];
    dst[2] = t[(k - (d + b - e * 2)) >> 3];
    dst[3] = t[(k + s2 - (a - c)) >> 3];
    dst += stride;
    dst[0] = t[(k - s2 - (b - d)) >> 3];
    dst[1] = t[(k - (a + c - e * 2)) >> 3];
    dst[2] = t[(k - (a + d - e * 2)) >> 3];
    dst[3] = t[(k - s1 - (b - c)) >> 3];
    dst += stride;
    dst[0] = t[(k - s2 + (d + b - e * 2)) >> 3];
    dst[1] = t[(k - s2 + (b - d)) >> 3];
    dst[2] = t[(k - s1 + (b - c)) >> 3];
    dst[3] = t[(k - s1 + (b + c - e * 2)) >> 3];
    st[0x14] = e;
}

extern u8 lbl_801FCE08[];
extern s32 fn_80172448();
void fn_80172294(u8 *arg0, u8 *dst, s32 stride, u8 *arg3) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = *(s32 *)arg3;
    u8 b = arg3[0x12];
    u8 shift = arg0[0x6CD0];
    a = (b << shift) - fn_80172448(arg0, sp, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), w);
    t = lbl_801FCE08 + 0x80;
    p = dst;
    p[0] = t[(sp[0] + a) >> shift]; p[1] = t[(sp[1] + a) >> shift]; p[2] = t[(sp[2] + a) >> shift]; p[3] = t[(sp[3] + a) >> shift];
    p = dst + stride;
    p[0] = t[(sp[4] + a) >> shift]; p[1] = t[(sp[5] + a) >> shift]; p[2] = t[(sp[6] + a) >> shift]; p[3] = t[(sp[7] + a) >> shift];
    p += stride;
    p[0] = t[(sp[8] + a) >> shift]; p[1] = t[(sp[9] + a) >> shift]; p[2] = t[(sp[10] + a) >> shift]; p[3] = t[(sp[11] + a) >> shift];
    p += stride;
    p[0] = t[(sp[12] + a) >> shift]; p[1] = t[(sp[13] + a) >> shift]; p[2] = t[(sp[14] + a) >> shift]; p[3] = t[(sp[15] + a) >> shift];
    arg3[0x14] = arg3[0x10];
}

s32 fn_80172448(u8 *ctx, s32 *out, u8 *base, s32 stride, s32 idx) {
    u32 v;
    u32 lo = 0, hi = 0;
    u16 flag;
    u8 buf[16];
    u8 *d = buf;
    u8 *node;
    u8 *tab;
    s32 n;
    s32 a, b;
    s32 m, s;
    u8 *src;
    s32 step;
    u8 *q;
    u8 *p;
    u8 *c16 = ctx + idx * 16;

    p = *(u8 **)(c16 + 0x61dc);
    *(u8 **)(c16 + 0x61dc) = p + 1;
    q = *(u8 **)(c16 + 0x61dc);
    *(u8 **)(c16 + 0x61dc) = q + 1;
    v = (*p << 8) | *q;
    if (ctx[0x6260] != 0) {
        step = stride << ((v >> 12) & 1);
        src = base + ((v >> 6) & 0x1F) * stride + (v & 0x3F);
        flag = 0x800;
    } else {
        step = stride << ((v >> 11) & 1);
        src = base + (v & 0x3F) * stride + ((v >> 6) & 0x1F);
        flag = 0x1000;
    }
#define NB(o, off) { u32 t = src[off]; d[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t; }
#define RW1(r) NB(r, 0) NB(r + 1, 1) NB(r + 2, 2) NB(r + 3, 3) src += step;
#define RW2(r) NB(r, 0) NB(r + 1, 2) NB(r + 2, 4) NB(r + 3, 6) src += step;
    if (!((u16)v & flag)) {
        RW1(0) RW1(4) RW1(8) RW1(12)
    } else {
        RW2(0) RW2(4) RW2(8) RW2(12)
    }
    a = __cntlzw(hi);
    b = 31 - __cntlzw(lo);
    tab = ctx + idx * 0x14;
    node = *(u8 **)(tab + 0x6160);
    n = *(s32 *)(node + 4);
    while (n >= 0x100) {
        n = *(s32 *)(node + (fn_80171C50(tab + 0x6150) << 11) + n * 4 + 8);
    }
    m = *(s32 *)(node + n * 4 + 8) + ((v >> 13) & 3);
    if (v & 0x8000) {
        m = m * -(s32)lbl_801FD008[b - a];
    } else {
        m = m * (s32)lbl_801FD008[b - a];
    }
    out[0] = m * buf[0]; s = out[0];
    out[1] = m * buf[1]; s += out[1];
    out[2] = m * buf[2]; s += out[2];
    out[3] = m * buf[3]; s += out[3];
    out[4] = m * buf[4]; s += out[4];
    out[5] = m * buf[5]; s += out[5];
    out[6] = m * buf[6]; s += out[6];
    out[7] = m * buf[7]; s += out[7];
    out[8] = m * buf[8]; s += out[8];
    out[9] = m * buf[9]; s += out[9];
    out[10] = m * buf[10]; s += out[10];
    out[11] = m * buf[11]; s += out[11];
    out[12] = m * buf[12]; s += out[12];
    out[13] = m * buf[13]; s += out[13];
    out[14] = m * buf[14]; s += out[14];
    out[15] = m * buf[15]; s += out[15];
    return s >> 4;
}

#define CUR(a, i) (*(u8 **)((a) + (i) * 16 + 0x61dc))
#define RD16(a, i, w) { u8 *c_ = CUR(a, i); CUR(a, i) = c_ + 1; w = c_[0] << 8; c_ = CUR(a, i); CUR(a, i) = c_ + 1; w |= c_[0]; }
#define TBL(a, i) (*(u8 **)((a) + (i) * 0x14 + 0x6160))
#define G(o, i, a, b) v[i] = p[o]; a |= 1 << p[o]; b |= 0x80000000 >> p[o];
#define ROW(o0, o1, o2, o3, r, a, b) G(o0, r, a, b) G(o1, r + 1, a, b) G(o2, r + 2, a, b) G(o3, r + 3, a, b)
#define BLOCK(a, b, s0, s1, s2, s3) \
    ROW(s0, s1, s2, s3, 0, a, b) p += step; ROW(s0, s1, s2, s3, 4, a, b) p += step; \
    ROW(s0, s1, s2, s3, 8, a, b) p += step; ROW(s0, s1, s2, s3, 12, a, b)
extern s32 fn_80172B8C(u8 *, s32 *, u8, u8 *, s32, s32);
void fn_801729D0(u8 *arg0, u8 *dst, s32 stride, u8 *arg3) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = *(s32 *)arg3;
    u8 b = arg3[0x12];
    u8 c = arg3[0x13];
    u8 shift = arg0[0x6CD0];
    a = (b << shift) - fn_80172B8C(arg0, sp, c, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), w);
    t = lbl_801FCE08 + 0x80;
    p = dst;
    p[0] = t[(sp[0] + a) >> shift]; p[1] = t[(sp[1] + a) >> shift]; p[2] = t[(sp[2] + a) >> shift]; p[3] = t[(sp[3] + a) >> shift];
    p = dst + stride;
    p[0] = t[(sp[4] + a) >> shift]; p[1] = t[(sp[5] + a) >> shift]; p[2] = t[(sp[6] + a) >> shift]; p[3] = t[(sp[7] + a) >> shift];
    p += stride;
    p[0] = t[(sp[8] + a) >> shift]; p[1] = t[(sp[9] + a) >> shift]; p[2] = t[(sp[10] + a) >> shift]; p[3] = t[(sp[11] + a) >> shift];
    p += stride;
    p[0] = t[(sp[12] + a) >> shift]; p[1] = t[(sp[13] + a) >> shift]; p[2] = t[(sp[14] + a) >> shift]; p[3] = t[(sp[15] + a) >> shift];
    arg3[0x14] = arg3[0x10];
}

s32 fn_80172B8C(u8 *arg0, s32 *out, u8 count, u8 *base, s32 stride, s32 idx) {
    u32 m1, m2;
    u16 w;
    u8 *p;
    u8 *tbl;
    s32 e, sum, k, i, step;
    s32 hi, lo, mul;
    u8 v[16];

    w = (*(u8 **)(arg0 + idx * 16 + 0x61dc))++[0] << 8;
    w |= (*(u8 **)(arg0 + idx * 16 + 0x61dc))++[0];
    if (arg0[0x6260] != 0) {
        step = stride << ((w >> 12) & 1);
        p = base + ((w >> 6) & 0x1F) * stride + (w & 0x3F);
        i = 0x800;
    } else {
        step = stride << ((w >> 11) & 1);
        p = base + (w & 0x3F) * stride + ((w >> 6) & 0x1F);
        i = 0x1000;
    }
    m1 = 0; m2 = 0;
    if (!(w & i)) {
        GROWA(m1, m2, 0) p += step; GROWA(m1, m2, 1) p += step; GROWA(m1, m2, 2) p += step; GROWA(m1, m2, 3)
    } else {
        GROWB(m1, m2, 0) p += step; GROWB(m1, m2, 1) p += step; GROWB(m1, m2, 2) p += step; GROWB(m1, m2, 3)
    }
    lo = __cntlzw(m2);
    hi = 31 - __cntlzw(m1);
    tbl = *(u8 **)(arg0 + idx * 0x14 + 0x6160);
    e = *(s32 *)(tbl + 4);
    while (e >= 0x100) {
        e = *(s32 *)(tbl + (fn_80171C50(arg0 + idx * 0x14 + 0x6150) << 11) + e * 4 + 8);
    }
    sum = *(s32 *)(tbl + e * 4 + 8);
    if (w & 0x8000) {
        mul = -*(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
    } else {
        mul = *(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
    }
    mul = (sum + ((w >> 13) & 3)) * mul;
    for (k = 0; k < 16; k++) out[k] = mul * v[k];
    while (--count != 0) {
        u32 n1 = 0, n2 = 0;
        u16 w2;
        w2 = (*(u8 **)(arg0 + idx * 16 + 0x61dc))++[0] << 8;
        w2 |= (*(u8 **)(arg0 + idx * 16 + 0x61dc))++[0];
        if (arg0[0x6260] != 0) {
            step = stride << ((w2 >> 12) & 1);
            p = base + ((w2 >> 6) & 0x1F) * stride + (w2 & 0x3F);
            i = 0x800;
        } else {
            step = stride << ((w2 >> 11) & 1);
            p = base + (w2 & 0x3F) * stride + ((w2 >> 6) & 0x1F);
            i = 0x1000;
        }
        if (!(w2 & i)) {
            GROWA(n1, n2, 0) p += step; GROWA(n1, n2, 1) p += step; GROWA(n1, n2, 2) p += step; GROWA(n1, n2, 3)
        } else {
            GROWB(n1, n2, 0) p += step; GROWB(n1, n2, 1) p += step; GROWB(n1, n2, 2) p += step; GROWB(n1, n2, 3)
        }
        lo = __cntlzw(n2);
        tbl = *(u8 **)(arg0 + idx * 0x14 + 0x6160);
        e = *(s32 *)(tbl + 4);
        hi = 31 - __cntlzw(n1);
        while (e >= 0x100) {
            e = *(s32 *)(tbl + (fn_80171C50(arg0 + idx * 0x14 + 0x6150) << 11) + e * 4 + 8);
        }
        sum += *(s32 *)(tbl + e * 4 + 8);
        if (w2 & 0x8000) {
            mul = -*(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
        } else {
            mul = *(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
        }
        mul = (sum + ((w2 >> 13) & 3)) * mul;
        for (k = 0; k < 16; k++) out[k] += mul * v[k];
    }
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] + out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}

extern s32 fn_80171C50(void *);
s32 fn_80172B8C_old(u8 *arg0, s32 *out, u8 count, u8 *base, u16 stride, s32 idx) {
    u8 v[16];
    u32 m1, m2;
    u16 w;
    u8 *p;
    u8 *tbl;
    s32 e, sum, k, i, step;
    s32 hi, lo, mul;
    u8 **pp = (u8 **)(arg0 + idx * 16 + 0x61dc);

    w = *(*pp)++ << 8;
    w |= *(*pp)++;
    if (arg0[0x6260] != 0) {
        step = stride << ((w >> 12) & 1);
        p = base + ((w >> 6) & 0x1F) * stride + (w & 0x3F);
        i = 0x800;
    } else {
        step = stride << ((w >> 11) & 1);
        p = base + (w & 0x3F) * stride + ((w >> 6) & 0x1F);
        i = 0x1000;
    }
    m1 = 0; m2 = 0;
    if (!(w & i)) {
        for (k = 0; k < 4; k++) {
            v[k * 4 + 0] = p[0]; m1 |= 1 << p[0]; m2 |= 0x80000000 >> p[0];
            v[k * 4 + 1] = p[1]; m1 |= 1 << p[1]; m2 |= 0x80000000 >> p[1];
            v[k * 4 + 2] = p[2]; m1 |= 1 << p[2]; m2 |= 0x80000000 >> p[2];
            v[k * 4 + 3] = p[3]; m1 |= 1 << p[3]; m2 |= 0x80000000 >> p[3];
            p += step;
        }
    } else {
        for (k = 0; k < 4; k++) {
            v[k * 4 + 0] = p[0]; m1 |= 1 << p[0]; m2 |= 0x80000000 >> p[0];
            v[k * 4 + 1] = p[2]; m1 |= 1 << p[2]; m2 |= 0x80000000 >> p[2];
            v[k * 4 + 2] = p[4]; m1 |= 1 << p[4]; m2 |= 0x80000000 >> p[4];
            v[k * 4 + 3] = p[6]; m1 |= 1 << p[6]; m2 |= 0x80000000 >> p[6];
            p += step;
        }
    }
    lo = __cntlzw(m2);
    hi = 31 - __cntlzw(m1);
    tbl = *(u8 **)(arg0 + idx * 0x14 + 0x6160);
    e = *(s32 *)(tbl + 4);
    while (e >= 0x100) {
        e = *(s32 *)(tbl + (fn_80171C50(arg0 + idx * 0x14 + 0x6150) << 11) + e * 4 + 8);
    }
    sum = *(s32 *)(tbl + e * 4 + 8);
    if (w & 0x8000) {
        mul = -*(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
    } else {
        mul = *(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
    }
    mul = (sum + ((w >> 13) & 3)) * mul;
    for (k = 0; k < 16; k++) out[k] = mul * v[k];
    while (--count != 0) {
        u32 n1 = 0, n2 = 0;
        u16 w2;
        w2 = *(*pp)++ << 8;
        w2 |= *(*pp)++;
        if (arg0[0x6260] != 0) {
            step = stride << ((w2 >> 12) & 1);
            p = base + ((w2 >> 6) & 0x1F) * stride + (w2 & 0x3F);
            i = 0x800;
        } else {
            step = stride << ((w2 >> 11) & 1);
            p = base + (w2 & 0x3F) * stride + ((w2 >> 6) & 0x1F);
            i = 0x1000;
        }
        if (!(w2 & i)) {
            for (k = 0; k < 4; k++) {
                v[k * 4 + 0] = p[0]; n1 |= 1 << p[0]; n2 |= 0x80000000 >> p[0];
                v[k * 4 + 1] = p[1]; n1 |= 1 << p[1]; n2 |= 0x80000000 >> p[1];
                v[k * 4 + 2] = p[2]; n1 |= 1 << p[2]; n2 |= 0x80000000 >> p[2];
                v[k * 4 + 3] = p[3]; n1 |= 1 << p[3]; n2 |= 0x80000000 >> p[3];
                p += step;
            }
        } else {
            for (k = 0; k < 4; k++) {
                v[k * 4 + 0] = p[0]; n1 |= 1 << p[0]; n2 |= 0x80000000 >> p[0];
                v[k * 4 + 1] = p[2]; n1 |= 1 << p[2]; n2 |= 0x80000000 >> p[2];
                v[k * 4 + 2] = p[4]; n1 |= 1 << p[4]; n2 |= 0x80000000 >> p[4];
                v[k * 4 + 3] = p[6]; n1 |= 1 << p[6]; n2 |= 0x80000000 >> p[6];
                p += step;
            }
        }
        lo = __cntlzw(n2);
        tbl = *(u8 **)(arg0 + idx * 0x14 + 0x6160);
        e = *(s32 *)(tbl + 4);
        hi = 31 - __cntlzw(n1);
        while (e >= 0x100) {
            e = *(s32 *)(tbl + (fn_80171C50(arg0 + idx * 0x14 + 0x6150) << 11) + e * 4 + 8);
        }
        sum += *(s32 *)(tbl + e * 4 + 8);
        if (w2 & 0x8000) {
            mul = -*(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
        } else {
            mul = *(s32 *)(lbl_801FCE08 + 0x200 + (hi - lo) * 4);
        }
        mul = (sum + ((w2 >> 13) & 3)) * mul;
        for (k = 0; k < 16; k++) out[k] += mul * v[k];
    }
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] + out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}

void fn_801736F8(u8 *base, u8 *dst, s32 stride, u8 *st) {
    u32 **pp = (u32 **)(base + *(s32 *)st * 16 + 0x61DC);
    u32 *src = *pp;
    u32 a = src[0], b = src[1], c = src[2], d = src[3];
    u8 *p = dst + stride;
    *(u32 *)dst = a;
    *(u32 *)p = b;
    p += stride;
    *(u32 *)p = c;
    p += stride;
    *(u32 *)p = d;
    *pp = src + 4;
    st[0x14] = st[0x10];
}

typedef struct {
    s32 pad0;
    s32 f4;
    u16 *f8;
    s32 fC;
    u16 f10;
    u16 f12;
    u8 f14;
} Fn80173784St;
typedef void (*Fn80173784Fn)(void *, u8 *, s32, void *);
extern Fn80173784Fn lbl_801A8558[];
void fn_80173784(void *a, u8 *dst, s32 stride, void *st, s32 w);
void fn_8017374C(s32 a, u8 *dst, s32 stride, u8 *st) {
    u8 *p = dst + stride;
    u32 v = st[0x12];
    u32 x = (v << 24) | (v << 16) | (v << 8) | v;
    *(u32 *)dst = x;
    *(u32 *)p = x;
    p += stride;
    *(u32 *)p = x;
    p += stride;
    *(u32 *)p = x;
    st[0x14] = v;
}

void fn_80173784(void *a, u8 *dst, s32 stride, void *p, s32 w) {
    s32 n = w - 1;
    Fn80173784St *st = p;
    u16 *q;
    s32 pad[2];
    st->f10 = *st->f8;
    st->f14 = *(u8 *)st->f8;
    while (n > 0) {
        st->f12 = st->f10;
        q = st->f8 + 1;
        st->f8 = q;
        st->f10 = *q;
        lbl_801A8558[*((u8 *)&st->f12 + 1)](a, dst, stride, st);
        dst += 4;
        n--;
        st->f4 += 2;
        st->fC += 2;
    }
    st->f12 = st->f10;
    st->f8 += 3;
    lbl_801A8558[*((u8 *)&st->f12 + 1)](a, dst, stride, st);
    st->f4 += 2;
    st->fC += 2;
    st->f4 += 4;
    st->fC += 4;
}

void fn_801738C0(u8 *base, s32 idx, u8 *dst) {
    s32 buf[4];
    s32 i;
    s32 p;
    s32 step;
    s32 h;
    s32 w;
    E801738C0 *e = (E801738C0 *)base + idx;
    w = e->w;
    h = e->h;
    p = e->p;
    buf[0] = idx;
    step = w * 4;
    buf[1] = p;
    buf[2] = p;
    buf[3] = p + e->c * 2;
    fn_80173784(base, dst, w, buf, h);
    dst += step;
    buf[1] = e->p;
    for (i = e->rows - 2; i > 0; i--) {
        fn_80173784(base, dst, w, buf, h);
        dst += step;
    }
    buf[3] = buf[2];
    fn_80173784(base, dst, w, buf, h);
}

void fn_8017399C(u8 *s, u8 *d, s32 a, s32 b, s32 c) {
    s32 i;
    for (i = 0; i < 3; i++) {
        *(s32 *)(d + 0) = 0;
        *(s32 *)(d + 4) = 0x7F;
        *(s32 *)(d + 0x10) = a;
        *(s32 *)(d + 0x1C) = b;
        *(s32 *)(d + 0x20) = c;
        *(s32 *)(d + 0xC) = *(s32 *)(d + 8) = *(s32 *)(s + 4);
        *(u16 *)(d + 0x24) = 8 >> s[0x30];
        *(s32 *)(d + 0x28) = (8 >> s[0x31]) * *(u16 *)(s + 0x28);
        *(s32 *)(d + 0x2C) = s[0x32];
        *(s32 *)(d + 0x30) = *(u16 *)(s + 0xC) * s[0x33];
        d += 0x34;
        a += *(s32 *)(s + 0x2C);
        b += *(s32 *)(s + 0x2C);
        c += *(s32 *)(s + 0x2C);
        s += 0x38;
    }
}

void fn_80173A28(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(s32 *)arg0 = *(s32 *)arg2;
        arg0 += arg1;
        arg2 += arg3;
    }
}

void fn_80173A64(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
    u8 *a;
    u8 *b = src + srcStride;
    a = b;
    dst[0] = (src[0] + b[0] + 1) >> 1;
    dst[1] = (src[1] + b[1] + 1) >> 1;
    dst[2] = (src[2] + b[2] + 1) >> 1;
    dst[3] = (src[3] + b[3] + 1) >> 1;
    dst += dstStride; b += srcStride;
    dst[0] = (a[0] + b[0] + 1) >> 1;
    dst[1] = (a[1] + b[1] + 1) >> 1;
    dst[2] = (a[2] + b[2] + 1) >> 1;
    dst[3] = (a[3] + b[3] + 1) >> 1;
    dst += dstStride; a += srcStride; b += srcStride;
    dst[0] = (a[0] + b[0] + 1) >> 1;
    dst[1] = (a[1] + b[1] + 1) >> 1;
    dst[2] = (a[2] + b[2] + 1) >> 1;
    dst[3] = (a[3] + b[3] + 1) >> 1;
    dst += dstStride; a += srcStride; b += srcStride;
    dst[0] = (a[0] + b[0] + 1) >> 1;
    dst[1] = (a[1] + b[1] + 1) >> 1;
    dst[2] = (a[2] + b[2] + 1) >> 1;
    dst[3] = (a[3] + b[3] + 1) >> 1;
}

void fn_80173C10(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
    u32 t, m;
    t = src[1] + 1;
    dst[0] = (u32)(src[0] + t) >> 1;
    m = src[2];
    dst[1] = (u32)(m + t) >> 1;
    t = src[3] + 1;
    dst[2] = (u32)(m + t) >> 1;
    dst[3] = (u32)(src[4] + t) >> 1;
    src += srcStride;
    dst += dstStride;
    t = src[1] + 1;
    dst[0] = (u32)(src[0] + t) >> 1;
    m = src[2];
    dst[1] = (u32)(m + t) >> 1;
    t = src[3] + 1;
    dst[2] = (u32)(m + t) >> 1;
    dst[3] = (u32)(src[4] + t) >> 1;
    src += srcStride;
    dst += dstStride;
    t = src[1] + 1;
    dst[0] = (u32)(src[0] + t) >> 1;
    m = src[2];
    dst[1] = (u32)(m + t) >> 1;
    t = src[3] + 1;
    dst[2] = (u32)(m + t) >> 1;
    dst[3] = (u32)(src[4] + t) >> 1;
    src += srcStride;
    dst += dstStride;
    t = src[1] + 1;
    dst[0] = (u32)(src[0] + t) >> 1;
    m = src[2];
    dst[1] = (u32)(m + t) >> 1;
    t = src[3] + 1;
    dst[2] = (u32)(m + t) >> 1;
    dst[3] = (u32)(src[4] + t) >> 1;
}

void fn_80173D5C(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
    u8 *s1;
    u8 *next = src + srcStride;
    u8 *dst1 = dst + dstStride;
    s1 = next;
    dst[0] = (src[0] + src[1] + next[0] + next[1] + 2) >> 2;
    dst[1] = (src[1] + src[2] + next[1] + next[2] + 2) >> 2;
    dst[2] = (src[2] + src[3] + next[2] + next[3] + 2) >> 2;
    dst[3] = (src[3] + src[4] + next[3] + next[4] + 2) >> 2;
    next += srcStride;
    dst1[0] = (s1[0] + s1[1] + next[0] + next[1] + 2) >> 2;
    dst1[1] = (s1[1] + s1[2] + next[1] + next[2] + 2) >> 2;
    dst1[2] = (s1[2] + s1[3] + next[2] + next[3] + 2) >> 2;
    dst1[3] = (s1[3] + s1[4] + next[3] + next[4] + 2) >> 2;
    s1 += srcStride;
    dst1 += dstStride;
    next += srcStride;
    dst1[0] = (s1[0] + s1[1] + next[0] + next[1] + 2) >> 2;
    dst1[1] = (s1[1] + s1[2] + next[1] + next[2] + 2) >> 2;
    dst1[2] = (s1[2] + s1[3] + next[2] + next[3] + 2) >> 2;
    dst1[3] = (s1[3] + s1[4] + next[3] + next[4] + 2) >> 2;
    s1 += srcStride;
    dst1 += dstStride;
    next += srcStride;
    dst1[0] = (s1[0] + s1[1] + next[0] + next[1] + 2) >> 2;
    dst1[1] = (s1[1] + s1[2] + next[1] + next[2] + 2) >> 2;
    dst1[2] = (s1[2] + s1[3] + next[2] + next[3] + 2) >> 2;
    dst1[3] = (s1[3] + s1[4] + next[3] + next[4] + 2) >> 2;
}

void fn_80174008(s32* out, s32* avg, s32* range, u8* src, s32 stride) {
    s32 sum;
    s32 mn;
    s32 mx;
    s32 v;
    sum = mn = mx = v = src[0];
    out[0] = v;
    v = src[1]; out[1] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[2]; out[2] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[3]; out[3] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = src[0]; out[4] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[1]; out[5] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[2]; out[6] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[3]; out[7] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = src[0]; out[8] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[1]; out[9] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[2]; out[10] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[3]; out[11] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = src[0]; out[12] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[1]; out[13] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[2]; out[14] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = src[3]; out[15] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    *avg = (sum + 8) >> 4;
    *range = mx - mn;
}

void fn_80174290(s32* out, s32* avg, s32* range, u8* src, s32 stride) {
    s32 sum;
    s32 mn;
    s32 mx;
    s32 v;
    sum = mn = mx = v = ((src[1] + 1) + src[0]) >> 1;
    out[0] = v;
    v = ((src[2] + 1) + src[1]) >> 1; out[1] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[3] + 1) + src[2]) >> 1; out[2] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[4] + 1) + src[3]) >> 1; out[3] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = ((src[1] + 1) + src[0]) >> 1; out[4] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[2] + 1) + src[1]) >> 1; out[5] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[3] + 1) + src[2]) >> 1; out[6] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[4] + 1) + src[3]) >> 1; out[7] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = ((src[1] + 1) + src[0]) >> 1; out[8] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[2] + 1) + src[1]) >> 1; out[9] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[3] + 1) + src[2]) >> 1; out[10] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[4] + 1) + src[3]) >> 1; out[11] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    src += stride;
    v = ((src[1] + 1) + src[0]) >> 1; out[12] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[2] + 1) + src[1]) >> 1; out[13] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[3] + 1) + src[2]) >> 1; out[14] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = ((src[4] + 1) + src[3]) >> 1; out[15] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    *avg = (sum + 8) >> 4;
    *range = mx - mn;
}

void fn_80174614(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
    s32 sum;
    s32 mn;
    s32 mx;
    s32 v;
    u8* b = a + stride;
    sum = mn = mx = v = (a[0] + b[0] + 1) >> 1;
    out[0] = v;
    v = (a[1] + b[1] + 1) >> 1; out[1] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + b[2] + 1) >> 1; out[2] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + b[3] + 1) >> 1; out[3] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    b += stride; a += stride;
    v = (a[0] + b[0] + 1) >> 1; out[4] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + b[1] + 1) >> 1; out[5] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + b[2] + 1) >> 1; out[6] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + b[3] + 1) >> 1; out[7] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    b += stride; a += stride;
    v = (a[0] + b[0] + 1) >> 1; out[8] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + b[1] + 1) >> 1; out[9] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + b[2] + 1) >> 1; out[10] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + b[3] + 1) >> 1; out[11] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    b += stride; a += stride;
    v = (a[0] + b[0] + 1) >> 1; out[12] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + b[1] + 1) >> 1; out[13] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + b[2] + 1) >> 1; out[14] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + b[3] + 1) >> 1; out[15] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    *avg = (sum + 8) >> 4;
    *range = mx - mn;
}

void fn_801749A8(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
    s32 sum;
    s32 mn;
    s32 mx;
    s32 v;
    u8* b = a + stride;
    sum = mn = mx = v = (a[0] + a[1] + b[0] + b[1] + 2) >> 2;
    out[0] = v;
#define STEP(i, k) v = (a[k] + a[k + 1] + b[k] + b[k + 1] + 2) >> 2; out[i] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    STEP(1, 1) STEP(2, 2) STEP(3, 3)
    a += stride; b += stride;
    STEP(4, 0) STEP(5, 1) STEP(6, 2) STEP(7, 3)
    a += stride; b += stride;
    STEP(8, 0) STEP(9, 1) STEP(10, 2) STEP(11, 3)
    a += stride; b += stride;
    STEP(12, 0) STEP(13, 1) STEP(14, 2) STEP(15, 3)
#undef STEP
    *avg = (sum + 8) >> 4;
    *range = mx - mn;
}

extern void (*lbl_801A8598[4])(s32, s32, s32, s32);

typedef struct PlaneA {
    u8 pad0[0x18];
    s32 offs[4];
    u16 stride;
    u8 pad2A[6];
    u8 shx;
    u8 shy;
    u8 pad32[2];
    u8 cnt;
    u8 pad35[3];
} PlaneA;

typedef struct PlaneB {
    u8 pad0[0x14];
    s32 dst;
    s32 src;
    u8 pad1C[0x18];
} PlaneB;

void fn_80174E4C(PlaneA *arg0, PlaneB *arg1, s32 arg2, s32 arg3) {
    s32 pad[2];
    PlaneB *b = arg1;
    PlaneA *a = arg0;
    void (**fn)(s32, s32, s32, s32);
    s32 i;
    s32 j;
    s32 base;
    s32 *p;
    u8 cnt;
    fn = &lbl_801A8598[((arg2 << 1) & 2) | (arg3 & 1)];
    for (i = 0; i < 3; i++) {
        p = a->offs;
        j = 0;
        cnt = a->cnt;
        base = (arg2 >> (a->shx + 1)) + ((arg3 >> (a->shy + 1)) * a->stride + b->src);
        for (; j < cnt; j++) {
            s32 off = *p++;
            s32 d = b->dst + off;
            (*fn)(d, a->stride, base + off, a->stride);
        }
        b++;
        a++;
    }
}

void fn_80174F20(u8* src, u8* dst, s32 a, s32 b) {
    u8 v = (b << 5) | (a * 16);
    if (a == 1) {
        s32 i;
        for (i = 0; i < 3; i++) {
            u8 n = src[0x34];
            u16* ip = (u16*)(src + 0x10);
            u8* buf = *(u8**)(dst + 8);
            s32 j;
            for (j = 0; j < n; j++) {
                buf[*ip++ * 2 + 1] = v;
            }
            dst += 0x34;
            src += 0x38;
        }
        return;
    }
    {
        BitReader* r0 = (BitReader*)(src + 0x618C);
        BitReader* r1 = (BitReader*)(src + 0x61B4);
        u16* ip = (u16*)(src + 0x10);
        u8* buf = *(u8**)(dst + 8);
        u8 n = src[0x34];
        s32 j;
        for (j = 0; j < n; j++) {
            u16 idx = *ip++;
            if (*(s32*)dst == 0) {
                s16 s;
                BITREADER_DECODE(s, r0);
                if (s == 0) {
                    buf[idx * 2 + 1] = v;
                    BITREADER_DECODE(*(s32*)dst, r1);
                } else {
                    buf[idx * 2 + 1] = v | s;
                }
            } else {
                buf[idx * 2 + 1] = v;
                *(s32*)dst -= 1;
            }
        }
    }
    {
        BitReader* r2 = (BitReader*)(src + 0x61A0);
        BitReader* r3 = (BitReader*)(src + 0x61C8);
        u16* ip = (u16*)(src + 0x38 + 0x10);
        u8* bu = *(u8**)(dst + 0x3C);
        u8* bv = *(u8**)(dst + 0x70);
        u8 n = src[0x6C];
        s32 j;
        for (j = 0; j < n; j++) {
            u16 idx = *ip++;
            s32* cnt = (s32*)(dst + 0x34);
            if (*cnt == 0) {
                s16 s;
                BITREADER_DECODE(s, r2);
                if (s == 0) {
                    bu[idx * 2 + 1] = v;
                    bv[idx * 2 + 1] = v;
                    BITREADER_DECODE(*cnt, r3);
                } else {
                    bu[idx * 2 + 1] = v | (s & 0xF);
                    bv[idx * 2 + 1] = v | ((s >> 4) & 0xF);
                }
            } else {
                bu[idx * 2 + 1] = v;
                bv[idx * 2 + 1] = v;
                *cnt -= 1;
            }
        }
    }
}

static inline s32 Walk8017533C(u8 *ent, void *tab, s32 lo, s32 hi) {
    u8 *tree;
    s32 n, v, sum = 0;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum += v;
    } while (lo >= v || v >= hi);
    return sum;
}

void fn_8017533C(void *ctx, s32 dstAddr, s32 arg2, s32 stride, s32 unused1, u16 unused2, s32 plane, s32 sel) {
    u8 *arg0 = ctx;
    s32 q[16];
    s32 b;
    s32 c;
    u8 *dst = (u8 *)dstAddr;
    u8 *ent;
    void *tab;
    void *tab2;
    u8 *tree;
    s32 lo, hi, n, v, sum, sum2;
    u8 shift;
    s32 k, m, base;
    u8 *t;

    lbl_801A85A8[sel](&q[0], &b, &c, arg2, stride);
    shift = arg0[0x6CD0];
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    ent = arg0 + plane * 0x14;
    tab2 = ent + 0x60D8;
    tab = tab2;
    sum = 0;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum += v;
    } while (lo >= v || v >= hi);
    sum2 = 0;
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    sum = (sum >> arg0[0x6CD1]) << shift;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab2) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum2 += v;
    } while (lo >= v || v >= hi);
    k = lbl_801FD048[c] * (sum2 >> arg0[0x6CD1]);
    m = k + (1 << shift);
    base = sum - k * b;
    t = lbl_801FCE08 + 0x80;
    dst[0] = t[(base + m * q[0]) >> shift];
    dst[1] = t[(base + m * q[1]) >> shift];
    dst[2] = t[(base + m * q[2]) >> shift];
    dst[3] = t[(base + m * q[3]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[4]) >> shift];
    dst[1] = t[(base + m * q[5]) >> shift];
    dst[2] = t[(base + m * q[6]) >> shift];
    dst[3] = t[(base + m * q[7]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[8]) >> shift];
    dst[1] = t[(base + m * q[9]) >> shift];
    dst[2] = t[(base + m * q[10]) >> shift];
    dst[3] = t[(base + m * q[11]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[12]) >> shift];
    dst[1] = t[(base + m * q[13]) >> shift];
    dst[2] = t[(base + m * q[14]) >> shift];
    dst[3] = t[(base + m * q[15]) >> shift];
}

void fn_8017564C(void *ctx, s32 dstAddr, s32 arg2, u16 stride, s32 cnt, s32 baseArg, u16 stride0, s32 plane, s32 sel) {
    u8 *arg0 = ctx;
    s32 c;
    s32 b;
    s32 q[16];
    u8 *dst = (u8 *)dstAddr;
    u8 *ent;
    void *tab;
    u8 *tree;
    s32 lo, hi, n, v, sum, sum2;
    u8 shift;
    s32 k, m, base;
    u8 *t;
    u8 buf[16];
    u8 buf2[16];
    s32 acc;
    s32 acc2;
    s32 w0, w1, w2, w3, w4, w5, w6, w7, w8, w9, w10, w11, w12, w13, w14, w15;
    s32 avg;
    s32 r;
    u8 left = cnt - 1;

    if (left == 1) {
        acc = 0;
        r = fn_80175DD8(arg0, buf, &acc, (u8 *)baseArg, stride0, plane);
        w0 = r * buf[0]; w1 = r * buf[1]; w2 = r * buf[2]; w3 = r * buf[3];
        w4 = r * buf[4]; w5 = r * buf[5]; w6 = r * buf[6]; w7 = r * buf[7];
        w8 = r * buf[8]; w9 = r * buf[9]; w10 = r * buf[10]; w11 = r * buf[11];
        w12 = r * buf[12]; w13 = r * buf[13]; w14 = r * buf[14]; w15 = r * buf[15];
    } else {
        acc2 = 0;
        r = fn_80175DD8(arg0, buf2, &acc2, (u8 *)baseArg, stride0, plane);
        w0 = r * buf2[0]; w1 = r * buf2[1]; w2 = r * buf2[2]; w3 = r * buf2[3];
        w4 = r * buf2[4]; w5 = r * buf2[5]; w6 = r * buf2[6]; w7 = r * buf2[7];
        w8 = r * buf2[8]; w9 = r * buf2[9]; w10 = r * buf2[10]; w11 = r * buf2[11];
        w12 = r * buf2[12]; w13 = r * buf2[13]; w14 = r * buf2[14]; w15 = r * buf2[15];
        while (--left != 0) {
            r = fn_80175DD8(arg0, buf2, &acc2, (u8 *)baseArg, stride0, plane);
            w0 += r * buf2[0]; w1 += r * buf2[1]; w2 += r * buf2[2]; w3 += r * buf2[3];
            w4 += r * buf2[4]; w5 += r * buf2[5]; w6 += r * buf2[6]; w7 += r * buf2[7];
            w8 += r * buf2[8]; w9 += r * buf2[9]; w10 += r * buf2[10]; w11 += r * buf2[11];
            w12 += r * buf2[12]; w13 += r * buf2[13]; w14 += r * buf2[14]; w15 += r * buf2[15];
        }
    }
    avg = (w0 + w1 + w2 + w3 + w4 + w5 + w6 + w7 + w8 + w9 + w10 + w11 + w12 + w13 + w14 + w15) >> 4;
    lbl_801A85A8[sel](&q[0], &b, &c, arg2, stride);
    shift = arg0[0x6CD0];
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    ent = arg0 + plane * 0x14;
    tab = ent + 0x60D8;
    sum = 0;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum += v;
    } while (lo >= v || v >= hi);
    sum2 = 0;
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    sum = ((sum >> arg0[0x6CD1]) << shift) - avg;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum2 += v;
    } while (lo >= v || v >= hi);
    k = lbl_801FD048[c] * (sum2 >> arg0[0x6CD1]);
    m = k + (1 << shift);
    base = sum - k * b;
    t = lbl_801FCE08 + 0x80;
    dst[0] = t[(base + w0 + m * q[0]) >> shift];
    dst[1] = t[(base + w1 + m * q[1]) >> shift];
    dst[2] = t[(base + w2 + m * q[2]) >> shift];
    dst[3] = t[(base + w3 + m * q[3]) >> shift];
    dst += stride;
    dst[0] = t[(base + w4 + m * q[4]) >> shift];
    dst[1] = t[(base + w5 + m * q[5]) >> shift];
    dst[2] = t[(base + w6 + m * q[6]) >> shift];
    dst[3] = t[(base + w7 + m * q[7]) >> shift];
    dst += stride;
    dst[0] = t[(base + w8 + m * q[8]) >> shift];
    dst[1] = t[(base + w9 + m * q[9]) >> shift];
    dst[2] = t[(base + w10 + m * q[10]) >> shift];
    dst[3] = t[(base + w11 + m * q[11]) >> shift];
    dst += stride;
    dst[0] = t[(base + w12 + m * q[12]) >> shift];
    dst[1] = t[(base + w13 + m * q[13]) >> shift];
    dst[2] = t[(base + w14 + m * q[14]) >> shift];
    dst[3] = t[(base + w15 + m * q[15]) >> shift];
}

extern u32 lbl_801FD008[];
s32 fn_80175DD8(u8 *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx) {
    u8 *c16 = ctx + idx * 16;
    u8 *p = *(u8 **)(c16 + 0x61dc);
    u8 *q;
    u32 v;
    u32 lo = 0, hi = 0;
    u8 *src;
    s32 step;
    u32 flag;
    s32 *st;
    u8 *node;
    s32 n;
    s32 a, b;

    *(u8 **)(c16 + 0x61dc) = p + 1;
    q = *(u8 **)(c16 + 0x61dc);
    *(u8 **)(c16 + 0x61dc) = q + 1;
    v = (*p << 8) | *q;
    if (ctx[0x6260] != 0) {
        step = stride << ((v >> 12) & 1);
        src = base + ((v >> 6) & 0x1F) * stride + (v & 0x3F);
        flag = 0x800;
    } else {
        step = stride << ((v >> 11) & 1);
        src = base + (v & 0x3F) * stride + ((v >> 6) & 0x1F);
        flag = 0x1000;
    }
    if (!((u16)v & (u16)flag)) {
        ROW1(0) ROW1(4) ROW1(8) ROW1(12)
    } else {
        ROW2(0) ROW2(4) ROW2(8) ROW2(12)
    }
    a = __cntlzw(hi);
    b = 31 - __cntlzw(lo);
    st = (s32 *)(ctx + idx * 0x14 + 0x6150);
    node = (u8 *)st[4];
    n = *(s32 *)(node + 4);
    while (n >= 0x100) {
        s32 bit = st[3];
        u32 w;
        if (bit < 0) {
            u32 *r = (u32 *)st[0];
            bit = 31;
            st[0] = (s32)(r + 1);
            w = *r;
            st[2] = w;
        } else {
            w = st[2];
        }
        st[3] = bit - 1;
        n = *(s32 *)(node + (((w >> bit) & 1) << 11) + n * 4 + 8);
    }
    *acc += *(s32 *)(node + n * 4 + 8);
    if (v & 0x8000) {
        return (*acc + ((v >> 13) & 3)) * -(s32)lbl_801FD008[b - a];
    }
    return (*acc + ((v >> 13) & 3)) * (s32)lbl_801FD008[b - a];
}

extern void (*lbl_801A85A8[])(s32 *, s32 *, s32 *, s32, s32);
extern s32 lbl_801FD048[];
void fn_8017533C_tmp(void *ctx, s32 dstAddr, s32 arg2, u16 stride, s32 unused1, u16 unused2, s32 plane, s32 sel) {
    u8 *arg0 = ctx;
    s32 c;
    s32 b;
    s32 q[16];
    u8 *dst = (u8 *)dstAddr;
    u8 *ent;
    void *tab;
    u8 *tree;
    s32 lo, hi, n, v, sum, sum2;
    u8 shift;
    s32 k, m, base;
    u8 *t;

    lbl_801A85A8[sel](&q[0], &b, &c, arg2, stride);
    shift = arg0[0x6CD0];
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    ent = arg0 + plane * 0x14;
    tab = ent + 0x60D8;
    sum = 0;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum += v;
    } while (lo >= v || v >= hi);
    sum2 = 0;
    hi = *(s32 *)(arg0 + 0x6CC8);
    lo = *(s32 *)(arg0 + 0x6CCC);
    sum = (sum >> arg0[0x6CD1]) << shift;
    do {
        tree = *(u8 **)(ent + 0x60E8);
        n = *(s32 *)(tree + 4);
        while (n >= 0x100) {
            n = *(s32 *)(tree + 8 + n * 4 + (fn_80171C50(tab) << 11));
        }
        v = *(s32 *)(tree + 8 + n * 4);
        sum2 += v;
    } while (lo >= v || v >= hi);
    k = lbl_801FD048[c] * (sum2 >> arg0[0x6CD1]);
    m = k + (1 << shift);
    base = sum - k * b;
    t = lbl_801FCE08 + 0x80;
    dst[0] = t[(base + m * q[0]) >> shift];
    dst[1] = t[(base + m * q[1]) >> shift];
    dst[2] = t[(base + m * q[2]) >> shift];
    dst[3] = t[(base + m * q[3]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[4]) >> shift];
    dst[1] = t[(base + m * q[5]) >> shift];
    dst[2] = t[(base + m * q[6]) >> shift];
    dst[3] = t[(base + m * q[7]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[8]) >> shift];
    dst[1] = t[(base + m * q[9]) >> shift];
    dst[2] = t[(base + m * q[10]) >> shift];
    dst[3] = t[(base + m * q[11]) >> shift];
    dst += stride;
    dst[0] = t[(base + m * q[12]) >> shift];
    dst[1] = t[(base + m * q[13]) >> shift];
    dst[2] = t[(base + m * q[14]) >> shift];
    dst[3] = t[(base + m * q[15]) >> shift];
}

void fn_8017630C(Ctx *arg0, In34 *arg1, s32 arg2, s32 arg3) {
    Ctx *c = arg0;
    Pl38 *pl = (Pl38 *)arg0;
    In34 *in = arg1;
    Ctx *c2 = arg0;
    s32 plane = 0;
    s32 base = (arg2 >> 1) + arg1->f18;
    s32 sel;
    s32 pad[4];
    base += ((arg3 >> 1) - 0x10) * arg0->pl[0].f28;
    sel = arg3 & 1;
    sel |= (arg2 << 1) & 2;
    base -= 0x20;
    pl = arg0->pl;
    do {
        u16 *idx = pl->f10;
        s32 *off = pl->f18;
        s32 cnt = pl->f34;
        s32 x = (arg2 >> (pl->f30 + 1)) + (((arg3 >> (pl->f31 + 1)) * pl->f28) + in->f18);
        s32 **pp = &c2->f61DC;
        s32 i = 0;
        for (; i < cnt; i++) {
            u32 t = in->f8[*idx++ * 2 + 1] & 0xF;
            if (t == 0) {
                s32 o = *off++;
                lbl_801A8598[sel](in->f14 + o, pl->f28, x + o, pl->f28);
            } else if (t == 1) {
                s32 o = *off++;
                fn_8017533C(c, in->f14 + o, x + o, pl->f28, base, arg0->pl[0].f28, plane, sel);
            } else if (t == 6) {
                s32 *s = *pp;
                s32 o = *off++;
                s32 *d = (s32 *)(in->f14 + o);
                u16 st = pl->f28;
                *d = s[0];
                d = (s32 *)((u8 *)d + st);
                *d = s[1];
                d = (s32 *)((u8 *)d + st);
                *d = s[2];
                d = (s32 *)((u8 *)d + st);
                *d = s[3];
                *pp = s + 4;
            } else {
                s32 o = *off++;
                fn_8017564C(c, in->f14 + o, x + o, pl->f28, t, base, arg0->pl[0].f28, plane, sel);
            }
        }
        plane++;
        in = (In34 *)((u8 *)in + 0x34);
        pl++;
        c2 = (Ctx *)((u8 *)c2 + 0x10);
    } while (plane < 3);
}

void fn_80176504(u8 *arg0, u8 *arg1) {
    u8 *q[2];
    u8 *in = arg1;
    s32 plane = 0;
    u8 *t = lbl_801FCE08;
    s32 **pp;
    q[0] = arg0;
    q[1] = arg0;
    do {
        u8 *tab = *(u8 **)(in + 8);
        u16 *idx = (u16 *)(q[0] + 0x10);
        u16 w = *(u16 *)(q[0] + 0xC);
        s32 *off = (s32 *)(q[0] + 0x18);
        u16 stride = *(u16 *)(q[0] + 0x28);
        u8 cnt = q[0][0x34];
        s32 i = 0;
        pp = (s32 **)(q[1] + 0x61DC);
        for (; i < cnt; i++) {
            u16 ix = *idx++;
            u8 *e = tab + ix * 2;
            u8 *d = *(u8 **)(in + 0x14) + *off++;
            u32 ty = e[1] & 0xF;
            if (ty == 0) {
                u8 c = e[0];
                u8 *n = tab + (ix - w) * 2;
                u8 U, L, R, D;
                s32 s23, s25, s24, s30, k, c2, r11, r26, f1, f2, k1, k2;
                if (n[1] & 0x77) U = c; else U = n[0];
                if (e[-1] & 0x77) L = c; else L = e[-2];
                if (e[3] & 0x77) R = c; else R = e[2];
                n = tab + (ix + w) * 2;
                if (n[1] & 0x77) D = c; else D = n[0];
                s23 = (U - D) + (L - R);
                s25 = (U - D) - (L - R);
                k = c * 8 + 4;
                c2 = c * 2;
                s24 = (U + L) - c2;
                r11 = U - L;
                s30 = (U + R) - c2;
                r26 = U - R;
                k1 = k + s23;
                k2 = k + s25;
                f1 = (D + R) - c2;
                f2 = (L + D) - c2;
                d[0] = t[((k1 + s24) >> 3) + 0x80];
                d[1] = t[((k1 + r11) >> 3) + 0x80];
                d[2] = t[((k2 + r26) >> 3) + 0x80];
                d[3] = t[((k2 + s30) >> 3) + 0x80];
                d += stride;
                d[0] = t[((k1 - r11) >> 3) + 0x80];
                d[1] = t[((k - f1) >> 3) + 0x80];
                d[2] = t[((k - f2) >> 3) + 0x80];
                d[3] = t[((k2 - r26) >> 3) + 0x80];
                d += stride;
                {
                    s32 k3 = k - s25, k4 = k - s23;
                    d[0] = t[((k3 - (D - L)) >> 3) + 0x80];
                    d[1] = t[((k - s30) >> 3) + 0x80];
                    d[2] = t[((k - s24) >> 3) + 0x80];
                    d[3] = t[((k4 - (D - R)) >> 3) + 0x80];
                    d += stride;
                    d[0] = t[((k3 + f2) >> 3) + 0x80];
                    d[1] = t[((k3 + (D - L)) >> 3) + 0x80];
                    d[2] = t[((k4 + (D - R)) >> 3) + 0x80];
                    d[3] = t[((k4 + f1) >> 3) + 0x80];
                }
            } else if (ty == 1) {
                s32 sp[16];
                u8 b = e[0];
                u8 shift = arg0[0x6CD0];
                s32 a = (b << shift) - fn_80172448(arg0, sp, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), plane);
                d[0] = t[((sp[0] + a) >> shift) + 0x80]; d[1] = t[((sp[1] + a) >> shift) + 0x80]; d[2] = t[((sp[2] + a) >> shift) + 0x80]; d[3] = t[((sp[3] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[4] + a) >> shift) + 0x80]; d[1] = t[((sp[5] + a) >> shift) + 0x80]; d[2] = t[((sp[6] + a) >> shift) + 0x80]; d[3] = t[((sp[7] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[8] + a) >> shift) + 0x80]; d[1] = t[((sp[9] + a) >> shift) + 0x80]; d[2] = t[((sp[10] + a) >> shift) + 0x80]; d[3] = t[((sp[11] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[12] + a) >> shift) + 0x80]; d[1] = t[((sp[13] + a) >> shift) + 0x80]; d[2] = t[((sp[14] + a) >> shift) + 0x80]; d[3] = t[((sp[15] + a) >> shift) + 0x80];
            } else if (ty == 6) {
                s32 *s = *pp;
                u8 *p = d + stride;
                s32 s1 = s[1], s2 = s[2], s3 = s[3];
                *(s32 *)d = s[0];
                *(s32 *)p = s1;
                p += stride;
                *(s32 *)p = s2;
                p += stride;
                *(s32 *)p = s3;
                *pp = s + 4;
            } else {
                s32 sp[16];
                u8 b = e[0];
                u8 shift = arg0[0x6CD0];
                s32 a = (b << shift) - fn_80172B8C(arg0, sp, ty, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), plane);
                d[0] = t[((sp[0] + a) >> shift) + 0x80]; d[1] = t[((sp[1] + a) >> shift) + 0x80]; d[2] = t[((sp[2] + a) >> shift) + 0x80]; d[3] = t[((sp[3] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[4] + a) >> shift) + 0x80]; d[1] = t[((sp[5] + a) >> shift) + 0x80]; d[2] = t[((sp[6] + a) >> shift) + 0x80]; d[3] = t[((sp[7] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[8] + a) >> shift) + 0x80]; d[1] = t[((sp[9] + a) >> shift) + 0x80]; d[2] = t[((sp[10] + a) >> shift) + 0x80]; d[3] = t[((sp[11] + a) >> shift) + 0x80];
                d += stride;
                d[0] = t[((sp[12] + a) >> shift) + 0x80]; d[1] = t[((sp[13] + a) >> shift) + 0x80]; d[2] = t[((sp[14] + a) >> shift) + 0x80]; d[3] = t[((sp[15] + a) >> shift) + 0x80];
            }
        }
        plane++;
        q[0] += 0x38;
        in += 0x34;
        q[1] += 0x10;
    } while (plane < 3);
}

#pragma optimization_level 1
void fn_80176BD4(Fn176Ctx** arg0, Fn176Plane* d0) {
    u8* ctx = (u8*)*arg0;
    BitReader* ra = (BitReader*)(ctx + 0x6234);
    BitReader* rb = (BitReader*)(ctx + 0x6248);
    Fn176Plane* d1 = d0 + 1;
    Fn176Plane* d2 = d0 + 2;
    s32 run1 = 0;
    s32 run2 = 0;
    s32 flip = 0;
    s32 q = 0;
    s32 y;
    s32 x;
    s32 t;
    s32 bit;
    if (ra->ptr != NULL) {
        BITREADER_GETBIT(bit, ra);
        flip = bit;
        run1 = 0;
        do {
            t = fn_80171C90(ra);
            run1 += t;
        } while (t >= 0xFF);
    }
    if (rb->ptr != NULL) {
        BITREADER_GETBIT(bit, rb);
        q = bit << 1;
        BITREADER_GETBIT(bit, rb);
        q |= bit;
        run2 = 0;
        do {
            t = fn_80171C90(rb);
            run2 += t;
        } while (t >= 0xFF);
    }
    for (y = 0; y < (*arg0)->h; y += 8) {
        d0->pos = d0->rowPos;
        d1->pos = d1->rowPos;
        d2->pos = d2->rowPos;
        for (x = 0; x < (*arg0)->w; x += 8) {
            if (run2 == 0) {
                BITREADER_GETBIT(bit, rb);
                q = lbl_8017B3E8[bit][q];
                run2 = 0;
                do {
                    t = fn_80171C90(rb);
                    run2 += t;
                } while (t >= 0xFF);
            }
            run2--;
            if (q == 0) {
                Fn176Plane* p = d0;
                u8* s = ctx;
                u8* rd = ctx;
                s32 c = 0;
                do {
                    u8 n = s[0x34];
                    u16* ip = (u16*)(s + 0x10);
                    s32 k = 0;
                    while (k < n) {
                        u16 idx = *ip++;
                        s32 sum = 0;
                        s32 hi = *(s32*)(ctx + 0x6CCC);
                        s32 lo = *(s32*)(ctx + 0x6CC8);
                        do {
                            t = fn_80171C90((BitReader*)(rd + 0x60D8));
                            sum += t;
                        } while (hi >= t || t >= lo);
                        k++;
                        p->val += sum;
                        p->buf[idx * 2] = p->val;
                    }
                    c++;
                    p++;
                    s += 0x38;
                    rd += 0x14;
                } while (c < 3);
                fn_80174F20(ctx, (u8*)d0, 0, q);
            } else {
                d0->val = 0x7F;
                d1->val = 0x7F;
                d2->val = 0x7F;
                if (run1 == 0) {
                    run1 = 0;
                    flip ^= 1;
                    do {
                        t = fn_80171C90(ra);
                        run1 += t;
                    } while (t >= 0xFF);
                }
                run1--;
                fn_80174F20(ctx, (u8*)d0, flip, q);
            }
            d0->pos += d0->colPosStep;
            d0->buf += d0->colBufStep * 2;
            d1->pos += d1->colPosStep;
            d1->buf += d1->colBufStep * 2;
            d2->pos += d2->colPosStep;
            d2->buf += d2->colBufStep * 2;
        }
        d0->rowPos += d0->rowPosStep;
        d0->rowBuf += d0->rowBufStep * 2;
        d0->buf = d0->rowBuf;
        d1->rowPos += d1->rowPosStep;
        d1->rowBuf += d1->rowBufStep * 2;
        d1->buf = d1->rowBuf;
        d2->rowPos += d2->rowPosStep;
        d2->rowBuf += d2->rowBufStep * 2;
        d2->buf = d2->rowBuf;
    }
}
#pragma optimization_level reset
void fn_80177004(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *c = *(u8 **)arg0;
    struct { u8 pre[0x50]; S8 s; } T;
    s32 i, j, sel = -1;
    s32 v0, v1;
    u8 *ent;
    fn_8017399C(c, SP, arg1, arg2, arg3);
    fn_80176BD4(arg0, SP);
    T.s.p[0].c = arg1;
    T.s.p[0].b = T.s.p[0].a = *(u8 **)(c + 4);
    T.s.p[1].c = arg1 + *(s32 *)(c + 0x2c);
    T.s.p[1].b = T.s.p[1].a = *(u8 **)(c + 0x3c);
    T.s.p[2].c = T.s.p[1].c + *(s32 *)(c + 0x64);
    T.s.p[2].b = T.s.p[2].a = *(u8 **)(c + 0x74);
    for (i = 0; i < *(u16 *)((u8 *)arg0 + 6); i += 8) {
        T.s.p[0].d = T.s.p[0].c;
        T.s.p[1].d = T.s.p[1].c;
        T.s.p[2].d = T.s.p[2].c;
        for (j = 0; j < *(u16 *)((u8 *)arg0 + 4); j += 8) {
            u8 m = T.s.p[0].a[1];
            s32 t = (m >> 5) & 3;
            if (t == 0) {
                fn_80176504(c, SP);
            } else {
                s32 q = t - 1;
                if (q != sel) {
                    sel = q;
                    if (q == 0) {
                        T.s.p[0].e = T.s.p[0].f; T.s.p[1].e = T.s.p[1].f; T.s.p[2].e = T.s.p[2].f;
                    } else {
                        T.s.p[0].e = T.s.p[0].g; T.s.p[1].e = T.s.p[1].g; T.s.p[2].e = T.s.p[2].g;
                    }
                    v1 = 0;
                    v0 = 0;
                }
                ent = c + sel;
                DEC(c, 0x621c, 0x620c, v0, ent[0x6cd2])
                DEC(c, 0x6230, 0x6220, v1, ent[0x6cd4])
                if (!((m >> 4) & 1)) fn_8017630C((void *)c, SP, j * 2 + v0, i * 2 + v1);
                else fn_80174E4C((void *)c, SP, j * 2 + v0, i * 2 + v1);
            }
            T.s.p[0].d += T.s.p[0].h; T.s.p[0].a += T.s.p[0].j * 2;
            T.s.p[1].d += T.s.p[1].h; T.s.p[1].a += T.s.p[1].j * 2;
            T.s.p[2].d += T.s.p[2].h; T.s.p[2].a += T.s.p[2].j * 2;
        }
        T.s.p[0].c += T.s.p[0].i; T.s.p[0].b += T.s.p[0].k * 2; T.s.p[0].a = T.s.p[0].b;
        T.s.p[1].c += T.s.p[1].i; T.s.p[1].b += T.s.p[1].k * 2; T.s.p[1].a = T.s.p[1].b;
        T.s.p[2].c += T.s.p[2].i; T.s.p[2].b += T.s.p[2].k * 2; T.s.p[2].a = T.s.p[2].b;
    }
}

void fn_80177440(void) {
    M2C_UNK fn_801710F0();
    fn_801710F0();
}

void fn_80177460(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u16 *, 4) = (u16) M2C_FIELD(arg1, u16 *, 0);
    M2C_FIELD(arg0, u16 *, 6) = (u16) M2C_FIELD(arg1, u16 *, 2);
    M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(arg1, u8 *, 4);
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg1, u8 *, 5);
}

s32 fn_80177484(void *arg0) {
    s32 var_r4;
    s32 var_r5;
    s32 temp_r6;
    u16 temp_r3;
    s32 temp_r7;
    u16 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u16 *, 4);
    temp_r6 = temp_r4 / 4;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) == 2) {
        var_r4 = temp_r6 >> 1;
    } else {
        var_r4 = temp_r6;
    }
    temp_r3 = M2C_FIELD(arg0, u16 *, 6);
    temp_r7 = temp_r3 / 4;
    if ((u8) M2C_FIELD(arg0, u8 *, 9) == 2) {
        var_r5 = temp_r7 >> 1;
    } else {
        var_r5 = temp_r7;
    }
    return ((((temp_r6 + 2) * (temp_r7 + 2)) + ((var_r4 + 2) * (var_r5 + 2) * 2)) * 2) + 0x6CD8;
}

void fn_80171450(void **arg0, s32 arg1, u8 arg2, u8 arg3);
#pragma push
#pragma peephole on
void fn_801774F8(Fn7F8Src *arg0, u8 *arg1) {
    Fn7F8Ent *e;
    u8 *end;
    s32 i, j;
    u8 *p;
    s32 f;
    arg0->dst = arg1;
    fn_80171450((void **)arg0, 0, 1, 1);
    fn_80171450((void **)arg0, 1, arg0->a, arg0->b);
    fn_80171450((void **)arg0, 2, arg0->a, arg0->b);
    f = (arg0->w >= arg0->h);
    *(u8 *)(arg1 + 0x6260) = f;
    if ((u8)f) {
        *(u16 *)(arg1 + 0x625C) = 0x46;
        *(u16 *)(arg1 + 0x625E) = 0x26;
    } else {
        *(u16 *)(arg1 + 0x625C) = 0x26;
        *(u16 *)(arg1 + 0x625E) = 0x46;
    }
    *(u8 **)(arg1 + 0x61B0) = arg1 + 0x30C0;
    *(u8 **)(arg1 + 0x619C) = arg1 + 0x30C0;
    *(u8 **)(arg1 + 0x61D8) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x61C4) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x6110) = arg1 + 0xA8;
    *(u8 **)(arg1 + 0x60FC) = arg1 + 0xA8;
    *(u8 **)(arg1 + 0x60E8) = arg1 + 0xA8;
    *(u8 **)(arg1 + 0x614C) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x6138) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x6124) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x6188) = arg1 + 0x20B8;
    *(u8 **)(arg1 + 0x6174) = arg1 + 0x20B8;
    *(u8 **)(arg1 + 0x6160) = arg1 + 0x20B8;
    *(u8 **)(arg1 + 0x6230) = arg1 + 0x40C8;
    *(u8 **)(arg1 + 0x621C) = arg1 + 0x40C8;
    *(u8 **)(arg1 + 0x6258) = arg1 + 0x50D0;
    *(u8 **)(arg1 + 0x6244) = arg1 + 0x50D0;
    end = arg1 + 0x6CD8;
    e = (Fn7F8Ent *)arg1;
    for (i = 0; i < 3; i++, e++) {
        e->p0 = end;
        e->p4 = end + e->uC * 2 + 2;
        p = e->p0;
        end += e->uC * e->uE * 2;
        for (j = e->uC; j > 0; j--) {
            p[0] = 0x7F;
            p[1] = 0xFF;
            p += 2;
        }
        p = end;
        for (j = e->uC; j > 0; j--) {
            p[-2] = 0x7F;
            p[-1] = 0xFF;
            p -= 2;
        }
        p = e->p0 + e->uC * 2;
        for (j = e->uE - 2; j > 0; j--) {
            p[0] = 0x7F;
            p[1] = 0xFF;
            p += e->uC * 2;
        }
        p = e->p0 + e->uC * 4 - 2;
        for (j = e->uE - 2; j > 0; j--) {
            p[0] = 0x7F;
            p[1] = 0xFF;
            p += e->uC * 2;
        }
    }
}
#pragma pop
void fn_8017795C(u8 **arg0, u8 *arg1, u8 *arg2) {
    u8 *ctx = *arg0;
    u32 hdr = (u32)arg1 + 0x48;
    s32 i;
    u8 *p;
    s32 *s;
    u32 v;
    u32 *q;

    ctx[0x6CD0] = arg1[1];
    SETUP(0x8, 0x618C);
    SETUP(0xC, 0x61B4);
    SETUP(0x10, 0x61A0);
    SETUP(0x14, 0x61C8);
    SETUP(0x18, 0x60D8);
    SETUP(0x1C, 0x6150);
    SETUP(0x20, 0x61DC);
    SETUP(0x24, 0x60EC);
    SETUP(0x28, 0x6164);
    SETUP(0x2C, 0x61EC);
    SETUP(0x30, 0x6100);
    SETUP(0x34, 0x6178);
    SETUP(0x38, 0x61FC);
    SETUP(0x3C, 0x6114);
    SETUP(0x40, 0x6128);
    SETUP(0x44, 0x613C);

    s = *(s32 **)(ctx + 0x619C);
    lbl_802000E8 = 0;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x6190) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x618C);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x61C4);
    lbl_802000E8 = 0;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x61B8) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x61B4);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x60E8);
    lbl_802000E8 = 1;
    lbl_802000EC = arg1[0];
    s[0] = 0x100;
    if (F(ctx, 0x60DC) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x60D8);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x6160);
    lbl_802000E8 = 0;
    lbl_802000EC = 2;
    s[0] = 0x100;
    if (F(ctx, 0x6154) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x6150);
    } else {
        s[1] = 0;
    }
    *(s32 *)(ctx + 0x6CC8) = 0x7F << arg1[0];
    *(s32 *)(ctx + 0x6CCC) = -0x80 << arg1[0];
    fn_80171860((char *)ctx);
    fn_80171B14(ctx);
    fn_80171D00(ctx, *(u16 *)(arg1 + 4), *(u16 *)(arg1 + 6));
    p = ctx;
    for (i = 0; i < 3; i++) {
        fn_801738C0(ctx, i, arg2);
        arg2 += *(s32 *)(p + 0x2C);
        p += 0x38;
    }
}

void fn_80177E5C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fn_80177E80(s32, s32, s32, s32, s32);
    fn_80177E80(arg0, arg1, arg2, arg3, arg2);
}

extern void fn_80177004(void *, s32, s32, s32);
void fn_80177E80(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *ctx = *arg0;
    u32 hdr = (u32)arg1 + 0x4c;
    s32 *s;
    ctx[0x6cd0] = arg1[1];
    ctx[0x6cd1] = arg1[0];
    ctx[0x6cd2] = arg1[2];
    ctx[0x6cd4] = arg1[3];
    ctx[0x6cd3] = arg1[4];
    ctx[0x6cd5] = arg1[5];
    SETUP(0x8, 0x618c);
    SETUP(0xc, 0x61b4);
    SETUP(0x10, 0x61a0);
    SETUP(0x14, 0x61c8);
    SETUP(0x18, 0x60d8);
    SETUP(0x1c, 0x6150);
    SETUP(0x20, 0x61dc);
    SETUP(0x24, 0x60ec);
    SETUP(0x28, 0x6164);
    SETUP(0x2c, 0x61ec);
    SETUP(0x30, 0x6100);
    SETUP(0x34, 0x6178);
    SETUP(0x38, 0x61fc);
    SETUP(0x3c, 0x620c);
    SETUP(0x40, 0x6220);
    SETUP(0x44, 0x6248);
    SETUP(0x48, 0x6234);
    s = *(s32 **)(ctx + 0x619c);
    lbl_802000E8 = 0;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x6190) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x618c);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x61c4);
    lbl_802000E8 = 0;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x61b8) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x61b4);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x60e8);
    lbl_802000E8 = 1;
    lbl_802000EC = arg1[0];
    s[0] = 0x100;
    if (F(ctx, 0x60dc) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x60d8);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x6160);
    lbl_802000E8 = 0;
    lbl_802000EC = 2;
    s[0] = 0x100;
    if (F(ctx, 0x6154) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x6150);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x621c);
    lbl_802000E8 = 1;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x6210) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x620c);
    } else {
        s[1] = 0;
    }
    s = *(s32 **)(ctx + 0x6258);
    lbl_802000E8 = 0;
    lbl_802000EC = 0;
    s[0] = 0x100;
    if (F(ctx, 0x624c) != 0) {
        s[1] = fn_801715D0(s, ctx + 0x6248);
    } else {
        s[1] = 0;
    }
    *(s32 *)(ctx + 0x6cc8) = 0x7f << arg1[0];
    *(s32 *)(ctx + 0x6ccc) = -0x80 << arg1[0];
    fn_80177004(arg0, arg2, arg3, arg4);
}

void fn_80178410(u8 *src, s16 *dst, s32 channels, u32 first, u32 count, u8 *st) {
    s32 *tbl = lbl_801A85B8;
    s16 *buf;
    s16 *end;
    s32 pad[4];
    if (src == NULL) return;
    buf = *(s16 **)(st + 0x10);
    end = *(s16 **)(st + 0x14);
    if (channels == 2) {
        if (first == 1) {
            u8 a = src[0];
            u8 b = src[1];
            *(s16 *)(st + 8) = (a << 8) | (b & 0x80);
            st[0xB] = b & 0x7F;
            a = src[2];
            b = src[3];
            src += 4;
            *(s16 *)(st + 0x20) = (a << 8) | (b & 0x80);
            st[0x23] = b & 0x7F;
            dst[1] = *(s16 *)(st + 8);
            dst[0] = *(s16 *)(st + 0x20);
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        while (count != 0) {
            u32 b = *src;
            ADPCM_STEP(*(s16 *)(st + 8), st[0xB], ((s32)b >> 4));
            dst[1] = *(s16 *)(st + 8);
            ADPCM_STEP(*(s16 *)(st + 0x20), st[0x23], b);
            src++;
            dst[0] = *(s16 *)(st + 0x20);
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        *(u8 **)(st + 0) = src;
        *(u8 **)(st + 0x18) = src;
        *(s16 **)(st + 4) = dst;
        *(s16 **)(st + 0x1C) = dst;
        return;
    }
    if (first == 1) {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        *(s16 *)(st + 8) = (a << 8) | (b & 0x80);
        st[0xB] = b & 0x7F;
        dst[1] = *(s16 *)(st + 8);
        dst[0] = *(s16 *)(st + 8);
        dst += 2;
        if (dst >= end) dst = buf;
        count--;
    }
    while (count != 0) {
        u32 m = (u32)st;
        ADPCM_STEP(*(s16 *)(st + 8), st[0xB], (m >> 4));
        dst[1] = *(s16 *)(st + 8);
        dst[0] = *(s16 *)(st + 8);
        dst += 2;
        if (dst >= end) dst = buf;
        ADPCM_STEP(*(s16 *)(st + 8), st[0xB], m);
        src++;
        dst[3] = *(s16 *)(st + 8);
        dst[2] = *(s16 *)(st + 8);
        dst += 2;
        if (dst >= end) dst = buf;
        count -= 2;
    }
    *(u8 **)(st + 0) = src;
    *(s16 **)(st + 4) = dst;
}
extern f32 lbl_80201CB8;
extern f32 lbl_80201CBC;
extern f32 lbl_80201CC0;
extern f32 lbl_80201CC4;
extern f32 lbl_80201CC8;
extern f32 lbl_80201CCC;
extern f32 lbl_80201CD0;