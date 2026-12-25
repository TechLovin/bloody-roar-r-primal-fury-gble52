/* 0x8004A6F8-0x80051E30. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include <dolphin/gx.h>

extern u32 HSD_Rand();

#define Q32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef struct BRCtx {
    u8 pad0[2];
    u8 state;
    u8 pad3;
    u8 cursorKind;
    u8 b5;
    u8 pad6;
    u8 cursor;
    u8 pad8[8];
    s32 arg;
    u8 pad14[8];
    s32 step;
    s32 timer;
    s32 result;
    s32 pad;
    s16 action, allDisplay, block, inputDisplay, quickRecovery, airRecovery, counterHit, beastorize, evadeThrows, risingAttack, gaugeRecovery;
} BRCtx;
typedef struct BRPad {
    u8 pad0[0x20];
    s32 repeat;
    s32 held;
    s32 pressed;
    u8 pad2c[0xc];
    s32 err;
} BRPad;
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
typedef struct Fn50F90Ent { u8 pad0[0x20]; u32 repeat; u32 held; u32 pressed; u8 pad2C[0x14]; } Fn50F90Ent;
typedef struct Fn50F90Obj {
    u32 workFlags;
    s32 unk4;
    s32 state;
    u8 padC[4];
    s32 busyCount;
    s32 *stages;
    s32 *chars;
    s32 stageCount;
    s32 charCount;
    s32 stage;
    s32 unk28;
    u8 pad2C[8];
    s32 decider;
    s32 flags[4];
    s32 decided[4];
    s32 cursor[4];
    s32 color[4];
    s32 memberCount[4];
    s32 members[4][9];
    s32 memberColors[4][9];
} Fn50F90Obj;
typedef struct SelectSource {
    u8 pad_0[0x18];
    u32 *chars;
    u8 pad_1C[0x1C];
    s32 playerFlags[4];
    s32 decided[4];
    s32 cursor[4];
    s32 color[4];
} SelectSource;
typedef struct SelectLoader {
    s32 flags;
    s32 unk_4;
    s32 state;
    SelectSource *source;
    s32 unk_10;
    s32 chr[4];
    s32 color[4];
    s32 unk_34[4];
    s32 step[4];
    s32 unk_54[4];
    s32 script[4];
} SelectLoader;
typedef struct Fn8004BEF4Obj { s32 state; s32 unk4; s32 timer; u8 *unkC; } Fn8004BEF4Obj;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

#define va_start_(ap, fmt) __builtin_va_info(&ap)

typedef struct SelectWork { u32 flags; u8 pad4[0x30]; s32 msg; s32 msgArg; u8 pad3C[0x10C]; } SelectWork;
typedef struct GStPlayer {
    u16 flags;
    u8 pad2[4];
    s16 state;
    u8 pad8[2];
    s16 chr;
    s16 color;
    u8 padE[0x56];
    s32 members[9];
    s32 memberColors[9];
    u8 padAC[0xC4];
} GStPlayer;
typedef struct GSt {
    s32 pad0[4];
    s32 mode;
    u8 pad14[0x1C];
    s32 cpuChr;
    s32 cpuColor;
    u8 pad38[0x1C];
    s32 playerMax;
    s32 winsNeeded;
    u8 pad5C[0x48];
    GStPlayer players[4];
    SelectWork *fight;
} GSt;
extern GSt gameWork;
extern u32 padAll[];
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern s32 strlen(const char *);
extern char mainHeap[];
extern int heapAlloc();
extern void vsprintf(void *, const char *, void *);
s32 *taskCreate(s32, void *, s32);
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
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern s16 pauseState[];
extern void __assert(void *, int, void *);
extern s16 dbgOptions[];
extern u8 HSD_VIData[];
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
void heapReport(void *arg0);
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
s32 taskSendAll(s32 arg0);
void taskDelete();
void taskReport(void);
s32 dbgPrintf(const char *fmt, ...);
extern void vsprintf(void *, const char *, void *);
u8 *padSetConfig(u8 *arg0);
u8 *padSetConfig(u8 *arg0);
void padRumbleStopAll(void);
void dbgMenuInit(void *arg0, s32 arg1, s8 arg2);
void dbgMenuRun(ObjA3 *o);
s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void dbgPrintOnOff(s32 unused, s32 a);
typedef struct A4C328 { u8 p0[2]; u8 state; u8 locked; u8 cursorKind; u8 f5; u8 itemCount; u8 cursor; u8 p8[8]; void *arg; u8 p14[8]; s32 step; s32 f20; s32 f24; s32 f28; } A4C328;
typedef struct B4C328 { u8 p0[0x20]; s32 repeat; s32 held; s32 pressed; u8 p2C[0xC]; s32 err; s32 f3C; } B4C328;
extern void hsdDumpClassStat(int, int, int);
extern void HSD_ObjDumpStat(void);

/* objalloc.h */
typedef struct ObjAllocData4A748 { u32 flags; void *freehead; u32 used; u32 free; u32 peak; } ObjAllocData4A748;
static inline u32 ObjAllocGetUsing_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xCD, "data");
    }
    return data->used;
}
static inline u32 ObjAllocGetFreed_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xDD, "data");
    }
    return data->free;
}
static inline u32 ObjAllocGetPeak_8004A748(ObjAllocData4A748 *data) {
    if (data == NULL) {
        __assert("objalloc.h", 0xED, "data");
    }
    return data->peak;
}
extern void heapFree(void *, s32);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
void assetReport(s32 arg0);
void modelReport(s32 arg0);
s32 lightShowAll(s32 unused);
s32 lightHideAll(s32 unused);
void recordAddUse(void *arg, s32 b);
extern s16 dbgOptions[];
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
s32 gameCountActive(s32 unused);
extern Fn50F90Ent padStates[];
extern s32 taskSendAll(s32);
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
s32 sprintf(char *s, const char *fmt, ...);
extern void fadeStart(s16, u16);
extern void fadeFromTo(u32, f32, f32, f32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
s32 pauseDebugInit(void) {
    extern void *heapAlloc(void *, s32);
    extern void pauseDebugUpdate(void);
    char *p = heapAlloc(mainHeap, 0x28);
    *(void **)((char *)pauseState + 8) = pauseDebugUpdate;
    *(void **)((char *)pauseState + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    return 0;
}

s16 pauseDebugUpdate(void *arg0, B4C328 *b) {
    extern char mainHeap[];
    extern u8 sysWork[];
    extern ObjAllocData4A748 gobjProcAllocData;
    extern void pauseDebugItem(void);
    extern void dbgMenuInit(void *, void *, s32);
    extern void dbgMenuRun(void *);
    extern void pauseScreenOpen(void *);
    extern void pauseGameOpen(void *);
    extern void heapFree(void *, void *);
    A4C328 *a = arg0;
    u32 t;
    switch (a->step) {
    case 0:
        a->f20 = 0;
        a->f24 = -1;
        dbgMenuInit(a, (void *)pauseDebugItem, 6);
        a->f5 = 1;
        a->arg = a;
        a->step++;
        break;
    case 1:
        if (pauseState[1] == 0) {
            if ((b->pressed & 0x1000) || b->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                pauseState[1] = 0xF;
                pauseState[2] = 0;
                a->cursor = 1;
                a->state = 0;
                if (((B4C328 *)padStates)[1].pressed & 0x1000) {
                    a->f24 = 1;
                }
                if (((B4C328 *)padStates)[0].pressed & 0x1000) {
                    a->f24 = 0;
                }
                if (b->err < 0) {
                    a->f24 = -1 - b->err;
                }
            }
            pauseState[0] = pauseState[1] ^ pauseState[2];
        } else if (pauseState[1] > 0) {
            if (a->f24 >= 0) {
                B4C328 *pads = (B4C328 *)padStates;
                b->pressed = pads[a->f24].pressed;
                b->repeat = pads[a->f24].repeat;
                b->held = pads[a->f24].held;
            }
            pauseState[2] = 0;
            if (a->state != 0xF8) {
                if (!(b->held & 0x60)) {
                    dbgMenuRun(a);
                }
                t = b->pressed & 0x1000;
                if (t != 0 && (b->held & 0x10)) {
                    sndRequest(0x300, 5, 0x7F00, 0);
                    a->step = 0xF0;
                } else if (a->cursor == 1) {
                    if (t != 0) {
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState[1] = -4;
                        pauseState[2] = 0;
                        pauseState[0] = 0xF;
                    } else {
                        if (b->repeat & 0x10) {
                            pauseState[2] = 0xF;
                        }
                        pauseState[0] = pauseState[1] ^ pauseState[2];
                    }
                } else if (t != 0) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    a->state = 0xF8;
                    switch (a->cursor) {
                    case 2:
                        pauseScreenOpen(a);
                        break;
                    case 3:
                        pauseGameOpen(a);
                        break;
                    case 4:
                        heapReport(mainHeap);
                        a->state = 0;
                        break;
                    case 5:
                        taskReport();
                        assetReport(0);
                        modelReport(1);
                        a->state = 0;
                        break;
                    case 6:
                        hsdDumpClassStat(0, 1, 1);
                        ObjAllocGetUsing_8004A748(&gobjProcAllocData);
                        ObjAllocGetFreed_8004A748(&gobjProcAllocData);
                        ObjAllocGetPeak_8004A748(&gobjProcAllocData);
                        HSD_ObjDumpStat();
                        a->state = 0;
                        break;
                    default:
                        a->state = 0;
                        break;
                    }
                    pauseState[0] = pauseState[1] ^ pauseState[2];
                }
            }
        } else {
            if (pauseState[1] < 0) {
                pauseState[1]++;
            }
            pauseState[0] = 0xF;
        }
        break;
    case 0xF0:
        a->step++;
    case 0xF1:
        a->step = -1;
        *(s32 *)(sysWork + 0x5C) = a->f20;
        *(s32 *)(pauseState + 4) = 0;
        *(s32 *)(pauseState + 6) = 0;
        heapFree(mainHeap, a);
        return -1;
    }
    return pauseState[0];
}

s32 pauseDebugItem(s32 arg0, u16 arg1) {
    switch (arg1) {
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 0x1FF:
        break;
    case 0x100: dbgPrintf("  DEBUG PAUSE\n"); break;
    case 0x101: dbgPrintf("CONTINUE\n"); break;
    case 0x102: dbgPrintf("SCREEN\n"); break;
    case 0x103: dbgPrintf("GAME\n"); break;
    case 0x104: dbgPrintf("MEMORY\n"); break;
    case 0x105: dbgPrintf("TASK\n"); break;
    case 0x106: dbgPrintf("GOBJ\n"); break;
    default:
        return 1;
    }
    return 0;
}

s32 pauseScreenOpen(s32 arg0) {
    extern s32 pauseScreenTask(u8 *, u32);
    s32 *p = taskCreateFirst(0xA, pauseScreenTask, 0x30);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

s32 pauseScreenTask(u8 *arg0, u32 arg1) {
    extern s32 pauseScreenItem(s16 *, u16);
    extern u8 videoConfig[];
    u8 *t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        dbgMenuInit(arg0, (s32)pauseScreenItem, 6);
        arg0[5] = 1;
        *(void **)(arg0 + 0x10) = arg0;
        *(s16 *)(arg0 + 0x24) = *(s32 *)(videoConfig + 0);
        *(s16 *)(arg0 + 0x26) = *(s32 *)(videoConfig + 4);
        *(s16 *)(arg0 + 0x28) = *(s32 *)(videoConfig + 8);
        *(s16 *)(arg0 + 0x2C) = *(s32 *)(videoConfig + 0x34);
        *(s16 *)(arg0 + 0x2E) = *(s32 *)(videoConfig + 0x38);
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (padAll[10] & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        dbgMenuRun((void *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1: {
        struct { u8 pad[0x54]; s32 a; s32 pad2; s32 b; } *g = (void *)sysWork;
        *(s32 *)(arg0 + 0x1C) = -1;
        g->b = *(s32 *)(arg0 + 0x20);
        g->a = g->a + 1;
        t = *(u8 **)(arg0 + 0xC);
        if (t != 0) {
            t[2] = 0;
        }
        taskDelete(arg0);
        break;
    }
    }
    return 0;
}

/* Work of the debug screen menu (pauseScreenTask). */
typedef struct ScreenMenu {
    u8 pad0[0x24];
    s16 resolution;
    s16 buffer;
    s16 gamma;
    s16 snapshot;
    s16 zList;
    s16 zSort;
} ScreenMenu;

extern s32 menuAdjustValue(s16 *, s16, s16, s32);
extern void dbgPrintOnOff(s32, s32);
extern void HSD_VISetConfigure(s32);
s32 pauseScreenItem(void *arg0, u32 arg1) {
    extern u8 videoConfig[];
    static GXRenderModeObj *renderModes[] = {
        &GXNtsc240Ds,
        &GXNtsc240DsAa,
        &GXNtsc240Int,
        &GXNtsc240IntAa,
        &GXNtsc480IntDf,
        &GXNtsc480Int,
        &GXNtsc480IntAa,
        &GXNtsc480Prog,
        &GXNtsc480ProgAa,
    };
    static char *renderModeNames[] = {
        "NTSC_240_DS",
        "NTSC_240_DS_AA",
        "NTSC_240_INT",
        "NTSC_240_INT_AA",
        "NTSC_480_INT_DF",
        "NTSC_480_INT",
        "NTSC_480_INT_AA",
        "NTSC_480_PROG",
        "NTSC_480_PROG_AA",
    };
    static char *bufferNames[] = { "SINGLE BUFFER", "DOUBLE BUFFER", "TRIPLE BUFFER" };
    static char *gammaNames[] = { "1.0", "1.7", "2.2" };
    ScreenMenu *menu = arg0;
    s16 *work = arg0;
    u16 item = arg1;

    switch (item) {
    case 0x100:
        dbgPrintf("  SCREEN MENU\n");
        break;
    case 0x1FF:
        break;
    case 1:
        if (!(padAll[9] & 0xF) && menuAdjustValue(&menu->resolution, 0, 8, 1)) {
            *(s32 *)videoConfig = menu->resolution;
            HSD_VISetConfigure((s32)renderModes[menu->resolution]);
        }
        break;
    case 0x101:
        dbgPrintf("RESOLUTION %s\n", renderModeNames[menu->resolution]);
        break;
    case 2:
        if (!(padAll[9] & 0xF) && menuAdjustValue(&menu->buffer, 0, 2, 1)) {
            *(s32 *)(videoConfig + 4) = menu->buffer;
        }
        break;
    case 0x102:
        dbgPrintf("BUFFER     %s\n", bufferNames[menu->buffer]);
        break;
    case 3:
        if (!(padAll[9] & 0xF) && menuAdjustValue(&menu->gamma, 0, 2, 1)) {
            *(s32 *)(videoConfig + 8) = menu->gamma;
            *(s32 *)(HSD_VIData + 0x44) = menu->gamma;
        }
        break;
    case 0x103:
        dbgPrintf("GAMMA      %s\n", gammaNames[menu->gamma]);
        break;
    case 4:
        if (!(padAll[9] & 0xF) && menuAdjustValue(&menu->zList, 0, 1, 1)) {
            *(s32 *)(videoConfig + 0x34) = menu->zList;
        }
        break;
    case 0x104:
        dbgPrintf("Z LIST     ");
        dbgPrintOnOff((s32)work, menu->zList);
        break;
    case 5:
        if (!(padAll[9] & 0xF) && menuAdjustValue(&menu->zSort, 0, 1, 1)) {
            *(s32 *)(videoConfig + 0x38) = menu->zSort;
        }
        break;
    case 0x105:
        dbgPrintf("Z SORT     ");
        dbgPrintOnOff((s32)work, menu->zSort);
        break;
    case 6:
        if (!(padAll[9] & 0xF)) {
            menuAdjustValue(&menu->snapshot, 0, 0xFF, 1);
        }
        break;
    case 0x106:
        dbgPrintf("SNAPSHOT   %d\n", menu->snapshot);
        break;
    default:
        return 1;
    }
    return 0;
}

void pauseGameLoad(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        arg0[0x38 / 2] = dbgOptions[0x14 / 2];
        arg0[0x3A / 2] = dbgOptions[0x24 / 2];
        arg0[0x3C / 2] = dbgOptions[0x1C / 2];
        break;
    case 1:
        arg0[0x38 / 2] = dbgOptions[0x16 / 2];
        arg0[0x3A / 2] = dbgOptions[0x26 / 2];
        arg0[0x3C / 2] = dbgOptions[0x1E / 2];
        break;
    case 2:
        arg0[0x38 / 2] = dbgOptions[0x18 / 2];
        arg0[0x3A / 2] = dbgOptions[0x28 / 2];
        arg0[0x3C / 2] = dbgOptions[0x20 / 2];
        break;
    case 3:
        arg0[0x38 / 2] = dbgOptions[0x1A / 2];
        arg0[0x3A / 2] = dbgOptions[0x2A / 2];
        arg0[0x3C / 2] = dbgOptions[0x22 / 2];
        break;
    }
}

void pauseGameStore(s16 *arg0) {
    switch (arg0[0x36 / 2]) {
    case 0:
        dbgOptions[0x14 / 2] = arg0[0x38 / 2];
        dbgOptions[0x24 / 2] = arg0[0x3A / 2];
        dbgOptions[0x1C / 2] = arg0[0x3C / 2];
        break;
    case 1:
        dbgOptions[0x16 / 2] = arg0[0x38 / 2];
        dbgOptions[0x26 / 2] = arg0[0x3A / 2];
        dbgOptions[0x1E / 2] = arg0[0x3C / 2];
        break;
    case 2:
        dbgOptions[0x18 / 2] = arg0[0x38 / 2];
        dbgOptions[0x28 / 2] = arg0[0x3A / 2];
        dbgOptions[0x20 / 2] = arg0[0x3C / 2];
        break;
    case 3:
        dbgOptions[0x1A / 2] = arg0[0x38 / 2];
        dbgOptions[0x2A / 2] = arg0[0x3A / 2];
        dbgOptions[0x22 / 2] = arg0[0x3C / 2];
        break;
    }
}

s32 pauseGameOpen(s32 arg0) {
    extern void pauseGameTask(void);
    s32 *p = taskCreateFirst(0xA, pauseGameTask, 0x40);
    p[7] = 0;
    p[3] = arg0;
    return 0;
}

extern s32 pauseGameItem(s16 *, u16);
s32 pauseGameTask(u8 *arg0, u32 arg1) {
    u32 *flags;
    u8 *t;
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        dbgMenuInit(arg0, (s32)pauseGameItem, 0xD);
        arg0[5] = 1;
        *(void **)(arg0 + 0x10) = arg0;
        *(s16 *)(arg0 + 0x24) = dbgOptions[0x17];
        *(s16 *)(arg0 + 0x26) = dbgOptions[0x18];
        flags = (u32 *)((u8 *)dbgOptions + 4);
        *(s16 *)(arg0 + 0x28) = (*flags & 4) ? 1 : 0;
        *(s16 *)(arg0 + 0x2A) = (*flags & 8) ? 1 : 0;
        *(s16 *)(arg0 + 0x2C) = (*flags & 0x10) ? 1 : 0;
        *(s16 *)(arg0 + 0x2E) = (*flags & 0x20) ? 1 : 0;
        *(s16 *)(arg0 + 0x30) = (*flags & 0x80) ? 1 : 0;
        *(s16 *)(arg0 + 0x32) = (*flags & 0x40) ? 1 : 0;
        *(s16 *)(arg0 + 0x34) = (*flags & 0x100) ? 1 : 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (padAll[10] & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        dbgMenuRun((void *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
    case 0xF1: {
        struct { u8 pad[0x54]; s32 a; s32 pad2; s32 b; } *g = (void *)sysWork;
        *(s32 *)(arg0 + 0x1C) = -1;
        g->b = *(s32 *)(arg0 + 0x20);
        g->a = g->a + 1;
        t = *(u8 **)(arg0 + 0xC);
        if (t != 0) {
            t[2] = 0;
        }
        taskDelete(arg0);
        break;
    }
    }
    return 0;
}

s32 pauseGameItem(s16 *p, u16 arg1) {
    extern char lbl_8017F578[];
    extern u32 padAll[];
    extern s16 dbgOptions[];
    extern char lbl_801FE174, lbl_801FE17C, lbl_801FE184;
    extern char lbl_801FE18C, lbl_801FE194, lbl_801FE19C, lbl_801FE1A4, lbl_801FE1AC, lbl_801FE1B4, lbl_801FE1BC, lbl_801FE1C4, lbl_801FE1CC, lbl_801FE1D4, lbl_801FE1DC, lbl_801FE1E4, lbl_801FE1EC, lbl_801FE1F4, lbl_801FE1FC;
    extern char lbl_801FE204, lbl_801FE20C, lbl_801FE214, lbl_801FE21C, lbl_801FE224, lbl_801FE22C, lbl_801FE234, lbl_801FE23C;
    extern char lbl_801FE244, lbl_801FE24C, lbl_801FE254, lbl_801FE25C, lbl_801FE264, lbl_801FE26C, lbl_801FE274;
    char *s = lbl_8017F578;
#define FLG_ (*(u32 *)((u8 *)dbgOptions + 4))
    pauseGameLoad(p);
    switch (arg1) {
    case 0x100:
        dbgPrintf(s + 0x1b0);
        break;
    case 1:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x1b, 0, 3, 1);
            pauseGameLoad(p);
        }
        break;
    case 0x101:
        dbgPrintf(s + 0x1c0, p[0x1b]);
        break;
    case 2:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x1c, 0, 3, 1);
            pauseGameStore(p);
        }
        break;
    case 0x102:
        dbgPrintf(s + 0x1cc);
        switch (p[0x1c]) {
        case 0: dbgPrintf(&lbl_801FE174); break;
        case 1: dbgPrintf(&lbl_801FE17C); break;
        case 2: dbgPrintf(&lbl_801FE184); break;
        case 3: dbgPrintf(s + 0x1d8); break;
        }
        break;
    case 3:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x1d, 0, 0xf, 1);
            pauseGameStore(p);
        }
        break;
    case 0x103:
        dbgPrintf(s + 0x1e8);
        switch (p[0x1d]) {
        case 0: dbgPrintf(&lbl_801FE18C); break;
        case 1: dbgPrintf(&lbl_801FE194); break;
        case 2: dbgPrintf(&lbl_801FE19C); break;
        case 3: dbgPrintf(&lbl_801FE1A4); break;
        case 4: dbgPrintf(&lbl_801FE1AC); break;
        case 5: dbgPrintf(&lbl_801FE1B4); break;
        case 6: dbgPrintf(&lbl_801FE1BC); break;
        case 7: dbgPrintf(&lbl_801FE1C4); break;
        case 8: dbgPrintf(&lbl_801FE1CC); break;
        case 9: dbgPrintf(&lbl_801FE1D4); break;
        case 10: dbgPrintf(&lbl_801FE1DC); break;
        case 11: dbgPrintf(&lbl_801FE1E4); break;
        case 12: dbgPrintf(&lbl_801FE1EC); break;
        case 13: dbgPrintf(&lbl_801FE1F4); break;
        case 14: dbgPrintf(&lbl_801FE1FC); break;
        default: dbgPrintf(&lbl_801FE18C); break;
        }
        break;
    case 4:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x1e, 0, 7, 1);
            pauseGameStore(p);
        }
        break;
    case 0x104:
        dbgPrintf(s + 0x1f4);
        switch (p[0x1e]) {
        case 0: dbgPrintf(&lbl_801FE204); break;
        case 1: dbgPrintf(&lbl_801FE20C); break;
        case 2: dbgPrintf(&lbl_801FE214); break;
        case 3: dbgPrintf(&lbl_801FE21C); break;
        case 4: dbgPrintf(&lbl_801FE224); break;
        case 5: dbgPrintf(&lbl_801FE22C); break;
        case 6: dbgPrintf(&lbl_801FE234); break;
        case 7: dbgPrintf(&lbl_801FE23C); break;
        }
        break;
    case 5:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x12, 0, 3, 1);
            dbgOptions[0x17] = p[0x12];
        }
        break;
    case 0x105:
        dbgPrintf(s + 0x200);
        switch (p[0x12]) {
        case 0: dbgPrintf(&lbl_801FE174); break;
        case 1: dbgPrintf(&lbl_801FE17C); break;
        case 2: dbgPrintf(&lbl_801FE184); break;
        case 3: dbgPrintf(s + 0x1d8); break;
        }
        break;
    case 6:
        if (!(padAll[9] & 0xf)) {
            menuAdjustValue(p + 0x13, 0, 7, 1);
            dbgOptions[0x18] = p[0x13];
        }
        break;
    case 0x106:
        dbgPrintf(s + 0x1f4);
        switch (p[0x13]) {
        case 0: dbgPrintf(&lbl_801FE204); break;
        case 1: dbgPrintf(&lbl_801FE244); break;
        case 2: dbgPrintf(&lbl_801FE24C); break;
        case 3: dbgPrintf(&lbl_801FE254); break;
        case 4: dbgPrintf(&lbl_801FE25C); break;
        case 5: dbgPrintf(&lbl_801FE264); break;
        case 6: dbgPrintf(&lbl_801FE26C); break;
        case 7: dbgPrintf(&lbl_801FE274); break;
        }
        break;
    case 7:
        if (menuAdjustValue(p + 0x14, 0, 1, 1)) {
            if (p[0x14] != 0) FLG_ |= 4; else FLG_ &= ~4;
        }
        break;
    case 0x107:
        dbgPrintf(s + 0x20c);
        dbgPrintOnOff((s32)p, p[0x14]);
        break;
    case 8:
        if (menuAdjustValue(p + 0x15, 0, 1, 1)) {
            if (p[0x15] != 0) FLG_ |= 8; else FLG_ &= ~8;
        }
        break;
    case 0x108:
        dbgPrintf(s + 0x218);
        dbgPrintOnOff((s32)p, p[0x15]);
        break;
    case 9:
        if (menuAdjustValue(p + 0x16, 0, 1, 1)) {
            if (p[0x16] != 0) FLG_ |= 0x10; else FLG_ &= ~0x10;
        }
        break;
    case 0x109:
        dbgPrintf(s + 0x224);
        dbgPrintOnOff((s32)p, p[0x16]);
        break;
    case 10:
        if (menuAdjustValue(p + 0x17, 0, 1, 1)) {
            if (p[0x17] != 0) FLG_ |= 0x20; else FLG_ &= ~0x20;
        }
        break;
    case 0x10a:
        dbgPrintf(s + 0x230);
        dbgPrintOnOff((s32)p, p[0x17]);
        break;
    case 11:
        if (menuAdjustValue(p + 0x18, 0, 1, 1)) {
            if (p[0x18] != 0) FLG_ |= 0x80; else FLG_ &= ~0x80;
            if (p[0x18] != 0) lightShowAll(0); else lightHideAll(0);
        }
        break;
    case 0x10b:
        dbgPrintf(s + 0x23c);
        dbgPrintOnOff((s32)p, p[0x18]);
        break;
    case 12:
        if (menuAdjustValue(p + 0x1a, 0, 1, 1)) {
            if (p[0x1a] != 0) FLG_ |= 0x100; else FLG_ &= ~0x100;
        }
        break;
    case 0x10c:
        dbgPrintf(s + 0x248);
        dbgPrintOnOff((s32)p, p[0x1a]);
        break;
    case 13:
        if (menuAdjustValue(p + 0x19, 0, 1, 1)) {
            if (p[0x19] != 0) FLG_ |= 0x40; else FLG_ &= ~0x40;
        }
        break;
    case 0x10d:
        dbgPrintf(s + 0x254);
        dbgPrintOnOff((s32)p, p[0x19]);
        break;
    case 0x1ff:
        break;
    default:
        return 1;
    }
    return 0;
}

typedef struct Fn4C014Pad { u8 pad[0x20]; u32 repeat; u32 pad24; u32 pressed; } Fn4C014Pad;
typedef struct Fn4C014 {
    s32 state;
    s32 f4;
    u8 *f8;
    Fn4C014Pad *pad;
    s16 sel;
} Fn4C014;
void *padConfigCreate(s32);
s32 pausePadConfigTask(Fn8004BEF4Obj *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    if (arg0->timer != 0) {
        arg0->timer = arg0->timer - 1;
        return 0;
    }
    switch (arg0->state) {
    case 0:
        padConfigCreate(0);
        arg0->unk4 = 0;
        arg0->state = 1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF8;
        }
        break;
    case 1:
        if (*(s32 *)(sysWork + 0x5C) == 1) {
            arg0->timer = 0x14;
            arg0->state = 0xF0;
        }
        break;
    case 0xF0:
        arg0->state = arg0->state + 1;
    case 0xF1:
        arg0->state = -1;
        if (arg0->unkC != NULL) {
            arg0->unkC[2] = 0xF9;
        }
        *(s32 *)(sysWork + 0x5C) = arg0->unk4;
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 pauseQuitTask(Fn4C014 *p, u32 arg1) {
    extern char lbl_801FE27C, lbl_801FE284, lbl_801FE28C, lbl_801FE294;
    extern u8 sysWork[];
    extern f32 textMeasureString(char *, s32, s32, s32, s32, void *);
    extern void textPutFlagsOr(s32);
    extern void textPutSize(s32, s32);
    extern void textPutFlagsAnd(s32);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern int strlen(const char *);
    char buf[0x50];
    s32 sp10[2];
    s32 len;
    u32 col;
    if (arg1 != 0) {
        return 0;
    }
    switch (p->state) {
    case 0:
        p->f4 = 0;
        p->sel = 1;
        p->state = 1;
        if (p->f8 != NULL) {
            p->f8[2] = 0xF8;
        }
        break;
    case 1:
        sprintf(buf, &lbl_801FE27C);
        len = strlen(buf);
        textPutSprite(0, (s32)(textMeasureString(buf, 0x12, 0x12, 0, 0, sp10) - 9.0f), 0x58, 0xA0, (len + 1) * 0x12, 0x3A, 0);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutSize(0x12, 0x12);
        textPutPos(0x125, 0x60);
        textPutStringPtr((u32)&lbl_801FE284);
        col = 0xA0A0A0FF;
        if (p->sel == 0) {
            col = 0xFF8020FF;
        }
        textPutColor(col);
        textPutPos(0x113, 0x76);
        textPutStringPtr((u32)&lbl_801FE28C);
        col = 0xA0A0A0FF;
        if (p->sel != 0) {
            col = 0xFF8020FF;
        }
        textPutColor(col);
        textPutPos(0x113, 0x76);
        textPutStringPtr((u32)&lbl_801FE294);
        textPutFlagsAnd(-3);
        if (p->pad->repeat & 0xC0003) {
            sndRequest(0x300, 8, 0x7F00, 0);
            p->sel ^= 1;
        }
        if (p->pad->pressed & 0x100) {
            p->f4 = p->sel;
            p->state = 0xF0;
        }
        if (p->pad->pressed & 0x200) {
            p->f4 = 2;
            p->state = 0xF0;
        }
        break;
    case 0xF0:
        if (p->f4 == 0) {
            *(u32 *)(sysWork + 0x1370) |= 0x20;
        }
        if (p->f4 == 0) {
            sndRequest(0x300, 6, 0x7F00, 0);
        } else {
            sndRequest(0x300, 5, 0x7F00, 0);
        }
        p->state++;
    case 0xF1:
        p->state = -1;
        if (p->f8 != NULL) {
            p->f8[2] = 0xF9;
        }
        *(s32 *)(sysWork + 0x5C) = p->f4;
        taskDelete(p);
        break;
    }
    return 0;
}

s32 pauseMenuInit(void) {
    extern void *heapAlloc(void *, s32);
    extern void pauseMenuUpdate(void);
    char *p = heapAlloc(mainHeap, 0x2C);
    *(void **)((char *)pauseState + 8) = pauseMenuUpdate;
    *(void **)((char *)pauseState + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    return 0;
}

s16 pauseMenuUpdate(A4C328 *a, B4C328 *b) {
    extern u8 sysWork[];
    extern char mainHeap[];
    extern void pauseMenuItem(void);
    extern void pausePadConfigTask(void);
    extern void pauseQuitTask(void);
    extern void heapFree(void *, void *);
    extern void bgmSetVolume(s32);
    extern void fadeFromTo(s32, f32, f32, f32);
    extern void fadeSetHold(s32);
    extern void fadeStart(s32, s32);
    ObjA3 *menu = (ObjA3 *)a;

    switch (a->step) {
    case 0:
        a->f24 = 0;
        dbgMenuInit(menu, (s32)pauseMenuItem, 3);
        a->cursorKind = 0xFF;
        a->f5 = 0;
        a->arg = a;
        a->step++;
        break;
    case 1:
        if (pauseState[1] == 0) {
            if ((b->pressed & 0x1000) || b->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                padRumbleStopAll();
                pauseState[1] = 0xF;
                pauseState[2] = 0;
                a->cursor = 1;
                a->state = 0;
                bgmSetVolume(0);
                *(u8 **)((char *)pauseState + 0x10) = padSetConfig((u8 *)1);
                if (((B4C328 *)padStates)[1].pressed & 0x1000) {
                    a->f28 = 1;
                }
                if (((B4C328 *)padStates)[0].pressed & 0x1000) {
                    a->f28 = 0;
                }
                if (b->err < 0) {
                    a->f28 = -1 - b->err;
                }
            }
            pauseState[0] = pauseState[1] ^ pauseState[2];
        } else if (pauseState[1] > 0) {
            if (a->f28 >= 0) {
                B4C328 *pads = (B4C328 *)padStates;
                b->pressed = pads[a->f28].pressed;
                b->repeat = pads[a->f28].repeat;
                b->held = pads[a->f28].held;
            }
            pauseState[2] = 0;
            if (a->state == 0xF9) {
                a->state = 0;
                if (a->cursor == 3 && *(s32 *)(sysWork + 0x5C) == 0) {
                    fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 0);
                    bgmSetVolume(-1);
                    a->f20 = 0;
                    a->step++;
                    break;
                }
            }
            if (a->state != 0xF8) {
                if (!(b->held & 0x60)) {
                    dbgMenuRun(menu);
                }
                if ((b->pressed & 0x200) || (b->pressed & 0x1000)) {
                    goto decide;
                }
                if (a->cursor == 1) {
                    if (b->pressed & 0x100) {
decide:
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState[1] = -10;
                        pauseState[2] = 0;
                        pauseState[0] = 0xF;
                    } else {
                        pauseState[0] = pauseState[1] ^ pauseState[2];
                    }
                } else if (b->pressed & 0x100) {
                    s32 *q;
                    a->state = 0xF8;
                    switch (a->cursor) {
                    case 2:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        q = taskCreate(10, pausePadConfigTask, 0x10);
                        q[0] = 0;
                        q[2] = 0;
                        q[3] = (s32)a;
                        break;
                    case 3:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        q = taskCreate(10, pauseQuitTask, 0x14);
                        q[0] = 0;
                        q[3] = (s32)b;
                        q[2] = (s32)a;
                        break;
                    default:
                        a->state = 0;
                        break;
                    }
                    pauseState[0] = pauseState[1] ^ pauseState[2];
                }
            }
        } else {
            if (pauseState[1] < 0) {
                pauseState[1]++;
            }
            if (pauseState[1] == 0) {
                bgmSetVolume(-1);
                padSetConfig(*(u8 **)((char *)pauseState + 0x10));
            }
            pauseState[0] = 0xF;
        }
        break;
    case 2:
        a->f20++;
        if (a->f20 > 10) {
            a->step = 0xF0;
        }
        break;
    case 0xF0:
        a->step++;
    case 0xF1:
        a->step = -1;
        *(s32 *)(sysWork + 0x5C) = a->f24;
        *(s32 *)((char *)pauseState + 8) = 0;
        *(s32 *)((char *)pauseState + 0xC) = 0;
        heapFree(mainHeap, a);
        return -1;
    }
    return pauseState[0];
}

s32 pauseMenuItem(void *arg0, u16 arg1) {
    M2C_UNK textPutStringPtr(M2C_UNK *);
    M2C_UNK textPutSize(M2C_UNK, M2C_UNK);
    M2C_UNK textPutColor(M2C_UNK);
    M2C_UNK textPutPos(s16, s16);
    M2C_UNK textPutFlagsAnd(M2C_UNK);
    M2C_UNK textPutSprite(M2C_UNK, s32, s32, M2C_UNK, s32, M2C_UNK, M2C_UNK);
    f32 textMeasureString(char *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *);
    s32 strlen(char *);
    extern char lbl_8017F854[];
    extern M2C_UNK lbl_8017F870[];
    extern M2C_UNK lbl_801FE284;
    extern M2C_UNK lbl_801FE29C;
    extern M2C_UNK lbl_801FE2A4;
    char buf[0x58];
    M2C_UNK size[2];
    s32 id = arg1;
    s32 color;
    s32 x;
    s32 y;
    s32 row;
    s32 len;

    color = 0xA0A0A0FF;
    if (id == M2C_FIELD(arg0, u8 *, 7) + 0x100) {
        color = 0xFF8020FF;
    }
    row = id - 0x100;
    x = 0x11C;
    y = 0x60;
    if (row != 0) {
        x -= 0x50;
        y += row * 0x12 + 4;
    }
    textPutSize(0x12, 0x12);
    textPutColor(color);
    textPutPos(x, y);
    switch (id) {
    case 0x100:
        sprintf(buf, lbl_8017F854);
        len = strlen(buf);
        textPutSprite(0, (s32) (textMeasureString(buf, 0x12, 0x12, 0, 0, size) - 9.0f), y - 9, 0xA0, (len + 1) * 0x12, 0x5E, 0);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutStringPtr(&lbl_801FE29C);
        textPutFlagsAnd(-3);
        break;
    case 0x101:
        textPutFlagsOr(2);
        textPutStringPtr(&lbl_801FE2A4);
        textPutFlagsAnd(-3);
        break;
    case 0x102:
        textPutFlagsOr(2);
        textPutStringPtr(lbl_8017F870);
        textPutFlagsAnd(-3);
        break;
    case 0x103:
        textPutFlagsOr(2);
        textPutStringPtr(&lbl_801FE284);
        textPutFlagsAnd(-3);
        break;
    case 1:
    case 2:
    case 3:
    case 0x1FF:
        break;
    default:
        return 1;
    }
    return 0;
}

s32 trainingMenuInit(void) {
    extern void *heapAlloc(void *, s32);
    extern void trainingMenuUpdate(void);
    char *p = heapAlloc(mainHeap, 0x44);
    *(void **)((char *)pauseState + 8) = trainingMenuUpdate;
    *(void **)((char *)pauseState + 0xC) = p;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x2C) = 0;
    *(s16 *)(p + 0x2E) = 1;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 1;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x36) = 0;
    *(s16 *)(p + 0x38) = 0;
    *(s16 *)(p + 0x3A) = 0;
    *(s16 *)(p + 0x3C) = 0;
    *(s16 *)(p + 0x3E) = 0;
    *(s16 *)(p + 0x40) = 0;
    return 0;
}

s16 trainingMenuUpdate(BRCtx *a0, BRPad *a1)
{
    extern u8 sysWork[];
    extern char mainHeap[];
    extern void trainingMenuItem(void);
    extern void bgmSetVolume(s32);
    extern void fadeSetHold(s32);
    extern void heapFree(void *, void *);
    ObjA3 *menu = (ObjA3 *)a0;

    switch (a0->step) {
    case 0:
        a0->result = 0;
        dbgMenuInit(menu, (s32)trainingMenuItem, 0xF);
        a0->cursorKind = 0xFF;
        a0->b5 = 0;
        a0->arg = (s32)a0;
        a0->step++;
        break;
    case 1:
        if (a0->action == 0xB || a0->action == 0xC) {
            if (gameWork.fight->flags & 0x01000000) {
                gameWork.fight->flags |= 0x800000;
            } else if (a0->inputDisplay != 0) {
                gameWork.fight->flags &= ~0x800000;
            } else {
                gameWork.fight->flags |= 0x800000;
            }
        } else if (a0->inputDisplay != 0) {
            gameWork.fight->flags &= ~0x800000;
        } else {
            gameWork.fight->flags |= 0x800000;
        }
        if (pauseState[1] == 0) {
            if ((a1->pressed & 0x1000) || a1->err < 0) {
                sndRequest(0x300, 2, 0x7F00, 0);
                padRumbleStopAll();
                pauseState[1] = 0xF;
                pauseState[2] = 0;
                a0->cursor = 1;
                a0->state = 0;
                bgmSetVolume(0);
                *(u8 **)((char *)pauseState + 0x10) = padSetConfig((u8 *)1);
                if (((B4C328 *)padStates)[1].pressed & 0x1000) {
                    a0->pad = 1;
                }
                if (((B4C328 *)padStates)[0].pressed & 0x1000) {
                    a0->pad = 0;
                }
                if (a1->err < 0) {
                    a0->pad = -1 - a1->err;
                }
            }
            pauseState[0] = pauseState[1] ^ pauseState[2];
        } else if (pauseState[1] > 0) {
            if (a0->pad >= 0) {
                B4C328 *pads = (B4C328 *)padStates;
                a1->pressed = pads[a0->pad].pressed;
                a1->repeat = pads[a0->pad].repeat;
                a1->held = pads[a0->pad].held;
            }
            pauseState[2] = 0;
            if (a0->state == 0xF9) {
                a0->state = 0;
                if (a0->cursor == 0xD) {
                    if (Q32(sysWork, 0x5C) == 1) {
                        pauseState[1] = 0;
                        pauseState[2] = 0;
                        pauseState[0] = 0xF;
                        a0->timer = 0;
                        a0->step = 3;
                    }
                } else if (a0->cursor == 0xF && Q32(sysWork, 0x5C) == 0) {
                    fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                    fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                    fadeSetHold(0);
                    fadeStart(0, 0);
                    bgmSetVolume(-1);
                    a0->timer = 0;
                    a0->step++;
                    break;
                }
            }
            if (a0->state != 0xF8) {
                if (!(a1->held & 0x60)) {
                    dbgMenuRun(menu);
                }
                if ((a1->pressed & 0x200) || (a1->pressed & 0x1000)) {
                    goto decide;
                }
                if (a0->cursor == 1) {
                    if (a1->pressed & 0x100) {
decide:
                        sndRequest(0x300, 4, 0x7F00, 0);
                        pauseState[1] = -10;
                        pauseState[2] = 0;
                        pauseState[0] = 0xF;
                        gameWork.fight->flags &= ~0x01800000;
                        Q32(sysWork, 0x60) = 0;
                        Q32(sysWork, 0x64) = a0->action + 0x11;
                        Q32(sysWork, 0x68) = 0;
                        if (a0->block != 0) {
                            if (a0->block == 2) {
                                Q32(sysWork, 0x68) |= 1;
                            }
                            Q32(sysWork, 0x68) |= 2;
                        }
                        if (a0->quickRecovery != 0) {
                            Q32(sysWork, 0x68) |= 4;
                        }
                        if (a0->airRecovery != 0) {
                            if (a0->airRecovery & 8) {
                                Q32(sysWork, 0x68) |= 0x400;
                                Q32(sysWork, 0x68) |= ((a0->airRecovery & 7) + 1) << 7;
                            } else {
                                Q32(sysWork, 0x68) |= a0->airRecovery << 7;
                            }
                        }
                        if (a0->counterHit != 0) {
                            if (a0->counterHit == 2) {
                                Q32(sysWork, 0x68) |= 0x20;
                            }
                            Q32(sysWork, 0x68) |= 0x10;
                        }
                        if (a0->beastorize != 0) {
                            if (a0->beastorize == 2) {
                                Q32(sysWork, 0x68) |= 0x10000;
                            }
                            Q32(sysWork, 0x68) |= 8;
                        }
                        if (a0->evadeThrows != 0) {
                            Q32(sysWork, 0x68) |= a0->evadeThrows << 11;
                        }
                        if (a0->risingAttack != 0) {
                            Q32(sysWork, 0x68) |= 0x40;
                        }
                        if (a0->gaugeRecovery != 0) {
                            switch (a0->gaugeRecovery) {
                            case 1:
                                Q32(sysWork, 0x68) |= 0x4000;
                                break;
                            case 2:
                                Q32(sysWork, 0x68) |= 0x8000;
                                break;
                            case 3:
                                Q32(sysWork, 0x68) |= 0xC000;
                                break;
                            }
                        }
                        if (a0->allDisplay != 0) {
                            gameWork.fight->flags &= ~0x400000;
                        } else {
                            gameWork.fight->flags |= 0x400000;
                        }
                        taskSendAll(0x8000);
                    } else {
                        pauseState[0] = pauseState[1] ^ pauseState[2];
                    }
                } else if (a1->pressed & 0x100) {
                    s32 *n;
                    a0->state = 0xF8;
                    switch (a0->cursor) {
                    case 13:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        fadeFromTo(0, 0.0f, 255.0f, 10.0f);
                        fadeFromTo(1, 0.0f, 0.0f, 0.0f);
                        fadeSetHold(0);
                        fadeStart(0, 0);
                        bgmSetVolume(-1);
                        a0->timer = 0;
                        a0->step++;
                        break;
                    case 14:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        n = taskCreate(10, pausePadConfigTask, 0x10);
                        n[0] = 0;
                        n[2] = 0;
                        n[3] = (s32)a0;
                        break;
                    case 15:
                        sndRequest(0x300, 6, 0x7F00, 0);
                        n = taskCreate(10, pauseQuitTask, 0x14);
                        n[0] = 0;
                        n[3] = (s32)a1;
                        n[2] = (s32)a0;
                        break;
                    default:
                        a0->state = 0;
                        break;
                    }
                    pauseState[0] = pauseState[1] ^ pauseState[2];
                }
            }
        } else {
            if (pauseState[1] < 0) {
                pauseState[1]++;
            }
            if (pauseState[1] == 0) {
                bgmSetVolume(-1);
                padSetConfig(*(u8 **)((char *)pauseState + 0x10));
            }
            pauseState[0] = 0xF;
        }
        break;
    case 2:
        a0->timer++;
        if (a0->timer > 10) {
            if (a0->cursor == 0xD) {
                a0->action = 0;
                a0->allDisplay = 1;
                a0->block = 0;
                a0->inputDisplay = 1;
                a0->quickRecovery = 0;
                a0->airRecovery = 0;
                a0->counterHit = 0;
                a0->beastorize = 0;
                a0->evadeThrows = 0;
                a0->risingAttack = 0;
                a0->gaugeRecovery = 0;
                pauseState[1] = 0;
                pauseState[0] = 0xF;
                taskSendAll(1);
                a0->step = 1;
            } else {
                a0->step = 0xF0;
            }
        }
        break;
    case 3:
        a0->timer++;
        if (a0->timer > 10) {
            gameWork.pad0[0] &= ~0x20;
            a0->action = 0;
            a0->allDisplay = 1;
            a0->block = 0;
            a0->inputDisplay = 1;
            a0->quickRecovery = 0;
            a0->airRecovery = 0;
            a0->counterHit = 0;
            a0->beastorize = 0;
            a0->evadeThrows = 0;
            a0->risingAttack = 0;
            a0->gaugeRecovery = 0;
            fadeFromTo(0, 0.0f, 255.0f, 10.0f);
            fadeFromTo(1, 0.0f, 0.0f, 0.0f);
            fadeSetHold(0);
            fadeStart(0, 0);
            bgmSetVolume(-1);
            taskSendAll(1);
            pauseState[1] = 0;
            pauseState[0] = 0xF;
            a0->step = 1;
        }
        break;
    case 0xF0:
        a0->step++;
    case 0xF1:
        a0->step = -1;
        Q32(sysWork, 0x5C) = a0->result;
        Q32(pauseState, 8) = 0;
        Q32(pauseState, 0xC) = 0;
        heapFree(mainHeap, a0);
        return -1;
    }
    return pauseState[0];
}

/* Drawing steps shared by the items of trainingMenuItem's menu. */

/* "<" arrow: drawn wider for a few frames after the value was decreased */
#define DRAW_LEFT_ARROW(x)                      \
    if (selected && trainingArrowAnim < 0) {         \
        textPutX((x) - 18.0f);               \
        textPutSize(0x24, 0x12);                \
        if (Q32(sysWork, 0x34) & 2) {      \
            textPutColor(-1);                    \
        }                                       \
        textPutStringPtr((u32)&lbl_801FE2F0);        \
        textPutColor(color);                     \
        textPutSize(0x12, 0x12);                \
        trainingArrowAnim++;                         \
    } else {                                    \
        textPutX(x);                         \
        if (selected) {                         \
            textPutStringPtr((u32)&lbl_801FE2F0);    \
        } else {                                \
            textPutStringPtr((u32)&lbl_801FE2F4);    \
        }                                       \
    }

/* ">" arrow: drawn wider for a few frames after the value was increased */
#define DRAW_RIGHT_ARROW()                      \
    if (selected && trainingArrowAnim > 0) {         \
        textPutSize(0x24, 0x12);                \
        if (Q32(sysWork, 0x34) & 2) {      \
            textPutColor(-1);                    \
        }                                       \
        textPutStringPtr((u32)&lbl_801FE2F8);        \
        textPutColor(color);                     \
        textPutSize(0x12, 0x12);                \
        trainingArrowAnim--;                         \
    } else if (selected) {                      \
        textPutStringPtr((u32)&lbl_801FE2F8);        \
    } else {                                    \
        textPutStringPtr((u32)&lbl_801FE2FC);        \
    }

/* moves to where the value text is centered between the arrows */
#define CENTER_VALUE(str, w)                                            \
    textMeasureString((char *)(str), (w), 0x12, 0, 0, size);                  \
    textPutX((144.0f - size[0]) / 2.0f + (18.0f + trainingValueX));

#define MOVE_TO_RIGHT_ARROW()                                   \
    textMeasureString(blank, 0x12, 0x12, 0, 0, size);                 \
    textPutX((f32)(s16)trainingValueX + size[0] - 18.0f);

#define DRAW_LABEL(x, w)                        \
    textPutSize((w), 0x12);                     \
    textPutColor(color);                         \
    textPutX(x);                             \
    textPutString(buf);

#define DRAW_CENTERED()                         \
    textPutFlagsOr(2);                             \
    textPutSize(0x12, 0x12);                    \
    textPutColor(color);                         \
    textPutString(buf);                           \
    textPutFlagsAnd(-3);

#define ADJUST(field, max)                      \
    dir = menuAdjustValueDir(&(field), 0, (max), 1);   \
    if (dir != 0) {                             \
        trainingArrowAnim = dir * 6;                 \
    }

s32 trainingMenuItem(BRCtx *a, u16 arg1) {
    typedef struct StageWork { u8 pad0[0x10]; s32 stage; } StageWork;
    extern s32 lbl_8017F578[];
    extern char lbl_801FE284[8], lbl_801FE2A4[8], lbl_801FE2E8[8], lbl_801FE300[8];
    extern char lbl_801FE2F0[4], lbl_801FE2F4[4], lbl_801FE2F8[4], lbl_801FE2FC[4];
    extern u32 lbl_801FE2B4[2];
    extern f32 trainingLabelWidth;
    extern f32 trainingValueX;
    extern s32 trainingArrowAnim;
    extern u16 trainingLastItem;
    extern s32 menuAdjustValueDir(s16 *, s16, s16, s32);
    extern void trainingMenuHelp(void *, s16, s32);
    extern f32 textMeasureString(char *, s32, s32, s32, s32, f32 *);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern void textPutPushPos(s32, s32);
    extern void textPutPopPos(void);
    extern void textPutMoveY(s32);
    extern void textPutMoveX(s32);
    extern void textPutX(s32);
    extern char *strcpy(char *, const char *);
    extern char *strcat(char *, const char *);
    char buf[0x100];
    f32 size[2];
    s32 id = arg1;
    s32 *base = lbl_8017F578;
    char *title = (char *)base + 0x3C8;
    char *arrows = (char *)base + 0x5B4;
    char *label = (char *)base + 0x5C8;
    char *blank = (char *)base + 0x5DC;
    void *menu = a;
    u32 color;
    u32 altColor;
    s32 selected;
    s32 dir;
    s32 len;
    f32 x;
    u32 *onOff;

    if (id == a->cursor + 0x100) {
        color = 0xFF8020FF;
        altColor = 0x402008FF;
        selected = 1;
    } else {
        color = 0xA0A0A0FF;
        altColor = 0x404040FF;
        selected = 0;
    }
    if (selected) {
        trainingMenuHelp(menu, a->action, 0);
    }
    if (arg1 < 0x100 && trainingLastItem != arg1) {
        if (a->action >= 6 && a->action <= 10) {
            if (arg1 == 3) {
                a->cursor = 10;
            } else if (arg1 == 9) {
                a->cursor = 2;
            }
        }
        trainingLastItem = arg1;
        trainingArrowAnim = 0;
    }

    switch (id) {
    case 0x100:
        len = strlen(title);
        textPutSprite(0, textMeasureString(title, 0x12, 0x12, 0, 0, size) - 9.0f, 0x1B, 0xA0, (len + 1) * 0x12, 0x136, 0);
        strcpy(buf, label);
        strcat(buf, blank);
        trainingLabelWidth = textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        textMeasureString(label, 0x12, 0x12, 0, 0, size);
        trainingValueX = trainingLabelWidth + size[0];
        sprintf(buf, (char *)base + 0x5E8);
        textPutPushPos(0, 0x24);
        textPutSize(0x12, 0x12);
        textPutFlagsOr(2);
        textPutColor(-1);
        textPutString(buf);
        textPutMoveY(4);
        textPutFlagsAnd(-3);
        break;
    case 1:
        break;
    case 0x101:
        sprintf(buf, lbl_801FE2A4);
        DRAW_CENTERED();
        break;
    case 2:
        dir = menuAdjustValueDir(&a->action, 0, 14, 1);
        if (dir != 0) {
            s32 *stage;
            trainingArrowAnim = dir * 6;
            stage = &(*(StageWork **)((u8 *)&gameWork + 0x668))->stage;
            if (*stage != 0) {
                *stage = a->action + 0x11;
            } else {
                stage = &(*(StageWork **)((u8 *)&gameWork + 0x66C))->stage;
                if (*stage != 0) {
                    *stage = a->action + 0x11;
                }
            }
        }
        break;
    case 0x102:
        sprintf(buf, lbl_801FE2E8);
        len = strlen(buf);
        strcat(buf, arrows);
        x = textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        DRAW_CENTERED();
        DRAW_LEFT_ARROW(x + len * 0x12);
        textPutX(18.0f + (x + len * 0x12));
        switch (a->action) {
        case 11:
            textPutSize(0xA, 0x12);
            textPutMoveX(-4);
            break;
        case 12:
            textPutSize(0xA, 0x12);
            textPutMoveX(-4);
            break;
        case 13:
            break;
        case 14:
            textPutSize(0xC, 0x12);
            textPutMoveX(-3);
            break;
        }
        textPutStringPtr(base[a->action + 0x107]);
        textPutSize(0x12, 0x12);
        textPutX(9.0f + ((f32)(s16)x + size[0] - 18.0f));
        DRAW_RIGHT_ARROW();
        break;
    case 3:
        ADJUST(a->quickRecovery, 1);
        break;
    case 0x103:
        sprintf(buf, (char *)base + 0x5F8);
        strlen(buf);
        strcat(buf, arrows);
        textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        onOff = lbl_801FE2B4;
        CENTER_VALUE(onOff[a->quickRecovery], 0x12);
        textPutStringPtr(onOff[a->quickRecovery]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 4:
        ADJUST(a->airRecovery, 14);
        break;
    case 0x104:
        sprintf(buf, (char *)base + 0x608);
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->airRecovery > 1) {
            CENTER_VALUE(base[a->airRecovery + 0x14D], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr(base[a->airRecovery + 0x14D]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(base[a->airRecovery + 0x14D], 0x12);
            textPutStringPtr(base[a->airRecovery + 0x14D]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 5:
        ADJUST(a->counterHit, 2);
        break;
    case 0x105:
        sprintf(buf, (char *)base + 0x618);
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(base[a->counterHit + 0x11C], 0x12);
        textPutStringPtr(base[a->counterHit + 0x11C]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 6:
        ADJUST(a->beastorize, 2);
        break;
    case 0x106:
        sprintf(buf, (char *)base + 0x628);
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        CENTER_VALUE(base[a->beastorize + 0x16A], 0x12);
        textPutStringPtr(base[a->beastorize + 0x16A]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 7:
        ADJUST(a->evadeThrows, 5);
        break;
    case 0x107:
        sprintf(buf, (char *)base + 0x634);
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->evadeThrows > 1) {
            CENTER_VALUE(base[a->evadeThrows + 0x15C], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr(base[a->evadeThrows + 0x15C]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(base[a->evadeThrows + 0x15C], 0x12);
            textPutStringPtr(base[a->evadeThrows + 0x15C]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 8:
        ADJUST(a->risingAttack, 1);
        break;
    case 0x108:
        sprintf(buf, (char *)base + 0x644);
        strlen(buf);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        onOff = lbl_801FE2B4;
        CENTER_VALUE(onOff[a->risingAttack], 0x12);
        textPutStringPtr(onOff[a->risingAttack]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 9:
        ADJUST(a->gaugeRecovery, 3);
        break;
    case 0x109:
        sprintf(buf, (char *)base + 0x654);
        strlen(buf);
        strlen(buf);
        strcat(buf, arrows);
        textMeasureString(buf, 0x12, 0x12, 0, 0, size);
        if (a->action >= 6 && a->action <= 10) {
            color = altColor;
        }
        DRAW_LABEL(32.0f + trainingLabelWidth, 0x10);
        textPutSize(0x12, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->gaugeRecovery == 3) {
            CENTER_VALUE(base[a->gaugeRecovery + 0x166], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr(base[a->gaugeRecovery + 0x166]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(base[a->gaugeRecovery + 0x166], 0x12);
            textPutStringPtr(base[a->gaugeRecovery + 0x166]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 10:
        ADJUST(a->block, 2);
        break;
    case 0x10A:
        sprintf(buf, lbl_801FE300);
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        if (a->block == 1) {
            CENTER_VALUE(base[a->block + 0x119], 0xC);
            textPutSize(0xC, 0x12);
            textPutStringPtr(base[a->block + 0x119]);
            textPutSize(0x12, 0x12);
        } else {
            CENTER_VALUE(base[a->block + 0x119], 0x12);
            textPutStringPtr(base[a->block + 0x119]);
        }
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 11:
        ADJUST(a->allDisplay, 1);
        break;
    case 0x10B:
        sprintf(buf, (char *)base + 0x664);
        strlen(buf);
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        onOff = lbl_801FE2B4;
        CENTER_VALUE(onOff[a->allDisplay], 0x12);
        textPutStringPtr(onOff[a->allDisplay]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 12:
        ADJUST(a->inputDisplay, 1);
        break;
    case 0x10C:
        sprintf(buf, (char *)base + 0x674);
        strlen(buf);
        DRAW_LABEL(trainingLabelWidth, 0x12);
        DRAW_LEFT_ARROW(trainingValueX);
        onOff = lbl_801FE2B4;
        CENTER_VALUE(onOff[a->inputDisplay], 0x12);
        textPutStringPtr(onOff[a->inputDisplay]);
        MOVE_TO_RIGHT_ARROW();
        DRAW_RIGHT_ARROW();
        break;
    case 13:
        break;
    case 0x10D:
        sprintf(buf, (char *)base + 0x684);
        DRAW_CENTERED();
        break;
    case 14:
        break;
    case 0x10E:
        sprintf(buf, (char *)base + 0x2F8);
        DRAW_CENTERED();
        break;
    case 15:
        break;
    case 0x10F:
        sprintf(buf, lbl_801FE284);
        DRAW_CENTERED();
        break;
    case 0x1FF:
        textPutPopPos();
        break;
    default:
        return 1;
    }
    return 0;
}

void trainingMenuHelp(u8 *arg0, s32 arg1, s32 arg2) {
    extern char lbl_8017F578[];
    extern char *strcat(char *, const char *);
    extern void textPutPushPos(s32, s32);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern void textPutPopPos(void);
    char *str = lbl_8017F578;
    u32 color = 0xC0C0C0FF;
    char buf[512];

    buf[0] = 0;
    switch (arg0[7]) {
    case 0:
        break;
    case 1:
        strcat(buf, str + 0x6A4);
        break;
    case 2:
        switch (arg1) {
        case 0:
            strcat(buf, str + 0x6B4);
            break;
        case 1:
            strcat(buf, str + 0x6CC);
            break;
        case 2:
            strcat(buf, str + 0x6EC);
            break;
        case 3:
            strcat(buf, str + 0x714);
            break;
        case 4:
            strcat(buf, str + 0x740);
            break;
        case 5:
            strcat(buf, str + 0x760);
            break;
        case 6:
            strcat(buf, str + 0x78C);
            break;
        case 7:
            strcat(buf, str + 0x7B0);
            break;
        case 8:
            strcat(buf, str + 0x7D4);
            break;
        case 9:
            strcat(buf, str + 0x7F8);
            break;
        case 10:
            strcat(buf, str + 0x81C);
            break;
        case 11:
            strcat(buf, str + 0x840);
            strcat(buf, str + 0x860);
            strcat(buf, str + 0x898);
            break;
        case 12:
            strcat(buf, str + 0x8D4);
            strcat(buf, str + 0x860);
            strcat(buf, str + 0x898);
            break;
        case 13:
            strcat(buf, str + 0x900);
            break;
        case 14:
            strcat(buf, str + 0x92C);
            strcat(buf, str + 0x958);
            break;
        }
        break;
    case 3:
        strcat(buf, str + 0x97C);
        break;
    case 4:
        strcat(buf, str + 0x9B8);
        strcat(buf, str + 0x9E0);
        break;
    case 5:
        strcat(buf, str + 0xA10);
        break;
    case 6:
        strcat(buf, str + 0xA40);
        break;
    case 7:
        strcat(buf, str + 0xA70);
        break;
    case 8:
        strcat(buf, str + 0xA8C);
        break;
    case 9:
        strcat(buf, str + 0xAB0);
        strcat(buf, str + 0xAE8);
        break;
    case 10:
        strcat(buf, str + 0xB18);
        break;
    case 11:
        strcat(buf, str + 0xB38);
        break;
    case 12:
        strcat(buf, str + 0xB60);
        break;
    case 13:
        strcat(buf, str + 0xB7C);
        break;
    case 14:
        strcat(buf, str + 0xBB4);
        break;
    case 15:
        strcat(buf, str + 0xBDC);
        break;
    }
    textPutPushPos(0x20, 0x168);
    textPutSize(0x14, 0x14);
    textPutSprite(0, 0, 0x15C, 0xA0, 0x280, 0x5C, 0);
    textPutColor(color);
    textPutFlagsOr(0x13);
    textPutString(buf);
    textPutFlagsAnd(-0x14);
    textPutPopPos();
}

s32 dbgSelectPreviewTask(s32 *self, u32 ev) {
    extern void viewCamCreate();
    extern void viewLightCreate();
    extern void viewCamFree();
    extern void viewLightFree();
    extern s32 gamePreload();
    extern s32 chrCreate();
    extern void *memset();
    extern u8 lbl_8018031C[];
    SelectLoader *loader = (SelectLoader *)self;
    s32 i;

    if (ev != 0) {
        if (ev & 1) {
            loader->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (loader->state) {
    case 0xF1:
        break;
    case 0: {
        void *r;
        viewCamCreate();
        viewLightCreate(0, 0, 0);
        gameWork.fight = (SelectWork *)heapAlloc(mainHeap, sizeof(SelectWork));
        memset(gameWork.fight, 0, sizeof(SelectWork));
        r = scrCreate((s32)lbl_8018031C, 0xC, 0);
        if (r != 0) {
            *(SelectWork **)(*(s32 *)((u8 *)r + 0x18) + 0x68) = gameWork.fight;
        }
        for (i = 0; i < gameWork.playerMax; i++) {
            loader->chr[i] = -1;
            loader->color[i] = -1;
            loader->unk_34[i] = 0;
            loader->step[i] = 0;
            loader->script[i] = 0;
        }
        loader->state++;
        break;
    }
    case 1:
    case 0xF0:
        loader->flags |= 0x20;
        if (((s32 *)sysWork)[0x54 / 4] == 0 && ((s32 *)sysWork)[0x58 / 4] == 0) {
            loader->flags &= ~0x20;
            for (i = 0; i < gameWork.playerMax; i++) {
                s32 status = loader->source->playerFlags[i];
                s32 a;
                s32 b;
                if (status == 0 || loader->source->decided[i] < 0) continue;
                switch (loader->step[i]) {
                case 0:
                    a = loader->source->chars[loader->source->cursor[i]] & 0xFF;
                    b = loader->source->color[i];
                    if (status & 0x20) break;
                    if (loader->chr[i] == a && loader->color[i] == b) break;
                    loader->unk_34[i] = 0;
                    loader->chr[i] = a;
                    loader->color[i] = b;
                    loader->step[i]++;
                    break;
                case 1:
                    gameWork.fight->msg = 0x17;
                    gameWork.fight->msgArg = i;
                    taskSendAll(0x100);
                    loader->step[i]++;
                    break;
                case 2:
                    loader->step[i]++;
                    break;
                case 3:
                    switch (i) {
                    case 0: assetFreeByFlags(0x4000000, 0x30000); break;
                    case 1: assetFreeByFlags(0x8000000, 0x30000); break;
                    case 2: assetFreeByFlags(0x10000000, 0x30000); break;
                    case 3: assetFreeByFlags(0x20000000, 0x30000); break;
                    }
                    loader->script[i] = 0;
                    loader->step[i]++;
                    if (loader->chr[i] == 0) loader->step[i] = 0;
                    break;
                case 4:
                    switch (i) {
                    case 2:
                        break;
                    case 0: gamePreload(-1, loader->chr[i], loader->color[i], -1, -1, 1); break;
                    case 1: gamePreload(-1, -1, -1, loader->chr[i], loader->color[i], 1); break;
                    }
                    loader->step[i]++;
                    break;
                case 5:
                    loader->script[i] = chrCreate(i, 0, loader->chr[i], loader->color[i], 0, 0x64, 2);
                    loader->step[i]++;
                    break;
                case 6:
                    loader->step[i]++;
                    break;
                case 7:
                    loader->step[i] = 0;
                    break;
                }
                if (loader->step[i] != 0) loader->flags |= 0x20;
            }
        }
        break;
    }
    switch (loader->state) {
    case 0:
    case 1:
        break;
    case 0xF0:
        if (!(loader->flags & 0x20)) loader->state = 0xF1;
    case 0xF1:
        viewCamFree();
        viewLightFree();
        heapFree(mainHeap, (s32)gameWork.fight);
        taskDelete(self);
        break;
    }
    return 0;
}

static inline s32 SelectFindStage(Fn50F90Obj *obj, s32 id) {
    s32 i;
    for (i = 0; i < 11; i++) {
        if (id != (obj->stages[i] & 0xFF)) continue;
        return i;
    }
    return 0;
}

static inline s32 SelectFindChara(Fn50F90Obj *obj, s32 id) {
    s32 i;
    for (i = 0; i < 18; i++) {
        s32 entry = obj->chars[i];
        s32 chara = entry & 0xFF;
        if (id != chara) continue;
        return i;
    }
    return 0;
}

static s32 dbgSelectChrs[4];
static s32 dbgSelectColors[4];
static s32 dbgSelectMembers[4][9];
static s32 dbgSelectMemberColors[4][9];

s32 dbgSelectInit(Fn50F90Obj *obj) {
    extern s32 dbgSelectStage;
    extern u8 lbl_801801E8[];
    extern u8 lbl_80180214[];
    int i;
    int j;

    if (dbgSelectStage < 0) {
        for (i = 0; i < 4; i++) {
            dbgSelectChrs[i] = 0;
            dbgSelectColors[i] = 1;
            for (j = 0; j < 9; j++) {
                dbgSelectMembers[i][j] = 0;
                dbgSelectMemberColors[i][j] = 1;
            }
        }
        dbgSelectStage = 0;
        dbgSelectChrs[0] = 0x11;
        dbgSelectColors[0] = 0;
        dbgSelectChrs[1] = 0xB;
        for (j = 0; j < 9; j++) {
            dbgSelectMemberColors[0][j] = 0;
        }
    }
    obj->workFlags = 0;
    obj->state = 0;
    obj->unk4 = 0;
    obj->stages = (s32 *)lbl_801801E8;
    obj->chars = (s32 *)lbl_80180214;
    obj->stageCount = 11;
    obj->charCount = 18;
    obj->stage = SelectFindStage(obj, dbgSelectStage);
    obj->unk28 = 0;
    obj->decider = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        obj->flags[i] = 0;
        obj->decided[i] = -1;
        if (!(gameWork.players[i].flags & 1)) continue;
        for (j = 0; j < 9; j++) {
            obj->memberCount[i] = 0;
            obj->members[i][j] = -1;
            obj->memberColors[i][j] = -1;
        }
        if (gameWork.players[i].state == 2) {
            obj->flags[i] = 1;
            obj->decided[i] = 0;
            obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
            obj->color[i] = dbgSelectColors[i];
            if (gameWork.players[i].flags & 0x40) {
                obj->decided[i] = 1;
                obj->decider = i;
            }
            if (gameWork.mode == 8) {
                obj->flags[i] = 0x10;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectMembers[i][0]);
                obj->color[i] = dbgSelectMemberColors[i][0];
            }
        } else {
            obj->flags[i] = 2;
            obj->decided[i] = -1;
            obj->cursor[i] = SelectFindChara(obj, gameWork.cpuChr);
            obj->color[i] = gameWork.cpuColor;
            if (gameWork.mode == 4) {
                obj->flags[i] = 4;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
                obj->color[i] = dbgSelectColors[i];
            }
            if (gameWork.mode == 7) {
                obj->flags[i] = 8;
                obj->cursor[i] = SelectFindChara(obj, dbgSelectChrs[i]);
                obj->color[i] = dbgSelectColors[i];
            }
        }
    }
    ((s32 *)sysWork)[0x54 / 4] = 0;
    ((s32 *)sysWork)[0x58 / 4] = 0;
    obj->workFlags |= 0x10;
    return 0;
}

s32 fn_8005082C(void) {
    return 0;
}

s32 dbgSelectHasStage(void) {
    switch (gameWork.mode) {
    case 2:
    case 5:
    case 6:
        if (gameCountActive(0)) {
            return 0;
        }
        return 1;
    case 0:
    case 1:
    case 3:
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    default:
        return 1;
    }
}

extern s16 dbgSelectVoices[];
void dbgSelectFixColors(Fn50F90Obj *obj) {
    s32 flags;
    s32 count;
    s32 i;
    s32 j;

    count = gameWork.playerMax;
    for (i = 0; i < count; i++) {
        flags = obj->flags[i];
        if (flags != 0 && obj->decided[i] < 0) {
            if (flags & 2) {
                for (j = 0; j < count; j++) {
                    if (obj->flags[j] != 0 && obj->decided[j] > 0
                        && (obj->chars[obj->cursor[j]] & 0xFF) == (obj->chars[obj->cursor[i]] & 0xFF)
                        && obj->color[j] == obj->color[i]) {
                        if (obj->color[i] == 0) {
                            obj->color[i]++;
                        } else {
                            obj->color[i] = 0;
                        }
                        gameWork.cpuColor = obj->color[i];
                        break;
                    }
                }
                obj->decided[i] = 1;
                if (!(obj->workFlags & 8)) {
                    sndRequest(0x300, dbgSelectVoices[obj->chars[obj->cursor[i]] & 0xFF], 0x7F00, 0xF);
                }
                return;
            }
            if (flags & 4) {
                obj->decided[i] = 0;
                return;
            }
            if (flags & 8) {
                obj->decided[i] = 0;
                return;
            }
        }
    }
}

static inline s32 SelectIsTaken(Fn50F90Obj *obj, s32 idx, s32 cursor) {
    s32 i;
    for (i = 0; i < obj->memberCount[idx]; i++) {
        if (obj->members[idx][i] == cursor) {
            return 1;
        }
    }
    return 0;
}

static inline s32 SelectFindCursor(Fn50F90Obj *obj, s32 id) {
    s32 i;
    for (i = 0; i < 18; i++) {
        if (id == (obj->chars[i] & 0xFF)) {
            return i;
        }
    }
    return 0;
}

s32 dbgSelectDecide(Fn50F90Obj *obj, s32 idx, s32 color) {
    extern u16 HSD_Rand();
    extern s16 dbgSelectVoices[];
    s32 id = -1;
    s32 i, cnt, target;
    s32 chr;

    if (obj->chars[obj->cursor[idx]] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    if (obj->flags[idx] & 0x10) {
        if (SelectIsTaken(obj, idx, obj->cursor[idx])) {
            sndRequest(0x300, 3, 0x7F00, 0);
            return 0;
        }
    }
    sndRequest(0x300, 1, 0x7F00, 0);
    if (!(obj->workFlags & 8)) {
        sndRequest(0x300, dbgSelectVoices[id], 0x7F00, 5);
    }
    if ((obj->chars[obj->cursor[idx]] & 0xFF) == 0) {
        target = ((obj->charCount - 1) * (s32)HSD_Rand()) / 65536 + 1;
        id = 0;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if ((obj->chars[i] & 0xFF) != 0 && !(obj->chars[i] & 0x1000)) {
                if (!SelectIsTaken(obj, idx, i)) {
                    if (cnt == target) {
                        obj->cursor[idx] = i;
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    if (id < 0) {
        id = obj->chars[obj->cursor[idx]] & 0xFF;
    }
    if (obj->flags[idx] & 0x10) {
        dbgSelectMembers[idx][obj->memberCount[idx]] = id;
        chr = obj->chars[obj->cursor[idx]] & 0xFF;
        obj->members[idx][obj->memberCount[idx]] = chr;
        obj->memberColors[idx][obj->memberCount[idx]] = color;
        gameWork.players[idx].members[obj->memberCount[idx]] = chr;
        gameWork.players[idx].memberColors[obj->memberCount[idx]] = color;
        obj->memberCount[idx]++;
        if (obj->memberCount[idx] >= gameWork.winsNeeded) {
            gameWork.players[idx].flags |= 0x40;
            if (obj->decider < 0) {
                obj->decider = idx;
            }
            obj->decided[idx] = 1;
        } else {
            obj->cursor[idx] = SelectFindCursor(obj, dbgSelectMembers[idx][obj->memberCount[idx]]);
            obj->color[idx] = dbgSelectMemberColors[idx][obj->memberCount[idx]];
            obj->busyCount++;
        }
        return 1;
    }
    dbgSelectChrs[idx] = id;
    chr = obj->chars[obj->cursor[idx]] & 0xFF;
    for (i = 0; i < gameWork.playerMax; i++) {
        if (obj->flags[i] != 0 && obj->decided[i] > 0 && chr == (obj->chars[obj->cursor[i]] & 0xFF) && obj->color[i] == color) {
            if (color == 0) {
                color++;
            } else {
                color = 0;
            }
            break;
        }
    }
    if (obj->decider < 0) {
        obj->decider = idx;
    }
    obj->color[idx] = color;
    obj->decided[idx] = 1;
    if (obj->flags[idx] & 4) {
        gameWork.cpuChr = chr;
        gameWork.cpuColor = color;
    } else {
        gameWork.players[idx].flags |= 0x40;
        recordAddUse(&gameWork.players[idx], 0);
        gameWork.players[idx].chr = chr;
        gameWork.players[idx].color = color;
    }
    return 1;
}

s32 dbgSelectPlayer(Fn50F90Obj *obj, s32 idx, s32 unused) {
    s32 i = idx;
    if ((s32)obj->flags[idx] == 0) {
        return -1;
    }
    obj->flags[idx] &= ~0x20;
    if (obj->decided[idx] < 0) {
        obj->busyCount++;
        return 0;
    }
    if (obj->decided[idx] != 0) {
        return 0;
    }
    if (obj->flags[idx] & 0xC) {
        i = obj->decider;
    }
    if (padStates[i].repeat & 0x10008) {
        sndRequest(0x300, 0, 0x7F00, 0);
        obj->cursor[idx]--;
    }
    if (padStates[i].repeat & 0x20004) {
        sndRequest(0x300, 0, 0x7F00, 0);
        obj->cursor[idx]++;
    }
    if (obj->cursor[idx] < 0) {
        obj->cursor[idx] = obj->charCount - 1;
    }
    if (obj->cursor[idx] >= obj->charCount) {
        obj->cursor[idx] = 0;
    }
    if ((padStates[i].pressed & 0x100) && dbgSelectDecide(obj, idx, 0) != 0) {
        return 1;
    }
    if ((padStates[i].pressed & 0x200) && dbgSelectDecide(obj, idx, 1) != 0) {
        return 1;
    }
    if (padStates[i].held & 0xF000F) {
        obj->flags[idx] |= 0x20;
    }
    obj->busyCount++;
    return 0;
}

s32 dbgSelectDecideStage(s32 *arg0) {
    extern s32 dbgSelectStage;
    extern u16 HSD_Rand();
    s32 n;
    u32 *tbl;
    s32 i, cnt, target;
    u32 v;
    if (((u32 *)arg0[5])[arg0[9]] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    dbgSelectStage = -1;
    if ((u8)((u32 *)arg0[5])[arg0[9]] == 0) {
        target = ((arg0[7] - 1) * (s32)HSD_Rand()) / 65536;
        dbgSelectStage = 0;
        n = arg0[7];
        tbl = (u32 *)arg0[5];
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= n) i = 0;
            v = tbl[i];
            if ((u8)v != 0 && !(v & 0x1000)) {
                if (cnt == target) {
                    arg0[9] = i;
                    break;
                }
                cnt++;
            }
            i++;
        }
    }
    *(s32 *)((u8 *)&gameWork + 0x44) = (u8)((u32 *)arg0[5])[arg0[9]];
    if (dbgSelectStage < 0) {
        dbgSelectStage = *(s32 *)((u8 *)&gameWork + 0x44);
    }
    sndRequest(0x300, 1, 0x7F00, 0);
    arg0[10] = arg0[10] + 1;
    return 1;
}

static inline s32 checkCancel_800512BC(s32 *arg0) {
    arg0[0] &= ~1;
    if (gameWork.mode == 2 && *(s32 *)((u8 *)&gameWork + 0x48) != 0) {
        return 0;
    }
    arg0[0] |= 1;
    if (padAll[10] & 0x10) {
        sndRequest(0x300, 5, 0x7F00, 0);
        arg0[0] |= 2;
        return -1;
    }
    return 0;
}

static inline void SelectJoinPlayers(Fn50F90Obj *obj) {
    s32 i;
    for (i = 0; i < gameWork.playerMax; i++) {
        if ((gameWork.players[i].flags & 1) && (obj->flags[i] & 2) && gameWork.players[i].state == 2) {
            obj->flags[i] = 1;
            obj->decided[i] = 0;
            obj->cursor[i] = SelectFindCursor(obj, dbgSelectChrs[i]);
            obj->color[i] = dbgSelectColors[i];
        }
    }
}

typedef struct PadEnt_800512BC { u32 repeat; u32 held; u32 pressed; u8 padC[0x34]; } PadEnt_800512BC;
typedef struct PadTable_800512BC { u8 pad0[0x20]; PadEnt_800512BC pads[4]; } PadTable_800512BC;

s32 dbgSelectUpdate(Fn50F90Obj *obj, s32 arg1) {
    PadEnt_800512BC *pads;
    s32 i;
    s32 cnt;
    s32 done;
    if (checkCancel_800512BC((s32 *)obj) != 0) {
        return -1;
    }
    SelectJoinPlayers(obj);
    switch (obj->state) {
    case 0:
        obj->busyCount = 0;
        cnt = 0;
        for (i = 0; i < gameWork.playerMax; i++) {
            if (dbgSelectPlayer(obj, i, arg1) > 0) {
                cnt++;
            }
        }
        if (cnt != 0) {
            dbgSelectFixColors(obj);
        }
        if (obj->busyCount == 0) {
            *(u32 *)&gameWork |= 1;
            if (dbgSelectHasStage()) {
                obj->state++;
            } else {
                obj->state = 0xF0;
            }
        }
        break;
    case 1:
        pads = ((PadTable_800512BC *)padStates)->pads;
        if (pads[obj->decider].repeat & 0x10008) {
            sndRequest(0x300, 0, 0x7F00, 0);
            obj->stage--;
        }
        if (pads[obj->decider].repeat & 0x20004) {
            sndRequest(0x300, 0, 0x7F00, 0);
            obj->stage++;
        }
        if (obj->stage < 0) {
            obj->stage = obj->stageCount - 1;
        }
        if (obj->stage >= obj->stageCount) {
            obj->stage = 0;
        }
        if ((padStates[obj->decider].pressed & 0x300) && dbgSelectDecideStage((s32 *)obj) != 0) {
            done = 1;
        } else {
            done = 0;
        }
        if (done > 0) {
            obj->state = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}

void textPrintf(u32 a, u32 b, s32 c, s32 fmt, ...) {
    extern void vsprintf(void *, s32, void *);
    extern void textPutColor(s32);
    extern void textPutSize(u8, u8);
    extern void textPutFlagsOr(s32);
    extern void textPutString(void *);
    extern void textPutFlagsAnd(s32);
    struct { char b[0x100]; } buf;
    struct { VaList ap; } v;
    va_start_(v.ap, fmt);
    vsprintf(&buf, fmt, v.ap);
    textPutColor(c);
    textPutSize(a, b);
    textPutFlagsOr(1);
    textPutString(&buf);
    textPutFlagsAnd(-2);
}

extern char lbl_801FE3E4, lbl_801FE3EC, lbl_801FE3F0, lbl_801FE3F8, lbl_801FE3FC, lbl_801FE404, lbl_801FE40C;
void dbgSelectDrawCursor(int *p, int n, s32 unused) {
    int *r;
    int *q = p + n;
    int i;
    if (q[0xE] == 0) return;
    textPutPos(n * 0x32 + 0x96, 0x96);
    r = p + n * 9;
    for (i = 0; i < p[8]; i++) {
        if (i == q[0x16]) {
            if (q[0xE] & 9) {
                switch (q[0x12]) {
                case -1: break;
                case 0: textPrintf(12, 12, -1, (s32)&lbl_801FE3E4, n + 1); break;
                case 1: textPrintf(12, 12, -1, (s32)&lbl_801FE3EC, n + 1); break;
                }
            }
            if (q[0xE] & 6) {
                switch (q[0x12]) {
                case -1: break;
                case 0: textPrintf(12, 12, -1, (s32)&lbl_801FE3F0); break;
                case 1: textPrintf(12, 12, -1, (s32)&lbl_801FE3F8); break;
                }
            }
            if (q[0xE] & 0x10) {
                switch (q[0x12]) {
                case -1: break;
                case 0:
                    textPrintf(12, 12, -1, (s32)&lbl_801FE3FC, n + 1);
                    continue;
                }
            }
        }
        {
            int j;
            for (j = 0; j < ((s32 *)&gameWork)[0x16]; j++) {
                if (i == r[0x22 + j]) {
                    textPrintf(12, 12, -1, (s32)&lbl_801FE404, n + 1, j + 1);
                    break;
                }
            }
        }
        textPrintf(12, 12, -1, (s32)&lbl_801FE40C);
    }
}

extern char lbl_801801E8[];
extern char lbl_801FE3D4, lbl_801FE3D8, lbl_801FE3E0, lbl_801FE410;
static inline void dbgSelectDraw_chars(int *p, s32 arg1, char *b) {
    extern void textPutPos(s32, s32);
    int i;
    textPutPos(0x32, 0x64);
    textPrintf(12, 12, -1, (s32)(b + 0x1D4));
    textPutPos(0x32, 0x96);
    for (i = 0; i < p[8]; i++) {
        u32 f = ((u32 *)p[6])[i];
        if (f & 0x1000) {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3D4, i);
        } else if ((f & 0xFF) == 0) {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3D8, i);
        } else {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(b + 0xB0))[f & 0xFF]);
        }
    }
    for (i = 0; i < ((s32 *)&gameWork)[0x15]; i++) {
        dbgSelectDrawCursor(p, i, arg1);
    }
}

static inline void dbgSelectDraw_stages(int *p, char *b) {
    extern void textPutPos(s32, s32);
    int j, i;
    textPutPos(0x190, 0x64);
    textPrintf(12, 12, -1, (s32)(b + 0x1E8));
    textPutPos(0x190, 0x96);
    for (i = 0; i < p[7]; i++) {
        u32 f = ((u32 *)p[5])[i];
        if (f & 0x1000) {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3D4, i);
        } else if ((f & 0xFF) == 0) {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3D8, i);
        } else {
            textPrintf(12, 12, -1, (s32)&lbl_801FE3E0, ((s32 *)(b + 0xF8))[f & 0xFF]);
        }
    }
    textPutPos(0x1F4, 0x96);
    for (j = 0; j < p[7]; j++) {
        if (j == p[9]) {
            if (p[10] == 0) {
                textPrintf(12, 12, -1, (s32)&lbl_801FE410, p[13] + 1);
            } else {
                textPrintf(12, 12, -1, (s32)&lbl_801FE3EC, p[13] + 1);
            }
        }
        textPrintf(12, 12, -1, (s32)&lbl_801FE40C);
    }
}

s32 dbgSelectDraw(int *p, s32 arg1) {
    extern void textPutPos(s32, s32);
    char *b = lbl_801801E8;
    if (p[0] & 1) {
        textPutPos(0x190, 0x190);
        textPrintf(12, 12, -1, (s32)(b + 0x1F8));
    }
    switch (p[2]) {
    case 0:
        dbgSelectDraw_chars(p, arg1, b);
        break;
    default:
        dbgSelectDraw_chars(p, arg1, b);
        if (dbgSelectHasStage()) {
            dbgSelectDraw_stages(p, b);
        }
        break;
    }
    return 1;
}
