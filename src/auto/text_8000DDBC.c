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
extern Unk801AA3A8 fileCache;
extern s32 osHeapBlockCount;
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern void *dbgInitMemGraph(void);
typedef struct PNode { u32 *item; void *unk4; struct PNode *next; } PNode;
typedef struct PHead2 { u32 a[3]; u32 unkC; u32 b[2]; PNode *unk18; } PHead2;
extern void strcpy(void *, u32 *);
typedef struct { char pad0[0x14]; u32 offset; char pad18[8]; } E20;
typedef struct { s32 f0; s32 count; E20 *entries; } E4;
typedef struct { s32 flags; E4 *archive; char pad8[0x80]; } E88;
typedef struct { u8 pad0[0x14]; u32 offset; u32 packedSize; u32 size; } E5AC;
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

void packInit(s32 n) {
    extern s32 packCount;
    extern char mainHeap[];
    extern void *heapAlloc(void *, s32);
    s32 i;
    if (n == 0) {
        packMax = 0;
        packCount = 0;
        packTable = 0;
        return;
    }
    packMax = n;
    packCount = 0;
    packTable = heapAlloc(mainHeap, packMax * sizeof(E88));
    for (i = 0; i < packMax; i++) {
        packTable[i].flags = 0;
        packTable[i].archive = NULL;
        packTable[i].pad8[0] = 0;
    }
}

s32 packLoad(void *arg0, s32 flags) {
    extern s32 packCount;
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
    if (packCount + 1 > packMax) {
        *(s32 *)1 = 0;
    }
    switch (flags & 0xF) {
    case 0:
        blk = (s32 *)fileLoadOSAlloc((s32)buf);
        break;
    case 1:
        blk = (s32 *)fileLoadAlloc((s32)buf);
        break;
    case 2:
        blk = (s32 *)fileReqLoadOSAlloc((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 3:
        blk = (s32 *)fileReqLoadAlloc((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 4:
        blk = (s32 *)fileReqLoadAllocEnd((s32)buf);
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
    packTable[packCount].flags = flags;
    packTable[packCount].archive = (E4 *)blk;
    dst = packTable[packCount].pad8;
    len = strlen((char *)s);
    if (len > 0x7F) {
        s = len + s;
        s -= 0x7F;
    }
    strcpy(dst, (u32 *)s);
    packCount += 1;
    return packCount;
}

/* Archive names keep only the last 127 characters of a path. */
static inline void copyArchiveName(char *dst, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 0x7F) {
        name = len + name;
        name -= 0x7F;
    }
    strcpy(dst, (u32 *)name);
}

s32 packOpen(void *arg0, s32 flags) {
    extern s32 packCount;
    extern char lbl_801FD8C0;
    extern char *strchr(const char *, int);
    extern void strcat(void *, void *);
    extern s32 F_LoadSize(s32, s32, s32, s32);
    char buf[0x100];
    s32 *blk;
    s32 *mem;
    s32 size;
    char *dot;

    strcpy(buf, (u32 *)arg0);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    strcat(buf, &lbl_801FD8C0);
    if (packCount + 1 > packMax) {
        *(s32 *)1 = 0;
    }
    if ((s32)F_GetLength((int)arg0) == 0) {
        return 0;
    }
    blk = (s32 *)heapAlloc(mainHeap, 0x20);
    F_LoadSize((s32)buf, (s32)blk, 0, 0x20);
    size = (blk[1] * 0x20 + 0x2F) & ~0x1F;
    heapFree(mainHeap, (s32)blk);
    switch (flags & 0xF) {
    case 0:
        mem = (s32 *)osHeapAlloc(size);
        break;
    case 1:
        mem = (s32 *)heapAlloc(mainHeap, size);
        break;
    case 4:
        mem = (s32 *)heapAllocEnd(mainHeap, size);
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (!mem) {
        *(s32 *)1 = 0;
    }
    F_LoadSize((s32)buf, (s32)mem, 0, size);
    mem[2] += (s32)mem;
    packTable[packCount].flags = flags | 0x100;
    packTable[packCount].archive = (E4 *)mem;
    copyArchiveName(packTable[packCount].pad8, (s32)arg0);
    packCount += 1;
    return packCount;
}

s32 packFree(s32 arg0) {
    if (packTable[arg0].archive != NULL) {
        switch (packTable[arg0].flags & 0xF) {
        case 0:
            osHeapRelease(packTable[arg0].archive);
            break;
        case 1:
            heapFree(mainHeap, packTable[arg0].archive);
            break;
        case 2:
            osHeapRelease(packTable[arg0].archive);
            break;
        case 3:
            heapFree(mainHeap, packTable[arg0].archive);
            break;
        case 4:
            heapFree(mainHeap, packTable[arg0].archive);
            break;
        }
    }
    packTable[arg0].archive = NULL;
    packTable[arg0].flags = 0;
    packTable[arg0].pad8[0] = 0;
    return 0;
}

s32 packClose(s32 arg0) {
    extern s32 packCount;
    s32 i;
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 < 0) {
        for (i = 0; i < packMax; i++) {
            packFree(i);
        }
        packCount = 0;
        return 0;
    }
    if (packCount <= 0) {
        *(s32 *)1 = 0;
    }
    packCount = packCount - 1;
    packFree(arg0 - 1);
    return 0;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define FILE_REPORT (void)
/* Same, but defined empty: the parenthesised argument stays behind as an expression statement.
   Inferred from the register allocation of packReport; the original argument is unknown. */
#define ARCHIVE_REPORT

void packReport(s32 arg0) {
    s32 i;
    s32 j;
    E4 *q;

    if (arg0 == 0) {
        return;
    }
    for (i = 0; i < packMax; i++) {
        ARCHIVE_REPORT(packTable[i]);
        q = packTable[i].archive;
        if (q != NULL) {
            for (j = 0; j < q->count; j++) {
                FILE_REPORT(q->entries[j].offset);
            }
        }
    }
}

/* Entry names keep only the last 15 characters of a path. */
static inline s32 compareEntryName(E20 *e, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 15) {
        name = len + name;
        name -= 15;
    }
    return strcmp((s32)e, name);
}

u32 packFindFile(arg0)
const char *arg0;
{
    E88 *g;
    E4 *p;
    s32 i;
    s32 j;
    E20 *e;
    for (i = 0; i < packMax; i++) {
        g = &packTable[i];
        packFound = g;
        p = g->archive;
        if (p != NULL) {
            for (j = 0; j < p->count; j++) {
                e = &p->entries[j];
                if (compareEntryName(e, (s32)arg0) == 0 && e->offset != 0) {
                    return (u32)e;
                }
            }
        }
    }
    return 0;
}

s32 packIsFile(void) {
    u32 packFindFile();
    if (packFindFile() == 0U) {
        return 1;
    }
    return 0;
}

u32 packGetLength(void) {
    u8 *r = (u8 *)packFindFile();
    if (r == NULL) {
        return 0;
    }
    return (*(u32 *)(r + 0x1C) + 0x1F) & ~0x1F;
}

u32 packLoadFile(const char *name, void *dst) {
    extern char mainHeap[];
    extern s32 osHeapAlloc();
    extern void osHeapRelease();
    extern s32 heapAllocEnd();
    extern void heapFree();
    extern void F_LoadSize();
    extern u32 lzDecode();
    extern void DCFlushRange(void *, u32);
    E5AC *e = (E5AC *)packFindFile(name);
    s32 heap;
    s32 buf;
    u32 n;
    if (e == NULL) {
        return 0;
    }
    if (packFound->flags & 0x100) {
        heap = 0;
        buf = osHeapAlloc((e->packedSize + 0x3F) & ~0x1F);
        if (buf == 0) {
            heap = 1;
            buf = heapAllocEnd(mainHeap, (e->packedSize + 0x3F) & ~0x1F);
            if (buf == 0) {
                *(s32 *)1 = 0;
            }
        }
        F_LoadSize((u8 *)packFound + 8, buf, e->offset & ~0x1F, (e->packedSize + 0x3F) & ~0x1F);
        n = lzDecode(dst, buf + (e->offset & 0x1F), e->packedSize, e->size);
        DCFlushRange(dst, (n + 0x1F) & ~0x1F);
        if (heap == 0) {
            osHeapRelease(buf);
        } else {
            heapFree(mainHeap, buf);
        }
        return ((n + 0x1F) >> 5) << 5;
    }
    n = lzDecode(dst, e->offset, e->packedSize, e->size) + 0x1F;
    DCFlushRange(dst, n & ~0x1F);
    return (n >> 5) << 5;
}

#pragma push
#pragma opt_lifetimes off
u32 lzDecode(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3) {
    extern void *memcpy(void *, const void *, u32);
    u8 *dst = arg0;
    u8 *src = arg1;
    s32 bit;
    s32 lo;
    s32 len;
    u16 mask;
    u8 *ref;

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
            /* ref holds the negative distance first, then the address */
            ref = (u8 *)(*src++ - 0x100);
            ref = dst + (s32)ref;
        } else {
            lo = src[1];
            ref = (u8 *)((((src[0] << 8) | lo) >> 3) - 0x2000);
            src += 2;
            lo &= 7;
            ref = dst + (s32)ref;
            if (lo == 0) {
                len = *src++;
                if (len == 0) break;
            } else {
                len = lo + 1;
            }
        }
        len += 1;
        while (len > 0) {
            *dst++ = *ref++;
            len--;
        }
    }
    if (dst != arg0 + arg3) return 0;
    return arg3;
}
#pragma pop
