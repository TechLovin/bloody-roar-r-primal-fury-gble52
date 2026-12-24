/* 0x80163B40-0x80164754. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern void GXBegin(int, int, int);
extern f32 lbl_801FF3D8;
extern f32 lbl_801FF3DC;
extern u8 lbl_801A7DD0[][13];
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

#define GXPos163_(X, Y) do { f32 _px = (X); f32 _py = (Y); \
    GXWGFifoF.f32 = _px; GXWGFifoF.f32 = _py; } while (0)

#define GXCol163_(R, G, B, A) do { u8 _r, _g, _b, _a; _a = (A); _b = (B); _g = (G); _r = (R); \
    GXWGFifoF.u8 = _r; GXWGFifoF.u8 = _g; GXWGFifoF.u8 = _b; GXWGFifoF.u8 = _a; } while (0)

static inline void GXColor4u8_163(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifoF.u8 = r;
    GXWGFifoF.u8 = g;
    GXWGFifoF.u8 = b;
    GXWGFifoF.u8 = a;
}

static inline void GXPosition2f32_163(f32 x, f32 y) {
    GXWGFifoF.f32 = x;
    GXWGFifoF.f32 = y;
}

extern void GXBegin(int, int, int);

/* glyph points are packed as x << 4 | y on a grid of 0.11 character cells */
static inline f32 GlyphCoord163(int n) {
    return 0.11f * n;
}

static inline void DrawGlyphLine163(u8 a, u8 b, u8 *col, f32 px, f32 py) {
    GXBegin(0xA8, 0, 2);
    GXPosition2f32_163(lbl_801FF3D8 * GlyphCoord163(a >> 4) + px, lbl_801FF3DC * GlyphCoord163(a & 15) + py);
    GXColor4u8_163(col[0], col[1], col[2], col[3]);
    GXPosition2f32_163(lbl_801FF3D8 * GlyphCoord163(b >> 4) + px, lbl_801FF3DC * GlyphCoord163(b & 15) + py);
    GXColor4u8_163(col[0], col[1], col[2], col[3]);
}

static inline void DrawGlyph163(int idx, u8 *col, f32 px, f32 py) {
    int i;
    u8 *g;
    u8 b, a;

    g = lbl_801A7DD0[idx];
    i = 0;
    while (i < 41 && g[i] != 0xFF) {
        a = g[i++];
        b = g[i++];
        GXBegin(0xA8, 0, 2);
        GXPos163_(lbl_801FF3D8 * (0.11f * (f32)(a >> 4)) + px, lbl_801FF3DC * (0.11f * (f32)(a & 15)) + py);
        GXColInl163_(col[0], col[1], col[2], col[3]);
        GXPos163_(lbl_801FF3D8 * (0.11f * (f32)(b >> 4)) + px, lbl_801FF3DC * (0.11f * (f32)(b & 15)) + py);
        GXColInl163_(col[0], col[1], col[2], col[3]);
    }
}

typedef struct { u8 r, g, b, a; } Col801643D8;
typedef struct { f32 t; u8 c[4]; } Key801643D8;
void HSD_SetupRenderMode(s32 arg0);
void HSD_StateSetLineWidth(u8 arg0, s32 arg1);
void HSD_StateSetCullMode(s32 arg0);
void HSD_StateSetPointSize(u8 arg0, s32 arg1);
void HSD_CObjGetViewingMtx(s32 arg0, s32 arg1);
s32 HSD_CObjGetCurrent(void);
void HSD_ClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
extern void GXLoadPosMtxImm(s32, s32);
extern void GXSetCurrentMtx(s32);
extern void GXBegin(int, int, int);
void DrawRectangle(u8 *arg0, f32 x, f32 y, f32 w, f32 h) {
    extern void GXBegin(int, int, int);
    f32 x2, y2;
    u8 r0, r4, r5, r6;
    GXBegin(0x80, 0, 4);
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

f32 DrawASCII(int ch, u8 *col, f32 px, f32 py) {
    u8 *g;
    int i;
    int idx;
    if (ch >= '0' && ch <= '9') {
        idx = ch - '0';
    } else if (ch >= 'A' && ch <= 'Z') {
        idx = ch - 55;
    } else if (ch >= 'a' && ch <= 'z') {
        idx = ch - 87;
    } else {
        switch (ch) {
        case '.':
            GXBegin(0xB8, 0, 1);
            GXPosition2f32_163(0.3 * lbl_801FF3D8 + px, 0.9 * lbl_801FF3DC + py);
            GXColor4u8_163(col[0], col[1], col[2], col[3]);
            return lbl_801FF3D8;
        case ':':
            GXBegin(0xB8, 0, 2);
            GXPosition2f32_163(0.3 * lbl_801FF3D8 + px, 0.3 * lbl_801FF3DC + py);
            GXColor4u8_163(col[0], col[1], col[2], col[3]);
            GXPosition2f32_163(0.3 * lbl_801FF3D8 + px, 0.7 * lbl_801FF3DC + py);
            GXColor4u8_163(col[0], col[1], col[2], col[3]);
            return lbl_801FF3D8;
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
    g = lbl_801A7DD0[idx];
    i = 0;
    while (i < 41 && g[i] != 0xFF) {
        u8 a = g[i++];
        u8 b = g[i++];
        DrawGlyphLine163(a, b, col, px, py);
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
    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (s32)sp14);
    GXLoadPosMtxImm((s32)sp14, 0);
    HSD_StateSetLineWidth(lbl_801FF3E0, 5);
    HSD_StateSetPointSize((lbl_801FF3E0 & 0x7F) << 1, 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    HSD_StateSetCullMode(0);
}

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
            x += DrawASCII(str[i], (void *)p, x, y);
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
            GXBegin(0xA8, 0, 2);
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
void fn_801644E8(u8 *arg0, f32 x0, f32 y0, f32 x1, f32 y1, f32 n) {
    extern void GXBegin(int, int, int);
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
    GXBegin(0xA8, 0, 2);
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
        GXBegin(0xA8, 0, 2);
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
