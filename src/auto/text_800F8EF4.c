/* Functions from 0x800F8EF4 to 0x800F919C. */
#include "common.h"

extern u16 lbl_8019F420[];
extern u16 lbl_8019F5A0[];
u16 OSGetFontEncode(void);
s32 fn_800F8EF4(u16 c) {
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

void fn_800F9028(u8 *src, u8 *dst) {
    u32 *flags = (u32 *)(src + 0x10);
    s32 out = 0;
    u32 bits = 0;
    s32 end = *(s32 *)(src + 4);
    s32 lp = *(s32 *)(src + 8);
    s32 dp = *(s32 *)(src + 0xC);
    u32 cur;
    do {
        if (bits == 0) {
            cur = *flags++;
            bits = 32;
        }
        if (cur & 0x80000000) {
            dst[out++] = src[dp++];
        } else {
            s32 v = (src[lp] << 8) | src[lp + 1];
            s32 len = v >> 12;
            s32 from = out - (v & 0xFFF);
            lp += 2;
            if (len == 0) {
                len = src[dp++] + 0x12;
            } else {
                len += 2;
            }
            if (len > 0) {
                s32 n = len;
                u8 *d = dst + out;
                for (; n > 0; n--) {
                    *d++ = dst[from - 1];
                    from++;
                    out++;
                }
            }
        }
        cur <<= 1;
        bits--;
    } while (out < end);
}
