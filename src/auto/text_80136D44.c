/* Functions from 0x80136D44 to 0x80136D6C, found by decomp-toolkit. */
#include "common.h"
typedef struct { char pad[0xAC]; s32 a; s32 c; s32 b; s32 d; } Ent_80136D44;
extern Ent_80136D44 lbl_801EFB48[];

void fn_80136D44(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Ent_80136D44 *e = &lbl_801EFB48[arg0];
    e->a = arg1;
    e->b = arg2;
    e->c = arg3;
    e->d = arg4;
}
