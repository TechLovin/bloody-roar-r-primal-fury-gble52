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

void fn_8000C85C(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4B8;
    lbl_801FF4B4 = arg0;
    lbl_801FF4B8 = arg1;
}

void fn_8000C868(void) {
    extern s32 lbl_801FF4BC;
    lbl_801FF4BC = 0;
}

void fn_8000C874(s32 arg0) {
    extern s32 fn_80007DC4(s16, s32);
    extern char lbl_801AA3C0[];
    char *p = lbl_801AA3C0;
    if (arg0 == 0) {
        char *n;
        *(s32 *)(p + 8) = 0;
        *(s32 *)(p + 4) = 0;
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = 0;
        *(s32 *)(p + 0xC) = 0;
        n = p + 0x10;
        *(s32 *)n = 1;
        *(char **)(p + 0x14) = n;
        *(char **)(p + 0x18) = n;
    } else {
        char *n;
        s16 *q;
        *(s32 *)(p + 8) = 0;
        q = (s16 *)(p + 2);
        *(s32 *)(p + 4) = 0;
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = arg0;
        *(s32 *)(p + 0xC) = fn_80007DC4(*(s16 *)q, 0x2C);
        n = p + 0x10;
        *(s32 *)n = 1;
        *(char **)(p + 0x14) = n;
        *(char **)(p + 0x18) = n;
    }
}

s32 fn_8000C918(u32 arg0, u32 arg1) {
    extern void fn_8000C9C8();
    extern PHead2 lbl_801AA3C0;
    PNode *n;
    PNode *next;
    u32 v;
    s32 i = 0;
    if (lbl_801AA3C0.unkC == 0) {
        return 0;
    }
    n = lbl_801AA3C0.unk18;
    while ((v = (u32)n->item) != 1) {
        u32 *it;
        next = n->next;
        it = (u32 *)v;
        if ((arg0 == 0 || (*it & arg0)) && !(*it & arg1)) {
            fn_8000C9C8(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 fn_8000C9C8(u32 *arg0) {
    extern char lbl_801AA3C0[];
    char *p = lbl_801AA3C0;
    u32 *prev;
    u32 *next;
    u32 *link;
    u32 *head;
    u32 *q;
    if (arg0 == NULL) {
        return 0;
    }
    link = arg0 - 1;
    *(s16 *)p = *(s16 *)p - 1;
    head = (u32 *)arg0[3];
    arg0[0] = 0;
    *(u8 *)(arg0 + 7) = 0;
    arg0[4] = 0;
    prev = (u32 *)arg0[2];
    next = (u32 *)arg0[3];
    prev[2] = (u32)next;
    next[1] = (u32)prev;
    q = *(u32 **)(p + 0xC);
    *link = *q;
    *q = (u32)link;
    return *head;
}

s32 fn_8000CA2C(s32 arg0, s32 arg1) {
    extern s32 fn_8000CCF4();
    extern s32 fn_8000BB98(s32);
    extern s32 fn_80007DA8(void *, s32);
    extern s32 fn_8000CB28(s32, s32, s32, s32);
    extern void fn_800077F8(void *, s32);
    s32 res;
    s32 blk;
    u32 r;
    r = fn_8000CCF4();
    if (r != 0) {
        return r;
    }
    blk = fn_8000BB98(arg0);
    if (blk == 0) {
        return 0;
    }
    res = fn_8000CB28(arg0, blk, fn_80007DA8(lbl_801A8760, blk), arg1);
    fn_800077F8(lbl_801A8760, blk);
    return res;
}

s32 fn_8000CAD4(s32 arg0) {
    extern char lbl_801AA3C0[];
    s32 old = *(s32 *)(lbl_801AA3C0 + 8);
    *(s32 *)(lbl_801AA3C0 + 8) = arg0;
    return old;
}

s32 fn_8000CAEC(s32 a, s32 b, s32 c) {
    extern char lbl_801AA3C0[];
    extern s32 fn_8000CB28(s32, s32, s32);
    if (*(u32 *)(lbl_801AA3C0 + 8) == 0) {
        return 0;
    }
    return fn_8000CB28(a, b, c);
}

s32 fn_8000CB28(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern struct { s16 cur; s16 max; u32 pos; char pad[0x14]; char req[1]; } lbl_801AA3C0;
    extern u32 lbl_801FF4B0;
    extern s32 lbl_801FF4B4;
    extern u32 lbl_801FF4B8;
    extern s32 lbl_801FF4BC;
    extern void DCFlushRange(void *, u32);
    extern void ARQPostRequest(void *, s32, s32, s32, s32, s32, s32, void (*)(void));
    extern void *fn_8000CC30(s32, const char *);
    s32 *r;
    s32 dst;
    u32 pos;
    s32 size = (arg2 + 0x1F) & ~0x1F;
    s32 pad[2];
    if (lbl_801AA3C0.cur + 1 >= lbl_801AA3C0.max) {
        return 0;
    }
    pos = lbl_801AA3C0.pos;
    if (pos + size >= lbl_801FF4B8) {
        return 0;
    }
    dst = arg1;
    lbl_801FF4BC = 1;
    DCFlushRange((void *)dst, (size + 0x1F) & ~0x1F);
    ARQPostRequest(lbl_801AA3C0.req - 0 + 0, 0, 0, 1, dst, lbl_801FF4B4 + pos, size, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    lbl_801AA3C0.pos += size;
    if (lbl_801FF4B0 < lbl_801AA3C0.pos) {
        lbl_801FF4B0 = lbl_801AA3C0.pos;
    }
    r = (s32 *)fn_8000CC30(pos, (const char *)arg0);
    r[5] = size;
    r[0] = arg3;
    r[6] = 0;
    return (s32)r;
}

void *fn_8000CC30(s32 arg0, const char *arg1) {
    extern char lbl_801AA3C0[];
    extern void strcpy(void *, const char *);
    extern s32 strlen(const char *);
    char *p = lbl_801AA3C0;
    s32 *node;
    s32 *head;
    s32 *n;
    s32 len;
    s32 s;
    s32 pad[2];

    *(s16 *)p += 1;
    {
        s32 **fl = *(s32 ***)(p + 0xC);
        n = *fl;
        if (n == 0) {
            node = 0;
        } else {
            node = n + 1;
            *fl = (s32 *)*n;
        }
    }
    s = (s32)arg1;
    head = *(s32 **)(p + 0x14);
    *(s32 **)(((s32 *)head[2]) + 1) = node + 1;
    node[1] = (s32)node;
    node[2] = (s32)head;
    node[3] = head[2];
    head[2] = (s32)(node + 1);
    len = strlen((char *)s);
    if (len > 0xF) {
        s = len + s;
        s -= 0xF;
    }
    strcpy(node + 7, (const char *)s);
    node[4] = arg0;
    return node;
}

s32 fn_8000CCF4(char *name) {
    extern char lbl_801AA3C0[];
    s32 s;
    char *e;
    char **p;
    s32 len;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (strcmp((s32)(e + 0x1C), s) == 0) {
            return (s32)e;
        }
    }
    return 0;
}

s32 fn_8000CD90(s32 arg) {
    extern char lbl_801AA3C0[];
    char **p;
    char *n;
    s32 s;
    char *e;
    char *name = (char *)arg;
    s32 len;
    s32 pad[2];
    pad[0] = 0;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (strcmp((s32)n, s) != 0) {
        } else {
            goto done;
        }
    }
    e = 0;
done:
    if (e != 0) {
        return 0;
    }
    return 1;
}

u32 fn_8000CE28(char *name) {
    extern char lbl_801AA3C0[];
    char **p;
    char *n;
    s32 s;
    char *e;
    s32 len;
    s32 r;
    s32 pad[2];
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        r = strcmp((s32)n, s);
        switch (r) {
        case 0:
            goto done;
        default:
            break;
        }
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    return *(u32 *)(e + 0x14);
}

u32 fn_8000CEC0(s32 arg, s32 arg1) {
    extern char lbl_801AA3C0[];
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    char **p;
    s32 size;
    char *n;
    s32 s;
    char *e;
    s32 len;
    s32 dst;
    char *name;
    s32 pad[2];
    name = (char *)arg;
    dst = arg1;
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        n = e + 0x1C;
        len = strlen((char *)s);
        if (len > 0xF) {
            s = len + s;
            s -= 0xF;
        }
        if (strcmp((s32)n, s) != 0) {
            continue;
        }
        goto done;
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    size = *(s32 *)(e + 0x14);
    p = *(char ***)(e + 0x10);
    lbl_801FF4BC = 1;
    DCInvalidateRange(dst, size);
    ARQPostRequest(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + (s32)p, dst, size, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    return *(u32 *)(e + 0x14);
}

s32 fn_8000CFB4(s32 arg, s32 arg1, s32 arg2, s32 arg3) {
    extern char lbl_801AA3C0[];
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    s32 pos;
    char **p;
    char *n;
    char *s;
    char *e;
    s32 len;
    s32 pad[2];
    for (p = *(char ***)(lbl_801AA3C0 + 0x18); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (char *)arg;
        n = e + 0x1C;
        len = strlen(s);
        if (len > 0xF) {
            s = (char *)len + (s32)s;
            s -= 0xF;
        }
        if (strcmp((s32)n, (s32)s) == 0) {
            goto done;
        }
    }
    e = 0;
done:
    if (e == 0) {
        return 0;
    }
    pos = *(s32 *)(e + 0x10) + arg2;
    lbl_801FF4BC = 1;
    DCInvalidateRange(arg1, arg3);
    ARQPostRequest(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + pos, arg1, arg3, fn_8000C868);
    while (lbl_801FF4BC != 0) {
    }
    return arg3;
}

void fn_8000D0B0(void) {
    extern char lbl_801AA3C0[];
    extern char lbl_801A8760[];
    extern s32 lbl_801FF4B4;
    extern u32 lbl_801FF4B8;
    extern s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void DCFlushRange(s32, s32);
    extern s32 fn_80007870(void *, s32);
    extern void fn_800077F8(void *, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    extern void fn_8000C868(void);
    char *base = lbl_801AA3C0;
    u32 *np = (u32 *)(base + 4);
    u32 **first;
    u32 **p;
    u32 *best;
    u32 min;
    u32 *e;
    s32 buf, size, off;
    s32 pad[2];

    *np = 0;
    while (1) {
        first = *(u32 ***)(base + 0x18);
        best = 0;
        min = lbl_801FF4B8;
        for (p = first; (e = *p) != (u32 *)1; p = (u32 **)p[2]) {
            if (!(e[0] & 0x80000000) && e[4] < min) {
                best = e;
                min = e[4];
            }
        }
        if (best == 0) break;
        best[0] |= 0x80000000;
        if (best[4] == *np) {
            *np = *np + *(best + 5);
        } else {
            buf = fn_80007870(lbl_801A8760, best[5]);
            size = best[5];
            off = best[4];
            lbl_801FF4BC = 1;
            DCInvalidateRange(buf, size);
            ARQPostRequest(base + 0x1C, 0, 1, 1, lbl_801FF4B4 + off, buf, size, fn_8000C868);
            while (lbl_801FF4BC != 0) {
            }
            best[4] = *np;
            size = best[5];
            off = best[4];
            lbl_801FF4BC = 1;
            DCFlushRange(buf, (size + 0x1F) & ~0x1F);
            ARQPostRequest(base + 0x1C, 0, 0, 1, buf, lbl_801FF4B4 + off, size, fn_8000C868);
            while (lbl_801FF4BC != 0) {
            }
            *np = *np + best[5];
            fn_800077F8(lbl_801A8760, buf);
        }
    }
    while ((e = *first) != (u32 *)1) {
        e[0] &= 0x7FFFFFFF;
        first = (u32 **)first[2];
    }
}

void fn_8000D268(s32 arg0) {
    extern char lbl_801AA3C0[];
    char *base = lbl_801AA3C0;
    char **p;
    if (arg0 != 0) {
        p = *(char ***)(base + 0x18);
        while ((u32)*p != 1) {
            p = (char **)p[2];
        }
    }
}

s32 fn_8000D294(void) {
    extern char lbl_801AA414[];
    extern void fn_8000D364(void *, s32);
    extern void fn_8000EA50(s32, s32);
    extern s32 fn_80007108(void);
    extern void fn_8008F900(void);
    extern void fn_800072EC(void);
    extern void fn_80009DF8(void);
    s32 ret = 0;
    u8 *g;
    u32 *flags;
    s32 pad[2];
    fn_8000D364(lbl_801AA414, 0);
    fn_8008FAB4();
    fn_800E8B54();
    g = lbl_801A8D78;
    flags = (u32 *)(g + 0x1370);
    if (*(u32 *)(g + 0x1370) & 1) {
        fn_8000EA2C();
        do {
            *(s32 *)(g + 0x3C) = 0;
            fn_8000EA50(*(s32 *)(g + 0x136C), 0);
            fn_800072EC();
            ret = fn_80007108();
            fn_80009DF8();
            if (!(*flags & 2)) {
                *flags |= 4;
                fn_8000D364(lbl_801AA414, 0);
                fn_8008F900();
                fn_8008FAB4();
                fn_800E8B54();
            }
        } while (*flags & 0xC3);
        fn_8000EBA0();
        *flags &= ~4;
    }
    return ret;
}

s32 fn_8000D364(u32 *arg0, u32 arg1) {
    extern char lbl_801A8760[];
    extern u32 lbl_801AA400[];
    s32 fn_8000B278();
    s32 fn_8000E92C();
    s32 DVDGetCommandBlockStatus(void *);
    s32 DVDConvertPathToEntrynum(void *);
    s32 DVDOpen(void *, void *);
    s32 DVDClose(void *);
    s32 DVDReadAsyncPrio(void *, u32, u32, u32, s32, s32);
    s32 fn_80007870(void *, u32);
    s32 fn_8000790C(void *, u32);
    s32 fn_8000C13C(u32);
    void fn_8000CB28(void *, u32, u32, u32);
    void fn_800077F8(void *, u32);
    u32 *r31;
    u32 *r4;
    s32 cnt;

    if (arg1 != 0) {
        return 0;
    }
    fn_8000B278();
    if (lbl_801AA400[1] == 0) {
        return 0;
    }
    r31 = (u32 *)arg0[4];
    if (r31 == 0) {
        r4 = (u32 *)lbl_801AA400[4];
        while (r4[0] != 1) {
            r31 = (u32 *)r4[0];
            if (!(r31[0] & 0x100)) {
                arg0[4] = (u32)r31;
                break;
            }
            r4 = (u32 *)r4[2];
        }
    }
    if (arg0[4] != 0) {
        r31[0] &= ~0x200;
        if (r31[8] != 0) {
            DVDGetCommandBlockStatus(&r31[10]);
            if (fn_8000E92C() != 0) {
                r31[0] |= 0x200;
                return 0;
            }
        }
        if (r31[8] == 0) {
            r31[8] = r31[8] + 1;
        }
        cnt = r31[5];
        if (cnt != 0) {
            r31[5] = cnt - 1;
            return 0;
        }
        if (r31[0] & 0x40) {
            if (DVDConvertPathToEntrynum(&r31[25]) < 0) {
                r31[7] = 0;
            } else {
                r31[7] = 1;
            }
            r31[0] |= 0x100;
            arg0[4] = 0;
            return 0;
        }
        if (r31[0] & 0x80) {
            switch ((s32)r31[8]) {
            case 0:
            case 1:
                if (DVDOpen(&r31[25], &r31[10]) == 1) {
                    r31[7] = (r31[23] + 0x1F) & ~0x1F;
                    r31[8] = r31[8] + 1;
                }
                return 0;
            case 2:
                if (DVDClose(&r31[10]) == 1) {
                    r31[0] |= 0x100;
                    arg0[4] = 0;
                }
                return 0;
            }
        }
        if (r31[0] & 0x3F) {
            switch ((s32)r31[8]) {
            case 0:
            case 1:
                if (DVDConvertPathToEntrynum(&r31[25]) < 0) {
                    r31[0] |= 0x100;
                    r31[4] = 0;
                    r31[7] = 0;
                    arg0[4] = 0;
                } else if (DVDOpen(&r31[25], &r31[10]) == 1) {
                    if (r31[7] == 0) {
                        r31[7] = (r31[23] + 0x1F) & ~0x1F;
                    }
                    if (r31[0] & 0x22) {
                        r31[4] = fn_80007870(lbl_801A8760, r31[7]);
                    }
                    if (r31[0] & 4) {
                        r31[4] = fn_8000790C(lbl_801A8760, r31[7]);
                    }
                    if (r31[0] & 8) {
                        r31[4] = fn_8000C13C(r31[7]);
                    }
                    r31[8] = r31[8] + 1;
                }
                break;
            case 2:
                if (DVDReadAsyncPrio(&r31[10], r31[4], r31[7], r31[6], 0, 2) != 0) {
                    r31[8] = r31[8] + 1;
                }
                break;
            case 3:
                if (DVDGetCommandBlockStatus(&r31[10]) == 0) {
                    r31[8] = r31[8] + 1;
                }
                break;
            case 4:
                if (DVDClose(&r31[10]) == 1) {
                    r31[8] = r31[8] + 1;
                }
            case 5:
                if (r31[0] & 0x20) {
                    fn_8000CB28(&r31[25], r31[4], r31[7], r31[9]);
                }
                if (r31[0] & 0x20) {
                    fn_800077F8(lbl_801A8760, r31[4]);
                    r31[4] = 0;
                }
                r31[0] |= 0x100;
                arg0[4] = 0;
                break;
            }
        }
    }
    return 0;
}

int fn_8000D724() {
    extern char lbl_801AA400[];
    PNode *n;
    s32 i = 0;
    if (*(u32 *)(lbl_801AA400 + 4) == 0) {
        return 0;
    }
    n = *(PNode **)(lbl_801AA400 + 0x10);
    while ((u32)n->item != 1) {
        if (!(*n->item & 0x100)) {
            i++;
        }
        n = n->next;
    }
    return i;
}

s32 fn_8000D770(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x1C);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 1;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = arg1;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = arg2;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = arg3;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D82C(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D8C0(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 4;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D958(s32 arg0) {
    M2C_UNK fn_8000DB64();
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8000DD20();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3_2 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 8;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fn_8000D9F0(s32 arg0, s32 arg1) {
    M2C_UNK fn_8000DB64();
    void *fn_8000CCF4(s32);
    void *fn_8000DC64(s32);
    void *fn_8000DD20();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r3_2 = fn_8000DD20();
    if (temp_r3_2 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3_2, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3_2, s32 *, 0x1C);
        fn_8000DB64();
        return temp_r31;
    }
    temp_r3 = fn_8000CCF4(arg0);
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s32 *, 0x14);
    }
    temp_r3_3 = fn_8000DC64(arg0);
    M2C_FIELD(temp_r3_3, s32 *, 0) = 0x20;
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_3, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = arg1;
    return -1;
}

void fn_8000DAB0(s32 arg0) {
    extern s32 fn_80007DC4(s16, s32);
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    char *n;
    if (arg0 == 0) {
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = 0;
        *(s32 *)(p + 4) = 0;
        n = p + 8;
        *(s32 *)n = 1;
        *(char **)(p + 0xC) = n;
        *(char **)(p + 0x10) = n;
    } else {
        s16 *q;
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = arg0;
        q = (s16 *)(p + 2);
        *(s32 *)(p + 4) = fn_80007DC4(*q, 0xA4);
        n = p + 8;
        *(s32 *)n = 1;
        *(char **)(p + 0xC) = n;
        *(char **)(p + 0x10) = n;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x1C) = 0x14;
        *(s32 *)(p + 0x20) = 0;
        *(s32 *)(p + 0x24) = 0;
    }
}

s32 fn_8000DB64(u32 *arg0) {
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    u32 *prev;
    u32 *next;
    u32 *link;
    u32 *head;
    u32 *q;
    if (arg0 == NULL) {
        return 0;
    }
    link = arg0 - 1;
    *(s16 *)p = *(s16 *)p - 1;
    head = (u32 *)arg0[3];
    arg0[0] = 0;
    arg0[5] = 0;
    *(u8 *)(arg0 + 25) = 0;
    arg0[4] = 0;
    prev = (u32 *)arg0[2];
    next = (u32 *)arg0[3];
    prev[2] = (u32)next;
    next[1] = (u32)prev;
    q = *(u32 **)(p + 4);
    *link = *q;
    *q = (u32)link;
    return *head;
}

void fn_8000DBCC(void) {
    extern char lbl_801AA400[];
    char *p = lbl_801AA400;
    u32 **fl = (u32 **)(p + 4);
    u32 *n;
    u32 *next;
    u32 *item;
    u32 *link;
    u32 *prev;
    u32 *nx;
    u32 *q;
    if (*fl == 0) {
        return;
    }
    n = *(u32 **)(p + 0x10);
    while ((item = (u32 *)*n) != (u32 *)1) {
        next = (u32 *)n[2];
        if (item != NULL) {
            link = item - 1;
            *(s16 *)p = *(s16 *)p - 1;
            item[0] = 0;
            item[5] = 0;
            *(u8 *)(item + 25) = 0;
            item[4] = 0;
            prev = (u32 *)item[2];
            nx = (u32 *)item[3];
            prev[2] = (u32)nx;
            nx[1] = (u32)prev;
            q = *fl;
            *link = *q;
            *q = (u32)link;
        }
        n = next;
    }
    if (*(s16 *)p != 0) {
        *(s32 *)1 = 0;
    }
}

void *fn_8000DC64(const char *arg1) {
    extern char lbl_801AA400[];
    extern void strcpy(void *, const char *);
    char *p = lbl_801AA400;
    s32 *node;
    s32 *head;
    s32 len;
    char *dst;
    s32 s;

    *(s16 *)p += 1;
    node = pool_get(*(s32 ***)(p + 4));
    head = *(s32 **)(p + 0xC);
    *(s32 **)(((s32 *)head[2]) + 1) = node + 1;
    node[1] = (s32)node;
    node[2] = (s32)head;
    node[3] = head[2];
    head[2] = (s32)(node + 1);
    s = (s32)arg1;
    dst = (char *)(node + 25);
    len = strlen((char *)s);
    if (len > 0x3F) {
        s = len + s;
        s -= 0x3F;
    }
    strcpy(dst, (const char *)s);
    return node;
}

s32 fn_8000DD20(char *name) {
    extern char lbl_801AA400[];
    s32 s;
    char *e;
    char **p;
    s32 len;
    for (p = *(char ***)(lbl_801AA400 + 0x10); (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        len = strlen((char *)s);
        if (len > 0x3F) {
            s = len + s;
            s -= 0x3F;
        }
        if (strcmp((s32)(e + 0x64), s) == 0) {
            return (s32)e;
        }
    }
    return 0;
}
