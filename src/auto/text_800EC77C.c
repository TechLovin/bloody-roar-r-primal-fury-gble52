/* Functions from 0x800EC77C to 0x800F067C, found by decomp-toolkit. */
#include "common.h"

typedef struct { char *buf; u32 size; u32 pos; } Buf800ED;
extern unsigned int lbl_801FEF10;
extern unsigned int lbl_801FEF14;

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list_struct;
typedef __va_list_struct va_list[1];
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))

typedef struct {
    u8 justification_options;
    u8 sign_class;
    u8 pad_char;
    u8 alternate_form;
    u8 argument_options;
    u8 conversion_char;
    u8 pad6[2];
    s32 field_width;
    s32 precision;
} print_format;

typedef struct {
    char *s;
    u32 max;
    u32 count;
} StrCtx;


extern s32 __pformatter(void *, void *, const char *, va_list);
extern void fn_800ED674(s32 *p, void *src, u32 n);
typedef struct {
    s8 sign;
    s16 exp;
    struct {
        u8 length;
        u8 text[36];
    } sig;
} Fn800EE3A0Dec;

extern u8 __files[];
extern s32 __FileWrite(s32 file, void *buf, u32 n);

f32 fn_800F0304(void);
f32 fn_800F0324(f32 x);

typedef struct {
    u32 unk0;
    u32 a : 7;
    u32 mode : 3;
    u32 mode2 : 2;
    u32 c : 20;
} FileFlags;

typedef struct {
    s32 unk0;
    u8 pad4;
    u8 flags5;
    u8 pad6[0xE];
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
#define __HI(x) *(s32 *)&x
#define __LO(x) *(1 + (s32 *)&x)
f32 fn_800F0134(f32);
f32 fn_800F0114(f32);

extern f64 lbl_8017A320[];
extern f64 lbl_8017A368[];
f64 fn_800EFCA8(f64 x, s32 *eptr);

static inline s32 __fpclass_inl(f64 x) {
    s32 hx = __HI(x);
    switch (hx & 0x7FF00000) {
    case 0x7FF00000:
        if ((hx & 0xFFFFF) || __LO(x) != 0) {
            return 1;
        }
        return 2;
    case 0:
        if ((hx & 0xFFFFF) || __LO(x) != 0) {
            return 5;
        }
        return 3;
    default:
        return 4;
    }
}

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

typedef struct {
    s32 handle;
    u32 pad3 : 3;
    u32 flagw : 1;
    u32 pad1 : 1;
    u32 io : 2;
    u32 kind : 3;
    u32 orient : 2;
    u32 flagb : 1;
    u32 rest : 19;
    u8 state : 3;
    u8 pad5 : 5;
    u8 pad9;
    u8 error;
    u8 padB;
    s32 pos;
    u8 *buf;
    u32 bufsize;
    u8 *ptr;
    u32 cnt;
} FwFile;

extern s32 fwide(FileFlags *, s32);
void __prep_buffer(void *arg0);
extern int __aborting;
extern int atexit_curr_func_801FF8F4;
extern int __atexit_curr_func_801FF8F8;
extern void (*atexit_funcs_801CDBF8[])(void);
extern void (*__atexit_funcs_801CDCF8[])(void);
extern void (*_dtors[])(void);
extern void (*__stdio_exit)(void);
extern void (*__console_exit)(void);
extern void __destroy_global_chain(void);
extern void __kill_critical_regions(void);
extern void _ExitProcess(void);
void exit(void) {
    void (**dtor)(void);
    int pad[2];
    if (__aborting == 0) {
        while (atexit_curr_func_801FF8F4 > 0) {
            atexit_funcs_801CDBF8[--atexit_curr_func_801FF8F4]();
        }
        __destroy_global_chain();
        dtor = _dtors;
        while (*dtor != 0) {
            (*dtor)();
            dtor++;
        }
        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }
    while (__atexit_curr_func_801FF8F8 > 0) {
        __atexit_funcs_801CDCF8[--__atexit_curr_func_801FF8F8]();
    }
    __kill_critical_regions();
    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }
    _ExitProcess();
}

#pragma ppc_unroll_speculative off
static inline f64 __scale_pow10(f64 x, s32 i) {
    f64 *p = lbl_8017A320;

    if (i < 0) {
        i = -i;
        while (i != 0) {
            if (i & 1) {
                x *= *p;
            }
            i >>= 1;
            p++;
        }
    } else if (i > 0) {
        f64 f = 1.0;
        while (i != 0) {
            if (i & 1) {
                f *= *p;
            }
            i >>= 1;
            p++;
        }
        x /= f;
    }
    return x;
}

void fn_800EC888(s16 *form, Fn800EE3A0Dec *d, f64 x) {
    s32 n;
    s32 exp10;
    s32 digits;
    f64 *p;
    s32 i;
    u8 *s;
    u8 diagnostic[8];
    s32 precision = form[1];

    digits = precision;
    if (precision > 16) {
        digits = 16;
    }
    d->sign = 0;
    d->exp = 0;
    d->sig.length = 1;
    if (0.0 == x) {
        d->sig.text[0] = '0';
        return;
    }
    if (__fpclass_inl(x) <= 2) {
        d->sig.text[0] = (__fpclass_inl(x) == 1) ? 'N' : 'I';
        return;
    }
    d->sig.length = 0;
    if (x < 0.0) {
        x = -x;
        d->sign = 1;
    }
    fn_800EFCA8(x, &n);
    exp10 = (n * 0x497E5) / 1000000;
    i = exp10;
    p = lbl_8017A320;
    if (i < 0) {
        i = -i;
        while (i != 0) {
            if (i & 1) {
                x *= *p;
            }
            i >>= 1;
            p++;
        }
    } else if (i > 0) {
        f64 f = 1.0;
        while (i != 0) {
            if (i & 1) {
                f *= *p;
            }
            i >>= 1;
            p++;
        }
        x /= f;
    }
    while (x >= 1.0) {
        x *= 0.1;
        exp10++;
    }
    while (x < 0.1) {
        x *= 10.0;
        exp10--;
    }
    s = d->sig.text;
    while (digits != 0) {
        s32 chunk = digits;
        s32 v;
        s32 j;
        if (digits > 8) {
            chunk = 8;
        }
        d->sig.length += chunk;
        digits -= chunk;
        exp10 -= chunk;
        x *= lbl_8017A368[chunk - 1];
        v = (s32)x;
        x -= (f64)(s32)x;
        s += chunk;
        for (j = chunk + 1; --j;) {
            *--s = v % 10 + '0';
            v /= 10;
        }
        s += chunk;
    }
    i = form[1];
    if (i > 36) {
        i = 36;
    }
    i -= d->sig.length;
    if (i > 0) {
        s32 k;
        for (k = i + 1; --k;) {
            *s++ = '0';
        }
        exp10 -= i;
        d->sig.length += i;
    }
    d->exp = exp10;
}
#pragma ppc_unroll_speculative on
s32 __flush_buffer(FlushFile *f, s32 *arg1) {
    s32 r;
    s32 n = f->unk20 - f->unk18;
    if (n != 0) {
        f->unk24 = n;
        r = f->unk3C(f->unk0, f->unk18, &f->unk24, f->unk44);
        if (arg1 != NULL) {
            *arg1 = f->unk24;
        }
        if (r != 0) {
            return r;
        }
        f->unk14 += f->unk24;
    }
    f->unk20 = f->unk18;
    f->unk24 = f->unk1C;
    f->unk24 = f->unk24 - (f->unk14 & f->unk28);
    f->unk30 = f->unk14;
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

extern void __stdio_atexit(void);
u32 fwrite(const void *src, u32 size, u32 count, FwFile *file) {
    u32 bytes_to_go;
    u32 bytes_written;
    u8 *p;
    s32 buffered;
    s32 a, b;
    u32 n;

    if (fwide((FileFlags *)file, 0) == 0) {
        fwide((FileFlags *)file, -1);
    }
    bytes_to_go = size * count;
    if (bytes_to_go == 0 || file->error != 0 || (s32)file->kind == 0) {
        return 0;
    }
    if ((s32)file->kind == 2) {
        __stdio_atexit();
    }
    buffered = 1;
    a = buffered;
    b = buffered;
    if (file->flagb && (s32)file->kind != 3) {
        b = 0;
    }
    if (b == 0 && file->io != 2) {
        a = 0;
    }
    if (a == 0 && file->io != 1) {
        buffered = 0;
    }
    if (file->state == 0 && (file->flagw << 1)) {
        file->state = 1;
        __prep_buffer(file);
    }
    if (file->state != 1) {
        file->error = 1;
        file->cnt = 0;
        return 0;
    }
    p = (u8 *)src;
    bytes_written = 0;
    if (bytes_to_go != 0 && (file->ptr != file->buf || buffered)) {
        file->cnt = file->bufsize - (file->ptr - file->buf);
        while (1) {
            n = file->cnt;
            if (n > bytes_to_go) {
                n = bytes_to_go;
            }
            if (n != 0) {
                memcpy(file->ptr, p, n);
                p += n;
                file->ptr += n;
                bytes_written += n;
                bytes_to_go -= n;
                file->cnt -= n;
            }
            if (file->cnt == 0 && (s32)file->kind == 3) {
                bytes_written += bytes_to_go;
                break;
            } else if ((file->cnt == 0 || file->io == 0) && __flush_buffer((FlushFile *)file, 0) != 0) {
                file->error = 1;
                bytes_to_go = 0;
                file->cnt = 0;
                break;
            } else if (!(bytes_to_go != 0 && buffered)) {
                break;
            }
        }
    }
    if (bytes_to_go != 0 && !buffered) {
        u8 *sb = file->buf;
        u32 ss = file->bufsize;
        file->buf = p;
        file->bufsize = bytes_to_go;
        file->ptr = p + bytes_to_go;
        if (__flush_buffer((FlushFile *)file, (s32 *)&n) != 0) {
            file->error = 1;
            file->cnt = 0;
        }
        file->buf = sb;
        bytes_written += n;
        file->bufsize = ss;
        __prep_buffer(file);
        file->cnt = 0;
    }
    if (file->io != 2) {
        file->cnt = 0;
    }
    return (bytes_written + size - 1) / size;
}

s32 wcstombs(s8 *dst, u16 *src, u32 n) {
    s8 c;
    u32 i;
    for (i = 0; i < n; i++) {
        c = *src++;
        *dst++ = c;
        if (c == 0) {
            break;
        }
    }
    return i;
}

s32 fn_800ED080(const void *s1, const void *s2, u32 n) {
    const u8 *su1;
    const u8 *su2;
    for (su1 = (const u8 *) s1 - 1, su2 = (const u8 *) s2 - 1, n++; --n;) {
        if (*++su1 != *++su2) {
            return (*su1 < *su2) ? -1 : 1;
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

void fn_800ED1CC(void *dst0, const void *src0, unsigned long n) {
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;
    const unsigned char *src = src0;
    unsigned char *dst = dst0;

    src += n;
    dst += n;
    i = (unsigned long)dst & 3;
    if (i) {
        n -= i;
        do {
            *--dst = *--src;
        } while (--i);
    }
    src_offset = (unsigned long)src & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    src += 4 - src_offset;
    v1 = *(unsigned long *)(src -= 4);
    i = n >> 3;
    do {
        v2 = *(unsigned long *)(src -= 4);
        *(unsigned long *)(dst -= 4) = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *(unsigned long *)(src -= 4);
        *(unsigned long *)(dst -= 4) = (v1 << left_shift) | (v2 >> right_shift);
    } while (--i);
    if (n & 4) {
        v2 = *(unsigned long *)(src -= 4);
        *(unsigned long *)(dst -= 4) = (v2 << left_shift) | (v1 >> right_shift);
    }
    n &= 3;
    if (n) {
        src += src_offset;
        do {
            *--dst = *--src;
        } while (--n);
    }
}

void fn_800ED27C(void *dst0, const void *src0, unsigned long n) {
    unsigned long *wd, *ws;
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;

    i = (-(unsigned long)dst0) & 3;
    src0 = (const unsigned char *)src0 - 1;
    dst0 = (unsigned char *)dst0 - 1;
    if (i) {
        n -= i;
        do {
            *(unsigned char *)(dst0 = (unsigned char *)dst0 + 1) = *(const unsigned char *)(src0 = (const unsigned char *)src0 + 1);
        } while (--i);
    }
    src_offset = ((unsigned long)src0 + 1) & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    ws = (unsigned long *)((unsigned char *)src0 + 1 - src_offset) - 1;
    wd = (unsigned long *)((unsigned char *)dst0 + 1) - 1;
    v1 = *++ws;
    i = n >> 3;
    do {
        v2 = *++ws;
        *++wd = (v1 << left_shift) | (v2 >> right_shift);
        v1 = *++ws;
        *++wd = (v2 << left_shift) | (v1 >> right_shift);
    } while (--i);
    if (n & 4) {
        v2 = *++ws;
        *++wd = (v1 << left_shift) | (v2 >> right_shift);
    }
    src0 = (unsigned char *)ws + 3;
    dst0 = (unsigned char *)wd + 3;
    n &= 3;
    if (n) {
        src0 = (const unsigned char *)src0 - (4 - src_offset);
        do {
            *(unsigned char *)(dst0 = (unsigned char *)dst0 + 1) = *(const unsigned char *)(src0 = (const unsigned char *)src0 + 1);
        } while (--n);
    }
}

void fn_800ED340(void *dst, const void *src, unsigned long n)
{
    unsigned long i;
    const unsigned char *s = (const unsigned char *)src;
    unsigned char *d = (unsigned char *)dst;

    d += n;
    i = (unsigned long)d & 3;
    s += n;
    if (i) {
        n -= i;
        do {
            *--d = *--s;
        } while (--i);
    }
    i = n >> 5;
    if (i) {
        do {
            ((unsigned long *)d)[-1] = ((const unsigned long *)s)[-1];
            ((unsigned long *)d)[-2] = ((const unsigned long *)s)[-2];
            ((unsigned long *)d)[-3] = ((const unsigned long *)s)[-3];
            ((unsigned long *)d)[-4] = ((const unsigned long *)s)[-4];
            ((unsigned long *)d)[-5] = ((const unsigned long *)s)[-5];
            ((unsigned long *)d)[-6] = ((const unsigned long *)s)[-6];
            ((unsigned long *)d)[-7] = ((const unsigned long *)s)[-7];
            *(unsigned long *)(d -= 32) = *(const unsigned long *)(s -= 32);
        } while (--i);
    }
    i = (n >> 2) & 7;
    if (i) {
        do {
            *(unsigned long *)(d -= 4) = *(const unsigned long *)(s -= 4);
        } while (--i);
    }
    n &= 3;
    if (n) {
        do {
            *--d = *--s;
        } while (--n);
    }
}

void fn_800ED3EC(void *dst, const void *src, unsigned long n)
{
    unsigned long i;
    unsigned char *d;
    const unsigned char *s;
    unsigned long *ld;
    const unsigned long *ls;

    s = (const unsigned char *)src - 1;
    d = (unsigned char *)dst - 1;
    if ((i = (-(unsigned long)dst) & 3) != 0) {
        n -= i;
        do {
            *++d = *++s;
        } while (--i);
    }
    ls = (const unsigned long *)(s - 3);
    ld = (unsigned long *)(d - 3);
    i = n >> 5;
    if (i) {
        do {
            ld[1] = ls[1];
            ld[2] = ls[2];
            ld[3] = ls[3];
            ld[4] = ls[4];
            ld[5] = ls[5];
            ld[6] = ls[6];
            ld[7] = ls[7];
            *(ld += 8) = *(ls += 8);
        } while (--i);
    }
    i = (n >> 2) & 7;
    if (i) {
        do {
            *++ld = *++ls;
        } while (--i);
    }
    d = (unsigned char *)ld + 3;
    s = (const unsigned char *)ls + 3;
    n &= 3;
    if (n) {
        do {
            *++d = *++s;
        } while (--n);
    }
}

void __stdio_atexit(void) {

}

s32 fn_800ED4AC(char *s, const char *fmt, ...) {
    va_list args;
    StrCtx ctx;
    s32 n;
    va_start(args, fmt);
    ctx.s = s;
    ctx.max = -1;
    ctx.count = 0;
    n = __pformatter(fn_800ED674, &ctx, fmt, args);
    s[(u32)n < (u32)-1 ? n : -2] = 0;
    return n;
}

s32 fn_800ED580(char *s, const char *fmt, va_list args) {
    StrCtx ctx;
    s32 n;
    ctx.s = s;
    ctx.max = -1;
    ctx.count = 0;
    n = __pformatter(fn_800ED674, &ctx, fmt, args);
    s[(u32)n < (u32)-1 ? n : -2] = 0;
    return n;
}

extern s32 fwide(FileFlags *, s32);
s32 vprintf(const char *fmt, va_list args) {
    FileFlags *f = (FileFlags *)(__files + 0x48);
    if (fwide(f, -1) >= 0) {
        return -1;
    }
    return __pformatter(__FileWrite, f, fmt, args);
}

#pragma peephole off
void fn_800ED674(s32 *q, void *src, u32 n) {
    Buf800ED *p = (Buf800ED *)q;
    u32 len;
    if (p->pos + n <= p->size) {
        len = n;
    } else {
        len = p->size - p->pos;
    }
    memcpy(p->buf + p->pos, src, len);
    p->pos += len;
}
#pragma peephole reset
s32 __FileWrite(s32 file, void *buf, u32 n) {
    if (n == (u32)fwrite(buf, 1, n, (FwFile *)file)) {
        return file;
    }
    return 0;
}

s32 __pformatter(void *WriteProc, void *WriteProcArgP, const char *format_str, va_list argP) {
    extern u16 lbl_801FEF00[3];
    extern char lbl_8017A5A8[];
    extern void *__va_arg(__va_list_struct *ap, unsigned char type);
    extern char *strchr(const char *, int);
    extern unsigned long strlen(const char *);
    extern void *memchr(const void *, int, unsigned long);
    extern s32 wcstombs(s8 *, u16 *, u32);
    extern char *parse_format_800EE9D8(const char *format_string, __va_list_struct *arg, print_format *format);
    extern char *longlong2str_800EE4D4(s64 num, char *buff, print_format *format);
    extern char *long2str_800EE7B4(s32 num, char *buff, print_format *format);
    extern char *float2str(__va_list_struct *arg, char *buff, print_format *format, int unused);
    typedef u32 (*WriteFn)(void *, const char *, u32);
    int chars_written;
    __va_list_struct *arg = argP;
    long long_num;
    void *WriteProcArg = WriteProcArgP;
    long long long_long_num;
    int num_chars;
    char *buff_ptr;
    int total;
    const char *format_ptr;
    const char *curr_format;
    print_format format;
    char buff[512];
    char fill_char = ' ';
    char sp;

    format_ptr = format_str;
    chars_written = 0;
    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            num_chars = strlen(format_ptr);
            chars_written += num_chars;
            if (num_chars && !((WriteFn)WriteProc)(WriteProcArg, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }
        num_chars = curr_format - format_ptr;
        chars_written += num_chars;
        if (num_chars && !((WriteFn)WriteProc)(WriteProcArg, format_ptr, num_chars)) {
            return -1;
        }
        format_ptr = parse_format_800EE9D8(curr_format, arg, &format);

        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == 3) {
                long_num = *(long *)__va_arg(arg, 1);
            } else if (format.argument_options == 4) {
                long_long_num = *(long long *)__va_arg(arg, 2);
            } else {
                long_num = *(long *)__va_arg(arg, 1);
            }
            if (format.argument_options == 2) long_num = (short)long_num;
            if (format.argument_options == 1) long_num = (char)long_num;
            if (format.argument_options == 4) {
                if (!(buff_ptr = longlong2str_800EE4D4(long_long_num, buff + 512, &format))) goto conversion_error;
            } else {
                if (!(buff_ptr = long2str_800EE7B4(long_num, buff + 512, &format))) goto conversion_error;
            }
            num_chars = (buff + 511) - buff_ptr;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == 3) {
                long_num = *(long *)__va_arg(arg, 1);
            } else if (format.argument_options == 4) {
                long_long_num = *(long long *)__va_arg(arg, 2);
            } else {
                long_num = *(long *)__va_arg(arg, 1);
            }
            if (format.argument_options == 2) long_num = (unsigned short)long_num;
            if (format.argument_options == 1) long_num = (unsigned char)long_num;
            if (format.argument_options == 4) {
                if (!(buff_ptr = longlong2str_800EE4D4(long_long_num, buff + 512, &format))) goto conversion_error;
            } else {
                if (!(buff_ptr = long2str_800EE7B4(long_num, buff + 512, &format))) goto conversion_error;
            }
            num_chars = (buff + 511) - buff_ptr;
            break;
        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            if (!(buff_ptr = float2str(arg, buff + 512, &format, 0))) goto conversion_error;
            num_chars = (buff + 511) - buff_ptr;
            break;
        case 's':
            if (format.argument_options == 6) {
                u16 *wcs = *(u16 **)__va_arg(arg, 1);
                if (wcs == 0) wcs = lbl_801FEF00;
                if (wcstombs((s8 *)buff, wcs, 512) < 0) goto conversion_error;
                buff_ptr = buff;
            } else {
                buff_ptr = *(char **)__va_arg(arg, 1);
            }
            if (buff_ptr == 0) buff_ptr = lbl_8017A5A8;
            if (format.alternate_form) {
                num_chars = (u8)*buff_ptr++;
                if (format.pad_char && num_chars > format.precision) {
                    num_chars = format.precision;
                }
            } else if (format.pad_char) {
                char *p;
                num_chars = format.precision;
                p = memchr(buff_ptr, 0, num_chars);
                if (p) num_chars = p - buff_ptr;
            } else {
                num_chars = strlen(buff_ptr);
            }
            break;
        case 'n': {
            void *p = *(void **)__va_arg(arg, 1);
            switch (format.argument_options) {
            case 0:
                *(int *)p = chars_written;
                break;
            case 2:
                *(short *)p = chars_written;
                break;
            case 3:
                *(long *)p = chars_written;
                break;
            case 4:
                *(long long *)p = chars_written;
                break;
            }
            continue;
        }
        case 'c':
            buff_ptr = buff;
            *buff_ptr = (char)*(int *)__va_arg(arg, 1);
            num_chars = 1;
            break;
        case '%':
            buff[0] = '%';
            buff_ptr = buff;
            num_chars = 1;
            break;
        case 0xFF:
        default:
        conversion_error:
            num_chars = strlen(curr_format);
            chars_written += num_chars;
            if (num_chars && !((WriteFn)WriteProc)(WriteProcArg, curr_format, num_chars)) {
                return -1;
            }
            return chars_written;
        }

        total = num_chars;
        if (format.justification_options) {
            fill_char = (format.justification_options == 2) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-') && fill_char == '0') {
                if (!((WriteFn)WriteProc)(WriteProcArg, buff_ptr, 1)) return -1;
                buff_ptr++;
                num_chars--;
            }
            while (total < format.field_width) {
                if (!((WriteFn)WriteProc)(WriteProcArg, &fill_char, 1)) return -1;
                total++;
            }
        }
        if (num_chars && !((WriteFn)WriteProc)(WriteProcArg, buff_ptr, num_chars)) {
            return -1;
        }
        if (!format.justification_options) {
            sp = ' ';
            while (total < format.field_width) {
                if (!((WriteFn)WriteProc)(WriteProcArg, &sp, 1)) return -1;
                total++;
            }
        }
        chars_written += total;
    }
    return chars_written;
}

char *float2str(__va_list_struct *arg, char *buff, print_format *format, int unused) {
    extern void fn_800EE3A0(Fn800EE3A0Dec *d, int digits);
    extern void *__va_arg(__va_list_struct *ap, unsigned char type);
    extern char *fn_800EF0E8(char *dst, const char *src);
    extern char lbl_8017A5A8[];
    f64 num;
    Fn800EE3A0Dec dec;
    struct {
        u8 style;
        s16 digits;
    } form;
    char *p;
    char *q;
    s32 n;
    s32 m;
    s32 i;
    s32 digits;
    s32 sign;

    if (format->argument_options == 5) {
        num = *(f64 *)__va_arg(arg, 3);
    } else {
        num = *(f64 *)__va_arg(arg, 3);
    }
    if (format->precision > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 32;
    fn_800EC888((s16 *)&form, &dec, num);
    q = (char *)dec.sig.text + dec.sig.length;
    while (dec.sig.length > 1 && *--q == '0') {
        --dec.sig.length;
        ++dec.exp;
    }
    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (num < 0.0) {
            p = buff - 5;
            fn_800EF0E8(p, lbl_8017A5A8 + 1);
        } else {
            p = buff - 4;
            fn_800EF0E8(p, lbl_8017A5A8 + 6);
        }
        return p;
    case 'N':
        p = buff - 4;
        fn_800EF0E8(p, lbl_8017A5A8 + 10);
        return p;
    }
    p = buff - 1;
    dec.exp += dec.sig.length - 1;
    *p = 0;
    switch (format->conversion_char) {
    case 'g':
    case 'G':
        if (dec.sig.length > format->precision) {
            fn_800EE3A0(&dec, format->precision);
        }
        if (dec.exp < -4 || format->precision <= dec.exp) {
            if (format->alternate_form) {
                --format->precision;
            } else {
                format->precision = dec.sig.length - 1;
            }
            if (format->conversion_char == 'g') {
                format->conversion_char = 'e';
            } else {
                format->conversion_char = 'E';
            }
            goto e_format;
        }
        if (format->alternate_form) {
            format->precision = format->precision - (dec.exp + 1);
        } else {
            if ((format->precision = dec.sig.length - (dec.exp + 1)) < 0) {
                format->precision = 0;
            }
        }
        goto f_format;
    case 'e':
    case 'E':
    e_format:
        if (dec.sig.length > format->precision + 1) {
            fn_800EE3A0(&dec, format->precision + 1);
        }
        sign = '+';
        n = dec.exp;
        if (0 > n) {
            n = -n;
            sign = '-';
        }
        for (digits = 0; n != 0 || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        *--p = (char)sign;
        *--p = format->conversion_char;
        if (buff - p + format->precision > 509) {
            return 0;
        }
        if (dec.sig.length < format->precision + 1) {
            for (n = format->precision + 2 - dec.sig.length; --n;) {
                *--p = '0';
            }
        }
        q = (char *)dec.sig.text + dec.sig.length;
        for (n = dec.sig.length; --n;) {
            *--p = *--q;
        }
        if (format->precision != 0 || format->alternate_form) {
            *--p = '.';
        }
        *--p = dec.sig.text[0];
        if (dec.sign) {
            *--p = '-';
        } else if (format->sign_class == 1) {
            *--p = '+';
        } else if (format->sign_class == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    f_format:
        if ((m = dec.sig.length - dec.exp - 1) < 0) {
            m = 0;
        }
        if (m > format->precision) {
            fn_800EE3A0(&dec, dec.sig.length - (m - format->precision));
            if ((m = dec.sig.length - dec.exp - 1) < 0) {
                m = 0;
            }
        }
        if ((n = dec.exp + 1) < 0) {
            n = 0;
        }
        if (n + m > 509) {
            return 0;
        }
        q = (char *)dec.sig.text + dec.sig.length;
        for (i = 0; i < format->precision - m; i++) {
            *--p = '0';
        }
        for (i = 0; i < m && i < dec.sig.length; i++) {
            *--p = *--q;
        }
        for (; i < m; i++) {
            *--p = '0';
        }
        if (format->precision != 0 || format->alternate_form) {
            *--p = '.';
        }
        if (n != 0) {
            for (i = 0; i < n - dec.sig.length; i++) {
                *--p = '0';
            }
            for (; i < n; i++) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.sign) {
            *--p = '-';
        } else if (format->sign_class == 1) {
            *--p = '+';
        } else if (format->sign_class == 2) {
            *--p = ' ';
        }
        break;
    }
    return p;
}

void fn_800EE3A0(Fn800EE3A0Dec *d, int digits) {
    char c;
    char *p;
    int carry;
    int t;
    if (digits < 0) {
zero:
        d->sign = 0;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = '0';
        return;
    }
    if (digits >= d->sig.length) {
        return;
    }
    p = (char *)d->sig.text + digits + 1;
    c = *--p - '0';
    if (c == 5) {
        char *e = (char *)d->sig.text + d->sig.length;
        while (--e > p && *e == '0') {
        }
        carry = (e == p) ? (p[-1] & 1) : 1;
    } else {
        carry = c > 5;
    }
    while (digits != 0) {
        t = *(unsigned char *)--p + carry;
        c = t - '0';
        if ((carry = (c > 9)) || c == 0) {
            digits--;
            continue;
        }
        *p = c + '0';
        break;
    }
    if (carry) {
        d->exp++;
        d->sig.length = 1;
        d->sig.text[0] = '1';
        return;
    }
    if (digits != 0) {
        d->sig.length = digits;
        return;
    }
    goto zero;
}

char *longlong2str_800EE4D4(s64 num, char *buff, print_format format) {
    u64 unsigned_num = num;
    u64 base;
    char *p;
    s32 n;
    s32 digits;
    s32 minus;

    minus = 0;
    p = buff;
    *--p = 0;
    digits = 0;
    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }
    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_class = 0;
        break;
    case 'u':
        base = 10;
        format.sign_class = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_class = 0;
        break;
    }
    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10) {
            n += '0';
        } else if (format.conversion_char == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);
    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }
    if (format.justification_options == 2) {
        format.precision = format.field_width;
        if (minus || format.sign_class) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }
    if (buff - p + format.precision > 509) {
        return 0;
    }
    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }
    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }
    if (minus) {
        *--p = '-';
    } else if (format.sign_class == 1) {
        *--p = '+';
    } else if (format.sign_class == 2) {
        *--p = ' ';
    }
    return p;
}

char *long2str_800EE7B4(s32 num, char *buff, print_format format) {
    u32 unsigned_num = num;
    u32 base;
    char *p;
    s32 n;
    s32 digits;
    s32 minus;

    minus = 0;
    p = buff;
    *--p = 0;
    digits = 0;
    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }
    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_class = 0;
        break;
    case 'u':
        base = 10;
        format.sign_class = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_class = 0;
        break;
    }
    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10) {
            n += '0';
        } else if (format.conversion_char == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);
    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }
    if (format.justification_options == 2) {
        format.precision = format.field_width;
        if (minus || format.sign_class) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }
    if (buff - p + format.precision > 509) {
        return 0;
    }
    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }
    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }
    if (minus) {
        *--p = '-';
    } else if (format.sign_class == 1) {
        *--p = '+';
    } else if (format.sign_class == 2) {
        *--p = ' ';
    }
    return p;
}

extern u8 lbl_8017A3A8[];
extern void *__va_arg(__va_list_struct *ap, unsigned char type);
char *parse_format_800EE9D8(const char *format_string, __va_list_struct *arg, print_format *format) {
    const char *s = format_string;
    print_format f;
    int c;
    int flag_found;

    f.justification_options = 1;
    f.sign_class = 0;
    f.pad_char = 0;
    f.alternate_form = 0;
    f.argument_options = 0;
    f.field_width = 0;
    f.precision = 0;

    if ((c = *++s) == '%') {
        f.conversion_char = c;
        *format = f;
        return (char *)(s + 1);
    }

    for (;;) {
        flag_found = 1;
        switch (c) {
        case '-': f.justification_options = 0; break;
        case '+': f.sign_class = 1; break;
        case ' ':
            if (f.sign_class != 1) f.sign_class = 2;
            break;
        case '#': f.alternate_form = 1; break;
        case '0':
            if (f.justification_options != 0) f.justification_options = 2;
            break;
        default: flag_found = 0; break;
        }
        if (!flag_found) break;
        c = *++s;
    }

    if (c == '*') {
        if ((f.field_width = *(s32 *)__va_arg(arg, 1)) < 0) {
            f.justification_options = 0;
            f.field_width = -f.field_width;
        }
        c = *++s;
    } else {
        while (lbl_8017A3A8[(u8)c] & 0x10) {
            f.field_width = f.field_width * 10 + (c - '0');
            c = *++s;
        }
    }

    if (f.field_width > 509) {
        f.conversion_char = 0xFF;
        *format = f;
        return (char *)(s + 1);
    }

    if (c == '.') {
        f.pad_char = 1;
        c = *++s;
        if (c == '*') {
            if ((f.precision = *(s32 *)__va_arg(arg, 1)) < 0) f.pad_char = 0;
            c = *++s;
        } else {
            while (lbl_8017A3A8[(u8)c] & 0x10) {
                f.precision = f.precision * 10 + (c - '0');
                c = *++s;
            }
        }
    }

    flag_found = 1;
    switch (c) {
    case 'h':
        f.argument_options = 2;
        if (s[1] == 'h') {
            f.argument_options = 1;
            c = *++s;
        }
        break;
    case 'l':
        f.argument_options = 3;
        if (s[1] == 'l') {
            f.argument_options = 4;
            c = *++s;
        }
        break;
    case 'L':
        f.argument_options = 5;
        break;
    default:
        flag_found = 0;
        break;
    }
    if (flag_found) c = *++s;

    f.conversion_char = c;

    switch (c) {
    case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
        if (f.argument_options == 5) { f.conversion_char = 0xFF; break; }
        if (!f.pad_char) f.precision = 1;
        else if (f.justification_options == 2) f.justification_options = 1;
        break;
    case 'e': case 'f':
        if (f.argument_options == 2 || f.argument_options == 4) { f.conversion_char = 0xFF; break; }
        if (!f.pad_char) f.precision = 6;
        break;
    case 'G':
        if (f.precision == 0) f.precision = 1;
    case 'E':
        if (f.argument_options == 2 || f.argument_options == 4 || f.argument_options == 1) { f.conversion_char = 0xFF; break; }
        if (!f.pad_char) f.precision = 6;
        break;
    case 'p':
        f.conversion_char = 'x';
        f.alternate_form = 1;
        f.argument_options = 3;
        f.precision = 8;
        break;
    case 'c':
        if (f.argument_options == 3) { f.argument_options = 6; break; }
        if (f.pad_char || f.argument_options != 0) f.conversion_char = 0xFF;
        break;
    case 's':
        if (f.argument_options == 3) { f.argument_options = 6; break; }
        if (f.argument_options != 0) f.conversion_char = 0xFF;
        break;
    case 'n':
        if (f.argument_options == 5) f.conversion_char = 0xFF;
        break;
    default:
        f.conversion_char = 0xFF;
        break;
    }
    *format = f;
    return (char *)(s + 1);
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

char *fn_800EEEDC(const char *s, int c) {
    const u8 *p = (const u8 *)s - 1;
    const u8 ch = c;
    const u8 *last = 0;
    u32 v;
    while ((v = *++p) != 0) {
        if (v == ch) {
            last = p;
        }
    }
    if (last != 0) {
        return (char *)last;
    }
    if (ch != 0) {
        return 0;
    }
    return (char *)p;
}

char *strchr(const char *s, int c) {
    const u8 *p = (const u8 *)s - 1;
    const u8 ch = c;
    u32 v;
    while ((v = *++p) != 0) {
        if (v == ch) {
            return (char *)p;
        }
    }
    if (ch != 0) {
        return 0;
    }
    return (char *)p;
}

s32 fn_800EEF54(const unsigned char *p1, const unsigned char *p2) {
    unsigned long c1, c2, n;
    const unsigned long *w1, *w2;
    unsigned long v1, v2;

    c1 = *p1;
    c2 = *p2;
    if (c1 - c2) {
        return c1 - c2;
    }
    if (((unsigned long)p2 & 3) == ((unsigned long)p1 & 3)) {
        if ((unsigned long)p1 & 3) {
            if (!c1) {
                return 0;
            }
            for (n = 3 - ((unsigned long)p1 & 3); n; n--) {
                c1 = *++p1;
                c2 = *++p2;
                if (c1 - c2) {
                    return c1 - c2;
                }
                if (!c1) {
                    return 0;
                }
            }
            ++p1;
            ++p2;
        }
        w1 = (const unsigned long *)p1;
        w2 = (const unsigned long *)p2;
        v1 = *w1;
        v2 = *w2;
        if (!((v1 + lbl_801FEF14) & lbl_801FEF10)) {
            goto mid;
            for (;;) {
                v1 = *++w1;
                v2 = *++w2;
                if ((v1 + lbl_801FEF14) & lbl_801FEF10) {
                    break;
                }
mid:
                if (v1 != v2) {
                    return v1 > v2 ? 1 : -1;
                }
            }
        }
        p1 = (const unsigned char *)w1;
        p2 = (const unsigned char *)w2;
        c1 = *p1;
        c2 = *p2;
        if (c1 - c2) {
            return c1 - c2;
        }
    }
    if (!c1) {
        return 0;
    }
    do {
        c1 = *++p1;
        c2 = *++p2;
        if (c1 - c2) {
            return c1 - c2;
        }
    } while (c1);
    return 0;
}

typedef unsigned int size_t;

char* fn_800EF078(char* dst, const char* src) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;
    while (*++d) {}
    d--;
    while ((*++d = *++s)) {}
    return dst;
}

char* fn_800EF0A4(char* dst, const char* src, size_t n) {
    const unsigned char* s = (const unsigned char*)src - 1;
    unsigned char* d = (unsigned char*)dst - 1;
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
    unsigned long mask, lw, w, t;
    if (((unsigned long)d & 3) != ((unsigned long)s & 3)) {
        goto bytes;
    }
    if ((unsigned long)s & 3) {
        if (!(*d = *s)) return dst;
        {
            unsigned long n = 3 - ((unsigned long)s & 3);
            for (; n; n--) {
                if (!(*++d = *++s)) return dst;
            }
        }
        d++;
        s++;
    }
    t = *(unsigned long*)s;
    lw = lbl_801FEF14;
    mask = lbl_801FEF10;
    w = t;
    if (!((t + lw) & mask)) {
        unsigned long* wd = (unsigned long*)d - 1;
        unsigned long* ws = (unsigned long*)s;
        do {
            *++wd = w;
            w = *++ws;
            t = w + lw;
        } while (!(t & mask));
        d = (unsigned char*)(wd + 1);
        s = (unsigned char*)ws;
    }
bytes:
    if (!(*d = *s)) return dst;
    do {
    } while ((*++d = *++s));
    return dst;
}

size_t strlen(const char* str) {
    size_t len = -1;
    const unsigned char* s = (const unsigned char*)str - 1;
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

extern f64 lbl_8017A5B8[];
extern s32 lbl_801FF908;
f64 fn_800F06AC(f64 x);
f64 fn_800EF3C4(f64 x, f64 y) {
    extern f64 fn_800EF3BC(f64);
    extern f64 fn_800EFBDC(f64);
    extern f32 lbl_8019E5B8[];
    f64 *tbl = lbl_8017A5B8;
    f64 z, ax, z_h, z_l, p_h, p_l;
    f64 y1, t1, t2, r, s, t, u, v, w, sgn;
    s32 j, k, yisint, n, neg;
    s32 hx, hy, ix, iy;
    u32 lx, ly;

    hx = __HI(x);
    lx = __LO(x);
    hy = __HI(y);
    ly = __LO(y);
    ix = hx & 0x7FFFFFFF;
    iy = hy & 0x7FFFFFFF;

    if ((iy | ly) == 0) {
        return 1.0;
    }
    if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 || (iy == 0x7FF00000 && ly != 0)) {
        return x + y;
    }

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3FF00000) {
            k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) {
                    yisint = 2 - (j & 1);
                }
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7FF00000) {
            if (((ix - 0x3FF00000) | lx) == 0) {
                return y - y;
            } else if (ix >= 0x3FF00000) {
                return (hy >= 0) ? y : 0.0;
            } else {
                return (hy < 0) ? -y : 0.0;
            }
        }
        if (iy == 0x3FF00000) {
            if (hy < 0) {
                return 1.0 / x;
            }
            return x;
        }
        if (hy == 0x40000000) {
            return x * x;
        }
        if (hy == 0x3FE00000) {
            if (hx >= 0) {
                return fn_800F06AC(x);
            }
        }
    }

    ax = fn_800EF3BC(x);
    if (lx == 0) {
        if (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000) {
            z = ax;
            if (hy < 0) {
                z = 1.0 / z;
            }
            if (hx < 0) {
                if (((ix - 0x3FF00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                } else if (yisint == 1) {
                    z = -z;
                }
            }
            return z;
        }
    }

    neg = (hx >> 31) + 1;
    if ((neg | yisint) == 0) {
        lbl_801FF908 = 33;
        return lbl_8019E5B8[0];
    }

    if (iy > 0x41E00000) {
        if (iy > 0x43F00000) {
            if (ix <= 0x3FEFFFFF) {
                return (hy < 0) ? 1.0e300 : 0.0;
            }
            if (ix >= 0x3FF00000) {
                return (hy > 0) ? 1.0e300 : 0.0;
            }
        }
        if (ix < 0x3FEFFFFF) {
            return (hy < 0) ? 1.0e300 : 0.0;
        }
        if (ix > 0x3FF00000) {
            return (hy > 0) ? 1.0e300 : 0.0;
        }
        t = x - 1.0;
        w = (t * t) * (0.5 - t * (0.3333333333333333333333 - t * 0.25));
        u = 1.44269502162933349609e+00 * t;
        v = t * 1.92596299112661746887e-08 - w * 1.44269504088896338700e+00;
        t1 = u + v;
        __LO(t1) = 0;
        t2 = v - (t1 - u);
    } else {
        f64 s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00100000) {
            ax *= 9007199254740992.0;
            n -= 53;
            ix = __HI(ax);
        }
        n += ((ix) >> 20) - 0x3FF;
        j = ix & 0x000FFFFF;
        ix = j | 0x3FF00000;
        if (j <= 0x3988E) {
            k = 0;
        } else if (j < 0xBB67A) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        __HI(ax) = ix;

        u = ax - tbl[k];
        v = 1.0 / (ax + tbl[k]);
        s = u * v;
        s_h = s;
        __LO(s_h) = 0;
        t_h = 0.0;
        __HI(t_h) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
        t_l = ax - (t_h - tbl[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (5.99999999999994648725e-01 + s2 * (4.28571428578550184252e-01 + s2 * (3.33333329818377432918e-01 + s2 * (2.72728123808534006489e-01 + s2 * (2.30660745775561754067e-01 + s2 * 2.06975017800338417784e-01)))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        t_h = 3.0 + s2 + r;
        __LO(t_h) = 0;
        t_l = r - ((t_h - 3.0) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        __LO(p_h) = 0;
        p_l = v - (p_h - u);
        z_h = 9.61796700954437255859e-01 * p_h;
        z_l = tbl[4 + k] + (-7.02846165095275826516e-09 * p_h + p_l * 9.61796693925975554329e-01);
        t = (f64)n;
        t1 = (((z_h + z_l) + tbl[2 + k]) + t);
        __LO(t1) = 0;
        t2 = z_l - (((t1 - t) - tbl[2 + k]) - z_h);
    }

    sgn = 1.0;
    if ((neg | (yisint - 1)) == 0) {
        sgn = -1.0;
    }

    y1 = y;
    __LO(y1) = 0;
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    {
    s32 zh, zl, m, e;
    zh = __HI(z);
    zl = __LO(z);
    if (zh >= 0x40900000) {
        if (((zh - 0x40900000) | zl) != 0) {
            return sgn * 1.0e300 * 1.0e300;
        }
        if (p_l + 8.0085662595372944372e-17 > z - p_h) {
            return sgn * 1.0e300 * 1.0e300;
        }
    } else if ((zh & 0x7FFFFFFF) >= 0x4090CC00) {
        if (((zh - 0xC090CC00) | zl) != 0) {
            return sgn * 1.0e-300 * 1.0e-300;
        }
        if (p_l <= z - p_h) {
            return sgn * 1.0e-300 * 1.0e-300;
        }
    }

    m = zh & 0x7FFFFFFF;
    e = (m >> 20) - 0x3FF;
    n = 0;
    if (m > 0x3FE00000) {
        n = zh + (0x00100000 >> (e + 1));
        e = ((n & 0x7FFFFFFF) >> 20) - 0x3FF;
        t = 0.0;
        __HI(t) = n & ~(0x000FFFFF >> e);
        n = ((n & 0x000FFFFF) | 0x00100000) >> (20 - e);
        if (zh < 0) {
            n = -n;
        }
        p_h -= t;
    }
    }
    t = p_l + p_h;
    __LO(t) = 0;
    u = t * 6.93147182464599609375e-01;
    v = (p_l - (t - p_h)) * 6.93147180559945286227e-01 + t * -1.90465429995776804525e-09;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (1.66666666666666019037e-01 + t * (-2.77777777770155933842e-03 + t * (6.61375632143793436117e-05 + t * (-1.65339022054652515390e-06 + t * 4.13813679705723846039e-08))));
    r = (z * t1) / (t1 - 2.0) - (w + z * w);
    z = 1.0 - (r - z);
    j = __HI(z);
    j += (n << 20);
    if ((j >> 20) <= 0) {
        z = fn_800EFBDC(z);
    } else {
        __HI(z) += (n << 20);
    }
    return sgn * z;
}

void fn_800EFBDC(void) {
    M2C_UNK fn_800EFD44();
    fn_800EFD44();
}

#pragma dont_inline on
s32 fn_800EFBFC(f64 x) {
    s32 hx = __HI(x);
    switch (hx & 0x7FF00000) {
    case 0x7FF00000:
        if ((hx & 0xFFFFF) || __LO(x) != 0) {
            return 1;
        }
        return 2;
    case 0:
        if ((hx & 0xFFFFF) || __LO(x) != 0) {
            return 5;
        }
        return 3;
    default:
        return 4;
    }
}

f64 fn_800EFC7C(f64 x, f64 y) {
    __HI(x) = (__HI(x) & 0x7FFFFFFF) | (__HI(y) & 0x80000000);
    return x;
}

f64 fn_800EFCA8(f64 x, s32 *eptr) {
    s32 hx, ix, lx, t;
    hx = __HI(x);
    lx = __LO(x);
    ix = 0x7FFFFFFF & hx;
    t = ix;
    *eptr = 0;
    if (t >= 0x7FF00000 || ((ix | lx) == 0)) {
        return x;
    }
    if (ix < 0x00100000) {
        x *= 18014398509481984.0;
        hx = __HI(x);
        ix = hx & 0x7FFFFFFF;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx = (hx & 0x800FFFFF) | 0x3FE00000;
    __HI(x) = hx;
    return x;
}

f64 fn_800EFD44(f64 x, s32 n) {
    s32 k, hx, ix, lx;
    if (fn_800EFBFC(x) <= 2 || x == 0.0) {
        return x;
    }
    hx = __HI(x);
    lx = __LO(x);
    ix = (hx & 0x7FF00000) >> 20;
    k = ix;
    if (ix == 0) {
        if ((lx | (hx & 0x7FFFFFFF)) == 0) {
            return x;
        }
        x *= 18014398509481984.0;
        hx = __HI(x);
        k = ((hx & 0x7FF00000) >> 20) - 54;
        if (n < -50000) {
            return 1.0e-300 * x;
        }
    }
    if (k == 0x7FF) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7FE) {
        return 1.0e300 * fn_800EFC7C(1.0e300, x);
    }
    if (k > 0) {
        __HI(x) = (hx & 0x800FFFFF) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return 1.0e300 * fn_800EFC7C(1.0e300, x);
        }
        return 1.0e-300 * fn_800EFC7C(1.0e-300, x);
    }
    k += 54;
    __HI(x) = (hx & 0x800FFFFF) | (k << 20);
    return 5.55111512312578270212e-17 * x;
}

void fn_800EFEBC(void) {
    M2C_UNK fn_800EF3C4();
    fn_800EF3C4();
}

f32 fn_800EFEDC(f32 x) {
    return __fabsf(x);
}

extern f32 lbl_8017A5E8[];
extern f32 lbl_80201700;
extern f32 lbl_80201704;
extern f32 lbl_80201708;
f32 fn_800EFEE4(f32 x) {
    extern f32 lbl_8020170C;
    f32 *tbl = lbl_8017A5E8;
    s32 idx = -1;
    s32 inv = 0;
    s32 bits = *(s32 *)&x;
    s32 sign;
    f32 r;
    f32 *t;
    *(s32 *)&x = bits & 0x7FFFFFFF;
    sign = bits & 0x80000000;
    if (x >= lbl_80201700) {
        inv = 1;
        r = lbl_80201704 / x;
    } else if (lbl_80201708 < x) {
        s32 b = *(s32 *)&x;
        f32 c, a;
        idx = 0;
        switch (b & 0x7F800000) {
        case 0x3F000000:
            if (b >= 0x3F08D5B9) {
                idx = 1;
            }
            if (b >= 0x3F521801) {
                idx++;
            }
            break;
        case 0x3F800000:
            idx = 2;
            if (b >= 0x3F9BF7EC) {
                idx = 3;
            }
            if (b >= 0x3FEF789E) {
                idx++;
            }
            break;
        case 0x40000000:
            idx = 4;
            break;
        }
        t = tbl + idx;
        c = t[39];
        a = t[33];
        r = lbl_80201704 / (a + (x + c));
        r = (a - r * t[7]) + (c - r * t[13]);
    } else {
        r = x;
    }
    {
        f32 z = r * r;
        r = r + r * z * (z * (z * (z * (z * (z * tbl[6] + tbl[5]) + tbl[4]) + tbl[3]) + tbl[2]) + tbl[1]);
    }
    r += tbl[idx + 27];
    r += tbl[idx + 20];
    if (inv) {
        r -= lbl_8020170C;
        if (sign != 0) {
            return r;
        }
        return -r;
    }
    *(s32 *)&r = *(s32 *)&r | sign;
    return r;
}

void fn_800F00D8(f32 x) {
    fn_800F0114(x * fn_800F0134(1.0f - x * x));
}

f32 fn_800F0114(f32 x) {
    M2C_UNK fn_800EFEE4();
    fn_800EFEE4();
}

f32 fn_800F0134(f32 x) {
    extern f32 lbl_8019E5B8[];
    extern f32 lbl_8019E5BC[];
    f32 zero = 0.0f;
    if (x > zero) {
        f32 y = __frsqrte(x);
        y = 0.5f * y * -(x * (y * y) - 3.0f);
        y = 0.5f * y * -(x * (y * y) - 3.0f);
        return 0.5f * y * -(x * (y * y) - 3.0f);
    }
    if (x != zero) {
        return lbl_8019E5B8[0];
    }
    return lbl_8019E5BC[0];
}
#pragma dont_inline on
f32 fn_800F01A4(f32 x) {
    return 1.5707964f - fn_800F0114(x * fn_800F0134(1.0f - x * x));
}
#pragma dont_inline reset
f32 fn_800EFEE4(f32);
extern f32 lbl_8020170C;
extern f32 lbl_80201710;
extern f32 lbl_8020171C;
f32 fn_800F01E8(f32 y, f32 x) {
    s32 sx = *(s32 *)&x & 0x80000000;
    s32 sy = *(s32 *)&y & 0x80000000;
    if (sx == sy) {
        if (sx != 0) {
            return fn_800EFEE4(y / x) - lbl_8020171C;
        }
        if (x != lbl_80201710) {
            return fn_800EFEE4(y / x);
        }
        return lbl_8020170C;
    }
    if (x < lbl_80201710) {
        return lbl_8020171C + fn_800EFEE4(y / x);
    }
    if (x != lbl_80201710) {
        return fn_800EFEE4(y / x);
    }
    *(s32 *)&y = sy + 0x3FC90FDB;
    return y;
}

f32 fn_800F02C0(f32 x) {
    f32 d = fn_800F0304();
    return fn_800F0324(x) / d;
}

f32 fn_800F0304(void) {
    f32 fn_800F0344();
    return fn_800F0344();
}

f32 fn_800F0324(f32 x) {
    f32 fn_800F04D8();
    return fn_800F04D8();
}

extern f32 lbl_8019E5C0[4];
extern f32 lbl_8017AD80[];
extern f32 lbl_8017ADA0[];
extern f32 lbl_80201720;
extern f32 lbl_80201724;
extern f32 lbl_80201728;
f32 fn_800F0344(f32 x) {
    s32 n;
    s32 q;
    f32 r, r2, t;
    f32 *c = lbl_8019E5C0;
    t = lbl_80201720 * x;
    if (*(s32 *)&x & 0x80000000) {
        n = (s32)(t - lbl_80201724);
    } else {
        n = (s32)(lbl_80201724 + t);
    }
    q = n & 3;
    r = c[3] * x + (c[2] * x + (c[1] * x + (c[0] * x + (x - (f32)(n * 2)))));
    if (fn_800EFEDC(r) < lbl_80201728) {
        return lbl_8017AD80[(q << 1) + 1] - r * lbl_8017AD80[q << 1];
    }
    r2 = r * r;
    if (q & 1) {
        return r * -((r2 * (r2 * (r2 * (lbl_8017ADA0[1] * r2 + lbl_8017ADA0[3]) + lbl_8017ADA0[5]) + lbl_8017ADA0[7]) + lbl_8017ADA0[9])) * lbl_8017AD80[q << 1];
    }
    return (r2 * (r2 * (r2 * (lbl_8017ADA0[0] * r2 + lbl_8017ADA0[2]) + lbl_8017ADA0[4]) + lbl_8017ADA0[6]) + lbl_8017ADA0[8]) * lbl_8017AD80[(q << 1) + 1];
}

f32 fn_800F04D8(f32 x) {
    s32 n;
    s32 q;
    f32 r, r2, t;
    f32 *c = lbl_8019E5C0;
    t = lbl_80201720 * x;
    if (*(s32 *)&x & 0x80000000) {
        n = (s32)(t - lbl_80201724);
    } else {
        n = (s32)(lbl_80201724 + t);
    }
    q = n & 3;
    r = c[3] * x + (c[2] * x + (c[1] * x + (c[0] * x + (x - (f32)(n * 2)))));
    if (fn_800EFEDC(r) < lbl_80201728) {
        return lbl_8017ADA0[9] * (r * lbl_8017AD80[q * 2 + 1]) + lbl_8017AD80[q * 2];
    }
    r2 = r * r;
    if (q & 1) {
        return (r2 * (r2 * (r2 * (lbl_8017ADA0[0] * r2 + lbl_8017ADA0[2]) + lbl_8017ADA0[4]) + lbl_8017ADA0[6]) + lbl_8017ADA0[8]) * lbl_8017AD80[q << 1];
    }
    return r * (r2 * (r2 * (r2 * (lbl_8017ADA0[1] * r2 + lbl_8017ADA0[3]) + lbl_8017ADA0[5]) + lbl_8017ADA0[7]) + lbl_8017ADA0[9]) * lbl_8017AD80[(q << 1) + 1];
}
