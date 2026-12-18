/* Functions from 0x800EC77C to 0x800F067C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u32 unk0;
    u32 a : 7;
    u32 mode : 3;
    u32 mode2 : 2;
    u32 c : 20;
} FileFlags;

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

void __prep_buffer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - (M2C_FIELD(arg0, s32 *, 0x14) & M2C_FIELD(arg0, s32 *, 0x28)));
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
}

void __kill_critical_regions(void) {

}

u8 fn_800ECD40(s32 arg0) {
    extern u8 lbl_8017A4A8[];
    if (arg0 == -1) {
        return -1;
    }
    return lbl_8017A4A8[(u8) arg0];
}

s32 wcstombs(s8 *dst, u16 *src, u32 n) {
    s32 i = 0;
    while (n-- > 0) {
        s8 c = *src++;
        *dst++ = c;
        if (c == 0) {
            break;
        }
        i++;
    }
    return i;
}

s32 fn_800ED080(u8 *a, u8 *b, s32 n) {
    for (; n != 0; n--, a++, b++) {
        if (*a != *b) {
            return *a < *b ? -1 : 1;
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

char* fn_800EF078(char* dst, const char* src) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;
    while (*++d) {}
    d--;
    while ((*++d = *++s)) {}
    return dst;
}

typedef unsigned int size_t;
extern unsigned int lbl_801FEF10;
extern unsigned int lbl_801FEF14;
size_t strlen(const char* s) {
    const unsigned char* p = (const unsigned char*)s - 1;
    size_t len = -1;
    do {
        len++;
    } while (*++p);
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

