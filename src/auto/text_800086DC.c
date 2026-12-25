/* 0x800086DC-0x8000984C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>

void GXBegin(u32, u32, u16);
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

extern void dbgTextExit(void);
typedef struct Obj8958 { int flags; int b; int count; int max; int entries; int next; f32 cursorX; f32 cursorY; f32 marginX; f32 offsetY; f32 charWidth; f32 charHeight; u8 lineWidth; u8 red; u8 green; u8 blue; u8 alpha; } Obj8958;
extern char mainHeap[];
Obj8958 dbgText;
typedef struct Ent8D70 { s32 next, kind, x, y, color; f32 charWidth, charHeight; char text[0x80]; } Ent8D70;
extern int heapAlloc();
extern void vsprintf(void *, const char *, void *);
typedef struct EN8EC4 { struct EN8EC4 *next; int kind; int x; int y; int color; } EN8EC4;
extern f32 dbgSavedX, dbgSavedY, dbgSavedMarginX, dbgSavedOffsetY;
extern int dbgTextColors[];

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

typedef struct { char pad[0x18]; f32 lh; } A2_9420;
s32 dbgDrawString(char *str, GXColor col, Ent8D70 *e);
void dbgSetupGX(void);
extern s32 dbgPrintf(const char *, ...);
extern void dbgTextExit(void);
void heapFree();
int heapAlloc();

static inline void resetText(void) {
    dbgText.next = dbgText.entries;
    dbgText.count = 0;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
}

int dbgTextInit(int arg0, int arg1) {
    dbgText.flags = 0;
    dbgText.b = arg0;
    dbgText.max = arg1;
    dbgText.entries = heapAlloc(mainHeap, arg1 * 0x9C);
    dbgText.marginX = 0.0f;
    dbgText.offsetY = 24.0f;
    dbgText.charWidth = 12.0f;
    dbgText.charHeight = 12.0f;
    dbgText.lineWidth = 0xC;
    dbgText.red = 0xFF;
    dbgText.green = 0xFF;
    dbgText.blue = 0xFF;
    dbgText.alpha = 0xFF;
    resetText();
    return dbgText.entries;
}

void dbgTextExit(void) {
    void heapFree(void *, u32);
    if ((u32) dbgText.entries != 0) {
        heapFree(mainHeap, dbgText.entries);
    }
    dbgText.entries = 0;
}

void dbgMoveTo(s32 arg0, s32 arg1) {
    dbgText.cursorX = (f32) arg0;
    dbgText.cursorY = (f32) arg1;
}

void dbgSetY(s32 arg0) {
    dbgText.cursorY = (f32) arg0;
}

void dbgSetPos(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        dbgPrintf("#l");
    } else {
        dbgPrintf("#s");
        dbgMoveTo(arg0, arg1);
    }
}

#pragma push
#pragma dont_inline on
void dbgSetColor(u8 a, u8 b, u8 c, u8 d) {
    dbgText.red = a;
    dbgText.green = b;
    dbgText.blue = c;
    dbgText.alpha = d;
}
#pragma pop

#pragma push
#pragma dont_inline on
void dbgSetCharSize(f32 a, f32 b) {
    dbgText.charWidth = a;
    dbgText.charHeight = b;
}
#pragma pop

#pragma push
#pragma dont_inline on
s32 dbgPrintf(const char *fmt, ...) {
    Ent8D70 *e;
    VaList ap;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        *(int *)(dbgText.next - 0x9C) = dbgText.next;
    }
    e = (Ent8D70 *)dbgText.next;
    e->next = 0;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    *(u8 *)((char *)e + 0x10) = dbgText.red;
    *(u8 *)((char *)e + 0x11) = dbgText.green;
    *(u8 *)((char *)e + 0x12) = dbgText.blue;
    *(u8 *)((char *)e + 0x13) = dbgText.alpha;
    e->charWidth = dbgText.charWidth;
    e->charHeight = dbgText.charHeight;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next += 0x9C;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}
#pragma pop

s32 dbgPrintfColor(s32 arg0, const char *fmt, ...) {
    VaList ap;
    Ent8D70 *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        *(int *)(dbgText.next - 0x9C) = dbgText.next;
    }
    e = (Ent8D70 *)dbgText.next;
    e->next = 0;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    e->color = arg0;
    e->charWidth = dbgText.charWidth;
    e->charHeight = dbgText.charHeight;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next += 0x9C;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

s32 dbgPrintfSize(const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        *(int *)(dbgText.next - 0x9C) = dbgText.next;
    }
    e = (Ent8D70 *)dbgText.next;
    e->next = 0;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    ((u8 *)&e->color)[0] = dbgText.red;
    ((u8 *)&e->color)[1] = dbgText.green;
    ((u8 *)&e->color)[2] = dbgText.blue;
    ((u8 *)&e->color)[3] = dbgText.alpha;
    e->charWidth = x;
    e->charHeight = y;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next += 0x9C;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

extern void vsprintf(void *, const char *, void *);
s32 dbgPrintfColorSize(s32 arg0, const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    Ent8D70 *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        ((Ent8D70 **)dbgText.next)[-0x9C / 4] = (Ent8D70 *)dbgText.next;
    }
    e = (Ent8D70 *)dbgText.next;
    e->next = 0;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    e->color = arg0;
    e->charWidth = x;
    e->charHeight = y;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next += 0x9C;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

void dbgTextDraw(void) {
    EN8EC4 *p;
    f32 k;
    dbgText.marginX = 0.0f;
    dbgText.cursorX = 0.0f;
    dbgText.cursorY = 0.0f;
    if (dbgText.count != 0) {
        p = (EN8EC4 *)dbgText.entries;
        k = 10000.0f;
        for (; p != 0; p = p->next) {
            switch (p->kind) {
            case 0:
                if (k != (f32)p->x) {
                    dbgText.cursorX = dbgText.marginX = (f32)p->x;
                }
                if (k != (f32)p->y) {
                    dbgText.cursorY = (f32)p->y;
                }
                dbgSetupGX();
                dbgDrawString((char *)p + 0x1C, *(GXColor *)&p->color, (Ent8D70 *)p);
                break;
            }
        }
    }
}

void dbgTextReset(void) {
    resetText();
}

void dbgSetupGX(void) {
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
    HSD_StateSetLineWidth(dbgText.lineWidth, 5);
    HSD_StateSetPointSize(dbgText.lineWidth, 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
}

extern u8 dbgFont[];

f32 dbgDrawChar(int c, GXColor col, Ent8D70 *o, f32 x, f32 y) {
    u8 *g;
    int i;
    int idx;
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
            GXPosition2f32(0.3 * o->charWidth + x, 0.7 * o->charHeight + y);
            GXColor4u8(col.r, col.g, col.b, col.a);
            return o->charWidth;
        case ':':
            GXBegin(0xB8, 0, 2);
            GXPosition2f32(0.45 * o->charWidth + x, 0.2 * o->charHeight + y);
            GXColor4u8(col.r, col.g, col.b, col.a);
            GXPosition2f32(0.45 * o->charWidth + x, 0.6 * o->charHeight + y);
            GXColor4u8(col.r, col.g, col.b, col.a);
            return o->charWidth;
        case '-': idx = 0x24; break;
        case '_': idx = 0x25; break;
        case '~': idx = 0x26; break;
        case '>': idx = 0x27; break;
        case '/': idx = 0x28; break;
        case '(': idx = 0x29; break;
        case ')': idx = 0x2A; break;
        case ',': idx = 0x2B; break;
        case '<': idx = 0x2C; break;
        case '+': idx = 0x2D; break;
        case '$': idx = 0x2E; break;
        case '*': idx = 0x2F; break;
        case '[': idx = 0x30; break;
        case ']': idx = 0x31; break;
        default: return o->charWidth;
        }
    }
    g = dbgFont + idx * 13;
    for (i = 0; i < 0x29 && g[i] != 0xFF;) {
        u8 a = g[i++];
        u8 b = g[i++];
        f32 x0 = 0.11f * (a >> 4);
        f32 y0 = 0.11f * (a & 15);
        f32 x1 = 0.11f * (b >> 4);
        f32 y1 = 0.11f * (b & 15);
        GXBegin(0xA8, 0, 2);
        GXPosition2f32(o->charWidth * x0 + x, o->charHeight * y0 + y);
        GXColor4u8(col.r, col.g, col.b, col.a);
        GXPosition2f32(o->charWidth * x1 + x, o->charHeight * y1 + y);
        GXColor4u8(col.r, col.g, col.b, col.a);
    }
    return o->charWidth;
}

s32 dbgDrawString(char *str, GXColor col, Ent8D70 *e) {
    Obj8958 *o = &dbgText;
    int i;
    if (str == 0) {
        return (s32)o->cursorX;
    }
    for (i = 0; str[i] != 0; i++) {
        switch (str[i]) {
        case '#':
            i++;
            switch (str[i]) {
            case 'l':
                o->cursorX = dbgSavedX;
                o->cursorY = dbgSavedY;
                o->marginX = dbgSavedMarginX;
                o->offsetY = dbgSavedOffsetY;
                break;
            case 's':
                dbgSavedX = o->cursorX;
                dbgSavedY = o->cursorY;
                dbgSavedMarginX = o->marginX;
                dbgSavedOffsetY = o->offsetY;
                break;
            default:
                *(int *)&col = dbgTextColors[str[i] & 7];
                break;
            }
            continue;
        case '\n':
            o->cursorX = o->marginX;
            o->cursorY += e->charHeight;
            continue;
        case '\\':
            switch (str[++i]) {
            case 'c':
            case 'C':
                col.r = hexnib(str[i + 2]) + hexnib(str[i + 1]) * 16;
                col.g = hexnib(str[i + 4]) + hexnib(str[i + 3]) * 16;
                col.b = hexnib(str[i + 6]) + hexnib(str[i + 5]) * 16;
                col.a = 0xFF;
                i += 6;
                break;
            case 'n':
                o->cursorX = o->marginX;
                o->cursorY += e->charHeight;
                break;
            }
        default:
            dbgText.cursorX += dbgDrawChar(str[i], col, e, dbgText.cursorX, dbgText.cursorY + dbgText.offsetY);
            break;
        }
    }
    return (s32)o->cursorX;
}
