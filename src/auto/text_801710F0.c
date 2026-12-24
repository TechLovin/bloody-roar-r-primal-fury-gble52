/* 0x801710F0-0x8017882C. File name unknown. */
#include "common.h"

#define GX1(M1, M2, n, o) v[n] = p[o]; M1 |= 1 << p[o]; M2 |= 0x80000000 >> p[o];

#define GROWA(M1, M2, r) GX1(M1, M2, r*4+0, 0) GX1(M1, M2, r*4+1, 1) GX1(M1, M2, r*4+2, 2) GX1(M1, M2, r*4+3, 3)

#define GROWB(M1, M2, r) GX1(M1, M2, r*4+0, 0) GX1(M1, M2, r*4+1, 2) GX1(M1, M2, r*4+2, 4) GX1(M1, M2, r*4+3, 6)

typedef struct P8 { u8 *a; u8 *b; s32 c, d, e, f, g; u16 h; u16 pad; s32 i, j, k; s32 t0, t1; } P8;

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

extern u32 lbl_801FD008[];

#define NIB(o, off) { u32 t = (src[off] >> 4) & 0xF; out[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t; }

#define ROW1(r) NIB(r, 0) NIB(r + 1, 1) NIB(r + 2, 2) NIB(r + 3, 3) src += step;

#define ROW2(r) NIB(r, 0) NIB(r + 1, 2) NIB(r + 2, 4) NIB(r + 3, 6) src += step;

#define F(p, o) (*(u32 *)((p) + (o)))

#define SETUP(hoff, a) \
    do { \
        u32 *qq = (u32 *)(hdr + *(u32 *)(arg1 + (hoff))); \
        if ((F(ctx, (a) + 4) = *qq) == 0) { \
            F(ctx, (a)) = 0; \
        } else { \
            F(ctx, (a)) = (u32)(qq + 1); \
        } \
        F(ctx, (a) + 0xC) = -1; \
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

/* IMA ADPCM channel state and tables */
typedef struct AdpcmState {
    u8 *src;
    s16 *dst;
    s16 pred;
    u8 padA;
    u8 index;
    u8 padC[4];
    s16 *buf;
    s16 *end;
} AdpcmState;
typedef struct AdpcmTables {
    s32 indexTable[16];
    s32 stepTable[89];
} AdpcmTables;

static inline void AdpcmDecodeNibble(AdpcmState *st, AdpcmTables *tables, s32 code) {
    s32 index = st->index;
    s32 pred = st->pred;
    s32 step = tables->stepTable[index];
    s32 diff = step >> 3;

    if (code & 1) diff += step >> 2;
    if (code & 2) diff += step >> 1;
    if (code & 4) diff += step;
    if (code & 8) {
        pred -= diff;
        if (pred < -0x8000) pred = -0x8000;
    } else {
        pred += diff;
        if (pred > 0x7FFF) pred = 0x7FFF;
    }
    index += tables->indexTable[code];
    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }
    st->pred = pred;
    st->index = index;
}

typedef struct AdpcmRing {
    s16 *start;
    s16 *end;
} AdpcmRing;

static s32 sAdpcmIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8,
};
static s32 sAdpcmStepTable[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

#define ADPCM_DECODE_NIBBLE(ST, NIB) \
    do { \
        index = (ST)->index; \
        pred = (ST)->pred; \
        step = sAdpcmStepTable[index]; \
        diff = step >> 3; \
        if ((NIB) & 1) diff += step >> 2; \
        if ((NIB) & 2) diff += step >> 1; \
        if ((NIB) & 4) diff += step; \
        if ((NIB) & 8) { \
            pred -= diff; \
            if (pred < -0x8000) pred = -0x8000; \
        } else { \
            pred += diff; \
            if (pred > 0x7FFF) pred = 0x7FFF; \
        } \
        index += sAdpcmIndexTable[NIB]; \
        if (index < 0) index = 0; \
        else if (index > 88) index = 88; \
        (ST)->pred = pred; \
        (ST)->index = index; \
    } while (0)

typedef struct AdpcmWork {
    s32 diff;
    s32 index;
    s32 pred;
    s32 step;
} AdpcmWork;

#define ADPCM_DECODE_WORK(ST, NIB) \
    do { \
        w.index = (ST)->index; \
        w.pred = (ST)->pred; \
        w.step = sAdpcmStepTable[w.index]; \
        w.diff = w.step >> 3; \
        if ((NIB) & 1) w.diff += w.step >> 2; \
        if ((NIB) & 2) w.diff += w.step >> 1; \
        if ((NIB) & 4) w.diff += w.step; \
        if ((NIB) & 8) { \
            w.pred -= w.diff; \
            if (w.pred < -0x8000) w.pred = -0x8000; \
        } else { \
            w.pred += w.diff; \
            if (w.pred > 0x7FFF) w.pred = 0x7FFF; \
        } \
        w.index += sAdpcmIndexTable[NIB]; \
        if (w.index < 0) w.index = 0; \
        else if (w.index > 88) w.index = 88; \
        (ST)->pred = w.pred; \
        (ST)->index = w.index; \
    } while (0)

static inline s16 AdpcmDecodeHigh(AdpcmState *st, u8 code) {
    s32 index;
    s32 pred;
    s32 step;
    s32 diff;

    ADPCM_DECODE_NIBBLE(st, code >> 4);
    return pred;
}

static inline s16 AdpcmDecodeLow(AdpcmState *st, u8 code) {
    s32 index;
    s32 pred;
    s32 step;
    s32 diff;

    ADPCM_DECODE_NIBBLE(st, code & 0xF);
    return pred;
}

static inline s16 AdpcmDecodeSample(AdpcmState *st, u8 code) {
    s32 index = st->index;
    s32 pred = st->pred;
    s32 step = sAdpcmStepTable[index];
    s32 diff = step >> 3;

    if (code & 1) diff += step >> 2;
    if (code & 2) diff += step >> 1;
    if (code & 4) diff += step;
    if (code & 8) {
        pred -= diff;
        if (pred < -0x8000) pred = -0x8000;
    } else {
        pred += diff;
        if (pred > 0x7FFF) pred = 0x7FFF;
    }
    index += sAdpcmIndexTable[code];
    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }
    st->pred = pred;
    st->index = index;
    return pred;
}

#define ADPCM_DECODE(ST, NIB) \
    do { \
        s32 index_ = (ST)->index; \
        s32 pred_ = (ST)->pred; \
        s32 step_ = sAdpcmStepTable[index_]; \
        s32 diff_ = step_ >> 3; \
        if ((NIB) & 1) diff_ += step_ >> 2; \
        if ((NIB) & 2) diff_ += step_ >> 1; \
        if ((NIB) & 4) diff_ += step_; \
        if ((NIB) & 8) { \
            pred_ -= diff_; \
            if (pred_ < -0x8000) pred_ = -0x8000; \
        } else { \
            pred_ += diff_; \
            if (pred_ > 0x7FFF) pred_ = 0x7FFF; \
        } \
        index_ += sAdpcmIndexTable[NIB]; \
        if (index_ < 0) index_ = 0; \
        else if (index_ > 88) index_ = 88; \
        (ST)->pred = pred_; \
        (ST)->index = index_; \
    } while (0)

extern u8 lbl_801FCE08[];
typedef struct { u8 pad0[4]; u16 w; u16 h; } Fn171450Src;
typedef struct {
    u8 pad0[4];
    u8 *buf;
    u16 u8_, uA, uC, uE, u10, u12, u14, u16_;
    s32 u18, u1C, u20, u24;
    u16 u28, u2A;
    s32 u2C;
    u8 u30, u31, u32, u33, u34;
} Fn171450Ent;
typedef struct BitReader {
    u32 *ptr;
    u32 unk4;
    u32 cache;
    s32 bits;
    u32 *tree;
} BitReader;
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
    s32 ref;
    s32 refs[2]; /* past, future */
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

typedef struct HuffTree {
    s32 count;
    s32 root;
    s32 child[2][512];
} HuffTree;

static inline s32 BitReader_GetBit(BitReader *r) {
    s32 n = r->bits;
    u32 v;
    u32 bit;
    if (n < 0) {
        u32 *p = r->ptr;
        n = 31;
        r->ptr = p + 1;
        v = *p;
        r->cache = v;
    } else {
        v = r->cache;
    }
    bit = v >> n;
    r->bits = n - 1;
    return bit & 1;
}

#define BITREADER_DECODE_TREE(out, r) \
    do { \
        HuffTree *tree_ = (HuffTree *)(r)->tree; \
        s32 idx_ = tree_->root; \
        while (idx_ >= 0x100) { \
            s32 bit_ = BitReader_GetBit(r); \
            idx_ = tree_->child[bit_][idx_]; \
        } \
        (out) = tree_->child[0][idx_]; \
    } while (0)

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
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
extern void (*lbl_801A8598[4])(s32, s32, s32, s32);
extern void fn_8017533C(void *, s32, s32, s32, s32, u16, s32, s32);
extern void (*lbl_801A85A8[])(s32 *, s32 *, s32 *, s32, s32);
extern s32 lbl_801FD048[];
extern void fn_8017564C(void *, s32, s32, u16, s32, s32, u16, s32, s32);
extern s32 fn_80175DD8(u8 *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx);
typedef struct { u8 pad0[0x8]; u8 *f8; u8 pad1[0x8]; s32 f14; s32 f18; u8 pad2[0x18]; } In34;
typedef struct { u8 pad0[0x10]; u16 f10[4]; s32 f18[4]; u16 f28; u8 pad2[6]; u8 f30; u8 f31; u8 pad3[2]; u8 f34; u8 pad4[3]; } Pl38;
typedef struct { Pl38 pl[3]; u8 pad[0x61DC - 3 * 0x38]; s32 *f61DC; } Ctx;

struct PoolNode *next;

u8 pad[0x19];

u8 idx;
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

#pragma push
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
#pragma pop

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

#pragma push
#pragma dont_inline on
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
#pragma pop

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

#pragma push
#pragma dont_inline on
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
#pragma pop

extern s32 fn_80171C50(void *);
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

void fn_80174290(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
    s32 sum;
    s32 mn;
    s32 mx;
    s32 v;
    sum = mn = mx = v = (a[0] + (a + 1)[0] + 1) >> 1;
    out[0] = v;
    v = (a[1] + (a + 1)[1] + 1) >> 1; out[1] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + (a + 1)[2] + 1) >> 1; out[2] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + (a + 1)[3] + 1) >> 1; out[3] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    a += stride;
    v = (a[0] + (a + 1)[0] + 1) >> 1; out[4] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + (a + 1)[1] + 1) >> 1; out[5] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + (a + 1)[2] + 1) >> 1; out[6] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + (a + 1)[3] + 1) >> 1; out[7] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    a += stride;
    v = (a[0] + (a + 1)[0] + 1) >> 1; out[8] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + (a + 1)[1] + 1) >> 1; out[9] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + (a + 1)[2] + 1) >> 1; out[10] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + (a + 1)[3] + 1) >> 1; out[11] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    a += stride;
    v = (a[0] + (a + 1)[0] + 1) >> 1; out[12] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[1] + (a + 1)[1] + 1) >> 1; out[13] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[2] + (a + 1)[2] + 1) >> 1; out[14] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
    v = (a[3] + (a + 1)[3] + 1) >> 1; out[15] = v; sum += v; if (v < mn) { mn = v; } else if (v > mx) { mx = v; }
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
    u8 n;
    u16* ip;
    u8* buf;
    u8 v = (b << 5) | (a << 4);
    s32 i;
    s32 j;
    if (a == 1) {
        for (i = 0; i < 3; i++) {
            n = src[0x34];
            buf = *(u8**)(dst + 8);
            for (j = 0; j < n; j++) {
                buf[((u16*)(src + 0x10))[j] * 2 + 1] = v;
            }
            dst += 0x34;
            src += 0x38;
        }
    } else {
        {
            BitReader* r0 = (BitReader*)(src + 0x618C);
            BitReader* r1 = (BitReader*)(src + 0x61B4);
            ip = (u16*)(src + 0x10);
            buf = *(u8**)(dst + 8);
            n = src[0x34];
            for (j = 0; j < n; j++) {
                u16 idx = *ip++;
                if (*(s32*)dst == 0) {
                    s16 s;
                    BITREADER_DECODE_TREE(s, r0);
                    if (s == 0) {
                        buf[idx * 2 + 1] = v;
                        BITREADER_DECODE_TREE(*(s32*)dst, r1);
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
            u8* bu = *(u8**)(dst + 0x3C);
            u8* bv = *(u8**)(dst + 0x70);
            ip = (u16*)(src + 0x38 + 0x10);
            n = src[0x6C];
            for (j = 0; j < n; j++) {
                u16 idx = *ip++;
                if (*(s32*)(dst + 0x34) == 0) {
                    s16 s;
                    BITREADER_DECODE_TREE(s, r2);
                    if (s == 0) {
                        bu[idx * 2 + 1] = v;
                        bv[idx * 2 + 1] = v;
                        BITREADER_DECODE_TREE(*(s32*)(dst + 0x34), r3);
                    } else {
                        bu[idx * 2 + 1] = v | (s & 0xF);
                        bv[idx * 2 + 1] = v | ((s >> 4) & 0xF);
                    }
                } else {
                    bu[idx * 2 + 1] = v;
                    bv[idx * 2 + 1] = v;
                    *(s32*)(dst + 0x34) -= 1;
                }
            }
        }
    }
}

#pragma push
#pragma dont_inline on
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
#pragma pop

#pragma push
#pragma dont_inline on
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
#pragma pop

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

typedef struct Fn176State {
    Pl38 planes[3];
    u8 padA8[0x60D8 - 3 * 0x38];
    BitReader dcReaders[3];
    u8 pad6114[0x6234 - 0x6114];
    BitReader procReader;
    BitReader typeReader;
    u8 pad625C[0x6CC8 - 0x625C];
    s32 dcMax;
    s32 dcMin;
} Fn176State;

static inline s32 decodeUOvfSym(BitReader *r, s32 overflow) {
    s32 sum = 0;
    s32 value;
    do {
        value = fn_80171C90(r);
        sum += value;
    } while (value >= overflow);
    return sum;
}

static inline void decodeRun(BitReader *r, s32 *count) {
    s32 value;
    *count = 0;
    do {
        value = fn_80171C90(r);
        *count += value;
    } while (value >= 0xFF);
}

static inline s32 decodeSOvfSym(BitReader *r, s32 min, s32 max) {
    s32 sum = 0;
    s32 value;
    do {
        value = fn_80171C90(r);
        sum += value;
    } while (value <= min || value >= max);
    return sum;
}

static inline void initMCBproc(BitReader *r, s32 *proc, s32 *count) {
    if (r->ptr != NULL) {
        BITREADER_GETBIT(*proc, r);
        *count = decodeUOvfSym(r, 0xFF);
    }
}

static inline void initMCBtype(BitReader *r, s32 *type, s32 *count) {
    if (r->ptr != NULL) {
        s32 bit;
        BITREADER_GETBIT(bit, r);
        *type = bit << 1;
        BITREADER_GETBIT(bit, r);
        *type |= bit;
        *count = decodeUOvfSym(r, 0xFF);
    }
}

static inline s32 getMCBproc(BitReader *r, s32 *proc, s32 *count) {
    if (*count == 0) {
        *proc ^= 1;
        *count = decodeUOvfSym(r, 0xFF);
    }
    (*count)--;
    return *proc;
}

static inline s32 getMCBtype(BitReader *r, s32 *type, s32 *count) {
    if (*count == 0) {
        s32 bit = BitReader_GetBit(r);
        *type = lbl_8017B3E8[bit][*type];
        *count = decodeUOvfSym(r, 0xFF);
    }
    (*count)--;
    return *type;
}

static inline void setMCTop(Fn176Plane *planes) {
    planes[0].pos = planes[0].rowPos;
    planes[1].pos = planes[1].rowPos;
    planes[2].pos = planes[2].rowPos;
}

static inline void resetMCDC(Fn176Plane *planes) {
    planes[0].val = 0x7F;
    planes[1].val = 0x7F;
    planes[2].val = 0x7F;
}

static inline void setMCNextBlk(Fn176Plane *planes) {
    planes[0].pos += planes[0].colPosStep;
    planes[0].buf += planes[0].colBufStep * 2;
    planes[1].pos += planes[1].colPosStep;
    planes[1].buf += planes[1].colBufStep * 2;
    planes[2].pos += planes[2].colPosStep;
    planes[2].buf += planes[2].colBufStep * 2;
}

static inline void setMCDownBlk(Fn176Plane *planes) {
    planes[0].rowPos += planes[0].rowPosStep;
    planes[0].rowBuf += planes[0].rowBufStep * 2;
    planes[0].buf = planes[0].rowBuf;
    planes[1].rowPos += planes[1].rowPosStep;
    planes[1].rowBuf += planes[1].rowBufStep * 2;
    planes[1].buf = planes[1].rowBuf;
    planes[2].rowPos += planes[2].rowPosStep;
    planes[2].rowBuf += planes[2].rowBufStep * 2;
    planes[2].buf = planes[2].rowBuf;
}

static inline void decodePBdc(Fn176State *state, Fn176Plane *planes) {
    s32 i;
    s32 j;
    for (i = 0; i < 3; i++) {
        Pl38 *plane = &state->planes[i];
        Fn176Plane *mcplane = &planes[i];
        s32 n = plane->f34;
        for (j = 0; j < n; j++) {
            s32 offset = plane->f10[j];
            mcplane->val += decodeSOvfSym(&state->dcReaders[i], state->dcMin, state->dcMax);
            mcplane->buf[offset * 2] = mcplane->val;
        }
    }
}

void fn_80176BD4(Fn176Ctx **arg0, Fn176Plane *planes) {
    Fn176State *state = (Fn176State *)*arg0;
    s32 procCount;
    s32 typeCount;
    s32 proc;
    s32 type;
    s32 y;
    s32 x;

    if (state->procReader.ptr != NULL) {
        proc = BitReader_GetBit(&state->procReader);
        decodeRun(&state->procReader, &procCount);
    }
    if (state->typeReader.ptr != NULL) {
        type = BitReader_GetBit(&state->typeReader) << 1;
        type |= BitReader_GetBit(&state->typeReader);
        decodeRun(&state->typeReader, &typeCount);
    }
    for (y = 0; y < ((Fn176Ctx *)arg0)->h; y += 8) {
        setMCTop(planes);
        for (x = 0; x < ((Fn176Ctx *)arg0)->w; x += 8) {
            if (typeCount == 0) {
                type = lbl_8017B3E8[BitReader_GetBit(&state->typeReader)][type];
                decodeRun(&state->typeReader, &typeCount);
            }
            typeCount--;
            if (type == 0) {
                decodePBdc(state, planes);
                fn_80174F20((u8 *)state, (u8 *)planes, 0, type);
            } else {
                resetMCDC(planes);
                if (procCount == 0) {
                    proc ^= 1;
                    decodeRun(&state->procReader, &procCount);
                }
                procCount--;
                fn_80174F20((u8 *)state, (u8 *)planes, proc, type);
            }
            setMCNextBlk(planes);
        }
        setMCDownBlk(planes);
    }
}

static inline void MCPlanes_Reset(Fn171450Ent *ent, Fn176Plane *planes, s32 present) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].rowPos = present;
        planes[i].rowBuf = planes[i].buf = ent[i].buf;
        present += ent[i].u2C;
    }
}

static inline void MCPlanes_SetTop(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].pos = planes[i].rowPos;
    }
}

static inline void MCPlanes_SetRef(Fn176Plane *planes, s32 ref) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].ref = planes[i].refs[ref];
    }
}

static inline void MCPlanes_NextBlock(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].pos += planes[i].colPosStep;
        planes[i].buf += planes[i].colBufStep * 2;
    }
}

static inline void MCPlanes_NextRow(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].rowPos += planes[i].rowPosStep;
        planes[i].rowBuf += planes[i].rowBufStep * 2;
        planes[i].buf = planes[i].rowBuf;
    }
}

static inline s32 BitReader_DecodeCall(BitReader *r) {
    HuffTree *tree = (HuffTree *)r->tree;
    s32 idx = tree->root;
    while (idx >= 0x100) {
        idx = tree->child[fn_80171C50(r)][idx];
    }
    return tree->child[0][idx];
}

static inline s32 BitReader_AddMotion(s32 mv, BitReader *r, s32 bits) {
    s32 limit = 1 << (bits + 5);
    s32 delta = BitReader_DecodeCall(r) << bits;
    s32 i;
    for (i = bits - 1; i >= 0; i--) {
        s32 bit;
        BITREADER_GETBIT(bit, r);
        delta += bit << i;
    }
    mv += delta;
    if (mv >= limit) {
        mv -= limit * 2;
    } else if (mv < -limit) {
        mv += limit * 2;
    }
    return mv;
}

#pragma push
#pragma auto_inline off
void fn_80177004(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *ctx = *(u8 **)arg0;
    s32 mvx, mvy;
    s32 ref;
    s32 x, y;
    Fn176Plane planes[3];

    fn_8017399C(ctx, (void *)planes, arg1, arg2, arg3);
    fn_80176BD4(arg0, planes);
    MCPlanes_Reset((Fn171450Ent *)ctx, planes, arg1);
    ref = -1;
    for (y = 0; y < ((Fn176Ctx *)arg0)->h; y += 8) {
        MCPlanes_SetTop(planes);
        for (x = 0; x < ((Fn176Ctx *)arg0)->w; x += 8) {
            u8 type = planes[0].buf[1];
            s32 refType = (type >> 5) & 3;
            if (refType == 0) {
                fn_80176504(ctx, (void *)planes);
            } else {
                s32 newRef = refType - 1;
                if (newRef != ref) {
                    ref = newRef;
                    if (newRef == 0) {
                        MCPlanes_SetRef(planes, 0);
                    } else {
                        MCPlanes_SetRef(planes, 1);
                    }
                    mvy = 0;
                    mvx = 0;
                }
                mvx = BitReader_AddMotion(mvx, (BitReader *)(ctx + 0x620C), (ctx + ref)[0x6CD2]);
                mvy = BitReader_AddMotion(mvy, (BitReader *)(ctx + 0x6220), (ctx + ref)[0x6CD4]);
                if (!((type >> 4) & 1)) {
                    fn_8017630C((void *)ctx, (void *)planes, x * 2 + mvx, y * 2 + mvy);
                } else {
                    fn_80174E4C((void *)ctx, (void *)planes, x * 2 + mvx, y * 2 + mvy);
                }
            }
            MCPlanes_NextBlock(planes);
        }
        MCPlanes_NextRow(planes);
    }
}
#pragma pop

void fn_80177440(void) {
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
    *(u8 **)(arg1 + 0x619C) = *(u8 **)(arg1 + 0x61B0) = arg1 + 0x30C0;
    *(u8 **)(arg1 + 0x61C4) = *(u8 **)(arg1 + 0x61D8) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x60E8) = *(u8 **)(arg1 + 0x60FC) = *(u8 **)(arg1 + 0x6110) = arg1 + 0xA8;
    *(u8 **)(arg1 + 0x6124) = *(u8 **)(arg1 + 0x6138) = *(u8 **)(arg1 + 0x614C) = arg1 + 0x10B0;
    *(u8 **)(arg1 + 0x6160) = *(u8 **)(arg1 + 0x6174) = *(u8 **)(arg1 + 0x6188) = arg1 + 0x20B8;
    *(u8 **)(arg1 + 0x621C) = *(u8 **)(arg1 + 0x6230) = arg1 + 0x40C8;
    *(u8 **)(arg1 + 0x6244) = *(u8 **)(arg1 + 0x6258) = arg1 + 0x50D0;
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

static inline void BitReader_ReadTree(BitReader *r, s32 isSigned, s32 scale) {
    HuffTree *tree = (HuffTree *)r->tree;
    lbl_802000E8 = isSigned;
    lbl_802000EC = scale;
    tree->count = 0x100;
    if (r->unk4 != 0) {
        tree->root = fn_801715D0((s32 *)tree, r);
    } else {
        tree->root = 0;
    }
}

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

void fn_80178410(u8 *src, s16 *dst, s32 channels, u32 first, u32 count, u8 *state) {
    AdpcmState *st = (AdpcmState *)state;
    s16 *buf;
    s16 *end;
    s16 sample;
    u8 code;

    if (src == NULL) return;
    buf = st->buf;
    end = st->end;
    if (channels == 2) {
        if (first == 1) {
            u8 a = src[0];
            u8 b = src[1];
            st[0].pred = (a << 8) | (b & 0x80);
            st[0].index = b & 0x7F;
            a = src[2];
            b = src[3];
            src += 4;
            st[1].pred = (a << 8) | (b & 0x80);
            st[1].index = b & 0x7F;
            dst[1] = st[0].pred;
            dst[0] = st[1].pred;
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        while (count != 0) {
            code = *src;
            dst[1] = AdpcmDecodeHigh(&st[0], code);
            dst[0] = AdpcmDecodeLow(&st[1], code);
            src++;
            dst += 2;
            if (dst >= end) dst = buf;
            count--;
        }
        st[0].src = src;
        st[1].src = src;
        st[0].dst = dst;
        st[1].dst = dst;
        return;
    }
    if (first == 1) {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        st->pred = (a << 8) | (b & 0x80);
        st->index = b & 0x7F;
        dst[1] = st->pred;
        dst[0] = st->pred;
        dst += 2;
        if (dst >= end) dst = buf;
        count--;
    }
    while (count != 0) {
        sample = AdpcmDecodeHigh(st, (u32)st);
        dst[1] = sample;
        dst[0] = sample;
        dst += 2;
        if (dst >= end) dst = buf;
        sample = AdpcmDecodeLow(st, (u32)st);
        src++;
        dst[3] = sample;
        dst[2] = sample;
        dst += 2;
        if (dst >= end) dst = buf;
        count -= 2;
    }
    st->src = src;
    st->dst = dst;
}
