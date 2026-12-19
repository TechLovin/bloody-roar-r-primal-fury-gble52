/* Functions from 0x8012F6AC to 0x8012F984, found by decomp-toolkit. */
#include "common.h"
typedef struct { char pad[0x50]; u8 f50; char pad2[0xBC-0x51]; } Ent_8012F6AC;
extern Ent_8012F6AC lbl_801EFB48[];
typedef struct { char pad0[0xC]; u16 flags; s16 f0E; char pad1[0x52-0x10]; s16 f52, f54, f56, f58, f5A, f5C, f5E, f60, f62; } Fn8012F6CCSrc;
static inline s32 clamp24(s32 v) {
    if (v > 0x7FFFFF) return 0x7FFFFF;
    if (v < -0x7FFFFF) return -0x7FFFFF;
    return v;
}
#define ACC(i, off) do { a[i] += d->off; a[i] = clamp24(a[i]); } while (0)

void fn_8012F6AC(u8 arg0) {
    lbl_801EFB48[arg0].f50 = 0;
}

void fn_8012F6CC(s32 *a, void *arg1) {
    Fn8012F6CCSrc *d;
    *((u8 *)arg1 + 0xE9) = 0;
    (*(Fn8012F6CCSrc **)arg1)->f0E = 0;
    d = *(Fn8012F6CCSrc **)arg1;
    ACC(1, f52);
    ACC(2, f58);
    if (d->flags & 4) ACC(3, f5E);
    if (d->flags & 1) {
        ACC(4, f54);
        ACC(5, f5A);
        if (d->flags & 0x14) ACC(6, f60);
    }
    if (d->flags & 0x12) {
        ACC(7, f56);
        ACC(8, f5C);
        if (d->flags & 4) ACC(9, f62);
    }
}

