/* 0x800BBB4C-0x800BD7EC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

static inline s32 hostCheck_a(void) {
    extern s32 hostConnected;
    extern s32 FIOQuery();
    if (hostConnected == 0) {
        return 1;
    }
    if (FIOQuery() == 0) {
        return 3;
    }
    return 0;
}

static inline s32 hostCheck_b(s32 v) {
    extern void hostPushEvent(s32);
    if (v != 0) {
        if (v != 1) {
            hostPushEvent(1);
        }
        return 1;
    }
    return 0;
}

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
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern u32 padAll[];
typedef struct FNode { struct FNode *next; void *data; } FNode;
extern void strcpy(void *, u32 *);
extern char mainHeap[];
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
void frameDraw(void);
void heapFree();
int heapAlloc();
void dbgSetY(s32 arg0);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColorSize(s32 arg0, const char *fmt, f32 x, f32 y, ...);
void padUpdate(void);
extern void heapFree(void *, s32);
extern u32 OSGetTick();
extern void strcpy(void *, u32 *);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void fileSelectFree(void);
void textPutSprite(u16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6);
u8 testFrameWait(void);
extern s32 hostEvents[];
s32 hostEnumCallback(s32 arg0) {
    extern s32 hostDevice;
    hostDevice = arg0;
    return 0;
}

void hostPushEvent(s32 arg0) {
    extern s32 hostEvents[];
    extern s32 hostEventCount;
    extern s32 hostEventPos;
    extern s32 hostEventRepeats;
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
    M2C_UNK hostCheck(M2C_UNK);
    M2C_UNK hostOpen(M2C_UNK);
    hostOpen(-1);
    hostCheck(0);
}

void hostCheck(void) {
    if (hostCheck_b(hostCheck_a()) != 0) {
        return;
    }
}

s32 hostOpen(s32 arg0) {
    extern s32 MCCInit(s32, s32, void *);
    extern void MCCEnumDevices(void *);
    extern void MCCGetLastError(void);
    extern s32 hostEnumCallback(s32);
    extern s32 hostPushEvent(s32);
    extern s32 hostDevice;
    extern s32 hostExiChannel;
    extern s32 hostEventCount;
    extern s32 hostEventPos;
    extern s32 hostEventRepeats;
    extern s32 hostConnected;
    extern s32 hostFioPending;
    extern s32 lbl_801FF7B4;
    s32 var_r3;
    s32 pad[2];

    var_r3 = arg0;
    if (var_r3 < 0) {
        hostDevice = -1;
        MCCEnumDevices(&hostEnumCallback);
        var_r3 = hostDevice;
        if (var_r3 < 0) {
            var_r3 = 0;
        }
    }
    hostExiChannel = var_r3;
    lbl_801FF7B4 = 1;
    hostConnected = 0;
    hostEventRepeats = 0;
    hostEventCount = 0;
    hostEventPos = 0;
    if (MCCInit(hostExiChannel, 0, &hostPushEvent) == 0) {
        MCCGetLastError();
        return 0;
    }
    hostFioPending = 1;
    return 1;
}

void hostExit(void) {
    extern s32 hostDirRoot;
    extern s32 hostEventCount;
    extern s32 hostEventPos;
    extern s32 hostConnected;
    extern s32 hostFioPending;
    extern void MCCExit(void);
    extern void FIOExit(void);
    hostDirRoot = 0;
    hostConnected = 0;
    hostEventCount = 0;
    hostEventPos = 0;
    FIOExit();
    MCCExit();
    hostFioPending = 0;
}

s32 hostUpdate(void) {
    s32 MCCInit(s32, M2C_UNK, void (*)(s32));
    M2C_UNK MCCExit();
    M2C_UNK MCCGetLastError();
    s32 FIOInit(s32, M2C_UNK, M2C_UNK);
    M2C_UNK FIOExit();
    extern s32 hostEvents[];
    extern s32 hostExiChannel;
    extern s32 hostEventCount;
    extern s32 hostEventPos;
    extern s32 hostEventRepeats;
    extern s32 hostConnected;
    extern s32 hostFioPending;
    extern s32 hostReinit;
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
    extern s32 hostConnected;
    extern char mainHeap[];
    extern u32 OSGetTick();
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern void hostPushEvent(s32);
    extern s32 FIOQuery();
    extern s32 FIOFopen(char *, s32);
    extern void FIOFclose(s32);
    extern u32 FIOFread(s32, void *, u32);
    extern s32 FIOFstat(s32, void *);
    s32 start;
    s32 fd;
    u32 size;
    struct { u8 pad[0x1C]; u32 f1c; u32 f20; } info;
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
    if (info.f1c != 0) {
        return -5;
    }
    size = info.f20;
    *arg1 = heapAlloc(mainHeap, (size + 0x1FFF) & ~0x1FFF);
    if (*arg1 == 0) {
        FIOFclose(fd);
        return -2;
    }
    if (size != FIOFread(fd, *arg1, size)) {
        FIOFclose(fd);
        heapFree(mainHeap, *arg1);
        *arg1 = 0;
        return -3;
    }
    FIOFclose(fd);
    (void)((f32)size / ((f32)(OSGetTick() - start) / (f32)(*(u32 *)0x800000F8 >> 2)));
    if (arg2 != 0) {
        *arg2 = size;
    }
    return 0;
}

s32 hostSaveFile(u8 *arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern s32 hostFile;
    extern s32 hostConnected;
    extern s32 FIOQuery();
    extern void hostPushEvent(s32);
    extern s32 FIOFopen(u8 *, s32);
    extern void FIOFclose(s32);
    extern u32 FIOFwrite(s32, s32, u32);
    extern u32 FIOGetAsyncBufferSize();
    extern s32 FIOFwriteAsync(s32, s32, u32);
    extern s32 FIOCheckAsyncDone(u32 *);
    extern void hostUpdate();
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
        hostFile = FIOFopen(arg0, 0x203);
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
            for (i = 0; FIOCheckAsyncDone(&sp18) == 0; ) {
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

s32 hostSelectFile(char *arg0, s32 arg1, s32 arg2) {
    extern BcNode *hostDirRoot;
    extern char lbl_801FED6C, lbl_801FED70, lbl_801FED74, lbl_801FED78, lbl_801FED7C;
    extern char lbl_80197A40[], lbl_80197A5C[];
    extern BcNode *hostReadDir(char *, s32, s32);
    extern void testFrameWait(void);
    extern void hostFreeDir(BcNode *);
    extern void hostForgetDir(void);
    extern char *strrchr(char *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(char *, const char *);
    extern void strcpy(char *, const char *);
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
        hostDirRoot = hostReadDir(&lbl_801FED6C, arg1, 0);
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
            dbgPrintf(lbl_80197A40);
        } else {
            dbgPrintf(lbl_80197A5C);
        }
        dbgSetY(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                dbgPrintfColorSize(-0xFF01, &lbl_801FED70, 16.0f, 16.0f, entries[i].name);
            } else {
                dbgPrintf(&lbl_801FED70, entries[i].name);
            }
        }
        dbgSetPos(0, 0, 1);
        if (padAll[8] & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (padAll[8] & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (padAll[8] & 1) {
            y += 4;
        } else if (padAll[8] & 2) {
            y -= 4;
        } else if (padAll[10] & 0x100) {
            if (entries[node->sel].flags & 1) {
                if (strcmp(entries[node->sel].name, &lbl_801FED74) != 0) {
                    if (strcmp(entries[node->sel].name, &lbl_801FED78) == 0) {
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
                        strcat(buf, &lbl_801FED7C);
                        t = hostDirRoot;
                        while (strcmp(t->name, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(arg0, node->name);
                strcat(arg0, entries[node->sel].name);
                if (!(arg2 & 0x10)) {
                    hostFreeDir(hostDirRoot);
                    hostForgetDir();
                }
                return 1;
            }
        } else if (padAll[10] & 0x200) {
            if (node == hostDirRoot) return 0;
            goto up;
        }
    }
    return 0;
}

BcNode *hostReadDir(char *arg0, char *arg1, s32 arg2) {
    typedef struct { u32 flags; char pad4[0x20]; char name[0x100]; } Ent;
    extern char mainHeap[];
    extern char lbl_801FED74, lbl_801FED78, lbl_801FED7C, lbl_801FED80;
    extern Ent *hostDirEntries;
    extern BcNode *hostDirTail;
    extern char *strrchr(void *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(void *, const char *);
    extern void strcpy(void *, const char *);
    extern s32 FIOFindFirst(void *, void *);
    extern s32 FIOFindNext(void *);
    extern void *heapAlloc(void *, s32);
    extern void heapFree(void *, void *);
    char path[0x80];
    BcNode *node = NULL;
    Ent *ents;
    s32 n = 0;
    char *dot;
    s32 i;

    if (hostCheck_b(hostCheck_a()) != 0) {
        return NULL;
    }
    if (arg2 == 0) {
        hostDirTail = NULL;
        if (hostDirEntries == NULL) {
            hostDirEntries = heapAlloc(mainHeap, 0x12400);
        }
    }
    strcpy(path, arg0);
    strcat(path, &lbl_801FED80);
    if (FIOFindFirst(path, &hostDirEntries[n]) == 1) {
        if (arg1 != NULL && !(hostDirEntries->flags & 1)) {
            dot = strrchr(hostDirEntries[n].name, '.');
            if (dot != NULL && strcmp(dot + 1, arg1) == 0) {
                n++;
            }
        } else {
            n++;
        }
        while (FIOFindNext(&hostDirEntries[n]) == 1) {
            if (arg1 != NULL && !(hostDirEntries[n].flags & 1)) {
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
        node = heapAlloc(mainHeap, 0x80);
        ents = heapAlloc(mainHeap, n * sizeof(Ent));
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
                if ((ents->flags & 1) && strcmp(ents->name, &lbl_801FED74) != 0
                    && strcmp(ents->name, &lbl_801FED78) != 0) {
                    BcNode *child;
                    strcpy(path, arg0);
                    strcat(path, ents->name);
                    strcat(path, &lbl_801FED7C);
                    child = hostReadDir(path, arg1, 1);
                    hostDirTail->next = child;
                    hostDirTail = child;
                }
                ents++;
            }
        } else {
            if (ents != NULL) {
                heapFree(mainHeap, ents);
            }
            if (node != NULL) {
                heapFree(mainHeap, node);
            }
            node = NULL;
        }
    }
    return node;
}

void hostForgetDir(void) {
    extern s32 hostDirRoot;
    hostDirRoot = 0;
}

void hostFreeDir(FNode *arg0) {
    extern char mainHeap[];
    extern void heapFree(void *, void *);
    extern u32 hostDirEntries;
    FNode *n;
    if (hostDirEntries != 0) {
        heapFree(mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            heapFree(mainHeap, n->data);
        }
        heapFree(mainHeap, n);
    }
}

s32 dvdSelectFile(char *out, s32 unused, u32 flags) {
    extern void frameDraw(void);
    extern void dbgSetY(s32);
    extern void dbgSetPos(s32, s32, s32);
    extern void padUpdate(void);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
    extern void testFrameWait(void);
    extern MenuNode *dvdReadDir(const char *, s32, s32);
    extern void dvdForgetDir(void);
    extern void dvdFreeDir(MenuNode *);
    extern char *strrchr(char *, s32);
    extern s32 strcmp(const char *, const char *);
    extern char lbl_80197A78[];
    extern char lbl_80197A88[];
    extern u32 padAll[];
    extern char lbl_801FED6C[4];
    extern char lbl_801FED70[4];
    extern char lbl_801FED74[4];
    extern char lbl_801FED78[4];
    extern char lbl_801FED7C[4];
    extern MenuNode *dvdDirRoot;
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
        dvdDirRoot = dvdReadDir(lbl_801FED6C, unused, 0);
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
            dbgPrintf(lbl_80197A78);
        } else {
            dbgPrintf(lbl_80197A88);
        }
        dbgSetY(y);
        for (i = 0; i < node->count; i++) {
            if (i == node->sel) {
                dbgPrintfColorSize(0xFFFF00FF, lbl_801FED70, 16.0f, 16.0f, entries[i].name);
            } else {
                dbgPrintf(lbl_801FED70, entries[i].name);
            }
        }
        dbgSetPos(0, 0, 1);
        if (padAll[8] & 8) {
            node->sel--;
            if (node->sel < 0) node->sel = node->count - 1;
        } else if (padAll[8] & 4) {
            node->sel++;
            if (node->sel >= node->count) node->sel = 0;
        } else if (padAll[8] & 1) {
            y += 4;
        } else if (padAll[8] & 2) {
            y -= 4;
        } else if (padAll[10] & 0x100) {
            if (entries[node->sel].type == 1) {
                if (strcmp(entries[node->sel].name, lbl_801FED74) != 0) {
                    if (strcmp(entries[node->sel].name, lbl_801FED78) == 0) {
                        if (node != dvdDirRoot) {
                        up:
                            strcpy(buf, (u32 *)node->path);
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
                        strcpy(buf, (u32 *)node->path);
                        strcat(buf, entries[node->sel].name);
                        strcat(buf, lbl_801FED7C);
                        t = dvdDirRoot;
                        while (strcmp(t->path, buf) != 0) t = t->next;
                        node = t;
                    }
                }
            } else {
                strcpy(out, (u32 *)node->path);
                strcat(out, entries[node->sel].name);
                if (!(flags & 0x10)) {
                    dvdFreeDir(dvdDirRoot);
                    dvdForgetDir();
                }
                return 1;
            }
        } else if (padAll[10] & 0x200) {
            if (node == dvdDirRoot) return 0;
            goto up;
        }
    }
    return 0;
}

MenuNode *dvdReadDir(char *arg0, char *arg1, s32 arg2) {
    typedef struct { s32 a; s32 b; char name[0x24]; } Ent;
    typedef struct { char d[0x2c]; } Raw;
    typedef struct { s32 a; s32 b; char *name; } Dirent;
    extern char mainHeap[];
    extern char lbl_801FED74, lbl_801FED78, lbl_801FED7C;
    extern Ent *dvdDirEntries;
    extern MenuNode *dvdDirTail;
    extern s32 DVDOpenDir(void *, void *);
    extern s32 DVDReadDir(void *, void *);
    extern char *strrchr(void *, s32);
    extern s32 strcmp(const char *, const char *);
    extern void strcat(void *, const char *);
    extern void strcpy(void *, const char *);
    extern void *heapAlloc(void *, s32);
    extern void heapFree(void *, void *);
    char spA4[0xc];
    Dirent d;
    char sp18[0x80];
    MenuNode *r30 = NULL;
    Ent *ents;
    char *dot;
    s32 i;
    s32 n = 0;

    if (arg2 == 0) {
        dvdDirTail = NULL;
        if (dvdDirEntries == NULL) {
            dvdDirEntries = heapAlloc(mainHeap, 0x2C00);
        }
    }
    strcpy(sp18, arg0);
    strcat(sp18, &lbl_801FED74);
    if (DVDOpenDir(sp18, spA4) == 1) {
        *(s32 *)dvdDirEntries = -1;
        n++;
        *(s32 *)((char *)dvdDirEntries + 4) = n;
        strcpy((char *)dvdDirEntries + (n - 1) * 0x2c + 8, &lbl_801FED74);
        *(s32 *)((char *)dvdDirEntries + 0x2c) = -2;
        *(s32 *)((char *)dvdDirEntries + 0x30) = n;
        strcpy((char *)dvdDirEntries + n * 0x2c + 8, &lbl_801FED78);
        n++;
        while (DVDReadDir(spA4, &d) == 1) {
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
            r30 = heapAlloc(mainHeap, 0x80);
            ents = heapAlloc(mainHeap, n * 0x2c);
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
                    if (ents->b == 1 && strcmp(ents->name, &lbl_801FED74) != 0
                        && strcmp(ents->name, &lbl_801FED78) != 0) {
                        MenuNode *t;
                        strcpy(sp18, arg0);
                        strcat(sp18, ents->name);
                        strcat(sp18, &lbl_801FED7C);
                        t = dvdReadDir(sp18, arg1, 1);
                        dvdDirTail->next = t;
                        dvdDirTail = t;
                    }
                    ents++;
                }
            } else {
                if (ents != NULL) {
                    heapFree(mainHeap, ents);
                }
                if (r30 != NULL) {
                    heapFree(mainHeap, r30);
                }
                r30 = NULL;
            }
        }
    }
    return r30;
}

void dvdForgetDir(void) {
    extern s32 dvdDirRoot;
    dvdDirRoot = 0;
}

void dvdFreeDir(FNode *arg0) {
    extern char mainHeap[];
    extern void heapFree(void *, void *);
    extern u32 dvdDirEntries;
    FNode *n;
    if (dvdDirEntries != 0) {
        heapFree(mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (arg0 != NULL) {
        n = arg0;
        arg0 = arg0->next;
        if (n->data != NULL) {
            heapFree(mainHeap, n->data);
        }
        heapFree(mainHeap, n);
    }
}

void fileSelectFree(void) {
    extern char mainHeap[];
    extern void heapFree(void *, void *);
    extern FNode *dvdDirRoot;
    extern u32 dvdDirEntries;
    extern FNode *hostDirRoot;
    extern u32 hostDirEntries;
    FNode *a = dvdDirRoot;
    FNode *n;
    if (dvdDirEntries != 0) {
        heapFree(mainHeap, (void *)dvdDirEntries);
        dvdDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            heapFree(mainHeap, n->data);
        }
        heapFree(mainHeap, n);
    }
    dvdDirRoot = NULL;
    a = hostDirRoot;
    if (hostDirEntries != 0) {
        heapFree(mainHeap, (void *)hostDirEntries);
        hostDirEntries = 0;
    }
    while (a != NULL) {
        n = a;
        a = a->next;
        if (n->data != NULL) {
            heapFree(mainHeap, n->data);
        }
        heapFree(mainHeap, n);
    }
    hostDirRoot = NULL;
}
