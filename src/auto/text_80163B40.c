/* 0x80163B40-0x80164754. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern void GXBegin(int, int, int);
extern f32 lbl_801FF3D8;
extern f32 lbl_801FF3DC;
extern u8 lbl_801A7DD0[][13];
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipeF;
extern volatile GXWGPipeF GXWGFifoF : 0xCC008000;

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

f32 DrawASCII(int ch, Col801643D8 col, f32 px, f32 py) {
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
            GXColor4u8_163(col.r, col.g, col.b, col.a);
            return lbl_801FF3D8;
        case ':':
            GXBegin(0xB8, 0, 2);
            GXPosition2f32_163(0.3 * lbl_801FF3D8 + px, 0.3 * lbl_801FF3DC + py);
            GXColor4u8_163(col.r, col.g, col.b, col.a);
            GXPosition2f32_163(0.3 * lbl_801FF3D8 + px, 0.7 * lbl_801FF3DC + py);
            GXColor4u8_163(col.r, col.g, col.b, col.a);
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
        DrawGlyphLine163(a, b, &col.r, px, py);
    }
    return lbl_801FF3D8;
}

extern f32 lbl_801FF3D8;
extern f32 lbl_801FF3DC;
extern u8 lbl_801FF3E0;
void perfGraphSetup(u8 arg0, f32 farg0, f32 farg1) {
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

static inline int hexnib(u8 c) {
    switch (c) {
    case 0: case 1: case 2: case 3: case 4:
    case 5: case 6: case 7: case 8: case 9:
        return c - '0';
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        return c - 'a' + 10;
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        return c - 'A' + 10;
    }
    return 0;
}

s32 perfGraphDrawString(s8 *str, Col801643D8 col, f32 x, f32 y) {
    int i;
    if (str == NULL) {
        return (s32)x;
    }
    for (i = 0; str[i] != 0; i++) {
        if (str[i] != '\\') {
            x += DrawASCII(str[i], col, x, y);
        } else {
            switch (str[++i]) {
            case 'c':
            case 'C':
                col.r = hexnib(str[i + 2]) + hexnib(str[i + 1]) * 16;
                col.g = hexnib(str[i + 4]) + hexnib(str[i + 3]) * 16;
                col.b = hexnib(str[i + 6]) + hexnib(str[i + 5]) * 16;
                col.a = 0xFF;
                i += 6;
                break;
            }
        }
    }
    return (s32)x;
}

static inline f32 sqrtf_163(f32 x) {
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

void perfGraphDrawBar(Key801643D8 *p, f32 x0, f32 y0, f32 x1, f32 y1) {
    Col801643D8 c;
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
            GXPosition2f32_163(x, y);
            GXColor4u8_163(c.r, c.g, c.b, c.a);
            x = (f64)t * dx + x0;
            y = (f64)t * dy + y0;
            GXPosition2f32_163(x, y);
            GXColor4u8_163(c.r, c.g, c.b, c.a);
        }
    }
}

void perfGraphDrawScale(Col801643D8 col, f32 x0, f32 y0, f32 x1, f32 y1, f32 n) {
    f32 dx = x1 - x0, dy = y1 - y0;
    f32 x, y;
    f32 len = sqrtf_163(dx * dx + dy * dy);
    f32 nx = -dy / len, ny = -dx / len;
    int i;
    GXBegin(0xA8, 0, 2);
    GXPosition2f32_163(x0, y0);
    GXColor4u8_163(col.r, col.g, col.b, col.a);
    GXPosition2f32_163(x1, y1);
    GXColor4u8_163(col.r, col.g, col.b, col.a);
    x = x0;
    y = y0;
    for (i = 0; i <= n; i++) {
        GXBegin(0xA8, 0, 2);
        GXPosition2f32_163(x, y);
        GXColor4u8_163(col.r, col.g, col.b, col.a);
        if (i % 5 == 0) {
            GXPosition2f32_163(x + 6.0f * nx, y + 6.0f * ny);
        } else {
            GXPosition2f32_163(x + 4.0f * nx, y + 4.0f * ny);
        }
        GXColor4u8_163(col.r, col.g, col.b, col.a);
        x += dx / n;
        y += dy / n;
    }
}
