/* dolphin/os/OSFont.c: 0x800F8EF4-0x800F9EAC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSFont.c), names as in this project. */
#include "common.h"
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>

extern u16 lbl_8019F420[];
extern u16 lbl_8019F5A0[];
u16 OSGetFontEncode(void);
s32 GetFontCode(u16 c) {
    s32 row, lo;
    if (OSGetFontEncode() == 1) {
        if (c >= 0x20 && c <= 0xDF) {
            return lbl_8019F420[c - 0x20];
        }
        if (c > 0x889E && c <= 0x9872) {
            lo = c & 0xFF;
            row = c >> 8;
            lo -= 0x40;
            row -= 0x88;
            row *= 0xBC;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return row + lo + 0x2BE;
        }
        if (c >= 0x8140 && c < 0x879E) {
            lo = c & 0xFF;
            row = c >> 8;
            lo -= 0x40;
            row -= 0x81;
            row *= 0xBC;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return lbl_8019F5A0[row + lo];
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
static inline u32 GetFontSize(u8 *buf) {
    if (buf[0] == 'Y' && buf[1] == 'a' && buf[2] == 'y') {
        return *(u32 *)(buf + 0x4);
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

typedef struct FontHdr2 {
    u8 pad0[0x10];
    u16 w10;
    u16 h12;
    u32 w14;
    u16 w18;
    u16 w1A;
    u16 w1C;
    u16 w1E;
    u8 pad20[2];
    u16 w22;
    u32 w24;
} FontHdr2;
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
#pragma auto_inline on
#pragma inline_depth(8)
#pragma dont_inline on
#pragma peephole off
static inline u16 *fn_tile(s32 page, s32 cx, s32 cy, s32 i) {
    extern FontHdr2 *lbl_801FF970;
    FontHdr2 *h = lbl_801FF970;
    u8 *base = (u8 *)h + h->w24 + ((u32)(page * h->w14) >> 1);
    s32 py = cy * h->h12 + i;
    s32 px = cx * h->w10;
    return (u16 *)(base + (((lbl_801FF970->w1E / 8 * 32) / 2) * (py / 8)) + (px / 8) * 16 + (py % 8) * 2 + (px % 8) / 4);
}

#pragma pop
#pragma push
u32 OSLoadFont(u8 *fontData, u8 *temp) {
    extern FontHdr2 *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    u32 size;
    s32 idx;
    s32 sheet;
    s32 num;
    s32 row;
    s32 column;
    s32 y;
    u8 *imageSrc;
    u8 *src;

    lbl_801FF974 = 0;
    if (OSGetFontEncode() == 1) {
        ReadROM((s32)temp, 0x4D000, 0x1AFF00);
    } else {
        ReadROM((s32)temp, 0x3000, 0x1FCF00);
    }
    if (temp[0] == 'Y' && temp[1] == 'a' && temp[2] == 'y') {
        size = *(u32 *)(temp + 4);
    } else {
        size = 0;
    }
    if (size != 0) {
        Decode(temp, fontData);
        lbl_801FF970 = (FontHdr2 *)fontData;
        lbl_801FF978 = (u8 *)lbl_801FF970 + lbl_801FF970->w22;
        lbl_801FF97C = lbl_801FF970->w1A * lbl_801FF970->w1C;
        if (OSGetFontEncode() == 1) {
            u16 image[4] = { 0x2ABE, 0x003D, 0x003D, 0x003D };

            idx = GetFontCode(0x54);
            sheet = idx / lbl_801FF97C;
            num = idx - sheet * lbl_801FF97C;
            row = num / lbl_801FF970->w1A;
            column = num - row * lbl_801FF970->w1A;
            row *= lbl_801FF970->h12;
            column *= lbl_801FF970->w10;
            imageSrc = (u8 *)lbl_801FF970 + lbl_801FF970->w24;
            imageSrc += (sheet * lbl_801FF970->w14) >> 1;
            for (y = 4; y < 8; y++) {
                src = imageSrc + (((lbl_801FF970->w1E / 8) * 32) / 2) * ((row + y) / 8);
                src += (column / 8) * 16;
                src += ((row + y) % 8) * 2;
                src += (column % 8) / 4;
                *(u16 *)src = image[y - 4];
                DCStoreRange(src, 2);
            }
        }
    }
    return size;
}

#pragma pop
u8 *OSGetFontTexel(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out) {
    extern FontHdr2 *lbl_801FF970;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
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
    colorIndex = (u8 *)lbl_801FF970 + 0x2C;
    idx = GetFontCode(c);
    sheet = idx / lbl_801FF97C;
    num = idx - sheet * lbl_801FF97C;
    row = num / lbl_801FF970->w1A;
    column = num - row * lbl_801FF970->w1A;
    row *= lbl_801FF970->h12;
    column *= lbl_801FF970->w10;
    imageSrc = (u8 *)lbl_801FF970 + lbl_801FF970->w24;
    imageSrc += (sheet * lbl_801FF970->w14) >> 1;
    for (y = 0; y < lbl_801FF970->h12; y++) {
        for (x = 0; x < lbl_801FF970->w10; x++) {
            src = imageSrc + (((lbl_801FF970->w1E / 8) * 32) / 2) * ((row + y) / 8);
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
        *out = lbl_801FF978[idx];
    }
    return s;
}

void ExpandFontSheet(u8 *src, u8 *dst) {
    extern u8 *lbl_801FF970;
    u8 *pal = lbl_801FF970 + 0x2C;
    s32 i;

    if (*(u16 *)(lbl_801FF970 + 0x18) == 0) {
        for (i = *(s32 *)(lbl_801FF970 + 0x28) / 2 - 1; i >= 0; i--) {
            dst[i * 2 + 0] = (pal[(src[i] >> 6) & 3] & 0xF0) | (pal[(src[i] >> 4) & 3] & 0xF);
            dst[i * 2 + 1] = (pal[(src[i] >> 2) & 3] & 0xF0) | (pal[src[i] & 3] & 0xF);
        }
    } else if (*(u16 *)(lbl_801FF970 + 0x18) == 2) {
        for (i = *(s32 *)(lbl_801FF970 + 0x28) / 4 - 1; i >= 0; i--) {
            dst[i * 4 + 0] = pal[(src[i] >> 6) & 3];
            dst[i * 4 + 1] = pal[(src[i] >> 4) & 3];
            dst[i * 4 + 2] = pal[(src[i] >> 2) & 3];
            dst[i * 4 + 3] = pal[src[i] & 3];
        }
    }
    DCStoreRange(dst, *(s32 *)(lbl_801FF970 + 0x28));
}

typedef struct FontHdr {
    u8 pad0[0x10];
    u16 cellW;
    u16 cellH;
    u32 sheetSize;
    u8 pad18[2];
    u16 colCount;
} FontHdr;
s32 OSInitFont(u8 *arg0) {
    extern u8 *lbl_801FF970;
    extern u8 *lbl_801FF974;
    u8 *tmp;
    u8 *p;
    if (OSGetFontEncode() == 1) {
        tmp = arg0 + 0xD3F00;
    } else {
        tmp = arg0 + 0x1D120;
    }
    tmp = (u8 *)((u32)tmp & ~31);
    if (OSLoadFont(arg0, tmp) == 0) {
        return 0;
    }
    p = lbl_801FF970;
    lbl_801FF974 = p + *(u32 *)(p + 0x24);
    lbl_801FF974 = (u8 *)(((u32)lbl_801FF974 + 0x1F) & ~31);
    ExpandFontSheet(p + *(u32 *)(p + 0x24), lbl_801FF974);
    return 1;
}

u8 *OSGetFontTexture(u8 *s, s32 *x, s32 *y, s32 *z, u32 *out) {
    extern FontHdr *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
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
    sheet = idx / lbl_801FF97C;
    *x = lbl_801FF974 + lbl_801FF970->sheetSize * sheet;
    num = idx - sheet * lbl_801FF97C;
    row = num / lbl_801FF970->colCount;
    column = num - row * lbl_801FF970->colCount;
    *y = column * lbl_801FF970->cellW;
    *z = row * lbl_801FF970->cellH;
    if (out != 0) {
        *out = lbl_801FF978[idx];
    }
    return s;
}

u8 *OSGetFontWidth(u8 *s, u32 *out) {
    extern u8 *lbl_801FF978;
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
        *out = lbl_801FF978[GetFontCode(c)];
    }
    return s;
}
