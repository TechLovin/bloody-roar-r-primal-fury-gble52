/* 0x8000B108-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B108.h"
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
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList[1];


typedef struct {
    s16 enabled;
    s16 count;
    s16 max;
    s32 *entries;
    s32 nameBufSize;
    s32 nameBuf;
    s32 nameEnd;
} Unk801AA3A8;
Unk801AA3A8 fileCache;
extern s32 lbl_801FF4A8;

void fcacheInit(s32 arg0, s32 arg1) {
    Unk801AA3A8 *g = &fileCache;
    s32 i;
    s32 **tbl;
    if (arg0 == 0) {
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
    g->max = arg0 - 1;
    *(tbl = &g->entries) = (s32 *)heapAlloc((Blk **) mainHeap, arg0 * 0xC);
    for (i = 0; i < arg0; i++) {
        (*tbl)[i * 3] = 0;
        (*tbl)[i * 3 + 1] = 0;
        (*tbl)[i * 3 + 2] = 0;
    }
    if (arg1 > 0) {
        s32 p;
        g->nameBufSize = arg1;
        p = heapAlloc((Blk **) mainHeap, arg1);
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

s32 fcacheAdd(s32 arg0) {
    s32 i;
    s32 len;
    s32 end;
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp((const char *) (fileCache.entries[i * 3]), (const char *) arg0) == 0) {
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
        fileCache.entries[i * 3 + 2] = dvdFileGetLength(arg0);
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
        fileCache.entries[i * 3] = arg0;
    } else {
        fileCache.entries[i * 3] = fileCache.nameEnd;
        strcpy((void *)fileCache.nameEnd, (const char *) arg0);
        len = strlen((char *)arg0) + 1;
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

s32 fcacheFind(s32 arg0) {
    s32 i;
    if (fileCache.enabled == 0) {
        return -2;
    }
    for (i = 0; i < fileCache.count; i++) {
        if (strcmp((const char *) (fileCache.entries[i * 3]), (const char *) arg0) == 0) {
            if ((u32)fileCache.entries[i * 3 + 2] != 0) {
                return i;
            }
            return -1;
        }
    }
    if (fileGetMode() == 1) {
        return -1;
    }
    return fcacheAdd(arg0);
}

u32 fcacheGetLength(s32 arg0) {
    return (fileCache.entries[arg0 * 3 + 2] + 0x7FF) & 0xFFFFF800;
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
