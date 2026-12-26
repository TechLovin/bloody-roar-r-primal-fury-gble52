/* 0x80022DCC-0x80022F58. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80013F24.h"
#include "auto/text_80016DE4.h"
#include "auto/text_8001BE98.h"
#include "auto/text_80022DCC.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8002A980.h"
#include "auto/text_800315DC.h"
#include "auto/text_80036D40.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80046AE8.h"
#include "auto/text_8005A7A4.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/random.h"
#include "string.h"

void *cpuCreate(Chr *arg0, s32 unused1) {
    f64 sp10[0x20];
    ScrTask *p;

    if (arg0->mode != 0) {
        return NULL;
    }
    if (!(arg0->chrState & 4)) {
        arg0->cpu = NULL;
        assetMakePath((char *) sp10, 1, arg0->type, 0, 0xA, "");
        p = scrCreate((s32) sp10, 0xB, 0);
        if (p == NULL) {
            return p;
        }
        p->script.threads[1].regs[0] = (s32)arg0;
        arg0->cpu = (Cpu *) SCR_MAIN(&p->script)->script.globals;
        arg0->cpu->seed = (s32)HSD_Rand() >> 8;
    }
    if (arg0->control != 0) {
        arg0->chrState |= 2;
    }
    return arg0->cpu;
}

s32 chrGetPadHeld(Chr *arg0, s32 arg1) {
    Cpu *cpu = arg0->cpu;
    if (cpu == NULL) {
        return padStates[arg0->playerId].held;
    }
    if (arg0->control == 0) {
        return cpu->keys;
    }
    if (arg0->chrState & 0x200000) {
        return 0;
    }
    return cpu->keys;
}

void fn_80022EEC(Chr *arg0, s32 unused) {

}

s32 lcgNext(Cpu *cpu) {
    cpu->seed = cpu->seed * 0x41C64E6D + 0x3039;
    return (cpu->seed / 65536) & 0x7FFF;
}

s32 cpuRandRange(Cpu *cpu, s32 arg1, s32 arg2) {
    cpu->seed = cpu->seed * 0x41C64E6D + 0x3039;
    return arg1 + ((u32)(((cpu->seed / 65536) & 0x7FFF) * (arg2 - arg1)) >> 15);
}
