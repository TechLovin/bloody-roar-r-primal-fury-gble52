// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u32 lbl_801A3150[];
extern u32 lbl_801F6F48[][16];
extern u8 lbl_801E22AC[];
typedef struct E135 { u8 pad[0x20]; u16 v; u8 pad2[2]; } E135;
u16 fn_801352FC(s32, void *);
static inline u32 TestClear(u8 a, u8 b, u8 c) {
    u32 m = lbl_801A3150[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 v = *p;
    u32 hit = (m & v) != 0;
    if (hit) {
        *p = v & ~m;
    }
    return hit;
}
u16 fn_80135BE8(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    extern u16 fn_801352FC(s32, void *);
    u32 idx = arg1;
    u32 m = lbl_801A3150[arg1];
    u32 *p = &lbl_801F6F48[arg3][arg2];
    u32 v = *p;
    u32 hit = (m & v) != 0;
    if (hit) {
        *p = v & ~m;
    }
    if (hit == 0) {
        return *(u16 *)((u8 *)lbl_801E22AC + arg0 * 0x90 + idx * 0x24 + 0x20);
    }
    return fn_801352FC(0, (u8 *)lbl_801E22AC + arg0 * 0x90 + idx * 0x24);
}
