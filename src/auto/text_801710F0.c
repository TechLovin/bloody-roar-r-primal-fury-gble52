/* 0x801710F0-0x80178410. Hudson HVQM4 video decoder (function names in docs/game_functions.tsv); file name unknown. */
#include "common.h"
#include "auto/text_801710F0.h"

#define NIB(o, off) { u32 t = (src[off] >> 4) & 0xF; out[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t; }

/* Reads one row of four basis pixels, `s` apart, tracking the lowest and highest value seen. */
#define BASIS_PX(src, t, lo, hi, o, off) t = src[off]; buf[o] = t; lo |= 1 << t; hi |= 0x80000000U >> t;
#define BASIS_ROW0(src, t, lo, hi, s) \
    t = src[0]; buf[0] = t; lo = 1 << t; hi = 0x80000000U >> t; \
    BASIS_PX(src, t, lo, hi, 1, s) BASIS_PX(src, t, lo, hi, 2, 2 * s) BASIS_PX(src, t, lo, hi, 3, 3 * s)
#define BASIS_ROW(src, t, lo, hi, r, s) \
    BASIS_PX(src, t, lo, hi, r, 0) BASIS_PX(src, t, lo, hi, r + 1, s) \
    BASIS_PX(src, t, lo, hi, r + 2, 2 * s) BASIS_PX(src, t, lo, hi, r + 3, 3 * s)
/* All four rows, `step` apart */
#define BASIS_READ(src, step, t, lo, hi, s) \
    BASIS_ROW0(src, t, lo, hi, s) src += step; \
    BASIS_ROW(src, t, lo, hi, 4, s) src += step; \
    BASIS_ROW(src, t, lo, hi, 8, s) src += step; \
    BASIS_ROW(src, t, lo, hi, 12, s)

/* The same, for basis pixels stored in the high nibble. */
#define NEST_PX(o, off) out[o] = t = (src[off] >> 4) & 0xF; lo |= 1 << t; hi |= 0x80000000U >> t;
#define NEST_ROW0(s) out[0] = t = (src[0] >> 4) & 0xF; lo = 1 << t; hi = 0x80000000U >> t; NEST_PX(1, s) NEST_PX(2, 2 * s) NEST_PX(3, 3 * s)
#define NEST_ROW(r, s) NEST_PX(r, 0) NEST_PX(r + 1, s) NEST_PX(r + 2, 2 * s) NEST_PX(r + 3, 3 * s)

/* Point a reader at its stream; the first word is the size. */
#define SETUP(no, reader) \
    do { \
        u32 *stream = (u32 *)(hdr + head->streams[no]); \
        if ((ctx->reader.size = *stream) == 0) { \
            ctx->reader.ptr = NULL; \
        } else { \
            ctx->reader.ptr = (void *)(stream + 1); \
        } \
        ctx->reader.bits = -1; \
    } while (0)

/* a plane while a P or B picture is decoded */
typedef struct MCPlane {
    /* 0x00 */ s32 run;
    /* 0x04 */ s32 value;
    /* 0x08 */ BlockData *blocks;
    /* 0x0C */ BlockData *rowBlocks;
    /* 0x10 */ s32 rowPos;
    /* 0x14 */ s32 pos;
    /* 0x18 */ s32 ref;
    /* 0x1C */ s32 refs[2]; /* past, future */
    /* 0x24 */ u16 colPosStep;
    /* 0x28 */ s32 rowPosStep;
    /* 0x2C */ s32 colBlockStep;
    /* 0x30 */ s32 rowBlockStep;
} MCPlane; /* size: 0x34 */

/* Position in a plane while its blocks are decoded left to right */
typedef struct BlockCursor {
    /* 0x00 */ s32 plane;
    /* 0x04 */ BlockData *above;
    /* 0x08 */ BlockData *line;
    /* 0x0C */ BlockData *below;
    /* 0x10 */ BlockData next;
    /* 0x12 */ BlockData cur;
    /* 0x14 */ u8 prevValue;
} BlockCursor;

s32 decodeHuff(BitReader *);
void ipicWeightImBlock(SeqWork *unused0, u8 *dst, s32 stride, BlockCursor *st);
void ipicAot1Block(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st);
void ipicAotSumBlock(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st);
void ipicOrgBlock(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st);
void ipicDcBlock(SeqWork *unused0, u8 *dst, s32 stride, BlockCursor *st);
void _MotionComp_00(u8 *dst, s32 dstStride, u8 *src, s32 srcStride);
void _MotionComp_01(u8 *dst, s32 dstStride, u8 *src, s32 srcStride);
void _MotionComp_10(u8 *dst, s32 dstStride, u8 *src, s32 srcStride);
void _MotionComp_11(u8 *dst, s32 dstStride, u8 *src, s32 srcStride);
void motionCompStats00(s32* out, s32* avg, s32* range, u8* src, s32 stride);
void motionCompStats01(s32* out, s32* avg, s32* range, u8* a, s32 stride);
void motionCompStats10(s32* out, s32* avg, s32* range, u8* a, s32 stride);
void motionCompStats11(s32* out, s32* avg, s32* range, u8* a, s32 stride);

/* decoders of a line's block, by its type */
static void (*ipicLineDecFuncs[16])(SeqWork *, u8 *, s32, BlockCursor *) = {
    ipicWeightImBlock,
    ipicAot1Block,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicOrgBlock,
    ipicAotSumBlock,
    ipicDcBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
    ipicAotSumBlock,
};
/* motion compensation, by the half-pixel bits of the vector */
static void (*motionCompFuncs[4])(u8 *, s32, u8 *, s32) = {
    _MotionComp_00,
    _MotionComp_01,
    _MotionComp_10,
    _MotionComp_11,
};
static void (*motionCompStatsFuncs[4])(s32 *, s32 *, s32 *, u8 *, s32) = {
    motionCompStats00,
    motionCompStats01,
    motionCompStats10,
    motionCompStats11,
};
/* the two other types, by the present one */
static const s32 otherTypes[2][3] = {{1, 2, 0}, {2, 0, 1}};
static s32 readTreeSigned;
static s32 readTreeScale;

/* Lookup tables filled by hvqm4InitTables: pixel clamp, basis scale and reciprocals */
u8 hvqm4ClipTable[0x200];
u32 hvqm4DivTable[16];
s32 hvqm4McdivTable[512];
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


static inline s32 BitReader_DecodeSymbol(BitReader *r) {
    HuffTree *tree = r->tree;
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

s32 GetMCAotBasis(SeqWork *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx);
s32 GetAotSum(SeqWork *ctx, s32 *out, u8 count, u8 *base, s32 stride, s32 idx);

void hvqm4InitTables(void) {
    u8 *clip = hvqm4ClipTable;
    int i;
    int value;

    for (i = 0, value = -0x80; i < 0x200; i++, value++) {
        *clip++ = (value < 0) ? 0 : (value > 0xFF) ? 0xFF : (u8)value;
    }
    hvqm4DivTable[0] = 0;
    for (i = 1; i < 0x10; i++) {
        hvqm4DivTable[i] = (0x1000 / (i << 4)) << 4;
    }
    hvqm4McdivTable[0] = 0;
    for (i = 1; i < 0x200; i++) {
        hvqm4McdivTable[i] = 0x1000 / i;
    }
}

void setHVQPlaneDesc(SeqObj *obj, s32 plane, u8 hSamp, u8 vSamp) {
    PlaneDesc *e = &obj->work->planes[plane];
    u16 t;
    s32 v;
    e->shiftX = (hSamp == 2) ? 1 : 0;
    e->width = obj->width >> e->shiftX;
    e->shiftY = (vSamp == 2) ? 1 : 0;
    e->height = obj->height >> e->shiftY;
    e->size = e->width * e->height;
    e->blocksX = 2 >> e->shiftX;
    e->blocksY = 2 >> e->shiftY;
    e->blockCount = e->blocksX * e->blocksY;
    e->cols = obj->width / (hSamp * 4);
    e->rows = obj->height / (vSamp * 4);
    e->stride = e->cols + 2;
    e->lines = e->rows + 2;
    e->blockIdx[0] = 0;
    e->blockIdx[3] = 1;
    t = e->stride;
    e->blockIdx[1] = t;
    e->blockIdx[2] = t + 1;
    e->offsets[0] = 0;
    e->offsets[3] = 4;
    v = e->width * 4;
    e->offsets[1] = v;
    e->offsets[2] = v + 4;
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

inline s32 _readTree(void *outTree, void *reader) {
    HuffTree *tree = (HuffTree *) outTree;
    BitReader *r = reader;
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
        tree->child[0][pos] = _readTree(tree, reader);
        tree->child[1][pos] = _readTree(tree, reader);
        return pos;
    }
    leaf = getByte(reader);
    value = leaf;
    if (readTreeSigned != 0 && leaf > 0x7F) {
        value -= 0x100;
    }
    tree->child[0][leaf] = value << readTreeScale;
    return leaf;
}

/* inlined into both callers; the linker dropped the function itself */
void BitReader_ReadTree(BitReader *reader, s32 isSigned, s32 scale) {
    HuffTree *tree = reader->tree;
    BitReader *r;
    readTreeSigned = isSigned;
    readTreeScale = scale;
    tree->count = 0x100;
    r = reader;
    if (r->size != 0) {
        tree->root = _readTree(tree, r);
    } else {
        tree->root = 0;
    }
}

#pragma push
/* needs the bit reader expanded: MWCC calls BitReader_GetBit without this */
#pragma inline_depth(4)
void Ipic_BasisNumDec(SeqWork *work) {
    {
        s32 j;
        s32 run;
        BlockData *p;
        s32 i;
        s32 w;
        BitReader *a;
        BitReader *b;

        a = &work->typeReaders[0];
        b = &work->runReaders[0];
        p = work->planes[0].blocks;
        i = work->planes[0].rows - 1;
        run = 0;
        w = work->planes[0].cols;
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

        a = &work->typeReaders[1];
        b = &work->runReaders[1];
        q = work->planes[1].blocks;
        r = work->planes[2].blocks;
        i = work->planes[1].rows - 1;
        run = 0;
        w = work->planes[1].cols;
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
static inline s32 BitReader_DecodeTree(BitReader *r) {
    HuffTree *tree = r->tree;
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
static inline s32 DcCtx_GetDelta(SeqWork *ctx, s32 plane, s32 *run) {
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

void IpicDcvDec(SeqWork *ctx) {
    s32 stride;
    BlockData *dst;
    BlockData *src;
    s32 run;
    s32 prev;
    s32 w;
    s32 x;
    s32 h;
    s32 c;

    for (c = 0; c < 3; c++) {
        PlaneDesc *ch = &ctx->planes[c];
        stride = ch->stride;
        w = ch->cols;
        dst = ch->blocks;
        h = ch->rows;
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

inline s32 getBit(void *reader) {
    BitReader *r = reader;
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
    HuffTree *tree = r->tree;
    void *reader = r;
    s32 idx = tree->root;

    while (idx >= 0x100) {
        idx = tree->child[getBit(reader)][idx];
    }
    return tree->child[0][idx];
}


void MakeNest(SeqWork *ctx, s32 x, s32 y) {
    PlaneDesc *plane = ctx->planes;
    s32 stride = plane->stride;
    s32 nestW;
    s32 w = plane->cols;
    s32 h = plane->rows;
    BlockData *src = plane->blocks + (x + y * stride);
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

void ipicWeightImBlock(SeqWork *unused0, u8 *dst, s32 stride, BlockCursor *st) {
    u8 value = st->cur.value;
    u8 top = st->above->type & 0x77 ? value : st->above->value;
    u8 bottom = st->below->type & 0x77 ? value : st->below->value;
    u8 right = st->next.type & 0x77 ? value : st->next.value;
    InterpolateBlock(hvqm4ClipTable, dst, stride, value, top, bottom, st->prevValue, right);
    st->prevValue = value;
}

s32 GetAot1(SeqWork *ctx, s32 *out, u8 *base, s32 stride, s32 idx);
void ipicAot1Block(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = st->plane;
    u8 b = st->cur.value;
    u8 shift = ctx->dcShift;
    a = (b << shift) - GetAot1(ctx, sp, ctx->nest, ctx->nestStride, w);
    t = hvqm4ClipTable + 0x80;
    p = dst;
    p[0] = t[(sp[0] + a) >> shift]; p[1] = t[(sp[1] + a) >> shift]; p[2] = t[(sp[2] + a) >> shift]; p[3] = t[(sp[3] + a) >> shift];
    p = dst + stride;
    p[0] = t[(sp[4] + a) >> shift]; p[1] = t[(sp[5] + a) >> shift]; p[2] = t[(sp[6] + a) >> shift]; p[3] = t[(sp[7] + a) >> shift];
    p += stride;
    p[0] = t[(sp[8] + a) >> shift]; p[1] = t[(sp[9] + a) >> shift]; p[2] = t[(sp[10] + a) >> shift]; p[3] = t[(sp[11] + a) >> shift];
    p += stride;
    p[0] = t[(sp[12] + a) >> shift]; p[1] = t[(sp[13] + a) >> shift]; p[2] = t[(sp[14] + a) >> shift]; p[3] = t[(sp[15] + a) >> shift];
    st->prevValue = st->next.value;
}


#pragma push
/* GetAot1 and GetAotSum need getBit called: MWCC expands it without this */
#pragma dont_inline on
s32 GetAot1(SeqWork *ctx, s32 *out, u8 *base, s32 stride, s32 idx) {
    u8 buf[16];
    register u32 hi, lo;
    u32 t;
    s32 step;
    u8 *src;
    u16 v;
    u16 flag;
    u16 code;
    s32 row, x;
    s32 b;
    register s32 a;
    register s32 z;
    s32 n;
    BitReader *rd;
    HuffTree *tree;
    s32 dc, val, m, s;

    t = *ctx->fixed[idx].ptr++;
    v = (t << 8) | *ctx->fixed[idx].ptr++;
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
        BASIS_READ(src, step, t, lo, hi, 1)
    } else {
        BASIS_READ(src, step, t, lo, hi, 2)
    }
    asm {
        cntlzw a, hi
        cntlzw z, lo
    }
    b = 31 - z;
    tree = ctx->scales[idx].tree;
    rd = &ctx->scales[idx];
    n = tree->root;
    while (n >= 0x100) {
        n = tree->child[getBit(rd)][n];
    }
    dc = tree->child[0][n];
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

void ipicAotSumBlock(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st) {
    s32 sp[16];
    s32 a;
    u8 *p;
    u8 *t;
    s32 w = st->plane;
    u8 b = st->cur.value;
    u8 c = st->cur.type;
    u8 shift = ctx->dcShift;
    a = (b << shift) - GetAotSum(ctx, sp, c, ctx->nest, ctx->nestStride, w);
    t = hvqm4ClipTable + 0x80;
    p = dst;
    p[0] = t[(sp[0] + a) >> shift]; p[1] = t[(sp[1] + a) >> shift]; p[2] = t[(sp[2] + a) >> shift]; p[3] = t[(sp[3] + a) >> shift];
    p = dst + stride;
    p[0] = t[(sp[4] + a) >> shift]; p[1] = t[(sp[5] + a) >> shift]; p[2] = t[(sp[6] + a) >> shift]; p[3] = t[(sp[7] + a) >> shift];
    p += stride;
    p[0] = t[(sp[8] + a) >> shift]; p[1] = t[(sp[9] + a) >> shift]; p[2] = t[(sp[10] + a) >> shift]; p[3] = t[(sp[11] + a) >> shift];
    p += stride;
    p[0] = t[(sp[12] + a) >> shift]; p[1] = t[(sp[13] + a) >> shift]; p[2] = t[(sp[14] + a) >> shift]; p[3] = t[(sp[15] + a) >> shift];
    st->prevValue = st->next.value;
}

/* Adds up `count` bases of a plane from the nest, each scaled, and returns the average. */
s32 GetAotSum(SeqWork *ctx, s32 *out, u8 count, u8 *base, s32 stride, s32 idx) {
    u8 buf[16];
    register u32 hi, lo;
    u32 t;
    s32 step;
    u8 *src;
    u16 v;
    u16 flag;
    u16 code;
    s32 row, x;
    register s32 z;
    s32 n;
    BitReader *rd;
    HuffTree *tree;
    SeqWork *streamCtx; /* ctx moved on to the stream of the plane; ctx->fixed[idx] uses other registers */
    s32 b;
    register s32 a;
    /* GUESS: the same for the bases after the first. Second variables are the only form found that
     * matches; the order of all these decides the registers */
    register u32 hi2, lo2;
    u32 t2;
    s32 step2;
    u8 *src2;
    u16 v2;
    s32 b2;
    register s32 a2;
    s32 n2;
    BitReader *rd2;
    HuffTree *tree2;
    s32 dc, m, sum;

    v = (*ctx->fixed[idx].ptr++ << 8) | *ctx->fixed[idx].ptr++;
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
        BASIS_READ(src, step, t, lo, hi, 1)
    } else {
        BASIS_READ(src, step, t, lo, hi, 2)
    }
    asm {
        cntlzw a, hi
        cntlzw z, lo
    }
    b = 31 - z;
    rd = &ctx->scales[idx];
    tree = ctx->scales[idx].tree;
    n = tree->root;
    while (n >= 0x100) {
        n = tree->child[getBit(rd)][n];
    }
    dc = tree->child[0][n];
    sum = dc;
    code = v;
    if (v & 0x8000) {
        m = (sum + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b - a];
    } else {
        m = (sum + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b - a];
    }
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
        streamCtx = (SeqWork *) ((ByteStream *) ctx + idx);
        v2 = (*streamCtx->fixed[0].ptr++ << 8) | *streamCtx->fixed[0].ptr++;
        if (ctx->landscape != 0) {
            row = ((v2 >> 6) & 0x1F) * stride;
            step2 = stride << ((v2 >> 12) & 1);
            x = v2 & 0x3F;
            src2 = base + (x + row);
            flag = 0x800;
        } else {
            row = (v2 & 0x3F) * stride;
            step2 = stride << ((v2 >> 11) & 1);
            x = (v2 >> 6) & 0x1F;
            src2 = base + (x + row);
            flag = 0x1000;
        }
        if (!(v2 & flag)) {
            BASIS_READ(src2, step2, t2, lo2, hi2, 1)
        } else {
            BASIS_READ(src2, step2, t2, lo2, hi2, 2)
        }
        asm {
            cntlzw a2, hi2
            cntlzw z, lo2
        }
        b2 = 31 - z;
        rd2 = &ctx->scales[idx];
        tree2 = ctx->scales[idx].tree;
        n2 = tree2->root;
        while (n2 >= 0x100) {
            n2 = tree2->child[getBit(rd2)][n2];
        }
        dc = tree2->child[0][n2];
        sum += dc;
        code = v2;
        if (v2 & 0x8000) {
            m = (sum + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b2 - a2];
        } else {
            m = (sum + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b2 - a2];
        }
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
    return (out[0] + out[1] + out[2] + out[3] + out[4] + out[5] + out[6] + out[7] + out[8] + out[9] + out[10] + out[11] + out[12] + out[13] + out[14] + out[15]) >> 4;
}
#pragma pop

void ipicOrgBlock(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st) {
    u32 d, c, b, a;
    u32 **pp = (u32 **)&ctx->fixed[st->plane].ptr;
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
    st->prevValue = st->next.value;
}

void ipicDcBlock(SeqWork *unused0, u8 *dst, s32 stride, BlockCursor *st) {
    u8 *p = dst + stride;
    u32 v = st->cur.value;
    u32 x = (v << 24) | (v << 16) | (v << 8) | v;
    *(u32 *)dst = x;
    *(u32 *)p = x;
    p += stride;
    *(u32 *)p = x;
    p += stride;
    *(u32 *)p = x;
    st->prevValue = v;
}

void IpicLineDec(SeqWork *ctx, u8 *dst, s32 stride, BlockCursor *st, s32 cols) {
    s32 n = cols - 1;
    BlockData *q;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    st->next = *st->line;
    st->prevValue = st->line->value;
    while (n > 0) {
        st->cur = st->next;
        q = st->line + 1;
        st->line = q;
        st->next = *q;
        ipicLineDecFuncs[st->cur.type](ctx, dst, stride, st);
        dst += 4;
        n--;
        st->above++;
        st->below++;
    }
    st->cur = st->next;
    st->line += 3;
    ipicLineDecFuncs[st->cur.type](ctx, dst, stride, st);
    st->above++;
    st->below++;
    st->above += 2;
    st->below += 2;
}

void IpicPlaneDec(SeqWork *ctx, s32 idx, u8 *dst) {
    BlockCursor st;
    PlaneDesc *plane = &ctx->planes[idx];
    BlockData **blocks = &plane->blocks;
    s32 step;
    s32 width = plane->width;
    s32 w = width;
    s32 cols = plane->cols;
    s32 stride = plane->stride;
    s32 i;
    st.plane = idx;
    st.below = (st.line = st.above = *blocks) + stride;
    step = width;
    step *= 4;
    IpicLineDec(ctx, dst, w, &st, cols);
    dst += step;
    st.above = *blocks;
    for (i = plane->rows - 2; i > 0; i--) {
        IpicLineDec(ctx, dst, w, &st, cols);
        dst += step;
    }
    st.below = st.line;
    IpicLineDec(ctx, dst, w, &st, cols);
}

void initMCHandler(SeqWork *ctx, MCPlane *mcplane, s32 dst, s32 past, s32 future) {
    PlaneDesc *plane = ctx->planes;
    s32 i;
    for (i = 0; i < 3; i++) {
        mcplane->run = 0;
        mcplane->value = 0x7F;
        mcplane->rowPos = dst;
        mcplane->refs[0] = past;
        mcplane->refs[1] = future;
        mcplane->rowBlocks = mcplane->blocks = plane->blocks;
        mcplane->colPosStep = 8 >> plane->shiftX;
        mcplane->rowPosStep = (8 >> plane->shiftY) * plane->width;
        mcplane->colBlockStep = plane->blocksX;
        mcplane->rowBlockStep = plane->stride * plane->blocksY;
        mcplane++;
        dst += plane->size;
        past += plane->size;
        future += plane->size;
        plane++;
    }
}

void _MotionComp_00(u8 *dst, s32 dstStride, u8 *src, s32 srcStride) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(s32 *)dst = *(s32 *)src;
        dst += dstStride;
        src += srcStride;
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

typedef void (*MotionCompFunc)(u8 *dst, u32 dstStride, u8 *src, u32 srcStride);

static inline void MotionCompBlock(MotionCompFunc *fn, u8 *dst, u8 *src, u32 dstStride, u32 srcStride) {
    (*fn)(dst, dstStride, src, srcStride);
}

void MotionComp(PlaneDesc *planes, MCPlane *mcplanes, s32 dx, s32 dy) {
    MotionCompFunc *fn = (MotionCompFunc *)&motionCompFuncs[((dx & 1) << 1) | (dy & 1)];
    s32 plane;

    for (plane = 0; plane < 3; plane++) {
        s32 i;
        MCPlane *mcplane = &mcplanes[plane];
        PlaneDesc *pl = &planes[plane];
        s32 *offsets = pl->offsets;
        s32 count = pl->blockCount;
        s32 px = dx >> (pl->shiftX + 1);
        s32 py = dy >> (pl->shiftY + 1);
        s32 pos = py * pl->width + px;
        s32 src = mcplane->ref + pos;
        for (i = 0; i < count; i++) {
            s32 off = *offsets++;
            MotionCompBlock(fn, (u8 *)mcplane->pos + off, (u8 *)(src + off), pl->width, pl->width);
        }
    }
}

#pragma push
/* needs the bit reader expanded: MWCC calls BitReader_GetBit without this */
#pragma inline_depth(4)
void decode_PB_cc(SeqWork *ctx, MCPlane *mcplanes, s32 proc, s32 ref) {
    BlockData *blocks;
    u8 v = (ref << 5) | (proc << 4);
    u16 *ip;
    PlaneDesc *plane = ctx->planes;
    s32 i;
    s32 j;
    s32 n;
    if (proc == 1) {
        for (i = 0; i < 3; i++) {
            n = plane->blockCount;
            ip = plane->blockIdx;
            blocks = mcplanes->blocks;
            for (j = 0; j < n; j++) {
                blocks[*ip++].type = v;
            }
            mcplanes++;
            plane++;
        }
    } else {
        {
            BitReader *types = &ctx->typeReaders[0];
            BitReader *runs = &ctx->runReaders[0];
            n = plane->blockCount;
            ip = plane->blockIdx;
            blocks = mcplanes->blocks;
            for (j = 0; j < n; j++) {
                s32 idx = *ip++;
                if (mcplanes[0].run == 0) {
                    s16 s = BitReader_DecodeSymbol(types);
                    if (s == 0) {
                        blocks[idx].type = v;
                        mcplanes[0].run = BitReader_DecodeSymbol(runs);
                    } else {
                        blocks[idx].type = v | s;
                    }
                } else {
                    blocks[idx].type = v;
                    mcplanes[0].run -= 1;
                }
            }
        }
        {
            BitReader *types = &ctx->typeReaders[1];
            BitReader *runs = &ctx->runReaders[1];
            BlockData *bu = mcplanes[1].blocks;
            BlockData *bv = mcplanes[2].blocks;
            PlaneDesc *pl = &ctx->planes[1];
            n = pl->blockCount;
            ip = pl->blockIdx;
            for (j = 0; j < n; j++) {
                s32 idx = *ip++;
                if (mcplanes[1].run == 0) {
                    s16 s = BitReader_DecodeSymbol(types);
                    if (s == 0) {
                        bu[idx].type = v;
                        bv[idx].type = v;
                        mcplanes[1].run = BitReader_DecodeSymbol(runs);
                    } else {
                        bu[idx].type = v | (s & 0xF);
                        bv[idx].type = v | ((s >> 4) & 0xF);
                    }
                } else {
                    bu[idx].type = v;
                    bv[idx].type = v;
                    mcplanes[1].run -= 1;
                }
            }
        }
    }
}
#pragma pop
void prediAotBlock0(SeqWork *ctx, u8 *dst, s32 src, s32 stride, s32 unused1, u16 unused2, s32 plane, s32 sel) {
    s32 q[16];
    s32 b;
    s32 c;
    u8 shift;
    s32 base;
    s32 scale;
    u8 *t;

    motionCompStatsFuncs[sel](q, &b, &c, (u8 *) src, stride);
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
static inline s32 ReadNestSingle(SeqWork *ctx, s32 *out, u8 *nest, s32 stride, s32 plane) {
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
static inline s32 ReadNestMulti(SeqWork *ctx, s32 *out, u8 count, u8 *nest, s32 stride, s32 plane) {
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

void PrediAotBlock(SeqWork *ctx, u8 *dst, s32 src, s32 stride, s32 cnt, u8 *nest, s32 nestStride, s32 plane, s32 sel) {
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
        avg = ReadNestSingle(ctx, w, nest, nestStride, plane);
    } else {
        avg = ReadNestMulti(ctx, w, cnt - 1, nest, nestStride, plane);
    }
    motionCompStatsFuncs[sel](q, &b, &c, (u8 *) src, stride);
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


s32 GetMCAotBasis(SeqWork *ctx, u8 *out, s32 *acc, u8 *base, s32 stride, s32 idx) {
    s32 n;
    s32 step;
    unsigned short v;
    register s32 a;
    s32 dc;
    u16 code;
    BitReader *rd;
    u32 value;
    u8 t;
    register s32 z;
    register u32 hi, lo;
    HuffTree *tree;
    s32 bit;
    s32 b;
    s32 row, x;
    u8 *src;
    u16 flag;

    t = *ctx->fixed[idx].ptr++;
    v = (t << 8) | *ctx->fixed[idx].ptr++;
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
    asm {
        cntlzw a, hi
        cntlzw z, lo
    }
    tree = ctx->scales[idx].tree;
    b = 31 - z;
    rd = &ctx->scales[idx];
    n = tree->root;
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
        n = tree->child[value][n];
    }
    dc = tree->child[0][n];
    *acc += dc;
    code = v;
    if (v & 0x8000) {
        return (*acc + ((code >> 13) & 3)) * -(s32)hvqm4DivTable[b - a];
    } else {
        return (*acc + ((code >> 13) & 3)) * (s32)hvqm4DivTable[b - a];
    }
}

/* 4x4 block stored as is */
static inline void RawBlock(SeqWork *ctx, u8 *dst, s32 stride, s32 plane) {
    ByteStream *fixed = &ctx->fixed[plane];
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

void MCBlockDecMCNest(SeqWork *ctx, MCPlane *mcplanes, s32 dx, s32 dy) {
    MCPlane *mcplane = mcplanes;
    PlaneDesc *pl = ctx->planes;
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

    nest = mcplane->ref + ((dx >> 1) - 32) + ((dy >> 1) - 16) * ctx->planes[0].width;
    sel = ((dx & 1) << 1) | (dy & 1);
    fn = (MotionCompFunc *)&motionCompFuncs[sel];
    for (plane = 0; plane < 3; plane++) {
        blockIdx = pl->blockIdx;
        offsets = pl->offsets;
        count = pl->blockCount;
        px = dx >> (pl->shiftX + 1);
        py = dy >> (pl->shiftY + 1);
        base = py * pl->width + px;
        base = mcplane->ref + base;
        for (i = 0; i < count; i++) {
            u32 type = mcplane->blocks[*blockIdx++].type & 0xF;
            if (type == 0) {
                s32 off = *offsets++;
                MotionCompBlock(fn, (u8 *)mcplane->pos + off, (u8 *)(base + off), pl->width, pl->width);
            } else if (type == 1) {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->pos + off;
                s32 src = base + off;
                prediAotBlock0(ctx, dst, src, pl->width, nest, ctx->planes[0].width, plane, sel);
            } else if (type == 6) {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->pos + off;
                RawBlock(ctx, dst, pl->width, plane);
            } else {
                s32 off = *offsets++;
                u8 *dst = (u8 *)mcplane->pos + off;
                s32 src = base + off;
                PrediAotBlock(ctx, dst, src, pl->width, type, (u8 *)nest, ctx->planes[0].width, plane, sel);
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
static inline void MultiBasisBlock(SeqWork *ctx, u8 *table, u8 *dst, s32 stride, s32 value, u8 count, s32 plane) {
    s32 sum[16];
    s32 dc;
    u8 shift = ctx->dcShift;

    dc = (value << shift) - GetAotSum(ctx, sum, count, ctx->nest, ctx->nestStride, plane);
    PUT_BASIS_ROW(0)
    dst += stride;
    PUT_BASIS_ROW(4)
    dst += stride;
    PUT_BASIS_ROW(8)
    dst += stride;
    PUT_BASIS_ROW(12)
}

/* 4x4 block made of one basis from the nest */
static inline void SingleBasisBlock(SeqWork *ctx, u8 *table, u8 *dst, s32 stride, s32 value, s32 plane) {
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

void MCBlockDecDCNest(SeqWork *ctx, MCPlane *mcplanes) {
    u8 *table = hvqm4ClipTable;
    s32 plane;

    for (plane = 0; plane < 3; plane++) {
        BlockData *blocks = mcplanes[plane].blocks;
        PlaneDesc *pl = &ctx->planes[plane];
        u16 *blockIdx = pl->blockIdx;
        s32 *offsets = pl->offsets;
        s32 i;
        s32 stride = pl->width;
        s32 line = pl->stride;
        s32 count = pl->blockCount;
        for (i = 0; i < count; i++) {
            u16 idx = *blockIdx++;
            BlockData *block = &blocks[idx];
            u8 *dst = (u8 *)mcplanes[plane].pos + *offsets++;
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

static inline void setMCTop(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        MCPlane *plane = &planes[i];
        plane->pos = plane->rowPos;
    }
}

static inline void resetMCDC(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].value = 0x7F;
    }
}

static inline void setMCNextBlk(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        MCPlane *plane = &planes[i];
        plane->pos += plane->colPosStep;
        plane->blocks += plane->colBlockStep;
    }
}

static inline void setMCDownBlk(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        MCPlane *plane = &planes[i];
        plane->rowPos += plane->rowPosStep;
        plane->blocks = plane->rowBlocks += plane->rowBlockStep;
    }
}

static inline void decodePBdc(SeqWork *state, MCPlane *planes) {
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        MCPlane *mcplane = &planes[i];
        PlaneDesc *plane = &state->planes[i];
        BitReader *reader = &state->dcValues[i];
        u16 *offsets = plane->blockIdx;
        int n = plane->blockCount;
        for (j = 0; j < n; j++) {
            s32 offset = *offsets++;
            mcplane->blocks[offset].value = mcplane->value += decodeSOvfSym(reader, state->dcMin, state->dcMax);
        }
    }
}

void spread_PB_descMap(SeqObj *obj, MCPlane *planes) {
    SeqWork *state = obj->work;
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
    if (state->refReader.ptr != NULL) {
        type = getBitInline(&state->refReader) << 1;
        type |= getBitInline(&state->refReader);
        initRun(&state->refReader, &typeCount);
    }
    for (y = 0; y < obj->height; y += 8) {
        setMCTop(planes);
        for (x = 0; x < obj->width; x += 8) {
            if (typeCount == 0) {
                type = otherTypes[getBitInline(&state->refReader)][type];
                initRun(&state->refReader, &typeCount);
            }
            typeCount--;
            if (type == 0) {
                decodePBdc(state, planes);
                decode_PB_cc(state, planes, 0, type);
            } else {
                resetMCDC(planes);
                decode_PB_cc(state, planes, getMCBproc(&state->procReader, &proc, &procCount), type);
            }
            setMCNextBlk(planes);
        }
        setMCDownBlk(planes);
    }
}

static inline void MCPlanes_SetTop(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].pos = planes[i].rowPos;
    }
}

static inline void MCPlanes_NextBlock(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].pos += planes[i].colPosStep;
        planes[i].blocks += planes[i].colBlockStep;
    }
}

static inline void MCPlanes_NextRow(MCPlane *planes) {
    s32 i;
    for (i = 0; i < 3; i++) {
        planes[i].rowPos += planes[i].rowPosStep;
        planes[i].blocks = planes[i].rowBlocks += planes[i].rowBlockStep;
    }
}

static inline void MCPlanes_SetTarget(MCPlane *planes, s32 ref) {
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
/* needs the vector decoding expanded down to the bit reader: 56 instructions less without this */
#pragma inline_depth(3)
void BpicPlaneDec(SeqObj *obj, s32 dst, s32 past, s32 future) {
    SeqWork *ctx = obj->work;
    s32 mvx, mvy;
    s32 ref;
    s32 x, y;
    s32 pos;
    s32 i;
    MCPlane planes[3];

    initMCHandler(ctx, planes, dst, past, future);
    spread_PB_descMap(obj, planes);
    pos = dst;
    for (i = 0; i < 3; i++) {
        planes[i].rowPos = pos;
        planes[i].rowBlocks = planes[i].blocks = ctx->planes[i].blocks;
        pos += ctx->planes[i].size;
    }
    ref = -1;
    for (y = 0; y < obj->height; y += 8) {
        MCPlanes_SetTop(planes);
        for (x = 0; x < obj->width; x += 8) {
            u8 type = planes[0].blocks->type;
            s32 refType = (type >> 5) & 3;
            if (refType == 0) {
                MCBlockDecDCNest(ctx, planes);
            } else {
                s32 newRef = refType - 1;
                if (newRef != ref) {
                    ref = newRef;
                    MCPlanes_SetTarget(planes, newRef);
                    mvy = 0;
                    mvx = 0;
                }
                getMVector(&mvx, &ctx->vectorX, ctx->mvBitsX[ref]);
                getMVector(&mvy, &ctx->vectorY, ctx->mvBitsY[ref]);
                if (!((type >> 4) & 1)) {
                    MCBlockDecMCNest(ctx, planes, (x << 1) + mvx, (y << 1) + mvy);
                } else {
                    MotionComp(ctx->planes, planes, (x << 1) + mvx, (y << 1) + mvy);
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

void HVQM4InitSeqObj(SeqObj *obj, SeqInfo *info) {
    obj->width = info->width;
    obj->height = info->height;
    obj->hSamp = info->hSamp;
    obj->vSamp = info->vSamp;
}

s32 HVQM4BuffSize(SeqObj *obj) {
    s32 chromaBlocksX;
    s32 chromaBlocksY;
    s32 blocksX;
    u16 height;
    s32 blocksY;
    u16 width;

    width = obj->width;
    blocksX = width / 4;
    if (obj->hSamp == 2) {
        chromaBlocksX = blocksX >> 1;
    } else {
        chromaBlocksX = blocksX;
    }
    height = obj->height;
    blocksY = height / 4;
    if (obj->vSamp == 2) {
        chromaBlocksY = blocksY >> 1;
    } else {
        chromaBlocksY = blocksY;
    }
    return ((((blocksX + 2) * (blocksY + 2)) + ((chromaBlocksX + 2) * (chromaBlocksY + 2) * 2)) * 2) + sizeof(SeqWork);
}

static inline void setupStreams(SeqWork *work) {
    work->typeReaders[0].tree = work->typeReaders[1].tree = &work->typeTree;
    work->runReaders[0].tree = work->runReaders[1].tree = &work->runTree;
    work->dcValues[0].tree = work->dcValues[1].tree = work->dcValues[2].tree = &work->dcTree;
    work->dcRuns[0].tree = work->dcRuns[1].tree = work->dcRuns[2].tree = &work->runTree;
    work->scales[0].tree = work->scales[1].tree = work->scales[2].tree = &work->scaleTree;
    work->vectorX.tree = work->vectorY.tree = &work->vectorTree;
    work->procReader.tree = work->refReader.tree = &work->procTree;
}

static inline void setBorder(BlockData *block) {
    block->value = 0x7F;
    block->type = 0xFF;
}

void HVQM4SetBuffer(SeqObj *obj, SeqWork *work) {
    BlockData *end;
    s32 i;

    obj->work = work;
    setHVQPlaneDesc(obj, 0, 1, 1);
    setHVQPlaneDesc(obj, 1, obj->hSamp, obj->vSamp);
    setHVQPlaneDesc(obj, 2, obj->hSamp, obj->vSamp);
    if (work->landscape = (obj->width >= obj->height)) {
        work->nestStride = 70;
        work->nestHeight = 38;
    } else {
        work->nestStride = 38;
        work->nestHeight = 70;
    }
    setupStreams(work);
    end = (BlockData *)(work + 1);
    for (i = 0; i < 3; i++) {
        PlaneDesc *plane = &work->planes[i];
        BlockData *p;
        s32 j;

        plane->border = end;
        plane->blocks = end + plane->stride + 1;
        p = plane->border;
        end += plane->stride * plane->lines;
        /* top */
        for (j = plane->stride; j > 0; j--) {
            setBorder(p);
            p++;
        }
        /* bottom, from the end backwards */
        p = end;
        for (j = plane->stride; j > 0; j--) {
            p--;
            setBorder(p);
        }
        /* left */
        p = plane->border + plane->stride;
        for (j = plane->lines - 2; j > 0; j--) {
            setBorder(p);
            p += plane->stride;
        }
        /* right */
        p = plane->border + plane->stride * 2 - 1;
        for (j = plane->lines - 2; j > 0; j--) {
            setBorder(p);
            p += plane->stride;
        }
    }
}

void HVQM4DecodeIpic(SeqObj *obj, FrameHead *head, u8 *dst) {
    SeqWork *ctx = obj->work;
    u32 hdr = (u32) head + 0x48; /* an I picture has one stream less */
    PlaneDesc *planes;
    s32 i;

    ctx->dcShift = head->dcShift;
    SETUP(0, typeReaders[0]);
    SETUP(1, runReaders[0]);
    SETUP(2, typeReaders[1]);
    SETUP(3, runReaders[1]);
    SETUP(4, dcValues[0]);
    SETUP(5, scales[0]);
    SETUP(6, fixed[0]);
    SETUP(7, dcValues[1]);
    SETUP(8, scales[1]);
    SETUP(9, fixed[1]);
    SETUP(10, dcValues[2]);
    SETUP(11, scales[2]);
    SETUP(12, fixed[2]);
    SETUP(13, dcRuns[0]);
    SETUP(14, dcRuns[1]);
    SETUP(15, dcRuns[2]);
    BitReader_ReadTree(&ctx->typeReaders[0], 0, 0);
    BitReader_ReadTree(&ctx->runReaders[0], 0, 0);
    BitReader_ReadTree(&ctx->dcValues[0], 1, head->dcScale);
    BitReader_ReadTree(&ctx->scales[0], 0, 2);
    ctx->dcMax = 0x7F << head->dcScale;
    ctx->dcMin = -0x80 << head->dcScale;
    Ipic_BasisNumDec(ctx);
    IpicDcvDec(ctx);
    MakeNest(ctx, head->u.intra.nestX, head->u.intra.nestY);
    planes = ctx->planes;
    for (i = 0; i < 3; i++) {
        IpicPlaneDec(ctx, i, dst);
        dst += planes[i].size;
    }
}

void HVQM4DecodePpic(SeqObj *obj, FrameHead *head, s32 dst, s32 past) {
    HVQM4DecodeBpic(obj, head, dst, past, dst);
}

void HVQM4DecodeBpic(SeqObj *obj, FrameHead *head, s32 dst, s32 past, s32 future) {
    SeqWork *ctx = obj->work;
    u32 hdr = (u32) head + sizeof(FrameHead);
    ctx->dcShift = head->dcShift;
    ctx->dcScale = head->dcScale;
    ctx->mvBitsX[0] = head->u.mvBits[0];
    ctx->mvBitsY[0] = head->u.mvBits[1];
    ctx->mvBitsX[1] = head->u.mvBits[2];
    ctx->mvBitsY[1] = head->u.mvBits[3];
    SETUP(0, typeReaders[0]);
    SETUP(1, runReaders[0]);
    SETUP(2, typeReaders[1]);
    SETUP(3, runReaders[1]);
    SETUP(4, dcValues[0]);
    SETUP(5, scales[0]);
    SETUP(6, fixed[0]);
    SETUP(7, dcValues[1]);
    SETUP(8, scales[1]);
    SETUP(9, fixed[1]);
    SETUP(10, dcValues[2]);
    SETUP(11, scales[2]);
    SETUP(12, fixed[2]);
    SETUP(13, vectorX);
    SETUP(14, vectorY);
    SETUP(15, refReader);
    SETUP(16, procReader);
    BitReader_ReadTree(&ctx->typeReaders[0], 0, 0);
    BitReader_ReadTree(&ctx->runReaders[0], 0, 0);
    BitReader_ReadTree(&ctx->dcValues[0], 1, head->dcScale);
    BitReader_ReadTree(&ctx->scales[0], 0, 2);
    BitReader_ReadTree(&ctx->vectorX, 1, 0);
    BitReader_ReadTree(&ctx->refReader, 0, 0);
    ctx->dcMax = 0x7f << head->dcScale;
    ctx->dcMin = -0x80 << head->dcScale;
    BpicPlaneDec(obj, dst, past, future);
}
