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

/* an entry of a disc directory */
typedef struct DvdEntry {
    /* 0x00 */ s32 entryNum;
    /* 0x04 */ s32 isDir;
    /* 0x08 */ char name[0x24];
} DvdEntry;

/* a directory of the disc with its entries */
typedef struct MenuNode {
    /* 0x00 */ struct MenuNode *next;
    /* 0x04 */ DvdEntry *entries;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 sel;
    /* 0x0C */ char path[0x74];
} MenuNode;
/* a directory of the host, as MenuNode for the disc */
typedef struct HostDir {
    /* 0x00 */ struct HostDir *next;
    /* 0x04 */ FIOFindData *entries;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 sel;
    /* 0x0C */ char path[0x74];
} HostDir;
/* the start of HostDir and MenuNode */
typedef struct DirNode {
    /* 0x0 */ struct DirNode *next;
    /* 0x4 */ void *entries;
} DirNode;

static s32 hostEvents[256];
static MenuNode *dvdDirRoot;
static DvdEntry *dvdDirEntries;
static HostDir *hostDirRoot;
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
static HostDir *hostDirTail;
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

BOOL hostEnumCallback(s32 device) {
    hostDevice = device;
    return 0;
}

void hostPushEvent(s32 event) {
    s32 n = hostEventCount;
    if (n <= 0x100) {
        if (event == 5 && n != 0) {
            s32 idx = n;
            idx += hostEventPos;
            idx--;
            if (hostEvents[idx % 256] == 5) {
                hostEventRepeats++;
                return;
            }
        }
        hostEvents[(hostEventPos + n) % 256] = event;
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

s32 hostOpen(s32 channel) {
    s32 chan;
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */

    chan = channel;
    if (chan < 0) {
        hostDevice = -1;
        MCCEnumDevices(hostEnumCallback);
        chan = hostDevice;
        if (chan < 0) {
            chan = 0;
        }
    }
    hostExiChannel = chan;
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

s32 hostLoadFile(char *path, void **out, u32 *outSize) {
    extern void hostPushEvent(s32); /* keeps MWCC from inlining it */
    s32 start;
    s32 fd;
    u32 size;
    FIOStat info;
    s32 bad;
    *out = (void *)(start = 0);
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
    if (*path == 0x2F) {
        path++;
    }
    start = OSGetTick();
    fd = FIOFopen(path, 1);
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
    *out = (void *) (heapAlloc(&mainHeap, (size + 0x1FFF) & ~0x1FFF));
    if (*out == 0) {
        FIOFclose(fd);
        return -2;
    }
    if (size != FIOFread(fd, *out, size)) {
        FIOFclose(fd);
        heapFree(&mainHeap, *out);
        *out = 0;
        return -3;
    }
    FIOFclose(fd);
    /* the loading speed; nothing uses it, and the linker drops the constant of the conversion */
    (void)((f32)size / ((f32)(OSGetTick() - start) / (f32)(*(u32 *)0x800000F8 >> 2)));
    if (outSize != 0) {
        *outSize = size;
    }
    return 0;
}

s32 hostSaveFile(u8 *name, void *buf, u32 size, s32 step) {
    extern void hostPushEvent(s32); /* keeps MWCC from inlining it */
    u32 written;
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
    switch (step) {
    case 0:
        if ((s32)*name == 0x2F) {
            name++;
        }
        hostFile = FIOFopen((char *) name, 0x203);
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        break;
    case 1:
    case 2:
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (size != FIOFwrite(hostFile, buf, size)) {
            FIOFclose(hostFile);
            hostFile = -1;
            return -3;
        }
        break;
    case 3:
        if ((u32)(hostFile + 0x10000) == 0xFFFF) {
            return -1;
        }
        if (size > FIOGetAsyncBufferSize()) {
            return -3;
        }
        if (FIOFwriteAsync(hostFile, buf, size) == 1) {
            for (i = 0; FIOCheckAsyncDone((s32 *) &written) == 0; ) {
                hostUpdate();
                i++;
                if (i > 0x10000000) break;
            }
            if (written != size) {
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

HostDir *hostReadDir(char *dir, char *ext, s32 isSubDir);
void hostFreeDir(DirNode *node);
s32 hostSelectFile(char *dst, s32 ext, s32 flags) {
    HostDir *node;
    FIOFindData *entries;
    HostDir *t;
    s32 y, i;
    char *c;
    char buf[0x100];
    if (hostDirRoot == NULL && !(flags & 1)) {
        hostDirRoot = hostReadDir((char *) (""), (char *) ext, 0);
    }
    node = hostDirRoot;
    y = 0x1C;
    while (hostDirRoot != NULL) {
        frameDraw();
        testFrameWait();
        padUpdate();
        entries = node->entries;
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
            if (entries[node->sel].stat.flags & 1) {
                if (strcmp(entries[node->sel].name, ".") != 0) {
                    if (strcmp(entries[node->sel].name, "..") == 0) {
                        if (node != hostDirRoot) {
                        up:
                            strcpy(buf, node->path);
                            c = strrchr(buf, 0x2F);
                            *c = 0;
                            c = strrchr(buf, 0x2F);
                            if (c != NULL) {
                                c[1] = 0;
                                t = hostDirRoot;
                                while (strcmp(t->path, buf) != 0) t = t->next;
                                node = t;
                            } else {
                                node = hostDirRoot;
                            }
                        }
                    } else {
                        strcpy(buf, node->path);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, "/");
                        t = hostDirRoot;
                        while (strcmp(t->path, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(dst, node->path);
                strcat(dst, entries[node->sel].name);
                if (!(flags & 0x10)) {
                    hostFreeDir((DirNode *) hostDirRoot);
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

HostDir *hostReadDir(char *dir, char *ext, s32 isSubDir) {
    char path[0x80];
    HostDir *node = NULL;
    FIOFindData *ents;
    s32 n = 0;
    char *dot;
    s32 i;

    if (hostCheck_b(hostCheck_a()) != 0) {
        return NULL;
    }
    if (isSubDir == 0) {
        hostDirTail = NULL;
        if (hostDirEntries == NULL) {
            hostDirEntries = (FIOFindData *) heapAlloc(&mainHeap, 0x100 * sizeof(FIOFindData));
        }
    }
    strcpy(path, dir);
    strcat(path, "*.*");
    if (FIOFindFirst(path, &hostDirEntries[n]) == 1) {
        if (ext != NULL && !(hostDirEntries->stat.flags & 1)) {
            dot = strrchr(hostDirEntries[n].name, '.');
            if (dot != NULL && strcmp(dot + 1, ext) == 0) {
                n++;
            }
        } else {
            n++;
        }
        while (FIOFindNext(&hostDirEntries[n]) == 1) {
            if (ext != NULL && !(hostDirEntries[n].stat.flags & 1)) {
                dot = strrchr(hostDirEntries[n].name, '.');
                if (dot != NULL && strcmp(dot + 1, ext) == 0) {
                    n++;
                }
            } else {
                n++;
            }
            if (n >= 0x100) {
                break;
            }
        }
        node = (HostDir *) heapAlloc(&mainHeap, 0x80);
        ents = (FIOFindData *) (heapAlloc(&mainHeap, n * sizeof(FIOFindData)));
        if (ents != NULL && node != NULL) {
            node->next = NULL;
            node->entries = ents;
            node->count = n;
            node->sel = 0;
            strcpy(node->path, dir);
            for (i = 0; i < n; i++) {
                ents[i] = hostDirEntries[i];
            }
            if (hostDirTail == NULL) {
                hostDirTail = node;
            }
            for (i = 0; i < n; i++) {
                if ((ents->stat.flags & 1) && strcmp(ents->name, ".") != 0
                    && strcmp(ents->name, "..") != 0) {
                    HostDir *child;
                    strcpy(path, dir);
                    strcat(path, ents->name);
                    strcat(path, "/");
                    child = hostReadDir(path, ext, 1);
                    hostDirTail->next = child;
                    hostDirTail = child;
                }
                ents++;
            }
        } else {
            if (ents != NULL) {
                heapFree(&mainHeap, ents);
            }
            if (node != NULL) {
                heapFree(&mainHeap, node);
            }
            node = NULL;
        }
    }
    return node;
}

void hostForgetDir(void) {
    hostDirRoot = 0;
}

void hostFreeDir(DirNode *node) {
    DirNode *n;
    if (hostDirEntries != 0) {
        heapFree(&mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (node != NULL) {
        n = node;
        node = node->next;
        if (n->entries != NULL) {
            heapFree(&mainHeap, n->entries);
        }
        heapFree(&mainHeap, n);
    }
}

MenuNode *dvdReadDir(char *dirPath, char *ext, s32 isSubDir);
void dvdFreeDir(DirNode *node);
s32 dvdSelectFile(char *out, s32 unused, u32 flags) {
    MenuNode *node;
    DvdEntry *entries;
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
        entries = node->entries;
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
            if (entries[node->sel].isDir == 1) {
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
                    dvdFreeDir((DirNode *) dvdDirRoot);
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

MenuNode *dvdReadDir(char *dirPath, char *ext, s32 isSubDir) {
    DVDDir dir;
    DVDDirEntry d;
    char path[0x80];
    MenuNode *r30 = NULL;
    DvdEntry *ents;
    char *dot;
    s32 i;
    s32 n = 0;

    if (isSubDir == 0) {
        dvdDirTail = NULL;
        if (dvdDirEntries == NULL) {
            dvdDirEntries = (DvdEntry *) heapAlloc(&mainHeap, 0x100 * sizeof(DvdEntry));
        }
    }
    strcpy(path, dirPath);
    strcat(path, ".");
    if (DVDOpenDir(path, &dir) == 1) {
        dvdDirEntries[0].entryNum = -1;
        n++;
        dvdDirEntries[0].isDir = n;
        strcpy(dvdDirEntries[n - 1].name, ".");
        dvdDirEntries[1].entryNum = -2;
        dvdDirEntries[1].isDir = n;
        strcpy(dvdDirEntries[n].name, "..");
        n++;
        while (DVDReadDir(&dir, &d) == 1) {
            if (d.isDir != 1 && ext != NULL) {
                dot = strrchr(d.name, 0x2E);
                if (dot == NULL || strcmp(dot + 1, ext) != 0) {
                    continue;
                }
            }
            dvdDirEntries[n].entryNum = d.entryNum;
            dvdDirEntries[n].isDir = d.isDir;
            strcpy(dvdDirEntries[n].name, d.name);
            n++;
            if (n >= 0x100) break;
        }
        if (n != 0) {
            r30 = (MenuNode *) heapAlloc(&mainHeap, sizeof(MenuNode));
            ents = (DvdEntry *) heapAlloc(&mainHeap, n * sizeof(DvdEntry));
            if (ents != NULL && r30 != NULL) {
                r30->next = NULL;
                r30->entries = ents;
                r30->count = n;
                r30->sel = 0;
                strcpy(r30->path, dirPath);
                for (i = 0; i < n; i++) {
                    ents[i] = dvdDirEntries[i];
                }
                if (dvdDirTail == NULL) {
                    dvdDirTail = r30;
                }
                for (i = 0; i < n; i++) {
                    if (ents->isDir == 1 && strcmp(ents->name, ".") != 0
                        && strcmp(ents->name, "..") != 0) {
                        MenuNode *t;
                        strcpy(path, dirPath);
                        strcat(path, ents->name);
                        strcat(path, "/");
                        t = dvdReadDir(path, ext, 1);
                        dvdDirTail->next = t;
                        dvdDirTail = t;
                    }
                    ents++;
                }
            } else {
                if (ents != NULL) {
                    heapFree(&mainHeap, ents);
                }
                if (r30 != NULL) {
                    heapFree(&mainHeap, r30);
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

void dvdFreeDir(DirNode *node) {
    DirNode *n;
    if (dvdDirEntries != 0) {
        heapFree(&mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (node != NULL) {
        n = node;
        node = node->next;
        if (n->entries != NULL) {
            heapFree(&mainHeap, n->entries);
        }
        heapFree(&mainHeap, n);
    }
}

void fileSelectFree(void) {
    DirNode *a = (DirNode *) dvdDirRoot;
    DirNode *n;
    if (dvdDirEntries != 0) {
        heapFree(&mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->entries != NULL) {
            heapFree(&mainHeap, n->entries);
        }
        heapFree(&mainHeap, n);
    }
    dvdDirRoot = NULL;
    a = (DirNode *) hostDirRoot;
    if (hostDirEntries != 0) {
        heapFree(&mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->entries != NULL) {
            heapFree(&mainHeap, n->entries);
        }
        heapFree(&mainHeap, n);
    }
    hostDirRoot = NULL;
}
