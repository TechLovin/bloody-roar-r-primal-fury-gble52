/* dolphin/os/__ppc_eabi_init.c: 0x800FE0CC-0x800FE160. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (Runtime.PPCEABI.H/__ppc_eabi_init.c), names as in this project. */
#include <types.h>
#include <__os.h>

typedef void (*voidfunctionptr)(void);
extern voidfunctionptr _ctors[];

__declspec(section ".init") extern void __init_hardware(void);
__declspec(section ".init") extern void __flush_cache(void* addr, u32 size);

void PPCHalt(void);

void __init_user(void);
static void __init_cpp(void);
void _ExitProcess(void);

/* MWCC leaves the peephole optimizer off after an asm function: that is why __init_cpp has none. */
asm void __init_hardware(void) {
    nofralloc
    mfmsr r0
    ori r0,r0,0x2000
    mtmsr r0
    mflr r31
    bl __OSPSInit
    bl __OSCacheInit
    mtlr r31
    blr
}

asm void __flush_cache(void* addr, u32 size) {
    nofralloc
    lis r5, 0xFFFFFFF1@h
    ori r5, r5, 0xFFFFFFF1@l
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
loop:
    dcbst 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    addic. r4, r4, -8
    bge loop
    isync
    blr
}

void __init_user(void) {
    __init_cpp();
}

static void __init_cpp(void) {
    voidfunctionptr* constructor;

    for (constructor = _ctors; *constructor; constructor++) {
        (*constructor)();
    }
}

void _ExitProcess(void) {
    PPCHalt();
}
