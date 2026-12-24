/* Functions from 0x800F91F4 to 0x800F9EAC. */
#include "common.h"

extern void DCStoreRange(void *, s32);
u16 OSGetFontEncode(void);
s32 fn_800F8EF4(u16 c);
void fn_800F9028(u8 *src, u8 *dst);
u16 OSGetFontEncode(void);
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
void fn_800F91F4(s32 arg0, s32 arg1, s32 arg2) {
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
#pragma auto_inline on
#pragma inline_depth(8)
#pragma dont_inline on
u32 fn_800F9280(u8 *arg0, u8 *arg1) {
    extern u16 FontEncode;
    extern FontHdr2 *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    extern u16 lbl_802017B8[4];
    u16 buf[4];
    u32 ret;
    s32 i;
    lbl_801FF974 = 0;
    if ((u16)OSGetFontEncode() == 1) {
        fn_800F91F4((s32)arg1, 0x4D000, 0x1AFF00);
    } else {
        fn_800F91F4((s32)arg1, 0x3000, 0x1FCF00);
    }
    if (arg1[0] == 0x59 && arg1[1] == 0x61 && arg1[2] == 0x79) {
        ret = *(u32 *)(arg1 + 4);
    } else {
        ret = 0;
    }
    if (ret != 0) {
        fn_800F9028(arg1, arg0);
        lbl_801FF970 = (FontHdr2 *)arg0;
        lbl_801FF978 = arg0 + ((FontHdr2 *)arg0)->w22;
        lbl_801FF97C = ((FontHdr2 *)arg0)->w1A * ((FontHdr2 *)arg0)->w1C;
        if (FontEncode > 1) {
            if (*(s32 *)0x800000CC == 0) {
                FontEncode = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
            } else {
                FontEncode = 0;
            }
        }
        if (FontEncode == 1) {
            s32 idx, page, m, cy, cx;
            *(u32 *)&buf[0] = *(u32 *)&lbl_802017B8[0];
            *(u32 *)&buf[2] = *(u32 *)&lbl_802017B8[2];
            idx = fn_800F8EF4(0x54);
            page = idx / lbl_801FF97C;
            m = idx - page * lbl_801FF97C;
            cy = m / lbl_801FF970->w1A;
            cx = m - cy * lbl_801FF970->w1A;
            for (i = 4; i < 8; i++) {
                u16 *p = fn_tile(page, cx, cy, i);
                *p = buf[i - 4];
                DCStoreRange(p, 2);
            }
        }
    }
    return ret;
}
#pragma pop

u8 *fn_800F94C0(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out) {
    extern u16 FontEncode;
    extern FontHdr2 *lbl_801FF970;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    u16 c = *s;
    u8 *pal;
    u8 *base;
    s32 idx, page, m, cy, cx;
    s32 oy, ox, y, x;
    s32 temp_r0;
    u16 var_r0;
    if (*s == 0) {
        return s;
    }
    s++;
    if (FontEncode > 1U) {
        temp_r0 = *(s32 *)0x800000CC;
        if (temp_r0 != 0) {
            if (temp_r0 >= 0) {
            }
            FontEncode = 0;
        } else {
            if (*(u16 *)0xCC00206E & 2) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            FontEncode = var_r0;
        }
    }
    if (FontEncode == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            u8 d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    pal = (u8 *)lbl_801FF970 + 0x2C;
    idx = fn_800F8EF4(c);
    page = idx / lbl_801FF97C;
    m = idx - page * lbl_801FF97C;
    cy = m / lbl_801FF970->w1A;
    cx = m - cy * lbl_801FF970->w1A;
    oy = cy * lbl_801FF970->h12;
    ox = cx * lbl_801FF970->w10;
    base = (u8 *)lbl_801FF970 + lbl_801FF970->w24 + ((u32)(page * lbl_801FF970->w14) >> 1);
    for (y = 0; y < lbl_801FF970->h12; y++) {
        for (x = 0; x < lbl_801FF970->w10; x++) {
            s32 tx = ox + x;
            s32 ty = oy + y;
            s32 px = pos + x;
            u8 *d = image + (y / 8) * ((stride * 4 / 8) << 5) + ((px / 8) << 5) + (y % 8) * 4 + (px % 8) / 2;
            u8 *src = base + (((lbl_801FF970->w1E / 8) << 5) / 2) * (ty / 8) + (tx / 8) * 16 + (ty % 8) * 2 + (tx % 8) / 4;
            u8 mask = (px % 2) ? 0x0F : 0xF0;
            *d = *d | (pal[(*src >> (6 - (tx % 4) * 2)) & 3] & mask);
        }
    }
    if (out != 0) {
        *out = lbl_801FF978[idx];
    }
    return s;
}

void fn_800F9794(u8 *src, u8 *dst) {
    extern u8 *lbl_801FF970;
    extern void DCStoreRange(void *, s32);
    u8 *pal = lbl_801FF970 + 0x2C;
    u16 mode = *(u16 *)(lbl_801FF970 + 0x18);
    u8 *o;
    s32 i;
    if (mode == 0) {
        i = *(s32 *)(lbl_801FF970 + 0x28) / 2 - 1;
        o = dst + i * 2;
        for (; i >= 0; i--) {
            o[0] = (pal[(src[i] >> 6) & 3] & 0xF0) | (pal[(src[i] >> 4) & 3] & 0xF);
            o[1] = (pal[(src[i] >> 2) & 3] & 0xF0) | (pal[src[i] & 3] & 0xF);
            o -= 2;
        }
    } else if (mode == 2) {
        i = *(s32 *)(lbl_801FF970 + 0x28) / 4 - 1;
        o = dst + i * 4;
        for (; i >= 0; i--) {
            o[0] = pal[(src[i] >> 6) & 3];
            o[1] = pal[(src[i] >> 4) & 3];
            o[2] = pal[(src[i] >> 2) & 3];
            o[3] = pal[src[i] & 3];
            o -= 4;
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
extern s32 fn_800F8EF4(u16);
s32 fn_800F9B44(s32 arg0) {
    extern u16 FontEncode;
    extern u8 *lbl_801FF970;
    extern u8 *lbl_801FF974;
    extern u32 fn_800F9280(u32);
    extern void fn_800F9794(u8 *, u8 *);
    u32 a;
    u8 *p;
    if (FontEncode <= 1) {
    } else if (*(s32 *)0x800000CC <= 0 && *(s32 *)0x800000CC >= 0) {
        FontEncode = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
    } else {
        FontEncode = 0;
    }
    if ((u16)FontEncode == 1) {
        a = arg0 + 0xD3F00;
    } else {
        a = arg0 + 0x1D120;
    }
    if (fn_800F9280(a & ~31) == 0) {
        return 0;
    }
    p = lbl_801FF970;
    lbl_801FF974 = p + *(u32 *)(p + 0x24);
    lbl_801FF974 = (u8 *)(((u32)lbl_801FF974 + 0x1F) & ~31);
    fn_800F9794(p + *(u32 *)(p + 0x24), lbl_801FF974);
    return 1;
}

u8 *fn_800F9C24(u8 *s, s32 *x, s32 *y, s32 *z, u32 *out) {
    extern u16 FontEncode;
    extern FontHdr *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    u16 c = *s;
    s32 idx;
    s32 r;
    s32 m;
    s32 q;
    if (c == 0) {
        *x = 0;
        return s;
    }
    s++;
    if (FontEncode > 1) {
        switch (*(s32 *)0x800000CC) {
        case 0:
            FontEncode = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
            break;
        default:
            FontEncode = 0;
            break;
        }
    }
    if ((u16)FontEncode == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            s8 d = *s;
            if (d != 0) {
                c = (c << 8) | (u8)d;
                s++;
            }
        }
    }
    idx = fn_800F8EF4(c);
    r = idx / lbl_801FF97C;
    *x = lbl_801FF974 + lbl_801FF970->sheetSize * r;
    m = idx - r * lbl_801FF97C;
    q = m / lbl_801FF970->colCount;
    *y = (m - q * lbl_801FF970->colCount) * lbl_801FF970->cellW;
    *z = q * lbl_801FF970->cellH;
    if (out != 0) {
        *out = lbl_801FF978[idx];
    }
    return s;
}

extern s32 fn_800F8EF4(u16);
u8 *fn_800F9D9C(u8 *s, u32 *out) {
    extern u16 FontEncode;
    extern u8 *lbl_801FF978;
    u16 c = *s;
    s32 temp_r0;
    u16 var_r0;
    u16 enc;
    u8 d;
    if (c == 0) {
        return s;
    }
    s++;
    if (FontEncode > 1U) {
        temp_r0 = *(s32 *)0x800000CC;
        if (temp_r0 == 0) {
            if (*(u16 *)0xCC00206E & 2) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            FontEncode = var_r0;
        } else {
            if (temp_r0 >= 0) {
            }
            FontEncode = 0;
        }
        enc = FontEncode;
    } else {
        enc = FontEncode;
    }
    if (enc == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    if (out != 0) {
        *out = lbl_801FF978[fn_800F8EF4(c)];
    }
    return s;
}
