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

typedef struct { u8 pad[0x34]; u32 length; u8 pad2[4]; } FileInfoTmp;
static s16 fileAccessMode;
s32 osHeapBlockCount;

void fileInit() {
    M2C_UNK F_SetMode();
    F_SetMode();
    fcacheInit(0, 0);
    packInit(0);
    aramFileInit(0);
}

void F_SetMode(s32 arg0) {
    fileAccessMode = (s16)arg0;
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

s32 F_Load(s32 arg0, s32 arg1) {
    extern s32 dvdFileLoad(s32, s32);
    void *entry;

    entry = (void *) packLoadFile((const char *) arg0, (void *) arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    entry = (void *) aramFileRead((char *) arg0, arg1);
    if (entry != NULL) {
        return (s32)entry;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileLoad(arg0, arg1);
    case 1:
        return fileMode1Load(arg0, arg1);
    default:
        dbgPanic("F_Load: file mode error\n");
        return 0;
    }
}

s32 dvdFileLoad(s32 arg0, s32 arg1) {
    u8 sp10[0x40];
    s32 temp_r31;
    s32 temp_r30;
    s32 name = arg0;
    if (DVDOpen((char *) name, (DVDFileInfo *) sp10) == 0) {
        dbgPanic("\"%s\" file not found\n", name);
    }
    temp_r31 = (*(s32 *)(sp10 + 0x34) + 0x1F) & ~0x1F;
    temp_r30 = DVDReadPrio((DVDFileInfo *) sp10, (void *) arg1, temp_r31, 0, 2);
    DVDClose((DVDFileInfo *) sp10);
    aramFileCache(arg0, arg1, temp_r30);
    return temp_r31;
}

#pragma push
#pragma dont_inline on
s32 F_LoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_r3;

    temp_r3 = aramFileReadSize(arg0, arg1, arg2, arg3);
    if (temp_r3 != 0U) {
        return temp_r3;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileLoadSize(arg0, arg1, arg2, arg3);
    case 1:
    case 2:
    default:
        dbgPanic("F_LoadSize: file mode error\n");
        return 0;
    }
}
#pragma pop

s32 dvdFileLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp18[0x40];
    s32 temp_r31;
    s32 name = arg0;

    if (DVDOpen((char *) name, (DVDFileInfo *) sp18) == 0) {
        dbgPanic("\"%s\" file not found\n", name);
    }
    temp_r31 = (arg3 + 0x1F) & 0xFFFFFFE0;
    DVDReadPrio((DVDFileInfo *) sp18, (void *) arg1, temp_r31, arg2, 2);
    DVDClose((DVDFileInfo *) sp18);
    return temp_r31;
}

s32 fn_8000BB90(s32 unused0, s32 unused1, s32 unused2) {
    return 0;
}

s32 fileLoadAlloc(s32 arg0) {
    s32 size;
    s32 buf;

    size = F_GetLength(arg0);
    if (size == 0) {
        return 0;
    }
    buf = heapAlloc((Blk **) mainHeap, size);
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 fileLoadAllocEnd(s32 arg0) {
    s32 name = arg0;
    s32 size;
    s32 buf;

    size = F_GetLength(arg0);
    if (size == 0) {
        return 0;
    }
    buf = (s32) heapAllocEnd((Heap *) mainHeap, size);
    if (buf == 0) {
        return 0;
    }
    F_Load(name, buf);
    return buf;
}

s32 fileLoadOSAlloc(s32 arg0) {
    extern s32 osHeapAlloc();
    s32 buf;

    if (F_GetLength(arg0) == 0) {
        return 0;
    }
    buf = osHeapAlloc();
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 fileLoadAudioAlloc(s32 arg0) {
    s32 buf;

    if (F_GetLength(arg0) == 0) {
        return 0;
    }
    buf = (s32) HSD_AudioMalloc();
    if (buf == 0) {
        return 0;
    }
    F_Load(arg0, buf);
    return buf;
}

s32 F_IsFile(s32 arg0) {
    s32 temp_r3;

    if (arg0 == 0) {
        return 0;
    }
    temp_r3 = fcacheFind(arg0);
    if (temp_r3 >= 0) {
        return 0;
    }
    if (temp_r3 == -1) {
        return -1;
    }
    if (packIsFile(arg0) == 0) {
        return 0;
    }
    if (aramFileIsFile((char *) arg0) == 0) {
        return 0;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileIsFile(arg0);
    case 1:
        return fileMode1IsFile(arg0);
    default:
        dbgPanic("F_IsFile: file mode error\n");
        return 0;
    }
}

s32 dvdFileIsFile(s32 unused0) {
    s32 DVDConvertPathToEntrynum();
    if (DVDConvertPathToEntrynum() < 0) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma dont_inline on
s32 F_GetLength(s32 arg0) {
    u32 r;
    s32 t = fcacheFind(arg0);
    if (t >= 0) {
        return fcacheGetLength(t);
    }
    if (t == -1) {
        return 0;
    }
    r = packGetLength(arg0);
    if (r != 0) {
        return r;
    }
    r = aramFileGetLength((char *) arg0);
    if (r != 0) {
        return r;
    }
    switch (fileAccessMode) {
    case 0:
        return dvdFileGetLength(arg0);
    case 1:
        return fileMode1GetLength(arg0);
    default:
        dbgPanic("F_GetLength: file mode error\n");
        return 0;
    }
}
#pragma pop

u32 dvdFileGetLength(s32 arg0) {
    extern s32 DVDConvertPathToEntrynum(); /* used differently here than in its header */
    FileInfoTmp info;
    u32 size;
    s32 h = DVDConvertPathToEntrynum();
    if (h < 0) {
        return 0;
    }
    if (DVDFastOpen(h, (DVDFileInfo *) &info) == 0) {
        return 0;
    }
    size = (info.length + 0x1F) & ~0x1F;
    DVDClose((DVDFileInfo *) &info);
    return size;
}

s32 osHeapGetCount(void) {
    return osHeapBlockCount;
}

#pragma push
#pragma dont_inline on
s32 osHeapAlloc(s32 arg0) {
    s32 r = (s32) (OSAllocFromHeap((OSHeapHandle) HSD_GetHeap(), arg0));
    osHeapBlockCount++;
    return r;
}
#pragma pop

#pragma push
#pragma dont_inline on
void osHeapRelease(void *arg0) {
    osHeapBlockCount -= 1;
    OSFreeToHeap((OSHeapHandle) HSD_GetHeap(), arg0);
}
#pragma pop

#pragma push
#pragma dont_inline on

#pragma pop

#pragma push
#pragma dont_inline on

#pragma pop
