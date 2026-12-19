// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Obj408 {
    char pad0[0x34];
    u32 unk34;
    char pad38[0x110 - 0x38];
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 unk11C;
} Obj408;

extern char *lbl_801FFCE8;
void fn_8012CA0C(void *);
void fn_8012D578(void *);
void fn_80125E9C(s32);
void fn_80136650(s32);
void fn_8012DAF4(s32 arg0) {
    Obj408 *p = (Obj408 *)(lbl_801FFCE8 + arg0 * 0x408);
    if (p->unk34 != 0) {
        fn_8012CA0C(p);
        *(u64 *)&p->unk114 &= ~3ULL;
        p->unk110 = 0;
        fn_8012D578(p);
    }
    if (p->unk11C != 0) {
        fn_80125E9C(arg0);
    }
    fn_80136650(arg0);
}
