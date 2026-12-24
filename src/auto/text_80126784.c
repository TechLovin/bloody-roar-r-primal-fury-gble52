// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot6784 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3F];
    s32 p48;
    u8 pad4C[9];
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 pad5A[2];
    s32 next;
} Slot6784;
extern Slot6784 lbl_801E2730[64];
extern f32 lbl_80201944;
void fn_80137D80(void);
void fn_80137D48(void);
void fn_80136A48(s32, s32, s32, s32, f32, f32, f32, f32);

static inline s32 find6784(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void fn_80126784(u32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    s32 idx;
    Slot6784 *s = lbl_801E2730;
    fn_80137D80();
    idx = find6784(arg0);
    if ((u32)(idx + 0x10000) != 0xFFFF) {
        u8 *base = (u8 *)s;
        Slot6784 *e = (Slot6784 *)(base + idx * 0x60);
        e->f55 = arg1;
        e->f56 = arg2;
        e->f57 = arg3;
        e->f58 = arg4;
        e->f59 = arg5;
        if (e->used == 2) {
            fn_80136A48(e->p48, 0, arg2 << 16, arg3 << 16, lbl_80201944 * arg1, lbl_80201944 * arg4, lbl_80201944 * arg5, lbl_80201944);
        }
        {
            u8 *q = base + 0x5C;
            s32 nx = *(s32 *)(q + (u32)(idx * 0x60));
            if ((u32)(nx + 0x10000) != 0xFFFF) {
                fn_80126784(*(u32 *)(q + idx * 0x60), arg1, arg2, arg3, arg4, arg5);
            }
        }
    }
    fn_80137D48();
}
