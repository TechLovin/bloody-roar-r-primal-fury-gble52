/* 0x801710F0-0x8017882C. Hudson HVQM4 video decoder (function names in docs/game_functions.tsv); file name unknown. */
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
    while (n_ >= 0x100) { n_ = *(s32 *)(t_ + 8 + n_ * 4 + (getBit((c) + rdo) << 11)); } \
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

extern u32 hvqm4DivTable[];

#define NIB(o, off) { u32 t = (src[off] >> 4) & 0xF; out[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t; }

#define ROW1(r) NIB(r, 0) NIB(r + 1, 1) NIB(r + 2, 2) NIB(r + 3, 3) src += step;

#define ROW2(r) NIB(r, 0) NIB(r + 1, 2) NIB(r + 2, 4) NIB(r + 3, 6) src += step;

/* Reads one row of four basis pixels, `s` apart, tracking the lowest and highest value seen. */
#define BASIS_PX(o, off) t = src[off]; buf[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t;
#define BASIS_ROW0(s) t = src[0]; buf[0] = t; lo = 1 << t; hi = 0x80000000U >> t; BASIS_PX(1, s) BASIS_PX(2, 2 * s) BASIS_PX(3, 3 * s)
#define BASIS_ROW(r, s) BASIS_PX(r, 0) BASIS_PX(r + 1, s) BASIS_PX(r + 2, 2 * s) BASIS_PX(r + 3, 3 * s)

/* The same, for basis pixels stored in the high nibble. */
#define NEST_PX(o, off) out[o] = t = (src[off] >> 4) & 0xF; lo |= 1 << t; hi |= 0x80000000U >> t;
#define NEST_ROW0(s) out[0] = t = (src[0] >> 4) & 0xF; lo = 1 << t; hi = 0x80000000U >> t; NEST_PX(1, s) NEST_PX(2, 2 * s) NEST_PX(3, 3 * s)
#define NEST_ROW(r, s) NEST_PX(r, 0) NEST_PX(r + 1, s) NEST_PX(r + 2, 2 * s) NEST_PX(r + 3, 3 * s)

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

static inline s16 AdpcmDecodeHigh(AdpcmState *st, u8 code) {
    s32 step;
    s32 diff;
    s32 pred;
    s32 index;
    s16 sample;

    ADPCM_DECODE_NIBBLE(st, code >> 4);
    sample = pred;
    return sample;
}

static inline s16 AdpcmDecodeLow(AdpcmState *st, u8 code) {
    s32 step;
    s32 diff;
    s32 pred;
    s32 index;
    s16 sample;

    ADPCM_DECODE_NIBBLE(st, code & 0xF);
    sample = pred;
    return sample;
}

/* Lookup tables filled by hvqm4InitTables: pixel clamp, basis scale and reciprocals */
u8 hvqm4ClipTable[0x200];
u32 hvqm4DivTable[16];
s32 hvqm4McdivTable[512];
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
s32 getBit(void *);
s32 decodeHuff(BitReader *);
typedef struct HTree {
    s32 count;
    s32 root;
    s32 a[512];
    s32 b[512];
} HTree;
typedef struct Fn176Plane {
    s32 run;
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
    u32 v;
    s32 n = r->bits;
    if (n < 0) {
        u32 *p = r->ptr;
        n = 31;
        r->ptr = p + 1;
        v = *p;
        r->cache = v;
    } else {
        v = r->cache;
    }
    v = (v >> n) & 1;
    r->bits = n - 1;
    return v;
}

#define BITREADER_DECODE_TREE(out, r) \
    do { \
        BitReader *rd_ = (r); \
        s32 idx_; \
        HuffTree *tree_ = (HuffTree *)rd_->tree; \
        idx_ = tree_->root; \
        while (idx_ >= 0x100) { \
            s32 bit_ = BitReader_GetBit(rd_); \
            idx_ = tree_->child[bit_][idx_]; \
        } \
        (out) = tree_->child[0][idx_]; \
    } while (0)

static inline s32 BitReader_DecodeSymbol(BitReader *r) {
    HuffTree *tree = (HuffTree *)r->tree;
    s32 idx = tree->root;

    while (idx >= 0x100) {
        s32 bit = BitReader_GetBit(r);
        idx = tree->child[bit][idx];
    }
    return tree->child[0][idx];
}

/* Block types are 16 bit symbols. */
static inline s16 BitReader_DecodeType(BitReader *r) {
    return BitReader_DecodeSymbol(r);
}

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
extern void (*motionCompFuncs[4])(s32, s32, s32, s32);
extern void (*lbl_801A85A8[])(s32 *, s32 *, s32 *, s32, s32);
extern s32 hvqm4McdivTable[];
extern s32 GetMCAotBasis(u8 *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx);
typedef struct { u8 pad0[0x8]; u8 *f8; u8 pad1[0x8]; s32 f14; s32 f18; u8 pad2[0x18]; } In34;
typedef struct { u8 pad0[0xC]; u16 fC; u16 fE; u16 f10[4]; s32 f18[4]; u16 f28; u8 pad2[6]; u8 f30; u8 f31; u8 pad3[2]; u8 f34; u8 pad4[3]; } Pl38;
typedef struct { Pl38 pl[3]; u8 pad[0x618C - 3 * 0x38]; BitReader typeReaders[2]; BitReader runReaders[2]; s32 *f61DC; u8 pad61E0[0x620C - 0x61E0]; BitReader mvReaderX; BitReader mvReaderY; u8 pad6234[0x6CD2 - 0x6234]; u8 mvBitsX[2]; u8 mvBitsY[2]; } Ctx;

/* Decoder state, seen from the basis readers */
typedef struct BasisStream { u8 *ptr; u8 pad4[0xC]; } BasisStream;
typedef struct BasisCtx {
    Pl38 pl[3];
    u8 padA8[0x6150 - 3 * 0x38];
    BitReader dc[3];
    u8 pad618C[0x61DC - 0x618C];
    BasisStream fixed[3];
    u8 pad620C[0x625C - 0x620C];
    u16 nestStride;
    u16 nestHeight;
    u8 landscape;
    u8 nest[0x6CD0 - 0x6261];
    u8 dcShift;
} BasisCtx;

typedef struct BlockData {
    u8 value;
    u8 type;
} BlockData;




void hvqm4InitTables(void) {
    u8 *tables = hvqm4ClipTable;
    u8 *clip = tables;
    int i;
    int value;

    for (i = 0, value = -0x80; i < 0x200; i++, value++) {
        *clip++ = (value < 0) ? 0 : (value > 0xFF) ? 0xFF : (u8)value;
    }
    ((s32 *)(tables + 0x200))[0] = 0;
    for (i = 1; i < 0x10; i++) {
        ((s32 *)(tables + 0x200))[i] = (0x1000 / (i << 4)) << 4;
    }
    ((s32 *)(tables + 0x240))[0] = 0;
    for (i = 1; i < 0x200; i++) {
        ((s32 *)(tables + 0x240))[i] = 0x1000 / i;
    }
}

void setHVQPlaneDesc(void **arg0, s32 arg1, u8 arg2, u8 arg3) {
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

s32 getByte(BitReader *r) {
    u32 v;
    s32 n = r->bits;
    if (n >= 7) {
        v = r->cache;
        v >>= n - 7;
        n -= 8;
    } else {
        v = r->cache;
        v <<= 7 - n;
        r->cache = *r->ptr++;
        v |= r->cache >> (n + 25);
        n += 24;
    }
    r->bits = n;
    v &= 0xFF;
    return v;
}

extern s32 readTreeSigned;
extern s32 readTreeScale;
inline s32 _readTree(s32 *t, void *arg1) {
    HuffTree *tree = (HuffTree *)t;
    BitReader *r = arg1;
    s32 pos;
    int leaf;
    int value;
    u32 bit;
    s32 n = r->bits;

    if (n < 0) {
        n = 31;
        r->cache = bit = *r->ptr++;
    } else {
        bit = r->cache;
    }
    bit = (bit >> n) & 1;
    r->bits = n - 1;
    if (bit) {
        pos = tree->count++;
        tree->child[0][pos] = _readTree((s32 *)tree, arg1);
        tree->child[1][pos] = _readTree((s32 *)tree, arg1);
        return pos;
    }
    leaf = getByte(arg1);
    value = leaf;
    if (readTreeSigned != 0 && leaf > 0x7F) {
        value -= 0x100;
    }
    tree->child[0][leaf] = value << readTreeScale;
    return leaf;
}

#pragma push
#pragma inline_depth(4)
void Ipic_BasisNumDec(char *arg0) {
    {
        s32 j;
        s32 run;
        BlockData *p;
        s32 i;
        s32 w;
        BitReader *a;
        BitReader *b;

        a = (BitReader *)(arg0 + 0x618C);
        b = (BitReader *)(arg0 + 0x61B4);
        p = *(BlockData **)(arg0 + 4);
        i = *(u16 *)(arg0 + 0xA) - 1;
        run = 0;
        w = *(u16 *)(arg0 + 8);
        do {
            j = w - 1;
            do {
                if (run == 0) {
                    s16 v = BitReader_DecodeType(a);
                    if (v == 0) {
                        run = BitReader_DecodeSymbol(b);
                    }
                    (p++)->type = v;
                } else {
                    (p++)->type = 0;
                    run--;
                }
            } while (--j >= 0);
            p += 2;
        } while (--i >= 0);
    }
    {
        s32 i;
        s32 w;
        BitReader *a;
        BitReader *b;
        s32 run;
        s32 j;
        BlockData *q;
        BlockData *r;

        a = (BitReader *)(arg0 + 0x61A0);
        b = (BitReader *)(arg0 + 0x61C8);
        q = *(BlockData **)(arg0 + 0x3C);
        r = *(BlockData **)(arg0 + 0x74);
        i = *(u16 *)(arg0 + 0x42) - 1;
        run = 0;
        w = *(u16 *)(arg0 + 0x40);
        do {
            j = w - 1;
            do {
                if (run == 0) {
                    s16 v = BitReader_DecodeType(a);
                    if (v == 0) {
                        run = BitReader_DecodeSymbol(b);
                    }
                    (q++)->type = v & 0xF;
                    (r++)->type = (v >> 4) & 0xF;
                } else {
                    (q++)->type = 0;
                    (r++)->type = 0;
                    run--;
                }
            } while (--j >= 0);
            q += 2;
            r += 2;
        } while (--i >= 0);
    }
}
#pragma pop
/* Decoder state, seen from the DC readers */
typedef struct DcCtx {
    Fn171B14Ch planes[3];
    u8 padA8[0x60D8 - 3 * 0x38];
    BitReader dcValues[3];
    BitReader dcRuns[3];
    u8 pad6150[0x6CC8 - 0x6150];
    s32 dcMax;
    s32 dcMin;
    u8 dcShift;
    u8 dcScale;
} DcCtx;

static inline s32 BitReader_DecodeTree(BitReader *r) {
    HuffTree *tree = (HuffTree *)r->tree;
    s32 idx = tree->root;

    while (idx >= 0x100) {
        idx = tree->child[getBit(&r->ptr)][idx];
    }
    return tree->child[0][idx];
}

/* Values at either limit continue in the next symbol. */
static inline s32 BitReader_DecodeOverflow(BitReader *r, s32 min, s32 max) {
    s32 sum = 0;
    s32 value;

    do {
        sum += value = decodeHuff(r);
    } while (min >= value || value >= max);
    return sum;
}

/* Successive zero deltas are run-length encoded. */
static inline s32 DcCtx_GetDelta(DcCtx *ctx, s32 plane, s32 *run) {
    if (*run == 0) {
        s32 delta = BitReader_DecodeOverflow(&ctx->dcValues[plane], ctx->dcMin, ctx->dcMax);
        if (delta == 0) {
            *run = BitReader_DecodeTree(&ctx->dcRuns[plane]);
        }
        return delta;
    }
    (*run)--;
    return 0;
}

void IpicDcvDec(u8 *base) {
    s32 stride;
    BlockData *dst;
    BlockData *src;
    s32 run;
    s32 prev;
    s32 w;
    s32 x;
    s32 h;
    DcCtx *ctx = (DcCtx *)base;
    s32 c;

    for (c = 0; c < 3; c++) {
        Fn171B14Ch *ch = &ctx->planes[c];
        stride = ch->stride;
        w = ch->w;
        dst = (BlockData *)ch->buf;
        h = ch->h;
        run = 0;

        while (h > 0) {
            src = dst;
            src -= stride;
            prev = src->value;
            x = w;

            while (x > 0) {
                u8 cur = prev + DcCtx_GetDelta(ctx, c, &run);
                u8 above;
                src++;
                above = src->value;
                dst->value = cur;
                dst++;
                prev = (above + cur + 1) >> 1;
                x--;
            }
            dst += 2;
            h--;
        }
    }
}

inline s32 getBit(void *arg0) {
    BitReader *r = arg0;
    u32 v;
    s32 n = r->bits;
    if (n < 0) {
        n = 31;
        r->cache = v = *r->ptr++;
    } else {
        v = r->cache;
    }
    v = (v >> n) & 1;
    r->bits = n - 1;
    return v;
}

inline s32 decodeHuff(BitReader *r) {
    HuffTree *tree = (HuffTree *)r->tree;
    void *reader = r;
    s32 idx = tree->root;

    while (idx >= 0x100) {
        idx = tree->child[getBit(reader)][idx];
    }
    return tree->child[0][idx];
}

/* A picture smaller than the nest is mirrored at its far edge. */
static inline void splitNest(s32 size, s32 nestSize, s32 *count, s32 *mirror, s32 *pad) {
    if (size < nestSize) {
        *count = size;
        if ((*mirror = nestSize - size) > size) {
            *mirror = size;
        }
        *pad = nestSize - (size + *mirror);
    } else {
        *count = nestSize;
        *pad = 0;
        *mirror = 0;
    }
}

void MakeNest(u8 *base, s32 x, s32 y) {
    BasisCtx *ctx = (BasisCtx *)base;
    Fn171B14Ch *plane = (Fn171B14Ch *)base;
    s32 stride = plane->stride;
    s32 nestW;
    s32 w = plane->w;
    s32 h = plane->h;
    BlockData *src = (BlockData *)plane->buf + (x + y * stride);
    s32 cols, rows;
    s32 colPad, colMirror;
    s32 rowMirror, rowPad;
    u8 *dst;
    u8 *row;
    s32 j;
    s32 i;

    if (w < (nestW = ctx->nestStride)) {
        cols = w;
        if ((colMirror = nestW - w) > w) {
            colMirror = w;
        }
        colPad = nestW - (w + colMirror);
    } else {
        cols = nestW;
        colPad = 0;
        colMirror = 0;
    }
    if (h < ctx->nestHeight) {
        rows = h;
        if ((rowMirror = ctx->nestHeight - h) > h) {
            rowMirror = h;
        }
        rowPad = ctx->nestHeight - (h + rowMirror);
    } else {
        rows = ctx->nestHeight;
        rowPad = 0;
        rowMirror = 0;
    }
    dst = ctx->nest;
    for (i = rows; i > 0; i--) {
        BlockData *s = src;
        for (j = cols; j > 0; j--) {
            *dst++ = (s->value >> 4) & 0xF;
            s++;
        }
        for (j = colMirror; j > 0; j--) {
            s--;
            *dst++ = (s->value >> 4) & 0xF;
        }
        for (j = colPad; j > 0; j--) {
            *dst++ = 0;
        }
        src += stride;
    }
    row = dst - ctx->nestStride;
    for (i = rowMirror; i > 0; i--) {
        u8 *p = row;
        for (j = ctx->nestStride; j > 0; j--) {
            *dst++ = *p++;
        }
        row -= ctx->nestStride;
    }
    for (i = rowPad; i > 0; i--) {
        for (j = ctx->nestStride; j > 0; j--) {
            *dst++ = 0;
        }
    }
}

/* 4x4 block interpolated from its own value and its four neighbours */
static inline void InterpolateBlock(u8 *table, u8 *dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right) {
    s32 tmb = top - bottom;
    s32 lmr = left - right;
    s32 vph = tmb + lmr;
    s32 vmh = tmb - lmr;
    s32 c2 = value * 2;
    s32 c8 = value * 8 + 4;
    s32 tpl = (top + left) - c2;
    s32 tpr = (top + right) - c2;
    s32 bpr = (bottom + right) - c2;
    s32 bpl = (left + bottom) - c2;
    s32 tml = top - left;
    s32 tmr = top - right;
    s32 bmr = bottom - right;
    s32 bml = bottom - left;
    s32 sum;
    s32 dif;

    sum = c8 + vph;
    dif = c8 + vmh;
    dst[0] = table[((sum + tpl) >> 3) + 0x80];
    dst[1] = table[((sum + tml) >> 3) + 0x80];
    dst[2] = table[((dif + tmr) >> 3) + 0x80];
    dst[3] = table[((dif + tpr) >> 3) + 0x80];
    dst += stride;
    dst[0] = table[((sum - tml) >> 3) + 0x80];
    dst[1] = table[((c8 - bpr) >> 3) + 0x80];
    dst[2] = table[((c8 - bpl) >> 3) + 0x80];
    dst[3] = table[((dif - tmr) >> 3) + 0x80];
    dst += stride;
    sum = c8 - vph;
    dif = c8 - vmh;
    dst[0] = table[((dif - bml) >> 3) + 0x80];
    dst[1] = table[((c8 - tpr) >> 3) + 0x80];
    dst[2] = table[((c8 - tpl) >> 3) + 0x80];
    dst[3] = table[((sum - bmr) >> 3) + 0x80];
    dst += stride;
    dst[0] = table[((dif + bpl) >> 3) + 0x80];
    dst[1] = table[((dif + bml) >> 3) + 0x80];
    dst[2] = table[((sum + bmr) >> 3) + 0x80];
    dst[3] = table[((sum + bpr) >> 3) + 0x80];
}

/* Position in a plane while its blocks are decoded left to right */
typedef struct BlockCursor {
    s32 plane;
    BlockData *above;
    BlockData *line;
    BlockData *below;
    BlockData next;
    BlockData cur;
    u8 prevValue;
} BlockCursor;

void ipicWeightImBlock(u8 *arg0, u8 *dst, s32 stride, u8 *arg3) {
    BlockCursor *st = (BlockCursor *)arg3;
    u8 value = st->cur.value;
    u8 top = st->above->type & 0x77 ? value : st->above->value;
    u8 bottom = st->below->type & 0x77 ? value : st->below->value;
    u8 right = st->next.type & 0x77 ? value : st->next.value;
    InterpolateBlock(hvqm4ClipTable, dst, stride, value, top, bottom, st->prevValue, right);
    st->prevValue = value;
}

extern u8 hvqm4ClipTable[];
extern s32 GetAot1();
void ipicAot1Block(u8 *arg0, u8 *dst, s32 stride, u8 *arg3) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = *(s32 *)arg3;
    u8 b = arg3[0x12];
    u8 shift = arg0[0x6CD0];
    a = (b << shift) - GetAot1(arg0, sp, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), w);
    t = hvqm4ClipTable + 0x80;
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

/* Base for reading a per-plane table entry: the context moved on by the entry's offset in its table. */
static inline u8 *BasisCtx_Entry(BasisCtx *ctx, s32 offset) {
    return (u8 *)ctx + offset;
}

#pragma push
#pragma global_optimizer off
#pragma dont_inline on
s32 GetAot1(BasisCtx *ctx, s32 *out, u8 *base, s32 stride, s32 idx) {
    u8 buf[16];
    u8 *c16 = (u8 *)ctx + idx * 16;
    u32 hi, lo;
    u32 t;
    s32 step;
    u8 *src;
    u16 v;
    u16 flag;
    u16 code;
    s32 row, x;
    s32 b, a;
    s32 n;
    BitReader *rd;
    u8 *tree;
    u8 *tab;
    u8 *node;
    s32 dc, val, m, s;

    t = *(*(u8 **)(c16 + 0x61DC))++;
    v = (t << 8) | *(*(u8 **)(c16 + 0x61DC))++;
    if (ctx->landscape != 0) {
        row = ((v >> 6) & 0x1F) * stride;
        step = stride << ((v >> 12) & 1);
        x = v & 0x3F;
        src = base + (x + row);
        flag = 0x800;
    } else {
        row = (v & 0x3F) * stride;
        step = stride << ((v >> 11) & 1);
        x = (v >> 6) & 0x1F;
        src = base + (x + row);
        flag = 0x1000;
    }
    if (!(v & flag)) {
        BASIS_ROW0(1) src += step;
        BASIS_ROW(4, 1) src += step;
        BASIS_ROW(8, 1) src += step;
        BASIS_ROW(12, 1)
    } else {
        BASIS_ROW0(2) src += step;
        BASIS_ROW(4, 2) src += step;
        BASIS_ROW(8, 2) src += step;
        BASIS_ROW(12, 2)
    }
    a = __cntlzw(hi);
    b = 31 - __cntlzw(lo);
    tab = (u8 *)ctx + idx * 0x14;
    tree = *(u8 **)(tab + 0x6160);
    rd = &ctx->dc[idx];
    n = *(s32 *)(tree + 4);
    while (n >= 0x100) {
        node = tree + (getBit(rd) << 11);
        node += n * 4;
        n = *(s32 *)(node + 8);
    }
    node = tree + n * 4;
    dc = *(s32 *)(node + 8);
    code = v;
    if (v & 0x8000) {
        m = (dc + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b - a];
    } else {
        m = (dc + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b - a];
    }
    val = m * buf[0]; out[0] = val; s = val;
    val = m * buf[1]; out[1] = val; s += val;
    val = m * buf[2]; out[2] = val; s += val;
    val = m * buf[3]; out[3] = val; s += val;
    val = m * buf[4]; out[4] = val; s += val;
    val = m * buf[5]; out[5] = val; s += val;
    val = m * buf[6]; out[6] = val; s += val;
    val = m * buf[7]; out[7] = val; s += val;
    val = m * buf[8]; out[8] = val; s += val;
    val = m * buf[9]; out[9] = val; s += val;
    val = m * buf[10]; out[10] = val; s += val;
    val = m * buf[11]; out[11] = val; s += val;
    val = m * buf[12]; out[12] = val; s += val;
    val = m * buf[13]; out[13] = val; s += val;
    val = m * buf[14]; out[14] = val; s += val;
    val = m * buf[15]; out[15] = val; s += val;
    return s >> 4;
}
#pragma pop
/* Reads the next 4x4 basis of a plane from the nest into buf, adds its scale to *sum and returns the
 * factor for its pixels. */
static inline s32 ReadNextBasis(BasisCtx *ctx, u8 *buf, s32 *sum, u8 *base, s32 stride, s32 idx) {
    u8 *tab;
    u8 *src;
    s32 step;
    u32 t;
    u32 lo, hi;
    u16 flag;
    u16 code;
    s32 x, row;
    s32 a, b;
    u8 *tree;
    BitReader *rd;
    u32 v;
    s32 n;
    u8 *node;

    v = *(*(u8 **)(BasisCtx_Entry(ctx, idx * 16) + 0x61DC))++ << 8;
    v |= *(*(u8 **)(BasisCtx_Entry(ctx, idx * 16) + 0x61DC))++;
    if (ctx->landscape != 0) {
        row = (((u16)v >> 6) & 0x1F) * stride;
        step = stride << (((u16)v >> 12) & 1);
        x = (u16)v & 0x3F;
        src = base + (x + row);
        flag = 0x800;
    } else {
        row = ((u16)v & 0x3F) * stride;
        step = stride << (((u16)v >> 11) & 1);
        x = ((u16)v >> 6) & 0x1F;
        src = base + (x + row);
        flag = 0x1000;
    }
    if (!((u16)v & flag)) {
        BASIS_ROW0(1) src += step;
        BASIS_ROW(4, 1) src += step;
        BASIS_ROW(8, 1) src += step;
        BASIS_ROW(12, 1)
    } else {
        BASIS_ROW0(2) src += step;
        BASIS_ROW(4, 2) src += step;
        BASIS_ROW(8, 2) src += step;
        BASIS_ROW(12, 2)
    }
    b = 31 - __cntlzw(lo);
    a = __cntlzw(hi);
    tab = BasisCtx_Entry(ctx, idx * 0x14);
    tree = *(u8 **)(tab + 0x6160);
    rd = &ctx->dc[idx];
    n = *(s32 *)(tree + 4);
    while (n >= 0x100) {
        node = tree + (getBit(rd) << 11);
        node += n * 4;
        n = *(s32 *)(node + 8);
    }
    node = tree + n * 4;
    *sum += *(s32 *)(node + 8);
    code = v;
    if (v & 0x8000) {
        return (*sum + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b - a];
    } else {
        return (*sum + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b - a];
    }
}

extern s32 GetAotSum(u8 *, s32 *, u8, u8 *, s32, s32);
void ipicAotSumBlock(u8 *arg0, u8 *dst, s32 stride, u8 *arg3) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = *(s32 *)arg3;
    u8 b = arg3[0x12];
    u8 c = arg3[0x13];
    u8 shift = arg0[0x6CD0];
    a = (b << shift) - GetAotSum(arg0, sp, c, arg0 + 0x6261, *(u16 *)(arg0 + 0x625C), w);
    t = hvqm4ClipTable + 0x80;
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
#pragma global_optimizer off
#pragma auto_inline off
s32 GetAotSum(u8 *arg0, s32 *out, u8 count, u8 *base, s32 stride, s32 idx) {
    BasisCtx *ctx = (BasisCtx *)arg0;
    u8 buf[16];
    s32 m;
    s32 sum;

    sum = 0;
    m = ReadNextBasis(ctx, buf, &sum, base, stride, idx);
    out[0] = m * buf[0];
    out[1] = m * buf[1];
    out[2] = m * buf[2];
    out[3] = m * buf[3];
    out[4] = m * buf[4];
    out[5] = m * buf[5];
    out[6] = m * buf[6];
    out[7] = m * buf[7];
    out[8] = m * buf[8];
    out[9] = m * buf[9];
    out[10] = m * buf[10];
    out[11] = m * buf[11];
    out[12] = m * buf[12];
    out[13] = m * buf[13];
    out[14] = m * buf[14];
    out[15] = m * buf[15];
    while (--count != 0) {
        m = ReadNextBasis(ctx, buf, &sum, base, stride, idx);
        out[0] += m * buf[0];
        out[1] += m * buf[1];
        out[2] += m * buf[2];
        out[3] += m * buf[3];
        out[4] += m * buf[4];
        out[5] += m * buf[5];
        out[6] += m * buf[6];
        out[7] += m * buf[7];
        out[8] += m * buf[8];
        out[9] += m * buf[9];
        out[10] += m * buf[10];
        out[11] += m * buf[11];
        out[12] += m * buf[12];
        out[13] += m * buf[13];
        out[14] += m * buf[14];
        out[15] += m * buf[15];
    }
    return (out[0] + (out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] + out[11] + out[12] + out[13] + out[14] + out[15])) >> 4;
}
#pragma pop
extern s32 getBit(void *);
void ipicOrgBlock(u8 *base, u8 *dst, s32 stride, u8 *st) {
    u32 d, c, b, a;
    u32 **pp = (u32 **)(base + *(s32 *)st * 16 + 0x61DC);
    u32 *src = *pp;
    u8 *p;
    a = src[0];
    b = src[1];
    c = src[2];
    d = src[3];
    p = dst + stride;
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
extern Fn80173784Fn ipicLineDecFuncs[];
void IpicLineDec(void *a, u8 *dst, s32 stride, void *st, s32 w);
void ipicDcBlock(s32 a, u8 *dst, s32 stride, u8 *st) {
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

void IpicLineDec(void *a, u8 *dst, s32 stride, void *p, s32 w) {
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
        ipicLineDecFuncs[*((u8 *)&st->f12 + 1)](a, dst, stride, st);
        dst += 4;
        n--;
        st->f4 += 2;
        st->fC += 2;
    }
    st->f12 = st->f10;
    st->f8 += 3;
    ipicLineDecFuncs[*((u8 *)&st->f12 + 1)](a, dst, stride, st);
    st->f4 += 2;
    st->fC += 2;
    st->f4 += 4;
    st->fC += 4;
}

void IpicPlaneDec(u8 *base, s32 idx, u8 *dst) {
    Fn80173784St st;
    E801738C0 *e = (E801738C0 *)(base + idx * sizeof(E801738C0));
    s32 *plane = &e->p;
    s32 step;
    s32 width = e->w;
    s32 w = width;
    s32 h = e->h;
    s32 c = e->c;
    s32 i;
    st.pad0 = idx;
    st.fC = (s32)((u16 *)(st.f8 = (u16 *)(st.f4 = *plane)) + c);
    step = width;
    step *= 4;
    IpicLineDec(base, dst, w, &st, h);
    dst += step;
    st.f4 = *plane;
    for (i = e->rows - 2; i > 0; i--) {
        IpicLineDec(base, dst, w, &st, h);
        dst += step;
    }
    st.fC = (s32)st.f8;
    IpicLineDec(base, dst, w, &st, h);
}

void initMCHandler(u8 *s, u8 *d, s32 a, s32 b, s32 c) {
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

void _MotionComp_00(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(s32 *)arg0 = *(s32 *)arg2;
        arg0 += arg1;
        arg2 += arg3;
    }
}

void _MotionComp_01(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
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

void _MotionComp_10(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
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

void _MotionComp_11(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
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

void motionCompStats00(s32* out, s32* avg, s32* range, u8* src, s32 stride) {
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

void motionCompStats10(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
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

void motionCompStats01(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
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

void motionCompStats11(s32* out, s32* avg, s32* range, u8* a, s32 stride) {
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

extern void (*motionCompFuncs[4])(s32, s32, s32, s32);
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
    u8 *dst;
    s32 src;
    u8 pad1C[0x18];
} PlaneB;
typedef void (*MotionCompFunc)(u8 *dst, u32 dstStride, u8 *src, u32 srcStride);

static inline void MotionCompBlock(MotionCompFunc *fn, u8 *dst, u8 *src, u32 dstStride, u32 srcStride) {
    (*fn)(dst, dstStride, src, srcStride);
}

/* Address of the half-pel position (x, y) in a plane's reference picture */
static inline s32 MotionCompSource(PlaneA *a, PlaneB *b, s32 x, s32 y) {
    s32 px = x >> (a->shx + 1);
    s32 py = y >> (a->shy + 1);
    return px + (py * a->stride + b->src);
}


void MotionComp(PlaneA *planes, PlaneB *mcplanes, s32 dx, s32 dy) {
    MotionCompFunc *fn = (MotionCompFunc *)&motionCompFuncs[((dx & 1) << 1) | (dy & 1)];
    s32 plane;

    for (plane = 0; plane < 3; plane++) {
        s32 i;
        PlaneB *mcplane = &mcplanes[plane];
        PlaneA *pl = &planes[plane];
        s32 *offsets = pl->offs;
        s32 count = pl->cnt;
        s32 px = dx >> (pl->shx + 1);
        s32 py = dy >> (pl->shy + 1);
        s32 pos = py * pl->stride + px;
        s32 src = mcplane->src + pos;
        for (i = 0; i < count; i++) {
            s32 off = *offsets++;
            MotionCompBlock(fn, mcplane->dst + off, (u8 *)(src + off), pl->stride, pl->stride);
        }
    }
}

#pragma push
#pragma inline_depth(4)
void decode_PB_cc(u8* src, u8* dst, s32 a, s32 b) {
    u8* buf;
    u8 v = (b << 5) | (a << 4);
    u16* ip;
    s32 i;
    s32 j;
    s32 n;
    if (a == 1) {
        for (i = 0; i < 3; i++) {
            n = src[0x34];
            ip = (u16*)(src + 0x10);
            buf = *(u8**)(dst + 8);
            for (j = 0; j < n; j++) {
                buf[*ip++ * 2 + 1] = v;
            }
            dst += 0x34;
            src += 0x38;
        }
    } else {
        {
            BitReader* r0 = (BitReader*)(src + 0x618C);
            BitReader* r1 = (BitReader*)(src + 0x61B4);
            n = src[0x34];
            ip = (u16*)(src + 0x10);
            buf = *(u8**)(dst + 8);
            for (j = 0; j < n; j++) {
                s32 idx = *ip++;
                if (*(s32*)dst == 0) {
                    s16 s = BitReader_DecodeSymbol(r0);
                    if (s == 0) {
                        buf[idx * 2 + 1] = v;
                        *(s32*)dst = BitReader_DecodeSymbol(r1);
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
            u8* pl = src + 0x38;
            n = pl[0x34];
            ip = (u16*)(pl + 0x10);
            for (j = 0; j < n; j++) {
                s32 idx = *ip++;
                if (*(s32*)(dst + 0x34) == 0) {
                    s16 s = BitReader_DecodeSymbol(r2);
                    if (s == 0) {
                        bu[idx * 2 + 1] = v;
                        bv[idx * 2 + 1] = v;
                        *(s32*)(dst + 0x34) = BitReader_DecodeSymbol(r3);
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
#pragma pop
#pragma push
#pragma auto_inline off
void prediAotBlock0(DcCtx *ctx, u8 *dst, s32 src, s32 stride, s32 unused1, u16 unused2, s32 plane, s32 sel) {
    s32 q[16];
    s32 b;
    s32 c;
    u8 shift;
    s32 base;
    s32 scale;
    u8 *t;

    lbl_801A85A8[sel](q, &b, &c, src, stride);
    shift = ctx->dcShift;
    base = BitReader_DecodeOverflow(&ctx->dcValues[plane], ctx->dcMin, ctx->dcMax) >> ctx->dcScale << shift;
    scale = hvqm4McdivTable[c] * (BitReader_DecodeOverflow(&ctx->dcValues[plane], ctx->dcMin, ctx->dcMax) >> ctx->dcScale);
    base -= scale * b;
    scale += 1 << shift;
    t = hvqm4ClipTable + 0x80;
    dst[0] = t[(base + scale * q[0]) >> shift];
    dst[1] = t[(base + scale * q[1]) >> shift];
    dst[2] = t[(base + scale * q[2]) >> shift];
    dst[3] = t[(base + scale * q[3]) >> shift];
    dst += stride;
    dst[0] = t[(base + scale * q[4]) >> shift];
    dst[1] = t[(base + scale * q[5]) >> shift];
    dst[2] = t[(base + scale * q[6]) >> shift];
    dst[3] = t[(base + scale * q[7]) >> shift];
    dst += stride;
    dst[0] = t[(base + scale * q[8]) >> shift];
    dst[1] = t[(base + scale * q[9]) >> shift];
    dst[2] = t[(base + scale * q[10]) >> shift];
    dst[3] = t[(base + scale * q[11]) >> shift];
    dst += stride;
    dst[0] = t[(base + scale * q[12]) >> shift];
    dst[1] = t[(base + scale * q[13]) >> shift];
    dst[2] = t[(base + scale * q[14]) >> shift];
    dst[3] = t[(base + scale * q[15]) >> shift];
}
#pragma pop

#define NEST_WEIGHT_OUT(op) \
    out[0] op r * buf[0]; \
    out[1] op r * buf[1]; \
    out[2] op r * buf[2]; \
    out[3] op r * buf[3]; \
    out[4] op r * buf[4]; \
    out[5] op r * buf[5]; \
    out[6] op r * buf[6]; \
    out[7] op r * buf[7]; \
    out[8] op r * buf[8]; \
    out[9] op r * buf[9]; \
    out[10] op r * buf[10]; \
    out[11] op r * buf[11]; \
    out[12] op r * buf[12]; \
    out[13] op r * buf[13]; \
    out[14] op r * buf[14]; \
    out[15] op r * buf[15];

/* One weighted 4x4 nest block; returns its average */
static inline s32 ReadNestSingle(u8 *ctx, s32 *out, u8 *nest, s32 stride, s32 plane) {
    s32 acc = 0;
    u8 buf[16];
    s32 sum;
    s32 val;
    s32 r = GetMCAotBasis(ctx, buf, &acc, nest, stride, plane);
    val = r * buf[0]; out[0] = val; sum = val;
    val = r * buf[1]; out[1] = val; sum += val;
    val = r * buf[2]; out[2] = val; sum += val;
    val = r * buf[3]; out[3] = val; sum += val;
    val = r * buf[4]; out[4] = val; sum += val;
    val = r * buf[5]; out[5] = val; sum += val;
    val = r * buf[6]; out[6] = val; sum += val;
    val = r * buf[7]; out[7] = val; sum += val;
    val = r * buf[8]; out[8] = val; sum += val;
    val = r * buf[9]; out[9] = val; sum += val;
    val = r * buf[10]; out[10] = val; sum += val;
    val = r * buf[11]; out[11] = val; sum += val;
    val = r * buf[12]; out[12] = val; sum += val;
    val = r * buf[13]; out[13] = val; sum += val;
    val = r * buf[14]; out[14] = val; sum += val;
    val = r * buf[15]; out[15] = val; sum += val;
    return sum >> 4;
}

/* Sum of count weighted 4x4 nest blocks; returns its average */
static inline s32 ReadNestMulti(u8 *ctx, s32 *out, u8 count, u8 *nest, s32 stride, s32 plane) {
    s32 acc = 0;
    u8 buf[16];
    s32 r = GetMCAotBasis(ctx, buf, &acc, nest, stride, plane);
    NEST_WEIGHT_OUT(=)
    while (--count != 0) {
        r = GetMCAotBasis(ctx, buf, &acc, nest, stride, plane);
        NEST_WEIGHT_OUT(+=)
    }
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] + out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}

#pragma push
#pragma auto_inline off
void PrediAotBlock(DcCtx *ctx, u8 *dst, s32 src, s32 stride, s32 cnt, u8 *nest, s32 nestStride, s32 plane, s32 sel) {
    s32 w[16];
    s32 q[16];
    s32 b;
    s32 c;
    s32 avg;
    u8 shift;
    s32 base;
    s32 scale;
    u8 *t;

    if ((u8)(cnt - 1) == 1) {
        avg = ReadNestSingle((u8 *)ctx, w, nest, nestStride, plane);
    } else {
        avg = ReadNestMulti((u8 *)ctx, w, cnt - 1, nest, nestStride, plane);
    }
    lbl_801A85A8[sel](q, &b, &c, src, stride);
    shift = ctx->dcShift;
    base = (BitReader_DecodeOverflow(&ctx->dcValues[plane], ctx->dcMin, ctx->dcMax) >> ctx->dcScale << shift) - avg;
    scale = hvqm4McdivTable[c] * (BitReader_DecodeOverflow(&ctx->dcValues[plane], ctx->dcMin, ctx->dcMax) >> ctx->dcScale);
    base -= scale * b;
    scale += 1 << shift;
    t = hvqm4ClipTable + 0x80;
    dst[0] = t[(w[0] + base + scale * q[0]) >> shift];
    dst[1] = t[(w[1] + base + scale * q[1]) >> shift];
    dst[2] = t[(w[2] + base + scale * q[2]) >> shift];
    dst[3] = t[(w[3] + base + scale * q[3]) >> shift];
    dst += stride;
    dst[0] = t[(w[4] + base + scale * q[4]) >> shift];
    dst[1] = t[(w[5] + base + scale * q[5]) >> shift];
    dst[2] = t[(w[6] + base + scale * q[6]) >> shift];
    dst[3] = t[(w[7] + base + scale * q[7]) >> shift];
    dst += stride;
    dst[0] = t[(w[8] + base + scale * q[8]) >> shift];
    dst[1] = t[(w[9] + base + scale * q[9]) >> shift];
    dst[2] = t[(w[10] + base + scale * q[10]) >> shift];
    dst[3] = t[(w[11] + base + scale * q[11]) >> shift];
    dst += stride;
    dst[0] = t[(w[12] + base + scale * q[12]) >> shift];
    dst[1] = t[(w[13] + base + scale * q[13]) >> shift];
    dst[2] = t[(w[14] + base + scale * q[14]) >> shift];
    dst[3] = t[(w[15] + base + scale * q[15]) >> shift];
}
#pragma pop

extern u32 hvqm4DivTable[];

#pragma push
#pragma global_optimizer off
s32 GetMCAotBasis(u8 *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx) {
    u8 *c16 = ctx + idx * 16;
    s32 step;
    unsigned short v;
    u8 t;
    u32 hi, lo;
    u8 *src;
    u16 flag;
    u16 code;
    s32 row, x;
    u32 sum;
    s32 n;
    BitReader *rd;
    s32 a;
    u8 *tree;
    s32 bit;
    s32 b;
    u32 value;
    s32 offset;
    u8 *tab;
    u8 *node;
    u8 *leaf;

    t = *(*(u8 **)(c16 + 0x61DC))++;
    v = (t << 8) | *(*(u8 **)(c16 + 0x61DC))++;
    if (((BasisCtx *)ctx)->landscape != 0) {
        row = ((v >> 6) & 0x1F) * stride;
        step = stride << ((v >> 12) & 1);
        x = v & 0x3F;
        src = base + (x + row);
        flag = 0x800;
    } else {
        row = (v & 0x3F) * stride;
        step = stride << ((v >> 11) & 1);
        x = (v >> 6) & 0x1F;
        src = base + (x + row);
        flag = 0x1000;
    }
    if (!((u16)v & flag)) {
        NEST_ROW0(1) src += step;
        NEST_ROW(4, 1) src += step;
        NEST_ROW(8, 1) src += step;
        NEST_ROW(12, 1)
    } else {
        NEST_ROW0(2) src += step;
        NEST_ROW(4, 2) src += step;
        NEST_ROW(8, 2) src += step;
        NEST_ROW(12, 2)
    }
    b = 31 - __cntlzw(lo);
    a = __cntlzw(hi);
    offset = idx * 0x14;
    tab = ctx + offset;
    tree = *(u8 **)(tab + 0x6160);
    offset += 0x6150;
    rd = (BitReader *)(ctx + offset);
    n = *(s32 *)(tree + 4);
    while (n >= 0x100) {
        bit = rd->bits;
        if (bit < 0) {
            bit = 31;
            rd->cache = value = *rd->ptr++;
        } else {
            value = rd->cache;
        }
        value = (value >> bit) & 1;
        rd->bits = bit - 1;
        node = tree + (value << 11);
        node += n * 4;
        n = *(s32 *)(node + 8);
    }
    sum = *acc;
    leaf = tree + n * 4;
    n = *(s32 *)(leaf + 8);
    sum += n;
    *acc = sum;
    code = v;
    if (v & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b - a];
    } else {
        return (*acc + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b - a];
    }
}
#pragma pop

/* 4x4 block stored as is */
static inline void RawBlock(BasisCtx *ctx, u8 *dst, s32 stride, s32 plane) {
    BasisStream *fixed = &ctx->fixed[plane];
    u32 **stream = (u32 **)&fixed->ptr;
    u32 *src = *stream;
    u32 row0 = src[0];
    u32 row1 = src[1];
    u32 row2 = src[2];
    u32 row3 = src[3];
    *(u32 *)dst = row0;
    dst += stride;
    *(u32 *)dst = row1;
    dst += stride;
    *(u32 *)dst = row2;
    dst += stride;
    *(u32 *)dst = row3;
    *stream = src + 4;
}

void MCBlockDecMCNest(BasisCtx *ctx, In34 *mcplanes, s32 dx, s32 dy) {
    In34 *mcplane = mcplanes;
    Pl38 *pl = ctx->pl;
    s32 i;
    u32 base;
    u16 *blockIdx;
    s32 *offsets;
    s32 plane;
    s32 sel;
    u32 nest;
    s32 count;
    MotionCompFunc *fn;
    s32 px;
    s32 py;

    nest = mcplane->f18 + ((dx >> 1) - 32) + ((dy >> 1) - 16) * ctx->pl[0].f28;
    sel = ((dx & 1) << 1) | (dy & 1);
    fn = (MotionCompFunc *)&motionCompFuncs[sel];
    for (plane = 0; plane < 3; plane++) {
        blockIdx = pl->f10;
        offsets = pl->f18;
        count = pl->f34;
        px = dx >> (pl->f30 + 1);
        py = dy >> (pl->f31 + 1);
        base = py * pl->f28 + px;
        base = mcplane->f18 + base;
        for (i = 0; i < count; i++) {
            u32 type = ((BlockData *)mcplane->f8)[*blockIdx++].type & 0xF;
            if (type == 0) {
                s32 off = *offsets++;
                MotionCompBlock(fn, (u8 *)mcplane->f14 + off, (u8 *)(base + off), pl->f28, pl->f28);
            } else if (type == 1) {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->f14 + off;
                s32 src = base + off;
                prediAotBlock0((void *)ctx, dst, src, pl->f28, nest, ctx->pl[0].f28, plane, sel);
            } else if (type == 6) {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->f14 + off;
                RawBlock(ctx, dst, pl->f28, plane);
            } else {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->f14 + off;
                s32 src = base + off;
                PrediAotBlock((void *)ctx, dst, src, pl->f28, type, (u8 *)nest, ctx->pl[0].f28, plane, sel);
            }
        }
        mcplane++;
        pl++;
    }
}

#define PUT_BASIS_ROW(n) \
    dst[0] = table[((sum[n] + dc) >> shift) + 0x80]; \
    dst[1] = table[((sum[n + 1] + dc) >> shift) + 0x80]; \
    dst[2] = table[((sum[n + 2] + dc) >> shift) + 0x80]; \
    dst[3] = table[((sum[n + 3] + dc) >> shift) + 0x80];

/* 4x4 block made of several bases from the nest */
static inline void MultiBasisBlock(BasisCtx *ctx, u8 *table, u8 *dst, s32 stride, s32 value, u8 count, s32 plane) {
    s32 sum[16];
    s32 dc;
    u8 shift = ctx->dcShift;

    dc = (value << shift) - GetAotSum((u8 *)ctx, sum, count, ctx->nest, ctx->nestStride, plane);
    PUT_BASIS_ROW(0)
    dst += stride;
    PUT_BASIS_ROW(4)
    dst += stride;
    PUT_BASIS_ROW(8)
    dst += stride;
    PUT_BASIS_ROW(12)
}

/* 4x4 block made of one basis from the nest */
static inline void SingleBasisBlock(BasisCtx *ctx, u8 *table, u8 *dst, s32 stride, s32 value, s32 plane) {
    s32 sum[16];
    s32 dc;
    u8 shift = ctx->dcShift;

    dc = (value << shift) - GetAot1(ctx, sum, ctx->nest, ctx->nestStride, plane);
    PUT_BASIS_ROW(0)
    dst += stride;
    PUT_BASIS_ROW(4)
    dst += stride;
    PUT_BASIS_ROW(8)
    dst += stride;
    PUT_BASIS_ROW(12)
}

void MCBlockDecDCNest(BasisCtx *ctx, In34 *mcplanes) {
    u8 *table = hvqm4ClipTable;
    s32 plane;

    for (plane = 0; plane < 3; plane++) {
        BlockData *blocks = (BlockData *)mcplanes[plane].f8;
        Pl38 *pl = &ctx->pl[plane];
        u16 *blockIdx = pl->f10;
        s32 *offsets = pl->f18;
        s32 i;
        s32 stride = pl->f28;
        s32 line = pl->fC;
        s32 count = pl->f34;
        for (i = 0; i < count; i++) {
            u16 idx = *blockIdx++;
            BlockData *block = &blocks[idx];
            u8 *dst = (u8 *)mcplanes[plane].f14 + *offsets++;
            u8 type = block->type & 0xF;
            if (type == 0) {
                u8 value = block->value;
                u8 top = blocks[idx - line].type & 0x77 ? value : blocks[idx - line].value;
                u8 left = block[-1].type & 0x77 ? value : block[-1].value;
                u8 right = block[1].type & 0x77 ? value : block[1].value;
                u8 bottom = blocks[idx + line].type & 0x77 ? value : blocks[idx + line].value;
                InterpolateBlock(table, dst, stride, value, top, bottom, left, right);
            } else if (type == 1) {
                SingleBasisBlock(ctx, table, dst, stride, block->value, plane);
            } else if (type == 6) {
                RawBlock(ctx, dst, stride, plane);
            } else {
                MultiBasisBlock(ctx, table, dst, stride, block->value, type, plane);
            }
        }
    }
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

static inline void decodeRun(BitReader *r, s32 *count) {
    s32 value;
    *count = 0;
    do {
        value = decodeHuff(r);
        *count += value;
    } while (value >= 0xFF);
}

static inline s32 decodeSOvfSym(BitReader *r, s32 min, s32 max) {
    s32 sum = 0;
    s32 value;
    do {
        value = decodeHuff(r);
        sum += value;
    } while (min >= value || value >= max);
    return sum;
}

static inline u32 getBitInline(BitReader *r) {
    u32 value;
    s32 bit = r->bits;
    s32 next;
    u32 result;
    value = bit < 0 ? (bit = 31, r->cache = *r->ptr++) : r->cache;
    result = value >> bit;
    result &= 1;
    r->bits = next = bit - 1;
    return result;
}

static inline void initRun(BitReader *r, s32 *count) {
    decodeRun(r, count);
}

static inline s32 getMCBproc(BitReader *r, s32 *proc, s32 *count) {
    if (*count == 0) {
        *proc ^= 1;
        decodeRun(r, count);
    }
    (*count)--;
    return *proc;
}

static inline void setMCTop(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Fn176Plane *plane = &planes[i];
        plane->pos = plane->rowPos;
    }
}

static inline void resetMCDC(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].val = 0x7F;
    }
}

static inline void setMCNextBlk(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Fn176Plane *plane = &planes[i];
        plane->pos += plane->colPosStep;
        plane->buf += plane->colBufStep * 2;
    }
}

static inline void setMCDownBlk(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Fn176Plane *plane = &planes[i];
        plane->rowPos += plane->rowPosStep;
        plane->buf = plane->rowBuf += plane->rowBufStep * 2;
    }
}

static inline void decodePBdc(Fn176State *state, Fn176Plane *planes) {
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        Fn176Plane *mcplane = &planes[i];
        Pl38 *plane = &state->planes[i];
        BitReader *reader = &state->dcReaders[i];
        u16 *offsets = plane->f10;
        int n = plane->f34;
        for (j = 0; j < n; j++) {
            s32 offset = *offsets++;
            mcplane->buf[offset * 2] = mcplane->val += decodeSOvfSym(reader, state->dcMin, state->dcMax);
        }
    }
}

void spread_PB_descMap(Fn176Ctx **arg0, Fn176Plane *planes) {
    Fn176State *state = (Fn176State *)*arg0;
    s32 type;
    s32 proc;
    s32 procCount;
    s32 typeCount;
    s32 x;
    s32 y;

    if (state->procReader.ptr != NULL) {
        proc = getBitInline(&state->procReader);
        initRun(&state->procReader, &procCount);
    }
    if (state->typeReader.ptr != NULL) {
        type = getBitInline(&state->typeReader) << 1;
        type |= getBitInline(&state->typeReader);
        initRun(&state->typeReader, &typeCount);
    }
    for (y = 0; y < ((Fn176Ctx *)arg0)->h; y += 8) {
        setMCTop(planes);
        for (x = 0; x < ((Fn176Ctx *)arg0)->w; x += 8) {
            if (typeCount == 0) {
                type = lbl_8017B3E8[getBitInline(&state->typeReader)][type];
                initRun(&state->typeReader, &typeCount);
            }
            typeCount--;
            if (type == 0) {
                decodePBdc(state, planes);
                decode_PB_cc((u8 *)state, (u8 *)planes, 0, type);
            } else {
                resetMCDC(planes);
                decode_PB_cc((u8 *)state, (u8 *)planes, getMCBproc(&state->procReader, &proc, &procCount), type);
            }
            setMCNextBlk(planes);
        }
        setMCDownBlk(planes);
    }
}

static inline void MCPlanes_SetTop(Fn176Plane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].pos = planes[i].rowPos;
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
        planes[i].buf = planes[i].rowBuf += planes[i].rowBufStep * 2;
    }
}

static inline void MCPlanes_SetTarget(Fn176Plane *planes, s32 ref) {
    s32 i;
    if (ref == 0) {
        for (i = 0; i < 3; i++) {
            planes[i].ref = planes[i].refs[0];
        }
    } else {
        for (i = 0; i < 3; i++) {
            planes[i].ref = planes[i].refs[1];
        }
    }
}

/* A symbol gives the high bits, the residual bits follow; wraps to +-limit. */
static inline void addMVDelta(s32 *mv, BitReader *r, s32 bits) {
    s32 delta = decodeHuff(r) << bits;
    s32 i;

    for (i = bits - 1; i >= 0; i--) {
        delta += BitReader_GetBit(r) << i;
    }
    *mv += delta;
}

static inline void getMVector(s32 *mv, BitReader *r, s32 residualBits) {
    s32 limit = 1 << (residualBits + 5);

    addMVDelta(mv, r, residualBits);
    if (*mv >= limit) {
        *mv -= limit * 2;
    } else if (*mv < -limit) {
        *mv += limit * 2;
    }
}

#pragma push
#pragma inline_depth(3)
void BpicPlaneDec(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Ctx *ctx = *(Ctx **)arg0;
    s32 mvx, mvy;
    s32 ref;
    s32 x, y;
    s32 pos;
    s32 i;
    Fn176Plane planes[3];

    initMCHandler((void *)ctx, (void *)planes, arg1, arg2, arg3);
    spread_PB_descMap(arg0, planes);
    pos = arg1;
    for (i = 0; i < 3; i++) {
        planes[i].rowPos = pos;
        planes[i].rowBuf = planes[i].buf = ((Fn171450Ent *)ctx)[i].buf;
        pos += ((Fn171450Ent *)ctx)[i].u2C;
    }
    ref = -1;
    for (y = 0; y < ((Fn176Ctx *)arg0)->h; y += 8) {
        MCPlanes_SetTop(planes);
        for (x = 0; x < ((Fn176Ctx *)arg0)->w; x += 8) {
            u8 type = planes[0].buf[1];
            s32 refType = (type >> 5) & 3;
            if (refType == 0) {
                MCBlockDecDCNest((void *)ctx, (void *)planes);
            } else {
                s32 newRef = refType - 1;
                if (newRef != ref) {
                    ref = newRef;
                    MCPlanes_SetTarget(planes, newRef);
                    mvy = 0;
                    mvx = 0;
                }
                getMVector(&mvx, &ctx->mvReaderX, ctx->mvBitsX[ref]);
                getMVector(&mvy, &ctx->mvReaderY, ctx->mvBitsY[ref]);
                if (!((type >> 4) & 1)) {
                    MCBlockDecMCNest((void *)ctx, (void *)planes, (x << 1) + mvx, (y << 1) + mvy);
                } else {
                    MotionComp((void *)ctx, (void *)planes, (x << 1) + mvx, (y << 1) + mvy);
                }
            }
            MCPlanes_NextBlock(planes);
        }
        MCPlanes_NextRow(planes);
    }
}
#pragma pop
void HVQM4InitDecoder(void) {
    hvqm4InitTables();
}

void HVQM4InitSeqObj(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u16 *, 4) = (u16) M2C_FIELD(arg1, u16 *, 0);
    M2C_FIELD(arg0, u16 *, 6) = (u16) M2C_FIELD(arg1, u16 *, 2);
    M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(arg1, u8 *, 4);
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg1, u8 *, 5);
}

s32 HVQM4BuffSize(void *arg0) {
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

static inline void setupStreams(u8 *state) {
    *(u8 **)(state + 0x619C) = *(u8 **)(state + 0x61B0) = state + 0x30C0;
    *(u8 **)(state + 0x61C4) = *(u8 **)(state + 0x61D8) = state + 0x10B0;
    *(u8 **)(state + 0x60E8) = *(u8 **)(state + 0x60FC) = *(u8 **)(state + 0x6110) = state + 0xA8;
    *(u8 **)(state + 0x6124) = *(u8 **)(state + 0x6138) = *(u8 **)(state + 0x614C) = state + 0x10B0;
    *(u8 **)(state + 0x6160) = *(u8 **)(state + 0x6174) = *(u8 **)(state + 0x6188) = state + 0x20B8;
    *(u8 **)(state + 0x621C) = *(u8 **)(state + 0x6230) = state + 0x40C8;
    *(u8 **)(state + 0x6244) = *(u8 **)(state + 0x6258) = state + 0x50D0;
}

static inline void setBorder(BlockData *block) {
    block->value = 0x7F;
    block->type = 0xFF;
}

void setHVQPlaneDesc(void **arg0, s32 arg1, u8 arg2, u8 arg3);
void HVQM4SetBuffer(Fn7F8Src *arg0, u8 *arg1) {
    BasisCtx *ctx = (BasisCtx *)arg1;
    BlockData *end;
    s32 i;

    arg0->dst = arg1;
    setHVQPlaneDesc((void **)arg0, 0, 1, 1);
    setHVQPlaneDesc((void **)arg0, 1, arg0->a, arg0->b);
    setHVQPlaneDesc((void **)arg0, 2, arg0->a, arg0->b);
    if (ctx->landscape = (arg0->w >= arg0->h)) {
        ctx->nestStride = 70;
        ctx->nestHeight = 38;
    } else {
        ctx->nestStride = 38;
        ctx->nestHeight = 70;
    }
    setupStreams(arg1);
    end = (BlockData *)(arg1 + 0x6CD8);
    for (i = 0; i < 3; i++) {
        Fn7F8Ent *plane = &((Fn7F8Ent *)arg1)[i];
        BlockData *p;
        s32 j;

        plane->p0 = (u8 *)end;
        plane->p4 = (u8 *)(end + plane->uC + 1);
        p = (BlockData *)plane->p0;
        end += plane->uC * plane->uE;
        /* top */
        for (j = plane->uC; j > 0; j--) {
            setBorder(p);
            p++;
        }
        /* bottom, from the end backwards */
        p = end;
        for (j = plane->uC; j > 0; j--) {
            p--;
            setBorder(p);
        }
        /* left */
        p = (BlockData *)plane->p0 + plane->uC;
        for (j = plane->uE - 2; j > 0; j--) {
            setBorder(p);
            p += plane->uC;
        }
        /* right */
        p = (BlockData *)plane->p0 + plane->uC * 2 - 1;
        for (j = plane->uE - 2; j > 0; j--) {
            setBorder(p);
            p += plane->uC;
        }
    }
}

static inline void BitReader_ReadTree(BitReader *reader, s32 isSigned, s32 scale) {
    HuffTree *tree = (HuffTree *)reader->tree;
    BitReader *r;
    readTreeSigned = isSigned;
    readTreeScale = scale;
    tree->count = 0x100;
    r = reader;
    if (r->unk4 != 0) {
        tree->root = _readTree((s32 *)tree, r);
    } else {
        tree->root = 0;
    }
}

void HVQM4DecodeIpic(u8 **arg0, u8 *arg1, u8 *arg2) {
    u8 *ctx = *arg0;
    u32 hdr = (u32)arg1 + 0x48;
    Fn171450Ent *planes;
    s32 i;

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
    BitReader_ReadTree((BitReader *)(ctx + 0x618C), 0, 0);
    BitReader_ReadTree((BitReader *)(ctx + 0x61B4), 0, 0);
    BitReader_ReadTree((BitReader *)(ctx + 0x60D8), 1, arg1[0]);
    BitReader_ReadTree((BitReader *)(ctx + 0x6150), 0, 2);
    *(s32 *)(ctx + 0x6CC8) = 0x7F << arg1[0];
    *(s32 *)(ctx + 0x6CCC) = -0x80 << arg1[0];
    Ipic_BasisNumDec((char *)ctx);
    IpicDcvDec(ctx);
    MakeNest(ctx, *(u16 *)(arg1 + 4), *(u16 *)(arg1 + 6));
    planes = (Fn171450Ent *)ctx;
    for (i = 0; i < 3; i++) {
        IpicPlaneDec(ctx, i, arg2);
        arg2 += planes[i].u2C;
    }
}

void HVQM4DecodePpic(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK HVQM4DecodeBpic(s32, s32, s32, s32, s32);
    HVQM4DecodeBpic(arg0, arg1, arg2, arg3, arg2);
}

extern void BpicPlaneDec(void *, s32, s32, s32);
void HVQM4DecodeBpic(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *ctx = *arg0;
    u32 hdr = (u32)arg1 + 0x4c;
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
    BitReader_ReadTree((BitReader *)(ctx + 0x618c), 0, 0);
    BitReader_ReadTree((BitReader *)(ctx + 0x61b4), 0, 0);
    BitReader_ReadTree((BitReader *)(ctx + 0x60d8), 1, arg1[0]);
    BitReader_ReadTree((BitReader *)(ctx + 0x6150), 0, 2);
    BitReader_ReadTree((BitReader *)(ctx + 0x620c), 1, 0);
    BitReader_ReadTree((BitReader *)(ctx + 0x6248), 0, 0);
    *(s32 *)(ctx + 0x6cc8) = 0x7f << arg1[0];
    *(s32 *)(ctx + 0x6ccc) = -0x80 << arg1[0];
    BpicPlaneDec(arg0, arg2, arg3, arg4);
}

void hvqm4DecodeAudio(u8 *src, s16 *dst, s32 channels, u32 first, u32 count, u8 *state) {
    AdpcmState *st = (AdpcmState *)state;
    s16 *buf;
    s16 *end;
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
        dst[0] = dst[1] = st->pred;
        dst += 2;
        if (dst >= end) dst = buf;
        count--;
    }
    while (count != 0) {
        /* The original passes the state pointer, not *src, as the code byte. */
        dst[0] = dst[1] = AdpcmDecodeHigh(st, (u32)st);
        dst += 2;
        if (dst >= end) dst = buf;
        dst[2] = dst[3] = AdpcmDecodeLow(st, (u32)st);
        src++;
        dst += 2;
        if (dst >= end) dst = buf;
        count -= 2;
    }
    st->src = src;
    st->dst = dst;
}
