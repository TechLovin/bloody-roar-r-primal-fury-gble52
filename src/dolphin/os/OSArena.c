/* dolphin/os/OSArena.c: 0x800F7A3C-0x800F7A88. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/os/OSArena.c), names as in this project. */
#include <dolphin/os.h>

static void* __OSArenaHi;
static void* __OSArenaLo = (void*)-1;

void* OSGetArenaHi(void) {
    return __OSArenaHi;
}

void* OSGetArenaLo(void) {
    return __OSArenaLo;
}

void OSSetArenaHi(void* newHi) {
    __OSArenaHi = newHi;
}

void OSSetArenaLo(void* newLo) {
    __OSArenaLo = newLo;
}

void* OSAllocFromArenaLo(u32 size, u32 align) {
    void* ptr;
    u8* arenaLo;

    ptr = OSGetArenaLo();
    arenaLo = ptr = (void*)(((u32)ptr + align - 1) & ~(align - 1));
    arenaLo += size;
    arenaLo = (u8*)(((u32)arenaLo + align - 1) & ~(align - 1));
    OSSetArenaLo(arenaLo);
    return ptr;
}
