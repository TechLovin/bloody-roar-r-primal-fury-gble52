/* 0x8000B850-0x8000E92C. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C1BC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000E92C.h"
#include "auto/text_8008FAB4.h"
#include "auto/text_800E7A18.h"
#include "sysdolphin/baselib/audio.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/random.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "stdlib.h"
#include "string.h"

static s16 fileAccessMode;
s32 osHeapBlockCount;

void fileInit(s32 mode) {
    F_SetMode(mode);
    fcacheInit(0, 0);
    packInit(0);
    aramFileInit(0);
}

void F_SetMode(s32 mode) {
    fileAccessMode = mode;
    switch (fileAccessMode) {
    case 0:
        break;
    case 1:
        fileMode1Init();
        break;
    case 2:
        break;
    default:
        dbgPanic("F_SetMode: file mode error\n");
        break;
    }
}

s32 fileGetMode(void) {
    return fileAccessMode;
}

s32 F_Load(char *name, void *dst) {
    extern s32 dvdFileLoad(char *path, void *dst); /* keeps F_Load from being inlined */
    u32 size;

    size = packLoadFile(name, dst);
    if (size != 0) {
        return size;
    }
    size = aramFileRead(name, dst);
    if (size != 0) {
        return size;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileLoad(name, dst);
    case 1:
        return fileMode1Load(name, dst);
    default:
        dbgPanic("F_Load: file mode error\n");
        return 0;
    }
}

s32 dvdFileLoad(char *path, void *dst) {
    DVDFileInfo file;
    s32 size;
    s32 readSize;
    char *name = path;
    if (DVDOpen(name, &file) == 0) {
        dbgPanic("\"%s\" file not found\n", name);
    }
    size = (file.length + 0x1F) & ~0x1F;
    readSize = DVDReadPrio(&file, dst, size, 0, 2);
    DVDClose(&file);
    aramFileCache(path, dst, readSize);
    return size;
}

s32 F_LoadSize(char *name, void *dst, s32 offset, s32 size) {
    u32 result;

    result = aramFileReadSize(name, dst, offset, size);
    if (result != 0U) {
        return result;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileLoadSize(name, dst, offset, size);
    case 1:
    case 2:
    default:
        dbgPanic("F_LoadSize: file mode error\n");
        return 0;
    }
}

s32 dvdFileLoadSize(char *path, void *dst, s32 offset, s32 size) {
    u8 file[0x40];
    s32 alignedSize;
    char *name = path;

    if (DVDOpen(name, (DVDFileInfo *) file) == 0) {
        dbgPanic("\"%s\" file not found\n", name);
    }
    alignedSize = (size + 0x1F) & 0xFFFFFFE0;
    DVDReadPrio((DVDFileInfo *) file, dst, alignedSize, offset, 2);
    DVDClose((DVDFileInfo *) file);
    return alignedSize;
}

s32 fn_8000BB90(s32 unused0, s32 unused1, s32 unused2) {
    return 0;
}

void *fileLoadAlloc(char *path) {
    s32 size;
    void *buf;

    size = F_GetLength(path);
    if (size == 0) {
        return NULL;
    }
    buf = heapAlloc(&mainHeap, size);
    if (buf == NULL) {
        return NULL;
    }
    F_Load(path, buf);
    return buf;
}

void *fileLoadAllocEnd(char *path) {
    char *name = path;
    s32 size;
    void *buf;

    size = F_GetLength(path);
    if (size == 0) {
        return NULL;
    }
    buf = heapAllocEnd(&mainHeap, size);
    if (buf == NULL) {
        return NULL;
    }
    F_Load(name, buf);
    return buf;
}

void *fileLoadOSAlloc(char *path) {
    void *buf;
    s32 size = F_GetLength(path);

    if (size == 0) {
        return NULL;
    }
    buf = osHeapAlloc(size);
    if (buf == NULL) {
        return NULL;
    }
    F_Load(path, buf);
    return buf;
}

void *fileLoadAudioAlloc(char *path) {
    s32 size;
    void *buf;

    size = F_GetLength(path);
    if (size == 0) {
        return NULL;
    }
    buf = HSD_AudioMalloc(size);
    if (buf == NULL) {
        return NULL;
    }
    F_Load(path, buf);
    return buf;
}

s32 F_IsFile(char *name) {
    s32 cacheIndex;

    if (name == NULL) {
        return 0;
    }
    cacheIndex = fcacheFind(name);
    if (cacheIndex >= 0) {
        return 0;
    }
    if (cacheIndex == -1) {
        return -1;
    }
    if (packIsFile(name) == 0) {
        return 0;
    }
    if (aramFileIsFile(name) == 0) {
        return 0;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileIsFile(name);
    case 1:
        return fileMode1IsFile(name);
    default:
        dbgPanic("F_IsFile: file mode error\n");
        return 0;
    }
}

s32 dvdFileIsFile(char *name) {
    if (DVDConvertPathToEntrynum(name) < 0) {
        return 1;
    }
    return 0;
}

s32 F_GetLength(char *name) {
    u32 r;
    s32 t = fcacheFind(name);
    if (t >= 0) {
        return fcacheGetLength(t);
    }
    if (t == -1) {
        return 0;
    }
    r = packGetLength(name);
    if (r != 0) {
        return r;
    }
    r = aramFileGetLength(name);
    if (r != 0) {
        return r;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileGetLength(name);
    case 1:
        return fileMode1GetLength(name);
    default:
        dbgPanic("F_GetLength: file mode error\n");
        return 0;
    }
}

u32 dvdFileGetLength(char *name) {
    DVDFileInfo info;
    u32 size;
    s32 h = DVDConvertPathToEntrynum(name);
    if (h < 0) {
        return 0;
    }
    if (DVDFastOpen(h, &info) == 0) {
        return 0;
    }
    size = (info.length + 0x1F) & ~0x1F;
    DVDClose(&info);
    return size;
}

s32 osHeapGetCount(void) {
    return osHeapBlockCount;
}

void *osHeapAlloc(s32 size) {
    void *ptr = OSAllocFromHeap(HSD_GetHeap(), size);
    osHeapBlockCount++;
    return ptr;
}

void osHeapRelease(void *ptr) {
    osHeapBlockCount -= 1;
    OSFreeToHeap(HSD_GetHeap(), ptr);
}
