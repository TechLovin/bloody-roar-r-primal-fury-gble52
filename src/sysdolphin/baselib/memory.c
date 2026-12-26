/* 0x80157B9C-0x80157C30. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/memory.h"

void HSD_Free(void *ptr) {
    OSFreeToHeap(HSD_GetHeap(), ptr);
}

s32 HSD_MemAlloc(s32 size) {
    s32 adr;

    if (size <= 0) {
        return 0;
    }
    adr = OSAllocFromHeap(HSD_GetHeap(), size);
    if (adr == 0) {
        __assert("memory.c", 0x34, "adr");
    }
    return adr;
}
