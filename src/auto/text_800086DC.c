/* 0x800086DC-0x8000984C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXVert.h>
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/state.h"
#include "dolphin/gx.h"

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

/* A string to draw: dbgPrintf adds one, dbgTextDraw draws them all. */
typedef struct DbgTextEntry {
    /* 0x00 */ struct DbgTextEntry *next;
    /* 0x04 */ s32 kind;
    /* 0x08 */ s32 x; /* 10000: go on where the last one ended */
    /* 0x0C */ s32 y;
    /* 0x10 */ GXColor color;
    /* 0x14 */ f32 charWidth;
    /* 0x18 */ f32 charHeight;
    /* 0x1C */ char text[0x80];
} DbgTextEntry; /* size 0x9C */

typedef struct DbgText {
    /* 0x00 */ int flags;
    /* 0x04 */ int b;
    /* 0x08 */ int count; /* int, not s32: dbgPrintfColorSize needs it */
    /* 0x0C */ int max;
    /* 0x10 */ DbgTextEntry *entries;
    /* 0x14 */ DbgTextEntry *next;
    /* 0x18 */ f32 cursorX;
    /* 0x1C */ f32 cursorY;
    /* 0x20 */ f32 marginX;
    /* 0x24 */ f32 offsetY;
    /* 0x28 */ f32 charWidth;
    /* 0x2C */ f32 charHeight;
    /* 0x30 */ u8 lineWidth;
    /* 0x31 */ u8 red;
    /* 0x32 */ u8 green;
    /* 0x33 */ u8 blue;
    /* 0x34 */ u8 alpha;
} DbgText;
DbgText dbgText;

static u8 dbgFont[652] = {
    0x00, 0x60, 0x60, 0x66, 0x66, 0x06, 0x06, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x30, 0x36, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x60, 0x63, 0x63, 0x03,
    0x03, 0x06, 0x06, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x60, 0x60, 0x66, 0x66, 0x06, 0x13, 0x63, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x63, 0x40, 0x46, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x60, 0x00, 0x00, 0x03, 0x03, 0x63, 0x63, 0x66, 0x66, 0x06, 0xFF, 0x00, 0x00, 0x00, 0x06,
    0x06, 0x66, 0x66, 0x63, 0x63, 0x03, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x60, 0x62, 0x62,
    0x43, 0x43, 0x46, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x60, 0x66, 0x66, 0x06, 0x06, 0x00,
    0x03, 0x63, 0xFF, 0x00, 0x00, 0x63, 0x03, 0x03, 0x00, 0x00, 0x60, 0x60, 0x66, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x06, 0x30, 0x30, 0x66, 0x14, 0x54, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x40, 0x61, 0x61, 0x66, 0x66, 0x06, 0x06, 0x00, 0x03, 0x63, 0xFF, 0x60, 0x20, 0x20, 0x03,
    0x03, 0x26, 0x26, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x63, 0x63, 0x36, 0x36,
    0x06, 0x10, 0x16, 0xFF, 0x00, 0x00, 0x60, 0x00, 0x00, 0x06, 0x06, 0x66, 0x03, 0x53, 0xFF, 0x00,
    0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x06, 0x02, 0x42, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x60, 0x30, 0x30, 0x02, 0x02, 0x06, 0x06, 0x66, 0x66, 0x63, 0x63, 0x33, 0xFF, 0x00, 0x06, 0x60,
    0x66, 0x03, 0x63, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x50, 0x16, 0x56, 0x30, 0x36,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x56, 0x56, 0x16, 0x16, 0x14, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x60, 0x03, 0x03, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x06, 0x06, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00,
    0x00, 0x33, 0x33, 0x60, 0x60, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x66, 0x66,
    0x60, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x63, 0x63, 0x36, 0x36, 0x03, 0x03, 0x30,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x50, 0x50, 0x61, 0x61, 0x62, 0x62, 0x53, 0x53,
    0x03, 0xFF, 0x06, 0x02, 0x02, 0x60, 0x60, 0x64, 0x64, 0x06, 0x24, 0x46, 0x46, 0x66, 0xFF, 0x06,
    0x00, 0x00, 0x60, 0x60, 0x62, 0x62, 0x02, 0x32, 0x66, 0xFF, 0x00, 0x00, 0x60, 0x00, 0x00, 0x66,
    0x66, 0x06, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x30, 0x36, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06, 0x66, 0x66, 0x60, 0xFF, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x36, 0x36, 0x62, 0x62, 0x60, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x16, 0x16, 0x56, 0x56, 0x60, 0x32, 0x36, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x60,
    0x06, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x32, 0x60, 0x32, 0x36,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x60, 0x06, 0x06, 0x66, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x03, 0x63, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x06, 0x66, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x22,
    0x22, 0x44, 0x44, 0x63, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x63, 0x06, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x16, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x22, 0x22, 0x24, 0x24, 0x46, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x20, 0x42, 0x42, 0x44, 0x44, 0x26, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44,
    0x26, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x03, 0x03, 0x66,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x36, 0x03, 0x63, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x61, 0x01, 0x01, 0x65, 0x65, 0x05, 0x30, 0x36, 0xFF, 0x00,
    0x00, 0x00, 0x00, 0x01, 0x65, 0x61, 0x05, 0x30, 0x36, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x20, 0x40, 0x20, 0x26, 0x26, 0x46, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0x40,
    0x46, 0x26, 0x46, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static f32 dbgSavedX;
static f32 dbgSavedY;
static f32 dbgSavedMarginX;
static f32 dbgSavedOffsetY;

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

s32 dbgDrawString(char *str, GXColor col, DbgTextEntry *e);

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
    dbgText.entries = (DbgTextEntry *) heapAlloc(&mainHeap, arg1 * sizeof(DbgTextEntry));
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
    return (int) dbgText.entries;
}

void dbgTextExit(void) {
    if (dbgText.entries != NULL) {
        heapFree(&mainHeap, dbgText.entries);
    }
    dbgText.entries = NULL;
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
    DbgTextEntry *e;
    VaList ap;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        dbgText.next[-1].next = dbgText.next;
    }
    e = dbgText.next;
    e->next = NULL;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    e->color.r = dbgText.red;
    e->color.g = dbgText.green;
    e->color.b = dbgText.blue;
    e->color.a = dbgText.alpha;
    e->charWidth = dbgText.charWidth;
    e->charHeight = dbgText.charHeight;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next++;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}
#pragma pop

s32 dbgPrintfColor(s32 arg0, const char *fmt, ...) {
    VaList ap;
    DbgTextEntry *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        dbgText.next[-1].next = dbgText.next;
    }
    e = dbgText.next;
    e->next = NULL;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    *(s32 *)&e->color = arg0;
    e->charWidth = dbgText.charWidth;
    e->charHeight = dbgText.charHeight;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next++;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

s32 dbgPrintfSize(const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    DbgTextEntry *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        dbgText.next[-1].next = dbgText.next;
    }
    e = dbgText.next;
    e->next = NULL;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    e->color.r = dbgText.red;
    e->color.g = dbgText.green;
    e->color.b = dbgText.blue;
    e->color.a = dbgText.alpha;
    e->charWidth = x;
    e->charHeight = y;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next++;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

s32 dbgPrintfColorSize(s32 arg0, const char *fmt, f32 x, f32 y, ...) {
    VaList ap;
    DbgTextEntry *e;
    if (dbgText.count >= dbgText.max - 1) {
        return -1;
    }
    if (dbgText.count != 0) {
        dbgText.next[-1].next = dbgText.next;
    }
    e = dbgText.next;
    e->next = NULL;
    e->kind = 0;
    e->x = (s32)dbgText.cursorX;
    e->y = (s32)dbgText.cursorY;
    *(s32 *)&e->color = arg0;
    e->charWidth = x;
    e->charHeight = y;
    va_start_(ap, fmt);
    vsprintf(e->text, fmt, ap);
    dbgText.count++;
    dbgText.next++;
    dbgText.cursorX = 10000.0f;
    dbgText.cursorY = 10000.0f;
    return 0;
}

void dbgTextDraw(void) {
    DbgTextEntry *p;
    f32 k;
    dbgText.marginX = 0.0f;
    dbgText.cursorX = 0.0f;
    dbgText.cursorY = 0.0f;
    if (dbgText.count != 0) {
        p = dbgText.entries;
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
                dbgDrawString(p->text, p->color, p);
                break;
            }
        }
    }
}

void dbgTextReset(void) {
    resetText();
}

void dbgSetupGX(void) {
    M2C_UNK sp8[12];

    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (MtxPtr) sp8);
    GXLoadPosMtxImm((f32 (*)[4]) sp8, 0);
    HSD_StateSetLineWidth(dbgText.lineWidth, 5);
    HSD_StateSetPointSize(dbgText.lineWidth, 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
}

f32 dbgDrawChar(int c, GXColor col, DbgTextEntry *o, f32 x, f32 y) {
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

static int dbgTextColors[8] = { 0xFF00FFFF, -65281, 0x00FFFFFF, -1, 0xFF8080FF, 0x80FF80FF, 0x8080FFFF, 0xC4C4C4FF };

s32 dbgDrawString(char *str, GXColor col, DbgTextEntry *e) {
    DbgText *o = &dbgText;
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
