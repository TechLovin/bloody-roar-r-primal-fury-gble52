/* 0x8000B108-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"


/* A file whose place in the image is known. */
typedef struct FileCacheEntry {
    /* 0x0 */ char *name;
    /* 0x4 */ s32 offset;
    /* 0x8 */ u32 size; /* 0: there is no such file */
} FileCacheEntry;

typedef struct FileCache {
    /* 0x00 */ s16 enabled;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 max;
    /* 0x08 */ FileCacheEntry *entries;
    /* 0x0C */ s32 nameBufSize;
    /* 0x10 */ char *nameBuf;
    /* 0x14 */ char *nameEnd;
} FileCache;
FileCache fileCache;

static s32 lbl_801FF4A8;

void fcacheInit(s32 maxFiles, s32 nameBufSize) {
    FileCache *g = &fileCache;
    s32 i;
    FileCacheEntry **tbl;
    if (maxFiles == 0) {
        lbl_801FF4A8 = 0;
        g->enabled = 0;
        g->count = 0;
        g->entries = NULL;
        g->nameBufSize = 0;
        g->nameBuf = NULL;
        g->nameEnd = NULL;
        return;
    }
    g->enabled = 1;
    g->count = 0;
    g->max = maxFiles - 1;
    *(tbl = &g->entries) = heapAlloc(&mainHeap, maxFiles * sizeof(FileCacheEntry));
    for (i = 0; i < maxFiles; i++) {
        (*tbl)[i].name = NULL;
        (*tbl)[i].offset = 0;
        (*tbl)[i].size = 0;
    }
    if (nameBufSize > 0) {
        char *p;
        g->nameBufSize = nameBufSize;
        p = heapAlloc(&mainHeap, nameBufSize);
        g->nameBuf = p;
        g->nameEnd = p;
    } else {
        g->nameBufSize = 0;
        g->nameBuf = NULL;
        g->nameEnd = NULL;
    }
}

void fcacheClear(void) {
    s32 i;
    if (fileCache.enabled != 0) {
        fileCache.enabled = 1;
        fileCache.count = 0;
        for (i = 0; i < fileCache.max; i++) {
            fileCache.entries[i].name = NULL;
            fileCache.entries[i].offset = 0;
            fileCache.entries[i].size = 0;
        }
        fileCache.nameEnd = fileCache.nameBuf;
    }
}

s32 fcacheAdd(char *name) {
    s32 i;
    s32 len;
    char *end;
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp(fileCache.entries[i].name, name) == 0) {
            if (fileCache.entries[i].size != 0) {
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
        fileCache.entries[i].size = dvdFileGetLength(name);
        if (fileCache.entries[i].size == 0) {
            return -1;
        }
        fileCache.entries[i + 1].offset = fileCache.entries[i].offset + ((fileCache.entries[i].size + 0x7FF) & 0xFFFFF800);
        break;
    case 1:
        break;
    case 2:
        return -1;
    }
    fileCache.count++;
    if (fileCache.nameBuf == NULL) {
        fileCache.entries[i].name = name;
    } else {
        fileCache.entries[i].name = fileCache.nameEnd;
        strcpy(fileCache.nameEnd, name);
        len = strlen(name) + 1;
        end = fileCache.nameEnd + len;
        if ((end - fileCache.nameBuf) >= (u32) fileCache.nameBufSize) {
            fcacheClear();
            return -2;
        }
        fileCache.nameEnd = end;
    }
    if (fileCache.entries[i].size != 0) {
        return i;
    }
    return -1;
}

s32 fcacheGetCount(void) {
    if (fileCache.enabled == 0) {
        return -2;
    }
    return fileCache.count;
}

s32 fcacheFind(char *name) {
    s32 i;
    if (fileCache.enabled == 0) {
        return -2;
    }
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp(fileCache.entries[i].name, name) == 0) {
            if (fileCache.entries[i].size != 0) {
                return i;
            }
            return -1;
        }
    }
    if (fileGetMode() == 1) {
        return -1;
    }
    return fcacheAdd(name);
}

u32 fcacheGetLength(s32 index) {
    return (fileCache.entries[index].size + 0x7FF) & 0xFFFFF800;
}

void fileMode1Init(void) {

}

s32 fileMode1Load(char *unused0, void *unused1) {
    return 0;
}

s32 fileMode1IsFile(char *unused0) {
    return 0;
}

s32 fileMode1GetLength(char *unused0) {
    return 0;
}
