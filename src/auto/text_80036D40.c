/* 0x80036D40-0x800393D8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u8 pad[0x1C]; s32 state; s32 f20; s32 f24; } Fn37358Obj;

#define O_(o) (*(s16 *)((u8 *)arg0 + (o)))

#define A_(o) (lbl_801AA188[(o) / 2])

#define B_(o) (lbl_801AA12C[(o) / 2])

typedef struct { u8 pad[0x18]; s32 tbl[18]; } Fn36D40Str;
void fn_80009920(u8 *arg0);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u32 lbl_801A8C34[];
typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[3]; } S384B0;
typedef struct { s32 w[7]; s32 a; s32 b; s32 tail[11]; } S38A74;
typedef struct Obj38B48 {
    u8 pad0[0x1C];
    s32 state;
    s32 pad20;
    s32 f24;
    s16 h28, h2A, h2C, h2E, h30, h32, h34, h36, h38, h3A, h3C, h3E, h40, h42, h44, h46, h48, h4A, h4C;
} Obj38B48;
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void fn_80008310(s32 a, s32 b);
s32 fn_80008924(const char *fmt, ...);
extern u8 lbl_801A8C14[];
u8 *fn_80009974(u8 *arg0);
void fn_80009920(u8 *arg0);
void fn_80009920(u8 *arg0);
extern u8 lbl_801A8C14[];
void fn_80009920(u8 *arg0);
u8 *fn_80009974(u8 *arg0);
void fn_80009DF8(void);
void fn_8000A130(char *arg0);
void fn_8000A1C4(u8 arg0, s32 arg1);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 fn_8000A864(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_8002306C(u8 *arg0);
void fn_80023140(u8 *arg0);
void fn_80036F84(char *, int, int, int, int, char *);
extern u8 lbl_801A8C74[];
s32 sprintf(char *s, const char *fmt, ...);
extern char lbl_8017E538[];
extern char lbl_801FE054;
extern char lbl_801FE05C;

#define lbl_801FE054 (&lbl_801FE054)

#define lbl_801FE05C (&lbl_801FE05C)

void fn_80036D40(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5) {
    extern s32 sprintf(char *s, const char *fmt, ...);
    extern void strcat(char *, char *);
    char *str = lbl_8017E538;
    switch (arg1) {
    case 0:
        sprintf(arg0, str + 0xCC, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 4:
        sprintf(arg0, str + 0xDC, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
        break;
    case 1:
        if (arg2 < 0x12) {
            sprintf(arg0, lbl_801FE054, ((Fn36D40Str *)lbl_8017E538)->tbl[arg2]);
        } else {
            sprintf(arg0, str + 0xEC);
        }
        break;
    case 2:
        if (arg2 == 0) {
            sprintf(arg0, lbl_801FE05C);
        } else {
            sprintf(arg0, str + 0xF8);
        }
        break;
    case 3:
        if (arg2 < 0x12) {
            sprintf(arg0, lbl_801FE054, ((Fn36D40Str *)lbl_8017E538)->tbl[arg2]);
        } else {
            sprintf(arg0, str + 0xEC);
        }
        break;
    }
    if (arg1 != 0 && arg1 != 4) {
        sprintf(arg0 + 7, str + 0x104, (arg3 + (arg4 / 100)) % 100, arg4 % 100);
    }
    if (arg5 != 0) {
        strcat(arg0, arg5);
    }
}

extern char lbl_801FE064[4];
typedef struct { char pad[0x18]; int tbl[18]; } StrTbl_80036F84;
void fn_80036F84(char *buf, int mode, int idx, int a, int b, char *name) {
    char *s = lbl_8017E538;
    switch (mode) {
    case 0:
        sprintf(buf, s + 0x110, (a + b / 100) % 100, b % 100);
        break;
    case 4:
        sprintf(buf, s + 0x124, (a + b / 100) % 100, b % 100);
        break;
    case 1:
        if (idx < 0x12) {
            sprintf(buf, s + 0x138, ((StrTbl_80036F84 *)lbl_8017E538)->tbl[idx]);
        } else {
            sprintf(buf, s + 0x148);
        }
        break;
    case 2:
        if (idx == 0) {
            sprintf(buf, s + 0x158);
        } else {
            sprintf(buf, s + 0x168);
        }
        break;
    case 3:
        if (idx < 0x12) {
            sprintf(buf, s + 0x138, ((StrTbl_80036F84 *)lbl_8017E538)->tbl[idx]);
        } else {
            sprintf(buf, s + 0x148);
        }
        break;
    }
    if (mode != 0 && mode != 4) {
        sprintf(buf + 0xD, s + 0x178, (a + b / 100) % 100, b % 100);
    }
    if (name != 0) {
        strcat(buf, name);
        return;
    }
    strcat(buf, lbl_801FE064);
}

void fn_800371D8(s32 arg0, s32 arg1, s32 arg2) {
    lbl_801AA188[0x36 / 2] = arg1;
    lbl_801AA188[0x3E / 2] = 0;
    lbl_801AA188[0x46 / 2] = 0x64;
    lbl_801AA188[0x4E / 2] = 0;
    lbl_801AA188[0xC / 2] = 1;
    lbl_801AA188[0x38 / 2] = arg2;
    lbl_801AA188[0x40 / 2] = 0;
    lbl_801AA188[0x48 / 2] = 0x64;
    lbl_801AA188[0x50 / 2] = 0;
    lbl_801AA188[0xE / 2] = 0;
    lbl_801AA188[0x3A / 2] = 0;
    lbl_801AA188[0x42 / 2] = 0;
    lbl_801AA188[0x4A / 2] = 0x64;
    lbl_801AA188[0x52 / 2] = 0;
    lbl_801AA188[0x10 / 2] = 1;
    lbl_801AA188[0x3C / 2] = 0;
    lbl_801AA188[0x44 / 2] = 0;
    lbl_801AA188[0x4C / 2] = 0x64;
    lbl_801AA188[0x54 / 2] = 0;
    lbl_801AA188[0x12 / 2] = 1;
    lbl_801AA188[0x2C / 2] = 0;
    lbl_801AA188[0x30 / 2] = 0;
    lbl_801AA188[0x32 / 2] = arg0;
    lbl_801AA188[0x34 / 2] = 0x80;
    lbl_801AA188[0x60 / 2] = 0xD;
    lbl_801AA188[0x62 / 2] = 0xA;
    lbl_801AA188[0x64 / 2] = 0xC;
    lbl_801AA188[0x66 / 2] = 8;
    lbl_801AA188[0x68 / 2] = 0xA;
}

s32 fn_80037284(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80037358(void *, s32);
    extern void HSD_GObj_RunProcs(void);
    struct { s32 w[7]; s32 a; s32 b; s32 tail[21]; } s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80037358(&s, 0);
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern s32 fn_80037794(void *arg0, u16 arg1);
extern s32 fn_80037E70(u8 *arg0, u16 arg1);
s32 fn_80037358(Fn37358Obj *arg0, u32 arg1) {
    extern void fn_8000A300(Fn37358Obj *, void *, s32);
    extern void fn_8000A33C();
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->f24 = 0;
        if (arg0->f20 == 0) {
            fn_8000A300(arg0, (void *)fn_80037794, 0xC);
        } else {
            fn_8000A300(arg0, (void *)fn_80037E70, 0x10);
        }
        O_(0x28) = A_(0x36);
        O_(0x2A) = A_(0x3E);
        O_(0x2C) = A_(0x46);
        O_(0x2E) = A_(0x4E);
        O_(0x30) = A_(0xC) & 7;
        O_(0x32) = (A_(0xC) >> 4) & 7;
        O_(0x34) = A_(0x38);
        O_(0x36) = A_(0x40);
        O_(0x38) = A_(0x48);
        O_(0x3A) = A_(0x50);
        O_(0x3C) = A_(0xE) & 7;
        O_(0x3E) = (A_(0xE) >> 4) & 7;
        O_(0x40) = A_(0x3A);
        O_(0x42) = A_(0x42);
        O_(0x44) = A_(0x4A);
        O_(0x46) = A_(0x52);
        O_(0x48) = A_(0x10) & 7;
        O_(0x4A) = (A_(0x10) >> 4) & 7;
        O_(0x4C) = A_(0x3C);
        O_(0x4E) = A_(0x44);
        O_(0x50) = A_(0x4C);
        O_(0x52) = A_(0x54);
        O_(0x54) = A_(0x12) & 7;
        O_(0x56) = (A_(0x12) >> 4) & 7;
        O_(0x58) = A_(0x32);
        O_(0x5A) = A_(0x34);
        O_(0x5C) = B_(0x36);
        O_(0x5E) = B_(0x32);
        O_(0x60) = B_(0x38);
        O_(0x62) = B_(0x3A);
        O_(0x64) = B_(0x3C);
        O_(0x66) = A_(0x60);
        O_(0x68) = A_(0x62);
        O_(0x6A) = A_(0x64);
        O_(0x6C) = A_(0x66);
        O_(0x6E) = A_(0x68);
        O_(0x70) = B_(0x34);
        O_(0x72) = B_(0x48);
        O_(0x74) = (s16)M2C_FIELD(&lbl_801AAFF8, s32 *, 0x40);
        O_(0x76) = A_(0x0);
        B_(0x18) = 1;
        arg0->state = arg0->state + 1;
        break;
    case 1:
        if (arg0->f20 == 0) {
            fn_8000A33C();
        } else {
            fn_8000A33C();
        }
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            arg0->state = 0xF0;
            arg0->f24 = 0;
        }
        break;
    case 0xF0:
        if (arg0->f24 == 0) {
            A_(0x36) = O_(0x28);
            A_(0x3E) = O_(0x2A);
            A_(0x46) = O_(0x2C);
            A_(0x4E) = O_(0x2E);
            A_(0xC) = O_(0x30) | (O_(0x32) << 4);
            A_(0x38) = O_(0x34);
            A_(0x40) = O_(0x36);
            A_(0x48) = O_(0x38);
            A_(0x50) = O_(0x3A);
            A_(0xE) = O_(0x3C) | (O_(0x3E) << 4);
            A_(0x3A) = O_(0x40);
            A_(0x42) = O_(0x42);
            A_(0x4A) = O_(0x44);
            A_(0x52) = O_(0x46);
            A_(0x10) = O_(0x48) | (O_(0x4A) << 4);
            A_(0x3C) = O_(0x4C);
            A_(0x44) = O_(0x4E);
            A_(0x4C) = O_(0x50);
            A_(0x54) = O_(0x52);
            A_(0x12) = O_(0x54) | (O_(0x56) << 4);
            A_(0x32) = O_(0x58);
            A_(0x34) = O_(0x5A);
            B_(0x36) = O_(0x5C);
            B_(0x32) = O_(0x5E);
            B_(0x38) = O_(0x60);
            B_(0x3A) = O_(0x62);
            B_(0x3C) = O_(0x64);
            A_(0x60) = O_(0x66);
            A_(0x62) = O_(0x68);
            A_(0x64) = O_(0x6A);
            A_(0x66) = O_(0x6C);
            A_(0x68) = O_(0x6E);
            B_(0x34) = O_(0x70);
            B_(0x48) = O_(0x72);
            M2C_FIELD(&lbl_801AAFF8, s32 *, 0x40) = O_(0x74);
            fn_8002306C((u8 *)lbl_801AA12C);
            fn_80023140((u8 *)lbl_801AA188);
        }
        arg0->state = arg0->state + 1;
    case 0xF1:
        arg0->state = -1;
        M2C_FIELD(lbl_801A8D78, s32 *, 0x5C) = arg0->f24;
        M2C_FIELD(lbl_801A8D78, s32 *, 0x4C) = -1;
        break;
    }
    return 0;
}

extern char lbl_801FE06C;
s32 fn_80037794(void *arg0, u16 arg1) {
    char *s = lbl_8017E538;
    s32 *w = (s32 *)lbl_8017E538;
    char *p = (char *)arg0;
    switch (arg1) {
    case 0x100: fn_80008924(s + 0x184); break;
    case 0x1FF: break;
    case 0x01: fn_8000A720((s16 *)(p + 0x28), 0, 0x11, 1); break;
    case 0x101: fn_80008924(s + 0x198, w[*(s16 *)(p + 0x28) + 6]); break;
    case 0x02: fn_8000A720((s16 *)(p + 0x2A), 0, 0xA, 1); break;
    case 0x102: fn_80008924(s + 0x1A4, w[*(s16 *)(p + 0x2A) + 24]); break;
    case 0x03: fn_8000A720((s16 *)(p + 0x2C), 0, 0xC8, 1); break;
    case 0x103: fn_80008924(s + 0x1B0, *(s16 *)(p + 0x2C)); break;
    case 0x04: fn_8000A720((s16 *)(p + 0x2E), 0, 0x63, 1); break;
    case 0x104: fn_80008924(s + 0x1BC, *(s16 *)(p + 0x2E)); break;
    case 0x05: fn_8000A720((s16 *)(p + 0x30), 0, 7, 1); break;
    case 0x105: fn_80008924(s + 0x1C8, w[*(s16 *)(p + 0x30) + 35]); break;
    case 0x06: fn_8000A720((s16 *)(p + 0x32), 0, 7, 1); break;
    case 0x106: fn_80008924(s + 0x1D4, w[*(s16 *)(p + 0x32) + 43]); fn_80008924(&lbl_801FE06C); break;
    case 0x07: fn_8000A720((s16 *)(p + 0x34), 0, 0x11, 1); break;
    case 0x107: fn_80008924(s + 0x1E0, w[*(s16 *)(p + 0x34) + 6]); break;
    case 0x08: fn_8000A720((s16 *)(p + 0x36), 0, 0xA, 1); break;
    case 0x108: fn_80008924(s + 0x1EC, w[*(s16 *)(p + 0x36) + 24]); break;
    case 0x09: fn_8000A720((s16 *)(p + 0x38), 0, 0xC8, 1); break;
    case 0x109: fn_80008924(s + 0x1F8, *(s16 *)(p + 0x38)); break;
    case 0x0A: fn_8000A720((s16 *)(p + 0x3A), 0, 0x63, 1); break;
    case 0x10A: fn_80008924(s + 0x204, *(s16 *)(p + 0x3A)); break;
    case 0x0B: fn_8000A720((s16 *)(p + 0x3C), 0, 7, 1); break;
    case 0x10B: fn_80008924(s + 0x210, w[*(s16 *)(p + 0x3C) + 35]); break;
    case 0x0C: fn_8000A720((s16 *)(p + 0x3E), 0, 7, 1); break;
    case 0x10C: fn_80008924(s + 0x21C, w[*(s16 *)(p + 0x3E) + 43]); fn_80008924(&lbl_801FE06C); break;
    case 0x0D: fn_8000A720((s16 *)(p + 0x40), 0, 0x11, 1); break;
    case 0x10D: fn_80008924(s + 0x228, w[*(s16 *)(p + 0x40) + 6]); break;
    case 0x0E: fn_8000A720((s16 *)(p + 0x42), 0, 0xA, 1); break;
    case 0x10E: fn_80008924(s + 0x234, w[*(s16 *)(p + 0x42) + 24]); break;
    case 0x0F: fn_8000A720((s16 *)(p + 0x44), 0, 0xC8, 1); break;
    case 0x10F: fn_80008924(s + 0x240, *(s16 *)(p + 0x44)); break;
    case 0x10: fn_8000A720((s16 *)(p + 0x46), 0, 0x63, 1); break;
    case 0x110: fn_80008924(s + 0x24C, *(s16 *)(p + 0x46)); break;
    case 0x11: fn_8000A720((s16 *)(p + 0x48), 0, 7, 1); break;
    case 0x111: fn_80008924(s + 0x258, w[*(s16 *)(p + 0x48) + 35]); break;
    case 0x12: fn_8000A720((s16 *)(p + 0x4A), 0, 7, 1); break;
    case 0x112: fn_80008924(s + 0x264, w[*(s16 *)(p + 0x4A) + 43]); fn_80008924(&lbl_801FE06C); break;
    case 0x13: fn_8000A720((s16 *)(p + 0x4C), 0, 0x11, 1); break;
    case 0x113: fn_80008924(s + 0x270, w[*(s16 *)(p + 0x4C) + 6]); break;
    case 0x14: fn_8000A720((s16 *)(p + 0x4E), 0, 0xA, 1); break;
    case 0x114: fn_80008924(s + 0x27C, w[*(s16 *)(p + 0x4E) + 24]); break;
    case 0x15: fn_8000A720((s16 *)(p + 0x50), 0, 0xC8, 1); break;
    case 0x115: fn_80008924(s + 0x288, *(s16 *)(p + 0x50)); break;
    case 0x16: fn_8000A720((s16 *)(p + 0x52), 0, 0x63, 1); break;
    case 0x116: fn_80008924(s + 0x294, *(s16 *)(p + 0x52)); break;
    case 0x17: fn_8000A720((s16 *)(p + 0x54), 0, 7, 1); break;
    case 0x117: fn_80008924(s + 0x2A0, w[*(s16 *)(p + 0x54) + 35]); break;
    case 0x18: fn_8000A720((s16 *)(p + 0x56), 0, 7, 1); break;
    case 0x118: fn_80008924(s + 0x2AC, w[*(s16 *)(p + 0x56) + 43]); fn_80008924(&lbl_801FE06C); break;
    default: return 1;
    }
    return 0;
}

extern char lbl_801FE06C, lbl_801FE070, lbl_801FE078, lbl_801FE080, lbl_801FE088, lbl_801FE090, lbl_801FE098, lbl_801FE0A0, lbl_801FE0A8;
s32 fn_80037E70(u8 *arg0, u16 arg1) {
    char *s = lbl_8017E538;
    s16 *p = (s16 *)arg0;
    s32 pad[2];
    switch (arg1) {
    case 0x100:
        fn_80008924(s + 0x2b8);
        break;
    case 1:
        fn_8000A720(&p[0x58 / 2], 0, 99, 1);
        break;
    case 0x101:
        fn_80008924(s + 0x2cc, p[0x58 / 2]);
        break;
    case 2:
        fn_8000A720(&p[0x5a / 2], 0, 255, 1);
        break;
    case 0x102:
        fn_80008924(s + 0x2d8, p[0x5a / 2]);
        break;
    case 3:
        fn_8000A720(&p[0x5c / 2], 0, 6, 1);
        break;
    case 0x103:
        fn_80008924(s + 0x2e8);
        switch (p[0x5c / 2]) {
        case 0: fn_80008924(&lbl_801FE070); break;
        case 1: fn_80008924(&lbl_801FE078); break;
        case 2: fn_80008924(&lbl_801FE080); break;
        case 3: fn_80008924(&lbl_801FE088); break;
        case 4: fn_80008924(&lbl_801FE090); break;
        case 5: fn_80008924(&lbl_801FE098); break;
        case 6: fn_80008924(&lbl_801FE090); break;
        }
        break;
    case 4:
        fn_8000A720(&p[0x5e / 2], 0, 99, 1);
        break;
    case 0x104:
        fn_80008924(s + 0x2f4, p[0x5e / 2]);
        break;
    case 5:
        fn_8000A720(&p[0x60 / 2], 0, 3, 1);
        break;
    case 0x105:
        fn_80008924(s + 0x300);
        switch (p[0x60 / 2]) {
        case 0: fn_80008924(s + 0x30c); break;
        case 1: fn_80008924(s + 0x31c); break;
        case 2: fn_80008924(s + 0x32c); break;
        case 3: fn_80008924(s + 0x33c); break;
        }
        break;
    case 6:
        fn_8000A720(&p[0x62 / 2], 0, 7, 1);
        break;
    case 0x106:
        fn_80008924(s + 0x34c);
        switch (p[0x62 / 2]) {
        case 0: fn_80008924(s + 0x358); break;
        case 1: fn_80008924(s + 0x364); break;
        case 2: fn_80008924(s + 0x370); break;
        case 3: fn_80008924(&lbl_801FE0A0); break;
        case 4: fn_80008924(s + 0x37c); break;
        case 5: fn_80008924(s + 0x38c); break;
        case 6: fn_80008924(&lbl_801FE0A8); break;
        case 7: fn_80008924(s + 0x3a0); break;
        }
        break;
    case 7:
        fn_8000A720(&p[0x64 / 2], 0, 255, 1);
        break;
    case 0x107:
        fn_80008924(s + 0x3ac, p[0x64 / 2]);
        fn_80008924(&lbl_801FE06C, p[0x64 / 2]);
        break;
    case 8:
        fn_8000A720(&p[0x66 / 2], 0, 255, 1);
        break;
    case 0x108:
        fn_80008924(s + 0x3bc, p[0x66 / 2]);
        break;
    case 9:
        fn_8000A720(&p[0x68 / 2], 0, 255, 1);
        break;
    case 0x109:
        fn_80008924(s + 0x3d0, p[0x68 / 2]);
        break;
    case 10:
        fn_8000A720(&p[0x6a / 2], 0, 255, 1);
        break;
    case 0x10a:
        fn_80008924(s + 0x3e4, p[0x6a / 2]);
        break;
    case 11:
        fn_8000A720(&p[0x6c / 2], 0, 255, 1);
        break;
    case 0x10b:
        fn_80008924(s + 0x3f8, p[0x6c / 2]);
        break;
    case 12:
        fn_8000A720(&p[0x6e / 2], 0, 255, 1);
        break;
    case 0x10c:
        fn_80008924(s + 0x40c, p[0x6e / 2]);
        fn_80008924(&lbl_801FE06C);
        break;
    case 13:
        fn_8000A720(&p[0x70 / 2], 0, 99, 1);
        break;
    case 0x10d:
        fn_80008924(s + 0x420, p[0x70 / 2]);
        break;
    case 14:
        if (fn_8000A720(&p[0x72 / 2], 0, 1, 1) != 0) {
            if (p[0x72 / 2] == 0) {
                fn_8000A1C4(0, 0);
            } else {
                fn_8000A1C4(0, 3);
            }
        }
        break;
    case 0x10e:
        fn_80008924(s + 0x434, p[0x72 / 2]);
        fn_80008924(&lbl_801FE06C);
        break;
    case 15:
        fn_8000A720(&p[0x74 / 2], 0, 99, 1);
        break;
    case 0x10f:
        fn_80008924(s + 0x448, p[0x74 / 2]);
        break;
    case 16:
        if (fn_8000A720(&p[0x76 / 2], 0, 99, 1) != 0) {
            lbl_801AA188[0] = p[0x76 / 2];
        }
        break;
    case 0x110:
        fn_80008924(s + 0x45c, p[0x76 / 2]);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

void fn_80038488() {
    lbl_801AA188[0x2B] = 1;
    lbl_801AA188[0x2C] = 1;
    lbl_801AA188[0x2D] = 0;
    lbl_801AA188[0x2E] = 0;
    lbl_801AA188[0x2F] = 1;
}

s32 fn_800384B0(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80038584(void *, s32);
    extern void HSD_GObj_RunProcs(void);
    S384B0 s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80038584(&s, 0);
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

s32 fn_80038584(u8 *arg0, u32 arg1) {
    extern void fn_80038740();
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8D78[];
    extern s16 lbl_801AA188[];
    extern void fn_8000A33C();
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x24) = 0;
        switch (*(s32 *)(arg0 + 0x20)) {
        case 0:
            fn_8000A300(arg0, (s32)fn_80038740, 4);
            break;
        case 1:
            fn_8000A300(arg0, (s32)fn_80038740, 5);
            break;
        case 2:
            fn_8000A300(arg0, (s32)fn_80038740, 4);
            break;
        }
        *(s16 *)(arg0 + 0x28) = lbl_801AA188[0x2B];
        *(s16 *)(arg0 + 0x2A) = lbl_801AA188[0x2C];
        *(s16 *)(arg0 + 0x2C) = lbl_801AA188[0x2D];
        *(s16 *)(arg0 + 0x2E) = lbl_801AA188[0x2E];
        *(s16 *)(arg0 + 0x30) = lbl_801AA188[0x2F];
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        fn_8000A33C();
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x24) = 0;
        }
        break;
    case 0xF0:
        if (*(s32 *)(arg0 + 0x24) == 0) {
            lbl_801AA188[0x2B] = *(s16 *)(arg0 + 0x28);
            lbl_801AA188[0x2C] = *(s16 *)(arg0 + 0x2A);
            lbl_801AA188[0x2D] = *(s16 *)(arg0 + 0x2C);
            lbl_801AA188[0x2E] = *(s16 *)(arg0 + 0x2E);
            lbl_801AA188[0x2F] = *(s16 *)(arg0 + 0x30);
        }
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1:
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x24);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

extern char lbl_801FE06C, lbl_801FE0B0, lbl_801FE0B8, lbl_801FE0C0, lbl_801FE0C4, lbl_801FE0CC, lbl_801FE0D4;
s32 fn_80038740(char *p, u16 cmd) {
    char buf[264];
    char *s = lbl_8017E538;
    s32 *w = (s32 *)lbl_8017E538;
    s32 v;
    switch (cmd) {
    case 0x100:
        fn_80008924(s + 0x4ac);
        break;
    case 1:
        fn_8000A720((s16 *)(p + 0x28), 0, 4, 1);
        break;
    case 0x101:
        fn_80008924(s + 0x4c0, w[*(s16 *)(p + 0x28)]);
        break;
    case 2:
        if (fn_8000A720((s16 *)(p + 0x2a), 0, 0x63, 1)) {
            *(s16 *)(p + 0x30) = *(s16 *)(p + 0x2a);
        }
        break;
    case 0x102:
        fn_80008924(&lbl_801FE0B0);
        switch (*(s16 *)(p + 0x28)) {
        case 0:
        case 4:
            v = *(s16 *)(p + 0x2a);
            fn_80008924(&lbl_801FE0B8, v);
            break;
        case 1:
            v = *(s16 *)(p + 0x2a);
            if (v < 0x12) {
                fn_80008924(&lbl_801FE0C0, w[v + 6]);
            } else {
                fn_80008924(&lbl_801FE0B8, v);
            }
            break;
        case 2:
            v = *(s16 *)(p + 0x2a);
            if ((s16)v == 0) {
                fn_80008924(&lbl_801FE0C4);
            } else {
                fn_80008924(&lbl_801FE0B8, v);
            }
            break;
        case 3:
            v = *(s16 *)(p + 0x2a);
            if (v < 0x12) {
                fn_80008924(&lbl_801FE0C0, w[v + 6]);
            } else {
                fn_80008924(&lbl_801FE0B8, v);
            }
            break;
        }
        break;
    case 3:
        fn_8000A720((s16 *)(p + 0x2e), 0, 0x63, 1);
        break;
    case 0x103:
        switch (*(s16 *)(p + 0x28)) {
        case 1:
            fn_80008924(s + 0x4cc, w[*(s16 *)(p + 0x2e) + 0x18]);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        default:
            fn_80008924(s + 0x4d8, *(s16 *)(p + 0x2e));
            break;
        }
        break;
    case 4:
        fn_8000A864((s16 *)(p + 0x2c), 0, 0x3e7, 1);
        break;
    case 0x104:
        fn_80008924(s + 0x4e8, *(s16 *)(p + 0x2c));
        fn_80008924(&lbl_801FE06C);
        break;
    case 5:
        fn_8000A720((s16 *)(p + 0x30), 0, 0x63, 1);
        break;
    case 0x105:
        fn_80008924(&lbl_801FE0CC);
        v = *(s16 *)(p + 0x30);
        if (v < 0x12) {
            fn_80008924(&lbl_801FE0C0, w[v + 6]);
        } else {
            fn_80008924(&lbl_801FE0B8, v);
        }
        break;
    case 0x1ff:
        fn_80036D40(buf, *(s16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2e), *(s16 *)(p + 0x2c), &lbl_801FE0D4);
        fn_80008924(s + 0x4f4, buf);
        break;
    default:
        return 1;
    }
    return 0;
}

s32 fn_80038A74(s32 arg0) {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_80038B48(void *, s32);
    extern void HSD_GObj_RunProcs(void);
    S38A74 s;

    s.a = 0;
    s.b = arg0;
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_80038B48(&s, 0);
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *(u32 *)(lbl_801A8D78 + 0x3C) = *(u32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern s32 fn_80038D50(u8 *, u16);
s32 fn_80038B48(Obj38B48 *arg0, u32 arg1) {
    f32 f;
    void *p = arg0;
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0->state) {
    case 0:
        arg0->f24 = 0;
        fn_8000A300(p, (s32)fn_80038D50, 0xF);
        arg0->h28 = *(s32 *)(lbl_801A8C14 + 0);
        arg0->h2A = *(s32 *)(lbl_801A8C14 + 4);
        arg0->h2C = lbl_801A8C14[8];
        arg0->h2E = lbl_801A8C14[9];
        f = 57.295776f * *(f32 *)(lbl_801A8C14 + 0xC);
        arg0->h30 = (f > 0.0f) ? (s32)(f + 0.5f) : (s32)(f - 0.5f);
        arg0->h32 = lbl_801A8C14[0x10];
        arg0->h34 = lbl_801A8C14[0x11];
        arg0->h36 = (s8)lbl_801A8C14[0x12];
        arg0->h38 = (s8)lbl_801A8C14[0x13];
        arg0->h3A = (s8)lbl_801A8C14[0x14];
        arg0->h3C = lbl_801A8C14[0x15];
        arg0->h3E = lbl_801A8C14[0x16];
        arg0->h40 = lbl_801A8C14[0x17];
        arg0->h42 = lbl_801A8C14[0x18];
        arg0->h44 = lbl_801A8C14[0x19];
        arg0->h46 = lbl_801A8C14[0x1A];
        arg0->h48 = lbl_801A8C14[0x1B];
        arg0->h4A = lbl_801A8C14[0x1C];
        arg0->h4C = lbl_801A8C14[0x1D];
        arg0->state += 1;
        break;
    case 1:
        fn_8000A33C(p);
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            arg0->state = 0xF0;
            arg0->f24 = 0;
        }
        break;
    case 0xF0:
        fn_80009920(lbl_801A8C14);
        arg0->state += 1;
    case 0xF1:
        arg0->state = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = arg0->f24;
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

s32 fn_80038D50(u8 *arg0, u16 arg1) {
    extern f32 lbl_80200654;
    extern u8 lbl_801FB1DC[];
    u8 *p;
    char *s = lbl_8017E538;
    s32 i;
    u8 e, a, b, c, d;
    switch (arg1) {
    case 0x100:
        fn_80008924(s + 0x50C);
        break;
    case 1:
        if (fn_8000A720((s16 *)(arg0 + 0x28), 0, 0xFF, 1)) {
            *(s32 *)lbl_801A8C14 = *(s16 *)(arg0 + 0x28);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x101:
        fn_80008924(s + 0x524, *(s16 *)(arg0 + 0x28));
        break;
    case 2:
        if (fn_8000A720((s16 *)(arg0 + 0x2A), 0, 0xFF, 1)) {
            *(s32 *)(lbl_801A8C14 + 4) = *(s16 *)(arg0 + 0x2A);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x102:
        fn_80008924(s + 0x538, *(s16 *)(arg0 + 0x2A));
        fn_80008924(&lbl_801FE06C);
        break;
    case 3:
        if (fn_8000A720((s16 *)(arg0 + 0x2C), 0, 0xFF, 1)) {
            lbl_801A8C14[8] = *(s16 *)(arg0 + 0x2C);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x103:
        fn_80008924(s + 0x54C, *(s16 *)(arg0 + 0x2C));
        break;
    case 4:
        if (fn_8000A720((s16 *)(arg0 + 0x2E), 0, 0xFF, 1)) {
            lbl_801A8C14[9] = *(s16 *)(arg0 + 0x2E);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x104:
        fn_80008924(s + 0x560, *(s16 *)(arg0 + 0x2E));
        break;
    case 5:
        if (fn_8000A720((s16 *)(arg0 + 0x30), 0, 0xFF, 1)) {
            f32 t = *(s16 *)(arg0 + 0x30);
            *(f32 *)(lbl_801A8C14 + 0xC) = lbl_80200654 * t;
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x105:
        fn_80008924(s + 0x574, *(s16 *)(arg0 + 0x30));
        fn_80008924(&lbl_801FE06C);
        break;
    case 6:
        if (fn_8000A720((s16 *)(arg0 + 0x32), 0, 0xFF, 1)) {
            lbl_801A8C14[0x10] = *(s16 *)(arg0 + 0x32);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x106:
        fn_80008924(s + 0x588, *(s16 *)(arg0 + 0x32));
        break;
    case 7:
        if (fn_8000A720((s16 *)(arg0 + 0x34), 0, 0xFF, 1)) {
            lbl_801A8C14[0x11] = *(s16 *)(arg0 + 0x34);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x107:
        fn_80008924(s + 0x59C, *(s16 *)(arg0 + 0x34));
        break;
    case 8:
        if (fn_8000A720((s16 *)(arg0 + 0x36), 0, 0xFF, 1)) {
            *(s8 *)(lbl_801A8C14 + 0x12) = *(s16 *)(arg0 + 0x36);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x108:
        fn_80008924(s + 0x5B0, *(s16 *)(arg0 + 0x36));
        break;
    case 9:
        if (fn_8000A720((s16 *)(arg0 + 0x38), 0, 0xFF, 1)) {
            *(s8 *)(lbl_801A8C14 + 0x13) = *(s16 *)(arg0 + 0x38);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x109:
        fn_80008924(s + 0x5C4, *(s16 *)(arg0 + 0x38));
        break;
    case 10:
        if (fn_8000A720((s16 *)(arg0 + 0x3A), 0, 0xFF, 1)) {
            *(s8 *)(lbl_801A8C14 + 0x14) = *(s16 *)(arg0 + 0x3A);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10A:
        fn_80008924(s + 0x5D8, *(s16 *)(arg0 + 0x3A));
        fn_80008924(&lbl_801FE06C);
        break;
    case 11:
        if (fn_8000A720((s16 *)(arg0 + 0x44), 0, 0xFF, 1)) {
            lbl_801A8C14[0x19] = *(s16 *)(arg0 + 0x44);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10B:
        fn_80008924(s + 0x5EC, *(s16 *)(arg0 + 0x44));
        break;
    case 12:
        if (fn_8000A720((s16 *)(arg0 + 0x46), 0, 0xFF, 1)) {
            lbl_801A8C14[0x1A] = *(s16 *)(arg0 + 0x46);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10C:
        fn_80008924(s + 0x600, *(s16 *)(arg0 + 0x46));
        break;
    case 13:
        if (fn_8000A720((s16 *)(arg0 + 0x48), 0, 0xFF, 1)) {
            lbl_801A8C14[0x1B] = *(s16 *)(arg0 + 0x48);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10D:
        fn_80008924(s + 0x614, *(s16 *)(arg0 + 0x48));
        break;
    case 14:
        if (fn_8000A720((s16 *)(arg0 + 0x4A), 0, 0xFF, 1)) {
            lbl_801A8C14[0x1C] = *(s16 *)(arg0 + 0x4A);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10E:
        fn_80008924(s + 0x628, *(s16 *)(arg0 + 0x4A));
        fn_80008924(&lbl_801FE06C);
        break;
    case 15:
        if (fn_8000A720((s16 *)(arg0 + 0x4C), 0, 0xFF, 1)) {
            lbl_801A8C14[0x1D] = *(s16 *)(arg0 + 0x4C);
            fn_80009974(lbl_801A8C14);
        }
        break;
    case 0x10F:
        fn_80008924(s + 0x63C, *(s16 *)(arg0 + 0x4C));
        break;
    case 0x1FF:
        fn_80008924(&lbl_801FE06C);
        for (i = 0; i < 4; i++) {
            fn_8000A130((char *)lbl_801A8C74 + (i << 6));
            p = lbl_801FB1DC + (u8)i * 0x44;
            e = p[0x18];
            a = p[0x1A];
            b = p[0x1B];
            c = p[0x1C];
            d = p[0x1D];
            fn_80008924(s + 0x650, (s8)e, (s8)p[0x19]);
            fn_80008924(s + 0x650, (s8)a, (s8)b);
            fn_80008924(s + 0x660, c, d);
        }
        break;
    default:
        return 1;
    }
    return 0;
}
