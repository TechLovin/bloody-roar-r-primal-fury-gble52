/* 0x8005AD58-0x8005C244. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "dolphin/os.h"

extern s32 mcRunSave(s32);
extern u32 HSD_Rand();
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
s32 taskSendAll(s32 n);
s32 fn_8005B840(s32 arg0);
s32 fn_8005BEE8(s32 arg0);
s32 fn_8005C084(s32 arg0);
s32 movieGetState(void);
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
extern s32 txgLoad(s32, s32);
extern s32 sndLoadCommonBanks();
extern void mcLoadTexture(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
s32 *taskCreate(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameInit(void);
void frameExit(void);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
s32 taskSendAll(s32 arg0);
void taskDelete();
void padUpdate(void);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
void dbgReportStats(s32 arg0);
s32 fileUpdate(void);
s32 fileReqLoadAram(s32 arg0, s32 arg1);
s32 packLoad(void *arg0, s32 flags);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
void fn_8002354C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void fn_8002FBC8(void);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
extern void fn_8002FBC8();
void fn_800245C0(s32 a, s32 b);
extern s32 taskSendAll(s32);
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
void fn_8002FBC8(void);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
extern s32 packOpen(void *, s32);
extern char lbl_801A8760[];
extern u8 lbl_801A8C74[][0x40];
extern s16 lbl_801AA188[];
extern char lbl_801FE488, lbl_801FE490, lbl_801FE498, lbl_801FE4A0, lbl_801FE4A8, lbl_801FE4B0;
extern char lbl_801FE4B8, lbl_801FE4C0, lbl_801FE4C8, lbl_801FE4D0, lbl_801FE4D8, lbl_801FE4E0;
extern char lbl_801FE4E8, lbl_801FE4F0, lbl_801FE4F8, lbl_801FE500, lbl_801FE508, lbl_801FE510;
extern char lbl_801FE518, lbl_801FE520, lbl_801FE528, lbl_801FE534, lbl_801FE53C;
extern char lbl_801FE544, lbl_801FE54C;
s32 dbgPrintf(const char *fmt, ...);
s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void fn_8005AB14();
void fn_8005AC58();
void fcacheClear(void);
void F_SetMode(s32 arg0);
void dbgPrintMemory(void);
s32 heapCountFree(void *arg0);
s32 heapCountUsed(s32 arg0);
int taskGetCount(void);
s32 fcacheGetCount(void);
void fn_8000A130(char *arg0);
typedef struct SysWork {
    u8 pad0[0x3C];
    u32 padCount;
    u8 pad40[0xC];
    s32 result;
    s32 unk50;
    s32 unk54;
} SysWork;

static inline void setCountry(s32 country) {
    *(s32 *)(lbl_801A8D78 + 0x1364) = country;
    fn_8005AB14(lbl_801AA12C);
    fn_8005AC58(lbl_801AA12C);
}

static inline void setLanguage(s32 language) {
    *(s32 *)(lbl_801A8D78 + 0x1368) = language;
}

static inline void dispCalendarTime(void) {
    OSCalendarTime td;

    OSTicksToCalendarTime(OSGetTime(), &td);
    dbgPrintf("%4d/%2d/%2d(%d) %2d:%2d:%2d %3d%3d\n", td.year, td.mon + 1, td.mday, td.wday, td.hour, td.min, td.sec, td.msec, td.usec);
}

s32 fn_8005AD58(u8 *arg0, u16 arg1) {
    DebugMenu *menu = (DebugMenu *)arg0;
    s32 i;

    switch (arg1) {
    case 0x100:
        dbgPrintf("    START MENU\n\n");
        break;
    case 1:
        menuAdjustValue(&menu->sysMode, 0, 10, 1);
        *(s32 *)(lbl_801A8D78 + 0x44) = menu->sysMode;
        break;
    case 0x101:
        dbgPrintf("SYS MODE  ");
        switch (menu->sysMode) {
        case 0: dbgPrintf(&lbl_801FE488); break;
        case 1: dbgPrintf(&lbl_801FE490); break;
        case 2: dbgPrintf("OPENING\n"); break;
        case 3: dbgPrintf(&lbl_801FE498); break;
        case 4: dbgPrintf(&lbl_801FE4A0); break;
        case 5: dbgPrintf(&lbl_801FE4A8); break;
        case 6: dbgPrintf(&lbl_801FE4B0); break;
        case 7: dbgPrintf(&lbl_801FE4B8); break;
        case 8: dbgPrintf(&lbl_801FE4C0); break;
        case 9: dbgPrintf(&lbl_801FE4C8); break;
        case 10: dbgPrintf(&lbl_801FE4D0); break;
        }
        break;
    case 2:
        switch (menu->sysMode) {
        case 9:
            menuAdjustValue(&menu->subMode, 0, 10, 1);
            break;
        }
        break;
    case 0x102:
        dbgPrintf("SUB MODE  ");
        switch (menu->sysMode) {
        case 9:
            switch (menu->subMode) {
            case 0: dbgPrintf(&lbl_801FE4D8); break;
            case 1: dbgPrintf(&lbl_801FE4E0); break;
            case 2: dbgPrintf(&lbl_801FE4E8); break;
            case 3: dbgPrintf(&lbl_801FE4F0); break;
            case 4: dbgPrintf(&lbl_801FE4F8); break;
            case 5: dbgPrintf(&lbl_801FE500); break;
            case 6: dbgPrintf(&lbl_801FE508); break;
            case 7: dbgPrintf(&lbl_801FE510); break;
            case 8: dbgPrintf(&lbl_801FE518); break;
            case 9: dbgPrintf(&lbl_801FE520); break;
            case 10: dbgPrintf(&lbl_801FE528); break;
            }
            break;
        default:
            dbgPrintf("--------\n");
            break;
        }
        dbgPrintf(&lbl_801FE530);
        break;
    case 3:
        if (menuAdjustValue(&menu->country, 0, 3, 1)) {
            setCountry(menu->country);
        }
        break;
    case 0x103:
        dbgPrintf("COUNTRY   ");
        switch (menu->country) {
        case 0: dbgPrintf(&lbl_801FE534); break;
        case 1: dbgPrintf(&lbl_801FE53C); break;
        case 2: dbgPrintf(&lbl_801FE544); break;
        case 3: dbgPrintf(&lbl_801FE54C); break;
        }
        break;
    case 4:
        if (menuAdjustValue(&menu->language, 0, 1, 1)) {
            setLanguage(menu->language);
        }
        break;
    case 0x104:
        dbgPrintf("LANGUAGE  ");
        switch (menu->language) {
        case 0: dbgPrintf("JAPANESE\n"); break;
        case 1: dbgPrintf("ENGLISH\n"); break;
        }
        break;
    case 5:
        if (menuAdjustValue(&menu->fileMode, 0, 2, 1)) {
            fcacheClear();
            F_SetMode(menu->fileMode);
        }
        break;
    case 0x105:
        dbgPrintf("FILEMODE  ");
        switch (menu->fileMode) {
        case 0: dbgPrintf("PC READ\n"); break;
        case 1: dbgPrintf("DVD READ\n"); break;
        case 2: dbgPrintf("ROM READ\n"); break;
        }
        break;
    case 6:
        menuAdjustValue(&menu->debug, 0, 99, 1);
        lbl_801AA188[0] = menu->debug;
        break;
    case 0x106:
        dbgPrintf("DEBUG     %d\n", menu->debug);
        break;
    case 0x1FF:
        dbgPrintf(&lbl_801FE530);
        dbgPrintMemory();
        dbgPrintf("MEMORY : %d %d\n", heapCountUsed((s32)lbl_801A8760), heapCountFree(lbl_801A8760));
        dbgPrintf("TASK   : %d\n", taskGetCount());
        dbgPrintf("FCACHE : %d\n", fcacheGetCount());
        for (i = 0; i < 4; i++) {
            fn_8000A130((char *)lbl_801A8C74[i]);
        }
        dispCalendarTime();
        break;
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
            if (packLoad(b + 0x160, 2) >= 0) w[3]++;
            break;
        case 1:
            if (packLoad(b + 0x174, 2) >= 0) w[3]++;
            break;
        case 2:
            if (packLoad(b + 0x188, 2) >= 0) w[3]++;
            break;
        case 3:
            sndLoadCommonBanks(0, 0);
            txgLoad((s32)(b + 0x19C), 0x10800);
            mcLoadTexture((s32)(b + 0x1A8), 0);
            mcLoadTexture((s32)(b + 0x1B8), 1);
            packClose(-1);
            w[3] = 0;
            w[0]++;
            break;
        }
        break;
    case 2:
        switch (w[3]) {
        case 0:
            if (fileReqLoadAram((s32)(b + 0x1C8), 0x2000) >= 0) w[3]++;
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
            if (fileReqLoadAram((s32)(b + 0x1DC), 0x2000) >= 0) w[3]++;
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
            if (fileReqLoadAram((s32)(b + 0x1F0), 0x2000) >= 0) w[3]++;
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
            if (fileReqLoadAram((s32)(b + 0x204), 0x200) >= 0) w[3]++;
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
            if (fileReqLoadAram((s32)(b + 0x21C), 0x2000) >= 0) w[3]++;
            break;
        case 1:
            packOpen(b + 0x21C, 4);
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
            bgmStop();
            bgmSetVolume(-1);
            taskDelete(w);
        }
        break;
    }
    if (w[0] < 0xF0) {
        textPutColor(-1);
        textPutFlagsOr(0x13);
        textPutPos(0x10, 0x48);
        textPutSize(0x20, 0x20);
        textPutString((char *)b + 0x230);
        textPutString(&lbl_801FE530);
        textPutSize(0x16, 0x18);
        textPutString((char *)b + 0x250);
        textPutString((char *)b + 0x27C);
        textPutString((char *)b + 0x294);
        textPutString((char *)b + 0x2B4);
        textPutString((char *)b + 0x2E8);
        textPutString((char *)b + 0x314);
        textPutString((char *)b + 0x33C);
        textPutString((char *)b + 0x368);
        textPutString(&lbl_801FE530);
        textPutSize(0x1C, 0x1C);
        textPutString((char *)b + 0x390);
        textPutFlagsAnd(-4);
        textPutFlagsAnd(-0x31);
    }
    w[2]++;
    return 0;
}

s32 fn_8005B840(s32 arg0) {
    extern void fn_8005B34C(void);
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameWait(void);
    extern void frameRender(void);
    extern void framePresent(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void taskRunAll(void);
    extern void taskRunLists(s32, s32);
    extern void taskSendAll(s32);
    extern void padUpdate(void);
    extern void fileUpdate(s32);
    extern void assetFreeByFlags(s32, s32);
    extern void fn_800A3C58(s32, s32);
    extern void drawExit(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void HSD_GObj_RunProcs(void);

    switch (arg0) {
    case 1:
        break;
    case 0:
        ((SysWork *)lbl_801A8D78)->unk54 = 0;
        *taskCreate(5, fn_8005B34C, 0x14) = 0;
        ((SysWork *)lbl_801A8D78)->unk54 = 1;
        break;
    }
    fn_800A3C58(0x100, 1);
    frameInit(0);
    frameLoopBegin();
    ((SysWork *)lbl_801A8D78)->result = 0;
    ((SysWork *)lbl_801A8D78)->unk50 = 0;
    while (((SysWork *)lbl_801A8D78)->result >= 0) {
        ((SysWork *)lbl_801A8D78)->padCount = HSD_PadGetRawQueueCount();
        while (((SysWork *)lbl_801A8D78)->padCount != 0) {
            padUpdate();
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            ((SysWork *)lbl_801A8D78)->padCount--;
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        ((SysWork *)lbl_801A8D78)->padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    drawExit();
    assetFreeByFlags(0xFF, 0x10000);
    return ((SysWork *)lbl_801A8D78)->result;
}

extern u8 lbl_80178CC0[];
extern u8 lbl_80178CD0[];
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
        fn_800B1B6C(0, 255.0f, 0.0f, 60.0f);
        fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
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
                fn_800B1B6C(0, 0.0f, 255.0f, 6.0f);
                fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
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
        taskSendAll(1);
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
        taskDelete(p);
        break;
    }
    return 0;
}

s32 fn_8005BEE8(s32 arg0) {
    extern void dbgReportStats(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void frameInit(s32);
    extern void frameLoopBegin(void);
    extern void *fn_8005C244(s32);
    extern void fn_8005B9A8(void);
    extern s32 *taskCreate(s32, void *, s32);
    extern void fn_8006BDA8(s32);
    extern s32 movieGetState(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void padUpdate(void);
    extern void taskRunLists(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void frameWait(void);
    extern void fileUpdate(s32);
    extern void frameRender(void);
    extern void framePresent(void);
    extern void taskSendAll(s32);
    extern void taskRunAll(void);
    extern void frameLoopEnd(void);
    extern void frameExit(void);
    extern void fn_8000AD30(void);
    extern void drawExit(void);
    extern void fn_800C9A6C(void);
    extern void assetFreeByFlags(s32, s32);
    s32 *p;

    dbgReportStats(0);
    fn_800C9A68();
    fn_800A3C58(0x100, 0);
    fn_8000AC94(1);
    frameInit(0);
    frameLoopBegin();
    switch (arg0) {
    case 0:
        fn_8005C244(0);
        break;
    case 1:
        p = taskCreate(5, fn_8005B9A8, 0x10);
        *p = 0;
        fn_8006BDA8(0);
        break;
    }
    ((SysWork *)lbl_801A8D78)->result = 0;
    ((SysWork *)lbl_801A8D78)->unk50 = 0;
    while (((SysWork *)lbl_801A8D78)->result >= 0) {
        if (movieGetState() == 0) {
            ((SysWork *)lbl_801A8D78)->padCount = HSD_PadGetRawQueueCount();
            while (((SysWork *)lbl_801A8D78)->padCount != 0) {
                padUpdate();
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                ((SysWork *)lbl_801A8D78)->padCount--;
            }
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        ((SysWork *)lbl_801A8D78)->padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    taskRunAll();
    frameLoopEnd();
    frameExit();
    fn_8000AD30();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return ((SysWork *)lbl_801A8D78)->result;
}

s32 fn_8005C084(s32 arg0) {
    extern void frameInit(s32);
    extern void dbgReportStats(s32);
    extern void fn_800C9A68(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_8000AC94(s32);
    extern void frameLoopBegin(void);
    extern void fn_800245C0(s32, s32);
    extern s32 movieGetState(void);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void padUpdate(void);
    extern void taskRunLists(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void frameWait(void);
    extern void fileUpdate(s32);
    extern void frameRender(void);
    extern void framePresent(void);
    extern void taskSendAll(s32);
    extern void taskRunAll(void);
    extern void fn_8006BEF8(s32);
    extern void mcRunSave(s32);
    extern void frameLoopEnd(void);
    extern void frameExit(void);
    extern void fn_8000AD30(void);
    extern void drawExit(void);
    extern void fn_800C9A6C(void);
    extern void assetFreeByFlags(s32, s32);
    u8 *g;

    dbgReportStats(0);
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
    frameInit(0);
    frameLoopBegin();
    fn_800245C0(8, 1);
    ((SysWork *)lbl_801A8D78)->result = 0;
    ((SysWork *)lbl_801A8D78)->unk50 = 0;
    while (((SysWork *)lbl_801A8D78)->result >= 0) {
        if (movieGetState() == 0) {
            ((SysWork *)lbl_801A8D78)->padCount = HSD_PadGetRawQueueCount();
            while (((SysWork *)lbl_801A8D78)->padCount != 0) {
                padUpdate();
                taskRunLists(0, 5);
                HSD_GObj_RunProcs();
                taskRunLists(5, 0x19);
                ((SysWork *)lbl_801A8D78)->padCount--;
            }
        }
        frameWait();
        fileUpdate(0);
        frameRender();
        ((SysWork *)lbl_801A8D78)->padCount = 0;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        framePresent();
        taskSendAll(8);
    }
    taskRunAll();
    fn_8006BEF8(0);
    if (lbl_801AA12C[0xE] != 0) {
        mcRunSave(1);
    }
    frameLoopEnd();
    frameExit();
    fn_8000AD30();
    drawExit();
    fn_800C9A6C();
    assetFreeByFlags(0xFF, 0x10000);
    return ((SysWork *)lbl_801A8D78)->result;
}
