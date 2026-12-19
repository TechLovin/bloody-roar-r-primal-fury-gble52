// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct fn_8012F5A4_Ent {
    void *p0;
    s32 f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void *p28;
    s32 pad2c;
    void *p30;
    s32 pad34, pad38;
    void *p3c;
    s32 f40, f44, f48, f4c;
    u8 f50, f51, f52, pad53;
    s32 f54;
    u8 pad58[0xAC - 0x58];
    s32 fac, fb0, fb4, fb8;
} fn_8012F5A4_Ent;
extern fn_8012F5A4_Ent lbl_801EFB48[];
extern void *memset(void*, int, unsigned long);
extern void DCFlushRangeNoSync(void*, u32);
void fn_8012F5A4(u8 arg0, s8 arg1, s32 arg2) {
    u8 *base = (u8*)lbl_801EFB48;
    u8 *e;
    void **p;
    s32 off = arg0 * 0xBC;
    p = (void**)(base + off + 0x28);
    memset(*p, 0, 0x3C00);
    DCFlushRangeNoSync(*p, 0x3C00);
    e = base + off;
    memset(*(void**)e, 0, 0x36);
    *(s32*)(e + 0xC) = 0;
    *(s32*)(e + 8) = 0;
    *(s32*)(e + 4) = 0;
    *(s32*)(e + 0x18) = 0;
    *(s32*)(e + 0x14) = 0;
    *(s32*)(e + 0x10) = 0;
    *(s32*)(e + 0x24) = 0;
    *(s32*)(e + 0x20) = 0;
    *(s32*)(e + 0x1C) = 0;
    DCFlushRangeNoSync(*(void**)e, 0x36);
    p = (void**)(e + 0x30);
    memset(*p, 0, 0x780);
    DCFlushRangeNoSync(*p, 0x780);
    p = (void**)(e + 0x3C);
    memset(*p, 0, 0x780);
    DCFlushRangeNoSync(*p, 0x780);
    *(s32*)(e + 0x48) = 0;
    *(s32*)(e + 0x4C) = 0;
    *(u8*)(e + 0x50) = 1;
    *(s8*)(e + 0x51) = arg1;
    *(u8*)(e + 0x52) = 0;
    *(s32*)(e + 0x54) = arg2;
    *(s32*)(e + 0xB0) = 0;
    *(s32*)(e + 0xAC) = 0;
}
