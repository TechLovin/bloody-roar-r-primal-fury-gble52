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
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern void *dbgInitMemGraph(void);
typedef struct PNode { u32 *item; void *unk4; struct PNode *next; } PNode;
typedef struct FileReq {
    u32 flags;
    PNode node;
    u32 unk10;
    u32 state;
    u8 unk18[0x4C];
    char name[0x40];
} FileReq;
typedef struct FileReqList {
    s16 count;
    s16 max;
    u32 **pool;
    PNode head;
    FileReq *unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
} FileReqList;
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

void aramFileSetArea(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF4B4;
    extern s32 lbl_801FF4B8;
    lbl_801FF4B4 = arg0;
    lbl_801FF4B8 = arg1;
}

void aramFileTransferDone(void) {
    extern s32 lbl_801FF4BC;
    lbl_801FF4BC = 0;
}

void aramFileInit(s32 arg0) {
    extern s32 poolCreate(s16, s32);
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
        *(s32 *)(p + 0xC) = poolCreate(*(s16 *)q, 0x2C);
        n = p + 0x10;
        *(s32 *)n = 1;
        *(char **)(p + 0x14) = n;
        *(char **)(p + 0x18) = n;
    }
}

s32 aramFileFreeByFlags(u32 arg0, u32 arg1) {
    extern void aramFileFree();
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
            aramFileFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 aramFileFree(u32 *arg0) {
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

s32 aramFileLoad(s32 arg0, s32 arg1) {
    extern char *aramFileFind();
    extern s32 fileLoadAlloc(s32);
    extern s32 heapGetBlockSize(void *, s32);
    extern s32 aramFileAdd(s32, s32, s32, s32);
    extern void heapFree(void *, s32);
    s32 res;
    s32 blk;
    u32 r;
    r = (u32)aramFileFind();
    if (r != 0) {
        return r;
    }
    blk = fileLoadAlloc(arg0);
    if (blk == 0) {
        return 0;
    }
    res = aramFileAdd(arg0, blk, heapGetBlockSize(lbl_801A8760, blk), arg1);
    heapFree(lbl_801A8760, blk);
    return res;
}

s32 aramFileSetCacheFlags(s32 arg0) {
    extern char lbl_801AA3C0[];
    s32 old = *(s32 *)(lbl_801AA3C0 + 8);
    *(s32 *)(lbl_801AA3C0 + 8) = arg0;
    return old;
}

s32 aramFileCache(s32 a, s32 b, s32 c) {
    extern char lbl_801AA3C0[];
    extern s32 aramFileAdd(s32, s32, s32, s32);
    u32 d;

    if ((d = *(u32 *)(lbl_801AA3C0 + 8)) == 0) {
        return 0;
    }
    return aramFileAdd(a, b, c, d);
}

typedef struct AramFiles {
    s16 count;
    s16 max;
    u32 pos;
    s32 flags;
    u32 **pool;
    PNode head;
} AramFiles;

AramFiles lbl_801AA3C0;
char lbl_801AA3DC[0x20];

/* Copies size bytes from main memory to offset in the ARAM file area and waits for the transfer. */
static inline void writeAram(void *buf, u32 offset, u32 size) {
    extern u32 lbl_801FF4B4;
    extern volatile s32 lbl_801FF4BC;
    extern void DCFlushRange(void *, u32);
    extern void ARQPostRequest(char *, u32, u32, u32, u32, u32, u32, void (*)(void));
    void *src = buf;
    lbl_801FF4BC = 1;
    DCFlushRange(src, (size + 0x1F) & ~0x1F);
    ARQPostRequest(lbl_801AA3DC, 0, 0, 1, (u32)src, lbl_801FF4B4 + offset, size, aramFileTransferDone);
    while (lbl_801FF4BC != 0) {
    }
}

static inline u32 endOffset(u32 offset, s32 size) {
    return offset + size;
}

/* Moves the end of the ARAM file area and keeps track of its peak. */
static inline void advancePos(s32 size) {
    extern u32 lbl_801FF4B0;
    lbl_801AA3C0.pos += size;
    if (lbl_801FF4B0 < lbl_801AA3C0.pos) {
        lbl_801FF4B0 = lbl_801AA3C0.pos;
    }
}

/* Appends size bytes to the ARAM file area and makes the entry for them. */
static inline s32 addFile(const char *name, void *buf, s32 size, s32 flags) {
    extern u32 lbl_801FF4B8;
    extern void *aramFileNew(s32, const char *);
    s32 *entry;
    u32 offset;

    if (endOffset(offset = lbl_801AA3C0.pos, size) >= lbl_801FF4B8) {
        return 0;
    }
    writeAram(buf, offset, size);
    advancePos(size);
    entry = aramFileNew(offset, name);
    entry[5] = size;
    entry[0] = flags;
    entry[6] = 0;
    return (s32)entry;
}

s32 aramFileAdd(const char *name, void *buf, s32 size, s32 flags) {
    extern AramFiles lbl_801AA3C0;

    size = (size + 0x1F) & ~0x1F;
    if (lbl_801AA3C0.count + 1 >= lbl_801AA3C0.max) {
        return 0;
    }
    return addFile(name, buf, size, flags);
}

void *aramFileNew(s32 arg0, const char *arg1) {
    extern AramFiles lbl_801AA3C0;
    extern void strcpy(void *, const char *);
    extern s32 strlen(const char *);
    char *p = (char *)&lbl_801AA3C0;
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

/* Entries only keep the last 15 characters of a name. */
static inline s32 compareEntryName(char *entryName, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 0xF) {
        name = len + name;
        name -= 0xF;
    }
    return strcmp((s32)entryName, name);
}

char *aramFileFind(char *name) {
    extern AramFiles lbl_801AA3C0;
    char *e;
    char **p;
    for (p = (char **)lbl_801AA3C0.head.next; (e = *p) != (char *)1; p = (char **)p[2]) {
        if (compareEntryName(e + 0x1C, (s32)name) == 0) {
            return e;
        }
    }
    return NULL;
}

static inline char **firstEntry(void) {
    extern AramFiles lbl_801AA3C0;
    return (char **)lbl_801AA3C0.head.next;
}

static inline char *findEntry(char *name) {
    char *e;
    s32 len;
    s32 tail;
    char *entryName;
    char **p;
    for (p = firstEntry(); (e = *p) != (char *)1; p = (char **)p[2]) {
        tail = (s32)name;
        entryName = e + 0x1C;
        len = strlen((char *)tail);
        if (len > 0xF) {
            tail = len + tail;
            tail -= 0xF;
        }
        if (strcmp((s32)entryName, tail) == 0) {
            return e;
        }
    }
    return NULL;
}

s32 aramFileIsFile(char *name) {
    char *e = findEntry(name);
    if (e != NULL) {
        return 0;
    }
    return 1;
}

u32 aramFileGetLength(char *name) {
    char *e = findEntry(name);
    if (e == NULL) {
        return 0;
    }
    return *(u32 *)(e + 0x14);
}

static inline char *lookupEntry(char *name) {
    extern AramFiles lbl_801AA3C0;
    char **p;
    for (p = (char **)lbl_801AA3C0.head.next; *p != (char *)1; p = (char **)p[2]) {
        char *e = *p;
        if (compareEntryName(e + 0x1C, (s32)name) == 0) {
            return e;
        }
    }
    return NULL;
}

/* Copies an entry's data from ARAM to main memory and waits for the transfer. */
static inline void readEntry(char *e, s32 dst) {
    s32 size = *(s32 *)(e + 0x14);
    s32 offset = *(s32 *)(e + 0x10);
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern volatile s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    lbl_801FF4BC = 1;
    DCInvalidateRange(dst, size);
    ARQPostRequest(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + offset, dst, size, aramFileTransferDone);
    while (lbl_801FF4BC != 0) {
    }
}

u32 aramFileRead(char *name, s32 dst) {
    char *e = lookupEntry(name);
    if (e == NULL) {
        return 0;
    }
    readEntry(e, dst);
    return *(u32 *)(e + 0x14);
}

/* Copies size bytes at offset in the ARAM file area to main memory and waits for the transfer. */
static inline void readAram(s32 offset, s32 dst, s32 size) {
    extern char lbl_801AA3DC[];
    extern s32 lbl_801FF4B4;
    extern volatile s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    lbl_801FF4BC = 1;
    DCInvalidateRange(dst, size);
    ARQPostRequest(lbl_801AA3DC, 0, 1, 1, lbl_801FF4B4 + offset, dst, size, aramFileTransferDone);
    while (lbl_801FF4BC != 0) {
    }
}

s32 aramFileReadSize(s32 arg, s32 arg1, s32 arg2, s32 arg3) {
    char *e = lookupEntry((char *)arg);
    if (e == NULL) {
        return 0;
    }
    readAram(*(s32 *)(e + 0x10) + arg2, arg1, arg3);
    return arg3;
}

/* Copies size bytes from main memory to offset in the ARAM file area and waits for the transfer. */
static inline void writeAramReq(char *req, s32 offset, s32 src, s32 size) {
    extern s32 lbl_801FF4B4;
    extern volatile s32 lbl_801FF4BC;
    extern void DCFlushRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    lbl_801FF4BC = 1;
    DCFlushRange(src, (size + 0x1F) & ~0x1F);
    ARQPostRequest(req, 0, 0, 1, src, lbl_801FF4B4 + offset, size, aramFileTransferDone);
    while (lbl_801FF4BC != 0) {
    }
}

/* readAram with the caller's ARQ request. */
static inline void readAramReq(char *req, s32 offset, s32 dst, s32 size) {
    extern s32 lbl_801FF4B4;
    extern volatile s32 lbl_801FF4BC;
    extern void DCInvalidateRange(s32, s32);
    extern void ARQPostRequest(char *, s32, s32, s32, s32, s32, s32, void (*)(void));
    lbl_801FF4BC = 1;
    DCInvalidateRange(dst, size);
    ARQPostRequest(req, 0, 1, 1, lbl_801FF4B4 + offset, dst, size, aramFileTransferDone);
    while (lbl_801FF4BC != 0) {
    }
}

static inline u32 **getEntries(char *files) {
    return *(u32 ***)(files + 0x18);
}

void aramFileCompact(void) {
    extern AramFiles lbl_801AA3C0;
    extern char lbl_801A8760[];
    extern u32 lbl_801FF4B8;
    extern void *heapAlloc(void *, s32);
    extern void heapFree(void *, void *);
    u32 min;
    u32 **p;
    u32 *best;
    void *buf;
    u32 *pos;
    char *base;

    base = (char *)&lbl_801AA3C0;
    pos = (u32 *)(base + 4);
    *pos = 0;
    while (1) {
        best = NULL;
        min = lbl_801FF4B8;
        for (p = getEntries(base); *p != (u32 *)1; p = (u32 **)p[2]) {
            if (!((*p)[0] & 0x80000000) && (*p)[4] < min) {
                best = *p;
                min = (*p)[4];
            }
        }
        if (best == NULL) break;
        best[0] |= 0x80000000;
        if (best[4] == *pos) {
            *pos += best[5];
        } else {
            buf = heapAlloc(lbl_801A8760, best[5]);
            readAramReq(base + 0x1C, best[4], (s32)buf, best[5]);
            best[4] = *pos;
            writeAramReq(base + 0x1C, best[4], (s32)buf, best[5]);
            *pos += best[5];
            heapFree(lbl_801A8760, buf);
        }
    }
    for (p = getEntries(base); *p != (u32 *)1; p = (u32 **)p[2]) {
        (*p)[0] &= 0x7FFFFFFF;
    }
}

void aramFileReport(s32 arg0) {
    extern AramFiles lbl_801AA3C0;
    char *base = (char *)&lbl_801AA3C0;
    char **p;
    if (arg0 != 0) {
        p = *(char ***)(base + 0x18);
        while ((u32)*p != 1) {
            p = (char **)p[2];
        }
    }
}

