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
FileReqList lbl_801AA400;

/* Unlinks a request from the list and returns its slot to the pool. */
static inline void releaseFileReq(FileReq *item) {
    extern FileReqList lbl_801AA400;
    u32 *link;
    PNode *prev;
    PNode *next;
    u32 *pool;
    if (item != NULL) {
        link = (u32 *)item - 1;
        lbl_801AA400.count--;
        item->flags = 0;
        item->state = 0;
        item->name[0] = 0;
        item->unk10 = 0;
        prev = item->node.unk4;
        next = item->node.next;
        prev->next = next;
        next->unk4 = prev;
        pool = (u32 *)lbl_801AA400.pool;
        *link = *pool;
        *pool = (u32)link;
    }
}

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

s32 fileUpdate(void) {
    extern char lbl_801AA414[];
    extern void fileReqTask(void *, s32);
    extern void discErrorPrint(s32, s32);
    extern s32 frameWait(void);
    extern void sndRequestRun(void);
    extern void frameDraw(void);
    extern void padUpdate(void);
    s32 ret = 0;
    u8 *g;
    u32 *flags;
    s32 pad[2];
    fileReqTask(lbl_801AA414, 0);
    bgmCheckDiscError();
    movieCheckDiscError();
    g = lbl_801A8D78;
    flags = (u32 *)(g + 0x1370);
    if (*(u32 *)(g + 0x1370) & 1) {
        discErrorBegin();
        do {
            *(s32 *)(g + 0x3C) = 0;
            discErrorPrint(*(s32 *)(g + 0x136C), 0);
            frameDraw();
            ret = frameWait();
            padUpdate();
            if (!(*flags & 2)) {
                *flags |= 4;
                fileReqTask(lbl_801AA414, 0);
                sndRequestRun();
                bgmCheckDiscError();
                movieCheckDiscError();
            }
        } while (*flags & 0xC3);
        discErrorEnd();
        *flags &= ~4;
    }
    return ret;
}

s32 fileReqTask(u32 *arg0, u32 arg1) {
    extern char lbl_801A8760[];
    extern FileReqList lbl_801AA400;
    s32 sysCheckReset();
    s32 discErrorCheck();
    s32 DVDGetCommandBlockStatus(void *);
    s32 DVDConvertPathToEntrynum(void *);
    s32 DVDOpen(void *, void *);
    s32 DVDClose(void *);
    s32 DVDReadAsyncPrio(void *, u32, u32, u32, s32, s32);
    s32 heapAlloc(void *, u32);
    s32 heapAllocEnd(void *, u32);
    s32 osHeapAlloc(u32);
    void aramFileAdd(void *, u32, u32, u32);
    void heapFree(void *, u32);
    u32 *r31;
    u32 *r4;
    s32 cnt;

    if (arg1 != 0) {
        return 0;
    }
    sysCheckReset();
    if (((u32 *)&lbl_801AA400)[1] == 0) {
        return 0;
    }
    r31 = (u32 *)arg0[4];
    if (r31 == 0) {
        r4 = (u32 *)((u32 *)&lbl_801AA400)[4];
        while (r4[0] != 1) {
            r31 = (u32 *)r4[0];
            if (!(r31[0] & 0x100)) {
                arg0[4] = (u32)r31;
                break;
            }
            r4 = (u32 *)r4[2];
        }
    }
    if (arg0[4] != 0) {
        r31[0] &= ~0x200;
        if (r31[8] != 0) {
            DVDGetCommandBlockStatus(&r31[10]);
            if (discErrorCheck() != 0) {
                r31[0] |= 0x200;
                return 0;
            }
        }
        if (r31[8] == 0) {
            r31[8] = r31[8] + 1;
        }
        cnt = r31[5];
        if (cnt != 0) {
            r31[5] = cnt - 1;
            return 0;
        }
        if (r31[0] & 0x40) {
            if (DVDConvertPathToEntrynum(&r31[25]) < 0) {
                r31[7] = 0;
            } else {
                r31[7] = 1;
            }
            r31[0] |= 0x100;
            arg0[4] = 0;
            return 0;
        }
        if (r31[0] & 0x80) {
            switch ((s32)r31[8]) {
            case 0:
            case 1:
                if (DVDOpen(&r31[25], &r31[10]) == 1) {
                    r31[7] = (r31[23] + 0x1F) & ~0x1F;
                    r31[8] = r31[8] + 1;
                }
                return 0;
            case 2:
                if (DVDClose(&r31[10]) == 1) {
                    r31[0] |= 0x100;
                    arg0[4] = 0;
                }
                return 0;
            }
        }
        if (r31[0] & 0x3F) {
            switch ((s32)r31[8]) {
            case 0:
            case 1:
                if (DVDConvertPathToEntrynum(&r31[25]) < 0) {
                    r31[0] |= 0x100;
                    r31[4] = 0;
                    r31[7] = 0;
                    arg0[4] = 0;
                } else if (DVDOpen(&r31[25], &r31[10]) == 1) {
                    if (r31[7] == 0) {
                        r31[7] = (r31[23] + 0x1F) & ~0x1F;
                    }
                    if (r31[0] & 0x22) {
                        r31[4] = heapAlloc(lbl_801A8760, r31[7]);
                    }
                    if (r31[0] & 4) {
                        r31[4] = heapAllocEnd(lbl_801A8760, r31[7]);
                    }
                    if (r31[0] & 8) {
                        r31[4] = osHeapAlloc(r31[7]);
                    }
                    r31[8] = r31[8] + 1;
                }
                break;
            case 2:
                if (DVDReadAsyncPrio(&r31[10], r31[4], r31[7], r31[6], 0, 2) != 0) {
                    r31[8] = r31[8] + 1;
                }
                break;
            case 3:
                if (DVDGetCommandBlockStatus(&r31[10]) == 0) {
                    r31[8] = r31[8] + 1;
                }
                break;
            case 4:
                if (DVDClose(&r31[10]) == 1) {
                    r31[8] = r31[8] + 1;
                }
            case 5:
                if (r31[0] & 0x20) {
                    aramFileAdd(&r31[25], r31[4], r31[7], r31[9]);
                }
                if (r31[0] & 0x20) {
                    heapFree(lbl_801A8760, r31[4]);
                    r31[4] = 0;
                }
                r31[0] |= 0x100;
                arg0[4] = 0;
                break;
            }
        }
    }
    return 0;
}

int fileReqGetCount() {
    extern FileReqList lbl_801AA400;
    PNode *n;
    s32 i = 0;
    if (lbl_801AA400.pool == NULL) {
        return 0;
    }
    n = lbl_801AA400.head.next;
    while ((u32)n->item != 1) {
        if (!(*n->item & 0x100)) {
            i++;
        }
        n = n->next;
    }
    return i;
}

s32 fileReqLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK fileReqFree();
    void *fileReqNew(s32);
    void *fileReqFind();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fileReqFind();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x1C);
        fileReqFree();
        return temp_r31;
    }
    temp_r3_2 = fileReqNew(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 1;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = arg1;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = arg2;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = arg3;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fileReqLoadAlloc(s32 arg0) {
    M2C_UNK fileReqFree();
    void *fileReqNew(s32);
    void *fileReqFind();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fileReqFind();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fileReqFree();
        return temp_r31;
    }
    temp_r3_2 = fileReqNew(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fileReqLoadAllocEnd(s32 arg0) {
    M2C_UNK fileReqFree();
    void *fileReqNew(s32);
    void *fileReqFind();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fileReqFind();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fileReqFree();
        return temp_r31;
    }
    temp_r3_2 = fileReqNew(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 4;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fileReqLoadOSAlloc(s32 arg0) {
    M2C_UNK fileReqFree();
    void *fileReqNew(s32);
    void *fileReqFind();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fileReqFind();
    if (temp_r3 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3, s32 *, 0x10);
        fileReqFree();
        return temp_r31;
    }
    temp_r3_2 = fileReqNew(arg0);
    M2C_FIELD(temp_r3_2, s32 *, 0) = 8;
    M2C_FIELD(temp_r3_2, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_2, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x20) = 0;
    return -1;
}

s32 fileReqLoadAram(s32 arg0, s32 arg1) {
    M2C_UNK fileReqFree();
    void *aramFileFind(s32);
    void *fileReqNew(s32);
    void *fileReqFind();
    s32 temp_r31;
    s32 temp_r4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r3_2 = fileReqFind();
    if (temp_r3_2 != NULL) {
        temp_r4 = M2C_FIELD(temp_r3_2, s32 *, 0);
        if (temp_r4 & 0x200) {
            return -1;
        }
        if (!(temp_r4 & 0x100)) {
            return -1;
        }
        temp_r31 = M2C_FIELD(temp_r3_2, s32 *, 0x1C);
        fileReqFree();
        return temp_r31;
    }
    temp_r3 = aramFileFind(arg0);
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s32 *, 0x14);
    }
    temp_r3_3 = fileReqNew(arg0);
    M2C_FIELD(temp_r3_3, s32 *, 0) = 0x20;
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = 2;
    M2C_FIELD(temp_r3_3, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = arg1;
    return -1;
}

void fileReqInit(s32 arg0) {
    extern s32 poolCreate(s16, s32);
    extern FileReqList lbl_801AA400;
    char *p = (char *)&lbl_801AA400;
    char *n;
    if (arg0 == 0) {
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = 0;
        *(s32 *)(p + 4) = 0;
        n = p + 8;
        *(s32 *)n = 1;
        *(char **)(p + 0xC) = n;
        *(char **)(p + 0x10) = n;
    } else {
        s16 *q;
        *(s16 *)(p + 0) = 0;
        *(s16 *)(p + 2) = arg0;
        q = (s16 *)(p + 2);
        *(s32 *)(p + 4) = poolCreate(*q, 0xA4);
        n = p + 8;
        *(s32 *)n = 1;
        *(char **)(p + 0xC) = n;
        *(char **)(p + 0x10) = n;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x1C) = 0x14;
        *(s32 *)(p + 0x20) = 0;
        *(s32 *)(p + 0x24) = 0;
    }
}

s32 fileReqFree(u32 *arg0) {
    extern FileReqList lbl_801AA400;
    char *p = (char *)&lbl_801AA400;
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
    arg0[5] = 0;
    *(u8 *)(arg0 + 25) = 0;
    arg0[4] = 0;
    prev = (u32 *)arg0[2];
    next = (u32 *)arg0[3];
    prev[2] = (u32)next;
    next[1] = (u32)prev;
    q = *(u32 **)(p + 4);
    *link = *q;
    *q = (u32)link;
    return *head;
}

void fileReqFreeAll(void) {
    PNode *n;
    PNode *next;
    if (lbl_801AA400.pool == NULL) {
        return;
    }
    n = lbl_801AA400.head.next;
    while ((u32)n->item != 1) {
        next = n->next;
        releaseFileReq((FileReq *)n->item);
        n = next;
    }
    if (lbl_801AA400.count != 0) {
        *(s32 *)1 = 0;
    }
}

void *fileReqNew(const char *arg1) {
    extern FileReqList lbl_801AA400;
    extern void strcpy(void *, const char *);
    char *p = (char *)&lbl_801AA400;
    s32 *node;
    s32 *head;
    s32 len;
    char *dst;
    s32 s;

    *(s16 *)p += 1;
    node = pool_get(*(s32 ***)(p + 4));
    head = *(s32 **)(p + 0xC);
    *(s32 **)(((s32 *)head[2]) + 1) = node + 1;
    node[1] = (s32)node;
    node[2] = (s32)head;
    node[3] = head[2];
    head[2] = (s32)(node + 1);
    s = (s32)arg1;
    dst = (char *)(node + 25);
    len = strlen((char *)s);
    if (len > 0x3F) {
        s = len + s;
        s -= 0x3F;
    }
    strcpy(dst, (const char *)s);
    return node;
}

s32 fileReqFind(char *name) {
    extern FileReqList lbl_801AA400;
    s32 s;
    char *e;
    char **p;
    s32 len;
    for (p = (char **)lbl_801AA400.head.next; (e = *p) != (char *)1; p = (char **)p[2]) {
        s = (s32)name;
        len = strlen((char *)s);
        if (len > 0x3F) {
            s = len + s;
            s -= 0x3F;
        }
        if (strcmp((s32)(e + 0x64), s) == 0) {
            return (s32)e;
        }
    }
    return 0;
}
