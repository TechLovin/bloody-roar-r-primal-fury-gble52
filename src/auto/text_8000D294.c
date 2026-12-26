/* 0x8000B108-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000E92C.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/dvd.h"
#include "string.h"

static inline void *pool_get(s32 **fl) {
    s32 *n = *fl;
    void *r;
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


typedef struct FileReqList {
    s16 count;
    s16 max;
    u32 **pool;
    ListNode head;
} FileReqList;
static FileReqList fileReqs;
static FileReqWork fileReqWork;

/* Unlinks a request from the list and returns its slot to the pool. */
static inline void releaseFileReq(FileReq *item) {
    u32 *link;
    ListNode *prev;
    ListNode *next;
    u32 *pool;
    if (item != NULL) {
        link = (u32 *)item - 1;
        fileReqs.count--;
        item->flags = 0;
        item->wait = 0;
        item->name[0] = 0;
        item->data = NULL;
        prev = item->node.prev;
        next = item->node.next;
        prev->next = next;
        next->prev = prev;
        pool = (u32 *)fileReqs.pool;
        *link = *pool;
        *pool = (u32)link;
    }
}

s32 poolCreate(s32 arg0, s32 arg1);

s32 fileUpdate(void) {
    s32 ret = 0;
    SysWork *g;
    u32 *flags;
    s32 pad[2]; /* needs 8 more bytes of frame */

    fileReqTask(&fileReqWork, 0);
    bgmCheckDiscError();
    movieCheckDiscError();
    g = &sysWork;
    flags = (u32 *) &g->flags;
    if (g->flags & 1) {
        discErrorBegin();
        do {
            g->padCount = 0;
            discErrorPrint(g->discError, 0);
            frameDraw();
            ret = frameWait();
            padUpdate();
            if (!(*flags & 2)) {
                *flags |= 4;
                fileReqTask(&fileReqWork, 0);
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

s32 fileReqTask(FileReqWork *work, u32 msg) {
    FileReq *req;
    ListNode *n;
    s32 cnt;

    if (msg != 0) {
        return 0;
    }
    sysCheckReset();
    if (fileReqs.pool == NULL) {
        return 0;
    }
    req = work->req;
    if (req == NULL) {
        n = fileReqs.head.next;
        while (n->item != LIST_END) {
            req = (FileReq *) (u32) n->item;
            if (!(req->flags & 0x100)) {
                work->req = req;
                break;
            }
            n = n->next;
        }
    }
    if (work->req != NULL) {
        req->flags &= ~0x200;
        if (req->step != 0) {
            if (discErrorCheck(DVDGetCommandBlockStatus(&req->file.cb)) != 0) {
                req->flags |= 0x200;
                return 0;
            }
        }
        if (req->step == 0) {
            req->step = req->step + 1;
        }
        cnt = req->wait;
        if (cnt != 0) {
            req->wait = cnt - 1;
            return 0;
        }
        if (req->flags & 0x40) {
            if (DVDConvertPathToEntrynum(req->name) < 0) {
                req->size = 0;
            } else {
                req->size = 1;
            }
            req->flags |= 0x100;
            work->req = NULL;
            return 0;
        }
        if (req->flags & 0x80) {
            switch ((s32) req->step) {
            case 0:
            case 1:
                if (DVDOpen(req->name, &req->file) == 1) {
                    req->size = (req->file.length + 0x1F) & ~0x1F;
                    req->step = req->step + 1;
                }
                return 0;
            case 2:
                if (DVDClose(&req->file) == 1) {
                    req->flags |= 0x100;
                    work->req = NULL;
                }
                return 0;
            }
        }
        if (req->flags & 0x3F) {
            switch ((s32) req->step) {
            case 0:
            case 1:
                if (DVDConvertPathToEntrynum(req->name) < 0) {
                    req->flags |= 0x100;
                    req->data = NULL;
                    req->size = 0;
                    work->req = NULL;
                } else if (DVDOpen(req->name, &req->file) == 1) {
                    if (req->size == 0) {
                        req->size = (req->file.length + 0x1F) & ~0x1F;
                    }
                    if (req->flags & 0x22) {
                        req->data = (void *) heapAlloc(&mainHeap, req->size);
                    }
                    if (req->flags & 4) {
                        req->data = heapAllocEnd(&mainHeap, req->size);
                    }
                    if (req->flags & 8) {
                        req->data = (void *) osHeapAlloc(req->size);
                    }
                    req->step = req->step + 1;
                }
                break;
            case 2:
                if (DVDReadAsyncPrio(&req->file, req->data, req->size, req->offset, 0, 2) != 0) {
                    req->step = req->step + 1;
                }
                break;
            case 3:
                if (DVDGetCommandBlockStatus(&req->file.cb) == 0) {
                    req->step = req->step + 1;
                }
                break;
            case 4:
                if (DVDClose(&req->file) == 1) {
                    req->step = req->step + 1;
                }
            case 5:
                if (req->flags & 0x20) {
                    aramFileAdd(req->name, req->data, req->size, req->cacheFlags);
                }
                if (req->flags & 0x20) {
                    heapFree(&mainHeap, req->data);
                    req->data = NULL;
                }
                req->flags |= 0x100;
                work->req = NULL;
                break;
            }
        }
    }
    return 0;
}

int fileReqGetCount() {
    ListNode *n;
    s32 i = 0;
    if (fileReqs.pool == NULL) {
        return 0;
    }
    n = fileReqs.head.next;
    while (n->item != LIST_END) {
        if (!(((FileReq *) n->item)->flags & 0x100)) {
            i++;
        }
        n = n->next;
    }
    return i;
}

s32 fileReqLoadSize(s32 path, s32 data, s32 offset, s32 size) {
    s32 fileReqFree(); /* keeps it from being inlined */
    s32 ret;
    s32 flags;
    FileReq *req;
    FileReq *new;

    req = fileReqFind((char *) path);
    if (req != NULL) {
        flags = req->flags;
        if (flags & 0x200) {
            return -1;
        }
        if (!(flags & 0x100)) {
            return -1;
        }
        ret = req->size;
        fileReqFree();
        return ret;
    }
    new = fileReqNew((const char *) path);
    new->flags = 1;
    new->wait = 2;
    new->data = (void *) data;
    new->offset = offset;
    new->size = size;
    new->step = 0;
    return -1;
}

s32 fileReqLoadAlloc(s32 path) {
    s32 fileReqFree(); /* keeps it from being inlined */
    s32 ret;
    s32 flags;
    FileReq *req;
    FileReq *new;

    req = fileReqFind((char *) path);
    if (req != NULL) {
        flags = req->flags;
        if (flags & 0x200) {
            return -1;
        }
        if (!(flags & 0x100)) {
            return -1;
        }
        ret = (s32) req->data;
        fileReqFree();
        return ret;
    }
    new = fileReqNew((const char *) path);
    new->flags = 2;
    new->wait = 2;
    new->data = NULL;
    new->offset = 0;
    new->size = 0;
    new->step = 0;
    return -1;
}

s32 fileReqLoadAllocEnd(s32 path) {
    s32 fileReqFree(); /* keeps it from being inlined */
    s32 ret;
    s32 flags;
    FileReq *req;
    FileReq *new;

    req = fileReqFind((char *) path);
    if (req != NULL) {
        flags = req->flags;
        if (flags & 0x200) {
            return -1;
        }
        if (!(flags & 0x100)) {
            return -1;
        }
        ret = (s32) req->data;
        fileReqFree();
        return ret;
    }
    new = fileReqNew((const char *) path);
    new->flags = 4;
    new->wait = 2;
    new->data = NULL;
    new->offset = 0;
    new->size = 0;
    new->step = 0;
    return -1;
}

s32 fileReqLoadOSAlloc(s32 path) {
    s32 fileReqFree(); /* keeps it from being inlined */
    s32 ret;
    s32 flags;
    FileReq *req;
    FileReq *new;

    req = fileReqFind((char *) path);
    if (req != NULL) {
        flags = req->flags;
        if (flags & 0x200) {
            return -1;
        }
        if (!(flags & 0x100)) {
            return -1;
        }
        ret = (s32) req->data;
        fileReqFree();
        return ret;
    }
    new = fileReqNew((const char *) path);
    new->flags = 8;
    new->wait = 2;
    new->data = NULL;
    new->offset = 0;
    new->size = 0;
    new->step = 0;
    return -1;
}

s32 fileReqLoadAram(s32 path, s32 cacheFlags) {
    s32 fileReqFree(); /* keeps it from being inlined */
    s32 ret;
    s32 flags;
    FileReq *req;
    AramFile *entry;
    FileReq *new;

    req = fileReqFind((char *) path);
    if (req != NULL) {
        flags = req->flags;
        if (flags & 0x200) {
            return -1;
        }
        if (!(flags & 0x100)) {
            return -1;
        }
        ret = req->size;
        fileReqFree();
        return ret;
    }
    entry = aramFileFind(path);
    if (entry != NULL) {
        return entry->size;
    }
    new = fileReqNew((const char *) path);
    new->flags = 0x20;
    new->wait = 2;
    new->data = NULL;
    new->offset = 0;
    new->size = 0;
    new->step = 0;
    new->cacheFlags = cacheFlags;
    return -1;
}

void fileReqInit(s32 arg0) {
    if (arg0 == 0) {
        fileReqs.count = 0;
        fileReqs.max = 0;
        fileReqs.pool = NULL;
        fileReqs.head.item = (u32 *) 1;
        fileReqs.head.prev = &fileReqs.head;
        fileReqs.head.next = &fileReqs.head;
    } else {
        fileReqs.count = 0;
        fileReqs.max = arg0;
        fileReqs.pool = (u32 **) poolCreate(fileReqs.max, sizeof(FileReq));
        fileReqs.head.item = (u32 *) 1;
        fileReqs.head.prev = &fileReqs.head;
        fileReqs.head.next = &fileReqs.head;
        fileReqWork.unk0 = 0;
        fileReqWork.unk4 = 0;
        fileReqWork.size = sizeof(FileReqWork);
        fileReqWork.unkC = 0;
        fileReqWork.req = NULL;
    }
}

s32 fileReqFree(FileReq *req) {
    FileReqList *list = &fileReqs;
    ListNode *prev;
    ListNode *next;
    u32 *link;
    u32 *head;
    u32 *pool;
    if (req == NULL) {
        return 0;
    }
    link = (u32 *) req - 1;
    list->count = list->count - 1;
    head = (u32 *) req->node.next;
    req->flags = 0;
    req->wait = 0;
    req->name[0] = 0;
    req->data = NULL;
    prev = req->node.prev;
    next = req->node.next;
    prev->next = next;
    next->prev = prev;
    pool = (u32 *) list->pool;
    *link = *pool;
    *pool = (u32) link;
    return *head;
}

void fileReqFreeAll(void) {
    ListNode *n;
    ListNode *next;
    if (fileReqs.pool == NULL) {
        return;
    }
    n = fileReqs.head.next;
    while (n->item != LIST_END) {
        next = n->next;
        releaseFileReq(n->item);
        n = next;
    }
    if (fileReqs.count != 0) {
        *(s32 *)1 = 0;
    }
}

FileReq *fileReqNew(const char *name) {
    FileReqList *list = &fileReqs;
    FileReq *req;
    ListNode *head;
    s32 len;
    char *dst;
    s32 s;

    list->count += 1;
    req = pool_get((s32 **) list->pool);
    head = list->head.prev;
    head->next->prev = &req->node;
    req->node.item = req;
    req->node.prev = head;
    req->node.next = head->next;
    head->next = &req->node;
    s = (s32) name;
    dst = req->name;
    len = strlen((char *) s);
    if (len > 0x3F) {
        s = len + s;
        s -= 0x3F;
    }
    strcpy(dst, (const char *) s);
    return req;
}

FileReq *fileReqFind(char *name) {
    s32 s;
    FileReq *req;
    ListNode *n;
    s32 len;
    for (n = fileReqs.head.next; (req = n->item) != LIST_END; n = n->next) {
        s = (s32) name;
        len = strlen((char *) s);
        if (len > 0x3F) {
            s = len + s;
            s -= 0x3F;
        }
        if (strcmp(req->name, (const char *) s) == 0) {
            return req;
        }
    }
    return NULL;
}
