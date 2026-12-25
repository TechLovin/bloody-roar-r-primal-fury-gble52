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
    s16 enabled;
    s16 count;
    s16 max;
    s32 *entries;
    s32 nameBufSize;
    s32 nameBuf;
    s32 nameEnd;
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
        g->enabled = 0;
        g->count = 0;
        g->entries = 0;
        g->nameBufSize = 0;
        g->nameBuf = 0;
        g->nameEnd = 0;
        return;
    }
    g->enabled = 1;
    g->count = 0;
    g->max = arg0 - 1;
    *(tbl = &g->entries) = (s32 *)heapAlloc(mainHeap, arg0 * 0xC);
    for (i = 0; i < arg0; i++) {
        (*tbl)[i * 3] = 0;
        (*tbl)[i * 3 + 1] = 0;
        (*tbl)[i * 3 + 2] = 0;
    }
    if (arg1 > 0) {
        s32 p;
        g->nameBufSize = arg1;
        p = heapAlloc(mainHeap, arg1);
        g->nameBuf = p;
        g->nameEnd = p;
    } else {
        g->nameBufSize = 0;
        g->nameBuf = 0;
        g->nameEnd = 0;
    }
}

void fcacheClear(void) {
    s32 i;
    if (fileCache.enabled != 0) {
        fileCache.enabled = 1;
        fileCache.count = 0;
        for (i = 0; i < fileCache.max; i++) {
            fileCache.entries[i * 3] = 0;
            fileCache.entries[i * 3 + 1] = 0;
            fileCache.entries[i * 3 + 2] = 0;
        }
        fileCache.nameEnd = fileCache.nameBuf;
    }
}

s32 fcacheAdd(s32 arg0) {
    s32 i;
    s32 len;
    s32 end;
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp(fileCache.entries[i * 3], arg0) == 0) {
            if ((u32)fileCache.entries[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (i == fileCache.max) {
        fcacheClear();
        return -2;
    }
    switch (fileGetMode()) {
    case 0:
        fileCache.entries[i * 3 + 2] = dvdFileGetLength(arg0);
        if ((u32)fileCache.entries[i * 3 + 2] == 0) {
            return -1;
        }
        fileCache.entries[i * 3 + 4] = fileCache.entries[i * 3 + 1] + (((u32)fileCache.entries[i * 3 + 2] + 0x7FF) & 0xFFFFF800);
        break;
    case 1:
        break;
    case 2:
        return -1;
    }
    fileCache.count++;
    if ((u32)fileCache.nameBuf == 0) {
        fileCache.entries[i * 3] = arg0;
    } else {
        fileCache.entries[i * 3] = fileCache.nameEnd;
        strcpy((void *)fileCache.nameEnd, (u32 *)arg0);
        len = strlen((char *)arg0) + 1;
        end = fileCache.nameEnd + len;
        if ((u32)(end - fileCache.nameBuf) >= (u32)fileCache.nameBufSize) {
            fcacheClear();
            return -2;
        }
        fileCache.nameEnd = end;
    }
    if ((u32)fileCache.entries[i * 3 + 2] != 0) {
        return i;
    }
    return -1;
}

s16 fcacheGetCount(void) {
    if (fileCache.enabled == 0) {
        return -2;
    }
    return fileCache.count;
}

s32 fcacheFind(s32 arg0) {
    s32 i;
    if (fileCache.enabled == 0) {
        return -2;
    }
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp(fileCache.entries[i * 3], arg0) == 0) {
            if ((u32)fileCache.entries[i * 3 + 2] != 0) {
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
    return (fileCache.entries[arg0 * 3 + 2] + 0x7FF) & 0xFFFFF800;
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
