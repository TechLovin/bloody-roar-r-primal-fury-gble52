/* 0x800A3C58-0x800B083C. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

typedef struct { u32 count; void *ent[1]; } SprGroup;
typedef struct { u8 pad0[0xC]; s32 w; s32 h; } SprFrame;
typedef struct { f32 u0, v0, u1, v1, u2, v2, u3, v3; } SprUV;
typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 unk6;
    u8 unk7;
    s16 x;
    s16 y;
    s16 z;
    u16 id;
    s16 w;
    s16 h;
    u32 color;
    SprUV *uv;
    u8 unk1C;
    u8 idx;
    u8 unk1E;
    u8 unk1F;
    f32 scale;
    f32 rx;
    f32 ry;
    f32 rz;
} SprObj;

#define FIFO_S16 (*(volatile s16 *)0xCC008000)

#define FIFO_U32 (*(volatile u32 *)0xCC008000)

#define FIFO_F32 (*(volatile f32 *)0xCC008000)

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

typedef struct EffNode { struct EffNode *next; u16 flags; u8 active; u8 hi; f32 pos[3]; u32 *dataA; f32 *dataB; f32 f1C; f32 f20; u8 b24; u16 h26; s32 w28; } EffNode;

typedef struct EffIdTable { u16 cap; u16 count; u32 *vals; u16 *ids; } EffIdTable;
typedef struct EffQueue { void *head[8]; void *tail[8]; } EffQueue;
typedef struct EffHeap { u8 *base; u8 *cur; s32 used; s32 count; } EffHeap;

/* 0x80196940: this file's .data, addressed from one pooled base */
typedef struct TextGlyph { s8 pos[4][2]; u32 color; u8 uv[4][2]; } TextGlyph;
TextGlyph textGlyph = {
    { { 0, 0 }, { 0x10, 0 }, { 0x10, 0x10 }, { 0, 0x10 } },
    0xFFFFFFFF,
    { { 0, 0 }, { 0x80, 0 }, { 0x80, 0x80 }, { 0, 0x80 } },
};
/* GUESS: left and right margin per width class, two fonts */
f32 textMargins[2][14][2] = {
    { { 0.0f, 1.0f }, { 0.166f, 0.792f }, { 0.166f, 0.875f }, { 0.166f, 0.958f }, { 0.208f, 0.792f },
      { 0.208f, 0.875f }, { 0.25f, 0.708f }, { 0.25f, 0.792f }, { 0.25f, 0.833f }, { 0.25f, 0.875f },
      { 0.291f, 0.708f }, { 0.291f, 0.75f }, { 0.333f, 0.708f }, { 0.333f, 0.792f } },
    { { 0.0f, 1.0f }, { 0.166f, 0.625f }, { 0.166f, 0.708f }, { 0.166f, 0.792f }, { 0.208f, 0.792f },
      { 0.208f, 0.667f }, { 0.25f, 0.458f }, { 0.25f, 0.542f }, { 0.25f, 0.583f }, { 0.25f, 0.625f },
      { 0.291f, 0.417f }, { 0.291f, 0.458f }, { 0.333f, 0.375f }, { 0.333f, 0.458f } },
};
/* width class << 8 | cell, from ' ' on */
u16 textCharMap[96] = {
    0x0000, 0x0D01, 0x0402, 0x0003, 0x0204, 0x0005, 0x0006, 0x0A07, 0x0B08, 0x0B09, 0x000A, 0x000B,
    0x0A0C, 0x000D, 0x0A0E, 0x000F, 0x0010, 0x0511, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017,
    0x0018, 0x0019, 0x0A1A, 0x0A1B, 0x091C, 0x001D, 0x091E, 0x001F, 0x0020, 0x0021, 0x0022, 0x0023,
    0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0D29, 0x012A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
    0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x073B,
    0x003C, 0x073D, 0x003E, 0x003F, 0x0B40, 0x0241, 0x0242, 0x0243, 0x0244, 0x0245, 0x0746, 0x0247,
    0x0248, 0x0C49, 0x064A, 0x024B, 0x0C4C, 0x034D, 0x024E, 0x024F, 0x0250, 0x0251, 0x0852, 0x0253,
    0x0254, 0x0255, 0x0256, 0x0357, 0x0258, 0x0259, 0x025A, 0x045B, 0x0C5C, 0x045D, 0x005E, 0x0C5F,
};
s32 lbl_80196AF4[4] = { 0, 0, 0, 0 };
void *textCameras[4] = { 0, 0, 0, 0 };
s32 spriteVtxDesc[4][6] = {
    { 9, 1, 0, 3, 0x05000000, 0 },
    { 0xB, 1, 1, 5, 0, 0 },
    { 0xD, 1, 1, 4, 0, 0 },
    { 0xFF, 2, 0, 4, 0, 0 },
};

/* 0x801AEEC0: this file's .bss, addressed from one pooled base */
static EffIdTable sEffIdTable;
static EffQueue sEffQueue;
typedef struct EffGlyphWidth { f32 left; f32 right; } EffGlyphWidth;
typedef struct EffFonts {
    u32 tex[2];
    u8 cell[2][4]; /* cell width, cell height, cells per row, one texture per glyph */
    EffGlyphWidth *widths[2];
} EffFonts;
static EffFonts sEffFonts;
static EffHeap sEffHeap;

typedef struct EffSprite { void *next; u16 flags; u8 active; u8 hi; f32 pos[3]; f32 size[2]; s32 color; f32 *uv; u16 h24; u16 h26; s32 w28; f32 scale; } EffSprite;

typedef struct EffList { u32 flags; EffNode *head0; EffNode *tail0; EffNode *head1; EffNode *tail1; } EffList;
typedef struct { s16 r, g, b, a; } T8_800A;
typedef struct { u8 r, g, b, a; } T4_800A;
void GXSetTevColorS10(int, T8_800A);
void GXSetTevKColor(int, T4_800A);

extern void PSMTXConcat(void *, void *, void *);
typedef struct { s32 a; s32 b; } fn_800A561C_S;
typedef struct S800B0598 {
    s32 a;
    s32 b;
    u32 flags;
    f32 w;
    f32 y;
    f32 f30;
    f32 f34;
    s32 i38;
    struct Glyph *i3C;
    s32 i40;
    s32 i44;
    u8 *cur;
    s8 c4C;
    s8 c4D;
    s8 c4E;
    s8 c4F;
    u8 c50;
    u8 c51;
    u8 c52;
    u8 c53;
} S800B0598;

static inline void initTextCtxFont(S800B0598 *ctx, s8 sx, s8 sy, u32 flags, u8 font) {
    ctx->a = 0;
    ctx->b = 0;
    ctx->flags = flags;
    ctx->w = ctx->y = ctx->f30 = ctx->f34 = 0.0f;
    ctx->i38 = 0;
    ctx->i3C = 0;
    ctx->i40 = 0;
    ctx->i44 = 0;
    ctx->cur = 0;
    ctx->c4C = sx;
    ctx->c4D = sy;
    ctx->c4E = 0;
    ctx->c4F = font;
}

extern f32 cos(f32);
extern f32 sin(f32);
extern f64 __frsqrte(f64);

static inline f32 sqrtf_800A4460(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

typedef struct Obj800AB8D0 {
    u32 pad0;
    u16 flags;
    u8 active;
    u8 unk7;
    f32 *v8;
    u32 *vC;
    u16 count;
} Obj800AB8D0;
typedef struct Pool800AB8D0 {
    u8 pad[0x64];
    u32 start;
    u32 cur;
    u32 used;
} Pool800AB8D0;
typedef struct Q800AB8D0 {
    u32 flags;
    Obj800AB8D0 *head;
    Obj800AB8D0 *tail;
    Obj800AB8D0 *shead;
    Obj800AB8D0 *stail;
} Q800AB8D0;
static inline void *EffHeapTake(u32 size) {
    u8 *base = sEffHeap.base;
    u8 *cur = sEffHeap.cur;
    u8 *end = cur + size;
    if ((u32)(end - base) > 0x40000) {
        return NULL;
    }
    sEffHeap.cur = end;
    sEffHeap.used = sEffHeap.cur - sEffHeap.base;
    return cur;
}

static inline void EffQuatCopy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static inline void EffVecCopy(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline void Q800AB8D0_append(Obj800AB8D0 *o) {
    extern Q800AB8D0 *lbl_801FF70C;
    if (lbl_801FF70C != NULL && o != NULL) {
        if (lbl_801FF70C->flags & 1) {
            if (lbl_801FF70C->shead != NULL) {
                *(Obj800AB8D0 **)lbl_801FF70C->stail = o;
                lbl_801FF70C->stail = o;
            } else {
                lbl_801FF70C->stail = o;
                lbl_801FF70C->shead = o;
            }
        } else if (lbl_801FF70C->head != NULL) {
            *(Obj800AB8D0 **)lbl_801FF70C->tail = o;
            lbl_801FF70C->tail = o;
        } else {
            lbl_801FF70C->tail = o;
            lbl_801FF70C->head = o;
        }
    }
}

extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern void textPutNumber(s32, s32);
extern void spriteCurSetColor(s32);
extern void PSMTXConcat(void *, void *, void *);
typedef struct Pool800A5C { u8 pad[0xC]; u8 *head[8]; u8 **tail[8]; u8 pad4C[0x18]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800A5C;
typedef struct Ent800A5C { void *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800A5C;

void rotToAxis(f32 *out, f32 *in);
typedef union { s8 s8; u8 u8; u16 u16; s16 s16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;
extern f32 lbl_8020114C;

static inline void GXPosition2s16_(s16 x, s16 y) {
    GXWGFifoF.s16 = x;
    GXWGFifoF.s16 = y;
}

static inline void GXPosition3f32_(f32 x, f32 y, f32 z) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
    GXWGFifoF.f32 = z;
}

#define W8_(v) (*(volatile u8 *)0xCC008000 = (v))

void GXBegin(u32, u32, u16);
void GXSetLineWidth(u32, u32);
typedef struct Unk800A5 { u8 pad0[4]; u16 flags; u8 pad6[0x17]; s8 unk1D; s8 unk1E; s8 unk1F; } Unk800A5;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct S800A58DC { u16 unk0; s16 unk2; void *unk4; void *unk8; f32 unkC; f32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; s32 unk38; s32 unk3C; s32 unk40; s32 unk44; s32 unk48; } S800A58DC;
typedef struct IdTable800A { u16 cap; u16 count; u32 *vals; u16 *ids; } IdTable800A;

static inline u32 IdTable800A_find(IdTable800A *t, u16 id) {
    u16 *p;
    u32 ret = 0;
    u32 i;
    if (id != 0) {
        p = t->ids;
        for (i = 0; i < t->count; p++, i++) {
            if (id == *p) {
                ret = t->vals[i];
                break;
            }
        }
    }
    return ret;
}

extern f32 *lbl_801FF46C;

static inline f32 sinDeg(s32 deg) {
    return lbl_801FF46C[(((s32)(182.04445f * deg) + 2) >> 2) & 0x3FFF];
}

static inline f32 cosDeg(s32 deg) {
    return lbl_801FF46C[((((s32)(182.04445f * deg) + 2) >> 2) + 0x1000) & 0x3FFF];
}

#define SIN_DEG(deg) (lbl_801FF46C[(((s32)(182.04445f * (deg)) + 2) >> 2) & 0x3FFF])
#define COS_DEG(deg) (lbl_801FF46C[((((s32)(182.04445f * (deg)) + 2) >> 2) + 0x1000) & 0x3FFF])

static inline void projectPoint(void *mtx, f32 x, f32 y, f32 z, f32 *sx, f32 *sy, f32 *sz) {
    void GXGetProjectionv(void *);
    void GXGetViewportv(void *);
    void GXProject(f32, f32, f32, void *, void *, void *, f32 *, f32 *, f32 *);
    f32 pm[16];
    f32 vp[16];
    GXGetProjectionv(pm);
    GXGetViewportv(vp);
    GXProject(x, y, z, mtx, pm, vp, sx, sy, sz);
}

static inline void GXColor1u32_(const u32 clr) {
    GXWGFifoF.u32 = clr;
}

static inline void GXPosition2s8_(const s8 x, const s8 y) {
    GXWGFifoF.s8 = x;
    GXWGFifoF.s8 = y;
}

static inline void GXTexCoord2s8_(const s8 s, const s8 t) {
    GXWGFifoF.s8 = s;
    GXWGFifoF.s8 = t;
}

typedef struct S8Vec2 {
    s8 x;
    s8 y;
} S8Vec2;

typedef struct U8Vec2 {
    u8 x;
    u8 y;
} U8Vec2;

typedef struct Glyph {
    S8Vec2 pos[4];
    u32 color;
    U8Vec2 uv[4];
} Glyph;

static inline void GXTexCoord2u8_(const u8 s, const u8 t) {
    GXWGFifoF.u8 = s;
    GXWGFifoF.u8 = t;
}

static inline void drawGlyph(Glyph *glyph, S8Vec2 *uv) {
    int i;
    u32 color;
    for (i = 0; i < 4; i++) {
        GXPosition2s8_(glyph->pos[i].x, glyph->pos[i].y);
        color = glyph->color;
        GXColor1u32_(color);
        GXTexCoord2s8_(uv[i].x, uv[i].y);
    }
}

static inline void drawQuad(S8Vec2 *pos, u32 *color, U8Vec2 *uv) {
    int i;
    for (i = 0; i < 4; i++) {
        GXPosition2s8_(pos[i].x, pos[i].y);
        GXColor1u32_(*color);
        GXTexCoord2u8_(uv[i].x, uv[i].y);
    }
}

static inline void GXTexCoord2f32_(f32 s, f32 t) {
    GXWGFifoF.f32 = s;
    GXWGFifoF.f32 = t;
}

static inline void setVtxDescList(s32 *list) {
    void GXSetCullMode(s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
    void GXSetArray(s32, s32, u8);
    s32 *desc;
    if (list != NULL) {
        GXSetCullMode(0);
        GXClearVtxDesc();
        desc = list;
        while (desc[0] != 0xFF) {
            GXSetVtxDesc(desc[0], desc[1]);
            GXSetVtxAttrFmt(0, desc[0], desc[2], desc[3], *(u8 *)(desc + 4));
            if (desc[1] != 1) {
                GXSetArray(desc[0], desc[5], *(u16 *)((u8 *)desc + 0x12));
            }
            desc += 6;
        }
    }
}

static inline void EffListAppend(void *arg0) {
    extern EffList *lbl_801FF70C;
    EffNode *node = arg0;
    if (lbl_801FF70C != NULL && node != NULL) {
        if (lbl_801FF70C->flags & 1) {
            if (lbl_801FF70C->head1 != NULL) {
                lbl_801FF70C->tail1->next = node;
                lbl_801FF70C->tail1 = node;
            } else {
                lbl_801FF70C->tail1 = node;
                lbl_801FF70C->head1 = node;
            }
        } else {
            if (lbl_801FF70C->head0 != NULL) {
                lbl_801FF70C->tail0->next = node;
                lbl_801FF70C->tail0 = node;
            } else {
                lbl_801FF70C->tail0 = node;
                lbl_801FF70C->head0 = node;
            }
        }
    }
}

static inline s32 effUsesSecondList(void) {
    extern EffList *lbl_801FF70C;
    return lbl_801FF70C != NULL ? (lbl_801FF70C->flags & 1) : 0;
}

static inline void effLineSetup(u8 prev) {
    void texLoad(s32, s32, s32, s32, s32);
    if (prev != 1 && prev != 2 && prev != 6) {
        texLoad(0, 0, 0, 0, 0);
    }
}

static inline void effLineBegin(u8 *node, void *mtx, u8 prev) {
    void GXLoadPosMtxImm(void *, s32);
    effLineSetup(prev);
    GXLoadPosMtxImm(mtx, 0);
    GXSetLineWidth(node[7], 5);
}

typedef struct EffMesh { struct EffMesh *next; u16 flags; u8 active; u8 hi; f32 *pos; u32 *colors; f32 *uv; u16 count; u16 h16; s32 w18; f32 *rot; f32 *scale; } EffMesh;


static inline void effPutColor(u32 **colors, u16 flags) {
    if (!(flags & 0x100)) {
        GXColor1u32_(*(*colors)++);
    } else {
        GXColor1u32_((u32)*colors);
    }
}

typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct UnkObj800A6 { u8 pad[0x14]; u32 color; } UnkObj800A6;
/* a text object: its state and the command buffer it is written to */
typedef S800B0598 SndBuf711;

static inline u8 *SndBuf711_storeBytes(u8 *q, u32 v, s32 size) {
    s32 i;
    for (i = size - 1; i >= 0; i--) {
        q[i] = v & 0xFF;
        v >>= 8;
    }
    return q + size;
}

static inline void SndBuf711_putHalf(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    s32 i;
    for (i = 1; i >= 0; i--) {
        q[i] = v & 0xFF;
        v >>= 8;
    }
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put16be(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    s32 i;
    for (i = 1; i >= 0; i--) {
        q[i] = v & 0xFF;
        v >>= 8;
    }
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put16(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    q = SndBuf711_storeBytes(q, v, 2);
    (*pb)->cur = q;
}

static inline void SndBuf711_put32(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    u32 rest = v;
    s32 i;
    for (i = 3; i >= 0; i--) {
        q[i] = rest & 0xFF;
        rest >>= 8;
    }
    (*pb)->cur = q + 4;
}

static inline void SndBuf711_put32At(SndBuf711 **pb, u8 *q, u32 v) {
    q = SndBuf711_storeBytes(q, v, 4);
    (*pb)->cur = q;
}

static inline void SndBuf711_putWord(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    s32 i;
    for (i = 3; i >= 0; i--) {
        q[i] = v;
        v >>= 8;
    }
    (*pb)->cur = q + 4;
}

static inline u8 *SndBuf711_putString(SndBuf711 **pb, const char *str) {
    extern int strlen(const char *);
    extern void strcpy(void *, const char *);
    u32 len = strlen(str);
    u8 *dst;
    *(*pb)->cur++ = 0x9D;
    dst = (*pb)->cur;
    strcpy(dst, str);
    (*pb)->cur += len + 1;
    return dst;
}

typedef SndBuf711 SndObj;
typedef struct SndSub68D8 { u8 p0[2]; u8 b2; u8 p3; u8 b4; u8 b5; u8 p6; u8 b7; s32 w8; } SndSub68D8;
typedef struct SndO68D8 { void *unk0; s32 unk4; s32 unk8; f32 unkC; f32 unk10; f32 unk14; f32 unk18; s32 unk1C; SndSub68D8 *unk20; void *unk24; void *unk28; void *unk2C; u8 unk30; u8 unk31; u8 unk32; u8 unk33; u8 unk34; u8 unk35; u8 unk36; u8 unk37; } SndO68D8;
void textSetFont(u8);
void textRomSetFlags(s32 arg0);
void romFontLoad(s32 arg0);
void spriteBegin(s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern s32 texIdSet(s32, s32);
extern f32 *lbl_801FF46C;
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
typedef struct { f32 x, y, z; } Vec3_;
extern u8 lbl_801A8D78[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void PSMTXCopy(void *, void *);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern u8 lbl_801FAEA0[];
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRun(void *arg0);
extern void heapFree(void *, s32);
extern void PSMTXCopy(void *dst, void *src);
extern void fogOn(void);
extern void fogOff(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fogOn(void);
void fogOff(void);
void PSMTXIdentity(void *);
s32 txgLoad(s32 arg0, s32 arg1);
extern void fadeSetFlags(s16);
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
void PSVECScale(void *, void *, f32);
void HSD_CObjSetupViewingMtx(void *);
extern void *HSD_CObjGetViewingMtxPtr();
extern u8 lbl_8020000B;
extern void strcpy(void *, u32 *);
extern s32 txgLoad(s32, s32);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetColor(s32 arg0);
void spriteCurSetScale(f32 farg0);
void spriteCurSetRotZ(f32 farg0);
void dbgDrawAxes(void *, void *, f32);
extern s32 *taskCreate(s32, void *, s32);
void drawInit(s32 arg0, s32 arg1) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern char lbl_801AEEC0[];
    extern void objListClear(void);
    extern s32 heapAlloc(void *, s32);
    extern void texIdTableInit(void *, s32);
    extern void texInitColors(void *);
    extern void spriteListReset(void);
    extern void primReset(void);
    extern void textInit(void);
    extern s32 drawCamCreate(s32);
    extern void drawCamSetFlags(s32, s32, s32);
    extern void drawCamSetPos(s32, s32, s32, s32);
    extern void textCreate(s32);
    extern void primInit(s32);
    extern s32 txgLoad(void *, s32);
    extern void textDefineFont(s32, s32, s32, void *);
    extern void texIdAdd(s32, s32);
    extern void drawScreenCopy(s32);
    extern s32 *taskCreate(s32, void *, s32);
    extern void fadeTask(void);
    extern void taskRun(void);
    extern void romFontLoad(s32);
    char *h = lbl_801AEEC0;
    char *b = lbl_80196940;
    s32 *p;
    s32 i;
    s32 t;
    objListClear();
    t = heapAlloc(lbl_801A8760, 0x40000);
    *(s32 *)(h + 0x68) = t;
    *(s32 *)(h + 0x64) = t;
    *(s32 *)(h + 0x6C) = 0;
    *(s32 *)(h + 0x70) = 0;
    texIdTableInit(h, arg0);
    texInitColors(h + 0x4C);
    spriteListReset();
    primReset();
    textInit();
    i = 0;
    p = (s32 *)(b + 0x1C4);
    do {
        *p = drawCamCreate(i + 1);
        switch (i) {
        case 1:
            drawCamSetFlags(*p, i + 1, 1);
            drawCamSetPos(*p, i + 1, 0x140, 0);
            break;
        case 2:
            drawCamSetFlags(*p, i + 1, 1);
            drawCamSetPos(*p, i + 1, 0, 0xF0);
            break;
        case 3:
            drawCamSetFlags(*p, i + 1, 1);
            drawCamSetPos(*p, i + 1, 0x140, 0xF0);
            break;
        }
        i++;
        p++;
    } while (i < 4);
    textCreate(0x3000);
    primInit(1);
    if (!(arg1 & 0xF)) {
        s32 u = txgLoad(b + 0x2F4, 0x800);
        textDefineFont(0, u, 0x100800, b + 0x14);
        texIdAdd(u, 0x8000);
    }
    drawScreenCopy(4);
    {
        s32 *q = taskCreate(0x13, fadeTask, 0x50);
        *q = 0;
    }
    taskRun();
    if (arg1 & 0x30) {
        if (arg1 & 0x10) {
            romFontLoad(0);
            return;
        }
        romFontLoad(1);
    }
}

void drawFrameReset(void) {
    extern s32 lbl_801AEEC0[];
    extern s32 lbl_80196AF4[];
    extern s32 lbl_801FF708;
    extern void spriteClearLayers(void);
    extern void textReset(void);
    extern void primClear(void);
    lbl_801AEEC0[0x1A] = lbl_801AEEC0[0x19];
    lbl_801AEEC0[0x1B] = 0;
    lbl_801AEEC0[0x1C] = 0;
    spriteClearLayers();
    textReset();
    lbl_801FF708 = 0;
    primClear();
    lbl_80196AF4[3] = 0;
}

extern void *drawScreenCopy(s32);
extern s32 romFontFree(void);
extern void texIdTableFree(u8 *);
extern void spriteListReset(void);
extern void primReset(void);
extern void textExit(void);
extern s32 gobjFreeByClass(s32);
extern void fadeRun(void);
void drawExit(void) {
    extern s32 lbl_80196940[];
    s32 *b = lbl_80196940;
    s32 i;
    if (sEffHeap.base != NULL) {
        heapFree(lbl_801A8760, (s32)sEffHeap.base);
    }
    sEffHeap.base = sEffHeap.cur = NULL;
    sEffHeap.used = 0;
    sEffHeap.count = 0;
    texIdTableFree((u8 *)&sEffIdTable);
    spriteListReset();
    primReset();
    textExit();
    gobjFreeByClass(0xB000);
    gobjFreeByClass(0x4000);
    for (i = 0; i < 4; i++) {
        b[0x71 + i] = 0;
    }
    drawScreenCopy(0xE);
    fadeSetFlags(2);
    fadeRun();
    romFontFree();
}

extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetArray(s32, s32, u8);
void drawSetVtxDesc(s32 *p) {
    if (p != NULL) {
        GXSetCullMode(0);
        GXClearVtxDesc();
        while (p[0] != 0xFF) {
            GXSetVtxDesc(p[0], p[1]);
            GXSetVtxAttrFmt(0, p[0], p[2], p[3], *(u8 *)(p + 4));
            if (p[1] != 1) {
                GXSetArray(p[0], p[5], (u8)*(u16 *)((u8 *)p + 0x12));
            }
            p += 6;
        }
    }
}

static inline void GXSetTexCoordGen_(int dst, int func, int src, u32 mtx) {
    void GXSetTexCoordGen2(int, int, int, int, int, int);
    GXSetTexCoordGen2(dst, func, src, mtx, 0, 0x7D);
}

void texSetTevYuv(void) {
    void GXSetNumTexGens(int);
    void GXInvalidateTexAll(void);
    void GXSetTevColorIn(int, int, int, int, int);
    void GXSetTevAlphaIn(int, int, int, int, int);
    void GXSetTevColorOp(int, int, int, int, int, int);
    void GXSetTevAlphaOp(int, int, int, int, int, int);
    void GXSetTevKColorSel(int, int);
    void GXSetTevKAlphaSel(int, int);
    void GXSetTevSwapMode(int, int, int);
    void GXSetTevSwapModeTable(int, int, int, int, int);
    void GXSetTevOrder(int, int, int, int);
    void GXSetNumTevStages(int);
    extern s32 lbl_801FF700;

    GXSetTexCoordGen_(0, 1, 4, 0x3C);
    GXSetTexCoordGen_(1, 1, 4, 0x3C);
    GXSetNumTexGens(2);
    GXInvalidateTexAll();
    GXSetNumTevStages(5);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevColorIn(0, 0xF, 8, 0xE, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 1);
    GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevSwapMode(0, 0, 1);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevColorIn(1, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(1, 0, 0, 1, 0, 0);
    GXSetTevAlphaIn(1, 7, 4, 6, 0);
    GXSetTevAlphaOp(1, 0, 0, 1, 0, 0);
    GXSetTevKColorSel(1, 0xD);
    GXSetTevKAlphaSel(1, 0x1D);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevOrder(2, 0, 0, 0xFF);
    GXSetTevColorIn(2, 0xF, 8, 0xE, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 7, 4, 6, 0);
    GXSetTevAlphaOp(2, 1, 0, 0, 1, 0);
    GXSetTevKColorSel(2, 0xE);
    GXSetTevKAlphaSel(2, 0x1E);
    GXSetTevSwapMode(2, 0, 2);
    GXSetTevOrder(3, 0xFF, 0xFF, 0xFF);
    GXSetTevColorIn(3, 0, 1, 0xE, 0xF);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 7);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevKColorSel(3, 0xF);
    GXSetTevOrder(4, 0xFF, 0xFF, 4);
    GXSetTevColorIn(4, 0xF, 0, 0xA, 0xF);
    GXSetTevColorOp(4, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(4, 7, 5, 6, 7);
    GXSetTevAlphaOp(4, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(4, 0, 0);
    GXSetTevColorS10(1, (T8_800A){ -111, 0, -138, 68 });
    GXSetTevKColor(0, (T4_800A){ 0x66, 0, 0xFF, 0x32 });
    GXSetTevKColor(1, (T4_800A){ 0x94, 0, 0x94, 0x94 });
    GXSetTevKColor(2, (T4_800A){ 0xCB, 0, 0x05, 0xCF });
    GXSetTevKColor(3, (T4_800A){ 0, 0xFF, 0, 0 });
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 3, 3, 3);
    GXSetTevSwapModeTable(2, 0, 0, 3, 0);
    lbl_801FF700 |= 0x20;
}

extern u8 lbl_801AEF60[];
extern f32 lbl_80201140, lbl_80201144, lbl_80201148, lbl_8020114C, lbl_80201160, lbl_80201164, lbl_80201168, lbl_8020116C;
extern f64 lbl_80201150, lbl_80201158;
void texMakeRipple(u8 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 y, x;
    for (y = 0; y < 60; y++) {
        for (x = 0; x < 64; x++) {
            f32 fx, fy, dist, inv, s;
            u8 *p;
            if (arg0 <= 2) {
                fx = x / 64.0f - 0.5f;
                fy = y / 60.0f - 0.5f;
            } else {
                fx = x / 64.0f * cos(farg3);
                fy = y / 60.0f * sin(farg3);
            }
            if (0.0f != fx || 0.0f != fy) {
                f32 len = sqrtf_800A4460(fx * fx + fy * fy);
                inv = 1.0f / len;
                fx *= inv;
                fy *= inv;
                dist = len;
            } else {
                dist = inv = 0.0f;
            }
            if (arg0 == 2) {
                dist = 0.1f * inv;
            }
            s = sin(dist * farg1 + farg0);
            p = &lbl_801AEF60[(((y >> 2) << 8) | (((y & 3) << 2) | (((x >> 2) << 4) | (x & 3)))) * 2];
            p[0] = (s8)(128.0f + 127.0f * (farg2 * (fx * s)));
            p[1] = (s8)(128.0f + 127.0f * (farg2 * (fy * s)));
        }
    }
    DCFlushRange(lbl_801AEF60, 0x1E00);
}

void texSetIndirect(s32 arg0) {
    extern char lbl_801AEEC0[];
    extern char lbl_80196940[];
    extern u8 lbl_801A8D78[];
    extern s32 lbl_801FF700;
    extern f32 lbl_801FF72C;
    extern u32 lbl_801FF730;
    extern f32 lbl_80201178, lbl_8020117C;
    extern void texMakeRipple(s32, f32, f32, f32, f32);
    extern void GXSetIndTexMtx(s32, f32 (*)[3], s8);
    extern void GXSetIndTexCoordScale(s32, s32, s32);
    extern void GXSetIndTexOrder(s32, s32, s32);
    extern void GXSetNumIndStages(s32);
    extern void GXSetTevIndWarp(s32, s32, s32, s32, s32);
    extern void PSMTXTrans(void *, f32, f32, f32);
    extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    extern void GXSetNumTexGens(s32);
    extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
    extern void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void GXLoadTexObj(void *, s32);
    extern void GXLoadTexMtxImm(void *, s32, s32);
    f32 m[3][4];
    f32 ind[2][3];
    f32 tmp[3][4];
    char *b = lbl_80196940;
    char *a = lbl_801AEEC0;
    f32 *p;

    GXInitTexObj(a + 0x74, (s32)(a + 0xA0), 0x40, 0x3C, 3, 0, 0, 0);
    GXInitTexObjLOD(a + 0x74, 1, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
    GXLoadTexObj(a + 0x74, 1);
    p = (f32 *)(b + 0x384);
    texMakeRipple((s32) *(f32 *)(b + 0x348), lbl_801FF72C, *(f32 *)(b + 0x370), *p, *(f32 *)(b + 0x3AC));
    GXSetNumIndStages(1);
    GXSetIndTexOrder(0, 0, 1);
    GXSetIndTexCoordScale(0, 3, 3);
    GXSetTevIndWarp(0, 0, 1, 0, 2);
    PSMTXIdentity(m);
    ind[0][0] = m[0][0];
    ind[0][1] = m[0][1];
    ind[0][2] = m[0][2];
    ind[1][0] = m[1][0];
    ind[1][1] = m[1][1];
    ind[1][2] = m[1][2];
    GXSetIndTexMtx(2, ind, 1);
    GXSetTexCoordGen2(0, 0, 4, 0x1E, 0, 0x7D);
    GXSetNumTexGens(2);
    if (arg0 != 0) {
        PSMTXIdentity(m);
        PSMTXTrans(tmp, -0.096f, 0.0f, 0.0f);
        PSMTXConcat(tmp, m, m);
    } else {
        PSMTXIdentity(m);
    }
    GXLoadTexMtxImm(m, 0x1E, 0);
    lbl_801FF72C -= 0.06f;
    if ((*(u32 *)(lbl_801A8D78 + 0x34) >> 2) & 1) {
        if (lbl_801FF730 & 1) {
            *p = *p + *(f32 *)(b + 0x390);
            if (lbl_8020114C != *(f32 *)(b + 0x38C) && *p > *(f32 *)(b + 0x38C)) {
                *p = *(f32 *)(b + 0x38C);
                lbl_801FF730 &= ~1;
            }
        } else {
            *p = *p - *(f32 *)(b + 0x390);
            if (lbl_8020114C != *(f32 *)(b + 0x388) && *p < *(f32 *)(b + 0x388)) {
                *p = *(f32 *)(b + 0x388);
                lbl_801FF730 |= 1;
            }
        }
    }
    lbl_801FF700 |= 0x40;
}

void texLoad(u32 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    typedef struct O { u32 n; s32 type; u32 f8; u32 c; u32 d; u16 cnt; u16 pad; s32 tbl[1]; } O;
    extern void texSetTevYuv(void);
    extern void texSetIndirect(s32);
    extern s32 drawScreenCopy(s32);
    extern void texSetTevMode(s32);
    extern s32 movieGetFrame(void);
    extern u16 movieGetWidth(void);
    extern u16 movieGetHeight(void);
    extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    extern void GXSetNumTexGens(s32);
    extern void GXInitTexObj(void *, s32, u16, u16, s32, s32, s32, s32);
    extern void GXInitTexObjCI(void *, s32, u16, u16, s32, s32, s32, s32, s32);
    extern void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void GXLoadTexObj(void *, s32);
    extern void GXInitTlutObj(void *, s32, s32, u16);
    extern void GXLoadTlut(void *, s32);
    extern void GXInvalidateTexAll(void);
    extern void GXSetTevDirect(s32);
    extern void GXSetTevSwapMode(s32, s32, s32);
    extern void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
    extern void GXSetTevOrder(s32, s32, s32, s32);
    extern void GXSetNumTevStages(s32);
    extern void __assert(void *, s32, void *);
    extern s16 lbl_80196D00[8];
    extern u8 lbl_801FECE0, lbl_801FECE8;
    extern u32 lbl_801FF700;
    extern f32 lbl_8020114C;
    u8 sp64[0xC];
    u8 sp44[0x20];
    u8 sp24[0x20];
    u32 *p0 = (u32 *)arg0;
    O *obj;
    s32 f1, f2, i;
    s32 w;
    u16 b, c;
    if (lbl_801FF700 & 0x20) {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapMode(0, 0, 0);
        lbl_801FF700 &= ~0x20;
    }
    if (lbl_801FF700 & 0x40) {
        GXSetTevDirect(0);
        lbl_801FF700 &= ~0x40;
    }
    if (p0 != NULL) {
        if (p0[0] <= arg2) {
            arg2 = 0;
        }
        obj = *(O **)((u8 *)p0 + arg2 * 4 + 4);
        if (obj->n <= arg3) {
            arg3 = arg3 % obj->n;
        }
        if (obj->cnt != 0) {
            if (obj->cnt <= arg4) {
                arg4 = arg4 % obj->cnt;
            }
        } else if (arg1 & 0x20) {
            arg4 = 0;
        }
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
        f2 = 0;
        f1 = 0;
        if (!(arg1 & 0x10)) {
            for (i = 0; i < 8; i++) {
                if (obj->c == lbl_80196D00[i]) {
                    f1 = 1;
                    break;
                }
            }
            for (i = 0; i < 8; i++) {
                if (obj->d == lbl_80196D00[i]) {
                    f2 = 1;
                    break;
                }
            }
        }
        switch (obj->type) {
        case 8:
        case 9:
            w = (s32)&obj->tbl[obj->n];
            {
                u32 fl = ((u32)obj->type == 8) ? 0x10 : 0x100;
                if (arg1 & 0x20) {
                    GXInitTlutObj(sp64, ((s32 *)w)[arg4 + arg3 * (obj->cnt + 1)], obj->f8, (u16)fl);
                } else {
                    GXInitTlutObj(sp64, ((s32 *)w)[arg4], obj->f8, (u16)fl);
                }
            }
            GXLoadTlut(sp64, 0);
            GXInitTexObjCI(sp44, obj->tbl[arg3], (u16)obj->c, (u16)obj->d, obj->type, f1, f2, 0, 0);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
            GXInitTexObj(sp44, obj->tbl[arg3], (u16)obj->c, (u16)obj->d, obj->type, f1, f2, 0);
            break;
        default:
            __assert(&lbl_801FECE0, 0x2D6, &lbl_801FECE8);
            break;
        }
        if (arg1 & 0x40) {
            GXInitTexObjLOD(sp44, 0, 0, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
        } else {
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
        }
        GXLoadTexObj(sp44, 0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        texSetTevMode(arg1);
        return;
    }
    if ((arg1 & 0xF0) != 0) {
        switch (arg1 & 0xF0) {
        case 0x10:
            GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
            GXSetNumTexGens(1);
            GXInvalidateTexAll();
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            texSetTevMode(arg1);
            GXInitTexObj(sp44, drawScreenCopy(0xB), 0x280, 0x1E0, 4, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            return;
        case 0x20:
            GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
            GXSetNumTexGens(1);
            GXInvalidateTexAll();
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            texSetTevMode(arg1);
            GXInitTexObj(sp44, drawScreenCopy(0xC), 0x280, 0x1E0, 0, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            return;
        case 0x30:
            GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
            GXSetNumTexGens(1);
            GXInvalidateTexAll();
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            texSetTevMode(arg1);
            GXInitTexObj(sp44, movieGetFrame(), movieGetWidth(), movieGetHeight(), 6, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            texSetIndirect(1);
            return;
        case 0x40:
            texSetTevYuv();
            GXInitTexObj(sp44, movieGetFrame(), movieGetWidth(), movieGetHeight(), 6, 0, 0, 0);
            GXInitTexObj(sp44, movieGetFrame(), movieGetWidth(), movieGetHeight(), 1, 0, 0, 0);
            GXInitTexObjLOD(sp44, 0, 0, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 1);
            c = (u16)((s32)movieGetHeight() / 2);
            b = (u16)((s32)movieGetWidth() / 2);
            GXInitTexObj(sp24, movieGetFrame() + movieGetWidth() * movieGetHeight(), b, c, 3, 0, 0, 0);
            GXInitTexObjLOD(sp24, 0, 0, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp24, 0);
            return;
        }
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        texSetTevMode(0xF);
    }
}

s32 texIdFind(u16 arg0);
s32 texIdGetTexture(u16 arg0, u32 arg1) {
    u32 *p = (u32 *)texIdFind(arg0);
    if (p != NULL) {
        if (*p <= arg1) {
            arg1 = 0;
        }
        return p[arg1 + 1];
    }
    return 0;
}

extern void *lbl_801FF734;
extern void *lbl_801FF738;
extern void *GXGetTexBufferSize();
extern void GXSetTexCopySrc();
extern void GXSetTexCopyDst();
extern void GXCopyTex();
extern void GXPixModeSync();
/* Allocates a 640x480 texture buffer of the given format. */
static inline void allocTexTo(void **tex, s32 format) {
    s32 size = (s32)GXGetTexBufferSize(0x280, 0x1E0, format, 0, 0);
    *tex = (void *)heapAlloc(lbl_801A8760, size);
}

/* Copies the EFB to a 640x480 texture. */
static inline void copyScreenTex(void **tex, s32 format) {
    if (*tex != 0) {
        GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
        GXSetTexCopyDst(0x280, 0x1E0, format, 0);
        GXCopyTex(*tex, 0);
    }
}

static inline void freeScreenTex(void **tex) {
    if (*tex != 0) {
        heapFree(lbl_801A8760, (s32)*tex);
        *tex = 0;
    }
}

void *drawScreenCopy(s32 arg0) {
    void *ret = 0;
    switch (arg0) {
    case 0:
    case 4:
        allocTexTo(&lbl_801FF734, 4);
        allocTexTo(&lbl_801FF738, 0);
        break;
    case 6:
    case 7:
        copyScreenTex(&lbl_801FF734, 4);
        ret = lbl_801FF734;
        break;
    case 8:
        copyScreenTex(&lbl_801FF738, 0);
        ret = lbl_801FF738;
        break;
    case 9:
        GXPixModeSync();
        break;
    case 10:
    case 11:
        ret = lbl_801FF734;
        break;
    case 12:
        ret = lbl_801FF738;
        break;
    case 14:
    case 15:
        freeScreenTex(&lbl_801FF734);
        freeScreenTex(&lbl_801FF738);
        break;
    }
    return ret;
}

void texSetTevMode(s32 arg0) {
    extern u32 lbl_801FF700;
    extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
    extern void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    extern void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    extern void GXSetTevOp(s32, s32);
    u32 v;
    if ((lbl_801FF700 & 0x10) && (lbl_801FF700 & 0xF) == (arg0 & 0xF)) {
        return;
    }
    v = arg0 & 0xF;
    lbl_801FF700 = (lbl_801FF700 & ~0xF);
    lbl_801FF700 |= v | 0x10;
    switch (v) {
    default:
        GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 1:
        GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
        GXSetTevColorOp(0, 1, 0, 0, 0, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 4:
        GXSetTevColorIn(0, 0xA, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 5:
        GXSetTevColorIn(0, 0xA, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 1, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 8:
        GXSetTevColorIn(0, 0xF, 0xD, 8, 0xF);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 0xF:
        GXSetTevOp(0, 4);
        break;
    }
}

void drawSetRenderMode(u32 arg, s32 arg1) {
    void GXSetChanAmbColor(int, T4_800A);
    void GXSetChanMatColor(int, T4_800A);
    M2C_UNK GXSetNumChans(M2C_UNK);
    M2C_UNK GXSetChanCtrl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetAlphaCompare(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetColorUpdate(M2C_UNK);
    M2C_UNK GXSetAlphaUpdate(M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZCompLoc(M2C_UNK);
    extern s32 lbl_801FF700;
    static const T4_800A lbl_80201180 = { 0x80, 0x80, 0x80, 0x40 };
    static const T4_800A lbl_80201184 = { 0xFF, 0xFF, 0xFF, 0xFF };
    u8 arg0;
    s32 temp_r30;
    T4_800A mat;

    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    arg0 = arg;
    switch ((arg >> 4U) & 0xF) {
    default:
        GXSetBlendMode(0, 1, 1, 0xF);
        break;
    case 1:
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    case 2:
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    case 3:
        GXSetBlendMode(1, 4, 3, 0xF);
        break;
    case 4:
        GXSetBlendMode(2, 1, 1, 0xB);
        break;
    case 5:
        GXSetBlendMode(3, 1, 1, 0xF);
        break;
    }
    temp_r30 = arg0 & 2;
    if (temp_r30 != 0) {
        if (arg0 & 1) {
            GXSetZMode(1, 7, 0);
        } else {
            GXSetZMode(1, 3, 0);
        }
    } else if (arg0 & 1) {
        GXSetZMode(1, 7, 1);
    } else {
        GXSetZMode(1, 3, 1);
    }
    if ((temp_r30 == 0) && ((arg0 & 0x10) || (arg0 & 0x20) || (arg0 & 0x30))) {
        GXSetZCompLoc(0);
        GXSetAlphaCompare(4, 0, 0, 4, 0);
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
    }
    GXSetNumChans(1);
    mat = lbl_80201184;
    GXSetChanAmbColor(4, lbl_80201180);
    GXSetChanMatColor(4, mat);
    if (arg0 & 4) {
        GXSetChanCtrl(4, 0, 0, 1, 0, 2, 2);
    } else if (arg0 & 8) {
        GXSetChanCtrl(4, 1, 0, 0, 1, 2, 2);
    } else {
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    }
    switch (arg1) {
    case 1:
        lbl_801FF700 |= 0x80;
        return;
    case -1:
        lbl_801FF700 &= 0xFFFFFF7F;
        /* fallthrough */
    case 0:
        return;
    }
}

void texIdTableInit(S800A58DC *p, u16 n) {
    s32 pad[4];
    p->unk0 = n;
    p->unk2 = 0;
    p->unk4 = (void *)heapAlloc(lbl_801A8760, n << 2);
    p->unk8 = (void *)heapAlloc(lbl_801A8760, n << 1);
    p->unk2C = 0;
    *(s32 *)&p->unkC = 0;
    p->unk30 = 0;
    *(s32 *)&p->unk10 = 0;
    p->unk34 = 0;
    p->unk14 = 0;
    p->unk38 = 0;
    p->unk18 = 0;
    p->unk3C = 0;
    p->unk1C = 0;
    p->unk40 = 0;
    p->unk20 = 0;
    p->unk44 = 0;
    p->unk24 = 0;
    p->unk48 = 0;
    p->unk28 = 0;
}

void texIdTableFree(u8 *p) {
    extern char lbl_801A8760[];
    extern void heapFree(void *, s32);
    heapFree(lbl_801A8760, *(s32 *)(p + 4));
    heapFree(lbl_801A8760, *(s32 *)(p + 8));
    *(u16 *)(p + 0) = 0;
    *(u16 *)(p + 2) = 0;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 8) = 0;
}

void texInitColors(u8 *p) {
    *(s32 *)(p + 0) = 0;
    *(u8 *)(p + 9) = 0x80;
    *(u8 *)(p + 8) = 0x80;
    *(s32 *)(p + 0x10) = 0;
    *(s32 *)(p + 4) = 0;
    *(u8 *)(p + 0xD) = 0x80;
    *(u8 *)(p + 0xC) = 0x80;
    *(s32 *)(p + 0x14) = 0;
}

s32 texIdAdd(u32 arg0, u16 arg1) {
    u32 i;
    if (arg0 != 0 && arg1 != 0) {
        if (sEffIdTable.count < sEffIdTable.cap) {
            for (i = 0; i < sEffIdTable.count; i++) {
                if (arg1 == sEffIdTable.ids[i]) return 2;
            }
            sEffIdTable.vals[i] = arg0;
            sEffIdTable.ids[i] = arg1;
            sEffIdTable.count++;
            return 0;
        }
        return 1;
    }
    return -1;
}

s32 texIdSet(s32 arg0, s32 arg1) {
    u32 i;
    if ((u32)arg0 != 0 && (u16)arg1 != 0) {
        for (i = 0; i < sEffIdTable.count; i++) {
            if ((u16)arg1 == sEffIdTable.ids[i]) break;
        }
        if (i == sEffIdTable.count) {
            if (sEffIdTable.count >= sEffIdTable.cap) return 1;
            sEffIdTable.ids[i] = arg1;
            sEffIdTable.count++;
        }
        sEffIdTable.vals[i] = arg0;
        return 0;
    }
    return -1;
}

s32 texIdFind(u16 arg0) {
    extern IdTable800A lbl_801AEEC0;
    s32 ret = 0;
    u16 *p;
    u32 i;
    IdTable800A *t = &lbl_801AEEC0;
    if (arg0 != 0) {
        p = t->ids;
        for (i = 0; i < t->count; p++, i++) {
            if (arg0 == *p) {
                ret = t->vals[i];
                break;
            }
        }
    }
    return ret;
}

void *frameHeapAlloc(u32 size, u32 counted) {
    void *p;
    if ((u32)(sEffHeap.cur + size - sEffHeap.base) > 0x40000) {
        p = NULL;
    } else {
        p = sEffHeap.cur;
        sEffHeap.cur += size;
        sEffHeap.used = sEffHeap.cur - sEffHeap.base;
        if (counted != 0) {
            sEffHeap.count++;
        }
    }
    return p;
}

void fn_800A5C18(void) {

}

u8 *spriteAlloc(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    Ent800A5C *e;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (arg0 > 7) {
        arg0 = 7;
    }
    if (sEffQueue.tail[arg0] != NULL) {
        ((Ent800A5C *)sEffQueue.tail[arg0])->next = e = frameHeapAlloc(0x30, 1);
    } else {
        sEffQueue.head[arg0] = e = frameHeapAlloc(0x30, 1);
    }
    if (e != NULL) {
        sEffQueue.tail[arg0] = e;
        e->next = NULL;
        e->a = 0;
        e->b = 0;
        if (arg1 == 0) {
            e->c = 0;
            e->dC = 0;
            e->dA = 0;
            e->d8 = 0;
            e->dE = 0;
            e->d12 = 0;
            e->d10 = 0;
            e->d14 = -1;
            e->d18 = 0;
            e->d1F = 0;
            e->d1E = 0;
            e->d1D = 0;
            e->f20 = lbl_80201160;
            e->f2C = e->f28 = e->f24 = lbl_8020114C;
        }
    }
    return (u8 *)e;
}

void spriteClearLayer(u32 arg0) {
    extern s32 lbl_801AEEC0[];
    u32 i = arg0;
    s32 *p;
    if (i > 7) {
        i = 7;
    }
    p = lbl_801AEEC0 + i;
    p[11] = 0;
    p[3] = 0;
}

void spriteClearLayers(void) {
    extern s32 lbl_801AEEC0[];
    u32 i;
    for (i = 0; i < 8; i++) {
        u32 idx = i;
        if (idx > 7) {
            idx = 7;
        }
        idx = (u32)lbl_801AEEC0 + idx * 4;
        *(s32 *)(idx + 0x2C) = 0;
        *(s32 *)(idx + 0xC) = 0;
    }
}

void spriteBegin(s32 arg0, s32 arg1) {
    extern u8 *lbl_801FF704;
    lbl_801FF704 = spriteAlloc(arg1, 0);
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0;
    }
}

extern u8 *spriteAlloc(u32, u32);
void spriteBeginCentered(s16 arg0, s32 arg1) {
    extern u8 *lbl_801FF704;
    lbl_801FF704 = spriteAlloc(arg1, 0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

void spriteCurSetTex(s8 a, s8 b, s8 c) {
    extern Unk800A5 *lbl_801FF704;
    Unk800A5 *p = lbl_801FF704;
    if (p != NULL) {
        p->unk1D = a;
        p->unk1E = b;
        p->unk1F = c;
    }
}

void spriteCurSetFlags(s16 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags = a;
    }
}

void spriteCurFlagsAnd(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags &= a;
    }
}

void spriteCurFlagsOr(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags |= a;
    }
}

void spriteCurSetTexFlags(s8 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s8 *)((u8 *)lbl_801FF704 + 7) = arg0;
    }
}

void spriteCurSetPos(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 8) = arg0;
        *(s16 *)(p + 0xA) = arg1;
    }
}

void spriteCurSetZ(s16 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s16 *)((u8 *)lbl_801FF704 + 0xC) = arg0;
    }
}

void spriteCurSetSize(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 0x10) = arg0;
        *(s16 *)(p + 0x12) = arg1;
    }
}

void spriteCurSetColor(s32 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s32 *)((u8 *)lbl_801FF704 + 0x14) = arg0;
    }
}

void spriteCurSetRGB(u8 arg0, u8 arg1, u8 arg2) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (arg0 << 24) | (arg1 << 16) | (arg2 << 8) | (c & 0xFF);
    }
}

void spriteCurSetAlpha(u8 arg0) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (c & ~0xFF) | arg0;
    }
}

void spriteCurSetScale(f32 farg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)((u8 *)lbl_801FF704 + 0x20) = farg0;
    }
}

void spriteCurSetRotZ(f32 farg0) {
    extern u8 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x2C) = farg0;
    }
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 4) |= 0x800;
    }
}

void spriteCurSetRot(s32 arg0, f32 farg0) {
    extern u8 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 4) |= arg0;
    }
    if ((arg0 & 0x200) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x24) = farg0;
    }
    if ((arg0 & 0x400) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x28) = farg0;
    }
    if ((arg0 & 0x800) && lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x2C) = farg0;
    }
}

void spriteCurSetUV(f32 *arg0) {
    extern u8 *lbl_801FF704;
    void *frameHeapAlloc(s32, s32);
    u8 *p = lbl_801FF704;
    f32 pad[2];
    if (p != NULL) {
        if (*(u16 *)(p + 4) & 0x2000) {
            *(f32 **)(p + 0x18) = frameHeapAlloc(0x20, 0);
            if (*(f32 **)(p + 0x18) != NULL) {
                (*(f32 **)(p + 0x18))[0] = arg0[0];
                (*(f32 **)(p + 0x18))[1] = arg0[1];
                (*(f32 **)(p + 0x18))[2] = arg0[2];
                (*(f32 **)(p + 0x18))[3] = arg0[3];
                (*(f32 **)(p + 0x18))[4] = arg0[4];
                (*(f32 **)(p + 0x18))[5] = arg0[5];
                (*(f32 **)(p + 0x18))[6] = arg0[6];
                (*(f32 **)(p + 0x18))[7] = arg0[7];
            }
        } else {
            *(f32 **)(p + 0x18) = arg0;
        }
    }
}

void spriteCurClear(void) {
    extern s32 lbl_801FF704;
    lbl_801FF704 = 0;
}

void spriteDraw(void *arg0, u32 arg1) {
    extern IdTable800A lbl_801AEEC0;
    extern u32 lbl_801FF700;
    extern void drawSetRenderMode(u8, s32);
    extern void mtxSetTrans(void *, f32, f32, f32);
    extern void mtxCopyTrans(void *, void *);
    extern void PSMTXRotRad(void *, s32, f32);
    extern void PSMTXScale(void *, f32, f32, f32);
    extern f32 HSD_CObjGetFar(u32);
    SprObj *obj = (SprObj *)arg0;
    IdTable800A *t = &lbl_801AEEC0;
    f32 sp54[3][4];
    f32 sp24[3][4];
    SprGroup *grp;
    SprFrame *frm;
    s16 x, y;
    s16 w, h;
    f32 u0, v0, u1, v1, u2, v2, u3, v3;
    f32 z;

    if (obj == NULL || arg1 == 0 || obj->unk6 != 0) {
        return;
    }
    grp = (SprGroup *)IdTable800A_find(t, obj->id);
    if (grp != NULL) {
        u8 k = obj->idx;
        if (grp->count <= k) {
            x = 0;
        } else {
            x = k;
        }
        frm = *(SprFrame **)((u8 *)grp + x * 4 + 4);
    }
    if (obj->w == 0 && grp != NULL) {
        w = (s16)frm->w << 5;
    } else {
        w = obj->w << 5;
    }
    if (obj->h == 0 && grp != NULL) {
        h = (s16)frm->h << 5;
    } else {
        h = obj->h << 5;
    }
    if (obj->scale && w && h) {
        texLoad((u32)grp, obj->unk7, x, obj->unk1E, obj->unk1F);
        if ((u8)obj->flags != 0) {
            drawSetRenderMode((u8)obj->flags, -1);
        } else if (!(lbl_801FF700 & 0x80)) {
            drawSetRenderMode(0x16, 1);
        }
        PSMTXIdentity(sp24);
        PSMTXIdentity(sp54);
        if (obj->flags & 0xE00) {
            if ((obj->flags & 0x200) && obj->rx) {
                PSMTXRotRad(sp24, 'x', 0.017453292f * obj->rx);
                PSMTXConcat(sp54, sp24, sp54);
            }
            if ((obj->flags & 0x400) && obj->ry) {
                PSMTXRotRad(sp24, 'y', 0.017453292f * obj->ry);
                PSMTXConcat(sp54, sp24, sp54);
            }
            if ((obj->flags & 0x800) && obj->rz) {
                PSMTXRotRad(sp24, 'z', 0.017453292f * obj->rz);
                PSMTXConcat(sp54, sp24, sp54);
            }
        }
        if (obj->scale != 1.0f) {
            PSMTXScale(sp24, obj->scale, obj->scale, obj->scale);
            PSMTXConcat(sp54, sp24, sp54);
        }
        HSD_CObjGetViewingMtx(arg1, sp24);
        if (obj->flags & 0x4000) {
            z = HSD_CObjGetFar(arg1);
            z -= 128.0f;
            mtxSetTrans(sp54, obj->x, obj->y, -z + obj->z);
        } else {
            mtxSetTrans(sp54, obj->x, obj->y, obj->z);
        }
        PSMTXConcat(sp24, sp54, sp24);
        mtxCopyTrans(sp24, sp54);
        GXLoadPosMtxImm(sp54, 0);
        if (obj->flags & 0x100) {
            x = -(w / 2);
            y = -(h / 2);
            w = x + w;
            h = y + h;
        } else {
            y = 0;
            x = 0;
        }
        if ((obj->flags & 0x1000) && obj->uv != NULL) {
            u0 = obj->uv->u0; v0 = obj->uv->v0;
            u1 = obj->uv->u1; v1 = obj->uv->v1;
            u2 = obj->uv->u2; v2 = obj->uv->v2;
            u3 = obj->uv->u3; v3 = obj->uv->v3;
        } else {
            u0 = 0.0f; v0 = 0.0f;
            u1 = 1.0f; v1 = 0.0f;
            u2 = 1.0f; v2 = 1.0f;
            u3 = 0.0f; v3 = 1.0f;
        }
        GXBegin(0x80, 0, 4);
        GXPosition2s16_(x, y);
        GXColor1u32_(obj->color);
        GXTexCoord2f32_(u0, v0);
        GXPosition2s16_(w, y);
        GXColor1u32_(obj->color);
        GXTexCoord2f32_(u1, v1);
        GXPosition2s16_(w, h);
        GXColor1u32_(obj->color);
        GXTexCoord2f32_(u2, v2);
        GXPosition2s16_(x, h);
        GXColor1u32_(obj->color);
        GXTexCoord2f32_(u3, v3);
    }
}

void textInit(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void textExit(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void textPutEnd(void);
void textReset(void) {
    extern SndObj *lbl_801FF710;
    #define P ((S800A58DC *)lbl_801FF710)
    if (lbl_801FF710 != NULL) {
        P->unk2C = P->unk28;
        P->unkC = *(f32 *)&P->unk14;
        P->unk10 = *(f32 *)&P->unk18;
        P->unk1C = 0;
        textPutEnd();
    }
    #undef P
}

void textDefineFont(u8 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        u8 perRow;
        if (arg0 >= 2) {
            arg0 = 0;
        }
        perRow = arg2 >> 16;
        sEffFonts.tex[arg0] = arg1;
        sEffFonts.cell[arg0][0] = 0x80 / perRow;
        sEffFonts.cell[arg0][1] = 0x80 / (u8)(arg2 >> 8);
        sEffFonts.cell[arg0][2] = perRow;
        sEffFonts.cell[arg0][3] = arg2;
        sEffFonts.widths[arg0] = (EffGlyphWidth *)arg3;
    }
}

/* the text object being written or drawn */
extern S800B0598 *lbl_801FF710;

void textFlagsAnd(u32 arg0) {
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->flags & 0x30) {
            lbl_801FF710->flags &= arg0;
            if (!(lbl_801FF710->flags & 0x30)) {
                textSetFont(lbl_801FF710->c4F);
            }
        } else {
            lbl_801FF710->flags &= arg0;
        }
    }
}

void textFlagsOr(u32 arg0) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        lbl_801FF710->flags |= arg0;
    }
}

void textSetFont(u8 arg0) {
    extern s32 lbl_801FF728;
    if (lbl_801FF710 != NULL) {
        if (arg0 >= 2) {
            arg0 = 0;
        }
        lbl_801FF710->c4F = arg0;
        texLoad(sEffFonts.tex[arg0], 0x10, lbl_801FF710->c51, lbl_801FF710->c52, lbl_801FF710->c53);
        lbl_801FF728 = 0;
    }
}

void textObjInit(SndO68D8 *arg0, s32 arg1) {
    extern S800B0598 *lbl_801FF710;
    extern u8 lbl_80196940[], lbl_80196B74[];
    extern f32 lbl_8020114C;
    extern void *heapAlloc(void *, s32);
    extern void *memset(void *, int, u32);
    f32 z;
    lbl_801FF710 = (S800B0598 *)arg0;
    if (arg1 != 0) {
        arg0->unk0 = heapAlloc(lbl_801A8760, arg1);
        arg0->unk4 = arg1;
        arg0->unk28 = arg0->unk0;
        arg0->unk2C = arg0->unk28;
        memset(arg0->unk2C, 0, arg1);
    } else {
        arg0->unk2C = 0;
        arg0->unk28 = 0;
        arg0->unk0 = 0;
        arg0->unk4 = 0;
    }
    arg0->unk8 = 0;
    z = lbl_8020114C;
    arg0->unk18 = z;
    arg0->unk14 = z;
    arg0->unk10 = z;
    arg0->unkC = z;
    arg0->unk1C = 0;
    arg0->unk20 = (SndSub68D8 *)lbl_80196940;
    arg0->unk24 = lbl_80196B74;
    arg0->unk33 = 0;
    arg0->unk37 = 0;
    arg0->unk36 = 0;
    arg0->unk35 = 0;
#define TEXT ((SndO68D8 *)lbl_801FF710)
    if (lbl_801FF710 != NULL) {
        if (TEXT->unk20 != NULL) {
            TEXT->unk20->b4 = 0x10;
            TEXT->unk20->b2 = 0x10;
            TEXT->unk20->b7 = 0x10;
            TEXT->unk20->b5 = 0x10;
        }
        TEXT->unk30 = 0x10;
        TEXT->unk31 = 0x10;
        TEXT->unk32 = 0;
    }
    if (lbl_801FF710 != NULL) {
        if (TEXT->unk20 != NULL) {
            TEXT->unk20->w8 = -1;
        }
    }
#undef TEXT
}

void textObjFree(u32 *p) {
    extern S800B0598 *lbl_801FF710;
    lbl_801FF710 = NULL;
    if (*p != 0) {
        heapFree(lbl_801A8760, *p);
    }
    heapFree(lbl_801A8760, (s32)p);
}

s32 readBytesBE(u8 *arg0, u8 arg1) {
    s32 i;
    s32 r = 0;
    u8 n = arg1;
    if (n > 4) {
        n = 4;
    }
    for (i = 0; i < n; ) {
        if (i != 0) {
            r <<= 8;
        }
        r |= arg0[i];
        i++;
    }
    return r;
}

void textPutEnd(void) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur = 0;
        }
    }
}

void textPutStringPtr(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x81;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutString(const char *arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *str;

    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        str = SndBuf711_putString(&lbl_801FF710, arg0);
        *lbl_801FF710->cur++ = 0x81;
        SndBuf711_putWord(&lbl_801FF710, (u32)str);
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur = 0;
        }
    }
}

void textPutNumber(s32 arg0, s32 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u32 t;
    u32 n;
    s32 k;
    u32 w;
    u32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        *lbl_801FF710->cur++ = 0x82;
        t = arg0;
        n = 0;
        do {
            if (t != 0) {
                t /= 10;
            }
            n++;
        } while (t != 0);
        if ((w = arg1 & 0xF) != 0) {
            *lbl_801FF710->cur++ = w;
            for (i = 0; i != w; i++) {
                if (arg1 & 0x10) {
                    *lbl_801FF710->cur++ = 0x30;
                } else {
                    *lbl_801FF710->cur++ = 0x20;
                }
            }
            if (n > w) {
                n = w;
                if (arg1 & 0x20) {
                    arg0 = 999999999;
                }
            }
        } else {
            *lbl_801FF710->cur++ = n;
            lbl_801FF710->cur += n;
        }
        k = 1;
        for (i = 0; i != n; i++) {
            lbl_801FF710->cur[-k] = arg0 % 10 + 0x30;
            arg0 /= 10;
            k++;
        }
        *lbl_801FF710->cur++ = 0;
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
            if (lbl_801FF710->cur != NULL) {
                *lbl_801FF710->cur = 0;
            }
        }
    }
}

void textPutSizeDepth(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x83;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutSize(u8 arg0, u8 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x84;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutDepth(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x85;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFontDef(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x86;
            SndBuf711_putWord(&lbl_801FF710, arg1);
            *(u32 *)lbl_801FF710->cur = arg2;
            lbl_801FF710->cur += 4;
            SndBuf711_putWord(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutColor(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x87;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutRGB(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x88;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutAlpha(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x89;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFont(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8A;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFontTex(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x92;
            *lbl_801FF710->cur++ = arg0;
            *lbl_801FF710->cur++ = arg1;
            *lbl_801FF710->cur++ = arg2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutPos(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8B;
            SndBuf711_put16be(&lbl_801FF710, arg0);
            SndBuf711_put16be(&lbl_801FF710, arg1);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutX(s16 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    u32 v;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9E;
            v = arg0;
            q = lbl_801FF710->cur;
            for (i = 1; i >= 0; i--) {
                q[i] = v & 0xFF;
                v >>= 8;
            }
            lbl_801FF710->cur = q + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutMoveX(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8C;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutMoveY(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8D;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutRenderMode(u8 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8E;
            *lbl_801FF710->cur++ = arg0;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFlags(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x8F;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFlagsAnd(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x90;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutFlagsOr(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x91;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutCamViewport(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x93;
            SndBuf711_put16be(&lbl_801FF710, arg0);
            SndBuf711_put16be(&lbl_801FF710, arg1);
            SndBuf711_put16be(&lbl_801FF710, arg2);
            SndBuf711_put16be(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutCamPos(u32 arg0, s16 arg1, s16 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x94;
            SndBuf711_put32(&lbl_801FF710, arg0);
            SndBuf711_put16(&lbl_801FF710, arg1);
            SndBuf711_put16(&lbl_801FF710, arg2);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutCamFlags(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x95;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg1;
                arg1 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutCamFlagsOr(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x96;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg1;
                arg1 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutCamFlagsAnd(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    s32 i;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x97;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg0;
                arg0 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            q = lbl_801FF710->cur;
            for (i = 3; i >= 0; i--) {
                q[i] = arg1;
                arg1 >>= 8;
            }
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutViewport(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x98;
            SndBuf711_put16be(&lbl_801FF710, arg0);
            SndBuf711_put16be(&lbl_801FF710, arg1);
            SndBuf711_put16be(&lbl_801FF710, arg2);
            SndBuf711_put16be(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutScissor(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x99;
            if (arg0 < 0) arg0 = 0;
            if (arg2 < 0) arg2 = 0;
            SndBuf711_putHalf(&lbl_801FF710, arg0);
            SndBuf711_putHalf(&lbl_801FF710, arg1);
            SndBuf711_putHalf(&lbl_801FF710, arg2);
            SndBuf711_putHalf(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                if (lbl_801FF710->cur != NULL) {
                    *lbl_801FF710->cur = 0;
                }
            }
        }
    }
}

void textPutPushPos(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9A;
            SndBuf711_putHalf(&lbl_801FF710, arg0);
            SndBuf711_putHalf(&lbl_801FF710, arg1);
            lbl_801FF710->cur += 0x14;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                if (lbl_801FF710->cur != NULL) {
                    *lbl_801FF710->cur = 0;
                }
            }
        }
    }
}

void textPutPopPos(void) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9B;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void textPutSprite(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9C;
            SndBuf711_put16(&lbl_801FF710, arg0);
            SndBuf711_put16(&lbl_801FF710, arg1);
            SndBuf711_put16(&lbl_801FF710, arg2);
            q = lbl_801FF710->cur;
            SndBuf711_put32At(&lbl_801FF710, q, arg3);
            SndBuf711_put16(&lbl_801FF710, arg4);
            SndBuf711_put16(&lbl_801FF710, arg5);
            *lbl_801FF710->cur++ = arg6 >> 16;
            *lbl_801FF710->cur++ = arg6 >> 8;
            *lbl_801FF710->cur++ = arg6;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

static inline void textSetSize(u8 w, u8 h) {
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->i3C != NULL) {
            lbl_801FF710->i3C->pos[2].x = w;
            lbl_801FF710->i3C->pos[1].x = w;
            lbl_801FF710->i3C->pos[3].y = h;
            lbl_801FF710->i3C->pos[2].y = h;
        }
        lbl_801FF710->c4C = w;
        lbl_801FF710->c4D = h;
    }
}

static inline void textSetSizeDepth(u8 w, u8 h, u8 z) {
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->i3C != NULL) {
            lbl_801FF710->i3C->pos[2].x = w;
            lbl_801FF710->i3C->pos[1].x = w;
            lbl_801FF710->i3C->pos[3].y = h;
            lbl_801FF710->i3C->pos[2].y = h;
        }
        lbl_801FF710->c4C = w;
        lbl_801FF710->c4D = h;
        lbl_801FF710->c4E = z;
    }
}

static inline void textSetDepth(u8 z) {
    if (lbl_801FF710 != NULL) {
        lbl_801FF710->c4E = z;
    }
}

static inline void textSetColor(u32 color) {
    if (lbl_801FF710 != NULL && lbl_801FF710->i3C != NULL) {
        lbl_801FF710->i3C->color = color;
    }
}

static inline void glyphSetRGB(Glyph *glyph, u8 r, u8 g, u8 b) {
    if (glyph != NULL) {
        u32 *color = &glyph->color;
        *color = (r << 24) | (g << 16) | (b << 8) | (*color & 0xFF);
    }
}

static inline void glyphSetAlpha(Glyph *glyph, u8 a) {
    if (glyph != NULL) {
        u32 *color = &glyph->color;
        *color = (*color & ~0xFF) | a;
    }
}

static inline void textSetRGB(u8 r, u8 g, u8 b) {
    if (lbl_801FF710 != NULL) {
        glyphSetRGB(lbl_801FF710->i3C, r, g, b);
    }
}

static inline void textSetAlpha(u8 a) {
    if (lbl_801FF710 != NULL) {
        glyphSetAlpha(lbl_801FF710->i3C, a);
    }
}

static inline void textSetFlags(u32 flags) {
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->flags & 0x30) {
            lbl_801FF710->flags = flags;
            if (!(lbl_801FF710->flags & 0x30)) {
                textSetFont(lbl_801FF710->c4F);
            }
        } else {
            lbl_801FF710->flags = flags;
        }
    }
}

static inline void textSetTexArgs(u8 a, u8 b, u8 c) {
    if (lbl_801FF710 != NULL) {
        lbl_801FF710->c51 = a;
        lbl_801FF710->c52 = b;
        lbl_801FF710->c53 = c;
    }
}

static inline Ent800A5C *spriteInit(Ent800A5C *e) {
    e->next = NULL;
    e->b = 0;
    e->c = 0;
    e->dC = 0;
    e->d18 = 0;
    e->f20 = 1.0f;
    e->f2C = e->f28 = e->f24 = 0.0f;
    return e;
}

static inline void spriteSetId(Ent800A5C *e, u16 id) {
    if (e != NULL) {
        e->dE = id;
    }
}

static inline void spriteSetFlags(Ent800A5C *e, u16 flags) {
    if (e != NULL) {
        e->a = flags;
    }
}

static inline void spriteSetPos(Ent800A5C *e, s16 x, s16 y) {
    if (e != NULL) {
        e->d8 = x;
        e->dA = y;
    }
}

static inline void spriteSetColor(Ent800A5C *e, s32 color) {
    if (e != NULL) {
        e->d14 = color;
    }
}

static inline void spriteSetSize(Ent800A5C *e, s16 w, s16 h) {
    if (e != NULL) {
        e->d10 = w;
        e->d12 = h;
    }
}

static inline void spriteSetTexArgs(Ent800A5C *e, u8 a, u8 b, u8 c) {
    if (e != NULL) {
        e->d1D = a;
        e->d1E = b;
        e->d1F = c;
    }
}

void textDrawRomString(S800B0598 *ctx, u8 *s, s32 arg2);
void textDrawString(S800B0598 *ctx, u8 *str, s32 cobj);

/* run one command of a text object's buffer, returns the next one */
u8 *textRunCommand(SndO68D8 *ctx, u8 *str, u8 base, s32 cobj) {
    extern u32 lbl_801FF714;
    extern void fn_800AFCDC(void);
    extern s32 romFontFree(void);
    extern void drawCamSetFlags(void *, s32, s32);
    extern void drawCamFlagsOr(void *, s32, s32);
    extern void drawCamFlagsAnd(void *, s32, s32);
    extern void drawCamSetPos(void *, s32, s16, s16);
    extern void drawCamSetViewport(void *, s32, s32, s32, s32);
    extern void drawSetViewport(s16, s16, s16, s16);
    extern void drawSetScissor(s16, s16, s16, s16);
    u8 *p;

    if ((ctx->unk8 & 0x30) && !(lbl_801FF714 & 0x30)) {
        if (ctx->unk8 & 0x10) {
            romFontLoad(0);
        } else {
            romFontLoad(1);
        }
        fn_800AFCDC();
    }
    if ((ctx->unk8 & 0x80) && (lbl_801FF714 & 0x30)) {
        if (romFontFree() != 0) {
            ctx->unk8 &= ~0x80;
        } else {
            ctx->unk8 &= ~0xF0;
        }
    }

    switch (*str + base) {
    case 0:
        break;
    case 0x81:
        if (ctx->unk8 & 0x30) {
            textDrawRomString((S800B0598 *)ctx, (u8 *)readBytesBE(str + 1, 4), cobj);
        } else {
            textDrawString((S800B0598 *)ctx, (u8 *)readBytesBE(str + 1, 4), cobj);
        }
        str += 5;
        break;
    case 0x82:
        if (ctx->unk8 & 0x30) {
            textDrawRomString((S800B0598 *)ctx, str + 2, cobj);
        } else {
            textDrawString((S800B0598 *)ctx, str + 2, cobj);
        }
        str += str[1] + 3;
        break;
    case 0x83:
        textSetSizeDepth(str[1], str[2], str[3]);
        str += 4;
        break;
    case 0x84:
        textSetSize(str[1], str[2]);
        str += 3;
        break;
    case 0x85:
        textSetDepth(str[1]);
        str += 2;
        break;
    case 0x86:
        textDefineFont(str[1], readBytesBE(str + 2, 4), str[6], readBytesBE(str + 10, 4));
        str += 14;
        break;
    case 0x87:
        textSetColor(readBytesBE(str + 1, 4));
        str += 5;
        break;
    case 0x88:
        textSetRGB(str[1], str[2], str[3]);
        str += 4;
        break;
    case 0x89:
        textSetAlpha(str[1]);
        str += 2;
        break;
    case 0x8A:
        textSetFont(str[1]);
        str += 2;
        break;
    case 0x8B:
        ctx->unk14 = ctx->unkC = (s16)readBytesBE(str + 1, 2);
        ctx->unk18 = ctx->unk10 = (s16)readBytesBE(str + 3, 2);
        str += 5;
        break;
    case 0x8C:
        ctx->unkC += (s8)str[1];
        str += 2;
        break;
    case 0x8D:
        ctx->unk10 += (s8)str[1];
        str += 2;
        break;
    case 0x8E:
        drawSetRenderMode(str[1], -1);
        str += 2;
        break;
    case 0x8F:
        textSetFlags(readBytesBE(str + 1, 4));
        str += 5;
        break;
    case 0x90:
        textFlagsAnd(readBytesBE(str + 1, 4));
        str += 5;
        break;
    case 0x91:
        textFlagsOr(readBytesBE(str + 1, 4));
        str += 5;
        break;
    case 0x92:
        textSetTexArgs(str[1], str[2], str[3]);
        textSetFont(ctx->unk33);
        str += 4;
        break;
    case 0x93: {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (textCameras[i] != NULL) {
                s16 *view = *(s16 **)((u8 *)textCameras[i] + 0x2C);
                s32 left = readBytesBE(str + 1, 2);
                s32 right = readBytesBE(str + 3, 2);
                s32 top = readBytesBE(str + 5, 2);
                s32 bottom = readBytesBE(str + 7, 2);
                drawCamSetViewport(textCameras[i], view[4] + (s16)left, view[4] + (s16)right, view[5] + (s16)top,
                            view[5] + (s16)bottom);
            }
        }
        str += 9;
        break;
    }
    case 0x94: {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (textCameras[i] != NULL) {
                drawCamSetPos(textCameras[i], readBytesBE(str + 1, 4), readBytesBE(str + 5, 2), readBytesBE(str + 7, 2));
            }
        }
        str += 9;
        break;
    }
    case 0x95: {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (textCameras[i] != NULL) {
                drawCamSetFlags(textCameras[i], readBytesBE(str + 1, 4), readBytesBE(str + 5, 4));
            }
        }
        str += 9;
        break;
    }
    case 0x96: {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (textCameras[i] != NULL) {
                drawCamFlagsOr(textCameras[i], readBytesBE(str + 1, 4), readBytesBE(str + 5, 4));
            }
        }
        str += 9;
        break;
    }
    case 0x97: {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (textCameras[i] != NULL) {
                drawCamFlagsAnd(textCameras[i], readBytesBE(str + 1, 4), readBytesBE(str + 5, 4));
            }
        }
        str += 9;
        break;
    }
    case 0x98:
        drawSetViewport(readBytesBE(str + 1, 2), readBytesBE(str + 3, 2), readBytesBE(str + 5, 2), readBytesBE(str + 7, 2));
        str += 9;
        break;
    case 0x99:
        drawSetScissor(readBytesBE(str + 1, 2), readBytesBE(str + 3, 2), readBytesBE(str + 5, 2), readBytesBE(str + 7, 2));
        str += 9;
        break;
    case 0x9A:
        p = str + 5;
        SndBuf711_storeBytes(p + 16, ctx->unk1C, 4);
        ctx->unk1C = (s32)p;
        p = SndBuf711_storeBytes(p, *(u32 *)&ctx->unkC, 4);
        p = SndBuf711_storeBytes(p, *(u32 *)&ctx->unk10, 4);
        p = SndBuf711_storeBytes(p, *(u32 *)&ctx->unk14, 4);
        SndBuf711_storeBytes(p, *(u32 *)&ctx->unk18, 4);
        ctx->unk14 = ctx->unkC = (s16)readBytesBE(str + 1, 2);
        ctx->unk18 = ctx->unk10 = (s16)readBytesBE(str + 3, 2);
        str += 25;
        break;
    case 0x9B:
        p = (u8 *)ctx->unk1C;
        if (p != NULL) {
            s32 x0, y0, x1, y1;
            x0 = readBytesBE(p, 4);
            y0 = readBytesBE(p + 4, 4);
            x1 = readBytesBE(p + 8, 4);
            y1 = readBytesBE(p + 12, 4);
            ctx->unkC = *(f32 *)&x0;
            ctx->unk10 = *(f32 *)&y0;
            ctx->unk14 = *(f32 *)&x1;
            ctx->unk18 = *(f32 *)&y1;
            ctx->unk1C = readBytesBE(p + 16, 4);
        }
        str++;
        break;
    case 0x9C: {
        Ent800A5C *spr;
        p = frameHeapAlloc(sizeof(Ent800A5C), 1);
        spr = (Ent800A5C *)p;
        spr = spriteInit(spr);
        spriteSetId(spr, readBytesBE(str + 1, 2));
        spriteSetFlags(spr, 0);
        spriteSetPos(spr, readBytesBE(str + 3, 2), readBytesBE(str + 5, 2));
        spriteSetColor(spr, readBytesBE(str + 7, 4));
        spriteSetSize(spr, readBytesBE(str + 11, 2), readBytesBE(str + 13, 2));
        spriteSetTexArgs(spr, str[15], str[16], str[17]);
        setVtxDescList((s32 *)spriteVtxDesc);
        spriteDraw(spr, (u32)HSD_CObjGetCurrent());
        setVtxDescList(ctx->unk24);
        textSetFont(ctx->unk33);
        str += 18;
        break;
    }
    case 0x9D:
        str += strlen((char *)str + 1) + 2;
        break;
    case 0x9E:
        ctx->unkC = (s16)readBytesBE(str + 1, 2);
        str += 3;
        break;
    case 0x9F:
        ctx->unk10 = (s16)readBytesBE(str + 1, 2);
        str += 3;
        break;
    default:
        str++;
        break;
    }
    return str;
}

void textDrawString(S800B0598 *ctx, u8 *str, s32 cobj) {
    extern S800B0598 *lbl_801FF710;
    extern u16 lbl_80196A34[];
    extern f32 textMeasureString(u8 *, s8, s8, u32, u8, f32 *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void HSD_CObjGetViewingMtx(s32, void *);
    f32 m[3][4];
    f32 size[2];
    u8 first;
    u16 idx;
    s16 adv;
    Glyph *glyph;
    u8 c;

    HSD_CObjGetViewingMtx(cobj, m);
    first = 1;
    while ((c = *str) != 0) {
        if (c == 0xA5) {
            c = 0x7F;
        }
        if (c >= 0x80) {
            break;
        }
        if ((ctx->flags & 2) && first) {
            ctx->w = textMeasureString(str, ctx->c4C, ctx->c4D, ctx->flags, ctx->c4F, size);
            first = 0;
        }
        switch (c) {
        case 13:
        case 10:
            first = 1;
            ctx->w = ctx->f30;
            ctx->y += (f32)ctx->c4D;
            break;
        default:
            idx = lbl_80196A34[c - 0x20];
            if (c > 0x20) {
                if (lbl_801FF710 != NULL && lbl_801FF710->i3C != NULL) {
                    if (sEffFonts.cell[(u8)lbl_801FF710->c4F][3] != 0) {
                        lbl_801FF710->i3C->uv[0].x = lbl_801FF710->i3C->uv[3].x = 0;
                        lbl_801FF710->i3C->uv[0].y = lbl_801FF710->i3C->uv[1].y = 0;
                        lbl_801FF710->i3C->uv[1].x = lbl_801FF710->i3C->uv[2].x = 0x80;
                        lbl_801FF710->i3C->uv[2].y = lbl_801FF710->i3C->uv[3].y = 0x80;
                        texLoad(sEffFonts.tex[(u8)lbl_801FF710->c4F], 0x10, lbl_801FF710->c51, (u8)idx, lbl_801FF710->c53);
                    } else {
                        u8 col = (u8)idx % sEffFonts.cell[(u8)lbl_801FF710->c4F][2];
                        u8 row = (u8)idx / sEffFonts.cell[(u8)lbl_801FF710->c4F][2];
                        lbl_801FF710->i3C->uv[0].x = lbl_801FF710->i3C->uv[3].x = col * sEffFonts.cell[(u8)lbl_801FF710->c4F][0];
                        lbl_801FF710->i3C->uv[1].x = lbl_801FF710->i3C->uv[2].x = (col + 1) * sEffFonts.cell[(u8)lbl_801FF710->c4F][0];
                        lbl_801FF710->i3C->uv[0].y = lbl_801FF710->i3C->uv[1].y = row * sEffFonts.cell[(u8)lbl_801FF710->c4F][1];
                        lbl_801FF710->i3C->uv[2].y = lbl_801FF710->i3C->uv[3].y = (row + 1) * sEffFonts.cell[(u8)lbl_801FF710->c4F][1];
                    }
                }
                if ((ctx->flags & 1) && sEffFonts.widths[(u8)ctx->c4F] != NULL) {
                    ctx->w -= (f32)ctx->c4C * sEffFonts.widths[(u8)ctx->c4F][(idx >> 8) & 0xFF].left;
                }
                m[0][3] = ctx->w;
                m[1][3] = ctx->y;
                m[2][3] = (f32)ctx->c4E - 128.0f;
                GXLoadPosMtxImm(m, 0);
                glyph = ctx->i3C;
                GXBegin(0x80, 0, 4);
                drawQuad(glyph->pos, &glyph->color, glyph->uv);
            }
            if ((ctx->flags & 1) && sEffFonts.widths[(u8)ctx->c4F] != NULL) {
                ctx->w += (f32)ctx->c4C * sEffFonts.widths[(u8)ctx->c4F][(idx >> 8) & 0xFF].right;
            } else {
                ctx->w += (f32)ctx->c4C;
            }
            break;
        case 32:
            if (ctx->flags & 1) {
                adv = 0.5f * (f32)ctx->c4C;
                ctx->w += (f32)adv;
            } else {
                ctx->w += (f32)ctx->c4C;
            }
            break;
        }
        str++;
    }
}

f32 textMeasureString(u8 *str, s8 sx, s8 sy, u32 flags, u8 font, f32 *out) {
    typedef struct { f32 left; f32 right; } GlyphWidth;
    typedef struct { u32 tex[2]; u8 cell[2][4]; GlyphWidth *widths[2]; } FontTable;
    extern S800B0598 *lbl_801FF710;
    extern u16 lbl_80196A34[];
    extern FontTable lbl_801AEF0C;
    S800B0598 s;
    s32 more = 1;
    S800B0598 *saved = lbl_801FF710;
    S800B0598 *ctx = &s;
    f32 maxW;
    f32 maxH;
    u16 glyph;
    s16 adv;
    u8 c;

    maxW = maxH = 0.0f;
    initTextCtxFont(ctx, sx, sy, flags, font);
    lbl_801FF710 = ctx;
    while ((c = *str) != 0 && more != 0) {
        if (maxW < ctx->w) {
            maxW = ctx->w;
        }
        if (c == 0xA5) {
            c = 0x7F;
        }
        if (c >= 0x80) {
            break;
        }
        switch (c) {
        case 13:
        case 10:
            ctx->w = ctx->f30;
            ctx->y += (f32) ctx->c4D;
            if (maxH < ctx->y) {
                maxH = ctx->y;
            }
            more = 0;
            break;
        default:
            glyph = lbl_80196A34[c - 0x20];
            if (c > 0x20 && (ctx->flags & 1) && lbl_801AEF0C.widths[(u8) ctx->c4F] != NULL) {
                ctx->w -= (f32) ctx->c4C * lbl_801AEF0C.widths[(u8) ctx->c4F][(glyph >> 8) & 0xFF].left;
            }
            if ((ctx->flags & 1) && lbl_801AEF0C.widths[(u8) ctx->c4F] != NULL) {
                ctx->w += (f32) ctx->c4C * lbl_801AEF0C.widths[(u8) ctx->c4F][(glyph >> 8) & 0xFF].right;
            } else {
                ctx->w += (f32) ctx->c4C;
            }
            break;
        case 32:
            if (ctx->flags & 1) {
                adv = 0.5f * (f32) ctx->c4C;
                ctx->w += (f32) adv;
            } else {
                ctx->w += (f32) ctx->c4C;
            }
            break;
        }
        str++;
    }
    if (maxW < ctx->w) {
        maxW = ctx->w;
    }
    lbl_801FF710 = saved;
    out[0] = maxW;
    out[1] = maxH;
    return (640.0f - maxW) / 2.0f;
}

/* user data of a text GObj */
static inline SndO68D8 *getTextObj(char *gobj) {
    return *(SndO68D8 **)(gobj + 0x2C);
}

/* run a text object's command buffer */
static inline void drawTextObj(SndO68D8 *text) {
    u8 *str = text->unk28;
    if (str != NULL) {
        DCFlushRange(str, text->unk4);
        drawSetVtxDesc(text->unk24);
        GXSetCurrentMtx(0);
        textSetFont(text->unk33);
        drawSetRenderMode(0x16, -1);
        while (*str != 0) {
            str = textRunCommand(text, str, 0, (int)HSD_CObjGetCurrent());
        }
    }
}

void drawSpritesAndText(char *arg0, unsigned int arg1) {
    extern u8 lbl_80196940[];
    extern s32 lbl_801AEEC0[];
    extern u32 lbl_801FF700;
    u8 *base = lbl_80196940;
    SndO68D8 *obj;
    SprObj *spr;
    u32 i;

    if (arg1 == 2) {
        obj = getTextObj(arg0);
        setVtxDescList((s32 *)(base + 0x1D4));
        GXSetCurrentMtx(0);
        for (i = 0; i < 8; i++) {
            for (spr = (SprObj *)lbl_801AEEC0[i + 3]; spr != NULL; spr = *(SprObj **)spr) {
                spriteDraw(spr, (u32)HSD_CObjGetCurrent());
            }
            if (i == 2) {
                if (!(obj->unk8 & 4)) {
                    drawScreenCopy(6);
                    drawScreenCopy(8);
                    drawScreenCopy(9);
                }
            } else if (i == 4) {
                drawTextObj(getTextObj(arg0));
                setVtxDescList((s32 *)(base + 0x1D4));
            }
        }
        if (obj->unk8 & 4) {
            drawScreenCopy(7);
            drawScreenCopy(8);
            drawScreenCopy(9);
        }
        HSD_StateInvalidate(-1);
        lbl_801FF700 &= ~0x90;
        if (lbl_801FF700 & 0x20) {
            GXSetTevSwapModeTable(0, 0, 1, 2, 3);
            GXSetTevSwapMode(0, 0, 0);
            lbl_801FF700 &= ~0x20;
        }
        if (lbl_801FF700 & 0x40) {
            GXSetTevDirect(0);
            lbl_801FF700 &= ~0x40;
        }
    }
}

void textCreate(s32 arg0) {
    extern S800B0598 *lbl_801FF710;
    extern s32 GObj_Create(s32, s32, s32);
    extern void textObjInit(s32, s32);
    extern void GObj_InitUserData(s32, s32, void *, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void HSD_GObj_SetupProc(s32, void *, s32);
    extern void drawSpritesAndText(char *, unsigned int);
extern char fn_800B1104[];
    s32 b, a;
    if (lbl_801FF710 == 0) {
        a = GObj_Create(0xB000, 0x28, 0xFF);
        b = heapAlloc(lbl_801A8760, 0x38);
        textObjInit(b, arg0);
        GObj_InitUserData(a, 0xE3, (void *)textObjFree, b);
        GObj_SetupGXLink(a, (void *)drawSpritesAndText, 0x3C, 0xF7);
        HSD_GObj_SetupProc(a, (void *)fn_800B1104, 0);
    }
}

void drawCamSetFlags(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = arg2;
    }
}

void drawCamFlagsOr(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) | arg2);
    }
}

void drawCamFlagsAnd(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) & arg2);
    }
}

void drawCamSetPos(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s16 *, 8) = arg2;
        M2C_FIELD(temp_r3, s16 *, 0xA) = arg3;
    }
}

void drawCamSetViewport(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    extern void HSD_CObjSetScissor(s32, s16 *);
    extern void HSD_CObjSetViewport(s32, s16 *);
    s16 v[4];
    s32 pad[2];
    s32 p = *(s32 *)(arg0 + 0x28);
    v[0] = arg1;
    v[1] = arg2;
    v[2] = arg3;
    v[3] = arg4;
    HSD_CObjSetViewport(p, v);
    HSD_CObjSetScissor(p, v);
}

/* size of the embedded frame buffer relative to the screen */
static inline void getEfbScale(f32 *sx, f32 *sy) {
    extern u8 lbl_801FAEA0[];
    *sx = (f32)*(u16 *)(lbl_801FAEA0 + 4) / (f32)*(u16 *)(lbl_801FAEA0 + 0xE);
    *sy = (f32)*(u16 *)(lbl_801FAEA0 + 6) / (f32)*(u16 *)(lbl_801FAEA0 + 0x10);
}

/* screen edges to a scaled position and size */
static inline void scaleRect(f32 sx, f32 sy, s16 left, s16 right, s16 top, s16 bottom, f32 *x, f32 *y, f32 *w, f32 *h) {
    f32 l = left * sx;
    f32 t = top * sy;
    f32 r = right * sx;
    f32 b = bottom * sy;
    *x = l;
    *y = t;
    *w = r - l;
    *h = b - t;
}

void drawSetViewport(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u32 VIGetNextField(void);
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern u8 lbl_801FAEA0[];
    f32 y, x, w, h;
    f32 sx, sy;
    getEfbScale(&sx, &sy);
    scaleRect(sx, sy, arg0, arg1, arg2, arg3, &x, &y, &w, &h);
    if (lbl_801FAEA0[0x18] != 0) {
        GXSetViewportJitter(x, y, w, h, 0.0f, 1.0f, VIGetNextField());
    } else {
        GXSetViewport(x, y, w, h, 0.0f, 1.0f);
    }
}

extern void fn_800B1104(void);
extern s32 objListLoadCObj(char *, s32, s32);
void drawSetScissor(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern void GXSetScissor(s32, s32, s32, s32);
    extern void GXGetScissor(s32 *, s32 *, s32 *, s32 *);
    extern s32 __cvt_fp2unsigned(f32);
    extern u8 lbl_801FAEA0[];
    extern s32 lbl_801FF73C, lbl_801FF740, lbl_801FF744, lbl_801FF748;
    f32 sx, sy, y, x, w, h, w2, h2;
    s32 pad[2];
    if (arg1 == 0) {
        GXSetScissor(lbl_801FF73C, lbl_801FF740, lbl_801FF744, lbl_801FF748);
        return;
    }
    sx = (f32)*(u16 *)(lbl_801FAEA0 + 4) / (f32)*(u16 *)(lbl_801FAEA0 + 0xE);
    sy = (f32)*(u16 *)(lbl_801FAEA0 + 6) / (f32)*(u16 *)(lbl_801FAEA0 + 0x10);
    x = (f32)arg0 * sx;
    w = (f32)arg1 * sx;
    y = (f32)arg2 * sy;
    h = (f32)arg3 * sy;
    w2 = w - x;
    h2 = h - y;
    GXGetScissor(&lbl_801FF73C, &lbl_801FF740, &lbl_801FF744, &lbl_801FF748);
    GXSetScissor(__cvt_fp2unsigned(x), __cvt_fp2unsigned(y), __cvt_fp2unsigned(w2), __cvt_fp2unsigned(h2));
}

void drawCamFreeData(s32 arg0) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    heapFree(lbl_801A8760, arg0);
}

void drawCamRender(u8 *arg0) {
    extern s32 HSD_CObjSetCurrent(s32);
    extern void gobjRunGXLinks(void *, s32);
    extern void HSD_CObjEndCurrent();
    extern void primFlagsOr(s32);
    extern void primRender(void *);
    extern void primFlagsAnd(s32);
    s32 pad[2];
    if (!(**(u32 **)(arg0 + 0x2c) & 1) && HSD_CObjSetCurrent(*(s32 *)(arg0 + 0x28)) != 0) {
        gobjRunGXLinks(arg0, 7);
        HSD_CObjEndCurrent();
        primFlagsOr(1);
        primRender(arg0);
        primFlagsAnd(-2);
    }
}

s32 drawCamCreate(s32 arg0) {
    s32 a[5] = {0, 0, 0, 0x43000000, 0};
    s32 b[5] = {0, 0, 0, 0, 0};
    s32 c[16] = {0, 3, 0x280, 0x1E0, 0x280, 0x1E0, 0, 0, 0, 0, 0x3DCCCCCD, 0x47000000, 0, 0x43F00000, 0, 0x44200000};
    s32 *p;
    s32 *h = (s32 *)GObj_Create(0x4000, 0, 0);
    s32 r = objListLoadCObj((char *)c, (s32)a, (s32)b);
    gobjSetObj((s32)h, lbl_8020000B, r);
    p = (s32 *)heapAlloc(lbl_801A8760, 0xC);
    p[0] = 0;
    p[1] = arg0;
    ((s16 *)p)[5] = 0;
    ((s16 *)p)[4] = 0;
    GObj_InitUserData(h, 0xE0, drawCamFreeData, p);
    GObj_SetupGXLinkMax(h, drawCamRender, 0x12);
    h[9] = 0;
    h[8] = 0x10000000;
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    return (s32)h;
}

typedef struct Pool800AA { u8 pad[0x64]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800AA;
typedef struct Hdr800AA { u8 pad[0xC]; u8 *head; u8 **tail; } Hdr800AA;
typedef struct Ent800AA { u8 *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800AA;
void spriteListReset(void) {
    extern s32 lbl_801FF704;
    extern s32 lbl_801FF708;
    lbl_801FF704 = 0;
    lbl_801FF708 = 0;
}

void spriteListFree(s32 arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF708;
    extern void heapFree(void *, s32);
    lbl_801FF708 = 0;
    heapFree(lbl_801A8760, arg0);
}

u8 *spriteListAdd(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern Hdr800AA *lbl_801FF708;
    Ent800AA *e;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (lbl_801FF708->tail != NULL) {
        *lbl_801FF708->tail = (u8 *)(e = frameHeapAlloc(sizeof(Ent800AA), 1));
    } else {
        lbl_801FF708->head = (u8 *)(e = frameHeapAlloc(sizeof(Ent800AA), 1));
    }
    if (e != NULL) {
        lbl_801FF708->tail = (u8 **)e;
        e->next = NULL;
        e->a = 0;
        e->b = 0;
        if (arg0 == 0) {
            e->c = 0;
            e->dC = 0;
            e->dA = 0;
            e->d8 = 0;
            e->dE = 0;
            e->d12 = 0;
            e->d10 = 0;
            e->d14 = -1;
            e->d18 = 0;
            e->d1F = 0;
            e->d1E = 0;
            e->d1D = 0;
            e->f20 = 1.0f;
            e->f24 = 0.0f;
            e->f28 = 0.0f;
            e->f2C = 0.0f;
        }
    }
    return (u8 *)e;
}

void spriteListBegin(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *spriteListAdd();
    lbl_801FF704 = spriteListAdd(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0;
    }
}

void spriteListBeginCentered(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *spriteListAdd();
    lbl_801FF704 = spriteListAdd(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

static inline s32 makeProjectionMtx(u8 *p, void *mtx) {
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXPerspective(void *, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        C_MTXPerspective(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        C_MTXFrustum(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        C_MTXOrtho(mtx, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

s32 camSetupScaled(u8 *arg0) {
    extern s32 __cvt_fp2unsigned(f32);
    extern u32 VIGetNextField(void);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern u8 lbl_801FAEA0[];
    u8 *g = lbl_801FAEA0;
    f32 mtx[4][4];
    f32 sx, sy, top, left, w, right;

    if (arg0 == NULL) {
        return 0;
    }
    sx = (f32) * (u16 *)(g + 4) / (f32) * (u16 *)(g + 0xE);
    sy = (f32) * (u16 *)(g + 6) / (f32) * (u16 *)(g + 0x10);
    {
        f32 h, bottom;
        left = *(f32 *)(arg0 + 0xC) * sx;
        top = *(f32 *)(arg0 + 0x14) * sy;
        right = *(f32 *)(arg0 + 0x10) * sx;
        bottom = *(f32 *)(arg0 + 0x18) * sy;
        w = right - left;
        h = bottom - top;
        if (g[0x18] != 0) {
            GXSetViewportJitter(left, top, w, h, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(left, top, w, h, 0.0f, 1.0f);
        }
    }
    {
        f32 h, bottom;
        left = (f32) * (u16 *)(arg0 + 0x1C) * sx;
        top = (f32) * (u16 *)(arg0 + 0x20) * sy;
        right = (f32) * (u16 *)(arg0 + 0x1E) * sx;
        bottom = (f32) * (u16 *)(arg0 + 0x22) * sy;
        w = right - left;
        h = bottom - top;
        GXSetScissor(__cvt_fp2unsigned(left), __cvt_fp2unsigned(top), __cvt_fp2unsigned(w), __cvt_fp2unsigned(h));
    }
    GXSetProjection(mtx, makeProjectionMtx(arg0, mtx));
    HSD_CObjSetupViewingMtx(arg0);
    return 1;
}

void spriteListGXProc(void *arg0, u32 arg1) {
    typedef struct Ent { s32 a; s32 b; s32 c; s32 d; u8 e; u8 pad; u16 f; s32 g; } Ent;
    typedef struct Sub { s32 x0; s32 key; } Sub;
    typedef struct Obj { char pad[0x28]; s32 v28; Sub *sub; } Obj;
    typedef struct Cmd { s32 id; s32 flags; s32 key; s32 arg; } Cmd;
    typedef struct Blk { char pad[0x1C4]; Obj *objs[4]; Ent ents[1]; } Blk;
    extern void fogOn();
    extern void fogOff();
    extern void spriteDraw(s32, s32);
    extern void camSetupScaled(s32);
    extern void GXSetVtxDesc(s32, s32);
    extern void GXClearVtxDesc();
    extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
    extern void GXSetArray(s32, s32, u8);
    extern void GXSetCullMode(s32);
    extern void GXSetTevDirect(s32);
    extern void GXSetTevSwapMode(s32, s32, s32);
    extern void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
    extern void GXSetCurrentMtx(s32);
    extern void HSD_StateInvalidate(s32);
    extern int HSD_CObjGetCurrent();
    extern Blk lbl_80196940;
    extern s32 lbl_801FF700;
    extern s32 lbl_801FF74C;
    Blk *b = &lbl_80196940;
    Ent *e;
    s32 temp_r26;
    Obj **var_r29;
    s32 i;
    Cmd *c;
    Obj *o;
    Sub *s;
    u8 pad[0x18];

    c = *(Cmd **)((u8 *)arg0 + 0x2c);
    if (arg1 == (u32)c->key) {
        i = 0;
        var_r29 = b->objs;
        for (; i < 4; i++, var_r29++) {
            o = *var_r29;
            if (o != NULL) {
                s = o->sub;
                if (c->id == -1 || s->key == c->id) {
                fogOff();
                lbl_801FF74C = HSD_CObjGetCurrent();
                temp_r26 = (*var_r29)->v28;
                camSetupScaled(temp_r26);
                if (b->ents != NULL) {
                    GXSetCullMode(0);
                    GXClearVtxDesc();
                    e = b->ents;
                    while (e->a != 0xFF) {
                        GXSetVtxDesc(e->a, e->b);
                        GXSetVtxAttrFmt(0, e->a, e->c, e->d, e->e);
                        if (e->b != 1) {
                            GXSetArray(e->a, e->g, (u8)e->f);
                        }
                        e++;
                    }
                }
                GXSetCurrentMtx(0);
                spriteDraw(c->arg, temp_r26);
                HSD_StateInvalidate(-1);
                lbl_801FF700 &= ~0x90;
                if (lbl_801FF700 & 0x20) {
                    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
                    GXSetTevSwapMode(0, 0, 0);
                    lbl_801FF700 &= ~0x20;
                }
                if (lbl_801FF700 & 0x40) {
                    GXSetTevDirect(0);
                    lbl_801FF700 &= ~0x40;
                }
                fogOn();
                camSetupScaled(lbl_801FF74C);
                }
            }
        }
        c->flags |= 1;
    }
}

void spriteListProc(void *arg0) {
    extern void HSD_GObjFree(void *);
    s32 *q = *(s32 **)((u8 *)arg0 + 0x2C);
    if (q[1] & 1) {
        HSD_GObjFree(arg0);
    }
}

void spriteListCreate(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern u32 *lbl_801FF708;
    extern void spriteListFree();
    extern void spriteListGXProc();
    extern void GObj_InitUserData();
    extern void HSD_GObj_SetupProc();
    extern void HSD_GObjFree();
    s32 h;
    u32 *p;
    if (lbl_801FF708 == NULL && (h = GObj_Create(0xB000, 0x28, 0xFF)) != 0) {
        p = (u32 *)heapAlloc(lbl_801A8760, 0x14);
        if (p != NULL) {
            p[0] = arg3;
            p[1] = 0;
            if (arg2 != 0U) {
                p[2] = arg2;
            } else {
                p[2] = 0;
            }
            p[4] = 0;
            p[3] = 0;
            lbl_801FF708 = p;
            GObj_InitUserData(h, 0xE0, spriteListFree, p);
            GObj_SetupGXLink(h, spriteListGXProc, arg0, arg1);
            HSD_GObj_SetupProc(h, spriteListProc, 0);
            return;
        }
        HSD_GObjFree(h);
    }
}

void spriteListEnd(void) {
    extern s32 lbl_801FF708;
    lbl_801FF708 = 0;
}

void primReset(void) {
    extern char lbl_80196940[];
    extern s32 lbl_801FF70C;
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
}

void primFree(s32 arg0) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern s32 lbl_801FF70C;
    void heapFree(void *, s32);
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
    heapFree(lbl_801A8760, arg0);
}

void primClear(void) {
    extern s32 *lbl_801FF70C;
    if (lbl_801FF70C != NULL) {
        lbl_801FF70C[2] = 0;
        lbl_801FF70C[1] = 0;
        lbl_801FF70C[4] = 0;
        lbl_801FF70C[3] = 0;
        lbl_801FF70C[0] &= ~1;
    }
}

s32 primFlagsOr(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C |= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

s32 primFlagsAnd(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C &= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

void *primAlloc(u8 type) {
    extern EffList *lbl_801FF70C;
    EffNode *p = NULL;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (lbl_801FF70C != NULL) {
        switch (type) {
        case 1: p = frameHeapAlloc(0x28, 1); break;
        case 2: p = frameHeapAlloc(0x14, 1); break;
        case 3: p = frameHeapAlloc(0x30, 1); break;
        case 4: p = frameHeapAlloc(0x24, 1); break;
        case 5: p = frameHeapAlloc(0x24, 1); break;
        case 6: p = frameHeapAlloc(0x20, 1); break;
        case 7: p = frameHeapAlloc(0x2C, 1); break;
        }
        if (p != NULL) {
            p->next = NULL;
            p->flags = 0;
            p->active = type;
            p->hi = 0;
        }
    }
    return p;
}

void primAppend(void *arg0) {
    extern EffList *lbl_801FF70C;
    EffNode *node = arg0;
    if (lbl_801FF70C != NULL && node != NULL) {
        if (lbl_801FF70C->flags & 1) {
            if (lbl_801FF70C->head1 != NULL) {
                lbl_801FF70C->tail1->next = node;
                lbl_801FF70C->tail1 = node;
            } else {
                lbl_801FF70C->tail1 = node;
                lbl_801FF70C->head1 = node;
            }
        } else {
            if (lbl_801FF70C->head0 != NULL) {
                lbl_801FF70C->tail0->next = node;
                lbl_801FF70C->tail0 = node;
            } else {
                lbl_801FF70C->tail0 = node;
                lbl_801FF70C->head0 = node;
            }
        }
    }
}

void primAddLine(f32 *p, f32 *q, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    extern void *primAlloc(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)primAlloc(1);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(f32 *)(r + 0x14) = q[0];
        *(f32 *)(r + 0x18) = q[1];
        *(f32 *)(r + 0x1C) = q[2];
        *(s32 *)(r + 0x20) = arg2;
        *(s32 *)(r + 0x24) = arg3;
        r[7] = arg4;
        *(s16 *)(r + 4) = arg5 & 0xFFFFFCFF;
        if (lbl_801FF70C != NULL && r != NULL) {
            if (lbl_801FF70C[0] & 1) {
                if (lbl_801FF70C[3] != 0) {
                    *(u32 *)lbl_801FF70C[4] = (u32)r;
                    lbl_801FF70C[4] = (u32)r;
                    return;
                }
                lbl_801FF70C[4] = (u32)r;
                lbl_801FF70C[3] = (u32)r;
                return;
            }
            if (lbl_801FF70C[1] != 0) {
                *(u32 *)lbl_801FF70C[2] = (u32)r;
                lbl_801FF70C[2] = (u32)r;
                return;
            }
            lbl_801FF70C[2] = (u32)r;
            lbl_801FF70C[1] = (u32)r;
        }
    }
}

void primAddLineStrip(f32 *verts, u32 *colors, u16 count, u8 type, u16 flags) {
    extern Obj800AB8D0 *primAlloc();
    Obj800AB8D0 *o;
    u32 i;
    o = primAlloc(2);
    if (o != NULL) {
        if (flags & 0x200) {
            o->v8 = EffHeapTake(count * 12);
            if (o->v8 == NULL) {
                o->active = 0;
                return;
            }
            for (i = 0; i < count; i++) {
                o->v8[i * 3] = verts[i * 3];
                o->v8[i * 3 + 1] = verts[i * 3 + 1];
                o->v8[i * 3 + 2] = verts[i * 3 + 2];
            }
            if (!(flags & 0x100)) {
                o->vC = EffHeapTake(count * 4);
                if (o->vC == NULL) {
                    o->active = 0;
                    return;
                }
                for (i = 0; i < count; i++) {
                    o->vC[i] = colors[i];
                }
            } else {
                o->vC = colors;
            }
        } else {
            o->v8 = verts;
            o->vC = colors;
        }
        o->count = count;
        o->unk7 = type;
        o->flags = flags;
        Q800AB8D0_append(o);
    }
}

EffSprite *primAddSprite(u16 arg0, f32 *p, f32 *q, s32 arg3, u32 arg4, s32 arg5, f32 *arg6, u16 arg7, f32 scale) {
    EffSprite *node;
    u32 i;
    u32 n;
    node = (EffSprite *)primAlloc(3);
    if (node != NULL) {
        node->pos[0] = p[0];
        node->pos[1] = p[1];
        node->pos[2] = p[2];
        node->size[0] = q[0];
        node->size[1] = q[1];
        node->color = arg3;
        if ((arg7 & 0x200) && arg6 != NULL) {
            if (arg7 & 0x400) {
                n = 1;
            } else {
                n = 4;
            }
            node->uv = frameHeapAlloc(n * 8, 0);
            if (node->uv == NULL) {
                node->active = 0;
                return node;
            }
            for (i = 0; i < n; i++) {
                node->uv[i * 2] = arg6[i * 2];
                node->uv[i * 2 + 1] = arg6[i * 2 + 1];
            }
        } else {
            node->uv = NULL;
        }
        node->h24 = arg0;
        node->h26 = arg4;
        node->w28 = arg5;
        node->scale = scale;
        node->flags = arg7 & ~0x100;
        node->hi = arg4 >> 24;
        EffListAppend(node);
    }
    return node;
}

void primAddTriStrip(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 arg7, u16 flags) {
    extern void *primAlloc();
    EffMesh *o;
    u32 i;
    o = primAlloc(4);
    if (o != NULL) {
        if (flags & 0x200) {
            o->pos = EffHeapTake(count * 12);
            if (o->pos == NULL) {
                o->active = 0;
                return;
            }
            for (i = 0; i < count; i++) {
                o->pos[i * 3] = ((f32 *)verts)[i * 3];
                o->pos[i * 3 + 1] = ((f32 *)verts)[i * 3 + 1];
                o->pos[i * 3 + 2] = ((f32 *)verts)[i * 3 + 2];
            }
            if (!(flags & 0x100)) {
                o->colors = EffHeapTake(count * 4);
                if (o->colors == NULL) {
                    o->active = 0;
                    return;
                }
                for (i = 0; i < count; i++) {
                    o->colors[i] = ((u32 *)colors)[i];
                }
            } else {
                o->colors = colors;
            }
            if (uv != NULL) {
                o->uv = EffHeapTake(0x20);
                if (o->uv == NULL) {
                    o->active = 0;
                    return;
                }
                for (i = 0; i < 4; i++) {
                    o->uv[i * 2] = ((f32 *)uv)[i * 2];
                    o->uv[i * 2 + 1] = ((f32 *)uv)[i * 2 + 1];
                }
            } else {
                o->uv = NULL;
            }
            if (rot != NULL) {
                o->rot = EffHeapTake(0x10);
                if (o->rot == NULL) {
                    o->active = 0;
                    return;
                }
                EffQuatCopy(o->rot, rot);
            } else {
                o->rot = NULL;
            }
            if (scale != NULL) {
                o->scale = EffHeapTake(0xC);
                if (o->scale == NULL) {
                    o->active = 0;
                    return;
                }
                EffVecCopy(o->scale, scale);
            } else {
                o->scale = NULL;
            }
        } else {
            o->pos = verts;
            o->colors = colors;
            o->uv = uv;
            o->rot = rot;
            o->scale = scale;
        }
        o->count = count;
        o->h16 = tex;
        o->w18 = arg7;
        o->flags = flags;
        o->hi = tex >> 24;
        Q800AB8D0_append((Obj800AB8D0 *)o);
    }
}

void primAddTriFan(void *verts, void *colors, void *uv, void *rot, void *scale, u16 count, u32 tex, s32 arg7, u16 flags) {
    extern void *primAlloc();
    EffMesh *o;
    u32 i;
    o = primAlloc(5);
    if (o != NULL) {
        if (flags & 0x200) {
            o->pos = EffHeapTake(count * 12);
            if (o->pos == NULL) {
                o->active = 0;
                return;
            }
            for (i = 0; i < count; i++) {
                o->pos[i * 3] = ((f32 *)verts)[i * 3];
                o->pos[i * 3 + 1] = ((f32 *)verts)[i * 3 + 1];
                o->pos[i * 3 + 2] = ((f32 *)verts)[i * 3 + 2];
            }
            if (!(flags & 0x100)) {
                o->colors = EffHeapTake(count * 4);
                if (o->colors == NULL) {
                    o->active = 0;
                    return;
                }
                for (i = 0; i < count; i++) {
                    o->colors[i] = ((u32 *)colors)[i];
                }
            } else {
                o->colors = colors;
            }
            if (uv != NULL) {
                o->uv = EffHeapTake(0x20);
                if (o->uv == NULL) {
                    o->active = 0;
                    return;
                }
                for (i = 0; i < 4; i++) {
                    o->uv[i * 2] = ((f32 *)uv)[i * 2];
                    o->uv[i * 2 + 1] = ((f32 *)uv)[i * 2 + 1];
                }
            } else {
                o->uv = NULL;
            }
            if (rot != NULL) {
                o->rot = EffHeapTake(0x10);
                if (o->rot == NULL) {
                    o->active = 0;
                    return;
                }
                EffQuatCopy(o->rot, rot);
            } else {
                o->rot = NULL;
            }
            if (scale != NULL) {
                o->scale = EffHeapTake(0xC);
                if (o->scale == NULL) {
                    o->active = 0;
                    return;
                }
                EffVecCopy(o->scale, scale);
            } else {
                o->scale = NULL;
            }
        } else {
            o->pos = verts;
            o->colors = colors;
            o->uv = uv;
            o->rot = rot;
            o->scale = scale;
        }
        o->count = count;
        o->h16 = tex;
        o->w18 = arg7;
        o->flags = flags;
        o->hi = tex >> 24;
        Q800AB8D0_append((Obj800AB8D0 *)o);
    }
}

void primAddCircle(f32 *p, s32 arg1, s8 arg2, s8 arg3, s16 arg4, f32 a) {
    extern void *primAlloc(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)primAlloc(6);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(s32 *)(r + 0x14) = arg1;
        *(f32 *)(r + 0x18) = a;
        r[0x1C] = arg2;
        r[7] = arg3;
        *(s16 *)(r + 4) = arg4;
        r[0x1D] = 0;
        *(s16 *)(r + 0x1E) = 0;
        if (lbl_801FF70C != NULL && r != NULL) {
            if (lbl_801FF70C[0] & 1) {
                if (lbl_801FF70C[3] != 0) {
                    *(u32 *)lbl_801FF70C[4] = (u32)r;
                    lbl_801FF70C[4] = (u32)r;
                    return;
                }
                lbl_801FF70C[4] = (u32)r;
                lbl_801FF70C[3] = (u32)r;
                return;
            }
            if (lbl_801FF70C[1] != 0) {
                *(u32 *)lbl_801FF70C[2] = (u32)r;
                lbl_801FF70C[2] = (u32)r;
                return;
            }
            lbl_801FF70C[2] = (u32)r;
            lbl_801FF70C[1] = (u32)r;
        }
    }
}

void primAddDisc(f32 *pos, u32 *dataA, f32 *dataB, u8 count, u32 arg4, s32 arg5, u16 flags, f32 f1, f32 f2) {
    extern EffList *lbl_801FF70C;
    EffNode *node;
    u32 i;
    u32 n;
    node = (EffNode *)primAlloc(7);
    if (node == NULL) {
        return;
    }
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
    if (flags & 0x200) {
        if (!(flags & 0x100)) {
            node->dataA = frameHeapAlloc((count + 2) * 4, 0);
            if (node->dataA == NULL) {
                node->active = 0;
                return;
            }
            for (i = 0; i < count + 2; i++) {
                node->dataA[i] = dataA[i];
            }
        } else {
            node->dataA = dataA;
        }
        if (dataB != NULL) {
            if (flags & 0x400) {
                n = 1;
            } else {
                n = count + 2;
            }
            node->dataB = frameHeapAlloc(n * 8, 0);
            if (node->dataB == NULL) {
                node->active = 0;
                return;
            }
            for (i = 0; i < n; i++) {
                node->dataB[i * 2] = dataB[i * 2];
                node->dataB[i * 2 + 1] = dataB[i * 2 + 1];
            }
        } else {
            node->dataB = NULL;
        }
    } else {
        node->dataA = dataA;
        node->dataB = dataB;
    }
    node->f1C = f1;
    node->f20 = f2;
    node->b24 = count;
    node->h26 = arg4;
    node->w28 = arg5;
    node->flags = flags;
    node->hi = arg4 >> 24;
    if (lbl_801FF70C != NULL && node != NULL) {
        if (lbl_801FF70C->flags & 1) {
            if (lbl_801FF70C->head1 != NULL) {
                lbl_801FF70C->tail1->next = node;
                lbl_801FF70C->tail1 = node;
            } else {
                lbl_801FF70C->tail1 = node;
                lbl_801FF70C->head1 = node;
            }
        } else {
            if (lbl_801FF70C->head0 != NULL) {
                lbl_801FF70C->tail0->next = node;
                lbl_801FF70C->tail0 = node;
            } else {
                lbl_801FF70C->tail0 = node;
                lbl_801FF70C->head0 = node;
            }
        }
    }
}

void primDrawLineStrip(u8 *arg0, s32 arg1, u8 arg2) {
    s32 pad[2];
    f32 *v = *(f32 **)(arg0 + 8);
    u32 *c = *(u32 **)(arg0 + 0xC);
    u32 i;
    if (arg2 != 1 && arg2 != 2 && arg2 != 6) {
        texLoad(0, 0, 0, 0, 0);
    }
    GXLoadPosMtxImm((M2C_UNK *)arg1, 0);
    GXSetLineWidth(arg0[7], 5);
    GXBegin(0xB0, 0, *(u16 *)(arg0 + 0x10));
    for (i = 0; i < *(u16 *)(arg0 + 0x10); i++) {
        GXPosition3f32_(v[0], v[1], v[2]);
        v += 3;
        if (!(*(u16 *)(arg0 + 4) & 0x100)) {
            GXWGFifoF.u32 = *c++;
        } else {
            GXWGFifoF.u32 = (u32)c;
        }
        GXWGFifoF.f32 = lbl_8020114C;
        GXWGFifoF.f32 = lbl_8020114C;
    }
}

void primDrawSprite(void *arg0, f32 *arg1, u8 prev) {
    extern void mtxSetTrans(void *, f32, f32, f32);
    extern void PSMTXIdentity(void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXRotRad(void *, s32, f32);
    extern void GXLoadPosMtxImm(void *, s32);
    EffSprite *obj = (EffSprite *)arg0;
    f32 s0, t0, s1, t1, s2, t2, s3, t3;
    f32 rot[12];
    f32 bill[12];
    f32 m[12];
    f32 trans[12];
    f32 sz;
    f32 x0, y0, x1, y1;

    texLoad(texIdFind(obj->h26), obj->hi, ((u8 *)&obj->w28)[1], ((u8 *)&obj->w28)[2], ((u8 *)&obj->w28)[3]);
    PSMTXIdentity(trans);
    mtxSetTrans(trans, obj->pos[0], obj->pos[1], obj->pos[2]);
    PSMTXConcat(arg1, trans, trans);
    PSMTXIdentity(bill);
    PSMTXIdentity(rot);
    PSMTXIdentity(m);
    if (obj->h24 & 0xE0) {
        if (obj->h24 & 0x20) {
            bill[1] = arg1[1];
            bill[2] = arg1[2];
            bill[5] = arg1[5];
            bill[6] = arg1[6];
            bill[9] = arg1[9];
            bill[10] = arg1[10];
        }
        if (obj->h24 & 0x40) {
            bill[0] = arg1[0];
            bill[2] = arg1[2];
            bill[4] = arg1[4];
            bill[6] = arg1[6];
            bill[8] = arg1[8];
            bill[10] = arg1[10];
        } else if (obj->h24 & 0x80) {
            bill[0] = arg1[0];
            bill[1] = arg1[1];
            bill[4] = arg1[4];
            bill[5] = arg1[5];
            bill[8] = arg1[8];
            bill[9] = arg1[9];
        }
    }
    if (obj->scale && (obj->h24 & 0xE)) {
        if (obj->h24 & 2) {
            PSMTXRotRad(rot, 'x', 0.017453292f * -obj->scale);
            PSMTXConcat(m, rot, m);
        }
        if (obj->h24 & 4) {
            PSMTXRotRad(rot, 'y', 0.017453292f * -obj->scale);
            PSMTXConcat(m, rot, m);
        }
        if (obj->h24 & 8) {
            PSMTXRotRad(rot, 'z', 0.017453292f * -obj->scale);
            PSMTXConcat(m, rot, m);
        }
    }
    PSMTXConcat(bill, m, m);
    m[3] = trans[3];
    m[7] = trans[7];
    m[11] = trans[11];
    GXLoadPosMtxImm(m, 0);
    x1 = obj->size[0];
    y1 = -obj->size[1];
    if (obj->h24 & 1) {
        x0 = -(x1 / 2.0f);
        y0 = y1 / -2.0f;
        x1 = x0 + x1;
        y1 = y0 + y1;
    } else {
        x0 = y0 = 0.0f;
    }
    if (obj->flags & 0x400) {
        projectPoint(m, x0, y0, 0.0f, &s0, &t0, &sz);
        projectPoint(m, x1, y0, 0.0f, &s1, &t1, &sz);
        projectPoint(m, x1, y1, 0.0f, &s2, &t2, &sz);
        projectPoint(m, x0, y1, 0.0f, &s3, &t3, &sz);
        s0 /= 640.0f;
        t0 /= 480.0f;
        s1 /= 640.0f;
        t1 /= 480.0f;
        s2 /= 640.0f;
        t2 /= 480.0f;
        s3 /= 640.0f;
        t3 /= 480.0f;
        if (obj->uv != NULL) {
            s0 *= obj->uv[0];
            t0 *= obj->uv[1];
            s1 *= obj->uv[0];
            t1 *= obj->uv[1];
            s2 *= obj->uv[0];
            t2 *= obj->uv[1];
            s3 *= obj->uv[0];
            t3 *= obj->uv[1];
        }
    } else if ((obj->h24 & 0x10) && obj->uv != NULL) {
        s0 = obj->uv[0];
        t0 = obj->uv[1];
        s1 = obj->uv[2];
        t1 = obj->uv[3];
        s2 = obj->uv[4];
        t2 = obj->uv[5];
        s3 = obj->uv[6];
        t3 = obj->uv[7];
    } else {
        s0 = 0.0f;
        t0 = 0.0f;
        s1 = 1.0f;
        t1 = 0.0f;
        s2 = 1.0f;
        t2 = 1.0f;
        s3 = 0.0f;
        t3 = 1.0f;
    }
    GXBegin(0x80, 0, 4);
    GXPosition3f32_(x0, y0, 0.0f);
    GXColor1u32_(obj->color);
    GXTexCoord2f32_(s0, t0);
    GXPosition3f32_(x1, y0, 0.0f);
    GXColor1u32_(obj->color);
    GXTexCoord2f32_(s1, t1);
    GXPosition3f32_(x1, y1, 0.0f);
    GXColor1u32_(obj->color);
    GXTexCoord2f32_(s2, t2);
    GXPosition3f32_(x0, y1, 0.0f);
    GXColor1u32_(obj->color);
    GXTexCoord2f32_(s3, t3);
}

void primDrawTriStrip(EffMesh *mesh, void *arg1) {
    void texLoad(s32, s32, s32, s32, s32);
    void mtxSetTransVec(void *, void *);
    void axisToMtx(f32 *, f32 *);
    void PSMTXIdentity(void *);
    void PSMTXCopy(void *, void *);
    void PSMTXScale(void *, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32);
    f32 m[3][4];
    f32 quat[4];
    f32 scale[3][4];
    f32 sx, sy, sz;
    u32 i;
    f32 *pos = mesh->pos;
    u32 *colors = mesh->colors;
    f32 *uv = mesh->uv;
    texLoad(texIdFind(mesh->h16), mesh->hi, ((u8 *)&mesh->w18)[1], ((u8 *)&mesh->w18)[2], ((u8 *)&mesh->w18)[3]);
    if (mesh->rot != NULL || mesh->scale != NULL) {
        PSMTXIdentity(m);
        if (mesh->rot != NULL) {
            rotToAxis(quat, mesh->rot);
            axisToMtx(quat, (f32 *)m);
        }
        if (mesh->scale != NULL) {
            mtxSetTransVec(mesh->scale, m);
        }
        PSMTXConcat(arg1, m, m);
    } else {
        PSMTXCopy(arg1, m);
    }
    GXLoadPosMtxImm(m, 0);
    if ((mesh->flags & 0x400) && uv != NULL) {
        PSMTXScale(scale, 1.0f, uv[1], uv[0]);
        PSMTXConcat(m, scale, m);
    }
    GXBegin(0x98, 0, mesh->count);
    for (i = 0; i < mesh->count; i++) {
        GXPosition3f32_(pos[0], pos[1], pos[2]);
        effPutColor(&colors, mesh->flags);
        if (mesh->flags & 0x400) {
            projectPoint(m, pos[0], pos[1], pos[2], &sx, &sy, &sz);
            GXTexCoord2f32_(sx / 640.0f, sy / 480.0f);
        } else if (uv != NULL) {
            GXTexCoord2f32_(uv[0], uv[1]);
            uv += 2;
        } else {
            GXTexCoord2f32_(0.0f, 0.0f);
        }
        pos += 3;
    }
}

void primDrawTriFan(EffMesh *mesh, void *arg1) {
    void texLoad(s32, s32, s32, s32, s32);
    void mtxSetTransVec(void *, void *);
    void axisToMtx(f32 *, f32 *);
    void PSMTXIdentity(void *);
    void PSMTXCopy(void *, void *);
    void PSMTXScale(void *, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32);
    f32 m[3][4];
    f32 quat[4];
    f32 scale[3][4];
    f32 sx, sy, sz;
    u32 i;
    f32 *pos = mesh->pos;
    u32 *colors = mesh->colors;
    f32 *uv = mesh->uv;
    texLoad(texIdFind(mesh->h16), mesh->hi, ((u8 *)&mesh->w18)[1], ((u8 *)&mesh->w18)[2], ((u8 *)&mesh->w18)[3]);
    if (mesh->rot != NULL || mesh->scale != NULL) {
        PSMTXIdentity(m);
        if (mesh->rot != NULL) {
            rotToAxis(quat, mesh->rot);
            axisToMtx(quat, (f32 *)m);
        }
        if (mesh->scale != NULL) {
            mtxSetTransVec(mesh->scale, m);
        }
        PSMTXConcat(arg1, m, m);
    } else {
        PSMTXCopy(arg1, m);
    }
    GXLoadPosMtxImm(m, 0);
    if ((mesh->flags & 0x400) && uv != NULL) {
        PSMTXScale(scale, 1.0f, uv[1], uv[0]);
        PSMTXConcat(m, scale, m);
    }
    GXBegin(0xA0, 0, mesh->count);
    for (i = 0; i < mesh->count; i++) {
        GXPosition3f32_(pos[0], pos[1], pos[2]);
        effPutColor(&colors, mesh->flags);
        if (mesh->flags & 0x400) {
            projectPoint(m, pos[0], pos[1], pos[2], &sx, &sy, &sz);
            GXTexCoord2f32_(sx / 640.0f, sy / 480.0f);
        } else if (uv != NULL) {
            GXTexCoord2f32_(uv[0], uv[1]);
            uv += 2;
        } else {
            GXTexCoord2f32_(0.0f, 0.0f);
        }
        pos += 3;
    }
}

extern f32 lbl_802011A0, lbl_802011A4;
void primDrawCircle(u8 *arg0, void *arg1, u8 arg2) {
    void PSMTXIdentity(void *);
    void mtxSetTrans(void *, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32);
    f32 n[3][4];
    f32 m[3][4];
    f32 angle;
    f32 step;
    u32 i;
    effLineSetup(arg2);
    PSMTXIdentity(m);
    mtxSetTrans(m, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    PSMTXConcat(arg1, m, m);
    PSMTXIdentity(n);
    n[0][3] = m[0][3];
    n[1][3] = m[1][3];
    n[2][3] = m[2][3];
    GXLoadPosMtxImm(n, 0);
    GXSetLineWidth(arg0[7], 5);
    step = 360.0f / (f32)arg0[0x1C];
    GXBegin(0xB0, 0, arg0[0x1C] + 1);
    angle = 0.0f;
    for (i = 0; i < arg0[0x1C] + 1; i++) {
        GXPosition3f32_(*(f32 *)(arg0 + 0x18) * SIN_DEG((s32)angle), *(f32 *)(arg0 + 0x18) * COS_DEG((s32)angle), 0.0f);
        GXColor1u32_(*(u32 *)(arg0 + 0x14));
        GXTexCoord2f32_(0.0f, 0.0f);
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        angle += step;
    }
}

extern f32 lbl_8020118C, lbl_8020119C;
void primDrawDisc(u8 *arg0, void *arg1) {
    void texLoad(s32, s32, s32, s32, s32);
    void PSMTXIdentity(void *);
    void mtxSetTrans(void *, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void GXLoadPosMtxImm(void *, s32);
    void GXBegin(s32, s32, s32);
    f32 spE0[3][4];
    f32 spB0[3][4];
    f32 sx, sy, sz;
    s32 i;
    u32 *c = *(u32 **)(arg0 + 0x14);
    f32 *uv = *(f32 **)(arg0 + 0x18);
    f32 f, g, step;
    f32 a = 0.0f;
    f32 b = 0.0f;
    f32 u, v;
    texLoad(texIdFind(*(u16 *)(arg0 + 0x26)), arg0[7], arg0[0x29], arg0[0x2A], arg0[0x2B]);
    PSMTXIdentity(spB0);
    mtxSetTrans(spB0, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    PSMTXConcat(arg1, spB0, spB0);
    PSMTXIdentity(spE0);
    spE0[0][3] = spB0[0][3];
    spE0[1][3] = spB0[1][3];
    spE0[2][3] = spB0[2][3];
    GXLoadPosMtxImm(spE0, 0);
    f = *(f32 *)(arg0 + 0x20);
    step = 360.0f / arg0[0x24];
    if (*(u16 *)(arg0 + 4) & 0x400) {
        g = 0.0f;
        if (uv != NULL) {
            a = *(f32 *)(arg0 + 0x1C) * uv[0];
            b = *(f32 *)(arg0 + 0x1C) * uv[1];
        } else {
            a = *(f32 *)(arg0 + 0x1C);
            b = *(f32 *)(arg0 + 0x1C);
        }
    }
    GXBegin(0xA0, 0, arg0[0x24] + 2);
    for (i = 0; i < arg0[0x24] + 2; i++) {
        if (i != 0) {
            f32 y = cosDeg(f);
            GXPosition3f32_(*(f32 *)(arg0 + 0x1C) * sinDeg(f), *(f32 *)(arg0 + 0x1C) * y, 0.0f);
            f += step;
            if (f >= 360.0f) {
                f -= 360.0f;
            }
        } else {
            GXPosition3f32_(0.0f, 0.0f, 0.0f);
        }
        if (!(*(u16 *)(arg0 + 4) & 0x100)) {
            GXWGFifoF.u32 = *c++;
        } else {
            GXWGFifoF.u32 = (u32)c;
        }
        if (*(u16 *)(arg0 + 4) & 0x400) {
            if (i != 0) {
                s32 k = ((s32)(182.04445f * (s32)g) + 2) >> 2;
                u = a * lbl_801FF46C[k & 0x3FFF];
                v = b * lbl_801FF46C[(k + 0x1000) & 0x3FFF];
                g += step;
                if (g >= 360.0f) {
                    g -= 360.0f;
                }
            } else {
                u = v = 0.0f;
            }
            projectPoint(spE0, u, v, 0.0f, &sx, &sy, &sz);
            GXTexCoord2f32_(sx / 640.0f, sy / 480.0f);
        } else if (uv != NULL) {
            GXTexCoord2f32_(uv[0], uv[1]);
            uv += 2;
        } else {
            GXTexCoord2f32_(0.0f, 0.0f);
        }
    }
}

static inline void effDrawLine(u8 *node, void *mtx, u8 prev) {
    effLineBegin(node, mtx, prev);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32_(*(f32 *)(node + 8), *(f32 *)(node + 0xC), *(f32 *)(node + 0x10));
    GXColor1u32_(*(u32 *)(node + 0x20));
    GXTexCoord2f32_(0.0f, 0.0f);
    GXPosition3f32_(*(f32 *)(node + 0x14), *(f32 *)(node + 0x18), *(f32 *)(node + 0x1C));
    GXColor1u32_(*(u32 *)(node + 0x24));
    GXTexCoord2f32_(0.0f, 0.0f);
}

void primGXProc(u8 *arg0, u32 arg1) {
    extern u8 lbl_80196940[];
    extern u32 lbl_801FF700;
    void GXSetCurrentMtx(s32);
    void *HSD_CObjGetViewingMtxPtr();
    void *HSD_CObjGetCurrent();
    void drawSetRenderMode(s32, s32);
    void HSD_StateInvalidate(s32);
    void fogOn(void);
    void fogOff(void);
    void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
    void GXSetTevSwapMode(s32, s32, s32);
    void GXSetTevDirect(s32);
    void primDrawLineStrip(void *, void *, u8);
    void primDrawSprite(void *, void *, u8);
    void primDrawTriStrip(void *, void *, u8);
    void primDrawTriFan(void *, void *, u8);
    void primDrawCircle(void *, void *, u8);
    void primDrawDisc(void *, void *, u8);
    EffList *list;
    EffNode *node;
    u8 prev;
    void *p;
    u32 type;
    u8 *base = lbl_80196940;
    if (arg1 == 2) {
        list = *(EffList **)(arg0 + 0x2c);
        setVtxDescList((s32 *)(base + 0x294));
        GXSetCurrentMtx(0);
        if (effUsesSecondList()) {
            p = HSD_CObjGetViewingMtxPtr(*(s32 *)(base + 0x1c0));
            node = list->head1;
        } else {
            HSD_CObjGetCurrent();
            p = HSD_CObjGetViewingMtxPtr();
            node = list->head0;
        }
        prev = 0;
        for (; node != NULL; node = node->next) {
            if (node->active != 0) {
                if ((u8)node->flags != 0) {
                    drawSetRenderMode((u8)node->flags, -1);
                } else if (!(lbl_801FF700 & 0x80)) {
                    drawSetRenderMode(0x14, 1);
                }
                type = node->active;
                switch (type) {
                case 1:
                    effDrawLine((u8 *)node, p, prev);
                    break;
                case 2:
                    primDrawLineStrip(node, p, prev);
                    break;
                case 3: {
                    u16 *tex;
                    if (*(tex = &node->h26) == 0 && (node->hi & 0xF0)) fogOff();
                    primDrawSprite(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fogOn();
                    break;
                }
                case 4: {
                    u16 *tex;
                    if (*(tex = &((EffMesh *)node)->h16) == 0 && (node->hi & 0xF0)) fogOff();
                    primDrawTriStrip(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fogOn();
                    break;
                }
                case 5: {
                    u16 *tex;
                    if (*(tex = &((EffMesh *)node)->h16) == 0 && (node->hi & 0xF0)) fogOff();
                    primDrawTriFan(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fogOn();
                    break;
                }
                case 6:
                    primDrawCircle(node, p, prev);
                    break;
                case 7: {
                    u16 *tex;
                    if (*(tex = &node->h26) == 0 && (node->hi & 0xF0)) fogOff();
                    primDrawDisc(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fogOn();
                    break;
                }
                }
            }
            prev = node->active;
        }
        HSD_StateInvalidate(-1);
        lbl_801FF700 &= ~0x90;
        if (lbl_801FF700 & 0x20) {
            GXSetTevSwapModeTable(0, 0, 1, 2, 3);
            GXSetTevSwapMode(0, 0, 0);
            lbl_801FF700 &= ~0x20;
        }
        if (lbl_801FF700 & 0x40) {
            GXSetTevDirect(0);
            lbl_801FF700 &= ~0x40;
        }
    }
}

void primInit(u32 arg0) {
    extern char lbl_801A8760[];
    extern char lbl_80196940[];
    extern u32 lbl_801FF70C;
    extern void HSD_GObj_SetupProc(s32, void *, s32);
    extern void primGXProc(void);
    extern void fn_800B1104(void);
    extern void primFree(void);
    char *b = lbl_80196940;
    s32 h;
    s32 *n;
    if (lbl_801FF70C == 0) {
        h = GObj_Create(0xB000, 0x28, 0xFF);
        n = (s32 *)heapAlloc(lbl_801A8760, 0x14);
        n[0] = 0;
        n[2] = 0;
        n[1] = 0;
        n[4] = 0;
        n[3] = 0;
        lbl_801FF70C = (u32)n;
        GObj_InitUserData((void *)h, 0xE2, (void *)primFree, n);
        if (arg0 != 0) {
            *(s32 *)(b + 0x1B4) = h;
            *(s32 *)(b + 0x1B8) = 0x14;
            *(s32 *)(b + 0x1BC) = 0x3C;
        } else {
            GObj_SetupGXLink(h, (void *)primGXProc, 0x14, 0xF7);
        }
        HSD_GObj_SetupProc(h, (void *)fn_800B1104, 0);
    }
}

void primRender(char *arg0) {
    typedef struct { char pad[0x1B4]; u32 a; s32 b; s32 c; u32 d; } BlkEC;
    extern BlkEC lbl_80196940;
    extern s32 *lbl_801FF70C;
    extern void camSetupScaled(u32);
    extern void primGXProc(u32, s32);
    BlkEC *p = &lbl_80196940;
    u32 *pd;
    s32 i;
    unsigned long long m;
    u32 t;
    if (p->a != 0) {
        pd = &p->d;
        m = *(unsigned long long *)(arg0 + 0x20);
        for (i = 0; m != 0; i++, m >>= 1) {
            if ((m & 1) != 0) {
                s32 f = lbl_801FF70C != 0 ? (*lbl_801FF70C & 1) : 0;
                if (f != 0) {
                    if (i == p->c && *pd != 0) {
                        t = HSD_CObjGetCurrent();
                        camSetupScaled(*pd);
                        primGXProc(p->a, 2);
                        camSetupScaled(t);
                    }
                } else if (i == p->b) {
                    primGXProc(p->a, 2);
                    p->d = HSD_CObjGetCurrent();
                }
            }
        }
    }
}

void dbgDrawLine(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    extern char *primAlloc(s32);
    extern void primAppend(char *);
    char *p = primAlloc(1);
    if (p != NULL) {
        *(f32 *)(p + 8) = arg1[0];
        *(f32 *)(p + 0xC) = arg1[1];
        *(f32 *)(p + 0x10) = arg1[2];
        *(f32 *)(p + 0x14) = arg2[0];
        *(f32 *)(p + 0x18) = arg2[1];
        *(f32 *)(p + 0x1C) = arg2[2];
        *(s32 *)(p + 0x20) = arg3;
        *(s32 *)(p + 0x24) = arg3;
        *(s8 *)(p + 7) = 6;
        *(s16 *)(p + 4) = 0x17;
        primAppend(p);
    }
}

void mtxGetAxis(void *, u8, void *);
void dbgDrawAxes(void *arg0, void *arg1, f32 farg0) {
    extern void *primAlloc(s32);
    f32 v[3];
    f32 sp2C[3], sp20[3], sp14[3];
    f32 *p;

    v[0] = ((f32 *)arg1)[3];
    v[1] = ((f32 *)arg1)[7];
    v[2] = ((f32 *)arg1)[11];
    mtxGetAxis(arg1, 0x78, sp2C);
    mtxGetAxis(arg1, 0x79, sp20);
    mtxGetAxis(arg1, 0x7A, sp14);
    PSVECScale(sp2C, sp2C, farg0);
    PSVECScale(sp20, sp20, farg0);
    PSVECScale(sp14, sp14, farg0);
    PSVECAdd(sp2C, v, sp2C);
    PSVECAdd(sp20, v, sp20);
    PSVECAdd(sp14, v, sp14);
    p = (f32 *)primAlloc(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp2C[0]; p[6] = sp2C[1]; p[7] = sp2C[2];
        *(u32 *)(p + 8) = 0xFF0000FF;
        *(u32 *)(p + 9) = 0xFF000000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        primAppend((u32 *)p);
    }
    p = (f32 *)primAlloc(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp20[0]; p[6] = sp20[1]; p[7] = sp20[2];
        *(u32 *)(p + 8) = 0xFF00FF;
        *(u32 *)(p + 9) = 0xFF0000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        primAppend((u32 *)p);
    }
    p = (f32 *)primAlloc(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp14[0]; p[6] = sp14[1]; p[7] = sp14[2];
        *(u32 *)(p + 8) = 0xFFFF;
        *(u32 *)(p + 9) = 0xFF00;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        primAppend((u32 *)p);
    }
}

void dbgDrawCross(void *unused, f32 *pos, s32 arg, f32 r) {
    f32 a[3];
    f32 b[3];
    a[0] = pos[0] - r;
    a[1] = pos[1];
    a[2] = pos[2];
    b[0] = pos[0] + r;
    b[1] = pos[1];
    b[2] = pos[2];
    primAddLine(a, b, arg, arg, 6, 0x17);
    a[0] = pos[0];
    a[1] = pos[1] - r;
    b[0] = pos[0];
    b[1] = pos[1] + r;
    primAddLine(a, b, arg, arg, 6, 0x17);
    a[1] = pos[1];
    a[2] = pos[2] - r;
    b[1] = pos[1];
    b[2] = pos[2] + r;
    primAddLine(a, b, arg, arg, 6, 0x17);
}

void dbgDrawBox(s32 arg1, void *arg2, f32 *a, f32 *b, u32 arg4, u32 flags) {
    typedef struct { u8 pad0[4]; u16 s4; u8 pad6; u8 b7; f32 f[6]; u32 w20; u32 w24; } Ent;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void primAddLineStrip(void *, void *, s32, s32, s32);
    extern void primAddTriStrip(void *, void *, s32, s32, s32, s32, s32, s32, s32);
    f32 p[10][3];
    f32 q[12];
    u32 i;
    u32 v = 0x317;
    Ent *e;

    p[0][0] = a[0]; p[0][1] = a[1]; p[0][2] = a[2];
    p[1][0] = b[0]; p[1][1] = a[1]; p[1][2] = a[2];
    p[2][0] = b[0]; p[2][1] = b[1]; p[2][2] = a[2];
    p[3][0] = a[0]; p[3][1] = b[1]; p[3][2] = a[2];
    p[4][0] = a[0]; p[4][1] = a[1]; p[4][2] = a[2];
    p[5][0] = a[0]; p[5][1] = a[1]; p[5][2] = b[2];
    p[6][0] = b[0]; p[6][1] = a[1]; p[6][2] = b[2];
    p[7][0] = b[0]; p[7][1] = b[1]; p[7][2] = b[2];
    p[8][0] = a[0]; p[8][1] = b[1]; p[8][2] = b[2];
    p[9][0] = a[0]; p[9][1] = a[1]; p[9][2] = b[2];
    for (i = 0; i < 10; i++) {
        PSMTXMultVec(arg2, p[i], p[i]);
    }
    primAddLineStrip(p[0], (void *)arg4, 10, 6, v);

#define ENT(i, j) \
    e = (Ent *)primAlloc(1); \
    if (e != NULL) { \
        e->f[0] = p[i][0]; e->f[1] = p[i][1]; e->f[2] = p[i][2]; \
        e->f[3] = p[j][0]; e->f[4] = p[j][1]; e->f[5] = p[j][2]; \
        e->w20 = arg4; e->w24 = arg4; e->b7 = 6; e->s4 = 0x17; \
        primAppend((u32 *)e); \
    }
    ENT(1, 6)
    ENT(2, 7)
    ENT(3, 8)
#undef ENT
    arg4 = (arg4 & 0xFFFFFF00) | ((arg4 >> 2) & 0x3F);
    v |= 0x16;
#define Q(k, i) q[k] = p[i][0]; q[k+1] = p[i][1]; q[k+2] = p[i][2];
    while (flags & 0x3F0000) {
        if (flags & 0x40000) {
            flags &= ~0x40000;
            Q(0,5) Q(3,6) Q(6,8) Q(9,7)
        } else if (flags & 0x20000) {
            flags &= ~0x20000;
            Q(0,0) Q(3,5) Q(6,3) Q(9,8)
        } else if (flags & 0x10000) {
            flags &= ~0x10000;
            Q(0,0) Q(3,1) Q(6,3) Q(9,2)
        } else if (flags & 0x80000) {
            flags &= ~0x80000;
            Q(0,1) Q(3,6) Q(6,2) Q(9,7)
        } else if (flags & 0x200000) {
            flags &= ~0x200000;
            Q(0,3) Q(3,2) Q(6,8) Q(9,7)
        } else if (flags & 0x100000) {
            flags &= ~0x100000;
            Q(0,0) Q(3,1) Q(6,5) Q(9,6)
        }
        primAddTriStrip(q, (void *)arg4, 0, 0, 0, 4, 0, 0, v);
    }
}

void dbgDrawCircle(s32 unused, f32 *p, s32 arg2, f32 a) {
    extern void *primAlloc(s32);
    extern void primAppend(u32 *);
    u8 *r = (u8 *)primAlloc(6);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(s32 *)(r + 0x14) = arg2;
        *(f32 *)(r + 0x18) = a;
        r[0x1C] = 0x20;
        r[7] = 6;
        *(s16 *)(r + 4) = 0x17;
        r[0x1D] = 0;
        *(s16 *)(r + 0x1E) = 0;
        primAppend((u32 *)r);
    }
}

void dbgDrawQuad(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void vecZero(f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void primAddLineStrip(void *, void *, s32, s32, s32);
    Vec3_ v[4];
    u32 i;
    for (i = 0; i < 4; i++) {
        vecZero((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    primAddLineStrip(v, arg2, 4, 6, 0x300);
}

extern void vecZero(f32 *);
extern void PSMTXMultVec(void *, f32 *, f32 *);
extern void primAddTriStrip(void *, void *, void *, void *, void *, u16, u32, s32, u16);
void dbgDrawTriangle(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void vecZero(f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void primAddTriStrip(void *, void *, s32, s32, s32, s32, s32, s32, s32);
    Vec3_ v[3];
    u32 i;
    s32 k = 0x300;
    for (i = 0; i < 3; i++) {
        vecZero((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 3; i++) {
        PSMTXMultVec(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    primAddTriStrip(v, arg2, 0, 0, 0, 3, 0, 0, k);
}

extern f32 lbl_802011A0;
extern f32 lbl_802011A4;
extern f64 lbl_802011A8;
extern f32 lbl_802011B0;
void dbgDrawDisc(s32 a0, void *a1, s32 a2, s32 a3, f32 off) {
    f32 mtx[14];
    V3 v[18];
    s32 list[18];
    f32 ang;
    int i;

    list[0] = a2;
    for (i = 1; i < 18; i++) list[i] = a3;
    vecZero((f32 *)v);
    ang = 0.0f;
    for (i = 0; i < 17; i++) {
        v[i + 1].x = 5.0 * SIN_DEG((s32)ang);
        v[i + 1].y = 0.0f;
        v[i + 1].z = 5.0 * COS_DEG((s32)ang);
        if (ang >= 360.0f) ang -= 360.0f;
        ang += 22.5f;
    }
    PSMTXCopy(a1, mtx);
    mtx[7] += off;
    for (i = 0; i < 18; i++) PSMTXMultVec(mtx, (f32 *)&v[i], (f32 *)&v[i]);
    primAddTriFan(v, list, 0, 0, 0, 18, 0, 0, 0x216);
    for (i = 0; i < 16; i++) primAddLine((f32 *)v, (f32 *)&v[i + 1], a3, a3, 6, 0x17);
}

void textRomSetFlags(s32 arg0) {
    extern s32 lbl_801FF714;
    lbl_801FF714 = (lbl_801FF714 & 0x3F & ~0xFFFFFFC0) | (arg0 & 0xFFFFFFC0);
}

void romFontLoad(s32 arg0) {
    extern s32 lbl_801FF714;
    extern u8 *lbl_801FF718;
    extern void *lbl_801FF71C;
    extern s32 lbl_801FF720;
    extern s32 lbl_801FF724;
    extern u16 OSGetFontEncode();
    extern void OSLoadFont(void *, void *);
    extern s32 OSInitFont(void *);
    void *var_r30;

    romFontFree();
    if (!(lbl_801FF714 & 0x30)) {
        lbl_801FF714 &= 0xFFFFFFF0;
        lbl_801FF714 |= arg0;
        if (arg0 != 0) {
            if (OSGetFontEncode() == 1) {
                lbl_801FF718 = (u8 *)heapAlloc(lbl_801A8760, 0x90EE4);
                var_r30 = (void *)heapAlloc(lbl_801A8760, 0x4D000);
            } else {
                lbl_801FF718 = (u8 *)heapAlloc(lbl_801A8760, 0x10120);
                var_r30 = (void *)heapAlloc(lbl_801A8760, 0x3000);
            }
            if ((lbl_801FF718 != NULL) && (var_r30 != NULL)) {
                OSLoadFont(lbl_801FF718, var_r30);
                lbl_801FF724 = ((s32) *(u16 *)(lbl_801FF718 + 0x10) / 2) * *(u16 *)(lbl_801FF718 + 0x12);
                lbl_801FF720 = lbl_801FF724 << 8;
                lbl_801FF71C = (void *)heapAlloc(lbl_801A8760, lbl_801FF720);
                if (lbl_801FF71C == NULL) {
                    heapFree(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                } else {
                    lbl_801FF714 |= 0x20;
                }
            }
            if (var_r30 == NULL) {
                if (lbl_801FF718 != NULL) {
                    heapFree(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                }
            } else {
                heapFree(lbl_801A8760, (s32)var_r30);
            }
        } else {
            lbl_801FF71C = NULL;
            if (OSGetFontEncode() == 1) {
                lbl_801FF718 = (u8 *)heapAlloc(lbl_801A8760, 0x120F00);
            } else {
                lbl_801FF718 = (u8 *)heapAlloc(lbl_801A8760, 0x20120);
            }
            if (lbl_801FF718 != NULL) {
                if (OSInitFont(lbl_801FF718) == 0) {
                    heapFree(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                    return;
                }
                lbl_801FF714 |= 0x10;
            }
        }
    }
}

void fn_800AFCDC(void) {

}

s32 romFontFree(void) {
    extern void heapFree(void *, void *);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF714;
    extern void *lbl_801FF718;
    extern void *lbl_801FF71C;
    if (!(lbl_801FF714 & 0x100)) {
        if (lbl_801FF718 != NULL) {
            heapFree(lbl_801A8760, lbl_801FF718);
            lbl_801FF718 = NULL;
        }
        if (lbl_801FF71C != NULL) {
            heapFree(lbl_801A8760, lbl_801FF71C);
            lbl_801FF71C = NULL;
        }
        lbl_801FF714 &= 0xFFFFFFCF;
        return 0;
    }
    return 1;
}

extern void texSetTevMode(s32);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTexGens(s32);
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void GXLoadTexObj(void *, s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
extern u8 *lbl_801FF718;
void textRomSetup(s32 arg0, s32 arg1) {
    u8 sp40[0x20];
    u8 sp10[0x30];

    if (lbl_801FF718 != NULL) {
        GXSetNumTexGens(1);
        PSMTXIdentity(&sp10);
        GXLoadTexMtxImm(&sp10, 0x1E, 1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        GXInitTexObj(&sp40, arg0, *(u16 *)(lbl_801FF718 + 0x10), *(u16 *)(lbl_801FF718 + 0x12), *(u16 *)(lbl_801FF718 + 0x18), 0, 0, 0);
        GXInitTexObjLOD(&sp40, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
        GXLoadTexObj(&sp40, 0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        texSetTevMode(arg1);
        return;
    }
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    texSetTevMode(0xF);
}

extern u32 lbl_801FF728;
void textRomSetTexture(u32 arg0, s32 arg1) {
    u8 sp40[0x20];
    u8 sp10[0x30];

    if (lbl_801FF728 != arg0) {
        lbl_801FF728 = arg0;
        if (lbl_801FF718 != NULL) {
            GXSetNumTexGens(1);
            PSMTXIdentity(&sp10);
            GXLoadTexMtxImm(&sp10, 0x1E, 1);
            GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
            GXInitTexObj(&sp40, arg0, *(u16 *)(lbl_801FF718 + 0x1E), *(u16 *)(lbl_801FF718 + 0x20), *(u16 *)(lbl_801FF718 + 0x18), 0, 0, 0);
            GXInitTexObjLOD(&sp40, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(&sp40, 0);
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            texSetTevMode(arg1);
            return;
        }
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        texSetTevMode(0xF);
    }
}

static inline Glyph *textGetGlyph(S800B0598 *ctx) {
    return ctx->i3C;
}

/* scale from the font's own cell width to the text's character width */
static inline f32 textGetWidthRatio(S800B0598 *ctx) {
    return (f32)ctx->c4C / (f32)*(u16 *)(lbl_801FF718 + 0xC);
}

void textDrawRomString(S800B0598 *ctx, u8 *s, s32 arg2) {
    extern u8 *lbl_801FF718;
    extern u32 lbl_801FF714;
    extern u8 *lbl_801FF71C;
    extern s32 lbl_801FF724;
    extern s32 lbl_801FF750;
    extern S8Vec2 lbl_801FECEC[4];
    extern void GXSetCurrentMtx(s32);
    extern void HSD_CObjGetViewingMtx(s32, void *);
    extern f32 textMeasureRomString(u8 *, s8, s8, u32, f32 *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern u8 *OSGetFontTexel(u8 *, u8 *, s32, s32, s32 *);
    extern u8 *OSGetFontTexture(u8 *, s32 *, s32 *, s32 *, s32 *);
    extern void textRomSetup(u8 *, s32);
    extern void textRomSetTexture(s32, s32);
    extern void GXBegin(s32, s32, s32);
    extern void DCFlushRange(void *, u32);
    extern void *memset(void *, s32, u32);
    u8 first;
    S8Vec2 *tex;
    s32 width;
    f32 m[3][4];
    f32 size[2];
    s32 image;
    s32 x;
    s32 y;
    S8Vec2 uv[4];
    f32 ratio;
    s16 adv;
    Glyph *glyph;
    S8Vec2 *fullUv;
    u8 ch;

    if (lbl_801FF718 != NULL) {
        GXSetCurrentMtx(0);
        HSD_CObjGetViewingMtx(arg2, m);
        first = 1;
        ratio = textGetWidthRatio(ctx);
        while ((ch = *s) != 0) {
            if ((ctx->flags & 2) && first) {
                ctx->w = textMeasureRomString(s, ctx->c4C, ctx->c4D, ctx->flags, size);
                first = 0;
            }
            switch (ch) {
            case 13:
            case 10:
                first = 1;
                s++;
                ctx->w = ctx->f30;
                ctx->y += (f32)ctx->c4D;
                break;
            default:
                m[0][3] = ctx->w;
                m[1][3] = ctx->y;
                m[2][3] = (f32)ctx->c4E - 128.0f;
                GXLoadPosMtxImm(m, 0);
                if (lbl_801FF714 & 0xF) {
                    if (lbl_801FF71C != NULL) {
                        memset(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0, lbl_801FF724);
                        s = OSGetFontTexel(s, lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0, 6, &width);
                        textRomSetup(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0);
                        DCFlushRange(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, lbl_801FF724);
                        tex = NULL;
                        lbl_801FF750++;
                    }
                } else {
                    f32 u, v, w, h;
                    s = OSGetFontTexture(s, &image, &x, &y, &width);
                    u = 128.0f * ((f32)x / (f32)*(u16 *)(lbl_801FF718 + 0x1E));
                    v = 128.0f * ((f32)y / (f32)*(u16 *)(lbl_801FF718 + 0x20));
                    w = 128.0f * ((f32)*(u16 *)(lbl_801FF718 + 0x10) / (f32)*(u16 *)(lbl_801FF718 + 0x1E));
                    h = 128.0f * ((f32)*(u16 *)(lbl_801FF718 + 0x12) / (f32)*(u16 *)(lbl_801FF718 + 0x20));
                    uv[0].x = u;
                    uv[0].y = v;
                    uv[1].x = u + w;
                    uv[1].y = v;
                    uv[2].x = u + w;
                    uv[2].y = v + h;
                    uv[3].x = u;
                    uv[3].y = v + h;
                    textRomSetTexture(image, 0);
                    tex = uv;
                }
                glyph = textGetGlyph(ctx);
                GXBegin(0x80, 0, 4);
                fullUv = lbl_801FECEC;
                if (lbl_801FF714 & 0xF) {
                    int i;
                    for (i = 0; i < 4; i++, fullUv++) {
                        GXPosition2s8_(glyph->pos[i].x, glyph->pos[i].y);
                        GXWGFifoF.u32 = glyph->color;
                        GXTexCoord2s8_(fullUv->x, fullUv->y);
                    }
                } else {
                    int i;
                    for (i = 0; i < 4; i++) {
                        GXPosition2s8_(glyph->pos[i].x, glyph->pos[i].y);
                        GXWGFifoF.u32 = glyph->color;
                        GXTexCoord2s8_(tex[i].x, tex[i].y);
                    }
                }
                if (ctx->flags & 1) {
                    adv = (f32)width * ratio;
                } else {
                    adv = ctx->c4C;
                }
                ctx->w += (f32)adv;
                break;
            case 32:
                if (ctx->flags & 1) {
                    adv = 10.0f * ratio;
                } else {
                    adv = ctx->c4C;
                }
                s++;
                ctx->w += (f32)adv;
                break;
            }
        }
    }
}

u8 *OSGetFontWidth(u8 *, s32 *);
f32 textMeasureRomString(u8 *arg0, s8 arg1, s8 arg2, u32 arg3, f32 *arg4) {
    extern S800B0598 *lbl_801FF710;
    extern u8 *lbl_801FF718;
    S800B0598 s;
    s32 tmp;
    s32 more;
    S800B0598 *saved;
    S800B0598 *ctx;
    f32 maxW;
    f32 maxH;
    f32 ratio;
    f32 z;
    s16 adv;

    if (lbl_801FF718 == NULL) {
        return 0.0f;
    }
    more = 1;
    ctx = &s;
    maxW = maxH = z = 0.0f;
    initTextCtxFont(ctx, arg1, arg2, arg3, 0);
    saved = lbl_801FF710;
    lbl_801FF710 = ctx;
    ratio = (f32) ctx->c4C / (f32) *(u16 *)(lbl_801FF718 + 0xC);
    while (*arg0 != 0 && more != 0) {
        if (maxW < ctx->w) {
            maxW = ctx->w;
        }
        switch (*arg0) {
        case 13:
        case 10:
            ctx->w = ctx->f30;
            ctx->y += (f32) ctx->c4D;
            if (maxH < ctx->y) {
                maxH = ctx->y;
            }
            more = 0;
            arg0++;
            break;
        default:
            arg0 = OSGetFontWidth(arg0, &tmp);
            if (ctx->flags & 1) {
                adv = (f32) tmp * ratio;
            } else {
                adv = ctx->c4C;
            }
            ctx->w += (f32) adv;
            break;
        case 32:
            if (ctx->flags & 1) {
                adv = 10.0f * ratio;
            } else {
                adv = ctx->c4C;
            }
            arg0++;
            ctx->w += (f32) adv;
            break;
        }
    }
    if (maxW < ctx->w) {
        maxW = ctx->w;
    }
    lbl_801FF710 = saved;
    arg4[0] = maxW;
    arg4[1] = maxH;
    return (640.0f - maxW) / 2.0f;
}
