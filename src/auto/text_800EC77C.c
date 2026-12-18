/* Functions from 0x800EC77C to 0x800F067C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u32 unk0;
    u32 a : 7;
    u32 mode : 3;
    u32 mode2 : 2;
    u32 c : 20;
} FileFlags;

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[8];
    s32 (*unk3C)(s32, s32, s32 *, s32);
    s32 unk40;
    s32 unk44;
} FlushFile;

extern s32 lbl_801FF910;
s32 fn_800FF9FC(s32);
s32 fn_800FFA74(s32, s32);
s32 fn_800FFA6C(u8 *, s32);
f32 fabsf(f32);

static inline s32 __init_check(void) {
    s32 r = 0;
    if (lbl_801FF910 == 0) {
        r = fn_800FF9FC(0xE100);
        if (r == 0) {
            lbl_801FF910 = 1;
        }
    }
    return r;
}

void __prep_buffer(void *arg0);
s32 __flush_buffer(void *arg0, s32 *arg1) {
    s32 r;
    s32 n = M2C_FIELD(arg0, s32 *, 0x20) - M2C_FIELD(arg0, s32 *, 0x18);
    if (n != 0) {
        M2C_FIELD(arg0, s32 *, 0x24) = n;
        r = M2C_FIELD(arg0, s32 (**)(s32, s32, void *, s32), 0x3C)(M2C_FIELD(arg0, s32 *, 0x0), M2C_FIELD(arg0, s32 *, 0x18), (char *) arg0 + 0x24, M2C_FIELD(arg0, s32 *, 0x44));
        if (arg1 != NULL) {
            *arg1 = M2C_FIELD(arg0, s32 *, 0x24);
        }
        if (r != 0) {
            return r;
        }
        M2C_FIELD(arg0, s32 *, 0x14) += M2C_FIELD(arg0, s32 *, 0x24);
    }
    __prep_buffer(arg0);
    return 0;
}

void __prep_buffer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - (M2C_FIELD(arg0, s32 *, 0x14) & M2C_FIELD(arg0, s32 *, 0x28)));
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
}

void __kill_critical_regions(void) {

}

s32 fn_800ECD40(s32 arg0) {
    extern u8 lbl_8017A4A8[];
    if (arg0 == -1) {
        return -1;
    }
    return lbl_8017A4A8[(u8) arg0];
}

s32 wcstombs(s8 *dst, u16 *src, u32 n) {
    s32 i = 0;
    s8 c;
    if (n > 0) {
        do {
            c = *src++;
            *dst++ = c;
            if (c == 0) {
                break;
            }
            i++;
        } while (--n != 0);
    }
    return i;
}

s32 fn_800ED080(u8 *a, u8 *b, s32 n) {
    a--;
    b--;
    n++;
    while (--n != 0) {
        u8 x = *++a;
        u8 y = *++b;
        if (x != y) {
            return x < y ? -1 : 1;
        }
    }
    return 0;
}

void *memchr(const void *s, int c, unsigned long n) {
    const unsigned char *p;
    unsigned char ch = (unsigned char)c;
    p = (const unsigned char *)s - 1;
    n++;
    while (--n) {
        if (*++p == ch) {
            return (void *)p;
        }
    }
    return 0;
}

extern void fn_800ED1CC(void *dst, const void *src, unsigned long n);
extern void fn_800ED27C(void *dst, const void *src, unsigned long n);
extern void fn_800ED340(void *dst, const void *src, unsigned long n);
extern void fn_800ED3EC(void *dst, const void *src, unsigned long n);
void *fn_800ED0F0(void *dst, const void *src, unsigned long n) {
    const unsigned char *p;
    unsigned char *q;
    int rev = (unsigned long)src < (unsigned long)dst;

    if (n >= 32) {
        if (((unsigned long)dst ^ (unsigned long)src) & 3) {
            if (!rev) {
                fn_800ED27C(dst, src, n);
            } else {
                fn_800ED1CC(dst, src, n);
            }
        } else {
            if (!rev) {
                fn_800ED3EC(dst, src, n);
            } else {
                fn_800ED340(dst, src, n);
            }
        }
        return dst;
    }
    if (!rev) {
        p = (const unsigned char *)src - 1;
        q = (unsigned char *)dst - 1;
        n++;
        while (--n) {
            *++q = *++p;
        }
    } else {
        p = (const unsigned char *)src + n;
        q = (unsigned char *)dst + n;
        n++;
        while (--n) {
            *--q = *--p;
        }
    }
    return dst;
}

void fn_800ED1CC(void *dst, const void *src, unsigned long n) {
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;
    unsigned char *d;
    const unsigned char *s;

    d = (unsigned char *)dst + n;
    s = (const unsigned char *)src + n;
    i = (unsigned long)d & 3;
    if (i) {
        n -= i;
        do {
            *--d = *--s;
        } while (--i);
    }
    src_offset = (unsigned long)s & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    s += 4 - src_offset;
    v1 = *(unsigned long *)(s -= 4);
    i = n >> 3;
    do {
        v2 = *(unsigned long *)(s -= 4);
        *(unsigned long *)(d -= 4) = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *(unsigned long *)(s -= 4);
        *(unsigned long *)(d -= 4) = (v1 << left_shift) | (v2 >> right_shift);
    } while (--i);
    if (n & 4) {
        v2 = *(unsigned long *)(s -= 4);
        *(unsigned long *)(d -= 4) = (v2 << left_shift) | (v1 >> right_shift);
    }
    n &= 3;
    if (n) {
        s += src_offset;
        do {
            *--d = *--s;
        } while (--n);
    }
}

void __stdio_atexit(void) {

}

void fn_800EEEB0(s32 arg0) {
    extern s32 lbl_801FEF08;
    lbl_801FEF08 = arg0;
}

s32 fn_800EEEB8(void) {
    extern u32 lbl_801FEF08;
    lbl_801FEF08 = (lbl_801FEF08 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FEF08 >> 0x10U) & 0x7FFF;
}

typedef unsigned int size_t;
extern unsigned int lbl_801FEF10;
extern unsigned int lbl_801FEF14;

char* fn_800EF078(char* dst, const char* src) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;
    while (*++d) {}
    d--;
    while ((*++d = *++s)) {}
    return dst;
}

char* fn_800EF0A4(char* dst, const char* src, size_t n) {
    unsigned char* d = (unsigned char*)dst - 1;
    const unsigned char* s = (const unsigned char*)src - 1;
    n++;
    while (--n) {
        if (!(*++d = *++s)) {
            while (--n) *++d = 0;
            break;
        }
    }
    return dst;
}

char* fn_800EF0E8(char* dst, const char* src) {
    register unsigned char* d = (unsigned char*)dst;
    register const unsigned char* s = (const unsigned char*)src;
    register unsigned long w, lw;
    register int a = (unsigned long)s & 3;
    if (((unsigned long)d & 3) != a) {
        goto bytes;
    }
    if (a) {
        if (!(*d = *s)) return dst;
        {
            int n = 3 - a;
            for (; n; n--) {
                if (!(*++d = *++s)) return dst;
            }
        }
        d++;
        s++;
    }
    w = *(unsigned long*)s;
    lw = lbl_801FEF14;
    if (!((w + lw) & lbl_801FEF10)) {
        unsigned long* wd = (unsigned long*)d - 1;
        unsigned long* ws = (unsigned long*)s;
        do {
            *++wd = w;
            w = *++ws;
        } while (!((w + lw) & lbl_801FEF10));
        d = (unsigned char*)(wd + 1);
        s = (unsigned char*)ws;
    }
bytes:
    if (!(*d = *s)) return dst;
    do {
    } while ((*++d = *++s));
    return dst;
}

size_t strlen(const char* s) {
    size_t len = -1;
    s--;
    do {
        len++;
    } while (*++s);
    return len;
}

s32 fn_800EF1BC(void) {
    return 0;
}

s32 fn_800EF1C4(s32 unused, s32 arg1, s32 *arg2) {
    s32 pad[2];
    if (__init_check() != 0) {
        return 1;
    }
    if (fn_800FFA74(arg1, *arg2) != 0) {
        *arg2 = 0;
        return 1;
    }
    return 0;
}

u8 fn_800EF25C(s32 unused, u8 *arg1, u32 *arg2) {
    s32 r;
    u32 n;
    s32 res;
    s32 pad[2];
    if (__init_check() != 0) {
        return 1;
    }
    n = *arg2;
    *arg2 = 0;
    r = 0;
    while (*arg2 <= n && r == 0) {
        r = fn_800FFA6C(arg1, 1);
        *arg2 += 1;
        if (*arg1 == 0xD) {
            break;
        }
        arg1++;
    }
    if (r == 0) {
        res = 0;
    } else {
        res = 1;
    }
    return (u8)res;
}

s32 fwide(FileFlags *f, s32 mode) {
    if (f->mode == 0) {
        return 0;
    }
    switch (f->mode2) {
    case 0:
        if (mode > 0) {
            f->mode2 = 2;
        } else if (mode < 0) {
            f->mode2 = 1;
        }
        return mode;
    case 2:
        return 1;
    case 1:
        return -1;
    default:
        return (s32)f;
    }
}

s32 fn_800FF9FC(s32);
s32 fn_800FFA74(s32, s32);
s32 fn_800FFA6C(u8 *, s32);
extern s32 lbl_801FF910;
f32 fn_800EF3BC(f32 x) {
    return __fabsf(x);
}

void fn_800EFBDC(void) {
    M2C_UNK fn_800EFD44();
    fn_800EFD44();
}

void fn_800EFEBC(void) {
    M2C_UNK fn_800EF3C4();
    fn_800EF3C4();
}

f32 fn_800EFEDC(f32 x) {
    return __fabsf(x);
}

void fn_800F0114(void) {
    M2C_UNK fn_800EFEE4();
    fn_800EFEE4();
}

void fn_800F0304(void) {
    M2C_UNK fn_800F0344();
    fn_800F0344();
}

void fn_800F0324(void) {
    M2C_UNK fn_800F04D8();
    fn_800F04D8();
}

