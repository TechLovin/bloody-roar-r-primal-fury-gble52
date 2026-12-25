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
Unk801AA3A8 fileCache;
extern s32 osHeapBlockCount;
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
extern s32 packMax;
extern E88 *packTable;
extern E88 *packFound;
extern char mainHeap[];
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern void __assert(void *, int, void *);
extern u8 *hsdRandSeedPtr;
extern s16 dbgOptions[];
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
extern char gobjAllocData[];
extern char lbl_801FD8B8;

void fcacheInit(s32 arg0, s32 arg1) {
    Unk801AA3A8 *g = &fileCache;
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
    *(tbl = &g->unk8) = (s32 *)heapAlloc(mainHeap, arg0 * 0xC);
    for (i = 0; i < arg0; i++) {
        (*tbl)[i * 3] = 0;
        (*tbl)[i * 3 + 1] = 0;
        (*tbl)[i * 3 + 2] = 0;
    }
    if (arg1 > 0) {
        s32 p;
        g->unkC = arg1;
        p = heapAlloc(mainHeap, arg1);
        g->unk10 = p;
        g->unk14 = p;
    } else {
        g->unkC = 0;
        g->unk10 = 0;
        g->unk14 = 0;
    }
}

void fcacheClear(void) {
    s32 i;
    if (fileCache.unk0 != 0) {
        fileCache.unk0 = 1;
        fileCache.unk2 = 0;
        for (i = 0; i < fileCache.unk4; i++) {
            fileCache.unk8[i * 3] = 0;
            fileCache.unk8[i * 3 + 1] = 0;
            fileCache.unk8[i * 3 + 2] = 0;
        }
        fileCache.unk14 = fileCache.unk10;
    }
}

s32 fcacheAdd(s32 arg0) {
    s32 i;
    s32 len;
    s32 end;
    for (i = 0; i < fileCache.unk2; i++) {
        if (strcmp(fileCache.unk8[i * 3], arg0) == 0) {
            if ((u32)fileCache.unk8[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (i == fileCache.unk4) {
        fcacheClear();
        return -2;
    }
    switch (fileGetMode()) {
    case 0:
        fileCache.unk8[i * 3 + 2] = dvdFileGetLength(arg0);
        if ((u32)fileCache.unk8[i * 3 + 2] == 0) {
            return -1;
        }
        fileCache.unk8[i * 3 + 4] = fileCache.unk8[i * 3 + 1] + (((u32)fileCache.unk8[i * 3 + 2] + 0x7FF) & 0xFFFFF800);
        break;
    case 1:
        break;
    case 2:
        return -1;
    }
    fileCache.unk2++;
    if ((u32)fileCache.unk10 == 0) {
        fileCache.unk8[i * 3] = arg0;
    } else {
        fileCache.unk8[i * 3] = fileCache.unk14;
        strcpy((void *)fileCache.unk14, (u32 *)arg0);
        len = strlen((char *)arg0) + 1;
        end = fileCache.unk14 + len;
        if ((u32)(end - fileCache.unk10) >= (u32)fileCache.unkC) {
            fcacheClear();
            return -2;
        }
        fileCache.unk14 = end;
    }
    if ((u32)fileCache.unk8[i * 3 + 2] != 0) {
        return i;
    }
    return -1;
}

s16 fcacheGetCount(void) {
    if (fileCache.unk0 == 0) {
        return -2;
    }
    return fileCache.unk2;
}

s32 fcacheFind(s32 arg0) {
    s32 i;
    if (fileCache.unk0 == 0) {
        return -2;
    }
    for (i = 0; i < fileCache.unk2; i++) {
        if (strcmp(fileCache.unk8[i * 3], arg0) == 0) {
            if ((u32)fileCache.unk8[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (fileGetMode() == 1) {
        return -1;
    }
    return fcacheAdd(arg0);
}

u32 fcacheGetLength(s32 arg0) {
    return (fileCache.unk8[arg0 * 3 + 2] + 0x7FF) & 0xFFFFF800;
}

void fileMode1Init(void) {

}

s32 fileMode1Load(void) {
    return 0;
}

s32 fileMode1IsFile(void) {
    return 0;
}

s32 fileMode1GetLength(void) {
    return 0;
}
