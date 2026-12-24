/* 0x8004A6F8-0x80051E30. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define Q32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef struct BRCtx {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    u8 b4;
    u8 b5;
    u8 pad6;
    u8 b7;
    u8 pad8[8];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s16 h2c, h2e, h30, h32, h34, h36, h38, h3a, h3c, h3e, h40;
} BRCtx;
typedef struct BRPad {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2c[0xc];
    s32 w38;
} BRPad;
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
typedef struct Fn50F90Ent { u8 pad0[0x20]; u32 unk20; u32 unk24; u32 unk28; u8 pad2C[0x14]; } Fn50F90Ent;
typedef struct Fn50F90Obj { u8 pad0[0x10]; s32 unk10; u8 pad14[0xC]; s32 unk20; u8 pad24[0x10]; s32 unk34; u32 flags[4]; s32 unk48[4]; s32 unk58[4]; } Fn50F90Obj;
typedef struct SelectSource {
    u8 pad_0[0x18];
    u32 *unk_18;
    u8 pad_1C[0x1C];
    s32 unk_38[4];
    s32 unk_48[4];
    s32 unk_58[4];
    s32 unk_68[4];
} SelectSource;
typedef struct SelectLoader {
    s32 flags;
    s32 unk_4;
    s32 state;
    SelectSource *source;
    s32 unk_10;
    s32 unk_14[4];
    s32 unk_24[4];
    s32 unk_34[4];
    s32 unk_44[4];
    s32 unk_54[4];
    s32 unk_64[4];
} SelectLoader;
typedef struct Fn8004BEF4Obj { s32 state; s32 unk4; s32 timer; u8 *unkC; } Fn8004BEF4Obj;
s32 fn_800083E8(s32 n);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

typedef struct SelectWork { u8 pad0[0x34]; s32 unk_34; s32 unk_38; u8 pad3C[0x10C]; } SelectWork;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; u8 pad58[0x60C]; SelectWork *f664; } GSt;
extern GSt lbl_801AAFF8;
extern u32 lbl_801A8C34[];
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern s32 strlen(const char *);
extern char lbl_801A8760[];
extern int fn_80007870();
extern void vsprintf(void *, const char *, void *);
s32 *fn_80007F88(s32, void *, s32);
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern void __assert(void *, int, void *);
extern s16 lbl_801AA188[];
extern u8 lbl_801FAEA0[];
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
void fn_80007A84(void *arg0);
s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
s32 fn_800083E8(s32 arg0);
void fn_800085D0();
void fn_800086B4(void);
s32 fn_80008924(const char *fmt, ...);
extern void vsprintf(void *, const char *, void *);
u8 *fn_80009974(u8 *arg0);
u8 *fn_80009974(u8 *arg0);
void fn_8000A224(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void fn_8000AB10(s32 unused, s32 a);
typedef struct A4C328 { u8 p0[2]; u8 f2; u8 p3; u8 f4; u8 f5; u8 p6; u8 f7; u8 p8[8]; void *f10; u8 p14[8]; s32 f1C; s32 f20; s32 f24; s32 f28; } A4C328;
typedef struct B4C328 { u8 p0[0x20]; s32 f20; s32 f24; s32 f28; u8 p2C[0xC]; s32 f38; s32 f3C; } B4C328;
extern void hsdDumpClassStat(int, int, int);
extern void HSD_ObjDumpStat(void);

/* objalloc.h */
typedef struct ObjAllocData4A748 { u32 flags; void *freehead; u32 used; u32 free; u32 peak; } ObjAllocData4A748;
static inline u32 ObjAllocGetUsing_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xCD, "data");
    }
    return data->used;
}
static inline u32 ObjAllocGetFreed_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xDD, "data");
    }
    return data->free;
}
static inline u32 ObjAllocGetPeak_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xED, "data");
    }
    return data->peak;
}
extern void fn_800077F8(void *, s32);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
void fn_8000FD54(s32 arg0);
void *fn_800101C0(s32 arg0);
s32 fn_8001360C(s32 unused);
s32 fn_800136C8(s32 unused);
void fn_800220C8(void *arg, s32 b);
extern s16 lbl_801AA188[];
void fn_8002354C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
s32 fn_800249A8(s32 unused);
extern u8 lbl_801A8C74[];
extern s32 fn_800083E8(s32);
extern void *memset(void *, int, u32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
s32 sprintf(char *s, const char *fmt, ...);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
s32 fn_8004A6F8(void) {
    extern void *fn_80007870(void *, s32);
    extern void fn_8004A748(void);
    char *p = fn_80007870(lbl_801A8760, 0x28);
    *(void **)((char *)lbl_801AA1F8 + 8) = fn_8004A748;
    *(void **)((char *)lbl_801AA1F8 + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    return 0;
}

s16 fn_8004A748(void *arg0, B4C328 *b) {
    extern char lbl_801A8760[];
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801A8D78[];
    extern ObjAllocData4A748 lbl_801FC30C;
    extern void fn_8004ABA0(void);
    extern void fn_8000A300(void *, void *, s32);
    extern void fn_8000A33C(void *);
    extern void fn_8004ACA0(void *);
    extern void fn_8004B300(void *);
    extern void fn_800077F8(void *, void *);
    A4C328 *a = arg0;
    u32 t;
    switch (a->f1C) {
    case 0:
        a->f20 = 0;
        a->f24 = -1;
        fn_8000A300(a, (void *)fn_8004ABA0, 6);
        a->f5 = 1;
        a->f10 = a;
        a->f1C++;
        break;
    case 1:
        if (lbl_801AA1F8[1] == 0) {
            if ((b->f28 & 0x1000) || b->f38 < 0) {
                fn_8008F5E8(0x300, 2, 0x7F00, 0);
                lbl_801AA1F8[1] = 0xF;
                lbl_801AA1F8[2] = 0;
                a->f7 = 1;
                a->f2 = 0;
                if (((B4C328 *)lbl_801A8C74)[1].f28 & 0x1000) {
                    a->f24 = 1;
                }
                if (((B4C328 *)lbl_801A8C74)[0].f28 & 0x1000) {
                    a->f24 = 0;
                }
                if (b->f38 < 0) {
                    a->f24 = -1 - b->f38;
                }
            }
            lbl_801AA1F8[0] = lbl_801AA1F8[1] ^ lbl_801AA1F8[2];
        } else if (lbl_801AA1F8[1] > 0) {
            if (a->f24 >= 0) {
                b->f28 = ((B4C328 *)lbl_801A8C74)[a->f24].f28;
                b->f20 = ((B4C328 *)lbl_801A8C74)[a->f24].f20;
                b->f24 = ((B4C328 *)lbl_801A8C74)[a->f24].f24;
            }
            lbl_801AA1F8[2] = 0;
            if (a->f2 != 0xF8) {
                if (!(b->f24 & 0x60)) {
                    fn_8000A33C(a);
                }
                t = b->f28 & 0x1000;
                if (t != 0 && (b->f24 & 0x10)) {
                    fn_8008F5E8(0x300, 5, 0x7F00, 0);
                    a->f1C = 0xF0;
                } else if (a->f7 == 1) {
                    if (t != 0) {
                        fn_8008F5E8(0x300, 4, 0x7F00, 0);
                        lbl_801AA1F8[1] = -4;
                        lbl_801AA1F8[2] = 0;
                        lbl_801AA1F8[0] = 0xF;
                    } else {
                        if (b->f20 & 0x10) {
                            lbl_801AA1F8[2] = 0xF;
                        }
                        lbl_801AA1F8[0] = lbl_801AA1F8[1] ^ lbl_801AA1F8[2];
                    }
                } else if (t != 0) {
                    fn_8008F5E8(0x300, 6, 0x7F00, 0);
                    a->f2 = 0xF8;
                    switch (a->f7) {
                    case 2:
                        fn_8004ACA0(a);
                        break;
                    case 3:
                        fn_8004B300(a);
                        break;
                    case 4:
                        fn_80007A84(lbl_801A8760);
                        a->f2 = 0;
                        break;
                    case 5:
                        fn_800086B4();
                        fn_8000FD54(0);
                        fn_800101C0(1);
                        a->f2 = 0;
                        break;
                    case 6:
                        hsdDumpClassStat(0, 1, 1);
                        ObjAllocGetUsing_8004A748(&lbl_801FC30C);
                        ObjAllocGetFreed_8004A748(&lbl_801FC30C);
                        ObjAllocGetPeak_8004A748(&lbl_801FC30C);
                        HSD_ObjDumpStat();
                        a->f2 = 0;
                        break;
                    default:
                        a->f2 = 0;
                        break;
                    }
                    lbl_801AA1F8[0] = lbl_801AA1F8[1] ^ lbl_801AA1F8[2];
                }
            }
        } else {
            if (lbl_801AA1F8[1] < 0) {
                lbl_801AA1F8[1]++;
            }
            lbl_801AA1F8[0] = 0xF;
        }
        break;
    case 0xF0:
        a->f1C++;
    case 0xF1:
        a->f1C = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = a->f20;
        *(s32 *)(lbl_801AA1F8 + 4) = 0;
        *(s32 *)(lbl_801AA1F8 + 6) = 0;
        fn_800077F8(lbl_801A8760, a);
        return -1;
    }
    return lbl_801AA1F8[0];
}

s32 fn_8004ABA0(s32 arg0, u16 arg1) {
    extern char lbl_8017F584[];
    extern char lbl_8017F594[];
    extern char lbl_801FE140[8];
    extern char lbl_801FE148[8];
    extern char lbl_801FE150[8];
    extern char lbl_801FE158[8];
    extern char lbl_801FE160[8];
    switch (arg1) {
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 0x1FF:
        break;
    case 0x100: fn_80008924(lbl_8017F584); break;
    case 0x101: fn_80008924(lbl_8017F594); break;
    case 0x102: fn_80008924(lbl_801FE140); break;
    case 0x103: fn_80008924(lbl_801FE148); break;
    case 0x104: fn_80008924(lbl_801FE150); break;
    case 0x105: fn_80008924(lbl_801FE158); break;
    case 0x106: fn_80008924(lbl_801FE160); break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_8004ACA0(s32 arg0) {
    extern s32 fn_8004ACEC(u8 *, u32);
    s32 *p = fn_80007EFC(0xA, fn_8004ACEC, 0x30);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

s32 fn_8004ACEC(u8 *arg0, u32 arg1) {
    extern s32 fn_8004AE6C(s16 *, u16);
    extern u8 lbl_801AA0EC[];
    u8 *t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8000A300(arg0, (s32)fn_8004AE6C, 6);
        arg0[5] = 1;
        *(void **)(arg0 + 0x10) = arg0;
        *(s16 *)(arg0 + 0x24) = *(s32 *)(lbl_801AA0EC + 0);
        *(s16 *)(arg0 + 0x26) = *(s32 *)(lbl_801AA0EC + 4);
        *(s16 *)(arg0 + 0x28) = *(s32 *)(lbl_801AA0EC + 8);
        *(s16 *)(arg0 + 0x2C) = *(s32 *)(lbl_801AA0EC + 0x34);
        *(s16 *)(arg0 + 0x2E) = *(s32 *)(lbl_801AA0EC + 0x38);
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((void *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1: {
        struct { u8 pad[0x54]; s32 a; s32 pad2; s32 b; } *g = (void *)lbl_801A8D78;
        *(s32 *)(arg0 + 0x1C) = -1;
        g->b = *(s32 *)(arg0 + 0x20);
        g->a = g->a + 1;
        t = *(u8 **)(arg0 + 0xC);
        if (t != 0) {
            t[2] = 0;
        }
        fn_800085D0(arg0);
        break;
    }
    }
    return 0;
}

extern s32 fn_8000A720(s16 *, s16, s16, s32);
extern void fn_8000AB10(s32, s32);
extern void HSD_VISetConfigure(s32);
s32 fn_8004AE6C(s16 *arg0, u16 arg1) {
    extern s32 lbl_8017F578[];
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801AA0EC[];
    extern u8 lbl_801FAEA0[];
    s32 pad[2];
    s32 *s = lbl_8017F578;
    switch (arg1) {
    case 0x100:
        fn_80008924((char *)s + 0x148);
        break;
    case 0x1FF:
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xF) && fn_8000A720(arg0 + 0x12, 0, 8, 1)) {
            *(s32 *)lbl_801AA0EC = arg0[0x12];
            HSD_VISetConfigure(s[arg0[0x12] + 0xA]);
        }
        break;
    case 0x101:
        fn_80008924((char *)s + 0x158, s[arg0[0x12] + 0x37]);
        break;
    case 2:
        if (!(lbl_801A8C34[9] & 0xF) && fn_8000A720(arg0 + 0x13, 0, 2, 1)) {
            *(s32 *)(lbl_801AA0EC + 4) = arg0[0x13];
        }
        break;
    case 0x102:
        fn_80008924((char *)s + 0x168, s[arg0[0x13] + 0x4C]);
        break;
    case 3:
        if (!(lbl_801A8C34[9] & 0xF) && fn_8000A720(arg0 + 0x14, 0, 2, 1)) {
            *(s32 *)(lbl_801AA0EC + 8) = arg0[0x14];
            *(s32 *)(lbl_801FAEA0 + 0x44) = arg0[0x14];
        }
        break;
    case 0x103:
        fn_80008924((char *)s + 0x178, s[arg0[0x14] + 0x4F]);
        break;
    case 4:
        if (!(lbl_801A8C34[9] & 0xF) && fn_8000A720(arg0 + 0x16, 0, 1, 1)) {
            *(s32 *)(lbl_801AA0EC + 0x34) = arg0[0x16];
        }
        break;
    case 0x104:
        fn_80008924((char *)s + 0x188);
        fn_8000AB10((s32)arg0, arg0[0x16]);
        break;
    case 5:
        if (!(lbl_801A8C34[9] & 0xF) && fn_8000A720(arg0 + 0x17, 0, 1, 1)) {
            *(s32 *)(lbl_801AA0EC + 0x38) = arg0[0x17];
        }
        break;
    case 0x105:
        fn_80008924((char *)s + 0x194);
        fn_8000AB10((s32)arg0, arg0[0x17]);
        break;
    case 6:
        if (!(lbl_801A8C34[9] & 0xF)) {
            fn_8000A720(arg0 + 0x15, 0, 0xFF, 1);
        }
        break;
    case 0x106:
        fn_80008924((char *)s + 0x1A0, arg0[0x15]);
        break;
    default:
        return 1;
    }
    return 0;
}

void fn_8004B188(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        arg0[0x38 / 2] = lbl_801AA188[0x14 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x24 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x1C / 2];
        break;
    case 1:
        arg0[0x38 / 2] = lbl_801AA188[0x16 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x26 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x1E / 2];
        break;
    case 2:
        arg0[0x38 / 2] = lbl_801AA188[0x18 / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x28 / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x20 / 2];
        break;
    case 3:
        arg0[0x38 / 2] = lbl_801AA188[0x1A / 2];
        arg0[0x3A / 2] = lbl_801AA188[0x2A / 2];
        arg0[0x3C / 2] = lbl_801AA188[0x22 / 2];
        break;
    }
}

void fn_8004B244(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        lbl_801AA188[0x14 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x24 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x1C / 2] = arg0[0x3C / 2];
        break;
    case 1:
        lbl_801AA188[0x16 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x26 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x1E / 2] = arg0[0x3C / 2];
        break;
    case 2:
        lbl_801AA188[0x18 / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x28 / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x20 / 2] = arg0[0x3C / 2];
        break;
    case 3:
        lbl_801AA188[0x1A / 2] = arg0[0x38 / 2];
        lbl_801AA188[0x2A / 2] = arg0[0x3A / 2];
        lbl_801AA188[0x22 / 2] = arg0[0x3C / 2];
        break;
    }
}

s32 fn_8004B300(s32 arg0) {
    extern void fn_8004B34C(void);
    s32 *p = fn_80007EFC(0xA, fn_8004B34C, 0x40);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

extern s32 fn_8004B588(s16 *, u16);
s32 fn_8004B34C(u8 *arg0, u32 arg1) {
    u32 *flags;
    u8 *t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8000A300(arg0, (s32)fn_8004B588, 0xD);
        arg0[5] = 1;
        *(void **)(arg0 + 0x10) = arg0;
        *(s16 *)(arg0 + 0x24) = lbl_801AA188[0x17];
        *(s16 *)(arg0 + 0x26) = lbl_801AA188[0x18];
        flags = (u32 *)((u8 *)lbl_801AA188 + 4);
        *(s16 *)(arg0 + 0x28) = (*flags & 4) ? 1 : 0;
        *(s16 *)(arg0 + 0x2A) = (*flags & 8) ? 1 : 0;
        *(s16 *)(arg0 + 0x2C) = (*flags & 0x10) ? 1 : 0;
        *(s16 *)(arg0 + 0x2E) = (*flags & 0x20) ? 1 : 0;
        *(s16 *)(arg0 + 0x30) = (*flags & 0x80) ? 1 : 0;
        *(s16 *)(arg0 + 0x32) = (*flags & 0x40) ? 1 : 0;
        *(s16 *)(arg0 + 0x34) = (*flags & 0x100) ? 1 : 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((void *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1: {
        struct { u8 pad[0x54]; s32 a; s32 pad2; s32 b; } *g = (void *)lbl_801A8D78;
        *(s32 *)(arg0 + 0x1C) = -1;
        g->b = *(s32 *)(arg0 + 0x20);
        g->a = g->a + 1;
        t = *(u8 **)(arg0 + 0xC);
        if (t != 0) {
            t[2] = 0;
        }
        fn_800085D0(arg0);
        break;
    }
    }
    return 0;
}

s32 fn_8004B588(s16 *p, u16 arg1) {
    extern char lbl_8017F578[];
    extern u32 lbl_801A8C34[];
    extern s16 lbl_801AA188[];
    extern char lbl_801FE174, lbl_801FE17C, lbl_801FE184;
    extern char lbl_801FE18C, lbl_801FE194, lbl_801FE19C, lbl_801FE1A4, lbl_801FE1AC, lbl_801FE1B4, lbl_801FE1BC, lbl_801FE1C4, lbl_801FE1CC, lbl_801FE1D4, lbl_801FE1DC, lbl_801FE1E4, lbl_801FE1EC, lbl_801FE1F4, lbl_801FE1FC;
    extern char lbl_801FE204, lbl_801FE20C, lbl_801FE214, lbl_801FE21C, lbl_801FE224, lbl_801FE22C, lbl_801FE234, lbl_801FE23C;
    extern char lbl_801FE244, lbl_801FE24C, lbl_801FE254, lbl_801FE25C, lbl_801FE264, lbl_801FE26C, lbl_801FE274;
    char *s = lbl_8017F578;
#define FLG_ (*(u32 *)((u8 *)lbl_801AA188 + 4))
    fn_8004B188(p);
    switch (arg1) {
    case 0x100:
        fn_80008924(s + 0x1b0);
        break;
    case 1:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x1b, 0, 3, 1);
            fn_8004B188(p);
        }
        break;
    case 0x101:
        fn_80008924(s + 0x1c0, p[0x1b]);
        break;
    case 2:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x1c, 0, 3, 1);
            fn_8004B244(p);
        }
        break;
    case 0x102:
        fn_80008924(s + 0x1cc);
        switch (p[0x1c]) {
        case 0: fn_80008924(&lbl_801FE174); break;
        case 1: fn_80008924(&lbl_801FE17C); break;
        case 2: fn_80008924(&lbl_801FE184); break;
        case 3: fn_80008924(s + 0x1d8); break;
        }
        break;
    case 3:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x1d, 0, 0xf, 1);
            fn_8004B244(p);
        }
        break;
    case 0x103:
        fn_80008924(s + 0x1e8);
        switch (p[0x1d]) {
        case 0: fn_80008924(&lbl_801FE18C); break;
        case 1: fn_80008924(&lbl_801FE194); break;
        case 2: fn_80008924(&lbl_801FE19C); break;
        case 3: fn_80008924(&lbl_801FE1A4); break;
        case 4: fn_80008924(&lbl_801FE1AC); break;
        case 5: fn_80008924(&lbl_801FE1B4); break;
        case 6: fn_80008924(&lbl_801FE1BC); break;
        case 7: fn_80008924(&lbl_801FE1C4); break;
        case 8: fn_80008924(&lbl_801FE1CC); break;
        case 9: fn_80008924(&lbl_801FE1D4); break;
        case 10: fn_80008924(&lbl_801FE1DC); break;
        case 11: fn_80008924(&lbl_801FE1E4); break;
        case 12: fn_80008924(&lbl_801FE1EC); break;
        case 13: fn_80008924(&lbl_801FE1F4); break;
        case 14: fn_80008924(&lbl_801FE1FC); break;
        default: fn_80008924(&lbl_801FE18C); break;
        }
        break;
    case 4:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x1e, 0, 7, 1);
            fn_8004B244(p);
        }
        break;
    case 0x104:
        fn_80008924(s + 0x1f4);
        switch (p[0x1e]) {
        case 0: fn_80008924(&lbl_801FE204); break;
        case 1: fn_80008924(&lbl_801FE20C); break;
        case 2: fn_80008924(&lbl_801FE214); break;
        case 3: fn_80008924(&lbl_801FE21C); break;
        case 4: fn_80008924(&lbl_801FE224); break;
        case 5: fn_80008924(&lbl_801FE22C); break;
        case 6: fn_80008924(&lbl_801FE234); break;
        case 7: fn_80008924(&lbl_801FE23C); break;
        }
        break;
    case 5:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x12, 0, 3, 1);
            lbl_801AA188[0x17] = p[0x12];
        }
        break;
    case 0x105:
        fn_80008924(s + 0x200);
        switch (p[0x12]) {
        case 0: fn_80008924(&lbl_801FE174); break;
        case 1: fn_80008924(&lbl_801FE17C); break;
        case 2: fn_80008924(&lbl_801FE184); break;
        case 3: fn_80008924(s + 0x1d8); break;
        }
        break;
    case 6:
        if (!(lbl_801A8C34[9] & 0xf)) {
            fn_8000A720(p + 0x13, 0, 7, 1);
            lbl_801AA188[0x18] = p[0x13];
        }
        break;
    case 0x106:
        fn_80008924(s + 0x1f4);
        switch (p[0x13]) {
        case 0: fn_80008924(&lbl_801FE204); break;
        case 1: fn_80008924(&lbl_801FE244); break;
        case 2: fn_80008924(&lbl_801FE24C); break;
        case 3: fn_80008924(&lbl_801FE254); break;
        case 4: fn_80008924(&lbl_801FE25C); break;
        case 5: fn_80008924(&lbl_801FE264); break;
        case 6: fn_80008924(&lbl_801FE26C); break;
        case 7: fn_80008924(&lbl_801FE274); break;
        }
        break;
    case 7:
        if (fn_8000A720(p + 0x14, 0, 1, 1)) {
            if (p[0x14] != 0) FLG_ |= 4; else FLG_ &= ~4;
        }
        break;
    case 0x107:
        fn_80008924(s + 0x20c);
        fn_8000AB10((s32)p, p[0x14]);
        break;
    case 8:
        if (fn_8000A720(p + 0x15, 0, 1, 1)) {
            if (p[0x15] != 0) FLG_ |= 8; else FLG_ &= ~8;
        }
        break;
    case 0x108:
        fn_80008924(s + 0x218);
        fn_8000AB10((s32)p, p[0x15]);
        break;
    case 9:
        if (fn_8000A720(p + 0x16, 0, 1, 1)) {
            if (p[0x16] != 0) FLG_ |= 0x10; else FLG_ &= ~0x10;
        }
        break;
    case 0x109:
        fn_80008924(s + 0x224);
        fn_8000AB10((s32)p, p[0x16]);
        break;
    case 10:
        if (fn_8000A720(p + 0x17, 0, 1, 1)) {
            if (p[0x17] != 0) FLG_ |= 0x20; else FLG_ &= ~0x20;
        }
        break;
    case 0x10a:
        fn_80008924(s + 0x230);
        fn_8000AB10((s32)p, p[0x17]);
        break;
    case 11:
        if (fn_8000A720(p + 0x18, 0, 1, 1)) {
            if (p[0x18] != 0) FLG_ |= 0x80; else FLG_ &= ~0x80;
            if (p[0x18] != 0) fn_8001360C(0); else fn_800136C8(0);
        }
        break;
    case 0x10b:
        fn_80008924(s + 0x23c);
        fn_8000AB10((s32)p, p[0x18]);
        break;
    case 12:
        if (fn_8000A720(p + 0x1a, 0, 1, 1)) {
            if (p[0x1a] != 0) FLG_ |= 0x100; else FLG_ &= ~0x100;
        }
        break;
    case 0x10c:
        fn_80008924(s + 0x248);
        fn_8000AB10((s32)p, p[0x1a]);
        break;
    case 13:
        if (fn_8000A720(p + 0x19, 0, 1, 1)) {
            if (p[0x19] != 0) FLG_ |= 0x40; else FLG_ &= ~0x40;
        }
        break;
    case 0x10d:
        fn_80008924(s + 0x254);
        fn_8000AB10((s32)p, p[0x19]);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

typedef struct Fn4C014Pad { u8 pad[0x20]; u32 f20; u32 pad24; u32 f28; } Fn4C014Pad;
typedef struct Fn4C014 {
    s32 state;
    s32 f4;
    u8 *f8;
    Fn4C014Pad *pad;
    s16 sel;
} Fn4C014;
void fn_80068DC8(s32);
s32 fn_8004BEF4(Fn8004BEF4Obj *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    if (arg0->timer != 0) {
        arg0->timer = arg0->timer - 1;
        return 0;
    }
    switch (arg0->state) {
    case 0:
        fn_80068DC8(0);
        arg0->unk4 = 0;
        arg0->state = 1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF8;
        }
        break;
    case 1:
        if (*(s32 *)(lbl_801A8D78 + 0x5C) == 1) {
            arg0->timer = 0x14;
            arg0->state = 0xF0;
        }
        break;
    case 0xF0:
        arg0->state = arg0->state + 1;
    case 0xF1:
        arg0->state = -1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF9;
        }
        *(s32 *)(lbl_801A8D78 + 0x5C) = arg0->unk4;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_8004C014(Fn4C014 *p, u32 arg1) {
    extern char lbl_801FE27C, lbl_801FE284, lbl_801FE28C, lbl_801FE294;
    extern u8 lbl_801A8D78[];
    extern f32 lbl_802009B0;
    extern f32 fn_800A9F00(char *, s32, s32, s32, s32, void *);
    extern void fn_800A7B30(s32);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A7A8C(s32);
    extern void fn_800A83C0(s32, s32, s32, s32, s32, s32, s32);
    extern int strlen(const char *);
    char buf[0x50];
    s32 sp10[2];
    s32 len;
    u32 col;
    if (arg1 != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->f4 = 0;
        p->sel = 1;
        p->state = 1;
        if (p->f8 != NULL) {
            p->f8[2] = 0xF8;
        }
        break;
    case 1:
        sprintf(buf, &lbl_801FE27C);
        len = strlen(buf);
        fn_800A83C0(0, (s32)(fn_800A9F00(buf, 0x12, 0x12, 0, 0, sp10) - lbl_802009B0), 0x58, 0xA0, (len + 1) * 0x12, 0x3A, 0);
        fn_800A7B30(2);
        fn_800A73DC(-1);
        fn_800A71CC(0x12, 0x12);
        fn_800A76F0(0x125, 0x60);
        fn_800A6B0C((u32)&lbl_801FE284);
        col = 0xA0A0A0FF;
        if (p->sel == 0) {
            col = 0xFF8020FF;
        }
        fn_800A73DC(col);
        fn_800A76F0(0x113, 0x76);
        fn_800A6B0C((u32)&lbl_801FE28C);
        col = 0xA0A0A0FF;
        if (p->sel != 0) {
            col = 0xFF8020FF;
        }
        fn_800A73DC(col);
        fn_800A76F0(0x113, 0x76);
        fn_800A6B0C((u32)&lbl_801FE294);
        fn_800A7A8C(-3);
        if (p->pad->f20 & 0xC0003) {
            fn_8008F5E8(0x300, 8, 0x7F00, 0);
            p->sel ^= 1;
        }
        if (p->pad->f28 & 0x100) {
            p->f4 = p->sel;
            p->state = 0xF0;
        }
        if (p->pad->f28 & 0x200) {
            p->f4 = 2;
            p->state = 0xF0;
        }
        break;
    case 0xF0:
        if (p->f4 == 0) {
            *(u32 *)(lbl_801A8D78 + 0x1370) |= 0x20;
        }
        if (p->f4 == 0) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
        } else {
            fn_8008F5E8(0x300, 5, 0x7F00, 0);
        }
        p->state++;
    case 0xF1:
        p->state = -1;
        if (p->f8 != NULL) {
            p->f8[2] = 0xF9;
        }
        *(s32 *)(lbl_801A8D78 + 0x5C) = p->f4;
        fn_800085D0(p);
        break;
    }
    return 0;
}

s32 fn_8004C2D8(void) {
    extern void *fn_80007870(void *, s32);
    extern void fn_8004C328(void);
    char *p = fn_80007870(lbl_801A8760, 0x2C);
    *(void **)((char *)lbl_801AA1F8 + 8) = fn_8004C328;
    *(void **)((char *)lbl_801AA1F8 + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    return 0;
}

s16 fn_8004C328(A4C328 *a, B4C328 *b) {
    typedef struct E4C { u8 p0[0x20]; s32 f20; s32 f24; s32 f28; u8 p2C[0x14]; } E4C;
    extern char lbl_801A8760[];
    extern f32 lbl_802009B4;
    extern f32 lbl_802009B8;
    extern f32 lbl_802009BC;
    extern void fn_8004C7AC(void);
    extern void fn_8004BEF4(void);
    extern void fn_8004C014(void);
    extern void fn_800077F8(void *, void *, void *);
    extern void fn_8008E740(s32);
    extern void fn_800B1B6C(s32, f32, f32, f32);
    extern void fn_800B1ACC(s32);
    extern void fn_800B1A68(s32, s32);
    s16 *r;
    s16 *c;
    s16 v;
    s32 sw;
    s32 *q;
    sw = a->f1C;
    switch (sw) {
    case 0:
        a->f24 = 0;
        fn_8000A300(a, (s32)fn_8004C7AC, 3);
        a->f4 = 0xFF;
        a->f5 = 0;
        a->f10 = a;
        a->f1C = a->f1C + 1;
        break;
    case 1:
        r = &lbl_801AA1F8[1];
        v = *r;
        if (v == 0) {
            if ((b->f28 & 0x1000) || b->f38 < 0) {
                fn_8008F5E8(0x300, 2, 0x7F00, 0);
                fn_8000A224();
                *r = 0xF;
                c = lbl_801AA1F8;
                c[2] = 0;
                a->f7 = 1;
                a->f2 = 0;
                fn_8008E740(0);
                *(u8 **)((char *)c + 0x10) = fn_80009974((u8 *)1);
                if (*(u32 *)((u8 *)lbl_801A8C74 + 0x68) & 0x1000) {
                    a->f28 = 1;
                }
                if (*(u32 *)((u8 *)lbl_801A8C74 + 0x28) & 0x1000) {
                    a->f28 = 0;
                }
                if (b->f38 < 0) {
                    a->f28 = -1 - b->f38;
                }
            }
            lbl_801AA1F8[0] = *r ^ lbl_801AA1F8[2];
        } else if (v > 0) {
            if (a->f28 >= 0) {
                b->f28 = ((E4C *)lbl_801A8C74)[a->f28].f28;
                b->f20 = ((E4C *)lbl_801A8C74)[a->f28].f20;
                b->f24 = ((E4C *)lbl_801A8C74)[a->f28].f24;
            }
            c = &lbl_801AA1F8[2];
            lbl_801AA1F8[2] = 0;
            if (a->f2 == 0xF9) {
                a->f2 = 0;
                if (a->f7 == 3 && *(s32 *)(lbl_801A8D78 + 0x5C) == 0) {
                    fn_800B1B6C(0, lbl_802009B4, lbl_802009B8, lbl_802009BC);
                    fn_800B1B6C(1, lbl_802009B4, lbl_802009B4, lbl_802009B4);
                    fn_800B1ACC(0);
                    fn_800B1A68(0, 0);
                    fn_8008E740(-1);
                    a->f20 = 0;
                    a->f1C = a->f1C + 1;
                    break;
                }
            }
            if (a->f2 != 0xF8) {
                if (!(b->f24 & 0x60)) {
                    fn_8000A33C(0);
                }
                if ((b->f28 & 0x200) || (b->f28 & 0x1000)) {
                    fn_8008F5E8(0x300, 4, 0x7F00, 0);
                    *r = -10;
                    *c = 0;
                    lbl_801AA1F8[0] = 0xF;
                } else if (a->f7 == 1) {
                    if (b->f28 & 0x100) {
                        fn_8008F5E8(0x300, 4, 0x7F00, 0);
                        *r = -10;
                        *c = 0;
                        lbl_801AA1F8[0] = 0xF;
                    } else {
                        lbl_801AA1F8[0] = *r ^ *c;
                    }
                } else if (b->f28 & 0x100) {
                    a->f2 = 0xF8;
                    switch (a->f7) {
                    case 2:
                        fn_8008F5E8(0x300, 6, 0x7F00, 0);
                        q = fn_80007F88(10, fn_8004BEF4, 0x10);
                        q[0] = 0;
                        q[2] = 0;
                        q[3] = (s32)a;
                        break;
                    case 3:
                        fn_8008F5E8(0x300, 6, 0x7F00, 0);
                        q = fn_80007F88(10, fn_8004C014, 0x14);
                        q[0] = 0;
                        q[3] = (s32)b;
                        q[2] = (s32)a;
                        break;
                    default:
                        a->f2 = 0;
                        break;
                    }
                    lbl_801AA1F8[0] = *r ^ *c;
                }
            }
        } else {
            if (*r < 0) {
                *r = *r + 1;
            }
            if (*r == 0) {
                fn_8008E740(-1);
                fn_80009974(*(u8 **)((char *)lbl_801AA1F8 + 0x10));
            }
            lbl_801AA1F8[0] = 0xF;
        }
        break;
    case 2:
        a->f20 = a->f20 + 1;
        if (a->f20 > 10) {
            a->f1C = 0xF0;
        }
        break;
    case 0xF0:
        a->f1C = sw + 1;
    case 0xF1:
        a->f1C = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = a->f24;
        *(s32 *)((char *)lbl_801AA1F8 + 8) = 0;
        *(s32 *)((char *)lbl_801AA1F8 + 0xC) = 0;
        fn_800077F8(lbl_801A8760, a, lbl_801AA1F8);
        return -1;
    }
    return lbl_801AA1F8[0];
}

s32 fn_8004C7AC(void *arg0, u16 arg1) {
    M2C_UNK fn_800A6B0C(M2C_UNK *);
    M2C_UNK fn_800A71CC(M2C_UNK, M2C_UNK);
    M2C_UNK fn_800A73DC(M2C_UNK);
    M2C_UNK fn_800A76F0(s16, s16);
    M2C_UNK fn_800A7A8C(M2C_UNK);
    M2C_UNK fn_800A83C0(M2C_UNK, s32, s32, M2C_UNK, s32, M2C_UNK, M2C_UNK);
    f32 fn_800A9F00(char *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *);
    M2C_UNK sprintf(char *, char *, ...);
    s32 strlen(char *);
    extern char lbl_8017F854[];
    extern M2C_UNK lbl_8017F870[];
    extern M2C_UNK lbl_801FE284;
    extern M2C_UNK lbl_801FE29C;
    extern M2C_UNK lbl_801FE2A4;
    extern f32 lbl_802009B0;
    char sp18[0x58];
    M2C_UNK sp10[2];
    M2C_UNK var_r30;
    s32 var_r29;
    s32 var_r28;
    s32 temp_r0;
    s32 temp_r31;
    s32 id = arg1;

    var_r30 = 0xA0A0A0FF;
    if (id == (s32) (M2C_FIELD(arg0, u8 *, 7) + 0x100)) {
        var_r30 = 0xFF8020FF;
    }
    temp_r0 = id - 0x100;
    var_r29 = 0x11C;
    var_r28 = 0x60;
    if (temp_r0 != 0) {
        var_r28 = temp_r0 * 0x12;
        var_r29 = 0xCC;
        var_r28 += 0x64;
    }
    fn_800A71CC(0x12, 0x12);
    fn_800A73DC(var_r30);
    fn_800A76F0(var_r29, var_r28);
    switch (id) {
    case 0x100:
        sprintf(sp18, lbl_8017F854);
        temp_r31 = strlen(sp18);
        fn_800A83C0(0, (s32) (fn_800A9F00(sp18, 0x12, 0x12, 0, 0, sp10) - lbl_802009B0), var_r28 - 9, 0xA0, (temp_r31 + 1) * 0x12, 0x5E, 0);
        fn_800A7B30(2);
        fn_800A73DC(-1);
        fn_800A6B0C(&lbl_801FE29C);
        fn_800A7A8C(-3);
        break;
    case 0x101:
        fn_800A7B30(2);
        fn_800A6B0C(&lbl_801FE2A4);
        fn_800A7A8C(-3);
        break;
    case 0x102:
        fn_800A7B30(2);
        fn_800A6B0C(lbl_8017F870);
        fn_800A7A8C(-3);
        break;
    case 0x103:
        fn_800A7B30(2);
        fn_800A6B0C(&lbl_801FE284);
        fn_800A7A8C(-3);
        break;
    case 1:
    case 2:
    case 3:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_8004C984(void) {
    extern void *fn_80007870(void *, s32);
    extern void fn_8004CA04(void);
    char *p = fn_80007870(lbl_801A8760, 0x44);
    *(void **)((char *)lbl_801AA1F8 + 8) = fn_8004CA04;
    *(void **)((char *)lbl_801AA1F8 + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x2C) = 0;
    *(s16 *)(p + 0x2E) = 1;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 1;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x36) = 0;
    *(s16 *)(p + 0x38) = 0;
    *(s16 *)(p + 0x3A) = 0;
    *(s16 *)(p + 0x3C) = 0;
    *(s16 *)(p + 0x3E) = 0;
    *(s16 *)(p + 0x40) = 0;
    return 0;
}

s16 fn_8004CA04(BRCtx *a0, BRPad *a1)
{
    extern u8 lbl_801A8C74[];
    extern u8 lbl_801A8D78[];
    extern char lbl_801A8760[];
    extern f32 lbl_802009B4;
    extern f32 lbl_802009B8;
    extern f32 lbl_802009BC;
    extern void fn_8004BEF4(void);
    extern void fn_8004C014(void);
    extern void fn_8004D300(void);
    extern void fn_8000A300(void *, void *, s32);
    extern void fn_8000A224(void);
    extern void fn_8000A33C(void);
    extern void fn_8008E740(s32);
    extern s32 fn_8008F5E8(s32, s32, s32, s32);
    extern s32 fn_80009974(s32);
    extern void fn_800B1B6C(s32, f32, f32, f32);
    extern void fn_800B1ACC(s32);
    extern void fn_800B1A68(s32, s32);
    extern void fn_800083E8(s32);
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void fn_800077F8(void *, void *, void *);
    s16 *p1;
    u32 *f;
    s32 t;
    s16 h;
    s32 st = a0->w1c;

    switch (st) {
    case 0:
        a0->w24 = 0;
        fn_8000A300(a0, fn_8004D300, 0xf);
        a0->b4 = 0xff;
        a0->b5 = 0;
        a0->w10 = (s32)a0;
        a0->w1c = a0->w1c + 1;
        break;
    case 1:
        h = a0->h2c;
        if (h == 0xb || h == 0xc) {
            u32 *g = *(u32 **)((u8 *)&lbl_801AAFF8 + 0x664);
            u32 v = *g;
            if (v & 0x01000000) {
                *g = v | 0x800000;
            } else if (a0->h32 != 0) {
                *g = v & ~0x800000;
            } else {
                *g = v | 0x800000;
            }
        } else {
            if (a0->h32 != 0) {
                u32 *g = *(u32 **)((u8 *)&lbl_801AAFF8 + 0x664);
                *g &= ~0x800000;
            } else {
                u32 *g = *(u32 **)((u8 *)&lbl_801AAFF8 + 0x664);
                *g |= 0x800000;
            }
        }
        p1 = &lbl_801AA1F8[1];
        if (*p1 == 0) {
            if ((a1->w28 & 0x1000) || a1->w38 < 0) {
                fn_8008F5E8(0x300, 2, 0x7f00, 0);
                fn_8000A224();
                *p1 = 0xf;
                lbl_801AA1F8[2] = 0;
                a0->b7 = 1;
                a0->b2 = 0;
                fn_8008E740(0);
                Q32(lbl_801AA1F8, 0x10) = fn_80009974(1);
                if (Q32(lbl_801A8C74, 0x68) & 0x1000) {
                    a0->w28 = 1;
                }
                if (Q32(lbl_801A8C74, 0x28) & 0x1000) {
                    a0->w28 = 0;
                }
                t = a1->w38;
                if (t < 0) {
                    a0->w28 = -1 - t;
                }
            }
            lbl_801AA1F8[0] = *p1 ^ lbl_801AA1F8[2];
        } else if (*p1 > 0) {
            if (a0->w28 >= 0) {
                a1->w28 = Q32(lbl_801A8C74, (a0->w28 << 6) + 0x28);
                a1->w20 = Q32(lbl_801A8C74, (a0->w28 << 6) + 0x20);
                a1->w24 = Q32(lbl_801A8C74, (a0->w28 << 6) + 0x24);
            }
            lbl_801AA1F8[2] = 0;
            if (a0->b2 == 0xf9) {
                a0->b2 = 0;
                if (a0->b7 == 0xd) {
                    if (Q32(lbl_801A8D78, 0x5c) == 1) {
                        *p1 = 0;
                        lbl_801AA1F8[2] = 0;
                        lbl_801AA1F8[0] = 0xf;
                        a0->w20 = 0;
                        a0->w1c = 3;
                    }
                } else if (a0->b7 == 0xf && Q32(lbl_801A8D78, 0x5c) == 0) {
                    fn_800B1B6C(0, lbl_802009B4, lbl_802009B8, lbl_802009BC);
                    fn_800B1B6C(1, lbl_802009B4, lbl_802009B4, lbl_802009B4);
                    fn_800B1ACC(0);
                    fn_800B1A68(0, 0);
                    fn_8008E740(-1);
                    a0->w20 = 0;
                    a0->w1c = a0->w1c + 1;
                    break;
                }
            }
            if (a0->b2 != 0xf8) {
                if (!(a1->w24 & 0x60)) {
                    fn_8000A33C();
                }
                t = a1->w28;
                if (!(t & 0x200) && !(t & 0x1000)) {
                    if (a0->b7 == 1) {
                        if (t & 0x100) {
                            goto b48;
                        }
                        lbl_801AA1F8[0] = *p1 ^ lbl_801AA1F8[2];
                    } else if (t & 0x100) {
                        a0->b2 = 0xf8;
                        switch (a0->b7) {
                        case 13:
                            fn_8008F5E8(0x300, 6, 0x7f00, 0);
                            fn_800B1B6C(0, lbl_802009B4, lbl_802009B8, lbl_802009BC);
                            fn_800B1B6C(1, lbl_802009B4, lbl_802009B4, lbl_802009B4);
                            fn_800B1ACC(0);
                            fn_800B1A68(0, 0);
                            fn_8008E740(-1);
                            a0->w20 = 0;
                            a0->w1c = a0->w1c + 1;
                            break;
                        case 14: {
                            s32 *n;
                            fn_8008F5E8(0x300, 6, 0x7f00, 0);
                            n = fn_80007F88(0xa, fn_8004BEF4, 0x10);
                            n[0] = 0;
                            n[2] = 0;
                            n[3] = (s32)a0;
                            break;
                        }
                        case 15: {
                            s32 *n;
                            fn_8008F5E8(0x300, 6, 0x7f00, 0);
                            n = fn_80007F88(0xa, fn_8004C014, 0x14);
                            n[0] = 0;
                            n[3] = (s32)a1;
                            n[2] = (s32)a0;
                            break;
                        }
                        default:
                            a0->b2 = 0;
                            break;
                        }
                        lbl_801AA1F8[0] = *p1 ^ lbl_801AA1F8[2];
                    }
                } else {
b48:
                    fn_8008F5E8(0x300, 4, 0x7f00, 0);
                    *p1 = -10;
                    lbl_801AA1F8[2] = 0;
                    lbl_801AA1F8[0] = 0xf;
                    **(u32 **)((u8 *)&lbl_801AAFF8 + 0x664) &= ~0x01800000;
                    Q32(lbl_801A8D78, 0x60) = 0;
                    Q32(lbl_801A8D78, 0x64) = a0->h2c + 0x11;
                    f = (u32 *)(lbl_801A8D78 + 0x68);
                    *f = 0;
                    if (a0->h30 != 0) {
                        if (a0->h30 == 2) {
                            *f |= 1;
                        }
                        *f |= 2;
                    }
                    if (a0->h34 != 0) {
                        *f |= 4;
                    }
                    t = a0->h36;
                    if (t != 0) {
                        if (t & 8) {
                            *f |= 0x400;
                            *f |= ((a0->h36 & 7) + 1) << 7;
                        } else {
                            *f |= t << 7;
                        }
                    }
                    t = a0->h38;
                    if (t != 0) {
                        if (t == 2) {
                            *f |= 0x20;
                        }
                        *f |= 0x10;
                    }
                    t = a0->h3a;
                    if (t != 0) {
                        if (t == 2) {
                            *f |= 0x10000;
                        }
                        *f |= 8;
                    }
                    t = a0->h3c;
                    if (t != 0) {
                        *f |= t << 11;
                    }
                    if (a0->h3e != 0) {
                        *f |= 0x40;
                    }
                    switch (a0->h40) {
                    case 0:
                        break;
                    case 1:
                        *f |= 0x4000;
                        break;
                    case 2:
                        *f |= 0x8000;
                        break;
                    case 3:
                        *f |= 0xc000;
                        break;
                    }
                    if (a0->h2e != 0) {
                        **(u32 **)((u8 *)&lbl_801AAFF8 + 0x664) &= ~0x00400000;
                    } else {
                        **(u32 **)((u8 *)&lbl_801AAFF8 + 0x664) |= 0x400000;
                    }
                    fn_800083E8(0x8000);
                }
            }
        } else {
            if (*p1 < 0) {
                *p1 = *p1 + 1;
            }
            if (*p1 == 0) {
                fn_8008E740(-1);
                fn_80009974(Q32(lbl_801AA1F8, 0x10));
            }
            lbl_801AA1F8[0] = 0xf;
        }
        break;
    case 2:
        a0->w20 = a0->w20 + 1;
        if (a0->w20 > 0xa) {
            if (a0->b7 == 0xd) {
                a0->h2c = 0;
                a0->h2e = 1;
                a0->h30 = 0;
                a0->h32 = 1;
                a0->h34 = 0;
                a0->h36 = 0;
                a0->h38 = 0;
                a0->h3a = 0;
                a0->h3c = 0;
                a0->h3e = 0;
                a0->h40 = 0;
                lbl_801AA1F8[1] = 0;
                lbl_801AA1F8[0] = 0xf;
                fn_800083E8(1);
                a0->w1c = 1;
            } else {
                a0->w1c = 0xf0;
            }
        }
        break;
    case 3:
        a0->w20 = a0->w20 + 1;
        if (a0->w20 > 0xa) {
            *(u32 *)&lbl_801AAFF8 &= ~0x20;
            a0->h2c = 0;
            a0->h2e = 1;
            a0->h30 = 0;
            a0->h32 = 1;
            a0->h34 = 0;
            a0->h36 = 0;
            a0->h38 = 0;
            a0->h3a = 0;
            a0->h3c = 0;
            a0->h3e = 0;
            a0->h40 = 0;
            fn_800B1B6C(0, lbl_802009B4, lbl_802009B8, lbl_802009BC);
            fn_800B1B6C(1, lbl_802009B4, lbl_802009B4, lbl_802009B4);
            fn_800B1ACC(0);
            fn_800B1A68(0, 0);
            fn_8008E740(-1);
            fn_800083E8(1);
            lbl_801AA1F8[1] = 0;
            lbl_801AA1F8[0] = 0xf;
            a0->w1c = 1;
        }
        break;
    case 0xf0:
        a0->w1c = st + 1;
    case 0xf1:
        a0->w1c = -1;
        Q32(lbl_801A8D78, 0x5c) = a0->w24;
        Q32(lbl_801AA1F8, 8) = 0;
        Q32(lbl_801AA1F8, 0xc) = 0;
        fn_800077F8(lbl_801A8760, a0, lbl_801AA1F8);
        return -1;
    }
    return lbl_801AA1F8[0];
}

void fn_8004D300(void *a, int b) {
}

void fn_8004F760(int p, int q) { }

s32 fn_8004FA64(s32 *self, u32 ev) {
    extern void fn_80092A88();
    extern void fn_80092CBC();
    extern void fn_80092C8C();
    extern void fn_80092D94();
    extern s32 fn_8002354C();
    extern s32 fn_8003CE54();
    extern void *memset();
    extern u8 lbl_8018031C[];
    SelectLoader *loader = (SelectLoader *)self;
    s32 i;

    if (ev != 0) {
        if (ev & 1) {
            loader->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (loader->state) {
    case 0xF1:
        break;
    case 0: {
        void *r;
        fn_80092A88();
        fn_80092CBC(0, 0, 0);
        lbl_801AAFF8.f664 = (SelectWork *)fn_80007870(lbl_801A8760, sizeof(SelectWork));
        memset(lbl_801AAFF8.f664, 0, sizeof(SelectWork));
        r = fn_8006C780((s32)lbl_8018031C, 0xC, 0);
        if (r != 0) {
            *(SelectWork **)(*(s32 *)((u8 *)r + 0x18) + 0x68) = lbl_801AAFF8.f664;
        }
        for (i = 0; i < lbl_801AAFF8.f54; i++) {
            loader->unk_14[i] = -1;
            loader->unk_24[i] = -1;
            loader->unk_34[i] = 0;
            loader->unk_44[i] = 0;
            loader->unk_64[i] = 0;
        }
        loader->state++;
        break;
    }
    case 1:
    case 0xF0:
        loader->flags |= 0x20;
        if (((s32 *)lbl_801A8D78)[0x54 / 4] == 0 && ((s32 *)lbl_801A8D78)[0x58 / 4] == 0) {
            loader->flags &= ~0x20;
            for (i = 0; i < lbl_801AAFF8.f54; i++) {
                s32 status = loader->source->unk_38[i];
                s32 a;
                s32 b;
                if (status == 0 || loader->source->unk_48[i] < 0) continue;
                switch (loader->unk_44[i]) {
                case 0:
                    a = loader->source->unk_18[loader->source->unk_58[i]] & 0xFF;
                    b = loader->source->unk_68[i];
                    if (status & 0x20) break;
                    if (loader->unk_14[i] == a && loader->unk_24[i] == b) break;
                    loader->unk_34[i] = 0;
                    loader->unk_14[i] = a;
                    loader->unk_24[i] = b;
                    loader->unk_44[i]++;
                    break;
                case 1:
                    lbl_801AAFF8.f664->unk_34 = 0x17;
                    lbl_801AAFF8.f664->unk_38 = i;
                    fn_800083E8(0x100);
                    loader->unk_44[i]++;
                    break;
                case 2:
                    loader->unk_44[i]++;
                    break;
                case 3:
                    switch (i) {
                    case 0: fn_8000EDFC(0x4000000, 0x30000); break;
                    case 1: fn_8000EDFC(0x8000000, 0x30000); break;
                    case 2: fn_8000EDFC(0x10000000, 0x30000); break;
                    case 3: fn_8000EDFC(0x20000000, 0x30000); break;
                    }
                    loader->unk_64[i] = 0;
                    loader->unk_44[i]++;
                    if (loader->unk_14[i] == 0) loader->unk_44[i] = 0;
                    break;
                case 4:
                    switch (i) {
                    case 2:
                        break;
                    case 0: fn_8002354C(-1, loader->unk_14[i], loader->unk_24[i], -1, -1, 1); break;
                    case 1: fn_8002354C(-1, -1, -1, loader->unk_14[i], loader->unk_24[i], 1); break;
                    }
                    loader->unk_44[i]++;
                    break;
                case 5:
                    loader->unk_64[i] = fn_8003CE54(i, 0, loader->unk_14[i], loader->unk_24[i], 0, 0x64, 2);
                    loader->unk_44[i]++;
                    break;
                case 6:
                    loader->unk_44[i]++;
                    break;
                case 7:
                    loader->unk_44[i] = 0;
                    break;
                }
                if (loader->unk_44[i] != 0) loader->flags |= 0x20;
            }
        }
        break;
    }
    switch (loader->state) {
    case 0:
    case 1:
        break;
    case 0xF0:
        if (!(loader->flags & 0x20)) loader->state = 0xF1;
    case 0xF1:
        fn_80092C8C();
        fn_80092D94();
        fn_800077F8(lbl_801A8760, (s32)lbl_801AAFF8.f664);
        fn_800085D0(self);
        break;
    }
    return 0;
}

s32 fn_8004FEA4(s32 *arg0) {
    extern s32 lbl_801AC030[];
    extern s32 lbl_801FE3D0;
    extern u8 lbl_801801E8[];
    extern u8 lbl_80180214[];
    extern u8 lbl_801A8D78[];
    s32 *t = lbl_801AC030;
    s32 i, j, k;
    if (lbl_801FE3D0 < 0) {
        s32 *a = t;
        s32 *b = t + 4;
        s32 *c = t + 8;
        s32 *d = t + 44;
        for (i = 0; i < 4; i++) {
            *a = 0;
            *b = 1;
            for (j = 0; j < 9; j++) {
                c[j] = 0;
                d[j] = 1;
            }
            a++; b++; c += 9; d += 9;
        }
        lbl_801FE3D0 = 0;
        t[0] = 0x11;
        t[4] = 0;
        t[1] = 0xB;
        for (j = 0; j < 9; j++) {
            t[44 + j] = 0;
        }
    }
    arg0[0] = 0;
    arg0[2] = 0;
    arg0[1] = 0;
    arg0[5] = (s32)lbl_801801E8;
    arg0[6] = (s32)lbl_80180214;
    arg0[7] = 0xB;
    arg0[8] = 0x12;
    for (k = 0; k < 11; k++) {
        if (lbl_801FE3D0 == (u8)((s32 *)arg0[5])[k]) break;
    }
    if (k == 11) k = 0;
    arg0[9] = k;
    arg0[10] = 0;
    arg0[13] = -1;
    for (i = 0; i < lbl_801AAFF8.f54; i++) {
        s32 *g = (s32 *)((u8 *)&lbl_801AAFF8 + i * 0x170);
        arg0[14 + i] = 0;
        arg0[18 + i] = -1;
        if (!(*(u16 *)((u8 *)g + 0xA4) & 1)) continue;
        for (j = 0; j < 9; j++) {
            arg0[30] = 0;
            arg0[34 + i * 9 + j] = -1;
            arg0[70 + i * 9 + j] = -1;
        }
        if (*(s16 *)((u8 *)g + 0xAA) == 2) {
            arg0[14 + i] = 1;
            arg0[18 + i] = 0;
            for (k = 0; k < 18; k++) {
                if (t[i] == (u8)((s32 *)arg0[6])[k]) break;
            }
            if (k == 18) k = 0;
            arg0[22 + i] = k;
            arg0[26 + i] = t[4 + i];
            if (*(u16 *)((u8 *)g + 0xA4) & 0x40) {
                arg0[18 + i] = 1;
                arg0[13] = i;
            }
            if (lbl_801AAFF8.f10 == 8) {
                arg0[14 + i] = 0x10;
                for (k = 0; k < 18; k++) {
                    if (t[8 + i * 9] == (u8)((s32 *)arg0[6])[k]) break;
                }
                if (k == 18) k = 0;
                arg0[22 + i] = k;
                arg0[26 + i] = t[44 + i * 9];
            }
        } else {
            arg0[14 + i] = 2;
            arg0[18 + i] = -1;
            for (k = 0; k < 18; k++) {
                if (*(s32 *)((u8 *)g + 0x30) == (u8)((s32 *)arg0[6])[k]) break;
            }
            if (k == 18) k = 0;
            arg0[22 + i] = k;
            arg0[26 + i] = *(s32 *)((u8 *)g + 0x34);
            if (lbl_801AAFF8.f10 == 4) {
                arg0[14 + i] = 4;
                for (k = 0; k < 18; k++) {
                    if (t[i] == (u8)((s32 *)arg0[6])[k]) break;
                }
                if (k == 18) k = 0;
                arg0[22 + i] = k;
                arg0[26 + i] = t[4 + i];
            }
            if (lbl_801AAFF8.f10 == 7) {
                arg0[14 + i] = 8;
                for (k = 0; k < 18; k++) {
                    if (t[i] == (u8)((s32 *)arg0[6])[k]) break;
                }
                if (k == 18) k = 0;
                arg0[22 + i] = k;
                arg0[26 + i] = t[4 + i];
            }
        }
    }
    *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    *(s32 *)(lbl_801A8D78 + 0x58) = 0;
    arg0[0] |= 0x10;
    return 0;
}

s32 fn_8005082C(void) {
    return 0;
}

s32 fn_80050834(void) {
    s32 r;
    switch (lbl_801AAFF8.f10) {
    case 2:
    case 5:
    case 6:
        if (fn_800249A8(0)) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 0:
    case 1:
        r = 1;
    case 3:
    case 4:
        r = 1;
    case 7:
    case 8:
        r = 1;
    case 9:
        r = 1;
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        r = 1;
        break;
    }
    return r;
}

extern s16 lbl_8018025C[];
void fn_800508A0(s32 *arg0) {
    s32 f;
    s32 j;
    s32 i;
    s32 n = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x54);
    for (i = 0; i < n; i++) {
        f = arg0[i + 0x38 / 4];
        if (f != 0 && arg0[i + 0x48 / 4] < 0) {
            if (f & 2) {
                n = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x54);
                for (j = 0; j < n; j++) {
                    if (arg0[j + 0x38 / 4] != 0 && arg0[j + 0x48 / 4] > 0
                        && (((s32 *)arg0[0x18 / 4])[arg0[j + 0x58 / 4]] & 0xFF) == (((s32 *)arg0[0x18 / 4])[arg0[i + 0x58 / 4]] & 0xFF)
                        && arg0[j + 0x68 / 4] == arg0[i + 0x68 / 4]) {
                        s32 *r = (s32 *)((u8 *)(arg0 + i) + 0x68);
                        if (*r == 0) {
                            *r = *r + 1;
                        } else {
                            *r = 0;
                        }
                        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x34) = *r;
                        break;
                    }
                }
                arg0[i + 0x48 / 4] = 1;
                if (!(arg0[0] & 8)) {
                    fn_8008F5E8(0x300, lbl_8018025C[((s32 *)arg0[0x18 / 4])[arg0[i + 0x58 / 4]] & 0xFF], 0x7F00, 0xF);
                }
                return;
            } else if (f & 4) {
                arg0[i + 0x48 / 4] = 0;
                return;
            } else if (f & 8) {
                arg0[i + 0x48 / 4] = 0;
                return;
            }
        }
    }
}

static inline s32 fn_80050A3C_has(s32 *o, s32 idx, s32 v) {
    s32 *p = (s32 *)((u8 *)o + idx * 0x24);
    s32 n = *(s32 *)((u8 *)o + idx * 4 + 0x78);
    s32 i;
    for (i = 0; i < n; i++) {
        if (v != p[0x22 + i]) continue;
        return 1;
    }
    return 0;
}

s32 fn_80050A3C(void *a0, s32 arg1, s32 arg2) {
    extern u16 HSD_Rand();
    extern u8 lbl_801AC030[];
    extern s16 lbl_8018025C[];
    s32 *arg0 = a0;
    u8 *c0 = lbl_801AC030;
    s32 r27 = -1;
    s32 r26 = arg2;
    s32 i, cnt, target, v;
    if (((u32 *)arg0[6])[arg0[0x16 + arg1]] & 0x1000) {
        fn_8008F5E8(0x300, 3, 0x7F00, 0);
        return 0;
    }
    if (arg0[0xE + arg1] & 0x10) {
        if (fn_80050A3C_has(arg0, arg1, arg0[0x16 + arg1])) {
            fn_8008F5E8(0x300, 3, 0x7F00, 0);
            return 0;
        }
    }
    fn_8008F5E8(0x300, 1, 0x7F00, 0);
    if (!(arg0[0] & 8)) {
        fn_8008F5E8(0x300, lbl_8018025C[r27], 0x7F00, 5);
    }
    if ((u8)((u32 *)arg0[6])[arg0[0x16 + arg1]] == 0) {
        target = ((arg0[8] - 1) * (s32)HSD_Rand()) / 65536 + 1;
        r27 = 0;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= arg0[8]) i = 0;
            v = ((u32 *)arg0[6])[i];
            if ((u8)v != 0 && !(v & 0x1000)) {
                if (!fn_80050A3C_has(arg0, arg1, i)) {
                    if (cnt == target) {
                        arg0[0x16 + arg1] = i;
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    if (r27 < 0) {
        r27 = (u8)((u32 *)arg0[6])[arg0[0x16 + arg1]];
    }
    if (arg0[0xE + arg1] & 0x10) {
        u8 *c = c0 + arg1 * 0x24;
        s32 *a = arg0 + arg1 * 9;
        u8 *gg = (u8 *)&lbl_801AAFF8 + arg1 * 0x170;
        *(s32 *)(c + 0x20 + arg0[0x1E + arg1] * 4) = r27;
        a[0x22 + arg0[0x1E + arg1]] = (u8)((u32 *)arg0[6])[arg0[0x16 + arg1]];
        a[0x46 + arg0[0x1E + arg1]] = r26;
        *(s32 *)(gg + 0x108 + arg0[0x1E + arg1] * 4) = (u8)((u32 *)arg0[6])[arg0[0x16 + arg1]];
        *(s32 *)(gg + 0x12C + arg0[0x1E + arg1] * 4) = r26;
        arg0[0x1E + arg1]++;
        if (arg0[0x1E + arg1] >= *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58)) {
            *(u16 *)(gg + 0xA4) |= 0x40;
            if (arg0[0xD] < 0) arg0[0xD] = arg1;
            arg0[0x12 + arg1] = 1;
        } else {
            s32 *t = (s32 *)arg0[6];
            s32 j;
            for (j = 0; j < 18; j++) {
                if (*(s32 *)(c + 0x20 + arg0[0x1E + arg1] * 4) == (u8)t[j]) goto fnd;
            }
            j = 0;
            fnd:
            arg0[0x16 + arg1] = j;
            arg0[0x1A + arg1] = *(s32 *)(c + 0xB0 + arg0[0x1E + arg1] * 4);
            arg0[4]++;
        }
        return 1;
    }
    *(s32 *)(c0 + arg1 * 4) = r27;
    v = (u8)((u32 *)arg0[6])[arg0[0x16 + arg1]];
    {
        s32 *p = arg0;
        for (i = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x54); i > 0; i--, p++) {
            if (p[0xE] != 0 && p[0x12] > 0 && v == (u8)((u32 *)arg0[6])[p[0x16]] && p[0x1A] == r26) {
                if (r26 == 0) r26++; else r26 = 0;
                break;
            }
        }
    }
    if (arg0[0xD] < 0) arg0[0xD] = arg1;
    arg0[0x1A + arg1] = r26;
    arg0[0x12 + arg1] = 1;
    if (arg0[0xE + arg1] & 4) {
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x30) = v;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x34) = r26;
    } else {
        u8 *e = (u8 *)&lbl_801AAFF8 + arg1 * 0x170;
        *(u16 *)(e + 0xA4) |= 0x40;
        fn_800220C8(e + 0xA4, 0);
        *(s16 *)(e + 0xAE) = v;
        *(s16 *)(e + 0xB0) = r26;
    }
    return 1;
}

s32 fn_80050A3C(void *, s32, s32);
s32 fn_80050F90(Fn50F90Obj *obj, s32 idx, s32 unused) {
    s32 i = idx;
    s32 off;
    u32 pad;
    Fn50F90Ent *e;
    if ((s32)obj->flags[idx] == 0) {
        return -1;
    }
    obj->flags[idx] &= ~0x20;
    if (obj->unk48[idx] < 0) {
        obj->unk10++;
        return 0;
    }
    if (obj->unk48[idx] != 0) {
        return 0;
    }
    if (obj->flags[idx] & 0xC) {
        i = obj->unk34;
    }
    off = i << 6;
    e = (Fn50F90Ent *)(lbl_801A8C74 + off);
    pad = e->unk20;
    if (pad & 0x10008) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        obj->unk58[idx]--;
    }
    if (e->unk20 & 0x20004) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        obj->unk58[idx]++;
    }
    if (obj->unk58[idx] < 0) {
        obj->unk58[idx] = obj->unk20 - 1;
    }
    if (obj->unk58[idx] >= obj->unk20) {
        obj->unk58[idx] = 0;
    }
    e = (Fn50F90Ent *)(lbl_801A8C74 + off);
    if ((e->unk28 & 0x100) && fn_80050A3C(obj, idx, 0) != 0) {
        return 1;
    }
    if ((e->unk28 & 0x200) && fn_80050A3C(obj, idx, 1) != 0) {
        return 1;
    }
    if (((Fn50F90Ent *)(lbl_801A8C74 + off))->unk24 & 0xF000F) {
        obj->flags[idx] |= 0x20;
    }
    obj->unk10++;
    return 0;
}

s32 fn_80051174(s32 *arg0) {
    extern s32 lbl_801FE3D0;
    extern u16 HSD_Rand();
    s32 n;
    u32 *tbl;
    s32 i, cnt, target;
    u32 v;
    if (((u32 *)arg0[5])[arg0[9]] & 0x1000) {
        fn_8008F5E8(0x300, 3, 0x7F00, 0);
        return 0;
    }
    lbl_801FE3D0 = -1;
    if ((u8)((u32 *)arg0[5])[arg0[9]] == 0) {
        target = ((arg0[7] - 1) * (s32)HSD_Rand()) / 65536;
        lbl_801FE3D0 = 0;
        n = arg0[7];
        tbl = (u32 *)arg0[5];
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= n) i = 0;
            v = tbl[i];
            if ((u8)v != 0 && !(v & 0x1000)) {
                if (cnt == target) {
                    arg0[9] = i;
                    break;
                }
                cnt++;
            }
            i++;
        }
    }
    *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44) = (u8)((u32 *)arg0[5])[arg0[9]];
    if (lbl_801FE3D0 < 0) {
        lbl_801FE3D0 = *(s32 *)((u8 *)&lbl_801AAFF8 + 0x44);
    }
    fn_8008F5E8(0x300, 1, 0x7F00, 0);
    arg0[10] = arg0[10] + 1;
    return 1;
}

static inline s32 checkCancel_800512BC(s32 *arg0) {
    arg0[0] &= ~1;
    if (lbl_801AAFF8.f10 == 2 && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x48) != 0) {
        return 0;
    }
    arg0[0] |= 1;
    if (lbl_801A8C34[10] & 0x10) {
        fn_8008F5E8(0x300, 5, 0x7F00, 0);
        arg0[0] |= 2;
        return -1;
    }
    return 0;
}

static inline s32 findChara_800512BC(s32 *arg0, s32 chara) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (chara != (u8)((s32 *)arg0[6])[i]) continue;
        return i;
    }
    return 0;
}

static inline void joinPlayers_800512BC(s32 *arg0) {
    extern s32 lbl_801AC030[];
    extern s32 lbl_801AC040[];
    s32 i;
    for (i = 0; i < lbl_801AAFF8.f54; i++) {
        u8 *g = (u8 *)&lbl_801AAFF8 + i * 0x170;
        if ((*(u16 *)(g + 0xA4) & 1) && (arg0[14 + i] & 2) && *(s16 *)(g + 0xAA) == 2) {
            arg0[14 + i] = 1;
            arg0[18 + i] = 0;
            arg0[22 + i] = findChara_800512BC(arg0, lbl_801AC030[i]);
            arg0[26 + i] = lbl_801AC040[i];
        }
    }
}

typedef struct PadEnt_800512BC { u32 unk0; u32 unk4; u32 unk8; u8 padC[0x34]; } PadEnt_800512BC;
typedef struct PadTable_800512BC { u8 pad0[0x20]; PadEnt_800512BC pads[4]; } PadTable_800512BC;

static inline s32 selectStage_800512BC(s32 *arg0) {
    if (((PadTable_800512BC *)lbl_801A8C74)->pads[arg0[13]].unk0 & 0x10008) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        arg0[9]--;
    }
    if (((PadTable_800512BC *)lbl_801A8C74)->pads[arg0[13]].unk0 & 0x20004) {
        fn_8008F5E8(0x300, 0, 0x7F00, 0);
        arg0[9]++;
    }
    if (arg0[9] < 0) {
        arg0[9] = arg0[7] - 1;
    }
    if (arg0[9] >= arg0[7]) {
        arg0[9] = 0;
    }
    if ((((Fn50F90Ent *)lbl_801A8C74)[arg0[13]].unk28 & 0x300) && fn_80051174(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 fn_800512BC(s32 *arg0, s32 arg1) {
    s32 i;
    s32 cnt;
    if (checkCancel_800512BC(arg0) != 0) {
        return -1;
    }
    joinPlayers_800512BC(arg0);
    switch (arg0[2]) {
    case 0:
        arg0[4] = 0;
        cnt = 0;
        for (i = 0; i < lbl_801AAFF8.f54; i++) {
            if (((s32 (*)(void *, s32, s32))fn_80050F90)(arg0, i, arg1) > 0) {
                cnt++;
            }
        }
        if (cnt != 0) {
            fn_800508A0(arg0);
        }
        if (arg0[4] == 0) {
            *(u32 *)&lbl_801AAFF8 |= 1;
            if (fn_80050834() != 0) {
                arg0[2]++;
            } else {
                arg0[2] = 0xF0;
            }
        }
        break;
    case 1:
        if (selectStage_800512BC(arg0) > 0) {
            arg0[2] = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}

void fn_8005172C(u32 a, u32 b, s32 c, s32 fmt, ...) {
    extern void vsprintf(void *, s32, void *);
    extern void fn_800A73DC(s32);
    extern void fn_800A71CC(u8, u8);
    extern void fn_800A7B30(s32);
    extern void fn_800A6BB0(void *);
    extern void fn_800A7A8C(s32);
    struct { char b[0x100]; } buf;
    struct { VaList ap; } v;
    va_start_(v.ap, fmt);
    vsprintf(&buf, fmt, v.ap);
    fn_800A73DC(c);
    fn_800A71CC(a, b);
    fn_800A7B30(1);
    fn_800A6BB0(&buf);
    fn_800A7A8C(-2);
}

extern char lbl_801FE3E4, lbl_801FE3EC, lbl_801FE3F0, lbl_801FE3F8, lbl_801FE3FC, lbl_801FE404, lbl_801FE40C;
void fn_80051808(int *p, int n, s32 unused) {
    int *r;
    int *q = p + n;
    int i;
    if (q[0xE] == 0) return;
    fn_800A76F0(n * 0x32 + 0x96, 0x96);
    r = p + n * 9;
    for (i = 0; i < p[8]; i++) {
        if (i == q[0x16]) {
            if (q[0xE] & 9) {
                switch (q[0x12]) {
                case 0: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E4, n + 1); break;
                case 1: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3EC, n + 1); break;
                default: break;
                }
            }
            if (q[0xE] & 6) {
                switch (q[0x12]) {
                case 0: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3F0); break;
                case 1: fn_8005172C(12, 12, -1, (s32)&lbl_801FE3F8); break;
                default: break;
                }
            }
            if (q[0xE] & 0x10) {
                switch (q[0x12]) {
                case 0:
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE3FC, n + 1);
                    continue;
                default: break;
                }
            }
        }
        {
            int j;
            for (j = 0; j < ((s32 *)&lbl_801AAFF8)[0x16]; j++) {
                if (i == r[0x22 + j]) {
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE404, n + 1, j + 1);
                    break;
                }
            }
        }
        fn_8005172C(12, 12, -1, (s32)&lbl_801FE40C);
    }
}

extern char lbl_801801E8[];
extern char lbl_801FE3D4, lbl_801FE3D8, lbl_801FE3E0, lbl_801FE410;
static inline void fn_80051A00_chars(int *p, s32 arg1) {
    extern void fn_800A76F0(s32, s32);
    int i;
    fn_800A76F0(0x32, 0x64);
    fn_8005172C(12, 12, -1, (s32)(lbl_801801E8 + 0x1D4));
    fn_800A76F0(0x32, 0x96);
    for (i = 0; i < p[8]; i++) {
        u32 f = ((u32 *)p[6])[i];
        if (f & 0x1000) {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D4, i);
        } else if ((f & 0xFF) == 0) {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D8, i);
        } else {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(lbl_801801E8 + 0xB0))[f & 0xFF]);
        }
    }
    for (i = 0; i < ((s32 *)&lbl_801AAFF8)[0x15]; i++) {
        fn_80051808(p, i, arg1);
    }
}

static inline void fn_80051A00_stages(int *p) {
    extern void fn_800A76F0(s32, s32);
    int i;
    fn_800A76F0(0x190, 0x64);
    fn_8005172C(12, 12, -1, (s32)(lbl_801801E8 + 0x1E8));
    fn_800A76F0(0x190, 0x96);
    for (i = 0; i < p[7]; i++) {
        u32 f = ((u32 *)p[5])[i];
        if (f & 0x1000) {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D4, i);
        } else if ((f & 0xFF) == 0) {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D8, i);
        } else {
            fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(lbl_801801E8 + 0xF8))[f & 0xFF]);
        }
    }
    fn_800A76F0(0x1F4, 0x96);
    for (i = 0; i < p[7]; i++) {
        if (i == p[9]) {
            if (p[10] == 0) {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE410, p[13] + 1);
            } else {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3EC, p[13] + 1);
            }
        }
        fn_8005172C(12, 12, -1, (s32)&lbl_801FE40C);
    }
}

s32 fn_80051A00(int *p, s32 arg1) {
    extern void fn_800A76F0(s32, s32);
    char *b = lbl_801801E8;
    int k, i;
    if (p[0] & 1) {
        fn_800A76F0(0x190, 0x190);
        fn_8005172C(12, 12, -1, (s32)(b + 0x1F8));
    }
    switch (p[2]) {
    case 0:
        fn_800A76F0(0x32, 0x64);
        fn_8005172C(12, 12, -1, (s32)(b + 0x1D4));
        fn_800A76F0(0x32, 0x96);
        for (i = 0; i < p[8]; i++) {
            u32 f = ((u32 *)p[6])[i];
            if (f & 0x1000) {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D4, i);
            } else if ((f & 0xFF) == 0) {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D8, i);
            } else {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(b + 0xB0))[f & 0xFF]);
            }
        }
        for (k = 0; k < ((s32 *)&lbl_801AAFF8)[0x15]; k++) {
            fn_80051808(p, k, arg1);
        }
        break;
    default:
        fn_800A76F0(0x32, 0x64);
        fn_8005172C(12, 12, -1, (s32)(b + 0x1D4));
        fn_800A76F0(0x32, 0x96);
        for (i = 0; i < p[8]; i++) {
            u32 f = ((u32 *)p[6])[i];
            if (f & 0x1000) {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D4, i);
            } else if ((f & 0xFF) == 0) {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D8, i);
            } else {
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(b + 0xB0))[f & 0xFF]);
            }
        }
        for (k = 0; k < ((s32 *)&lbl_801AAFF8)[0x15]; k++) {
            fn_80051808(p, k, arg1);
        }
        if (fn_80050834()) {
            fn_800A76F0(0x190, 0x64);
            fn_8005172C(12, 12, -1, (s32)(b + 0x1E8));
            fn_800A76F0(0x190, 0x96);
            for (i = 0; i < p[7]; i++) {
                u32 f = ((u32 *)p[5])[i];
                if (f & 0x1000) {
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D4, i);
                } else if ((f & 0xFF) == 0) {
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE3D8, i);
                } else {
                    fn_8005172C(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(b + 0xF8))[f & 0xFF]);
                }
            }
            fn_800A76F0(0x1F4, 0x96);
            for (i = 0; i < p[7]; i++) {
                if (i == p[9]) {
                    if (p[10] == 0) {
                        fn_8005172C(12, 12, -1, (s32)&lbl_801FE410, p[13] + 1);
                    } else {
                        fn_8005172C(12, 12, -1, (s32)&lbl_801FE3EC, p[13] + 1);
                    }
                }
                fn_8005172C(12, 12, -1, (s32)&lbl_801FE40C);
            }
        }
        break;
    }
    return 1;
}
