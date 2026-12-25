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
extern s32 lbl_801FF4A8;
extern s32 fileGetMode(void);
extern u32 dvdFileGetLength(s32);
extern s32 fcacheAdd(s32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern void *dbgInitMemGraph(void);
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
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
extern void __assert(void *, int, void *);
extern u8 *lbl_801FF340;
extern s16 lbl_801AA188[];
u8 frameWait(void);
void frameDraw(void);
void heapFree();
int heapAlloc();
void *heapAllocEnd(char *heap, s32 size);
void heapReport(void *arg0);
s32 heapCountFree(void *arg0);
s32 heapCountUsed(s32 arg0);
s32 heapGetBlockSize(void *arg0, s32 arg1);
s32 poolCreate(s32 arg0, s32 arg1);
int taskGetCount(void);
s32 dbgPrintf(const char *fmt, ...);
void padUpdate(void);
void padRumbleStopAll(void);
extern void hsdDumpClassStat(int, int, int);
extern void objHeapGetInfo(void *, void *);
extern void objAllocGetTotal(void);
extern void objHeapGetFree(void);
extern void objAllocGetUsed(void);
extern void objAllocGetFree(void);
extern void HSD_ObjDumpStat(void);
extern void dbgReportMemory(void);
extern void aramFileReport(s32);
extern void packReport(s32);
extern char lbl_8017B8B8[];
extern char lbl_801FC2E0[];
extern char lbl_801FD8B8;
void dbgReportStats(s32 arg0) {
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
        objHeapGetInfo(sp10, spC);
        objAllocGetTotal();
        objHeapGetFree();
        objAllocGetUsed();
        objAllocGetFree();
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
        dbgReportMemory();
        if (var_r30 > 2) {
            heapReport(lbl_801A8760);
        }
        aramFileReport(0);
        packReport(0);
    }
    HSD_GetHeap();
    if (OSCheckHeap() > 0) {
        heapCountUsed((s32)lbl_801A8760);
        heapCountFree(lbl_801A8760);
    }
    taskGetCount();
}

void sysReset(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK frameWait();
    M2C_UNK frameDraw();
    M2C_UNK HSD_VISetUserPreRetraceCallback(M2C_UNK);
    padRumbleStopAll();
    HSD_VISetUserPreRetraceCallback(0);
    HSD_VISetUserPostRetraceCallback(0);
    HSD_VISetBlack(1);
    frameDraw();
    frameWait();
    frameDraw();
    frameWait();
    OSResetSystem(0, 1, 0);
loop_1:
    goto loop_1;
}

void sysCheckReset(void) {
    M2C_UNK OSResetSystem(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK frameWait();
    M2C_UNK frameDraw();
    u32 flags = *(u32 *)(lbl_801A8D78 + 0x1370);
    if ((flags & 0x10) && !(flags & 4)) {
        audioStopAllSounds();
        bgmStop();
        if (fileReqGetCount() == 0 && OSGetResetSwitchState() == 0) {
            padRumbleStopAll();
            HSD_VISetUserPreRetraceCallback(0);
            HSD_VISetUserPostRetraceCallback(0);
            HSD_VISetBlack(1);
            frameDraw();
            frameWait();
            frameDraw();
            frameWait();
            OSResetSystem(0, 1, 0);
            while (1) {
            }
        }
    }
}

void dbgPanic(void *fmt, ...) {
    VaList ap;
    va_start_(ap, fmt);
    *(s32 *)1 = 0;
}

void *dbgInitMemGraph(void) {
    extern s16 lbl_801AA188[];
    extern s32 lbl_801AA210[];
    extern s32 lbl_801FD8A8;
    extern s32 lbl_801FD8AC;
    extern s32 lbl_801FD8B0;
    extern s32 lbl_801FD8B4;
    extern u32 *hsdGetMemReport();
    extern void HSD_GetHeap();
    extern u32 OSCheckHeap();
    Col8B380 sp8;
    f32 frac;
    f32 sum;
    u32 osHeapFree;
    s32 total;
    u32 *mem;
    s32 *ip = lbl_801AA210;
    f32 *fp = (f32 *)lbl_801AA210;
    s32 *p88;

    if (lbl_801AA188[0] <= 1) {
        return 0;
    }
    mem = hsdGetMemReport();
    HSD_GetHeap();
    osHeapFree = OSCheckHeap();
    total = (u32)(mem[0] + 0xFFFFF) >> 20;
    if (total == 0) {
        return 0;
    }
    ip[1] = 1;
    ip[2] = total;
    *(s32 *)&sp8 = lbl_801FD8A8;
    ip[3] = *(s32 *)&sp8;
    ip[4] = -1;
    p88 = &ip[0x22];
    ip[0] = (s32)p88;
    ip[0x23] = 2;
    frac = (f32)(mem[1] + 0x80000) / 1048576.0f / total;
    sum = frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x24] = sum;
    ip[0x25] = *(s32 *)&sp8;
    frac = (f32)mem[2] / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x26] = sum;
    ip[0x27] = lbl_801FD8AC;
    frac = (f32)mem[3] / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x28] = sum;
    ip[0x29] = lbl_801FD8B0;
    frac = (f32)(mem[4] - osHeapFree) / 1048576.0f / total;
    sum += frac;
    if (sum > 1.0f) {
        sum = 1.0f;
    }
    fp[0x2A] = sum;
    ip[0x2B] = lbl_801FD8B4;
    fp[0x2C] = -1.0f;
    *p88 = 0;
    return ip;
}

void dbgPrintMemory(void) {
    extern char lbl_8017B8B8[];
    extern s32 __OSCurrHeap;
    extern u32 *hsdGetMemReport(void);
    extern void HSD_GetHeap(void);
    extern u32 OSCheckHeap(void);
    extern s32 OSAllocFromHeap(s32, s32);
    extern void OSFreeToHeap(s32, s32);
    extern s32 osHeapGetCount(void);
    char *s = lbl_8017B8B8;
    u32 *p;
    u32 total;
    s32 n;
    s32 blk;
    u32 v;
    if (lbl_801AA188[0] > 1) {
        p = hsdGetMemReport();
        HSD_GetHeap();
        total = OSCheckHeap();
        v = p[0] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0x84, v);
        v = (p[1] + 0x80000) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0x98, v);
        v = p[2] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0xAC, v);
        v = p[3] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0xC0, v);
        v = p[4] >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0xD4, v, p[4]);
        v = (p[4] - total) >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0xEC, v, p[4] - total);
        v = total >> 10;
        if (v > 99999) v = 99999;
        dbgPrintf(s + 0x104, v, total);
        n = 1;
        for (;;) {
            blk = OSAllocFromHeap(__OSCurrHeap, n << 17);
            if (blk == 0) break;
            OSFreeToHeap(__OSCurrHeap, blk);
            n++;
        }
        dbgPrintf(s + 0x11C, n << 7, n << 17);
        dbgPrintf(s + 0x134, osHeapGetCount());
    }
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define HEAP_REPORT (void)

void dbgReportMemory(void) {
    extern u32 *hsdGetMemReport(void);
    extern void HSD_GetHeap(void);
    extern u32 OSCheckHeap(void);
    extern s32 osHeapGetCount(void);
    u32 *p;
    u32 total;
    if (lbl_801AA188[0] > 1) {
        p = hsdGetMemReport();
        HSD_GetHeap();
        total = OSCheckHeap();
        HEAP_REPORT(p[0] >> 10);
        HEAP_REPORT((p[1] + 0x80000) >> 10);
        HEAP_REPORT(p[2] >> 10);
        HEAP_REPORT(p[3] >> 10);
        HEAP_REPORT(p[4] >> 10, p[4]);
        HEAP_REPORT((p[4] - total) >> 10, p[4] - total);
        HEAP_REPORT(total >> 10);
        HEAP_REPORT(osHeapGetCount());
    }
}

s32 randGet(void) {
    extern u32 lbl_801FF498;
    lbl_801FF498 = (lbl_801FF498 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FF498 >> 0x10U) & 0x7FFF;
}

extern void srand(s32);
extern s32 lbl_801FF498;
void randSeed(s32 arg0) {
    s32 var_r31;

    var_r31 = arg0;
    if (var_r31 == 0) {
        var_r31 += 1;
    }
    lbl_801FF498 = var_r31;
    srand(var_r31);
    *(s32 *)lbl_801FF340 = var_r31;
}

void fileInit() {
    M2C_UNK F_SetMode();
    M2C_UNK fcacheInit(M2C_UNK, M2C_UNK);
    M2C_UNK aramFileInit(M2C_UNK);
    M2C_UNK packInit(M2C_UNK);
    F_SetMode();
    fcacheInit(0, 0);
    packInit(0);
    aramFileInit(0);
}

void F_SetMode(s32 arg0) {
    extern char lbl_8017BA18[];
    extern s16 lbl_801FF4A0;
    extern void dbgPanic(const char *, ...);
    extern void fileMode1Init();
    lbl_801FF4A0 = (s16)arg0;
    switch (lbl_801FF4A0) {
    case 0:
        break;
    case 1:
        fileMode1Init();
        break;
    case 2:
        break;
    default:
        dbgPanic(lbl_8017BA18);
        break;
    }
}

s32 fileGetMode(void) {
    extern s16 lbl_801FF4A0;
    return lbl_801FF4A0;
}

s32 F_Load(s32 arg0, s32 arg1) {
    extern void dbgPanic(const char *, ...);
    extern s32 dvdFileLoad(s32, s32);
    extern s32 fileMode1Load(s32, s32);
    extern void *aramFileRead(s32, s32);
    extern void *packLoadFile(s32, s32);
    extern char lbl_8017BA34[];
    extern s16 lbl_801FF4A0;
    void *entry;

    entry = packLoadFile(arg0, arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    entry = aramFileRead(arg0, arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return dvdFileLoad(arg0, arg1);
    case 1:
        return fileMode1Load(arg0, arg1);
    default:
        dbgPanic(lbl_8017BA34);
        return 0;
    }
}

s32 dvdFileLoad(s32 arg0, s32 arg1) {
    extern void dbgPanic(const char *, ...);
    extern s32 DVDOpen(s32, void *);
    extern void DVDClose(void *);
    extern s32 DVDReadPrio(void *, s32, s32, s32, s32);
    extern s32 aramFileCache(s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp10[0x40];
    s32 temp_r31;
    s32 temp_r30;
    s32 name = arg0;
    if (DVDOpen(name, sp10) == 0) {
        dbgPanic(lbl_8017BA50, name);
    }
    temp_r31 = (*(s32 *)(sp10 + 0x34) + 0x1F) & ~0x1F;
    temp_r30 = DVDReadPrio(sp10, arg1, temp_r31, 0, 2);
    DVDClose(sp10);
    aramFileCache(arg0, arg1, temp_r30);
    return temp_r31;
}

#pragma push
#pragma dont_inline on
s32 F_LoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void dbgPanic(const char *, ...);
    extern u32 aramFileReadSize();
    extern s32 dvdFileLoadSize(s32, s32, s32, s32);
    extern char lbl_8017BA68[];
    extern s16 lbl_801FF4A0;
    u32 temp_r3;

    temp_r3 = aramFileReadSize();
    if (temp_r3 != 0U) {
        return temp_r3;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return dvdFileLoadSize(arg0, arg1, arg2, arg3);
    case 1:
    case 2:
    default:
        dbgPanic(lbl_8017BA68);
        return 0;
    }
}
#pragma pop

s32 dvdFileLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void dbgPanic(const char *, ...);
    extern s32 DVDOpen(s32, void *);
    extern void DVDClose(void *);
    extern void DVDReadPrio(void *, s32, s32, s32, s32);
    extern char lbl_8017BA50[];
    u8 sp18[0x40];
    s32 temp_r31;
    s32 name = arg0;

    if (DVDOpen(name, sp18) == 0) {
        dbgPanic(lbl_8017BA50, name);
    }
    temp_r31 = (arg3 + 0x1F) & 0xFFFFFFE0;
    DVDReadPrio(sp18, arg1, temp_r31, arg2, 2);
    DVDClose(sp18);
    return temp_r31;
}

s32 fn_8000BB90(void) {
    return 0;
}

s32 fileLoadAlloc(s32 arg0) {
    extern s32 heapAlloc(void *, s32);
    extern s32 F_GetLength();
    extern char lbl_801A8760[];
    s32 size;
    s32 buf;

    size = F_GetLength();
    if (size == 0) {
        return 0;
    }
    buf = heapAlloc(lbl_801A8760, size);
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 fileLoadAllocEnd(s32 arg0) {
    extern s32 heapAllocEnd(void *, s32);
    extern s32 F_GetLength();
    extern char lbl_801A8760[];
    s32 name = arg0;
    s32 size;
    s32 buf;

    size = F_GetLength();
    if (size == 0) {
        return 0;
    }
    buf = heapAllocEnd(lbl_801A8760, size);
    if (buf == 0) {
        return 0;
    }
    F_Load(name, buf);
    return buf;
}

s32 fileLoadOSAlloc(s32 arg0) {
    extern s32 F_GetLength();
    extern s32 osHeapAlloc();
    s32 buf;

    if (F_GetLength() == 0) {
        return 0;
    }
    buf = osHeapAlloc();
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 fileLoadAudioAlloc(s32 arg0) {
    extern s32 F_GetLength();
    extern s32 HSD_AudioMalloc();
    s32 buf;

    if (F_GetLength() == 0) {
        return 0;
    }
    buf = HSD_AudioMalloc();
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 F_IsFile(s32 arg0) {
    extern void dbgPanic(const char *, ...);
    extern s32 dvdFileIsFile(s32);
    extern s32 fcacheFind(s32);
    extern s32 fileMode1IsFile(s32);
    extern s32 aramFileIsFile(s32);
    extern s32 packIsFile(s32);
    extern char lbl_8017BA88[];
    extern s16 lbl_801FF4A0;
    s32 temp_r3;

    if (arg0 == 0) {
        return 0;
    }
    temp_r3 = fcacheFind(arg0);
    if (temp_r3 >= 0) {
        return 0;
    }
    if (temp_r3 == -1) {
        return -1;
    }
    if (packIsFile(arg0) == 0) {
        return 0;
    }
    if (aramFileIsFile(arg0) == 0) {
        return 0;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return dvdFileIsFile(arg0);
    case 1:
        return fileMode1IsFile(arg0);
    default:
        dbgPanic(lbl_8017BA88);
        return 0;
    }
}

s32 dvdFileIsFile(void) {
    s32 DVDConvertPathToEntrynum();
    if (DVDConvertPathToEntrynum() < 0) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma dont_inline on
u32 F_GetLength(s32 arg0) {
    extern void dbgPanic(const char *, ...);
    extern char lbl_8017BAA4[];
    extern s16 lbl_801FF4A0;
    extern s32 fcacheFind();
    extern u32 fcacheGetLength();
    extern u32 packGetLength();
    extern u32 aramFileGetLength();
    extern u32 dvdFileGetLength();
    extern u32 fileMode1GetLength();
    u32 r;
    s32 t = fcacheFind();
    if (t >= 0) {
        return fcacheGetLength();
    }
    if (t == -1) {
        return 0;
    }
    r = packGetLength(arg0);
    if (r != 0) {
        return r;
    }
    r = aramFileGetLength(arg0);
    if (r != 0) {
        return r;
    }
    switch (lbl_801FF4A0) {
    case 0:
        return dvdFileGetLength(arg0);
    case 1:
        return fileMode1GetLength(arg0);
    default:
        dbgPanic(lbl_8017BAA4);
        return 0;
    }
}
#pragma pop

extern s32 DVDConvertPathToEntrynum();
extern s32 DVDFastOpen(s32, void *);
extern void DVDClose(void *, s32);
extern void *HSD_GetHeap();
extern void OSFreeToHeap(void *, void *);
u32 dvdFileGetLength(s32 arg0) {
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

s32 osHeapGetCount(void) {
    extern s32 lbl_801FF4A4;
    return lbl_801FF4A4;
}

#pragma push
#pragma dont_inline on
s32 osHeapAlloc(s32 arg0) {
    extern void *HSD_GetHeap();
    extern s32 OSAllocFromHeap(void *, s32);
    s32 r = OSAllocFromHeap(HSD_GetHeap(), arg0);
    lbl_801FF4A4++;
    return r;
}
#pragma pop

#pragma push
#pragma dont_inline on
void osHeapRelease(void *arg0) {
    lbl_801FF4A4 -= 1;
    OSFreeToHeap(HSD_GetHeap(), arg0);
}
#pragma pop

extern s32 lbl_801FF4A8;

extern s32 fileGetMode(void);

#pragma push
#pragma dont_inline on

#pragma pop

extern s32 fcacheAdd(s32);

#pragma push
#pragma dont_inline on

#pragma pop

void discErrorBegin(void);
void discErrorEnd(void);
void bgmCheckDiscError(void);
void movieCheckDiscError(void);

