/* 0x800BBB4C-0x800BD7EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_800B083C.h"
#include "auto/text_800BBB4C.h"
#include "game/d_put.h"
#include "dolphin/dtk.h"
#include "dolphin/dvd.h"
#include "dolphin/mcc/fio.h"
#include "dolphin/mcc/mcc.h"
#include "dolphin/os.h"
#include "string.h"

typedef struct MenuNode {
    struct MenuNode *next;
    u8 *entries;
    s16 count;
    s16 sel;
    char path[1];
} MenuNode;
typedef struct BcNode {
    struct BcNode *next;
    char *entries;
    s16 count;
    s16 sel;
    char name[1];
} BcNode;
typedef struct FNode { struct FNode *next; void *data; } FNode;
/* an entry of a disc directory */
typedef struct DvdEntry {
    s32 entryNum;
    s32 isDir;
    char name[0x24];
} DvdEntry;

static s32 hostEvents[256];
static MenuNode *dvdDirRoot;
static DvdEntry *dvdDirEntries;
static BcNode *hostDirRoot;
static FIOFindData *hostDirEntries;
static s32 hostDevice;
static s32 hostExiChannel;
static s32 hostEventCount;
static s32 hostEventPos;
static s32 hostEventRepeats;
static s32 hostConnected;
static s32 hostFioPending;
static s32 hostOpened;
static s32 hostReinit;
static BcNode *hostDirTail;
static MenuNode *dvdDirTail;
static s32 hostFile = -1;

static inline s32 hostCheck_a(void) {
    if (hostConnected == 0) {
        return 1;
    }
    if (FIOQuery() == 0) {
        return 3;
    }
    return 0;
}

static inline s32 hostCheck_b(s32 v) {
    if (v != 0) {
        if (v != 1) {
            hostPushEvent(1);
        }
        return 1;
    }
    return 0;
}

BOOL hostEnumCallback(s32 arg0) {
    hostDevice = arg0;
    return 0;
}

void hostPushEvent(s32 arg0) {
    s32 n = hostEventCount;
    if (n <= 0x100) {
        if (arg0 == 5 && n != 0) {
            s32 idx = n;
            idx += hostEventPos;
            idx--;
            if (hostEvents[idx % 256] == 5) {
                hostEventRepeats++;
                return;
            }
        }
        hostEvents[(hostEventPos + n) % 256] = arg0;
        hostEventCount++;
    }
}

void hostInit(void) {
    hostOpen(-1);
    hostCheck(0);
}

void hostCheck(s32 unused0) {
    if (hostCheck_b(hostCheck_a()) != 0) {
        return;
    }
}

s32 hostOpen(s32 arg0) {
    s32 var_r3;
    s32 pad[2];

    var_r3 = arg0;
    if (var_r3 < 0) {
        hostDevice = -1;
        MCCEnumDevices(hostEnumCallback);
        var_r3 = hostDevice;
        if (var_r3 < 0) {
            var_r3 = 0;
        }
    }
    hostExiChannel = var_r3;
    hostOpened = 1;
    hostConnected = 0;
    hostEventRepeats = 0;
    hostEventCount = 0;
    hostEventPos = 0;
    if (MCCInit(hostExiChannel, 0, hostPushEvent) == 0) {
        MCCGetLastError();
        return 0;
    }
    hostFioPending = 1;
    return 1;
}

void hostExit(void) {
    hostDirRoot = 0;
    hostConnected = 0;
    hostEventCount = 0;
    hostEventPos = 0;
    FIOExit();
    MCCExit();
    hostFioPending = 0;
}

s32 hostUpdate(void) {
    s32 cmd;
    s32 pos;
    while (hostEventCount != 0) {
        pos = hostEventPos;
        cmd = hostEvents[pos];
        hostEventCount -= 1;
        hostEventPos = (pos + 1) % 256;
        switch (cmd) {
        case 2:
            if (hostFioPending != 0 && FIOInit(hostExiChannel, 1, 10) != 0) {
                hostConnected = 1;
                hostReinit = 0;
            }
            break;
        case 1:
            if (hostReinit != 0) {
                hostConnected = 0;
                hostEventCount = 0;
                hostEventPos = 0;
                FIOExit();
                MCCExit();
                hostFioPending = 0;
                if (MCCInit(hostExiChannel, 0, hostPushEvent) == 0) {
                    MCCGetLastError();
                    return 0;
                }
                hostFioPending = 1;
            } else {
                hostReinit = 1;
            }
            break;
        case 3:
            hostReinit = 1;
            break;
        case 4:
            hostReinit = 1;
            break;
        case 5:
            hostEventRepeats = 0;
            hostReinit = 1;
            break;
        case 0:
            hostReinit = 1;
            break;
        }
    }
    return 1;
}

s32 hostLoadFile(char *arg0, void **arg1, u32 *arg2) {
    extern void hostPushEvent(s32); /* keeps MWCC from inlining it */
    s32 start;
    s32 fd;
    u32 size;
    FIOStat info;
    s32 bad;
    *arg1 = (void *)(start = 0);
    if (hostConnected == 0) {
        start = 1;
    } else if (FIOQuery() == 0) {
        start = 3;
    }
    if (start != 0) {
        if (start != 1) {
            hostPushEvent(1);
        }
        bad = 1;
    } else {
        bad = 0;
    }
    if (bad != 0) {
        return -5;
    }
    if (*arg0 == 0x2F) {
        arg0++;
    }
    start = OSGetTick();
    fd = FIOFopen(arg0, 1);
    if ((u32)(fd + 0x10000) == 0xFFFF) {
        return -1;
    }
    if (FIOFstat(fd, &info) == 0) {
        return -4;
    }
    if (info.sizeHigh != 0) {
        return -5;
    }
    size = info.size;
    *arg1 = (void *) (heapAlloc((Blk **) mainHeap, (size + 0x1FFF) & ~0x1FFF));
    if (*arg1 == 0) {
        FIOFclose(fd);
        return -2;
    }
    if (size != FIOFread(fd, *arg1, size)) {
        FIOFclose(fd);
        heapFree((Blk **) mainHeap, *arg1);
        *arg1 = 0;
        return -3;
    }
    FIOFclose(fd);
    /* the loading speed; nothing uses it, and the linker drops the constant of the conversion */
    (void)((f32)size / ((f32)(OSGetTick() - start) / (f32)(*(u32 *)0x800000F8 >> 2)));
    if (arg2 != 0) {
        *arg2 = size;
    }
    return 0;
}

s32 hostSaveFile(u8 *arg0, void *arg1, u32 arg2, s32 arg3) {
    extern void hostPushEvent(s32); /* keeps MWCC from inlining it */
    u32 sp18;
    u32 i;
    s32 v, r;

    if (hostConnected == 0) {
        v = 1;
    } else if (FIOQuery() == 0) {
        v = 3;
    } else {
        v = 0;
    }
    if (v != 0) {
        if (v != 1) {
            hostPushEvent(1);
        }
        r = 1;
    } else {
        r = 0;
    }
    if (r != 0) {
        return -5;
    }
    switch (arg3) {
    case 0:
        if ((s32)*arg0 == 0x2F) {
            arg0++;
        }
        hostFile = FIOFopen((char *) arg0, 0x203);
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        break;
    case 1:
    case 2:
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 != FIOFwrite(hostFile, arg1, arg2)) {
            FIOFclose(hostFile);
            hostFile = -1;
            return -3;
        }
        break;
    case 3:
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (arg2 > FIOGetAsyncBufferSize()) {
            return -3;
        }
        if (FIOFwriteAsync(hostFile, arg1, arg2) == 1) {
            for (i = 0; FIOCheckAsyncDone((s32 *) &sp18) == 0; ) {
                hostUpdate();
                i++;
                if (i > 0x10000000) break;
            }
            if (sp18 != arg2) {
                FIOFclose(hostFile);
                hostFile = -1;
                return -3;
            }
        } else {
            FIOFclose(hostFile);
            hostFile = -1;
            return -3;
        }
        break;
    case 4:
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        FIOFclose(hostFile);
        break;
    }
    return 0;
}

BcNode *hostReadDir(char *arg0, char *arg1, s32 arg2);
void hostFreeDir(FNode *arg0);
s32 hostSelectFile(char *arg0, s32 arg1, s32 arg2) {
    typedef struct {
        u32 flags;
        char pad[0x20];
        char name[0x100];
    } BcEntry;
    BcNode *node;
    BcEntry *entries;
    BcNode *t;
    s32 y, i;
    char *c;
    char buf[0x100];
    if (hostDirRoot == NULL && !(arg2 & 1)) {
        hostDirRoot = hostReadDir((char *) (""), (char *) arg1, 0);
    }
    node = hostDirRoot;
    y = 0x1C;
    while (hostDirRoot != NULL) {
        frameDraw();
        testFrameWait();
        padUpdate();
        entries = (BcEntry *)node->entries;
        textPutSprite(0, 0, 0, 0x80, 0x280, 0x1E0, 0);
        dbgSetPos(0x10, 0x10, 0);
        if (hostDirRoot == node) {
            dbgPrintf("FILE SERVER ROOT DIRECTORY\n");
        } else {
            dbgPrintf("FILE SERVER SUB DIRECTORY\n");
        }
        dbgSetY(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                dbgPrintfColorSize(-0xFF01, "%s\n", 16.0f, 16.0f, entries[i].name);
            } else {
                dbgPrintf("%s\n", entries[i].name);
            }
        }
        dbgSetPos(0, 0, 1);
        if (padAll.repeat & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (padAll.repeat & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (padAll.repeat & 1) {
            y += 4;
        } else if (padAll.repeat & 2) {
            y -= 4;
        } else if (padAll.pressed & 0x100) {
            if (entries[node->sel].flags & 1) {
                if (strcmp(entries[node->sel].name, ".") != 0) {
                    if (strcmp(entries[node->sel].name, "..") == 0) {
                        if (node != hostDirRoot) {
                        up:
                            strcpy(buf, node->name);
                            c = strrchr(buf, 0x2F);
                            *c = 0;
                            c = strrchr(buf, 0x2F);
                            if (c != NULL) {
                                c[1] = 0;
                                t = hostDirRoot;
                                while (strcmp(t->name, buf) != 0) t = t->next;
                                node = t;
                            } else {
                                node = hostDirRoot;
                            }
                        }
                    } else {
                        strcpy(buf, node->name);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, "/");
                        t = hostDirRoot;
                        while (strcmp(t->name, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(arg0, node->name);
                strcat(arg0, entries[node->sel].name);
                if (!(arg2 & 0x10)) {
                    hostFreeDir((FNode *) hostDirRoot);
                    hostForgetDir();
                }
                return 1;
            }
        } else if (padAll.pressed & 0x200) {
            if (node == hostDirRoot) return 0;
            goto up;
        }
    }
    return 0;
}

BcNode *hostReadDir(char *arg0, char *arg1, s32 arg2) {
    char path[0x80];
    BcNode *node = NULL;
    FIOFindData *ents;
    s32 n = 0;
    char *dot;
    s32 i;

    if (hostCheck_b(hostCheck_a()) != 0) {
        return NULL;
    }
    if (arg2 == 0) {
        hostDirTail = NULL;
        if (hostDirEntries == NULL) {
            hostDirEntries = (FIOFindData *) heapAlloc((Blk **) mainHeap, 0x100 * sizeof(FIOFindData));
        }
    }
    strcpy(path, arg0);
    strcat(path, "*.*");
    if (FIOFindFirst(path, &hostDirEntries[n]) == 1) {
        if (arg1 != NULL && !(hostDirEntries->stat.flags & 1)) {
            dot = strrchr(hostDirEntries[n].name, '.');
            if (dot != NULL && strcmp(dot + 1, arg1) == 0) {
                n++;
            }
        } else {
            n++;
        }
        while (FIOFindNext(&hostDirEntries[n]) == 1) {
            if (arg1 != NULL && !(hostDirEntries[n].stat.flags & 1)) {
                dot = strrchr(hostDirEntries[n].name, '.');
                if (dot != NULL && strcmp(dot + 1, arg1) == 0) {
                    n++;
                }
            } else {
                n++;
            }
            if (n >= 0x100) {
                break;
            }
        }
        node = (BcNode *) heapAlloc((Blk **) mainHeap, 0x80);
        ents = (FIOFindData *) (heapAlloc((Blk **) mainHeap, n * sizeof(FIOFindData)));
        if (ents != NULL && node != NULL) {
            node->next = NULL;
            node->entries = (char *)ents;
            node->count = n;
            node->sel = 0;
            strcpy(node->name, arg0);
            for (i = 0; i < n; i++) {
                ents[i] = hostDirEntries[i];
            }
            if (hostDirTail == NULL) {
                hostDirTail = node;
            }
            for (i = 0; i < n; i++) {
                if ((ents->stat.flags & 1) && strcmp(ents->name, ".") != 0
                    && strcmp(ents->name, "..") != 0) {
                    BcNode *child;
                    strcpy(path, arg0);
                    strcat(path, ents->name);
                    strcat(path, "/");
                    child = hostReadDir(path, arg1, 1);
                    hostDirTail->next = child;
                    hostDirTail = child;
                }
                ents++;
            }
        } else {
            if (ents != NULL) {
                heapFree((Blk **) mainHeap, (Blk *) ents);
            }
            if (node != NULL) {
                heapFree((Blk **) mainHeap, (Blk *) node);
            }
            node = NULL;
        }
    }
    return node;
}

void hostForgetDir(void) {
    hostDirRoot = 0;
}

void hostFreeDir(FNode *arg0) {
    FNode *n;
    if (hostDirEntries != 0) {
        heapFree((Blk **) mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            heapFree((Blk **) mainHeap, n->data);
        }
        heapFree((Blk **) mainHeap, (Blk *) n);
    }
}

MenuNode *dvdReadDir(char *arg0, char *arg1, s32 arg2);
void dvdFreeDir(FNode *arg0);
s32 dvdSelectFile(char *out, s32 unused, u32 flags) {
    typedef struct {
        s32 unk0;
        s32 type;
        char name[0x24];
    } MenuEntry;
    MenuNode *node;
    MenuEntry *entries;
    MenuNode *t;
    s32 y, i;
    char *c;
    char buf[0x100];

    if (dvdDirRoot == NULL && !(flags & 1)) {
        dvdDirRoot = dvdReadDir((char *) (""), (char *) unused, 0);
    }
    node = dvdDirRoot;
    y = 0x1c;
    while (dvdDirRoot != NULL) {
        frameDraw();
        testFrameWait();
        padUpdate();
        entries = (MenuEntry *)node->entries;
        textPutSprite(0, 0, 0, 0x80, 0x280, 0x1e0, 0);
        dbgSetPos(0x10, 0x10, 0);
        if (dvdDirRoot == node) {
            dbgPrintf("ROOT DIRECTORY\n");
        } else {
            dbgPrintf(" SUB DIRECTORY\n");
        }
        dbgSetY(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                dbgPrintfColorSize(0xFFFF00FF, "%s\n", 16.0f, 16.0f, entries[i].name);
            } else {
                dbgPrintf("%s\n", entries[i].name);
            }
        }
        dbgSetPos(0, 0, 1);
        if (padAll.repeat & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (padAll.repeat & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (padAll.repeat & 1) {
            y += 4;
        } else if (padAll.repeat & 2) {
            y -= 4;
        } else if (padAll.pressed & 0x100) {
            if (entries[node->sel].type == 1) {
                if (strcmp(entries[node->sel].name, ".") != 0) {
                    if (strcmp(entries[node->sel].name, "..") == 0) {
                        if (node != dvdDirRoot) {
                        up:
                            strcpy(buf, (const char *) node->path);
                            c = strrchr(buf, 0x2f);
                            *c = 0;
                            c = strrchr(buf, 0x2f);
                            if (c != NULL) {
                                c[1] = 0;
                                t = dvdDirRoot;
                                while (strcmp(t->path, buf) != 0) t = t->next;
                                node = t;
                            } else {
                                node = dvdDirRoot;
                            }
                        }
                    } else {
                        strcpy(buf, (const char *) node->path);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, "/");
                        t = dvdDirRoot;
                        while (strcmp(t->path, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(out, (const char *) node->path);
                strcat(out, entries[node->sel].name);
                if (!(flags & 0x10)) {
                    dvdFreeDir((FNode *) dvdDirRoot);
                    dvdForgetDir();
                }
                return 1;
            }
        } else if (padAll.pressed & 0x200) {
            if (node == dvdDirRoot) return 0;
            goto up;
        }
    }
    return 0;
}

MenuNode *dvdReadDir(char *arg0, char *arg1, s32 arg2) {
    typedef struct { char d[0x2c]; } Raw;
    typedef struct { s32 a; s32 b; char *name; } Dirent;
    char spA4[0xc];
    Dirent d;
    char sp18[0x80];
    MenuNode *r30 = NULL;
    DvdEntry *ents;
    char *dot;
    s32 i;
    s32 n = 0;

    if (arg2 == 0) {
        dvdDirTail = NULL;
        if (dvdDirEntries == NULL) {
            dvdDirEntries = (DvdEntry *) heapAlloc((Blk **) mainHeap, 0x2C00);
        }
    }
    strcpy(sp18, arg0);
    strcat(sp18, ".");
    if (DVDOpenDir(sp18, (DVDDir *) spA4) == 1) {
        *(s32 *)dvdDirEntries = -1;
        n++;
        *(s32 *)((char *)dvdDirEntries + 4) = n;
        strcpy((char *)dvdDirEntries + (n - 1) * 0x2c + 8, ".");
        *(s32 *)((char *)dvdDirEntries + 0x2c) = -2;
        *(s32 *)((char *)dvdDirEntries + 0x30) = n;
        strcpy((char *)dvdDirEntries + n * 0x2c + 8, "..");
        n++;
        while (DVDReadDir((DVDDir *) spA4, (DVDDirEntry *) &d) == 1) {
            if (d.b != 1 && arg1 != NULL) {
                dot = strrchr(d.name, 0x2E);
                if (dot == NULL || strcmp(dot + 1, arg1) != 0) {
                    continue;
                }
            }
            *(s32 *)((char *)dvdDirEntries + n * 0x2c) = d.a;
            *(s32 *)((char *)dvdDirEntries + n * 0x2c + 4) = d.b;
            strcpy((char *)dvdDirEntries + n * 0x2c + 8, d.name);
            n++;
            if (n >= 0x100) break;
        }
        if (n != 0) {
            r30 = (MenuNode *) heapAlloc((Blk **) mainHeap, 0x80);
            ents = (DvdEntry *) heapAlloc((Blk **) mainHeap, n * 0x2c);
            if (ents != NULL && r30 != NULL) {
                r30->next = NULL;
                r30->entries = (u8 *)ents;
                r30->count = n;
                r30->sel = 0;
                strcpy(r30->path, arg0);
                for (i = 0; i < n; i++) {
                    ((Raw *)ents)[i] = ((Raw *)dvdDirEntries)[i];
                }
                if (dvdDirTail == NULL) {
                    dvdDirTail = r30;
                }
                for (i = 0; i < n; i++) {
                    if (ents->isDir == 1 && strcmp(ents->name, ".") != 0
                        && strcmp(ents->name, "..") != 0) {
                        MenuNode *t;
                        strcpy(sp18, arg0);
                        strcat(sp18, ents->name);
                        strcat(sp18, "/");
                        t = dvdReadDir(sp18, arg1, 1);
                        dvdDirTail->next = t;
                        dvdDirTail = t;
                    }
                    ents++;
                }
            } else {
                if (ents != NULL) {
                    heapFree((Blk **) mainHeap, (Blk *) ents);
                }
                if (r30 != NULL) {
                    heapFree((Blk **) mainHeap, (Blk *) r30);
                }
                r30 = NULL;
            }
        }
    }
    return r30;
}

void dvdForgetDir(void) {
    dvdDirRoot = 0;
}

void dvdFreeDir(FNode *arg0) {
    FNode *n;
    if (dvdDirEntries != 0) {
        heapFree((Blk **) mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            heapFree((Blk **) mainHeap, n->data);
        }
        heapFree((Blk **) mainHeap, (Blk *) n);
    }
}

void fileSelectFree(void) {
    FNode *a = (FNode *) dvdDirRoot;
    FNode *n;
    if (dvdDirEntries != 0) {
        heapFree((Blk **) mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            heapFree((Blk **) mainHeap, n->data);
        }
        heapFree((Blk **) mainHeap, (Blk *) n);
    }
    dvdDirRoot = NULL;
    a = (FNode *) hostDirRoot;
    if (hostDirEntries != 0) {
        heapFree((Blk **) mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            heapFree((Blk **) mainHeap, n->data);
        }
        heapFree((Blk **) mainHeap, (Blk *) n);
    }
    hostDirRoot = NULL;
}
