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

u32 fn_8000B8F8(s32 arg0, s32 arg1) {
    extern void fn_8000B310(const char *, ...);
    extern u32 fn_8000B9A4(s32, s32);
    extern u32 fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    u32 r;

    r = fn_8000E5AC(arg0, arg1);
    if (r != 0) {
        return r;
    }
    r = fn_8000CEC0(arg0, arg1);
    if (r != 0) {
        return r;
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
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32 *, s32);
    extern s32 fn_8000C010();
    extern void fn_8000C844(s32 *, s32);
    extern u32 fn_8000CEC0(s32 *, s32);
    extern u32 fn_8000E5AC(s32 *, s32);
    extern char lbl_8017BA34[], lbl_801A8760[];
    extern s16 lbl_801FF4A0;
    struct { s32 a; } *p = (void *)arg0;
    s32 temp_r3;
    s32 t;

    t = fn_8000C010();
    if (t == 0) {
        return 0;
    }
    temp_r3 = fn_8000790C(lbl_801A8760, t);
    if (temp_r3 == 0) {
        return 0;
    }
    switch (fn_8000E5AC(&p->a, temp_r3)) {
    case 0:
        switch (fn_8000CEC0(&p->a, temp_r3)) {
        case 0:
            switch (lbl_801FF4A0) {
            case 0:
                fn_8000B9A4(&p->a, temp_r3);
                break;
            case 1:
                fn_8000C844(&p->a, temp_r3);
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

s32 fn_8000BD58(s32 arg0) {
    extern void fn_8000B310(const char *, ...);
    extern void fn_8000B9A4(s32, s32);
    extern s32 fn_8000C010();
    extern s32 fn_8000C13C();
    extern void fn_8000C844(s32, s32);
    extern u32 fn_8000CEC0(s32, s32);
    extern u32 fn_8000E5AC(s32, s32);
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;

    if (fn_8000C010() == 0) {
        return 0;
    }
    temp_r3 = fn_8000C13C();
    if (temp_r3 == 0) {
        return 0;
    }
    if (fn_8000E5AC(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
    if (fn_8000CEC0(arg0, temp_r3) != 0U) {
        return temp_r3;
    }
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
    return temp_r3;
}

s32 fn_8000BE30(char *arg0) {
    extern void fn_8000B310(const char *, ...);
    extern u32 fn_8000B9A4(char *, s32);
    extern u32 fn_8000C844(char *, s32);
    extern u32 fn_8000CEC0(char *, s32);
    extern u32 fn_8000E5AC(char *, s32);
    extern s32 fn_8000C010();
    extern s32 HSD_AudioMalloc();
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    s32 r;

    if (fn_8000C010() == 0) {
        return 0;
    }
    r = HSD_AudioMalloc();
    if (r == 0) {
        return 0;
    }
    if (fn_8000E5AC(arg0, r) != 0) {
        return r;
    }
    if (fn_8000CEC0(arg0, r) != 0) {
        return r;
    }
    switch (lbl_801FF4A0) {
    case 0:
        fn_8000B9A4(arg0, r);
        break;
    case 1:
        fn_8000C844(arg0, r);
        break;
    default:
        fn_8000B310(lbl_8017BA34);
        break;
    }
    return r;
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

extern s32 fn_8000CCF4();
extern s32 fn_8000BB98(s32);
extern s32 fn_80007DA8(void *, s32);
extern s32 fn_8000CB28(s32, s32, s32, s32);
extern void fn_800077F8(void *, s32);
s32 fn_8000CA2C(s32 arg0, s32 arg1) {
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

void fn_8000EA2C(void);
void fn_8000EBA0(void);
void fn_8008FAB4(void);
void fn_800E8B54(void);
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

void fn_8000DDBC(s32 n) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801A8760[];
    extern void *fn_80007870(void *, s32);
    s32 off;
    s32 i;
    if (n == 0) {
        lbl_801FF4C0 = 0;
        lbl_801FF4C4 = 0;
        lbl_801FF4C8 = 0;
        return;
    }
    lbl_801FF4C0 = n;
    lbl_801FF4C4 = 0;
    lbl_801FF4C8 = fn_80007870(lbl_801A8760, lbl_801FF4C0 * 0x88);
    off = 0;
    for (i = 0; i < lbl_801FF4C0; i++) {
        *(s32 *)((char *)lbl_801FF4C8 + off) = 0;
        *(s32 *)((char *)lbl_801FF4C8 + off + 4) = 0;
        *(u8 *)((char *)lbl_801FF4C8 + off + 8) = 0;
        off += 0x88;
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

s32 fn_8000E06C(void *arg0, s32 flags) {
    extern s32 lbl_801FF4C4;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    extern s32 fn_8000BA58(s32, s32, s32, s32);
    char buf[0x100];
    char *dst;
    s32 *blk;
    s32 *mem;
    s32 size;
    char *dot;
    s32 len;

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
    dst = lbl_801FF4C8[lbl_801FF4C4].pad8;
    len = strlen(arg0);
    if (len > 0x7F) {
        arg0 = (void *)(len + (s32)arg0);
        arg0 = (void *)((s32)arg0 - 0x7F);
    }
    strcpy(dst, (u32 *)arg0);
    lbl_801FF4C4 += 1;
    return lbl_801FF4C4;
}

s32 fn_8000E25C(s32 arg0) {
    s32 off = arg0 * 0x88;
    s32 p = (s32)lbl_801FF4C8[arg0].f4;
    if (p != 0) {
        switch (*(u32 *)((char *)lbl_801FF4C8 + off) & 0xF) {
        case 0:
            fn_8000C17C((void *)p);
            break;
        case 1:
            fn_800077F8(lbl_801A8760, p);
            break;
        case 2:
            fn_8000C17C((void *)p);
            break;
        case 3:
            fn_800077F8(lbl_801A8760, p);
            break;
        case 4:
            fn_800077F8(lbl_801A8760, p);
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

void fn_8000E3CC(s32 arg0) {
    s32 i, j;
    E88 *p;
    if (arg0 != 0) {
        p = lbl_801FF4C8;
        for (i = 0; i < lbl_801FF4C0; i++) {
            E4 *q = p->f4;
            if (q != NULL) {
                s32 k = 0;
                for (j = 0; j < q->f4; j++) {
                    k += 0x20;
                }
                k = j * 0x20;
            }
            p++;
        }
    }
}

u32 fn_8000E46C(arg0)
const char *arg0;
{
    s32 len;
    const char *s;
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
                s = arg0;
                len = strlen(s);
                if (len > 15) {
                    s = len + s;
                    s -= 15;
                }
                if (strcmp((s32)e, (s32)s) == 0 && e->f14 != 0) {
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

u32 fn_8000E704(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    extern void *memcpy(void *, const void *, u32);
    u8 *dst = arg0;
    u8 *src = arg1;
    s32 len;
    s32 off;
    u8 *ref;
    s32 i;
    s32 bit;
    u16 mask;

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
            off = *src++ - 0x100;
        } else {
            s32 v = (src[0] << 8) | src[1];
            len = src[1] & 7;
            src += 2;
            off = (v >> 3) - 0x2000;
            if (len == 0) {
                len = *src++;
                if (len == 0) break;
            } else {
                len += 1;
            }
        }
        ref = dst + off;
        len += 1;
        for (i = len; i > 0; i--) {
            *dst++ = *ref++;
        }
    }
    if (dst != arg0 + arg3) return 0;
    return arg3;
}
