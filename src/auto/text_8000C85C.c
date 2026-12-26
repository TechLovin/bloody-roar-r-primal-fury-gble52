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
#include "dolphin/arq.h"
#include "dolphin/os.h"
#include "string.h"

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];

typedef struct AramFiles {
    s16 count;
    s16 max;
    u32 pos;
    s32 flags;
    u32 **pool;
    ListNode head;
} AramFiles;
s32 poolCreate(s32 arg0, s32 arg1);

static AramFiles aramFiles;
static char aramRequest[0x20];
static u32 aramFilePeak;
static s32 aramFileBase;
static u32 aramFileAreaSize;
static volatile s32 aramFileBusy;

void aramFileSetArea(s32 arg0, s32 arg1) {
    aramFileBase = arg0;
    aramFileAreaSize = arg1;
}

void aramFileTransferDone(void) {
    aramFileBusy = 0;
}

void aramFileInit(s32 max) {
    AramFiles *files = &aramFiles;
    if (max == 0) {
        ListNode *n;
        files->flags = 0;
        files->pos = 0;
        files->count = 0;
        files->max = 0;
        files->pool = NULL;
        n = &files->head;
        n->item = LIST_END;
        files->head.prev = n;
        files->head.next = n;
    } else {
        ListNode *n;
        s16 *q;
        files->flags = 0;
        q = &files->max;
        files->pos = 0;
        files->count = 0;
        files->max = max;
        files->pool = (u32 **) poolCreate(*q, sizeof(AramFile));
        n = &files->head;
        n->item = LIST_END;
        files->head.prev = n;
        files->head.next = n;
    }
}

s32 aramFileFreeByFlags(u32 arg0, u32 arg1) {
    ListNode *n;
    ListNode *next;
    u32 v;
    s32 i = 0;
    if (aramFiles.pool == 0) {
        return 0;
    }
    n = aramFiles.head.next;
    while ((v = (u32)n->item) != (u32)LIST_END) {
        AramFile *it;
        next = n->next;
        it = (AramFile *) v;
        if ((arg0 == 0 || (it->flags & arg0)) && !(it->flags & arg1)) {
            aramFileFree(it);
            i++;
        }
        n = next;
    }
    return i;
}

s32 aramFileFree(AramFile *file) {
    AramFiles *files = &aramFiles;
    ListNode *prev;
    ListNode *next;
    u32 *link;
    u32 *head;
    u32 *pool;
    if (file == NULL) {
        return 0;
    }
    link = (u32 *) file - 1;
    files->count = files->count - 1;
    head = (u32 *) file->node.next;
    file->flags = 0;
    file->name[0] = 0;
    file->offset = 0;
    prev = file->node.prev;
    next = file->node.next;
    prev->next = next;
    next->prev = prev;
    pool = (u32 *) files->pool;
    *link = *pool;
    *pool = (u32) link;
    return *head;
}

s32 aramFileLoad(s32 arg0, s32 arg1) {
    s32 res;
    s32 blk;
    u32 r;
    r = (u32)aramFileFind(arg0);
    if (r != 0) {
        return r;
    }
    blk = fileLoadAlloc(arg0);
    if (blk == 0) {
        return 0;
    }
    res = aramFileAdd((const char *) arg0, (void *) blk, heapGetBlockSize(&mainHeap, blk), arg1);
    heapFree(&mainHeap, (void *) blk);
    return res;
}

s32 aramFileSetCacheFlags(s32 arg0) {
    s32 old = aramFiles.flags;
    aramFiles.flags = arg0;
    return old;
}

s32 aramFileCache(s32 a, s32 b, s32 c) {
    u32 d;

    if ((d = aramFiles.flags) == 0) {
        return 0;
    }
    return aramFileAdd((const char *) a, (void *) b, c, d);
}



/* Copies size bytes from main memory to offset in the ARAM file area and waits for the transfer. */
static inline void writeAram(void *buf, u32 offset, u32 size) {
    void *src = buf;
    aramFileBusy = 1;
    DCFlushRange(src, (size + 0x1F) & ~0x1F);
    ARQPostRequest((ARQRequest *) aramRequest, 0, 0, 1, (u32)src, aramFileBase + offset, size, (ARQCallback) aramFileTransferDone);
    while (aramFileBusy != 0) {
    }
}

static inline u32 endOffset(u32 offset, s32 size) {
    return offset + size;
}

/* Moves the end of the ARAM file area and keeps track of its peak. */
static inline void advancePos(s32 size) {
    aramFiles.pos += size;
    if (aramFilePeak < aramFiles.pos) {
        aramFilePeak = aramFiles.pos;
    }
}

/* Appends size bytes to the ARAM file area and makes the entry for them. */
static inline s32 addFile(const char *name, void *buf, s32 size, s32 flags) {
    AramFile *entry;
    u32 offset;

    if (endOffset(offset = aramFiles.pos, size) >= aramFileAreaSize) {
        return 0;
    }
    writeAram(buf, offset, size);
    advancePos(size);
    entry = aramFileNew(offset, name);
    entry->size = size;
    entry->flags = flags;
    entry->unk18 = 0;
    return (s32)entry;
}

s32 aramFileAdd(const char *name, void *buf, s32 size, s32 flags) {

    size = (size + 0x1F) & ~0x1F;
    if (aramFiles.count + 1 >= aramFiles.max) {
        return 0;
    }
    return addFile(name, buf, size, flags);
}

AramFile *aramFileNew(s32 offset, const char *name) {
    AramFiles *files = &aramFiles;
    AramFile *file;
    ListNode *head;
    s32 *n;
    s32 len;
    s32 s;
    s32 pad[2];

    files->count += 1;
    {
        s32 **fl = (s32 **) files->pool;
        n = *fl;
        if (n == 0) {
            file = NULL;
        } else {
            file = (AramFile *) (n + 1);
            *fl = (s32 *)*n;
        }
    }
    s = (s32) name;
    head = files->head.prev;
    head->next->prev = &file->node;
    file->node.item = file;
    file->node.prev = head;
    file->node.next = head->next;
    head->next = &file->node;
    len = strlen((char *) s);
    if (len > 0xF) {
        s = len + s;
        s -= 0xF;
    }
    strcpy(file->name, (const char *) s);
    file->offset = offset;
    return file;
}

/* Entries only keep the last 15 characters of a name. */
static inline s32 compareEntryName(char *entryName, s32 name) {
    s32 len = strlen((char *)name);
    if (len > 0xF) {
        name = len + name;
        name -= 0xF;
    }
    return strcmp((const char *) ((s32)entryName), (const char *) name);
}

AramFile *aramFileFind(s32 name) {
    AramFile *e;
    ListNode *p;
    for (p = aramFiles.head.next; (e = p->item) != LIST_END; p = p->next) {
        if (compareEntryName(e->name, (s32)name) == 0) {
            return e;
        }
    }
    return NULL;
}

static inline ListNode *firstEntry(void) {
    return aramFiles.head.next;
}

static inline AramFile *findEntry(char *name) {
    AramFile *e;
    s32 len;
    s32 tail;
    char *entryName;
    ListNode *p;
    for (p = firstEntry(); (e = p->item) != LIST_END; p = p->next) {
        tail = (s32)name;
        entryName = e->name;
        len = strlen((char *)tail);
        if (len > 0xF) {
            tail = len + tail;
            tail -= 0xF;
        }
        if (strcmp((const char *) ((s32)entryName), (const char *) tail) == 0) {
            return e;
        }
    }
    return NULL;
}

s32 aramFileIsFile(char *name) {
    AramFile *e = findEntry(name);
    if (e != NULL) {
        return 0;
    }
    return 1;
}

u32 aramFileGetLength(char *name) {
    AramFile *e = findEntry(name);
    if (e == NULL) {
        return 0;
    }
    return e->size;
}

static inline AramFile *lookupEntry(char *name) {
    ListNode *p;
    for (p = aramFiles.head.next; p->item != LIST_END; p = p->next) {
        AramFile *e = p->item;
        if (compareEntryName(e->name, (s32)name) == 0) {
            return e;
        }
    }
    return NULL;
}

/* Copies an entry's data from ARAM to main memory and waits for the transfer. */
static inline void readEntry(AramFile *e, s32 dst) {
    s32 size = e->size;
    s32 offset = e->offset;
    aramFileBusy = 1;
    DCInvalidateRange((void *) dst, size);
    ARQPostRequest((ARQRequest *) aramRequest, 0, 1, 1, aramFileBase + offset, dst, size, (ARQCallback) aramFileTransferDone);
    while (aramFileBusy != 0) {
    }
}

u32 aramFileRead(char *name, s32 dst) {
    AramFile *e = lookupEntry(name);
    if (e == NULL) {
        return 0;
    }
    readEntry(e, dst);
    return e->size;
}

/* Copies size bytes at offset in the ARAM file area to main memory and waits for the transfer. */
static inline void readAram(s32 offset, s32 dst, s32 size) {
    aramFileBusy = 1;
    DCInvalidateRange((void *) dst, size);
    ARQPostRequest((ARQRequest *) aramRequest, 0, 1, 1, aramFileBase + offset, dst, size, (ARQCallback) aramFileTransferDone);
    while (aramFileBusy != 0) {
    }
}

s32 aramFileReadSize(s32 arg, s32 arg1, s32 arg2, s32 arg3) {
    AramFile *e = lookupEntry((char *)arg);
    if (e == NULL) {
        return 0;
    }
    readAram(e->offset + arg2, arg1, arg3);
    return arg3;
}

/* Copies size bytes from main memory to offset in the ARAM file area and waits for the transfer. */
static inline void writeAramReq(char *req, s32 offset, s32 src, s32 size) {
    aramFileBusy = 1;
    DCFlushRange((void *) src, (size + 0x1F) & ~0x1F);
    ARQPostRequest((ARQRequest *) req, 0, 0, 1, src, aramFileBase + offset, size, (ARQCallback) aramFileTransferDone);
    while (aramFileBusy != 0) {
    }
}

/* readAram with the caller's ARQ request. */
static inline void readAramReq(char *req, s32 offset, s32 dst, s32 size) {
    aramFileBusy = 1;
    DCInvalidateRange((void *) dst, size);
    ARQPostRequest((ARQRequest *) req, 0, 1, 1, aramFileBase + offset, dst, size, (ARQCallback) aramFileTransferDone);
    while (aramFileBusy != 0) {
    }
}

static inline ListNode *getEntries(AramFiles *files) {
    return files->head.next;
}

void aramFileCompact(void) {
    u32 min;
    ListNode *p;
    AramFile *best;
    void *buf;
    u32 *pos;
    AramFiles *files;

    files = &aramFiles;
    pos = &files->pos;
    *pos = 0;
    while (1) {
        best = NULL;
        min = aramFileAreaSize;
        for (p = getEntries(files); p->item != LIST_END; p = p->next) {
            if (!(((AramFile *) p->item)->flags & 0x80000000) && ((AramFile *) p->item)->offset < min) {
                best = p->item;
                min = ((AramFile *) p->item)->offset;
            }
        }
        if (best == NULL) break;
        best->flags |= 0x80000000;
        if (best->offset == *pos) {
            *pos += best->size;
        } else {
            buf = (void *) heapAlloc(&mainHeap, best->size);
            readAramReq((char *) (files + 1), best->offset, (s32) buf, best->size);
            best->offset = *pos;
            writeAramReq((char *) (files + 1), best->offset, (s32) buf, best->size);
            *pos += best->size;
            heapFree(&mainHeap, buf);
        }
    }
    for (p = getEntries(files); p->item != LIST_END; p = p->next) {
        ((AramFile *) p->item)->flags &= 0x7FFFFFFF;
    }
}

void aramFileReport(s32 arg0) {
    AramFiles *files = &aramFiles;
    ListNode *n;
    if (arg0 != 0) {
        n = files->head.next;
        while ((u32) n->item != (u32) LIST_END) {
            n = n->next;
        }
    }
}
