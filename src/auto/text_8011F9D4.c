// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct EvEnt { s32 a; s32 b; } EvEnt;
extern u8 *lbl_801FFCA0;
extern s32 lbl_801FFCA8;
void fn_80121D68(s32, u8, u8);

void fn_8011F9D4(u8 arg0) {
    u8 *p = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
    EvEnt *e;
    s32 b;
    if (*(u32 *)p != 0) {
        while ((u32)((e = *(EvEnt **)(p + 4))->a + 0x10000) != 0xFFFF) {
            if ((u32)e->a > *(u32 *)(p + *(u8 *)(p + 0x30) * 8 + 0x24)) break;
            b = e->b;
            *(s32 *)(p + 8) = b;
            fn_80121D68(b, (u8)lbl_801FFCA8, arg0);
            *(u8 **)(p + 4) += 8;
        }
    }
}
