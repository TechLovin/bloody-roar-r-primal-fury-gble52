/* dolphin/os/OSFont.c: 0x800F8EF4-0x800F9EAC. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSFont.c), names as in this project. */
#include "common.h"
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>

static OSFontHeader *FontData;
static u8 *SheetImage;
static u8 *WidthTable;
static s32 CharsInSheet;

/* Shift-JIS to character code of the ROM font: the codes 0x20 to 0xDF */
static u16 HankakuToCode[0xC0] = {
    524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534, 535,
    536, 537, 538, 539, 540, 541, 542, 543, 544, 545, 546, 547,
    548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 558, 559,
    560, 561, 562, 563, 564, 565, 566, 567, 568, 569, 570, 571,
    572, 573, 574, 575, 576, 577, 578, 579, 580, 581, 582, 583,
    584, 585, 586, 587, 588, 589, 590, 591, 592, 593, 594, 595,
    596, 597, 598, 599, 600, 601, 602, 603, 604, 605, 606, 607,
    608, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618, 524,
    524, 524, 524, 524, 524, 524, 524, 524, 524, 524, 524, 524,
    524, 524, 524, 524, 524, 524, 524, 524, 524, 524, 524, 524,
    524, 524, 524, 524, 524, 524, 524, 524, 524, 619, 620, 621,
    622, 623, 624, 625, 626, 627, 628, 629, 630, 631, 632, 633,
    634, 635, 636, 637, 638, 639, 640, 641, 642, 643, 644, 645,
    646, 647, 648, 649, 650, 651, 652, 653, 654, 655, 656, 657,
    658, 659, 660, 661, 662, 663, 664, 665, 666, 667, 668, 669,
    670, 671, 672, 673, 674, 675, 676, 677, 678, 679, 680, 681,
};

/* the codes from 0x8140, 188 per row */
static u16 Zenkaku2Code[0x4C8] = {
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,
     12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,
     24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,
     36,  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,
     48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  58,  59,
     60,  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,  71,
     72,  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,
     84,  85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,
     96,  97,  98,  99, 100, 101, 102, 103, 104, 105, 106, 107,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 108,
    109, 110, 111, 112, 113, 114, 115,   0,   0,   0,   0,   0,
      0,   0,   0, 116, 117, 118, 119, 120, 121, 122,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0, 123, 124, 125,
    126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137,
      0,   0,   0,   0,   0,   0,   0, 138, 139, 140, 141, 142,
    143, 144, 145,   0,   0,   0,   0, 146,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 147,
    148, 149, 150, 151, 152, 153, 154, 155, 156,   0,   0,   0,
      0,   0,   0,   0, 157, 158, 159, 160, 161, 162, 163, 164,
    165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176,
    177, 178, 179, 180, 181, 182,   0,   0,   0,   0,   0,   0,
    183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194,
    195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206,
    207, 208,   0,   0,   0,   0, 209, 210, 211, 212, 213, 214,
    215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226,
    227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238,
    239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250,
    251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262,
    263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274,
    275, 276, 277, 278, 279, 280, 281, 282, 283, 284, 285, 286,
    287, 288, 289, 290, 291,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0, 292, 293, 294, 295, 296, 297, 298, 299,
    300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311,
    312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323,
    324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335,
    336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347,
    348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359,
    360, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371,
    372, 373, 374, 375, 376, 377,   0,   0,   0,   0,   0,   0,
      0,   0, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387,
    388, 389, 390, 391, 392, 393, 394, 395, 396, 397, 398, 399,
    400, 401,   0,   0,   0,   0,   0,   0,   0,   0, 402, 403,
    404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415,
    416, 417, 418, 419, 420, 421, 422, 423, 424, 425,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    426, 427, 428, 429, 430, 431, 432, 433, 434, 435, 436, 437,
    438, 439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449,
    450, 451, 452, 453, 454, 455, 456, 457, 458,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    459, 460, 461, 462, 463, 464, 465, 466, 467, 468, 469, 470,
    471, 472, 473, 474, 475, 476, 477, 478, 479, 480, 481, 482,
    483, 484, 485, 486, 487, 488, 489, 490, 491,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 492, 493,
    494, 495, 496, 497, 498, 499, 500, 501, 502, 503, 504, 505,
    506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 517,
    518, 519, 520, 521, 522, 523,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0, 524, 525, 526, 527, 528,
    529, 530, 531, 532, 533, 534, 535, 536, 537, 538, 539, 540,
    541, 542, 543, 544, 545, 546, 547, 548, 549, 550, 551, 552,
    553, 554, 555, 556, 557, 558, 559, 560, 561, 562, 563, 564,
    565, 566, 567, 568, 569, 570, 571, 572, 573, 574, 575, 576,
    577, 578, 579, 580, 581, 582, 583, 584, 585, 586, 587, 588,
    589, 590, 591, 592, 593, 594, 595, 596, 597, 598, 599, 600,
    601, 602, 603, 604, 605, 606, 607, 608, 609, 610, 611, 612,
    613, 614, 615, 616, 617, 618, 619, 620, 621, 622, 623, 624,
    625, 626, 627, 628, 629, 630, 631, 632, 633, 634, 635, 636,
    637, 638, 639, 640, 641, 642, 643, 644, 645, 646, 647, 648,
    649, 650, 651, 652, 653, 654, 655, 656, 657, 658, 659, 660,
    661, 662, 663, 664, 665, 666, 667, 668, 669, 670, 671, 672,
    673, 674, 675, 676, 677, 678, 679, 680, 681, 682, 683, 684,
    685, 686, 687, 688, 689, 690, 691, 692, 693, 694, 695, 696,
    697, 698, 699, 700, 701, 702, 703, 704, 705, 706, 707, 708,
    709, 710, 711, 712,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    713, 714, 715, 716, 717, 718, 719, 720, 721, 722, 723, 724,
    725, 726, 727, 728, 729, 730, 731, 732, 733, 734, 735, 736,
    737, 738, 739, 740, 741, 742,   0, 743, 744, 745, 746, 747,
    748, 749, 750, 751, 752, 753, 754, 755, 756, 757, 758, 759,
    760, 761, 762, 763, 764, 765,   0,   0,   0,   0,   0,   0,
      0,   0, 766, 767, 768, 769, 770, 771, 772, 773, 774, 775,
    776, 777, 778, 779, 780, 781, 782, 783, 784, 785, 786, 787,
    788, 789, 790, 791, 792, 793, 794, 795,   0,   0,   0,   0,
};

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
void ReadROM(s32 buffer, s32 length, s32 offset) {
    s32 n;
    while (length > 0) {
        if (length <= 0x100) {
            n = length;
        } else {
            n = 0x100;
        }
        length -= n;
        while (__OSReadROM(buffer, n, offset) == 0) {
        }
        offset += n;
        buffer += n;
    }
}

u32 OSLoadFont(OSFontHeader *fontData, u8 *temp) {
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

u8 *OSGetFontTexel(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out) {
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
    *x = (s32) SheetImage + FontData->sheetSize * sheet;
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
