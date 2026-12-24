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
void fn_8000B108(s32 arg0) {
    extern void HSD_GetHeap(void);
    extern int OSCheckHeap(void);
    char *p;
    s32 var_r30;
    char sp10[4];
    char spC[4];

    p = lbl_8017B8B8;
    var_r30 = arg0;
    if (var_r30 == 0) {
        var_r30 = lbl_801AA188[0];
    }
    if (var_r30 != 0) {
        hsdDumpClassStat(0, 1, 1);
        fn_80153EC8(sp10, spC);
        fn_80153EF8();
        fn_80153F2C();
        fn_80153F68();
        fn_80153F94();
        if (lbl_801FC2E0 == NULL) {
            __assert(p + 0x78, 0xCD, &lbl_801FD8B8);
        }
        if (lbl_801FC2E0 == NULL) {
            __assert(p + 0x78, 0xDD, &lbl_801FD8B8);
        }
        if (lbl_801FC2E0 == NULL) {
            __assert(p + 0x78, 0xED, &lbl_801FD8B8);
        }
        HSD_ObjDumpStat();
        fn_8000B7A4();
        if (var_r30 > 2) {
            fn_80007A84(lbl_801A8760);
        }
        fn_8000D268(0);
        fn_8000E3CC(0);
    }
    HSD_GetHeap();
    if (OSCheckHeap() > 0) {
        fn_80007B64((s32)lbl_801A8760);
        fn_80007B18(lbl_801A8760);
    }
    fn_8000865C();
}

void fn_8000B22C(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_80007108();
    M2C_UNK fn_800072EC();
    M2C_UNK HSD_VISetUserPreRetraceCallback(M2C_UNK);
    fn_8000A224();
    HSD_VISetUserPreRetraceCallback(0);
    HSD_VISetUserPostRetraceCallback(0);
    HSD_VISetBlack(1);
    fn_800072EC();
    fn_80007108();
    fn_800072EC();
    fn_80007108();
    OSResetSystem(0, 1, 0);
loop_1:
    goto loop_1;
}

void fn_8000B278(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_80007108();
    M2C_UNK fn_800072EC();
    u32 flags = *(u32 *)(lbl_801A8D78 + 0x1370);
    if ((flags & 0x10) && !(flags & 4)) {
        fn_80161B58();
        fn_8008F00C();
        if (fn_8000D724() == 0 && OSGetResetSwitchState() == 0) {
            fn_8000A224();
            HSD_VISetUserPreRetraceCallback(0);
            HSD_VISetUserPostRetraceCallback(0);
            HSD_VISetBlack(1);
            fn_800072EC();
            fn_80007108();
            fn_800072EC();
            fn_80007108();
            OSResetSystem(0, 1, 0);
            while (1) {
            }
        }
    }
}

void fn_8000B310(void *fmt, ...) {
    VaList ap;
    va_start_(ap, fmt);
    *(s32 *)1 = 0;
}

void *fn_8000B380(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AA210[];
    extern s32 lbl_801FD8A8;
    extern s32 lbl_801FD8AC;
    extern s32 lbl_801FD8B0;
    extern s32 lbl_801FD8B4;
    extern f32 lbl_80200230;
    extern f32 lbl_80200234;
    extern f32 lbl_80200238;
    extern u32 *fn_8014F5F4();
    extern void HSD_GetHeap();
    extern u32 OSCheckHeap();
    Col8B380 sp8;
    f32 temp_f1;
    f32 var_f5;
    u32 temp_r3;
    s32 temp_r9;
    u32 *temp_r31;
    s32 *ip = lbl_801AA210;
    f32 *fp = (f32 *)lbl_801AA210;
    s32 *p88;

    if (lbl_801AA188[0] <= 1) {
        return 0;
    }
    temp_r31 = fn_8014F5F4();
    HSD_GetHeap();
    temp_r3 = OSCheckHeap();
    temp_r9 = (u32)(temp_r31[0] + 0xFFFFF) >> 20;
    if (temp_r9 == 0) {
        return 0;
    }
    ip[1] = 1;
    ip[2] = temp_r9;
    *(s32 *)&sp8 = lbl_801FD8A8;
    ip[3] = *(s32 *)&sp8;
    ip[4] = -1;
    p88 = &ip[0x22];
    ip[0] = (s32)p88;
    ip[0x23] = 2;
    temp_f1 = ((f32)(temp_r31[1] + 0x80000) / lbl_80200230) / (f32)temp_r9;
    var_f5 = temp_f1;
    if (temp_f1 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x24] = var_f5;
    ip[0x25] = *(s32 *)&sp8;
    var_f5 = var_f5 + (((f32)temp_r31[2] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x26] = var_f5;
    ip[0x27] = lbl_801FD8AC;
    var_f5 = var_f5 + (((f32)temp_r31[3] / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x28] = var_f5;
    ip[0x29] = lbl_801FD8B0;
    var_f5 = var_f5 + (((f32)(temp_r31[4] - temp_r3) / lbl_80200230) / (f32)temp_r9);
    if (var_f5 > lbl_80200234) {
        var_f5 = lbl_80200234;
    }
    fp[0x2A] = var_f5;
    ip[0x2B] = lbl_801FD8B4;
    fp[0x2C] = lbl_80200238;
    *p88 = 0;
    return ip;
}

void fn_8000B5C8(void) {
    extern char lbl_8017B8B8[];
    extern s32 __OSCurrHeap;
    extern u32 *fn_8014F5F4(void);
    extern void HSD_GetHeap(void);
    extern u32 OSCheckHeap(void);
    extern s32 OSAllocFromHeap(s32, s32);
    extern void OSFreeToHeap(s32, s32);
    extern s32 fn_8000C134(void);
    char *s = lbl_8017B8B8;
    u32 *p;
    u32 total;
    s32 n;
    s32 blk;
    u32 v;
    if (lbl_801AA188[0] > 1) {
        p = fn_8014F5F4();
        HSD_GetHeap();
        total = OSCheckHeap();
        v = p[0] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x84, v);
        v = (p[1] + 0x80000) >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x98, v);
        v = p[2] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xAC, v);
        v = p[3] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xC0, v);
        v = p[4] >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xD4, v, p[4]);
        v = (p[4] - total) >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0xEC, v, p[4] - total);
        v = total >> 10;
        if (v > 99999) v = 99999;
        fn_80008924(s + 0x104, v, total);
        n = 1;
        for (;;) {
            blk = OSAllocFromHeap(__OSCurrHeap, n << 17);
            if (blk == 0) break;
            OSFreeToHeap(__OSCurrHeap, blk);
            n++;
        }
        fn_80008924(s + 0x11C, n << 7, n << 17);
        fn_80008924(s + 0x134, fn_8000C134());
    }
}

void fn_8000B7A4(void) {
    extern void fn_8000C134(void);
    extern void OSCheckHeap(void);
    extern void HSD_GetHeap(void);
    extern void fn_8014F5F4(void);
    extern s16 lbl_801AA188[];
    if (lbl_801AA188[0] > 1) {
        fn_8014F5F4();
        HSD_GetHeap();
        OSCheckHeap();
        fn_8000C134();
    }
}

s32 fn_8000B7E8(void) {
    extern u32 lbl_801FF498;
    lbl_801FF498 = (lbl_801FF498 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FF498 >> 0x10U) & 0x7FFF;
}

extern void srand(s32);
extern s32 lbl_801FF498;
void fn_8000B80C(s32 arg0) {
    s32 var_r31;

    var_r31 = arg0;
    if (var_r31 == 0) {
        var_r31 += 1;
    }
    lbl_801FF498 = var_r31;
    srand(var_r31);
    *(s32 *)lbl_801FF340 = var_r31;
}

void fn_8000B850() {
    M2C_UNK fn_8000B88C();
    M2C_UNK fn_8000C1BC(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8000C874(M2C_UNK);
    M2C_UNK fn_8000DDBC(M2C_UNK);
    fn_8000B88C();
    fn_8000C1BC(0, 0);
    fn_8000DDBC(0);
    fn_8000C874(0);
}

void fn_8000B88C(s32 arg0) {
    extern char lbl_8017BA18[];
    extern s16 lbl_801FF4A0;
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000C840();
    lbl_801FF4A0 = (s16)arg0;
    switch (lbl_801FF4A0) {
    case 0:
        break;
    case 1:
        fn_8000C840();
        break;
    case 2:
        break;
    default:
        fn_8000B310(lbl_8017BA18);
        break;
    }
}

s32 fn_8000B8F0(void) {
    extern s16 lbl_801FF4A0;
    return lbl_801FF4A0;
}

s32 fn_8000B8F8(s32 arg0, s32 arg1) {
    extern void fn_8000B310(const char *, ...);
    extern s32 fn_8000B9A4(s32, s32);
    extern s32 fn_8000C844(s32, s32);
    extern void *fn_8000CEC0(s32, s32);
    extern void *fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    void *entry;

    entry = fn_8000E5AC(arg0, arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    entry = fn_8000CEC0(arg0, arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000B9A4(arg0, arg1);
    case 1:
        return fn_8000C844(arg0, arg1);
    default:
        fn_8000B310(lbl_8017BA34);
        return 0;
    }
}

s32 fn_8000B9A4(s32 arg0, s32 arg1) {
    extern void fn_8000B310(const char *, ...);
    extern s32 DVDOpen(s32, void *);
    extern void DVDClose(void *);
    extern s32 DVDReadPrio(void *, s32, s32, s32, s32);
    extern s32 fn_8000CAEC(s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp10[0x40];
    s32 temp_r31;
    s32 temp_r30;
    s32 name = arg0;
    if (DVDOpen(name, sp10) == 0) {
        fn_8000B310(lbl_8017BA50, name);
    }
    temp_r31 = (*(s32 *)(sp10 + 0x34) + 0x1F) & ~0x1F;
    temp_r30 = DVDReadPrio(sp10, arg1, temp_r31, 0, 2);
    DVDClose(sp10);
    fn_8000CAEC(arg0, arg1, temp_r30);
    return temp_r31;
}

#pragma push
#pragma dont_inline on
s32 fn_8000BA58(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8000B310(const char *, ...);
    extern u32 fn_8000CFB4();
    extern s32 fn_8000BAF4(s32, s32, s32, s32);
    extern char lbl_8017BA68[];
    extern s16 lbl_801FF4A0;
    u32 temp_r3;

    temp_r3 = fn_8000CFB4();
    if (temp_r3 != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000BAF4(arg0, arg1, arg2, arg3);
    case -1:
    default:
        fn_8000B310(lbl_8017BA68);
        return 0;
    }
}
#pragma pop

s32 fn_8000BAF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void fn_8000B310(const char *, ...);
    extern s32 DVDOpen(s32, void *);
    extern void DVDClose(void *);
    extern void DVDReadPrio(void *, s32, s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp18[0x40];
    s32 temp_r31;
    s32 name = arg0;

    if (DVDOpen(name, sp18) == 0) {
        fn_8000B310(lbl_8017BA50, name);
    }
    temp_r31 = (arg3 + 0x1F) & 0xFFFFFFE0;
    DVDReadPrio(sp18, arg1, temp_r31, arg2, 2);
    DVDClose(sp18);
    return temp_r31;
}

s32 fn_8000BB90(void) {
    return 0;
}

s32 fn_8000BB98(s32 arg0) {
    extern s32 fn_80007870(void *, s32);
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32, s32);
    extern s32 fn_8000C010();
    extern void fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[], lbl_801A8760[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;
    s32 t;
    u32 r;

    t = fn_8000C010();
    if (t == 0) {
        return 0;
    }
    temp_r3 = fn_80007870(lbl_801A8760, t);
    if (temp_r3 == 0) {
        return 0;
    }
    r = fn_8000E5AC(arg0, temp_r3);
    switch (r) {
    case 0:
        r = fn_8000CEC0(arg0, temp_r3);
        switch (r) {
        case 0:
            switch (lbl_801FF4A0) {
            case 0:
                fn_8000B9A4(arg0, temp_r3);
                break;
            case 1:
                fn_8000C844(arg0, temp_r3);
                break;
            default:
                fn_8000B310(lbl_8017BA34);
                break;
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return temp_r3;
}

s32 fn_8000BC78(s32 arg0) {
    extern s32 fn_8000790C(void *, s32);
    extern s32 fn_8000C010();
    extern char lbl_801A8760[];
    s32 name = arg0;
    s32 size;
    s32 buf;

    size = fn_8000C010();
    if (size == 0) {
        return 0;
    }
    buf = fn_8000790C(lbl_801A8760, size);
    if (buf == 0) {
        return 0;
    }
    fn_8000B8F8(name, buf);
    return buf;
}

s32 fn_8000BD58(s32 arg0) {
    extern s32 fn_8000C010();
    extern s32 fn_8000C13C();
    s32 buf;

    if (fn_8000C010() == 0) {
        return 0;
    }
    buf = fn_8000C13C();
    if (buf == 0) {
        return 0;
    }
    fn_8000B8F8(arg0, buf);
    return buf;
}

s32 fn_8000BE30(s32 arg0) {
    extern s32 fn_8000C010();
    extern s32 HSD_AudioMalloc();
    s32 buf;

    if (fn_8000C010() == 0) {
        return 0;
    }
    buf = HSD_AudioMalloc();
    if (buf == 0) {
        return 0;
    }
    fn_8000B8F8(arg0, buf);
    return buf;
}

s32 fn_8000BF08(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern s32 fn_8000BFDC(s32);
    extern s32 fn_8000C758(s32);
    extern s32 fn_8000C84C(s32);
    extern s32 fn_8000CD90(s32);
    extern s32 fn_8000E53C(s32);
    extern char lbl_8017BA88[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;

    if (arg0 == 0) {
        return 0;
    }
    temp_r3 = fn_8000C758(arg0);
    if (temp_r3 >= 0) {
        return 0;
    }
    if (temp_r3 == -1) {
        return -1;
    }
    if (fn_8000E53C(arg0) == 0) {
        return 0;
    }
    if (fn_8000CD90(arg0) == 0) {
        return 0;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000BFDC(arg0);
    case 1:
        return fn_8000C84C(arg0);
    default:
        fn_8000B310(lbl_8017BA88);
        return 0;
    }
}

s32 fn_8000BFDC(void) {
    s32 DVDConvertPathToEntrynum();
    if (DVDConvertPathToEntrynum() < 0) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma dont_inline on
u32 fn_8000C010(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern char lbl_8017BAA4[];
    extern s16 lbl_801FF4A0;
    extern s32 fn_8000C758();
    extern u32 fn_8000C81C();
    extern u32 fn_8000E570();
    extern u32 fn_8000CE28();
    extern u32 fn_8000C0CC();
    extern u32 fn_8000C854();
    u32 r;
    s32 t = fn_8000C758();
    if (t >= 0) {
        return fn_8000C81C();
    }
    if (t == -1) {
        return 0;
    }
    r = fn_8000E570(arg0);
    if (r != 0) {
        return r;
    }
    r = fn_8000CE28(arg0);
    if (r != 0) {
        return r;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return fn_8000C0CC(arg0);
    case 1:
        return fn_8000C854(arg0);
    default:
        fn_8000B310(lbl_8017BAA4);
        return 0;
    }
}
#pragma pop

extern s32 DVDConvertPathToEntrynum();
extern s32 DVDFastOpen(s32, void *);
extern void DVDClose(void *, s32);
extern void *HSD_GetHeap();
extern void OSFreeToHeap(void *, void *);
u32 fn_8000C0CC(s32 arg0) {
    FileInfoTmp info;
    u32 size;
    s32 h = DVDConvertPathToEntrynum();
    if (h < 0) {
        return 0;
    }
    if (DVDFastOpen(h, &info) == 0) {
        return 0;
    }
    size = (info.length + 0x1F) & ~0x1F;
    DVDClose(&info, info.length);
    return size;
}

s32 fn_8000C134(void) {
    extern s32 lbl_801FF4A4;
    return lbl_801FF4A4;
}

#pragma push
#pragma dont_inline on
s32 fn_8000C13C(s32 arg0) {
    extern void *HSD_GetHeap();
    extern s32 OSAllocFromHeap(void *, s32);
    s32 r = OSAllocFromHeap(HSD_GetHeap(), arg0);
    lbl_801FF4A4++;
    return r;
}
#pragma pop

#pragma push
#pragma dont_inline on
void fn_8000C17C(void *arg0) {
    lbl_801FF4A4 -= 1;
    OSFreeToHeap(HSD_GetHeap(), arg0);
}
#pragma pop

extern s32 lbl_801FF4A8;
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
    g->unk8 = (s32 *)fn_80007870(lbl_801A8760, arg0 * 0xC);
    tbl = &g->unk8;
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
    s32 **tbl;
    s32 i;
    Unk801AA3A8 *g = &lbl_801AA3A8;
    if (g->unk0 != 0) {
        g->unk0 = 1;
        g->unk2 = 0;
        tbl = &g->unk8;
        for (i = 0; i < g->unk4; i++) {
            (*tbl)[i * 3] = 0;
            (*tbl)[i * 3 + 1] = 0;
            (*tbl)[i * 3 + 2] = 0;
        }
        g->unk14 = g->unk10;
    }
}

extern s32 fn_8000B8F0(void);

#pragma push
#pragma dont_inline on
s32 fn_8000C498(s32 arg0) {
    s32 j;
    s32 *e;
    u32 sz;
    s32 end;
    s32 *base;
    s32 *cur;
    s16 *max;
    s32 **tbl;
    s16 *cnt;
    Unk801AA3A8 *g;
    s32 i;
    s32 r;
    g = &lbl_801AA3A8;
    i = 0;
    tbl = &g->unk8;
    cnt = &g->unk2;
    for (; i < *cnt; i++) {
        if (strcmp((*tbl)[i * 3], arg0) == 0) {
            if ((u32)(*tbl)[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    max = &g->unk4;
    if (i == *max) {
        if (g->unk0 != 0) {
            s32 **t = &g->unk8;
            g->unk0 = 1;
            *cnt = 0;
            for (j = 0; j < *max; j++) {
                (*t)[j * 3] = 0;
                (*t)[j * 3 + 1] = 0;
                (*t)[j * 3 + 2] = 0;
            }
            g->unk14 = g->unk10;
        }
        return -2;
    }
    r = fn_8000B8F0();
    switch (r) {
    case 0:
        e = g->unk8 + i * 3;
        e[2] = fn_8000C0CC(arg0);
        e = g->unk8 + i * 3;
        sz = e[2];
        if (sz == 0) {
            return -1;
        }
        e[4] = e[1] + ((sz + 0x7FF) & 0xFFFFF800);
    case 1:
    default:
        *cnt += 1;
        base = &g->unk10;
        if ((u32)*base == 0) {
            g->unk8[i * 3] = arg0;
        } else {
            cur = &g->unk14;
            g->unk8[i * 3] = *cur;
            strcpy((void *)*cur, (u32 *)arg0);
            end = *cur + strlen((char *)arg0) + 1;
            if ((u32)(end - *base) >= (u32)g->unkC) {
                if (g->unk0 != 0) {
                    g->unk0 = 1;
                    *cnt = 0;
                    for (j = 0; j < *max; j++) {
                        (*tbl)[j * 3] = 0;
                        (*tbl)[j * 3 + 1] = 0;
                        (*tbl)[j * 3 + 2] = 0;
                    }
                    *cur = *base;
                }
                return -2;
            }
            *cur = end;
        }
        if ((u32)g->unk8[i * 3 + 2] != 0) {
            return i;
        }
        return -1;
    case 2:
        return -1;
    }
}
#pragma pop

s16 fn_8000C738(void) {
    if (lbl_801AA3A8.unk0 == 0) {
        return -2;
    }
    return lbl_801AA3A8.unk2;
}

extern s32 fn_8000C498(s32);

#pragma push
#pragma dont_inline on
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
#pragma pop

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

void fn_8000EA2C(void);
void fn_8000EBA0(void);
void fn_8008FAB4(void);
void fn_800E8B54(void);

