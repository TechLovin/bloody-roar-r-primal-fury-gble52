/* 0x8014F034-0x8014F9A8. File name from an assert. */
#include "common.h"

extern s32 *tbl;
extern void __assert(void *, int, void *);
typedef struct Ent { u8 st; u8 b; u8 p[2]; void *ptr; } Ent;
extern void __assert(void *, int, void *);
extern void HSD_Panic(void *, s32, void *);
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

extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
void __assert(void *, int, void *);
typedef struct { u8 p0[0xc]; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; } St801F9A68;
typedef struct { u8 p0[8]; u16 f8; u8 pA[6]; u16 f10; u8 p12[6]; u8 f18; u8 f19; } St801FAEA0;
typedef struct HSD_MemReport {
    u32 total;
    u32 system;
    u32 xfb;
    u32 gxfifo;
    u32 heap;
} HSD_MemReport;
static u32 FrameBuffer[3];     /* lbl_801F9A68 */
static HSD_MemReport MemReport; /* lbl_801F9A74 */
extern void HSD_Panic(void *, s32, void *);
void fn_8014F6B4(s32 arg0);
void HSD_StateInvalidate(s32 arg0);
void HSD_RenderInitAllocData(void);
void HSD_AObjInitAllocData(void);
s32 HSD_Index2LightID(u32 arg0);
void HSD_FObjInitAllocData(void);
void HSD_ZListInitAllocData(void);
void HSD_InitComponent(void) {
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
    void HSD_OSInit();
    void HSD_VIInit(void *, s32, s32, s32);
    void HSD_GXInit(void);
    void HSD_DVDInit(void);
    void HSD_IDSetup(void);
    void VIWaitForRetrace(void);
    void HSD_ObjInit(void);
    s32 *p = lbl_801F9A68;

    HSD_OSInit();
    cfg.base = *lbl_801FF1A4;
    cfg.a = 1;
    cfg.b = 1;
    cfg.c = 0;
    cfg.d = lbl_80201C38;
    cfg.e = 0xFFFFFF;
    cfg.f = 1;
    cfg.g = 1;
    cfg.h = 1;
    HSD_VIInit(&cfg, p[0], p[1], p[2]);
    HSD_GXInit();
    HSD_DVDInit();
    HSD_IDSetup();
    VIWaitForRetrace();
    HSD_ObjInit();
    lbl_801FFF74 = 1;
}

void HSD_GXSetFifoObj(s32 arg0) {
    extern s32 lbl_801F9A74[];
    extern s32 lbl_801FF1AC;
    extern s32 lbl_801FFF6C;
    lbl_801F9A74[3] = lbl_801FF1AC;
    lbl_801FFF6C = arg0;
}

void HSD_DVDInit(void) {

}

u32 *HSD_AllocateXFB(s32 arg0, void *arg1) {
    extern s32 OSGetArenaLo(void);
    extern s32 OSGetArenaHi(void);
    extern void OSSetArenaLo(s32);
    extern u32 OSAllocFromHeap(s32, s32);
    extern void HSD_Panic(void *, s32, void *);
    extern u8 lbl_801A6AC0[];
    extern u8 lbl_801A6AD0[];
    extern u32 lbl_801F9A68[];
    extern s32 __OSCurrHeap;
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
            base[i] = OSAllocFromHeap(__OSCurrHeap, size);
        }
    } else {
        for (i = 0; i < arg0; i++) {
            base[i] = lo;
            lo = (lo + size + 0x1F) & ~0x1F;
        }
        if (lo > hi) {
            HSD_Panic("initialize.c", 0x10A, "No memory space remains for XFB.\n");
        }
        OSSetArenaLo(lo);
    }
    for (i = arg0; i < 3; i++) {
        base[i] = 0;
    }
    return base;
}

u32 HSD_AllocateFifo(s32 arg0) {
    extern s32 OSGetArenaLo(void);
    extern s32 OSGetArenaHi(void);
    extern void OSSetArenaLo(s32);
    extern u32 OSAllocFromHeap(s32, s32);
    extern void HSD_Panic(void *, s32, void *);
    extern s32 __OSCurrHeap;
    u32 ret;
    u32 lo;
    u32 hi;
    lo = (OSGetArenaLo() + 0x1F) & ~0x1F;
    hi = OSGetArenaHi() & ~0x1F;
    if (lo == 0 && hi == 0) {
        ret = OSAllocFromHeap(__OSCurrHeap, arg0);
        if (ret == 0) {
            HSD_Panic("initialize.c", 0x128, "cannot allocate memory for gx fifo.\n");
        }
    } else {
        ret = lo;
        lo += arg0;
        if (lo > OSGetArenaHi()) {
            HSD_Panic("initialize.c", 0x12F, "no space remains for gx fifo.\n");
        }
        OSSetArenaLo(lo);
    }
    return ret;
}

extern u8 lbl_801FAEA0[];
extern s32 lbl_801FF1BC;
extern f32 lbl_80201C3C;
extern f32 lbl_80201C40;
void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);
void GXInitLightPos(void *, f32, f32, f32);
void GXInitLightDir(void *, f32, f32, f32);
void GXInitLightColor(void *, s32 *);
void GXLoadLightObjImm(void *, s32);
void HSD_StateInvalidate(s32);
void HSD_GXInit(void) {
    u8 spC[0x40];
    s32 sp8;
    s32 *p;
    s32 i;
    GXInitLightPos(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    GXInitLightDir(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    GXInitLightAttn(spC, lbl_80201C3C, lbl_80201C40, lbl_80201C40, lbl_80201C3C, lbl_80201C40, lbl_80201C40);
    p = &sp8;
    sp8 = lbl_801FF1BC;
    GXInitLightColor(spC, p);
    i = 0;
    do {
        GXLoadLightObjImm(spC, HSD_Index2LightID(i));
        i++;
    } while (i < 8);
    HSD_StateInvalidate(-1);
}

extern St801F9A68 lbl_801F9A68;
extern s32 lbl_801FF1A0, lbl_801FF1B4, lbl_801FF1B8, lbl_801FF3B0, lbl_801FFF60, lbl_801FFF64;
extern s32 OSGetArenaLo(void);
extern s32 OSGetArenaHi(void);
extern void OSSetArenaLo(s32);
extern void OSSetCurrentHeap(s32);
extern s32 OSInitAlloc(s32, s32, s32);
extern s32 OSCreateHeap(s32, s32);
extern s32 OSGetPhysicalMemSize(void);
void HSD_ObjSetHeap(s32, s32);
void HSD_OSInit(void) {
    s32 a, lo, b, hi;
    s32 *g = (s32 *)&lbl_801F9A68;
    lo = OSGetArenaLo();
    hi = OSGetArenaHi();
    g[3] = OSGetPhysicalMemSize();
    g[4] = g[3] - OSGetArenaHi() + OSGetArenaLo() - g[5] - g[6];
    a = OSInitAlloc(lo, hi, lbl_801FF1B4);
    OSSetArenaLo(a);
    a = (a + 0x1F) & ~0x1F;
    b = hi & ~0x1F;
    lbl_801FF3B0 = OSCreateHeap(a, a + lbl_801FF1B8);
    a += lbl_801FF1B8;
    lbl_801FFF60 = a;
    lbl_801FFF64 = b;
    lbl_801FF1A0 = OSCreateHeap(a, b);
    OSSetCurrentHeap(lbl_801FF1A0);
    g[7] = b - a;
    HSD_ObjSetHeap(b - a, 0);
    OSSetArenaLo(b);
}

s32 HSD_GetHeap(void) {
    extern s32 lbl_801FF1A0;
    return lbl_801FF1A0;
}

void *fn_8014F5F4(void) {
    extern char lbl_801F9A74[];
    return lbl_801F9A74;
}

#pragma push
#pragma dont_inline off
s32 HSD_GetCurrentRenderPass(void) {
    extern s32 lbl_801FFF68;
    return lbl_801FFF68;
}
#pragma pop

extern s32 lbl_801FFF68;
extern s32 lbl_801FFF70;
extern s32 lbl_801FFF7C;
extern s32 lbl_801FF1A8;
extern u8 lbl_801FAEA0[];
extern void GXSetPixelFmt(s32, s32);
extern void GXSetFieldMode(u8, u32);
extern void GXInvalidateVtxCache(void);
extern void GXInvalidateTexAll(void);
void HSD_StartRender(s32 arg0) {
    extern s32 lbl_801FFF68;
    St801FAEA0 *s = (St801FAEA0 *)lbl_801FAEA0;
    lbl_801FFF68 = arg0;
    if (s->f19 != 0) {
        GXSetPixelFmt(2, lbl_801FF1A8);
    } else {
        GXSetPixelFmt(lbl_801FFF70, 0);
    }
    GXSetFieldMode(s->f18, s->f8 < s->f10);
    if (lbl_801FFF7C != 0) {
        if (lbl_801FFF7C & 1) {
            GXInvalidateVtxCache();
        }
        if (lbl_801FFF7C & 2) {
            GXInvalidateTexAll();
        }
        lbl_801FFF7C = 0;
    }
}

#pragma push
#pragma optimization_level 0
void fn_8014F6A8(void) {
    extern s32 lbl_801FFF68;
    switch (lbl_801FFF68) {
    case 3:
        break;
    }
}
#pragma pop

void fn_8014F6B4(s32 arg0) {
    extern s32 lbl_801FFF7C;
    lbl_801FFF7C |= arg0;
}

void HSD_ObjInit(void) {
    M2C_UNK HSD_RenderInitAllocData();
    M2C_UNK HSD_AObjInitAllocData();
    M2C_UNK HSD_FObjInitAllocData();
    M2C_UNK HSD_ZListInitAllocData();
    M2C_UNK HSD_VecInitAllocData();
    M2C_UNK HSD_MtxInitAllocData();
    M2C_UNK HSD_RObjInitAllocData();
    M2C_UNK HSD_IDInitAllocData();
    M2C_UNK HSD_ListInitAllocData();
    M2C_UNK HSD_ShadowInitAllocData();
    HSD_ListInitAllocData();
    HSD_AObjInitAllocData();
    HSD_FObjInitAllocData();
    HSD_IDInitAllocData();
    HSD_VecInitAllocData();
    HSD_MtxInitAllocData();
    HSD_RObjInitAllocData();
    HSD_RenderInitAllocData();
    HSD_ShadowInitAllocData();
    HSD_ZListInitAllocData();
}

void HSD_ObjDumpStat(void) {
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
        if (o == NULL) __assert(g + 0xB0, 0xED, &lbl_801FF21C);
        a = *(int *)(o + 0x10);
        o = (char *)p->fn();
        if (o == NULL) __assert(g + 0xB0, 0xDD, &lbl_801FF21C);
        b = *(int *)(o + 0xC);
        o = (char *)p->fn();
        if (o == NULL) __assert(g + 0xB0, 0xCD, &lbl_801FF21C);
        c = *(int *)(o + 8);
        OSReport(g + 0xBC, p->id, c, b, a);
        p++;
    }
}

s32 HSD_SetInitParameter(s32 kind, ...) {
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
