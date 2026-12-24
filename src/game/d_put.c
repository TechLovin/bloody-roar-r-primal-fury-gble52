/* 0x800A3C58-0x800B083C. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

typedef struct TextCtx {
    s32 f0;
    s32 f4;
    s32 flags;
    f32 x;
    f32 y;
    f32 x0;
    f32 z;
    s32 pad[5];
    s8 sx;
    s8 sy;
    s8 pad2;
    u8 font;
} TextCtx;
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

typedef struct EffPool { u8 pad0[0x64]; u8 *base; u8 *cur; s32 used; } EffPool;
typedef struct EffNode { struct EffNode *next; u16 flags; u8 active; u8 hi; f32 pos[3]; u32 *dataA; f32 *dataB; f32 f1C; f32 f20; u8 b24; u16 h26; s32 w28; } EffNode;

static inline void *EffAlloc(EffPool *pool, u32 size) {
    u8 *p = pool->cur;
    if ((u32)(pool->cur + size - pool->base) > 0x40000) {
        return NULL;
    }
    pool->cur += size;
    pool->used = pool->cur - pool->base;
    return p;
}

typedef struct EffIdTable { u16 cap; u16 count; u32 *vals; u16 *ids; } EffIdTable;
typedef struct EffQueue { void *head[8]; void *tail[8]; } EffQueue;
typedef struct EffHeap { u8 *base; u8 *cur; s32 used; s32 count; } EffHeap;

/* 0x801AEEC0: this file's .bss, addressed from one pooled base */
static EffIdTable sEffIdTable;
static EffQueue sEffQueue;
static u32 sEffFonts[6];
static EffHeap sEffHeap;

static inline u8 *EffHeapBump(u8 *base, u8 **curp, u32 size) {
    u8 *cur = *curp;
    u8 *end = cur + size;
    if ((u32)(end - base) > 0x40000) {
        return NULL;
    }
    *curp = end;
    sEffHeap.used = *curp - sEffHeap.base;
    return cur;
}

static inline void *EffHeapAlloc(u32 size) {
    return EffHeapBump(sEffHeap.base, &sEffHeap.cur, size);
}

static inline void *EffHeapAllocA(EffHeap *heap, u32 size) {
    u8 **curp = &heap->cur;
    u8 *cur = *curp;
    u8 *end = cur + size;
    if ((u32)(end - heap->base) > 0x40000) {
        return NULL;
    }
    *curp = end;
    heap->used = *curp - heap->base;
    return cur;
}

static inline void *EffHeapAllocB(EffHeap *heap, u32 size) {
    u8 *cur;
    u8 *end;
    u8 **curp = &heap->cur;
    end = *curp + size;
    cur = *curp;
    if ((u32)(end - heap->base) > 0x40000) {
        cur = NULL;
    } else {
        *curp = end;
        heap->used = *curp - heap->base;
    }
    return cur;
}

typedef struct EffList { u32 flags; EffNode *head0; EffNode *tail0; EffNode *head1; EffNode *tail1; } EffList;
typedef struct { s16 r, g, b, a; } T8_800A;
typedef struct { u8 r, g, b, a; } T4_800A;
void GXSetTevColorS10(int, T8_800A);
void GXSetTevKColor(int, T4_800A);

extern void PSMTXConcat(void *, void *, void *);
void fn_800ABDBC(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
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
    s32 i3C;
    s32 i40;
    s32 i44;
    s32 i48;
    s8 c4C;
    s8 c4D;
    s8 c4E;
    s8 c4F;
} S800B0598;
extern f32 cos(f32);
extern f32 sin(f32);

static inline u32 *fn_800AB49C_alloc(u8 *pool, u32 size) {
    u32 *curp = (u32 *)(pool + 0x68);
    u32 base = *(u32 *)(pool + 0x64);
    u32 cur = *curp;
    u32 end = cur + size;
    if (end - base > 0x40000) {
        return 0;
    }
    *curp = end;
    *(u32 *)(pool + 0x6C) = *curp - *(u32 *)(pool + 0x64);
    *(s32 *)(pool + 0x70) += 1;
    return (u32 *)cur;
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
typedef struct Args800AB8D0 {
    f32 *v8;
    u16 count;
    u8 unk7;
    u16 flags;
    u32 fl;
} Args800AB8D0;

static inline u32 *fn_800AB8D0_alloc(u32 size) {
    extern Pool800AB8D0 lbl_801AEEC0;
    u32 cur = lbl_801AEEC0.cur;
    u32 end = cur + size;
    if (end - lbl_801AEEC0.start > 0x40000) {
        return 0;
    }
    lbl_801AEEC0.cur = end;
    lbl_801AEEC0.used = lbl_801AEEC0.cur - lbl_801AEEC0.start;
    return (u32 *)cur;
}

static inline u32 Pool800AB8D0_used(Pool800AB8D0 *p, u32 end) {
    return end - p->start;
}

static inline void *Pool800AB8D0_alloc(Pool800AB8D0 *p, u32 *curp, u32 size) {
    u32 cur = *curp;
    u32 end = cur + size;
    if (Pool800AB8D0_used(p, end) > 0x40000) {
        return NULL;
    }
    *curp = end;
    p->used = Pool800AB8D0_used(p, *curp);
    return (void *)cur;
}

static inline void *EffHeapTake(u32 size) {
    u8 *cur = sEffHeap.cur;
    u8 *end = cur + size;
    if ((u32)(end - sEffHeap.base) > 0x40000) {
        return NULL;
    }
    sEffHeap.cur = end;
    sEffHeap.used = sEffHeap.cur - sEffHeap.base;
    return cur;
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

extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern void fn_800A6CD8(s32, s32);
extern void fn_800A6050(s32);
extern void PSMTXConcat(void *, void *, void *);
typedef struct Pool800A5C { u8 pad[0xC]; u8 *head[8]; u8 **tail[8]; u8 pad4C[0x18]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800A5C;
typedef struct Ent800A5C { u8 *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800A5C;

static inline u8 *Pool800A5C_alloc(Pool800A5C *p) {
    u8 **pc = &p->cur;
    u8 *s = p->start;
    u8 *r = *pc;
    u8 *n = r + 0x30;
    if ((u32)(n - s) > 0x40000) {
        return NULL;
    }
    *pc = n;
    p->used = *pc - p->start;
    p->count++;
    return r;
}

void fn_800B7A10(f32 *out, f32 *in);
typedef union { u8 u8; u16 u16; s16 s16; u32 u32; f32 f32; } GXWGPipeF;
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

static inline void GXColor1u32_(u32 clr) {
    GXWGFifoF.u32 = clr;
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

static inline s32 effUsesSecondList(void) {
    extern EffList *lbl_801FF70C;
    return lbl_801FF70C != NULL ? (lbl_801FF70C->flags & 1) : 0;
}

static inline void effLineSetup(u8 prev) {
    void fn_800A497C(s32, s32, s32, s32, s32);
    if (prev != 1 && prev != 2 && prev != 6) {
        fn_800A497C(0, 0, 0, 0, 0);
    }
}

static inline void effLineBegin(u8 *node, void *mtx, u8 prev) {
    void GXLoadPosMtxImm(void *, s32);
    effLineSetup(prev);
    GXLoadPosMtxImm(mtx, 0);
    GXSetLineWidth(node[7], 5);
}

typedef struct EffMesh { struct EffMesh *next; u16 flags; u8 active; u8 hi; f32 *pos; u32 *colors; f32 *uv; u16 count; u16 h16; s32 w18; f32 *rot; f32 *scale; } EffMesh;


typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
typedef struct UnkObj800A6 { u8 pad[0x14]; u32 color; } UnkObj800A6;
typedef struct SndBuf711 { u8 pad[0x2C]; u8 *cur; } SndBuf711;

static inline void SndBuf711_put16(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    q[1] = v;
    q[0] = v >> 8;
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put16s(SndBuf711 **pb, s32 v) {
    u8 *q = (*pb)->cur;
    u32 hi = (u32)v >> 8;
    u8 lo = v;
    q[1] = lo;
    q[0] = hi;
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put16x(SndBuf711 **pb, s16 v) {
    u8 *q = (*pb)->cur;
    q[1] = v;
    q[0] = (u16)v >> 8;
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put16w(SndBuf711 **pb, s32 v) {
    s32 t = (s16)v;
    u32 lo = t & 0xFF;
    u32 hi = (u32)t >> 8;
    u8 *q = (*pb)->cur;
    q[1] = lo;
    q[0] = hi;
    (*pb)->cur = q + 2;
}

static inline void SndBuf711_put32(SndBuf711 **pb, u32 v) {
    u8 *q = (*pb)->cur;
    q[3] = v;
    q[2] = v >> 8;
    q[1] = v >> 16;
    q[0] = v >> 24;
    (*pb)->cur = q + 4;
}

typedef struct SndObj { u8 pad0[8]; u32 flags; u8 pad1[0x33 - 0xC]; u8 unk33; u8 pad34; u8 unk35; u8 unk36; u8 unk37; } SndObj;
typedef struct SndSub68D8 { u8 p0[2]; u8 b2; u8 p3; u8 b4; u8 b5; u8 p6; u8 b7; s32 w8; } SndSub68D8;
typedef struct SndO68D8 { void *unk0; s32 unk4; s32 unk8; f32 unkC; f32 unk10; f32 unk14; f32 unk18; s32 unk1C; SndSub68D8 *unk20; void *unk24; void *unk28; void *unk2C; u8 unk30; u8 unk31; u8 unk32; u8 unk33; u8 unk34; u8 unk35; u8 unk36; u8 unk37; } SndO68D8;
void fn_800A6868(u8);
void fn_800AFAA4(s32 arg0);
void fn_800AFAB8(s32 arg0);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
extern s32 GObj_Create(s32, s32, s32);
extern void fn_801631CC(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_800A5AC4(s32, s32);
extern f32 *lbl_801FF46C;
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
typedef struct { f32 x, y, z; } Vec3_;
extern u8 lbl_801A8D78[];
extern void PSMTXIdentity(void *);
extern void __assert(void *, int, void *);
extern void PSMTXCopy(void *, void *);
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
extern u8 lbl_801FAEA0[];
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800083A0(void *arg0);
extern void fn_800077F8(void *, s32);
extern void PSMTXCopy(void *dst, void *src);
extern void fn_80013B80(void);
extern void fn_80013BC4(void);
extern M2C_UNK GObj_InitUserData(void *, s32, void *, void *);
void fn_80013B80(void);
void fn_80013BC4(void);
void PSMTXIdentity(void *);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern void fn_800B1C18(s16);
extern void *memset(void *, int, u32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
void PSVECScale(void *, void *, f32);
void HSD_CObjSetupViewingMtx(void *);
extern void *HSD_CObjGetViewingMtxPtr();
extern u8 lbl_8020000B;
extern void strcpy(void *, u32 *);
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5FDC(s32 a);
void fn_800A6050(s32 arg0);
void fn_800A60AC(f32 farg0);
void fn_800A60C0(f32 farg0);
void fn_800AEDB8(void *, void *, f32);
extern s32 *fn_80007F88(s32, void *, s32);
void fn_800A3C58(s32 arg0, s32 arg1) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern char lbl_801AEEC0[];
    extern void fn_800B3510(void);
    extern s32 fn_80007870(void *, s32);
    extern void fn_800A58DC(void *, s32);
    extern void fn_800A59F8(void *);
    extern void fn_800AABD0(void);
    extern void fn_800AB394(void);
    extern void fn_800A671C(void);
    extern s32 fn_800AAA18(s32);
    extern void fn_800AA594(s32, s32, s32);
    extern void fn_800AA5EC(s32, s32, s32, s32);
    extern void fn_800AA4D4(s32);
    extern void fn_800AEB08(s32);
    extern s32 fn_8001A3C4(void *, s32);
    extern void fn_800A678C(s32, s32, s32, void *);
    extern void fn_800A5A24(s32, s32);
    extern void fn_800A51E4(s32);
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void fn_800B1CEC(void);
    extern void fn_800083A0(void);
    extern void fn_800AFAB8(s32);
    char *h = lbl_801AEEC0;
    char *b = lbl_80196940;
    s32 *p;
    s32 i;
    s32 t;
    fn_800B3510();
    t = fn_80007870(lbl_801A8760, 0x40000);
    *(s32 *)(h + 0x68) = t;
    *(s32 *)(h + 0x64) = t;
    *(s32 *)(h + 0x6C) = 0;
    *(s32 *)(h + 0x70) = 0;
    fn_800A58DC(h, arg0);
    fn_800A59F8(h + 0x4C);
    fn_800AABD0();
    fn_800AB394();
    fn_800A671C();
    i = 0;
    p = (s32 *)(b + 0x1C4);
    do {
        *p = fn_800AAA18(i + 1);
        switch (i) {
        case 1:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0x140, 0);
            break;
        case 2:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0, 0xF0);
            break;
        case 3:
            fn_800AA594(*p, i + 1, 1);
            fn_800AA5EC(*p, i + 1, 0x140, 0xF0);
            break;
        }
        i++;
        p++;
    } while (i < 4);
    fn_800AA4D4(0x3000);
    fn_800AEB08(1);
    if (!(arg1 & 0xF)) {
        s32 u = fn_8001A3C4(b + 0x2F4, 0x800);
        fn_800A678C(0, u, 0x100800, b + 0x14);
        fn_800A5A24(u, 0x8000);
    }
    fn_800A51E4(4);
    {
        s32 *q = fn_80007F88(0x13, fn_800B1CEC, 0x50);
        *q = 0;
    }
    fn_800083A0();
    if (arg1 & 0x30) {
        if (arg1 & 0x10) {
            fn_800AFAB8(0);
            return;
        }
        fn_800AFAB8(1);
    }
}

void fn_800A3E4C(void) {
    extern s32 lbl_801AEEC0[];
    extern u8 lbl_80196AF4[];
    extern s32 lbl_801FF708;
    extern void fn_800A5DA8(void);
    extern void fn_800A6734(void);
    extern void fn_800AB404(void);
    lbl_801AEEC0[0x1A] = lbl_801AEEC0[0x19];
    lbl_801AEEC0[0x1B] = 0;
    lbl_801AEEC0[0x1C] = 0;
    fn_800A5DA8();
    fn_800A6734();
    lbl_801FF708 = 0;
    fn_800AB404();
    *(s32 *)(lbl_80196AF4 + 0xC) = 0;
}

extern void *fn_800A51E4(s32);
extern s32 fn_800AFCE0(void);
extern void fn_800A5994(u8 *);
extern void fn_800AABD0(void);
extern void fn_800AB394(void);
extern void fn_800A6728(void);
extern s32 fn_800B15EC(s32);
extern void fn_800B1CC0(void);
void fn_800A3EA8(void) {
    typedef struct { u8 pad[0x64]; u32 f64; s32 f68; s32 f6C; s32 f70; } BlkA;
    typedef struct { u8 pad[0x1C4]; s32 f1C4; s32 f1C8; s32 f1CC; s32 f1D0; } BlkB;
    extern BlkA lbl_801AEEC0;
    extern BlkB lbl_80196940;
    s32 pad[4];
    BlkB *b = &lbl_80196940;
    BlkA *a = &lbl_801AEEC0;
    if (a->f64 != 0U) {
        fn_800077F8(lbl_801A8760, a->f64);
    }
    a->f68 = 0;
    a->f64 = 0;
    a->f6C = 0;
    a->f70 = 0;
    fn_800A5994((u8 *)a);
    fn_800AABD0();
    fn_800AB394();
    fn_800A6728();
    fn_800B15EC(0xB000);
    fn_800B15EC(0x4000);
    b->f1C4 = 0;
    b->f1C8 = 0;
    b->f1CC = 0;
    b->f1D0 = 0;
    fn_800A51E4(0xE);
    fn_800B1C18(2);
    fn_800B1CC0();
    fn_800AFCE0();
}

extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXSetArray(s32, s32, u8);
void fn_800A3F68(s32 *p) {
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

void fn_800A3FF8(void) {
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
void fn_800A4460(s32 arg0_, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 arg0 = arg0_;
    s32 y, x;
    f32 c0 = lbl_80201140, c1 = lbl_80201144, c2 = lbl_80201148, c3 = lbl_8020114C;
    f64 c4 = lbl_80201150, c5 = lbl_80201158;
    f32 c6 = lbl_80201160, c7 = lbl_80201164, c8 = lbl_8020116C, c9 = lbl_80201168;
    for (y = 0; y < 0x3C; y++) {
        s32 yh = (y >> 2) << 8;
        s32 yl = (y & 3) << 2;
        for (x = 0; x < 0x40; x++) {
            f32 fx, fy, len, scale, s;
            u8 *p;
            if (arg0 <= 2) {
                fy = (f32)y / c2 - c1;
                fx = (f32)x * c0 - c1;
            } else {
                fx = (f32)x * c0 * cos(farg3);
                fy = ((f32)y / c2) * sin(farg3);
            }
            if (c3 != fx || c3 != fy) {
                len = fx * fx + fy * fy;
                if (len > c3) {
                    volatile f32 v;
                    f64 r = __frsqrte(len);
                    r = c4 * r * -(((f64) len * (r * r)) - c5);
                    r = c4 * r * -(((f64) len * (r * r)) - c5);
                    r = c4 * r * -(((f64) len * (r * r)) - c5);
                    v = (f32) ((f64) len * r);
                    len = v;
                }
                s = c6 / len;
                fx *= s;
                fy *= s;
                scale = len;
            } else {
                s = c3;
                scale = s;
            }
            if (arg0 == 2) {
                scale = c7 * s;
            }
            s = sin(scale * farg1 + farg0);
            p = &lbl_801AEF60[(yh | yl | ((x >> 2) << 4) | (x & 3)) * 2];
            p[0] = (s8)(c8 * (farg2 * (fx * s)) + c9);
            p[1] = (s8)(c8 * (farg2 * (fy * s)) + c9);
        }
    }
    DCFlushRange(lbl_801AEF60, 0x1E00);
}

void fn_800A4700(s32 arg0) {
    extern char lbl_801AEEC0[];
    extern char lbl_80196940[];
    extern u8 lbl_801A8D78[];
    extern s32 lbl_801FF700;
    extern f32 lbl_801FF72C;
    extern u32 lbl_801FF730;
    extern f32 lbl_80201178, lbl_8020117C;
    extern void fn_800A4460(s32, f32, f32, f32, f32);
    extern void GXSetIndTexMtx(s32, void *, s32, f32);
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
    f32 m[12];
    f32 q[6];
    f32 tmp[12];
    char *b = lbl_80196940;
    char *a = lbl_801AEEC0;
    f32 *p;

    GXInitTexObj(a + 0x74, (s32)(a + 0xA0), 0x40, 0x3C, 3, 0, 0, 0);
    GXInitTexObjLOD(a + 0x74, 1, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
    GXLoadTexObj(a + 0x74, 1);
    p = (f32 *)(b + 0x384);
    fn_800A4460((s32) *(f32 *)(b + 0x348), lbl_801FF72C, *(f32 *)(b + 0x370), *p, *(f32 *)(b + 0x3AC));
    GXSetNumIndStages(1);
    GXSetIndTexOrder(0, 0, 1);
    GXSetIndTexCoordScale(0, 3, 3);
    GXSetTevIndWarp(0, 0, 1, 0, 2);
    PSMTXIdentity(m);
    q[0] = m[0];
    q[1] = m[1];
    q[2] = m[2];
    q[3] = m[4];
    q[4] = m[5];
    q[5] = m[6];
    GXSetIndTexMtx(2, q, 1, m[5]);
    GXSetTexCoordGen2(0, 0, 4, 0x1E, 0, 0x7D);
    GXSetNumTexGens(2);
    if (arg0 != 0) {
        PSMTXIdentity(m);
        PSMTXTrans(tmp, lbl_80201178, lbl_8020114C, lbl_8020114C);
        PSMTXConcat(tmp, m, m);
    } else {
        PSMTXIdentity(m);
    }
    GXLoadTexMtxImm(m, 0x1E, 0);
    lbl_801FF72C -= lbl_8020117C;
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

void fn_800A497C(u32 arg0, s32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    typedef struct O { u32 n; s32 type; u32 f8; u32 c; u32 d; u16 cnt; u16 pad; s32 tbl[1]; } O;
    extern void fn_800A3FF8(void);
    extern void fn_800A4700(s32);
    extern s32 fn_800A51E4(s32);
    extern void fn_800A537C(s32);
    extern s32 fn_800E828C(void);
    extern u16 fn_800E82A4(void);
    extern u16 fn_800E82AC(void);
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
        fn_800A537C(arg1);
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
            fn_800A537C(arg1);
            GXInitTexObj(sp44, fn_800A51E4(0xB), 0x280, 0x1E0, 4, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            return;
        case 0x20:
            GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
            GXSetNumTexGens(1);
            GXInvalidateTexAll();
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            fn_800A537C(arg1);
            GXInitTexObj(sp44, fn_800A51E4(0xC), 0x280, 0x1E0, 0, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            return;
        case 0x30:
            GXSetTexCoordGen2(0, 0, 4, 0x3C, 0, 0x7D);
            GXSetNumTexGens(1);
            GXInvalidateTexAll();
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            fn_800A537C(arg1);
            GXInitTexObj(sp44, fn_800E828C(), fn_800E82A4(), fn_800E82AC(), 6, 0, 0, 0);
            GXInitTexObjLOD(sp44, 5, 1, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 0);
            fn_800A4700(1);
            return;
        case 0x40:
            fn_800A3FF8();
            GXInitTexObj(sp44, fn_800E828C(), fn_800E82A4(), fn_800E82AC(), 6, 0, 0, 0);
            GXInitTexObj(sp44, fn_800E828C(), fn_800E82A4(), fn_800E82AC(), 1, 0, 0, 0);
            GXInitTexObjLOD(sp44, 0, 0, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp44, 1);
            c = (u16)((s32)fn_800E82AC() / 2);
            b = (u16)((s32)fn_800E82A4() / 2);
            GXInitTexObj(sp24, fn_800E828C() + fn_800E82A4() * fn_800E82AC(), b, c, 3, 0, 0, 0);
            GXInitTexObjLOD(sp24, 0, 0, 0, 0, 0, lbl_8020114C, lbl_8020114C, lbl_8020114C);
            GXLoadTexObj(sp24, 0);
            return;
        }
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        fn_800A537C(0xF);
    }
}

s32 fn_800A5B60(u16 arg0);
s32 fn_800A518C(u16 arg0, u32 arg1) {
    u32 *p = (u32 *)fn_800A5B60(arg0);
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
void *fn_800A51E4(s32 arg0) {
    void *ret = 0;
    switch (arg0) {
    case 0:
    case 4:
        lbl_801FF734 = (void *)fn_80007870(lbl_801A8760, GXGetTexBufferSize(0x280, 0x1E0, 4, 0, 0));
        lbl_801FF738 = (void *)fn_80007870(lbl_801A8760, GXGetTexBufferSize(0x280, 0x1E0, 0, 0, 0));
        break;
    case 6:
    case 7:
        if (lbl_801FF734 != 0) {
            GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
            GXSetTexCopyDst(0x280, 0x1E0, 4, 0);
            GXCopyTex(lbl_801FF734, 0);
            ret = lbl_801FF734;
        } else {
            break;
        }
        break;
    case 8:
        if (lbl_801FF738 != 0) {
            GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
            GXSetTexCopyDst(0x280, 0x1E0, 0, 0);
            GXCopyTex(lbl_801FF738, 0);
            ret = lbl_801FF738;
        } else {
            break;
        }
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
        if (lbl_801FF734 != 0) {
            fn_800077F8(lbl_801A8760, (s32)lbl_801FF734);
            lbl_801FF734 = 0;
        }
        if (lbl_801FF738 != 0) {
            fn_800077F8(lbl_801A8760, (s32)lbl_801FF738);
            lbl_801FF738 = 0;
        }
        break;
    }
    return ret;
}

void fn_800A537C(s32 arg0) {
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

void fn_800A561C(u32 arg, s32 arg1) {
    M2C_UNK GXSetChanAmbColor(M2C_UNK, void *);
    M2C_UNK GXSetChanMatColor(M2C_UNK, void *);
    M2C_UNK GXSetNumChans(M2C_UNK);
    M2C_UNK GXSetChanCtrl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetAlphaCompare(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetBlendMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetColorUpdate(M2C_UNK);
    M2C_UNK GXSetAlphaUpdate(M2C_UNK);
    M2C_UNK GXSetZMode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZCompLoc(M2C_UNK);
    extern s32 lbl_801FF700;
    extern s32 lbl_80201180;
    extern s32 lbl_80201184;
    u8 arg0;
    s32 temp_r30;
    s32 t;
    fn_800A561C_S sp14;
    s32 sp10;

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
    t = lbl_80201184;
    sp14.a = lbl_80201180;
    sp14.b = t;
    GXSetChanAmbColor(4, &sp14);
    sp10 = sp14.b;
    GXSetChanMatColor(4, &sp10);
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

void fn_800A58DC(S800A58DC *p, u16 n) {
    s32 pad[4];
    p->unk0 = n;
    p->unk2 = 0;
    p->unk4 = (void *)fn_80007870(lbl_801A8760, n << 2);
    p->unk8 = (void *)fn_80007870(lbl_801A8760, n << 1);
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

void fn_800A5994(u8 *p) {
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, *(s32 *)(p + 4));
    fn_800077F8(lbl_801A8760, *(s32 *)(p + 8));
    *(u16 *)(p + 0) = 0;
    *(u16 *)(p + 2) = 0;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 8) = 0;
}

void fn_800A59F8(u8 *p) {
    *(s32 *)(p + 0) = 0;
    *(u8 *)(p + 9) = 0x80;
    *(u8 *)(p + 8) = 0x80;
    *(s32 *)(p + 0x10) = 0;
    *(s32 *)(p + 4) = 0;
    *(u8 *)(p + 0xD) = 0x80;
    *(u8 *)(p + 0xC) = 0x80;
    *(s32 *)(p + 0x14) = 0;
}

s32 fn_800A5A24(u32 arg0, u16 arg1) {
    extern IdTable800A lbl_801AEEC0;
    IdTable800A *t = &lbl_801AEEC0;
    u32 i;
    u16 *p;
    if (arg0 != 0 && arg1 != 0) {
        if (t->count < t->cap) {
            p = t->ids;
            for (i = 0; i < t->count; i++, p++) {
                if (arg1 == *p) return 2;
            }
            t->vals[i] = arg0;
            t->ids[i] = arg1;
            t->count++;
            return 0;
        }
        return 1;
    }
    return -1;
}

#pragma push
#pragma scheduling off
s32 fn_800A5AC4(s32 arg0, s32 arg1) {
    extern IdTable800A lbl_801AEEC0;
    IdTable800A *t = &lbl_801AEEC0;
    if ((u32)arg0 != 0 && (u16)arg1 != 0) {
        u16 *cnt = &t->count;
        u16 *ids = t->ids;
        u32 n = *cnt;
        u32 i = 0;
        for (; i < n; i++) {
            if ((u16)arg1 == ids[i]) break;
        }
        if (i == n) {
            if (n >= t->cap) return 1;
            ids[i] = arg1;
            (*cnt)++;
        }
        t->vals[i] = arg0;
        return 0;
    }
    return -1;
}
#pragma pop

s32 fn_800A5B60(u16 arg0) {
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

s32 fn_800A5BB8(s32 arg0, u32 arg1) {
    extern s32 lbl_801AEEC0[];
    s32 *g = lbl_801AEEC0;
    s32 *p = &g[0x68 / 4];
    s32 start = g[0x64 / 4];
    s32 base = *p;
    s32 end = base + arg0;
    if ((u32)(end - start) > 0x40000) {
        return 0;
    }
    *p = end;
    g[0x6C / 4] = *p - g[0x64 / 4];
    if (arg1 != 0) {
        g[0x70 / 4]++;
    }
    return base;
}

void fn_800A5C18(void) {

}

u8 *fn_800A5C1C(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern Pool800A5C lbl_801AEEC0;
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    Pool800A5C *p = &lbl_801AEEC0;
    Ent800A5C *e;
    u8 **t;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    if (arg0 > 7) {
        arg0 = 7;
    }
    t = p->tail[arg0];
    if (t != NULL) {
        e = (Ent800A5C *)Pool800A5C_alloc(p);
        *t = (u8 *)e;
    } else {
        e = (Ent800A5C *)Pool800A5C_alloc(p);
        p->head[arg0] = (u8 *)e;
    }
    if (e != NULL) {
        p->tail[arg0] = (u8 **)e;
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
            e->f24 = lbl_8020114C;
            e->f28 = lbl_8020114C;
            e->f2C = lbl_8020114C;
        }
    }
    return (u8 *)e;
}

void fn_800A5D7C(u32 arg0) {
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

void fn_800A5DA8(void) {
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

void fn_800A5ED8(s32 arg0, s32 arg1) {
    extern u8 *lbl_801FF704;
    lbl_801FF704 = fn_800A5C1C(arg1, 0);
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0;
    }
}

extern u8 *fn_800A5C1C(u32, u32);
void fn_800A5F34(s16 arg0, s32 arg1) {
    extern u8 *lbl_801FF704;
    lbl_801FF704 = fn_800A5C1C(arg1, 0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

void fn_800A5F90(s8 a, s8 b, s8 c) {
    extern Unk800A5 *lbl_801FF704;
    Unk800A5 *p = lbl_801FF704;
    if (p != NULL) {
        p->unk1D = a;
        p->unk1E = b;
        p->unk1F = c;
    }
}

void fn_800A5FAC(s16 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags = a;
    }
}

void fn_800A5FC0(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags &= a;
    }
}

void fn_800A5FDC(s32 a) {
    extern Unk800A5 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        lbl_801FF704->flags |= a;
    }
}

void fn_800A5FF8(s8 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s8 *)((u8 *)lbl_801FF704 + 7) = arg0;
    }
}

void fn_800A600C(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 8) = arg0;
        *(s16 *)(p + 0xA) = arg1;
    }
}

void fn_800A6024(s16 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s16 *)((u8 *)lbl_801FF704 + 0xC) = arg0;
    }
}

void fn_800A6038(s16 arg0, s16 arg1) {
    extern u8 *lbl_801FF704;
    u8 *p = lbl_801FF704;
    if (p != NULL) {
        *(s16 *)(p + 0x10) = arg0;
        *(s16 *)(p + 0x12) = arg1;
    }
}

void fn_800A6050(s32 arg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(s32 *)((u8 *)lbl_801FF704 + 0x14) = arg0;
    }
}

void fn_800A6064(u8 arg0, u8 arg1, u8 arg2) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (arg0 << 24) | (arg1 << 16) | (arg2 << 8) | (c & 0xFF);
    }
}

void fn_800A608C(u8 arg0) {
    extern UnkObj800A6 *lbl_801FF704;
    UnkObj800A6 *o = lbl_801FF704;
    if (o != NULL) {
        u32 c = o->color;
        o->color = (c & ~0xFF) | arg0;
    }
}

void fn_800A60AC(f32 farg0) {
    extern void *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)((u8 *)lbl_801FF704 + 0x20) = farg0;
    }
}

void fn_800A60C0(f32 farg0) {
    extern u8 *lbl_801FF704;
    if (lbl_801FF704 != NULL) {
        *(f32 *)(lbl_801FF704 + 0x2C) = farg0;
    }
    if (lbl_801FF704 != NULL) {
        *(u16 *)(lbl_801FF704 + 4) |= 0x800;
    }
}

void fn_800A60EC(s32 arg0, f32 farg0) {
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

void fn_800A6150(f32 *arg0) {
    extern u8 *lbl_801FF704;
    void *fn_800A5BB8(s32, s32);
    u8 *p = lbl_801FF704;
    f32 pad[2];
    if (p != NULL) {
        if (*(u16 *)(p + 4) & 0x2000) {
            *(f32 **)(p + 0x18) = fn_800A5BB8(0x20, 0);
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

void fn_800A6218(void) {
    extern s32 lbl_801FF704;
    lbl_801FF704 = 0;
}

void fn_800A6224(void *arg0, u32 arg1) {
    extern IdTable800A lbl_801AEEC0;
    extern u32 lbl_801FF700;
    extern f32 lbl_80201160;
    extern f32 lbl_80201168;
    extern f32 lbl_80201188;
    extern void fn_800A561C(u8, s32);
    extern void fn_800B0AD8(void *, f32, f32, f32);
    extern void fn_800B0AE8(void *, void *);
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
    u32 color;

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
    if (obj->scale != lbl_8020114C && w != 0 && h != 0) {
        fn_800A497C((u32)grp, obj->unk7, x, obj->unk1E, obj->unk1F);
        if ((u8)obj->flags != 0) {
            fn_800A561C((u8)obj->flags, -1);
        } else if (!(lbl_801FF700 & 0x80)) {
            fn_800A561C(0x16, 1);
        }
        PSMTXIdentity(sp24);
        PSMTXIdentity(sp54);
        if (obj->flags & 0xE00) {
            if ((obj->flags & 0x200) && obj->rx != lbl_8020114C) {
                PSMTXRotRad(sp24, 0x78, lbl_80201188 * obj->rx);
                PSMTXConcat(sp54, sp24, sp54);
            }
            if ((obj->flags & 0x400) && obj->ry != lbl_8020114C) {
                PSMTXRotRad(sp24, 0x79, lbl_80201188 * obj->ry);
                PSMTXConcat(sp54, sp24, sp54);
            }
            if ((obj->flags & 0x800) && obj->rz != lbl_8020114C) {
                PSMTXRotRad(sp24, 0x7A, lbl_80201188 * obj->rz);
                PSMTXConcat(sp54, sp24, sp54);
            }
        }
        if (lbl_80201160 != obj->scale) {
            PSMTXScale(sp24, obj->scale, obj->scale, obj->scale);
            PSMTXConcat(sp54, sp24, sp54);
        }
        HSD_CObjGetViewingMtx(arg1, sp24);
        if (obj->flags & 0x4000) {
            fn_800B0AD8(sp54, (f32)obj->x, (f32)obj->y, -(HSD_CObjGetFar(arg1) - lbl_80201168) + (f32)obj->z);
        } else {
            fn_800B0AD8(sp54, (f32)obj->x, (f32)obj->y, (f32)obj->z);
        }
        PSMTXConcat(sp24, sp54, sp24);
        fn_800B0AE8(sp24, sp54);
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
            u0 = lbl_8020114C;
            u1 = lbl_80201160;
            v0 = u0;
            v1 = u0;
            u2 = u1;
            v2 = u1;
            u3 = u0;
            v3 = u1;
        }
        GXBegin(0x80, 0, 4);
        GXPosition2s16_(x, y);
        color = obj->color;
        GXWGFifoF.u32 = color;
        GXTexCoord2f32_(u0, v0);
        GXPosition2s16_(w, y);
        GXWGFifoF.u32 = color;
        GXTexCoord2f32_(u1, v1);
        GXPosition2s16_(w, h);
        GXWGFifoF.u32 = color;
        GXTexCoord2f32_(u2, v2);
        GXPosition2s16_(x, h);
        GXWGFifoF.u32 = color;
        GXTexCoord2f32_(u3, v3);
    }
}

void fn_800A671C(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void fn_800A6728(void) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
}

void fn_800A6AD4(void);
void fn_800A6734(void) {
    extern SndObj *lbl_801FF710;
    #define P ((S800A58DC *)lbl_801FF710)
    if (lbl_801FF710 != NULL) {
        P->unk2C = P->unk28;
        P->unkC = *(f32 *)&P->unk14;
        P->unk10 = *(f32 *)&P->unk18;
        P->unk1C = 0;
        fn_800A6AD4();
    }
    #undef P
}

void fn_800A678C(u8 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern SndObj *lbl_801FF710;
    extern u32 lbl_801AEEC0[];
    u8 *e = (u8 *)lbl_801AEEC0;
    u8 b;
    if (lbl_801FF710 == NULL) {
        return;
    }
    if (arg0 >= 2) {
        arg0 = 0;
    }
    b = arg2 >> 16;
    e += arg0 * 4;
    *(s32 *)(e + 0x4C) = arg1;
    e[0x54] = 0x80 / b;
    e[0x55] = 0x80 / (u8)(arg2 >> 8);
    e[0x56] = b;
    e[0x57] = arg2;
    *(s32 *)(e + 0x5C) = arg3;
}

void fn_800A67E8(u32 arg0) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->flags & 0x30) {
            lbl_801FF710->flags &= arg0;
            if (!(lbl_801FF710->flags & 0x30)) {
                fn_800A6868(lbl_801FF710->unk33);
            }
        } else {
            lbl_801FF710->flags &= arg0;
        }
    }
}

void fn_800A684C(u32 arg0) {
    extern SndObj *lbl_801FF710;
    if (lbl_801FF710 != NULL) {
        lbl_801FF710->flags |= arg0;
    }
}

void fn_800A6868(u8 arg0) {
    extern SndObj *lbl_801FF710;
    extern s32 lbl_801FF728;
    extern u32 lbl_801AEF0C[];
    if (lbl_801FF710 != NULL) {
        if (arg0 >= 2) {
            arg0 = 0;
        }
        lbl_801FF710->unk33 = arg0;
        fn_800A497C(lbl_801AEF0C[arg0], 0x10, lbl_801FF710->unk35, lbl_801FF710->unk36, lbl_801FF710->unk37);
        lbl_801FF728 = 0;
    }
}

void fn_800A68D8(SndO68D8 *arg0, s32 arg1) {
    extern SndO68D8 *lbl_801FF710;
    extern u8 lbl_80196940[], lbl_80196B74[];
    extern f32 lbl_8020114C;
    extern void *fn_80007870(void *, s32);
    extern void *memset(void *, int, u32);
    f32 z;
    lbl_801FF710 = arg0;
    if (arg1 != 0) {
        arg0->unk0 = fn_80007870(lbl_801A8760, arg1);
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
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->unk20 != NULL) {
            lbl_801FF710->unk20->b4 = 0x10;
            lbl_801FF710->unk20->b2 = 0x10;
            lbl_801FF710->unk20->b7 = 0x10;
            lbl_801FF710->unk20->b5 = 0x10;
        }
        lbl_801FF710->unk30 = 0x10;
        lbl_801FF710->unk31 = 0x10;
        lbl_801FF710->unk32 = 0;
    }
    if (lbl_801FF710 != NULL) {
        if (lbl_801FF710->unk20 != NULL) {
            lbl_801FF710->unk20->w8 = -1;
        }
    }
}

void fn_800A6A30(u32 *p) {
    extern s32 lbl_801FF710;
    lbl_801FF710 = 0;
    if (*p != 0) {
        fn_800077F8(lbl_801A8760, *p);
    }
    fn_800077F8(lbl_801A8760, (s32)p);
}

s32 fn_800A6A88(u8 *arg0, u8 arg1) {
    s32 r = 0;
    s32 i;
    u8 n = arg1;
    if (n > 4) {
        n = 4;
    }
    for (i = 0; i < n; ) {
        if (i != 0) {
            r <<= 8;
        }
        r |= *arg0;
        i++;
        arg0++;
    }
    return r;
}

void fn_800A6AD4(void) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur = 0;
        }
    }
}

#pragma push
#pragma scheduling off
void fn_800A6B0C(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    u8 *q;
    u8 *q2;
    u8 b2;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        q = *(u8 **)(lbl_801FF710 + 0x2C);
        if (q != NULL) {
            *(u8 **)(lbl_801FF710 + 0x2C) = q + 1;
            *q = 0x81;
            b2 = arg0 >> 8;
            q2 = *(u8 **)(lbl_801FF710 + 0x2C);
            q2[3] = arg0;
            q2[2] = b2;
            q2[1] = arg0 >> 16;
            q2[0] = arg0 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = q2 + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = *(u8 **)(lbl_801FF710 + 0x2C);
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}
#pragma pop

void fn_800A6BB0(const char *arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    extern int strlen(const char *);
    extern void strcpy(void *, const char *);
    s32 pad[2];
    u32 p;
    u32 len;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        len = strlen(arg0);
        *lbl_801FF710->cur++ = 0x9D;
        p = (u32)lbl_801FF710->cur;
        strcpy((void *)p, arg0);
        lbl_801FF710->cur = (u8 *)(len + (u32)lbl_801FF710->cur) + 1;
        *lbl_801FF710->cur++ = 0x81;
        q = lbl_801FF710->cur;
        q[3] = p;
        q[2] = p >> 8;
        q[1] = p >> 16;
        q[0] = p >> 24;
        lbl_801FF710->cur = q + 4;
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
            q = lbl_801FF710->cur;
            if (q != NULL) {
                *q = 0;
            }
        }
    }
}

void fn_800A6CD8(s32 arg0, s32 arg1) {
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

void fn_800A711C(u8 arg0, u8 arg1, u8 arg2) {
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

void fn_800A71CC(u8 arg0, u8 arg1) {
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

void fn_800A7268(u8 arg0) {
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

#pragma push
#pragma scheduling off
void fn_800A72F0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (((u32 *)lbl_801A8D78)[15] == 0 && lbl_801FF710 != NULL) {
        u8 *p = lbl_801FF710->cur;
        if (p != NULL) {
            lbl_801FF710->cur = p + 1;
            *p = 0x86;
            SndBuf711_put32(&lbl_801FF710, arg1);
            *(u32 *)lbl_801FF710->cur = arg2;
            lbl_801FF710->cur += 4;
            SndBuf711_put32(&lbl_801FF710, arg3);
            if (((u32 *)lbl_801A8D78)[15] == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}
#pragma pop

void fn_800A73DC(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u32 *flag = (u32 *)(lbl_801A8D78 + 0x3C);
    u8 *q;
    if (*flag == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x87;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 16;
            q[1] = arg0 >> 8;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            if (*flag == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7480(u8 arg0, u8 arg1, u8 arg2) {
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

void fn_800A7530(u8 arg0) {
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

void fn_800A75B8(u8 arg0) {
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

void fn_800A7640(u8 arg0, u8 arg1, u8 arg2) {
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

void fn_800A76F0(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            u32 a, b;
            *lbl_801FF710->cur++ = 0x8B;
            a = arg0;
            b = arg1;
            p = lbl_801FF710->cur;
            p[1] = a & 0xFF;
            p[0] = (a >> 8) & 0xFFFFFF;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = b & 0xFF;
            p[0] = (b >> 8) & 0xFFFFFF;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A77B4(s16 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    u8 *p;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9E;
            p = lbl_801FF710->cur;
            p[1] = arg0 & 0xFF;
            p[0] = (arg0 >> 8) & 0xFF;
            lbl_801FF710->cur = p + 2;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7850(u8 arg0) {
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

void fn_800A78D8(u8 arg0) {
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

void fn_800A7960(u8 arg0) {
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

#pragma push
#pragma scheduling off
void fn_800A79E8(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u32 *flag = (u32 *)(lbl_801A8D78 + 0x3C);
    u8 *p;
    if (*flag == 0 && lbl_801FF710 != NULL) {
        p = lbl_801FF710->cur;
        if (p != NULL) {
            lbl_801FF710->cur = p + 1;
            *p = 0x8F;
            p = lbl_801FF710->cur;
            p[3] = arg0;
            p[2] = arg0 >> 8;
            p[1] = arg0 >> 16;
            p[0] = arg0 >> 24;
            lbl_801FF710->cur = p + 4;
            if (*flag == 0 && lbl_801FF710 != NULL) {
                p = lbl_801FF710->cur;
                if (p != NULL) {
                    *p = 0;
                }
            }
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling off
void fn_800A7A8C(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        u8 **pp = &lbl_801FF710->cur;
        if (*pp != NULL) {
            u8 *p = *pp;
            *pp = p + 1;
            *p = 0x90;
            SndBuf711_put32(&lbl_801FF710, arg0);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                u8 *q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}
#pragma pop

#pragma push
#pragma scheduling off
void fn_800A7B30(u32 arg0) {
    extern struct { u8 pad[0x2C]; u8 *cur; } *lbl_801FF710;
    u8 *p;
    u8 *q;
    u8 b1;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        p = lbl_801FF710->cur;
        if (p != NULL) {
            lbl_801FF710->cur = p + 1;
            *p = 0x91;
            b1 = arg0 >> 8;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = b1;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                p = lbl_801FF710->cur;
                if (p != NULL) {
                    *p = 0;
                }
            }
        }
    }
}
#pragma pop

void fn_800A7BD4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x93;
            SndBuf711_put16x(&lbl_801FF710, arg0);
            SndBuf711_put16x(&lbl_801FF710, arg1);
            SndBuf711_put16x(&lbl_801FF710, arg2);
            SndBuf711_put16x(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A7CE0(u32 arg0, s16 arg1, s16 arg2) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u32 *f = (u32 *)lbl_801A8D78;
    u8 *q;
    u8 *p;
    f += 15;
    if (*f == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            u32 a = arg1;
            u32 b = arg2;
            *lbl_801FF710->cur++ = 0x94;
            q = lbl_801FF710->cur;
            q[3] = arg0;
            q[2] = arg0 >> 8;
            q[1] = arg0 >> 16;
            q[0] = arg0 >> 24;
            lbl_801FF710->cur = q + 4;
            p = lbl_801FF710->cur;
            p[1] = a;
            p[0] = a >> 8;
            lbl_801FF710->cur = p + 2;
            p = lbl_801FF710->cur;
            p[1] = b;
            p[0] = b >> 8;
            lbl_801FF710->cur = p + 2;
            if (*f == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

#pragma push
#pragma scheduling off
void fn_800A7DD0(u32 arg0, u32 arg1) {
    typedef struct { u8 pad[0x2C]; u8 *cur; } Fn7DD0Buf;
    extern u8 lbl_801A8D78[];
    extern Fn7DD0Buf *lbl_801FF710;
    #define PUT(v) { u8 *p; u8 b2 = (v) >> 8; u8 b1 = (v) >> 16; u8 b0 = (v) >> 24; p = lbl_801FF710->cur; p[3] = (v); p[2] = b2; p[1] = b1; p[0] = b0; lbl_801FF710->cur = p + 4; }
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        u8 *q = lbl_801FF710->cur;
        lbl_801FF710->cur = q + 1;
        *q = 0x95;
        PUT(arg0);
        PUT(arg1);
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur = 0;
        }
    }
    #undef PUT
}
#pragma pop

#pragma push
#pragma scheduling off
void fn_800A7EA4(u32 arg0, u32 arg1) {
    typedef struct { u8 pad[0x2C]; u8 *cur; } Fn7DD0Buf;
    extern u8 lbl_801A8D78[];
    extern Fn7DD0Buf *lbl_801FF710;
    #define PUT(v) { u8 b2 = (v) >> 8; u8 *p = lbl_801FF710->cur; p[3] = (v); p[2] = b2; p[1] = (v) >> 16; p[0] = (v) >> 24; lbl_801FF710->cur = p + 4; }
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
        u8 *q = lbl_801FF710->cur;
        lbl_801FF710->cur = q + 1;
        *q = 0x96;
        PUT(arg0);
        PUT(arg1);
        if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL && lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur = 0;
        }
    }
    #undef PUT
}
#pragma pop

#pragma push
#pragma scheduling off
void fn_800A7F78(u32 arg0, u32 arg1) {
    extern u8 lbl_801A8D78[];
    extern u8 *lbl_801FF710;
    u32 *flag = (u32 *)(lbl_801A8D78 + 0x3C);
    u8 *p;
    if (*flag == 0 && lbl_801FF710 != NULL) {
        u8 **wp = (u8 **)(lbl_801FF710 + 0x2C);
        if (*wp != NULL) {
            p = (*wp)++;
            *p = 0x97;
            p = *(u8 **)(lbl_801FF710 + 0x2C);
            p[3] = arg0; p[2] = arg0 >> 8; p[1] = arg0 >> 16; p[0] = arg0 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = p + 4;
            p = *(u8 **)(lbl_801FF710 + 0x2C);
            p[3] = arg1; p[2] = arg1 >> 8; p[1] = arg1 >> 16; p[0] = arg1 >> 24;
            *(u8 **)(lbl_801FF710 + 0x2C) = p + 4;
            if (*flag == 0 && lbl_801FF710 != NULL) {
                p = *(u8 **)(lbl_801FF710 + 0x2C);
                if (p != NULL) {
                    *p = 0;
                }
            }
        }
    }
}
#pragma pop

void fn_800A804C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x98;
            SndBuf711_put16w(&lbl_801FF710, arg0);
            SndBuf711_put16w(&lbl_801FF710, arg1);
            SndBuf711_put16w(&lbl_801FF710, arg2);
            SndBuf711_put16w(&lbl_801FF710, arg3);
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

void fn_800A8158(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    u8 *q;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x99;
            if (arg0 < 0) arg0 = 0;
            if (arg2 < 0) arg2 = 0;
            q = lbl_801FF710->cur;
            q[1] = arg0;
            q[0] = arg0 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg1 & 0xFF;
            q[0] = arg1 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg2 & 0xFF;
            q[0] = arg2 >> 8;
            lbl_801FF710->cur = q + 2;
            q = lbl_801FF710->cur;
            q[1] = arg3 & 0xFF;
            q[0] = arg3 >> 8;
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

void fn_800A8278(s16 arg0, s16 arg1) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9A;
            SndBuf711_put16s(&lbl_801FF710, arg0);
            SndBuf711_put16s(&lbl_801FF710, arg1);
            lbl_801FF710->cur += 0x14;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                if (lbl_801FF710->cur != NULL) {
                    *lbl_801FF710->cur = 0;
                }
            }
        }
    }
}

void fn_800A834C(void) {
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

void fn_800A83C0(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6) {
    extern u8 lbl_801A8D78[];
    extern SndBuf711 *lbl_801FF710;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
        if (lbl_801FF710->cur != NULL) {
            *lbl_801FF710->cur++ = 0x9C;
            SndBuf711_put16(&lbl_801FF710, arg0);
            SndBuf711_put16(&lbl_801FF710, arg1);
            SndBuf711_put16(&lbl_801FF710, arg2);
            SndBuf711_put32(&lbl_801FF710, arg3);
            SndBuf711_put16(&lbl_801FF710, arg4);
            SndBuf711_put16(&lbl_801FF710, arg5);
            *lbl_801FF710->cur++ = arg6 >> 16;
            *lbl_801FF710->cur++ = arg6 >> 8;
            *lbl_801FF710->cur++ = arg6;
            if (*(u32 *)(lbl_801A8D78 + 0x3C) == 0 && lbl_801FF710 != NULL) {
                u8 *q = lbl_801FF710->cur;
                if (q != NULL) {
                    *q = 0;
                }
            }
        }
    }
}

unsigned char *fn_800A857C(void *arg0, unsigned char *arg1, unsigned char arg2, int arg3)
{
    return arg1 + 1;
}

void fn_800A99E4(void *arg0, u8 *arg1, s32 arg2) {
    typedef struct Q { u8 b[0x14]; } Q;
    typedef struct P { u8 pad0[0x20]; Q *q; u8 pad1[0x11]; u8 u33; u8 pad2; u8 u35; u8 pad3; u8 u37; } P;
    typedef struct T { u8 pad0[8]; u32 flags; f32 x; f32 y; f32 x14; u8 pad1[8]; Q *q; u8 pad2[0xc]; s8 c30; s8 c31; s8 c32; u8 u33; } T;
    extern u8 lbl_801AEEC0[];
    extern u16 lbl_80196A34[];
    extern P *lbl_801FF710;
    extern f32 lbl_80201144;
    extern f32 lbl_80201168;
    extern f32 fn_800A9F00(u8 *, u8, u8, u8, void *);
    extern void fn_800A497C(u32, s32, u8, u8, u8);
    extern void GXBegin(s32, s32, s32);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void HSD_CObjGetViewingMtx(s32, void *);
    u8 first;
    u16 idx;
    u8 *s = arg1;
    u8 c;
    T *t = arg0;
    u8 *tbl = lbl_801AEEC0;
    u16 *font;
    f32 f29, f31;
    f32 m[3][4];
    f32 pad;
    f32 sp20[2];
    HSD_CObjGetViewingMtx(arg2, m);
    font = lbl_80196A34;
    f31 = lbl_80201168;
    f29 = lbl_80201144;
    first = 1;
    while ((c = *s) != 0) {
        if (c == 0xA5) c = 0x7F;
        if (c >= 0x80) break;
        if ((t->flags & 2) && first) {
            t->x = fn_800A9F00(s, t->c30, t->c31, t->u33, sp20);
            first = 0;
        }
        switch (c) {
        case 13:
        case 10:
            first = 1;
            t->x = t->x14;
            t->y = t->y + t->c31;
            break;
        case 32:
            if (t->flags & 1) {
                t->x = t->x + (s16)(f29 * t->c30);
            } else {
                t->x = t->x + t->c30;
            }
            break;
        default:
            idx = font[c - 0x20];
            if (c > 0x20) {
                if (lbl_801FF710 != NULL && lbl_801FF710->q != NULL) {
                    Q *q = lbl_801FF710->q;
                    u8 *e = tbl + lbl_801FF710->u33 * 4;
                    if (e[0x57] != 0) {
                        q->b[0x12] = 0;
                        lbl_801FF710->q->b[0xc] = 0;
                        lbl_801FF710->q->b[0xf] = 0;
                        lbl_801FF710->q->b[0xd] = 0;
                        lbl_801FF710->q->b[0x10] = 0x80;
                        lbl_801FF710->q->b[0xe] = 0x80;
                        lbl_801FF710->q->b[0x13] = 0x80;
                        lbl_801FF710->q->b[0x11] = 0x80;
                        fn_800A497C(*(u32 *)(tbl + lbl_801FF710->u33 * 4 + 0x4c), 0x10, lbl_801FF710->u35, (u8)idx, lbl_801FF710->u37);
                    } else {
                        u8 d = e[0x56];
                        u8 qu = (u8)idx / d;
                        u8 r = (u8)idx % d;
                        u8 v;
                        v = r * e[0x54];
                        q->b[0x12] = v;
                        lbl_801FF710->q->b[0xc] = v;
                        v = (r + 1) * tbl[lbl_801FF710->u33 * 4 + 0x54];
                        lbl_801FF710->q->b[0x10] = v;
                        lbl_801FF710->q->b[0xe] = v;
                        v = qu * tbl[lbl_801FF710->u33 * 4 + 0x55];
                        lbl_801FF710->q->b[0xf] = v;
                        lbl_801FF710->q->b[0xd] = v;
                        v = (qu + 1) * tbl[lbl_801FF710->u33 * 4 + 0x55];
                        lbl_801FF710->q->b[0x13] = v;
                        lbl_801FF710->q->b[0x11] = v;
                    }
                }
                if (t->flags & 1) {
                    u8 *w = *(u8 **)(tbl + t->u33 * 4 + 0x5c);
                    if (w != NULL) {
                        t->x = t->x - t->c30 * *(f32 *)(w + ((idx >> 5) & 0x7F8));
                    }
                }
                m[0][3] = t->x;
                m[1][3] = t->y;
                m[2][3] = t->c32 - f31;
                GXLoadPosMtxImm(m, 0);
                {
                    Q *p = t->q;
                    GXBegin(0x80, 0, 4);
                    *(volatile u8 *)0xCC008000 = p->b[0];
                    *(volatile u8 *)0xCC008000 = p->b[1];
                    *(volatile u32 *)0xCC008000 = *(u32 *)(p->b + 8);
                    *(volatile u8 *)0xCC008000 = p->b[0xc];
                    *(volatile u8 *)0xCC008000 = p->b[0xd];
                    *(volatile u8 *)0xCC008000 = p->b[2];
                    *(volatile u8 *)0xCC008000 = p->b[3];
                    *(volatile u32 *)0xCC008000 = *(u32 *)(p->b + 8);
                    *(volatile u8 *)0xCC008000 = p->b[0xe];
                    *(volatile u8 *)0xCC008000 = p->b[0xf];
                    *(volatile u8 *)0xCC008000 = p->b[4];
                    *(volatile u8 *)0xCC008000 = p->b[5];
                    *(volatile u32 *)0xCC008000 = *(u32 *)(p->b + 8);
                    *(volatile u8 *)0xCC008000 = p->b[0x10];
                    *(volatile u8 *)0xCC008000 = p->b[0x11];
                    *(volatile u8 *)0xCC008000 = p->b[6];
                    *(volatile u8 *)0xCC008000 = p->b[7];
                    *(volatile u32 *)0xCC008000 = *(u32 *)(p->b + 8);
                    *(volatile u8 *)0xCC008000 = p->b[0x12];
                    *(volatile u8 *)0xCC008000 = p->b[0x13];
                }
            }
            {
                u8 *w = *(u8 **)(tbl + t->u33 * 4 + 0x5c);
                if ((t->flags & 1) && w != NULL) {
                    t->x = t->c30 * *(f32 *)(w + ((idx >> 5) & 0x7F8) + 4) + t->x;
                } else {
                    t->x = t->x + t->c30;
                }
            }
            break;
        }
        s++;
    }
}

f32 fn_800A9F00(u8 *str, s8 sx, s8 sy, s32 flags, u8 font, f32 *out) {
    extern TextCtx *lbl_801FF710;
    extern u16 lbl_80196A34[];
    extern struct { u32 a[4]; f32 *tab; } lbl_801AEF0C[];
    extern f32 lbl_80201144;
    extern f32 lbl_8020114C;
    extern f32 lbl_8020118C;
    s32 pad[1];
    TextCtx ctx;
    TextCtx *p = &ctx;
    TextCtx *saved = lbl_801FF710;
    f32 maxx;
    f32 maxy;
    s32 go;
    u32 c;
    u16 g;
    f32 *tab;

    p->f0 = 0;
    p->f4 = 0;
    p->flags = flags;
    maxy = lbl_8020114C;
    maxx = maxy;
    p->z = maxy;
    p->x0 = maxy;
    p->y = maxy;
    p->x = maxy;
    p->pad[0] = 0;
    p->pad[1] = 0;
    p->pad[2] = 0;
    p->pad[3] = 0;
    p->pad[4] = 0;
    p->sx = sx;
    p->sy = sy;
    p->pad2 = 0;
    p->font = font;
    go = 1;
    lbl_801FF710 = p;
    while ((c = *str) != 0 && go) {
        if (maxx < p->x) maxx = p->x;
        if (c == 0xA5) c = 0x7F;
        if ((u8)c >= 0x80) break;
        switch ((u8)c) {
        case 13:
        case 10:
            p->x = p->x0;
            p->y = p->y + (f32)p->sy;
            if (maxy < p->y) maxy = p->y;
            go = 0;
            break;
        case 32:
            if (p->flags & 1) {
                p->x = p->x + (f32)(s16)(lbl_80201144 * (f32)p->sx);
            } else {
                p->x = p->x + (f32)p->sx;
            }
            break;
        default:
            g = lbl_80196A34[(u8)c - 32];
            if ((u8)c > 0x20 && (p->flags & 1)) {
                tab = lbl_801AEF0C[p->font].tab;
                if (tab != 0) {
                    p->x = p->x - (f32)p->sx * *(f32 *)((u8 *)tab + ((g >> 5) & 0x7F8));
                }
            }
            if ((p->flags & 1) && (tab = lbl_801AEF0C[p->font].tab) != 0) {
                p->x = p->x + (f32)p->sx * *(f32 *)((u8 *)tab + ((g >> 5) & 0x7F8) + 4);
            } else {
                p->x = p->x + (f32)p->sx;
            }
            break;
        }
        str++;
    }
    if (maxx < p->x) maxx = p->x;
    lbl_801FF710 = saved;
    out[0] = maxx;
    out[1] = maxy;
    return (lbl_8020118C - maxx) * lbl_80201144;
}

void fn_800AA1E4(char *arg0, unsigned int arg1) {
    extern char lbl_80196940[];
    extern char lbl_801AEEC0[];
    extern char lbl_801AEF0C[];
    extern int lbl_801FF700;
    extern char *lbl_801FF710;
    extern int lbl_801FF728;
    char *b = lbl_80196940;
    char *p;
    char *q;
    char *r;
    char *t;
    char *u;
    unsigned int i;
    char *tbl;
    unsigned char *s;
    unsigned char c;
    if (arg1 == 2) {
        t = *(char **)(arg0 + 0x2C);
        if (b + 0x1D4 != 0) {
            GXSetCullMode(0);
            GXClearVtxDesc();
            for (p = b + 0x1D4; *(int *)p != 0xFF; p += 0x18) {
                GXSetVtxDesc(*(int *)p, *(int *)(p + 4));
                GXSetVtxAttrFmt(0, *(int *)p, *(int *)(p + 8), *(int *)(p + 0xC), *(unsigned char *)(p + 0x10));
                if (*(int *)(p + 4) != 1) {
                    GXSetArray(*(int *)p, *(int *)(p + 0x14), *(unsigned short *)(p + 0x12) & 0xFF);
                }
            }
        }
        GXSetCurrentMtx(0);
        tbl = lbl_801AEEC0;
        for (i = 0; i < 8; i++, tbl += 4) {
            for (q = *(char **)(tbl + 0xC); q != 0; q = *(char **)q) {
                fn_800A6224(q, (int)HSD_CObjGetCurrent());
            }
            if (i == 2) {
                if (!(*(unsigned int *)(t + 8) & 4)) {
                    fn_800A51E4(6);
                    fn_800A51E4(8);
                    fn_800A51E4(9);
                }
            } else if (i == 4) {
                u = *(char **)(arg0 + 0x2C);
                s = *(unsigned char **)(u + 0x28);
                if (s != 0) {
                    DCFlushRange(s, *(int *)(u + 4));
                    fn_800A3F68((void *)*(int *)(u + 0x24));
                    GXSetCurrentMtx(0);
                    c = *(unsigned char *)(u + 0x33);
                    if (lbl_801FF710 != 0) {
                        if (c >= 2) {
                            c = 0;
                        }
                        lbl_801FF710[0x33] = c;
                        fn_800A497C(*(int *)(lbl_801AEF0C + c * 4), 0x10, *(unsigned char *)(lbl_801FF710 + 0x35), *(unsigned char *)(lbl_801FF710 + 0x36), *(unsigned char *)(lbl_801FF710 + 0x37));
                        lbl_801FF728 = 0;
                    }
                    fn_800A561C(0x16, -1);
                    while (*s != 0) {
                        s = (unsigned char *)fn_800A857C(u, s, 0, (int)HSD_CObjGetCurrent());
                    }
                }
                if (b + 0x1D4 != 0) {
                    GXSetCullMode(0);
                    GXClearVtxDesc();
                    for (r = b + 0x1D4; *(int *)r != 0xFF; r += 0x18) {
                        GXSetVtxDesc(*(int *)r, *(int *)(r + 4));
                        GXSetVtxAttrFmt(0, *(int *)r, *(int *)(r + 8), *(int *)(r + 0xC), *(unsigned char *)(r + 0x10));
                        if (*(int *)(r + 4) != 1) {
                            GXSetArray(*(int *)r, *(int *)(r + 0x14), *(unsigned short *)(r + 0x12) & 0xFF);
                        }
                    }
                }
            }
        }
        if (*(unsigned int *)(t + 8) & 4) {
            fn_800A51E4(7);
            fn_800A51E4(8);
            fn_800A51E4(9);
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

void fn_800AA4D4(s32 arg0) {
    extern u32 lbl_801FF710;
    extern s32 GObj_Create(s32, s32, s32);
    extern void fn_800A68D8(s32, s32);
    extern void GObj_InitUserData(s32, s32, void *, s32);
    extern void GObj_SetupGXLink(s32, void *, s32, s32);
    extern void HSD_GObj_SetupProc(s32, void *, s32);
    extern void fn_800AA1E4(char *, unsigned int);
extern char fn_800B1104[];
    s32 b, a;
    if (lbl_801FF710 == 0) {
        a = GObj_Create(0xB000, 0x28, 0xFF);
        b = fn_80007870(lbl_801A8760, 0x38);
        fn_800A68D8(b, arg0);
        GObj_InitUserData(a, 0xE3, (void *)fn_800A6A30, b);
        GObj_SetupGXLink(a, (void *)fn_800AA1E4, 0x3C, 0xF7);
        HSD_GObj_SetupProc(a, (void *)fn_800B1104, 0);
    }
}

void fn_800AA594(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = arg2;
    }
}

void fn_800AA5AC(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) | arg2);
    }
}

void fn_800AA5CC(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s32 *, 0) = (s32) (M2C_FIELD(temp_r3, s32 *, 0) & arg2);
    }
}

void fn_800AA5EC(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x2C);
    if ((s32) M2C_FIELD(temp_r3, s32 *, 4) == arg1) {
        M2C_FIELD(temp_r3, s16 *, 8) = arg2;
        M2C_FIELD(temp_r3, s16 *, 0xA) = arg3;
    }
}

void fn_800AA608(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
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

void fn_800AA658(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    extern void VIGetNextField();
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern u8 lbl_801FAEA0[];
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    u16 *g = (u16 *)lbl_801FAEA0;
    f32 sx = (f32)g[2] / (f32)g[7];
    f32 sy = (f32)g[3] / (f32)g[8];
    f32 x = (f32)arg0 * sx;
    f32 y = (f32)arg2 * sy;
    f32 w = (f32)arg1 * sx - x;
    f32 h = (f32)arg3 * sy - y;
    if (((u8 *)g)[0x18] != 0) {
        VIGetNextField();
        GXSetViewportJitter(x, y, w, h, lbl_8020114C, lbl_80201160);
    } else {
        GXSetViewport(x, y, w, h, lbl_8020114C, lbl_80201160);
    }
}

extern void fn_800B1104(void);
extern s32 fn_800B3660(char *, s32, s32);
void fn_800AA7D4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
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

void fn_800AA97C(s32 arg0) {
    extern char lbl_801A8760[];
    void fn_800077F8(void *, s32);
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800AA9A8(u8 *arg0) {
    extern s32 HSD_CObjSetCurrent(s32);
    extern void fn_8016351C(void *, s32);
    extern void HSD_CObjEndCurrent();
    extern void fn_800AB444(s32);
    extern void fn_800AEC00(void *);
    extern void fn_800AB470(s32);
    s32 pad[2];
    if (!(**(u32 **)(arg0 + 0x2c) & 1) && HSD_CObjSetCurrent(*(s32 *)(arg0 + 0x28)) != 0) {
        fn_8016351C(arg0, 7);
        HSD_CObjEndCurrent();
        fn_800AB444(1);
        fn_800AEC00(arg0);
        fn_800AB470(-2);
    }
}

s32 fn_800AAA18(s32 arg0) {
    s32 a[5] = {0, 0, 0, 0x43000000, 0};
    s32 b[5] = {0, 0, 0, 0, 0};
    s32 c[16] = {0, 3, 0x280, 0x1E0, 0x280, 0x1E0, 0, 0, 0, 0, 0x3DCCCCCD, 0x47000000, 0, 0x43F00000, 0, 0x44200000};
    s32 *p;
    s32 *h = (s32 *)GObj_Create(0x4000, 0, 0);
    s32 r = fn_800B3660((char *)c, (s32)a, (s32)b);
    fn_801631CC((s32)h, lbl_8020000B, r);
    p = (s32 *)fn_80007870(lbl_801A8760, 0xC);
    p[0] = 0;
    p[1] = arg0;
    ((s16 *)p)[5] = 0;
    ((s16 *)p)[4] = 0;
    GObj_InitUserData(h, 0xE0, fn_800AA97C, p);
    GObj_SetupGXLinkMax(h, fn_800AA9A8, 0x12);
    h[9] = 0;
    h[8] = 0x10000000;
    HSD_GObj_SetupProc(h, fn_800B1104, 0);
    return (s32)h;
}

typedef struct Pool800AA { u8 pad[0x64]; u8 *start; u8 *cur; s32 used; s32 count; } Pool800AA;
typedef struct Hdr800AA { u8 pad[0xC]; u8 *head; u8 **tail; } Hdr800AA;
typedef struct Ent800AA { u8 *next; s16 a; u8 b; u8 c; s16 d8; s16 dA; s16 dC; s16 dE; s16 d10; s16 d12; s32 d14; s32 d18; u8 d1C; u8 d1D; u8 d1E; u8 d1F; f32 f20; f32 f24; f32 f28; f32 f2C; } Ent800AA;
void fn_800AABD0(void) {
    extern s32 lbl_801FF704;
    extern s32 lbl_801FF708;
    lbl_801FF704 = 0;
    lbl_801FF708 = 0;
}

void fn_800AABE0(s32 arg0) {
    extern char lbl_801A8760[];
    extern s32 lbl_801FF708;
    extern void fn_800077F8(void *, s32);
    lbl_801FF708 = 0;
    fn_800077F8(lbl_801A8760, arg0);
}

#pragma push
#pragma opt_common_subs off
u8 *fn_800AAC14(u32 arg0) {
    extern u8 lbl_801A8D78[];
    extern Pool800AA lbl_801AEEC0;
    extern Hdr800AA *lbl_801FF708;
    extern f32 lbl_80201160;
    extern f32 lbl_8020114C;
    Ent800AA *e;
    Ent800AA *n;
    Hdr800AA *h;
    Pool800AA *p = &lbl_801AEEC0;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return NULL;
    }
    h = lbl_801FF708;
    if (h->tail != NULL) {
        n = (Ent800AA *)p->cur;
        if ((u32)((u8 *)n + 0x30 - p->start) > 0x40000) {
            n = NULL;
        } else {
            p->cur = (u8 *)n + 0x30;
            p->used = p->cur - p->start;
            p->count++;
        }
        e = n;
        *(Ent800AA **)h->tail = e;
    } else {
        n = (Ent800AA *)p->cur;
        if ((u32)((u8 *)n + 0x30 - p->start) > 0x40000) {
            n = NULL;
        } else {
            p->cur = (u8 *)n + 0x30;
            p->used = p->cur - p->start;
            p->count++;
        }
        e = n;
        h->head = (u8 *)e;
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
            e->f20 = lbl_80201160;
            e->f24 = lbl_8020114C;
            e->f28 = lbl_8020114C;
            e->f2C = lbl_8020114C;
        }
    }
    return (u8 *)e;
}
#pragma pop

void fn_800AAD70(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *fn_800AAC14();
    lbl_801FF704 = fn_800AAC14(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0;
    }
}

void fn_800AADC8(s16 arg0) {
    extern u8 *lbl_801FF704;
    extern u8 *fn_800AAC14();
    lbl_801FF704 = fn_800AAC14(0);
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 0xE) = arg0;
    }
    if (lbl_801FF704 != NULL) {
        *(s16 *)(lbl_801FF704 + 4) = 0x100;
    }
}

s32 fn_800AAE20(u8 *arg0) {
    extern u8 lbl_801FAEA0[];
    extern f32 lbl_8020114C;
    extern f32 lbl_80201160;
    extern s32 __cvt_fp2unsigned(f32);
    extern void VIGetNextField();
    extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
    extern void C_MTXPerspective(void *, f32, f32, f32, f32);
    extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    extern void GXSetProjection(void *, s32);
    extern void GXSetViewportJitter(f32, f32, f32, f32, f32, f32);
    extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern void GXSetScissor(s32, s32, s32, s32);
    extern void HSD_CObjSetupViewingMtx(void *);
    s32 var_r31;
    u8 sp18[0x40];
    f32 fx, fy, y, x, x2, y2, w, h, b;
    s32 r30, r29, r28, r27;
    u8 *p = lbl_801FAEA0;
    if (arg0 == NULL) {
        return 0;
    }
    fx = (f32)*(u16 *)(p + 4) / (f32)*(u16 *)(p + 0xE);
    fy = (f32)*(u16 *)(p + 6) / (f32)*(u16 *)(p + 0x10);
    x = *(f32 *)(arg0 + 0xC) * fx;
    y = *(f32 *)(arg0 + 0x14) * fy;
    x2 = *(f32 *)(arg0 + 0x10) * fx;
    y2 = *(f32 *)(arg0 + 0x18) * fy;
    w = x2 - x;
    h = y2 - y;
    if (p[0x18] != 0) {
        VIGetNextField();
        GXSetViewportJitter(x, y, w, h, lbl_8020114C, lbl_80201160);
    } else {
        GXSetViewport(x, y, w, h, lbl_8020114C, lbl_80201160);
    }
    y = *(u16 *)(arg0 + 0x20) * fy;
    y2 = *(u16 *)(arg0 + 0x22) * fy;
    b = y2 - y;
    fy = *(u16 *)(arg0 + 0x1C) * fx;
    x2 = *(u16 *)(arg0 + 0x1E) * fx;
    fx = x2 - fy;
    r27 = __cvt_fp2unsigned(b);
    r28 = __cvt_fp2unsigned(fx);
    r29 = __cvt_fp2unsigned(y);
    r30 = __cvt_fp2unsigned(fy);
    GXSetScissor(r30, r29, r28, r27);
    switch (arg0[0x50]) {
    case 1:
        var_r31 = 0;
        C_MTXPerspective(sp18, *(f32 *)(arg0 + 0x40), *(f32 *)(arg0 + 0x44), *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x3C));
        break;
    case 2:
        var_r31 = 0;
        C_MTXFrustum(sp18, *(f32 *)(arg0 + 0x40), *(f32 *)(arg0 + 0x44), *(f32 *)(arg0 + 0x48), *(f32 *)(arg0 + 0x4C), *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x3C));
        break;
    case 3:
        var_r31 = 1;
        C_MTXOrtho(sp18, *(f32 *)(arg0 + 0x40), *(f32 *)(arg0 + 0x44), *(f32 *)(arg0 + 0x48), *(f32 *)(arg0 + 0x4C), *(f32 *)(arg0 + 0x38), *(f32 *)(arg0 + 0x3C));
        break;
    }
    GXSetProjection(sp18, var_r31);
    HSD_CObjSetupViewingMtx(arg0);
    return 1;
}

void fn_800AB0BC(void *arg0, u32 arg1) {
    typedef struct Ent { s32 a; s32 b; s32 c; s32 d; u8 e; u8 pad; u16 f; s32 g; } Ent;
    typedef struct Sub { s32 x0; s32 key; } Sub;
    typedef struct Obj { char pad[0x28]; s32 v28; Sub *sub; } Obj;
    typedef struct Cmd { s32 id; s32 flags; s32 key; s32 arg; } Cmd;
    typedef struct Blk { char pad[0x1C4]; Obj *objs[4]; Ent ents[1]; } Blk;
    extern void fn_80013B80();
    extern void fn_80013BC4();
    extern void fn_800A6224(s32, s32);
    extern void fn_800AAE20(s32);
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
                fn_80013BC4();
                lbl_801FF74C = HSD_CObjGetCurrent();
                temp_r26 = (*var_r29)->v28;
                fn_800AAE20(temp_r26);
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
                fn_800A6224(c->arg, temp_r26);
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
                fn_80013B80();
                fn_800AAE20(lbl_801FF74C);
                }
            }
        }
        c->flags |= 1;
    }
}

void fn_800AB268(void *arg0) {
    extern void HSD_GObjFree(void *);
    s32 *q = *(s32 **)((u8 *)arg0 + 0x2C);
    if (q[1] & 1) {
        HSD_GObjFree(arg0);
    }
}

void fn_800AB298(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern u32 *lbl_801FF708;
    extern void fn_800AABE0();
    extern void fn_800AB0BC();
    extern void GObj_InitUserData();
    extern void HSD_GObj_SetupProc();
    extern void HSD_GObjFree();
    s32 h;
    u32 *p;
    if (lbl_801FF708 == NULL && (h = GObj_Create(0xB000, 0x28, 0xFF)) != 0) {
        p = (u32 *)fn_80007870(lbl_801A8760, 0x14);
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
            GObj_InitUserData(h, 0xE0, fn_800AABE0);
            GObj_SetupGXLink(h, fn_800AB0BC, arg0, arg1);
            HSD_GObj_SetupProc(h, fn_800AB268, 0);
            return;
        }
        HSD_GObjFree(h);
    }
}

void fn_800AB388(void) {
    extern s32 lbl_801FF708;
    lbl_801FF708 = 0;
}

void fn_800AB394(void) {
    extern char lbl_80196940[];
    extern s32 lbl_801FF70C;
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
}

void fn_800AB3B8(s32 arg0) {
    extern char lbl_80196940[];
    extern char lbl_801A8760[];
    extern s32 lbl_801FF70C;
    void fn_800077F8(void *, s32);
    lbl_801FF70C = 0;
    *(s32 *)(lbl_80196940 + 0x1B4) = 0;
    *(s32 *)(lbl_80196940 + 0x1B8) = 0;
    *(s32 *)(lbl_80196940 + 0x1BC) = 0;
    *(s32 *)(lbl_80196940 + 0x1C0) = 0;
    fn_800077F8(lbl_801A8760, arg0);
}

void fn_800AB404(void) {
    extern s32 *lbl_801FF70C;
    if (lbl_801FF70C != NULL) {
        lbl_801FF70C[2] = 0;
        lbl_801FF70C[1] = 0;
        lbl_801FF70C[4] = 0;
        lbl_801FF70C[3] = 0;
        lbl_801FF70C[0] &= ~1;
    }
}

s32 fn_800AB444(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C |= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

s32 fn_800AB470(s32 arg0) {
    extern s32 *lbl_801FF70C;
    if ((s32 *) lbl_801FF70C != NULL) {
        *lbl_801FF70C &= arg0;
        return *lbl_801FF70C;
    }
    return 0;
}

void *fn_800AB49C(s32 arg0_) {
    extern u32 lbl_801FF70C;
    extern u8 lbl_801AEEC0[];
    u8 *pool = lbl_801AEEC0;
    u8 arg0 = arg0_;
    u32 *p = 0;
    if (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
        return 0;
    }
    if (lbl_801FF70C != 0) {
        switch (arg0) {
        case 0: p = fn_800AB49C_alloc(pool, 0x28); break;
        case 1: p = fn_800AB49C_alloc(pool, 0x14); break;
        case 2: p = fn_800AB49C_alloc(pool, 0x30); break;
        case 3: p = fn_800AB49C_alloc(pool, 0x24); break;
        case 4: p = fn_800AB49C_alloc(pool, 0x24); break;
        case 5: p = fn_800AB49C_alloc(pool, 0x20); break;
        case 6: p = fn_800AB49C_alloc(pool, 0x2C); break;
        case 7: break;
        }
        if (p != 0) {
            p[0] = 0;
            *(u16 *)(p + 1) = 0;
            *((u8 *)p + 6) = arg0;
            *((u8 *)p + 7) = 0;
            return p;
        }
    }
    return 0;
}

void fn_800AB744(u32 *arg0) {
    extern u32 *lbl_801FF70C;
    if (lbl_801FF70C != NULL && arg0 != NULL) {
        if (lbl_801FF70C[0] & 1) {
            if (lbl_801FF70C[3] != 0) {
                *(u32 *)lbl_801FF70C[4] = (u32)arg0;
                lbl_801FF70C[4] = (u32)arg0;
                return;
            }
            lbl_801FF70C[4] = (u32)arg0;
            lbl_801FF70C[3] = (u32)arg0;
            return;
        }
        if (lbl_801FF70C[1] != 0) {
            *(u32 *)lbl_801FF70C[2] = (u32)arg0;
            lbl_801FF70C[2] = (u32)arg0;
            return;
        }
        lbl_801FF70C[2] = (u32)arg0;
        lbl_801FF70C[1] = (u32)arg0;
    }
}

void fn_800AB7C4(f32 *p, f32 *q, s32 arg2, s32 arg3, s8 arg4, s32 arg5) {
    extern void *fn_800AB49C(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)fn_800AB49C(1);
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

void fn_800AB8D0(f32 *verts, u32 *colors, u16 count, u8 type, u16 flags) {
    extern Pool800AB8D0 lbl_801AEEC0;
    extern Obj800AB8D0 *fn_800AB49C();
    Pool800AB8D0 *pool = &lbl_801AEEC0;
    Obj800AB8D0 *o;
    u32 i;
    o = fn_800AB49C(2);
    if (o != NULL) {
        if (flags & 0x200) {
            u32 *curp = &pool->cur;
            o->v8 = Pool800AB8D0_alloc(pool, curp, count * 12);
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
                o->vC = Pool800AB8D0_alloc(pool, curp, count * 4);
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

void fn_800ABDBC(u16 arg0, f32 *p, f32 *q, s32 arg3, u32 arg4, s32 arg5, f32 *arg6, u16 arg7, f32 scale) {
    extern u8 lbl_801AEEC0[];
    extern u32 *lbl_801FF70C;
    s32 pad[2];
    u8 *pool = lbl_801AEEC0;
    u8 *r = (u8 *)fn_800AB49C(3);
    if (r != 0) {
        *(f32 *)(r + 8) = p[0];
        *(f32 *)(r + 0xC) = p[1];
        *(f32 *)(r + 0x10) = p[2];
        *(f32 *)(r + 0x14) = q[0];
        *(f32 *)(r + 0x18) = q[1];
        *(s32 *)(r + 0x1C) = arg3;
        if ((arg7 & 0x200) && arg6 != 0) {
            u32 n = (arg7 & 0x400) ? 1 : 4;
            u32 cur = *(u32 *)(pool + 0x68);
            u32 end = cur + n * 8;
            u32 i;
            if (end - *(u32 *)(pool + 0x64) > 0x40000) {
                cur = 0;
            } else {
                *(u32 *)(pool + 0x68) = end;
                *(s32 *)(pool + 0x6C) = *(u32 *)(pool + 0x68) - *(u32 *)(pool + 0x64);
            }
            *(u32 *)(r + 0x20) = cur;
            if (*(u32 *)(r + 0x20) == 0) {
                r[6] = 0;
                return;
            }
            for (i = 0; i < n; i++) {
                *(f32 *)(*(u32 *)(r + 0x20) + i * 8) = arg6[i * 2];
                *(f32 *)(*(u32 *)(r + 0x20) + i * 8 + 4) = arg6[i * 2 + 1];
            }
        } else {
            *(u32 *)(r + 0x20) = 0;
        }
        *(u16 *)(r + 0x24) = arg0;
        *(u16 *)(r + 0x26) = arg4;
        *(s32 *)(r + 0x28) = arg5;
        *(f32 *)(r + 0x2C) = scale;
        *(u16 *)(r + 4) = arg7 & 0xFEFF;
        r[7] = arg4 >> 24;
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

void fn_800AC108(void *a0, void *a1, void *a2, void *a3, void *a4, u16 arg5, u32 arg6, s32 arg7, u16 arg8) {
    extern Pool800AB8D0 lbl_801AEEC0;
    extern Q800AB8D0 *lbl_801FF70C;
    extern u8 *fn_800AB49C();
    u32 pad[8];
    u32 cur, end;
    u32 i;
    u8 *o;
    u32 n;
    u32 *curp;
    Pool800AB8D0 *p = &lbl_801AEEC0;
    f32 *arg2 = a2;
    o = fn_800AB49C(4);
    if (o != NULL) {
        if (arg8 & 0x200) {
            n = arg5;
            curp = &p->cur;
            cur = p->cur;
            end = cur + n * 12;
            if (end - p->start > 0x40000) {
                cur = 0;
            } else {
                *curp = end;
                p->used = *curp - p->start;
            }
            *(u32 *)(o + 8) = cur;
            if (*(u32 *)(o + 8) == 0) {
                o[6] = 0;
                return;
            }
            for (i = 0; i < n; i++) {
                (*(f32 **)(o + 8))[i * 3] = ((f32 *)a0)[i * 3];
                (*(f32 **)(o + 8))[i * 3 + 1] = ((f32 *)a0)[i * 3 + 1];
                (*(f32 **)(o + 8))[i * 3 + 2] = ((f32 *)a0)[i * 3 + 2];
            }
            if (!(arg8 & 0x100)) {
                cur = *curp;
                end = cur + n * 4;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0xC) = cur;
                if (*(u32 *)(o + 0xC) == 0) {
                    o[6] = 0;
                    return;
                }
                for (i = 0; i < n; i++) {
                    (*(u32 **)(o + 0xC))[i] = ((u32 *)a1)[i];
                }
            } else {
                *(void **)(o + 0xC) = a1;
            }
            if (arg2 != NULL) {
                cur = *curp;
                end = cur + 0x20;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x10) = cur;
                if (*(u32 *)(o + 0x10) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x10))[0] = arg2[0];
                (*(f32 **)(o + 0x10))[1] = arg2[1];
                (*(f32 **)(o + 0x10))[2] = arg2[2];
                (*(f32 **)(o + 0x10))[3] = arg2[3];
                (*(f32 **)(o + 0x10))[4] = arg2[4];
                (*(f32 **)(o + 0x10))[5] = arg2[5];
                (*(f32 **)(o + 0x10))[6] = arg2[6];
                (*(f32 **)(o + 0x10))[7] = arg2[7];
            } else {
                *(u32 *)(o + 0x10) = 0;
            }
            if (a3 != NULL) {
                cur = *curp;
                end = cur + 0x10;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x1C) = cur;
                if (*(u32 *)(o + 0x1C) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x1C))[0] = ((f32 *)a3)[0];
                (*(f32 **)(o + 0x1C))[1] = ((f32 *)a3)[1];
                (*(f32 **)(o + 0x1C))[2] = ((f32 *)a3)[2];
                (*(f32 **)(o + 0x1C))[3] = ((f32 *)a3)[3];
            } else {
                *(u32 *)(o + 0x1C) = 0;
            }
            if (a4 != NULL) {
                cur = *curp;
                end = cur + 0xC;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x20) = cur;
                if (*(u32 *)(o + 0x20) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x20))[0] = ((f32 *)a4)[0];
                (*(f32 **)(o + 0x20))[1] = ((f32 *)a4)[1];
                (*(f32 **)(o + 0x20))[2] = ((f32 *)a4)[2];
            } else {
                *(u32 *)(o + 0x20) = 0;
            }
        } else {
            *(void **)(o + 8) = a0;
            *(void **)(o + 0xC) = a1;
            *(void **)(o + 0x10) = a2;
            *(void **)(o + 0x1C) = a3;
            *(void **)(o + 0x20) = a4;
        }
        *(u16 *)(o + 0x14) = arg5;
        *(u16 *)(o + 0x16) = arg6;
        *(s32 *)(o + 0x18) = arg7;
        *(u16 *)(o + 4) = arg8;
        o[7] = arg6 >> 24;
        if (lbl_801FF70C != NULL && o != NULL) {
            if (lbl_801FF70C->flags & 1) {
                if (lbl_801FF70C->shead != NULL) {
                    *(u8 **)lbl_801FF70C->stail = o;
                    lbl_801FF70C->stail = (Obj800AB8D0 *)o;
                } else {
                    lbl_801FF70C->stail = (Obj800AB8D0 *)o;
                    lbl_801FF70C->shead = (Obj800AB8D0 *)o;
                }
            } else if (lbl_801FF70C->head != NULL) {
                *(u8 **)lbl_801FF70C->tail = o;
                lbl_801FF70C->tail = (Obj800AB8D0 *)o;
            } else {
                lbl_801FF70C->tail = (Obj800AB8D0 *)o;
                lbl_801FF70C->head = (Obj800AB8D0 *)o;
            }
        }
    }
}

void fn_800AC820(a0, a1, a2, a3, a4, a5, a6, a7, a8)
    void *a0; void *a1; s32 a2; s32 a3; s32 a4; u16 a5; u32 a6; s32 a7; u16 a8;
{
    extern Pool800AB8D0 lbl_801AEEC0;
    extern Q800AB8D0 *lbl_801FF70C;
    extern u8 *fn_800AB49C();
    f32 *arg2 = (f32 *)a2;
    Pool800AB8D0 *p;
    u32 *curp;
    u8 *o;
    u32 i;
    u32 cur, end;
    s32 pad[9];
    curp = &lbl_801AEEC0.cur;
    p = &lbl_801AEEC0;
    o = fn_800AB49C(5);
    if (o != NULL) {
        if (a8 & 0x200) {
            cur = *curp;
            end = cur + a5 * 12;
            if (end - p->start > 0x40000) {
                cur = 0;
            } else {
                *curp = end;
                p->used = *curp - p->start;
            }
            *(u32 *)(o + 8) = cur;
            if (*(u32 *)(o + 8) == 0) {
                o[6] = 0;
                return;
            }
            for (i = 0; i < a5; i++) {
                (*(f32 **)(o + 8))[i * 3] = ((f32 *)a0)[i * 3];
                (*(f32 **)(o + 8))[i * 3 + 1] = ((f32 *)a0)[i * 3 + 1];
                (*(f32 **)(o + 8))[i * 3 + 2] = ((f32 *)a0)[i * 3 + 2];
            }
            if (!(a8 & 0x100)) {
                cur = *curp;
                end = cur + a5 * 4;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0xC) = cur;
                if (*(u32 *)(o + 0xC) == 0) {
                    o[6] = 0;
                    return;
                }
                for (i = 0; i < a5; i++) {
                    (*(u32 **)(o + 0xC))[i] = ((u32 *)a1)[i];
                }
            } else {
                *(void **)(o + 0xC) = a1;
            }
            if (arg2 != NULL) {
                cur = *curp;
                end = cur + 0x20;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x10) = cur;
                if (*(u32 *)(o + 0x10) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x10))[0] = arg2[0];
                (*(f32 **)(o + 0x10))[1] = arg2[1];
                (*(f32 **)(o + 0x10))[2] = arg2[2];
                (*(f32 **)(o + 0x10))[3] = arg2[3];
                (*(f32 **)(o + 0x10))[4] = arg2[4];
                (*(f32 **)(o + 0x10))[5] = arg2[5];
                (*(f32 **)(o + 0x10))[6] = arg2[6];
                (*(f32 **)(o + 0x10))[7] = arg2[7];
            } else {
                *(u32 *)(o + 0x10) = 0;
            }
            if (a3 != 0) {
                cur = *curp;
                end = cur + 0x10;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x1C) = cur;
                if (*(u32 *)(o + 0x1C) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x1C))[0] = ((f32 *)a3)[0];
                (*(f32 **)(o + 0x1C))[1] = ((f32 *)a3)[1];
                (*(f32 **)(o + 0x1C))[2] = ((f32 *)a3)[2];
                (*(f32 **)(o + 0x1C))[3] = ((f32 *)a3)[3];
            } else {
                *(u32 *)(o + 0x1C) = 0;
            }
            if (a4 != 0) {
                cur = *curp;
                end = cur + 0xC;
                if (end - p->start > 0x40000) {
                    cur = 0;
                } else {
                    *curp = end;
                    p->used = *curp - p->start;
                }
                *(u32 *)(o + 0x20) = cur;
                if (*(u32 *)(o + 0x20) == 0) {
                    o[6] = 0;
                    return;
                }
                (*(f32 **)(o + 0x20))[0] = ((f32 *)a4)[0];
                (*(f32 **)(o + 0x20))[1] = ((f32 *)a4)[1];
                (*(f32 **)(o + 0x20))[2] = ((f32 *)a4)[2];
            } else {
                *(u32 *)(o + 0x20) = 0;
            }
        } else {
            *(void **)(o + 8) = a0;
            *(void **)(o + 0xC) = a1;
            *(s32 *)(o + 0x10) = a2;
            *(s32 *)(o + 0x1C) = a3;
            *(s32 *)(o + 0x20) = a4;
        }
        *(u16 *)(o + 0x14) = a5;
        *(u16 *)(o + 0x16) = a6;
        *(s32 *)(o + 0x18) = a7;
        *(u16 *)(o + 4) = a8;
        o[7] = a6 >> 24;
        if (lbl_801FF70C != NULL && o != NULL) {
            if (lbl_801FF70C->flags & 1) {
                if (lbl_801FF70C->shead != NULL) {
                    *(u8 **)lbl_801FF70C->stail = o;
                    lbl_801FF70C->stail = (Obj800AB8D0 *)o;
                } else {
                    lbl_801FF70C->stail = (Obj800AB8D0 *)o;
                    lbl_801FF70C->shead = (Obj800AB8D0 *)o;
                }
            } else if (lbl_801FF70C->head != NULL) {
                *(u8 **)lbl_801FF70C->tail = o;
                lbl_801FF70C->tail = (Obj800AB8D0 *)o;
            } else {
                lbl_801FF70C->tail = (Obj800AB8D0 *)o;
                lbl_801FF70C->head = (Obj800AB8D0 *)o;
            }
        }
    }
}

void fn_800ACF38(f32 *p, s32 arg1, s8 arg2, s8 arg3, s16 arg4, f32 a) {
    extern void *fn_800AB49C(s32);
    extern u32 *lbl_801FF70C;
    u8 *r = (u8 *)fn_800AB49C(6);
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

void fn_800AD040(f32 *pos, u32 *dataA, f32 *dataB, u8 count, u32 arg4, s32 arg5, u16 flags, f32 f1, f32 f2) {
    extern EffList *lbl_801FF70C;
    EffNode *node;
    u32 i;
    u32 n;
    node = (EffNode *)fn_800AB49C(7);
    if (node == NULL) {
        return;
    }
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
    if (flags & 0x200) {
        if (!(flags & 0x100)) {
            n = count + 2;
            node->dataA = (u32 *)EffHeapAllocA(&sEffHeap, n * 4);
            if (node->dataA == NULL) {
                node->active = 0;
                return;
            }
            for (i = 0; i < n; i++) {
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
            node->dataB = (f32 *)EffHeapAllocB(&sEffHeap, n * 8);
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

void fn_800AD4FC(u8 *arg0, s32 arg1, u8 arg2) {
    s32 pad[2];
    f32 *v = *(f32 **)(arg0 + 8);
    u32 *c = *(u32 **)(arg0 + 0xC);
    u32 i;
    if (arg2 != 1 && arg2 != 2 && arg2 != 6) {
        fn_800A497C(0, 0, 0, 0, 0);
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

void fn_800AD608(u8 *arg0, f32 *arg1) {
    extern u8 lbl_801AEEC0[];
    extern f32 lbl_80201144, lbl_8020114C, lbl_80201160, lbl_80201188, lbl_8020118C, lbl_80201198, lbl_8020119C;
    extern void fn_800A497C(u32, s32, u8, u8, u8);
    extern void fn_800B0AD8(void *, f32, f32, f32);
    extern void PSMTXIdentity(void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXRotRad(void *, s32, f32);
    extern void GXProject(void *, void *, void *, f32 *, f32 *, f32 *, f32, f32, f32);
    extern void GXGetProjectionv(void *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void GXGetViewportv(void *);
    extern void GXBegin(u32, u32, u16);
    f32 sp314, sp310, sp30C, sp308, sp304, sp300, sp2FC, sp2F8;
    f32 sp2C8[12];
    f32 sp298[12];
    f32 sp268[12];
    f32 sp238[12];
    f32 sp234;
    f32 sp1F4[16], sp1B4[16], sp174[16], sp134[16], spF4[16], spB4[16], sp74[16], sp34[16];
    f32 pad[9];
    f32 f31, f30, f29, f28;
    u16 key = *(u16 *)(arg0 + 0x26);
    u8 *t = lbl_801AEEC0;
    u32 r3 = 0;
    if (key != 0) {
        u32 j = r3;
        u16 *k = *(u16 **)(t + 8);
        for (; j < *(u16 *)(t + 2); j++, k++) {
            if (key == *k) {
                r3 = (*(u32 **)(t + 4))[j];
                break;
            }
        }
    }
    fn_800A497C(r3, arg0[7], arg0[0x29], arg0[0x2A], arg0[0x2B]);
    PSMTXIdentity(sp238);
    fn_800B0AD8(sp238, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    PSMTXConcat(arg1, sp238, sp238);
    PSMTXIdentity(sp298);
    PSMTXIdentity(sp2C8);
    PSMTXIdentity(sp268);
    if (*(u16 *)(arg0 + 0x24) & 0xE0) {
        if (*(u16 *)(arg0 + 0x24) & 0x20) {
            sp298[1] = arg1[1];
            sp298[2] = arg1[2];
            sp298[5] = arg1[5];
            sp298[6] = arg1[6];
            sp298[9] = arg1[9];
            sp298[10] = arg1[10];
        }
        if (*(u16 *)(arg0 + 0x24) & 0x40) {
            sp298[0] = arg1[0];
            sp298[2] = arg1[2];
            sp298[4] = arg1[4];
            sp298[6] = arg1[6];
            sp298[8] = arg1[8];
            sp298[10] = arg1[10];
        } else if (*(u16 *)(arg0 + 0x24) & 0x80) {
            sp298[0] = arg1[0];
            sp298[1] = arg1[1];
            sp298[4] = arg1[4];
            sp298[5] = arg1[5];
            sp298[8] = arg1[8];
            sp298[9] = arg1[9];
        }
    }
    if (*(f32 *)(arg0 + 0x2C) != lbl_8020114C) {
        if (*(u16 *)(arg0 + 0x24) & 0xE) {
            if (*(u16 *)(arg0 + 0x24) & 2) {
                PSMTXRotRad(sp2C8, 0x78, lbl_80201188 * -*(f32 *)(arg0 + 0x2C));
                PSMTXConcat(sp268, sp2C8, sp268);
            }
            if (*(u16 *)(arg0 + 0x24) & 4) {
                PSMTXRotRad(sp2C8, 0x79, lbl_80201188 * -*(f32 *)(arg0 + 0x2C));
                PSMTXConcat(sp268, sp2C8, sp268);
            }
            if (*(u16 *)(arg0 + 0x24) & 8) {
                PSMTXRotRad(sp2C8, 0x7A, lbl_80201188 * -*(f32 *)(arg0 + 0x2C));
                PSMTXConcat(sp268, sp2C8, sp268);
            }
        }
    }
    PSMTXConcat(sp298, sp268, sp268);
    sp268[3] = sp238[3];
    sp268[7] = sp238[7];
    sp268[11] = sp238[11];
    GXLoadPosMtxImm(sp268, 0);
    f29 = *(f32 *)(arg0 + 0x14);
    f28 = -*(f32 *)(arg0 + 0x18);
    if (*(u16 *)(arg0 + 0x24) & 1) {
        f30 = f28 / lbl_80201198;
        f28 += f30;
        f31 = -(f29 * lbl_80201144);
        f29 += f31;
    } else {
        f31 = f30 = lbl_8020114C;
    }
    if (*(u16 *)(arg0 + 4) & 0x400) {
        GXGetProjectionv(sp1B4);
        GXGetViewportv(sp1F4);
        GXProject(sp268, sp1B4, sp1F4, &sp314, &sp310, &sp234, f31, f30, lbl_8020114C);
        GXGetProjectionv(sp134);
        GXGetViewportv(sp174);
        GXProject(sp268, sp134, sp174, &sp30C, &sp308, &sp234, f29, f30, lbl_8020114C);
        GXGetProjectionv(spB4);
        GXGetViewportv(spF4);
        GXProject(sp268, spB4, spF4, &sp304, &sp300, &sp234, f29, f28, lbl_8020114C);
        GXGetProjectionv(sp34);
        GXGetViewportv(sp74);
        GXProject(sp268, sp34, sp74, &sp2FC, &sp2F8, &sp234, f31, f28, lbl_8020114C);
        sp314 /= lbl_8020118C;
        sp310 /= lbl_8020119C;
        sp30C /= lbl_8020118C;
        sp308 /= lbl_8020119C;
        sp304 /= lbl_8020118C;
        sp300 /= lbl_8020119C;
        sp2FC /= lbl_8020118C;
        sp2F8 /= lbl_8020119C;
        if (*(f32 **)(arg0 + 0x20) != NULL) {
            sp314 *= (*(f32 **)(arg0 + 0x20))[0];
            sp310 *= (*(f32 **)(arg0 + 0x20))[1];
            sp30C *= (*(f32 **)(arg0 + 0x20))[0];
            sp308 *= (*(f32 **)(arg0 + 0x20))[1];
            sp304 *= (*(f32 **)(arg0 + 0x20))[0];
            sp300 *= (*(f32 **)(arg0 + 0x20))[1];
            sp2FC *= (*(f32 **)(arg0 + 0x20))[0];
            sp2F8 *= (*(f32 **)(arg0 + 0x20))[1];
        }
    } else if ((*(u16 *)(arg0 + 4) & 0x10) && *(f32 **)(arg0 + 0x20) != NULL) {
        sp314 = (*(f32 **)(arg0 + 0x20))[0];
        sp310 = (*(f32 **)(arg0 + 0x20))[1];
        sp30C = (*(f32 **)(arg0 + 0x20))[2];
        sp308 = (*(f32 **)(arg0 + 0x20))[3];
        sp304 = (*(f32 **)(arg0 + 0x20))[4];
        sp300 = (*(f32 **)(arg0 + 0x20))[5];
        sp2FC = (*(f32 **)(arg0 + 0x20))[6];
        sp2F8 = (*(f32 **)(arg0 + 0x20))[7];
    } else {
        sp314 = lbl_8020114C;
        sp310 = lbl_8020114C;
        sp30C = lbl_80201160;
        sp308 = lbl_8020114C;
        sp304 = lbl_80201160;
        sp300 = lbl_80201160;
        sp2FC = lbl_8020114C;
        sp2F8 = lbl_80201160;
    }
    GXBegin(0x80, 0, 4);
    GXWGFifoF.f32 = f31;
    GXWGFifoF.f32 = f30;
    GXWGFifoF.f32 = lbl_8020114C;
    GXWGFifoF.u32 = *(u32 *)(arg0 + 0x1C);
    GXWGFifoF.f32 = sp314;
    GXWGFifoF.f32 = sp310;
    GXWGFifoF.f32 = f29;
    GXWGFifoF.f32 = f30;
    GXWGFifoF.f32 = lbl_8020114C;
    GXWGFifoF.u32 = *(u32 *)(arg0 + 0x1C);
    GXWGFifoF.f32 = sp30C;
    GXWGFifoF.f32 = sp308;
    GXWGFifoF.f32 = f29;
    GXWGFifoF.f32 = f28;
    GXWGFifoF.f32 = lbl_8020114C;
    GXWGFifoF.u32 = *(u32 *)(arg0 + 0x1C);
    GXWGFifoF.f32 = sp304;
    GXWGFifoF.f32 = sp300;
    GXWGFifoF.f32 = f31;
    GXWGFifoF.f32 = f28;
    GXWGFifoF.f32 = lbl_8020114C;
    GXWGFifoF.u32 = *(u32 *)(arg0 + 0x1C);
    GXWGFifoF.f32 = sp2FC;
    GXWGFifoF.f32 = sp2F8;
}

void fn_800ADC38(u8 *arg0, void *arg1) {
    extern u8 lbl_801AEEC0[];
    extern f32 lbl_8020114C, lbl_80201160, lbl_8020118C, lbl_8020119C;
    extern void fn_800A497C(u32, s32, u8, u8, u8);
    extern void fn_800B0ABC(void *, void *);
    extern void fn_800B7A10(void *, void *);
    extern void fn_800B7AA0(void *, void *);
    extern void PSMTXIdentity(void *);
    extern void PSMTXCopy(void *, void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXScale(void *, f32, f32, f32);
    extern void GXProject(void *, void *, void *, f32 *, f32 *, f32 *, f32, f32, f32);
    extern void GXGetProjectionv(void *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void GXGetViewportv(void *);
    extern void GXBegin(u32, u32, u16);
    f32 spF0[12];
    f32 spE0[4];
    f32 spB0[12];
    f32 spAC, spA8, spA4;
    f32 sp5C[16];
    f32 sp1C[16];
    u32 i;
    u16 key = *(u16 *)(arg0 + 0x16);
    u8 *t = lbl_801AEEC0;
    f32 *v = *(f32 **)(arg0 + 8);
    u32 *c = *(u32 **)(arg0 + 0xC);
    f32 *uv = *(f32 **)(arg0 + 0x10);
    u32 r3 = 0;
    if (key != 0) {
        u16 *k = *(u16 **)(t + 8);
        u32 j;
        for (j = 0; j < *(u16 *)(t + 2); j++, k++) {
            if (key == *k) {
                r3 = (*(u32 **)(t + 4))[j];
                break;
            }
        }
    }
    fn_800A497C(r3, arg0[7], arg0[0x19], arg0[0x1A], arg0[0x1B]);
    if (*(u32 *)(arg0 + 0x1C) != 0 || *(u32 *)(arg0 + 0x20) != 0) {
        PSMTXIdentity(spF0);
        if (*(u32 *)(arg0 + 0x1C) != 0) {
            fn_800B7A10(spE0, *(void **)(arg0 + 0x1C));
            fn_800B7AA0(spE0, spF0);
        }
        if (*(u32 *)(arg0 + 0x20) != 0) {
            fn_800B0ABC(*(void **)(arg0 + 0x20), spF0);
        }
        PSMTXConcat(arg1, spF0, spF0);
    } else {
        PSMTXCopy(arg1, spF0);
    }
    GXLoadPosMtxImm(spF0, 0);
    if ((*(u16 *)(arg0 + 4) & 0x400) && uv != NULL) {
        PSMTXScale(spB0, lbl_80201160, uv[1], uv[0]);
        PSMTXConcat(spF0, spB0, spF0);
    }
    GXBegin(0x98, 0, *(u16 *)(arg0 + 0x14));
    for (i = 0; i < *(u16 *)(arg0 + 0x14); i++) {
        {
            f32 z = v[2];
            f32 y = v[1];
            f32 x = v[0];
            GXWGFifoF.f32 = x;
            GXWGFifoF.f32 = y;
            GXWGFifoF.f32 = z;
        }
        if (!(*(u16 *)(arg0 + 4) & 0x100)) {
            GXWGFifoF.u32 = *c++;
        } else {
            GXWGFifoF.u32 = (u32)c;
        }
        if (*(u16 *)(arg0 + 4) & 0x400) {
            f32 z = v[2];
            f32 y = v[1];
            f32 x = v[0];
            GXGetProjectionv(sp1C);
            GXGetViewportv(sp5C);
            GXProject(spF0, sp1C, sp5C, &spAC, &spA8, &spA4, x, y, z);
            GXWGFifoF.f32 = spAC / lbl_8020118C;
            GXWGFifoF.f32 = spA8 / lbl_8020119C;
        } else if (uv != NULL) {
            f32 b = uv[1];
            f32 a = uv[0];
            uv += 2;
            GXWGFifoF.f32 = a;
            GXWGFifoF.f32 = b;
        } else {
            GXWGFifoF.f32 = lbl_8020114C;
            GXWGFifoF.f32 = lbl_8020114C;
        }
        v += 3;
    }
}

void fn_800ADECC(u8 *arg0, void *arg1) {
    extern u8 lbl_801AEEC0[];
    extern f32 lbl_8020114C, lbl_80201160, lbl_8020118C, lbl_8020119C;
    extern void fn_800A497C(u32, s32, u8, u8, u8);
    extern void fn_800B0ABC(void *, void *);
    extern void fn_800B7A10(void *, void *);
    extern void fn_800B7AA0(void *, void *);
    extern void PSMTXIdentity(void *);
    extern void PSMTXCopy(void *, void *);
    extern void PSMTXConcat(void *, void *, void *);
    extern void PSMTXScale(void *, f32, f32, f32);
    extern void GXProject(void *, void *, void *, f32 *, f32 *, f32 *, f32, f32, f32);
    extern void GXGetProjectionv(void *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern void GXGetViewportv(void *);
    extern void GXBegin(u32, u32, u16);
    f32 spF0[12];
    f32 spE0[4];
    f32 spB0[12];
    f32 spAC, spA8, spA4;
    f32 sp5C[18];
    f32 sp1C[16];
    u16 key = *(u16 *)(arg0 + 0x16);
    u8 *t = lbl_801AEEC0;
    f32 *v = *(f32 **)(arg0 + 8);
    u32 *c = *(u32 **)(arg0 + 0xC);
    f32 *uv = *(f32 **)(arg0 + 0x10);
    u32 r3 = 0;
    u32 i;
    if (key != 0) {
        u32 j;
        u16 *k = *(u16 **)(t + 8);
        for (j = 0; j < *(u16 *)(t + 2); j++) {
            if (key == *k++) {
                r3 = (*(u32 **)(t + 4))[j];
                break;
            }
        }
    }
    fn_800A497C(r3, arg0[7], arg0[0x19], arg0[0x1A], arg0[0x1B]);
    if (*(u32 *)(arg0 + 0x1C) != 0 || *(u32 *)(arg0 + 0x20) != 0) {
        PSMTXIdentity(spF0);
        if (*(u32 *)(arg0 + 0x1C) != 0) {
            fn_800B7A10(spE0, *(void **)(arg0 + 0x1C));
            fn_800B7AA0(spE0, spF0);
        }
        if (*(u32 *)(arg0 + 0x20) != 0) {
            fn_800B0ABC(*(void **)(arg0 + 0x20), spF0);
        }
        PSMTXConcat(arg1, spF0, spF0);
    } else {
        PSMTXCopy(arg1, spF0);
    }
    GXLoadPosMtxImm(spF0, 0);
    if ((*(u16 *)(arg0 + 4) & 0x400) && uv != NULL) {
        PSMTXScale(spB0, lbl_80201160, uv[1], uv[0]);
        PSMTXConcat(spF0, spB0, spF0);
    }
    GXBegin(0xA0, 0, *(u16 *)(arg0 + 0x14));
    for (i = 0; i < *(u16 *)(arg0 + 0x14); i++) {
        f32 x = v[0];
        f32 y = v[1];
        f32 z = v[2];
        GXWGFifoF.f32 = x;
        GXWGFifoF.f32 = y;
        GXWGFifoF.f32 = z;
        if (!(*(u16 *)(arg0 + 4) & 0x100)) {
            GXWGFifoF.u32 = *c++;
        } else {
            GXWGFifoF.u32 = (u32)c;
        }
        if (*(u16 *)(arg0 + 4) & 0x400) {
            x = v[0];
            y = v[1];
            z = v[2];
            GXGetProjectionv(sp1C);
            GXGetViewportv(sp5C);
            GXProject(spF0, sp1C, sp5C, &spAC, &spA8, &spA4, x, y, z);
            GXWGFifoF.f32 = spAC / lbl_8020118C;
            GXWGFifoF.f32 = spA8 / lbl_8020119C;
        } else if (uv != NULL) {
            f32 b = uv[1];
            f32 a = uv[0];
            uv += 2;
            GXWGFifoF.f32 = a;
            GXWGFifoF.f32 = b;
        } else {
            GXWGFifoF.f32 = lbl_8020114C;
            GXWGFifoF.f32 = lbl_8020114C;
        }
        v += 3;
    }
}

extern f32 lbl_802011A0, lbl_802011A4;
void fn_800AE160(u8 *arg0, void *arg1, u8 arg2) {
    void fn_800A497C(s32, s32, s32, s32, s32);
    void PSMTXIdentity(void *);
    void fn_800B0AD8(void *, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void GXLoadPosMtxImm(void *, s32);
    void GXBegin(s32, s32, s32);
    f32 n[12];
    f32 m[12];
    f32 step, zero, f;
    s32 pad[1];
    u32 i;
    if (arg2 != 1 && arg2 != 2 && arg2 != 6) {
        fn_800A497C(0, 0, 0, 0, 0);
    }
    PSMTXIdentity(m);
    fn_800B0AD8(m, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
    PSMTXConcat(arg1, m, m);
    PSMTXIdentity(n);
    n[3] = m[3];
    n[7] = m[7];
    n[11] = m[11];
    GXLoadPosMtxImm(n, 0);
    GXSetLineWidth(arg0[7], 5);
    step = lbl_802011A0 / (f32)arg0[0x1C];
    GXBegin(0xB0, 0, arg0[0x1C] + 1);
    f = lbl_8020114C;
    zero = f;
    for (i = 0; i < arg0[0x1C] + 1; i++) {
        f32 r = *(f32 *)(arg0 + 0x18);
        s32 k = ((s32)(lbl_802011A4 * (f32)(s32)f) + 2) >> 2;
        f32 a = r * lbl_801FF46C[k & 0x3FFF];
        f32 b = r * lbl_801FF46C[(k + 0x1000) & 0x3FFF];
        GXWGFifoF.f32 = a;
        GXWGFifoF.f32 = b;
        GXWGFifoF.f32 = zero;
        GXWGFifoF.u32 = *(u32 *)(arg0 + 0x14);
        GXWGFifoF.f32 = zero;
        GXWGFifoF.f32 = zero;
        if (f >= lbl_802011A0) {
            f -= lbl_802011A0;
        }
        f += step;
    }
}

extern f32 lbl_8020118C, lbl_8020119C;
void fn_800AE328(u8 *arg0, void *arg1) {
    void fn_800A497C(s32, s32, s32, s32, s32);
    void PSMTXIdentity(void *);
    void fn_800B0AD8(void *, f32, f32, f32);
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
    fn_800A497C(fn_800A5B60(*(u16 *)(arg0 + 0x26)), arg0[7], arg0[0x29], arg0[0x2A], arg0[0x2B]);
    PSMTXIdentity(spB0);
    fn_800B0AD8(spB0, *(f32 *)(arg0 + 8), *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10));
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

void fn_800AE6FC(u8 *arg0, u32 arg1) {
    extern u8 lbl_80196940[];
    extern u32 lbl_801FF700;
    void GXSetCurrentMtx(s32);
    void *HSD_CObjGetViewingMtxPtr();
    void *HSD_CObjGetCurrent();
    void fn_800A561C(s32, s32);
    void HSD_StateInvalidate(s32);
    void fn_80013B80(void);
    void fn_80013BC4(void);
    void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
    void GXSetTevSwapMode(s32, s32, s32);
    void GXSetTevDirect(s32);
    void fn_800AD4FC(void *, void *, u8);
    void fn_800AD608(void *, void *, u8);
    void fn_800ADC38(void *, void *, u8);
    void fn_800ADECC(void *, void *, u8);
    void fn_800AE160(void *, void *, u8);
    void fn_800AE328(void *, void *, u8);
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
                    fn_800A561C((u8)node->flags, -1);
                } else if (!(lbl_801FF700 & 0x80)) {
                    fn_800A561C(0x14, 1);
                }
                type = node->active;
                switch (type) {
                case 1:
                    effDrawLine((u8 *)node, p, prev);
                    break;
                case 2:
                    fn_800AD4FC(node, p, prev);
                    break;
                case 3: {
                    u16 *tex;
                    if (*(tex = &node->h26) == 0 && (node->hi & 0xF0)) fn_80013BC4();
                    fn_800AD608(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fn_80013B80();
                    break;
                }
                case 4: {
                    u16 *tex;
                    if (*(tex = &((EffMesh *)node)->h16) == 0 && (node->hi & 0xF0)) fn_80013BC4();
                    fn_800ADC38(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fn_80013B80();
                    break;
                }
                case 5: {
                    u16 *tex;
                    if (*(tex = &((EffMesh *)node)->h16) == 0 && (node->hi & 0xF0)) fn_80013BC4();
                    fn_800ADECC(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fn_80013B80();
                    break;
                }
                case 6:
                    fn_800AE160(node, p, prev);
                    break;
                case 7: {
                    u16 *tex;
                    if (*(tex = &node->h26) == 0 && (node->hi & 0xF0)) fn_80013BC4();
                    fn_800AE328(node, p, prev);
                    if (*tex == 0 && (node->hi & 0xF0)) fn_80013B80();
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

void fn_800AEB08(u32 arg0) {
    extern char lbl_801A8760[];
    extern char lbl_80196940[];
    extern u32 lbl_801FF70C;
    extern void HSD_GObj_SetupProc(s32, void *, s32);
    extern void fn_800AE6FC(void);
    extern void fn_800B1104(void);
    extern void fn_800AB3B8(void);
    char *b = lbl_80196940;
    s32 h;
    s32 *n;
    if (lbl_801FF70C == 0) {
        h = GObj_Create(0xB000, 0x28, 0xFF);
        n = (s32 *)fn_80007870(lbl_801A8760, 0x14);
        n[0] = 0;
        n[2] = 0;
        n[1] = 0;
        n[4] = 0;
        n[3] = 0;
        lbl_801FF70C = (u32)n;
        GObj_InitUserData((void *)h, 0xE2, (void *)fn_800AB3B8, n);
        if (arg0 != 0) {
            *(s32 *)(b + 0x1B4) = h;
            *(s32 *)(b + 0x1B8) = 0x14;
            *(s32 *)(b + 0x1BC) = 0x3C;
        } else {
            GObj_SetupGXLink(h, (void *)fn_800AE6FC, 0x14, 0xF7);
        }
        HSD_GObj_SetupProc(h, (void *)fn_800B1104, 0);
    }
}

void fn_800AEC00(char *arg0) {
    typedef struct { char pad[0x1B4]; u32 a; s32 b; s32 c; u32 d; } BlkEC;
    extern BlkEC lbl_80196940;
    extern s32 *lbl_801FF70C;
    extern void fn_800AAE20(u32);
    extern void fn_800AE6FC(u32, s32);
    extern unsigned long long __shr2u(unsigned long long, s32);
    BlkEC *p = &lbl_80196940;
    u32 *pd;
    s32 i;
    unsigned long long m;
    u32 t;
    if (p->a != 0) {
        pd = &p->d;
        m = *(unsigned long long *)(arg0 + 0x20);
        i = 0;
        while (m != 0) {
            if ((m & 1) != 0) {
                s32 f = lbl_801FF70C != 0 ? (*lbl_801FF70C & 1) : 0;
                if (f != 0) {
                    if (i == p->c && *pd != 0) {
                        t = HSD_CObjGetCurrent();
                        fn_800AAE20(*pd);
                        fn_800AE6FC(p->a, 2);
                        fn_800AAE20(t);
                    }
                } else if (i == p->b) {
                    fn_800AE6FC(p->a, 2);
                    p->d = HSD_CObjGetCurrent();
                }
            }
            i++;
            m = __shr2u(m, 1);
        }
    }
}

void fn_800AED1C(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    extern char *fn_800AB49C(s32);
    extern void fn_800AB744(char *);
    char *p = fn_800AB49C(1);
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
        fn_800AB744(p);
    }
}

void fn_800B08DC(void *, u8, void *);
void fn_800AEDB8(void *arg0, void *arg1, f32 farg0) {
    extern void *fn_800AB49C(s32);
    f32 v[3];
    f32 sp2C[3], sp20[3], sp14[3];
    f32 *p;

    v[0] = ((f32 *)arg1)[3];
    v[1] = ((f32 *)arg1)[7];
    v[2] = ((f32 *)arg1)[11];
    fn_800B08DC(arg1, 0x78, sp2C);
    fn_800B08DC(arg1, 0x79, sp20);
    fn_800B08DC(arg1, 0x7A, sp14);
    PSVECScale(sp2C, sp2C, farg0);
    PSVECScale(sp20, sp20, farg0);
    PSVECScale(sp14, sp14, farg0);
    PSVECAdd(sp2C, v, sp2C);
    PSVECAdd(sp20, v, sp20);
    PSVECAdd(sp14, v, sp14);
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp2C[0]; p[6] = sp2C[1]; p[7] = sp2C[2];
        *(u32 *)(p + 8) = 0xFF0000FF;
        *(u32 *)(p + 9) = 0xFF000000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp20[0]; p[6] = sp20[1]; p[7] = sp20[2];
        *(u32 *)(p + 8) = 0xFF00FF;
        *(u32 *)(p + 9) = 0xFF0000;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
    p = (f32 *)fn_800AB49C(1);
    if (p != 0) {
        p[2] = v[0]; p[3] = v[1]; p[4] = v[2];
        p[5] = sp14[0]; p[6] = sp14[1]; p[7] = sp14[2];
        *(u32 *)(p + 8) = 0xFFFF;
        *(u32 *)(p + 9) = 0xFF00;
        *((u8 *)p + 7) = 6;
        *(s16 *)((u8 *)p + 4) = 0x17;
        fn_800AB744((u32 *)p);
    }
}

void fn_800AEFC4(void *unused, f32 *pos, s32 arg, f32 r) {
    f32 a[3];
    f32 b[3];
    a[0] = pos[0] - r;
    a[1] = pos[1];
    a[2] = pos[2];
    b[0] = pos[0] + r;
    b[1] = pos[1];
    b[2] = pos[2];
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
    a[0] = pos[0];
    a[1] = pos[1] - r;
    b[0] = pos[0];
    b[1] = pos[1] + r;
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
    a[1] = pos[1];
    a[2] = pos[2] - r;
    b[1] = pos[1];
    b[2] = pos[2] + r;
    fn_800AB7C4(a, b, arg, arg, 6, 0x17);
}

void fn_800AF0DC(s32 arg1, void *arg2, f32 *a, f32 *b, u32 arg4, u32 flags) {
    typedef struct { u8 pad0[4]; u16 s4; u8 pad6; u8 b7; f32 f[6]; u32 w20; u32 w24; } Ent;
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void fn_800AB8D0(void *, void *, s32, s32, s32);
    extern void fn_800AC108(void *, void *, s32, s32, s32, s32, s32, s32, s32);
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
    fn_800AB8D0(p[0], (void *)arg4, 10, 6, v);

#define ENT(i, j) \
    e = (Ent *)fn_800AB49C(1); \
    if (e != NULL) { \
        e->f[0] = p[i][0]; e->f[1] = p[i][1]; e->f[2] = p[i][2]; \
        e->f[3] = p[j][0]; e->f[4] = p[j][1]; e->f[5] = p[j][2]; \
        e->w20 = arg4; e->w24 = arg4; e->b7 = 6; e->s4 = 0x17; \
        fn_800AB744((u32 *)e); \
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
        fn_800AC108(q, (void *)arg4, 0, 0, 0, 4, 0, 0, v);
    }
}

void fn_800AF63C(s32 unused, f32 *p, s32 arg2, f32 a) {
    extern void *fn_800AB49C(s32);
    extern void fn_800AB744(u32 *);
    u8 *r = (u8 *)fn_800AB49C(6);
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
        fn_800AB744((u32 *)r);
    }
}

void fn_800AF6D4(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void fn_800B083C(f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void fn_800AB8D0(void *, void *, s32, s32, s32);
    Vec3_ v[4];
    u32 i;
    for (i = 0; i < 4; i++) {
        fn_800B083C((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 4; i++) {
        PSMTXMultVec(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    fn_800AB8D0(v, arg2, 4, 6, 0x300);
}

extern void fn_800B083C(f32 *);
extern void PSMTXMultVec(void *, f32 *, f32 *);
extern void fn_800AC108(void *, void *, void *, void *, void *, u16, u32, s32, u16);
void fn_800AF7A8(s32 unused, void *arg1, void *arg2, f32 a, f32 b) {
    extern void fn_800B083C(f32 *);
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    extern void fn_800AC108(void *, void *, s32, s32, s32, s32, s32, s32, s32);
    Vec3_ v[3];
    u32 i;
    s32 k = 0x300;
    for (i = 0; i < 3; i++) {
        fn_800B083C((f32 *)&v[i]);
    }
    ((f32 *)v)[5] = a;
    ((f32 *)v)[7] = b;
    for (i = 0; i < 3; i++) {
        PSMTXMultVec(arg1, (f32 *)&v[i], (f32 *)&v[i]);
    }
    fn_800AC108(v, arg2, 0, 0, 0, 3, 0, 0, k);
}

extern f32 lbl_802011A0;
extern f32 lbl_802011A4;
extern f64 lbl_802011A8;
extern f32 lbl_802011B0;
extern void fn_800AC820(void *, void *, s32, s32, s32, s32, s32, s32, s32);
void fn_800AF878(s32 a0, void *a1, s32 a2, s32 a3, f32 off) {
    f32 mtx[14];
    V3 v[18];
    s32 list[18];
    f32 ang;
    f32 *w;
    s32 i;
    list[0] = a2;
    for (i = 1; i < 18; i++) list[i] = a3;
    fn_800B083C((f32 *)v);
    ang = lbl_8020114C;
    w = (f32 *)v;
    for (i = 0; i < 17; i++) {
        f32 y = lbl_8020114C;
        s32 k = ((s32)(lbl_802011A4 * (f32)(s32)ang) + 2) >> 2;
        w[3] = lbl_802011A8 * lbl_801FF46C[k & 0x3FFF];
        w[4] = y;
        w[5] = lbl_802011A8 * lbl_801FF46C[(k + 0x1000) & 0x3FFF];
        if (ang >= lbl_802011A0) ang -= lbl_802011A0;
        ang += lbl_802011B0;
        w += 3;
    }
    PSMTXCopy(a1, mtx);
    mtx[7] += off;
    for (i = 0; i < 18; i++) PSMTXMultVec(mtx, (f32 *)&v[i], (f32 *)&v[i]);
    fn_800AC820(v, list, 0, 0, 0, 18, 0, 0, 0x216);
    for (i = 0; i < 16; i++) fn_800AB7C4((f32 *)v, (f32 *)&v[i + 1], a3, a3, 6, 0x17);
}

void fn_800AFAA4(s32 arg0) {
    extern s32 lbl_801FF714;
    lbl_801FF714 = (lbl_801FF714 & 0x3F & ~0xFFFFFFC0) | (arg0 & 0xFFFFFFC0);
}

void fn_800AFAB8(s32 arg0) {
    extern s32 lbl_801FF714;
    extern u8 *lbl_801FF718;
    extern void *lbl_801FF71C;
    extern s32 lbl_801FF720;
    extern s32 lbl_801FF724;
    extern u16 OSGetFontEncode();
    extern void OSLoadFont(void *, void *);
    extern s32 OSInitFont(void *);
    void *var_r30;

    fn_800AFCE0();
    if (!(lbl_801FF714 & 0x30)) {
        lbl_801FF714 &= 0xFFFFFFF0;
        lbl_801FF714 |= arg0;
        if (arg0 != 0) {
            if (OSGetFontEncode() == 1) {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x90EE4);
                var_r30 = (void *)fn_80007870(lbl_801A8760, 0x4D000);
            } else {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x10120);
                var_r30 = (void *)fn_80007870(lbl_801A8760, 0x3000);
            }
            if ((lbl_801FF718 != NULL) && (var_r30 != NULL)) {
                OSLoadFont(lbl_801FF718, var_r30);
                lbl_801FF724 = ((s32) *(u16 *)(lbl_801FF718 + 0x10) / 2) * *(u16 *)(lbl_801FF718 + 0x12);
                lbl_801FF720 = lbl_801FF724 << 8;
                lbl_801FF71C = (void *)fn_80007870(lbl_801A8760, lbl_801FF720);
                if (lbl_801FF71C == NULL) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                } else {
                    lbl_801FF714 |= 0x20;
                }
            }
            if (var_r30 == NULL) {
                if (lbl_801FF718 != NULL) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
                    lbl_801FF718 = NULL;
                }
            } else {
                fn_800077F8(lbl_801A8760, (s32)var_r30);
            }
        } else {
            lbl_801FF71C = NULL;
            if (OSGetFontEncode() == 1) {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x120F00);
            } else {
                lbl_801FF718 = (u8 *)fn_80007870(lbl_801A8760, 0x20120);
            }
            if (lbl_801FF718 != NULL) {
                if (OSInitFont(lbl_801FF718) == 0) {
                    fn_800077F8(lbl_801A8760, (s32)lbl_801FF718);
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

s32 fn_800AFCE0(void) {
    extern void fn_800077F8(void *, void *);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF714;
    extern void *lbl_801FF718;
    extern void *lbl_801FF71C;
    if (!(lbl_801FF714 & 0x100)) {
        if (lbl_801FF718 != NULL) {
            fn_800077F8(lbl_801A8760, lbl_801FF718);
            lbl_801FF718 = NULL;
        }
        if (lbl_801FF71C != NULL) {
            fn_800077F8(lbl_801A8760, lbl_801FF71C);
            lbl_801FF71C = NULL;
        }
        lbl_801FF714 &= 0xFFFFFFCF;
        return 0;
    }
    return 1;
}

extern void fn_800A537C(s32);
extern void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
extern void GXSetNumTexGens(s32);
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void GXLoadTexObj(void *, s32);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetNumTevStages(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
extern u8 *lbl_801FF718;
void fn_800AFD60(s32 arg0, s32 arg1) {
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
        fn_800A537C(arg1);
        return;
    }
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    fn_800A537C(0xF);
}

extern u32 lbl_801FF728;
void fn_800AFE8C(u32 arg0, s32 arg1) {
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
            fn_800A537C(arg1);
            return;
        }
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        fn_800A537C(0xF);
    }
}

void fn_800AFFC8(u8 *a0, u8 *s, s32 arg2) {
    extern u8 *lbl_801FF718;
    extern u32 lbl_801FF714;
    extern u8 *lbl_801FF71C;
    extern s32 lbl_801FF724;
    extern s32 lbl_801FF750;
    extern u8 lbl_801FECEC[8];
    extern f32 lbl_80201168;
    extern f32 lbl_802011B4;
    extern void GXSetCurrentMtx(s32);
    extern void HSD_CObjGetViewingMtx(s32, void *);
    extern f32 fn_800B0598(u8 *, s8, s8, u32, f32 *);
    extern void GXLoadPosMtxImm(void *, s32);
    extern u8 *OSGetFontTexel(u8 *, u8 *, s32, s32, s32 *);
    extern u8 *OSGetFontTexture(u8 *, s32 *, s32 *, s32 *, s32 *);
    extern void fn_800AFD60(u8 *, s32);
    extern void fn_800AFE8C(s32, s32);
    extern void GXBegin(s32, s32, s32);
    extern void DCFlushRange(void *, u32);
    extern void *memset(void *, s32, u32);
    u8 first;
    s32 adv;
    f32 m[12];
    s32 sp6C;
    f32 sp34[2];
    s32 sp30, sp2C, sp28;
    s8 sp20[8];
    s32 pad[2];
    s8 *var_r28;
    u8 *g;
    f64 spaceAdv;
    f32 ratio;
    f32 f31;
    if (lbl_801FF718 != NULL) {
        GXSetCurrentMtx(0);
        HSD_CObjGetViewingMtx(arg2, m);
        first = 1;
        f31 = lbl_80201168;
        ratio = (f32)*(s8 *)(a0 + 0x30) / (f32)*(u16 *)(lbl_801FF718 + 0xC);
        spaceAdv = lbl_802011B4 * ratio;
        while ((arg2 = *s) != 0) {
            if ((*(u32 *)(a0 + 8) & 2) && first) {
                *(f32 *)(a0 + 0xC) = fn_800B0598(s, a0[0x30], a0[0x31], *(u32 *)(a0 + 8), sp34);
                first = 0;
            }
            switch (arg2) {
            case 13:
            case 10:
                first = 1;
                s++;
                *(f32 *)(a0 + 0xC) = *(f32 *)(a0 + 0x14);
                *(f32 *)(a0 + 0x10) = *(f32 *)(a0 + 0x10) + (f32)*(s8 *)(a0 + 0x31);
                break;
            default:
                m[3] = *(f32 *)(a0 + 0xC);
                m[7] = *(f32 *)(a0 + 0x10);
                m[11] = (f32)*(s8 *)(a0 + 0x32) - f31;
                GXLoadPosMtxImm(m, 0);
                if (lbl_801FF714 & 0xF) {
                    if (lbl_801FF71C != NULL) {
                        memset(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0, lbl_801FF724);
                        s = OSGetFontTexel(s, lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0, 6, &sp6C);
                        fn_800AFD60(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, 0);
                        DCFlushRange(lbl_801FF71C + lbl_801FF724 * (u8)lbl_801FF750, lbl_801FF724);
                        var_r28 = NULL;
                        lbl_801FF750 += 1;
                    }
                } else {
                    f32 t6, t4, t3, t1;
                    s = OSGetFontTexture(s, &sp30, &sp2C, &sp28, &sp6C);
                    t6 = f31 * ((f32)sp2C / (f32)*(u16 *)(lbl_801FF718 + 0x1E));
                    sp20[0] = (s8)t6;
                    t4 = f31 * ((f32)sp28 / (f32)*(u16 *)(lbl_801FF718 + 0x20));
                    t3 = t6 + f31 * ((f32)*(u16 *)(lbl_801FF718 + 0x10) / (f32)*(u16 *)(lbl_801FF718 + 0x1E));
                    sp20[1] = (s8)t4;
                    t1 = t4 + f31 * ((f32)*(u16 *)(lbl_801FF718 + 0x12) / (f32)*(u16 *)(lbl_801FF718 + 0x20));
                    sp20[2] = (s8)t3;
                    sp20[3] = (s8)t4;
                    sp20[4] = (s8)t3;
                    sp20[5] = (s8)t1;
                    sp20[6] = (s8)t6;
                    sp20[7] = (s8)t1;
                    fn_800AFE8C(sp30, 0);
                    var_r28 = sp20;
                }
                g = *(u8 **)(a0 + 0x20);
                GXBegin(0x80, 0, 4);
                if (lbl_801FF714 & 0xF) {
                    u8 *h = lbl_801FECEC;
                    W8_(g[0]); W8_(g[1]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(h[0]); W8_(h[1]);
                    W8_(g[2]); W8_(g[3]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(h[2]); W8_(h[3]);
                    W8_(g[4]); W8_(g[5]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(h[4]); W8_(h[5]);
                    W8_(g[6]); W8_(g[7]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(h[6]); W8_(h[7]);
                } else {
                    W8_(g[0]); W8_(g[1]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(var_r28[0]); W8_(var_r28[1]);
                    W8_(g[2]); W8_(g[3]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(var_r28[2]); W8_(var_r28[3]);
                    W8_(g[4]); W8_(g[5]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(var_r28[4]); W8_(var_r28[5]);
                    W8_(g[6]); W8_(g[7]); *(volatile u32 *)0xCC008000 = *(u32 *)(g + 8);
                    W8_(var_r28[6]); W8_(var_r28[7]);
                }
                if (*(u32 *)(a0 + 8) & 1) {
                    adv = (s32)((f32)sp6C * ratio);
                } else {
                    adv = (s16)*(s8 *)(a0 + 0x30);
                }
                *(f32 *)(a0 + 0xC) = *(f32 *)(a0 + 0xC) + (f32)adv;
                break;
            case 32:
                if (*(u32 *)(a0 + 8) & 1) {
                    adv = (s32)spaceAdv;
                } else {
                    adv = (s16)*(s8 *)(a0 + 0x30);
                }
                s++;
                *(f32 *)(a0 + 0xC) = *(f32 *)(a0 + 0xC) + (f32)adv;
                break;
            }
        }
    }
}

u8 *OSGetFontWidth(s32 *);
f32 fn_800B0598(u8 *arg0, s8 arg1, s8 arg2, u32 arg3, f32 *arg4) {
    extern S800B0598 *lbl_801FF710;
    extern u8 *lbl_801FF718;
    extern f32 lbl_80201144;
    extern f32 lbl_8020114C;
    extern f32 lbl_8020118C;
    extern f32 lbl_802011B4;
    S800B0598 s;
    S800B0598 *saved;
    f32 maxW;
    f32 maxH;
    f32 ratio;
    s32 more;
    s32 tmp;
    s8 adv;

    if (lbl_801FF718 == NULL) {
        return lbl_8020114C;
    }
    s.a = 0;
    maxH = lbl_8020114C;
    s.b = 0;
    more = 1;
    s.flags = arg3;
    maxW = maxH;
    s.f34 = lbl_8020114C;
    s.f30 = lbl_8020114C;
    s.y = lbl_8020114C;
    s.w = lbl_8020114C;
    s.i38 = 0;
    s.i3C = 0;
    s.i40 = 0;
    s.i44 = 0;
    s.i48 = 0;
    s.c4C = arg1;
    s.c4D = arg2;
    saved = lbl_801FF710;
    s.c4E = 0;
    s.c4F = 0;
    lbl_801FF710 = &s;
    ratio = (f32) s.c4C / (f32) *(u16 *)(lbl_801FF718 + 0xC);
    while (*arg0 != 0 && more != 0) {
        if (maxW < s.w) {
            maxW = s.w;
        }
        switch (*arg0) {
        case 13:
        case 10:
            s.w = s.f30;
            s.y = s.y + (f32) s.c4D;
            if (maxH < s.y) {
                maxH = s.y;
            }
            more = 0;
            arg0++;
            break;
        default:
            arg0 = OSGetFontWidth(&tmp);
            if (s.flags & 1) {
                adv = (s8) ((f32) tmp * ratio);
            } else {
                adv = s.c4C;
            }
            s.w += (f32) (s16) adv;
            break;
        case 32:
            if (s.flags & 1) {
                adv = (s8) (lbl_802011B4 * ratio);
            } else {
                adv = s.c4C;
            }
            arg0++;
            s.w += (f32) (s16) adv;
            break;
        }
    }
    if (maxW < s.w) {
        maxW = s.w;
    }
    lbl_801FF710 = saved;
    arg4[0] = maxW;
    arg4[1] = maxH;
    return (lbl_8020118C - maxW) * lbl_80201144;
}
