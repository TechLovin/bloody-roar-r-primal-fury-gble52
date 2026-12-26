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


typedef struct {
    /* 0x00 */ s16 enabled;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 max;
    /* 0x08 */ s32 *entries;
    /* 0x0C */ s32 nameBufSize;
    /* 0x10 */ s32 nameBuf;
    /* 0x14 */ s32 nameEnd;
} FileCache;
FileCache fileCache;

static s32 lbl_801FF4A8;

void fcacheInit(s32 maxFiles, s32 nameBufSize) {
    FileCache *g = &fileCache;
    s32 i;
    s32 **tbl;
    if (maxFiles == 0) {
        lbl_801FF4A8 = 0;
        g->enabled = 0;
        g->count = 0;
        g->entries = 0;
        g->nameBufSize = 0;
        g->nameBuf = 0;
        g->nameEnd = 0;
        return;
    }
    g->enabled = 1;
    g->count = 0;
    g->max = maxFiles - 1;
    *(tbl = &g->entries) = (s32 *)heapAlloc(&mainHeap, maxFiles * 0xC);
    for (i = 0; i < maxFiles; i++) {
        (*tbl)[i * 3] = 0;
        (*tbl)[i * 3 + 1] = 0;
        (*tbl)[i * 3 + 2] = 0;
    }
    if (nameBufSize > 0) {
        s32 p;
        g->nameBufSize = nameBufSize;
        p = heapAlloc(&mainHeap, nameBufSize);
        g->nameBuf = p;
        g->nameEnd = p;
    } else {
        g->nameBufSize = 0;
        g->nameBuf = 0;
        g->nameEnd = 0;
    }
}

void fcacheClear(void) {
    s32 i;
    if (fileCache.enabled != 0) {
        fileCache.enabled = 1;
        fileCache.count = 0;
        for (i = 0; i < fileCache.max; i++) {
            fileCache.entries[i * 3] = 0;
            fileCache.entries[i * 3 + 1] = 0;
            fileCache.entries[i * 3 + 2] = 0;
        }
        fileCache.nameEnd = fileCache.nameBuf;
    }
}

s32 fcacheAdd(s32 name) {
    s32 i;
    s32 len;
    s32 end;
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp((const char *) (fileCache.entries[i * 3]), (const char *) name) == 0) {
            if ((u32)fileCache.entries[i * 3 + 2] != 0) {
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
        fileCache.entries[i * 3 + 2] = dvdFileGetLength(name);
        if ((u32)fileCache.entries[i * 3 + 2] == 0) {
            return -1;
        }
        fileCache.entries[i * 3 + 4] = fileCache.entries[i * 3 + 1] + (((u32)fileCache.entries[i * 3 + 2] + 0x7FF) & 0xFFFFF800);
        break;
    case 1:
        break;
    case 2:
        return -1;
    }
    fileCache.count++;
    if ((u32)fileCache.nameBuf == 0) {
        fileCache.entries[i * 3] = name;
    } else {
        fileCache.entries[i * 3] = fileCache.nameEnd;
        strcpy((void *)fileCache.nameEnd, (const char *) name);
        len = strlen((char *)name) + 1;
        end = fileCache.nameEnd + len;
        if ((u32)(end - fileCache.nameBuf) >= (u32)fileCache.nameBufSize) {
            fcacheClear();
            return -2;
        }
        fileCache.nameEnd = end;
    }
    if ((u32)fileCache.entries[i * 3 + 2] != 0) {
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

s32 fcacheFind(s32 name) {
    s32 i;
    if (fileCache.enabled == 0) {
        return -2;
    }
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp((const char *) (fileCache.entries[i * 3]), (const char *) name) == 0) {
            if ((u32)fileCache.entries[i * 3 + 2] != 0) {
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
    return (fileCache.entries[index * 3 + 2] + 0x7FF) & 0xFFFFF800;
}

void fileMode1Init(void) {

}

s32 fileMode1Load(s32 unused0, s32 unused1) {
    return 0;
}

s32 fileMode1IsFile(s32 unused0) {
    return 0;
}

s32 fileMode1GetLength(s32 unused0) {
    return 0;
}
