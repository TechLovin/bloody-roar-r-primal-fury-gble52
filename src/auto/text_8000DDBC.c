/* 0x8000B108-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
typedef struct { u8 r, g, b, a; } Col8B380;
extern void *memcpy(void *, const void *, u32);

#define LZ_GETBIT(bit) \
    do { \
        if (mask == 0x8000) { \
            mask = (*src++ << 8) | 0x80; \
        } \
        bit = mask & 0x8000; \
        mask <<= 1; \
    } while (0)

static inline s32 *pool_get(s32 **fl) {
    s32 *n = *fl;
    s32 *r;
    if (n == 0) {
        r = 0;
    } else {
        r = n + 1;
        *fl = (s32 *)*n;
    }
    return r;
}

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

typedef struct { u8 pad[0x34]; u32 length; u8 pad2[4]; } FileInfoTmp;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s32 *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Unk801AA3A8;
extern Unk801AA3A8 lbl_801AA3A8;
extern s32 lbl_801FF4A4;
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern void *fn_8000B380(void);
typedef struct PNode { u32 *item; void *unk4; struct PNode *next; } PNode;
typedef struct PHead2 { u32 a[3]; u32 unkC; u32 b[2]; PNode *unk18; } PHead2;
extern void strcpy(void *, u32 *);
typedef struct { char pad0[0x14]; u32 f14; char pad18[8]; } E20;
typedef struct { s32 f0; s32 f4; E20 *f8; } E4;
typedef struct { s32 f0; E4 *f4; char pad8[0x80]; } E88;
typedef struct { u8 pad0[0x14]; u32 f14; u32 f18; u32 f1c; } E5AC;
extern s32 strlen(const char *);
extern s32 lbl_801FF4C0;
extern E88 *lbl_801FF4C8;
extern E88 *lbl_801FF4CC;
extern char lbl_801A8760[];
extern int fn_80007870();
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern void __assert(void *, int, void *);
extern u8 *lbl_801FF340;
extern s16 lbl_801AA188[];
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_800077F8();
int fn_80007870();
void *fn_8000790C(char *heap, s32 size);
void fn_80007A84(void *arg0);
s32 fn_80007B18(void *arg0);
s32 fn_80007B64(s32 arg0);
s32 fn_80007DA8(void *arg0, s32 arg1);
s32 fn_80007DC4(s32 arg0, s32 arg1);
int fn_8000865C(void);
s32 fn_80008924(const char *fmt, ...);
void fn_80009DF8(void);
void fn_8000A224(void);
extern void hsdDumpClassStat(int, int, int);
extern void fn_80153EC8(void *, void *);
extern void fn_80153EF8(void);
extern void fn_80153F2C(void);
extern void fn_80153F68(void);
extern void fn_80153F94(void);
extern void HSD_ObjDumpStat(void);
extern void fn_8000B7A4(void);
extern void fn_8000D268(s32);
extern void fn_8000E3CC(s32);
extern char lbl_8017B8B8[];
extern char lbl_801FC2E0[];
extern char lbl_801FD8B8;

void fn_8000DDBC(s32 n) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32);
    s32 i;
    if (n == 0) {
        lbl_801FF4C0 = 0;
        lbl_801FF4C4 = 0;
        lbl_801FF4C8 = 0;
        return;
    }
    lbl_801FF4C0 = n;
    lbl_801FF4C4 = 0;
    lbl_801FF4C8 = fn_80007870(lbl_801A8760, lbl_801FF4C0 * sizeof(E88));
    for (i = 0; i < lbl_801FF4C0; i++) {
        lbl_801FF4C8[i].f0 = 0;
        lbl_801FF4C8[i].f4 = NULL;
        lbl_801FF4C8[i].pad8[0] = 0;
    }
}

s32 fn_8000DE60(void *arg0, s32 flags) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    char buf[0x100];
    char *dot;
    s32 *blk;
    char *dst;
    s32 len;
    s32 off;
    s32 i;
    s32 s;

    strcpy(buf, (u32 *)arg0);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    strcat(buf, &lbl_801FD8C0);
    if (lbl_801FF4C4 + 1 > lbl_801FF4C0) {
        *(s32 *)1 = 0;
    }
    switch (flags & 0xF) {
    case 0:
        blk = (s32 *)fn_8000BD58((s32)buf);
        break;
    case 1:
        blk = (s32 *)fn_8000BB98((s32)buf);
        break;
    case 2:
        blk = (s32 *)fn_8000D958((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 3:
        blk = (s32 *)fn_8000D82C((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 4:
        blk = (s32 *)fn_8000D8C0((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (blk == 0) {
        return 0;
    }
    blk[2] += (s32)blk;
    i = 0;
    off = 0;
    while (i < blk[1]) {
        s32 p = blk[2] + off;
        i++;
        off += 0x20;
        *(s32 *)(p + 0x14) += (s32)blk;
    }
    s = (s32)arg0;
    lbl_801FF4C8[lbl_801FF4C4].f0 = flags;
    lbl_801FF4C8[lbl_801FF4C4].f4 = (E4 *)blk;
    dst = lbl_801FF4C8[lbl_801FF4C4].pad8;
    len = strlen((char *)s);
    if (len > 0x7F) {
        s = len + s;
        s -= 0x7F;
    }
    strcpy(dst, (u32 *)s);
    lbl_801FF4C4 += 1;
    return lbl_801FF4C4;
}

/* Archive names keep only the last 127 characters of a path. */
static inline void copyArchiveName(char *dst, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 0x7F) {
        name = len + name;
        name -= 0x7F;
    }
    strcpy(dst, (u32 *)name);
}

s32 fn_8000E06C(void *arg0, s32 flags) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    extern s32 fn_8000BA58(s32, s32, s32, s32);
    char buf[0x100];
    s32 *blk;
    s32 *mem;
    s32 size;
    char *dot;

    strcpy(buf, (u32 *)arg0);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    strcat(buf, &lbl_801FD8C0);
    if (lbl_801FF4C4 + 1 > lbl_801FF4C0) {
        *(s32 *)1 = 0;
    }
    if ((s32)fn_8000C010((int)arg0) == 0) {
        return 0;
    }
    blk = (s32 *)fn_80007870(lbl_801A8760, 0x20);
    fn_8000BA58((s32)buf, (s32)blk, 0, 0x20);
    size = (blk[1] * 0x20 + 0x2F) & ~0x1F;
    fn_800077F8(lbl_801A8760, (s32)blk);
    switch (flags & 0xF) {
    case 0:
        mem = (s32 *)fn_8000C13C(size);
        break;
    case 1:
        mem = (s32 *)fn_80007870(lbl_801A8760, size);
        break;
    case 4:
        mem = (s32 *)fn_8000790C(lbl_801A8760, size);
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (!mem) {
        *(s32 *)1 = 0;
    }
    fn_8000BA58((s32)buf, (s32)mem, 0, size);
    mem[2] += (s32)mem;
    lbl_801FF4C8[lbl_801FF4C4].f0 = flags | 0x100;
    lbl_801FF4C8[lbl_801FF4C4].f4 = (E4 *)mem;
    copyArchiveName(lbl_801FF4C8[lbl_801FF4C4].pad8, (s32)arg0);
    lbl_801FF4C4 += 1;
    return lbl_801FF4C4;
}

s32 fn_8000E25C(s32 arg0) {
    if (lbl_801FF4C8[arg0].f4 != NULL) {
        switch (lbl_801FF4C8[arg0].f0 & 0xF) {
        case 0:
            fn_8000C17C(lbl_801FF4C8[arg0].f4);
            break;
        case 1:
            fn_800077F8(lbl_801A8760, lbl_801FF4C8[arg0].f4);
            break;
        case 2:
            fn_8000C17C(lbl_801FF4C8[arg0].f4);
            break;
        case 3:
            fn_800077F8(lbl_801A8760, lbl_801FF4C8[arg0].f4);
            break;
        case 4:
            fn_800077F8(lbl_801A8760, lbl_801FF4C8[arg0].f4);
            break;
        }
    }
    lbl_801FF4C8[arg0].f4 = NULL;
    lbl_801FF4C8[arg0].f0 = 0;
    lbl_801FF4C8[arg0].pad8[0] = 0;
    return 0;
}

s32 fn_8000E338(s32 arg0) {
    extern s32 lbl_801FF4C4;
    s32 i;
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 < 0) {
        for (i = 0; i < lbl_801FF4C0; i++) {
            fn_8000E25C(i);
        }
        lbl_801FF4C4 = 0;
        return 0;
    }
    if (lbl_801FF4C4 <= 0) {
        *(s32 *)1 = 0;
    }
    lbl_801FF4C4 = lbl_801FF4C4 - 1;
    fn_8000E25C(arg0 - 1);
    return 0;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define FILE_REPORT (void)
/* Same, but defined empty: the parenthesised argument stays behind as an expression statement.
   Inferred from the register allocation of fn_8000E3CC; the original argument is unknown. */
#define ARCHIVE_REPORT

void fn_8000E3CC(s32 arg0) {
    s32 i;
    s32 j;
    E4 *q;

    if (arg0 == 0) {
        return;
    }
    for (i = 0; i < lbl_801FF4C0; i++) {
        ARCHIVE_REPORT(lbl_801FF4C8[i]);
        q = lbl_801FF4C8[i].f4;
        if (q != NULL) {
            for (j = 0; j < q->f4; j++) {
                FILE_REPORT(q->f8[j].f14);
            }
        }
    }
}

/* Entry names keep only the last 15 characters of a path. */
static inline s32 compareEntryName(E20 *e, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 15) {
        name = len + name;
        name -= 15;
    }
    return strcmp((s32)e, name);
}

u32 fn_8000E46C(arg0)
const char *arg0;
{
    E88 *g;
    E4 *p;
    s32 i;
    s32 j;
    E20 *e;
    for (i = 0; i < lbl_801FF4C0; i++) {
        g = &lbl_801FF4C8[i];
        lbl_801FF4CC = g;
        p = g->f4;
        if (p != NULL) {
            for (j = 0; j < p->f4; j++) {
                e = &p->f8[j];
                if (compareEntryName(e, (s32)arg0) == 0 && e->f14 != 0) {
                    return (u32)e;
                }
            }
        }
    }
    return 0;
}

s32 fn_8000E53C(void) {
    u32 fn_8000E46C();
    if (fn_8000E46C() == 0U) {
        return 1;
    }
    return 0;
}

u32 fn_8000E570(void) {
    u8 *r = (u8 *)fn_8000E46C();
    if (r == NULL) {
        return 0;
    }
    return (*(u32 *)(r + 0x1C) + 0x1F) & ~0x1F;
}

u32 fn_8000E5AC(const char *name, void *dst) {
    extern char lbl_801A8760[];
    extern s32 fn_8000C13C();
    extern void fn_8000C17C();
    extern s32 fn_8000790C();
    extern void fn_800077F8();
    extern void fn_8000BA58();
    extern u32 fn_8000E704();
    extern void DCFlushRange(void *, u32);
    E5AC *e = (E5AC *)fn_8000E46C(name);
    s32 heap;
    s32 buf;
    u32 n;
    if (e == NULL) {
        return 0;
    }
    if (lbl_801FF4CC->f0 & 0x100) {
        heap = 0;
        buf = fn_8000C13C((e->f18 + 0x3F) & ~0x1F);
        if (buf == 0) {
            heap = 1;
            buf = fn_8000790C(lbl_801A8760, (e->f18 + 0x3F) & ~0x1F);
            if (buf == 0) {
                *(s32 *)1 = 0;
            }
        }
        fn_8000BA58((u8 *)lbl_801FF4CC + 8, buf, e->f14 & ~0x1F, (e->f18 + 0x3F) & ~0x1F);
        n = fn_8000E704(dst, buf + (e->f14 & 0x1F), e->f18, e->f1c);
        DCFlushRange(dst, (n + 0x1F) & ~0x1F);
        if (heap == 0) {
            fn_8000C17C(buf);
        } else {
            fn_800077F8(lbl_801A8760, buf);
        }
        return ((n + 0x1F) >> 5) << 5;
    }
    n = fn_8000E704(dst, e->f14, e->f18, e->f1c) + 0x1F;
    DCFlushRange(dst, n & ~0x1F);
    return (n >> 5) << 5;
}

#pragma push
#pragma opt_lifetimes off
u32 fn_8000E704(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    extern void *memcpy(void *, const void *, u32);
    u8 *dst = arg0;
    u8 *src = arg1;
    s32 bit;
    s32 lo;
    s32 len;
    u16 mask;
    u8 *ref;

    if (arg2 == arg3) {
        memcpy(arg0, arg1, arg3);
        return arg3;
    }
    mask = 0x8000;
    while (1) {
        LZ_GETBIT(bit);
        if (bit) {
            *dst++ = *src++;
            continue;
        }
        LZ_GETBIT(bit);
        if (!bit) {
            len = 0;
            LZ_GETBIT(bit);
            if (bit) len = 2;
            LZ_GETBIT(bit);
            if (bit) len += 1;
            len += 1;
            /* ref holds the negative distance first, then the address */
            ref = (u8 *)(*src++ - 0x100);
            ref = dst + (s32)ref;
        } else {
            lo = src[1];
            ref = (u8 *)((((src[0] << 8) | lo) >> 3) - 0x2000);
            src += 2;
            lo &= 7;
            ref = dst + (s32)ref;
            if (lo == 0) {
                len = *src++;
                if (len == 0) break;
            } else {
                len = lo + 1;
            }
        }
        len += 1;
        while (len > 0) {
            *dst++ = *ref++;
            len--;
        }
    }
    if (dst != arg0 + arg3) return 0;
    return arg3;
}
#pragma pop
