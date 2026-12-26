/* 0x8000B108-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/os.h"
#include "string.h"

#define LZ_GETBIT(bit) \
    do { \
        if (mask == 0x8000) { \
            mask = (*src++ << 8) | 0x80; \
        } \
        bit = mask & 0x8000; \
        mask <<= 1; \
    } while (0)


/* A file in a pack. */
typedef struct PackEntry {
    /* 0x00 */ char name[0x10]; /* the last 15 characters of its path */
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u32 offset; /* a pointer once the whole pack is loaded */
    /* 0x18 */ u32 packedSize;
    /* 0x1C */ u32 size;
} PackEntry; /* size 0x20 */

/* The start of a pack (.fpk file). */
typedef struct PackHeader {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 count;
    /* 0x08 */ PackEntry *entries;
    /* 0x0C */ s32 unkC;
} PackHeader;

/* An open pack. */
typedef struct Pack {
    /* 0x00 */ s32 flags; /* 0xF: how it was allocated, 0x100: only the table of files is loaded */
    /* 0x04 */ PackHeader *archive;
    /* 0x08 */ char name[0x80]; /* the last 127 characters of its path */
} Pack;

static s32 packMax;
static s32 packCount;
static Pack *packTable;
static Pack *packFound;

void packInit(s32 n) {
    s32 i;
    if (n == 0) {
        packMax = 0;
        packCount = 0;
        packTable = 0;
        return;
    }
    packMax = n;
    packCount = 0;
    packTable = (Pack *) (heapAlloc(&mainHeap, packMax * sizeof(Pack)));
    for (i = 0; i < packMax; i++) {
        packTable[i].flags = 0;
        packTable[i].archive = NULL;
        packTable[i].name[0] = '\0';
    }
}

s32 packLoad(void *name, s32 flags) {
    char buf[0x100];
    char *dot;
    PackHeader *blk;
    char *dst;
    s32 len;
    s32 i;
    s32 s;

    strcpy(buf, (const char *) name);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    strcat(buf, ".fpk");
    if (packCount + 1 > packMax) {
        *(s32 *)1 = 0;
    }
    switch (flags & 0xF) {
    case 0:
        blk = (PackHeader *) fileLoadOSAlloc((s32)buf);
        break;
    case 1:
        blk = (PackHeader *) fileLoadAlloc((s32)buf);
        break;
    case 2:
        blk = (PackHeader *) fileReqLoadOSAlloc((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 3:
        blk = (PackHeader *) fileReqLoadAlloc((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    case 4:
        blk = (PackHeader *) fileReqLoadAllocEnd((s32)buf);
        if ((s32)blk == -1) {
            return -1;
        }
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (blk == NULL) {
        return 0;
    }
    blk->entries = (PackEntry *) ((s32) blk->entries + (s32) blk);
    for (i = 0; i < blk->count; i++) {
        PackEntry *e = blk->entries + i;
        e->offset = e->offset + (s32) blk;
    }
    s = (s32)name;
    packTable[packCount].flags = flags;
    packTable[packCount].archive = blk;
    dst = packTable[packCount].name;
    len = strlen((char *)s);
    if (len > 0x7F) {
        s = len + s;
        s -= 0x7F;
    }
    strcpy(dst, (const char *) s);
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
    strcpy(dst, (const char *) name);
}

s32 packOpen(void *name, s32 flags) {
    char buf[0x100];
    PackHeader *blk;
    PackHeader *mem;
    s32 size;
    char *dot;

    strcpy(buf, (const char *) name);
    dot = strchr(buf, 0x2E);
    if (dot != 0 && *dot == 0x2E) {
        *dot = 0;
    }
    strcat(buf, ".fpk");
    if (packCount + 1 > packMax) {
        *(s32 *)1 = 0;
    }
    if ((s32)F_GetLength((int)name) == 0) {
        return 0;
    }
    blk = (PackHeader *) heapAlloc(&mainHeap, 0x20);
    F_LoadSize((s32)buf, (s32)blk, 0, 0x20);
    size = (blk->count * sizeof(PackEntry) + 0x2F) & ~0x1F;
    heapFree(&mainHeap, blk);
    switch (flags & 0xF) {
    case 0:
        mem = (PackHeader *) osHeapAlloc(size);
        break;
    case 1:
        mem = (PackHeader *) heapAlloc(&mainHeap, size);
        break;
    case 4:
        mem = (PackHeader *) heapAllocEnd(&mainHeap, size);
        break;
    default:
        *(s32 *)1 = 0;
        break;
    }
    if (!mem) {
        *(s32 *)1 = 0;
    }
    F_LoadSize((s32)buf, (s32)mem, 0, size);
    mem->entries = (PackEntry *) ((s32) mem->entries + (s32) mem);
    packTable[packCount].flags = flags | 0x100;
    packTable[packCount].archive = mem;
    copyArchiveName(packTable[packCount].name, (s32)name);
    packCount += 1;
    return packCount;
}

s32 packFree(s32 index) {
    if (packTable[index].archive != NULL) {
        switch (packTable[index].flags & 0xF) {
        case 0:
            osHeapRelease(packTable[index].archive);
            break;
        case 1:
            heapFree(&mainHeap, packTable[index].archive);
            break;
        case 2:
            osHeapRelease(packTable[index].archive);
            break;
        case 3:
            heapFree(&mainHeap, packTable[index].archive);
            break;
        case 4:
            heapFree(&mainHeap, packTable[index].archive);
            break;
        }
    }
    packTable[index].archive = NULL;
    packTable[index].flags = 0;
    packTable[index].name[0] = '\0';
    return 0;
}

s32 packClose(s32 handle) {
    s32 i;
    if (handle == 0) {
        return 0;
    }
    if (handle < 0) {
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
    packFree(handle - 1);
    return 0;
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define FILE_REPORT (void)
/* Same, but defined empty: the parenthesised argument stays behind as an expression statement.
   Inferred from the register allocation of packReport; the original argument is unknown. */
#define ARCHIVE_REPORT

void packReport(s32 verbose) {
    s32 i;
    s32 j;
    PackHeader *q;

    if (verbose == 0) {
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
static inline s32 compareEntryName(PackEntry *e, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 15) {
        name = len + name;
        name -= 15;
    }
    return strcmp((const char *) ((s32)e), (const char *) name);
}

PackEntry *packFindFile(const char *name)
{
    Pack *g;
    PackHeader *p;
    s32 i;
    s32 j;
    PackEntry *e;
    for (i = 0; i < packMax; i++) {
        g = &packTable[i];
        packFound = g;
        p = g->archive;
        if (p != NULL) {
            for (j = 0; j < p->count; j++) {
                e = &p->entries[j];
                if (compareEntryName(e, (s32) name) == 0 && e->offset != 0) {
                    return e;
                }
            }
        }
    }
    return NULL;
}

s32 packIsFile(const char *name) {
    if (packFindFile(name) == NULL) {
        return 1;
    }
    return 0;
}

u32 packGetLength(const char *name) {
    PackEntry *e = packFindFile(name);
    if (e == NULL) {
        return 0;
    }
    return (e->size + 0x1F) & ~0x1F;
}

u32 packLoadFile(const char *name, void *dst) {
    PackEntry *e = packFindFile(name);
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
            buf = (s32) (heapAllocEnd(&mainHeap, (e->packedSize + 0x3F) & ~0x1F));
            if (buf == 0) {
                *(s32 *)1 = 0;
            }
        }
        F_LoadSize((s32) packFound->name, buf, e->offset & ~0x1F, (e->packedSize + 0x3F) & ~0x1F);
        n = lzDecode(dst, (u8 *) (buf + (e->offset & 0x1F)), e->packedSize, e->size);
        DCFlushRange(dst, (n + 0x1F) & ~0x1F);
        if (heap == 0) {
            osHeapRelease((void *) buf);
        } else {
            heapFree(&mainHeap, (void *) buf);
        }
        return ((n + 0x1F) >> 5) << 5;
    }
    n = lzDecode(dst, (u8 *) e->offset, e->packedSize, e->size) + 0x1F;
    DCFlushRange(dst, n & ~0x1F);
    return (n >> 5) << 5;
}

#pragma push
/* needs ref in one register all the time: without this the distance and the address get two (19 instructions) */
#pragma opt_lifetimes off
u32 lzDecode(u8 *out, u8 *packed, u32 packedSize, u32 size) {
    u8 *dst = out;
    u8 *src = packed;
    s32 bit;
    s32 lo;
    s32 len;
    u16 mask;
    u8 *ref;

    if (packedSize == size) {
        memcpy(out, packed, size);
        return size;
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
    if (dst != out + size) return 0;
    return size;
}
#pragma pop
