/* dolphin/os/OSFont.c: 0x800F8EF4-0x800F9EAC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSFont.c), names as in this project. */
#include "common.h"
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>

extern u16 HankakuToCode[];
extern u16 Zenkaku2Code[];
u16 OSGetFontEncode(void);
s32 GetFontCode(u16 c) {
    int row, lo;
    if (OSGetFontEncode() == 1) {
        if (c >= 0x20 && c <= 0xDF) {
            return HankakuToCode[c - 0x20];
        }
        if (c > 0x889E && c <= 0x9872) {
            row = ((c >> 8) - 0x88) * 0xBC;
            lo = (c & 0xFF) - 0x40;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return row + lo + 0x2BE;
        }
        if (c >= 0x8140 && c < 0x879E) {
            row = ((c >> 8) - 0x81) * 0xBC;
            lo = (c & 0xFF) - 0x40;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return Zenkaku2Code[row + lo];
        }
    } else if (c > 0x20 && c <= 0xFF) {
        return c - 0x20;
    }
    return 0;
}

void Decode(u8 *s, u8 *d) {
    int i, j, k, p, q, r7, r25, cnt, os;
    unsigned flag, code;

    os = *(int *)(s + 0x4);
    r7 = *(int *)(s + 0x8);
    r25 = *(int *)(s + 0xC);
    q = 0;
    flag = 0;
    p = 16;

    do {
        if (flag == 0) {
            code = *(u32 *)(s + p);
            p += sizeof(u32);
            flag = sizeof(u32) * 8;
        }

        if (code & 0x80000000) {
            d[q++] = s[r25++];
        } else {
            j = s[r7] << 8 | s[r7 + 1];
            r7 += sizeof(u16);
            k = q - (j & 0x0fff);
            cnt = j >> 12;
            if (cnt == 0) {
                cnt = s[r25++] + 0x12;
            } else {
                cnt += 2;
            }
            for (i = 0; i < cnt; i++, q++, k++) {
                d[q] = d[k - 1];
            }
        }

        code <<= 1;
        flag--;
    } while (q < os);
}

void ReadROM(s32, s32, s32);
static inline u32 GetFontSize(void *buf) {
    u8 *p = buf;

    if (p[0] == 'Y' && p[1] == 'a' && p[2] == 'y') {
        return *(u32 *)(p + 0x4);
    }
    return 0;
}

static inline void ReadFont(u8 *temp) {
    if (OSGetFontEncode() == 1) {
        ReadROM((s32)temp, 0x4D000, 0x1AFF00);
    } else {
        ReadROM((s32)temp, 0x3000, 0x1FCF00);
    }
}

/* dolphin/os/OSFont.c: 0x800F919C-0x800F91F4. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSFont.c), names as in this project. */
u16 FontEncode = 0xFFFF;
u16 OSGetFontEncode(void) {
    if (FontEncode <= 1) {
        return FontEncode;
    }

    switch (*(s32*)0x800000CC) {
    case 0: /* VI_NTSC */
        FontEncode = (u16)((__VIRegs[55] & 0x0002) ? 1 : 0);
        break;
    case 1: /* VI_PAL */
    case 2: /* VI_MPAL */
    case 3: /* VI_DEBUG */
    case 4: /* VI_DEBUG_PAL */
    case 5: /* VI_EURGB60 */
    default:
        FontEncode = 0;
        break;
    }

    return FontEncode;
}

s32 __OSReadROM(s32, s32, s32);
void ReadROM(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;
    while (arg1 > 0) {
        if (arg1 <= 0x100) {
            n = arg1;
        } else {
            n = 0x100;
        }
        arg1 -= n;
        while (__OSReadROM(arg0, n, arg2) == 0) {
        }
        arg2 += n;
        arg0 += n;
    }
}

#pragma push
u32 OSLoadFont(OSFontHeader *fontData, u8 *temp) {
    extern OSFontHeader *FontData;
    extern s32 SheetImage;
    extern u8 *WidthTable;
    extern s32 CharsInSheet;
    OSFontHeader *font;
    u32 size;
    s32 idx;
    u8 *imageSrc;
    s32 sheet;
    s32 num;
    s32 row;
    s32 column;
    s32 x;
    s32 y;
    u8 *src;

    SheetImage = 0;
    ReadFont(temp);
    size = GetFontSize(temp);
    if (size != 0) {
        Decode(temp, (u8 *)fontData);
        font = fontData;
        FontData = font;
        WidthTable = (u8 *)font + font->widthTable;
        CharsInSheet = font->sheetColumn * font->sheetRow;
        if (OSGetFontEncode() == 1) {
            u16 image[4] = { 0x2ABE, 0x003D, 0x003D, 0x003D };

            idx = GetFontCode(0x54);
            sheet = idx / CharsInSheet;
            num = idx - sheet * CharsInSheet;
            row = num / FontData->sheetColumn;
            column = num - row * FontData->sheetColumn;
            row *= FontData->cellHeight;
            column *= FontData->cellWidth;
            imageSrc = (u8 *)FontData + FontData->sheetImage;
            imageSrc += (sheet * FontData->sheetSize) >> 1;
            x = 0;
            for (y = 4; y < 8; y++) {
                src = imageSrc + (((FontData->sheetWidth / 8) * 32) / 2) * ((row + y) / 8);
                src += ((column + x) / 8) * 16;
                src += ((row + y) % 8) * 2;
                src += ((column + x) % 8) / 4;
                *(u16 *)src = image[y - 4];
                DCStoreRange(src, 2);
            }
        }
    }
    return size;
}

#pragma pop
u8 *OSGetFontTexel(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out) {
    extern OSFontHeader *FontData;
    extern u8 *WidthTable;
    extern s32 CharsInSheet;
    u16 c = *s;
    u8 d;
    u8 *src;
    u8 *dst;
    s32 idx;
    s32 sheet;
    s32 num;
    s32 row;
    s32 column;
    s32 x;
    s32 y;
    s32 offsetSrc;
    s32 offsetDst;
    u8 *colorIndex;
    u8 *imageSrc;
    if (c == 0) {
        return s;
    }
    s++;
    if (OSGetFontEncode() == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    colorIndex = &FontData->c0;
    idx = GetFontCode(c);
    sheet = idx / CharsInSheet;
    num = idx - sheet * CharsInSheet;
    row = num / FontData->sheetColumn;
    column = num - row * FontData->sheetColumn;
    row *= FontData->cellHeight;
    column *= FontData->cellWidth;
    imageSrc = (u8 *)FontData + FontData->sheetImage;
    imageSrc += (sheet * FontData->sheetSize) >> 1;
    for (y = 0; y < FontData->cellHeight; y++) {
        for (x = 0; x < FontData->cellWidth; x++) {
            src = imageSrc + (((FontData->sheetWidth / 8) * 32) / 2) * ((row + y) / 8);
            src += ((column + x) / 8) * 16;
            src += ((row + y) % 8) * 2;
            src += ((column + x) % 8) / 4;
            offsetSrc = (column + x) % 4;
            dst = image + (y / 8) * (((stride * 4) / 8) * 32);
            dst += ((pos + x) / 8) * 32;
            dst += (y % 8) * 4;
            dst += ((pos + x) % 8) / 2;
            offsetDst = (pos + x) % 2;
            *dst |= colorIndex[(*src >> (6 - offsetSrc * 2)) & 3] & (offsetDst ? 0x0F : 0xF0);
        }
    }
    if (out != 0) {
        *out = WidthTable[idx];
    }
    return s;
}

void ExpandFontSheet(u8 *src, u8 *dst) {
    extern OSFontHeader *FontData;
    u8 *pal = &FontData->c0;
    s32 i;

    if (FontData->sheetFormat == 0) {
        for (i = (s32) FontData->sheetFullSize / 2 - 1; i >= 0; i--) {
            dst[i * 2 + 0] = (pal[(src[i] >> 6) & 3] & 0xF0) | (pal[(src[i] >> 4) & 3] & 0xF);
            dst[i * 2 + 1] = (pal[(src[i] >> 2) & 3] & 0xF0) | (pal[src[i] & 3] & 0xF);
        }
    } else if (FontData->sheetFormat == 2) {
        for (i = (s32) FontData->sheetFullSize / 4 - 1; i >= 0; i--) {
            dst[i * 4 + 0] = pal[(src[i] >> 6) & 3];
            dst[i * 4 + 1] = pal[(src[i] >> 4) & 3];
            dst[i * 4 + 2] = pal[(src[i] >> 2) & 3];
            dst[i * 4 + 3] = pal[src[i] & 3];
        }
    }
    DCStoreRange(dst, (s32) FontData->sheetFullSize);
}

s32 OSInitFont(OSFontHeader *fontData) {
    extern OSFontHeader *FontData;
    extern u8 *SheetImage;
    u8 *tmp;
    OSFontHeader *font;
    if (OSGetFontEncode() == 1) {
        tmp = (u8 *)fontData + 0xD3F00;
    } else {
        tmp = (u8 *)fontData + 0x1D120;
    }
    tmp = (u8 *)((u32)tmp & ~31);
    if (OSLoadFont(fontData, tmp) == 0) {
        return 0;
    }
    font = FontData;
    SheetImage = (u8 *)font + font->sheetImage;
    SheetImage = (u8 *)(((u32)SheetImage + 0x1F) & ~31);
    ExpandFontSheet((u8 *)font + font->sheetImage, SheetImage);
    return 1;
}

u8 *OSGetFontTexture(u8 *s, s32 *x, s32 *y, s32 *z, u32 *out) {
    extern OSFontHeader *FontData;
    extern s32 SheetImage;
    extern u8 *WidthTable;
    extern s32 CharsInSheet;
    u16 c = *s;
    u8 d;
    s32 idx;
    s32 sheet;
    s32 num;
    s32 row;
    s32 column;
    if (c == 0) {
        *x = 0;
        return s;
    }
    s++;
    if (OSGetFontEncode() == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    idx = GetFontCode(c);
    sheet = idx / CharsInSheet;
    *x = SheetImage + FontData->sheetSize * sheet;
    num = idx - sheet * CharsInSheet;
    row = num / FontData->sheetColumn;
    column = num - row * FontData->sheetColumn;
    *y = column * FontData->cellWidth;
    *z = row * FontData->cellHeight;
    if (out != 0) {
        *out = WidthTable[idx];
    }
    return s;
}

u8 *OSGetFontWidth(u8 *s, u32 *out) {
    extern u8 *WidthTable;
    u16 c = *s;
    u8 d;
    if (c == 0) {
        return s;
    }
    s++;
    if (OSGetFontEncode() == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    if (out != 0) {
        *out = WidthTable[GetFontCode(c)];
    }
    return s;
}
