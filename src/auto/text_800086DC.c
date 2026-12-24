/* 0x800086DC-0x8000984C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;
void GXBegin(u32, u32, u16);
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

extern void fn_8000878C(void);
typedef struct Obj8958 { int a; int b; int c; int d; int e; int f; f32 k; f32 l; f32 g; f32 h; f32 i; f32 j; u8 m; u8 n; u8 o; u8 p; u8 q; } Obj8958;
extern char lbl_801A8760[];
extern Obj8958 lbl_801A8958;
typedef struct Ent8D70 { s32 a, b, c, d, e; f32 x, y; char buf[0x80]; } Ent8D70;
extern f32 lbl_80200188, lbl_8020018C, lbl_80200190, lbl_80200194;
extern int fn_80007870();
extern void vsprintf(void *, const char *, void *);
typedef struct EN8EC4 { struct EN8EC4 *next; int unk4; int unk8; int unkC; int unk10; } EN8EC4;
extern f32 lbl_801FF480, lbl_801FF484, lbl_801FF488, lbl_801FF48C;
extern int lbl_8017B7F8[];

static inline int hexnib(int c) {
    if (c >= 0 && c < 10) return c - '0';
    if (c >= 'A' && c < 'G') return c - 'A' + 10;
    if (c >= 'a' && c < 'g') return c - 'a' + 10;
    return 0;
}

typedef struct { char pad[0x18]; f32 lh; } A2_9420;
extern s32 fn_80009420(void *, int *, void *);
void fn_8000900C(void);
extern s32 fn_80008924(const char *, ...);
extern void fn_8000878C(void);
void fn_800077F8();
int fn_80007870();
int fn_800086DC(int arg0, int arg1) {
    lbl_801A8958.a = 0;
    lbl_801A8958.b = arg0;
    lbl_801A8958.d = arg1;
    lbl_801A8958.e = fn_80007870(lbl_801A8760, arg1 * 0x9C);
    lbl_801A8958.g = lbl_80200188;
    lbl_801A8958.h = lbl_8020018C;
    lbl_801A8958.i = lbl_80200190;
    lbl_801A8958.j = lbl_80200190;
    lbl_801A8958.m = 0xC;
    lbl_801A8958.n = 0xFF;
    lbl_801A8958.o = 0xFF;
    lbl_801A8958.p = 0xFF;
    lbl_801A8958.q = 0xFF;
    lbl_801A8958.f = lbl_801A8958.e;
    lbl_801A8958.c = 0;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return lbl_801A8958.e;
}

void fn_8000878C(void) {
    void fn_800077F8(void *, u32);
    if ((u32) lbl_801A8958.e != 0) {
        fn_800077F8(lbl_801A8760, lbl_801A8958.e);
    }
    lbl_801A8958.e = 0;
}

void fn_800087DC(s32 arg0, s32 arg1) {
    lbl_801A8958.k = (f32) arg0;
    lbl_801A8958.l = (f32) arg1;
}

void fn_80008828(s32 arg0) {
    lbl_801A8958.l = (f32) arg0;
}

#pragma push
#pragma dont_inline on
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2) {
    extern char lbl_801FD860;
    extern char lbl_801FD864;
    if (arg2 != 0) {
        fn_80008924(&lbl_801FD860);
    } else {
        fn_80008924(&lbl_801FD864);
    }
    lbl_801A8958.k = (f32) arg0;
    lbl_801A8958.l = (f32) arg1;
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_800088F4(u8 a, u8 b, u8 c, u8 d) {
    lbl_801A8958.n = a;
    lbl_801A8958.o = b;
    lbl_801A8958.p = c;
    lbl_801A8958.q = d;
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_80008910(f32 a, f32 b) {
    lbl_801A8958.i = a;
    lbl_801A8958.j = b;
}
#pragma pop

#pragma push
#pragma dont_inline on
s32 fn_80008924(const char *fmt, ...) {
    Ent8D70 *e;
    VaList ap;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    *(u8 *)((char *)e + 0x10) = lbl_801A8958.n;
    *(u8 *)((char *)e + 0x11) = lbl_801A8958.o;
    *(u8 *)((char *)e + 0x12) = lbl_801A8958.p;
    *(u8 *)((char *)e + 0x13) = lbl_801A8958.q;
    e->x = lbl_801A8958.i;
    e->y = lbl_801A8958.j;
    va_start_(ap, fmt);
    vsprintf(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}
#pragma pop

s32 fn_80008AA0(s32 arg0, const char *fmt, ...) {
    VaList ap;
    Ent8D70 *e;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    e->e = arg0;
    e->x = lbl_801A8958.i;
    e->y = lbl_801A8958.j;
    va_start_(ap, fmt);
    vsprintf(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

s32 fn_80008BFC(const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        *(int *)(lbl_801A8958.f - 0x9C) = lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    ((u8 *)&e->e)[0] = lbl_801A8958.n;
    ((u8 *)&e->e)[1] = lbl_801A8958.o;
    ((u8 *)&e->e)[2] = lbl_801A8958.p;
    ((u8 *)&e->e)[3] = lbl_801A8958.q;
    e->x = x;
    e->y = y;
    va_start_(ap, fmt);
    vsprintf(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

extern void vsprintf(void *, const char *, void *);
s32 fn_80008D70(s32 arg0, const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (lbl_801A8958.c >= lbl_801A8958.d - 1) {
        return -1;
    }
    if (lbl_801A8958.c != 0) {
        ((Ent8D70 **)lbl_801A8958.f)[-0x9C / 4] = (Ent8D70 *)lbl_801A8958.f;
    }
    e = (Ent8D70 *)lbl_801A8958.f;
    e->a = 0;
    e->b = 0;
    e->c = (s32)lbl_801A8958.k;
    e->d = (s32)lbl_801A8958.l;
    e->e = arg0;
    e->x = x;
    e->y = y;
    va_start_(ap, fmt);
    vsprintf(e->buf, fmt, ap);
    lbl_801A8958.c++;
    lbl_801A8958.f += 0x9C;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
    return 0;
}

void fn_80008EC4(void) {
    int sp8;
    int *sp;
    EN8EC4 *p;
    f32 k;
    lbl_801A8958.g = lbl_80200188;
    lbl_801A8958.l = lbl_80200188;
    lbl_801A8958.k = lbl_80200188;
    if (lbl_801A8958.c != 0) {
        p = (EN8EC4 *)lbl_801A8958.e;
        sp = &sp8;
        k = lbl_80200194;
        for (; p != 0; p = p->next) {
            switch (p->unk4) {
            case 0:
                if (k != (f32)p->unk8) {
                    lbl_801A8958.g = lbl_801A8958.k = (f32)p->unk8;
                }
                if (k != (f32)p->unkC) {
                    lbl_801A8958.l = (f32)p->unkC;
                }
                fn_8000900C();
                sp8 = p->unk10;
                fn_80009420((char *)p + 0x1C, sp, p);
                break;
            }
        }
    }
}

void fn_80008FE4(void) {
    lbl_801A8958.f = lbl_801A8958.e;
    lbl_801A8958.c = 0;
    lbl_801A8958.k = lbl_80200194;
    lbl_801A8958.l = lbl_80200194;
}

void fn_8000900C(void) {
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    M2C_UNK GXSetVtxAttrFmt(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXLoadPosMtxImm(M2C_UNK *, M2C_UNK);
    M2C_UNK GXSetCurrentMtx(M2C_UNK);
    M2C_UNK HSD_SetupRenderMode(M2C_UNK);
    M2C_UNK HSD_StateSetLineWidth(u8, M2C_UNK);
    M2C_UNK HSD_StateSetPointSize(u8, M2C_UNK);
    M2C_UNK HSD_CObjGetViewingMtx(M2C_UNK, M2C_UNK *);
    M2C_UNK HSD_CObjGetCurrent();
    M2C_UNK HSD_ClearVtxDesc();
    M2C_UNK sp8[12];

    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp8);
    GXLoadPosMtxImm(sp8, 0);
    HSD_StateSetLineWidth(lbl_801A8958.m, 5);
    HSD_StateSetPointSize(lbl_801A8958.m, 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
}

extern u8 lbl_8017B400[];

#define GXPosition2f32_(X, Y) do { f32 _px = (X); f32 _py = (Y); \
    GXWGFifoF.f32 = _px; GXWGFifoF.f32 = _py; } while (0)

#define GXColor4u8_(R, G, B, A) do { u8 _r, _g, _b, _a; _a = (A); _b = (B); _g = (G); _r = (R); \
    GXWGFifoF.u8 = _r; GXWGFifoF.u8 = _g; GXWGFifoF.u8 = _b; GXWGFifoF.u8 = _a; } while (0)

f32 fn_800090CC(int c, int *col, void *o, f32 x, f32 y) {
    u8 *g;
    int i = 0;
    u8 *cp = (u8 *)col;
    f32 *of = (f32 *)o;
    int idx;
    s32 pad[4];
    if (c >= '0' && c <= '9') {
        idx = c - '0';
    } else if (c >= 'A' && c <= 'Z') {
        idx = c - 'A' + 10;
    } else if (c >= 'a' && c <= 'z') {
        idx = c - 'a' + 10;
    } else {
        switch (c) {
        case '.':
            GXBegin(0xB8, 0, 1);
            GXPosition2f32_(0.3 * of[5] + x, 0.7 * of[6] + y);
            GXColor4u8_(cp[0], cp[1], cp[2], cp[3]);
            return of[5];
        case ':':
            GXBegin(0xB8, 0, 2);
            GXPosition2f32_(0.45 * of[5] + x, 0.2 * of[6] + y);
            GXColor4u8_(cp[0], cp[1], cp[2], cp[3]);
            GXPosition2f32_(0.45 * of[5] + x, 0.6 * of[6] + y);
            GXColor4u8_(cp[0], cp[1], cp[2], cp[3]);
            return of[5];
        case '-': idx = 0x24; break;
        case '<': idx = 0x25; break;
        case '=': idx = 0x26; break;
        case '>': idx = 0x27; break;
        case '/': idx = 0x28; break;
        case '(': idx = 0x29; break;
        case ')': idx = 0x2A; break;
        case ',': idx = 0x2B; break;
        case '?': idx = 0x2C; break;
        case '+': idx = 0x2D; break;
        case '$': idx = 0x2E; break;
        case '*': idx = 0x2F; break;
        case '[': idx = 0x30; break;
        case '~': idx = 0x31; break;
        case '%': case '&': case '\'':
        case ';': case '@': case '\\': case ']': case '^': case '_': case '`':
        case '{': case '|': case '}':
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
        default: return of[5];
        }
    }
    g = lbl_8017B400 + idx * 13;
    while (i < 0x29 && g[i] != 0xFF) {
        u8 a = g[i++];
        u8 b = g[i++];
        GXBegin(0xA8, 0, 2);
        GXPosition2f32_(of[5] * (0.11f * (f32)(a >> 4)) + x, of[6] * (0.11f * (f32)(a & 15)) + y);
        GXColor4u8_(cp[0], cp[1], cp[2], cp[3]);
        GXPosition2f32_(of[5] * (0.11f * (f32)(b >> 4)) + x, of[6] * (0.11f * (f32)(b & 15)) + y);
        GXColor4u8_(cp[0], cp[1], cp[2], cp[3]);
    }
    return of[5];
}

s32 fn_80009420(void *s, int *colp, void *a2) {
    char *str = (char *)s;
    u8 *col = (u8 *)colp;
    A2_9420 *arg2 = (A2_9420 *)a2;
    Obj8958 *o = &lbl_801A8958;
    int i;
    int tmp;
    if (str == 0) {
        return (s32)o->k;
    }
    i = 0;
    for (; str[i] != 0; i++) {
        switch (str[i]) {
        case '#':
            i++;
            switch (str[i]) {
            case 'l':
                o->k = lbl_801FF480;
                o->l = lbl_801FF484;
                o->g = lbl_801FF488;
                o->h = lbl_801FF48C;
                break;
            case 's':
                lbl_801FF480 = o->k;
                lbl_801FF484 = o->l;
                lbl_801FF488 = o->g;
                lbl_801FF48C = o->h;
                break;
            default:
                *(int *)col = lbl_8017B7F8[str[i] & 7];
                break;
            }
            continue;
        case '\n':
            o->k = o->g;
            o->l = o->l + arg2->lh;
            continue;
        case '\\':
            i++;
            switch (str[i]) {
            case 'c':
            case 'C': {
                char *p = str + i;
                col[0] = hexnib((u8)p[2]) + hexnib((u8)p[1]) * 16;
                col[1] = hexnib((u8)p[4]) + hexnib((u8)p[3]) * 16;
                col[2] = hexnib((u8)p[6]) + hexnib((u8)p[5]) * 16;
                i += 6;
                col[3] = 0xFF;
                break;
            }
            case 'n':
                o->k = o->g;
                o->l = o->l + arg2->lh;
                break;
            }
        default:
            tmp = *(int *)col;
            o->k = o->k + fn_800090CC(str[i], &tmp, arg2, o->k, o->l + o->h);
            continue;
        }
    }
    return (s32)o->k;
}
