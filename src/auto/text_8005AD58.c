/* 0x8005AD58-0x8005C244. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/os.h"

extern s32 fn_800C045C(s32);
extern u32 HSD_Rand();
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
s32 fn_800083E8(s32 n);
s32 fn_8005B840(s32 arg0);
s32 fn_8005BEE8(s32 arg0);
s32 fn_8005C084(s32 arg0);
s32 fn_800E8ADC(void);
extern u8 lbl_80180DC8[];
extern char lbl_801FE530;
typedef struct DebugMenu {
    u8 pad0[0x24];
    s16 sysMode;
    s16 subMode;
    s16 country;
    s16 language;
    s16 fileMode;
    s16 debug;
} DebugMenu;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_8001A3C4(s32, s32);
extern s32 fn_8008E470();
extern void fn_800BF6CC(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_80007178(void);
void fn_8000726C(void);
void fn_80007420(void);
void fn_80007564(void);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800082A8(void);
void fn_80008310(s32 a, s32 b);
s32 fn_800083E8(s32 arg0);
void fn_800085D0();
void fn_80009DF8(void);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
void fn_8000B108(s32 arg0);
s32 fn_8000D294(void);
s32 fn_8000D9F0(s32 arg0, s32 arg1);
s32 fn_8000DE60(void *arg0, s32 flags);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
void fn_8002354C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void fn_8002FBC8(void);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
extern void fn_8002FBC8();
void fn_800245C0(s32 a, s32 b);
extern s32 fn_800083E8(s32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
void fn_8002FBC8(void);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern s32 fn_8000E06C(void *, s32);
extern char lbl_801A8760[];
extern u8 lbl_801A8C74[][0x40];
extern s16 lbl_801AA188[];
extern char lbl_801FE488, lbl_801FE490, lbl_801FE498, lbl_801FE4A0, lbl_801FE4A8, lbl_801FE4B0;
extern char lbl_801FE4B8, lbl_801FE4C0, lbl_801FE4C8, lbl_801FE4D0, lbl_801FE4D8, lbl_801FE4E0;
extern char lbl_801FE4E8, lbl_801FE4F0, lbl_801FE4F8, lbl_801FE500, lbl_801FE508, lbl_801FE510;
extern char lbl_801FE518, lbl_801FE520, lbl_801FE528, lbl_801FE534, lbl_801FE53C;
extern char lbl_801FE544, lbl_801FE54C;
s32 fn_80008924(const char *fmt, ...);
s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void fn_8005AB14();
void fn_8005AC58();
void fn_8000C424(void);
void fn_8000B88C(s32 arg0);
void fn_8000B5C8(void);
s32 fn_80007B18(void *arg0);
s32 fn_80007B64(s32 arg0);
int fn_8000865C(void);
s32 fn_8000C738(void);
void fn_8000A130(char *arg0);
static inline void setCountry(s32 country) {
    *(s32 *)(lbl_801A8D78 + 0x1364) = country;
    fn_8005AB14(lbl_801AA12C);
    fn_8005AC58(lbl_801AA12C);
}

static inline void setLanguage(s32 language) {
    *(s32 *)(lbl_801A8D78 + 0x1368) = language;
}

static inline void dispSystemInfo(void) {
    OSCalendarTime td;
    s32 i;

    fn_80008924(&lbl_801FE530);
    fn_8000B5C8();
    fn_80008924("MEMORY : %d %d\n", fn_80007B64((s32)lbl_801A8760), fn_80007B18(lbl_801A8760));
    fn_80008924("TASK   : %d\n", fn_8000865C());
    fn_80008924("FCACHE : %d\n", fn_8000C738());
    for (i = 0; i < 4; i++) {
        fn_8000A130((char *)lbl_801A8C74[i]);
    }
    OSTicksToCalendarTime(OSGetTime(), &td);
    fn_80008924("%4d/%2d/%2d(%d) %2d:%2d:%2d %3d%3d\n", td.year, td.mon + 1, td.mday, td.wday, td.hour, td.min, td.sec, td.msec, td.usec);
}

s32 fn_8005AD58(u8 *arg0, u16 arg1) {
    DebugMenu *menu = (DebugMenu *)arg0;

    switch (arg1) {
    case 0x100:
        fn_80008924("    START MENU\n\n");
        break;
    case 1:
        fn_8000A720(&menu->sysMode, 0, 10, 1);
        *(s32 *)(lbl_801A8D78 + 0x44) = menu->sysMode;
        break;
    case 0x101:
        fn_80008924("SYS MODE  ");
        switch (menu->sysMode) {
        case 0: fn_80008924(&lbl_801FE488); break;
        case 1: fn_80008924(&lbl_801FE490); break;
        case 2: fn_80008924("OPENING\n"); break;
        case 3: fn_80008924(&lbl_801FE498); break;
        case 4: fn_80008924(&lbl_801FE4A0); break;
        case 5: fn_80008924(&lbl_801FE4A8); break;
        case 6: fn_80008924(&lbl_801FE4B0); break;
        case 7: fn_80008924(&lbl_801FE4B8); break;
        case 8: fn_80008924(&lbl_801FE4C0); break;
        case 9: fn_80008924(&lbl_801FE4C8); break;
        case 10: fn_80008924(&lbl_801FE4D0); break;
        }
        break;
    case 2:
        switch (menu->sysMode) {
        case 9:
            fn_8000A720(&menu->subMode, 0, 10, 1);
            break;
        }
        break;
    case 0x102:
        fn_80008924("SUB MODE  ");
        switch (menu->sysMode) {
        case 9:
            switch (menu->subMode) {
            case 0: fn_80008924(&lbl_801FE4D8); break;
            case 1: fn_80008924(&lbl_801FE4E0); break;
            case 2: fn_80008924(&lbl_801FE4E8); break;
            case 3: fn_80008924(&lbl_801FE4F0); break;
            case 4: fn_80008924(&lbl_801FE4F8); break;
            case 5: fn_80008924(&lbl_801FE500); break;
            case 6: fn_80008924(&lbl_801FE508); break;
            case 7: fn_80008924(&lbl_801FE510); break;
            case 8: fn_80008924(&lbl_801FE518); break;
            case 9: fn_80008924(&lbl_801FE520); break;
            case 10: fn_80008924(&lbl_801FE528); break;
            }
            break;
        default:
            fn_80008924("--------\n");
            break;
        }
        fn_80008924(&lbl_801FE530);
        break;
    case 3:
        if (fn_8000A720(&menu->country, 0, 3, 1)) {
            setCountry(menu->country);
        }
        break;
    case 0x103:
        fn_80008924("COUNTRY   ");
        switch (menu->country) {
        case 0: fn_80008924(&lbl_801FE534); break;
        case 1: fn_80008924(&lbl_801FE53C); break;
        case 2: fn_80008924(&lbl_801FE544); break;
        case 3: fn_80008924(&lbl_801FE54C); break;
        }
        break;
    case 4:
        if (fn_8000A720(&menu->language, 0, 1, 1)) {
            setLanguage(menu->language);
        }
        break;
    case 0x104:
        fn_80008924("LANGUAGE  ");
        switch (menu->language) {
        case 0: fn_80008924("JAPANESE\n"); break;
        case 1: fn_80008924("ENGLISH\n"); break;
        }
        break;
    case 5:
        if (fn_8000A720(&menu->fileMode, 0, 2, 1)) {
            fn_8000C424();
            fn_8000B88C(menu->fileMode);
        }
        break;
    case 0x105:
        fn_80008924("FILEMODE  ");
        switch (menu->fileMode) {
        case 0: fn_80008924("PC READ\n"); break;
        case 1: fn_80008924("DVD READ\n"); break;
        case 2: fn_80008924("ROM READ\n"); break;
        }
        break;
    case 6:
        fn_8000A720(&menu->debug, 0, 99, 1);
        lbl_801AA188[0] = menu->debug;
        break;
    case 0x106:
        fn_80008924("DEBUG     %d\n", menu->debug);
        break;
    case 0x1FF: {
        OSCalendarTime td;
        s32 i;

        fn_80008924(&lbl_801FE530);
        fn_8000B5C8();
        fn_80008924("MEMORY : %d %d\n", fn_80007B64((s32)lbl_801A8760), fn_80007B18(lbl_801A8760));
        fn_80008924("TASK   : %d\n", fn_8000865C());
        fn_80008924("FCACHE : %d\n", fn_8000C738());
        for (i = 0; i < 4; i++) {
            fn_8000A130((char *)lbl_801A8C74[i]);
        }
        OSTicksToCalendarTime(OSGetTime(), &td);
        fn_80008924("%4d/%2d/%2d(%d) %2d:%2d:%2d %3d%3d\n", td.year, td.mon + 1, td.mday, td.wday, td.hour, td.min, td.sec, td.msec, td.usec);
        break;
    }
    default:
        return 1;
    }
    return 0;
}

extern u8 lbl_80180DC8[];
extern char lbl_801FE530;
s32 fn_8005B34C(s32 *w, u32 arg1) {
    u8 *b = lbl_80180DC8;
    if (arg1 != 0) {
        if (arg1 & 1) {
            w[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (w[0]) {
    case 0:
        w[1] = 0;
        w[2] = 0;
        w[3] = 0;
        w[0]++;
    case 1:
        switch (w[3]) {
        case 0:
            if (fn_8000DE60(b + 0x160, 2) >= 0) w[3]++;
            break;
        case 1:
            if (fn_8000DE60(b + 0x174, 2) >= 0) w[3]++;
            break;
        case 2:
            if (fn_8000DE60(b + 0x188, 2) >= 0) w[3]++;
            break;
        case 3:
            fn_8008E470(0, 0);
            fn_8001A3C4((s32)(b + 0x19C), 0x10800);
            fn_800BF6CC((s32)(b + 0x1A8), 0);
            fn_800BF6CC((s32)(b + 0x1B8), 1);
            fn_8000E338(-1);
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 2:
        switch (w[3]) {
        case 0:
            if (fn_8000D9F0((s32)(b + 0x1C8), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 3:
        switch (w[3]) {
        case 0:
            if (fn_8000D9F0((s32)(b + 0x1DC), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 4:
        switch (w[3]) {
        case 0:
            if (fn_8000D9F0((s32)(b + 0x1F0), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 5:
        switch (w[3]) {
        case 0:
            if (fn_8000D9F0((s32)(b + 0x204), 0x200) >= 0) w[3]++;
            break;
        case 1:
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 6:
        switch (w[3]) {
        case 0:
            if (fn_8000D9F0((s32)(b + 0x21C), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            fn_8000E06C(b + 0x21C, 4);
            w[3] = 0;
            w[0] = 0xB;
            break;
        }
        break;
    case 0xB:
        if (*(s32 *)(lbl_801A8D78 + 0x54) != 0) {
            w[0] = 0xC;
    case 0xC:
            if (w[2] > 0x78 && (lbl_801A8C34[10] & 0x1100)) {
                w[0] = 0xF0;
            }
            if (w[2] > 0x168) {
                w[0] = 0xF0;
            }
        }
        break;
    case 0xF0:
        if (*(s32 *)(lbl_801A8D78 + 0x54) != 0) {
            *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
            w[0] = 0xF1;
    case 0xF1:
            fn_8008F00C();
            fn_8008E740(-1);
            fn_800085D0(w);
        }
        break;
    }
    if (w[0] < 0xF0) {
        fn_800A73DC(-1);
        fn_800A7B30(0x13);
        fn_800A76F0(0x10, 0x48);
        fn_800A71CC(0x20, 0x20);
        fn_800A6BB0((char *)b + 0x230);
        fn_800A6BB0(&lbl_801FE530);
        fn_800A71CC(0x16, 0x18);
        fn_800A6BB0((char *)b + 0x250);
        fn_800A6BB0((char *)b + 0x27C);
        fn_800A6BB0((char *)b + 0x294);
        fn_800A6BB0((char *)b + 0x2B4);
        fn_800A6BB0((char *)b + 0x2E8);
        fn_800A6BB0((char *)b + 0x314);
        fn_800A6BB0((char *)b + 0x33C);
        fn_800A6BB0((char *)b + 0x368);
        fn_800A6BB0(&lbl_801FE530);
        fn_800A71CC(0x1C, 0x1C);
        fn_800A6BB0((char *)b + 0x390);
        fn_800A7A8C(-4);
        fn_800A7A8C(-0x31);
    }
    w[2]++;
    return 0;
}

s32 fn_8005B840(s32 arg0) {
    extern void fn_8005B34C(void);
    extern void fn_8000709C(void);
    extern void fn_800070DC(void);
    extern void fn_80007108(void);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_80007420(s32);
    extern void fn_80007564(void);
    extern void fn_800082A8(void);
    extern void fn_80008310(s32, s32);
    extern void fn_800083E8(s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern void fn_8000EDFC(s32, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);
    s32 *a;
    u32 *c;

    switch (arg0) {
    case 1:
        break;
    case 0:
        *(s32 *)(lbl_801A8D78 + 0x54) = 0;
        *fn_80007F88(5, fn_8005B34C, 0x14) = 0;
        *(s32 *)(lbl_801A8D78 + 0x54) = 1;
        break;
    }
    fn_800A3C58(0x100, 1);
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    a = (s32 *)(lbl_801A8D78 + 0x4C);
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    c = (u32 *)(lbl_801A8D78 + 0x3C);
    while (*a >= 0) {
        *c = HSD_PadGetRawQueueCount();
        while (*c != 0) {
            fn_80009DF8();
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *c = *c - 1;
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *c = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    fn_8000EDFC(0xFF, 0x10000);
    return *a;
}

extern u8 lbl_80178CC0[];
extern u8 lbl_80178CD0[];
extern f32 lbl_80200B30, lbl_80200B34, lbl_80200B38, lbl_80200B3C;
s32 fn_8005B9A8(s32 *p, u32 arg1) {
    typedef struct { s16 v[7]; } A7;
    typedef struct { s16 v[12]; } B12;
    A7 a;
    B12 b;
    s32 s0, s1, s2;
    s32 t;
    u8 *g;
    extern void fn_8002FBC8();
    extern void fn_800B1ACC(s16);
    extern u8 fn_800B1C88(void);
    if (arg1 != 0) {
        if (arg1 & 1) {
            p[0] = 0xD;
            return 1;
        }
        return 0;
    }
    switch (p[0]) {
    case 0:
        a = *(A7 *)lbl_80178CC0;
        b = *(B12 *)lbl_80178CD0;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x0) = 1;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) = 1;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x14) = 3;
        *(s32 *)((u8 *)&lbl_801AAFF8 + 0x50) = 0xFF;
        s0 = a.v[(u32)((u16)HSD_Rand() * 7) >> 16];
        HSD_Rand();
        s1 = b.v[(u32)((u16)HSD_Rand() * 12) >> 16];
        s2 = b.v[(u32)((u16)HSD_Rand() * 12) >> 16];
        t = ((u16)HSD_Rand() << 6) / 0x10000;
        if (t == 1 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 4)) s1 = 7;
        if (t == 2 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 8)) s1 = 4;
        if (t == 3 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 1)) s1 = 9;
        if (t == 4 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 2)) s1 = 0xF;
        if (t == 5 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 0x10)) s1 = 5;
        t = ((u16)HSD_Rand() << 6) / 0x10000;
        if (t == 6 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 4)) s2 = 7;
        if (t == 7 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 8)) s2 = 4;
        if (t == 8 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 1)) s2 = 9;
        if (t == 9 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 2)) s2 = 0xF;
        if (t == 10 && (*(u32 *)((u8 *)lbl_801AA12C + 0x24) & 0x10)) s2 = 5;
        while (s1 == s2) {
            s2 = b.v[(u32)((u16)HSD_Rand() * 12) >> 16];
        }
        fn_8002354C(s0, s1, 0, s2, 1, 2);
        fn_8002FBC8(0);
        g = (u8 *)&lbl_801AAFF8;
        *(s32 *)(g + 0x44) = s0;
        fn_8003CE54(0, 0x10, s1, 0, 0, 0x4B, 0);
        fn_8003CE54(1, 0x10, s2, 1, 0, 0x4B, 0);
        *(u32 *)(*(u8 **)(g + 0x668) + 0x11C) |= 2;
        *(u32 *)(*(u8 **)(g + 0x66C) + 0x11C) |= 2;
        fn_800B1B6C(0, lbl_80200B30, lbl_80200B34, lbl_80200B38);
        fn_800B1B6C(1, lbl_80200B34, lbl_80200B34, lbl_80200B34);
        fn_800B1A68(0, 4);
        p[2] = 0;
        p[3] = 0;
        p[0]++;
    case 1:
        p[2]++;
        fn_800B1C88();
        if (!(*(u32 *)&lbl_801AAFF8 & 0x81)) {
            p[3]++;
            if (p[3] > 0x1E && (lbl_801A8C34[10] & 0x1000)) {
                *(s32 *)(lbl_801A8D78 + 0x44) = 3;
                fn_800B1B6C(0, lbl_80200B34, lbl_80200B30, lbl_80200B3C);
                fn_800B1B6C(1, lbl_80200B34, lbl_80200B34, lbl_80200B34);
                fn_800B1ACC(0);
                fn_800B1A68(0, 0);
                p[0] = 0xB;
            }
        }
        break;
    case 0xB:
        if (fn_800B1C88() & 1) {
            p[0]++;
        }
        break;
    case 0xC:
        p[0]++;
        fn_800083E8(1);
        break;
    case 0xD:
        p[0]++;
        break;
    case 0xE:
        p[0]++;
        break;
    case 0xF:
        p[0]++;
        break;
    case 0x10:
        p[0]++;
        break;
    case 0x11:
        p[0] = 0xF0;
        break;
    case 0xF0:
        p[0] = 0xF1;
        break;
    case 0xF1:
        if (*(s32 *)(lbl_801A8D78 + 0x44) != 3) {
            *(s32 *)(lbl_801A8D78 + 0x44) = 1;
        }
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        fn_800085D0(p);
        break;
    }
    return 0;
}

s32 fn_8005BEE8(s32 arg0) {
    extern void fn_8000B108(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_8005C244(s32);
    extern void fn_8005B9A8(void);
    extern s32 *fn_80007F88(s32, void *, s32);
    extern void fn_8006BDA8(s32);
    extern s32 fn_800E8ADC(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fn_80009DF8(void);
    extern void fn_80008310(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void fn_80007108(void);
    extern void fn_8000D294(s32);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_800083E8(s32);
    extern void fn_800082A8(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *p;
    s32 *res;
    s32 *cnt;

    fn_8000B108(0);
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    fn_8000AC94(1);
    fn_80007420(0);
    fn_8000709C();
    switch (arg0) {
    case 0:
        fn_8005C244(0);
        break;
    case 1:
        p = fn_80007F88(5, fn_8005B9A8, 0x10);
        *p = 0;
        fn_8006BDA8(0);
        break;
    }
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *(s32 *)(g + 0x4C) = 0;
    cnt = (s32 *)(g + 0x3C);
    *(s32 *)(g + 0x50) = 0;
    while (*res >= 0) {
        if (fn_800E8ADC() == 0) {
            *cnt = HSD_PadGetRawQueueCount();
            while ((u32)*cnt != 0) {
                fn_80009DF8();
                fn_80008310(0, 5);
                HSD_GObj_RunProcs();
                fn_80008310(5, 0x19);
                *cnt = *cnt - 1;
            }
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *(s32 *)(g + 0x3C) = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

s32 fn_8005C084(s32 arg0) {
    extern void fn_80007420(s32);
    extern void fn_8000B108(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void fn_8000709C(void);
    extern void fn_800245C0(s32, s32);
    extern s32 fn_800E8ADC(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fn_80009DF8(void);
    extern void fn_80008310(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void fn_80007108(void);
    extern void fn_8000D294(s32);
    extern void fn_80007178(void);
    extern void fn_8000726C(void);
    extern void fn_800083E8(s32);
    extern void fn_800082A8(void);
    extern void fn_8006BEF8(s32);
    extern void fn_800C045C(s32);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *res;
    u32 *cnt;
    fn_8000B108(0);
    *(s32 *)&lbl_801AAFF8 = 1;
    if (arg0 >= 0) {
        lbl_801AAFF8.f10 = arg0;
    }
    g = (u8 *)&lbl_801AAFF8;
    *(s32 *)(g + 0x14) = 4;
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    if (*(s32 *)(g + 0x10) == 4) {
        fn_8000AC94(3);
    } else {
        fn_8000AC94(2);
    }
    fn_80007420(0);
    fn_8000709C();
    fn_800245C0(8, 1);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    cnt = (u32 *)(g + 0x3C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    while (*res >= 0) {
        if (fn_800E8ADC() == 0) {
            *cnt = HSD_PadGetRawQueueCount();
            while (*cnt != 0) {
                fn_80009DF8();
                fn_80008310(0, 5);
                HSD_GObj_RunProcs();
                fn_80008310(5, 0x19);
                *cnt = *cnt - 1;
            }
        }
        fn_80007108();
        fn_8000D294(0);
        fn_80007178();
        *(u32 *)(g + 0x3C) = 0;
        fn_80009DF8();
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_8000726C();
        fn_800083E8(8);
    }
    fn_800082A8();
    fn_8006BEF8(0);
    if (lbl_801AA12C[0xE] != 0) {
        fn_800C045C(1);
    }
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}
