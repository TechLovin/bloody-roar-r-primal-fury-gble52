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
Unk801AA3A8 lbl_801AA3A8;
extern s32 lbl_801FF4A4;
extern s32 lbl_801FF4A8;
extern s32 fn_8000B8F0(void);
extern u32 fn_8000C0CC(s32);
extern s32 fn_8000C498(s32);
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

void fn_8000C1BC(s32 arg0, s32 arg1) {
    Unk801AA3A8 *g = &lbl_801AA3A8;
    s32 i;
    s32 **tbl;
    if (arg0 == 0) {
        lbl_801FF4A8 = 0;
        g->unk0 = 0;
        g->unk2 = 0;
        g->unk8 = 0;
        g->unkC = 0;
        g->unk10 = 0;
        g->unk14 = 0;
        return;
    }
    g->unk0 = 1;
    g->unk2 = 0;
    g->unk4 = arg0 - 1;
    *(tbl = &g->unk8) = (s32 *)fn_80007870(lbl_801A8760, arg0 * 0xC);
    for (i = 0; i < arg0; i++) {
        (*tbl)[i * 3] = 0;
        (*tbl)[i * 3 + 1] = 0;
        (*tbl)[i * 3 + 2] = 0;
    }
    if (arg1 > 0) {
        s32 p;
        g->unkC = arg1;
        p = fn_80007870(lbl_801A8760, arg1);
        g->unk10 = p;
        g->unk14 = p;
    } else {
        g->unkC = 0;
        g->unk10 = 0;
        g->unk14 = 0;
    }
}

void fn_8000C424(void) {
    s32 i;
    if (lbl_801AA3A8.unk0 != 0) {
        lbl_801AA3A8.unk0 = 1;
        lbl_801AA3A8.unk2 = 0;
        for (i = 0; i < lbl_801AA3A8.unk4; i++) {
            lbl_801AA3A8.unk8[i * 3] = 0;
            lbl_801AA3A8.unk8[i * 3 + 1] = 0;
            lbl_801AA3A8.unk8[i * 3 + 2] = 0;
        }
        lbl_801AA3A8.unk14 = lbl_801AA3A8.unk10;
    }
}

s32 fn_8000C498(s32 arg0) {
    s32 i;
    s32 len;
    s32 end;
    for (i = 0; i < lbl_801AA3A8.unk2; i++) {
        if (strcmp(lbl_801AA3A8.unk8[i * 3], arg0) == 0) {
            if ((u32)lbl_801AA3A8.unk8[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (i == lbl_801AA3A8.unk4) {
        fn_8000C424();
        return -2;
    }
    switch (fn_8000B8F0()) {
    case 0:
        lbl_801AA3A8.unk8[i * 3 + 2] = fn_8000C0CC(arg0);
        if ((u32)lbl_801AA3A8.unk8[i * 3 + 2] == 0) {
            return -1;
        }
        lbl_801AA3A8.unk8[i * 3 + 4] = lbl_801AA3A8.unk8[i * 3 + 1] + (((u32)lbl_801AA3A8.unk8[i * 3 + 2] + 0x7FF) & 0xFFFFF800);
        break;
    case 1:
        break;
    case 2:
        return -1;
    }
    lbl_801AA3A8.unk2++;
    if ((u32)lbl_801AA3A8.unk10 == 0) {
        lbl_801AA3A8.unk8[i * 3] = arg0;
    } else {
        lbl_801AA3A8.unk8[i * 3] = lbl_801AA3A8.unk14;
        strcpy((void *)lbl_801AA3A8.unk14, (u32 *)arg0);
        len = strlen((char *)arg0) + 1;
        end = lbl_801AA3A8.unk14 + len;
        if ((u32)(end - lbl_801AA3A8.unk10) >= (u32)lbl_801AA3A8.unkC) {
            fn_8000C424();
            return -2;
        }
        lbl_801AA3A8.unk14 = end;
    }
    if ((u32)lbl_801AA3A8.unk8[i * 3 + 2] != 0) {
        return i;
    }
    return -1;
}

s16 fn_8000C738(void) {
    if (lbl_801AA3A8.unk0 == 0) {
        return -2;
    }
    return lbl_801AA3A8.unk2;
}

s32 fn_8000C758(s32 arg0) {
    s32 i;
    if (lbl_801AA3A8.unk0 == 0) {
        return -2;
    }
    for (i = 0; i < lbl_801AA3A8.unk2; i++) {
        if (strcmp(lbl_801AA3A8.unk8[i * 3], arg0) == 0) {
            if ((u32)lbl_801AA3A8.unk8[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (fn_8000B8F0() == 1) {
        return -1;
    }
    return fn_8000C498(arg0);
}

u32 fn_8000C81C(s32 arg0) {
    return (lbl_801AA3A8.unk8[arg0 * 3 + 2] + 0x7FF) & 0xFFFFF800;
}

void fn_8000C840(void) {

}

s32 fn_8000C844(void) {
    return 0;
}

s32 fn_8000C84C(void) {
    return 0;
}

s32 fn_8000C854(void) {
    return 0;
}
